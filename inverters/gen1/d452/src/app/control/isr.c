// cflags: -Ooff
/* isr.c: The short interrupt service routines. */
#include "globals.h"

interrupt void tz_trip_isr(void)
{
    trip_timer = 1;
    inv_state = INV_OFF;
    pv1_boost_on = 0;
    pv2_boost_on = 0;
    mppt_state = MPPT_RESTART;
    dcdc_reset = 1;
    PieCtrlRegs.PIEACK.all = 2;
}


interrupt void timer2_isr(void)
{
    os_tick();
    if (auto_test_state == AT_RUNNING) {
        auto_test_ms++;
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
