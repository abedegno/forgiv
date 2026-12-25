// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
int var_C005;
unsigned int var_C01C = 0;
unsigned int var_C015 = 0;
unsigned int var_C016 = 0;
unsigned int var_C014;
unsigned int var_C012;
unsigned int var_C013;
unsigned int var_C01A = 0;
unsigned int var_C01B = 384;
unsigned int var_C019 = 0;
unsigned int var_C017 = 0;
unsigned int var_C018 = 0;
unsigned int var_C00F = 0;
unsigned int var_C00E = 0;
unsigned int var_C010 = 0;
unsigned int var_C011 = 0;
int var_C00D;
unsigned int var_C00C = 0;
unsigned int var_C007 = 0;
unsigned int var_C008 = 0;
unsigned int var_C006 = 0;
int var_C00B = 2343;
unsigned int var_C009 = 0;
unsigned int var_C00A = 0;
unsigned int var_C000 = 0;
unsigned int var_C001 = 0;
int var_C004;
unsigned int var_C003;
unsigned int var_C002 = 0;
float var_C026;
unsigned long var_C022;
float var_C024;
unsigned long var_C01E;
unsigned long var_C020;
struct leak_fast_acc_t leak_fast_acc;
struct relay_ctl_t relay_ctl;
/* ebss-end */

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
void pv_ctrl_init(void)
{
    struct pv_phase_t *loc2;
    unsigned int loc1;
    loc1 = 0;
    memset(&pv_phase[0].i_ceiling, 0, 86);
    memset(&pv_phase[1].i_ceiling, 0, 86);
    for (loc1 = 0; loc1 < 2; loc1++) {
        loc2 = &pv_phase[loc1];
        loc2->pi_precharge.kp = 0.01f;
        loc2->pi_precharge.ki = 0.01f;
        loc2->pi_precharge.umax = 800.0f;
        loc2->pi_precharge.umin = 0.0f;
        loc2->pi_bus.kp = 0.12f;
        loc2->pi_bus.ki = 0.0217f;
        loc2->pi_bus.umax = 1350.0f;
        loc2->pi_bus.umin = 0.0f;
        loc2->pi_v.kp = 0.08f;
        loc2->pi_v.ki = 0.003f;
        loc2->pi_v.umax = 1350.0f;
        loc2->pi_v.umin = 0.0f;
        loc2->pi_i.kp = 0.2f;
        loc2->pi_i.ki = 0.012f;
        loc2->pi_i.umax = 2108.0f;
        loc2->pi_i.umin = 0.0f;
        loc2->i_ceiling = 0.0f;
    }
    var_C012 = 0;
    var_C013 = 0;
    pv_phase[0].v_loop_out = 0.0f;
    pv_phase[0].i_ref = 0.0f;
    pv_phase[0].pi_i.e1 = 0.0f;
    pv_phase[0].pi_i.i = 0.0f;
    pv_phase[0].pi_i.u = 0.0f;
    pv_phase[1].i_ref = 0.0f;
    pv_phase[1].pi_i.e1 = 0.0f;
    pv_phase[1].pi_i.i = 0.0f;
    pv_phase[1].pi_i.u = 0.0f;
    pv_phase[0].i_ceiling = 0.0f;
    pv_phase[1].i_ceiling = 0.0f;
    meas_avg.pv_ramp_tick = 0;
    pv_phase[0].i_limit = 0.0f;
    pv_phase[1].i_limit = 0.0f;
    var_C00B = 2343;
    pv_bus_pi.kp = 2.32f;
    pv_bus_pi.p = 0.0f;
    pv_bus_pi.ki = 0.08f;
    pv_bus_pi.i = 0.0f;
    pv_bus_pi.u = 0.0f;
    pv_bus_pi.x0C = 0.0f;
}

/* 3F031F */
void pv_ctrl_reset(void)
{
    var_C012 = 0;
    var_C013 = 0;
    pv_phase[0].pi_precharge.e1 = 0.0f;
    pv_phase[0].pi_precharge.i = 0.0f;
    pv_phase[0].pi_precharge.u = 0.0f;
    pv_phase[0].v_loop_out = 0.0f;
    pv_phase[0].pi_v.e1 = 0.0f;
    pv_phase[0].pi_v.i = 0.0f;
    pv_phase[0].pi_v.u = 0.0f;
    pv_phase[0].i_ref = 0.0f;
    pv_phase[0].pi_i.e1 = 0.0f;
    pv_phase[0].pi_i.i = 0.0f;
    pv_phase[0].pi_i.u = 0.0f;
    pv_phase[1].pi_precharge.e1 = 0.0f;
    pv_phase[1].pi_precharge.i = 0.0f;
    pv_phase[1].pi_precharge.u = 0.0f;
    pv_phase[1].v_loop_out = 0.0f;
    pv_phase[1].pi_v.e1 = 0.0f;
    pv_phase[1].pi_v.i = 0.0f;
    pv_phase[1].pi_v.u = 0.0f;
    pv_phase[1].i_ref = 0.0f;
    pv_phase[1].pi_i.e1 = 0.0f;
    pv_phase[1].pi_i.i = 0.0f;
    pv_phase[1].pi_i.u = 0.0f;
    pv_phase[0].i_ceiling = 0.0f;
    pv_phase[1].i_ceiling = 0.0f;
    meas_avg.pv_ramp_tick = 0;
    pv_phase[0].i_limit = 0.0f;
    pv_phase[1].i_limit = 0.0f;
    pv_bus_pi.p = 0.0f;
    pv_bus_pi.i = 0.0f;
    pv_bus_pi.u = 0.0f;
    pv_bus_pi.x0C = 0.0f;
}

