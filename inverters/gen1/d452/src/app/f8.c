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
unsigned int var_B0C0;
unsigned int var_B0C1;
unsigned long var_B0C2[3];
unsigned long var_B0C8[3];
unsigned int var_B0CE[10];
// ebss-end


unsigned long sub_3F1B0E(long a1, long sa4, long sa6, long sa8, long sa10, long sa12, long sa14, long sa16, long sa18, long sa20, long sa22, long sa24, long sa26)
{
    long s4;
    s4 = 0;
    s4 = a1;
    if (sa4 < s4) {
        s4 = sa4;
    }
    if (sa6 < s4) {
        s4 = sa6;
    }
    if (sa8 < s4) {
        s4 = sa8;
    }
    if (sa10 < s4) {
        s4 = sa10;
    }
    if (sa12 < s4) {
        s4 = sa12;
    }
    if (sa14 < s4) {
        s4 = sa14;
    }
    if (sa16 < s4) {
        s4 = sa16;
    }
    if (sa18 < s4) {
        s4 = sa18;
    }
    if (sa20 < s4) {
        s4 = sa20;
    }
    if (sa22 < s4) {
        s4 = sa22;
    }
    if (sa24 < s4) {
        s4 = sa24;
    }
    if (sa26 < s4) {
        s4 = sa26;
    }
    return s4;
}

int sub_3F1B46(int a1, int a2, int a3)
{
    if (a1 >= a2 && a1 >= a3) {
        return a1;
    } else if (a2 >= a1 && a2 >= a3) {
        return a2;
    } else {
        return a3;
    }
}

unsigned long sub_3F1B5D(unsigned long a1, unsigned long sa4, unsigned long sa6)
{
    if ((a1 >= sa4 && a1 <= sa6) || (a1 <= sa4 && a1 >= sa6)) {
        return a1;
    } else if ((sa4 >= a1 && sa4 <= sa6) || (sa4 <= a1 && sa4 >= sa6)) {
        return sa4;
    } else {
        return sa6;
    }
}

unsigned int sub_3F1B7E(int a1, unsigned int a2, int a3)
{
    int s4;
    s4 = 0;
    s4 = a2;
    if (s4 < a1) {
        s4 = a1;
    }
    if (s4 > a3) {
        s4 = a3;
    }
    return s4;
}

unsigned int sub_3F1B90(unsigned int a1)
{
    if (a1 >= 512) {
        /* RETVAL a1 */
        if (a1 <= 1536) {
        }
    }
    return 1024;
}

unsigned int sub_3F1B9D(long a1, int a2, unsigned int a3)
{
    unsigned int s7;
    s7 = 0;
    s7 = ((unsigned long)a2 * a3 + a1 >> 9 >> 22) + ((long)a2 * a3 + a1) >> 10;
    return s7;
}

unsigned long sub_3F1BB0(long a1, unsigned int a2, long sa4)
{
    long s6;
    s6 = 0;
    s6 = (((unsigned long)a2 * a1 >> 9 >> 22) + (long)a2 * a1 >> 10) + sa4;
    return s6;
}

void sub_3F1BC5(void)
{
    var_B0C0++;
    if (var_B0C0 >= 3) {
        var_B0C0 = 0;
    }
    var_B0C2[var_B0C0] = var_A8BC;
    var_A8A8 = sub_3F1B5D(var_B0C2[0], var_B0C2[1], var_B0C2[2]);
    if (var_A8A8 == 0) {
        var_A794 = 0;
    } else {
        var_A794 = (unsigned long long)var_A801 * 9000000000LL / (unsigned long long)var_A8A8 >> 10;
    }
    if (var_A794 < 3800) {
        var_A794 = 0;
    }
    var_A8BC = 2432432;
}

void sub_3F1C12(void)
{
    var_B0C1++;
    if (var_B0C1 >= 3) {
        var_B0C1 = 0;
    }
    var_B0C8[var_B0C1] = var_A8BE;
    var_A8A6 = sub_3F1B5D(var_B0C8[0], var_B0C8[1], var_B0C8[2]);
    if (var_A8A6 == 0) {
        var_A786 = 0;
    } else {
        var_A786 = (unsigned long long)var_A801 * 9000000000LL / (unsigned long long)var_A8A6 >> 10;
    }
    if (var_A786 < 3800) {
        var_A786 = 0;
    }
    var_A8BE = 2432432;
}

