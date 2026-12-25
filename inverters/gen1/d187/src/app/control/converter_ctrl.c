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
int var_C004;
unsigned int var_C003;
unsigned int var_C000 = 0;
unsigned int var_C001 = 0;
unsigned int var_C002 = 0;
unsigned int var_C00A = 0;
unsigned int var_C008 = 0;
unsigned int var_C009 = 0;
unsigned int var_C007 = 0;
int var_C005;
unsigned int var_C006 = 0;
unsigned int var_C016 = 0;
unsigned int var_C017 = 0;
unsigned int var_C015 = 0;
unsigned int var_C013;
unsigned int var_C014;
unsigned int var_C01C = 0;
unsigned int var_C01B = 384;
unsigned int var_C01A = 0;
unsigned int var_C018 = 0;
unsigned int var_C00F = 0;
int var_C00D;
unsigned int var_C00E = 0;
int var_C00B = 2343;
unsigned int var_C00C = 0;
unsigned int var_C019 = 0;
unsigned int var_C011 = 0;
unsigned int var_C012;
unsigned int var_C010 = 0;
unsigned long var_C020;
unsigned long var_C01E;
unsigned long var_C024;
unsigned long var_C022;
unsigned long var_C026;
struct blk_C028_t ram_C028;
struct blk_C02C_t ram_C02C;
/* ebss-end */

extern void adc_scale(void);
extern void converter_mode(void);
extern void current_controller(void *);
extern void dc_acc_step(void);
extern void dcdc_ctrl_init(void);
extern void dcdc_ctrl_run(void);
extern void eps_rms_accum(void);
extern void eps_vctl(void *);
extern void eps_vctl_clear(void);
extern void eps_vctl_run(void);
extern void fast_fault_check(void);
extern void grid_angle_update(void);
extern void grid_ctrl_init(void);
extern void grid_freq_setup(unsigned int);
extern void grid_ictl(void *);
extern void grid_ictl_clear(void);
extern void grid_ictl_run(void);
extern void grid_pll_run(void);
extern void grid_rms_accum(void);
extern unsigned int has_batt_fault(void);
extern void inv_pwm_update(void);
extern void island_detect(void *);
extern void island_detect_run(void);
extern void iso_dcdc_pwm(void);
extern void meas_avg8(void);
extern float pi_step(void *);
extern void pll_step(void *);
extern void pv1_ctrl(void);
extern void pv1_stop(void);
extern void pv2_ctrl(void);
extern void pv2_stop(void);
extern void pv_bus_limit(void);
extern void pv_ctrl_reset(void);
extern void pv_stop_all(void);
extern void pwm34_force_off(void);
extern void pwm34_release(void);
extern void pwm5_force_off(void);
extern void pwm5_release(void);
extern void pwm78_force_low(void);
extern void pwm78_release(void);
extern void q_loop_run(void);
extern void q_loop_step(void *);
extern void rcmu_fast_check(void);
extern void relay_drive(void);

/* 3F0176 */
void grid_freq_setup(unsigned int a1)
{
    if (a1 == 0) {
        DINT;
        var_C01B = 384;
        var_C015 = 40;
        var_C016 = (var_C01B >> 1) + var_C015;
        EINT;
    } else if (a1 == 1) {
        DINT;
        var_C01B = 320;
        var_C015 = var_C01B + 7;
        var_C016 = (var_C01B >> 1) + 7;
        EINT;
    }
}

/* 3F0230 */
struct pv_ctl_t { float f0; unsigned int r2[14]; float f16; float f18; unsigned int r20[2]; float f22; float f24; unsigned int r26[8]; float f34; float f36; unsigned int r38[2]; float f40; float f42; unsigned int r44[8]; float f52; float f54; unsigned int r56[2]; float f58; float f60; unsigned int r62[8]; float f70; float f72; unsigned int r74[2]; float f76; float f78; unsigned int r80[6]; };
void pv_ctrl_init(void)
{
    struct pv_ctl_t *loc2;
    unsigned int loc1;
    loc1 = 0;
    memset(&var_D0C0, 0, 86);
    memset(&var_D116, 0, 86);
    for (loc1 = 0; loc1 < 2; loc1++) {
        loc2 = &((struct pv_ctl_t *)&var_D0C0)[loc1];
        loc2->f34 = 0.01f;
        loc2->f36 = 0.01f;
        loc2->f40 = 800.0f;
        loc2->f42 = 0.0f;
        loc2->f16 = 0.12f;
        loc2->f18 = 0.0217f;
        loc2->f22 = 1350.0f;
        loc2->f24 = 0.0f;
        loc2->f52 = 0.08f;
        loc2->f54 = 0.003f;
        loc2->f58 = 1350.0f;
        loc2->f60 = 0.0f;
        loc2->f70 = 0.2f;
        loc2->f72 = 0.012f;
        loc2->f76 = 2108.0f;
        loc2->f78 = 0.0f;
        loc2->f0 = 0.0f;
    }
    var_C012 = 0;
    var_C013 = 0;
    var_D0C6 = 0.0f;
    var_D0C8 = 0.0f;
    var_D110 = 0.0f;
    var_D112 = 0.0f;
    var_D114 = 0.0f;
    var_D11E = 0.0f;
    var_D166 = 0.0f;
    var_D168 = 0.0f;
    var_D16A = 0.0f;
    var_D0C0 = 0.0f;
    var_D116 = 0.0f;
    var_C174 = 0;
    var_D0C2 = 0.0f;
    var_D118 = 0.0f;
    var_C00B = 2343;
    var_C042 = 2.32f;
    var_C044 = 0.0f;
    var_C046 = 0.08f;
    var_C048 = 0.0f;
    var_C04A = 0.0f;
    var_C04C = 0.0f;
}

