/* clock.h: battery time, the boot and the run loop.

   Battery time is a 64-bit count of milliseconds. The firmware never reads it: it sees only its
   1 ms SysTick interrupt, which drives its own task periods. sim_run_ms moves battery time on
   one millisecond at a time. In each millisecond it delivers SysTick and any raised interrupt,
   then runs the firmware's tasks until every one of them waits again. Nothing here reads the
   wall clock, starts a thread or draws a random number, so a run is the same every time. */
#ifndef SIM_CLOCK_H
#define SIM_CLOCK_H
#include <stdint.h>

/* Sets battery time to start_ms for the next sim_boot. Without it sim_boot starts at 0. The
   firmware never sees this value: its only time base is the tick, which it counts from zero
   in each task's 16-bit period count. */
void sim_clock_init(uint64_t start_ms);

/* Battery time in milliseconds. */
uint64_t sim_now_ms(void);

/* Resets the chip and runs the firmware's main up to OSStart: RAM back to its loaded image,
   the start-up copy (sim_memory_init), peripherals and system control registers cleared, and
   battery time from sim_clock_init or 0. On return the five tasks exist and no time has
   passed. Aborts if version is not the firmware this binary was built with. */
void sim_boot(int version);

/* Moves battery time on by ms milliseconds, 1 ms at a time. */
void sim_run_ms(uint64_t ms);

/* Raises interrupt irqn (the STM32F105 vector number, 0 for WWDG). Aborts if the firmware has
   no handler for it. Pending interrupts are taken in NVIC priority order (the IP byte, then
   the vector number), and only once the firmware has enabled them in the NVIC; SysTick has
   the lowest priority. Raised while every task waits, the handler runs before the tasks run
   again. Raised while a task runs, it runs at the task's next __enable_irq (the
   OS_EXIT_CRITICAL in os_flags_pend comes before OS_Sched picks the next task), which is
   where the chip would take it once interrupts are unmasked. */
void sim_irq_raise(int irqn);

/* Why the last run ended early: "aircr" (SYSRESETREQ written to SCB AIRCR), "wwdg" (the
   window watchdog switched on), "bootloader" (the firmware asked to write the boot-loader
   word in flash) or "standby" (PWR_EnterSTANDBYMode). NULL if no reset happened since the
   last sim_boot. sim_run_ms stops in the millisecond the reset happens and does nothing more
   until the next sim_boot. */
const char *sim_reset_reason(void);

/* Ends the run: what the chip's reset does to the simulation. Called by the models. */
void sim_reset(const char *reason);

/* Called at the start of every sim_boot. Up to 8 callbacks; for test helpers. */
void sim_on_boot(void (*cb)(void));

/* Called on every task switch with the priorities (TCB indexes) of the task that leaves the
   CPU and the one that gets it. NULL turns it off. */
void sim_on_task_switch(void (*cb)(int from, int to));

/* The run guard: a millisecond of battery time in which tasks switch, or os_flags_pend
   returns, more than this many times in all stops the run with a message naming the task
   (abort). Normal running needs a few dozen; a task whose wait never blocks needs more than
   any count. */
#define SIM_GUARD_LIMIT 10000

/* The host function for an integer code address the firmware uses (a task entry such as
   0x08023C09; the Thumb bit may be set). Aborts with the address if it is unknown. */
void *sim_code_address(uint32_t thumb_addr);

struct sim_stats {
    uint64_t task_passes[5]; /* times each task (TCB 0 to 4) came back from its main wait */
    uint64_t systicks;       /* SysTick interrupts delivered since the boot */
};
const struct sim_stats *sim_stats(void);

#endif
