/* sci.h: the SCI drivers (drivers/sci.c, sci_isr.c). Port 0 is SCI-A, the ARM link; port 1 is
   SCI-B, the BMS bus. */
#ifndef SCI_H
#define SCI_H

#include "F2806x_Device.h"

typedef struct {
    unsigned int empty; /* 1 = nothing to read */
    unsigned int count; /* bytes held */
    unsigned int wr;    /* write index */
    unsigned int rd;    /* read index */
    unsigned int *buf;
    unsigned int size;
} SCI_RX;

typedef struct {
    unsigned int busy;
    unsigned int len;
    unsigned int pos;
    unsigned int *buf;
} SCI_TX;

#define SCI_PORTS 2
#define SCI_RX_SIZE 60

extern SCI_TX sci_tx_state[SCI_PORTS];
extern SCI_RX sci_rx_ring[SCI_PORTS];
extern unsigned int sci_rx_buf[SCI_PORTS][SCI_RX_SIZE];
extern unsigned int sci_relay_pos;

void ring_reset(unsigned int port, unsigned int size);
void sci_rx(unsigned int port);
void sci_tx(unsigned int port);
unsigned int ring_read(unsigned int port, unsigned int *out);
unsigned int sci_send(unsigned int port, unsigned int len, unsigned int *buf);
unsigned int sci_rx_ready(unsigned int port);
unsigned int sci_tx_ready(unsigned int port);
void sci_putc(unsigned int port, unsigned int c);
unsigned int sci_getc(unsigned int port);

#endif
