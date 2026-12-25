// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
int arm_power_slow_count = 0;
int arm_power_fast_count = 0;
unsigned int eps_ov_clear_count = 0;
unsigned int grid_freq_detected;
unsigned int freq_hist_idx;
unsigned int eps_overload_count = 0;
unsigned int eps_uv_count = 0;
unsigned int epsb12_clear_count = 0;
unsigned int eps_ov_fast_count = 0;
unsigned int eps_ov_count = 0;
unsigned int eps_fault_clear_count = 0;
unsigned int eps_uv2_count = 0;
unsigned int battb7_clear_count = 0;
unsigned int arm_power_trips = 0;
unsigned int freq50_count = 0;
unsigned int eps_short_count = 0;
unsigned int eps_trip_count = 0;
unsigned int eps_dc_trim_delay = 0;
unsigned int grid_freq;
unsigned int freq60_count = 0;
unsigned int grid_pi_delay = 0;
unsigned int relay_b5_count = 0;
unsigned int eps_vctl_delay = 0;
unsigned int relay_b4_count = 0;
unsigned int eps_overload_fast_count = 0;
unsigned int relay_lockouts = 0;
unsigned int relay_fail_count = 0;
unsigned int watchdog_kick_count = 0;
float active_power = 0;
unsigned long ecap_period_med;
float pf_denom = 0;
float eps_v_ramp = 2300.0f;
float apparent_power_est = 0;
float eps_dc_trim = 0;
unsigned long eps_lockout_timer = 0;
float eps_dc_filt = 0;
unsigned long relay_lockout_timer = 0;
float relay_v_diff = 0;
unsigned long arm_power_trip_timer = 0;
unsigned long ecap_period_hist[3] = {1200000, 1200000, 1200000};
/* ebss-end */

/* The AC measurement task: EV1_GRID_PERIOD after a grid cycle, EV1_EPS_PERIOD after an EPS cycle,
   the tick for the periodic checks and the choice of run mode. */
