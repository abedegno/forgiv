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

extern void mppt_pv1(void);
extern void mppt_pv2(void);
extern void pv_mppt_step(void);

/* 3EF5CA */
void pv_mppt_step(void)
{
    if (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1) {
        if (var_CFFE.bit.b6 == 1) {
            var_CFFE.bit.b4 = 0;
            var_CFFE.bit.b5 = 0;
            if (var_CDB5 < 25) {
                var_CDB5++;
            } else {
                var_CDB5 = 0;
                var_D042 = var_D084;
                var_D044 = var_D086;
                var_D04A = var_D084 * 0.83f;
                var_D04C = var_D086 * 0.83f;
                if (var_CF90 == 5) {
                    DINT;
                    var_CF8F.bit.b13 = 1;
                    EINT;
                }
                if (var_CF90 == 7) {
                    DINT;
                    var_CF8F.bit.b12 = 1;
                    EINT;
                }
                var_CFFE.bit.b6 = 0;
            }
        } else {
            if (var_D084 < 1100.0f) {
                var_D0C2 = 0.0f;
            } else {
                if (var_CFC8 != 1) {
                    var_D0C2 += 5.0f;
                } else {
                    var_D0C2 += 50.0f;
                }
                if (var_D0C2 > var_D0C4) {
                    var_D0C2 = var_D0C4;
                } else if (var_D0C2 < 0.0f) {
                    var_D0C2 = 0.0f;
                }
            }
            if (var_D086 < 1100.0f) {
                var_D118 = 0.0f;
            } else {
                if (var_CFC8 != 1) {
                    var_D118 += 5.0f;
                } else {
                    var_D118 += 50.0f;
                }
                if (var_D118 > var_D11A) {
                    var_D118 = var_D11A;
                } else if (var_D118 < 0.0f) {
                    var_D118 = 0.0f;
                }
            }
        }
        if (var_D046 < var_D084) {
            var_D046 = var_D084;
        }
        if (var_D048 < var_D086) {
            var_D048 = var_D086;
        }
        if (var_D729 == 1) {
            mppt_pv1();
        } else if (var_D729 == 2) {
            mppt_pv2();
        } else if (var_D729 == 5 || var_D729 == 4) {
            mppt_pv1();
            mppt_pv2();
        }
        if (var_D084 < 1200.0f && var_D086 < 1200.0f) {
            var_CDB6++;
            if (var_CDB6 > 50) {
                var_D040 = 1;
                var_CDB6 = 0;
            }
        } else {
            var_CDB6 = 0;
        }
    } else if (var_CF90 == 0 || var_CF90 == 3 || var_CF90 == 8) {
        var_D046 = var_D084;
        var_D048 = var_D086;
        var_D042 = var_D046;
        var_D044 = var_D048;
        var_D04A = var_D046 * 0.83f;
        var_D04C = var_D048 * 0.83f;
    }
}
