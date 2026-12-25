// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int fast_trip_release_count = 0;
unsigned int rocof_samples = 0;
unsigned int qu_locked_in = 0;
unsigned int it_volt_out_count = 0;
unsigned int volt_ok_count = 0;
unsigned int uf_in_count = 0;
unsigned int dci_over_count = 0;
unsigned int dci_over_it_count = 0;
unsigned int ov_step_count = 0;
unsigned int of_recover_count = 0;
unsigned int pf_code_lag_min = 0;
unsigned int of_start_count = 0;
unsigned int grid_unused;
unsigned int prot_in_high;
unsigned int prot_in_low;
unsigned int prot_out_high;
unsigned int start_ramp_count = 0;
unsigned int volt_watt_old_count = 0;
unsigned int prot_freq = 0;
unsigned int volt_watt_old_active = 0;
unsigned int pf_code_lead_max = 0;
unsigned int pf_code_lag_max = 0;
unsigned int volt_watt_count = 0;
unsigned int volt_watt_active = 0;
unsigned int ofr_it_delay_ms = 0;
unsigned int pf_curve_locked_in = 0;
unsigned int task4_pass_count = 0;
unsigned int v10min_slots = 0;
unsigned int autotest_time_limit = 0;
unsigned int autotest_wait_count = 0;
unsigned int autotest_time_margin = 0;
unsigned int prot_out_low;
unsigned int grid_v_10min;
unsigned int v10min_samples = 0;
unsigned int dci_start_count = 0;
unsigned int autotest_step = 0;
unsigned int v10min_slot = 0;
unsigned int dci_trim_count = 0;
unsigned int of_out_count = 0;
unsigned int v10min_ov_count = 0;
unsigned int freq_ok_count = 0;
unsigned int qu_lock_out_count = 0;
unsigned int ov_in_count = 0;
unsigned int fast_trip_active = 0;
unsigned int prot_volt = 0;
unsigned int ofr_it_zone = 0;
unsigned int ofr_reduced = 0;
unsigned int ofr_recover_count = 0;
unsigned int ofr_active = 0;
unsigned int ov_step_period = 0;
unsigned int ofr_it_zone_prev = 0;
unsigned int ofr_start_count = 0;
unsigned int cosphi_p_locked_in = 0;
unsigned int uv_in_count = 0;
unsigned int uv_out_count = 0;
unsigned int uf_recover_count = 0;
unsigned int uf_start_count = 0;
unsigned int ov_force_mode_prev = 0;
unsigned int pf_code_lead_min = 0;
unsigned int ofr_it_reset_count = 0;
unsigned int grid_present_count = 0;
unsigned int v10min_it_count = 0;
unsigned int ov_out_count = 0;
unsigned int it_volt_in_count = 0;
unsigned int ov_290v_count = 0;
unsigned int of_in_count = 0;
unsigned int uf_out_count = 0;
float uf_power_prev = 0;
float pv_over_limit_prev = 0;
float uf_f_stop = 0;
float uf_power = 0;
float resp_power_at_start = 0;
float p_by_q_out = 0;
float qu_lockin_out = 0;
float fixed_pf = 1.0f;
float rocof_sum = 0;
float dci_trim = 0;
float q_fixed_pf_out = 0;
float q_percent_out = 0;
float pf_curve_pf = 1.0f;
float qu_fixed_v_filt = 0;
float cosphi_p_pf = 1.0f;
float q_cmd_prev = 0;
float dci_filt = 0;
float rocof_x_prev = 0;
float import_power_filt = 0;
float amps_per_watt = 0;
float import_power_limit = 0;
float export_limit_out = 0;
float start_ramp_power = 0;
float q_mode_out = 0;
float qu_v_filt = 0;
float import_power_room = 0;
float qu_curve_out = 0;
float export_limit_off = 0;
float volt_watt_v_filt = 0;
float pv_over_limit = 0;
float of_f_start = 0;
float volt_watt_v2_filt = 0;
float volt_watt_out = 0;
float volt_watt_old_out = 0;
float uf_f_start = 0;
float rate_limit_out = 0;
float ofr_power_at_start = 0;
float ofr_limit = 0;
float ofr_target = 0;
float ov_power = 0;
float cosphi_p_load = 0;
unsigned long v10min_sum = 0;
float cosphi_p_q = 0;
float q_pf_curve_out = 0;
float rocof_x = 0;
float ofr_lowest = 0;
float of_power = 0;
float ov_power_step = 0;
float of_power_prev = 0;
float of_f_stop = 0;
float ov_power_min = 0;
struct fast_trip_t fast_trip;
struct rocof_det_t rocof_det;
struct autotest_t autotest;
struct freq_resp_t freq_resp;
unsigned int v10min_buf[200] = {2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300};
/* ebss-end */

/* The first word of the application: into the boot loader's start code. */
void app_entry(void)
{
    start();
}

/* The grid task, once a tick: timers, voltage and frequency protection, RCMU, DC injection,
   auto test, reactive power and the power limits. */
void task4(void)
{
    unsigned long ev;
    task4_pass_count = 0;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM_TICK) {
            ctl_timers_tick();
            grid_v_10min_update();
            grid_volt_protect();
            grid_freq_protect();
            rcmu_step();
            dci_control();
            grid_v_fast_trip();
            autotest_run();
            reactive_power_update();
            power_limits_update();
            freq_resp_run();
        }
    }
}

/* The counters that run with task 4, in passes of 20 ms: start-up passes (up to 500), auto test
   time in ms and the delay of the over-frequency response of grid code 4 in ms. */
void ctl_timers_tick(void)
{
    if (task4_pass_count < 500) {
        task4_pass_count++;
    } else {
        task4_pass_count = 500;
    }
    if (autotest.state == AT_RUNNING) {
        autotest.time_ms += 20;
    }
    if (ofr_it.delay_run == 1) {
        ofr_it_delay_ms += 20;
        if (ofr_it_delay_ms >= cfg.ofr_delay) {
            ofr_it.delay_done = 1;
        }
    } else {
        ofr_it.delay_done = 0;
        ofr_it_delay_ms = 0;
    }
}

/* The ARM's active power rate (percent) as a limit in 0.1 W. The slope per pass depends on the
   grid code: 50 W for most; power_ramp_rate for code 7; for codes 2, 9, 11 and 13 0.3 W
   (OP_GRID_BATT) or 0.01 % of the rating, or 40 W with grid_func.rate_slope_on in some reactive
   power modes. */
float active_power_rate_limit(void)
{
    if (cfg2.active_power_rate > 100) {
        cfg2.active_power_rate = 100;
    }
    rate_limit_out = (float)cfg2.active_power_rate * rating_params.rated_ac_power * 0.01f;
    if ((grid_code == 3 || grid_code == 12 || grid_code == 8) && grid_func.bit.rate_slope_on == 1) {
        if (rate_limit_out - power_limits.rate_limit_prev > 500.0f) {
            rate_limit_out = power_limits.rate_limit_prev + 500.0f;
        } else if (power_limits.rate_limit_prev - rate_limit_out > 0.0f && power_limits.rate_limit_prev - 500.0f > rate_limit_out) {
            rate_limit_out = power_limits.rate_limit_prev - 500.0f;
        }
    } else if ((grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) && (eps_cfg.bit.b4 == 1 || cfg.q_mode == QM_COSPHI_P || cfg.q_mode == QM_Q_OF_U) && grid_func.bit.rate_slope_on == 1) {
        rate_limit(&rate_limit_out, power_limits.rate_limit_prev, 400.0f, -400.0f);
    } else if (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
        if (op_state == OP_GRID_BATT) {
            rate_limit(&rate_limit_out, power_limits.rate_limit_prev, 3.0f, -3.0f);
        } else {
            rate_limit(&rate_limit_out, power_limits.rate_limit_prev, rating_params.rated_ac_power * 0.0001f, -rating_params.rated_ac_power * 0.0001f);
        }
    } else if (grid_code == 7) {
        rate_limit(&rate_limit_out, power_limits.rate_limit_prev, (float)cfg2.power_ramp_rate * rating_params.rated_ac_power * 3.333e-07f, -(float)cfg2.power_ramp_rate * rating_params.rated_ac_power * 3.333e-07f);
    } else {
        rate_limit(&rate_limit_out, power_limits.rate_limit_prev, 500.0f, -500.0f);
    }
    limitf(&rate_limit_out, rating_params.rated_ac_power, 0.0f);
    power_limits.rate_limit_prev = rate_limit_out;
    return rate_limit_out;
}

/* The active power left beside the reactive power, by the rated power as apparent power. With a
   reactive setpoint at or over the rating it returns the full rating. */
float p_limit_by_q(void)
{
    if (fabsf(q_ref.q_setpoint) < fabsf(rating_params.rated_ac_power)) {
        p_by_q_out = sqrt((rating_params.rated_ac_power + 0.0f) * (rating_params.rated_ac_power + 0.0f) - q_ref.q_setpoint * q_ref.q_setpoint);
    } else {
        p_by_q_out = rating_params.rated_ac_power;
    }
    return p_by_q_out;
}

/* The over-frequency power reduction, in OP_GRID_PV with grid_func.ofr_on. Most codes: the power
   at the start of the event falls with the frequency by the droop; the return waits for
   ofr_recover_freq and ofr_recover_delay and is a slow ramp. Grid code 4 has a branch of its own
   with zones and a delay in ms. */
