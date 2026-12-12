/* clock.c: battery time, the boot, the run loop and interrupt delivery (clock.h).

   Each millisecond of battery time: the peripheral models move on (periph_tick_ms), SysTick
   is raised if the firmware has started it, the pending interrupts are taken, and then the
   tasks run until every one waits. A timer that updates several times in one millisecond
   (TIM3, 4931.5 times a second) has each update raised only after the interrupts of the one
   before have been taken, so its handler runs once per update. USART byte events
   (usart_model.c) are handled the same way, one per USART at a time.

   A task that spins on a busy serial port moves battery time on by itself through
   clock_spin_ms: the same millisecond step without running the tasks, as on the chip, where
   only interrupts get in while a task spins. sim_run_ms runs until battery time reaches its
   end, so a spin that crosses the end makes the run end a little later.

   Interrupts are taken in NVIC priority order: the IP byte the firmware set with NVIC_Init,
   then the exception number, which is how the chip breaks a tie. SysTick's priority is the
   SHP byte SysTick_Config sets (the lowest, 0xF0), and its exception number 15 ranks it before
   any peripheral of the same priority. An interrupt the firmware has not enabled in ISER
   stays pending. A handler is never cut into by another here; the chip would let a higher
   preemption priority in, but none of the firmware's handlers waits for another.

   Interrupts raised while a task runs are taken at the task's next __enable_irq, which is the
   first moment the chip could take them once the task's critical section ends. With the task
   unmasked the chip would take them at once; here the task runs on to its next unmask, which
   every os_flags_pend does before OS_Sched picks the next task, so a task an interrupt makes
   ready is in that choice.

   Nothing here reads the wall clock, starts a thread or draws a random number, so a run is
   the same every time. */
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ucontext.h>
#include "host_tables.h"
#include "memory.h"
#include "periph_internal.h"
#include "rtos_port.h"

#define SYSTICK_CTRL 0xE000E010u
#define SYSTICK_LOAD 0xE000E014u
#define SYSTICK_ENABLE_AND_INTERRUPT 3u
#define SYSTICK_COUNTFLAG (1u << 16)
#define SCB_SHP_SYSTICK 0xE000ED23u
#define NVIC_ISER 0xE000E100u
#define NVIC_IP 0xE000E400u

/* The interrupt vectors the firmware has handlers for, by STM32F105 vector number. SysTick is
   kept as one more entry after them. */
#define IRQ_COUNT 68
#define SYSTICK_SLOT IRQ_COUNT
void EXTI0_IRQHandler(void), EXTI1_IRQHandler(void), EXTI4_IRQHandler(void),
    ADC1_2_IRQHandler(void), TIM2_IRQHandler(void), TIM3_IRQHandler(void),
    TIM4_IRQHandler(void), USART1_IRQHandler(void), USART2_IRQHandler(void),
    USART3_IRQHandler(void), RTCAlarm_IRQHandler(void), UART4_IRQHandler(void),
    OTG_FS_IRQHandler(void), SysTick_Handler(void);
static void (*const irq_handler[IRQ_COUNT])(void) = {
    [6] = EXTI0_IRQHandler,   [7] = EXTI1_IRQHandler,    [10] = EXTI4_IRQHandler,
    [18] = ADC1_2_IRQHandler, [28] = TIM2_IRQHandler,    [29] = TIM3_IRQHandler,
    [30] = TIM4_IRQHandler,   [37] = USART1_IRQHandler,  [38] = USART2_IRQHandler,
    [39] = USART3_IRQHandler, [41] = RTCAlarm_IRQHandler, [52] = UART4_IRQHandler,
    [67] = OTG_FS_IRQHandler,
};

static uint64_t now_ms;
static int clock_set;
static const char *reset_reason;
static int in_handler;
static int current_slot = -1; /* the handler that runs, or -1 */

/* The pending interrupts: a flag per slot and a list of the pending slots, which is short. */
static unsigned char pending[IRQ_COUNT + 1];
static unsigned char pending_list[IRQ_COUNT + 1];
static int pending_count;

static void (*boot_hooks[8])(void);
static int boot_hook_count;

/* RAM as the binary loaded it: zero, plus each C global's initial value. sim_boot puts it
   back, as a power-on and the chip's start-up code would. The firmware globals that have no
   at comment live in the host's data instead; their loaded values are kept too. */
