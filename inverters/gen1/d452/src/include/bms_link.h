/* bms_link.h: the Modbus link to the BMS and the values read from it (battery/bms_link.c) */
#ifndef BMS_LINK_H
#define BMS_LINK_H

/* the Modbus requests; the function codes are the standard's */
#define BMS_ADDR         1
#define MB_READ_HOLDING  3
#define MB_READ_INPUT    4
#define MB_WRITE_ONE     6
#define MB_WRITE_MANY    16
#define BMS_HR_CAL       1  /* written 1 and 0 with batt_cal_request */
#define BMS_HR_UPDATE    2  /* bms_update_pending */
#define BMS_HR_200       3  /* the ARM's HR200 */
#define BMS_HR_201       4  /* 1 while the ARM's HR201 request stands */
#define BMS_HR_MODE      19 /* the inverter's mode, high byte: */
#define BMS_MODE_IDLE      4
#define BMS_MODE_CHARGE    8
#define BMS_MODE_DISCHARGE 12
#define BMS_LOST_PASSES  1500 /* passes of task6 without a reply, 60 s, before bms_present is 0 */

/* bms_tx_state; task3 counts on from SENT and turns the RS485 driver off at 4 */
#define BMS_TX_IDLE    0
#define BMS_TX_SENDING 1
#define BMS_TX_SENT    2

/* bms_status (BMS HR19): with these two bits at 0 task2 gives WARN_BMS_STATUS and chooses no
   battery mode. What each bit means is the BMS's and not visible here. */
#define BMS_STATUS_LOW2 3

/* bms_alarm (BMS HR20), named after what set_batt_mode and task2 do with the bits */
#define BMS_ALARM_NO_CHARGE    4
#define BMS_ALARM_NO_DISCHARGE 8
#define BMS_ALARM_SHOWN        243 /* without those two: bms_alarm_masked, the high byte of batt_warning */

/* the ARM's request to the BMS (settings page 6) and the reply (telemetry page 5) */
struct bms_relay_t {
    unsigned int unused0;
    unsigned int unused1;
    unsigned int buf[200];
    unsigned int dev;
    unsigned int func;
    unsigned int start_h;
    unsigned int start_l;
    unsigned int count_h;
    unsigned int count_l;
    unsigned int unused2[14];
    unsigned int request;
    unsigned int reply_ready;
};

extern unsigned int bms_hr14;                /* BMS HR14, read when HR109 is 2 */
extern unsigned int bms_hr3;                 /* BMS HR3, read when HR109 is 2 */
extern unsigned int bms_hr2;                 /* BMS HR2, read when HR109 is 2 */
extern unsigned int bms_hr13;                /* BMS HR13, read when HR109 is 2 */
extern unsigned int bms_hr4;                 /* BMS HR4, read when HR109 is 2 */
extern int bms_status;                       /* BMS HR19 */
extern unsigned int bms_hr0;                 /* telemetry page 2 byte 21; BMS HR0, or HR1 when HR109 is 2 */
extern unsigned int soc_low_latch;           /* SoC at the last stop; discharge again above it */
extern unsigned int bms_hr23;                /* BMS HR23 */
extern unsigned int bms_hr22;                /* BMS HR22 */
extern unsigned int bms_capacity;            /* telemetry page 2; BMS capacity */
extern unsigned int soc;                     /* state of charge in use; bms_soc, rate limited while calibrating */
extern unsigned int full_soc;                /* SoC when full; charge again 3 below */
extern unsigned int bms_soc;                 /* telemetry page 0 byte 21; BMS HR21 */
extern unsigned int bms_hr31;                /* BMS HR31, read when HR109 is 2 */
extern unsigned int bms_hr30;                /* BMS HR30, read when HR109 is 2 */
extern unsigned int bms_hr29;                /* BMS HR29, read when HR109 is 2 */
extern unsigned int bms_hr28;                /* BMS HR28, read when HR109 is 2 */
extern int bms_hr25;                         /* BMS HR25, the charge current limit */
extern int bms_temp_x10;                     /* telemetry page 0; BMS HR24 times 10 */
extern unsigned int bms_good_cnt;            /* good replies, up to 5 */
extern unsigned int bms_fc4_seen;            /* function 4 replies */
extern unsigned int bms_fc4_crc;             /* CRC of the last function 4 reply */
extern unsigned int bms_reply_cnt;           /* good replies */
extern unsigned int bms_fc4_words;           /* register count of the last function 4 reply */
extern unsigned int bms_fw_version;          /* telemetry page 2 byte 23 */
extern unsigned int bms_update_timer;        /* resets after 600 ticks */
extern unsigned int bms_update_request;      /* telemetry page 4 byte 16 */
extern unsigned int bms_update_active;       /* the ARM link stops while it is 1 */
extern unsigned int bms_tx_idx;              /* next byte of bms_tx_buf */
extern unsigned int bms_rx_expect;           /* length of the BMS reply, CRC included */
extern unsigned int bms_tx_state;            /* 1 sending, 2 to 4 releasing the line */
extern unsigned int bms_tx_len;              /* length of the BMS request, CRC included */
extern unsigned int bms_rx_idx;              /* next byte of bms_rx_buf */
extern unsigned int bms_alarm_masked;        /* HR20 and 0x00F3 */
extern unsigned int bms_hr18;                /* BMS HR18 */
extern unsigned int bms_present;             /* telemetry page 4 byte 17 */
extern unsigned int bms_alarm;               /* high byte of the warning word; BMS HR20 */
extern unsigned int bms_hr17;                /* BMS HR17 */
extern unsigned int last_cal_request;        /* batt_cal_request before */
extern unsigned long bms_relay_trace;        /* one bit for each step */
extern unsigned int bms_serial[];            /* telemetry page 3 bytes 20 to 29 */
extern unsigned int bms_rx_buf[];            /* Modbus reply of the BMS */
extern unsigned int bms_tx_buf[];            /* Modbus request to the BMS */
extern struct bms_relay_t bms_relay;         /* the ARM's BMS request and its reply, pages 5 and 6 */
extern unsigned int bms_poll_start;          /* first register */
extern unsigned int bms_cal_off;             /* calibration ended: HR1 = 0 is written */
extern unsigned int bms_cal_off_cnt;         /* five writes */
extern unsigned int bms_cal_on_div;          /* every 21st request */
extern unsigned int bms_cal_on;              /* calibration started: HR1 = 1 is written */
extern unsigned int bms_hr3_div;             /* every 21st pass */
extern unsigned int bms_good_run;            /* good replies in a row, lead-acid */
extern unsigned int bms_cal_off_sent;        /* 1 after the first pass */
extern unsigned int bms_hr2_div;             /* every 11th pass */
extern unsigned int bms_mode_last;           /* batt_mode before */
extern unsigned int bms_crc;                 /* CRC16 */
extern unsigned int bms_fc4_count;           /* number of registers, up to 26 */
extern unsigned int bms_lost_cnt;            /* 1500 passes clear bms_present */
extern unsigned int bms_poll_round;          /* of full poll 2 */
extern unsigned int bms_mode_cnt;            /* passes in the same batt_mode */
extern unsigned int bms_poll_div;            /* six passes a request */
extern unsigned int bms_write_next;          /* 1: HR19 is written next */
extern int bms_poll_count;                   /* number of registers */

void bms_parse_hr(unsigned int len, unsigned int dev, unsigned int *buf);
void bms_relay_reply(void);

#endif
