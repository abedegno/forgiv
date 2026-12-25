/* os.h: the RTOS (src/rtos/): the task control block, the task ids and the functions.
   Eight TCBs exist, seven tasks are created (main, os_main.c). The priority is the task id, 0
   highest; scheduling is cooperative (a task runs until it calls os_wait). */
#ifndef OS_H
#define OS_H

#include "F2806x_Device.h"
#include "util.h"

/* A task's control block, 8 words */
typedef struct {
    unsigned int *sp;              /* saved stack pointer */
    unsigned int period;           /* ticks between periodic wake-ups, 0 = none */
    unsigned int count;            /* ticks since the last wake-up */
    unsigned long events; /* posted event bits */
    unsigned long mask;            /* bits os_wait does not wait for */
} OS_TCB;

#define OS_TASKS 8

/* The tasks: os_task_create's ids */
#define TASK_STATE 0    /* task0_state_machine */
#define TASK_AC_MEAS 1  /* task1_ac_measure */
#define TASK_CONTROL 2  /* task2_control */
#define TASK_MEASURE 3  /* task3_measure */
#define TASK_GRID 4     /* task4 (grid_support.c) */
#define TASK_ARM_LINK 5 /* task5_arm_link */
#define TASK_BMS_LINK 6 /* task6_bms_link */

/* Events: os_post sets bit n of the task's events, os_wait returns the bits (EVM_...). */
#define EV_TICK  0 /* every task's periodic tick (os_tick) */
#define EVM_TICK 0x1
/* task 0, the state machine */
#define EV0_STOP_FAULT  1 /* task 3: has_stop_fault */
#define EV0_GRID_FAULT  2 /* task 3: has_grid_fault; also grid_loss_watchdog */
#define EV0_PV_FAULT    3 /* task 3: has_pv_fault */
#define EV0_STOP        4 /* back to OP_IDLE: bus low, relay test, a calibration, fast_fault_check */
#define EV0_EPS_FAULT   5 /* task 3: has_eps_fault */
#define EV0_UPDATE      6 /* arm_run_command: go to OP_UPDATE */
#define EV0_BOOT        7 /* state4_update to itself: enter the boot loader */
#define EVM0_STOP_FAULT 0x2
#define EVM0_GRID_FAULT 0x4
#define EVM0_PV_FAULT   0x8
#define EVM0_STOP       0x10
#define EVM0_EPS_FAULT  0x20
#define EVM0_UPDATE     0x40
#define EVM0_BOOT       0x80
/* task 1 */
#define EV1_GRID_PERIOD  1 /* grid_period_isr: a grid period's sums are in ac_sums */
#define EV1_EPS_PERIOD   2 /* eps_rms_accum: the EPS sums are in ac_sums */
#define EVM1_GRID_PERIOD 0x2
#define EVM1_EPS_PERIOD  0x4
/* task 3 */
#define EV3_DC_SUMS  1 /* dc_acc_step: a period's sums are in dc_acc */
#define EVM3_DC_SUMS 0x2
/* task 5 */
#define EV5_ARM_FRAME  8 /* sci_rx: 45 bytes have arrived */
#define EVM5_ARM_FRAME 0x100

void task0_state_machine(void);
void task1_ac_measure(void);
void task2_control(void);
void task3_measure(void);
void task4(void);
void task5_arm_link(void);
void task6_bms_link(void);

/* os_event.c */
void os_post(unsigned int id, unsigned int ev);
void os_post_flag(unsigned int id, unsigned int ev);
void os_post_isr(unsigned int id, unsigned int ev);
unsigned long os_take_events(void);
unsigned long os_wait(unsigned long mask);

/* os_main.c */
unsigned int os_highest(void);
void os_init_stack(void);
void os_init_tcbs(void);
void os_init_vars(void);
void os_sched(void);
extern unsigned int os_unmap_tbl[16];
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

/* device_init.c, app_init.c */
void init_system(void);
void app_init(void);

#endif