/* 3F031F */
void pv_ctrl_reset(void)
{
    var_C012 = 0;
    var_C013 = 0;
    var_D0EC = 0.0f;
    var_D0EE = 0.0f;
    var_D0F0 = 0.0f;
    var_D0C6 = 0.0f;
    var_D0FE = 0.0f;
    var_D100 = 0.0f;
    var_D102 = 0.0f;
    var_D0C8 = 0.0f;
    var_D110 = 0.0f;
    var_D112 = 0.0f;
    var_D114 = 0.0f;
    var_D142 = 0.0f;
    var_D144 = 0.0f;
    var_D146 = 0.0f;
    var_D11C = 0.0f;
    var_D154 = 0.0f;
    var_D156 = 0.0f;
    var_D158 = 0.0f;
    var_D11E = 0.0f;
    var_D166 = 0.0f;
    var_D168 = 0.0f;
    var_D16A = 0.0f;
    var_D0C0 = 0.0f;
    var_D116 = 0.0f;
    var_C174 = 0;
    var_D0C2 = 0.0f;
    var_D118 = 0.0f;
    var_C044 = 0.0f;
    var_C048 = 0.0f;
    var_C04A = 0.0f;
    var_C04C = 0.0f;
}

/* 3F0380 */
void grid_ctrl_init(void)
{
    unsigned int loc1;
    var_C31A = 4.5f;
    var_C31D = 5;
    var_C32E = 0.0f;
    var_C330 = 0.6f;
    var_C332 = 0.008f;
    var_C334 = 0.0f;
    var_C33C = 0.0f;
    var_C33E = 0.0f;
    var_C336 = var_D6D0 * 1.4142135f * 1.1f;
    var_C338 = -var_D6D0 * 1.4142135f * 1.1f;
    var_C00D = 0;
    var_C004 = 0;
    var_C005 = 0;
    var_C32C = 0.0f;
    var_C322 = 0.0f;
    var_C324 = 0.0f;
    var_C310 = 0.0f;
    var_C308 = 0.0f;
    var_C306 = 0.0f;
    var_C304 = 0.0f;
    var_C320 = 0.0f;
    var_C342 = 0.0f;
    var_C34A = 0.92285f;
    var_C34C = 1.0f;
    var_C348 = 0.8f;
    var_C344 = 700.0f;
    var_C346 = -700.0f;
    var_C100 = 0.0f;
    var_C102 = 0.0098125f;
    var_C104 = 2.8f;
    var_C11E = 0.0f;
    var_C120 = 0.00007f;
    var_C122 = 5e-08f;
    var_C124 = 0.0f;
    var_C126 = 0.02617994f;
    var_C128 = 0.00818123f;
    var_C12A = 0.0f;
    var_C12C = 0.0f;
    var_C12E = 0.0f;
    var_C050 = 30.0f;
    var_C052 = -30.0f;
    var_C058 = 40;
    var_C054 = 0.65f;
    var_C056 = 70.0f;
    var_C192 = 0.00061035f;
    var_C194 = 0.0004883f;
    var_C196 = 51.0f;
    var_C198 = -51.0f;
    for (loc1 = 0; loc1 < 430; loc1++) {
        var_C352[loc1] = 0.0f;
    }
}

/* 3F0473 */
void inv_off(void)
{
    var_C01C = 0;
    var_CF8F.bit.b13 = 0;
    var_CF8F.bit.b12 = 0;
}

/* 3F047D */
void pv1_stop(void)
{
    var_C012 = 0;
    var_D0CC = 0;
    var_D0C6 = 0.0f;
    var_D0FE = 0.0f;
    var_D100 = 0.0f;
    var_D102 = 0.0f;
    var_D0CA = 0.0f;
    var_D110 = 0.0f;
    var_D112 = 0.0f;
    var_D114 = 0.0f;
    EPwm1Regs.CMPA.half.CMPA = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
}