void sub_3F1C5F(void)
{
    unsigned int s5;
    unsigned int s6;
    unsigned int s7;
    s5 = 0;
    s6 = 0;
    s7 = 0;
    s5 = 9;
    if (s5 != 0) {
        do {
            var_B0CE[s5] = var_B0CE[s5 - 1];
            s5--;
        } while (s5 != 0);
    }
    var_B0CE[s5] = (unsigned long long)var_A801 * 9000000000LL / (long long)var_A8BC >> 10;
    if (var_A7D4 == 1 && var_A73D == 1) {
        if (var_A6AA < 250) {
            var_A6AA++;
        } else if (var_A6A9 != 1) {
            s6 = var_B0CE[0];
            s7 = s6;
            s5 = 0;
            while (s5 < 10) {
                if (s6 < var_B0CE[s5]) {
                    s6 = var_B0CE[s5];
                }
                s5++;
            }
            s5 = 0;
            while (s5 < 10) {
                if (s7 > var_B0CE[s5]) {
                    s7 = var_B0CE[s5];
                }
                s5++;
            }
            if ((unsigned long)fabs((float)(long)(s6 - s7)) > 12 && var_A6A8 == 0) {
                var_A6A9 = 1;
            }
        }
    }
}

unsigned int sub_3F1CF1(unsigned long a1, unsigned int a2)
{
    unsigned long s4;
    unsigned int s6;
    if (a1 == 0 || a2 == 0) {
        return 0;
    } else {
        a1 = a1 / a2;
        if (a1 <= 0x400000) {
            s4 = (a1 >> 10) + 63;
        } else if (a1 <= 0x8000000) {
            s4 = (a1 >> 12) + 255;
        } else {
            s4 = (a1 >> 14) + 1023;
        }
        s6 = 0;
        if (s6 < 5) {
            do {
                s4 = (a1 / s4 + s4) >> 1;
                s6++;
            } while (s6 < 5);
        }
        return s4;
    }
}

unsigned int sub_3F1D30(unsigned int a1)
{
    long s6;
    long s8;
    long s10;
    unsigned int s1;
    unsigned int s12;
    s8 = P?;
    s6 = ACC{?:?};
    s1 = 0;
    if ((int)s6 == 0 || a1 == 0) {
        return 0;
    } else {
        s8 = s8 / (unsigned long long)(long)a1;
        s6 = HI64(s8 / (unsigned long long)(long)a1);
        s1 = 0;
        if ((int)s6 <= 0) {
            s10 = (s8 >> 10) + 63;
        } else {
            s1 = 0;
            if ((int)s6 <= 0) {
                s10 = (s8 >> 12) + 255;
            } else {
                s10 = (s8 >> 14) + 1023;
            }
        }
        s12 = 0;
        while (s12 < 5) {
            s10 = (unsigned long long)(s8 / (unsigned long long)s10) + s10 >> 1;
            s12++;
        }
        return s10;
    }
}

unsigned int sub_3F1D94(unsigned long a1, unsigned int a2)
{
    if (a2 == 0) {
        return 0;
    } else {
        return (unsigned int)(a1 / a2);
    }
}

unsigned int sub_3F1DA4(long a1, unsigned int a2)
{
    if (a2 == 0) {
        return 0;
    } else {
        return (int)(a1 / (long)a2);
    }
}

unsigned int sub_3F1DB2(unsigned int a1, unsigned int a2, unsigned int a3)
{
    long s2;
    s2 = (long)a1;
    s2 = (long)(unsigned int)((unsigned long)a3 * s2 >> 13);
    a1 = (unsigned long)a2 * s2 / 1000;
    return a1;
}

long sub_3F1DCE(long a1, unsigned int a2, unsigned int a3, unsigned int sa3)
{
    long s4;
    s4 = 0;
    if (a2 == 0 || a1 <= 0) {
        return 0;
    } else {
        s4 = a1;
        s4 = (unsigned long)s4 / a2;
        s4 = (unsigned long)sa3 * s4 >> 13;
        s4 = (unsigned long)a3 * s4 / 10000;
        return s4;
    }
}

void sub_3F1DF8(long a1)
{
    DINT;
    var_A874 |= a1;
    sub_3F2249(3);
    if (sub_3F1E6A() == 0) {
        sub_3EFDAE(0);
    }
    var_A74F = 0;
    var_A75A = 0;
    var_A74E = 0;
    var_A731 |= 2;
    EINT;
}

void sub_3F1E1B(long a1)
{
    DINT;
    if ((var_A706 & 1) == 0) {
        var_A874 &= ~a1;
    }
    EINT;
    /* ?? 3F1E28 SUBB SP, #2 */
}

unsigned int sub_3F1E2B(long a1)
{
    if ((var_A874 & a1) != 0) {
        return 1;
    } else {
        return 0;
    }
}

unsigned int sub_3F1E38(void)
{
    if (var_A874 == 0) {
        return 0;
    } else {
        return 1;
    }
}

void sub_3F1E40(long a1)
{
    DINT;
    var_A74C |= a1;
    sub_3EFDAE(6);
    EINT;
}

