/* mppt.h: the maximum power point tracker */
#ifndef MPPT_H
#define MPPT_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

/* The last step's result of perturb and observe (pv1_po_state, pv2_po_state), from mppt_po_pv1.
   Only PO_RISING and PO_TURN move the reference. */
#define PO_RISING    0 /* more power, or no change five times: go on */
#define PO_RECOVERED 1 /* more power after less */
#define PO_DROPPED   2 /* less power for the first time */
#define PO_TURN      3 /* less power again: turn round */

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