/* 3F0380 */
void grid_ctrl_init(void)
{
    unsigned int loc1;
    grid_ictl_blk.kp_i = 4.5f;
    grid_ictl_blk.rep_lead = 5;
    grid_ictl_blk.pi_bus.e = 0.0f;
    grid_ictl_blk.pi_bus.kp = 0.6f;
    grid_ictl_blk.pi_bus.ki = 0.008f;
    grid_ictl_blk.pi_bus.kd = 0.0f;
    grid_ictl_blk.pi_bus.i = 0.0f;
    grid_ictl_blk.pi_bus.u = 0.0f;
    grid_ictl_blk.pi_bus.umax = rating_params.grid_current_max * 1.4142135f * 1.1f;
    grid_ictl_blk.pi_bus.umin = -rating_params.grid_current_max * 1.4142135f * 1.1f;
    var_C00D = 0;
    var_C004 = 0;
    var_C005 = 0;
    grid_ictl_blk.amp_cmd = 0.0f;
    grid_ictl_blk.i_err = 0.0f;
    grid_ictl_blk.v_cmd = 0.0f;
    grid_ictl_blk.amp_ramp = 0.0f;
    grid_ictl_blk.q_cmd = 0.0f;
    grid_ictl_blk.i_ref_q = 0.0f;
    grid_ictl_blk.i_ref_p = 0.0f;
    grid_ictl_blk.i_ref = 0.0f;
    grid_ictl_blk.res.in = 0.0f;
    grid_ictl_blk.res.b = 0.92285f;
    grid_ictl_blk.res.gain = 1.0f;
    grid_ictl_blk.res.a = 0.8f;
    grid_ictl_blk.res.max = 700.0f;
    grid_ictl_blk.res.min = -700.0f;
    grid_pll.in = 0.0f;
    grid_pll.k = 0.0098125f;
    grid_pll.shift = 2.8f;
    grid_pll.pi.e = 0.0f;
    grid_pll.pi.kp = 0.00007f;
    grid_pll.pi.ki = 5e-08f;
    grid_pll.pi.kd = 0.0f;
    grid_pll.pi.umax = 0.02617994f;
    grid_pll.pi.umin = 0.00818123f;
    grid_pll.pi.e1 = 0.0f;
    grid_pll.pi.i = 0.0f;
    grid_pll.pi.u = 0.0f;
    island_det.max = 30.0f;
    island_det.min = -30.0f;
    island_det.limit = 40;
    island_det.thr = 0.65f;
    island_det.gain = 70.0f;
    q_loop.kp = 0.00061035f;
    q_loop.ki = 0.0004883f;
    q_loop.max = 51.0f;
    q_loop.min = -51.0f;
    for (loc1 = 0; loc1 < 430; loc1++) {
        grid_ictl_blk.res.buf[loc1] = 0.0f;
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
    pv_phase[0].cmp = 0;
    pv_phase[0].v_loop_out = 0.0f;
    pv_phase[0].pi_v.e1 = 0.0f;
    pv_phase[0].pi_v.i = 0.0f;
    pv_phase[0].pi_v.u = 0.0f;
    pv_phase[0].duty = 0.0f;
    pv_phase[0].pi_i.e1 = 0.0f;
    pv_phase[0].pi_i.i = 0.0f;
    pv_phase[0].pi_i.u = 0.0f;
    EPwm1Regs.CMPA.half.CMPA = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
}

/* 3F04A6 */
void pv2_stop(void)
{
    var_C013 = 0;
    pv_phase[1].cmp = 0;
    pv_phase[1].v_loop_out = 0.0f;
    pv_phase[1].pi_v.e1 = 0.0f;
    pv_phase[1].pi_v.i = 0.0f;
    pv_phase[1].pi_v.u = 0.0f;
    pv_phase[1].duty = 0.0f;
    pv_phase[1].pi_i.e1 = 0.0f;
    pv_phase[1].pi_i.i = 0.0f;
    pv_phase[1].pi_i.u = 0.0f;
    EPwm1Regs.CMPB = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* 3F04CF */
void pv_stop_all(void)
{
    var_C012 = 0;
    var_C013 = 0;
    pv_phase[0].cmp_pending = 0;
    pv_phase[1].cmp_pending = 0;
    pv_phase[0].cmp = 0;
    pv_phase[1].cmp = 0;
    pv_phase[0].v_loop_out = 0.0f;
    pv_phase[0].pi_v.e1 = 0.0f;
    pv_phase[0].pi_v.i = 0.0f;
    pv_phase[0].pi_v.u = 0.0f;
    pv_phase[1].v_loop_out = 0.0f;
    pv_phase[1].pi_v.e1 = 0.0f;
    pv_phase[1].pi_v.i = 0.0f;
    pv_phase[1].pi_v.u = 0.0f;
    pv_phase[0].pi_i.e1 = 0.0f;
    pv_phase[0].pi_i.i = 0.0f;
    pv_phase[0].pi_i.u = 0.0f;
    pv_phase[1].pi_i.e1 = 0.0f;
    pv_phase[1].pi_i.i = 0.0f;
    pv_phase[1].pi_i.u = 0.0f;
    EPwm1Regs.CMPA.half.CMPA = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.CMPB = var_C00B + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* 3F051D */
void dcdc_ctrl_init(void)
{
    dcdc_ref.i_limit = 300.0f;
    dcdc_cc.pi_bus_sync.kp = 0.54f;
    dcdc_cc.pi_bus_sync.ki = 0.003f;
    dcdc_cc.pi_bus_sync.umax = dcdc_ref.i_limit;
    dcdc_cc.pi_bus_sync.umin = -dcdc_ref.i_limit;
    dcdc_cc.pi_bus.kp = 0.54f;
    dcdc_cc.pi_bus.ki = 0.003f;
    dcdc_cc.pi_bus.umax = dcdc_ref.i_limit;
    dcdc_cc.pi_bus.umin = -dcdc_ref.i_limit;
    dcdc_cc.pi_bus_hi.kp = 0.45f;
    dcdc_cc.pi_bus_hi.ki = 0.0025f;
    dcdc_cc.pi_bus_hi.umax = 0.0f;
    dcdc_cc.pi_bus_hi.umin = -dcdc_ref.i_limit;
    dcdc_cc.pi_bus_lo.kp = 0.45f;
    dcdc_cc.pi_bus_lo.ki = 0.0025f;
    dcdc_cc.pi_bus_lo.umax = dcdc_ref.i_limit;
    dcdc_cc.pi_bus_lo.umin = 0.0f;
    dcdc_cc.pi_v_max.kp = 1.25f;
    dcdc_cc.pi_v_max.ki = 0.007f;
    dcdc_cc.pi_v_max.umax = dcdc_ref.i_cmd_max;
    dcdc_cc.pi_v_max.umin = -dcdc_ref.i_cmd_max;
    dcdc_cc.pi_v_min.kp = 1.25f;
    dcdc_cc.pi_v_min.ki = 0.007f;
    dcdc_cc.pi_v_min.umax = 0.0f;
    dcdc_cc.pi_v_min.umin = -dcdc_ref.i_cmd_max;
    dcdc_cc.pi_i.kp = 0.3f;
    dcdc_cc.pi_i.ki = 0.04f;
    dcdc_cc.pi_i.umax = 2343.0f;
    dcdc_cc.pi_i.umin = -2343.0f;
    dcdc_ref.wake_batt_pi.kp = 0.003f;
    dcdc_ref.wake_batt_pi.ki = 0.0004f;
    dcdc_ref.wake_batt_pi.umax = 700.0f;
    dcdc_ref.wake_batt_pi.umin = -700.0f;
    dcdc_ref.wake_bus_pi.kp = 0.003f;
    dcdc_ref.wake_bus_pi.ki = 0.0004f;
    dcdc_ref.wake_bus_pi.umax = 700.0f;
    dcdc_ref.wake_bus_pi.umin = 0.0f;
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
    mppt.rescan = 1;
    fault_words.fault_grid1.bit.b4 = 1;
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
        eps_vctl_blk.mode = 1;
    } else {
        eps_vctl_blk.mode = 0;
    }
    eps_vctl_blk.v_amp_ref = ac.eps_v_ref * 1.4142135f;
    eps_vctl_blk.sin_ref = sin(eps_vctl_blk.theta);
    eps_vctl_blk.v_meas = meas_fast.inv_v;
    eps_vctl_blk.i_meas = meas_fast.inv_i;
    eps_vctl_blk.v_ff = meas_fast.inv_v;
    eps_vctl_blk.i_filt = eps_vctl_blk.i_filt * 0.05f + meas_fast.inv_i * 0.95f;
    eps_vctl_blk.rep_lead = 6;
    eps_vctl(&eps_vctl_blk);
}

/* 3F2308 */
void grid_ictl_run(void)
{
    grid_ictl_blk.i_meas = meas_fast.inv_i;
    grid_ictl_blk.v_ff = meas_fast.grid_v + grid_v_hist.lead;
    grid_ictl_blk.bus_v = meas_avg.bus_v_filt;
    grid_ictl_blk.sin_ref = var_C024;
    grid_ictl_blk.cos_ref = var_C026;
    grid_ictl_blk.mode = cfg.pv_bus_mode;
    grid_ictl_blk.n = grid_pll.n;
    grid_ictl_blk.len = grid_pll.period;
    grid_ictl_blk.island_inj = island_det.out;
    grid_ictl_blk.q_corr = q_loop.u;
    grid_ictl(&grid_ictl_blk);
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
    grid_pll.in = meas_fast.grid_v * 0.1f;
    pll_step(&grid_pll);
    var_C024 = grid_pll.s;
    var_C026 = grid_pll.c;
}

/* 3F2417 */
void q_loop_run(void)
{
    q_loop.in = grid_ictl_blk.q_cmd;
    q_loop.i_in = meas_fast.inv_i;
    q_loop.cos_in = var_C026;
    q_loop.n = grid_pll.n;
    q_loop_step(&q_loop);
}

/* 3F2434 */
void iso_dcdc_pwm(void)
{
    if (var_C002 == 4 || (var_C002 & 50) == 50) {
        EPwm7Regs.CMPA.half.CMPA = dcdc_ref.soft_duty;
        EPwm7Regs.CMPB = 1666 - dcdc_ref.soft_duty;
        EPwm8Regs.CMPA.half.CMPA = 1666 - dcdc_ref.soft_duty;
        EPwm8Regs.CMPB = dcdc_ref.soft_duty;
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
        dcdc_ref.soft_duty = 1;
        EPwm7Regs.CMPA.half.CMPA = dcdc_ref.soft_duty;
        EPwm7Regs.CMPB = 1666 - dcdc_ref.soft_duty;
        EPwm8Regs.CMPA.half.CMPA = 1666 - dcdc_ref.soft_duty;
        EPwm8Regs.CMPB = dcdc_ref.soft_duty;
    }
}

/* 3F2499 */
void converter_mode(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_C001 == 5 || var_C001 == 6) {
        dcdc_cc.mode = 1;
    } else if (var_C001 == 7 || var_C001 == 8) {
        dcdc_cc.mode = 2;
    } else {
        dcdc_cc.mode = 0;
    }
    dcdc_cc.i_limit = dcdc_ref.i_limit;
    dcdc_cc.i_cmd_max = dcdc_ref.i_cmd_max;
    dcdc_cc.chg_bound = dcdc_ref.chg_bound;
    dcdc_cc.dis_bound = dcdc_ref.dis_bound;
    dcdc_cc.i_cmd = dcdc_ref.i_cmd;
    dcdc_cc.batt_v_max = dcdc_ref.batt_v_max;
    dcdc_cc.batt_v_min = dcdc_ref.batt_v_min;
    dcdc_cc.bus_v_ref = grid_ictl_blk.bus_v_ref;
    dcdc_cc.hv_i = meas_fast.hv_i * 0.1f;
    dcdc_cc.batt_v = meas_fast.batt_v;
    dcdc_cc.bus_v = meas_avg.bus_v_filt;
    dcdc_cc.duty_ff = dcdc_ref.duty_ff;
    dcdc_cc.i_offset = dcdc_ref.i_offset;
    dcdc_cc.bus_band = 100.0f;
    dcdc_cc.batt_full = fault_words.batt_blocks.bit.b8;
    dcdc_cc.slot = grid_ictl_blk.slot;
    dcdc_cc.bms_mode = dsp_settings.battery_type;
    var_C00F = dcdc_cc.start_ok;
    if (dcdc_cc.mode != 0 && var_D74A == 0) {
        dcdc_ref.wake_batt_pi.e1 = 0.0f;
        dcdc_ref.wake_batt_pi.i = 0.0f;
        dcdc_ref.wake_batt_pi.u = 0.0f;
        dcdc_ref.wake_bus_pi.e1 = 0.0f;
        dcdc_ref.wake_bus_pi.i = 0.0f;
        dcdc_ref.wake_bus_pi.u = 0.0f;
        if (dcdc_cc.bus_v - dcdc_cc.bus_v_ref > 300.0f) {
            dcdc_cc.i_offset = 0.0f;
        }
        current_controller(&dcdc_cc);
        if (dcdc_cc.duty > 2300.0f) {
            dcdc_cc.duty = 2300.0f;
        } else if (dcdc_cc.duty < 700.0f) {
            dcdc_cc.duty = 700.0f;
        }
        var_C003 = (unsigned int)(dcdc_cc.duty + 0.5f);
        EPwm5Regs.CMPA.half.CMPA = *(volatile unsigned int *)&var_C003;
        pwm5_release();
    } else if (var_D74A == 1 && dcdc_ref.soft_duty == 766 && power_limits.precharge_step == 2) {
        if (dcdc_ref.wake_batt_pi.u > 2.0f) {
            EPwm5Regs.AQCSFRC.bit.CSFA = 0;
            EPwm5Regs.AQCSFRC.bit.CSFB = 2;
        }
        dcdc_ref.wake_batt_pi.e = 560.0f - meas_fast.batt_v;
        if (dcdc_ref.wake_batt_pi.e > 100.0f) {
            dcdc_ref.wake_batt_pi.e = 100.0f;
        } else if (dcdc_ref.wake_batt_pi.e < -100.0f) {
            dcdc_ref.wake_batt_pi.e = -100.0f;
        }
        pi_step(&dcdc_ref.wake_batt_pi);
        if (meas_fast.batt_v > 590.0f || meas_fast.hv_v > 4500.0f || meas_fast.batt_v > 300.0f && meas_fast.bus_v < 3200.0f) {
            dcdc_ref.wake_batt_pi.i = 0.0f;
        }
        dcdc_ref.wake_bus_pi.e = 3200.0f - meas_avg.bus_v_filt;
        if (dcdc_ref.wake_bus_pi.e > 100.0f) {
            dcdc_ref.wake_bus_pi.e = 100.0f;
        } else if (dcdc_ref.wake_bus_pi.e < -100.0f) {
            dcdc_ref.wake_bus_pi.e = -100.0f;
        }
        pi_step(&dcdc_ref.wake_bus_pi);
        loc0 = dcdc_ref.wake_batt_pi.u;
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
    dcdc_cc.start_ok = 0;
    dcdc_cc.pi_bus_sync.e1 = 0.0f;
    dcdc_cc.pi_bus_sync.i = 0.0f;
    dcdc_cc.pi_bus_sync.u = 0.0f;
    dcdc_cc.i_cmd = 0.0f;
    dcdc_cc.spare = 0.0f;
    dcdc_cc.i_offset = 0.0f;
    dcdc_cc.duty = 0.0f;
    dcdc_cc.i_cmd_prev = 0.0f;
    dcdc_cc.i_ref = 0.0f;
    dcdc_cc.pi_bus.e = 0.0f;
    dcdc_cc.pi_bus.e1 = 0.0f;
    dcdc_cc.pi_bus.i = 0.0f;
    dcdc_cc.pi_bus.u = 0.0f;
    dcdc_cc.pi_bus_hi.e = 0.0f;
    dcdc_cc.pi_bus_hi.e1 = 0.0f;
    dcdc_cc.pi_bus_hi.i = 0.0f;
    dcdc_cc.pi_bus_hi.u = 0.0f;
    dcdc_cc.pi_bus_lo.e = 0.0f;
    dcdc_cc.pi_bus_lo.e1 = 0.0f;
    dcdc_cc.pi_bus_lo.i = 0.0f;
    dcdc_cc.pi_bus_lo.u = 0.0f;
    dcdc_cc.pi_v_max.e = 0.0f;
    dcdc_cc.pi_v_max.e1 = 0.0f;
    dcdc_cc.pi_v_max.i = 0.0f;
    dcdc_cc.pi_v_max.u = 0.0f;
    dcdc_cc.pi_v_min.e = 0.0f;
    dcdc_cc.pi_v_min.e1 = 0.0f;
    dcdc_cc.pi_v_min.i = 0.0f;
    dcdc_cc.pi_v_min.u = 0.0f;
    dcdc_cc.pi_i.e = 0.0f;
    dcdc_cc.pi_i.e1 = 0.0f;
    dcdc_cc.pi_i.i = 0.0f;
    dcdc_cc.pi_i.u = 0.0f;
    dcdc_ref.wake_batt_pi.e = 0.0f;
    dcdc_ref.wake_batt_pi.e1 = 0.0f;
    dcdc_ref.wake_batt_pi.i = 0.0f;
    dcdc_ref.wake_batt_pi.u = 0.0f;
    dcdc_ref.wake_bus_pi.e1 = 0.0f;
    dcdc_ref.wake_bus_pi.i = 0.0f;
    dcdc_ref.wake_bus_pi.u = 0.0f;
}

/* 3F268E */
void adc_scale(void)
{
    adc_ch.pv1_v_raw.v = adc_dma_buf[0] + adc_dma_buf[16] >> 1;
    adc_ch.pv2_v_raw.v = adc_dma_buf[1] + adc_dma_buf[17] >> 1;
    adc_ch.pv1_i_raw.v = (adc_dma_buf[2] + adc_dma_buf[18] >> 1) - adc_offsets.res2.offset;
    adc_ch.pv2_i_raw.v = (adc_dma_buf[3] + adc_dma_buf[19] >> 1) - adc_offsets.res3.offset;
    adc_ch.iso_raw.v = adc_dma_buf[4] + adc_dma_buf[20] >> 1;
    adc_ch.bus_v_raw.v = adc_dma_buf[5] + adc_dma_buf[21] >> 1;
    adc_ch.inv_v_raw.v = (adc_dma_buf[6] + adc_dma_buf[22] >> 1) - 2048;
    adc_ch.inv_i_raw.v = (adc_dma_buf[7] + adc_dma_buf[23] >> 1) - adc_offsets.res7.offset;
    adc_ch.dci_i_raw.v = (adc_dma_buf[8] + adc_dma_buf[24] >> 1) - adc_offsets.res8.offset;
    adc_ch.leak_i_raw.v = (adc_dma_buf[9] + adc_dma_buf[25] >> 1) - 2075;
    adc_ch.grid_v_raw.v = (adc_dma_buf[10] + adc_dma_buf[26] >> 1) - 2048;
    adc_ch.eps_v_raw.v = (adc_dma_buf[11] + adc_dma_buf[27] >> 1) - 2048;
    adc_ch.hv_v_raw.v = adc_dma_buf[12] + adc_dma_buf[28] >> 1;
    adc_ch.x15.v = (adc_dma_buf[13] + adc_dma_buf[29] >> 1) - 2048;
    adc_ch.batt_v_raw.v = (adc_dma_buf[14] + adc_dma_buf[30] >> 1) - 2048;
    adc_ch.hv_i_raw.v = (adc_dma_buf[15] + adc_dma_buf[31] >> 1) - adc_offsets.res15.offset;
    meas_fast.grid_v = (float)(int)adc_ch.grid_v_raw.v * 2.0546875f;
    meas_fast.inv_v = (float)(int)adc_ch.inv_v_raw.v * 2.0546875f;
    meas_fast.eps_v = (float)(int)adc_ch.eps_v_raw.v * 2.0546875f;
    meas_fast.inv_i = (float)(int)adc_ch.inv_i_raw.v * 0.20957032f;
    meas_fast.dci_i = (float)(int)adc_ch.dci_i_raw.v * 0.888599f;
    meas_fast.leak_i = (float)(int)adc_ch.leak_i_raw.v * 0.484375f;
    meas_fast.pv1_v = (float)(int)adc_ch.pv1_v_raw.v * 1.4804688f;
    meas_fast.pv2_v = (float)(int)adc_ch.pv2_v_raw.v * 1.4804688f;
    meas_fast.bus_v = (float)(int)adc_ch.bus_v_raw.v * 1.4804688f;
    meas_fast.hv_v = (float)(int)adc_ch.hv_v_raw.v * 1.4804688f;
    meas_fast.batt_v = (float)(int)adc_ch.batt_v_raw.v * 0.3107422f;
    meas_fast.pv1_i = (float)(int)adc_ch.pv1_i_raw.v * 0.8239746f;
    meas_fast.pv2_i = (float)(int)adc_ch.pv2_i_raw.v * 0.8239746f;
    meas_fast.hv_i = (float)(int)adc_ch.hv_i_raw.v * 0.95703125f;
    meas_fast.leak_i_slow = (float)(int)adc_ch.leak_i_raw.v * 0.484375f;
    meas_fast.iso_v = (float)(int)adc_ch.iso_raw.v * 0.138587f;
    meas_fast.aux17 = (float)(unsigned int)adc_ch.aux17_raw.v;
    meas_fast.aux18 = (float)(unsigned int)adc_ch.aux18_raw.v;
    grid_v_hist.v2 = grid_v_hist.v1;
    grid_v_hist.v1 = grid_v_hist.v0;
    grid_v_hist.v0 = meas_fast.grid_v;
    grid_v_hist.lead_prev = grid_v_hist.lead;
    grid_v_hist.lead = (grid_v_hist.v0 + grid_v_hist.v2) * 1.5625f - grid_v_hist.v1 * 3.125f;
    grid_v_hist.lead = grid_v_hist.lead_prev * 0.6f + grid_v_hist.lead * 0.4f;
    if (grid_v_hist.lead > 100.0f) {
        grid_v_hist.lead = 100.0f;
    } else if (grid_v_hist.lead < -100.0f) {
        grid_v_hist.lead = -100.0f;
    }
    if (meas_fast.pv1_i <= 0.0f) {
        meas_fast.pv1_i = 1.0f;
    }
    if (meas_fast.pv2_i <= 0.0f) {
        meas_fast.pv2_i = 1.0f;
    }
}

/* 3F2868 */
void eps_rms_accum(void)
{
    ac_sums_isr.eps_i_sq += meas_fast.inv_i * meas_fast.inv_i;
    ac_sums_isr.eps_v_sq += meas_fast.eps_v * meas_fast.eps_v;
    ac_sums_isr.eps_p += meas_fast.eps_v * meas_fast.inv_i;
    ac_sums_isr.n_eps++;
    if (var_CB82 == 1) {
        ac_sums.eps_i_sq = ac_sums_isr.eps_i_sq;
        ac_sums.eps_v_sq = ac_sums_isr.eps_v_sq;
        ac_sums.eps_p = ac_sums_isr.eps_p;
        ac_sums.n_eps = ac_sums_isr.n_eps;
        ac_sums_isr.eps_p = 0.0f;
        ac_sums_isr.eps_v_sq = 0.0f;
        ac_sums_isr.eps_i_sq = 0.0f;
        ac_sums_isr.n_eps = 0;
        var_CB82 = 0;
        os_post_isr(1, 2);
    }
}

/* 3F28CB */
void grid_rms_accum(void)
{
    if (0 == var_CF8F.bit.b8) {
        ac_sums_isr.inv_v_sq += meas_fast.inv_v * meas_fast.inv_v;
        ac_sums_isr.grid_i_sq += meas_fast.inv_i * meas_fast.inv_i;
        ac_sums_isr.grid_p += meas_fast.grid_v * meas_fast.inv_i;
        ac_sums_isr.grid_v_sq += meas_fast.grid_v * meas_fast.grid_v;
        ac_sums_isr.leak_i_sq += meas_fast.leak_i * meas_fast.leak_i;
        ac_sums_isr.dc_sum += meas_fast.dci_i;
        ac_sums_isr.n_grid++;
    } else {
        ac_sums_isr.grid_v_sq = 0.0f;
        ac_sums_isr.grid_p = 0.0f;
        ac_sums_isr.inv_v_sq = 0.0f;
        ac_sums_isr.n_grid = 0;
        ac_sums_isr.leak_i_sq = 0.0f;
    }
}

/* 3F2942 */
void dc_acc_step(void)
{
    dc_acc_isr.batt_v += meas_fast.batt_v;
    dc_acc_isr.hv_i += meas_fast.hv_i;
    dc_acc_isr.hv_v += meas_fast.hv_v;
    dc_acc_isr.pv1_v += meas_fast.pv1_v;
    dc_acc_isr.pv2_v += meas_fast.pv2_v;
    dc_acc_isr.bus_v += meas_fast.bus_v;
    dc_acc_isr.pv1_i += meas_fast.pv1_i;
    dc_acc_isr.pv2_i += meas_fast.pv2_i;
    dc_acc_isr.aux += meas_fast.leak_i_slow;
    dc_acc_isr.iso += meas_fast.iso_v;
    dc_acc_isr.n++;
    if (dc_acc_isr.n >= var_C01B) {
        dc_acc.n = dc_acc_isr.n;
        dc_acc.batt_v = dc_acc_isr.batt_v;
        dc_acc.hv_i = dc_acc_isr.hv_i;
        dc_acc.hv_v = dc_acc_isr.hv_v;
        dc_acc.pv1_v = dc_acc_isr.pv1_v;
        dc_acc.pv2_v = dc_acc_isr.pv2_v;
        dc_acc.bus_v = dc_acc_isr.bus_v;
        dc_acc.pv1_i = dc_acc_isr.pv1_i;
        dc_acc.pv2_i = dc_acc_isr.pv2_i;
        dc_acc.aux = dc_acc_isr.aux;
        dc_acc.iso = dc_acc_isr.iso;
        dc_acc_isr.n = 0;
        dc_acc_isr.batt_v = 0.0f;
        dc_acc_isr.hv_i = 0.0f;
        dc_acc_isr.hv_v = 0.0f;
        dc_acc_isr.pv1_v = 0.0f;
        dc_acc_isr.pv2_v = 0.0f;
        dc_acc_isr.bus_v = 0.0f;
        dc_acc_isr.pv1_i = 0.0f;
        dc_acc_isr.pv2_i = 0.0f;
        dc_acc_isr.aux = 0.0f;
        dc_acc_isr.iso = 0.0f;
        os_post_isr(3, 1);
    }
}

/* 3F2A2A */
void eps_vctl_clear(void)
{
    eps_vctl_blk.pi_v.e = 0.0f;
    eps_vctl_blk.pi_v.u = 0.0f;
    eps_vctl_blk.pi_v.i = 0.0f;
    eps_vctl_blk.pi_v.e1 = 0.0f;
    eps_vctl_blk.pi_i.u = 0.0f;
    eps_vctl_blk.pi_i.i = 0.0f;
    eps_vctl_blk.pi_i.e1 = 0.0f;
    eps_vctl_blk.duty = 0.0f;
    eps_vctl_blk.v_peak = 0.0f;
    eps_vctl_blk.i_ref = 0.0f;
    eps_vctl_blk.ramp_done = 0;
}

/* 3F2A49 */
void grid_ictl_clear(void)
{
    q_loop.ref_sum = 0.0f;
    q_loop.meas_sum = 0.0f;
    q_loop.e = 0.0f;
    q_loop.u = 0.0f;
    grid_ictl_blk.pi_bus.e = 0.0f;
    grid_ictl_blk.pi_bus.i = 0.0f;
    grid_ictl_blk.pi_bus.u = 0.0f;
    grid_ictl_blk.amp_cmd = 0.0f;
    grid_ictl_blk.i_ref_q = 0.0f;
    grid_ictl_blk.i_ref_p = 0.0f;
    grid_ictl_blk.i_ref = 0.0f;
    grid_ictl_blk.i_err = 0.0f;
    grid_ictl_blk.res.in = 0.0f;
    grid_ictl_blk.res.y = 0.0f;
    grid_ictl_blk.res.out = 0.0f;
    grid_ictl_blk.v_cmd = 0.0f;
    var_C019++;
    if (var_C019 >= 430) {
        var_C019 = 0;
    }
    grid_ictl_blk.res.buf[var_C019] = 0.0f;
}

/* 3F2A83 */
void relay_drive(void)
{
    if (relay_ctl.relay_a == 1) {
        if (grid_pll.n == (unsigned long)var_C015 || grid_pll.n == (unsigned long)var_C016) {
            GpioDataRegs.GPASET.bit.GPIO31 = 1;
        }
        relay_ctl.relay_a_count++;
        if (var_C01B * 50 < relay_ctl.relay_a_count) {
            relay_ctl.relay_a = 2;
            relay_ctl.relay_a_count = 0;
        }
    } else if (relay_ctl.relay_a == 2) {
        GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
    }
    if (relay_ctl.relay_b == 1) {
        GpioDataRegs.GPASET.bit.GPIO21 = 1;
    } else if (relay_ctl.relay_b == 2) {
        GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO21 = 1;
    }
    if (relay_ctl.relay_c == 1) {
        GpioDataRegs.GPBSET.bit.GPIO53 = 1;
    } else if (relay_ctl.relay_c == 2) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO53 = 1;
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO53 = 1;
    }
}

/* 3F2ADB */
void island_detect_run(void)
{
    if (grid_pll.n == 100) {
        if ((var_CF90 == 5 || var_CF90 == 6) && var_D602.bit.b11 == 1) {
            island_det.in = grid_pll.w * 1000.0f;
            island_detect(&island_det);
            if (island_det.flag == 1) {
                inv_off();
                mppt.rescan = 1;
            }
        } else {
            island_det.in = grid_pll.w * 1000.0f;
            island_det.cnt = 0;
            island_det.flag = 0;
            island_det.out = 0.0f;
            island_det.hist1 = island_det.in;
            island_det.hist2 = island_det.in;
            island_det.hist3 = island_det.in;
        }
    }
}

/* 3F2B1E */
void pv_bus_limit(void)
{
    float loc0;
    if (grid_ictl_blk.slot == 6) {
        if (var_C012 == 1 || var_C013 == 1) {
            if (var_CF90 == 7) {
                loc0 = 100.0f;
            } else if (var_CF90 == 5 || mppt_flags.flags.bit.b14 == 1) {
                loc0 = 200.0f;
            }
            pv_bus_pi.e = grid_ictl_blk.bus_v_ref + loc0 - meas_avg.bus_v;
            pv_bus_pi.p = pv_bus_pi.e * pv_bus_pi.kp;
            pv_bus_pi.i += pv_bus_pi.e * pv_bus_pi.ki;
            if (pv_bus_pi.i < -1350.0f) {
                pv_bus_pi.i = -1350.0f;
            } else if (pv_bus_pi.i > 1350.0f) {
                pv_bus_pi.i = 1350.0f;
            }
            pv_bus_pi.u = pv_bus_pi.p + pv_bus_pi.i;
            if (pv_bus_pi.u < -1350.0f) {
                pv_bus_pi.u = -1350.0f;
            } else if (pv_bus_pi.u > 1350.0f) {
                pv_bus_pi.u = 1350.0f;
            }
        } else {
            pv_bus_pi.i = 0.0f;
            pv_bus_pi.u = 0.0f;
        }
        if (meas_avg.pv1_v_ref > 5700.0f) {
            meas_avg.pv1_v_ref = 5700.0f;
        } else if (meas_avg.pv1_v_ref < 1200.0f) {
            meas_avg.pv1_v_ref = 1200.0f;
        }
        if (meas_avg.pv2_v_ref > 5700.0f) {
            meas_avg.pv2_v_ref = 5700.0f;
        } else if (meas_avg.pv2_v_ref < 1200.0f) {
            meas_avg.pv2_v_ref = 1200.0f;
        }
    }
}

/* 3F2BF4 */
void pv1_ctrl(void)
{
    if (var_C012 == 1 && 0 == fault_words.fault_grid1.bit.b3) {
        if (meas_avg.pv_ramp_tick == 0) {
            pv_phase[0].i_ceiling += 10.0f;
            if (pv_phase[0].i_ceiling > pv_phase[0].i_limit) {
                pv_phase[0].i_ceiling = pv_phase[0].i_limit;
            }
        }
        if (grid_ictl_blk.slot == 0) {
            if (cfg.pv_bus_mode != 0) {
                pv_phase[0].pi_bus.e = grid_ictl_blk.bus_v_ref - meas_avg.bus_v_filt;
                if (pv_phase[0].pi_bus.e >= 200.0f) {
                    pv_phase[0].pi_bus.e = 200.0f;
                } else if (pv_phase[0].pi_bus.e <= -200.0f) {
                    pv_phase[0].pi_bus.e = -200.0f;
                }
                pi_step(&pv_phase[0].pi_bus);
                pv_phase[0].v_loop_out = pv_phase[0].pi_bus.u;
            } else {
                pv_phase[0].pi_v.e = meas_avg.pv1_v - meas_avg.pv1_v_ref;
                pi_step(&pv_phase[0].pi_v);
                pv_phase[0].v_loop_out = pv_phase[0].pi_v.u;
                if (pv_phase[0].v_loop_out - pv_phase[0].i_ceiling > 5.0f) {
                    pv_phase[0].v_loop_out = pv_phase[0].i_ceiling + 5.0f;
                }
                if (pv_phase[0].v_loop_out > pv_phase[0].i_limit) {
                    pv_phase[0].v_loop_out = pv_phase[0].i_limit;
                } else if (pv_phase[0].v_loop_out < 0.0f) {
                    pv_phase[0].v_loop_out = 0.0f;
                }
            }
            pv_phase[0].i_ref = pv_phase[0].v_loop_out;
        }
        if (pv_phase[0].i_ref > pv_bus_pi.u) {
            pv_phase[0].i_ref = pv_bus_pi.u;
        }
        if (meas_fast.pv1_i > 300.0f) {
            pv_phase[0].pi_i.ki = 0.002f;
        } else if (meas_fast.pv1_i < 200.0f) {
            pv_phase[0].pi_i.ki = 0.012f;
        }
        pv_phase[0].pi_i.e = pv_phase[0].i_ref - meas_fast.pv1_i;
        pi_step(&pv_phase[0].pi_i);
        pv_phase[0].duty = pv_phase[0].pi_i.u;
        pv_phase[0].cmp = (unsigned int)pv_phase[0].duty;
        pv_phase[0].cmp_pending = 1;
    }
}

/* 3F2CDA */
void pv2_ctrl(void)
{
    if (var_C013 == 1 && 0 == fault_words.fault_grid1.bit.b3) {
        if (meas_avg.pv_ramp_tick == 0) {
            pv_phase[1].i_ceiling += 10.0f;
            if (pv_phase[1].i_ceiling > pv_phase[1].i_limit) {
                pv_phase[1].i_ceiling = pv_phase[1].i_limit;
            }
        }
        if (grid_ictl_blk.slot == 1) {
            if (cfg.pv_bus_mode != 0) {
                pv_phase[1].pi_bus.e = grid_ictl_blk.bus_v_ref - meas_avg.bus_v_filt;
                if (pv_phase[1].pi_bus.e >= 200.0f) {
                    pv_phase[1].pi_bus.e = 200.0f;
                } else if (pv_phase[1].pi_bus.e <= -200.0f) {
                    pv_phase[1].pi_bus.e = -200.0f;
                }
                pi_step(&pv_phase[1].pi_bus);
                pv_phase[1].v_loop_out = pv_phase[1].pi_bus.u;
            } else {
                pv_phase[1].pi_v.e = meas_avg.pv2_v - meas_avg.pv2_v_ref;
                pi_step(&pv_phase[1].pi_v);
                pv_phase[1].v_loop_out = pv_phase[1].pi_v.u;
                if (pv_phase[1].v_loop_out - pv_phase[1].i_ceiling > 5.0f) {
                    pv_phase[1].v_loop_out = pv_phase[1].i_ceiling + 5.0f;
                }
                if (pv_phase[1].v_loop_out > pv_phase[1].i_limit) {
                    pv_phase[1].v_loop_out = pv_phase[1].i_limit;
                } else if (pv_phase[1].v_loop_out < 0.0f) {
                    pv_phase[1].v_loop_out = 0.0f;
                }
            }
            pv_phase[1].i_ref = pv_phase[1].v_loop_out;
        }
        if (dsp_settings.pv_input_mode == 4) {
            pv_phase[1].i_ref = pv_phase[0].i_ref;
        }
        if (pv_phase[1].i_ref > pv_bus_pi.u) {
            pv_phase[1].i_ref = pv_bus_pi.u;
        }
        if (meas_fast.pv2_i > 300.0f) {
            pv_phase[1].pi_i.ki = 0.002f;
        } else if (meas_fast.pv2_i < 200.0f) {
            pv_phase[1].pi_i.ki = 0.012f;
        }
        pv_phase[1].pi_i.e = pv_phase[1].i_ref - meas_fast.pv2_i;
        pi_step(&pv_phase[1].pi_i);
        pv_phase[1].duty = pv_phase[1].pi_i.u;
        pv_phase[1].cmp = (unsigned int)pv_phase[1].duty;
        pv_phase[1].cmp_pending = 1;
    }
}

/* 3F2DCC */
void meas_avg8(void)
{
    grid_ictl_blk.slot++;
    meas_avg.pv1_v_acc += meas_fast.pv1_v;
    meas_avg.pv2_v_acc += meas_fast.pv2_v;
    meas_avg.bus_v_acc += meas_fast.bus_v;
    meas_avg.hv_v_acc += meas_fast.hv_v;
    meas_avg.batt_v_acc += meas_fast.batt_v;
    meas_avg.pv1_i_acc += meas_fast.pv1_i;
    meas_avg.pv2_i_acc += meas_fast.pv2_i;
    if (grid_ictl_blk.slot >= 8) {
        grid_ictl_blk.slot = 0;
        meas_avg.bus_v_z2 = meas_avg.bus_v_z1;
        meas_avg.bus_v_z1 = meas_avg.bus_v;
        meas_avg.pv1_v = meas_avg.pv1_v_acc * 0.125f * meas_avg.pv1_v_k;
        meas_avg.pv2_v = meas_avg.pv2_v_acc * 0.125f * meas_avg.pv2_v_k;
        meas_avg.bus_v = meas_avg.bus_v_acc * 0.125f * meas_avg.bus_v_k;
        meas_avg.hv_v = meas_avg.hv_v_acc * 0.125f;
        meas_avg.pv1_i = meas_avg.pv1_i_acc * 0.125f;
        meas_avg.pv2_i = meas_avg.pv2_i_acc * 0.125f;
        meas_avg.batt_v = meas_avg.batt_v_acc * 0.125f;
        meas_avg.pv1_v_acc = 0.0f;
        meas_avg.pv2_v_acc = 0.0f;
        meas_avg.bus_v_acc = 0.0f;
        meas_avg.hv_v_acc = 0.0f;
        meas_avg.pv1_i_acc = 0.0f;
        meas_avg.pv2_i_acc = 0.0f;
        meas_avg.batt_v_acc = 0.0f;
        if (dsp_settings.grid_60hz == 1) {
            meas_avg.bus_v_filt = meas_avg.bus_v_filt * 1.4570312f - meas_avg.bus_v_filt_z1 * 0.5307617f + meas_avg.bus_v * 0.76538086f - meas_avg.bus_v_z1 * 1.4570312f + meas_avg.bus_v_z2 * 0.76538086f;
            meas_avg.bus_v_filt_z2 = meas_avg.bus_v_filt_z1;
            meas_avg.bus_v_filt_z1 = meas_avg.bus_v_filt;
        } else {
            meas_avg.bus_v_filt = meas_avg.bus_v_filt * 1.5371094f - meas_avg.bus_v_filt_z1 * 0.5905762f + meas_avg.bus_v * 0.79541016f - meas_avg.bus_v_z1 * 1.5371094f + meas_avg.bus_v_z2 * 0.79541016f;
            meas_avg.bus_v_filt_z2 = meas_avg.bus_v_filt_z1;
            meas_avg.bus_v_filt_z1 = meas_avg.bus_v_filt;
        }
        if (meas_avg.bus_v_filt > 0.0f) {
            dcdc_ref.duty_ff = (float)(int)var_C00B * meas_avg.hv_v / meas_avg.bus_v_filt;
        }
    }
}

/* 3F2F12 */
void fast_fault_check(void)
{
    if (fabsf(meas_fast.grid_v) > 3960.0f) {
        var_C000 = 1;
        var_C017++;
        if (var_C017 > 76) {
            var_C017 = 0;
            fault_words.fault_grid1.bit.b12 = 1;
        }
    } else {
        var_C017 = 0;
    }
    if (fabsf(meas_fast.inv_i) > 350.0f && var_CF90 >= 5) {
        var_C000 = 2;
        EPwm1Regs.AQCSFRC.bit.CSFA = 1;
        EPwm1Regs.AQCSFRC.bit.CSFB = 1;
        var_C01C = 0;
        mppt.rescan = 1;
        pv_ctrl_reset();
    }
    if (meas_avg.bus_v > dsp_settings.bus_ov_limit) {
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
    if (fabsf(meas_fast.hv_i) > 2000.0f) {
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
    } else if (fabsf(meas_fast.hv_i) < 1000.0f) {
        var_C01A = 0;
    }
    if (meas_fast.hv_v > 4000.0f) {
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
            fault_words.fault_batt.bit.b5 = 1;
        }
    }
    leak_fast_acc.count++;
    leak_fast_acc.sum += meas_fast.leak_i;
    if (leak_fast_acc.count >= 10) {
        ac.leak_fast_k = leak_fast_acc.sum * 0.0001f;
        leak_fast_acc.sum = 0.0f;
        leak_fast_acc.count = 0;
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
    eps_vctl_blk.n++;
    if (eps_vctl_blk.n > eps_vctl_blk.len) {
        eps_vctl_blk.n = 0;
    }
    eps_vctl_blk.theta += rating_params.grid_omega_step;
    if (eps_vctl_blk.theta < 0.0f) {
        eps_vctl_blk.theta = 6.2831855f + eps_vctl_blk.theta;
    } else if (eps_vctl_blk.theta > 6.2831855f) {
        eps_vctl_blk.theta = eps_vctl_blk.theta - 6.2831855f;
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
        ac_sums.grid_v_sq = ac_sums_isr.grid_v_sq;
        ac_sums.leak_i_sq = ac_sums_isr.leak_i_sq;
        ac_sums.n_grid = ac_sums_isr.n_grid;
        ac_sums.inv_v_sq = ac_sums_isr.inv_v_sq;
        ac_sums.grid_i_sq = ac_sums_isr.grid_i_sq;
        ac_sums.dc_sum = ac_sums_isr.dc_sum;
        ac_sums.grid_p = ac_sums_isr.grid_p;
        ac_sums_isr.grid_v_sq = 0.0f;
        ac_sums_isr.leak_i_sq = 0.0f;
        ac_sums_isr.inv_v_sq = 0.0f;
        ac_sums_isr.grid_i_sq = 0.0f;
        ac_sums_isr.dc_sum = 0.0f;
        ac_sums_isr.grid_p = 0.0f;
        ac_sums_isr.n_grid = 0;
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
            var_C00D = (int)(grid_ictl_blk.v_cmd * grid_ictl_blk.mod_gain);
            inv_pwm_update();
            pwm34_release();
        } else if (var_CF8F.bit.b15 == 1) {
            grid_ictl_blk.v_cmd = meas_fast.grid_v;
            var_C00D = (int)(grid_ictl_blk.v_cmd * grid_ictl_blk.mod_gain);
            inv_pwm_update();
            pwm34_release();
        } else if (var_CF90 == 7 || var_CF90 == 8) {
            grid_ictl_clear();
            eps_vctl_run();
            var_C00D = (int)(eps_vctl_blk.duty * eps_vctl_blk.mod_gain);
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
    if ((meas_avg.bus_v + 100.0f > dc_meas.bus_v_ref || power_limits.precharge_step == 2) && var_CF90 >= 5) {
        power_limits.precharge_step = 3;
    }
    if (power_limits.precharge_step == 2 && var_CF90 == 1 && grid_ictl_blk.slot == 2) {
        if (var_C012 == 1) {
            pv_phase[0].pi_precharge.e = grid_ictl_blk.bus_v_ref - meas_avg.bus_v_filt;
            if (pv_phase[0].pi_precharge.e >= 200.0f) {
                pv_phase[0].pi_precharge.e = 200.0f;
            } else if (pv_phase[0].pi_precharge.e <= -200.0f) {
                pv_phase[0].pi_precharge.e = -200.0f;
            }
            pi_step(&pv_phase[0].pi_precharge);
            pv_phase[0].cmp = (unsigned int)pv_phase[0].pi_precharge.u;
            pv_phase[0].cmp_pending = 1;
        }
        if (var_C013 == 1) {
            pv_phase[1].pi_precharge.e = grid_ictl_blk.bus_v_ref - meas_avg.bus_v_filt;
            if (pv_phase[1].pi_precharge.e >= 200.0f) {
                pv_phase[1].pi_precharge.e = 200.0f;
            } else if (pv_phase[1].pi_precharge.e <= -200.0f) {
                pv_phase[1].pi_precharge.e = -200.0f;
            }
            pi_step(&pv_phase[1].pi_precharge);
            pv_phase[1].cmp = (unsigned int)pv_phase[1].pi_precharge.u;
            pv_phase[1].cmp_pending = 1;
        }
    }
    if (power_limits.precharge_step == 3 && (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1)) {
        meas_avg.pv1_v_ref = mppt.pv1_ref;
        meas_avg.pv2_v_ref = mppt.pv2_ref;
        meas_avg.pv_ramp_tick++;
        if (meas_avg.pv_ramp_tick > eps_vctl_blk.len) {
            meas_avg.pv_ramp_tick = 0;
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
    if (pv_phase[0].cmp_pending == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFA = 0;
        EPwm1Regs.CMPA.half.CMPA = var_C00B - pv_phase[0].cmp;
        pv_phase[0].cmp_pending = 0;
    }
    if (pv_phase[1].cmp_pending == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFB = 0;
        EPwm1Regs.CMPB = var_C00B - pv_phase[1].cmp;
        pv_phase[1].cmp_pending = 0;
    }
    dc_acc_step();
    eps_rms_accum();
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}
