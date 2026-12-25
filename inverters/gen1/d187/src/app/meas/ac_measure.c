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

/* ebss-begin */
int var_D187 = 0;
int var_D188 = 0;
unsigned int var_D18B = 0;
unsigned int var_D18C;
unsigned int var_D189;
unsigned int var_D183 = 0;
unsigned int var_D181 = 0;
unsigned int var_D182 = 0;
unsigned int var_D180 = 0;
unsigned int var_D186 = 0;
unsigned int var_D18A = 0;
unsigned int var_D184 = 0;
unsigned int var_D185 = 0;
unsigned int var_D196 = 0;
unsigned int var_D197 = 0;
unsigned int var_D194 = 0;
unsigned int var_D195 = 0;
unsigned int var_D19A = 0;
unsigned int var_D19B;
unsigned int var_D198 = 0;
unsigned int var_D18F = 0;
unsigned int var_D190 = 0;
unsigned int var_D192 = 0;
unsigned int var_D191 = 0;
unsigned int var_D199 = 0;
unsigned int var_D193 = 0;
unsigned int var_D18E = 0;
unsigned int var_D18D = 0;
float var_D19C = 0;
float var_D19E = 0;
unsigned long var_D1A2 = 0;
float var_D1A0 = 0;
unsigned long var_D1AE = 0;
unsigned long var_D1AC;
float var_D1AA = 0;
float var_D1B0 = 2300.0f;
unsigned long var_D1A6 = 0;
float var_D1A4 = 0;
float var_D1A8 = 0;
unsigned long var_D1B2[3] = {1200000, 1200000, 1200000};
/* ebss-end */

extern void arm_power_check(void);
extern void bus_voltage_ref_update(void);
extern void clear_d264(void);
extern void clear_d266(void);
extern void clear_d272(void);
extern void current2_rms(void);
extern void dc_component_calc(void);
extern void eps_current_rms(void);
extern void eps_dc_offset_trim(void);
extern void eps_output_check(void);
extern void eps_power_calc(void);
extern void eps_voltage_control(void);
extern void eps_voltage_rms(void);
extern void grid_current_rms(void);
extern void grid_freq_detect(unsigned int);
extern void grid_freq_measure(void);
extern void grid_freq_setup(unsigned int);
extern void grid_loss_watchdog(unsigned int);
extern void grid_loss_watchdog_kick(void);
extern void grid_power_filter(void);
extern void grid_power_limit_pi(void);
extern void grid_power_pf_calc(void);
extern void grid_voltage_rms(void);
extern void init_ac_meas(void);
extern void inv_voltage_rms(void);
extern float pi_step(void *);
extern void relay_test_check(void);
extern void select_state(void);

/* 3EDD9D */
void task1_ac_measure(void)
{
    unsigned long loc0;
    init_ac_meas();
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x2) {
            if (var_D221 != 0) {
                var_D200 = 1.0f / (float)var_D221;
            }
            grid_voltage_rms();
            grid_freq_measure();
            clear_d266();
            clear_d264();
            inv_voltage_rms();
            grid_current_rms();
            dc_component_calc();
            current2_rms();
            grid_power_pf_calc();
            grid_power_limit_pi();
            grid_freq_detect(var_D19B);
            grid_loss_watchdog_kick();
        }
        if (loc0 & 0x4) {
            if (var_D220 != 0) {
                var_D202 = 1.0f / (float)var_D220;
            }
            eps_voltage_rms();
            eps_current_rms();
            clear_d272();
            eps_power_calc();
            eps_voltage_control();
        }
        if (loc0 & 0x1) {
            grid_power_filter();
            eps_dc_offset_trim();
            bus_voltage_ref_update();
            relay_test_check();
            eps_output_check();
            arm_power_check();
            grid_loss_watchdog(2);
            select_state();
        }
    }
}

