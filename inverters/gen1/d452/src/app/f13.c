// cflags: -Ooff
#define Device_cal (void (*)(void))0x3D7C80
#include "F2806x_Device.h"
#include "F2806x_Adc.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_ECap.h"
#include "F2806x_EPwm.h"
#include "F2806x_GlobalPrototypes.h"
#include "F2806x_Gpio.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_Sci.h"
#include "F2806x_SysCtrl.h"
#include <string.h>
#include <math.h>
#include "util.h"
#include "os.h"
#include "sci.h"
#include "globals.h"


void sub_3F2E1F(void)
{
    long s4;
    unsigned int s1;
    unsigned int s2;
    s4 = 0;
    s2 = 0;
    s1 = 0;
    var_A8DC.x1 = var_AFCC;
    sub_3F3536(43228);
    var_A735 = var_A8DC.x0;
    if (var_A73D == 0 && var_A7D4 == 1 && var_A7CE == 0) {
        var_AFA9++;
        if (var_AFA9 > 20) {
            var_AFA9 = 0;
            if ((var_A74A == 1 || var_A749 == 1) && var_AFD4 < var_A6DB - 200) {
                if (var_A7CF != 5) {
                    var_A708 = 1;
                    sub_3EFDAE(5);
                }
            } else if (var_A6C9 == 2 && var_A696 <= -50 && var_A77B == 1 && var_A76A == 0 && var_A79A > var_A6D1 + 200 && var_AFC9 > 2800 && var_A749 == 1 && (var_A7CF == 0 || var_A7CF > 4)) {
                sub_3EFDAE(1);
            }
        }
    } else {
        var_AFA9 = 0;
    }
    if (var_A8DC.x0 == 1 || var_A708 == 1) {
        if ((var_A8DC.x3 == 1 && var_AF8E == 2 && var_A74E != 2 && var_A8DC.x4 == 0 && var_A7AD > 2000) || (var_A708 == 1 && var_A8DC.x4 == 0)) {
            if (var_A708 == 1) {
                var_A708 = 0;
                var_A733 = 1;
            }
            GpioDataRegs.GPBSET.bit.GPIO56 = 1;
            var_A732++;
            var_A8DC.x4 = 1;
            var_A729 = 0;
            var_A728 = 0;
            var_A726 = 0;
            var_A6BA = 0;
            var_A6C5 = 1800;
            var_A77F = 0;
            var_A6C9 = 2;
            var_A6F4 = 0;
            var_A6F3 = 0;
            var_A6F6 = 3;
            var_A6B0 = 0;
            var_A6B3 = 0;
            var_A6B2 = 0;
            var_A6BD = 0;
            var_A6BC = 0;
            var_A6E9 = 0;
            var_A6BE = 0;
            var_A6B9 = 0;
            var_A886 = 0;
            var_A86A = 0;
            var_A868 = 0;
            var_A6B8 = 0;
            var_A6BB = 0;
            var_A6A4 = 0;
            var_A6A7 = 0;
            var_A6A6 = 0;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm3Regs.DBCTL.bit.POLSEL = 0;
            EPwm4Regs.DBCTL.bit.POLSEL = 0;
            EPwm3Regs.AQCSFRC.bit.CSFA = 1;
            EPwm3Regs.AQCSFRC.bit.CSFB = 1;
            EPwm4Regs.AQCSFRC.bit.CSFA = 1;
            EPwm4Regs.AQCSFRC.bit.CSFB = 1;
            if (var_A776 != 2 || var_A7CF != 5) {
                sub_3F0351();
                sub_3F0379();
                EPwm5Regs.AQCSFRC.bit.CSFA = 1;
                EPwm5Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.AQCSFRC.bit.CSFA = 1;
                EPwm7Regs.AQCSFRC.bit.CSFB = 1;
                EPwm8Regs.AQCSFRC.bit.CSFA = 1;
                EPwm8Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.CMPA.half.CMPA = 1666;
                EPwm7Regs.CMPB = 0;
                EPwm5Regs.CMPA.half.CMPA = var_A7D8;
                EPwm8Regs.CMPA.half.CMPA = 1666;
                EPwm8Regs.CMPB = 0;
                EPwm5Regs.CMPB = EPwm5Regs.CMPA.half.CMPA;
            }
            if (var_A7CF != 5) {
                sub_3F03D4();
                var_A7CF = 5;
            }
            var_A73D = 0;
            if (var_A733 == 0) {
                sub_3F1140(1);
                sub_3F1158(1);
                var_A754 = 0;
                sub_3F1128(0);
                var_A751 = 0;
                var_A741 = 0;
            }
            var_A7D4 = 1;
            var_A7CE = 0;
            var_A8B2 = var_A85E;
            var_A779 = 0;
            var_A77C = 0;
            var_A74E = 2;
            var_A6DE = 0;
            var_A73E = 0;
            var_A734 = 0;
            var_A7AB = 0;
            var_A7D9 = 0;
        }
        var_AF8E = var_A8DC.x3;
    }
}
