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
   32-bit millisecond counter (sim_ticks32) starts from the low 32 bits of start_ms. */
void sim_clock_init(uint64_t start_ms);

/* Battery time in milliseconds. */
uint64_t sim_now_ms(void);

/* The 32-bit millisecond counter: the low 32 bits of battery time. It wraps as a 32-bit
   counter on the battery would. */
uint32_t sim_ticks32(void);

/* Resets the chip and runs the firmware's main up to OSStart: RAM back to its loaded image,
   the start-up copy (sim_memory_init), peripherals and system control registers cleared, and
   battery time from sim_clock_init or 0. On return the five tasks exist and no time has
   passed. Aborts if version is not the firmware this binary was built with. */
void sim_boot(int version);

/* Moves battery time on by ms milliseconds, 1 ms at a time. */
void sim_run_ms(uint64_t ms);

/* Raises interrupt irqn (the STM32F105 vector number, 0 for WWDG). Its handler runs between
   task steps, before tasks run again. Aborts if the firmware has no handler for it. */
void sim_irq_raise(int irqn);

/* The host function for an integer code address the firmware uses (a task entry such as
   0x08023C09; the Thumb bit may be set). Aborts with the address if it is unknown. */
void *sim_code_address(uint32_t thumb_addr);

struct sim_stats {
    uint64_t task_passes[5]; /* times each task (TCB 0 to 4) came back from its main wait */
    uint64_t systicks;       /* SysTick interrupts delivered since the boot */
};
const struct sim_stats *sim_stats(void);

#endif
