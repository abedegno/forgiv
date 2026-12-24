/* sys.h: system start-up, clocks and interrupt control (cmsis/system_stm32f10x.c, app/system). */
#ifndef SYS_H
#define SYS_H

#include "ghidra_types.h"

/* data */
extern uint SystemCoreClock;
extern uchar AHBPrescTable[];

/* functions */
void SystemCoreClockUpdate();
void SystemInit();
uint main();
void sys_irq_disable();
void sys_irq_enable();
void sys_startup_delay();

#endif
