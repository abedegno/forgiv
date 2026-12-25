/* mppt.h: the maximum power point tracker */
#ifndef MPPT_H
#define MPPT_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

extern unsigned int pv1_limited_count;
extern unsigned int pv2_po_flat_count;
extern unsigned int pv1_ref_high_count;
extern unsigned int pv1_low_power_count;
extern unsigned int pv2_po_state;
extern unsigned int pv1_po_state_prev;
extern unsigned int pv1_po_flat_count;
extern unsigned int pv2_ref_low_count;
extern unsigned int pv2_ref_high_count;
extern unsigned int mppt_start_delay;
extern unsigned int pv_low_v_count;
extern unsigned int pv1_ref_low_count;
extern unsigned int pv2_po_state_prev;
extern unsigned int pv2_low_power_count;
extern unsigned int pv1_start_count;
extern unsigned int pv1_po_state;
extern unsigned int pv2_limited_count;
extern unsigned int pv2_start_count;

/* mppt.c */
void mppt_po_pv1(void);
void mppt_po_pv2(void);
void mppt_pv1(void);
void mppt_pv2(void);

/* mppt_step.c */
void pv_mppt_step(void);

#endif
