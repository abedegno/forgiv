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

// ebss-begin
unsigned int var_A67A;
int var_A678;
unsigned int var_A679;
unsigned int var_A67F;
unsigned int var_A67D;
unsigned int var_A67E;
unsigned int var_A67B;
unsigned int var_A67C;
// ebss-end


unsigned int sub_3EF0F4(unsigned int a1, unsigned int *a2)
{
    int s4;
    unsigned int s5;
    unsigned int s6;
    s4 = 255;
    s5 = 255;
    a1 = a1 - 1;
    while (a1 != 0) {
        a2 = a2;
        s6 = s5 ^ *XAR4++;
        s5 = s4 ^ auchCRCHi[s6];
        s4 = auchCRCLo[s6];
        a1 = a1 - 1;
    }
    return s5 | (s4 << 8);
}

void sub_3EF119(unsigned int a1, unsigned int a2)
{
    var_A940[a1++] = var_A837 & 255;
    if (var_A837 == 0) {
        var_A940[a1++] = 0;
        var_A940[a1++] = (var_A7D7 & 0xFF00) >> 8;
        var_A940[a1++] = var_A7D7 & 255;
        var_A940[a1++] = (var_A799 & 0xFF00) >> 8;
        var_A940[a1++] = var_A799 & 255;
        var_A940[a1++] = (unsigned int)(var_A88E >> 24) & 255;
        var_A940[a1++] = (var_A88E >> 16) & 255;
        var_A940[a1++] = (unsigned int)(var_A88E >> 8) & 255;
        var_A940[a1++] = var_A88E & 255;
        var_A940[a1++] = (var_A7AE & 0xFF00) >> 8;
        var_A940[a1++] = var_A7AE & 255;
        var_A940[a1++] = (var_A79E & 0xFF00) >> 8;
        var_A940[a1++] = var_A79E & 255;
        var_A940[a1++] = (var_A7D9 + 1) >> 9 & 255;
        var_A940[a1++] = (var_A7D9 + 1) >> 1 & 255;
        var_A940[a1++] = var_A73D;
        var_A940[a1++] = (var_A828 & 0xFF00) >> 8;
        var_A940[a1++] = var_A828 & 255;
        var_A940[a1++] = (var_A836 & 0xFF00) >> 8;
        var_A940[a1++] = var_A836 & 255;
        var_A940[a1++] = var_A715;
        var_A940[a1++] = (var_A7B2 & 0xFF00) >> 8;
        var_A940[a1++] = var_A7B2 & 255;
        var_A940[a1++] = (var_A79D >> 8) & 255;
        var_A940[a1++] = var_A79D & 255;
        var_A940[a1++] = (var_A79F >> 8) & 255;
        var_A940[a1++] = var_A79F & 255;
        var_A940[a1++] = (var_A71B >> 8) & 255;
        var_A940[a1++] = var_A71B & 255;
    } else if (var_A837 == 1) {
        var_A940[a1++] = (var_A782 & 0xFF00) >> 8;
        var_A940[a1++] = var_A782 & 255;
        var_A7A6 = 10000 - var_A7D5 * 10;
        var_A940[a1++] = (var_A7A6 >> 8) & 255;
        var_A940[a1++] = var_A7A6 & 255;
        var_A940[a1++] = (var_A794 & 0xFF00) >> 8;
        var_A940[a1++] = var_A794 & 255;
        var_A940[a1++] = (var_A795 & 0xFF00) >> 8;
        var_A940[a1++] = var_A795 & 255;
        var_A940[a1++] = (int)(var_A89A >> 24) & 255;
        var_A940[a1++] = (int)(var_A89A >> 16) & 255;
        var_A940[a1++] = (int)(var_A89A >> 8) & 255;
        var_A940[a1++] = var_A89A & 255;
        var_A940[a1++] = (var_A79A & 0xFF00) >> 8;
        var_A940[a1++] = var_A79A & 255;
        var_A940[a1++] = (unsigned int)((unsigned long)var_A898 >> 24) & 255;
        var_A940[a1++] = (var_A898 >> 16) & 255;
        var_A940[a1++] = (unsigned int)((unsigned long)var_A898 >> 8) & 255;
        var_A940[a1++] = var_A898 & 255;
        var_A940[a1++] = 1;
        var_A940[a1++] = 194;
        var_A940[a1++] = var_A750;
        var_A940[a1++] = (var_A7AD & 0xFF00) >> 8;
        var_A940[a1++] = var_A7AD & 255;
        var_A940[a1++] = (var_A793 & 0xFF00) >> 8;
        var_A940[a1++] = var_A793 & 255;
        var_A940[a1++] = (var_A786 & 0xFF00) >> 8;
        var_A940[a1++] = var_A786 & 255;
    } else if (var_A837 == 2) {
        var_A940[a1++] = var_A6CF;
        var_A940[a1++] = (unsigned int)(var_A894 >> 24) & 255;
        var_A940[a1++] = (var_A894 >> 16) & 255;
        var_A940[a1++] = (unsigned int)(var_A894 >> 8) & 255;
        var_A940[a1++] = var_A894 & 255;
        var_A940[a1++] = (int)(var_A85E >> 24) & 255;
        var_A940[a1++] = (int)(var_A85E >> 16) & 255;
        var_A940[a1++] = (int)(var_A85E >> 8) & 255;
        var_A940[a1++] = var_A85E & 255;
        if (var_A769 == 1 && var_A70A != 0) {
            var_A940[a1++] = (var_A712 & 0xFF00) >> 8;
            var_A940[a1++] = var_A712 & 255;
        } else {
            var_A940[a1++] = 0;
            var_A940[a1++] = 0;
        }
        var_A940[a1++] = (var_A812 & 0xFF00) >> 8;
        var_A940[a1++] = var_A812 & 255;
        var_A940[a1++] = (var_A811 & 0xFF00) >> 8;
        var_A940[a1++] = var_A811 & 255;
        var_A940[a1++] = var_A76A;
        var_A940[a1++] = (unsigned int)(var_A89E >> 24) & 255;
        var_A940[a1++] = (var_A89E >> 16) & 255;
        var_A940[a1++] = (unsigned int)(var_A89E >> 8) & 255;
        var_A940[a1++] = var_A89E & 255;
        var_A940[a1++] = (var_A70E & 0xFF00) >> 8;
        var_A940[a1++] = var_A70E & 255;
        var_A940[a1++] = (var_A72E & 0xFF00) >> 8;
        var_A940[a1++] = var_A72E & 255;
    } else if (var_A837 == 3) {
        var_A940[a1++] = (var_A817 & 0xFF00) >> 8;
        var_A940[a1++] = var_A817 & 255;
        var_A940[a1++] = (var_A810 & 0xFF00) >> 8;
        var_A940[a1++] = var_A810 & 255;
        var_A940[a1++] = (var_A813 & 0xFF00) >> 8;
        var_A940[a1++] = var_A813 & 255;
        var_A940[a1++] = (var_A816 & 0xFF00) >> 8;
        var_A940[a1++] = var_A816 & 255;
        var_A940[a1++] = (var_A814 & 0xFF00) >> 8;
        var_A940[a1++] = var_A814 & 255;
        var_A940[a1++] = (var_A7F0 >> 8) & 255;
        var_A940[a1++] = var_A7F0 & 255;
        var_A940[a1++] = var_A77D & 255;
        var_A940[a1++] = (unsigned int)((unsigned long)fabs((float)var_A7EA) >> 8) & 255;
        var_A940[a1++] = (unsigned int)(unsigned long)fabs((float)var_A7EA) & 255;
        var_A940[a1++] = (version & 0xFF00) >> 8;
        var_A940[a1++] = version & 255;
        var_A940[a1++] = var_A745 & 255;
        var_A940[a1++] = var_A775 & 255;
        var_A940[a1++] = var_A8E2[0] & 255;
        var_A940[a1++] = var_A8E2[1] & 255;
        var_A940[a1++] = var_A8E2[2] & 255;
        var_A940[a1++] = var_A8E2[3] & 255;
        var_A940[a1++] = var_A8E2[4] & 255;
        var_A940[a1++] = var_A8E2[5] & 255;
        var_A940[a1++] = var_A8E2[6] & 255;
        var_A940[a1++] = var_A8E2[7] & 255;
        var_A940[a1++] = var_A8E2[8] & 255;
        var_A940[a1++] = var_A8E2[9] & 255;
    } else if (var_A837 == 4) {
        if (var_A82C == 5) {
            var_A834 = 0;
        }
        if (var_A82C == 3 || var_A82C == 4) {
            var_A834 = 0;
        }
        var_A940[a1++] = var_A834 & 255;
        var_A940[a1++] = var_A835 & 255;
        var_A940[a1++] = (var_A842 & 0xFF00) >> 8;
        var_A940[a1++] = var_A842 & 255;
        var_A940[a1++] = (var_A83B & 0xFF00) >> 8;
        var_A940[a1++] = var_A83B & 255;
        var_A940[a1++] = (var_A83D & 0xFF00) >> 8;
        var_A940[a1++] = var_A83D & 255;
        var_A940[a1++] = var_A82C & 255;
        var_A940[a1++] = (var_A82B & 0xFF00) >> 8;
        var_A940[a1++] = var_A82B & 255;
        var_A940[a1++] = (var_A83A & 0xFF00) >> 8;
        var_A940[a1++] = var_A83A & 255;
        var_A940[a1++] = (var_A82D & 0xFF00) >> 8;
        var_A940[a1++] = var_A82D & 255;
        if (var_A739 == 1) {
            var_A940[a1++] = var_A739;
            var_A73C = 1;
        } else {
            var_A73C = 0;
            var_A940[a1++] = 0;
        }
        var_A940[a1++] = (var_A767 & 0xFF00) >> 8;
        var_A940[a1++] = var_A767 & 255;
    } else if (var_A837 == 5) {
        var_A940[a1++] = var_AC1F;
        if (var_AC1F == 1) {
            var_A940[a1++] = var_A678;
            if (var_A678 <= 4) {
                var_A679 = 0;
                while (var_A679 <= 19) {
                    var_A940[a1++] = var_AB42[var_A679 + var_A678 * 20];
                    var_A679++;
                }
                var_A678++;
                if (var_A678 > 4) {
                    var_A678 = 0;
                    var_AC1F = 0;
                }
            }
        }
    }
}