/* 3F04A6 */
void pv2_stop(void)
{
    var_C013 = 0;
    var_D122 = 0;
    var_D11C = 0.0f;
    var_D154 = 0.0f;
    var_D156 = 0.0f;
    var_D158 = 0.0f;
    var_D120 = 0.0f;
    var_D166 = 0.0f;
    var_D168 = 0.0f;
    var_D16A = 0.0f;
    EPwm1Regs.CMPB = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* 3F04CF */
void pv_stop_all(void)
{
    var_C012 = 0;
    var_C013 = 0;
    var_D0CD = 0;
    var_D123 = 0;
    var_D0CC = 0;
    var_D122 = 0;
    var_D0C6 = 0.0f;
    var_D0FE = 0.0f;
    var_D100 = 0.0f;
    var_D102 = 0.0f;
    var_D11C = 0.0f;
    var_D154 = 0.0f;
    var_D156 = 0.0f;
    var_D158 = 0.0f;
    var_D110 = 0.0f;
    var_D112 = 0.0f;
    var_D114 = 0.0f;
    var_D166 = 0.0f;
    var_D168 = 0.0f;
    var_D16A = 0.0f;
    EPwm1Regs.CMPA.half.CMPA = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.CMPB = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* 3F051D */
void dcdc_ctrl_init(void)
{
    var_C204 = 300.0f;
    var_C26C = 0.54f;
    var_C26E = 0.003f;
    var_C272 = var_C204;
    var_C274 = -var_C204;
    var_C27E = 0.54f;
    var_C280 = 0.003f;
    var_C284 = var_C204;
    var_C286 = -var_C204;
    var_C290 = 0.45f;
    var_C292 = 0.0025f;
    var_C296 = 0.0f;
    var_C298 = -var_C204;
    var_C2A2 = 0.45f;
    var_C2A4 = 0.0025f;
    var_C2A8 = var_C204;
    var_C2AA = 0.0f;
    var_C2B4 = 1.25f;
    var_C2B6 = 0.007f;
    var_C2BA = var_C20E;
    var_C2BC = -var_C20E;
    var_C2C6 = 1.25f;
    var_C2C8 = 0.007f;
    var_C2CC = 0.0f;
    var_C2CE = -var_C20E;
    var_C2D8 = 0.3f;
    var_C2DA = 0.04f;
    var_C2DE = 2343.0f;
    var_C2E0 = -2343.0f;
    var_C21A = 0.003f;
    var_C21C = 0.0004f;
    var_C220 = 700.0f;
    var_C222 = -700.0f;
    var_C22C = 0.003f;
    var_C22E = 0.0004f;
    var_C232 = 700.0f;
    var_C234 = 0.0f;
}

/* 3F151A */
void tz_trip_isr(void)
{
    EPwm5Regs.AQCSFRC.bit.CSFA = 1;
    EPwm5Regs.AQCSFRC.bit.CSFB = 2;
    EPwm4Regs.AQCSFRC.bit.CSFA = 1;
    EPwm4Regs.AQCSFRC.bit.CSFB = 2;
    EPwm3Regs.AQCSFRC.bit.CSFA = 1;
    EPwm3Regs.AQCSFRC.bit.CSFB = 2;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
    var_C002 = 0;
    var_C001 = 0;
    var_CF91 = 0;
    inv_off();
    var_D040 = 1;
    var_CF92.bit.b4 = 1;
    var_C00C++;
    EALLOW;
    EPwm3Regs.TZCLR.bit.INT = 1;
    EPwm1Regs.TZCLR.bit.OST = 1;
    EPwm3Regs.TZCLR.bit.OST = 1;
    EPwm4Regs.TZCLR.bit.OST = 1;
    EPwm5Regs.TZCLR.bit.OST = 1;
    EPwm3Regs.TZEINT.bit.OST = 0;
    EDIS;
    PieCtrlRegs.PIEACK.all = 2;
}

/* 3F22B0 */
void eps_vctl_run(void)
{
    if (var_D600.bit.b9 == 1) {
        var_C74E = 1;
    } else {
        var_C74E = 0;
    }
    var_C740 = var_D274 * 1.4142135f;
    var_C74A = sin(var_CB7E);
    var_C742 = var_C0E0;
    var_C744 = var_C0EA;
    var_C746 = var_C0E0;
    var_C748 = var_C748 * 0.05f + var_C0EA * 0.95f;
    var_C74F = 6;
    eps_vctl(&var_C740);
}

/* 3F2308 */
void grid_ictl_run(void)
{
    var_C302 = var_C0EA;
    var_C300 = var_C0E8 + var_C098;
    var_C30A = var_C15C;
    var_C316 = var_C024;
    var_C318 = var_C026;
    var_C31C = var_D645;
    var_C31E = var_C118;
    var_C31F = var_C119;
    var_C326 = var_C060;
    var_C328 = var_C1B4;
    grid_ictl(&var_C300);
}

/* 3F2351 */
void inv_pwm_update(void)
{
    if (var_C00D > var_C00B) {
        var_C00D = var_C00B;
    } else if (-var_C00B > var_C00D) {
        var_C00D = -var_C00B;
    }
    var_C004 = var_C00D;
    var_C005 = var_C00D + var_C00B;
    if (var_C005 >= var_C00B) {
        var_C005 = var_C00B;
        EPwm3Regs.CMPCTL.bit.LOADAMODE = 0;
        EPwm3Regs.CMPCTL.bit.LOADBMODE = 0;
    } else if (var_C005 <= 0) {
        var_C005 = 0;
        EPwm3Regs.CMPCTL.bit.LOADAMODE = 1;
        EPwm3Regs.CMPCTL.bit.LOADBMODE = 1;
    }
    if (var_C004 >= var_C00B) {
        var_C004 = var_C00B;
        EPwm4Regs.CMPCTL.bit.LOADAMODE = 0;
        EPwm4Regs.CMPCTL.bit.LOADBMODE = 0;
    } else if (var_C004 <= 0) {
        var_C004 = 0;
        EPwm4Regs.CMPCTL.bit.LOADAMODE = 1;
        EPwm4Regs.CMPCTL.bit.LOADBMODE = 1;
    }
    EPwm4Regs.CMPA.half.CMPA = var_C004;
    EPwm3Regs.CMPA.half.CMPA = var_C005;
}

/* 3F23F8 */
void grid_pll_run(void)
{
    var_C100 = var_C0E8 * 0.1f;
    pll_step(&var_C100);
    var_C024 = var_C112;
    var_C026 = var_C114;
}

/* 3F2417 */
void q_loop_run(void)
{
    var_C180 = var_C308;
    var_C186 = var_C0EA;
    var_C18C = var_C026;
    var_C19A = var_C118;
    q_loop_step(&var_C180);
}

/* 3F2434 */
void iso_dcdc_pwm(void)
{
    if (var_C002 == 4 || (var_C002 & 50) == 50) {
        EPwm7Regs.CMPA.half.CMPA = var_C23C;
        EPwm7Regs.CMPB = 1666 - var_C23C;
        EPwm8Regs.CMPA.half.CMPA = 1666 - var_C23C;
        EPwm8Regs.CMPB = var_C23C;
        if (var_D749 != 0) {
            EPwm8Regs.AQCSFRC.bit.CSFA = 1;
            EPwm8Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.AQCSFRC.bit.CSFA = 0;
            EPwm7Regs.AQCSFRC.bit.CSFB = 0;
        } else {
            pwm78_release();
        }
    } else if (EPwm8Regs.TBCTR > 766 && EPwm8Regs.TBCTR < 866) {
        pwm78_force_low();
        var_C23C = 1;
        EPwm7Regs.CMPA.half.CMPA = var_C23C;
        EPwm7Regs.CMPB = 1666 - var_C23C;
        EPwm8Regs.CMPA.half.CMPA = 1666 - var_C23C;
        EPwm8Regs.CMPB = var_C23C;
    }
}

/* 3F2499 */
void converter_mode(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_C001 == 5 || var_C001 == 6) {
        var_C25E = 1;
    } else if (var_C001 == 7 || var_C001 == 8) {
        var_C25E = 2;
    } else {
        var_C25E = 0;
    }
    var_C24A = var_C204;
    var_C252 = var_C20E;
    var_C256 = var_C212;
    var_C258 = var_C214;
    var_C248 = var_C216;
    var_C24E = var_C208;
    var_C250 = var_C20A;
    var_C246 = var_C30C;
    var_C244 = var_C0D0 * 0.1f;
    var_C240 = var_C0CA;
    var_C242 = var_C15C;
    var_C254 = var_C210;
    var_C24C = var_C206;
    var_C25C = 100.0f;
    var_C261 = var_CF99.bit.b8;
    var_C25F = var_C73A;
    var_C260 = var_D721;
    var_C00F = var_C269;
    if (var_C25E != 0 && var_D74A == 0) {
        var_C224 = 0.0f;
        var_C226 = 0.0f;
        var_C228 = 0.0f;
        var_C236 = 0.0f;
        var_C238 = 0.0f;
        var_C23A = 0.0f;
        if (var_C242 - var_C246 > 300.0f) {
            var_C24C = 0.0f;
        }
        current_controller(&var_C240);
        if (var_C266 > 2300.0f) {
            var_C266 = 2300.0f;
        } else if (var_C266 < 700.0f) {
            var_C266 = 700.0f;
        }
        var_C003 = (unsigned int)(var_C266 + 0.5f);
        EPwm5Regs.CMPA.half.CMPA = *(volatile unsigned int *)&var_C003;
        pwm5_release();
    } else if (var_D74A == 1 && var_C23C == 766 && var_CF9A == 2) {
        if (var_C228 > 2.0f) {
            EPwm5Regs.AQCSFRC.bit.CSFA = 0;
            EPwm5Regs.AQCSFRC.bit.CSFB = 2;
        }
        var_C218 = 560.0f - var_C0CA;
        if (var_C218 > 100.0f) {
            var_C218 = 100.0f;
        } else if (var_C218 < -100.0f) {
            var_C218 = -100.0f;
        }
        pi_step(&var_C218);
        if (var_C0CA > 590.0f || var_C0C8 > 4500.0f || var_C0CA > 300.0f && var_C0C6 < 3200.0f) {
            var_C226 = 0.0f;
        }
        var_C22A = 3200.0f - var_C15C;
        if (var_C22A > 100.0f) {
            var_C22A = 100.0f;
        } else if (var_C22A < -100.0f) {
            var_C22A = -100.0f;
        }
        pi_step(&var_C22A);
        loc0 = var_C228;
        if (loc0 > 700.0f) {
            loc0 = 700.0f;
        } else if (loc0 < 1.0f) {
            loc0 = 1.0f;
        }
        EPwm5Regs.CMPA.half.CMPA = (unsigned int)loc0;
    } else {
        pwm5_force_off();
        dcdc_ctrl_run();
    }
}

/* 3F2630 */
void dcdc_ctrl_run(void)
{
    var_C003 = 0;
    var_C269 = 0;
    var_C276 = 0.0f;
    var_C278 = 0.0f;
    var_C27A = 0.0f;
    var_C248 = 0.0f;
    var_C25A = 0.0f;
    var_C24C = 0.0f;
    var_C266 = 0.0f;
    var_C262 = 0.0f;
    var_C264 = 0.0f;
    var_C27C = 0.0f;
    var_C288 = 0.0f;
    var_C28A = 0.0f;
    var_C28C = 0.0f;
    var_C28E = 0.0f;
    var_C29A = 0.0f;
    var_C29C = 0.0f;
    var_C29E = 0.0f;
    var_C2A0 = 0.0f;
    var_C2AC = 0.0f;
    var_C2AE = 0.0f;
    var_C2B0 = 0.0f;
    var_C2B2 = 0.0f;
    var_C2BE = 0.0f;
    var_C2C0 = 0.0f;
    var_C2C2 = 0.0f;
    var_C2C4 = 0.0f;
    var_C2D0 = 0.0f;
    var_C2D2 = 0.0f;
    var_C2D4 = 0.0f;
    var_C2D6 = 0.0f;
    var_C2E2 = 0.0f;
    var_C2E4 = 0.0f;
    var_C2E6 = 0.0f;
    var_C218 = 0.0f;
    var_C224 = 0.0f;
    var_C226 = 0.0f;
    var_C228 = 0.0f;
    var_C236 = 0.0f;
    var_C238 = 0.0f;
    var_C23A = 0.0f;
}

/* 3F268E */
void adc_scale(void)
{
    var_C1C0 = adc_dma_buf[0] + adc_dma_buf[16] >> 1;
    var_C1C3 = adc_dma_buf[1] + adc_dma_buf[17] >> 1;
    var_C1C6 = (adc_dma_buf[2] + adc_dma_buf[18] >> 1) - var_CBA4;
    var_C1C9 = (adc_dma_buf[3] + adc_dma_buf[19] >> 1) - var_CBA8;
    var_C1CC = adc_dma_buf[4] + adc_dma_buf[20] >> 1;
    var_C1CF = adc_dma_buf[5] + adc_dma_buf[21] >> 1;
    var_C1DE = (adc_dma_buf[6] + adc_dma_buf[22] >> 1) - 2048;
    var_C1ED = (adc_dma_buf[7] + adc_dma_buf[23] >> 1) - var_CBAC;
    var_C1E7 = (adc_dma_buf[8] + adc_dma_buf[24] >> 1) - var_CB9C;
    var_C1E4 = (adc_dma_buf[9] + adc_dma_buf[25] >> 1) - 2075;
    var_C1EA = (adc_dma_buf[10] + adc_dma_buf[26] >> 1) - 2048;
    var_C1F0 = (adc_dma_buf[11] + adc_dma_buf[27] >> 1) - 2048;
    var_C1D2 = adc_dma_buf[12] + adc_dma_buf[28] >> 1;
    var_C1D5 = (adc_dma_buf[13] + adc_dma_buf[29] >> 1) - 2048;
    var_C1D8 = (adc_dma_buf[14] + adc_dma_buf[30] >> 1) - 2048;
    var_C1DB = (adc_dma_buf[15] + adc_dma_buf[31] >> 1) - var_CBA0;
    var_C0E8 = (float)(int)var_C1EA * 2.0546875f;
    var_C0E0 = (float)(int)var_C1DE * 2.0546875f;
    var_C0E6 = (float)(int)var_C1F0 * 2.0546875f;
    var_C0EA = (float)(int)var_C1ED * 0.20957032f;
    var_C0D4 = (float)(int)var_C1E7 * 0.888599f;
    var_C0D8 = (float)(int)var_C1E4 * 0.484375f;
    var_C0C0 = (float)(int)var_C1C0 * 1.4804688f;
    var_C0C2 = (float)(int)var_C1C3 * 1.4804688f;
    var_C0C6 = (float)(int)var_C1CF * 1.4804688f;
    var_C0C8 = (float)(int)var_C1D2 * 1.4804688f;
    var_C0CA = (float)(int)var_C1D8 * 0.3107422f;
    var_C0CC = (float)(int)var_C1C6 * 0.8239746f;
    var_C0CE = (float)(int)var_C1C9 * 0.8239746f;
    var_C0D0 = (float)(int)var_C1DB * 0.95703125f;
    var_C0D2 = (float)(int)var_C1E4 * 0.484375f;
    var_C0C4 = (float)(int)var_C1CC * 0.138587f;
    var_C0DA = (float)var_C1F3;
    var_C0DC = (float)var_C1F6;
    var_C08C = var_C086;
    var_C086 = var_C080;
    var_C080 = var_C0E8;
    var_C092 = var_C098;
    var_C098 = (var_C080 + var_C08C) * 1.5625f - var_C086 * 3.125f;
    var_C098 = var_C092 * 0.6f + var_C098 * 0.4f;
    if (var_C098 > 100.0f) {
        var_C098 = 100.0f;
    } else if (var_C098 < -100.0f) {
        var_C098 = -100.0f;
    }
    if (var_C0CC <= 0.0f) {
        var_C0CC = 1.0f;
    }
    if (var_C0CE <= 0.0f) {
        var_C0CE = 1.0f;
    }
}

/* 3F2868 */
void eps_rms_accum(void)
{
    var_D1E0 += var_C0EA * var_C0EA;
    var_D1DE += var_C0E6 * var_C0E6;
    var_D1E4 += var_C0E6 * var_C0EA;
    var_D1EE++;
    if (var_CB82 == 1) {
        var_D212 = var_D1E0;
        var_D210 = var_D1DE;
        var_D216 = var_D1E4;
        var_D220 = var_D1EE;
        var_D1E4 = 0.0f;
        var_D1DE = 0.0f;
        var_D1E0 = 0.0f;
        var_D1EE = 0;
        var_CB82 = 0;
        os_post_isr(1, 2);
    }
}

/* 3F28CB */
void grid_rms_accum(void)
{
    if (0 == var_CF8F.bit.b8) {
        var_D1D2 += var_C0E0 * var_C0E0;
        var_D1D4 += var_C0EA * var_C0EA;
        var_D1E8 += var_C0E8 * var_C0EA;
        var_D1D8 += var_C0E8 * var_C0E8;
        var_D1D6 += var_C0D8 * var_C0D8;
        var_D1EC += var_C0D4;
        var_D1EF++;
    } else {
        var_D1D8 = 0.0f;
        var_D1E8 = 0.0f;
        var_D1D2 = 0.0f;
        var_D1EF = 0;
        var_D1D6 = 0.0f;
    }
}

/* 3F2942 */
void dc_acc_step(void)
{
    var_D004 += var_C0CA;
    var_D006 += var_C0D0;
    var_D008 += var_C0C8;
    var_D00A += var_C0C0;
    var_D00C += var_C0C2;
    var_D012 += var_C0C6;
    var_D00E += var_C0CC;
    var_D010 += var_C0CE;
    var_D016 += var_C0D2;
    var_D014 += var_C0C4;
    var_D000++;
    if (var_D000 >= var_C01B) {
        var_D01C = var_D000;
        var_D020 = var_D004;
        var_D022 = var_D006;
        var_D024 = var_D008;
        var_D026 = var_D00A;
        var_D028 = var_D00C;
        var_D02E = var_D012;
        var_D02A = var_D00E;
        var_D02C = var_D010;
        var_D032 = var_D016;
        var_D030 = var_D014;
        var_D000 = 0;
        var_D004 = 0.0f;
        var_D006 = 0.0f;
        var_D008 = 0.0f;
        var_D00A = 0.0f;
        var_D00C = 0.0f;
        var_D012 = 0.0f;
        var_D00E = 0.0f;
        var_D010 = 0.0f;
        var_D016 = 0.0f;
        var_D014 = 0.0f;
        os_post_isr(3, 1);
    }
}

/* 3F2A2A */
void eps_vctl_clear(void)
{
    var_CB50 = 0.0f;
    var_CB60 = 0.0f;
    var_CB5E = 0.0f;
    var_CB5C = 0.0f;
    var_CB72 = 0.0f;
    var_CB70 = 0.0f;
    var_CB6E = 0.0f;
    var_CB7C = 0.0f;
    var_C750 = 0.0f;
    var_CB78 = 0.0f;
    var_C754 = 0;
}

/* 3F2A49 */
void grid_ictl_clear(void)
{
    var_C19C = 0.0f;
    var_C1A2 = 0.0f;
    var_C1A8 = 0.0f;
    var_C1B4 = 0.0f;
    var_C32E = 0.0f;
    var_C33C = 0.0f;
    var_C33E = 0.0f;
    var_C32C = 0.0f;
    var_C306 = 0.0f;
    var_C304 = 0.0f;
    var_C320 = 0.0f;
    var_C322 = 0.0f;
    var_C342 = 0.0f;
    var_C34E = 0.0f;
    var_C350 = 0.0f;
    var_C324 = 0.0f;
    var_C019++;
    if (var_C019 >= 430) {
        var_C019 = 0;
    }
    var_C352[var_C019] = 0.0f;
}

/* 3F2A83 */
void relay_drive(void)
{
    if (var_C030 == 1) {
        if (var_C118 == (unsigned long)var_C015 || var_C118 == (unsigned long)var_C016) {
            GpioDataRegs.GPASET.bit.GPIO31 = 1;
        }
        var_C02C++;
        if (var_C01B * 50 < var_C02C) {
            var_C030 = 2;
            var_C02C = 0;
        }
    } else if (var_C030 == 2) {
        GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
    }
    if (var_C031 == 1) {
        GpioDataRegs.GPASET.bit.GPIO21 = 1;
    } else if (var_C031 == 2) {
        GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO21 = 1;
    }
    if (var_C032 == 1) {
        GpioDataRegs.GPBSET.bit.GPIO53 = 1;
    } else if (var_C032 == 2) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO53 = 1;
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO53 = 1;
    }
}

