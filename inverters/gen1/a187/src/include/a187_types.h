/* a187_types.h: small types shared by the application files, recovered from the code that uses
   them: the UART queue records, an overlay of the settings block that the Modbus write
   handlers use, and the NVIC register block.

   Used by: drivers/uart.c, stm32f10x_it.c, comm/modbus_slave.c, energy.h, uart.h.
   name: descriptive (readability step 1). */
#ifndef A187_TYPES_H
#define A187_TYPES_H

/* a UART transmit queue (0x200019C2, one per port, 9 bytes) */
typedef __packed struct {
    uchar busy; /* 1 while sending */
    ushort len; /* bytes to send */
    ushort idx; /* next byte to send */
    uchar *buf;
} uart_tx;

/* a UART receive queue (0x2000199E, one per port, 9 bytes) */
typedef __packed struct {
    uchar busy; /* 1: nothing to read; the ISR clears it */
    uchar pending_count; /* bytes not yet read (ch 3: bytes read) */
    uchar write_index; /* write index of the ISR */
    uchar idx;  /* read index of the task */
    uchar *buf; /* uart_rx_buf[ch] */
    uchar size; /* buffer size, at most 151 */
} uart_rx;

/* overlay of the settings block at 0x200019E6 (modbus_fc16_write_regs and
   modbus_fc06_write_reg) */
struct settings_serial_view {
    uchar p[0x13];
    uchar t[5][2];
}; /* t: the serial, HR13-17 (cfg_settings +0x13) */

/* the NVIC registers the handlers write */
typedef struct {
    volatile uint ISER[8];
    uint r0[24];
    volatile uint ICER[8];
} nvic_t;

#endif
