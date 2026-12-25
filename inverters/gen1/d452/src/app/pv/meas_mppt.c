// cflags: -Ooff
/* meas_mppt.c: task1, run after each grid period: voltages, currents and powers from the interrupt's sums, then
   the grid checks. The rest is the maximum power point tracking of the two PV inputs and the bus
   voltage reference, run by task3 (pv_task.c). */
#include "globals.h"

/* match: these callers take an unsigned int; util.c defines both with a long */
extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int pv1_step = 0;
int pv_v_diff0 = 0;
unsigned int boost_sel2_cnt = 0;
unsigned int pv2_backoff = 0;
unsigned int var_ADE7 = 0;
unsigned int var_ADE6 = 0;
unsigned int mppt_start_cnt = 0;
unsigned int pv_v_diff0_set = 0;
unsigned int boost_sel2_last = 0;
unsigned int boost_sel_time = 0;
unsigned int bus_margin = 0;
unsigned int pv1_v_80pct = 0;
unsigned int var_ADEF = 0;
unsigned int pv1_flat_cnt = 0;
unsigned int pv2_v_80pct = 0;
unsigned int pv1_move = 0;
unsigned int pv2_move = 0;
unsigned int pv1_backoff = 0;
unsigned int pv2_score = 0;
unsigned int pv1_boost_last = 0;
unsigned int pv2_boost_last = 0;
int backoff_step = 10;
int pv2_p_band = 0;
unsigned int pv2_step = 0;
unsigned int pv2_mppt_div = 0;
unsigned int unused_ADD2 = 0;
unsigned int pv1_step_age = 0;
unsigned int pv1_mppt_div = 0;
unsigned int pv1_v_open = 0;
int pv1_p_band = 0;
unsigned int pv2_step_age = 0;
unsigned int unused_ADCC = 0;
unsigned int pv2_v_open = 0;
unsigned int pv2_flat_cnt = 0;
unsigned int bus_margin_on = 0;
unsigned int pv_input_mode_last = 0;
unsigned int pv1_i_cap_div = 0;
unsigned int pv2_i_cap_div = 0;
unsigned int bus_v_ref_eps = 0;
unsigned int pv1_score = 0;
unsigned int bus_margin_max = 0;
unsigned int boost_sel1_last = 0;
unsigned int boost_sel1_cnt = 0;
unsigned int unused_ADF3;
long pv2_p_sum = 0;
long pv2_p_last = 0;
long pv1_p_copy = 0;
long pv1_p_last = 0;
long pv2_p_copy = 0;
long pv1_p_sum = 0;
// ebss-end

/* After each grid period (EVM_GRID_PERIOD), or each 384 steps without a grid (EVM_NO_GRID): RMS
   values and powers from the interrupts' sums, then the leakage, frequency, DC injection and grid
   checks and the power limits. The 50 periods of an average are 1 s. The battery current is worked
   out from the converter's power, x 0.97 for charge and x 1.14 for discharge. A plain tick (25 ms
   without an event) means that the grid is gone. */
