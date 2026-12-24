/* rtos_port.c: the RTOS port. It stands in for os_cpu_a.s, which is not built.

   The firmware's scheduler is cooperative. An interrupt only marks a task ready; the switch
   happens when the running task waits in os_flags_pend, which calls OS_Sched, which calls
   OSCtxSw. On the chip OSCtxSw pends PendSV, and PendSV_Handler swaps the stacks once
   OS_EXIT_CRITICAL unmasks interrupts. Here each task has its own host stack (made with a
   ucontext, switched with _setjmp and _longjmp), and the switch happens at the same moment:
   OSCtxSw marks a switch pending, and it is done at once if interrupts are unmasked, or else
   when __enable_irq unmasks them. A task waits deep inside
   call chains (os_task_delay has 24 callers), so it needs its own stack, not a function that
   returns.

   When nothing is ready, OS_SchedNew picks priority 4, the USB task, which on the battery spins
   through its loop as the idle task. The simulator does not build the USB code. Its idle task
   keeps the USB task's place and its scheduling (it waits, then asks for a 1 ms period, as
   usb_host_task does) without the USB work. When the idle task would switch to itself with
   nothing ready, the CPU has nothing to do until the next interrupt, so it gives control back
   to the run loop in clock.c, which moves battery time on.

   Interrupts raised while a task runs are taken at its next __enable_irq (clock.c says why),
   before a pending switch is done. A switch asked for inside an interrupt handler (an
   OS_EXIT_CRITICAL there) waits until the handler has returned, as PendSV tail-chains after
   the handler on the chip.

   The run guard (SIM_GUARD_LIMIT in clock.h) counts task switches and os_flags_pend returns in
   each millisecond and aborts the run, naming the running task, when there are too many: a
   task whose wait never blocks would otherwise hold the run loop for ever.

   OSIntCtxSw and PendSV_Handler are never reached, because no handler calls OSIntExit and
   PendSV is never really pended. They abort if they are.

   OS_ENTER_CRITICAL and OS_EXIT_CRITICAL are the firmware's own (os_cpu_c.c). They call
   sys_irq_disable and sys_irq_enable, which use the armcc intrinsics defined here. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <ucontext.h>
#include "bms_rtos_types.h"
#include "host_tables.h"
#include "rtos_port.h"

_Static_assert(sizeof(OS_TCB) == 20, "the firmware's TCB is 20 bytes");

#define MAX_TASKS 11              /* the firmware's TCB table */
#define IDLE_PRIO 4               /* OS_SchedNew's choice when nothing is ready */
#define TASK_STACK (256 * 1024)   /* the host's code needs more stack than armcc's */

/* The firmware's main, renamed at object level so the host owns main. Weak, because the plain
   bmssim link keeps the firmware's main under its own name. */
extern int fw_main(void) __attribute__((weak));

uint *__real_OSTaskStkInit(void (*task)(void *), void *arg, uint *ptos);
uint __real_os_flags_pend(ushort flags);
void __real_os_task_delay(int idx, ushort first, ushort period);
uint os_flags_pend(ushort flags);

struct sim_stats sim_stats_data;

static unsigned char stacks[MAX_TASKS][TASK_STACK] __attribute__((aligned(16)));
static ucontext_t task_context[MAX_TASKS]; /* each task's first entry */
static jmp_buf loop_jb, task_jb[MAX_TASKS];   /* where each side left off */
static int task_begun[MAX_TASKS];
static void (*task_entry[MAX_TASKS])(void);
static int task_created[MAX_TASKS];
static int delay_depth[MAX_TASKS]; /* inside os_task_delay: its wait is not a task pass */
static int running = -1;           /* TCB index of the task on the CPU; -1 for the run loop */
static int masked;                 /* PRIMASK */
static int switch_pending;         /* PendSV pended by OSCtxSw */
static int started;                /* OSStart reached */
static int first_task_waiting;     /* OSStart chose a task that has not run yet */
static int booting;
static jmp_buf boot_return;
static unsigned guard_count;       /* switches and os_flags_pend returns this millisecond */
static void (*switch_cb)(int from, int to);

/* By TCB index, as main creates them (startup.c). */
static const char *const task_name[MAX_TASKS] = {
    "control_task", "afe_measurement_task", "pack_protocol_task", "runtime_task",
    "usb_host_task (the idle task here)"};

static void die(const char *what) {
    fprintf(stderr, "rtos_port: %s\n", what);
    abort();
}

static int tcb_index(const OS_TCB *tcb) {
    if (tcb == NULL)
        die("TCB pointer outside the task table");
    int i = (int)(tcb - task_tbl);
    if (i < 0 || i >= MAX_TASKS)
        die("TCB pointer outside the task table");
    return i;
}

