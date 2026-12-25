/* arm_link.h: the frames of the link to the ARM and the state of that link (comm/arm_link.c) */
#ifndef ARM_LINK_H
#define ARM_LINK_H

/* the frame: ARM_FRAME_LEN bytes, the first tells the direction, the last two are the CRC16 */
#define ARM_FRAME_LEN      45
#define ARM_FRAME_CRC      43  /* place of the CRC, high byte first; the bytes before it are summed */
#define ARM_FRAME_FROM_ARM 'C'
#define ARM_FRAME_TO_ARM   68  /* 'D' */
#define ARM_TX_LAST_PAGE   5   /* telemetry pages 0 to 5 */

/* arm_pages_seen: the settings pages that have arrived; the tasks wait for all seven */
#define ARM_PAGE0_SEEN 1
#define ARM_PAGE1_SEEN 2
#define ARM_PAGE2_SEEN 4
#define ARM_PAGE3_SEEN 8
#define ARM_PAGE4_SEEN 16
#define ARM_PAGE5_SEEN 32
#define ARM_PAGE6_SEEN 64
#define ARM_PAGES_ALL  127

/* ct_step_mode0, ct_step_mode1, ct_step_export: one step of a power loop for each new meter reading
   (task4 sets NEW when meter_ct_age changes) */
#define CT_STEP_OFF  0
#define CT_STEP_NEW  1
#define CT_STEP_USED 2

extern unsigned int bms_relay_part;          /* part of the relayed reply, 0 to 4 */
extern unsigned int bms_relay_idx;           /* byte in the part */
extern unsigned int last_ct_age;             /* meter_ct_age of the frame before */
extern unsigned int arm_rx_idle_cnt;         /* passes without a frame */
extern unsigned int arm_last_crc;            /* a frame with the same CRC is not read again */
extern unsigned int last_soc_force_adjust;   /* soc_force_adjust before */
extern unsigned int arm_settings_ready;      /* 1 after all seven settings pages */
extern int peek_value;                       /* frame bytes 10 and 11 */
extern unsigned int ct_step_mode0;           /* 1 for each new meter reading while HR27 is 0 */
extern int ct_sign;                          /* telemetry page 1 byte 21; multiplies the feed-forward */
extern unsigned int ct_step_export;          /* 1 for each new meter reading */
extern unsigned int ct_step_mode1;           /* 1 for each new meter reading while HR27 is 1 */
extern unsigned int arm_tx_idx;              /* next byte of arm_tx_frame */
extern unsigned int arm_rx_idx;              /* next byte of arm_rx_frame */
extern unsigned int p_active_arm;            /* telemetry page 0 byte 19 (HR3) */
extern unsigned int arm_tx_page;             /* telemetry page that goes next */
extern unsigned int arm_pages_seen;          /* one bit for each settings page */
extern long ct_power;                        /* ARM frame bytes 3 to 6 */
extern unsigned int update_tail[];           /* END closes a BMS update */
extern unsigned int arm_tx_frame[];          /* 45-byte frame to the ARM */
extern unsigned int arm_rx_frame[];          /* 45-byte frame from the ARM */

unsigned int crc16(unsigned int *p, unsigned int len);
void arm_tx_build(unsigned int off, unsigned int page);
void model_limits_set(void);
void arm_rx_parse(unsigned int off);

#endif
