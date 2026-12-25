// cflags: -Ooff
/* sci.c: the two serial ports, 0 to the ARM and 1 to the BMS: receive rings, transmission, and the pass-through
   of a BMS update. */
#include "F2806x_Device.h"
#include "F2806x_Sci.h"
#include "os.h"
#include "globals.h"
#include "sci.h"

/* ebss-begin */
unsigned int sci_relay_pos = 0;
SCI_TX sci_tx_state[SCI_PORTS];
SCI_RX sci_rx_ring[SCI_PORTS];
/* ebss-end */

/* Empties the receive ring of a port and gives it its size. */
void ring_reset(unsigned int port, unsigned int size)
{
    SCI_RX *r;
    unsigned int i;
    for (i = 0; i < size; i++)
        sci_rx_buf[port][i] = 0;
    r = &sci_rx_ring[port];
    r->empty = 1;
    r->count = 0;
    r->wr = 0;
    r->rd = 0;
    r->buf = sci_rx_buf[port];
    r->size = size;
    sci_tx_state[port].busy = 0;
}

/* A byte received on port 0 (ARM) or 1 (BMS). A receive error resets the port first. Normally the
   byte goes to the ring; for the ARM only once the first byte is 'C', and the 45th wakes task4
   (EVM_ARM_FRAME). During a BMS update the bytes pass straight through: a block from the ARM starts
   with "BMS" and one more byte and is 1034 bytes long; the bytes from the fifth on go to the BMS,
   and update_tail keeps the fifth to the seventh. */
