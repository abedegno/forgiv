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


interrupt void tz_trip_isr(void)
{
    var_A7AB = 1;
    var_A74E = 0;
    var_A74F = 0;
    var_A75A = 0;
    var_A6DE = 1;
    var_A73E = 1;
    PieCtrlRegs.PIEACK.all = 2;
}


interrupt void timer2_isr(void)
{
    os_tick();
    if (var_A834 == 2) {
        var_A83E++;
    }
}
interrupt void scia_rx_isr(void)
{
    sci_rx(0);
    PieCtrlRegs.PIEACK.all = 256;
}

interrupt void scia_tx_isr(void)
{
    sci_tx(0);
    PieCtrlRegs.PIEACK.all = 256;
}

interrupt void scib_rx_isr(void)
{
    sci_rx(1);
    PieCtrlRegs.PIEACK.all = 256;
}

interrupt void scib_tx_isr(void)
{
    sci_tx(1);
    PieCtrlRegs.PIEACK.all = 256;
}