float ofr_power_limit(void)
{
    float f_start;
    unsigned int spare7; /* match: never used, the image keeps its place on the stack */
    float f_recover;
    unsigned int spare5; /* match: never used, the image keeps its place on the stack */
    float recover_rate;
    unsigned int spare3; /* match: never used, the image keeps its place on the stack */
    float droop;
    unsigned int f_high;
    f_start = 0.0f;
    f_recover = 0.0f;
    recover_rate = 0.0f;
    droop = 0.0f;
    f_high = 0;
    ac.grid_freq_f = (float)(unsigned long)(grid_freq - 1);
    f_start = (float)cfg.ofr_start_freq;
    if (op_state == OP_GRID_PV && grid_func.bit.ofr_on == 1) {
        if (grid_code == 7 || grid_code == 3 || grid_code == 8 || grid_code == 12 || grid_code == 2 || grid_code == 15 || grid_code == 13 || grid_code == 9 || grid_code == 11 || grid_code == 16 || grid_code == 17) {
            f_high = cfg.f_ac_high_in;
            if (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
                f_recover = (float)cfg.ofr_recover_freq;
                droop = (float)cfg.ofr_droop * 0.0001f;
                recover_rate = 0.0000305f;
            } else if (grid_code == 7) {
                f_recover = f_start;
                droop = (float)cfg.ofr_droop * 0.0001f;
                recover_rate = 0.0000305f;
            } else if (grid_code == 3) {
                if (dsp_settings.grid_60hz == 1) {
                    f_recover = 6015.0f;
                    cfg.ofr_recover_delay = 3750;
                } else {
                    f_recover = 5015.0f;
                    cfg.ofr_recover_delay = 15150;
                }
                droop = 0.0049f;
                recover_rate = 0.000055f;
            } else if (grid_code == 8 || grid_code == 12) {
                if (dsp_settings.grid_60hz == 1) {
                    f_recover = 6020.0f;
                    cfg.ofr_recover_delay = 0;
                } else {
                    f_recover = 5020.0f;
                    cfg.ofr_recover_delay = 0;
                }
                if (grid_code == 12) {
                    droop = 0.0055f;
                } else {
                    droop = 0.0019f;
                }
                recover_rate = 0.00003f;
            } else {
                f_recover = f_start;
                cfg.ofr_recover_delay = 15150;
                droop = 0.004f;
                recover_rate = 0.00003f;
            }
            if (ac.grid_freq_f >= f_start && ac.grid_freq_f <= (float)f_high) {
                if (ofr_active == 0) {
                    ofr_start_count++;
                    if (ofr_start_count > cfg.ofr_delay) {
                        ofr_start_count = 0;
                        ofr_active = 1;
                        ofr_reduced = 1;
                        ofr_power_at_start = ac.active_p_filt;
                        if (ofr_power_at_start > rating_params.rated_ac_power) {
                            ofr_power_at_start = rating_params.rated_ac_power;
                        }
                        ofr_lowest = ofr_power_at_start;
                        ofr_target = ofr_lowest;
                    } else {
                        ofr_target = power_limits.out_power_limit;
                        if (ofr_target > rating_params.rated_ac_power) {
                            ofr_target = rating_params.rated_ac_power;
                        }
                        ofr_lowest = ofr_target;
                    }
                } else if (grid_code == 8 || grid_code == 12) {
                    ofr_target = ofr_power_at_start - rating_params.rated_ac_power * droop * (ac.grid_freq_f - f_start);
                } else {
                    ofr_target = ofr_power_at_start - ofr_power_at_start * droop * (ac.grid_freq_f - f_start);
                }
                if (grid_code == 3 || (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) && grid_func.bit.ofr_hold_lowest == 1) {
                    ofr_limit = ofr_target > ofr_lowest ? ofr_lowest : ofr_target;
                    if (ofr_lowest > ofr_target) {
                        ofr_lowest = ofr_target;
                    }
                } else {
                    ofr_limit = ofr_target;
                }
                ofr_recover_count = 0;
            } else if (ac.grid_freq_f >= f_recover && ac.grid_freq_f < f_start) {
                ofr_recover_count = 0;
                if (grid_code != 2 && grid_code != 13 && grid_code != 9 && grid_code != 11 || grid_func.bit.ofr_hold_lowest != 1) {
                    ofr_active = 0;
                    ofr_reduced = 0;
                    ofr_limit = rating_params.rated_ac_power;
                }
            } else if (ac.grid_freq_f < f_recover && ac.grid_freq_f > (float)cfg.f_ac_low_in) {
                if (ofr_active == 0 || !(grid_func.all & GF_OFR_HOLD_LOWEST_M) && (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11)) {
                    ofr_active = 0;
                    ofr_reduced = 0;
                    ofr_limit = rating_params.rated_ac_power;
                } else if ((grid_code == 7 || grid_code == 15 || grid_code == 16 || grid_code == 17) && ofr_reduced == 1) {
                    ofr_reduced = 0;
                    ofr_limit = ofr_lowest;
                } else {
                    ofr_recover_count++;
                    if (ofr_recover_count > cfg.ofr_recover_delay) {
                        ofr_recover_count = cfg.ofr_recover_delay;
                        ofr_limit += rating_params.rated_ac_power * recover_rate;
                        if (ofr_limit >= ofr_power_at_start) {
                            ofr_reduced = 0;
                        }
                        if (ofr_limit > rating_params.rated_ac_power) {
                            ofr_active = 0;
                            ofr_limit = rating_params.rated_ac_power;
                        }
                    }
                }
            } else {
                ofr_limit = rating_params.rated_ac_power;
                ofr_power_at_start = rating_params.rated_ac_power;
                ofr_recover_count = 0;
                ofr_active = 0;
                ofr_reduced = 0;
                ofr_target = 0.0f;
            }
        } else if (grid_code == GRID_CODE_ITALY) {
            cfg.ofr_recover_delay = 15150;
            if (ac.grid_freq_f >= (float)cfg.ofr_start_freq && ac.grid_freq_f < (float)cfg.f_ac_high_out) {
                ofr_it_reset_count = 0;
                ofr_recover_count = 0;
                ofr_it_zone_prev = ofr_it_zone;
                ofr_it_zone = OFR_IT_ABOVE;
                if (ofr_it_zone == (unsigned long)ofr_it_zone_prev) {
                    ofr_it.delay_run = 1;
                    if (ofr_it.delay_done == 1) {
                        if (ofr_active == 0) {
                            ofr_active = 1;
                            ofr_power_at_start = ac.active_p_filt;
                            if (ofr_power_at_start > rating_params.rated_ac_power) {
                                ofr_power_at_start = rating_params.rated_ac_power;
                            }
                        } else if (cfg2.ofr_it_param >= 20 && cfg2.ofr_it_param <= 50) {
                            ofr_lowest = ofr_limit;
                            ofr_target = ofr_power_at_start - ofr_power_at_start * (ac.grid_freq_f - f_start) * 0.0077f;
                            if (ofr_target < ofr_lowest) {
                                ofr_limit = ofr_target;
                            }
                        } else {
                            ofr_limit = power_limits.out_power_limit;
                        }
                    }
                }
            } else if (ac.grid_freq_f > (float)cfg.f_ac_low_out && ac.grid_freq_f < (float)cfg.ofr_start_freq) {
                ofr_it_reset_count = 0;
                ofr_it_zone_prev = ofr_it_zone;
                ofr_it_zone = OFR_IT_BETWEEN;
                if (ofr_it_zone == (unsigned long)ofr_it_zone_prev) {
                    ofr_it.delay_run = 0;
                    if (ofr_active == 0) {
                        ofr_limit = rating_params.rated_ac_power;
                    } else if (ac.grid_freq_f >= 4990.0f && ac.grid_freq_f <= 5010.0f) {
                        ofr_recover_count++;
                        if (ofr_recover_count > cfg.ofr_recover_delay) {
                            ofr_recover_count = cfg.ofr_recover_delay;
                            if (ofr_limit < ofr_power_at_start + 500.0f) {
                                ofr_limit += ofr_power_at_start * 0.000062f;
                            } else {
                                ofr_limit += rating_params.rated_ac_power * (float)cfg2.power_ramp_rate * 6.2e-07f;
                            }
                            if (ofr_limit > rating_params.rated_ac_power) {
                                ofr_limit = rating_params.rated_ac_power;
                                ofr_active = 0;
                            }
                        }
                    }
                }
            } else {
                ofr_limit = rating_params.rated_ac_power;
                ofr_it_zone_prev = ofr_it_zone;
                ofr_it_zone = OFR_IT_OUTSIDE;
                if (ofr_it_zone == (unsigned long)ofr_it_zone_prev) {
                    ofr_it.delay_run = 0;
                    if (ofr_it_reset_count < 30) {
                        ofr_it_reset_count++;
                    } else {
                        ofr_active = 0;
                        ofr_it_reset_count = 0;
                        ofr_target = 0.0f;
                        ofr_lowest = 0.0f;
                    }
                }
            }
        } else {
            ofr_limit = rating_params.rated_ac_power;
        }
    } else {
        ofr_it.delay_run = 0;
        ofr_active = 0;
        ofr_it_zone = 0;
        ofr_recover_count = 0;
        ofr_reduced = 0;
        ofr_power_at_start = rating_params.rated_ac_power;
        ofr_limit = rating_params.rated_ac_power;
    }
    limitf(&ofr_limit, rating_params.rated_ac_power, 0.0f);
    return ofr_limit;
}

/* For grid code 4 on battery (OP_GRID_BATT). Below 49.60 Hz (49.80 Hz in a forced charge)
   resp_power rises, down to 49.10 Hz; above the over-frequency start it falls, up to 51.50 Hz;
   each goes back slowly after 5 to 6.5 minutes within 0.20 Hz of 50 Hz. Above 253.0 V it falls by
   1 % of the charge rating every 70 passes, to -85 %. resp_power is positive towards the grid:
   batt_power_setpoint takes it with the sign turned. */