void sci_rx(unsigned int port)
{
    SCI_RX *r;
    unsigned int ev, i, c;
    i = 0;
    r = &sci_rx_ring[port];
    if (port == 0) {
        if (SciaRegs.SCIRXST.bit.RXERROR == 1) {
            SciaRegs.SCICTL1.all = 3;
            SciaRegs.SCICTL2.all = 3;
            SciaRegs.SCICTL1.bit.RXERRINTENA = 1;
            SciaRegs.SCICTL1.all = 0x23;
        }
    } else if (port == 1) {
        if (ScibRegs.SCIRXST.bit.RXERROR == 1) {
            ScibRegs.SCICTL1.all = 3;
            ScibRegs.SCICTL2.all = 3;
            ScibRegs.SCICTL1.bit.RXERRINTENA = 1;
            ScibRegs.SCICTL1.all = 0x23;
        }
    }
    if (sci_rx_ready(port) == 0) {
        if (port == 0) {
            if (bms_update_active == 1) {
                c = sci_getc(port);
                switch (sci_relay_pos) {
                case 0:
                    if (c == 'B')
                        sci_relay_pos++;
                    else
                        sci_relay_pos = 0;
                    break;
                case 1:
                    if (c == 'M')
                        sci_relay_pos++;
                    else
                        sci_relay_pos = 0;
                    break;
                case 2:
                    if (c == 'S') {
                        sci_relay_pos++;
                        rs485_dir_set(1);
                    } else
                        sci_relay_pos = 0;
                    break;
                case 3:
                    sci_relay_pos++;
                    break;
                default:
                    sci_relay_pos++;
                    if (sci_relay_pos == 5)
                        update_tail[0] = c;
                    else if (sci_relay_pos == 6)
                        update_tail[1] = c;
                    else if (sci_relay_pos == 7)
                        update_tail[2] = c;
                    if (sci_relay_pos < 1034) {
                        ScibRegs.SCITXBUF = c;
                    } else {
                        rs485_dir_set(0);
                        sci_relay_pos = 0;
                    }
                    break;
                }
            } else {
                ev = os_tcb[4].events &= EVM_ARM_FRAME;
                if (ev == 0) {
                    r->buf[r->wr] = sci_getc(port);
                    if (sci_rx_buf[port][0] == ARM_FRAME_FROM_ARM) {
                        r->wr++;
                        if (r->wr >= r->size)
                            r->wr = 0;
                        if (r->count < r->size)
                            r->count++;
                        r->empty = 0;
                        if (r->count == ARM_FRAME_LEN) {
                            os_tcb[4].events |= EVM_ARM_FRAME;
                            os_ready |= 0x10;
                        }
                    } else {
                        r->wr = 0;
                        sci_rx_buf[port][0] = 0;
                    }
                } else {
                    sci_getc(port);
                }
            }
        } else if (port == 1) {
            if (bms_update_active == 1) {
                bms_update_timer = 0;
                SciaRegs.SCITXBUF = sci_getc(port);
            } else {
                r->buf[r->wr] = sci_getc(port);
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

/* Sends the next byte of arm_tx_frame or bms_tx_buf, or stops the transmit interrupt after the
   last. */
void sci_tx(unsigned int port)
{
    if (port == 0) {
        if (arm_tx_idx < ARM_FRAME_LEN) {
            SciaRegs.SCICTL2.bit.TXINTENA = 1;
            SciaRegs.SCITXBUF = arm_tx_frame[arm_tx_idx];
            arm_tx_idx++;
        } else {
            arm_tx_idx = 0;
            SciaRegs.SCICTL2.bit.TXINTENA = 0;
        }
    } else if (port == 1) {
        if (bms_tx_idx < bms_tx_len) {
            ScibRegs.SCICTL2.bit.TXINTENA = 1;
            ScibRegs.SCITXBUF = bms_tx_buf[bms_tx_idx];
            bms_tx_idx++;
        } else {
            bms_tx_idx = 0;
            ScibRegs.SCICTL2.bit.TXINTENA = 0;
            if (bms_tx_state == BMS_TX_SENDING)
                bms_tx_state = BMS_TX_SENT;
        }
    }
}

/* Takes a byte out of the ring; returns 1 when it is empty. */
unsigned int ring_read(unsigned int port, unsigned int *out)
{
    SCI_RX *r;
    r = &sci_rx_ring[port];
    if (r->empty == 1)
        return 1;
    *out = r->buf[r->rd];
    r->rd++;
    if (r->rd >= r->size)
        r->rd = 0;
    if (r->count)
        r->count--;
    if (r->count == 0) {
        r->empty = 1;
        r->wr = 0;
        r->rd = 0;
    }
    return 0;
}

/* Queues a buffer for a port; returns 1 when it is busy. match: it starts port 0 whatever port is. */
unsigned int sci_send(unsigned int port, unsigned int len, unsigned int *buf)
{
    SCI_TX *t;
    t = &sci_tx_state[port];
    if (t->busy == 1 || len == 0)
        return 1;
    t->busy = 1;
    t->len = len;
    t->pos = 0;
    t->buf = buf;
    sci_tx(0);
    return 0;
}

/* 0 when a byte has arrived, 1 otherwise. */
unsigned int sci_rx_ready(unsigned int port)
{
    if (port == 0) {
        if (SciaRegs.SCIRXST.bit.RXRDY == 1)
            return 0;
        else
            return 1;
    } else if (port == 1) {
        if (ScibRegs.SCIRXST.bit.RXRDY == 1)
            return 0;
        else
            return 1;
    }
}

/* 0 when the port can take a byte, 1 otherwise. */
unsigned int sci_tx_ready(unsigned int port)
{
    if (port == 0) {
        if (SciaRegs.SCICTL2.bit.TXRDY == 1)
            return 0;
        else
            return 1;
    } else if (port == 1) {
        if (ScibRegs.SCICTL2.bit.TXRDY == 1)
            return 0;
        else
            return 1;
    }
}

/* Sends one byte. */
void sci_putc(unsigned int port, unsigned int c)
{
    if (port == 0) {
        SciaRegs.SCICTL2.bit.TXINTENA = 1;
        SciaRegs.SCITXBUF = c;
    } else if (port == 1) {
        ScibRegs.SCICTL2.bit.TXINTENA = 1;
        ScibRegs.SCITXBUF = c;
    }
}

/* Reads the byte received. */
unsigned int sci_getc(unsigned int port)
{
    if (port == 0)
        return SciaRegs.SCIRXBUF.all & 0xFF;
    else if (port == 1)
        return ScibRegs.SCIRXBUF.all & 0xFF;
}