void sub_3EF5D9(void)
{
    if (var_A78C == 0) {
        var_A750 = 1;
        switch (var_A7D2) {
        case 36:
            var_A825 = 5800;
            var_A6CE = 5500;
            var_A6C8 = 1100;
            var_A6CD = 1714;
            var_A85E = 36000;
            var_A8CA = 36000;
            var_A7E4 = 0;
            goto L_3EF678;
        case 46:
            var_A825 = 5800;
            var_A6CE = 5500;
            var_A6C8 = 1100;
            var_A6CD = 2190;
            var_A85E = 46000;
            var_A8CA = 46000;
            var_A7E4 = 0;
            goto L_3EF678;
        case 50:
            var_A825 = 5800;
            var_A6CE = 5500;
            var_A6C8 = 1100;
            var_A6CD = 2381;
            var_A85E = 50000;
            var_A8CA = 50000;
            var_A7E4 = 0;
            goto L_3EF678;
        default:
            var_A825 = 5800;
            var_A6CE = 5500;
            var_A6C8 = 1100;
            var_A6CD = 1714;
            var_A85E = 36000;
            var_A8CA = 36000;
            var_A7E4 = 0;
            goto L_3EF678;
        }
    }
    var_A825 = 5000;
    var_A6CE = 4500;
    var_A6C8 = 1;
    var_A6CD = 1;
    var_A85E = 1;
    var_A8CA = 1;
    var_A7E4 = 1;
    L_3EF678:;
    var_A7DF = 1200;
    var_A7DE = 1000;
    sub_3F1F0B();
    var_A874 = 0;
    var_A74C = 0;
    sub_3F2249(0);
    sub_3EFDAE(0);
    sub_3F0465();
    var_A7A8 = 20;
    var_A7B1 = 0;
    if (var_A7E7 == 4) {
        var_A75C = 2;
    } else {
        var_A75C = 0;
    }
}

