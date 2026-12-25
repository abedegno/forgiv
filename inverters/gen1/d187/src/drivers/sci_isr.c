// cflags: -Ooff
/* The SCI interrupts, PIE group 9. A receive error resets the port, a received byte goes to sci_rx,
   a transmit interrupt sends the next byte (sci_tx). Each one acknowledges group 9. */
#include "F2806x_Device.h"
#include "F2806x_Sci.h"
#include "F2806x_PieCtrl.h"
#include "sci.h"
#include "util.h"

/* SCI-B receive (PIE 9.3): the BMS bus. */
interrupt void scib_rx_isr(void)
{
    if (ScibRegs.SCIRXST.bit.RXERROR == 1) {
        ScibRegs.SCICTL1.all = 3;
        ScibRegs.SCICTL2.all = 3;
        ScibRegs.SCICTL1.bit.RXERRINTENA = 1;
        ScibRegs.SCICTL1.all = 0x23;
    }
    if (ScibRegs.SCIRXST.bit.RXRDY == 1)
        sci_rx(1);
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}

/* SCI-B transmit (PIE 9.4). */
interrupt void scib_tx_isr(void)
{
    sci_tx(1);
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}

/* SCI-A receive (PIE 9.1): the ARM link. A receive error also abandons the frame being sent. */
interrupt void scia_rx_isr(void)
{
    if (SciaRegs.SCIRXST.bit.RXERROR == 1) {
        SciaRegs.SCICTL1.all = 3;
        SciaRegs.SCICTL2.all = 3;
        SciaRegs.SCICTL1.bit.RXERRINTENA = 1;
        SciaRegs.SCICTL1.all = 0x23;
        sci_tx_done = 1;
        sci_tx_state[0].pos = 0;
        sci_tx_state[0].busy = 0;
    }
    if (SciaRegs.SCIRXST.bit.RXRDY == 1)
        sci_rx(0);
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}

/* SCI-A transmit (PIE 9.2). */
interrupt void scia_tx_isr(void)
{
    sci_tx(0);
    PieCtrlRegs.PIEACK.all = PIEACK_GROUP9;
}
