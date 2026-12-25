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



struct rcmu_watch_loc14 { float f0; float f2; float f4; };
struct rcmu_watch_a1 { unsigned int f0; unsigned int f1; unsigned int f2; unsigned int r3[1]; float f4; float f6; float f8; struct rcmu_watch_loc14 *f10; float f12; float f14; unsigned int f16; unsigned int r17[1]; float f18; float f20; float f22; float f24; unsigned int f26; unsigned int f27; unsigned int f28; unsigned int f29; unsigned int f30; unsigned int f31; float f32; };
/* 3EF9F4 */
void rcmu_watch(struct rcmu_watch_a1 *a1)
{
    struct rcmu_watch_loc14 *loc14;
    float loc12;
    float loc10;
    float loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc14 = a1->f10;
    loc12 = 0.0f;
    loc10 = 0.0f;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (a1->f0 == 1 && a1->f1 == 1) {
        a1->f12 = loc14->f0 * 0.01f + a1->f12 * 0.99f;
        a1->f14 = loc14->f2 * 0.01f + a1->f14 * 0.99f;
        a1->f16++;
        if (a1->f16 >= 1100) {
            a1->f16 = 1100;
            loc0 = fabsf(loc14->f2);
            if (loc14->f0 > a1->f8 || fabsf(loc14->f2) > a1->f8) {
                a1->f28++;
                if (a1->f28 > 10) {
                    a1->f28 = 0;
                    a1->f26 = 0;
                    a1->f27 = 0;
                    a1->f29 = 0;
                    a1->f31 = 1;
                    if (loc0 < 0.07f) {
                        a1->f32 = loc14->f0;
                    } else {
                        a1->f32 = loc0;
                    }
                }
            } else {
                a1->f28 = 0;
            }
            if (a1->f2 == 1) {
                loc8 = fabsf(loc14->f4 - a1->f14);
                loc2 = fabsf(loc14->f0 - a1->f12);
                if (loc8 > 0.135f || loc2 > 0.135f) {
                    a1->f28 = 0;
                    a1->f26 = 0;
                    a1->f27 = 0;
                    a1->f29 = 0;
                    a1->f31 = 1;
                    a1->f32 = loc0;
                }
                if (fabsf(loc14->f2 - a1->f4) > 0.0061f || fabsf(loc14->f0 - a1->f4) > 0.0061f) {
                    loc10 = fabsf(loc14->f2 - a1->f20);
                    loc4 = fabsf(loc14->f0 - a1->f24);
                } else {
                    loc10 = 0.0f;
                    loc4 = 0.0f;
                }
                a1->f20 = a1->f18;
                a1->f18 = loc14->f2;
                a1->f24 = a1->f22;
                a1->f22 = loc14->f0;
                loc12 = fabsf(loc14->f2 - a1->f14);
                loc6 = fabsf(loc14->f0 - a1->f12);
                if (a1->f27 == 0) {
                    if (loc10 >= 0.03f || loc4 >= 0.03f) {
                        a1->f27++;
                    }
                } else {
                    if (loc12 > 0.054f || loc6 > 0.054f) {
                        a1->f27++;
                    } else {
                        a1->f27 = 0;
                    }
                    if (a1->f27 >= 3) {
                        a1->f28 = 0;
                        a1->f26 = 0;
                        a1->f27 = 0;
                        a1->f29 = 0;
                        a1->f31 = 1;
                        a1->f32 = loc0;
                    }
                }
                if (a1->f26 == 0) {
                    if (loc10 >= 0.03f || loc4 >= 0.03f) {
                        a1->f26++;
                    }
                } else {
                    if (loc12 > 0.027f || loc6 > 0.027f) {
                        a1->f26++;
                    } else {
                        a1->f26 = 0;
                    }
                    if (a1->f26 >= 10) {
                        a1->f28 = 0;
                        a1->f26 = 0;
                        a1->f27 = 0;
                        a1->f29 = 0;
                        a1->f31 = 1;
                        a1->f32 = loc0;
                    }
                }
            }
            if (a1->f31 == 1 || a1->f30 == 1) {
                if (a1->f28 == 0 && a1->f27 == 0 && a1->f26 == 0 && loc14->f0 < 0.01677f + a1->f6 && loc14->f2 < 0.01677f + a1->f4) {
                    if (a1->f29 < 250) {
                        a1->f29++;
                    } else {
                        a1->f29 = 0;
                        a1->f31 = 0;
                        a1->f30 = 0;
                    }
                } else {
                    a1->f29 = 0;
                }
            } else {
                a1->f29 = 0;
            }
        } else {
            a1->f28 = 0;
            a1->f26 = 0;
            a1->f27 = 0;
            a1->f29 = 0;
        }
    } else {
        a1->f28 = 0;
        a1->f26 = 0;
        a1->f27 = 0;
        a1->f29 = 0;
        a1->f16 = 0;
        a1->f31 = 0;
        a1->f30 = 0;
    }
}