void task1_ac_measure(void)
{
    unsigned long ev;
    init_ac_meas();
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM1_GRID_PERIOD) {
            if (ac_sums.n_grid != 0) {
                ac_sums.inv_n_grid = 1.0f / (float)ac_sums.n_grid;
            }
            grid_voltage_rms();
            grid_freq_measure();
            clear_d266();
            clear_d264();
            inv_voltage_rms();
            grid_current_rms();
            dc_component_calc();
            leak_rms_calc();
            grid_power_pf_calc();
            grid_power_limit_pi();
            grid_freq_detect(grid_freq);
            grid_loss_watchdog_kick();
        }
        if (ev & EVM1_EPS_PERIOD) {
            if (ac_sums.n_eps != 0) {
                ac_sums.inv_n_eps = 1.0f / (float)ac_sums.n_eps;
            }
            eps_voltage_rms();
            eps_current_rms();
            clear_d272();
            eps_power_calc();
            eps_voltage_control();
        }
        if (ev & EVM_TICK) {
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

/* The EPS power that the ARM reports (ac.arm_eps_power, 0.1 W) against rated_power, outside the
   EPS states. Over 1.5 times for 25 passes, or over 1.1 times (0.9 in a forced charge) for 500,
   relay C is set to RELAY_ON and arm_fault_word.overload set. After 1500 passes (30 s) it goes
   back to RELAY_OFF, twice; then only after 180000 (1 hour). */
void arm_power_check(void)
{
    float slow_limit;
    float fast_limit;
    slow_limit = 0.0f;
    fast_limit = 0.0f;
    if (dsp_settings.batt_force_mode == BATT_FORCE_CHARGE) {
        slow_limit = rating_params.rated_power * 0.9f;
        fast_limit = rating_params.rated_power * 1.5f;
    } else {
        slow_limit = rating_params.rated_power * 1.1f;
        fast_limit = rating_params.rated_power * 1.5f;
    }
    if (op_state != OP_EPS_PV && op_state != OP_EPS_BATT) {
        if (ac.arm_eps_power > fast_limit) {
            fault_words.batt_blocks.bit.overload = 1;
            arm_power_slow_count++;
            arm_power_fast_count++;
            if (arm_power_fast_count >= 25) {
                arm_power_fast_count = 0;
                relay_ctl.relay_c = RELAY_ON;
                arm_fault_word.bit.overload = 1;
            }
        } else if (ac.arm_eps_power > slow_limit) {
            fault_words.batt_blocks.bit.overload = 1;
            arm_power_fast_count = 0;
            arm_power_slow_count++;
            if (arm_power_slow_count >= 500) {
                arm_power_slow_count = 0;
                relay_ctl.relay_c = RELAY_ON;
                arm_fault_word.bit.overload = 1;
            }
        } else {
            arm_power_slow_count--;
            arm_power_fast_count--;
            if (arm_power_slow_count < 0) {
                arm_power_slow_count = 0;
            }
            if (arm_power_fast_count < 0) {
                arm_power_fast_count = 0;
            }
        }
        if (relay_ctl.relay_c == RELAY_ON) {
            arm_power_trip_timer += 1;
            if (arm_power_trip_timer > 1500) {
                if (arm_power_trips < 2) {
                    arm_power_trips++;
                    arm_power_trip_timer = 0;
                    relay_ctl.relay_c = RELAY_OFF;
                    arm_fault_word.bit.overload = 0;
                } else if (arm_power_trip_timer > 180000) {
                    arm_power_trips = 0;
                    arm_power_trip_timer = 0;
                    relay_ctl.relay_c = RELAY_OFF;
                    arm_fault_word.bit.overload = 0;
                }
            }
        }
    } else {
        if (0 == state_flags.bit.relay_test_done) {
            arm_power_trips = 0;
            arm_power_trip_timer = 0;
        }
        arm_fault_word.bit.overload = 0;
    }
}

/* The requested run mode from the ARM's words and the fault words: OP_GRID_PV or OP_GRID_BATT
   without a grid fault, OP_EPS_PV or OP_EPS_BATT with one, OP_FAULT with a stop fault, else
   OP_IDLE. */
void select_state(void)
{
    if (dsp_settings.arm_run_mode == OP_UPDATE) {
        dsp_settings.run_mode_req = dsp_settings.arm_run_mode;
    } else if (dsp_settings.inverter_enable == 0 || dsp_settings.cfg_changed_flags != 0 || bms_hr2_request != 0) {
        dsp_settings.run_mode_req = OP_IDLE;
    } else if (fault_words.fault_stop1.byte.lo == 0 && 0 == fault_words.fault_stop1.byte.hi && fault_words.fault_stop2.byte.lo == 0 && 0 == fault_words.fault_stop2.byte.hi) {
        if (low_batt_wake == 1 && fault_words.fault_pv.byte.lo == 0 && 0 == fault_words.fault_pv.byte.hi) {
            dsp_settings.run_mode_req = OP_EPS_PV;
        } else if (0 == fault_words.fault_grid1.byte.hi && fault_words.fault_grid2.byte.lo == 0 && 0 == fault_words.fault_grid2.byte.hi && fault_words.fault_eps.byte.lo == 0 && fault_words.fault_pv.byte.lo == 0 && 0 == fault_words.fault_pv.byte.hi) {
            dsp_settings.run_mode_req = OP_GRID_PV;
        } else if (0 == fault_words.fault_grid1.byte.hi && fault_words.fault_grid2.byte.lo == 0 && 0 == fault_words.fault_grid2.byte.hi && fault_words.fault_eps.byte.lo == 0 && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && (fault_words.fault_pv.byte.lo != 0 || 0 != fault_words.fault_pv.byte.hi)) {
            dsp_settings.run_mode_req = OP_GRID_BATT;
        } else if ((0 != fault_words.fault_grid1.byte.hi || fault_words.fault_grid2.byte.lo != 0 || 0 != fault_words.fault_grid2.byte.hi || fault_words.fault_eps.byte.lo != 0) && 0 == fault_words.fault_eps.byte.hi && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && fault_words.fault_pv.byte.lo == 0 && 0 == fault_words.fault_pv.byte.hi) {
            dsp_settings.run_mode_req = OP_EPS_PV;
        } else if ((0 != fault_words.fault_grid1.byte.hi || fault_words.fault_grid2.byte.lo != 0 || 0 != fault_words.fault_grid2.byte.hi || fault_words.fault_eps.byte.lo != 0) && 0 == fault_words.fault_eps.byte.hi && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && (fault_words.fault_pv.byte.lo != 0 || 0 != fault_words.fault_pv.byte.hi)) {
            if (0 == eps_cfg.bit.eps_allowed) {
                dsp_settings.run_mode_req = OP_IDLE;
            } else {
                dsp_settings.run_mode_req = OP_EPS_BATT;
            }
        } else {
            dsp_settings.run_mode_req = OP_IDLE;
        }
    } else {
        dsp_settings.run_mode_req = OP_FAULT;
    }
}

/* EPS voltage RMS, and a filtered copy for the slow EPS loop. */
void eps_voltage_rms(void)
{
    ac.eps_v = sqrt(ac_sums.eps_v_sq * ac_sums.inv_n_eps);
    ac.eps_v_filt = ac.eps_v_filt * 0.7f + ac.eps_v * 0.3f;
}

/* EPS current RMS. */
void eps_current_rms(void)
{
    ac.eps_i = sqrt(ac_sums.eps_i_sq * ac_sums.inv_n_eps);
}

/* The EPS DC component: always zero here, not measured. */
void clear_d272(void)
{
    ac.eps_dc = 0.0f;
}

/* EPS active and apparent power, zero outside the EPS states. */
void eps_power_calc(void)
{
    ac.eps_p = ac_sums.eps_p * ac_sums.inv_n_eps * 0.1f;
    ac.eps_s = ac.eps_v * ac.eps_i * 0.1f;
    if (op_state != OP_EPS_PV && op_state != OP_EPS_BATT) {
        ac.eps_i = 0.0f;
        ac.eps_p = 0.0f;
        ac.eps_s = 0.0f;
    }
}

/* Grid voltage RMS, with the calibration word, then filtered. */
void grid_voltage_rms(void)
{
    ac.grid_v_raw = sqrt(ac_sums.grid_v_sq * ac_sums.inv_n_grid);
    ac.grid_v_cal = ac.grid_v_raw * (float)cfg.cal_grid_v * 0.0009765625f;
    ac.grid_v = ac.grid_v * 0.9f + ac.grid_v_cal * 0.1f;
}

/* The grid frequency in 0.01 Hz from the median of the last three capture periods; 0 below 41
   Hz. */
void grid_freq_measure(void)
{
    unsigned int spare3; /* match: never used, the image keeps its place on the stack */
    unsigned long spare2; /* match: never used, the image keeps its place on the stack */
    unsigned long spare0; /* match: never used, the image keeps its place on the stack */
    freq_hist_idx++;
    if (freq_hist_idx >= 3) {
        freq_hist_idx = 0;
    }
    ecap_period_hist[freq_hist_idx] = ecap_period;
    ecap_period_med = median3ul(ecap_period_hist[0], ecap_period_hist[1], ecap_period_hist[2]);
    if (ecap_period_med == 0) {
        grid_freq = 0;
    } else {
grid_freq = 4500000000LL / (ecap_period_med >> 1) + 2;
    }
    if (grid_freq < 4100) {
        grid_freq = 0;
    }
}

/* Clears an unused word. */
void clear_d266(void)
{
    ac.zeroed_26 = 0.0f;
}

/* Clears an unused word. */
void clear_d264(void)
{
    ac.zeroed_24 = 0.0f;
}

/* Inverter side voltage RMS. */
void inv_voltage_rms(void)
{
    ac.inv_v = sqrt(ac_sums.inv_v_sq * ac_sums.inv_n_grid);
}

/* Grid current RMS. */
void grid_current_rms(void)
{
    ac.grid_i = sqrt(ac_sums.grid_i_sq * ac_sums.inv_n_grid);
}

/* The DC component of the output current (the sum is scaled by the DC sample count). */
void dc_component_calc(void)
{
    ac.dc_component = ac_sums.dc_sum * dc_acc.inv_n;
}

/* The residual current RMS, also for the RCMU (ac.leak_rms_k). */
void leak_rms_calc(void)
{
    ac.leak_rms = sqrt(ac_sums.leak_i_sq * ac_sums.inv_n_grid);
    leak_current_i = (unsigned int)ac.leak_rms;
    ac.leak_rms_k = ac.leak_rms * 0.001f;
}

/* From OP_GRID_PV up, filtered active and apparent power, the load in percent and the reactive
   power (without sign); else zero. */
void grid_power_filter(void)
{
    if (op_state >= OP_GRID_PV) {
        ac.apparent_p_filt = ac.apparent_p_filt * 0.7f + ac.apparent_p * 0.3f;
        ac.active_p_filt = ac.active_p_filt * 0.7f + ac.active_p * 0.3f;
        if (rating_params.rated_ac_power != 0.0f) {
            ac.load_percent = (unsigned int)(fabsf(ac.active_p_filt) / rating_params.rated_ac_power * 100.0f);
        }
        if (ac.load_percent > 100) {
            ac.load_percent = 100;
        }
        if (fabsf(ac.apparent_p_filt) > fabsf(ac.active_p_filt)) {
            ac.reactive_p = sqrt(ac.apparent_p_filt * ac.apparent_p_filt - ac.active_p_filt * ac.active_p_filt);
        } else {
            ac.reactive_p = 0.0f;
        }
    } else {
        ac.active_p_filt = 0.0f;
        ac.load_percent = 0;
        ac.apparent_p_filt = 0.0f;
        ac.reactive_p = 0.0f;
    }
}

/* EPS faults: eps_over_v (110 % for 51 passes or 120 % for 26), eps_overload (110 % of rated_power
   for 151 or 150 % for 6), eps_under_v (85 % for 51 or 80 % for 26) and fault_stop1.eps_short
   (under 40.0 V with over 15.0 A). They clear after 1500 passes (30 s). The third eps_under_v or
   eps_bus_low sets run_status.eps_locked_out for 1 hour, or until the grid is used; the other
   faults do not count. */
void eps_output_check(void)
{
    unsigned int v_low;
    unsigned int v_low2;
    unsigned int n_low;
    unsigned int n_low2;
    v_low = 0;
    v_low2 = 0;
    n_low = 0;
    n_low2 = 0;
    if ((op_state == OP_EPS_PV || op_state == OP_EPS_BATT) && eps_cfg.bit.eps_allowed == 1) {
        v_low = (unsigned int)(rating_params.grid_v_nominal * 0.85f);
        v_low2 = (unsigned int)(rating_params.grid_v_nominal * 0.8f);
        n_low = 50;
        n_low2 = 25;
        if (ac.eps_v > rating_params.grid_v_nominal * 1.1f) {
            eps_ov_count++;
            if (eps_ov_count > 50) {
                eps_ov_count = 0;
                fault_words.fault_eps.bit.eps_over_v = 1;
            }
        } else {
            eps_ov_count = 0;
        }
        if (ac.eps_v > rating_params.grid_v_nominal * 1.2f) {
            eps_ov_fast_count++;
            if (eps_ov_fast_count > 25) {
                eps_ov_fast_count = 0;
                fault_words.fault_eps.bit.eps_over_v = 1;
            }
        } else {
            eps_ov_fast_count = 0;
        }
        if (ac.eps_s > rating_params.rated_power * 1.1f) {
            fault_words.batt_blocks.bit.overload = 1;
            eps_overload_count++;
            if (eps_overload_count > 150) {
                eps_overload_count = 0;
                fault_words.fault_eps.bit.eps_overload = 1;
            }
        } else {
            eps_overload_count = 0;
        }
        if (ac.eps_s > rating_params.rated_power * 1.5f) {
            fault_words.batt_blocks.bit.overload = 1;
            eps_overload_fast_count++;
            if (eps_overload_fast_count > 5) {
                eps_overload_fast_count = 0;
                fault_words.fault_eps.bit.eps_overload = 1;
            }
        } else {
            eps_overload_fast_count = 0;
        }
        if (ac.eps_v < (float)v_low) {
            eps_uv_count++;
            if (eps_uv_count > n_low) {
                eps_uv_count = 0;
                fault_words.fault_eps.bit.eps_under_v = 1;
            }
        } else {
            eps_uv_count = 0;
        }
        if (ac.eps_v < (float)v_low2) {
            eps_uv2_count++;
            if (eps_uv2_count > n_low2) {
                eps_uv2_count = 0;
                fault_words.fault_eps.bit.eps_under_v = 1;
            }
        } else {
            eps_uv2_count = 0;
        }
        if (ac.eps_v < 400.0f && ac.eps_i > 150.0f) {
            eps_short_count++;
            if (eps_short_count >= 5) {
                eps_short_count = 0;
                fault_words.fault_stop1.bit.eps_short = 1;
            }
        }
    }
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        eps_trip_count = 0;
        run_status.bit.eps_locked_out = 0;
    }
    if (fault_words.fault_eps.bit.eps_over_v == 1) {
        eps_ov_clear_count++;
        if (eps_ov_clear_count > 1500) {
            eps_ov_clear_count = 0;
            fault_words.fault_eps.bit.eps_over_v = 0;
        }
    }
    if (fault_words.fault_eps.bit.eps_overload == 1) {
        epsb12_clear_count++;
        if (epsb12_clear_count > 1500) {
            epsb12_clear_count = 0;
            fault_words.fault_eps.bit.eps_overload = 0;
        }
    }
    if (fault_words.batt_blocks.bit.overload == 1) {
        battb7_clear_count++;
        if (battb7_clear_count > 1500) {
            battb7_clear_count = 0;
            fault_words.batt_blocks.bit.overload = 0;
        }
    }
    if (fault_words.fault_eps.bit.eps_under_v == 1) {
        eps_fault_clear_count++;
        if (eps_fault_clear_count > 1500) {
            eps_fault_clear_count = 0;
            eps_trip_count++;
            if (eps_trip_count >= 3) {
                run_status.bit.eps_locked_out = 1;
            }
            if (state_flags.bit.pv_fault != 1 || run_status.bit.eps_locked_out != 1) {
                fault_words.fault_eps.bit.eps_under_v = 0;
            }
        }
    } else if (fault_words.fault_eps.bit.eps_bus_low == 1) {
        eps_fault_clear_count++;
        if (eps_fault_clear_count > 1500) {
            eps_fault_clear_count = 0;
            eps_trip_count++;
            if (eps_trip_count >= 3) {
                run_status.bit.eps_locked_out = 1;
            }
            if (state_flags.bit.pv_fault != 1 || run_status.bit.eps_locked_out != 1) {
                fault_words.fault_eps.bit.eps_bus_low = 0;
            }
        }
    } else {
        eps_fault_clear_count = 0;
    }
    if (run_status.bit.eps_locked_out == 1) {
        eps_lockout_timer += 1;
        if (eps_lockout_timer > 180000) {
            eps_lockout_timer = 0;
            eps_trip_count = 0;
            run_status.bit.eps_locked_out = 0;
        }
    } else {
        eps_lockout_timer = 0;
    }
}