void freq_response_it(float freq)
{
    if (dsp_settings.batt_force_mode == BATT_FORCE_CHARGE) {
        freq_resp.uf_start = 4980;
    } else {
        freq_resp.uf_start = 4960;
    }
    freq_resp.uf_stop = 4910;
    freq_resp.of_start = cfg.ofr_start_freq;
    freq_resp.of_stop = 5150;
    if (op_state == OP_GRID_BATT && grid_func.bit.ufr_on == 1) {
        if (freq < (float)freq_resp.uf_start) {
            if (freq_resp.uf_active == 0) {
                uf_start_count++;
                if (uf_start_count > freq_resp.uf_delay) {
                    uf_start_count = 0;
                    freq_resp.uf_active = 1;
                    resp_power_at_start = ac.active_p_filt + 2000.0f;
                    uf_power = resp_power_at_start;
                    freq_resp.uf_recover_step = (rating_params.batt_chg_power_max - resp_power_at_start) / 15500.0f;
                    uf_f_start = (float)freq_resp.uf_start;
                    uf_f_stop = (float)freq_resp.uf_stop;
                }
            } else {
                uf_power_prev = uf_power;
                uf_power = resp_power_at_start + (rating_params.batt_chg_power_max - resp_power_at_start) * ((uf_f_start - freq) / (uf_f_start - uf_f_stop));
                limitf(&uf_power, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
                if (uf_power < uf_power_prev) {
                    uf_power = uf_power_prev;
                }
            }
        } else if (freq_resp.uf_active == 0) {
            freq_resp.uf_recover_step = 0.0f;
            uf_start_count = 0;
            uf_recover_count = 0;
            uf_power_prev = 0.0f;
        } else if (fabsf(freq - 5000.0f) < 20.0f) {
            uf_recover_count++;
            if (uf_recover_count > 19500) {
                uf_recover_count = 19500;
                uf_power = uf_power - freq_resp.uf_recover_step;
                if (uf_power <= resp_power_at_start) {
                    uf_power = resp_power_at_start;
                    freq_resp.uf_active = 0;
                }
            }
        } else if (freq - 20.0f > 5000.0f) {
            freq_resp.uf_active = 0;
            uf_recover_count = 0;
        } else {
            uf_recover_count = 0;
        }
    } else {
        freq_resp.uf_active = 0;
        freq_resp.uf_recover_step = 0.0f;
        uf_start_count = 0;
        uf_recover_count = 0;
        uf_power = 0.0f;
        uf_power_prev = 0.0f;
    }
    if (op_state == OP_GRID_BATT && grid_func.bit.ofr_on == 1) {
        if (freq > (float)freq_resp.of_start) {
            if (freq_resp.of_active == 0) {
                of_start_count++;
                if (of_start_count > freq_resp.of_delay) {
                    of_start_count = 0;
                    freq_resp.of_active = 1;
                    resp_power_at_start = ac.active_p_filt + 2000.0f;
                    of_power = resp_power_at_start;
                    freq_resp.of_recover_step = (rating_params.batt_chg_power_max + resp_power_at_start) / 15500.0f;
                    of_f_start = (float)freq_resp.of_start;
                    of_f_stop = (float)freq_resp.of_stop;
                }
            } else {
                of_power_prev = of_power;
                of_power = resp_power_at_start - (rating_params.batt_chg_power_max + resp_power_at_start) * (freq - of_f_start) / (of_f_stop - of_f_start);
                limitf(&of_power, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
                if (of_power > of_power_prev) {
                    of_power = of_power_prev;
                }
            }
        } else if (freq_resp.of_active == 0) {
            freq_resp.of_recover_step = 0.0f;
            of_start_count = 0;
            of_recover_count = 0;
            of_power_prev = 0.0f;
        } else if (fabsf(freq - 5000.0f) < 20.0f) {
            of_recover_count++;
            if (of_recover_count > 15000) {
                of_recover_count = 16000;
                of_power += freq_resp.of_recover_step;
                if (of_power >= resp_power_at_start) {
                    of_power = resp_power_at_start;
                    freq_resp.of_active = 0;
                }
            }
        } else if (freq + 20.0f < 5000.0f) {
            freq_resp.of_active = 0;
            of_power = 0.0f;
        } else {
            of_recover_count = 0;
        }
    } else {
        freq_resp.of_active = 0;
        freq_resp.of_recover_step = 0.0f;
        of_start_count = 0;
        of_recover_count = 0;
        of_power = 0.0f;
        of_power_prev = 0.0f;
    }
    if (op_state == OP_GRID_BATT) {
        if (ac.grid_v > 2530.0f) {
            if (freq_resp.ov_active == 0) {
                freq_resp.ov_active = 1;
                resp_power_at_start = ac.active_p_filt;
                ov_power = ac.active_p_filt;
                ov_power_step = rating_params.batt_chg_power_max * 0.01f;
                ov_power_min = -rating_params.batt_chg_power_max * 0.85f;
                ov_step_period = 70;
                ov_force_mode_prev = dsp_settings.batt_force_mode;
            } else {
                if (ov_force_mode_prev != (unsigned long)dsp_settings.batt_force_mode) {
                    freq_resp.ov_active = 0;
                } else {
                    ov_step_count++;
                    if (ov_step_count >= ov_step_period) {
                        ov_step_count = 0;
                        ov_power = ov_power - ov_power_step;
                        if (ov_power < ov_power_min) {
                            ov_power = ov_power_min;
                        }
                    }
                }
                ov_force_mode_prev = dsp_settings.batt_force_mode;
            }
        } else if (freq_resp.ov_active == 0) {
            ov_power = 0.0f;
            ov_power_min = 0.0f;
            ov_power_step = 0.0f;
            ov_step_period = 0;
        } else {
            ov_step_count++;
            if (ov_step_count >= ov_step_period) {
                ov_step_count = 0;
                ov_power += ov_power_step;
                if (ov_power > resp_power_at_start) {
                    ov_power = resp_power_at_start;
                    freq_resp.ov_active = 0;
                }
            }
        }
    } else {
        freq_resp.ov_active = 0;
        ov_power = 0.0f;
        ov_power_min = 0.0f;
        ov_power_step = 0.0f;
        ov_step_period = 0;
    }
    if (freq_resp.ov_active == 1) {
        freq_resp.resp_power = ov_power;
    } else if (freq_resp.uf_active == 1) {
        freq_resp.resp_power = uf_power;
    } else if (freq_resp.of_active == 1) {
        freq_resp.resp_power = of_power;
    } else {
        freq_resp.resp_power = rating_params.batt_chg_power_max;
    }
    limitf(&freq_resp.resp_power, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
}

/* Runs freq_response_it on grid with code 4, else clears it. */
void freq_resp_run(void)
{
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (grid_code == GRID_CODE_ITALY) {
            freq_response_it(ac.grid_freq_f);
        } else {
            freq_resp.uf_active = 0;
            freq_resp.of_active = 0;
            freq_resp.ov_active = 0;
            freq_resp.resp_power = 0.0f;
        }
    } else {
        freq_resp.uf_active = 0;
        freq_resp.of_active = 0;
        freq_resp.ov_active = 0;
        freq_resp.resp_power = 0.0f;
    }
}

/* The limit from the PV side: less with a PV voltage above pv_derate_voltage (28 % less over 570.0
   V) and, in BATT_FORCE_CHARGE, less by a PI on the PV power over its rating. */
float dc_side_power_limit(void)
{
    float limit;
    float percent;
    limit = 0.0f;
    percent = 0.0f;
    limit = rating_params.rated_ac_power;
    if (dc_meas.pv_v_max > 5700.0f) {
        percent = 28.0f;
    } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage + 400.0f) {
        percent = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.4f;
    } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
        percent = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.2f;
    }
    limitf(&percent, 70.0f, 0.0f);
    limit = limit - percent * limit * 0.01f;
    if (dsp_settings.batt_force_mode == BATT_FORCE_CHARGE) {
        ac.pvp_pi.e = (dc_meas.pv_p - rating_params.pv_power_rated) * 0.01f;
        ac.pvp_pi.kp = 0.3125f;
        ac.pvp_pi.ki = 0.1f;
        ac.pvp_pi.kd = 0.0f;
        ac.pvp_pi.umax = 11500.0f;
        ac.pvp_pi.umin = -11500.0f;
        pi_step(&ac.pvp_pi);
        if (ac.pvp_pi.u > 11500.0f) {
            ac.pvp_pi.u = 11500.0f;
        } else if (ac.pvp_pi.u < -11500.0f) {
            ac.pvp_pi.u = -11500.0f;
        }
        pv_over_limit = rating_params.rated_ac_power - ac.pvp_pi.u;
    } else {
        ac.pvp_pi.i = 0.0f;
        ac.pvp_pi.u = 0.0f;
        pv_over_limit = rating_params.rated_ac_power;
    }
    rate_limit(&pv_over_limit, pv_over_limit_prev, 100.0f, -100.0f);
    limitf(&pv_over_limit, rating_params.rated_ac_power, 0.0f);
    pv_over_limit_prev = pv_over_limit;
    if (limit > pv_over_limit) {
        limit = pv_over_limit_prev;
    }
    limitf(&limit, rating_params.rated_ac_power, 0.0f);
    return limit;
}

/* The limit from the temperatures: 8 percent per degree over the start of derating, not under
   10 percent. */
float temp_derate_limit(void)
{
    float over;
    float heatsink_over;
    float charger_over;
    float limit;
    float percent;
    over = 0.0f;
    heatsink_over = 0.0f;
    charger_over = 0.0f;
    limit = 0.0f;
    percent = 0.0f;
    limit = rating_params.rated_ac_power;
    if (dc_meas.heatsink_temp > rating_params.heatsink_temp_clear) {
        heatsink_over = dc_meas.heatsink_temp - rating_params.heatsink_temp_clear;
    }
    if (dc_meas.charger_temp > rating_params.charger_temp_derate) {
        charger_over = dc_meas.charger_temp - rating_params.charger_temp_derate;
    }
    over = max3f(heatsink_over, charger_over, 0.0f);
    if (over > 0.0f) {
        percent = 100.0f - over * 0.1f * 8.0f;
        limitf(&percent, 100.0f, 10.0f);
        limit = limit * (percent * 0.01f);
    }
    return limit;
}

/* An older volt-watt limit that nothing calls. */
float volt_watt_limit_old(void)
{
    float v_start;
    float step;
    v_start = 0.0f;
    step = 0.0f;
    ac.volt_watt_v = ac.grid_v;
    ac.volt_watt_v2 = ac.grid_v;
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (grid_code == GRID_CODE_ITALY || grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
            v_start = rating_params.grid_v_ref * 1.1f;
            step = rating_params.rated_ac_power * 0.0004167f;
        } else if (grid_code == 13) {
            v_start = rating_params.grid_v_ref * 1.08f;
            step = rating_params.rated_ac_power * 0.0004167f;
        } else {
            if (cfg.v_ac_high_in > 50) {
                v_start = (float)(unsigned long)(cfg.v_ac_high_in - 50);
            } else {
                v_start = rating_params.grid_v_ref * 1.1f;
            }
            step = 20.0f;
        }
        if (ac.volt_watt_v > v_start) {
            if (op_state == OP_GRID_PV) {
                volt_watt_old_count++;
                if (volt_watt_old_count >= 5) {
                    volt_watt_old_count = 0;
                    if (volt_watt_old_active == 0) {
                        volt_watt_old_active = 1;
                        volt_watt_old_out = power_limits.out_power_limit;
                    } else {
                        volt_watt_old_out = volt_watt_old_out - step;
                    }
                    limitf(&volt_watt_old_out, rating_params.rated_ac_power, rating_params.rated_ac_power * 0.22f);
                }
            } else {
                volt_watt_old_count++;
                if (volt_watt_old_count >= 5) {
                    volt_watt_old_count = 0;
                    volt_watt_old_active = 0;
                    volt_watt_old_out += step;
                    if (volt_watt_old_out >= rating_params.rated_ac_power) {
                        volt_watt_old_out = rating_params.rated_ac_power;
                    }
                }
            }
        } else if (ac.volt_watt_v > 2300.0f) {
            volt_watt_old_count++;
            if (volt_watt_old_count > 5) {
                volt_watt_old_count = 0;
                volt_watt_old_active = 0;
                volt_watt_old_out += step;
                if (volt_watt_old_out >= rating_params.rated_ac_power) {
                    volt_watt_old_out = rating_params.rated_ac_power;
                }
            }
        } else if (ac.volt_watt_v < rating_params.grid_low_voltage_derate_threshold) {
            if (rating_params.grid_low_voltage_derate_threshold != 0.0f) {
                volt_watt_old_out = ac.volt_watt_v2 * (rating_params.rated_ac_power / rating_params.grid_low_voltage_derate_threshold);
            }
        } else {
            volt_watt_old_out = rating_params.rated_ac_power;
        }
    } else {
        volt_watt_old_out = rating_params.rated_ac_power;
    }
    return volt_watt_old_out;
}

