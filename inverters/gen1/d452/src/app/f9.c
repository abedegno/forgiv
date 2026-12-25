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
unsigned int var_B0B8;
unsigned int var_B0B7 = 0;
unsigned int var_B0BA = 0;
unsigned int var_B0B5 = 0;
unsigned int var_B0B4 = 0;
unsigned int var_B0B9 = 10;
unsigned int var_B0B6 = 0;
// ebss-end


void task0(void)
{
    while (var_A838 != 127) {
        os_wait(0);
    }
    sub_3F2249(0);
    sub_3F1FEC();
    for (;;) {
        os_wait(0);
        if (var_A73D != (long)var_B0B9 || var_A7AB >= 4) {
            if (var_A73D == 1) {
                sub_3F1433();
            } else {
                sub_3F1433();
                sub_3F1498();
            }
            var_A7AB = 0;
        }
        if ((((var_A749 != (long)var_B0BA || var_A74A != (long)var_B0B6) && var_A7D4 != 1) || var_A73D != (long)var_B0B9) && var_A8DC.x4 == 0 && var_A8DC.x4 != 1) {
            sub_3F2249(0);
            sub_3EFDAE(0);
            var_A731 |= 64;
            if (var_A73D != (long)var_B0B9) {
                var_A731 |= 0x1000;
            }
            if (var_A749 != (long)var_B0BA) {
                var_A731 |= 0x2000;
            }
            if (var_A74A != (long)var_B0B6) {
                var_A731 |= 0x4000;
            }
        }
        var_B0BA = var_A749;
        var_B0B9 = var_A73D;
        var_B0B6 = var_A74A;
        var_B0B5 = var_A767;
        if (((var_A74A == 1 && var_A7D4 <= 1 && var_A73D == 1) || (var_A749 == 1 && var_A7CF != 0 && var_A7CF <= 5 && var_A7D4 <= 1) || (var_A74A == 1 && var_A7D4 == 1 && var_A73D == 0 && var_A749 == 1) || var_A8DC.x4 == 1) && (var_A7D3 == 1 || var_A7D3 == 2) && var_A7C4 == 1 && var_A755 == 1) {
            var_A743 = 1;
        } else if (var_A8DC.x4 != 1) {
            var_A743 = 0;
            sub_3F2249(0);
            sub_3EFDAE(0);
            var_A731 |= 128;
        }
        if (var_A736 != 0) {
            sub_3F2249(0);
            sub_3EFDAE(0);
        }
        switch (var_A7D4) {
        case 0:
            sub_3F211C();
            break;
        case 1:
            sub_3F2206();
            break;
        case 3:
            sub_3F2295();
            break;
        default:
            sub_3F2295();
            break;
        }
        if (var_A706 == 1) {
            var_A731 = 0;
            var_A720 = 0;
        }
    }
}

void sub_3F211C(void)
{
    if (sub_3F1E38() != 0) {
        sub_3F2249(3);
        if (sub_3F1E6A() == 0) {
            sub_3EFDAE(0);
        }
    }
    if (var_A78F != (long)var_A78E) {
        var_A78E = var_A78F;
    }
}

void sub_3F2137(void)
{
    var_A6F2 = 0;
    var_A6F1 = 0;
    var_A6FC = 0;
    var_A6FB = 0;
    var_A752 = 0;
    var_A6FD = 0;
    var_A6F8 = 0;
    var_A6F7 = 0;
    var_A6FA = 0;
    var_A6F9 = 0;
    var_A6E4 = 0;
    var_A6E3 = 0;
    var_A6E6 = 0;
}

void sub_3F215F(void)
{
    var_A6E5 = 0;
    var_A6E0 = 0;
    var_A6DF = 0;
    var_A6E2 = 0;
    var_A6E1 = 0;
    var_A6EC = 0;
    var_A6EB = 0;
    var_A6EE = 0;
    var_A6ED = 0;
    var_A6E8 = 0;
    var_A6E7 = 0;
    var_A6EA = 0;
    var_A695 = 0;
}

void sub_3F2187(void)
{
    var_A6B5 = 0;
    var_A6B4 = 0;
    var_A6B7 = 0;
    var_A6B6 = 0;
    var_A6B1 = 0;
}

void sub_3F2197(void)
{
    var_A6B0 = 0;
    var_A6B3 = 0;
    var_A6B2 = 0;
    var_A6BD = 0;
    var_A6BC = 0;
}

void sub_3F21A7(void)
{
    var_A6E9 = 0;
    var_A6BE = 0;
    var_A6B9 = 0;
    var_A886 = 0;
    var_A86A = 0;
    var_A868 = 0;
    var_A6B8 = 0;
    var_A6BB = 0;
    var_A6BA = 0;
    var_A6A5 = 0;
    var_A6A4 = 0;
    var_A6A7 = 0;
    var_A6A6 = 0;
}

