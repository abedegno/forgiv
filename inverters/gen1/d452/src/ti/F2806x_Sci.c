// cflags: -Ooff
/* F2806x_Sci.c: TI's F2806x_Sci.c (F2806x peripheral examples), cut to this board's pins. */
#include "F2806x_Device.h"
#include "F2806x_Gpio.h"
#include "F2806x_GlobalPrototypes.h"
#include "globals.h"

/* TI's: empty. */
void InitSci(void)
{
}

/* TI's: the pins of both serial ports. */
void InitSciGpio(void)
{
    InitSciaGpio();
    InitScibGpio();
}

/* TI's: the pins of SCI-A. */
void InitSciaGpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;
    EDIS;
}

/* TI's: the pins of SCI-B. */
void InitScibGpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO23 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO18 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 2;
    EDIS;
}