void sub_3EF6A6(unsigned int a1)
{
    unsigned int s2;
    s2 = 0;
    if (var_A980[a1] == 0) {
        a1++;
        var_A7E7 = var_A980[a1];
        a1++;
        var_A7D2 = var_A980[a1];
        a1++;
        var_A7E3 = (var_A980[a1 + 1] + (var_A980[a1] << 8)) << 1;
        a1 += 2;
        var_A839 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A797 = var_A980[a1];
        a1++;
        var_A7D1 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7C3 = var_A980[a1];
        a1++;
        var_A7C6 = var_A980[a1];
        a1++;
        var_A7C1 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A6F5 = var_A980[a1];
        a1++;
        var_A74B = var_A980[a1];
        a1++;
        var_A746 = var_A980[a1];
        a1++;
        if (var_A73D == 0) {
            var_A74B = 0;
            var_A746 = 0;
        }
        var_A76E = var_A980[a1];
        a1++;
        var_A7C4 = var_A980[a1];
        a1++;
        var_A7D3 = var_A980[a1];
        var_A7D3 = 1;
        a1++;
        var_A787 = var_A980[a1];
        var_A78A = var_A787;
        a1++;
        var_A78F = var_A980[a1];
        a1++;
        var_A7E2 = (var_A980[a1 + 1] + (var_A980[a1] << 8)) << 1;
        a1 += 2;
        var_A7BC = var_A980[a1];
        a1++;
        var_A7DA = var_A980[a1];
        a1++;
        a1++;
        var_A769 = var_A980[a1];
        a1++;
        var_A76C = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        if (var_A769 == 1 && var_A70A != 0 && var_A71C >= 5) {
            var_A76C = var_A712;
        }
        var_A818 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A81B = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A81A = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A838 |= 1;
    } else if (var_A980[a1] == 1) {
        a1++;
        var_A8A4 = ACC{(long)(var_A980[a1 + 1] + (var_A980[a1] << 8)) << 16 >> 16:(var_A980[a1 + 1] + (var_A980[a1] << 8)) << 16 & 0} + (var_A980[a1 + 3] + (var_A980[a1 + 2] << 8));
        a1 += 4;
        var_A748 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A772 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        var_A771 = (unsigned long)var_A772 * 96 / 100;
        a1 += 2;
        var_A773 = var_A772;
        if (var_A700 != 0) {
            var_A772 = (unsigned long)var_A772 * 105 / 100;
            var_A748 = (unsigned long)var_A748 * 86 / 100;
        }
        var_A824 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A827 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A826 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A821 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A820 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A823 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A822 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80D = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A78B = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A790 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80C = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80F = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80E = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        if (var_A834 == 0) {
            var_A834 = var_A980[a1];
            a1++;
        } else {
            a1++;
        }
        var_A838 |= 2;
    } else if (var_A980[a1] == 2) {
        a1++;
        var_A809 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A808 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80B = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A80A = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A815 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A78D = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A796 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7D6 = var_A980[a1];
        a1++;
        var_A7F7 = var_A980[a1];
        a1++;
        var_A7BD = var_A980[a1];
        a1++;
        var_A7C9 = var_A980[a1];
        a1++;
        var_A7BB = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7BF = var_A980[a1];
        a1++;
        var_A7BE = var_A980[a1];
        a1++;
        var_A7B5 = var_A980[a1];
        a1++;
        var_A7B3 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B8 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A744 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B0 = var_A980[a1];
        a1++;
        var_A700 = var_A980[a1];
        if (var_A769 == 0) {
            var_A700 = 0;
        }
        if (var_A700 != 0 && var_A67D == 0) {
            sub_3F0465();
        }
        var_A67D = var_A700;
        a1++;
        var_A67F = var_A980[a1];
        a1++;
        var_A838 |= 4;
    } else if (var_A980[a1] == 3) {
        a1++;
        var_A7C5 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7CD = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7C2 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7C8 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7CB = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7C7 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7CA = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7CC = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B7 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B6 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B9 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7B4 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7F6 = var_A980[a1];
        a1++;
        a1 += 2;
        var_A6FE = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        if (var_A6FE < -32768) {
            var_A6FE = 0x8000;
        } else if (var_A6FE > -16384) {
            var_A6FE = 0xC000;
        }
        var_A67F = var_A980[a1];
        a1++;
        var_A72A = var_A980[a1];
        a1++;
        var_A838 |= 8;
    } else if (var_A980[a1] == 4) {
        a1++;
        var_A67F = var_A980[a1];
        a1++;
        var_A7AC = var_A980[a1];
        a1++;
        var_A7F1 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7F5 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7F4 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A778 = var_A980[a1];
        a1++;
        var_A70A = var_A980[a1];
        a1++;
        var_A706 = var_A980[a1];
        a1++;
        var_A70D = var_A980[a1];
        a1++;
        var_A70C = var_A980[a1];
        a1++;
        var_A707 = var_A980[a1];
        a1++;
        var_A6AB = var_A980[a1];
        a1++;
        var_A709 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A8DC.x0 = var_A980[a1];
        a1++;
        var_A736 = var_A980[a1];
        a1++;
        var_A723 = var_A980[a1];
        a1++;
        var_A721 = var_A980[a1];
        a1++;
        var_A72D = var_A980[a1];
        a1++;
        var_A838 |= 16;
    } else if (var_A980[a1] == 5) {
        a1++;
        var_A831 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A832 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A830 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A82E = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A82F = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A841 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A840 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A83F = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7FD = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7FC = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7FF = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7FE = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A67F = var_A980[a1];
        a1++;
        var_A72B = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A838 |= 32;
    } else if (var_A980[a1] == 6) {
        a1++;
        var_A7F9 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A7F8 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A805 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A804 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A807 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        var_A806 = var_A980[a1 + 1] + (var_A980[a1] << 8);
        a1 += 2;
        s2 = var_A980[a1];
        a1++;
        if (s2 == 1) {
            var_AC0A.x20 = 1;
            var_AC0A.x0 = var_A980[a1];
            a1++;
            var_AC0A.x1 = var_A980[a1];
            a1++;
            var_AC0A.x2 = var_A980[a1];
            a1++;
            var_AC0A.x3 = var_A980[a1];
            a1++;
            var_AC0A.x4 = var_A980[a1];
            a1++;
            var_AC0A.x5 = var_A980[a1];
            a1++;
        }
        var_A838 |= 64;
    }
}