static void guard(void) {
    if (++guard_count <= SIM_GUARD_LIMIT)
        return;
    const char *name = running >= 0 && task_name[running] ? task_name[running] : "no task";
    fprintf(stderr,
            "rtos_port: more than %d task switches and os_flags_pend returns in the "
            "millisecond ending at %llu ms; the running task is %d, %s\n",
            SIM_GUARD_LIMIT, (unsigned long long)sim_now_ms(), running, name);
    abort();
}

/* The armcc intrinsics behind sys_irq_disable and sys_irq_enable. The return values are the
   PRIMASK before the change, as armcc's are; the firmware ignores them. */
int __disable_irq(void) {
    int was = masked;
    masked = 1;
    return was;
}

static void do_context_switch(void);

/* Inside an interrupt handler the switch waits: the chip takes PendSV only once the handler
   returns (tail-chained), so the task's own __enable_irq that delivered the handler does it. */
int __enable_irq(void) {
    int was = masked;
    masked = 0;
    clock_check_reset_registers();
    clock_deliver_irqs();
    if (switch_pending && !clock_in_handler())
        do_context_switch();
    return was;
}

/* FAULTMASK on the chip. Only the system reset paths use it; I treat it as PRIMASK. */
int __disable_fiq(void) { return __disable_irq(); }

/* Leaves the code that runs now, keeping its place in *save, for task target or the run loop
   (LOOP); returns when something jumps back to *save. A task's first entry goes through its
   ucontext (makecontext gave it its own stack); every later switch is _setjmp and _longjmp,
   which, unlike swapcontext, make no system call to save and restore the signal mask. Under
   qemu a system call is expensive, and there are a few thousand switches a battery second. */
#define LOOP (-1)
static void jump(jmp_buf *save, int target) {
    if (_setjmp(*save))
        return;
    if (target == LOOP)
        _longjmp(loop_jb, 1);
    if (!task_begun[target]) {
        task_begun[target] = 1;
        setcontext(&task_context[target]);
        die("setcontext failed");
    }
    _longjmp(task_jb[target], 1);
}

/* ---- the idle task's pass, done here ----

   With quiet skipping on (sim_quiet_skipping), the idle task's code runs only until it first
   waits. After that, each time it would run, the port does what its pass does instead: the
   end of its os_flags_pend (the flags it was posted cleared, a pass counted), its loop (count
   0, period 1), and its next os_flags_pend up to the switch, which clears its ready bit and
   lets OS_Sched pick the next task. A task that switches to the idle task then goes straight
   on to that pick, and the run loop, when the idle task is current, starts that pick's task
   itself. The idle task's own context stays where it waited, inside OS_Sched in its
   os_flags_pend, which is where the pass would leave it again, so it is ready to run for real
   whenever the conditions below do not hold. The firmware's RAM is the same either way
   (tests/test_scenario.c compares it); only the OSCtxSw calls of the pass are not made. */
static int idle_fast;    /* sim_quiet_skipping */
static int idle_waiting; /* the idle task's code waits inside its os_flags_pend */

void port_idle_fast(int on) { idle_fast = on != 0; }

/* Nothing an interrupt could do in the pass, and the idle task waits where its pass starts. */
static int idle_can_pass(void) {
    return idle_fast && idle_waiting && task_begun[IDLE_PRIO] && delay_depth[IDLE_PRIO] == 0 &&
           !clock_irq_any_pending();
}

/* One pass of the idle task. Returns the TCB index OS_Sched picks at its end. */
static int idle_pass(void) {
    OS_TCB *idle = &task_tbl[IDLE_PRIO];
    /* os_flags_pend's end: rdy = FlagsRdy, FlagsRdy &= flags (0), and the wrap counts it */
    idle->FlagsRdy = 0;
    guard();
    sim_stats_data.task_passes[IDLE_PRIO]++;
    /* idle_task's loop */
    idle->count = 0;
    idle->period = 1;
    /* os_flags_pend(0) with nothing posted: the ready bit goes and OS_Sched picks */
    idle->FlagsWait = 0;
    OSRdyGrp &= (ushort)~(1u << os_task_dly_idx);
    OSPrioHighRdy = (ushort)OS_SchedNew();
    os_task_dly_idx = OSPrioHighRdy;
    OSTCBHighRdy = &task_tbl[OSPrioHighRdy];
    /* OSCtxSw, taken at OS_EXIT_CRITICAL: do_context_switch's bookkeeping */
    os_task_dly_idx = OSPrioHighRdy;
    OSTCBCur = OSTCBHighRdy;
    guard();
    return tcb_index(OSTCBHighRdy);
}