void task1(void)
{
    unsigned int events;
    while (arm_pages_seen != ARM_PAGES_ALL) {
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if ((events & EVM_GRID_PERIOD) || (events & EVM_NO_GRID)) {
            if ((events & EVM_GRID_PERIOD)) {
                if (grid_period_ok_cnt < 10) {
                    grid_period_ok_cnt += 2;
                }
            } else if ((events & EVM_NO_GRID) && grid_period_ok_cnt != 0) {
                grid_period_ok_cnt--;
            }
            if (grid_present == 1) {
                grid_v_rms = rms32(grid_v_sq_done, grid_samples);
                grid_v_rms = cal_apply((long)cal_offset5 * 10, grid_v_rms, cal_gain5);
                if (run_mode == RUN_ON && grid_connected == 1 && grid_v_rms > 1000) {
                    grid_v_rms -= (unsigned int)(20 * (unsigned long)fabs((float)inverter_p) / 50000);
                }
                leak_mean_raw = mean_u(leak_done, grid_samples);
                leak_rms_raw = rms64(leak_sq_done, grid_samples);
                grid_v_peak = mean_u(grid_v_peak_done, peak_samples);
                dci_mean = mean_i(dci_done, grid_samples);
                leak_check();
                freq_jump_check();
                dci_check();
                grid_silent_cnt = 0;
                if (grid_v_rms >= 2300) {
                    tbl_diff = grid_v_rms - 2300;
                } else {
                    tbl_diff = 2300 - grid_v_rms;
                }
                if (tbl_diff <= 0) {
                    tbl_diff = 0;
                } else if (tbl_diff >= 500) {
                    tbl_diff = 500;
                }
                tbl_idx = tbl_diff / 10;
                if (tbl_idx >= 50) {
                    tbl_idx = 50;
                } else if (tbl_idx == 0) {
                    tbl_idx = 0;
                }
                if (grid_v_rms >= 2300) {
                    grid_ff_scale = grid_ff_high_tbl[tbl_idx];
                } else {
                    grid_ff_scale = grid_ff_low_tbl[tbl_idx];
                }
            } else {
                dci_trim = 0;
                leak_test_ok = 1;
                grid_v_rms = 0;
                grid_v_peak = 0;
                grid_cycle_cnt = 0;
                island_found = 0;
                freq_check_wait = 0;
                freq_shift_on = 0;
            }
            eps_v_rms = rms32(eps_v_sq_done, grid_samples);
            relay_v_rms = rms32(relay_v_sq_done, grid_samples);
            grid_i_rms = rms64(inv_i_sq_done, grid_samples);
            grid_i_rms = cal_apply((long)cal_offset6 * 100, grid_i_rms, cal_gain6);
            pv1_i = rms32(pv1_i_sq_done, grid_samples);
            pv1_i_raw = pv1_i;
            pv1_i = cal_apply((long)cal_offset1 * 100, pv1_i, cal_gain1);
            pv2_i = rms32(pv2_i_sq_done, grid_samples);
            pv2_i_raw = pv2_i;
            pv2_i = cal_apply((long)cal_offset3 * 100, pv2_i, cal_gain3);
            dcdc_i = mean_i(dcdc_i_done, grid_samples);
            if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) {
                if (dcdc_i > 0) {
                    dcdc_i = 0;
                }
            } else if (batt_mode == BATT_DISCHARGE) {
                if (dcdc_i < 0) {
                    dcdc_i = 0;
                }
            } else {
                dcdc_i = 0;
            }
            dcdc_p = (long)dcdc_i * hv_v / 100;
            if (grid_present == 1) {
                inv_s_now = (long)grid_v_rms * grid_i_rms / 100;
            } else {
                inv_s_now = (long)eps_v_rms * grid_i_rms / 100;
            }
            if (grid_samples != 0) {
                inv_p_now = inv_p_done / (long)grid_samples / 100;
                inv_p_now = cal_apply_l(inv_p_now, cal_gain7, (long)cal_offset7 * 10);
            }
            if ((unsigned long)fabs((float)inv_s_now) > (unsigned long)fabs((float)inv_p_now)) {
                inv_q_now = (long)rms32(inv_s_now * inv_s_now - inv_p_now * inv_p_now, 1);
            } else {
                inv_q_now = 0;
            }
            if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) {
                batt_i = 970 * dcdc_p / batt_v;
            } else if (batt_mode == BATT_DISCHARGE) {
                batt_i = 1140 * dcdc_p / batt_v;
            } else {
                batt_i = 1000 * dcdc_p / batt_v;
            }
            batt_p_now = (long)batt_i * batt_v / 10000;
            if (batt_p_cnt < 50) {
                batt_p_cnt++;
                batt_p_sum += (long)batt_p_now;
            } else {
                batt_p = batt_p_sum / (long)batt_p_cnt;
                batt_p_sum = 0;
                batt_p_cnt = 0;
            }
            if (power_avg_cnt < 50) {
                inv_p_avg_sum += inv_p_now;
                inv_s_avg_sum += inv_s_now;
                power_avg_cnt++;
            } else {
                inverter_p = inv_p_avg_sum / (long)power_avg_cnt;
                apparent_p = inv_s_avg_sum / power_avg_cnt;
                if (apparent_p > (unsigned long)fabs((float)inverter_p)) {
                    reactive_p = (long)rms32(apparent_p * apparent_p - inverter_p * inverter_p, 1);
                } else {
                    reactive_p = 0;
                    apparent_p = (unsigned long)fabs((float)inverter_p) + 5;
                }
                if ((unsigned long)fabs((float)inverter_p) > 1500) {
                    low_power_starts = 0;
                }
                load_percent = (100 * (unsigned long)fabs((float)inverter_p) + 15000) / rated_power;
                if (load_percent > 100) {
                    load_percent = 100;
                }
                load_percent_5k = (100 * (unsigned long)fabs((float)inverter_p) + 15000) / 50000;
                if (load_percent_5k > 100) {
                    load_percent_5k = 100;
                }
                inv_p_avg_sum = 0;
                inv_s_avg_sum = 0;
                power_avg_cnt = 0;
            }
        } else if ((events & EVM_TICK)) {
            grid_silent_cnt++;
            if (grid_silent_cnt == 1) {
                grid_silent_cnt = 0;
                grid_present = 0;
                grid_period_ok_cnt = 0;
                grid_v_rms = 0;
                grid_v_peak = 0;
                relay_v_rms = 0;
                grid_i_rms = 0;
                grid_cycle_cnt = 0;
                pv1_i = 0;
                pv2_i = 0;
                freq_check_wait = 0;
                island_found = 0;
                freq_shift_on = 0;
                power_meas_clear();
            }
        }
        if (run_mode != RUN_ON) {
            power_meas_clear();
        }
        grid_freq_update();
        eps_freq_update();
        if (grid_code == GRID_CODE_ITALY) {
            auto_test_run();
        }
        if (grid_check_wait < 5) {
            grid_check_wait++;
        }
        if (grid_check_wait == 5) {
            grid_voltage_check();
            grid_freq_check();
            bus_floor_update();
            power_limit_update();
            phase_lead_update();
            if ((module_h & MODH_NO_RELAY)) {
                fault_clear(FAULT_RELAY);
            }
        }
        os_tcb[1].count = 0;
        os_tcb[1].period = 25;
    }
}

/* Starts the PV current references and caps at the measured current, so that the boosts start
   smoothly. */
void pv_i_ref_preload(void)
{
    if (pv_input_mode == PV_IN_PARALLEL) {
        pv1_i_cap = pv1_i_avg << 1;
        pv2_i_cap = pv2_i_avg << 1;
        pv1_i_ref = pv1_i_avg << 1;
        pv2_i_ref = pv2_i_avg << 1;
    } else {
        pv1_i_cap = pv1_i_avg;
        pv2_i_cap = pv2_i_avg;
        pv1_i_ref = pv1_i_avg;
        pv2_i_ref = pv2_i_avg;
    }
    pv1_i_ref_last = pv1_i_ref;
    pv2_i_ref_last = pv2_i_ref;
}

/* One perturb and observe step for PV1. pv1_score falls while the power rises and climbs while it
   falls: at 0 the reference goes on in the same direction, at 3, or after four flat steps, it turns
   round, with a step 3 times as large when it turned the other way the time before. pv1_move is 1
   to 4 for the four cases. Near the open voltage with little current it starts downwards with a
   step of 3.0 V. */