/* Integrates a DC trim for the EPS output, but writes zero to the controller: the trim is not
   used. */
void eps_dc_offset_trim(void)
{
    if (op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
        eps_dc_trim_delay++;
        if (eps_dc_trim_delay > 500) {
            eps_dc_trim_delay = 500;
            eps_dc_filt = eps_dc_filt * 0.9f + ac.eps_dc * 0.1f;
            if (eps_dc_filt > 300.0f) {
                eps_dc_trim += -1.0f;
            } else if (eps_dc_filt < -300.0f) {
                eps_dc_trim += 1.0f;
            }
            if (eps_dc_trim > 100.0f) {
                eps_dc_trim = 100.0f;
            } else if (eps_dc_trim < -100.0f) {
                eps_dc_trim = -100.0f;
            }
        }
    } else {
        eps_dc_trim = 0.0f;
        eps_dc_trim_delay = 0;
    }
    DINT;
    eps_vctl_blk.dc_trim = 0.0f;
    EINT;
}

/* The DC bus reference: 430.0 V; with pv_bus_mode the grid peak plus 40.0 V, within 370.0 V to
   420.0 V; 400.0 V in EPS. Changed by at most 5.0 V a pass. */
void bus_voltage_ref_update(void)
{
    float v;
    v = 0.0f;
    v = ac.grid_v * 1.4142135f + 400.0f;
    limitf(&v, 4200.0f, 3700.0f);
    dc_meas.bus_v_ref = 4300.0f;
    if (cfg.pv_bus_mode != 0) {
        dc_meas.bus_v_ref = v;
    }
    if (dsp_settings.run_mode_req >= OP_EPS_PV || op_state == OP_EPS_PV || op_state == OP_EPS_BATT) {
        dc_meas.bus_v_ref = 4000.0f;
    }
    rate_limit(&dc_meas.bus_v_ref, dc_meas.bus_v_ref_prev, 50.0f, -50.0f);
    dc_meas.bus_v_ref_prev = dc_meas.bus_v_ref;
}