void task5(void)
{
    unsigned int s1;
    unsigned int s2;
    unsigned int s3;
    unsigned int s4;
    s4 = 0;
    for (;;) {
        s1 = os_wait(0);
        if (var_A73C == 1) {
            os_tcb[5].count = 0;
            os_tcb[5].period = 60;
        } else {
            s3 = 0;
            if (s3 < 45) {
                do {
                    var_A940[s3] = 0;
                    s3++;
                } while (s3 < 45);
            }
            if (SciaRegs.SCIHBAUD != 2) {
                var_A940[0] = 68;
                var_A940[1] = var_A7D4;
                var_A940[2] = var_A7CF;
                var_A940[3] = (unsigned int)(var_A874 >> 24) & 255;
                var_A940[4] = (var_A874 >> 16) & 255;
                var_A940[5] = (unsigned int)(var_A874 >> 8) & 255;
                var_A940[6] = var_A874 & 255;
                s4 = (var_A74C & 255) | (var_A768 << 8);
                var_A940[7] = (s4 >> 8) & 255;
                var_A940[8] = s4 & 255;
                var_A940[9] = var_A751;
                var_A701 = *var_A6FE;
                var_A940[10] = (var_A701 >> 8) & 255;
                var_A940[11] = var_A701 & 255;
                sub_3EF119(12, var_A837);
                var_A837++;
                if (var_A837 > 5) {
                    if (var_A834 == 0) {
                        var_A837 = 0;
                    } else if (var_A837 > 5) {
                        var_A837 = 0;
                    }
                }
                s2 = sub_3EF0F4(43, 43328);
                var_A940[43] = s2 >> 8;
                var_A940[44] = s2 & 255;
                var_A7A2 = 0;
                SciaRegs.SCICTL2.bit.TXINTENA = 1;
                SciaRegs.SCITXBUF = var_A940[var_A7A2];
                var_A7A2++;
            }
            os_tcb[5].count = 0;
            os_tcb[5].period = 60;
        }
    }
}

