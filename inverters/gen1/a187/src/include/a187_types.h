/* a187_types.h: small types shared by the application files, recovered from the code that uses
   them: the UART queue records, two overlays of the settings block that the Modbus write
   handlers use, and the NVIC register block.

   Used by: drivers/uart.c, stm32f10x_it.c, comm/modbus_slave.c, energy.h, uart.h.
   name: descriptive (readability step 1). */
#ifndef A187_TYPES_H
#define A187_TYPES_H

/* a UART transmit queue (0x20001ACA, one per port, 9 bytes) */
typedef __packed struct {
    uchar busy; /* 1 while sending */
    ushort len; /* bytes to send */
    ushort idx; /* next byte to send */
    uchar *buf;
} uart_tx;

/* a UART receive queue (0x20001AA6, one per port, 9 bytes) */
typedef __packed struct {
    uchar busy; /* 1: nothing to read; the ISR clears it */
    uchar pending_count; /* bytes not yet read (ch 3: bytes read) */
    uchar write_index; /* write index of the ISR */
    uchar idx;  /* read index of the task */
    uchar *buf; /* uart_rx_buf[ch] */
    uchar size; /* buffer size, at most 151 */
} uart_rx;

/* overlays of the settings block at 0x20001AEE (Modbus register handlers 0801872A, 0801AD44) */
struct settings_serial_view {
    uchar p[0x13];
    uchar t[5][2];
}; /* t: the serial, HR13-17 (cfg_settings +0x13) */
typedef __packed struct {
    uchar p[0x198];
    int a[2][8];
} settings_energy_view_t; /* a: the meters' import and
                                                                      export day-start counters
                                                                      (cfg_settings + 0x198 =
                                                                      meter_in_day_start) */

/* the NVIC registers the handlers write */
typedef struct {
    volatile uint ISER[8];
    uint r0[24];
    volatile uint ICER[8];
} nvic_t;

#endif