/* 3EDDFD */
void arm_power_check(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (var_D70E == 1) {
        loc2 = var_D6C0 * 0.9f;
        loc0 = var_D6C0 * 1.5f;
    } else {
        loc2 = var_D6C0 * 1.1f;
        loc0 = var_D6C0 * 1.5f;
    }
    if (var_CF90 != 7 && var_CF90 != 8) {
        if (var_D294 > loc0) {
            var_CF99.bit.b7 = 1;
            var_D187++;
            var_D188++;
            if (var_D188 >= 25) {
                var_D188 = 0;
                var_C032 = 1;
                var_D90E.bit.b3 = 1;
            }
        } else if (var_D294 > loc2) {
            var_CF99.bit.b7 = 1;
            var_D188 = 0;
            var_D187++;
            if (var_D187 >= 500) {
                var_D187 = 0;
                var_C032 = 1;
                var_D90E.bit.b3 = 1;
            }
        } else {
            var_D187--;
            var_D188--;
            if (var_D187 < 0) {
                var_D187 = 0;
            }
            if (var_D188 < 0) {
                var_D188 = 0;
            }
        }
        if (var_C032 == 1) {
            var_D1AE += 1;
            if (var_D1AE > 1500) {
                if (var_D196 < 2) {
                    var_D196++;
                    var_D1AE = 0;
                    var_C032 = 0;
                    var_D90E.bit.b3 = 0;
                } else if (var_D1AE > 180000) {
                    var_D196 = 0;
                    var_D1AE = 0;
                    var_C032 = 0;
                    var_D90E.bit.b3 = 0;
                }
            }
        }
    } else {
        if (0 == var_CF8F.bit.b3) {
            var_D196 = 0;
            var_D1AE = 0;
        }
        var_D90E.bit.b3 = 0;
    }
}

/* 3EDEB8 */
void select_state(void)
{
    if (var_D72B == 4) {
        var_D72A = var_D72B;
    } else if (var_D70D == 0 || var_D70C != 0 || var_D744 != 0) {
        var_D72A = 0;
    } else if (var_CF97.byte.lo == 0 && 0 == var_CF97.byte.hi && var_CF98.byte.lo == 0 && 0 == var_CF98.byte.hi) {
        if (var_D74A == 1 && var_CF96.byte.lo == 0 && 0 == var_CF96.byte.hi) {
            var_D72A = 7;
        } else if (0 == var_CF92.byte.hi && var_CF93.byte.lo == 0 && 0 == var_CF93.byte.hi && var_CF94.byte.lo == 0 && var_CF96.byte.lo == 0 && 0 == var_CF96.byte.hi) {
            var_D72A = 5;
        } else if (0 == var_CF92.byte.hi && var_CF93.byte.lo == 0 && 0 == var_CF93.byte.hi && var_CF94.byte.lo == 0 && var_CF95.byte.lo == 0 && 0 == var_CF95.byte.hi && (var_CF96.byte.lo != 0 || 0 != var_CF96.byte.hi)) {
            var_D72A = 6;
        } else if ((0 != var_CF92.byte.hi || var_CF93.byte.lo != 0 || 0 != var_CF93.byte.hi || var_CF94.byte.lo != 0) && 0 == var_CF94.byte.hi && var_CF95.byte.lo == 0 && 0 == var_CF95.byte.hi && var_CF96.byte.lo == 0 && 0 == var_CF96.byte.hi) {
            var_D72A = 7;
        } else if ((0 != var_CF92.byte.hi || var_CF93.byte.lo != 0 || 0 != var_CF93.byte.hi || var_CF94.byte.lo != 0) && 0 == var_CF94.byte.hi && var_CF95.byte.lo == 0 && 0 == var_CF95.byte.hi && (var_CF96.byte.lo != 0 || 0 != var_CF96.byte.hi)) {
            if (0 == var_D600.bit.b9) {
                var_D72A = 0;
            } else {
                var_D72A = 8;
            }
        } else {
            var_D72A = 0;
        }
    } else {
        var_D72A = 3;
    }
}

/* 3EDF8F */
void eps_voltage_rms(void)
{
    var_D268 = sqrt(var_D210 * var_D202);
    var_D26A = var_D26A * 0.7f + var_D268 * 0.3f;
}

