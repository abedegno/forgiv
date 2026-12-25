// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
int inv_cmp_a;
unsigned int inv_on = 0;
unsigned int relay_sync_a = 0;
unsigned int relay_sync_b = 0;
unsigned int ecap_valid_count;
unsigned int pv1_boost_on;
unsigned int pv2_boost_on;
unsigned int hv_oc_count = 0;
unsigned int grid_cycle_samples = 384;
unsigned int grid_buf_clear_idx = 0;
unsigned int grid_vpk_count = 0;
unsigned int hv_ov_count = 0;
unsigned int dcdc_start_ok_i = 0;
unsigned int state_trace = 0;
unsigned int bms_hr15_i = 0;
unsigned int hr4000_value = 0;
int inv_duty;
unsigned int tz_trip_count = 0;
unsigned int ctl_unused2 = 0;
unsigned int ctl_unused3 = 0;
unsigned int ctl_unused1 = 0;
int pwm_period = 2343;
unsigned int leak_current_i = 0;
unsigned int leak_mean_i = 0;
unsigned int fast_trip_code = 0;
unsigned int conv_mode = 0;
int inv_cmp_b;
unsigned int dcdc_duty;
unsigned int soft_start_phase = 0;
float pll_cos;
unsigned long ecap_delta;
float pll_sin;
unsigned long ecap_last;
unsigned long ecap_period;
struct leak_fast_acc_t leak_fast_acc;
struct relay_ctl_t relay_ctl;
/* ebss-end */

/* The control loop's samples per grid cycle, 384 at 50 Hz or 320 at 60 Hz (19.2 kHz), and the two
   sample numbers, half a cycle apart, at which relay A may switch. */
void grid_freq_setup(unsigned int is_60hz)
{
    if (is_60hz == 0) {
        DINT;
        grid_cycle_samples = 384;
        relay_sync_a = 40;
        relay_sync_b = (grid_cycle_samples >> 1) + relay_sync_a;
        EINT;
    } else if (is_60hz == 1) {
        DINT;
        grid_cycle_samples = 320;
        relay_sync_a = grid_cycle_samples + 7;
        relay_sync_b = (grid_cycle_samples >> 1) + 7;
        EINT;
    }
}

/* Sets up the two PV boost controllers' PI blocks and limits. */
void pv_ctrl_init(void)
{
    struct pv_phase_t *p;
    unsigned int i;
    i = 0;
    memset(&pv_phase[0].i_ceiling, 0, 86);
    memset(&pv_phase[1].i_ceiling, 0, 86);
    for (i = 0; i < 2; i++) {
        p = &pv_phase[i];
        p->pi_precharge.kp = 0.01f;
        p->pi_precharge.ki = 0.01f;
        p->pi_precharge.umax = 800.0f;
        p->pi_precharge.umin = 0.0f;
        p->pi_bus.kp = 0.12f;
        p->pi_bus.ki = 0.0217f;
        p->pi_bus.umax = 1350.0f;
        p->pi_bus.umin = 0.0f;
        p->pi_v.kp = 0.08f;
        p->pi_v.ki = 0.003f;
        p->pi_v.umax = 1350.0f;
        p->pi_v.umin = 0.0f;
        p->pi_i.kp = 0.2f;
        p->pi_i.ki = 0.012f;
        p->pi_i.umax = 2108.0f;
        p->pi_i.umin = 0.0f;
        p->i_ceiling = 0.0f;
    }
    pv1_boost_on = 0;
    pv2_boost_on = 0;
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
    pwm_period = 2343;
    pv_bus_pi.kp = 2.32f;
    pv_bus_pi.p = 0.0f;
    pv_bus_pi.ki = 0.08f;
    pv_bus_pi.i = 0.0f;
    pv_bus_pi.u = 0.0f;
    pv_bus_pi.x0C = 0.0f;
}