/* 3F2ADB */
void island_detect_run(void)
{
    if (var_C118 == 100) {
        if ((var_CF90 == 5 || var_CF90 == 6) && var_D602.bit.b11 == 1) {
            var_C04E = var_C110 * 1000.0f;
            island_detect(&var_C04E);
            if (var_C063 == 1) {
                inv_off();
                var_D040 = 1;
            }
        } else {
            var_C04E = var_C110 * 1000.0f;
            var_C062 = 0;
            var_C063 = 0;
            var_C060 = 0.0f;
            var_C05A = var_C04E;
            var_C05C = var_C04E;
            var_C05E = var_C04E;
        }
    }
}

/* 3F2B1E */
void pv_bus_limit(void)
{
    float loc0;
    if (var_C73A == 6) {
        if (var_C012 == 1 || var_C013 == 1) {
            if (var_CF90 == 7) {
                loc0 = 100.0f;
            } else if (var_CF90 == 5 || var_CFFE.bit.b14 == 1) {
                loc0 = 200.0f;
            }
            var_C040 = var_C30C + loc0 - var_C152;
            var_C044 = var_C040 * var_C042;
            var_C048 += var_C040 * var_C046;
            if (var_C048 < -1350.0f) {
                var_C048 = -1350.0f;
            } else if (var_C048 > 1350.0f) {
                var_C048 = 1350.0f;
            }
            var_C04A = var_C044 + var_C048;
            if (var_C04A < -1350.0f) {
                var_C04A = -1350.0f;
            } else if (var_C04A > 1350.0f) {
                var_C04A = 1350.0f;
            }
        } else {
            var_C048 = 0.0f;
            var_C04A = 0.0f;
        }
        if (var_C140 > 5700.0f) {
            var_C140 = 5700.0f;
        } else if (var_C140 < 1200.0f) {
            var_C140 = 1200.0f;
        }
        if (var_C142 > 5700.0f) {
            var_C142 = 5700.0f;
        } else if (var_C142 < 1200.0f) {
            var_C142 = 1200.0f;
        }
    }
}

