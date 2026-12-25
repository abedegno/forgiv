// cflags: -Ooff
/* The scheduler and the application's main. Entry points: start (from boot_main through app_entry),
   main (from the library's c_int00), os_sched (from os_wait), os_init_* (from os_init).
   Data: os_unmap_tbl. */
#include "os.h"
#include "F2806x_SysCtrl.h"
#include "util.h"
#include "globals.h"

/* the lowest set bit of a 4-bit group of os_ready (0xFF: none) */
unsigned int os_unmap_tbl[16] = {0xFF, 0, 1, 0, 2, 0, 1, 0, 3, 0, 1, 0, 2, 0, 1, 0};

/* Returns the ready task with the lowest number, looking at 4 bits of os_ready at a time
   through os_unmap_tbl. With no task ready it returns 0, task 0. */
unsigned int os_highest(void)
{
    if (os_ready & 0xF)
        return os_unmap_tbl[os_ready & 0xF];
    if (os_ready & 0xF0)
        return os_unmap_tbl[(os_ready >> 4) & 0xF] + 4;
    if (os_ready & 0xF00)
        return os_unmap_tbl[(os_ready >> 8) & 0xF] + 8;
    if (os_ready & 0xF000)
        return os_unmap_tbl[(os_ready >> 12) & 0xF] + 12;
    return 0;
}

/* Switches to the highest ready task: TRAP #31 enters os_ctx_sw_isr (os_cpu_a.asm), which saves
   this task's context and restores the next one's. Called only by os_wait. */
void os_sched(void)
{
    DINT;
    os_next = os_highest();
    os_cur = os_next;
    os_next_tcb = &os_tcb[os_next];
    asm(" TRAP #31");
    EINT;
}

/* Starts the stack allocator at os_stack (os_task_create takes each task's stack from it). */
void os_init_stack(void)
{
    os_stack_free = os_stack;
}

/* Clears the scheduler's state: no task ready, task 0 current, no TCB pointers. */
void os_init_vars(void)
{
    os_ready = 0;
    os_cur = 0;
    os_next = 0;
    os_next_tcb = 0;
    os_cur_tcb = 0;
}

/* Clears the 8 task control blocks; the mask 0xFFFFFFFF means the task waits for nothing yet. */
void os_init_tcbs(void)
{
    OS_TCB *t;
    unsigned int i;
    t = os_tcb;
    for (i = 0; i < 8; i++) {
        t->sp = 0;
        t->period = 0;
        t->count = 0;
        t->events = 0;
        t->mask = 0xFFFFFFFF;
        t++;
    }
}

void app_init(void)
{
    sub_3F2249(0);
    sub_3EFDAE(0);
    sub_3F1170(0);
    var_A7DF = 1200;
    var_A7DE = 1000;
}

/* The application's main: device and application set-up, the tasks, then os_start, which never
   returns. */
void main(void)
{
    init_system();
    app_init();
    os_init();
    create_tasks();
    os_start();
}

/* Creates the eight tasks with their periods, in ticks. */
void create_tasks(void)
{
    os_task_create(0, 250, task0);
    os_tcb[0].count = 0;
    os_tcb[0].period = 20;
    os_task_create(1, 250, task1);
    os_tcb[1].count = 0;
    os_tcb[1].period = 20;
    os_task_create(3, 300, task3);
    os_tcb[3].count = 0;
    os_tcb[3].period = 30;
    os_task_create(2, 300, task2);
    os_tcb[2].count = 0;
    os_tcb[2].period = 20;
    os_task_create(4, 250, task4);
    os_tcb[4].count = 0;
    os_tcb[4].period = 60;
    os_task_create(5, 250, task5);
    os_tcb[5].count = 0;
    os_tcb[5].period = 100;
    os_task_create(6, 300, task6);
    os_tcb[6].count = 0;
    os_tcb[6].period = 40;
    os_task_create(7, 250, task7);
    os_tcb[7].count = 0;
    os_tcb[7].period = 500;
}

/* The application's entry from the boot loader (app_entry, 0x3E8004): watchdog off, then
   c_int00. */
void start(void)
{
    sub_3F3020();
    c_int00();
}