static unsigned char ram_image[SIM_RAM_SIZE];
static unsigned char *outside_image;

__attribute__((constructor(101))) static void keep_loaded_image(void) {
    memcpy(ram_image, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
    size_t total = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++)
        total += sim_fw_data_table[i].size;
    outside_image = malloc(total ? total : 1);
    if (!outside_image)
        abort();
    size_t at = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++) {
        memcpy(outside_image + at, sim_fw_data_table[i].addr, sim_fw_data_table[i].size);
        at += sim_fw_data_table[i].size;
    }
}

static void restore_loaded_image(void) {
    memcpy(sim_ram(SIM_RAM_BASE), ram_image, SIM_RAM_SIZE);
    size_t at = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++) {
        memcpy(sim_fw_data_table[i].addr, outside_image + at, sim_fw_data_table[i].size);
        at += sim_fw_data_table[i].size;
    }
    memset((void *)sim_reg(SIM_PERIPH_BASE), 0, SIM_PERIPH_SIZE);
    memset((void *)sim_reg(SIM_SCS_BASE), 0, SIM_SCS_SIZE);
}

void sim_clock_init(uint64_t start_ms) {
    now_ms = start_ms;
    clock_set = 1;
}

uint64_t sim_now_ms(void) { return now_ms; }
const struct sim_stats *sim_stats(void) { return &sim_stats_data; }
const char *sim_reset_reason(void) { return reset_reason; }

void sim_on_boot(void (*cb)(void)) {
    if (boot_hook_count == 8) {
        fprintf(stderr, "sim_on_boot: too many callbacks\n");
        abort();
    }
    boot_hooks[boot_hook_count++] = cb;
}

void sim_boot(int version) {
    if (version != SIM_FW_VERSION) {
        fprintf(stderr, "sim_boot: this binary runs firmware %d, not %d\n", SIM_FW_VERSION,
                version);
        abort();
    }
    for (int i = 0; i < boot_hook_count; i++)
        boot_hooks[i]();
    restore_loaded_image();
    if (sim_memory_init() != 0) {
        fprintf(stderr, "sim_boot: the start-up copy table leaves RAM\n");
        abort();
    }
    if (!clock_set)
        sim_clock_init(0);
    clock_set = 0; /* the next boot starts from 0 unless the test sets the clock again */
    memset(&sim_stats_data, 0, sizeof sim_stats_data);
    memset(pending, 0, sizeof pending);
    pending_count = 0;
    in_handler = 0;
    current_slot = -1;
    reset_reason = NULL;
    clock_stack_boot();
    periph_boot(now_ms);
    port_boot();
}

static void make_pending(int slot) {
    if (!pending[slot]) {
        pending[slot] = 1;
        pending_list[pending_count++] = (unsigned char)slot;
    }
}

void sim_irq_raise(int irqn) {
    if (irqn < 0 || irqn >= IRQ_COUNT || !irq_handler[irqn]) {
        fprintf(stderr, "sim_irq_raise: the firmware has no handler for interrupt %d\n", irqn);
        abort();
    }
    make_pending(irqn);
}

/* The rank of a pending slot, lower first; -1 if the NVIC has it disabled. */
static int irq_rank(int slot) {
    if (slot == SYSTICK_SLOT)
        return (int)(*(volatile uint8_t *)periph_reg(SCB_SHP_SYSTICK) << 8) | 15;
    if (!(*periph_reg(NVIC_ISER + 4u * (uint32_t)(slot >> 5)) & (1u << (slot & 31))))
        return -1;
    return (int)(*(volatile uint8_t *)periph_reg(NVIC_IP + (uint32_t)slot) << 8) | (16 + slot);
}

static void systick_handler(void) {
    *sim_reg(SYSTICK_CTRL) |= SYSTICK_COUNTFLAG;
    sim_stats_data.systicks++;
    SysTick_Handler();
}

static int skipping;   /* sim_quiet_skipping */
static int light_tick; /* this millisecond's SysTick was counted, not taken (quiet_tick) */
static int quiet_tick(void);

static int stack_mode; /* this pack is one of a stack (the end of this file) */
static void stack_wait_for_turn(void);

/* The handlers that read nothing ADC1_2_IRQHandler writes, so owed ADC scans can wait past
   them: SysTick's (OSTimeTick and the RS485 direction counters) and the serial ports', which
   only move bytes between the line and the comms buffers (serial.c, pack_coordination.c,
   ascii_protocol.c). */
