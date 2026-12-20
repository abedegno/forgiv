/* at: sys_startup_delay 0x08014244, firmware_main 0x08014262, main 0x08014262 */
/* at: SystemInit 0x08014B6E, board_initialize_watchdog_pin 0x0802367C, board_initialize_pb5_input 0x080236CA, sys_irq_disable 0x0801423C, board_toggle_watchdog 0x080236AC, board_initialize_peripherals 0x08023F86, OSInit 0x08034CF8, OSTaskCreate 0x08034D2C, OS_CPU_SysTickInit 0x08034DFC, OSStart 0x08034D0A */
/* at: task_delay_tbl 0x2000AB66 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I follow the startup wait, board initialization and six RTOS task creations here.
   main starts the scheduler after setting the task delay/wait fields.
   firmware_main retains the descriptive entry alias. Defining main(void) also
   lets armcc emit the standard library's zero-byte no-argv selector.
   This unit owns no RAM objects; the scheduler storage is an external view.
   4009 adds the external watchdog: the startup wait kicks it every 250,000 loops, and main
   kicks it once more after the wait. It also adds a sixth task.
   match: I retain literal task entry addresses, stack sizes and creation order. */
#include "../../include/ghidra_types.h"
void OSInit(void);
void OS_CPU_SysTickInit(void);
void SystemInit(void);
void sys_irq_disable(void);
void board_initialize_watchdog_pin(void);
void board_initialize_pb5_input(void);
void board_toggle_watchdog(void);
void board_initialize_peripherals(void);
void OSStart(void);
void OSTaskCreate(undefined4, undefined4, int, int);
int main(void);
uint firmware_main(void) __attribute__((alias("main")));
void sys_startup_delay(void);

/* Busy wait through 10,000,000 iterations, kicking the watchdog every 250,000.
   match: I keep the original loop and count; no calibrated duration is claimed. */
void sys_startup_delay(void) {
    uint startup_delay_count;

    for (startup_delay_count = 0; startup_delay_count < 10000000; startup_delay_count++) {
        if (startup_delay_count % 250000 == 0) {
            board_toggle_watchdog();
        }
    }
}

/* The scheduler's task records: a delay and a wait field in each 20-byte record. */
typedef struct {
    ushort delay;
    ushort wait;
    uchar rest[16];
} task_record;
extern task_record task_delay_tbl[];

/* Initializes system/board and creates seven RTOS tasks before scheduler start.
   match: Task entry values retain their Thumb bit and original integer ABI. */
int main(void) {

    SystemInit();
    board_initialize_pb5_input();
    board_initialize_watchdog_pin();
    sys_irq_disable();
    sys_startup_delay();
    board_toggle_watchdog();
    board_initialize_peripherals();
    OSInit();
    OSTaskCreate(0x080231A5, 0, 1100, 0);
    task_delay_tbl[0].wait = 0;
    task_delay_tbl[0].delay = 2000;
    OSTaskCreate(0x0802403D, 0, 600, 1);
    task_delay_tbl[1].wait = 0;
    task_delay_tbl[1].delay = 200;
    OSTaskCreate(0x08025149, 0, 400, 2);
    task_delay_tbl[2].wait = 0;
    task_delay_tbl[2].delay = 2000;
    OSTaskCreate(0x0802ABEF, 0, 400, 3);
    task_delay_tbl[3].wait = 0;
    task_delay_tbl[3].delay = 1000;
    OSTaskCreate(0x08015F0D, 0, 400, 4);
    task_delay_tbl[4].wait = 0;
    task_delay_tbl[4].delay = 20;
    OSTaskCreate(0x0802E793, 0, 256, 5);
    task_delay_tbl[5].wait = 0;
    task_delay_tbl[5].delay = 100;
    OSTaskCreate(0x080187A5, 0, 600, 6);
    task_delay_tbl[6].wait = 0;
    task_delay_tbl[6].delay = 1000;
    OS_CPU_SysTickInit();
    OSStart();
    return 0;
}