/* Decides once between 50 Hz and 60 Hz, after 26 readings in the band. */
void grid_freq_detect(unsigned int freq)
{
    if (grid_freq_detected == 0) {
        if (freq > 4600 && freq < 5400) {
            freq60_count = 0;
            freq50_count++;
            if (freq50_count > 25) {
                freq50_count = 0;
                dsp_settings.grid_60hz = 0;
                grid_freq_setup(dsp_settings.grid_60hz);
                grid_freq_detected = 1;
            }
        } else if (freq > 5600 && freq < 6400) {
            freq50_count = 0;
            freq60_count++;
            if (freq60_count > 25) {
                freq60_count = 0;
                dsp_settings.grid_60hz = 1;
                grid_freq_setup(dsp_settings.grid_60hz);
                grid_freq_detected = 1;
            }
        } else {
            freq50_count = 0;
            freq60_count = 0;
            grid_freq_detected = 0;
        }
    }
}

/* The grid relay test's voltages. With check_relay_closed the inverter and grid voltage may differ
   by 30.0 V at most; with check_relay_open the inverter side must be at 160.0 V or less and the
   EPS side at 160.0 V or more. Ten bad passes are a failure (EV0_STOP); the fifth failure sets
   fault_stop1.relay_test for 180000 passes (1 hour). */
