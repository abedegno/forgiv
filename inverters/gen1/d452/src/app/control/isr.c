// cflags: -Ooff
/* isr.c: The short interrupt service routines. */
#include "globals.h"

/* Hardware trip of the PWM units: turns the inverter and both boosts off and asks for a restart.
   trip_timer runs until task0 sets the trips again. */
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


/* Every 1 ms: the RTOS tick, and the clock of the auto test. */
interrupt void timer2_isr(void)
{
    os_tick();
    if (auto_test_state == AT_RUNNING) {
        auto_test_ms++;
    }
}
/* SCI-A (ARM), byte received. */
interrupt void scia_rx_isr(void)
{
    sci_rx(0);
    PieCtrlRegs.PIEACK.all = 256;
}

/* SCI-A (ARM), byte sent. */
interrupt void scia_tx_isr(void)
{
    sci_tx(0);
    PieCtrlRegs.PIEACK.all = 256;
}

/* SCI-B (BMS), byte received. */
interrupt void scib_rx_isr(void)
{
    sci_rx(1);
    PieCtrlRegs.PIEACK.all = 256;
}

/* SCI-B (BMS), byte sent. */
interrupt void scib_tx_isr(void)
{
    sci_tx(1);
    PieCtrlRegs.PIEACK.all = 256;
}