/* 3F2BF4 */
void pv1_ctrl(void)
{
    if (var_C012 == 1 && 0 == var_CF92.bit.b3) {
        if (var_C174 == 0) {
            var_D0C0 += 10.0f;
            if (var_D0C0 > var_D0C2) {
                var_D0C0 = var_D0C2;
            }
        }
        if (var_C73A == 0) {
            if (var_D645 != 0) {
                var_D0CE = var_C30C - var_C15C;
                if (var_D0CE >= 200.0f) {
                    var_D0CE = 200.0f;
                } else if (var_D0CE <= -200.0f) {
                    var_D0CE = -200.0f;
                }
                pi_step(&var_D0CE);
                var_D0C6 = var_D0DE;
            } else {
                var_D0F2 = var_C14E - var_C140;
                pi_step(&var_D0F2);
                var_D0C6 = var_D102;
                if (var_D0C6 - var_D0C0 > 5.0f) {
                    var_D0C6 = var_D0C0 + 5.0f;
                }
                if (var_D0C6 > var_D0C2) {
                    var_D0C6 = var_D0C2;
                } else if (var_D0C6 < 0.0f) {
                    var_D0C6 = 0.0f;
                }
            }
            var_D0C8 = var_D0C6;
        }
        if (var_D0C8 > var_C04A) {
            var_D0C8 = var_C04A;
        }
        if (var_C0CC > 300.0f) {
            var_D108 = 0.002f;
        } else if (var_C0CC < 200.0f) {
            var_D108 = 0.012f;
        }
        var_D104 = var_D0C8 - var_C0CC;
        pi_step(&var_D104);
        var_D0CA = var_D114;
        var_D0CC = (unsigned int)var_D0CA;
        var_D0CD = 1;
    }
}