/* The volt-watt limit. Above 110 % of the reference voltage, with grid_func.volt_watt_on, it steps
   down every fifth pass in OP_GRID_PV (not under 10 % of the rating) but up in any other grid
   state. Between 230.0 V and that start it steps up again. Under the low voltage threshold it
   follows the voltage. Else the rating. */
float volt_watt_limit(void)
{
    float v_start;
    float step;
    v_start = 0.0f;
    step = 0.0f;
    ac.volt_watt_v = ac.grid_v;
    ac.volt_watt_v2 = ac.grid_v;
    volt_watt_v_filt = volt_watt_v_filt * 0.9f + ac.volt_watt_v * 0.1f;
    volt_watt_v2_filt = volt_watt_v2_filt * 0.9f + ac.volt_watt_v2 * 0.1f;
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
            v_start = rating_params.grid_v_ref * 1.1f;
            step = rating_params.rated_ac_power * 0.0004f;
        } else {
            v_start = rating_params.grid_v_ref * 1.1f;
            step = rating_params.rated_ac_power * 0.00029f;
        }
        if (volt_watt_v_filt > v_start) {
            if (grid_func.bit.volt_watt_on == 1) {
                if (op_state == OP_GRID_PV) {
                    volt_watt_count++;
                    if (volt_watt_count >= 5) {
                        volt_watt_count = 0;
                        if (volt_watt_active == 0) {
                            volt_watt_active = 1;
                            volt_watt_out = power_limits.out_power_limit;
                        }
                        volt_watt_out = volt_watt_out - step;
                    }
                } else {
                    volt_watt_count++;
                    if (volt_watt_count >= 5) {
                        volt_watt_count = 0;
                        volt_watt_active = 0;
                        volt_watt_out += step;
                    }
                }
                limitf(&volt_watt_out, rating_params.rated_ac_power, rating_params.rated_ac_power * 0.1f);
            } else {
                volt_watt_out = rating_params.rated_ac_power;
            }
        } else if (volt_watt_v_filt > 2300.0f) {
            volt_watt_count++;
            if (volt_watt_count > 5) {
                volt_watt_count = 0;
                volt_watt_active = 0;
                volt_watt_out += step;
                if (volt_watt_out >= rating_params.rated_ac_power) {
                    volt_watt_out = rating_params.rated_ac_power;
                }
            }
        } else if (volt_watt_v_filt < rating_params.grid_low_voltage_derate_threshold) {
            if (rating_params.grid_low_voltage_derate_threshold != 0.0f) {
                volt_watt_out = ac.volt_watt_v2 * (rating_params.rated_ac_power / rating_params.grid_low_voltage_derate_threshold);
            }
        } else {
            volt_watt_out = rating_params.rated_ac_power;
        }
    } else {
        volt_watt_out = rating_params.rated_ac_power;
    }
    return volt_watt_out;
}

/* The export limit. With grid_func.export_limit_on, outside a forced charge: the inverter's power
   plus the meter's import plus grid_port_max_power, filtered, so that the export stays at that
   value. With the meter lost it moves to grid_port_max_power by 0.5 % of the rating a pass. Else
   the rating. */
float export_power_limit(void)
{
    export_limit_off = rating_params.rated_ac_power;
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (grid_func.bit.export_limit_on == 1 && (dsp_settings.batt_force_mode == BATT_FOLLOW || dsp_settings.batt_force_mode == BATT_FORCE_DISCHARGE)) {
            if (fault_words.batt_blocks.bit.meter_lost == 1) {
                export_limit_out += rating_params.rated_ac_power * 0.005f;
                if (export_limit_out > fabsf(rating_params.grid_port_max_power)) {
                    export_limit_out = fabsf(rating_params.grid_port_max_power);
                }
            } else {
                dsp_settings.inv_power_abs = fabsf(ac.active_p_filt);
                rating_params.export_target_unfiltered = dsp_settings.inv_power_abs + rating_params.meter_import_power + rating_params.grid_port_max_power;
                limitf(&rating_params.export_target_unfiltered, rating_params.rated_ac_power, 0.0f);
                rating_params.export_target_filtered += (rating_params.export_target_unfiltered - rating_params.export_target_filtered) * 0.03f;
                limitf(&rating_params.export_target_filtered, rating_params.rated_ac_power, 0.0f);
                export_limit_out = rating_params.export_target_filtered;
            }
        } else {
            export_limit_out = export_limit_off;
        }
    } else {
        export_limit_out = export_limit_off;
    }
    return export_limit_out;
}

/* The limit of what the inverter takes from the grid, as a peak current in 0.1 A. With
   eps_cfg.import_limit_on: grid_import_amps (HR101) times the voltage, less what the house takes
   by the meter. Else 107 % of the rating. */
float grid_import_current_limit(void)
{
    float power;
    float amps;
    power = 0.0f;
    amps = (float)dsp_settings.grid_import_amps;
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (eps_cfg.bit.import_limit_on == 1 && 0 == fault_words.batt_blocks.bit.meter_lost && batt_cal_stage == 0) {
            power = amps * ac.grid_v;
            import_power_room = -(ac.active_p_filt + rating_params.meter_import_power - power);
            limitf(&import_power_room, rating_params.rated_ac_power * 1.07f, 0.0f);
            import_power_filt += (import_power_room - import_power_filt) * 0.015f;
            limitf(&import_power_filt, rating_params.rated_ac_power * 1.07f, 0.0f);
            import_power_limit = import_power_filt;
        } else {
            import_power_limit = rating_params.rated_ac_power * 1.07f;
        }
    } else {
        import_power_limit = rating_params.rated_ac_power * 1.07f;
    }
    if (ac.grid_v != 0.0f) {
        amps_per_watt = 1.4142135f / ac.grid_v;
    }
    return import_power_limit * amps_per_watt * 10.0f;
}

/* The ramp of the output power after the start on the grid, a step every fifth pass. The rates are
   in 0.1 % of the rating a minute: power_ramp_rate (HR306), or power_ramp_rate_reconnect (HR302)
   after a grid voltage or frequency trip. Before PV has been detected, or once grid_start_done is
   off, 1/6000 of the rating a pass (2 minutes for all). */
float soft_start_ramp(void)
{
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        if (power_limits.grid_start_done == 1) {
            if (pv_detect_state == PV_DETECTED || op_state == OP_GRID_BATT) {
                start_ramp_count++;
                if (start_ramp_count >= 5) {
                    start_ramp_count = 0;
                    if (0 == run_status.bit.grid_tripped) {
                        if (op_state == OP_GRID_BATT) {
                            start_ramp_power += (float)cfg2.power_ramp_rate * rating_params.batt_chg_power_max * 1.6666667e-06f;
                        } else {
                            start_ramp_power += (float)cfg2.power_ramp_rate * rating_params.rated_ac_power * 1.6666667e-06f;
                        }
                    } else if (op_state == OP_GRID_BATT) {
                        start_ramp_power += (float)cfg2.power_ramp_rate_reconnect * rating_params.batt_chg_power_max * 1.6666667e-06f;
                    } else {
                        start_ramp_power += (float)cfg2.power_ramp_rate_reconnect * rating_params.rated_ac_power * 1.6666667e-06f;
                    }
                }
            } else {
                start_ramp_power += rating_params.rated_ac_power * 0.00016666666f;
            }
        } else {
            start_ramp_power += rating_params.rated_ac_power * 0.00016666666f;
        }
        if (start_ramp_power > rating_params.rated_ac_power) {
            start_ramp_power = rating_params.rated_ac_power;
            run_status.bit.ramp_done = 1;
            if (pv_detect_state == PV_DETECTED) {
                power_limits.grid_start_done = 0;
            }
        }
    } else {
        start_ramp_power = 0.0f;
    }
    return start_ramp_power;
}

/* The lowest of all power limits, as the two current limits of the grid current controller. */
void power_limits_update(void)
{
    unsigned long spare12; /* match: never used, the image keeps its place on the stack */
    unsigned long spare10; /* match: never used, the image keeps its place on the stack */
    unsigned long spare8; /* match: never used, the image keeps its place on the stack */
    float amp_max;
    float amp_min;
    float power;
    float import_min;
    amp_max = 0.0f;
    amp_min = 0.0f;
    power = 0.0f;
    import_min = 0.0f;
    power_limits.lim_soft_start = soft_start_ramp();
    power_limits.lim_dc_side = dc_side_power_limit();
    power_limits.lim_temp = temp_derate_limit();
    power_limits.lim_volt_watt = volt_watt_limit();
    power_limits.lim_spare = rating_params.rated_ac_power;
    power_limits.lim_over_freq = ofr_power_limit();
    power_limits.lim_export = export_power_limit();
    power_limits.out_power_limit = min7f(power_limits.lim_soft_start, power_limits.lim_over_freq, power_limits.lim_temp, power_limits.lim_volt_watt, power_limits.lim_dc_side, rating_params.rated_ac_power, power_limits.lim_spare);
    power_limits.lim_by_q = p_limit_by_q();
    power_limits.lim_active_rate = active_power_rate_limit();
    power_limits.out_power_limit = min3f(power_limits.out_power_limit, power_limits.lim_by_q, power_limits.lim_active_rate);
    if (ac.grid_v != 0.0f) {
        if (power_limits.lim_export < power_limits.out_power_limit) {
            power = power_limits.lim_export * 1.4142135f * 10.0f;
            amp_max = power / ac.grid_v;
            if (amp_max < 5.0f) {
                amp_max = 5.0f;
            }
            power = (power_limits.out_power_limit + ac.grid_pi_out) * 1.4142135f * 10.0f;
            amp_min = -power / ac.grid_v;
            if (amp_min > -5.0f) {
                amp_min = -5.0f;
            }
        } else {
            power = (power_limits.out_power_limit + ac.grid_pi_out) * 1.4142135f * 10.0f;
            amp_max = power / ac.grid_v;
            if (amp_max < 5.0f) {
                amp_max = 5.0f;
            }
            amp_min = -amp_max;
        }
        import_min = -grid_import_current_limit();
        if (amp_min < import_min) {
            amp_min = import_min;
        }
        if (amp_min > -5.0f) {
            amp_min = -5.0f;
        }
        if (cfg2.enable_charge_target == 1) {
            if (run_status.bit.ramp_done == 1 && bms.soc >= cfg2.charge_target_soc) {
                eps_cfg.bit.grid_charge_allowed = 0;
            } else {
                eps_cfg.bit.grid_charge_allowed = 1;
            }
        } else {
            eps_cfg.bit.grid_charge_allowed = 1;
        }
        if (!(eps_cfg.all & EPS_GRID_CHARGE_ALLOWED_M)) {
            amp_min = -5.0f;
        }
        DINT;
        grid_ictl_blk.amp_max = amp_max;
        grid_ictl_blk.amp_min = amp_min;
        EINT;
    }
}

/* The reactive power by q_mode, plus the filter capacitor's own (2 pi f V^2 x 8.4 uF), as the
   reactive current command: a peak in 0.1 A, within 0.8 of grid_current_max, moving 0.1 A a pass.
   */