/* 3EDFB2 */
void eps_current_rms(void)
{
    var_D26C = sqrt(var_D212 * var_D202);
}

/* 3EDFC1 */
void clear_d272(void)
{
    var_D272 = 0.0f;
}

/* 3EDFC7 */
void eps_power_calc(void)
{
    var_D270 = var_D216 * var_D202 * 0.1f;
    var_D26E = var_D268 * var_D26C * 0.1f;
    if (var_CF90 != 7 && var_CF90 != 8) {
        var_D26C = 0.0f;
        var_D270 = 0.0f;
        var_D26E = 0.0f;
    }
}

/* 3EDFF9 */
void grid_voltage_rms(void)
{
    var_D248 = sqrt(var_D20A * var_D200);
    var_D24A = var_D248 * (float)var_D650 * 0.0009765625f;
    var_D24C = var_D24C * 0.9f + var_D24A * 0.1f;
}

/* 3EE02A */
extern unsigned long var_D1B2[3];
void grid_freq_measure(void)
{
    unsigned int loc3;
    unsigned long loc2;
    unsigned long loc0;
    var_D189++;
    if (var_D189 >= 3) {
        var_D189 = 0;
    }
    var_D1B2[var_D189] = var_C020;
    var_D1AC = median3ul(var_D1B2[0], var_D1B2[1], var_D1B2[2]);
    if (var_D1AC == 0) {
        var_D19B = 0;
    } else {
var_D19B = 4500000000LL / (var_D1AC >> 1) + 2;
    }
    if (var_D19B < 4100) {
        var_D19B = 0;
    }
}

/* 3EE065 */
void clear_d266(void)
{
    var_D266 = 0.0f;
}

/* 3EE06B */
void clear_d264(void)
{
    var_D264 = 0.0f;
}

/* 3EE071 */
void inv_voltage_rms(void)
{
    var_D24E = sqrt(var_D204 * var_D200);
}

/* 3EE080 */
void grid_current_rms(void)
{
    var_D250 = sqrt(var_D206 * var_D200);
}

/* 3EE08F */
void dc_component_calc(void)
{
    var_D27A = var_D21E * var_D01E;
}

/* 3EE09E */
void current2_rms(void)
{
    var_D252 = sqrt(var_D208 * var_D200);
    var_C009 = (unsigned int)var_D252;
    var_D2E4 = var_D252 * 0.001f;
}

/* 3EE0C3 */
void grid_power_filter(void)
{
    if (var_CF90 >= 5) {
        var_D27E = var_D27E * 0.7f + var_D27C * 0.3f;
        var_D28E = var_D28E * 0.7f + var_D28C * 0.3f;
        if (var_D6CA != 0.0f) {
            var_D2E0 = (unsigned int)(fabsf(var_D28E) / var_D6CA * 100.0f);
        }
        if (var_D2E0 > 100) {
            var_D2E0 = 100;
        }
        if (fabsf(var_D27E) > fabsf(var_D28E)) {
            var_D290 = sqrt(var_D27E * var_D27E - var_D28E * var_D28E);
        } else {
            var_D290 = 0.0f;
        }
    } else {
        var_D28E = 0.0f;
        var_D2E0 = 0;
        var_D27E = 0.0f;
        var_D290 = 0.0f;
    }
}

