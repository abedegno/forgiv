/* rtos_port.c: the RTOS port. It stands in for os_cpu_a.s, which is not built.

   The firmware's scheduler is cooperative. An interrupt only marks a task ready; the switch
   happens when the running task waits in os_flags_pend, which calls OS_Sched, which calls
   OSCtxSw. On the chip OSCtxSw pends PendSV, and PendSV_Handler swaps the stacks once
   OS_EXIT_CRITICAL unmasks interrupts. Here each task has its own host stack (a ucontext), and
   the switch happens at the same moment: OSCtxSw marks a switch pending, and it is done at once
   if interrupts are unmasked, or else when __enable_irq unmasks them. A task waits deep inside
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
static ucontext_t loop_context, task_context[MAX_TASKS];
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
        if (OSRdyGrp == 0)
            swapcontext(&task_context[target], &loop_context);
        return;
    }
    int from = running;
    if (switch_cb)
        switch_cb(from, target);
    running = target;
    swapcontext(&task_context[from], &task_context[target]);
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
        delay_depth[i] = 0;
    }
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
    swapcontext(&loop_context, &task_context[running]);
    running = -1;
}

void port_new_ms(void) { guard_count = 0; }

void port_leave_task(void) {
    if (running < 0)
        return;
    swapcontext(&task_context[running], &loop_context);
    die("a task resumed after a reset");
}

void sim_on_task_switch(void (*cb)(int from, int to)) { switch_cb = cb; }
