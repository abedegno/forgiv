/* clock.h: battery time, the boot and the run loop. The public part (sim_boot, sim_run_ms,
   sim_irq_raise and the rest) is in sim.h; this header adds what the models and the RTOS port
   share with clock.c. */
#ifndef SIM_CLOCK_H
#define SIM_CLOCK_H
#include <stdint.h>
#include "sim.h"

/* Ends the run: what the chip's reset does to the simulation. Called by the models. */
void sim_reset(const char *reason);

/* The host function for an integer code address the firmware uses (a task entry such as
   0x08023C09; the Thumb bit may be set). Aborts with the address if it is unknown. */
void *sim_code_address(uint32_t thumb_addr);

/* 1 while an interrupt handler runs; the vector number of the one that runs (SysTick is 68),
   or -1. */
int clock_in_handler(void);
int clock_current_irq(void);
/* 1 if interrupt irqn (a vector number, or 68 for SysTick) is pending. */
int clock_irq_pending(int irqn);

/* One millisecond of a busy wait: battery time moves on 1 ms, the models tick and raised
   interrupts are taken, but no task runs, as on the chip while a task spins with interrupts
   on. what names the wait and spun counts the milliseconds this wait has taken so far,
   including this one; past SIM_SPIN_LIMIT_MS the run aborts with both. Also aborts if the
   wait can never end: inside an interrupt handler, or with interrupts masked. Returns 0 if a
   reset ended the run (inside a task it never returns then), else 1. */
int clock_spin_ms(const char *what, unsigned spun);

/* One pack of a stack (stack.c; the end of clock.c says how a pack runs there). These work on
   the pack that is selected. clock_stack_mode marks the pack as one of a stack, so sim_run_ms
   refuses it and a spin waits for the pack's next turn. clock_stack_boot is part of sim_boot.
   clock_stack_step moves the pack on: skip quiet milliseconds at once, which stack.c only asks
   for when every pack is quiet for them, then, if one is set, one millisecond more, which
   ends early only if a task spins (it goes on at the pack's next turn). flush does the owed
   ADC scans at the end, as sim_run_ms does at the end of a run. Returns how many milliseconds
   after the step the pack would be quiet for (0 without skipping). */
void clock_stack_mode(int on);
void clock_stack_boot(void);
uint64_t clock_stack_step(uint64_t skip, int one, int flush);

#endif
