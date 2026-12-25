/* meter.h: the RS485 energy meters: the readings of meter 1 and meter 2 (Modbus addresses 1 and 2)
   and the poll state. The code is in comm/modbus_slave.c: task_modbus_rs485 polls the meters on
   the same port (USART3) that serves the Modbus slave.
   name: descriptive. */
#ifndef METER_H
#define METER_H

#include "firmware_types.h"

/* Readings, filled by meter_rx_frame from the big-endian floats of the meter's replies. The
   *_valid words have one bit per item received since they were last cleared: 0x1FF is a complete
   meter 1 round, 0x188 a complete meter 2 round. */
#define METER1_VALID_ALL 0x1ff
#define METER2_VALID_ALL 0x188

/* meter_link_state */
#define METER_LINK_OK 0      /* answering, or no meter set */
#define METER_LINK_LOST 1    /* no answer for 60000 passes, 5 minutes */
#define METER_LINK_RESUMED 2 /* a frame came in after that */

extern ushort meter1_voltage;
extern ushort meter1_frequency;
extern short meter1_current;
extern int meter1_p_active;
extern int meter1_s_apparent;
extern int meter1_q_reactive;
extern short meter1_pf;
extern int meter1_e_import;
extern int meter1_e_export;
extern ushort meter1_valid;
extern ushort meter2_voltage;
extern ushort meter2_frequency;
extern short meter2_current;
extern int meter2_p_active;
extern int meter2_s_apparent;
extern int meter2_q_reactive;
extern short meter2_pf;
extern int meter2_e_import;
extern int meter2_e_export;
extern ushort meter2_valid;

/* poll state */
extern uint meter_silence;
extern uchar meter_link_state; /* 0 answering or not used, 1 no answer for 60000 passes (IR0 then reads
                                  2), 2 a frame came in after that */
extern uchar meter1_unanswered; /* requests to meter 1 since the last good frame */
extern uchar meter1_no_reply;   /* 1 after 21 of them; nothing in this image reads it */
extern uchar meter_write_pending; /* cleared by a function 0x10 reply; nothing reads it */
extern uchar rs485_unused_a;
extern uchar rs485_unused_b;
extern ushort meter_dir1_minus_ticks;
extern ushort meter_dir1_plus_ticks;
extern ushort meter_dir2_m1_minus_ticks;
extern ushort meter_dir2_m1_plus_ticks;
extern ushort meter_dir2_m2_flip_ticks;
extern ushort meter_dir2_m2_ok_ticks;
extern ushort meter_start_delay;
extern ushort meter_poll_timer;
extern ushort meter_rx_crc;
extern uchar meter_value_index;
extern uchar meter_cycle_hour;
extern uchar meter_led_phase;
extern uchar meter_poll_addr;
extern uchar meter_poll_words;
extern uchar meter_poll_item;
extern uchar meter_next_addr;
extern uchar meter_next_item;
extern uchar meter_power_first;
extern uchar meter_record_index;
extern uchar meter_ct_age; /* counts CT cycles (250 wraps) without a meter; a meter reading restarts it */

/* functions */
void meter_dir_judge_single();
void meter_dir_judge_dual();
uchar bin_to_bcd(int value, int digits);
float be_bytes_to_float(uchar *data, int len);
void meter_poll_restart();
void meter_rx_frame(uchar *frame);

#endif