static int quiet_for_adc(int slot) {
    return slot == SYSTICK_SLOT || slot == 37 || slot == 38 || slot == 39 || slot == 52;
}

/* Takes the pending interrupts the NVIC lets through, highest priority first, until none is
   left. Does nothing while interrupts are masked, inside a handler, or after a reset. */
void clock_deliver_irqs(void) {
    periph_usart_sync();
    while (pending_count && !in_handler && !port_irq_masked() && !reset_reason) {
        int best = -1, best_rank = 0;
        for (int i = 0; i < pending_count; i++) {
            int rank = irq_rank(pending_list[i]);
            if (rank >= 0 && (best < 0 || rank < best_rank)) {
                best = i;
                best_rank = rank;
            }
        }
        if (best < 0)
            return;
        int slot = pending_list[best];
        pending_list[best] = pending_list[--pending_count];
        pending[slot] = 0;
        if (slot == SYSTICK_SLOT && skipping && quiet_tick()) {
            /* a quiet SysTick: counted, not taken (quiet_tick says why) */
            port_skip_ticks(1);
            sim_stats_data.systicks++;
            sim_stats_data.light_ticks++;
            light_tick = 1;
            continue;
        }
        if (!quiet_for_adc(slot))
            periph_adc_flush(); /* the handler may read what the owed scans write */
        in_handler = 1;
        current_slot = slot;
        if (slot == SYSTICK_SLOT)
            systick_handler();
        else
            irq_handler[slot]();
        in_handler = 0;
        current_slot = -1;
        if (!reset_reason)
            periph_usart_irq_done(slot);
    }
}

int clock_in_handler(void) { return in_handler; }
int clock_irq_pending(int irqn) { return irqn >= 0 && irqn <= IRQ_COUNT && pending[irqn]; }
int clock_irq_any_pending(void) { return pending_count != 0; }
int clock_current_irq(void) { return current_slot; }

static void raise_systick(void) {
    volatile uint32_t *ctrl = sim_reg(SYSTICK_CTRL);
    if ((*ctrl & SYSTICK_ENABLE_AND_INTERRUPT) != SYSTICK_ENABLE_AND_INTERRUPT)
        return;
    uint32_t reload = *sim_reg(SYSTICK_LOAD) + 1;
    if (reload != SystemCoreClock / 1000) {
        fprintf(stderr, "sim: SysTick reload %u is not 1 ms at %u Hz\n", (unsigned)reload,
                SystemCoreClock);
        abort();
    }
    make_pending(SYSTICK_SLOT);
}

/* ---- resets ---- */

void sim_reset(const char *reason) {
    if (!reset_reason)
        reset_reason = reason;
    in_handler = 0;
    current_slot = -1;
    port_leave_task(); /* inside a task: back to the run loop for good; else returns */
}

/* A write to AIRCR or WWDG_CR is a plain store; this is where the simulator looks at them. */
void clock_check_reset_registers(void) {
    const char *reason = periph_reset_request();
    if (reason && !reset_reason)
        sim_reset(reason);
}

void sim_dsb(void) { clock_check_reset_registers(); }

/* ---- the run loop ---- */

static void run_until_all_wait(void) {
    for (;;) {
        if (reset_reason)
            return;
        if (port_irq_masked()) {
            fprintf(stderr, "sim: interrupts are masked while every task waits\n");
            abort();
        }
        clock_deliver_irqs();
        if (reset_reason || !port_task_ready())
            return;
        periph_adc_flush();
        port_run_tasks();
        periph_usart_sync();
        clock_check_reset_registers();
    }
}

/* One millisecond for the models and the interrupts, with no task run: the tick, SysTick,
   and every interrupt and timer update or USART event due in the millisecond, each event's
   interrupts taken before the next is raised. */
static void advance_one_ms(void) {
    now_ms++;
    port_new_ms();
    pack_tick_ms(now_ms);
    periph_tick_ms(now_ms);
    light_tick = 0;
    raise_systick();
    do
        clock_deliver_irqs();
    while (!reset_reason && (periph_timer_drain() || periph_usart_drain()));
}