void relay_test_check(void)
{
    if (state_flags.bit.check_relay_closed == 1) {
        relay_v_diff = ac.inv_v - ac.grid_v;
        if (fabsf(relay_v_diff) > 300.0f) {
            relay_b4_count++;
            if (relay_b4_count >= 10) {
                relay_b4_count = 0;
                relay_fail_count++;
                if (relay_fail_count >= 5) {
                    relay_fail_count = 0;
                    fault_words.fault_stop1.bit.relay_test = 1;
                } else {
                    os_post(TASK_STATE, EV0_STOP);
                }
            }
        } else {
            relay_b4_count = 0;
        }
    } else {
        relay_b4_count = 0;
    }
    if (state_flags.bit.check_relay_open == 1) {
        if (ac.inv_v > 1600.0f || ac.eps_v < 1600.0f) {
            relay_b5_count++;
            if (relay_b5_count >= 10) {
                relay_b5_count = 0;
                relay_fail_count++;
                if (relay_fail_count >= 5) {
                    relay_fail_count = 0;
                    fault_words.fault_stop1.bit.relay_test = 1;
                } else {
                    os_post(TASK_STATE, EV0_STOP);
                }
            }
        } else {
            relay_b5_count = 0;
        }
    } else {
        relay_b5_count = 0;
    }
    if (fault_words.fault_stop1.bit.relay_test == 1) {
        relay_lockout_timer += 1;
        if (relay_lockout_timer > 180000) {
            relay_lockout_timer = 0;
            fault_words.fault_stop1.bit.relay_test = 0;
            relay_lockouts++;
            if (relay_lockouts > 2) {
                relay_lockouts = 2;
            }
        }
    }
}

