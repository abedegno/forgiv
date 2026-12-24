/* rtos_port.h: what clock.c needs from the RTOS port (rtos_port.c). Not for the tests. */
#ifndef SIM_RTOS_PORT_H
#define SIM_RTOS_PORT_H
#include "clock.h"

/* The counters sim_stats returns. clock.c clears them at each boot. */
extern struct sim_stats sim_stats_data;

/* Forgets every task and runs the firmware's main until it calls OSStart. */
void port_boot(void);

/* 1 if OSStart has been reached since the last boot. */
int port_started(void);

/* 1 if a task is ready to run, or OSStart has picked the first task and it has not run yet. */
int port_task_ready(void);

/* Gives the CPU to the task OSStart or the last switch made current, and returns when every
   task waits again. */
void port_run_tasks(void);

/* 1 while the firmware has interrupts masked (__disable_irq). */
int port_irq_masked(void);

/* A new millisecond of battery time: the run guard (SIM_GUARD_LIMIT) counts from 0 again. */
void port_new_ms(void);

/* Called by sim_reset. Inside a task it leaves the task for good and returns to the run loop
   (port_run_tasks returns); anywhere else it returns at once. */
void port_leave_task(void);

/* Quiet milliseconds (clock.c): how many SysTicks from now would make no task but the idle
   task ready and leave everything as it is, apart from the other tasks' tick counts (0 if the
   tasks are not in that state, UINT64_MAX if no task has a period); and the effect of that
   many: the counts and the idle task's passes. */
uint64_t port_quiet_ticks(void);
void port_skip_ticks(uint64_t ticks);

/* The idle task's passes done by the port instead of its code (rtos_port.c), with skipping. */
void port_idle_fast(int on);

/* What the port needs from clock.c: interrupt delivery at __enable_irq, and the reset
   registers looked at there. */
void clock_deliver_irqs(void);
void clock_check_reset_registers(void);
int clock_irq_any_pending(void);

#endif
