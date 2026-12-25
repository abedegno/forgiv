/* F2806x_GlobalPrototypes.h: TI's F2806x_GlobalPrototypes.h, cut down to the TI support
   functions this firmware has.
   name: original, TI's file name; the rest are declared in globals.h. */
#ifndef F2806X_GLOBALPROTOTYPES_H
#define F2806X_GLOBALPROTOTYPES_H

#include "F2806x_Device.h"

/* ---- declarations: one per name ---- */
#include "F2806x_CpuTimers.h"
#include "F2806x_Device.h"



/* F2806x_SysCtrl.c */
void InitFlash(void);

/* F2806x_Adc.c, F2806x_SysCtrl.c, F2806x_PieVect.c and the drivers */
void AdcChanSelect(unsigned int ch_no);
unsigned int AdcConversion(void);
void AdcOffsetSelfCal(void);
void ConfigCpuTimer(struct CPUTIMER_VARS *Timer, float Freq, float Period);
void InitPeripheralClocks(void);
void InitPieCtrl(void);
void InitPieVectTable(void);
void InitPll(unsigned int val, unsigned int divsel);
void InitSysCtrl(void);
void XtalOscSel(void);

/* defined by no source: the linker places it at its map address */
void DSP28x_usDelay(unsigned long count);
/* ---- end of declarations ---- */

#endif