/* 3EE15B */
void eps_output_check(void)
{
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc3 = 0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    if ((var_CF90 == 7 || var_CF90 == 8) && var_D600.bit.b9 == 1) {
        loc3 = (unsigned int)(var_D6C2 * 0.85f);
        loc2 = (unsigned int)(var_D6C2 * 0.8f);
        loc1 = 50;
        loc0 = 25;
        if (var_D268 > var_D6C2 * 1.1f) {
            var_D186++;
            if (var_D186 > 50) {
                var_D186 = 0;
                var_CF94.bit.b13 = 1;
            }
        } else {
            var_D186 = 0;
        }
        if (var_D268 > var_D6C2 * 1.2f) {
            var_D180++;
            if (var_D180 > 25) {
                var_D180 = 0;
                var_CF94.bit.b13 = 1;
            }
        } else {
            var_D180 = 0;
        }
        if (var_D26E > var_D6C0 * 1.1f) {
            var_CF99.bit.b7 = 1;
            var_D183++;
            if (var_D183 > 150) {
                var_D183 = 0;
                var_CF94.bit.b12 = 1;
            }
        } else {
            var_D183 = 0;
        }
        if (var_D26E > var_D6C0 * 1.5f) {
            var_CF99.bit.b7 = 1;
            var_D199++;
            if (var_D199 > 5) {
                var_D199 = 0;
                var_CF94.bit.b12 = 1;
            }
        } else {
            var_D199 = 0;
        }
        if (var_D268 < (float)loc3) {
            var_D181++;
            if (var_D181 > loc1) {
                var_D181 = 0;
                var_CF94.bit.b8 = 1;
            }
        } else {
            var_D181 = 0;
        }
        if (var_D268 < (float)loc2) {
            var_D184++;
            if (var_D184 > loc0) {
                var_D184 = 0;
                var_CF94.bit.b8 = 1;
            }
        } else {
            var_D184 = 0;
        }
        if (var_D268 < 400.0f && var_D26C > 150.0f) {
            var_D194++;
            if (var_D194 >= 5) {
                var_D194 = 0;
                var_CF97.bit.b8 = 1;
            }
        }
    }
    if (var_CF90 == 5 || var_CF90 == 6) {
        var_D195 = 0;
        var_D601.bit.b6 = 0;
    }
    if (var_CF94.bit.b13 == 1) {
        var_D18B++;
        if (var_D18B > 1500) {
            var_D18B = 0;
            var_CF94.bit.b13 = 0;
        }
    }
    if (var_CF94.bit.b12 == 1) {
        var_D182++;
        if (var_D182 > 1500) {
            var_D182 = 0;
            var_CF94.bit.b12 = 0;
        }
    }
    if (var_CF99.bit.b7 == 1) {
        var_D185++;
        if (var_D185 > 1500) {
            var_D185 = 0;
            var_CF99.bit.b7 = 0;
        }
    }
    if (var_CF94.bit.b8 == 1) {
        var_D18A++;
        if (var_D18A > 1500) {
            var_D18A = 0;
            var_D195++;
            if (var_D195 >= 3) {
                var_D601.bit.b6 = 1;
            }
            if (var_CF8F.bit.b1 != 1 || var_D601.bit.b6 != 1) {
                var_CF94.bit.b8 = 0;
            }
        }
    } else if (var_CF94.bit.b11 == 1) {
        var_D18A++;
        if (var_D18A > 1500) {
            var_D18A = 0;
            var_D195++;
            if (var_D195 >= 3) {
                var_D601.bit.b6 = 1;
            }
            if (var_CF8F.bit.b1 != 1 || var_D601.bit.b6 != 1) {
                var_CF94.bit.b11 = 0;
            }
        }
    } else {
        var_D18A = 0;
    }
    if (var_D601.bit.b6 == 1) {
        var_D1A2 += 1;
        if (var_D1A2 > 180000) {
            var_D1A2 = 0;
            var_D195 = 0;
            var_D601.bit.b6 = 0;
        }
    } else {
        var_D1A2 = 0;
    }
}

/* 3EE30F */
void eps_dc_offset_trim(void)
{
    if (var_CF90 == 7 || var_CF90 == 8) {
        var_D19A++;
        if (var_D19A > 500) {
            var_D19A = 500;
            var_D1A0 = var_D1A0 * 0.9f + var_D272 * 0.1f;
            if (var_D1A0 > 300.0f) {
                var_D1AA += -1.0f;
            } else if (var_D1A0 < -300.0f) {
                var_D1AA += 1.0f;
            }
            if (var_D1AA > 100.0f) {
                var_D1AA = 100.0f;
            } else if (var_D1AA < -100.0f) {
                var_D1AA = -100.0f;
            }
        }
    } else {
        var_D1AA = 0.0f;
        var_D19A = 0;
    }
    DINT;
    var_CB74 = 0.0f;
    EINT;
}