/* Counts passes without a grid cycle; over the limit it sets grid_lost, clears the grid values and
   posts EV0_GRID_FAULT. */
void grid_loss_watchdog(unsigned int limit)
{
    ac.grid_loss_count++;
    if (ac.grid_loss_count > limit) {
        ac.grid_loss_count = 0;
        state_flags.bit.grid_lost = 1;
        os_post(TASK_STATE, EV0_GRID_FAULT);
    }
    if (state_flags.bit.grid_lost == 1) {
        ac.grid_v_raw = 0.0f;
        ac.grid_v_cal = 0.0f;
        ac.grid_v = 0.0f;
        ac.grid_i = 0.0f;
        ac.active_p_raw = 0.0f;
        ac.active_p = 0.0f;
        ac.apparent_p = 0.0f;
        ac.apparent_p_filt = 0.0f;
        ac.eps_dc = 0.0f;
        ac.active_p_filt = 0.0f;
        ac.reactive_p = 0.0f;
        ecap_period = 0;
        ecap_valid_count = 0;
        grid_freq_detected = 0;
    }
}

/* A grid cycle was measured: the watchdog restarts, and the grid-lost flag goes after three. */
void grid_loss_watchdog_kick(void)
{
    watchdog_kick_count++;
    if (watchdog_kick_count > 2) {
        watchdog_kick_count = 0;
        state_flags.bit.grid_lost = 0;
    }
    ac.grid_loss_count = 0;
}