void pv1_mppt_step(void)
{
    pv1_p_copy = pv1_p_sum;
    if (pv1_p_sum > (long)pv1_p_band + pv1_p_last) {
        pv1_flat_cnt = 0;
        if (pv1_score != 0) {
            pv1_score--;
        }
        if (pv1_score > 1) {
            pv1_score = 1;
        }
    } else if (pv1_p_last > (long)pv1_p_band + pv1_p_sum) {
        pv1_flat_cnt = 0;
        if (pv1_score < 3) {
            pv1_score++;
        }
        if (pv1_score < 2) {
            pv1_score = 2;
        }
    } else {
        pv1_flat_cnt++;
        if (pv1_flat_cnt > 3) {
            pv1_flat_cnt = 0;
            pv1_score = 3;
        }
    }
    if (pv_input_mode != PV_IN_PARALLEL) {
        if (pv1_i < pv1_i_start + 30 && pv1_v > pv1_v_80pct) {
            pv1_score = 0;
            pv1_v_last = pv1_v_ref + 5;
            pv1_step = 30;
        }
    } else if (pv1_i + pv2_i < pv1_i_start + pv2_i_start + 40 && pv1_v > pv1_v_80pct) {
        pv1_score = 0;
        pv1_v_last = pv1_v_ref + 5;
        pv1_step = 30;
    }
    if (pv1_score == 0 || pv1_score == 3) {
        pv1_p_last = pv1_p_sum;
    }
    if (pv1_boost_on != (long)pv1_boost_last) {
        pv1_boost_last = pv1_boost_on;
        pv1_score = 0;
        pv1_p_last = 0;
    }
    if (pv1_score == 3) {
        pv1_score = 2;
        if (pv1_step_age > 10) {
            pv1_step_age = 580;
        }
        if (pv1_v_ref < pv1_v_last) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v + pv1_step;
                if (pv1_move == 2) {
                    pv1_v_ref = pv1_v + pv1_step * 3;
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = bus_v + pv1_step;
                if (pv1_move == 2) {
                    pv1_v_ref = bus_v + pv1_step * 3;
                }
            }
            pv1_move = 1;
        } else {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                if (pv1_v_ref > pv_v_min + pv1_step) {
                    pv1_v_ref = pv1_v - pv1_step;
                    if (pv1_move == 1) {
                        pv1_v_ref = pv1_v - pv1_step * 3;
                    }
                } else {
                    pv1_v_ref = pv_v_min + (pv1_step >> 1);
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                if (pv1_v_ref > pv_v_min + pv1_step) {
                    pv1_v_ref = bus_v - pv1_step;
                    if (pv1_move == 1) {
                        pv1_v_ref = bus_v - pv1_step * 3;
                    }
                } else {
                    pv1_v_ref = pv_v_min + (pv1_step >> 1);
                }
            }
            pv1_move = 2;
        }
    } else if (pv1_score == 0) {
        pv1_score = 1;
        if (pv1_v_ref <= pv1_v_last) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                if (pv1_v_ref > pv_v_min + pv1_step) {
                    pv1_v_ref = pv1_v - pv1_step;
                } else {
                    pv1_v_ref = pv_v_min + (pv1_step >> 1);
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                if (pv1_v_ref > pv_v_min + pv1_step) {
                    pv1_v_ref = bus_v - pv1_step;
                } else {
                    pv1_v_ref = pv_v_min + (pv1_step >> 1);
                }
            }
            pv1_move = 3;
        } else {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v + pv1_step;
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = bus_v + pv1_step;
            }
            pv1_move = 4;
        }
    }
}

/* As pv1_mppt_step, for PV2. */
void pv2_mppt_step(void)
{
    pv2_p_copy = pv2_p_sum;
    if (pv2_p_sum > (long)pv2_p_band + pv2_p_last) {
        pv2_flat_cnt = 0;
        if (pv2_score != 0) {
            pv2_score--;
        }
        if (pv2_score > 1) {
            pv2_score = 1;
        }
    } else if (pv2_p_last > (long)pv2_p_band + pv2_p_sum) {
        pv2_flat_cnt = 0;
        if (pv2_score < 3) {
            pv2_score++;
        }
        if (pv2_score < 2) {
            pv2_score = 2;
        }
    } else {
        pv2_flat_cnt++;
        if (pv2_flat_cnt > 3) {
            pv2_flat_cnt = 0;
            pv2_score = 3;
        }
    }
    if (pv_input_mode != PV_IN_PARALLEL) {
        if (pv2_i < pv2_i_start + 30 && pv2_v > pv2_v_80pct) {
            pv2_score = 0;
            pv2_v_last = pv2_v_ref + 5;
            pv2_step = 30;
        }
    } else if (pv1_i + pv2_i < pv1_i_start + pv2_i_start + 40 && pv2_v > pv2_v_80pct) {
        pv2_score = 0;
        pv2_v_last = pv2_v_ref + 5;
        pv2_step = 30;
    }
    if (pv2_score == 0 || pv2_score == 3) {
        pv2_p_last = pv2_p_sum;
    }
    if (pv2_boost_on != (long)pv2_boost_last) {
        pv2_boost_last = pv2_boost_on;
        pv2_score = 0;
        pv2_p_last = 0;
    }
    if (pv2_score == 3) {
        pv2_score = 2;
        if (pv2_step_age > 10) {
            pv2_step_age = 580;
        }
        if (pv2_v_ref < pv2_v_last) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v + pv2_step;
                if (pv2_move == 2) {
                    pv2_v_ref = pv2_v + pv2_step * 3;
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = bus_v + pv2_step;
                if (pv2_move == 2) {
                    pv2_v_ref = bus_v + pv2_step * 3;
                }
            }
            pv2_move = 1;
        } else {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                if (pv2_v_ref > pv_v_min + pv2_step) {
                    pv2_v_ref = pv2_v - pv2_step;
                    if (pv2_move == 1) {
                        pv2_v_ref = pv2_v - pv2_step * 3;
                    }
                } else {
                    pv2_v_ref = pv_v_min + (pv2_step >> 1);
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                if (pv2_v_ref > pv_v_min + pv2_step) {
                    pv2_v_ref = bus_v - pv2_step;
                    if (pv2_move == 1) {
                        pv2_v_ref = bus_v - pv2_step * 3;
                    }
                } else {
                    pv2_v_ref = pv_v_min + (pv2_step >> 1);
                }
            }
            pv2_move = 2;
        }
    } else if (pv2_score == 0) {
        pv2_score = 1;
        if (pv2_v_ref <= pv2_v_last) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                if (pv2_v_ref > pv_v_min + pv2_step) {
                    pv2_v_ref = pv2_v - pv2_step;
                } else {
                    pv2_v_ref = pv_v_min + (pv2_step >> 1);
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                if (pv2_v_ref > pv_v_min + pv2_step) {
                    pv2_v_ref = bus_v - pv2_step;
                } else {
                    pv2_v_ref = pv_v_min + (pv2_step >> 1);
                }
            }
            pv2_move = 3;
        } else {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v + pv2_step;
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = bus_v + pv2_step;
            }
            pv2_move = 4;
        }
    }
}

/* Clears the tracker's sums and score. */
void pv1_mppt_clear(void)
{
    pv1_mppt_div = 0;
    pv1_p_sum = 0;
    pv1_p_last = 0;
    pv1_score = 0;
    pv1_move = 0;
}

/* Clears the tracker's sums and score. */
void pv2_mppt_clear(void)
{
    pv2_mppt_div = 0;
    pv2_p_sum = 0;
    pv2_p_last = 0;
    pv2_score = 0;
    pv2_move = 0;
}

