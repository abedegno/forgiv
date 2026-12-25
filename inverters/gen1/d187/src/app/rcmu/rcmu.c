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

extern void rcmu_selftest(void *);
extern void rcmu_selftest_step(void);
extern void rcmu_step(void);
extern void rcmu_watch(void *);
extern void rcmu_watch_step(void);
extern void rcmu_zero_step(void);

/* 3EF735 */
void rcmu_init(void)
{
    memset(&var_D980, 0, 70);
    var_D9AC = 0.86f;
    var_D982 = &var_D2E4;
    var_D98E = &var_D2E4;
    var_D9AE = &var_D2E4;
}

/* 3EF747 */
void rcmu_step(void)
{
    rcmu_zero_step();
    rcmu_selftest_step();
    rcmu_watch_step();
}

/* 3EF74E */
void rcmu_zero_step(void)
{
    if (var_D716 == 0 || var_D993 == 1) {
        var_D980 = 0;
    } else {
        var_D980 = 1;
    }
    if (var_CDC3 < 500) {
        var_D981 = 0;
    } else {
        var_D981 = 1;
    }
    var_D982 = &var_D2E4;
    rcmu_zero_cal(&var_D980);
    if (var_D988 == 1) {
        var_D292 = var_D98A;
    } else {
        var_D292 = 0.0f;
    }
}

/* 3EF781 */
void rcmu_selftest_step(void)
{
    if (var_D716 == 0 || var_D993 == 1) {
        var_D98C = 0;
    } else {
        var_D98C = 1;
    }
    if (var_CDC3 < 500) {
        var_D98D = 0;
    } else {
        var_D98D = var_D988;
    }
    var_D98E = &var_D2E4;
    if (!(var_CF98.all & 0x4)) {
        rcmu_selftest(&var_D98C);
    }
    var_D601.bit.b7 = var_D992;
}

/* 3EF7B6 */
void rcmu_watch_step(void)
{
    if (var_D716 == 0 || var_D993 == 1) {
        var_D9A4 = 0;
    } else {
        var_D9A4 = 1;
    }
    if (var_CDC3 < 500) {
        var_D9A5 = 0;
    } else if (var_CF90 == 5 || var_CF90 == 6) {
        var_D9A5 = var_D992;
    }
    var_D9A6 = var_D71A != 0 == 0;
    var_D9AE = &var_D2E4;
    var_D9AC = 0.3f;
    var_D9AA = var_D99C;
    var_D9A8 = var_D99A;
    rcmu_watch(&var_D9A4);
}

struct rcmu_zero_cal_loc0 { unsigned int r0[2]; float f2; };
struct rcmu_zero_cal_a1 { unsigned int f0; unsigned int f1; struct rcmu_zero_cal_loc0 *f2; unsigned int f4; unsigned int r5[1]; float f6; unsigned int f8; unsigned int r9[1]; float f10; };
/* 3EF7F9 */
void rcmu_zero_cal(struct rcmu_zero_cal_a1 *a1)
{
    struct rcmu_zero_cal_loc0 *loc0;
    loc0 = a1->f2;
    if (a1->f0 == 1) {
        if (a1->f1 == 1 && a1->f8 == 0) {
            a1->f4++;
            if (a1->f4 > 5) {
                a1->f6 += loc0->f2;
                if (a1->f4 >= 13) {
                    a1->f10 = a1->f6 * 0.125f;
                    if (fabsf(a1->f10) > 0.06f) {
                        a1->f10 = 0.0f;
                    }
                    a1->f4 = 0;
                    a1->f8 = 1;
                    a1->f6 = 0.0f;
                }
            }
        } else {
            a1->f4 = 0;
            a1->f6 = 0.0f;
        }
    } else {
        a1->f4 = 0;
        a1->f6 = 0.0f;
        a1->f8 = 0;
        a1->f10 = 0.0f;
    }
}