/* 3F2CDA */
void pv2_ctrl(void)
{
    if (var_C013 == 1 && 0 == var_CF92.bit.b3) {
        if (var_C174 == 0) {
            var_D116 += 10.0f;
            if (var_D116 > var_D118) {
                var_D116 = var_D118;
            }
        }
        if (var_C73A == 1) {
            if (var_D645 != 0) {
                var_D124 = var_C30C - var_C15C;
                if (var_D124 >= 200.0f) {
                    var_D124 = 200.0f;
                } else if (var_D124 <= -200.0f) {
                    var_D124 = -200.0f;
                }
                pi_step(&var_D124);
                var_D11C = var_D134;
            } else {
                var_D148 = var_C150 - var_C142;
                pi_step(&var_D148);
                var_D11C = var_D158;
                if (var_D11C - var_D116 > 5.0f) {
                    var_D11C = var_D116 + 5.0f;
                }
                if (var_D11C > var_D118) {
                    var_D11C = var_D118;
                } else if (var_D11C < 0.0f) {
                    var_D11C = 0.0f;
                }
            }
            var_D11E = var_D11C;
        }
        if (var_D729 == 4) {
            var_D11E = var_D0C8;
        }
        if (var_D11E > var_C04A) {
            var_D11E = var_C04A;
        }
        if (var_C0CE > 300.0f) {
            var_D15E = 0.002f;
        } else if (var_C0CE < 200.0f) {
            var_D15E = 0.012f;
        }
        var_D15A = var_D11E - var_C0CE;
        pi_step(&var_D15A);
        var_D120 = var_D16A;
        var_D122 = (unsigned int)var_D120;
        var_D123 = 1;
    }
}