/* The tracker of PV1, once per half grid period. Over a limit (PV current, bus voltage,
   power_limit, the rating, or pv_curtail) the voltage reference goes up, away from the maximum
   power point; when that ends it goes back one step. Otherwise the power of the last 8 of 16 passes
   goes to pv1_mppt_step. The step falls with time, 5.0 to 1.5 V. With parallel inputs the power is
   that of both. */
void pv1_mppt(void)
{
    int margin;
    unsigned int check_s;
    check_s = 0;
    if (grid_code == 7 && (rated_power == 46000 || rated_power_b == 46000)) {
        margin = 250;
        check_s = 1;
    } else {
        margin = 0;
        check_s = 0;
    }
    if ((((long)pv_i_max << 10 >> 10 < pv1_i || bus_v > bus_v_ref + 200 || (unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) && ((bus_ramp_state == BUS_RAMP_DONE && discharge_bus_i <= 0) || (grid_connected == 0 && dcdc_mode == DCDC_CHARGE))) || pv_curtail == 1) {
        if ((long)pv_i_max << 10 >> 10 < pv1_i || bus_v > bus_v_ref + 200 || pv_curtail == 1) {
            pv1_backoff = 1;
        }
        if ((unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) {
            power_backoff = 1;
        }
        if (pv1_bypass == 0) {
            pv1_v_last = pv1_v;
            if (pv1_backoff == 1) {
                pv1_v_ref = pv1_v + (backoff_step << 1);
            } else if (hr178 == 1) {
                pv1_v_ref += 5;
            } else {
                pv1_v_ref = pv1_v + backoff_step;
            }
        } else if (pv1_bypass == 1) {
            pv1_v_last = bus_v;
            if (pv1_backoff == 1) {
                pv1_v_ref = bus_v + (backoff_step << 1);
            } else {
                pv1_v_ref = bus_v + backoff_step;
            }
        }
        pv1_mppt_clear();
        pv1_step_age = 580;
    } else {
        if (pv1_backoff == 1 || power_backoff == 1) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v_last - backoff_step;
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = pv1_v_last - backoff_step;
            }
            pv1_mppt_clear();
        }
        pv1_backoff = 0;
        power_backoff = 0;
    }
    if (pv1_mppt_div < 15) {
        pv1_mppt_div++;
        if (pv1_mppt_div + 7 >= 15) {
            if (pv_input_mode == PV_IN_PARALLEL) {
                pv1_p_sum = pv1_p_sum + pv1_p_now + pv2_p_now;
            } else {
                pv1_p_sum += pv1_p_now;
            }
        }
    } else {
        pv1_step = pv1_v_open / (pv1_step_age + 20);
        if (pv1_step < 15) {
            pv1_step = 15;
        }
        if (pv1_step > 50) {
            pv1_step = 50;
        }
        if (pv1_step_age < 580) {
            pv1_step_age += 2;
        }
        pv1_p_band = 10;
        if (power_backoff == 0 && pv1_backoff == 0) {
            pv1_mppt_step();
        } else {
            pv1_score = 1;
        }
        pv1_mppt_div = 0;
        pv1_p_sum = 0;
    }
    if (pv1_bypass == 0) {
        pv1_v_ref = clamp(pv1_v - 50, pv1_v_ref, pv1_v_open + 30);
    } else if (pv1_bypass == 1) {
        pv1_v_ref = clamp(bus_v - 50, pv1_v_ref, pv1_v_open + 100);
        pv1_v_ref = clamp(bus_v - 50, pv1_v_ref, pv1_v + 130);
    }
}

/* As pv1_mppt, for PV2. */
void pv2_mppt(void)
{
    int margin;
    unsigned int check_s;
    check_s = 0;
    if (grid_code == 7 && (rated_power == 46000 || rated_power_b == 46000)) {
        margin = 250;
        check_s = 1;
    } else {
        margin = 0;
        check_s = 0;
    }
    if ((((long)pv_i_max << 10 >> 10 < pv2_i || bus_v > bus_v_ref + 200 || (unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) && ((bus_ramp_state == BUS_RAMP_DONE && discharge_bus_i <= 0) || (grid_connected == 0 && dcdc_mode == DCDC_CHARGE))) || pv_curtail == 1) {
        if ((long)pv_i_max << 10 >> 10 < pv2_i || bus_v > bus_v_ref + 200 || pv_curtail == 1) {
            pv2_backoff = 1;
        }
        if ((unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) {
            power_backoff = 1;
        }
        if (pv2_bypass == 0) {
            pv2_v_last = pv2_v;
            if (pv2_backoff == 1) {
                pv2_v_ref = pv2_v + (backoff_step << 1);
            } else if (hr178 == 1) {
                pv2_v_ref += 5;
            } else {
                pv2_v_ref = pv2_v + backoff_step;
            }
        } else if (pv2_bypass == 1) {
            pv2_v_last = bus_v;
            if (pv2_backoff == 1) {
                pv2_v_ref = bus_v + (backoff_step << 1);
            } else {
                pv2_v_ref = bus_v + backoff_step;
            }
        }
        pv2_mppt_clear();
        pv2_step_age = 580;
    } else {
        if (pv2_backoff == 1 || power_backoff == 1) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v_last - backoff_step;
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = pv2_v_last - backoff_step;
            }
            pv2_mppt_clear();
        }
        pv2_backoff = 0;
        power_backoff = 0;
    }
    if (pv2_mppt_div < 15) {
        pv2_mppt_div++;
        if (pv2_mppt_div + 7 >= 15) {
            if (pv_input_mode == PV_IN_PARALLEL) {
                pv2_p_sum = pv2_p_sum + pv1_p_now + pv2_p_now;
            } else {
                pv2_p_sum += pv2_p_now;
            }
        }
    } else {
        pv2_step = pv2_v_open / (pv2_step_age + 20);
        if (pv2_step < 15) {
            pv2_step = 15;
        }
        if (pv2_step > 50) {
            pv2_step = 50;
        }
        if (pv2_step_age < 580) {
            pv2_step_age += 2;
        }
        pv2_p_band = 10;
        if (power_backoff == 0 && pv2_backoff == 0) {
            pv2_mppt_step();
        } else {
            pv2_score = 1;
        }
        pv2_mppt_div = 0;
        pv2_p_sum = 0;
    }
    if (pv2_bypass == 0) {
        pv2_v_ref = clamp(pv2_v - 50, pv2_v_ref, pv2_v_open + 30);
    } else if (pv2_bypass == 1) {
        pv2_v_ref = clamp(bus_v - 50, pv2_v_ref, pv2_v_open + 100);
        pv2_v_ref = clamp(bus_v - 50, pv2_v_ref, pv2_v + 130);
    }
}