/* Clears the PV boost controllers' state. */
void pv_ctrl_reset(void)
{
    pv1_boost_on = 0;
    pv2_boost_on = 0;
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

/* Sets up the PLL, the island detector, the reactive current loop and the grid current
   controller. */
void grid_ctrl_init(void)
{
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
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
    inv_duty = 0;
    inv_cmp_b = 0;
    inv_cmp_a = 0;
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
    for (spare1 = 0; spare1 < 430; spare1++) {
        grid_ictl_blk.res.buf[spare1] = 0.0f;
    }
}

/* Takes the run request away from the bridge. */
void inv_off(void)
{
    inv_on = 0;
    state_flags.bit.bridge_start_grid = 0;
    state_flags.bit.bridge_start_eps = 0;
}

/* PV boost 1 off and its controllers cleared. */
void pv1_stop(void)
{
    pv1_boost_on = 0;
    pv_phase[0].cmp = 0;
    pv_phase[0].v_loop_out = 0.0f;
    pv_phase[0].pi_v.e1 = 0.0f;
    pv_phase[0].pi_v.i = 0.0f;
    pv_phase[0].pi_v.u = 0.0f;
    pv_phase[0].duty = 0.0f;
    pv_phase[0].pi_i.e1 = 0.0f;
    pv_phase[0].pi_i.i = 0.0f;
    pv_phase[0].pi_i.u = 0.0f;
    EPwm1Regs.CMPA.half.CMPA = pwm_period + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
}

/* PV boost 2 off and its controllers cleared. */
void pv2_stop(void)
{
    pv2_boost_on = 0;
    pv_phase[1].cmp = 0;
    pv_phase[1].v_loop_out = 0.0f;
    pv_phase[1].pi_v.e1 = 0.0f;
    pv_phase[1].pi_v.i = 0.0f;
    pv_phase[1].pi_v.u = 0.0f;
    pv_phase[1].duty = 0.0f;
    pv_phase[1].pi_i.e1 = 0.0f;
    pv_phase[1].pi_i.i = 0.0f;
    pv_phase[1].pi_i.u = 0.0f;
    EPwm1Regs.CMPB = pwm_period + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* Both PV boosts off and their controllers cleared. */
void pv_stop_all(void)
{
    pv1_boost_on = 0;
    pv2_boost_on = 0;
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
    EPwm1Regs.CMPA.half.CMPA = pwm_period + 10;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.CMPB = pwm_period + 10;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
}

/* The gains and limits of the DC/DC stage's PI blocks. */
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

/* The hardware trip: forces every bridge off, stops the converter, sets fault_grid1.tz_trip, asks
   for a PV rescan and clears the trip latches. It switches its own interrupt off; epwm_trip_clear
   turns that on again at the next start. */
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
    soft_start_phase = SSP_OFF;
    conv_mode = CONV_OFF;
    soft_start_state = SS_OFF;
    inv_off();
    mppt.rescan = RESCAN_REQUEST;
    fault_words.fault_grid1.bit.tz_trip = 1;
    tz_trip_count++;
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

/* One step of the off-grid voltage controller. */
void eps_vctl_run(void)
{
    if (eps_cfg.bit.eps_allowed == 1) {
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

/* One step of the grid current controller. */
void grid_ictl_run(void)
{
    grid_ictl_blk.i_meas = meas_fast.inv_i;
    grid_ictl_blk.v_ff = meas_fast.grid_v + grid_v_hist.lead;
    grid_ictl_blk.bus_v = meas_avg.bus_v_filt;
    grid_ictl_blk.sin_ref = pll_sin;
    grid_ictl_blk.cos_ref = pll_cos;
    grid_ictl_blk.mode = cfg.pv_bus_mode;
    grid_ictl_blk.n = grid_pll.n;
    grid_ictl_blk.len = grid_pll.period;
    grid_ictl_blk.island_inj = island_det.out;
    grid_ictl_blk.q_corr = q_loop.u;
    grid_ictl(&grid_ictl_blk);
}

/* The bridge duty as the two half bridges' compare values. */
void inv_pwm_update(void)
{
    if (inv_duty > pwm_period) {
        inv_duty = pwm_period;
    } else if (-pwm_period > inv_duty) {
        inv_duty = -pwm_period;
    }
    inv_cmp_b = inv_duty;
    inv_cmp_a = inv_duty + pwm_period;
    if (inv_cmp_a >= pwm_period) {
        inv_cmp_a = pwm_period;
        EPwm3Regs.CMPCTL.bit.LOADAMODE = 0;
        EPwm3Regs.CMPCTL.bit.LOADBMODE = 0;
    } else if (inv_cmp_a <= 0) {
        inv_cmp_a = 0;
        EPwm3Regs.CMPCTL.bit.LOADAMODE = 1;
        EPwm3Regs.CMPCTL.bit.LOADBMODE = 1;
    }
    if (inv_cmp_b >= pwm_period) {
        inv_cmp_b = pwm_period;
        EPwm4Regs.CMPCTL.bit.LOADAMODE = 0;
        EPwm4Regs.CMPCTL.bit.LOADBMODE = 0;
    } else if (inv_cmp_b <= 0) {
        inv_cmp_b = 0;
        EPwm4Regs.CMPCTL.bit.LOADAMODE = 1;
        EPwm4Regs.CMPCTL.bit.LOADBMODE = 1;
    }
    EPwm4Regs.CMPA.half.CMPA = inv_cmp_b;
    EPwm3Regs.CMPA.half.CMPA = inv_cmp_a;
}

/* One step of the PLL, with the sine and cosine for the controllers. */
void grid_pll_run(void)
{
    grid_pll.in = meas_fast.grid_v * 0.1f;
    pll_step(&grid_pll);
    pll_sin = grid_pll.s;
    pll_cos = grid_pll.c;
}

/* One step of the reactive current loop. */
void q_loop_run(void)
{
    q_loop.in = grid_ictl_blk.q_cmd;
    q_loop.i_in = meas_fast.inv_i;
    q_loop.cos_in = pll_cos;
    q_loop.n = grid_pll.n;
    q_loop_step(&q_loop);
}

/* The isolated DC/DC stage's PWM (ePWM7 and 8) from the soft start duty, while the soft start
   ramps or is done. With batt_cal_request only ePWM7 switches. Else both are forced low at a set
   point of the period. */
void iso_dcdc_pwm(void)
{
    if (soft_start_phase == SSP_RAMP || (soft_start_phase & 50) == 50) {
        EPwm7Regs.CMPA.half.CMPA = dcdc_ref.soft_duty;
        EPwm7Regs.CMPB = ISO_PWM_PERIOD - dcdc_ref.soft_duty;
        EPwm8Regs.CMPA.half.CMPA = ISO_PWM_PERIOD - dcdc_ref.soft_duty;
        EPwm8Regs.CMPB = dcdc_ref.soft_duty;
        if (batt_cal_request != 0) {
            EPwm8Regs.AQCSFRC.bit.CSFA = 1;
            EPwm8Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.AQCSFRC.bit.CSFA = 0;
            EPwm7Regs.AQCSFRC.bit.CSFB = 0;
        } else {
            pwm78_release();
        }
    } else if (EPwm8Regs.TBCTR > ISO_DUTY_FULL && EPwm8Regs.TBCTR < ISO_DUTY_FULL + 100) {
        pwm78_force_low();
        dcdc_ref.soft_duty = 1;
        EPwm7Regs.CMPA.half.CMPA = dcdc_ref.soft_duty;
        EPwm7Regs.CMPB = ISO_PWM_PERIOD - dcdc_ref.soft_duty;
        EPwm8Regs.CMPA.half.CMPA = ISO_PWM_PERIOD - dcdc_ref.soft_duty;
        EPwm8Regs.CMPB = dcdc_ref.soft_duty;
    }
}

/* One step of the DC/DC stage. In the running modes: the current controller, with the duty held in
   700 to 2300 of 2343 counts. With low_batt_wake, after the soft start and the precharge: a PI
   that brings the battery to 56.0 V, duty 1 to 700. Else off. The second PI there (wake_bus_pi,
   bus at 320.0 V) is worked out and not used. */
void converter_mode(void)
{
    float duty;
    duty = 0.0f;
    if (conv_mode == OP_GRID_PV || conv_mode == OP_GRID_BATT) {
        dcdc_cc.mode = DCDC_GRID;
    } else if (conv_mode == OP_EPS_PV || conv_mode == OP_EPS_BATT) {
        dcdc_cc.mode = DCDC_EPS;
    } else {
        dcdc_cc.mode = DCDC_OFF;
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
    dcdc_cc.batt_full = fault_words.batt_blocks.bit.batt_full;
    dcdc_cc.slot = grid_ictl_blk.slot;
    dcdc_cc.bms_mode = dsp_settings.battery_type;
    dcdc_start_ok_i = dcdc_cc.start_ok;
    if (dcdc_cc.mode != DCDC_OFF && low_batt_wake == 0) {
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
        dcdc_duty = (unsigned int)(dcdc_cc.duty + 0.5f);
        EPwm5Regs.CMPA.half.CMPA = *(volatile unsigned int *)&dcdc_duty;
        pwm5_release();
    } else if (low_batt_wake == 1 && dcdc_ref.soft_duty == ISO_DUTY_FULL && power_limits.precharge_step == PRECHARGE_READY) {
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
        duty = dcdc_ref.wake_batt_pi.u;
        if (duty > 700.0f) {
            duty = 700.0f;
        } else if (duty < 1.0f) {
            duty = 1.0f;
        }
        EPwm5Regs.CMPA.half.CMPA = (unsigned int)duty;
    } else {
        pwm5_force_off();
        dcdc_ctrl_clear();
    }
}

/* Clears the DC/DC controller. */
void dcdc_ctrl_clear(void)
{
    dcdc_duty = 0;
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

/* The ADC results, each the mean of two conversions less its offset, scaled: voltages in 0.1 V,
   inv_i in 0.1 A, the PV and hv_i currents in 0.01 A, the residual current in mA. Also
   grid_v_hist.lead: 1.5625 times the second difference of the grid voltage, low-passed and held
   inside +-10.0 V. */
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
    adc_ch.adc13_raw.v = (adc_dma_buf[13] + adc_dma_buf[29] >> 1) - 2048;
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

/* The EPS sums of squares; handed to task 1 (EV1_EPS_PERIOD) at the end of an EPS cycle. */
void eps_rms_accum(void)
{
    ac_sums_isr.eps_i_sq += meas_fast.inv_i * meas_fast.inv_i;
    ac_sums_isr.eps_v_sq += meas_fast.eps_v * meas_fast.eps_v;
    ac_sums_isr.eps_p += meas_fast.eps_v * meas_fast.inv_i;
    ac_sums_isr.n_eps++;
    if (eps_cycle_done == 1) {
        ac_sums.eps_i_sq = ac_sums_isr.eps_i_sq;
        ac_sums.eps_v_sq = ac_sums_isr.eps_v_sq;
        ac_sums.eps_p = ac_sums_isr.eps_p;
        ac_sums.n_eps = ac_sums_isr.n_eps;
        ac_sums_isr.eps_p = 0.0f;
        ac_sums_isr.eps_v_sq = 0.0f;
        ac_sums_isr.eps_i_sq = 0.0f;
        ac_sums_isr.n_eps = 0;
        eps_cycle_done = 0;
        os_post_isr(TASK_AC_MEAS, EV1_EPS_PERIOD);
    }
}

/* The grid sums of squares; cleared while the grid is lost. */
void grid_rms_accum(void)
{
    if (0 == state_flags.bit.grid_lost) {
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

/* The DC sums; handed to task 3 (EV3_DC_SUMS) after a grid cycle's worth of samples. */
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
    dc_acc_isr.leak_i += meas_fast.leak_i_slow;
    dc_acc_isr.iso += meas_fast.iso_v;
    dc_acc_isr.n++;
    if (dc_acc_isr.n >= grid_cycle_samples) {
        dc_acc.n = dc_acc_isr.n;
        dc_acc.batt_v = dc_acc_isr.batt_v;
        dc_acc.hv_i = dc_acc_isr.hv_i;
        dc_acc.hv_v = dc_acc_isr.hv_v;
        dc_acc.pv1_v = dc_acc_isr.pv1_v;
        dc_acc.pv2_v = dc_acc_isr.pv2_v;
        dc_acc.bus_v = dc_acc_isr.bus_v;
        dc_acc.pv1_i = dc_acc_isr.pv1_i;
        dc_acc.pv2_i = dc_acc_isr.pv2_i;
        dc_acc.leak_i = dc_acc_isr.leak_i;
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
        dc_acc_isr.leak_i = 0.0f;
        dc_acc_isr.iso = 0.0f;
        os_post_isr(TASK_MEASURE, EV3_DC_SUMS);
    }
}

/* Clears the EPS voltage controller's PIs and outputs. Its repetitive buffer is not cleared here
   but in eps_vctl_init. */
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

/* Clears the grid current controller and the reactive current loop, and one entry of the
   repetitive buffer per call (430 calls for all). */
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
    grid_buf_clear_idx++;
    if (grid_buf_clear_idx >= 430) {
        grid_buf_clear_idx = 0;
    }
    grid_ictl_blk.res.buf[grid_buf_clear_idx] = 0.0f;
}

/* The relay outputs, once a sample: A on GPIO31, B on GPIO21, C on GPIO53. A closes only at a set
   point of the grid cycle; 50 cycles later it goes to RELAY_PULSED, where the pin is toggled on
   every sample. */
void relay_drive(void)
{
    if (relay_ctl.relay_a == RELAY_ON) {
        if (grid_pll.n == (unsigned long)relay_sync_a || grid_pll.n == (unsigned long)relay_sync_b) {
            GpioDataRegs.GPASET.bit.GPIO31 = 1;
        }
        relay_ctl.relay_a_count++;
        if (grid_cycle_samples * 50 < relay_ctl.relay_a_count) {
            relay_ctl.relay_a = RELAY_PULSED;
            relay_ctl.relay_a_count = 0;
        }
    } else if (relay_ctl.relay_a == RELAY_PULSED) {
        GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
    }
    if (relay_ctl.relay_b == RELAY_ON) {
        GpioDataRegs.GPASET.bit.GPIO21 = 1;
    } else if (relay_ctl.relay_b == RELAY_PULSED) {
        GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1;
    } else {
        GpioDataRegs.GPACLEAR.bit.GPIO21 = 1;
    }
    if (relay_ctl.relay_c == RELAY_ON) {
        GpioDataRegs.GPBSET.bit.GPIO53 = 1;
    } else if (relay_ctl.relay_c == RELAY_PULSED) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO53 = 1;
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO53 = 1;
    }
}

/* Runs the island detector once a cycle on the PLL's frequency when grid_func.island_detect_on is
   set; a detection stops the bridge and asks for a PV rescan. */
void island_detect_run(void)
{
    if (grid_pll.n == 100) {
        if ((op_state == OP_GRID_PV || op_state == OP_GRID_BATT) && grid_func.bit.island_detect_on == 1) {
            island_det.in = grid_pll.w * 1000.0f;
            island_detect(&island_det);
            if (island_det.flag == 1) {
                inv_off();
                mppt.rescan = RESCAN_REQUEST;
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

/* On control slot 6: a PI on the bus voltage that limits the PV boosts' current to 13.50 A at
   most. It aims at the bus reference plus 10.0 V in EPS or 20.0 V on grid, so it acts when the bus
   rises above that. Also holds the PV voltage references inside 120.0 V to 570.0 V. */
void pv_bus_limit(void)
{
    float margin;
    if (grid_ictl_blk.slot == 6) {
        if (pv1_boost_on == 1 || pv2_boost_on == 1) {
            if (op_state == OP_EPS_PV) {
                margin = 100.0f;
            } else if (op_state == OP_GRID_PV || mppt_flags.flags.bit.pv_trial == 1) {
                margin = 200.0f;
            }
            pv_bus_pi.e = grid_ictl_blk.bus_v_ref + margin - meas_avg.bus_v;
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

/* PV boost 1: PV voltage loop (or bus voltage loop in pv_bus_mode) and current loop. */
void pv1_ctrl(void)
{
    if (pv1_boost_on == 1 && 0 == fault_words.fault_grid1.bit.b3) {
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

/* PV boost 2, as pv1_ctrl. */
void pv2_ctrl(void)
{
    if (pv2_boost_on == 1 && 0 == fault_words.fault_grid1.bit.b3) {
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
        if (dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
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

/* Means over eight samples, the notch filter on the bus voltage (one set of coefficients for 50 Hz
   and one for 60 Hz) and the DC/DC feed-forward duty. Both feedback terms of the notch use the
   last output: bus_v_filt_z1 equals it, and bus_v_filt_z2 is written and never read. D922 has the
   same. */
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
            dcdc_ref.duty_ff = (float)(int)pwm_period * meas_avg.hv_v / meas_avg.bus_v_filt;
        }
    }
}

/* The checks of every sample; fast_trip_code names the last one that acted. Grid peak over 396.0 V
   for more than 76 samples; output over 35.0 A; bus over bus_ov_limit; hv_i over 20.00 A twice;
   hv_v over 400.0 V five times; any battery fault. Also the mean of ten residual current samples
   for rcmu_fast_check. */
void fast_fault_check(void)
{
    if (fabsf(meas_fast.grid_v) > 3960.0f) {
        fast_trip_code = FT_GRID_PEAK;
        grid_vpk_count++;
        if (grid_vpk_count > 76) {
            grid_vpk_count = 0;
            fault_words.fault_grid1.bit.grid_volt = 1;
        }
    } else {
        grid_vpk_count = 0;
    }
    if (fabsf(meas_fast.inv_i) > 350.0f && op_state >= OP_GRID_PV) {
        fast_trip_code = FT_INV_CURRENT;
        EPwm1Regs.AQCSFRC.bit.CSFA = 1;
        EPwm1Regs.AQCSFRC.bit.CSFB = 1;
        inv_on = 0;
        mppt.rescan = RESCAN_REQUEST;
        pv_ctrl_reset();
    }
    if (meas_avg.bus_v > dsp_settings.bus_ov_limit) {
        fast_trip_code = FT_BUS_OV;
        soft_start_phase = SSP_OFF;
        conv_mode = CONV_OFF;
        low_batt_wake = 0;
        EALLOW;
        EPwm5Regs.TZFRC.bit.OST = 1;
        EDIS;
        pv_stop_all();
        inv_off();
        os_post_isr(TASK_STATE, EV0_STOP);
    }
    if (fabsf(meas_fast.hv_i) > 2000.0f) {
        low_batt_wake = 0;
        fast_trip_code = FT_DCDC_CURRENT;
        hv_oc_count++;
        if (hv_oc_count >= 2) {
            hv_oc_count = 0;
            soft_start_phase = SSP_OFF;
            conv_mode = CONV_OFF;
            EALLOW;
            EPwm5Regs.TZFRC.bit.OST = 1;
            EDIS;
            os_post_isr(TASK_STATE, EV0_STOP);
        }
    } else if (fabsf(meas_fast.hv_i) < 1000.0f) {
        hv_oc_count = 0;
    }
    if (meas_fast.hv_v > 4000.0f) {
        low_batt_wake = 0;
        fast_trip_code = FT_HV_OV;
        hv_ov_count++;
        if (hv_ov_count >= 5) {
            hv_ov_count = 0;
            soft_start_phase = SSP_OFF;
            conv_mode = CONV_OFF;
            EALLOW;
            EPwm5Regs.TZFRC.bit.OST = 1;
            EDIS;
            fault_words.fault_batt.bit.start_or_hv_ov = 1;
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
    if (has_batt_fault() == 1 && low_batt_wake == 0) {
        fast_trip_code = FT_BATT_FAULT;
        soft_start_phase = SSP_OFF;
        conv_mode = CONV_OFF;
        soft_start_state = SS_OFF;
    }
}

/* The EPS angle, its cycle flag and its sample index. */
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
        eps_cycle_done = 1;
    }
}

/* The capture of a grid zero crossing: the period in 90 MHz counts, held at 25 ms (40 Hz) at most,
   and the grid sums handed to task 1 (EV1_GRID_PERIOD). */
void grid_period_isr(void)
{
    unsigned long t;
    t = ECap1Regs.CAP1;
    ecap_delta = t - ecap_last;
    if (ECap1Regs.ECFLG.bit.CEVT1 == 1) {
        ecap_last = t;
        if (ecap_valid_count < 100) {
            ecap_valid_count++;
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
        if (ecap_delta > 2250000) {
            ecap_period = 2250000;
        } else {
            ecap_period = ecap_delta;
        }
        GpioDataRegs.GPATOGGLE.bit.GPIO10 = 1;
        os_post_isr(TASK_AC_MEAS, EV1_GRID_PERIOD);
    }
    ECap1Regs.ECCLR.bit.CTROVF = 1;
    ECap1Regs.ECCLR.bit.INT = 1;
    ECap1Regs.ECCLR.bit.CEVT1 = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

/* The control loop, once per ADC sequence: measurements, PLL, checks, DC/DC stage, bridge,
   relays and PV boosts. */
void control_isr(void)
{
    do {
    } while (!(AdcRegs.ADCINTFLG.all & 0x1));
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    adc_scale();
    meas_avg8();
    grid_pll_run();
    island_detect_run();
    if (state_flags.bit.bridge_start_grid == 1 || state_flags.bit.bridge_start_eps == 1) {
        state_flags.bit.bridge_start_grid = 0;
        state_flags.bit.bridge_start_eps = 0;
        inv_on = 1;
        epwm_trip_clear();
    }
    iso_dcdc_pwm();
    fast_fault_check();
    converter_mode();
    grid_angle_update();
    if (inv_on == 1 || state_flags.bit.bridge_test == 1) {
        if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
            eps_vctl_clear();
            grid_ictl_run();
            inv_duty = (int)(grid_ictl_blk.v_cmd * grid_ictl_blk.mod_gain);
            inv_pwm_update();
            pwm34_release();
        } else if (state_flags.bit.bridge_test == 1) {
            grid_ictl_blk.v_cmd = meas_fast.grid_v;
            inv_duty = (int)(grid_ictl_blk.v_cmd * grid_ictl_blk.mod_gain);
            inv_pwm_update();
            pwm34_release();
        } else if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
            grid_ictl_clear();
            eps_vctl_run();
            inv_duty = (int)(eps_vctl_blk.duty * eps_vctl_blk.mod_gain);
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
    if ((meas_avg.bus_v + 100.0f > dc_meas.bus_v_ref || power_limits.precharge_step == PRECHARGE_READY) && op_state >= OP_GRID_PV) {
        power_limits.precharge_step = PRECHARGE_RUN;
    }
    if (power_limits.precharge_step == PRECHARGE_READY && op_state == OP_START && grid_ictl_blk.slot == 2) {
        if (pv1_boost_on == 1) {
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
        if (pv2_boost_on == 1) {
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
    if (power_limits.precharge_step == PRECHARGE_RUN && (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1)) {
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
    if (pv1_boost_on == 0) {
        pv1_stop();
    }
    if (pv2_boost_on == 0) {
        pv2_stop();
    }
    if (pv_phase[0].cmp_pending == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFA = 0;
        EPwm1Regs.CMPA.half.CMPA = pwm_period - pv_phase[0].cmp;
        pv_phase[0].cmp_pending = 0;
    }
    if (pv_phase[1].cmp_pending == 1) {
        EPwm1Regs.AQCSFRC.bit.CSFB = 0;
        EPwm1Regs.CMPB = pwm_period - pv_phase[1].cmp;
        pv_phase[1].cmp_pending = 0;
    }
    dc_acc_step();
    eps_rms_accum();
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}
