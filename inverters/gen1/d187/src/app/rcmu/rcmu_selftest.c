// cflags: -Ooff
#include <string.h>
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_Sci.h"
#include "F2806x_Adc.h"
#include "F2806x_Gpio.h"
#include "F2806x_EPwm.h"
#include "F2806x_ECap.h"
#include "F2806x_Dma.h"
#include "F2806x_GlobalPrototypes.h"
#include "util.h"
#include "os.h"
#include "sci.h"
#include "init.h"
#include "boot.h"
#include "ram.h"



struct rcmu_selftest_a1 { unsigned int f0; unsigned int f1; unsigned long f2; unsigned int f4; unsigned int f5; unsigned int f6; unsigned int f7; unsigned int r8[1]; unsigned int f9; unsigned int f10; int f11; float f12; float f14; float f16; float f18; float f20; float f22; };
struct rcmu_selftest_loc0 { float f0; float f2; };
/* 3EF85D */
void rcmu_selftest(struct rcmu_selftest_a1 *a1)
{
    struct rcmu_selftest_loc0 *loc0;
    loc0 = a1->f2;
    if (a1->f0 == 1) {
        if (a1->f1 == 1) {
            if (a1->f5 == 0) {
                a1->f6 = 0;
                if (a1->f4 > 250) {
                    a1->f4 = 0;
                } else {
                    a1->f4++;
                }
                if (a1->f4 < 251) {
                    if (a1->f4 < 15) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        a1->f9 = 0;
                        a1->f18 = 0.0f;
                        a1->f20 = 0.0f;
                        a1->f12 = 0.0f;
                        a1->f16 = 0.0f;
                        a1->f14 = 0.0f;
                    } else if (a1->f4 > 15 && a1->f4 < 35) {
                        a1->f18 += loc0->f2;
                        a1->f9++;
                    } else if (a1->f4 == 36) {
                        if (a1->f9 != 0) {
                            a1->f12 = a1->f18 / (float)a1->f9;
                            a1->f18 = 0.0f;
                            a1->f9 = 0;
                        }
                    } else if (a1->f4 == 40) {
                        GpioDataRegs.GPBSET.bit.GPIO52 = 1;
                        a1->f9 = 0;
                        a1->f18 = 0.0f;
                        a1->f20 = 0.0f;
                        a1->f10 = 0;
                    } else if (a1->f4 > 45 && a1->f4 < 90) {
                        if (fabsf(loc0->f2 - a1->f12) > 0.15f || fabsf(loc0->f2 - a1->f12) < 0.02f) {
                            if (a1->f10 < 5) {
                                a1->f10++;
                            } else {
                                a1->f4 = 0;
                                a1->f11++;
                                if (a1->f11 >= 2) {
                                    a1->f22 = loc0->f2;
                                    a1->f7 = 1;
                                }
                            }
                        } else {
                            a1->f10 = 0;
                        }
                    } else if (a1->f4 == 115) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        a1->f9 = 0;
                        a1->f20 = 0.0f;
                        a1->f18 = 0.0f;
                    } else if (a1->f4 > 150 && a1->f4 < 250) {
                        a1->f20 += loc0->f0;
                        a1->f18 += loc0->f2;
                        a1->f9++;
                    } else if (a1->f4 == 250) {
                        if (a1->f9 != 0) {
                            a1->f16 = a1->f20 / (float)a1->f9;
                            a1->f14 = a1->f18 / (float)a1->f9;
                        }
                        a1->f9 = 0;
                        a1->f20 = 0.0f;
                        a1->f18 = 0.0f;
                        a1->f10 = 0;
                        a1->f5 = 1;
                    }
                }
            } else {
                GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                a1->f10 = 0;
                if (a1->f4 < 250) {
                    a1->f4 = 0;
                } else {
                    a1->f6 = 1;
                }
            }
        } else {
            GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
            a1->f6 = 0;
            a1->f4 = 0;
        }
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
        a1->f6 = 0;
        a1->f4 = 0;
        a1->f5 = 0;
    }
}
