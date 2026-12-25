/* mppt.h: the maximum power point tracker */
#ifndef MPPT_H
#define MPPT_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

extern unsigned int var_CDAC;
extern unsigned int var_CDAD;
extern unsigned int var_CDAE;
extern unsigned int var_CDAF;
extern unsigned int var_CDB0;
extern unsigned int var_CDB1;
extern unsigned int var_CDB2;
extern unsigned int var_CDB3;
extern unsigned int var_CDB4;
extern unsigned int var_CDB5;
extern unsigned int var_CDB6;
extern unsigned int var_CDB7;
extern unsigned int var_CDB8;
extern unsigned int var_CDB9;
extern unsigned int var_CDBA;
extern unsigned int var_CDBB;
extern unsigned int var_CDBC;
extern unsigned int var_CDBD;

/* mppt.c */
void mppt_po_pv1(void);
void mppt_po_pv2(void);
void mppt_pv1(void);
void mppt_pv2(void);

/* mppt_step.c */
void pv_mppt_step(void);

#endif
