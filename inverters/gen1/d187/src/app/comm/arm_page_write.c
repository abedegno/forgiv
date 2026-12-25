// cflags: -Ooff
#include "app.h"

/* Settings page 6: power and battery calibration, a BMS request to pass on, ramp rates,
   function bits. */
void arm_page6(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    unsigned int w;
    pos = 0;
    v = 0;
    w = 0;
    pos = start;
    switch (start) {
    case 8:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_power = v;
        limitu(&cfg.cal_power, CAL_MAX, CAL_MIN);
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 16:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_batt_v = v;
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        break;
    case 20:
        v = arm_rx_frame[pos] & 255;
        if (v == 1) {
            bms_request.pending = 1;
            bms_req_addr = arm_rx_frame[21] & 255;
            bms_req_function = arm_rx_frame[22] & 255;
            bms_req_reg_hi = arm_rx_frame[23] & 255;
            bms_req_reg_lo = arm_rx_frame[24] & 255;
            bms_request.count_hi = arm_rx_frame[25] & 255;
            bms_request.count_lo = arm_rx_frame[26] & 255;
        }
        break;
    case 28:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.cal_d819 = v;
        limitu(&cfg.cal_d819, CAL_MAX, CAL_MIN);
        break;
    case 30:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.ofr_delay = v;
        break;
    case 32:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.q_pt1_tau = v;
        break;
    case 34:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.power_ramp_rate = v;
        limitu(&cfg2.power_ramp_rate, 30000, 10);
        break;
    case 36:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg.ofr_recover_delay = v;
        break;
    case 38:
        v = arm_rx_frame[pos] & 255;
        if (v <= 1) {
            grid_func.bit.export_limit_on = v;
        }
        break;
    case 39:
        v = arm_rx_frame[pos] & 255;
        if (v <= 1) {
            grid_func.bit.ofr_hold_lowest = v;
        }
        break;
    case 40:
        v = arm_rx_frame[pos] & 255;
        if (v <= 4) {
            cfg.pv_mode_cfg = v;
        }
        break;
    case 41:
        w += arm_rx_frame[pos++] << 8 & 0xff00;
        w += arm_rx_frame[pos] & 255;
        break;
    }
}

/* Settings page 7: ramp rate, nominal voltage, battery power and current limits, forced charge
   and discharge, fast trip limits, EPS enable, schedule and target SoC. */
void arm_page7(unsigned int start)
{
    unsigned int pos;
    unsigned int v;
    unsigned int on;
    pos = 0;
    v = 0;
    on = 0;
    pos = start;
    switch (start) {
    case 8:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.power_ramp_rate_reconnect = v;
        limitu(&cfg2.power_ramp_rate_reconnect, 30000, 10);
        break;
    case 10:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        if (v <= 2500 && op_state < OP_UPDATE) {
            rating_params.grid_v_nominal = (float)v;
        }
        break;
    case 12:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        rating_params.batt_chg_power_max = (float)(unsigned long)(v * 10);
        limitf(&rating_params.batt_chg_power_max, 60000.0f, 10000.0f);
        rating_params.batt_dis_power_max = 3000.0f + rating_params.batt_chg_power_max;
        break;
    case 14:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        ac.batt_max_charge_current = (float)(unsigned long)(v * 100);
        limitf(&ac.batt_max_charge_current, 8000.0f, 1000.0f);
        break;
    case 16:
        v = arm_rx_frame[pos] & 255;
        dsp_settings.charge_target_soc_now = v;
        limitu(&dsp_settings.charge_target_soc_now, 100, 20);
        break;
    case 17:
        v = arm_rx_frame[pos] & 255;
        if (v > 200) {
            v = 200;
        }
        dsp_settings.grid_import_amps = v;
        break;
    case 18:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        dsp_settings.hr312 = v;
        break;
    case 20:
        v = arm_rx_frame[pos] & 255;
        limitu(&v, 100, 0);
        rating_params.force_charge_pct = (float)v;
        break;
    case 21:
        v = arm_rx_frame[pos] & 255;
        limitu(&v, 100, 0);
        rating_params.force_discharge_pct = (float)v;
        break;
    case 22:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.fast_trip_v_low_set = v;
        break;
    case 24:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        cfg2.fast_trip_v_high_set = v;
        break;
    case 26:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        on = v & 1;
        eps_cfg.bit.import_limit_on = (v & 64) >> 6;
        if (batt_cal_request == 1 || soc_flags.bit.low_batt_latch == 1 || run_status.bit.eps_locked_out == 1) {
            on = 0;
        } else {
            on = 1;
        }
        DINT;
        eps_cfg.bit.b14 = 1;
        eps_cfg.bit.eps_allowed = on;
        EINT;
        break;
    case 28:
        v = arm_rx_frame[pos] & 255;
        cfg2.sched_window = v;
        break;
    case 29:
        v = arm_rx_frame[pos++] << 8 & 0xff00;
        v |= arm_rx_frame[pos] & 255;
        hr4000_value = v;
        break;
    case 31:
        v = arm_rx_frame[pos] & 255;
        if (batt_cal_stage != 0) {
            v = 0;
        }
        cfg2.enable_charge_target = v;
        break;
    case 32:
        v = arm_rx_frame[pos] & 255;
        if (v > 100) {
            v = 100;
        }
        cfg2.charge_target_soc = v;
        break;
    }
}