void reactive_power_update(void)
{
    float q_amps;
    q_amps = 0.0f;
    q_rated_power = rating_params.rated_ac_power;
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        q_ref.q_cap_comp = 6.2831855f * (float)grid_freq * ac.grid_v * ac.grid_v * 0.0000084f * 0.001f;
        switch (cfg.q_mode) {
        case QM_OFF:
            q_mode_out = 0.0f;
            break;
        case QM_FIXED_PF:
            q_mode_out = q_fixed_pf();
            break;
        case QM_COSPHI_P:
            q_mode_out = q_cosphi_p();
            break;
        case QM_PF_CURVE:
            q_mode_out = q_pf_curve();
            break;
        case QM_PERCENT_NEG:
        case QM_PERCENT_POS:
            q_mode_out = q_fixed_percent();
            break;
        case QM_Q_OF_U:
            q_mode_out = q_of_u_lockin(ac.grid_v);
            break;
        case QM_ZERO_7:
            q_mode_out = 0.0f;
            break;
        case QM_FIXED_CURVE_POS:
        case QM_FIXED_CURVE_NEG:
            q_mode_out = q_of_u_fixed(ac.grid_v);
            break;
        default:
            q_mode_out = 0.0f;
            break;
        }
        q_ref.q_setpoint = q_ref.q_cap_comp + q_mode_out;
    } else {
        q_ref.q_setpoint = 0.0f;
        q_ref.q_cap_comp = 0.0f;
        q_mode_out = 0.0f;
    }
    if (0.0f != ac.grid_v) {
        q_amps = 1.4142135f * q_ref.q_setpoint * 10.0f / ac.grid_v;
    }
    limitf(&q_amps, rating_params.grid_current_max * 0.8f, -rating_params.grid_current_max * 0.8f);
    q_cmd_prev = grid_ictl_blk.q_cmd;
    rate_limit(&q_amps, q_cmd_prev, 1.0f, -1.0f);
    DINT;
    grid_ictl_blk.q_cmd = q_amps;
    EINT;
}

/* QM_FIXED_PF: a fixed power factor from power_factor_set. Codes 0 to 2500 and 17500 to 20000 are
   taken, 10000 is 1.0; from 4 % load up. match: `else extra = extra;` is in the image. */
float q_fixed_pf(void)
{
    float extra;
    extra = 0.0f;
    pf_code_lag_max = 20000;
    pf_code_lag_min = 17500;
    pf_code_lead_max = 2500;
    pf_code_lead_min = 0;
    if (ac.load_percent >= 4) {
        if (cfg2.power_factor_set > pf_code_lead_min && cfg2.power_factor_set <= pf_code_lead_max || cfg2.power_factor_set >= pf_code_lag_min && cfg2.power_factor_set <= pf_code_lag_max) {
            fixed_pf = (10000.0f - (float)cfg2.power_factor_set) * 0.0001f;
        } else {
            fixed_pf = 1.0f;
        }
        if (0.0f != fixed_pf) {
            if (cfg2.power_factor_set > 10000) {
                if (ac.active_p_filt > 3000.0f) {
                    extra = 1000.0f;
                }
            } else if (ac.active_p_filt < -3000.0f) {
                extra = 1000.0f;
            } else extra = extra;
            q_fixed_pf_out = ac.active_p_filt * (sqrt(1.0f - fixed_pf * fixed_pf) / fixed_pf) + extra;
        } else {
            q_fixed_pf_out = 0.0f;
        }
    } else {
        fixed_pf = 1.0f;
        q_fixed_pf_out = 0.0f;
    }
    return q_fixed_pf_out;
}

/* QM_COSPHI_P: the power factor falls with the load above 50 percent, to 0.95 (grid codes 3 and 7)
   or 0.9; grid codes 2, 4, 9, 11 and 13 also need the voltage above the lock-in. match: the
   constants added at the end come from the image; what they are for is not visible. */
float q_cosphi_p(void)
{
    float power;
    power = 0.0f;
    cosphi_p_load = (float)ac.load_percent;
    if (grid_code == GRID_CODE_ITALY || grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
        if (ac.grid_v > (float)cfg2.pfp_lock_in_v && cosphi_p_load >= 50.0f) {
            cosphi_p_locked_in = 1;
        } else if (ac.grid_v < (float)cfg2.pfp_lock_out_v || cosphi_p_load < 50.0f) {
            cosphi_p_locked_in = 0;
        }
    } else if (grid_code == 3 || grid_code == 1 || grid_code == 7) {
        if (cosphi_p_load >= 50.0f) {
            cosphi_p_locked_in = 1;
        } else {
            cosphi_p_locked_in = 0;
        }
    }
    if (cosphi_p_locked_in == 1) {
        power = ac.active_p_filt;
        if (cosphi_p_load >= 90.0f) {
            cosphi_p_load = 90.0f;
            if (power >= 0.0f) {
                power = q_rated_power * 0.9f;
            } else {
                power = -q_rated_power * 0.9f;
            }
        }
        if (grid_code == 3 || grid_code == 7) {
            cosphi_p_pf = (1050.0f - cosphi_p_load) * 0.001f;
            limitf(&cosphi_p_pf, 1.0f, 0.95f);
        } else if (grid_code == GRID_CODE_ITALY || grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
            cosphi_p_pf = (1100.0f - (cosphi_p_load + 1.0f) * 2.0f) * 0.001f;
            limitf(&cosphi_p_pf, 1.0f, 0.9f);
        }
        if (0.0f != cosphi_p_pf) {
            cosphi_p_q = power * (sqrt(1.0f - cosphi_p_pf * cosphi_p_pf) / cosphi_p_pf);
        }
    } else {
        cosphi_p_pf = 1.0f;
        cosphi_p_q = 0.0f;
    }
    if (ac.apparent_p_filt > q_rated_power * 0.95f && cfg2.active_power_rate > 95) {
        if (ac.active_p_filt >= 0.0f) {
            cosphi_p_q = 5000.0f + cosphi_p_q;
        } else {
            cosphi_p_q += -4000.0f;
        }
    }
    return cosphi_p_q;
}

/* A point of the power factor curve; between leading and lagging it goes through 1.0. */
float pf_curve_interp(float x, float x1, float y1, float x2, float y2)
{
    float y;
    float x_unity;
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
    float y_unity;
    y = 0.0f;
    x_unity = 0.0f;
    y_unity = 0.0f;
    if (y1 >= 0.0f && y1 <= 2000.0f) {
        y1 = 10000.0f - y1;
    }
    if (y2 >= 0.0f && y2 <= 2000.0f) {
        y2 = 10000.0f - y2;
    }
    if (y1 <= 10000.0f && y2 <= 10000.0f || y1 >= 18000.0f && y2 >= 18000.0f) {
        y = (y2 - y1) * (x - x1) / (x2 - x1) + y1;
    } else {
        if (y1 <= 10000.0f && y2 >= 18000.0f) {
            x_unity = x2 - (x2 - x1) * (20000.0f - y2) / (30000.0f - y1 - y2);
        } else if (y1 >= 18000.0f && y2 <= 10000.0f) {
            x_unity = x2 - (x2 - x1) * (10000.0f - y2) / (30000.0f - y1 - y2);
        }
        if (x >= x1 && x <= x_unity) {
            if (y1 <= 10000.0f && y2 >= 18000.0f) {
                y_unity = 10000.0f;
            } else if (y1 >= 18000.0f && y2 <= 10000.0f) {
                y_unity = 20000.0f;
            }
            y = (y_unity - y1) * (x - x1) / (x_unity - x1) + y1;
        } else if (x > x_unity && x <= x2) {
            if (y1 <= 10000.0f && y2 >= 18000.0f) {
                y_unity = 20000.0f;
            } else if (y1 >= 18000.0f && y2 <= 10000.0f) {
                y_unity = 10000.0f;
            }
            y = (y2 - y_unity) * (x - x_unity) / (x2 - x_unity) + y_unity;
        }
    }
    return y;
}

/* QM_PF_CURVE: the power factor from the four point curve over the load; the voltage lock-in is
   for grid code 4 only. Power factors under 0.8 in the settings are taken as 0.8. */
float q_pf_curve(void)
{
    float spare0; /* match: never used, the image keeps its place on the stack */
    if (grid_code == GRID_CODE_ITALY) {
        if (ac.grid_v > (float)cfg2.pfp_lock_in_v) {
            pf_curve_locked_in = 1;
        } else if (ac.grid_v < (float)cfg2.pfp_lock_out_v) {
            pf_curve_locked_in = 0;
        }
    }
    if (pf_curve_locked_in == 1 || grid_code != GRID_CODE_ITALY) {
        if (cfg2.pf_curve_p1 > 100 || cfg2.pf_curve_p2 > 100 || ac.load_percent < 5) {
            pf_curve_pf = 1.0f;
            q_pf_curve_out = 0.0f;
        } else {
            if (cfg2.pf_curve_pf1 > 2000 && cfg2.pf_curve_pf1 < 10000) {
                cfg2.pf_curve_pf1 = 2000;
            } else if (cfg2.pf_curve_pf1 > 10000 && cfg2.pf_curve_pf1 < 18000) {
                cfg2.pf_curve_pf1 = 18000;
            }
            if (cfg2.pf_curve_pf2 > 2000 && cfg2.pf_curve_pf2 < 10000) {
                cfg2.pf_curve_pf2 = 2000;
            } else if (cfg2.pf_curve_pf2 > 10000 && cfg2.pf_curve_pf2 < 18000) {
                cfg2.pf_curve_pf2 = 18000;
            }
            if (cfg2.pf_curve_pf3 > 2000 && cfg2.pf_curve_pf3 < 10000) {
                cfg2.pf_curve_pf3 = 2000;
            } else if (cfg2.pf_curve_pf3 > 10000 && cfg2.pf_curve_pf3 < 18000) {
                cfg2.pf_curve_pf3 = 18000;
            }
            if (cfg2.pf_curve_pf4 > 2000 && cfg2.pf_curve_pf4 < 10000) {
                cfg2.pf_curve_pf4 = 2000;
            } else if (cfg2.pf_curve_pf4 > 10000 && cfg2.pf_curve_pf4 < 18000) {
                cfg2.pf_curve_pf4 = 18000;
            }
            if (ac.load_percent <= cfg2.pf_curve_p2) {
                                pf_curve_code = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p1, (float)(int)cfg2.pf_curve_pf1, (float)(int)cfg2.pf_curve_p2, (float)(int)cfg2.pf_curve_pf2);
            } else if (cfg2.pf_curve_p3 <= 100 && ac.load_percent > cfg2.pf_curve_p2 && ac.load_percent <= cfg2.pf_curve_p3) {
                                pf_curve_code = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p2, (float)(int)cfg2.pf_curve_pf2, (float)(int)cfg2.pf_curve_p3, (float)(int)cfg2.pf_curve_pf3);
            } else if (cfg2.pf_curve_p4 <= 100 && ac.load_percent > cfg2.pf_curve_p3) {
                                pf_curve_code = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p3, (float)(int)cfg2.pf_curve_pf3, (float)(int)cfg2.pf_curve_p4, (float)(int)cfg2.pf_curve_pf4);
            }
            if (pf_curve_code < 8000.0f) {
                pf_curve_code = 8000.0f;
            } else if (pf_curve_code > 10000.0f && pf_curve_code < 18000.0f) {
                pf_curve_code = 18000.0f;
            }
            if (pf_curve_code >= 8000.0f && pf_curve_code <= 10000.0f) {
                pf_curve_pf = pf_curve_code * 0.0001f;
            } else if (pf_curve_code >= 18000.0f && pf_curve_code <= 20000.0f) {
                pf_curve_pf = (10000.0f - pf_curve_code) * 0.0001f;
            }
            q_pf_curve_out = ac.active_p_filt * (sqrt(1.0f - pf_curve_pf * pf_curve_pf) / pf_curve_pf);
        }
    } else {
        pf_curve_pf = 1.0f;
        q_pf_curve_out = 0.0f;
    }
    return q_pf_curve_out;
}

