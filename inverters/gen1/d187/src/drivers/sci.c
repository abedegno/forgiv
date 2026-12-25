// cflags: -Ooff
/* The SCI drivers, interrupt-driven, one byte per word. Port 0 is SCI-A (the ARM link), port 1 is
   SCI-B (the BMS bus).

   Receive: sci_rx (from the receive interrupts, sci_isr.c) puts each byte into the port's ring.
   Port 0 keeps only frames whose first byte is 'C' and posts EV5_ARM_FRAME to task 5 when 45 bytes are
   in. The tasks take bytes with ring_read and empty a ring with ring_reset.
   Send: port 0 through sci_send, then one byte per transmit interrupt; port 1 sends bms_tx_buf.

   Battery firmware relay: while bms_relay_active is 1 the two ports are joined. sci_rx(0) uses
   ring 0's write index as a byte counter: it waits for 'B' 'M' 'S', raises GPIO57, drops byte 3,
   keeps bytes 4..6 in sci_end_tag and writes bytes 4..1032 to SCI-B as they come; byte 1033
   lowers GPIO57 and starts again. sci_rx(1) writes each byte to SCI-A and clears bms_relay_idle.
   Neither direction checks TXRDY. */
#include <string.h>
#include "F2806x_Device.h"
#include "F2806x_Sci.h"
#include "F2806x_Gpio.h"
#include "os.h"
#include "sci.h"
#include "util.h"

/* ebss-begin */
unsigned int arm_rx_len;
unsigned int sci_tx_done = 1;
unsigned int sci_end_tag[3];
SCI_TX sci_tx_state[SCI_PORTS];
SCI_RX sci_rx_ring[SCI_PORTS];
/* ebss-end */

/* Empties ring port and gives it size words (at most SCI_RX_SIZE) of sci_rx_buf[port],
   cleared. */
void ring_reset(unsigned int port, unsigned int size)
{
    SCI_RX *r;
    unsigned int i;
    if (port >= SCI_PORTS) return;
    if (size > SCI_RX_SIZE) size = SCI_RX_SIZE;
    for (i = 0; i < size; i++)
        sci_rx_buf[port][i] = 0;
    r = &sci_rx_ring[port];
    r->empty = 1;
    r->count = 0;
    r->wr = 0;
    r->rd = 0;
    r->buf = sci_rx_buf[port];
    r->size = size;
}

/* Takes one received byte of port, from its receive interrupt. A receive error resets the
   port first (port 0 also abandons the frame being sent). */
void sci_rx(unsigned int port)
{
    SCI_RX *r;
    unsigned int c;
    c = 0;
    if (port < SCI_PORTS)
        r = &sci_rx_ring[port];
    else
        return;
    if (port == 0) {
        if (SciaRegs.SCIRXST.bit.RXERROR == 1) {
            SciaRegs.SCICTL1.all = 3;
            SciaRegs.SCICTL2.all = 3;
            SciaRegs.SCICTL1.bit.RXERRINTENA = 1;
            SciaRegs.SCICTL1.all = 0x23;
            sci_tx_done = 1;
            sci_tx_state[0].pos = 0;
            sci_tx_state[0].busy = 0;
        }
        if (SciaRegs.SCIRXST.bit.RXRDY == 1) {
            if (bms_relay_active == 1) {
                c = SciaRegs.SCIRXBUF.all & 0xFF;
                switch (r->wr) {
                case 0:
                    if (c == 'B')
                        r->wr++;
                    else
                        r->wr = 0;
                    break;
                case 1:
                    if (c == 'M')
                        r->wr++;
                    else
                        r->wr = 0;
                    break;
                case 2:
                    if (c == 'S') {
                        r->wr++;
                        GpioDataRegs.GPBSET.bit.GPIO57 = 1;
                    } else
                        r->wr = 0;
                    break;
                case 3:
                    r->wr++;
                    break;
                default:
                    r->wr++;
                    if (r->wr == 5)
                        sci_end_tag[0] = c;
                    else if (r->wr == 6)
                        sci_end_tag[1] = c;
                    else if (r->wr == 7)
                        sci_end_tag[2] = c;
                    if (r->wr < 1034) {
                        ScibRegs.SCITXBUF = c;
                    } else {
                        GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
                        r->wr = 0;
                    }
                    break;
                }
            } else {
                c = SciaRegs.SCIRXBUF.all & 0xFF;
                if ((os_tcb[TASK_ARM_LINK].events &= 8) == 0) {
                    *(r->buf + r->wr) = c;
                    if (r->buf[0] == 'C') {
                        r->wr++;
                        if (r->wr >= r->size)
                            r->wr = 0;
                        if (r->count < r->size)
                            r->count++;
                        r->empty = 0;
                        if (r->count == 45)
                            os_post_isr(TASK_ARM_LINK, EV5_ARM_FRAME);
                    } else {
                        r->wr = 0;
                        sci_rx_buf[0][0] = 0;
                    }
                }
            }
        }
    } else if (port == 1) {
        if (ScibRegs.SCIRXST.bit.RXERROR == 1) {
            ScibRegs.SCICTL1.all = 3;
            ScibRegs.SCICTL2.all = 3;
            ScibRegs.SCICTL1.bit.RXERRINTENA = 1;
            ScibRegs.SCICTL1.all = 0x23;
        }
        if (ScibRegs.SCIRXST.bit.RXRDY == 1) {
            if (bms_relay_active == 1) {
                bms_relay_idle = 0;
                SciaRegs.SCITXBUF = ScibRegs.SCIRXBUF.all & 0xFF;
            } else {
                r->buf[r->wr] = ScibRegs.SCIRXBUF.all & 0xFF;
                r->wr++;
                if (r->wr >= r->size)
                    r->wr = 0;
                if (r->count < r->size)
                    r->count++;
                r->empty = 0;
            }
        }
    }
}

