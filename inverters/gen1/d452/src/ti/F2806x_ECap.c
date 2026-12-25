// cflags: -Ooff
/* F2806x_ECap.c: TI's F2806x_ECap.c (F2806x peripheral examples), cut to this board's pins. */
#include "F2806x_Device.h"
#include "F2806x_Gpio.h"
#include "F2806x_GlobalPrototypes.h"
#include "globals.h"

void sub_3F3882(void)
{
}

void sub_3F3883(void)
{
    sub_3F388A();
    sub_3F3898();
    sub_3F38A6();
}

void sub_3F388A(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 1;
    EDIS;
}

void sub_3F3898(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO25 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO25 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO25 = 1;
    EDIS;
}

void sub_3F38A6(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 0;
    GpioCtrlRegs.GPAQSEL1.bit.GPIO9 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 3;
    EDIS;
}

