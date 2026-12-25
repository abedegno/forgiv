// cflags: -Ooff
/* F2806x_Sci.c: TI's F2806x_Sci.c (F2806x peripheral examples), cut to this board's pins. */
#include "F2806x_Device.h"
#include "F2806x_Gpio.h"
#include "F2806x_GlobalPrototypes.h"
#include "globals.h"

void sub_3F38B2(void)
{
}

void sub_3F38B3(void)
{
    sub_3F38B8();
    sub_3F38CE();
}

void sub_3F38B8(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;
    EDIS;
}

void sub_3F38CE(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO23 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO18 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 2;
    EDIS;
}