/* The bus reference. Off grid: 10.0 V above the higher PV reference, at least bus_v_min_ref. On
   grid: the PV reference itself when it is high enough, and then the input feeds the bus without
   its boost; else bus_v_min_ref plus bus_margin, which starts at up to 20.0 V and falls by 0.3 V a
   pass. Never above bus_v_limit. */
void bus_v_ref_update(void)
{
    if (grid_connected == 0 && run_mode == RUN_ON) {
        if (pv1_v_ref > pv2_v_ref) {
            bus_v_ref_eps = pv1_v_ref + 100;
        } else {
            bus_v_ref_eps = pv2_v_ref + 100;
        }
        if (bus_v_ref_eps < bus_v_min_ref) {
            bus_v_ref_eps = bus_v_min_ref;
        }
        bus_v_ref = bus_v_ref_eps;
    } else {
        if (pv_input_mode != (long)pv_input_mode_last) {
            bus_margin_on = 0;
        }
        if (bus_v_min_ref < bus_v_limit) {
            bus_margin_max = bus_v_limit - bus_v_min_ref;
            if (bus_margin_max > 200) {
                bus_margin_max = 200;
            }
        } else {
            bus_margin_max = 0;
        }
        if (bus_margin_on == 1) {
            if (bus_margin >= 3) {
                bus_margin -= 3;
            }
            if (bus_margin < 3) {
                bus_margin = 0;
            }
        } else {
            bus_margin = 0;
        }
        if (pv_input_mode == PV_IN_ONE) {
            if (pv1_boost_on == 0) {
                if (pv1_v_ref >= bus_v_min_ref - 70) {
                    bus_v_ref = pv1_v_ref;
                    bus_margin_on = 0;
                } else {
                    bus_margin_on = 1;
                    bus_margin = bus_margin_max;
                    pv1_mppt_clear();
                    pv2_mppt_clear();
                    bus_v_ref = bus_v_min_ref + bus_margin;
                    if (pv1_i_avg > pv1_i_cap - 75) {
                        pv1_i_cap = pv1_i_avg + 75;
                    }
                }
                pv1_i_ref = ((unsigned long)pv1_i_raw << 10) / 827;
                pv1_i_ref_last = ((unsigned long)pv1_i_raw << 10) / 827;
                pv2_i_ref = ((unsigned long)pv2_i_raw << 10) / 827;
                pv2_i_ref_last = ((unsigned long)pv2_i_raw << 10) / 827;
                pv1_duty_out = 0;
                pv2_duty_out = 0;
                pv1_duty_rem = 0;
                pv2_duty_rem = 0;
            } else if (pv1_v_ref < bus_v_min_ref + bus_margin && pv1_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + bus_margin;
            } else {
                pv1_boost_idle = 0;
                bus_v_ref = pv1_v_ref;
            }
        } else if (pv_input_mode == PV_IN_TWO) {
            if (pv2_boost_on == 0) {
                if (pv2_v_ref >= bus_v_min_ref - 70) {
                    bus_v_ref = pv2_v_ref;
                    bus_margin_on = 0;
                } else {
                    bus_margin_on = 1;
                    bus_margin = bus_margin_max;
                    pv1_mppt_clear();
                    pv2_mppt_clear();
                    bus_v_ref = bus_v_min_ref + bus_margin;
                    if (pv2_i_avg > pv2_i_cap - 75) {
                        pv2_i_cap = pv2_i_avg + 75;
                    }
                }
                pv1_i_ref = ((unsigned long)pv1_i_raw << 10) / 827;
                pv1_i_ref_last = ((unsigned long)pv1_i_raw << 10) / 827;
                pv2_i_ref = ((unsigned long)pv2_i_raw << 10) / 827;
                pv2_i_ref_last = ((unsigned long)pv2_i_raw << 10) / 827;
                pv1_duty_out = 0;
                pv2_duty_out = 0;
                pv1_duty_rem = 0;
                pv2_duty_rem = 0;
            } else if (pv2_v_ref < bus_v_min_ref + bus_margin && pv2_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + bus_margin;
            } else {
                pv2_boost_idle = 0;
                bus_v_ref = pv2_v_ref;
            }
        } else if (pv_input_mode == PV_IN_PARALLEL) {
            if (pv_lead_input == 1) {
                if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                    if (pv1_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv1_v_ref;
                        bus_margin_on = 0;
                    } else {
                        bus_margin_on = 1;
                        bus_margin = bus_margin_max;
                        bus_v_ref = bus_v_min_ref + bus_margin;
                        if (pv1_i_cap - 150 < pv1_i_avg << 1) {
                            pv1_i_cap = (pv1_i_avg << 1) + 150;
                        }
                    }
                    pv1_i_ref = (long)(unsigned int)(((unsigned long)pv1_i_raw << 10) / 827) << 1;
                    pv1_i_ref_last = (long)(unsigned int)(((unsigned long)pv1_i_raw << 10) / 827) << 1;
                    pv2_i_ref = (long)(unsigned int)(((unsigned long)pv2_i_raw << 10) / 827) << 1;
                    pv2_i_ref_last = (long)(unsigned int)(((unsigned long)pv2_i_raw << 10) / 827) << 1;
                    pv1_duty_out = 0;
                    pv2_duty_out = 0;
                    pv1_duty_rem = 0;
                    pv2_duty_rem = 0;
                } else if (pv1_v_ref < bus_v_min_ref + bus_margin && pv1_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + bus_margin;
                } else {
                    pv1_boost_idle = 0;
                    bus_v_ref = pv1_v_ref;
                }
            } else if (pv_lead_input == 2) {
                if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                    if (pv2_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv2_v_ref;
                        bus_margin_on = 0;
                    } else {
                        bus_margin_on = 1;
                        bus_margin = bus_margin_max;
                        bus_v_ref = bus_v_min_ref + bus_margin;
                        if (pv2_i_cap - 150 < pv2_i_avg << 1) {
                            pv2_i_cap = (pv2_i_avg << 1) + 150;
                        }
                    }
                    pv1_i_ref = (long)(unsigned int)(((unsigned long)pv1_i_raw << 10) / 827) << 1;
                    pv1_i_ref_last = (long)(unsigned int)(((unsigned long)pv1_i_raw << 10) / 827) << 1;
                    pv2_i_ref = (long)(unsigned int)(((unsigned long)pv2_i_raw << 10) / 827) << 1;
                    pv2_i_ref_last = (long)(unsigned int)(((unsigned long)pv2_i_raw << 10) / 827) << 1;
                    pv1_duty_out = 0;
                    pv2_duty_out = 0;
                    pv1_duty_rem = 0;
                    pv2_duty_rem = 0;
                } else if (pv2_v_ref < bus_v_min_ref + bus_margin && pv2_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + bus_margin;
                } else {
                    pv2_boost_idle = 0;
                    bus_v_ref = pv2_v_ref;
                }
            }
        } else if (pv_input_mode == PV_IN_SEPARATE) {
            if (pv1_v_ref >= pv2_v_ref) {
                if (pv1_boost_on == 0) {
                    if (pv1_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv1_v_ref;
                        bus_margin_on = 0;
                    } else {
                        bus_margin_on = 1;
                        bus_margin = bus_margin_max;
                        bus_v_ref = bus_v_min_ref + bus_margin;
                        pv1_v_last = pv1_v;
                        if (bus_v <= pv1_v + pv1_v_ref) {
                            pv1_v_ref = pv1_v + pv1_v_ref - bus_v;
                        }
                        if (pv1_i_avg > pv1_i_cap - 75) {
                            pv1_i_cap = pv1_i_avg + 75;
                        }
                    }
                    pv1_i_ref = ((unsigned long)pv1_i_raw << 10) / 827;
                    pv1_i_ref_last = ((unsigned long)pv1_i_raw << 10) / 827;
                    pv1_duty_out = 0;
                    pv1_duty_rem = 0;
                } else if (pv1_v_ref < bus_v_min_ref + bus_margin && pv1_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + bus_margin;
                } else {
                    pv1_boost_idle = 0;
                    pv1_v_last = bus_v;
                    if (pv1_v <= bus_v + pv1_v_ref) {
                        pv1_v_ref = bus_v + pv1_v_ref - pv1_v;
                    }
                    bus_v_ref = pv1_v_ref;
                }
            } else if (pv2_boost_on == 0) {
                if (pv2_v_ref >= bus_v_min_ref - 70) {
                    bus_v_ref = pv2_v_ref;
                    bus_margin_on = 0;
                } else {
                    bus_margin_on = 1;
                    bus_margin = bus_margin_max;
                    bus_v_ref = bus_v_min_ref + bus_margin;
                    pv2_v_last = pv2_v;
                    if (bus_v <= pv2_v + pv2_v_ref) {
                        pv2_v_ref = pv2_v + pv2_v_ref - bus_v;
                    }
                    if (pv2_i_avg > pv2_i_cap - 75) {
                        pv2_i_cap = pv2_i_avg + 75;
                    }
                }
                pv2_i_ref = ((unsigned long)pv2_i_raw << 10) / 827;
                pv2_i_ref_last = ((unsigned long)pv2_i_raw << 10) / 827;
                pv2_duty_out = 0;
                pv2_duty_rem = 0;
            } else if (pv2_v_ref < bus_v_min_ref + bus_margin && pv2_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + bus_margin;
            } else {
                pv2_boost_idle = 0;
                pv2_v_last = bus_v;
                if (pv2_v <= bus_v + pv2_v_ref) {
                    pv2_v_ref = bus_v + pv2_v_ref - pv2_v;
                }
                bus_v_ref = pv2_v_ref;
            }
        }
        pv_input_mode_last = pv_input_mode;
    }
    if (bus_v_ref > bus_v_limit) {
        bus_v_ref = bus_v_limit;
    }
}