/* Sends the next byte of port, from its transmit interrupt. Port 0: the next byte of the
   sci_send buffer when SCI-A is ready; after the last one it sets sci_tx_done and frees the
   port. Port 1: the next byte of bms_tx_buf with the transmit interrupt on; after the last one
   it turns the interrupt off and sets bms_tx_state to 1. */
void sci_tx(unsigned int port)
{
    SCI_TX *t;
    if (port < SCI_PORTS)
        t = &sci_tx_state[port];
    else
        return;
    if (port == 0) {
        if (t->pos < t->len) {
            if (SciaRegs.SCICTL2.bit.TXRDY == 1) {
                SciaRegs.SCITXBUF = t->buf[t->pos];
                t->pos++;
            }
        } else if (t->pos >= t->len && t->len != 0) {
            sci_tx_done = 1;
            t->busy = 0;
        }
    } else if (port == 1) {
        if (bms_tx_pos < bms_tx_len) {
            ScibRegs.SCICTL2.bit.TXINTENA = 1;
            ScibRegs.SCITXBUF = bms_tx_buf[bms_tx_pos];
            bms_tx_pos++;
        } else {
            bms_tx_pos = 0;
            ScibRegs.SCICTL2.bit.TXINTENA = 0;
            bms_tx_state = 1;
        }
    }
}

/* Takes the next byte of ring port into *out. Returns 0 with a byte, 1 when the ring is empty.
   When the count reaches 0, the ring starts again at index 0. */
unsigned int ring_read(unsigned int port, unsigned int *out)
{
    SCI_RX *r;
    if (port < SCI_PORTS)
        r = &sci_rx_ring[port];
    else
        return 1;
    if (r->empty == 1) return 1;
    if (r->rd < r->size) {
        *out = r->buf[r->rd];
        r->rd++;
        if (r->count) r->count--;
        if (r->count == 0) {
            r->empty = 1;
            r->wr = 0;
            r->rd = 0;
        }
    } else {
        r->empty = 1;
        r->wr = 0;
        r->rd = 0;
        r->count = 0;
    }
    return 0;
}

/* Starts sending len words of src on port: copies them to buf (which must stay valid until
   the end) and sends the first byte; the transmit interrupt sends the rest. Returns 1 when the
   port is busy or len is 0, else 0. Only port 0 uses it. */
unsigned int sci_send(unsigned int port, unsigned int len, unsigned int *buf, unsigned int *src)
{
    SCI_TX *t;
    if (port < SCI_PORTS)
        t = &sci_tx_state[port];
    else
        return 1;
    if (len == 0 || t->busy == 1)
        return 1;
    memcpy(buf, src, len);
    DINT;
    t->busy = 1;
    t->len = len;
    t->pos = 0;
    t->buf = buf;
    EINT;
    sci_tx(port);
    return 0;
}
