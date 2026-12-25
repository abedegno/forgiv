// cflags: -Ooff
/* F2806x_ECap.c: TI's F2806x_ECap.c (F2806x peripheral examples), cut to this board's pins. */
#include "F2806x_Device.h"
#include "F2806x_Gpio.h"
#include "F2806x_GlobalPrototypes.h"
#include "globals.h"

/* TI's: empty. */
void InitECap(void)
{
}

/* TI's: the capture pins. */
void InitECapGpio(void)
{
    InitECap1Gpio();
    InitECap2Gpio();
    InitECap3Gpio();
}

/* TI's: the pin of capture unit 1. */
void InitECap1Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 1;
    EDIS;
}

/* TI's: the pin of capture unit 2. */
void InitECap2Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO25 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO25 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO25 = 1;
    EDIS;
}

/* TI's: the pin of capture unit 3. */
void InitECap3Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 0;
    GpioCtrlRegs.GPAQSEL1.bit.GPIO9 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 3;
    EDIS;
}

