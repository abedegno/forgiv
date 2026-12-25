/* arm_link.h: the link to the ARM */
#ifndef ARM_LINK_H
#define ARM_LINK_H

#include "F2806x_Device.h"
#include "util.h"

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
extern union bits32_u arm_fault_word;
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