/* Passes until one picks another task, or none is ready (the idle task switching to itself
   with something ready makes another pass, as its code would). */
static int idle_passes(void) {
    int next;
    do
        next = idle_pass();
    while (next == IDLE_PRIO && OSRdyGrp != 0);
    return next;
}

/* What PendSV_Handler does: OSPrioCur = OSPrioHighRdy, OSTCBCur = OSTCBHighRdy, then the new
   task's registers. */
static void do_context_switch(void) {
    switch_pending = 0;
    os_task_dly_idx = OSPrioHighRdy;
    OSTCBCur = OSTCBHighRdy;
    int target = tcb_index(OSTCBHighRdy);
    if (!task_created[target])
        die("switch to a task that was never created");
    if (running < 0)
        die("context switch outside a task");
    guard();
    if (target == running) {
        /* Only the idle task can switch to itself. With nothing ready it would spin until an
           interrupt; the run loop takes that turn and comes back here when a task is ready. */
        if (OSRdyGrp == 0) {
            idle_waiting = 1;
            jump(&task_jb[target], LOOP);
            idle_waiting = 0;
        }
        return;
    }
    int from = running;
    if (switch_cb)
        switch_cb(from, target);
    running = target;
    if (target == IDLE_PRIO && idle_can_pass()) {
        /* the idle task's pass, then where it would go */
        int next = idle_passes();
        if (next != IDLE_PRIO) {
            if (switch_cb)
                switch_cb(IDLE_PRIO, next);
            running = next;
        }
        jump(&task_jb[from], next == IDLE_PRIO ? LOOP : next);
        return;
    }
    if (from == IDLE_PRIO)
        idle_waiting = 1;
    jump(&task_jb[from], target);
    if (from == IDLE_PRIO)
        idle_waiting = 0;
}

void OSCtxSw(void) {
    switch_pending = 1;
    if (!masked && !clock_in_handler())
        do_context_switch();
}

void OSStartHighRdy(void) {
    if (!booting)
        die("OSStartHighRdy outside sim_boot");
    /* The chip pends PendSV and unmasks; the first task runs when sim_run_ms first runs. */
    started = 1;
    first_task_waiting = 1;
    masked = 0;
    longjmp(boot_return, 1);
}

void OSIntCtxSw(void) { die("OSIntCtxSw reached; no interrupt handler should switch tasks"); }
void PendSV_Handler(void) { die("PendSV_Handler reached"); }

/* main calls OSTaskCreate and OSStart by their 3020 addresses (startup.c names them
   sub_0802A23C and sub_0802A21A in both versions). */
void OSTaskCreate(int entry, int arg, ushort stack_words, int prio);
void OSStart(void);
void sub_0802A23C(int entry, int arg, int stack_words, int prio) {
    OSTaskCreate(entry, arg, (ushort)stack_words, prio);
}
void sub_0802A21A(void) { OSStart(); }

static void idle_task(void) {
    int me = running;
    for (;;) {
        os_flags_pend(0);
        task_tbl[me].count = 0;
        task_tbl[me].period = 1;
    }
}

static void task_start(int idx) {
    task_entry[idx]();
    die("a task returned from its entry function");
}

/* OSTaskCreate stores the stack top at byte 4 of the TCB and then calls OSTaskStkInit, which
   writes the first frame into the firmware's stack pool. I let it, so RAM looks as on the
   battery, and make the task's host context alongside. The firmware passes the entry as an
   integer code address. */
uint *__wrap_OSTaskStkInit(void (*task)(void *), void *arg, uint *ptos) {
    uint *stk = __real_OSTaskStkInit(task, arg, ptos);
    int idx = -1;
    for (int i = 0; i < MAX_TASKS; i++)
        if (*(uint **)((unsigned char *)&task_tbl[i] + 4) == ptos)
            idx = i;
    if (idx < 0)
        die("OSTaskStkInit for a stack no TCB holds");
    uint32_t entry = (uint32_t)(uintptr_t)task;
    if ((entry & ~1u) == sim_usb_host_task_addr) {
        if (idx != IDLE_PRIO)
            die("the USB task is not at the idle priority");
        task_entry[idx] = idle_task;
    } else {
        task_entry[idx] = (void (*)(void))sim_code_address(entry);
    }
    if (getcontext(&task_context[idx]) != 0)
        die("getcontext failed");
    task_context[idx].uc_stack.ss_sp = stacks[idx];
    task_context[idx].uc_stack.ss_size = TASK_STACK;
    task_context[idx].uc_link = NULL;
    makecontext(&task_context[idx], (void (*)(void))task_start, 1, idx);
    task_created[idx] = 1;
    return stk;
}

