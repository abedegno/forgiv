/* arm_link.h: the link to the ARM */
#ifndef ARM_LINK_H
#define ARM_LINK_H

#include "F2806x_Device.h"
#include "util.h"

extern unsigned int var_CB82;
extern unsigned int var_CC00[45];
extern unsigned int var_CC40[45];
extern unsigned int var_D900;
extern unsigned int var_D901;
extern unsigned int var_D902;
extern unsigned int var_D903;
extern unsigned int var_D904;
extern unsigned int var_D905;
extern unsigned int var_D906;
extern unsigned int var_D907;
extern unsigned int var_D908;
extern unsigned int var_D909;
extern unsigned int var_D90A;
extern unsigned int var_D90B;
extern unsigned int var_D90C;
extern unsigned int var_D90D;
extern union bits32_u var_D90E;
extern unsigned int var_D910[10];
extern unsigned int var_D940[45];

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