/* Turns the boost of each input on when its reference is below the bus reference, and off
   otherwise; pv_direct or pvN_bypass then says which input sets the bus voltage. More than 7
   changes within 6000 passes switch bus_v_extra between 0 and 15.0 V. */
void boost_select(void)
{
    if (boost_sel_time < 6000) {
        boost_sel_time++;
    } else {
        boost_sel_time = 0;
        boost_sel1_cnt = 0;
        boost_sel2_cnt = 0;
    }
    if (pv_input_mode == PV_IN_ONE) {
        pv1_bypass = 0;
        pv2_bypass = 0;
        if (pv1_v_ref < bus_v_ref) {
            pv1_boost_on = 1;
            pv_direct = 0;
        } else if (pv1_v_ref >= bus_v_ref) {
            pv1_boost_on = 0;
            pv_direct = 1;
        } else {
            pv_direct = 0;
            pv1_boost_on = 0;
        }
        pv2_boost_on = 0;
        if (pv1_boost_on != (long)boost_sel1_last) {
            if (boost_sel1_cnt < 10) {
                boost_sel1_cnt++;
            }
            if (boost_sel1_cnt > 7) {
                boost_sel1_cnt = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        boost_sel1_last = pv1_boost_on;
    } else if (pv_input_mode == PV_IN_TWO) {
        pv1_bypass = 0;
        pv2_bypass = 0;
        if (pv2_v_ref < bus_v_ref) {
            pv2_boost_on = 1;
            pv_direct = 0;
        } else if (pv2_v_ref >= bus_v_ref) {
            pv2_boost_on = 0;
            pv_direct = 2;
        } else {
            pv_direct = 0;
            pv2_boost_on = 0;
        }
        pv1_boost_on = 0;
        if (pv2_boost_on != (long)boost_sel2_last) {
            if (boost_sel2_cnt < 10) {
                boost_sel2_cnt++;
            }
            if (boost_sel2_cnt > 7) {
                boost_sel2_cnt = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        boost_sel2_last = pv2_boost_on;
    } else if (pv_input_mode == PV_IN_SEPARATE) {
        if (pv1_v_ref < bus_v_ref) {
            pv1_boost_on = 1;
            pv1_bypass = 0;
        } else if (pv1_v_ref >= bus_v_ref) {
            pv1_boost_on = 0;
            pv1_bypass = 1;
        } else {
            pv1_boost_on = 0;
        }
        if (pv2_v_ref < bus_v_ref) {
            pv2_boost_on = 1;
            pv2_bypass = 0;
        } else if (pv2_v_ref >= bus_v_ref) {
            pv2_boost_on = 0;
            pv2_bypass = 1;
        } else {
            pv2_boost_on = 0;
        }
        if (pv1_v_ref >= pv2_v_ref) {
            pv2_bypass = 0;
        } else {
            pv1_bypass = 0;
        }
        pv_direct = 0;
        if (pv1_boost_on == 1 && pv2_boost_on == 1) {
            boost_sel1_last = 1;
        } else {
            boost_sel1_last = 0;
        }
        if (boost_sel1_last != (long)boost_sel2_last) {
            if (boost_sel2_cnt < 10) {
                boost_sel2_cnt++;
            }
            if (boost_sel2_cnt > 7) {
                boost_sel2_cnt = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        boost_sel2_last = boost_sel1_last;
    } else if (pv_input_mode == PV_IN_PARALLEL) {
        pv1_bypass = 0;
        pv2_bypass = 0;
        if (pv_lead_input == 1) {
            if (pv1_v_ref < bus_v_ref) {
                pv1_boost_on = 1;
                pv_direct = 0;
            } else if (pv1_v_ref >= bus_v_ref) {
                pv1_boost_on = 0;
                pv_direct = 1;
            } else {
                pv_direct = 0;
                pv1_boost_on = 0;
            }
            if (pv1_boost_on == 1) {
                pv2_boost_on = 1;
            } else {
                pv2_boost_on = 0;
            }
            if (pv1_boost_on != (long)boost_sel1_last) {
                if (boost_sel1_cnt < 10) {
                    boost_sel1_cnt++;
                }
                if (boost_sel1_cnt > 7) {
                    boost_sel1_cnt = 0;
                    if (bus_v_extra == 0) {
                        bus_v_extra = 150;
                    } else {
                        bus_v_extra = 0;
                    }
                }
            }
            boost_sel1_last = pv1_boost_on;
        } else if (pv_lead_input == 2) {
            if (pv2_v_ref < bus_v_ref) {
                pv2_boost_on = 1;
                pv_direct = 0;
            } else if (pv2_v_ref >= bus_v_ref) {
                pv2_boost_on = 0;
                pv_direct = 2;
            } else {
                pv_direct = 0;
                pv2_boost_on = 0;
            }
            if (pv2_boost_on == 1) {
                pv1_boost_on = 1;
            } else {
                pv1_boost_on = 0;
            }
            if (pv2_boost_on != (long)boost_sel2_last) {
                if (boost_sel2_cnt < 10) {
                    boost_sel2_cnt++;
                }
                if (boost_sel2_cnt > 7) {
                    boost_sel2_cnt = 0;
                    if (bus_v_extra == 0) {
                        bus_v_extra = 150;
                    } else {
                        bus_v_extra = 0;
                    }
                }
            }
            boost_sel2_last = pv2_boost_on;
        }
    }
}

/* Chooses pv_input_mode from the two PV voltages. With both inputs up it waits: the inputs become
   separate when the difference of the voltages moves more than 9.0 V from pv_v_diff0 for 10 passes,
   and parallel otherwise. Parallel inputs become separate at 15.0 V for 20 passes. */
void pv_input_mode_update(void)
{
    if (pv1_v > pv_v_min - 100 && pv2_v > pv_v_min - 100) {
        pv_both = PV_BOTH_YES;
        if (pv_both_time < 20) {
            bus_floor_update();
            pv_mode_state = PV_MODE_WAIT;
            pv_input_mode = PV_IN_TWO;
        } else if (pv_input_mode < PV_IN_PARALLEL && grid_connected == 1) {
            mppt_state = MPPT_RESTART;
            pv_mode_state = PV_MODE_SET;
            pv_input_mode = PV_IN_PARALLEL;
            pv_diff_cnt = 0;
        }
    } else if (pv1_v > pv_v_min - 100) {
        if (pv_input_mode >= PV_IN_PARALLEL && grid_connected == 1) {
            mppt_state = MPPT_RESTART;
        }
        pv_mode_state = PV_MODE_SET;
        pv_input_mode = PV_IN_ONE;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = PV_BOTH_NO;
    } else if (pv2_v > pv_v_min - 100) {
        if (pv_input_mode >= PV_IN_PARALLEL && grid_connected == 1) {
            mppt_state = MPPT_RESTART;
        }
        pv_mode_state = PV_MODE_SET;
        pv_input_mode = PV_IN_TWO;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = PV_BOTH_NO;
    } else {
        pv_mode_state = PV_MODE_NONE;
        pv_input_mode = PV_IN_NONE;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = PV_BOTH_NO;
    }
    if (pv_bus_mode_now == PV_BUS_NORMAL && inverter_on != 0) {
        if (grid_connected == 0) {
            return;
        } else if (pv_mode_state == PV_MODE_WAIT) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(pv1_v - pv2_v - pv_v_diff0)) > 90) {
                if (pv_diff_cnt < 10) {
                    pv_diff_cnt++;
                } else {
                    pv_input_mode = PV_IN_SEPARATE;
                    mppt_state = MPPT_RESTART;
                    pv_both_time = 20;
                    pv_mode_state = PV_MODE_SET;
                    pv_diff_cnt = 0;
                }
            } else {
                pv_diff_cnt = 0;
            }
        } else if (pv_mode_state == PV_MODE_SET && pv_input_mode == PV_IN_PARALLEL) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(pv1_v - pv2_v - pv_v_diff0)) > 150) {
                if (pv_diff_cnt < 20) {
                    pv_diff_cnt++;
                } else {
                    pv_input_mode = PV_IN_SEPARATE;
                    mppt_state = MPPT_RESTART;
                    pv_both_time = 20;
                    pv_mode_state = PV_MODE_SET;
                }
            } else {
                pv_diff_cnt = 0;
            }
        } else {
            pv_diff_cnt = 0;
        }
    }
}