/* 3F2DCC */
void meas_avg8(void)
{
    var_C73A++;
    var_C144 += var_C0C0;
    var_C146 += var_C0C2;
    var_C148 += var_C0C6;
    var_C14A += var_C0C8;
    var_C14C += var_C0CA;
    var_C162 += var_C0CC;
    var_C164 += var_C0CE;
    if (var_C73A >= 8) {
        var_C73A = 0;
        var_C156 = var_C154;
        var_C154 = var_C152;
        var_C14E = var_C144 * 0.125f * var_C16A;
        var_C150 = var_C146 * 0.125f * var_C16C;
        var_C152 = var_C148 * 0.125f * var_C172;
        var_C158 = var_C14A * 0.125f;
        var_C166 = var_C162 * 0.125f;
        var_C168 = var_C164 * 0.125f;
        var_C15A = var_C14C * 0.125f;
        var_C144 = 0.0f;
        var_C146 = 0.0f;
        var_C148 = 0.0f;
        var_C14A = 0.0f;
        var_C162 = 0.0f;
        var_C164 = 0.0f;
        var_C14C = 0.0f;
        if (var_D72D == 1) {
            var_C15C = var_C15C * 1.4570312f - var_C15E * 0.5307617f + var_C152 * 0.76538086f - var_C154 * 1.4570312f + var_C156 * 0.76538086f;
            var_C160 = var_C15E;
            var_C15E = var_C15C;
        } else {
            var_C15C = var_C15C * 1.5371094f - var_C15E * 0.5905762f + var_C152 * 0.79541016f - var_C154 * 1.5371094f + var_C156 * 0.79541016f;
            var_C160 = var_C15E;
            var_C15E = var_C15C;
        }
        if (var_C15C > 0.0f) {
            var_C210 = (float)(int)var_C00B * var_C158 / var_C15C;
        }
    }
}

/* 3F2F12 */
void fast_fault_check(void)
{
    if (fabsf(var_C0E8) > 3960.0f) {
        var_C000 = 1;
        var_C017++;
        if (var_C017 > 76) {
            var_C017 = 0;
            var_CF92.bit.b12 = 1;
        }
    } else {
        var_C017 = 0;
    }
    if (fabsf(var_C0EA) > 350.0f && var_CF90 >= 5) {
        var_C000 = 2;
        EPwm1Regs.AQCSFRC.bit.CSFA = 1;
        EPwm1Regs.AQCSFRC.bit.CSFB = 1;
        var_C01C = 0;
        var_D040 = 1;
        pv_ctrl_reset();
    }
    if (var_C152 > var_D702) {
        var_C000 = 3;
        var_C002 = 0;
        var_C001 = 0;
        var_D74A = 0;
        EALLOW;
        EPwm5Regs.TZFRC.bit.OST = 1;
        EDIS;
        pv_stop_all();
        inv_off();
        os_post_isr(0, 4);
    }
    if (fabsf(var_C0D0) > 2000.0f) {
        var_D74A = 0;
        var_C000 = 4;
        var_C01A++;
        if (var_C01A >= 2) {
            var_C01A = 0;
            var_C002 = 0;
            var_C001 = 0;
            EALLOW;
            EPwm5Regs.TZFRC.bit.OST = 1;
            EDIS;
            os_post_isr(0, 4);
        }
    } else if (fabsf(var_C0D0) < 1000.0f) {
        var_C01A = 0;
    }
    if (var_C0C8 > 4000.0f) {
        var_D74A = 0;
        var_C000 = 5;
        var_C018++;
        if (var_C018 >= 5) {
            var_C018 = 0;
            var_C002 = 0;
            var_C001 = 0;
            EALLOW;
            EPwm5Regs.TZFRC.bit.OST = 1;
            EDIS;
            var_CF95.bit.b5 = 1;
        }
    }
    var_C028++;
    var_C02A += var_C0D8;
    if (var_C028 >= 10) {
        var_D2E8 = var_C02A * 0.0001f;
        var_C02A = 0.0f;
        var_C028 = 0;
        rcmu_fast_check();
    }
    if (has_batt_fault() == 1 && var_D74A == 0) {
        var_C000 = 6;
        var_C002 = 0;
        var_C001 = 0;
        var_CF91 = 0;
    }
}