void sub_3F1E4F(long a1)
{
    DINT;
    if ((var_A706 & 1) == 0) {
        var_A74C &= ~a1;
    }
    EINT;
    /* ?? 3F1E5C SUBB SP, #2 */
}

unsigned int sub_3F1E5F(long a1)
{
    if ((a1 & (long)var_A74C) != 0) {
        return 1;
    } else {
        return 0;
    }
}

unsigned int sub_3F1E6A(void)
{
    if (var_A74C == 0) {
        return 0;
    } else {
        return 1;
    }
}

void sub_3F1E72(void)
{
    var_A6BA = 0;
    var_A6C5 = 200;
    var_A77F = 0;
    var_A6C9 = 0;
    var_A6F4 = 0;
    var_A6F3 = 0;
    var_A6F6 = 0;
    var_A74E = 0;
    sub_3F2187();
    sub_3F2197();
    sub_3F21A7();
}

void sub_3F1E92(void)
{
    var_A6E4 = 0;
    var_A6E3 = 0;
    EPwm1Regs.CMPA.half.CMPA = var_A7D8 << 1;
}

void sub_3F1EA0(void)
{
    var_A6E7 = 0;
    var_A6EA = 0;
    EPwm1Regs.CMPB = var_A7D8 << 1;
}

void sub_3F1EAE(void)
{
    var_A6E4 = 0;
    var_A6E3 = 0;
    var_A6E7 = 0;
    var_A6EA = 0;
    var_ADF8 = 0;
    var_A74F = 0;
    sub_3EE3BD();
    var_ADF6 = 0;
    var_A75A = 0;
    sub_3EE3C6();
    sub_3F2137();
    sub_3F215F();
    var_A753 = 0;
    var_A6C0 = 0;
    var_A6BF = 0;
    EPwm1Regs.CMPB = var_A7D8 << 1;
    EPwm1Regs.CMPA.half.CMPA = var_A7D8 << 1;
}

void sub_3F1EE8(void)
{
    var_A741 = 0;
    sub_3F1128(0);
}

void sub_3F1EEF(void)
{
    if ((var_A753 == 1 && var_A74A == 1) || var_A74A == 0) {
        if (var_A741 < 10) {
            var_A741++;
            sub_3F1128(1);
        }
    } else {
        sub_3F1128(1);
    }
}

void sub_3F1F0B(void)
{
    var_A7CE = 0;
    var_A754 = 0;
    var_A751 = 0;
    if (var_A7D0 == 1) {
        var_A7D9 = var_A7E2;
        if (var_A6F0 >= 3) {
            var_A7D9 = 1200;
        }
    } else {
        var_A7D9 = var_A7E3;
    }
    if (var_A73D == 0 && var_A745 == 0) {
        var_A7D9 = 2;
    }
    if (var_A7D9 < 2) {
        var_A7D9 = 2;
    }
}

void sub_3F1F43(unsigned int a1, int a2, unsigned int *a3)
{
    unsigned long s4;
    unsigned int s15;
    int s16;
    int s17;
    s15 = 0;
    s16 = 0;
    if (a1 == 0 || (a1 != 0 && a2 < -6)) {
        *a3 = 48;
        s15 = 1;
    } else {
        s4 = (long)a1;
        s17 = 0;
        while (s17 < a2) {
            if (s4 <= 9999999) {
                s4 = (s4 << 1) + (s4 << 3);
            } else {
                s4 = 0x5F5E0FF;
            }
            s17++;
        }
        while (s4 != 0) {
            L_3F1F72:;
            s17 = s4 % 10;
            s4 = s4 / 10;
            s12[s16] = s17 + 48;
            s16++;
            a2++;
            if (a2 == 0) {
                s12[s16] = 46;
                s16++;
                if (s4 == 0) {
                    s12[s16] = 48;
                    s16++;
                }
            }
        }
        if (a2 < 0) {
            goto L_3F1F72;
        }
        s15 = 0;
        s16--;
        if (s16 >= 0) {
            do {
                a3[s15] = s12[s16];
                s15++;
                s16--;
            } while (s16 >= 0);
        }
    }
}

void sub_3F1FB7(unsigned int a1)
{
    if ((var_A7D1 & 8)) {
        sub_3F1E1B(0x20000);
    } else if ((var_A792 < 1600 && a1 == 1) || (var_A792 > 1600 && a1 == 0) || var_A793 < 1000) {
        var_B0B4++;
        if (var_B0B4 >= 5) {
            sub_3F1DF8(0x20000);
        } else {
            sub_3F2249(0);
            sub_3EFDAE(0);
            var_A731 |= 512;
        }
    }
}

void sub_3F1FEC(void)
{
    var_A8DC.x5 = 0;
    var_A8DC.x1 = 0;
    var_A8DC.x2 = 0;
    var_A8DC.x3 = 0;
    var_A8DC.x0 = 0;
    var_A8DC.x4 = 0;
}