int clock_spin_ms(const char *what, unsigned spun) {
    if (reset_reason)
        return 0;
    if (in_handler) {
        fprintf(stderr, "sim: %s waits inside an interrupt handler at %llu ms; it can never end\n",
                what, (unsigned long long)now_ms);
        abort();
    }
    if (port_irq_masked()) {
        fprintf(stderr, "sim: %s waits with interrupts masked at %llu ms; it can never end\n",
                what, (unsigned long long)now_ms);
        abort();
    }
    if (spun > SIM_SPIN_LIMIT_MS) {
        fprintf(stderr, "sim: %s has waited more than %d ms at %llu ms (the spin guard)\n", what,
                SIM_SPIN_LIMIT_MS, (unsigned long long)now_ms);
        abort();
    }
    clock_check_reset_registers();
    if (reset_reason)
        return 0;
    stack_wait_for_turn(); /* in a stack, the other packs have this millisecond first */
    advance_one_ms();
    if (reset_reason) {
        port_leave_task(); /* inside a task: back to the run loop for good */
        return 0;
    }
    periph_adc_flush(); /* the waiting task goes on from here */
    return 1;
}

/* ---- quiet milliseconds ----

   With skipping on (sim_quiet_skipping), the run loop passes over a stretch of quiet
   milliseconds at once. A quiet millisecond is one in which, run one at a time, SysTick would
   make only the idle task ready and its pass would change nothing (rtos_port.c says when that
   holds), no other interrupt would be raised (no timer update other than TIM3's, which go to
   the ADC batch; no USART byte event; the RTC still in the same second; nothing pending), the
   RS485 direction counters of SysTick_Handler are idle and the pack has nothing to change.
   Then the stretch only moves the clocks on, adds the tick counts of the other tasks and the
   idle task's passes, and owes TIM3's scans to the batch: the firmware's RAM and registers
   end as they would one millisecond at a time. tests/test_scenario.c checks that against a
   run without skipping. */
extern volatile uint8_t g_2000004D, g_2000004E; /* SysTick_Handler's direction pin counters */

/* A millisecond that is not quiet only because some other interrupt is due (a byte, most
   often) can still have a quiet SysTick: one that, when its turn comes in the priority order,
   would post to no task but the idle task and find the RS485 direction counters at 0. Its
   effect is then counted as for a skipped millisecond instead of running SysTick_Handler. The
   decision is made at the moment the handler would run, so the counters a serial handler sets
   before it are seen as SysTick_Handler would see them. If a handler later in the millisecond
   makes a task ready, the tasks run as usual, and the idle pass counted for the tick comes
   off: the idle task's pass on the way to that task is the one the tick would have caused. */
static int quiet_tick(void) {
    volatile uint32_t *ctrl = sim_reg(SYSTICK_CTRL);
    return !in_handler && !reset_reason && !g_2000004D && !g_2000004E &&
           (*ctrl & SYSTICK_ENABLE_AND_INTERRUPT) == SYSTICK_ENABLE_AND_INTERRUPT &&
           port_quiet_ticks() >= 1;
}

void sim_quiet_skipping(int on) {
    skipping = on != 0;
    port_idle_fast(on);
}

static uint64_t min64(uint64_t a, uint64_t b) { return a < b ? a : b; }

/* How many milliseconds after now are quiet, up to limit. */
static uint64_t quiet_ms(uint64_t limit) {
    volatile uint32_t *ctrl = sim_reg(SYSTICK_CTRL);
    if (pending_count || in_handler || reset_reason || g_2000004D || g_2000004E ||
        (*ctrl & SYSTICK_ENABLE_AND_INTERRUPT) != SYSTICK_ENABLE_AND_INTERRUPT)
        return 0;
    /* the cheap questions first: most milliseconds have something due */
    uint64_t k = min64(limit, periph_usart_quiet_ms(now_ms));
    if (k)
        k = min64(k, pack_quiet_ms(now_ms));
    if (k)
        k = min64(k, periph_misc_quiet_ms(now_ms));
    if (k)
        k = min64(k, port_quiet_ticks());
    if (k)
        k = min64(k, periph_timer_quiet_ms());
    return k;
}

static void skip_quiet(uint64_t k) {
    now_ms += k;
    port_new_ms();
    periph_timer_skip(k);
    port_skip_ticks(k);
    pack_skip_ms(k);
    sim_stats_data.systicks += k;
    sim_stats_data.skipped_ms += k;
}