/* 3F3007 */
void grid_angle_update(void)
{
    var_CB81++;
    if (var_CB81 > var_CB80) {
        var_CB81 = 0;
    }
    var_CB7E += var_D6C6;
    if (var_CB7E < 0.0f) {
        var_CB7E = 6.2831855f + var_CB7E;
    } else if (var_CB7E > 6.2831855f) {
        var_CB7E = var_CB7E - 6.2831855f;
        var_CB82 = 1;
    }
}

/* 3F3045 */
void grid_period_isr(void)
{
    unsigned long loc0;
    loc0 = ECap1Regs.CAP1;
    var_C022 = loc0 - var_C01E;
    if (ECap1Regs.ECFLG.bit.CEVT1 == 1) {
        var_C01E = loc0;
        if (var_C014 < 100) {
            var_C014++;
        }
        var_D20A = var_D1D8;
        var_D208 = var_D1D6;
        var_D221 = var_D1EF;
        var_D204 = var_D1D2;
        var_D206 = var_D1D4;
        var_D21E = var_D1EC;
        var_D21A = var_D1E8;
        var_D1D8 = 0.0f;
        var_D1D6 = 0.0f;
        var_D1D2 = 0.0f;
        var_D1D4 = 0.0f;
        var_D1EC = 0.0f;
        var_D1E8 = 0.0f;
        var_D1EF = 0;
        if (var_C022 > 2250000) {
            var_C020 = 2250000;
        } else {
            var_C020 = var_C022;
        }
        GpioDataRegs.GPATOGGLE.bit.GPIO10 = 1;
        os_post_isr(1, 1);
    }
    ECap1Regs.ECCLR.bit.CTROVF = 1;
    ECap1Regs.ECCLR.bit.INT = 1;
    ECap1Regs.ECCLR.bit.CEVT1 = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* 3F30E4 */
void control_isr(void)
{
    do {
    } while (!(AdcRegs.ADCINTFLG.all & 0x1));
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    adc_scale();
    meas_avg8();
    grid_pll_run();
    island_detect_run();
    if (var_CF8F.bit.b13 == 1 || var_CF8F.bit.b12 == 1) {
        var_CF8F.bit.b13 = 0;
        var_CF8F.bit.b12 = 0;
        var_C01C = 1;
        epwm_trip_clear();
    }
    iso_dcdc_pwm();
    fast_fault_check();
    converter_mode();
    grid_angle_update();
    if (var_C01C == 1 || var_CF8F.bit.b15 == 1) {
        if (var_CF90 == 5 || var_CF90 == 6) {
            eps_vctl_clear();
            grid_ictl_run();
            var_C00D = (int)(var_C324 * var_C30E);
            inv_pwm_update();
            pwm34_release();
        } else if (var_CF8F.bit.b15 == 1) {
            var_C324 = var_C0E8;
            var_C00D = (int)(var_C324 * var_C30E);
            inv_pwm_update();
            pwm34_release();
        } else if (var_CF90 == 7 || var_CF90 == 8) {
            grid_ictl_clear();
            eps_vctl_run();
            var_C00D = (int)(var_CB7C * var_CB7A);
            inv_pwm_update();
            pwm34_release();
        } else {
            pwm34_force_off();
            eps_vctl_clear();
            grid_ictl_clear();
        }
    } else {
        pwm34_force_off();
        eps_vctl_clear();
        grid_ictl_clear();
    }
    grid_rms_accum();
    relay_drive();
    q_loop_run();
    if ((var_C152 + 100.0f > var_D08C || var_CF9A == 2) && var_CF90 >= 5) {
        var_CF9A = 3;
    }
    if (var_CF9A == 2 && var_CF90 == 1 && var_C73A == 2) {
        if (var_C012 == 1) {
            var_D0E0 = var_C30C - var_C15C;
            if (var_D0E0 >= 200.0f) {
                var_D0E0 = 200.0f;
            } else if (var_D0E0 <= -200.0f) {
                var_D0E0 = -200.0f;
            }
            pi_step(&var_D0E0);
            var_D0CC = (unsigned int)var_D0F0;
            var_D0CD = 1;
        }
        if (var_C013 == 1) {
            var_D136 = var_C30C - var_C15C;
            if (var_D136 >= 200.0f) {
                var_D136 = 200.0f;
            } else if (var_D136 <= -200.0f) {
                var_D136 = -200.0f;
            }
            pi_step(&var_D136);
            var_D122 = (unsigned int)var_D146;
            var_D123 = 1;
        }
    }
    if (var_CF9A == 3 && (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1)) {
        var_C140 = var_D042;
        var_C142 = var_D044;
        var_C174++;
        if (var_C174 > var_CB80) {
            var_C174 = 0;
        }
        pv_bus_limit();
        pv1_ctrl();
        pv2_ctrl();
    }
    if (var_C012 == 0) {
        pv1_stop();
    }
    if (var_C013 == 0) {
        pv2_stop();
    }
    if (var_D0CD == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFA = 0;
        EPwm1Regs.CMPA.half.CMPA = var_C00B - var_D0CC;
        var_D0CD = 0;
    }
    if (var_D123 == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFB = 0;
        EPwm1Regs.CMPB = var_C00B - var_D122;
        var_D123 = 0;
    }
    dc_acc_step();
    eps_rms_accum();
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}