/* Active power with its calibration word, in 0.1 W. In q_mode 0 to 3 the apparent power is worked
   out from the active power and pf_code; above 3 from the active power and the reactive setpoint,
   and pf_code from those. match: 64536 is -1000 as an unsigned int. */
void grid_power_pf_calc(void)
{
    if (ac_sums.n_grid != 0) {
        ac.active_p_raw = ac_sums.grid_p * 0.1f / (float)ac_sums.n_grid;
        ac.active_p = ac.active_p_raw * (float)cfg.cal_power * 0.0009765625f;
    }
    active_power = ac.active_p;
    if (cfg.q_mode <= QM_PF_CURVE) {
        pf_denom = (float)(int)ac.pf_code;
        pf_denom = fabsf(1000.0f - pf_denom * 0.1f);
        if (0.0f != pf_denom) {
            apparent_power_est = active_power * 1000.0f / pf_denom;
        } else {
            apparent_power_est = active_power;
        }
        ac.apparent_p = fabsf(apparent_power_est * 1.004f);
    } else {
        ac.apparent_p = sqrt(ac.active_p * ac.active_p + q_ref.q_setpoint * q_ref.q_setpoint);
        if (grid_ictl_blk.q_cmd > 5.0f) {
            if (ac.apparent_p != 0.0f) {
                ac.pf_x1000 = -(int)(active_power * 1000.0f / ac.apparent_p);
            }
        } else if (grid_ictl_blk.q_cmd < -5.0f) {
            if (ac.apparent_p != 0.0f) {
                ac.pf_x1000 = (int)(active_power * 1000.0f / ac.apparent_p);
            }
        } else {
            ac.pf_x1000 = 1000;
        }
        if (ac.pf_x1000 > 1000) {
            ac.pf_x1000 = 1000;
        } else if (ac.pf_x1000 < -1000) {
            ac.pf_x1000 = 64536;
        }
        ac.pf_code = ac.pf_x1000 * 10 + 10000;
    }
}