/* QM_PERCENT_POS and QM_PERCENT_NEG: a share of the rated power, in percent; over 60 it is 0. The
   sign is the mode's. */
float q_fixed_percent(void)
{
    if (cfg2.reactive_power_rate != 0 && cfg2.reactive_power_rate <= 60) {
        if (cfg.q_mode == QM_PERCENT_POS) {
            q_percent_out = q_rated_power * (float)cfg2.reactive_power_rate * 0.01f;
        } else {
            q_percent_out = -q_rated_power * (float)cfg2.reactive_power_rate * 0.01f;
        }
    } else {
        q_percent_out = 0.0f;
    }
    return q_percent_out;
}

/* QM_FIXED_CURVE_POS and QM_FIXED_CURVE_NEG: fixed voltage curves for grid codes 2, 9, 11 and 13,
   at most 43.6 percent. */
float q_of_u_fixed(float v)
{
    float q;
    q = 0.0f;
    qu_fixed_v_filt = qu_fixed_v_filt * 0.9f + v * 0.1f;
    if (grid_code == 2 || grid_code == 9 || grid_code == 11 || grid_code == 13) {
        if (cfg.q_mode == QM_FIXED_CURVE_NEG) {
            if (qu_fixed_v_filt >= 2415.0f && qu_fixed_v_filt < 2530.0f) {
                q = -(q_rated_power * 0.436f) * (2530.0f - qu_fixed_v_filt) / 115.0f;
                return q;
            } else if (qu_fixed_v_filt >= 1955.0f && qu_fixed_v_filt < 2415.0f) {
                q = -q_rated_power * 0.436f;
                return q;
            } else {
                return 0.0f;
            }
        } else if (cfg.q_mode == QM_FIXED_CURVE_POS) {
            if (qu_fixed_v_filt >= 2185.0f && qu_fixed_v_filt <= 2530.0f) {
                q = q_rated_power * 0.436f;
                return q;
            } else if (qu_fixed_v_filt >= 2070.0f && qu_fixed_v_filt < 2185.0f) {
                q = q_rated_power * 0.436f * (qu_fixed_v_filt - 2070.0f) / 115.0f;
                return q;
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

/* Moves the auto test's value by the step's rate. */
void autotest_ramp(void)
{
    switch (autotest_step) {
    case AT_V_HIGH_IN:
    case AT_V_HIGH_OUT:
        if (autotest.hold_ramp == 0) {
            autotest.test_value += 20;
        }
        break;
    case AT_V_LOW_IN:
        if (autotest.hold_ramp == 0 && autotest.test_value >= 20) {
            autotest.test_value -= 20;
        }
        break;
    case AT_V_LOW_OUT:
        if (autotest.test_value >= 25) {
            autotest.test_value -= 25;
        }
        break;
    case AT_F_HIGH_IN:
    case AT_F_HIGH_OUT:
        autotest.test_value += 2;
        break;
    case AT_F_LOW_IN:
    case AT_F_LOW_OUT:
        if (autotest.test_value >= 2) {
            autotest.test_value -= 2;
        }
        break;
    }
}

/* The auto test of grid code 4: eight steps, each ramping a stand-in value for the voltage or
   the frequency until the protection trips, and checking the trip time. */
void autotest_run(void)
{
    if (grid_code == GRID_CODE_ITALY) {
        if (autotest.state == AT_OFF) {
            autotest.test_value = 0;
            autotest_step = 0;
            autotest.result = AT_NO_RESULT;
        } else if (autotest.state == AT_REQUESTED) {
            autotest.state = AT_RUNNING;
            autotest_step = 0;
            autotest.result = AT_NO_RESULT;
            autotest.count = 0;
            autotest.time_ms = 0;
            autotest.trip_time = 0;
            autotest.trip_value = 0;
            autotest.test_value = 0;
            autotest.start_delay = 0;
            autotest_wait_count = 0;
        } else if (autotest.state == AT_RUNNING) {
            if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
                autotest_wait_count = 0;
                if (autotest.start_delay < 250) {
                    if (autotest.start_delay == 0) {
                        if (autotest_step <= AT_F_LOW_IN) {
                            autotest_step++;
                        }
                        autotest.result = AT_NO_RESULT;
                        autotest.time_ms = 0;
                        autotest_time_margin = 27;
                        autotest.hold_ramp = 0;
                        switch (autotest_step) {
                        case AT_V_HIGH_IN:
                            autotest.test_value = (unsigned int)ac.grid_v;
                            autotest_time_limit = cfg.v_ac_high_in_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.v_ac_high_in;
                            break;
                        case AT_V_LOW_IN:
                            autotest.test_value = (unsigned int)ac.grid_v;
                            autotest_time_limit = cfg.v_ac_low_in_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.v_ac_low_in;
                            break;
                        case AT_F_HIGH_IN:
                            autotest.test_value = grid_freq;
                            autotest_time_limit = cfg.f_ac_high_in_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.f_ac_high_in;
                            break;
                        case AT_F_LOW_IN:
                            autotest.test_value = grid_freq;
                            autotest_time_limit = cfg.f_ac_low_in_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.f_ac_low_in;
                            break;
                        case AT_V_HIGH_OUT:
                            autotest.test_value = (unsigned int)ac.grid_v;
                            autotest_time_limit = cfg.v_ac_high_out_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.v_ac_high_out;
                            break;
                        case AT_V_LOW_OUT:
                            autotest.test_value = (unsigned int)ac.grid_v;
                            autotest_time_limit = cfg.v_ac_low_out_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.v_ac_low_out;
                            break;
                        case AT_F_HIGH_OUT:
                            autotest.test_value = grid_freq;
                            autotest_time_limit = cfg.f_ac_high_out_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.f_ac_high_out;
                            break;
                        case AT_F_LOW_OUT:
                            autotest.test_value = grid_freq;
                            autotest_time_limit = cfg.f_ac_low_out_time * 20 + 20;
                            autotest.time_limit = autotest_time_limit;
                            autotest.limit_value = cfg.f_ac_low_out;
                            break;
                        default:
                            autotest.result = AT_FINISHED;
                            autotest.hold_ramp = 0;
                            break;
                        }
                    } else if (autotest.start_delay == 249) {
                        autotest.result = AT_TESTING;
                    }
                    autotest.start_delay++;
                    autotest.count = 0;
                } else if (autotest.start_delay == 250) {
                    autotest.start_delay++;
                    autotest_ramp();
                    autotest.count++;
                    if (autotest.count > 300) {
                        autotest.result = AT_FAILED;
                        autotest.trip_value = autotest.test_value;
                        autotest.trip_time = autotest.time_ms;
                    }
                } else if (autotest.start_delay < 300) {
                    autotest.start_delay++;
                } else {
                    autotest.start_delay = 250;
                }
            } else {
                autotest.start_delay = 0;
                if (fault_words.fault_grid1.bit.grid_volt == 1 || fault_words.fault_grid1.bit.grid_freq == 1) {
                    if (autotest.count != 0) {
                        if (autotest.trip_time + autotest_time_margin < autotest_time_limit || autotest_time_limit + autotest_time_margin < autotest.trip_time) {
                            autotest.result = AT_FAILED;
                        } else {
                            autotest.result = AT_PASSED;
                        }
                    } else {
                        autotest.result = AT_NOT_TESTED;
                    }
                    autotest_wait_count++;
                    if (autotest_wait_count > 500) {
                        autotest.result = AT_NOT_TESTED;
                    }
                } else if (op_state != OP_START) {
                    autotest_wait_count++;
                    if (autotest_wait_count > 9000) {
                        autotest.result = AT_NOT_TESTED;
                    }
                }
            }
        }
    }
}

/* The ten minute mean of the grid voltage: 200 slots of 150 passes. */
void grid_v_10min_update(void)
{
    unsigned long sum;
    unsigned int i;
    sum = 0;
    if (grid_code == 1 || grid_code == GRID_CODE_ITALY || grid_code == 7 || grid_code == 2 || grid_code == 11 || grid_code == 3 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
        v10min_slots = 200;
        v10min_sum += (unsigned long)(unsigned int)ac.grid_v;
        v10min_samples++;
        if (v10min_samples >= 150) {
            v10min_slot++;
            if (v10min_slot >= v10min_slots) {
                v10min_slot = 0;
            }
            v10min_buf[v10min_slot] = udiv32_16(v10min_sum, v10min_samples);
            v10min_sum = 0;
            v10min_samples = 0;
            sum = 0;
            for (i = 0; i < v10min_slots; i++) {
                sum = (unsigned long)v10min_buf[i] + sum;
            }
            grid_v_10min = ((unsigned long)(v10min_slots >> 1) + sum) / v10min_slots;
        }
    }
}

/* Takes the DC part out of the output current by one step of the trim every 50 passes, and trips
   (fault_stop1.dci) when it stays over the limit. The fault clears after 1500 passes (30 s)
   outside the grid states. */
void dci_control(void)
{
    if ((op_state == OP_GRID_PV || op_state == OP_GRID_BATT) && dsp_settings.module_bit2 == 1) {
        dci_trim_count++;
        if (dci_trim_count > 1000) {
            dci_filt = dci_filt * 0.9f + ac.dc_component * 0.1f;
        }
        if (dci_trim_count > 1500) {
            dci_trim_count = 1450;
            if (dci_filt > 25.0f) {
                dci_trim += -1.0f;
            } else if (dci_filt < -25.0f) {
                dci_trim += 1.0f;
            }
            if (dci_trim > 200.0f) {
                dci_trim = 200.0f;
            } else if (dci_trim < -200.0f) {
                dci_trim = -200.0f;
            }
        }
        dci_start_count++;
        if (dci_start_count >= 3000) {
            dci_start_count = 3000;
            if (fabsf(dci_filt) > 1000.0f && grid_code == GRID_CODE_ITALY) {
                dci_over_it_count++;
                if (dci_over_it_count >= cfg.dci_trip_time_it) {
                    dci_over_it_count = 0;
                    fault_words.fault_stop1.bit.dci = 1;
                }
            } else if (fabsf(dci_filt) > (float)cfg.dci_limit) {
                dci_over_count++;
                if (dci_over_count >= cfg.dci_trip_time) {
                    dci_over_count = 0;
                    fault_words.fault_stop1.bit.dci = 1;
                }
            } else {
                if (dci_over_count != 0) {
                    dci_over_count--;
                }
                if (dci_over_it_count != 0) {
                    dci_over_it_count--;
                }
            }
        }
    } else {
        dci_trim = 0.0f;
        dci_trim_count = 0;
        dci_start_count = 0;
        if (fault_words.fault_stop1.bit.dci == 1) {
            dci_over_count++;
            if (dci_over_count > 1500) {
                dci_over_count = 0;
                fault_words.fault_stop1.bit.dci = 0;
            }
        }
    }
    DINT;
    grid_ictl_blk.v_ff2 = dci_trim;
    EINT;
}

/* The rate of change of frequency: the sum of the changes over p->n samples (the newest less the
   oldest) against p->thr, both in 0.01 Hz. */
void rocof_detect(struct rocof_det_t *p)
{
    float x;
    x = p->x;
    if (p->en == 1) {
        rocof_x = x;
        rocof_sum += rocof_x_prev - rocof_x;
        rocof_x_prev = x;
        rocof_samples++;
        if ((float)rocof_samples > p->n) {
            if (fabsf(rocof_sum) > (float)p->thr) {
                p->flag = 1;
            } else {
                p->flag = 0;
            }
            p->sum = rocof_sum;
            rocof_samples = 0;
            rocof_sum = 0.0f;
        }
    } else {
        rocof_x = x;
        rocof_x_prev = x;
        rocof_samples = 0;
        rocof_x = 0.0f;
        rocof_x_prev = 0.0f;
        rocof_sum = 0.0f;
        p->flag = 0;
    }
}

/* The frequency protection (fault_grid1.grid_freq) with two stages in 0.01 Hz and passes of 20 ms,
   and the rate of change check (over 1.10 Hz in 26 passes) for grid codes 2, 9, 11 and 13. match:
   the early return with the body in braces. */
void grid_freq_protect(void)
{
if (ecap_valid_count < 10 || grid_freq_detected == 0) return; {
        if ((autotest_step == AT_F_HIGH_OUT || autotest_step == AT_F_LOW_OUT || autotest_step == AT_F_HIGH_IN || autotest_step == AT_F_LOW_IN) && (op_state == OP_GRID_PV || op_state == OP_GRID_BATT)) {
            prot_freq = autotest.test_value;
            if (autotest_step == AT_F_HIGH_OUT || autotest_step == AT_F_LOW_OUT) {
                cfg2.freq_stage_sel = FREQ_STAGES_OUTER;
            } else if (autotest_step == AT_F_HIGH_IN || autotest_step == AT_F_LOW_IN) {
                cfg2.freq_stage_sel = FREQ_STAGES_BOTH;
            }
        } else {
            prot_freq = grid_freq;
            if (autotest_step == AT_F_LOW_IN) {
                cfg2.freq_stage_sel = FREQ_STAGES_OUTER;
            }
        }
        prot_in_high = cfg.f_ac_high_in;
        prot_in_low = cfg.f_ac_low_in;
        prot_out_high = cfg.f_ac_high_out;
        prot_out_low = cfg.f_ac_low_out;
        if (grid_code != GRID_CODE_ITALY) {
            cfg2.freq_stage_sel = FREQ_STAGES_OUTER;
        }
        if (fault_words.fault_grid1.bit.grid_freq == 1) {
            if (cfg2.freq_stage_sel != FREQ_STAGES_BOTH && prot_freq < prot_in_high && prot_freq > prot_in_low || cfg2.freq_stage_sel == FREQ_STAGES_BOTH && prot_freq < prot_out_high && prot_freq > prot_out_low) {
                freq_ok_count++;
                if (freq_ok_count >= 250) {
                    freq_ok_count = 0;
                    fault_words.fault_grid1.bit.grid_freq = 0;
                }
            } else {
                freq_ok_count = 0;
            }
            if (autotest_step == AT_F_HIGH_OUT || autotest_step == AT_F_LOW_OUT || autotest_step == AT_F_HIGH_IN || autotest_step == AT_F_LOW_IN) {
                autotest.time_ms = 0;
            }
        } else {
            if (prot_freq >= prot_out_high && ac.grid_v != 0.0f) {
                of_out_count++;
                if (of_out_count >= cfg.f_ac_high_out_time) {
                    of_out_count = 0;
                    fault_words.fault_grid1.bit.grid_freq = 1;
                    if (grid_code == 7 || grid_code == GRID_CODE_ITALY) {
                        autotest.trip_value = autotest.test_value;
                        autotest.trip_value_kept = autotest.trip_value;
                        autotest.trip_time = autotest.time_ms + 20;
                    }
                }
            } else if (prot_freq <= prot_out_low && ac.grid_v != 0.0f) {
                if (autotest_step != AT_F_LOW_IN) {
                    uf_out_count++;
                    if (uf_out_count >= cfg.f_ac_low_out_time) {
                        uf_out_count = 0;
                        fault_words.fault_grid1.bit.grid_freq = 1;
                        if (grid_code == GRID_CODE_ITALY) {
                            autotest.trip_value = autotest.test_value;
                            autotest.trip_value_kept = autotest.trip_value;
                            autotest.trip_time = autotest.time_ms + 20;
                        }
                    }
                }
            } else {
                uf_out_count = 0;
                of_out_count = 0;
                if (autotest_step == AT_F_HIGH_OUT || autotest_step == AT_F_LOW_OUT) {
                    autotest.time_ms = 0;
                }
            }
            if (cfg2.freq_stage_sel == FREQ_STAGES_BOTH && grid_code == GRID_CODE_ITALY || grid_code == 8 || grid_code == 12 || grid_code == 2 || grid_code == 15 || grid_code == 13 || grid_code == 9 || grid_code == 11 || grid_code == 16 || grid_code == 17) {
                if (prot_freq >= prot_in_high && ac.grid_v != 0.0f) {
                    of_in_count++;
                    if (of_in_count >= cfg.f_ac_high_in_time) {
                        of_in_count = 0;
                        fault_words.fault_grid1.bit.grid_freq = 1;
                        if (grid_code == GRID_CODE_ITALY) {
                            autotest.trip_value = autotest.test_value;
                            autotest.trip_value_kept = autotest.trip_value;
                            autotest.trip_time = autotest.time_ms + 20;
                        }
                    }
                } else if (prot_freq <= prot_in_low && ac.grid_v != 0.0f) {
                    uf_in_count++;
                    if (uf_in_count >= cfg.f_ac_low_in_time) {
                        uf_in_count = 0;
                        fault_words.fault_grid1.bit.grid_freq = 1;
                        if (grid_code == GRID_CODE_ITALY) {
                            autotest.trip_value = autotest.test_value;
                            autotest.trip_value_kept = autotest.trip_value;
                            autotest.trip_time = autotest.time_ms + 20;
                        }
                    }
                } else {
                    uf_in_count = 0;
                    of_in_count = 0;
                    if (autotest_step == AT_F_HIGH_IN || autotest_step == AT_F_LOW_IN) {
                        autotest.time_ms = 0;
                    }
                }
            }
        }
        if (grid_code == 2 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
            rocof_det.en = 1;
            rocof_det.x = (float)grid_freq;
            rocof_det.n = 25.0f;
            rocof_det.thr = 110;
            rocof_detect(&rocof_det);
        } else {
            rocof_det.flag = 0;
        }
        if (rocof_det.flag == 1 || fault_words.fault_grid1.bit.grid_freq == 1) {
            fault_words.fault_grid1.bit.grid_freq = 1;
        } else {
            fault_words.fault_grid1.bit.grid_freq = 0;
        }
    }
}

/* The voltage protection of every grid code but 4: two stages in 0.1 V and passes of 20 ms, and
   the ten minute mean for some. */
void grid_volt_trip_std(void)
{
    if (ac.grid_v_cal < (float)cfg.v_ac_low_out) {
        ov_in_count = 0;
        ov_out_count = 0;
        uv_out_count++;
        uv_in_count++;
        if (uv_out_count > cfg.v_ac_low_out_time) {
            fault_words.fault_grid1.bit.grid_volt = 1;
            uv_out_count = 0;
            uv_in_count = 0;
        }
    } else if (ac.grid_v_cal < (float)cfg.v_ac_low_in) {
        ov_in_count = 0;
        ov_out_count = 0;
        uv_in_count++;
        if (uv_in_count > cfg.v_ac_low_in_time) {
            fault_words.fault_grid1.bit.grid_volt = 1;
            uv_out_count = 0;
            uv_in_count = 0;
        }
    } else if (ac.grid_v_cal > (float)cfg.v_ac_high_out) {
        uv_out_count = 0;
        uv_in_count = 0;
        ov_out_count++;
        ov_in_count++;
        if (ov_out_count >= cfg.v_ac_high_out_time) {
            fault_words.fault_grid1.bit.grid_volt = 1;
            ov_in_count = 0;
            ov_out_count = 0;
        }
    } else if (ac.grid_v_cal > (float)cfg.v_ac_high_in) {
        uv_out_count = 0;
        uv_in_count = 0;
        ov_in_count++;
        if (ov_in_count > cfg.v_ac_high_in_time) {
            fault_words.fault_grid1.bit.grid_volt = 1;
            ov_in_count = 0;
            ov_out_count = 0;
        }
    } else {
        uv_out_count = 0;
        uv_in_count = 0;
        ov_in_count = 0;
        ov_out_count = 0;
    }
    if (grid_code == 3 || grid_code == 2 || grid_code == 1 || grid_code == 7 || grid_code == 13 || grid_code == 9 || grid_code == 11) {
        if (grid_v_10min > cfg.v_10_min_protection) {
            v10min_ov_count++;
            if (v10min_ov_count >= 50) {
                fault_words.fault_grid1.bit.grid_volt = 1;
                v10min_ov_count = 0;
            }
        } else {
            v10min_ov_count = 0;
        }
    }
}

/* The voltage protection (fault_grid1.grid_volt). Grid code 4 has the auto test in it; there the
   count for the inner high limit is cleared on each pass outside the test of that limit, so in
   normal running only the ten minute mean acts between the inner and the outer high limit. More
   than 290.0 V twice trips for every code. */
void grid_volt_protect(void)
{
    if (state_flags.bit.grid_lost == 1) {
        fault_words.fault_grid2.bit.grid_lost = 1;
    } else {
        grid_present_count++;
        if (grid_present_count > 100) {
            grid_present_count = 0;
            fault_words.fault_grid2.bit.grid_lost = 0;
        }
        if ((autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT) && (op_state == OP_GRID_PV || op_state == OP_GRID_BATT)) {
            prot_volt = autotest.test_value;
        } else {
            prot_volt = (unsigned int)ac.grid_v_cal;
        }
        prot_in_high = cfg.v_ac_high_in;
        prot_in_low = cfg.v_ac_low_in;
        prot_out_low = cfg.v_ac_low_out;
        prot_out_high = cfg.v_ac_high_out;
        if (fault_words.fault_grid1.bit.grid_volt == 1) {
            if (prot_volt >= prot_in_low && prot_volt <= prot_in_high && grid_v_10min <= cfg.v_10_min_protection) {
                volt_ok_count++;
                if (volt_ok_count > 100) {
                    fault_words.fault_grid1.bit.grid_volt = 0;
                    volt_ok_count = 0;
                }
            } else {
                volt_ok_count = 0;
            }
            if (grid_code == GRID_CODE_ITALY && (autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT)) {
                autotest.time_ms = 0;
            }
        } else {
            if (grid_code == GRID_CODE_ITALY) {
                if (prot_volt > prot_out_high) {
                    it_volt_out_count++;
                    it_volt_in_count = 0;
                    if (autotest_step == AT_V_HIGH_OUT) {
                        if (it_volt_out_count > 2) {
                            autotest.hold_ramp = 1;
                        }
                        if (it_volt_out_count >= cfg.v_ac_high_out_time) {
                            fault_words.fault_grid1.bit.grid_volt = 1;
                            if (grid_code == GRID_CODE_ITALY) {
                                autotest.trip_value = autotest.test_value;
                                autotest.trip_value_kept = autotest.trip_value;
                                autotest.trip_time = autotest.time_ms + 20;
                            }
                            it_volt_out_count = 0;
                        }
                    } else if (autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT) {
                        autotest.time_ms = 0;
                    } else if (it_volt_out_count >= cfg.v_ac_high_out_time) {
                        fault_words.fault_grid1.bit.grid_volt = 1;
                        it_volt_out_count = 0;
                    }
                } else if (prot_volt > prot_in_high) {
                    it_volt_in_count++;
                    it_volt_out_count = 0;
                    if (autotest_step != AT_V_HIGH_IN) {
                        it_volt_in_count = 0;
                    } else if (it_volt_in_count > 1) {
                        autotest.hold_ramp = 1;
                    }
                    if (autotest_step == AT_V_HIGH_OUT) {
                        if (autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT) {
                            autotest.time_ms = 0;
                        }
                    } else if (it_volt_in_count >= cfg.v_ac_high_in_time) {
                        fault_words.fault_grid1.bit.grid_volt = 1;
                        if (grid_code == GRID_CODE_ITALY) {
                            autotest.trip_value = autotest.test_value;
                            autotest.trip_value_kept = autotest.trip_value;
                            autotest.trip_time = autotest.time_ms + 20;
                        }
                        it_volt_in_count = 0;
                    }
                } else if (prot_volt < prot_out_low) {
                    it_volt_out_count++;
                    it_volt_in_count = 0;
                    if (it_volt_out_count >= cfg.v_ac_low_out_time) {
                        fault_words.fault_grid1.bit.grid_volt = 1;
                        if (grid_code == GRID_CODE_ITALY) {
                            autotest.trip_value = autotest.test_value;
                            autotest.trip_value_kept = autotest.trip_value;
                            autotest.trip_time = autotest.time_ms + 20;
                        }
                        it_volt_out_count = 0;
                    }
                } else if (prot_volt < prot_in_low) {
                    it_volt_in_count++;
                    it_volt_out_count = 0;
                    if (it_volt_in_count > 1) {
                        autotest.hold_ramp = 1;
                    }
                    if (autotest_step != AT_V_LOW_OUT) {
                        if (it_volt_in_count >= cfg.v_ac_low_in_time) {
                            fault_words.fault_grid1.bit.grid_volt = 1;
                            if (grid_code == GRID_CODE_ITALY) {
                                autotest.trip_value = autotest.test_value;
                                autotest.trip_value_kept = autotest.trip_value;
                                autotest.trip_time = autotest.time_ms + 20;
                            }
                            it_volt_in_count = 0;
                        }
                    } else {
                        it_volt_in_count = 0;
                        if (autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT) {
                            autotest.time_ms = 0;
                        }
                    }
                } else {
                    it_volt_out_count = 0;
                    it_volt_in_count = 0;
                    autotest.hold_ramp = 0;
                    if (autotest_step == AT_V_HIGH_OUT || autotest_step == AT_V_LOW_IN || autotest_step == AT_V_HIGH_IN || autotest_step == AT_V_LOW_OUT) {
                        autotest.time_ms = 0;
                    }
                }
                if (grid_v_10min > cfg.v_10_min_protection) {
                    v10min_it_count++;
                    if (v10min_it_count >= cfg.v_ac_high_out_time) {
                        fault_words.fault_grid1.bit.grid_volt = 1;
                        v10min_it_count = 0;
                    }
                } else {
                    v10min_it_count = 0;
                }
            } else {
                grid_volt_trip_std();
            }
            if (ac.grid_v_cal > 2900.0f) {
                ov_290v_count++;
                if (ov_290v_count >= 2) {
                    fault_words.fault_grid1.bit.grid_volt = 1;
                    ov_290v_count = 0;
                }
            }
        }
    }
}

/* Stops the bridge while the voltage is outside the ARM's fast limits, for grid codes 2, 7, 9, 11
   and 13 with grid_func.fast_trip_on and fast_trip_v_on; six passes after it is back the bridge
   starts again. No fault bit is set. */
void grid_v_fast_trip(void)
{
    unsigned int v_low;
    unsigned int v_high;
    v_low = 1150;
    v_high = 2760;
    fast_trip.v_low = ac.grid_v_cal;
    fast_trip.v_high = ac.grid_v_cal;
    v_low = cfg2.fast_trip_v_low_set;
    v_high = cfg2.fast_trip_v_high_set;
    if (grid_code == 2 || grid_code == 13 || grid_code == 7 || grid_code == 9 || grid_code == 11) {
        if ((op_state == OP_GRID_PV || op_state == OP_GRID_BATT) && grid_func.bit.fast_trip_on == 1) {
            if (fast_trip.v_low <= (float)v_low && grid_func.bit.fast_trip_v_on == 1) {
                fast_trip_active = 1;
                DINT;
                inv_off();
                EINT;
            } else if (fast_trip.v_high >= (float)v_high && grid_func.bit.fast_trip_v_on == 1) {
                fast_trip_active = 1;
                DINT;
                inv_off();
                EINT;
            } else if (fast_trip_active == 1) {
                fast_trip_release_count++;
                if (fast_trip_release_count > 5) {
                    fast_trip_release_count = 0;
                    fast_trip_active = 0;
                    state_flags.bit.bridge_start_grid = 1;
                }
            }
        } else {
            fast_trip_active = 0;
            fast_trip.hold = 250;
        }
    }
}

/* QM_Q_OF_U: the Q(U) curve; grid codes 2, 4, 9, 11 and 13 need the load above the lock-in, codes
   1, 3, 6 and 7 always run it, the others never. */
float q_of_u_lockin(float v)
{
    if (grid_code == GRID_CODE_ITALY || grid_code == 2 || grid_code == 13 || grid_code == 11 || grid_code == 9) {
        if (ac.load_percent > cfg2.qu_lock_in_p) {
            qu_locked_in = 1;
            qu_lock_out_count = 0;
        } else if (ac.load_percent < cfg2.qu_lock_out_p) {
            if (qu_locked_in == 1) {
                qu_lock_out_count++;
                if (qu_lock_out_count > 10) {
                    qu_locked_in = 0;
                    qu_lock_out_count = 0;
                }
            }
        } else {
            qu_lock_out_count = 0;
        }
    } else if (grid_code == 3 || grid_code == 7 || grid_code == 1 || grid_code == 6) {
        qu_locked_in = 1;
    } else {
        qu_locked_in = 0;
    }
    if (qu_locked_in == 1) {
        qu_lockin_out = q_of_u_curve(v);
    } else {
        qu_lockin_out = 0.0f;
    }
    return qu_lockin_out;
}

/* The Q(U) curve through four voltages, in 0.1 % of the rating. As the source stands, the curve's
   value is lost whenever it is active: the lower limit is the negative of an unsigned int, so it
   is 65098, not -438, and limitf tests max first and min last. The result is then 65 times the
   rating, positive, and reactive_power_update cuts it to 0.8 of grid_current_max. match: the casts
   are the image's. */
float q_of_u_curve(float v)
{
    float permille;
    permille = 0.0f;
    qu_v_filt = qu_v_filt * 0.6f + v * 0.4f;
    if (qu_v_filt >= (float)cfg2.qu_v_high1 || qu_v_filt <= (float)cfg2.qu_v_low1) {
        if (qu_v_filt >= (float)cfg2.qu_v_high2) {
            permille = (float)cfg.qu_q_max;
        } else if (qu_v_filt >= (float)cfg2.qu_v_high1 && qu_v_filt < (float)cfg2.qu_v_high2) {
            if (cfg2.qu_v_high2 != (unsigned long)cfg2.qu_v_high1) {
                permille = (float)cfg.qu_q_max * (qu_v_filt - (float)cfg2.qu_v_high1) / (float)(unsigned long)(cfg2.qu_v_high2 - cfg2.qu_v_high1);
            }
        } else if (qu_v_filt >= (float)cfg2.qu_v_low2 && qu_v_filt <= (float)cfg2.qu_v_low1) {
            if (cfg2.qu_v_low2 != (unsigned long)cfg2.qu_v_low1) {
                if (qu_v_filt >= 3620.0f && qu_v_filt <= 3630.0f) {
                    qu_v_filt = 3625.0f;
                }
                permille = (float)cfg.qu_q_max * (qu_v_filt - (float)cfg2.qu_v_low1) / (float)(unsigned long)(cfg2.qu_v_low1 - cfg2.qu_v_low2);
            }
        } else {
            permille = (float)(unsigned long)-cfg.qu_q_max;
        }
        limitf(&permille, (float)cfg.qu_q_max, (float)(unsigned long)-cfg.qu_q_max);
        qu_curve_out = rating_params.rated_ac_power * permille * 0.001f;
    } else {
        qu_curve_out = 0.0f;
    }
    return qu_curve_out;
}