/* Every task's main loop starts with os_flags_pend(0); each return from it outside
   os_task_delay is one pass. */
uint __wrap_os_flags_pend(ushort flags) {
    int me = running;
    if (me < 0)
        die("os_flags_pend outside a task");
    uint posted = __real_os_flags_pend(flags);
    guard();
    if (me < 5 && delay_depth[me] == 0)
        sim_stats_data.task_passes[me]++;
    return posted;
}

void __wrap_os_task_delay(int idx, ushort first, ushort period) {
    int me = running;
    if (me < 0)
        die("os_task_delay outside a task");
    delay_depth[me]++;
    __real_os_task_delay(idx, first, period);
    delay_depth[me]--;
}

void port_boot(void) {
    if (!fw_main)
        die("this binary has no fw_main (only the test binaries rename main)");
    for (int i = 0; i < MAX_TASKS; i++) {
        task_entry[i] = NULL;
        task_created[i] = 0;
        task_begun[i] = 0;
        delay_depth[i] = 0;
    }
    idle_waiting = 0;
    running = -1;
    masked = 0;
    switch_pending = 0;
    guard_count = 0;
    started = 0;
    first_task_waiting = 0;
    booting = 1;
    if (setjmp(boot_return) == 0) {
        fw_main();
        die("the firmware's main returned");
    }
    booting = 0;
}

int port_started(void) { return started; }
int port_task_ready(void) { return first_task_waiting || OSRdyGrp != 0; }
int port_irq_masked(void) { return masked; }

void port_run_tasks(void) {
    if (!started)
        die("tasks run before sim_boot");
    first_task_waiting = 0;
    if (switch_pending) {
        /* a switch a handler asked for while no task ran: PendSV before the next task runs */
        switch_pending = 0;
        os_task_dly_idx = OSPrioHighRdy;
        OSTCBCur = OSTCBHighRdy;
    }
    running = tcb_index(OSTCBCur);
    if (!task_created[running])
        die("OSTCBCur is a task that was never created");
    if (running == IDLE_PRIO && idle_can_pass()) {
        int next = idle_passes();
        if (next == IDLE_PRIO) {
            running = -1;
            return;
        }
        if (switch_cb)
            switch_cb(IDLE_PRIO, next);
        running = next;
    }
    jump(&loop_jb, running);
    running = -1;
}

void port_new_ms(void) { guard_count = 0; }

void port_leave_task(void) {
    if (running < 0)
        return;
    jump(&task_jb[running], LOOP);
    die("a task resumed after a reset");
}

void sim_on_task_switch(void (*cb)(int from, int to)) { switch_cb = cb; }

/* ---- quiet milliseconds (clock.c's skipping) ----

   A millisecond is quiet for the tasks when SysTick's OSTimeTick posts to no task but the
   idle task, and the idle task's pass then changes nothing: it clears the flag the tick
   posted, sets its count to 0 and its period to 1 again, and switches back to itself. That
   holds while every task waits, the idle task is current and waiting in its os_flags_pend
   (the only place it can wait), and its block, the ready mask and the scheduler's current
   and next task are as that pass leaves them. Each other task with a period then only counts
   its tick, and posts nothing while its count stays below its period. */
uint64_t port_quiet_ticks(void) {
    const OS_TCB *idle = &task_tbl[IDLE_PRIO];
    if (!started || first_task_waiting || switch_pending || running >= 0 || masked ||
        !task_begun[IDLE_PRIO] || OSTCBCur != idle || OSTCBHighRdy != idle || OSRdyGrp != 0 ||
        OSPrioHighRdy != IDLE_PRIO || os_task_dly_idx != IDLE_PRIO || idle->period != 1 ||
        idle->count != 0 || idle->FlagsRdy != 0 || idle->FlagsWait != 0)
        return 0;
    uint64_t quiet = UINT64_MAX;
    for (int i = 0; i < MAX_TASKS; i++) {
        const OS_TCB *t = &task_tbl[i];
        if (i == IDLE_PRIO || t->period == 0)
            continue;
        uint64_t left = t->count + 1u >= t->period ? 0 : (uint64_t)(t->period - t->count - 1u);
        if (left < quiet)
            quiet = left;
    }
    return quiet;
}

/* What ticks quiet ticks do to the tasks: each other task with a period counts them, and the
   idle task makes one pass for each. */
void port_skip_ticks(uint64_t ticks) {
    for (int i = 0; i < MAX_TASKS; i++)
        if (i != IDLE_PRIO && task_tbl[i].period != 0)
            task_tbl[i].count = (ushort)(task_tbl[i].count + ticks);
    sim_stats_data.task_passes[IDLE_PRIO] += ticks;
}
