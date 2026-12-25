/* arm_link.h: the link to the ARM */
#ifndef ARM_LINK_H
#define ARM_LINK_H

#include "F2806x_Device.h"
#include "util.h"

/* The frames in both directions (task5_arm_link; A187 dsp_link.c has the same layout) */
#define ARM_FRAME_LEN      45
#define ARM_FRAME_CRC      43 /* place of the CRC, high byte first; the bytes before it are summed */
#define ARM_FRAME_FROM_ARM 67 /* 'C' */
#define ARM_FRAME_TO_ARM   68 /* 'D' */
#define ARM_TX_LAST_PAGE   6 /* telemetry pages 0 to 6 */
#define ARM_RX_LAST_PAGE   7 /* settings pages 0 to 7 */

/* The fault word of the ARM frame, bytes 3 to 6. arm_fault_word_build writes the whole word on every
   tick and names the high half. Bits 6 to 11 stay 0: they are the ARM's own (A187 task_dsp_rx). */
union arm_fault_word_u {
    unsigned long all;
    struct {
        unsigned int rsvd1 : 3;
        unsigned int overload : 1; /* b3: arm_power_check; the next build clears it */
        unsigned int rsvd2 : 12;
        unsigned int high : 16;
    } bit;
};

extern unsigned int eps_cycle_done;
extern unsigned int arm_tx_buf[45];
extern unsigned int arm_rx_frame[45];
extern unsigned int arm_tx_stop;
extern unsigned int arm_rx_ok_cnt;
extern unsigned int arm_rx_idle_cnt;
extern unsigned int arm_crc_err_cnt;
extern unsigned int arm_rx_fail_cnt;
extern unsigned int arm_tx_halted;
extern unsigned int cal_highv_cnt;
extern unsigned int cal_lowv_cnt;
extern unsigned int run_cmd4_cnt;
extern unsigned int bms_fc4_subpage;
extern unsigned int bms_fc4_idx;
extern unsigned int arm_tx_tick;
extern unsigned int autotest_done_cnt;
extern unsigned int peek_addr;
extern union arm_fault_word_u arm_fault_word;
extern unsigned int bms_serial[10];
extern unsigned int arm_tx_frame[45];

/* arm_link.c */
void task5_arm_link(void);
void arm_fault_word_build(void);
unsigned int arm_run_mode(void);
unsigned int arm_charge_status(void);
void arm_link_frame(void * a3, unsigned int a2, unsigned int a1);
void arm_frame_parse(void);
void arm_run_command(unsigned int a1);
void arm_page0(unsigned int a1);
void arm_page1(unsigned int a1);
void arm_page2(unsigned int a1);
void arm_page3(unsigned int a1);
void arm_page4(unsigned int a1);
void arm_page5(unsigned int a1);

/* arm_page_write.c */
void arm_page6(unsigned int a1);
void arm_page7(unsigned int a1);

#endif