void sim_run_ms(uint64_t ms) {
    if (!port_started()) {
        fprintf(stderr, "sim_run_ms: call sim_boot first\n");
        abort();
    }
    if (stack_mode) {
        fprintf(stderr, "sim_run_ms: this pack is in a stack; use sim_stack_run_ms\n");
        abort();
    }
    port_new_ms();
    run_until_all_wait(); /* the first task OSStart chose, at the boot instant */
    uint64_t end = now_ms + ms;
    while (now_ms < end && !reset_reason) {
        clock_check_reset_registers();
        if (reset_reason)
            break;
        if (skipping) {
            uint64_t k = quiet_ms(end - now_ms);
            if (k) {
                skip_quiet(k);
                continue;
            }
        }
        advance_one_ms();
        if (light_tick && port_task_ready())
            sim_stats_data.task_passes[4]--;
        run_until_all_wait();
    }
    periph_adc_flush(); /* so what a test reads is up to date */
}

void *sim_code_address(uint32_t thumb_addr) {
    uint32_t addr = thumb_addr & ~1u;
    unsigned lo = 0, hi = sim_code_table_count;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (sim_code_table[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo < sim_code_table_count && sim_code_table[lo].addr == addr)
        return sim_code_table[lo].fn;
    fprintf(stderr, "sim_code_address: no firmware function at 0x%08X\n", (unsigned)thumb_addr);
    abort();
}

/* ---- one pack of a stack (stack.c) ----

   In a stack each pack runs on its own coroutine, the driver, with its own host stack in this
   pack's memory. The driver does what sim_run_ms does, a millisecond at a time: the boot
   instant first, then for each millisecond the reset check, advance_one_ms and the tasks. It
   gives control back to stack.c whenever its pack has reached the millisecond stack.c asked
   for (clock_stack_step), and so does a task that spins in serial_send (clock_spin_ms): the
   spin waits there for its pack's next turn, while the other packs have theirs. On one
   battery the spin moves time on by itself; in a stack it cannot, as every pack must reach
   each millisecond before any goes on to the next. The driver's frames and the task stacks
   below it stay where they are, in this pack's pages, while the other packs run. */
#define DRIVER_STACK (256 * 1024)
static unsigned char driver_stack[DRIVER_STACK] __attribute__((aligned(16)));
static ucontext_t driver_context;
static jmp_buf driver_jb, step_jb; /* where the driver, and stack.c's step, left off */
static int driver_begun;
static uint64_t driver_target; /* the millisecond this turn ends at */

void clock_stack_mode(int on) { stack_mode = on != 0; }

void clock_stack_boot(void) { driver_begun = 0; }

static void driver_yield(void) {
    if (!_setjmp(driver_jb))
        _longjmp(step_jb, 1);
}

static void stack_wait_for_turn(void) {
    if (!stack_mode)
        return;
    while (now_ms >= driver_target)
        driver_yield();
}

static void driver_main(void) {
    port_new_ms();
    run_until_all_wait(); /* the first task OSStart chose, at the boot instant */
    for (;;) {
        while (reset_reason || now_ms >= driver_target)
            driver_yield();
        clock_check_reset_registers();
        if (reset_reason)
            continue;
        advance_one_ms();
        if (light_tick && port_task_ready())
            sim_stats_data.task_passes[4]--;
        run_until_all_wait();
    }
}

uint64_t clock_stack_step(uint64_t skip, int one, int flush) {
    if (!port_started()) {
        fprintf(stderr, "sim_stack_run_ms: boot the packs first (sim_stack_boot)\n");
        abort();
    }
    if (!reset_reason) {
        if (skip)
            skip_quiet(skip); /* every pack is quiet for these (stack.c) */
        if (one) {
            driver_target = now_ms + 1;
            if (!_setjmp(step_jb)) {
                if (!driver_begun) {
                    driver_begun = 1;
                    if (getcontext(&driver_context) != 0) {
                        fprintf(stderr, "sim: getcontext failed\n");
                        abort();
                    }
                    driver_context.uc_stack.ss_sp = driver_stack;
                    driver_context.uc_stack.ss_size = sizeof driver_stack;
                    driver_context.uc_link = NULL;
                    makecontext(&driver_context, driver_main, 0);
                    setcontext(&driver_context);
                    fprintf(stderr, "sim: setcontext failed\n");
                    abort();
                }
                _longjmp(driver_jb, 1);
            }
        }
    }
    if (flush)
        periph_adc_flush(); /* as at the end of sim_run_ms */
    return skipping && !reset_reason ? quiet_ms(UINT64_MAX) : 0;
}