void task4(void)
{
    unsigned int s1;
    unsigned int s2;
    unsigned int s3;
    unsigned int s4;
    unsigned int s5;
    s5 = 0;
    ring_reset(0, 45);
    for (;;) {
        s1 = os_wait(0);
        if (var_A73C == 1) {
            sub_3F1E1B(0x200000);
        } else {
            if ((s1 & 8)) {
                goto L_3EFCA1;
                do {
                    if (var_A7A5 == 0) {
                        if (s3 == 67) {
                            var_A980[0] = s3;
                            if (var_A7A5 < 200) {
                                var_A7A5++;
                            } else {
                                var_A7A5 = 0;
                            }
                        }
                    } else if (var_A7A5 < 45) {
                        var_A980[var_A7A5] = s3;
                        var_A7A5++;
                    }
                    L_3EFCA1:;
                    s2 = ring_read(0, &s3);
                } while (s2 == 0);
                s4 = var_A980[44] + (var_A980[43] << 8);
                if (s4 == (long)sub_3EF0F4(43, 43392)) {
                    if (var_A67C != (long)s4) {
                        var_A67C = s4;
                        if (var_A980[1] == 4) {
                            sub_3F22A0();
                        }
                        var_A874 = ACC{var_A874 >> 16:(unsigned int)var_A874 & 61503} + (var_A980[2] << 4);
                        if (sub_3F1E38() != 0) {
                            sub_3F2249(3);
                            if (sub_3F1E6A() == 0) {
                                sub_3EFDAE(0);
                            }
                        }
                        var_A846 = ACC{(long)(var_A980[4] + (var_A980[3] << 8)) << 16 >> 16:(var_A980[4] + (var_A980[3] << 8)) << 16 & 0} + (var_A980[6] + (var_A980[5] << 8));
                        if (var_A721 == 1 && var_A72A == 1) {
                            sub_3F2249(0);
                            sub_3EFDAE(0);
                        }
                        if (var_A76E == 1 && var_A73D == 1 && var_A7D4 == 1) {
                            if (var_A67A != (long)var_A67F) {
                                var_A77A = 1;
                            }
                        } else {
                            var_A77A = 0;
                        }
                        if (var_A73D == 1 && var_A7D4 == 1) {
                            if (var_A67A != (long)var_A67F) {
                                var_A76F = 1;
                            }
                        } else {
                            var_A76F = 0;
                        }
                        if (var_A73D == 1 && var_A7D4 == 1 && var_A76E == 0) {
                            if (var_A67A != (long)var_A67F) {
                                var_A71E = 1;
                            }
                        } else {
                            var_A71E = 0;
                        }
                        var_A67A = var_A67F;
                        sub_3EF6A6(7);
                        if (var_A67E == 0 && var_A838 == 127) {
                            sub_3EF5D9();
                            var_A67E = 1;
                        }
                    } else {
                        ring_reset(0, 45);
                    }
                    var_A67B = 100;
                    if (sub_3F1E2B(0x200000) != 0) {
                        s5++;
                        if (s5 > 5) {
                            s5 = 0;
                            sub_3F1E1B(0x200000);
                        }
                    }
                }
                var_A7A5 = 0;
            } else {
                var_A67B++;
                if (var_A67B > 152) {
                    var_A67B = 100;
                    ring_reset(0, 45);
                    sub_3F1DF8(0x200000);
                    var_A7A5 = 0;
                }
            }
            os_tcb[4].events &= 65527;
            os_tcb[4].count = 0;
            os_tcb[4].period = 200;
        }
    }
}
