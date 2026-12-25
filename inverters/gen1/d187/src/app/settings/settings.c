// cflags: -Ooff
#include "app.h"

/* The settings before the ARM has sent any. */
void settings_defaults(void)
{
    cfg.pv_start_voltage = 1200;
    cfg2.ofr_it_param = 24;
    cfg2.active_power_rate = 100;
    cfg2.reactive_power_rate = 100;
    cfg.v_10_min_protection = 2520;
    cfg2.pf_curve_p1 = 255;
    cfg2.pf_curve_pf1 = 20000;
    cfg2.pf_curve_p2 = 255;
    cfg2.pf_curve_pf2 = 20000;
    cfg2.pf_curve_p3 = 255;
    cfg2.pf_curve_pf3 = 20000;
    cfg2.pf_curve_p4 = 255;
    cfg2.pf_curve_pf4 = 20000;
    cfg2.qu_v_high1 = 2484;
    cfg2.qu_v_high2 = 2530;
    cfg2.qu_v_low1 = 2116;
    cfg2.qu_v_low2 = 2070;
    cfg.cal_batt_v = 1024;
    cfg.cal_hv_i = 1024;
    cfg.cal_pv1_v = 1024;
    cfg.cal_pv1_i = 1024;
    cfg.cal_pv2_v = 1024;
    cfg.cal_pv2_i = 1024;
    cfg.cal_pv1_p = 1024;
    cfg.cal_pv2_p = 1024;
    cfg.cal_grid_v = 1024;
    cfg.x11 = 1024;
    cfg.x12 = 1024;
    cfg.cal_power = 1024;
    cfg.cal_d819 = 1024;
    cfg.x14 = 1024;
    cfg.x15 = 1024;
    cfg.x16 = 1024;
    cfg.x17 = 1024;
    cfg.cal_bus_v = 1024;
    cfg.pv_mode_cfg = 0;
    cfg.dci_limit = 1100;
    cfg.v_ac_high_in = 2620;
    cfg.v_ac_low_in = 1860;
    cfg.v_ac_high_out = 2640;
    cfg.v_ac_low_out = 1850;
    cfg.f_ac_high_in = 5151;
    cfg.f_ac_low_in = 4750;
    cfg.f_ac_high_out = 5200;
    cfg.f_ac_low_out = 4500;
    cfg.v_ac_high_in_time = 50;
    cfg.v_ac_low_in_time = 50;
    cfg.v_ac_high_out_time = 5;
    cfg.v_ac_low_out_time = 5;
    cfg.f_ac_high_in_time = 50;
    cfg.f_ac_low_in_time = 50;
    cfg.f_ac_high_out_time = 5;
    cfg.f_ac_low_out_time = 5;
    cfg.x33 = 150;
    cfg.dci_trip_time = 150;
    cfg2.power_ramp_rate_reconnect = 1000;
    cfg2.power_ramp_rate = 1000;
    cfg.ofr_delay = 10;
    cfg.ofr_recover_delay = 0;
    cfg.ofr_recover_freq = 5010;
    cfg2.q_pt1_tau = 150;
    cfg.qu_q_max = 438;
    cfg2.fast_trip_v_low_set = 1150;
    cfg2.fast_trip_v_high_set = 2760;
}

/* One preset for each rating code (dsp_settings.preset_index); the codes with no rating share preset_none. */
void (*const rating_preset_tbl[9])(void) = {
    preset_none, preset_2kw, preset_3kw, preset_3k6w, preset_4k6w,
    preset_5kw, preset_none, preset_none, preset_none,
};

/* The preset of the rating code, and the countdown of the next start: the restart delay after a
   grid fault, else the start time. */
void rating_apply(void)
{
    if (dsp_settings.preset_index != 0) {
        fault_words.fault_stop1.bit.no_rating = 0;
    } else {
        fault_words.fault_stop1.bit.no_rating = 1;
    }
    limitu(&dsp_settings.preset_index, 6, 1);
    if (run_status.bit.grid_tripped == 1 && cfg.pv_bus_mode == 0) {
        dsp_settings.connect_countdown = cfg.inverter_restart_delay * 50;
        if (autotest.state != AT_OFF) {
            dsp_settings.connect_countdown = 1500;
        }
    } else {
        dsp_settings.connect_countdown = cfg.inverter_start_time * 50;
    }
    limitu(&dsp_settings.connect_countdown, 30000, 1500);
    (*rating_preset_tbl[dsp_settings.preset_index])();
}