/* 3EE371 */
void bus_voltage_ref_update(void)
{
    float loc0;
    loc0 = 0.0f;
    loc0 = var_D24C * 1.4142135f + 400.0f;
    limitf(&loc0, 4200.0f, 3700.0f);
    var_D08C = 4300.0f;
    if (var_D645 != 0) {
        var_D08C = loc0;
    }
    if (var_D72A >= 7 || var_CF90 == 7 || var_CF90 == 8) {
        var_D08C = 4000.0f;
    }
    rate_limit(&var_D08C, var_D08E, 50.0f, -50.0f);
    var_D08E = var_D08C;
}

/* 3EE3C6 */
void grid_freq_detect(unsigned int a1)
{
    if (var_D18C == 0) {
        if (a1 > 4600 && a1 < 5400) {
            var_D198 = 0;
            var_D197++;
            if (var_D197 > 25) {
                var_D197 = 0;
                var_D72D = 0;
                grid_freq_setup(var_D72D);
                var_D18C = 1;
            }
        } else if (a1 > 5600 && a1 < 6400) {
            var_D197 = 0;
            var_D198++;
            if (var_D198 > 25) {
                var_D198 = 0;
                var_D72D = 1;
                grid_freq_setup(var_D72D);
                var_D18C = 1;
            }
        } else {
            var_D197 = 0;
            var_D198 = 0;
            var_D18C = 0;
        }
    }
}

/* 3EE401 */
void relay_test_check(void)
{
    if (var_CF8F.bit.b4 == 1) {
        var_D1A4 = var_D24E - var_D24C;
        if (fabsf(var_D1A4) > 300.0f) {
            var_D191++;
            if (var_D191 >= 10) {
                var_D191 = 0;
                var_D18E++;
                if (var_D18E >= 5) {
                    var_D18E = 0;
                    var_CF97.bit.b11 = 1;
                } else {
                    os_post(0, 4);
                }
            }
        } else {
            var_D191 = 0;
        }
    } else {
        var_D191 = 0;
    }
    if (var_CF8F.bit.b5 == 1) {
        if (var_D24E > 1600.0f || var_D268 < 1600.0f) {
            var_D190++;
            if (var_D190 >= 10) {
                var_D190 = 0;
                var_D18E++;
                if (var_D18E >= 5) {
                    var_D18E = 0;
                    var_CF97.bit.b11 = 1;
                } else {
                    os_post(0, 4);
                }
            }
        } else {
            var_D190 = 0;
        }
    } else {
        var_D190 = 0;
    }
    if (var_CF97.bit.b11 == 1) {
        var_D1A6 += 1;
        if (var_D1A6 > 180000) {
            var_D1A6 = 0;
            var_CF97.bit.b11 = 0;
            var_D193++;
            if (var_D193 > 2) {
                var_D193 = 2;
            }
        }
    }
}

/* 3EE487 */
void grid_loss_watchdog(unsigned int a1)
{
    var_D2E2++;
    if (var_D2E2 > a1) {
        var_D2E2 = 0;
        var_CF8F.bit.b8 = 1;
        os_post(0, 2);
    }
    if (var_CF8F.bit.b8 == 1) {
        var_D248 = 0.0f;
        var_D24A = 0.0f;
        var_D24C = 0.0f;
        var_D250 = 0.0f;
        var_D28A = 0.0f;
        var_D28C = 0.0f;
        var_D27C = 0.0f;
        var_D27E = 0.0f;
        var_D272 = 0.0f;
        var_D28E = 0.0f;
        var_D290 = 0.0f;
        var_C020 = 0;
        var_C014 = 0;
        var_D18C = 0;
    }
}

/* 3EE4C9 */
void grid_loss_watchdog_kick(void)
{
    var_D18D++;
    if (var_D18D > 2) {
        var_D18D = 0;
        var_CF8F.bit.b8 = 0;
    }
    var_D2E2 = 0;
}