/* The slow EPS voltage loop: ramps the reference to nominal and trims the controller's
   amplitude upwards. */
void eps_voltage_control(void)
{
    if (inv_on == 1 && (op_state == OP_EPS_BATT || op_state == OP_EPS_PV) || op_state == OP_GRID_BATT || op_state == OP_GRID_PV) {
        eps_v_ramp += 100.0f;
        if (eps_v_ramp >= rating_params.grid_v_nominal) {
            eps_v_ramp = rating_params.grid_v_nominal;
        }
    } else {
        eps_vctl_delay = 0;
        eps_v_ramp = 500.0f;
        ac.eps_pi.u = 0.0f;
        ac.eps_pi.i = 0.0f;
        ac.eps_pi.u = 0.0f;
    }
    ac.eps_v_ref = eps_v_ramp;
    if ((op_state == OP_EPS_PV || op_state == OP_EPS_BATT) && eps_vctl_blk.ramp_done == 1) {
        eps_vctl_delay++;
        if (eps_vctl_delay > 50) {
            eps_vctl_delay = 50;
            ac.eps_pi.e = ac.eps_v_ref - ac.eps_v_filt;
            limitf(&ac.eps_pi.e, 200.0f, -200.0f);
            if (ac.eps_v_filt > ac.eps_v_ref + 300.0f && ac.eps_pi.i > 0.0f) {
                ac.eps_pi.i = 0.0f;
            }
            ac.eps_pi.kp = 0.8f;
            ac.eps_pi.ki = 0.1f;
            ac.eps_pi.kd = 0.0f;
            ac.eps_pi.umax = 500.0f;
            ac.eps_pi.umin = -500.0f;
            pi_step(&ac.eps_pi);
            if (ac.eps_pi.u > 500.0f) {
                ac.eps_pi.u = 500.0f;
            } else if (ac.eps_pi.u < 0.0f) {
                ac.eps_pi.u = 0.0f;
            }
        }
    } else {
        eps_vctl_delay = 0;
        ac.eps_pi.i = 0.0f;
        ac.eps_pi.u = 0.0f;
    }
    DINT;
    eps_vctl_blk.amp_trim = ac.eps_pi.u;
    EINT;
}

/* The PI that holds the active power at out_power_limit in the grid states, 150 passes after their
   start; its output is within +-350.0 W. */
void grid_power_limit_pi(void)
{
    if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        grid_pi_delay++;
        if (grid_pi_delay >= 150) {
            grid_pi_delay = 150;
            ac.grid_pi.e = power_limits.out_power_limit - fabsf(ac.active_p);
            ac.grid_pi.kp = 0.3125f;
            ac.grid_pi.ki = 0.1f;
            ac.grid_pi.kd = 0.0f;
            ac.grid_pi.umax = 3500.0f;
            ac.grid_pi.umin = -3500.0f;
            pi_step(&ac.grid_pi);
            if (ac.grid_pi.u > 3500.0f) {
                ac.grid_pi.u = 3500.0f;
            } else if (ac.grid_pi.u < -3500.0f) {
                ac.grid_pi.u = -3500.0f;
            }
        }
    } else {
        grid_pi_delay = 0;
        ac.grid_pi.i = 0.0f;
        ac.grid_pi.u = 0.0f;
    }
    ac.grid_pi_out = ac.grid_pi.u;
}

/* Clears the AC sums and results. */
void init_ac_meas(void)
{
    memset(&ac_sums_isr, 0, sizeof(ac_sums_isr));
    memset(&ac_sums, 0, sizeof(ac_sums));
    memset(&ac, 0, sizeof(ac));
    ac.batt_max_charge_current = 6000.0f;
    ac_sums.n_eps = 384;
    ac_sums_isr.n_eps = 384;
}
