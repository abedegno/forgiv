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

extern void arm_page6(unsigned int);
extern void arm_page7(unsigned int);

/* 3EB673 */
void arm_page6(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D653 = loc1;
        limitu(&var_D653, 1178, 870);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D648 = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 1) {
            var_D45E = 1;
            var_D44A = var_CC40[21] & 255;
            var_D44B = var_CC40[22] & 255;
            var_D44C = var_CC40[23] & 255;
            var_D44D = var_CC40[24] & 255;
            var_D44E = var_CC40[25] & 255;
            var_D44F = var_CC40[26] & 255;
        }
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D659 = loc1;
        limitu(&var_D659, 1178, 870);
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D67B = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D684 = loc1;
        break;
    case 34:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D694 = loc1;
        limitu(&var_D694, 30000, 10);
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D67A = loc1;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 1) {
            var_D602.bit.b0 = loc1;
        }
        break;
    case 39:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 1) {
            var_D602.bit.b2 = loc1;
        }
        break;
    case 40:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 4) {
            var_D644 = loc1;
        }
        break;
    case 41:
        loc0 += var_CC40[loc2++] << 8 & 0xff00;
        loc0 += var_CC40[loc2] & 255;
        break;
    }
}

/* 3EB80F */
void arm_page7(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D680 = loc1;
        limitu(&var_D680, 30000, 10);
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (loc1 <= 2500 && var_CF90 < 4) {
            var_D6C2 = (float)loc1;
        }
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D6D2 = (float)(unsigned long)(loc1 * 10);
        limitf(&var_D6D2, 60000.0f, 10000.0f);
        var_D6D4 = 3000.0f + var_D6D2;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D280 = (float)(unsigned long)(loc1 * 100);
        limitf(&var_D280, 8000.0f, 1000.0f);
        break;
    case 16:
        loc1 = var_CC40[loc2] & 255;
        var_D707 = loc1;
        limitu(&var_D707, 100, 20);
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 > 200) {
            loc1 = 200;
        }
        var_D70A = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D704 = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 0);
        var_D6D6 = (float)loc1;
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 0);
        var_D6D8 = (float)loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D695 = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D696 = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        loc0 = loc1 & 1;
        var_D600.bit.b6 = (loc1 & 64) >> 6;
        if (var_D749 == 1 || var_D307.bit.b3 == 1 || var_D601.bit.b6 == 1) {
            loc0 = 0;
        } else {
            loc0 = 1;
        }
        DINT;
        var_D600.bit.b14 = 1;
        var_D600.bit.b9 = loc0;
        EINT;
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        var_D69B = loc1;
        break;
    case 29:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_C011 = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2] & 255;
        if (var_D747 != 0) {
            loc1 = 0;
        }
        var_D69C = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 > 100) {
            loc1 = 100;
        }
        var_D69D = loc1;
        break;
    }
}
