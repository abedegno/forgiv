// cflags: -Ooff
#define Device_cal (void (*)(void))0x3D7C80
#include "F2806x_Device.h"
#include "F2806x_Adc.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_ECap.h"
#include "F2806x_EPwm.h"
#include "F2806x_GlobalPrototypes.h"
#include "F2806x_Gpio.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_Sci.h"
#include "F2806x_SysCtrl.h"
#include <string.h>
#include <math.h>
#include "util.h"
#include "os.h"
#include "sci.h"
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
