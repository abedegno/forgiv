// cflags: -Ooff
/* The scheduler and the application's main. Entry points: start (from boot_main through app_entry),
   main (from the library's c_int00), os_sched (from os_wait), os_init_* (from os_init).
   Data: os_unmap_tbl. */
#include "os.h"
#include "F2806x_SysCtrl.h"
#include "globals.h"

/* The first state, and the PV voltage limits (120.0 and 100.0 V) before the settings arrive. */
void app_init(void)
{
    set_run_mode(RUN_WAIT);
    set_batt_mode(BATT_IDLE);
    leak_test_set(0);
    pv_v_min = 1200;
    pv_v_off = 1000;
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
    DisableDog();
    c_int00();
}