/* Raises inv_i_max by 5 a pass to inv_i_limit after a start, and the caps of the PV current slowly
   to their limits. */
void current_ramp_update(void)
{
    unsigned int wait1;
    unsigned int wait2;
    if (inv_state == INV_GRID) {
        inv_i_max += 5;
        if (inv_i_max > inv_i_limit) {
            inv_i_max = inv_i_limit;
        }
    } else if (inv_state == INV_EPS) {
        inv_i_max = inv_i_limit;
    } else {
        inv_i_max = 200;
        phase_lead = 0;
    }
    if (mppt_running == 1) {
        pv1_i_cap_div++;
        pv2_i_cap_div++;
        if (pv1_v > (unsigned long)bus_v_limit * 85 / 100) {
            wait1 = 4;
        } else {
            wait1 = 2;
        }
        if (pv2_v > (unsigned long)bus_v_limit * 85 / 100) {
            wait2 = 4;
        } else {
            wait2 = 2;
        }
        if (pv_input_mode == PV_IN_PARALLEL) {
            if (pv_lead_input == 1) {
                wait2 = wait1;
            } else {
                wait1 = wait2;
            }
        }
        if (pv1_i_cap_div >= wait1) {
            pv1_i_cap_div = 0;
            if (pv_input_mode == PV_IN_SEPARATE) {
                pv1_i_cap++;
            } else {
                pv1_i_cap += 2;
            }
        }
        if (pv2_i_cap_div >= wait2) {
            pv2_i_cap_div = 0;
            if (pv_input_mode == PV_IN_SEPARATE) {
                pv2_i_cap++;
            } else {
                pv2_i_cap += 2;
            }
        }
        if (pv1_i_cap >= pv1_i_max) {
            pv1_i_cap = pv1_i_max;
        }
        if (pv2_i_cap >= pv2_i_max) {
            pv2_i_cap = pv2_i_max;
        }
    } else {
        pv1_i_cap = 0;
        pv2_i_cap = 0;
    }
}

