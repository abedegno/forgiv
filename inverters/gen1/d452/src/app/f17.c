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
int var_B0D8;
int var_B0D9;
unsigned int var_B0DA;
int var_B0DB;
int var_B0DC;
unsigned long var_B0DE;
unsigned long var_B0E0;
unsigned int var_B0E2;
unsigned int var_B0E3;
// ebss-end


unsigned int sub_3F34F7(unsigned long a1, unsigned int a2)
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

void sub_3F3536(unsigned int *a1)
{
    long s2;
    long s4;
    unsigned int s1;
    s4 = 0;
    s2 = 0;
    s1 = 0;
    s4 = (long long)((long)(var_B0DB + var_B0D9) * 4032 - (long)a1->x1 * 3969);
    s2 = HI64((long long)((long)(var_B0DB + var_B0D9) * 4032 - (long)a1->x1 * 3969));
    var_B0DB = s4 >> 12;
    s4 = (unsigned long)var_B0DB * (long)var_B0DB + (unsigned long)a1->x1 * (long)a1->x1;
    s2 = 0;
    s1 = 0;
    var_B0D8 = sub_3F34F7(s4, 1);
    var_B0DC = (var_B0D8 >> 3) + (unsigned int)((unsigned long)var_B0DC * 7 >> 3);
    var_B0D9 = a1->x1;
    a1->x2 = var_B0DC;
    if (var_B0E0 < 0x1C200) {
        var_B0E0 += 1;
    } else if (var_B0DE < 0x17700) {
        var_B0DE += 1;
    } else {
        if (var_B0DC <= 1000 || var_B0DC >= 4000) {
            a1->x3 = 1;
        } else if (var_B0DC >= 2500 && var_B0DC <= 3500) {
            a1->x3 = 2;
        }
        if (a1->x4 == 1) {
            var_B0DA++;
            if (var_B0DA >= 768) {
                a1->x4 = 0;
                var_B0DA = 0;
                var_B0DE = 0;
            }
        } else {
            var_B0DA = 0;
        }
    }
}