void sub_3F21D0(void)
{
    sub_3F1EAE();
    var_A6DE = 1;
    var_A77B = 0;
    var_A759 = 0;
    var_ADEA = 0;
    var_ADE5 = 0;
    var_A6C7 = 0;
}

void sub_3F21E6(void)
{
    sub_3F1E72();
    var_A74D = 0;
    var_A751 = 0;
    var_A754 = 0;
    sub_3F1140(0);
    sub_3F1158(0);
}

void sub_3F21F8(void)
{
    if (var_A73D == 1 && var_A775 == 0) {
        sub_3F1E72();
    }
    sub_3F1EAE();
}

void sub_3F2206(void)
{
    if (sub_3F1E38() != 0) {
        sub_3F2249(3);
        if (sub_3F1E6A() == 0) {
            sub_3EFDAE(0);
        }
    } else if (var_A78F != (long)var_A78E) {
        var_A6DE = 1;
        var_A73E = 1;
        var_A78E = var_A78F;
    }
    if ((unsigned long)fabs((float)var_A854) > (unsigned long)(1200 * var_A85E) >> 10) {
        var_A6DE = 1;
        var_A73E = 1;
    }
}

void sub_3F2249(unsigned int a1)
{
    var_A7D4 = a1;
    sub_3F1F0B();
    sub_3F21D0();
    sub_3F21E6();
    var_A6DA = 0;
    var_A6D9 = 0;
    var_A7D5 = 1000;
    var_A8C4 = var_A85E;
    var_A8C6 = var_A8C4;
    var_A8C0 = var_A8C6;
    var_A8C2 = var_A8C0;
    var_A8CE = var_A8C2;
    var_A8C8 = var_A8CE;
    var_A8B8 = var_A8C8;
    var_A876 = var_A8B8;
    var_A878 = var_A876;
    var_A8B4 = var_A878;
    var_A6AD = 2300;
    var_A7A9 = 0;
    var_A801 = 1024;
    if (var_A7D4 == 3) {
        var_A75C = 2;
    }
}

void sub_3F2295(void)
{
    if (sub_3F1E38() == 0) {
        sub_3F2249(0);
        sub_3EFDAE(0);
    }
}

void sub_3F22A0(void)
{
    unsigned long s2;
    s2 = 0;
    while (s2 < 100000) {
        sub_3F2249(0);
        sub_3EFDAE(0);
        s2 = 1 + s2;
    }
    DINT;
    sub_3F5000();
    EINT;
    /* ?? 3F22BB SUBB SP, #2 */
}

void sub_3F22BE(void)
{
    if (var_A7D7 < var_A7DE && var_A7AE < var_A7DE && var_A79A < var_A7DE && var_A7B2 < 2000 && var_A6AC == 0) {
        if (var_B0B7 > 2) {
            sub_3F1188(1);
        } else {
            var_B0B7++;
        }
    } else {
        var_B0B7 = 0;
    }
}

void sub_3F22E5(unsigned int a1)
{
    if (var_A7CE != 0 && var_A7CE < 30) {
        var_A7CE++;
    }
    sub_3F1140(0);
    sub_3F1158(0);
    if (var_A778 == 1 && a1 >= 6) {
        a1 = 30;
    }
    switch (a1) {
    case 2:
        sub_3F1FB7(0);
        var_A751 = 1;
        return;
    case 4:
        sub_3F1FB7(0);
        var_A754 = 1;
        return;
    case 6:
        sub_3F1FB7(1);
        var_A754 = 0;
        return;
    case 28:
        sub_3F1FB7(0);
        var_A754 = 1;
        return;
    case 30:
        if (var_A778 == 0) {
            sub_3F1FB7(1);
            if (var_A6DC > var_A79A + 200) {
                sub_3F2249(0);
                sub_3EFDAE(0);
                var_A731 |= 1024;
                return;
            }
        }
        sub_3F234A();
        return;
    }
}

void sub_3F234A(void)
{
    var_A7D4 = 1;
    var_A7CE = 0;
    var_B0B4 = 0;
    var_A8B2 = var_A85E;
    var_A77D = 0;
    var_A7D0 = 1;
    if (var_A75C < 2) {
        var_A75C++;
    }
    var_A779 = 0;
    var_A77C = 0;
    sub_3F21D0();
    sub_3F1E72();
}

void sub_3F2372(unsigned int a1)
{
    if (var_A7CE != 0 && var_A7CE < 30) {
        var_A7CE++;
    }
    var_A754 = 0;
    var_A751 = 0;
    switch (a1) {
    case 2:
        sub_3F1140(1);
        return;
    case 3:
        sub_3F1158(1);
        return;
    case 4:
        if (var_A6DC > var_A79A + 200) {
            sub_3F2249(0);
            sub_3EFDAE(0);
            return;
        }
        sub_3F234A();
        var_A770 = 1900;
        var_A77C = var_A770;
        return;
    }
}