/* Starts the trackers after MPPT_RESTART (10 passes of rest, then references 5.0 V below the open
   voltage) and runs those that pv_input_mode asks for, then the bus reference and the boosts. The
   references move by 1.0 V in a back-off, 0.5 V below 700 W. match: pv_lead_input is always 2; the
   choice before it is overwritten. */
void mppt_run(void)
{
    if (pv_stage_on == 0) {
        mppt_state = MPPT_RESTART;
        mppt_start_cnt = 0;
        var_ADE7 = 0;
        mppt_running = 0;
        pv1_v_open = 0;
        pv2_v_open = 0;
        pv1_v_ref = 0;
        pv2_v_ref = 0;
    } else {
        if (mppt_state == MPPT_RESTART) {
            pv_stage_restart();
            if (mppt_start_cnt < 10) {
                mppt_start_cnt++;
                return;
            }
            if (trip_timer != 0) {
                return;
            }
            mppt_start_cnt = 0;
            pv1_bypass = 0;
            pv2_bypass = 0;
            var_ADE6 = 0;
            var_ADEF = 0;
            var_ADE7 = 0;
            mppt_state = MPPT_STARTED;
            pv1_step_age = 1;
            pv2_step_age = 1;
            pv1_move = 0;
            pv2_move = 0;
            pv1_v_open = pv1_v;
            pv2_v_open = pv2_v;
            pv1_v_last = pv1_v_open;
            if (pv1_v_last > 50) {
                pv1_v_ref = pv1_v_last - 50;
            } else {
                pv1_v_ref = 0;
            }
            pv2_v_last = pv2_v_open;
            if (pv2_v_last > 50) {
                pv2_v_ref = pv2_v_last - 50;
            } else {
                pv2_v_ref = 0;
            }
            pv_i_ref_preload();
            backoff_step = 10;
            if (pv_v_diff0_set == 0) {
                pv_v_diff0_set = 1;
                pv_v_diff0 = pv1_v - pv2_v;
                if (pv_v_diff0 > 200) {
                    pv_v_diff0 = 200;
                }
                if (pv_v_diff0 < -200) {
                    pv_v_diff0 = 65336;
                }
            }
            if (pv_input_mode >= PV_IN_PARALLEL && pv_input_mode == PV_IN_PARALLEL) {
                if (pv1_v >= pv2_v && pv2_v > pv_v_min + 100) {
                    pv_lead_input = 2;
                } else {
                    pv_lead_input = 1;
                }
                pv_lead_input = 2;
            }
        } else {
            if (pv1_bypass == 0) {
                if (pv1_v_open < pv1_v) {
                    pv1_v_open = pv1_v;
                }
            } else if (pv1_bypass == 1 && pv1_v_open < pv1_v + 30) {
                pv1_v_open = pv1_v + 30;
            }
            if (pv2_bypass == 0) {
                if (pv2_v_open < pv2_v) {
                    pv2_v_open = pv2_v;
                }
            } else if (pv2_bypass == 1 && pv2_v_open < pv2_v + 30) {
                pv2_v_open = pv2_v + 30;
            }
            pv1_v_80pct = ((unsigned long)pv1_v_open << 3) / 10;
            pv2_v_80pct = ((unsigned long)pv2_v_open << 3) / 10;
            if (pv1_v_open < pv_v_min + 50) {
                pv1_v_open = pv_v_min + 50;
            }
            if (pv2_v_open < pv_v_min + 50) {
                pv2_v_open = pv_v_min + 50;
            }
            if (pv1_v_80pct < pv_v_min + 50) {
                pv1_v_80pct = pv_v_min + 50;
            }
            if (pv2_v_80pct < pv_v_min + 50) {
                pv2_v_80pct = pv_v_min + 50;
            }
            if (mppt_state == MPPT_STARTED) {
                mppt_state++;
            }
            if (power_limit < 7000) {
                backoff_step = 5;
            } else {
                backoff_step = 10;
            }
            if (pv_input_mode == PV_IN_ONE) {
                pv1_mppt();
            } else if (pv_input_mode == PV_IN_TWO) {
                pv2_mppt();
            } else if (pv_input_mode == PV_IN_PARALLEL) {
                if (pv_lead_input == 1) {
                    pv1_mppt();
                } else if (pv_lead_input == 2) {
                    pv2_mppt();
                }
            } else if (pv_input_mode == PV_IN_SEPARATE) {
                if (pv1_bypass == 1) {
                    pv2_mppt();
                    pv1_mppt();
                } else if (pv2_bypass == 1) {
                    pv1_mppt();
                    pv2_mppt();
                } else {
                    pv1_mppt();
                    pv2_mppt();
                }
            }
        }
        bus_v_ref_update();
        boost_select();
        mppt_running = 1;
    }
}
