/* os.h: the RTOS (src/rtos/): the task control block, the task ids and the functions.
   Eight TCBs exist, seven tasks are created (main, os_main.c). The priority is the task id, 0
   highest; scheduling is cooperative (a task runs until it calls os_wait). */
#ifndef OS_H
#define OS_H

#include "F2806x_Device.h"
#include "util.h"

/* A task's control block, 6 words */
typedef struct {
    unsigned int *sp;              /* saved stack pointer */
    unsigned int period;           /* ticks between periodic wake-ups, 0 = none */
    unsigned int count;            /* ticks since the last wake-up */
    unsigned int events; /* posted event bits */
    unsigned int mask;             /* bits os_wait does not wait for */
} OS_TCB;

#define OS_TASKS 8

/* Event 0 is every task's periodic tick (os_tick) */
#define EV_TICK 0

void task0(void);
void task1(void);
void task2(void);
void task3(void);
void task4(void);
void task5(void);
void task6(void);
void task7(void);

/* os_event.c */
void os_post(unsigned int id, unsigned int ev);
void os_post_flag(unsigned int id, unsigned int ev);
void os_post_isr(unsigned int id, unsigned int ev);
unsigned int os_take_events(void);
unsigned int os_wait(unsigned int mask);

/* os_main.c */
unsigned int os_highest(void);
void os_init_stack(void);
void os_init_tcbs(void);
void os_init_vars(void);
void os_sched(void);
extern unsigned int os_unmap_tbl[16];
void app_init(void);
void create_tasks(void);
void start(void);

/* os_task.c */
void os_init(void);
void os_sched_isr(void);
void os_start(void);
void os_task_create(unsigned int id, unsigned int stk, void (*task)(void));
extern volatile unsigned int os_cur;
extern unsigned int os_next;
extern volatile unsigned int os_ready;
extern OS_TCB *os_cur_tcb;
extern OS_TCB *os_next_tcb;
extern unsigned int *os_stack_free;
extern OS_TCB os_tcb[OS_TASKS];

/* os_tick.c, os_tick_isr.c */
void os_sleep(unsigned int id, unsigned int ticks, unsigned int period);
unsigned int *os_stack_init(void (*task)(void), unsigned int *sp);
void os_tick(void);
interrupt void timer2_isr(void);

/* os_cpu_a.asm, the library's c_int00, and the stack area the linker places */
void c_int00(void);
interrupt void os_ctx_sw_isr(void);
void os_int_ctx_sw(void);
void os_start_high(void);
extern unsigned int os_stack[];

#endif