/* 3EE4D8 */
void grid_power_pf_calc(void)
{
    if (var_D221 != 0) {
        var_D28A = var_D21A * 0.1f / (float)var_D221;
        var_D28C = var_D28A * (float)var_D653 * 0.0009765625f;
    }
    var_D19C = var_D28C;
    if (var_D647 <= 3) {
        var_D19E = (float)(int)var_D2DF;
        var_D19E = fabsf(1000.0f - var_D19E * 0.1f);
        if (0.0f != var_D19E) {
            var_D1A8 = var_D19C * 1000.0f / var_D19E;
        } else {
            var_D1A8 = var_D19C;
        }
        var_D27C = fabsf(var_D1A8 * 1.004f);
    } else {
        var_D27C = sqrt(var_D28C * var_D28C + var_D1C0 * var_D1C0);
        if (var_C308 > 5.0f) {
            if (var_D27C != 0.0f) {
                var_D2DE = -(int)(var_D19C * 1000.0f / var_D27C);
            }
        } else if (var_C308 < -5.0f) {
            if (var_D27C != 0.0f) {
                var_D2DE = (int)(var_D19C * 1000.0f / var_D27C);
            }
        } else {
            var_D2DE = 1000;
        }
        if (var_D2DE > 1000) {
            var_D2DE = 1000;
        } else if (var_D2DE < -1000) {
            var_D2DE = 64536;
        }
        var_D2DF = var_D2DE * 10 + 10000;
    }
}

/* 3EE5B5 */
void eps_voltage_control(void)
{
    if (var_C01C == 1 && (var_CF90 == 8 || var_CF90 == 7) || var_CF90 == 6 || var_CF90 == 5) {
        var_D1B0 += 100.0f;
        if (var_D1B0 >= var_D6C2) {
            var_D1B0 = var_D6C2;
        }
    } else {
        var_D192 = 0;
        var_D1B0 = 500.0f;
        var_D2A6 = 0.0f;
        var_D2A4 = 0.0f;
        var_D2A6 = 0.0f;
    }
    var_D274 = var_D1B0;
    if ((var_CF90 == 7 || var_CF90 == 8) && var_C754 == 1) {
        var_D192++;
        if (var_D192 > 50) {
            var_D192 = 50;
            var_D296 = var_D274 - var_D26A;
            limitf(&var_D296, 200.0f, -200.0f);
            if (var_D26A > var_D274 + 300.0f && var_D2A4 > 0.0f) {
                var_D2A4 = 0.0f;
            }
            var_D298 = 0.8f;
            var_D29A = 0.1f;
            var_D29C = 0.0f;
            var_D29E = 500.0f;
            var_D2A0 = -500.0f;
            pi_step(&var_D296);
            if (var_D2A6 > 500.0f) {
                var_D2A6 = 500.0f;
            } else if (var_D2A6 < 0.0f) {
                var_D2A6 = 0.0f;
            }
        }
    } else {
        var_D192 = 0;
        var_D2A4 = 0.0f;
        var_D2A6 = 0.0f;
    }
    DINT;
    var_CB76 = var_D2A6;
    EINT;
}

/* 3EE67F */
void grid_power_limit_pi(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        var_D18F++;
        if (var_D18F >= 150) {
            var_D18F = 150;
            var_D2A8 = var_CFAC - fabsf(var_D28C);
            var_D2AA = 0.3125f;
            var_D2AC = 0.1f;
            var_D2AE = 0.0f;
            var_D2B0 = 3500.0f;
            var_D2B2 = -3500.0f;
            pi_step(&var_D2A8);
            if (var_D2B8 > 3500.0f) {
                var_D2B8 = 3500.0f;
            } else if (var_D2B8 < -3500.0f) {
                var_D2B8 = -3500.0f;
            }
        }
    } else {
        var_D18F = 0;
        var_D2B6 = 0.0f;
        var_D2B8 = 0.0f;
    }
    var_D276 = var_D2B8;
}

/* 3EE6F0 */
void init_ac_meas(void)
{
    memset(&var_D1CE, 0, 34);
    memset(&var_D200, 0, 34);
    memset(&var_D240, 0, 170);
    var_D280 = 6000.0f;
    var_D220 = 384;
    var_D1EE = 384;
}
