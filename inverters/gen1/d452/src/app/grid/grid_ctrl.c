// cflags: -Ooff
/* grid_ctrl.c: Grid protection and the power limits: reactive power modes, the thirteen limits behind
   power_limit, over-frequency derating, the Italian auto test, the grid voltage and frequency
   checks, DC injection and leakage current. task1 (pv/meas_mppt.c) calls them. */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int v_out_cnt = 0;
unsigned int unused_AC49;
unsigned int v10min_tripped = 0;
unsigned int f_in_side = SIDE_INSIDE;
unsigned int var_AC48 = 0;
unsigned int v_in_cnt = 0;
unsigned int f_out_side = SIDE_INSIDE;
unsigned int grid_loss_cnt = 0;
unsigned int f_out_cnt = 0;
unsigned int grid_loss_cnt2 = 0;
unsigned int heatsink_cnt = 0;
unsigned int leak_ok_cnt = 0;
unsigned int grid_v_hist_idx = 0;
unsigned int restart_ramp_on = 0;
unsigned int leak_test_step = 0;
unsigned int leak_high_cnt = 0;
unsigned int leak_step250_cnt = 0;
unsigned int leak_step500_cnt = 0;
unsigned int leak_zero_cnt = 0;
unsigned int grid_v_sum_cnt = 0;
unsigned int leak_rms_zero = 2011;
unsigned int leak_mean_zero = 2011;
unsigned int grid_v_avg = 0;
unsigned int grid_v_derate_pct = 0;
int react_target = 0;
unsigned int pf_ctrl_on = 0;
unsigned int volt_var_on = 0;
unsigned int volt_var_cnt = 0;
unsigned int freq_watt_div = 0;
unsigned int reconnect_ramp_div = 0;
unsigned int grid_v_derate_cnt = 0;
unsigned int grid_port_max_last = 0;
unsigned int volt_var_off_cnt = 0;
unsigned int freq_state = FREQ_NORMAL;
unsigned int ff_gain_div = 0;
unsigned int grid_check_wait = 0;
unsigned int freq_ok_cnt = 0;
unsigned int phase_lead_first = 1;
unsigned int batt_p_cnt = 0;
int phase_lead_target = 0;
unsigned int auto_test_expect_ms = 0;
unsigned int auto_test_tol_ms = 0;
unsigned int freq_high_cnt = 0;
long grid_v_sum = 0;
unsigned int unused_AC4B;
unsigned int phase_lead_div = 0;
unsigned int f_in_cnt = 0;
unsigned int auto_test_idle_cnt = 0;
unsigned int leak_idx = 0;
unsigned int var_AC62 = 0;
unsigned int bus_min_restored = 0;
unsigned int bus_v_ref_idle = 0;
unsigned int restart_ramp_div = 0;
unsigned int bus_floor_cnt = 0;
unsigned int dci_clear_cnt = 0;
unsigned int dci_cnt_b = 0;
int ff_gain_target = 0;
unsigned int grid_silent_cnt = 0;
unsigned int dci_settle_cnt = 0;
unsigned int sensor_bad_cnt = 0;
unsigned long bus_floor_rms = 0;
long unused_AC7C;
unsigned long restart_p = 0;
unsigned long freq_p_start = 0;
unsigned long leak_rms_zero_sum = 0;
unsigned long freq_p = 0;
unsigned long freq_p_rem = 0;
long unused_AC8E;
unsigned long volt_var_v_sum = 0;
unsigned long ramp_p = 0;
long temp_p = 0;
long grid_v_p = 0;
unsigned long leak_mean_zero_sum = 0;
long batt_p_sum = 0;
unsigned int dci_cnt = 0;
long derate_p = 0;
long unused_AC82;
unsigned long freq_p_target = 0;
long fault_word_last = 0;
unsigned long bus_floor_peak = 0;
int leak_rms_ring[4] = {0};
int leak_mean_ring[4] = {0};
int leak_mean_hist[20] = {0};
int leak_rms_hist[20] = {0};
unsigned int grid_v_hist[200] = {
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300};
// ebss-end

/* interpolates between two points of the HR130 to HR137 curve */
unsigned int pf_curve_point(int x, int x0, int y0, int x1, int y1)
{
    unsigned int y;
    int x_mid;
    int y_mid;
    if (y0 >= 0 && y0 <= 2000) {
        y0 = 10000 - y0;
    }
    if (y1 >= 0 && y1 <= 2000) {
        y1 = 10000 - y1;
    }
    if ((y0 <= 10000 && y1 <= 10000) || (y0 >= 18000 && y1 >= 18000)) {
        y = y0 + (int)((long)(y1 - y0) * (x - x0) / (long)(x1 - x0));
    } else {
        if (y0 <= 10000 && y1 >= 18000) {
            x_mid = x1 - (int)((long)(x1 - x0) * (20000 - y1) / (long)(30000 - y0 - y1));
        } else if (y0 >= 18000 && y1 <= 10000) {
            x_mid = x1 - (int)((long)(x1 - x0) * (10000 - y1) / (long)(30000 - y0 - y1));
        }
        if (x >= x0 && x <= x_mid) {
            if (y0 <= 10000 && y1 >= 18000) {
                y_mid = 10000;
            } else if (y0 >= 18000 && y1 <= 10000) {
                y_mid = 20000;
            }
            y = y0 + (int)((long)(y_mid - y0) * (x - x0) / (long)(x_mid - x0));
        } else if (x > x_mid && x <= x1) {
            if (y0 <= 10000 && y1 >= 18000) {
                y_mid = 20000;
            } else if (y0 >= 18000 && y1 <= 10000) {
                y_mid = 10000;
            }
            y = y_mid + (int)((long)(y1 - y_mid) * (x - x_mid) / (long)(x1 - x_mid));
        }
    }
    return y;
}

/* reactive power from the grid voltage, HR138 to HR141 */
void volt_var_ctrl(void)
{
    int q_max;
    int q;
    volt_var_v_sum += (long)grid_v_rms;
    volt_var_cnt++;
        if (volt_var_cnt >= 8) {
        grid_v_avg = volt_var_v_sum >> 3;
        volt_var_cnt = 0;
        volt_var_v_sum = 0;
    }
    q_max = 492;
    if (grid_v_avg > hr139) {
        q = q_max;
        q_target = (long)q * rated_power_b + 512 >> 10;
        react_peak_last = react_peak;
        react_target = (14 * q_target + (grid_v_rms >> 1)) / (long)grid_v_rms;
        if (react_target - react_peak_last > 5) {
            react_peak = react_peak_last + 5;
        } else if (react_target - react_peak_last < -5) {
            react_peak = react_peak_last - 5;
        } else {
            react_peak = react_target;
        }
        reactive_on = 1;
    } else if (grid_v_avg >= hr138 && grid_v_avg <= hr139) {
        if (hr139 != (unsigned long)hr138) {
            if (grid_v_avg >= 2504 && grid_v_avg <= 2510) {
                grid_v_avg = 2507;
            }
            q = ((long)q_max * ((long)grid_v_avg - hr138) + ((hr139 - hr138) >> 1)) / (hr139 - hr138);
            q_target = (long)q * rated_power_b + 512 >> 10;
            react_peak_last = react_peak;
            react_target = (14 * q_target + (grid_v_rms >> 1)) / (long)grid_v_rms;
            if (react_target - react_peak_last > 5) {
                react_peak = react_peak_last + 5;
            } else if (react_target - react_peak_last < -5) {
                react_peak = react_peak_last - 5;
            } else {
                react_peak = react_target;
            }
            reactive_on = 1;
        }
    } else if (grid_v_avg > hr140 && grid_v_avg < hr138) {
        reactive_on = 0;
        q = 0;
        q_target = 0;
        react_peak = 0;
        react_peak_last = 0;
    } else if (grid_v_avg >= hr141 && grid_v_avg <= hr140) {
        if (hr141 != (unsigned long)hr140) {
            if (grid_v_avg >= 2090 && grid_v_avg <= 2096) {
                grid_v_avg = 2093;
            }
            q = ((long)q_max * ((long)grid_v_avg - hr140) - (long)((hr140 - hr141) >> 1)) / (hr140 - hr141);
            q_target = (long)q * rated_power_b - 512 >> 10;
            react_peak_last = react_peak;
            react_target = (14 * q_target - (grid_v_rms >> 1)) / (long)grid_v_rms;
            if (react_peak_last - react_target > 5) {
                react_peak = react_peak_last - 5;
            } else if (react_peak_last - react_target < -5) {
                react_peak = react_peak_last + 5;
            } else {
                react_peak = react_target;
            }
            reactive_on = 1;
        }
    } else {
        q = -q_max;
        q_target = (long)q * rated_power_b - 512 >> 10;
        react_peak_last = react_peak;
        react_target = (14 * q_target - (grid_v_rms >> 1)) / (long)grid_v_rms;
        if (react_peak_last - react_target > 5) {
            react_peak = react_peak_last - 5;
        } else if (react_peak_last - react_target < -5) {
            react_peak = react_peak_last + 5;
        } else {
            react_peak = react_target;
        }
        reactive_on = 1;
    }
}

/* chooses pf_x1000 by HR122 */
void reactive_mode_update(void)
{
    unsigned long s_ratio;
    if (pf_mode == PFM_UNITY || grid_code == 11) {
        reactive_on = 0;
        pf_x1000 = 1000;
        pf_ctrl_on = 0;
    } else if (pf_mode == PFM_FIXED) {
        if ((grid_code == GRID_CODE_ITALY && load_percent >= 8) || (grid_code == 7 && load_percent >= 8)) {
            if (pf_setting >= 0 && pf_setting <= 2500) {
                pf_x1000 = (10000 - pf_setting) / 10;
                reactive_on = 1;
            } else if (pf_setting >= 17500 && pf_setting <= 20000) {
                pf_x1000 = (10000 - pf_setting) / 10;
                reactive_on = 1;
            } else {
                reactive_on = 0;
                pf_x1000 = 1000;
            }
        } else {
            reactive_on = 0;
            pf_x1000 = 1000;
        }
        pf_ctrl_on = 0;
    } else if (pf_mode == PFM_LOAD) {
        if (grid_code == GRID_CODE_ITALY) {
            if (grid_v_rms > hr144 && load_percent >= 50) {
                pf_ctrl_on = 1;
            } else if (grid_v_rms < hr145 || load_percent < 50) {
                pf_ctrl_on = 0;
            }
        } else if (grid_code == 7) {
            if (load_percent >= 50) {
                pf_ctrl_on = 1;
            } else {
                pf_ctrl_on = 0;
            }
        }
        if (pf_ctrl_on == 1) {
            if (grid_code == 7) {
                pf_x1000 = 1080 - (unsigned int)(((unsigned long)load_percent << 4) / 10);
                if (pf_x1000 < 920) {
                    pf_x1000 = 920;
                }
            } else if (grid_code == GRID_CODE_ITALY) {
                if (hr126 == 1) {
                    pf_x1000 = 1100 - (load_percent << 1);
                    if (pf_x1000 < 900) {
                        pf_x1000 = 900;
                    }
                } else if (hr126 == 0) {
                    pf_x1000 = 1050 - load_percent;
                    if (pf_x1000 < 950) {
                        pf_x1000 = 950;
                    }
                }
            }
            reactive_on = 1;
        } else {
            reactive_on = 0;
            pf_x1000 = 1000;
        }
    } else if (pf_mode == PFM_CURVE) {
        if (grid_code == GRID_CODE_ITALY) {
            if (grid_v_rms > hr144) {
                pf_ctrl_on = 1;
            } else if (grid_v_rms < hr145) {
                pf_ctrl_on = 0;
            }
        }
        if (pf_ctrl_on == 1 || grid_code != GRID_CODE_ITALY) {
            if (hr130 > 100 || hr132 > 100 || load_percent < 8) {
                reactive_on = 0;
                pf_x1000 = 1000;
            } else {
                if (hr131 > 2000 && hr131 < 10000) {
                    hr131 = 2000;
                } else if (hr131 > 10000 && hr131 < 18000) {
                    hr131 = 18000;
                }
                if (hr133 > 2000 && hr133 < 10000) {
                    hr133 = 2000;
                } else if (hr133 > 10000 && hr133 < 18000) {
                    hr133 = 18000;
                }
                if (hr135 > 2000 && hr135 < 10000) {
                    hr135 = 2000;
                } else if (hr135 > 10000 && hr135 < 18000) {
                    hr135 = 18000;
                }
                if (hr137 > 2000 && hr137 < 10000) {
                    hr137 = 2000;
                } else if (hr137 > 10000 && hr137 < 18000) {
                    hr137 = 18000;
                }
                if (load_percent <= hr132) {
                    pf_curve_word = pf_curve_point(load_percent, hr130, hr131, hr132, hr133);
                } else if (hr134 <= 100 && load_percent > hr132 && load_percent <= hr134) {
                    pf_curve_word = pf_curve_point(load_percent, hr132, hr133, hr134, hr135);
                } else if (hr136 <= 100 && load_percent > hr134) {
                    pf_curve_word = pf_curve_point(load_percent, hr134, hr135, hr136, hr137);
                }
                if (pf_curve_word < 8000) {
                    pf_curve_word = 8000;
                } else if (pf_curve_word > 10000 && pf_curve_word < 18000) {
                    pf_curve_word = 18000;
                }
                if (pf_curve_word >= 8000 && pf_curve_word <= 10000) {
                    pf_x1000 = pf_curve_word / 10;
                } else if (pf_curve_word >= 18000 && pf_curve_word <= 20000) {
                    pf_x1000 = (10000 - pf_curve_word) / 10;
                }
                reactive_on = 1;
            }
        } else {
            reactive_on = 0;
            pf_x1000 = 1000;
        }
    } else if (pf_mode == PFM_RATE_POS || pf_mode == PFM_RATE_NEG) {
        if (reactive_rate != 0 && reactive_rate <= 50) {
            q_target = (unsigned long)fabs((float)inv_p_now) * reactive_rate / 100;
            s_ratio = (long)rms32(100 * ((long)reactive_rate * reactive_rate) + 1000000, 1);
            pf_x1000 = 1000000 / s_ratio;
            if (pf_mode != PFM_RATE_POS && pf_mode == PFM_RATE_NEG) {
                pf_x1000 = -pf_x1000;
            }
            reactive_on = 1;
        } else {
            reactive_on = 0;
            pf_x1000 = 1000;
            q_target = 0;
            react_peak = 0;
            react_peak_last = 0;
        }
        pf_ctrl_on = 0;
    } else if (pf_mode == PFM_VOLT_VAR) {
        if (grid_code == GRID_CODE_ITALY) {
            if (load_percent > hr142) {
                volt_var_on = 1;
            } else if (load_percent < hr143 && volt_var_on == 1) {
                volt_var_off_cnt++;
                if (volt_var_off_cnt > 25) {
                    volt_var_on = 0;
                    volt_var_off_cnt = 0;
                }
            }
            if (volt_var_on == 1) {
                volt_var_ctrl();
            } else {
                reactive_on = 0;
                pf_x1000 = 1000;
                q_target = 0;
                react_peak = 0;
                react_peak_last = 0;
            }
        } else {
            reactive_on = 0;
            pf_x1000 = 1000;
        }
        pf_ctrl_on = 0;
    }
}

/* limits from HR50, phase_power_limit and the power factor */
void rated_limits_update(void)
{
    long p_pf;
    long dead;
    p_pf = 0;
    dead = 0;
    p_pf = rated_power_b;
    active_rate = clamp(0, active_rate, 100);
    limit_active_rate = (long)active_rate * rated_power / 100;
    phase_power_limit = clamp(0, phase_power_limit, 100);
    limit_phase = (long)phase_power_limit * rated_power / 100;
    limit_phase += 200;
    if (run_mode == RUN_ON && grid_connected == 1 && ct_sign == 1) {
        reactive_mode_update();
    } else {
        reactive_on = 0;
    }
    if (reactive_on == 1) {
        p_pf = (unsigned long)fabs((float)pf_x1000) * rated_power_b / 1000;
        if (p_pf < rated_power_b) {
            limit_pf = p_pf;
        } else {
            limit_pf = rated_power_b;
        }
    } else {
        limit_pf = rated_power_b;
    }
}

/* halves the limit as the bus nears its maximum */
void bus_v_derate(void)
{
    unsigned long cut;
    if (bus_v > bus_v_derate_start) {
        if (bus_v_limit > bus_v_derate_start && bus_v < bus_v_limit) {
            cut = 500 * ((unsigned long)bus_v - bus_v_derate_start) / ((long)bus_v_limit - bus_v_derate_start);
        } else {
            cut = 500;
        }
        if (cut > 500) {
            cut = 500;
        }
        limit_bus_v = (1000 - cut) * rated_power / 1000;
    } else {
        limit_bus_v = rated_power;
    }
}

/* lowers the limit near the grid voltage limit */
void grid_v_derate(void)
{
    if (grid_v_derate_start > v_high_in - 10) {
        grid_v_derate_start = v_high_in - 10;
    }
    if (run_mode == RUN_ON && grid_v_rms > grid_v_derate_start) {
        grid_v_derate_pct = (unsigned long)(grid_v_rms - grid_v_derate_start) * 100 / (v_high_in - grid_v_derate_start);
        if (grid_v_derate_pct > 50) {
            if (grid_v_derate_pct < 80) {
                grid_v_derate_cnt = 0;
                derate_p = (long)fabs((float)inv_p_now);
                limit_grid_v = derate_p;
                derate_p += 200;
                if (derate_p > rated_power) {
                    derate_p = rated_power;
                }
            } else if (grid_v_derate_cnt < 50) {
                grid_v_derate_cnt++;
                if (derate_p > 2200) {
                    derate_p -= 200;
                } else {
                    derate_p = 2000;
                }
                limit_grid_v = derate_p;
            } else {
                limit_grid_v = rated_power;
                derate_p = limit_grid_v;
            }
        } else {
            grid_v_derate_cnt = 0;
            limit_grid_v = derate_p;
            derate_p += 200;
            if (derate_p > rated_power) {
                derate_p = rated_power;
            }
        }
    } else {
        grid_v_derate_cnt = 0;
        limit_grid_v = rated_power;
        derate_p = limit_grid_v;
    }
    if (grid_code == 3 && grid_v_rms >= 2500) {
        grid_v_p = (1450 - (long)grid_v_rms * 54 / 100) * rated_power / 100;
        if (grid_v_p < 0) {
            grid_v_p = 0;
        } else if (grid_v_p > rated_power) {
            grid_v_p = rated_power;
        }
    } else {
        grid_v_p = rated_power;
    }
    if (grid_v_p < limit_grid_v) {
        limit_grid_v = grid_v_p;
        derate_p = limit_grid_v;
    }
}

/* export limit HR26 against ct_power */
void export_limit_update(void)
{
    int step;
    step = 0;
    if (meter_link_state == 1) {
        limit_export = (long)(grid_port_max_power * 10);
    } else if (ct_step_export != CT_STEP_OFF) {
        if (ct_step_export == CT_STEP_NEW) {
            ct_step_export = CT_STEP_USED;
            if (grid_port_max_last != (long)grid_port_max_power && inv_p_now > 0) {
                limit_export = inv_p_now;
            }
            if (ct_power / 10 > (long)grid_port_max_power) {
                if (ct_power / 10 - grid_port_max_power > 1500) {
                    step = 4000;
                } else if (ct_power / 10 - grid_port_max_power > 900) {
                    step = 2000;
                } else if (ct_power / 10 - grid_port_max_power > 300) {
                    step = 1000;
                } else if (ct_power / 10 - grid_port_max_power > 100) {
                    step = 500;
                } else {
                    step = 150;
                }
                if (limit_export > (long)step) {
                    limit_export -= (long)step;
                } else {
                    limit_export = 0;
                }
            } else {
                if (ct_power / 10 - grid_port_max_power < -1500) {
                    step = 4000;
                } else if (ct_power / 10 - grid_port_max_power < -900) {
                    step = 2000;
                } else if (ct_power / 10 - grid_port_max_power < -300) {
                    step = 1000;
                } else if (ct_power / 10 - grid_port_max_power < -100) {
                    step = 500;
                } else {
                    step = 150;
                }
                limit_export += (long)(step / 2);
                if (limit_export > rated_power) {
                    limit_export = rated_power;
                }
            }
            grid_port_max_last = grid_port_max_power;
        }
        if (ct_power / 10 - grid_port_max_power > 300) {
            if (limit_export < (long)(grid_port_max_power * 10)) {
                limit_export = (long)(grid_port_max_power * 10);
            }
        } else if (ct_power / 10 - grid_port_max_power < -300 && limit_export < (long)(grid_port_max_power * 10)) {
            limit_export = (long)(grid_port_max_power * 10);
        }
    } else {
        limit_export = rated_power;
    }
}

/* derating above 70.0 C, fault above 80.0 C */
void heatsink_protect(void)
{
    if (heatsink_temp > 700) {
        if (run_enable == 1) {
            if (heatsink_temp < 800) {
                temp_p = (800 - (unsigned long)heatsink_temp) * rated_power / 120;
            } else {
                temp_p = 0;
            }
        } else {
            temp_p = rated_power;
        }
    } else {
        temp_p = rated_power;
    }
    if (heatsink_temp > 800) {
        if (heatsink_cnt >= 20) {
            fault_set(FAULT_HEATSINK);
            temp_at_fault = heatsink_temp;
        } else if (heatsink_cnt < 20) {
            heatsink_cnt++;
        }
    } else if (heatsink_temp + 50 < 800) {
        if (heatsink_cnt == 0) {
            fault_clear(FAULT_HEATSINK);
        } else if (heatsink_cnt != 0) {
            heatsink_cnt--;
        }
    }
    limit_temp = temp_p;
}

/* power ramp after a fault for grid code 2 */
void restart_ramp_update(void)
{
    long step;
    step = 0;
    if (fault_word != 0 && fault_word_last == 0) {
        restart_after_fault = 1;
    }
    fault_word_last = fault_word;
    if (grid_code == 2) {
        if (restart_after_fault == 1 && run_mode == RUN_WAIT && grid_connected == 1) {
            restart_p = rated_power / 0x1900;
            restart_ramp_on = 0;
            restart_ramp_div = 0;
        } else if ((restart_after_fault == 1 || restart_ramp_on == 1) && run_mode == RUN_ON && grid_connected == 1) {
            restart_after_fault = 0;
            restart_ramp_on = 1;
            step = rated_power / 6000;
            if (step == 0) {
                step = 1;
            }
            if (restart_ramp_div++ >= 5) {
                restart_ramp_div = 0;
                restart_p += step;
            }
            if (restart_p >= rated_power) {
                restart_p = rated_power;
            }
        } else {
            restart_p = rated_power;
        }
    } else {
        restart_ramp_on = 0;
        restart_p = rated_power;
    }
    limit_restart = restart_p;
}

/* sets the limit to the rating */
void spare_limit_update(void)
{
    long dead;
    dead = 0;
    limit_spare = rated_power;
}

/* over-frequency derating for grid codes 4, 7 and 8 */
void freq_watt_update(void)
{
    unsigned long step;
    unsigned long percent;
    unsigned int low;
    unsigned int high;
    step = 0;
    if ((grid_code == GRID_CODE_ITALY || grid_code == 7 || grid_code == 8) && hr125 == 1) {
        low = 4990;
        high = 5010;
        if ((module_h & MODH_WIDE_GRID)) {
            low = 4980;
            high = 5020;
        } else {
            low = 4990;
            high = 5010;
        }
        if (run_mode == RUN_WAIT) {
            if (reconnect_ramp != RAMP_NONE) {
                if (grid_code == GRID_CODE_ITALY) {
                    ramp_p = rated_power / 3200;
                } else if (grid_code == 7) {
                    ramp_p = rated_power / 0x1900;
                } else {
                    ramp_p = rated_power;
                    reconnect_ramp = RAMP_NONE;
                }
            } else {
                ramp_p = rated_power;
            }
            freq_p = rated_power;
            freq_p_start = 0;
            freq_state = FREQ_NORMAL;
            reconnect_ramp_div = 0;
        } else if (run_mode == RUN_ON && grid_connected == 1 && freq_watt_div == 0) {
            if (grid_code == GRID_CODE_ITALY) {
                if (grid_freq > 5030 && hr123 != 0) {
                    if (freq_high_cnt < 5) {
                        freq_high_cnt++;
                    }
                    if (freq_high_cnt >= 5) {
                        if (freq_state < FREQ_HIGH) {
                            freq_p_start = (unsigned long)fabs((float)inverter_p);
                            if (freq_p_start > rated_power) {
                                freq_p_start = rated_power;
                            }
                        }
                        freq_state = FREQ_HIGH;
                        percent = (long)((grid_freq * 20 + 30472) / hr123);
                        if (percent > 100) {
                            percent = 100;
                        }
                        percent = (100 - percent) * freq_p_start / 100;
                        if (percent < freq_p) {
                            freq_p = percent;
                        }
                    }
                    freq_ok_cnt = 0;
                } else if (freq_state != FREQ_NORMAL) {
                    if (freq_state == FREQ_RECOVER) {
                        step = (freq_p_start << 5) / 3200;
                        if (step == 0) {
                            step = 1;
                        }
                        step = freq_p_rem + step;
                        freq_p += step >> 5;
                        freq_p_rem = step & 31;
                        if (freq_p >= freq_p_start) {
                            freq_state = FREQ_NORMAL;
                            ramp_p = freq_p;
                            freq_p = rated_power;
                            reconnect_ramp = RAMP_ON;
                            reconnect_ramp_div = 0;
                            freq_high_cnt = 0;
                        }
                        freq_ok_cnt = 0;
                    } else if (grid_freq > low && grid_freq < high) {
                        freq_state = FREQ_WAIT;
                        freq_ok_cnt++;
                        if (freq_ok_cnt >= 3000) {
                            freq_state = FREQ_RECOVER;
                            freq_ok_cnt = 0;
                            freq_high_cnt = 0;
                        }
                    } else {
                        freq_state = FREQ_OUTSIDE;
                        freq_ok_cnt = 0;
                    }
                }
            } else if (grid_code == 7) {
                if (grid_freq > 5020 && grid_freq <= 5150) {
                    if (freq_state < FREQ_HIGH) {
                        freq_p_start = (unsigned long)fabs((float)inverter_p);
                        if (freq_p_start > rated_power) {
                            freq_p_start = rated_power;
                        }
                    }
                    freq_state = FREQ_HIGH;
                    percent = (long)((grid_freq * 20 + 30672) / 50);
                    if (percent > 100) {
                        percent = 100;
                    }
                    freq_p = (100 - percent) * freq_p_start / 100;
                    reconnect_ramp_div = 0;
                } else if (freq_state == FREQ_HIGH) {
                    freq_p = rated_power;
                    ramp_p = (unsigned long)fabs((float)inverter_p) + rated_power / 0x1900;
                    if (ramp_p > rated_power) {
                        ramp_p = rated_power;
                    }
                    reconnect_ramp = RAMP_ON;
                    reconnect_ramp_div = 0;
                    freq_state = FREQ_NORMAL;
                }
            } else if (grid_code == 8) {
                if (model_code <= 46) {
                    if (grid_freq > 5040) {
                        if (freq_state < FREQ_HIGH) {
                            freq_p_start = (unsigned long)fabs((float)inverter_p);
                            if (freq_p_start > rated_power) {
                                freq_p_start = rated_power;
                            }
                            freq_p = freq_p_start;
                        }
                        freq_state = FREQ_HIGH;
                        percent = ((unsigned long)grid_freq * 200 - 1008000) / 100;
                        if (percent > 1000) {
                            percent = 1000;
                        }
                        freq_p = (1000 - percent) * freq_p_start / 1000;
                        reconnect_ramp_div = 0;
                    } else if (freq_state == FREQ_HIGH) {
                        freq_p = rated_power;
                        var_AC48 = 0;
                        ramp_p = (unsigned long)fabs((float)inverter_p) + (5 * rated_power) / 10000;
                        if (ramp_p > rated_power) {
                            ramp_p = rated_power;
                        }
                        reconnect_ramp = RAMP_ON;
                        reconnect_ramp_div = 0;
                        if (grid_freq < 5020) {
                            freq_state = FREQ_NORMAL;
                        }
                    }
                } else if (grid_freq > 5040) {
                    if (freq_state < FREQ_HIGH) {
                        freq_p_start = (unsigned long)fabs((float)inverter_p);
                        if (freq_p_start > rated_power) {
                            freq_p_start = rated_power;
                        }
                        freq_p = freq_p_start;
                    }
                    freq_state = FREQ_HIGH;
                    percent = ((unsigned long)grid_freq * 10000 - 0x3010B00) / hr123;
                    if (percent >= freq_p_start) {
                        percent = freq_p_start;
                    }
                    freq_p_target = freq_p_start - percent;
                    ramp_freq = grid_freq;
                    if (ramp_rate_enable == 1) {
                        if (ramp_freq >= 0x1400) {
                            ramp_rate_mode = RAMP_RATE_FAST;
                        } else if (ramp_freq <= 5090) {
                            ramp_rate_mode = RAMP_RATE_SLOW;
                        }
                    } else {
                        ramp_rate_mode = RAMP_RATE_OFF;
                    }
                    if (ramp_rate_mode == RAMP_RATE_FAST) {
                        if (freq_p > freq_p_target) {
                            freq_p -= (6 * rated_power) / 10000;
                        } else {
                            freq_p += (6 * rated_power) / 10000;
                        }
                    } else if (ramp_rate_mode == RAMP_RATE_SLOW) {
                        if (freq_p > freq_p_target) {
                            freq_p -= 3 * rated_power / 10000;
                        } else {
                            freq_p += 3 * rated_power / 10000;
                        }
                    } else {
                        freq_p = freq_p_target;
                    }
                    if (freq_p > rated_power) {
                        freq_p = rated_power;
                    }
                    reconnect_ramp_div = 0;
                } else if (freq_state == FREQ_HIGH) {
                    freq_p = rated_power;
                    var_AC48 = 0;
                    ramp_p = (unsigned long)fabs((float)inverter_p);
                    if (ramp_p > freq_p) {
                        ramp_p = freq_p;
                    }
                    reconnect_ramp = RAMP_ON;
                    reconnect_ramp_div = 0;
                    if (grid_freq < 5020) {
                        freq_state = FREQ_NORMAL;
                    }
                }
            }
        }
        if (run_mode == RUN_ON && grid_connected == 1) {
            freq_watt_div++;
            if (freq_watt_div >= 5) {
                freq_watt_div = 0;
            }
        }
        if (ramp_rate_enable == 0) {
            ramp_rate_mode = RAMP_RATE_OFF;
        }
        if (reconnect_ramp == RAMP_ON) {
            reconnect_ramp_div++;
            if (reconnect_ramp_div >= 5) {
                if (grid_code == GRID_CODE_ITALY) {
                    step = rated_power / 3200;
                    if (step == 0) {
                        step = 1;
                    }
                    ramp_p += step;
                } else if (grid_code == 7) {
                    step = rated_power / 0x1900;
                    if (step == 0) {
                        step = 1;
                    }
                    ramp_p += step;
                } else if (grid_code == 8) {
                    if (ramp_rate_mode == RAMP_RATE_FAST) {
                        ramp_p += (6 * rated_power) / 10000;
                    } else if (ramp_rate_mode == RAMP_RATE_SLOW) {
                        ramp_p += 3 * rated_power / 10000;
                    } else {
                        ramp_p = rated_power;
                    }
                    if (ramp_p > rated_power) {
                        ramp_p = rated_power;
                    }
                } else {
                    ramp_p = rated_power;
                }
                if (ramp_p > rated_power) {
                    ramp_p = rated_power;
                    reconnect_ramp = RAMP_NONE;
                }
                reconnect_ramp_div = 0;
            }
        } else {
            ramp_p = rated_power;
            reconnect_ramp_div = 0;
        }
        limit_freq = freq_p;
        limit_ramp = ramp_p;
    } else {
        limit_freq = rated_power;
        limit_ramp = limit_freq;
    }
}

/* limit from the grid voltage and the rated current */
void current_limit_update(void)
{
    long p_i;
    long p_max;
    if (grid_connected == 1) {
        p_i = (unsigned long)grid_v_rms * rated_i / 100;
        if (grid_v_peak > (unsigned long)grid_v_rms * 142 / 100 + 500) {
            p_max = rated_power / 2;
        } else {
            p_max = rated_power;
        }
        if (p_i <= p_max) {
            limit_current = p_i;
        } else {
            limit_current = p_max;
        }
    } else {
        limit_current = rated_power;
    }
}

/* calls the limit functions and takes the least */
void power_limit_update(void)
{
    bus_v_derate();
    grid_v_derate();
    export_limit_update();
    heatsink_protect();
    freq_watt_update();
    restart_ramp_update();
    spare_limit_update();
    current_limit_update();
    rated_limits_update();
    power_limit = min13(rated_power, limit_freq, limit_ramp, limit_export, limit_temp, limit_current, limit_bus_v, limit_active_rate, limit_pf, limit_phase, limit_grid_v, limit_restart, limit_spare);
    if (power_limit < 200) {
        power_limit = 200;
    }
}

/* moves the test limit */
void auto_test_step(void)
{
    switch (auto_test_item) {
    case AT_V_HIGH_IN:
    case AT_V_HIGH_OUT:
        if (auto_test_limit < 20) {
            return;
        }
        auto_test_limit -= 20;
        return;
    case AT_V_LOW_IN:
        auto_test_limit += 20;
        return;
    case AT_V_LOW_OUT:
        auto_test_limit += 50;
        return;
    case AT_F_HIGH_IN:
    case AT_F_HIGH_OUT:
        if (auto_test_limit < 99) {
            return;
        }
        auto_test_limit -= 5;
        return;
    case AT_F_LOW_IN:
    case AT_F_LOW_OUT:
        auto_test_limit += 5;
        return;
    }
}

/* Italian auto test; called for grid code 4 only */
void auto_test_run(void)
{
    if (auto_test_state == AT_OFF) {
        auto_test_limit = 0;
        auto_test_item = 0;
        auto_test_result = AT_NO_RESULT;
    } else if (auto_test_state == AT_REQUESTED) {
        auto_test_state = AT_RUNNING;
        auto_test_item = 0;
        auto_test_result = AT_NO_RESULT;
        auto_test_time = 0;
        auto_test_ms = 0;
        auto_test_trip_ms = 0;
        auto_test_trip_val = 0;
        auto_test_limit = 0;
        auto_test_wait = 0;
        auto_test_idle_cnt = 0;
    } else if (auto_test_state == AT_RUNNING) {
        if (run_mode == RUN_ON && grid_connected == 1) {
            auto_test_idle_cnt = 0;
            if (auto_test_wait < 250) {
                if (auto_test_wait == 0) {
                    if (auto_test_item <= AT_F_LOW_OUT) {
                        auto_test_item++;
                    }
                    auto_test_result = AT_NO_RESULT;
                    auto_test_ms = 0;
                    auto_test_tol_ms = 27;
                    switch (auto_test_item) {
                    case AT_V_HIGH_IN:
                        auto_test_limit = v_high_in;
                        auto_test_expect_ms = v_high_in_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = v_high_in;
                        break;
                    case AT_V_LOW_IN:
                        auto_test_limit = v_low_in;
                        auto_test_expect_ms = v_low_in_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = v_low_in;
                        break;
                    case AT_F_HIGH_IN:
                        auto_test_limit = f_high_in;
                        auto_test_expect_ms = f_high_in_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = f_high_in;
                        break;
                    case AT_F_LOW_IN:
                        auto_test_limit = f_low_in;
                        auto_test_expect_ms = f_low_in_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = f_low_in;
                        break;
                    case AT_V_HIGH_OUT:
                        auto_test_limit = v_high_out;
                        auto_test_expect_ms = v_high_out_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = v_high_out;
                        break;
                    case AT_V_LOW_OUT:
                        auto_test_limit = v_low_out;
                        auto_test_expect_ms = v_low_out_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = v_low_out;
                        break;
                    case AT_F_HIGH_OUT:
                        auto_test_limit = f_high_out;
                        auto_test_expect_ms = f_high_out_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = f_high_out;
                        break;
                    case AT_F_LOW_OUT:
                        auto_test_limit = f_low_out;
                        auto_test_expect_ms = f_low_out_time * 20;
                        auto_test_set_time = auto_test_expect_ms;
                        auto_test_set_limit = f_low_out;
                        break;
                    default:
                        auto_test_result = AT_FINISHED;
                        break;
                    }
                } else if (auto_test_wait == 249) {
                    auto_test_result = AT_TESTING;
                }
                auto_test_wait++;
                auto_test_time = 0;
            } else if (auto_test_wait == 250) {
                auto_test_wait++;
                auto_test_step();
                auto_test_time++;
                if (auto_test_time > 300) {
                    auto_test_result = AT_FAILED;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                }
            } else if (auto_test_wait < 300) {
                auto_test_wait++;
            } else {
                auto_test_wait = 250;
            }
        } else {
            auto_test_wait = 0;
            if ((fault_word & FAULT_GRID_V) || (fault_word & FAULT_GRID_F)) {
                if (auto_test_time != 0) {
                    if (auto_test_expect_ms > auto_test_trip_ms + auto_test_tol_ms || auto_test_trip_ms > auto_test_expect_ms + auto_test_tol_ms) {
                        auto_test_result = AT_FAILED;
                    } else {
                        auto_test_result = AT_PASSED;
                    }
                } else {
                    auto_test_result = AT_NOT_TESTED;
                }
                auto_test_idle_cnt++;
                if (auto_test_idle_cnt > 500) {
                    auto_test_result = AT_NOT_TESTED;
                }
            } else if (run_mode == RUN_WAIT) {
                auto_test_idle_cnt++;
                if (auto_test_idle_cnt > 5000) {
                    auto_test_result = AT_NOT_TESTED;
                }
            } else {
                auto_test_result = AT_NOT_TESTED;
            }
        }
    }
}

/* sets fault 0x40000000 */
void grid_freq_check(void)
{
    if (grid_lost == 1) {
        fault_clear(FAULT_GRID_V);
        fault_clear(FAULT_GRID_F);
    } else if (grid_connected == 1 && grid_cycle_cnt >= 10 && (hr128 != 0 || auto_test_state != AT_OFF)) {
        if ((auto_test_item == AT_F_HIGH_IN || auto_test_item == AT_F_LOW_IN || auto_test_item == AT_F_HIGH_OUT || auto_test_item == AT_F_LOW_OUT) && run_mode == RUN_ON && grid_connected == 1) {
            if (auto_test_item == AT_F_HIGH_IN) {
                limit_high_in = auto_test_limit;
                limit_low_in = f_low_in;
                limit_high_out = f_high_out;
                limit_low_out = f_low_out;
            } else if (auto_test_item == AT_F_LOW_IN) {
                limit_high_in = f_high_in;
                limit_low_in = auto_test_limit;
                limit_high_out = f_high_out;
                limit_low_out = f_low_out;
            } else if (auto_test_item == AT_F_HIGH_OUT) {
                limit_high_in = f_high_in;
                limit_low_in = f_low_in;
                limit_high_out = auto_test_limit;
                limit_low_out = f_low_out;
                hr121 = 3;
            } else if (auto_test_item == AT_F_LOW_OUT) {
                limit_high_in = f_high_in;
                limit_low_in = f_low_in;
                limit_high_out = f_high_out;
                limit_low_out = auto_test_limit;
                hr121 = 3;
            }
        } else {
            limit_high_in = f_high_in;
            limit_low_in = f_low_in;
            limit_high_out = f_high_out;
            limit_low_out = f_low_out;
            if (auto_test_item == AT_F_LOW_OUT) {
                hr121 = 0;
            }
        }
        if (grid_code != GRID_CODE_ITALY) {
            hr121 = 0;
        }
        if (fault_test(FAULT_GRID_F) != 0) {
            if (limit_high_in > grid_freq + grid_f_hyst && limit_low_in < grid_freq - grid_f_hyst && limit_high_out > grid_freq + grid_f_hyst && limit_low_out < grid_freq - grid_f_hyst) {
                f_in_cnt++;
                if (f_in_cnt >= 250) {
                    fault_clear(FAULT_GRID_F);
                    f_in_cnt = 0;
                    f_out_cnt = 0;
                }
            } else {
                f_in_cnt = 0;
                f_out_cnt = 0;
            }
            f_in_side = SIDE_INSIDE;
            f_out_side = SIDE_INSIDE;
            if (auto_test_item == AT_F_HIGH_IN || auto_test_item == AT_F_LOW_IN || auto_test_item == AT_F_HIGH_OUT || auto_test_item == AT_F_LOW_OUT) {
                auto_test_ms = 0;
            }
        } else {
            if (grid_freq >= limit_high_in && grid_present != 0) {
                if (f_in_cnt < 65530) {
                    f_in_cnt++;
                }
                if (f_in_side == SIDE_BELOW) {
                    f_in_cnt = 0;
                }
                f_in_side = SIDE_ABOVE;
                if (f_in_cnt >= f_high_in_time) {
                    f_in_cnt = 0;
                    f_out_cnt = 0;
                    fault_set(FAULT_GRID_F);
                    grid_f_hyst = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else if (grid_freq <= limit_low_in && grid_present != 0) {
                if (f_in_cnt < 65530) {
                    f_in_cnt++;
                }
                if (f_in_side == SIDE_ABOVE) {
                    f_in_cnt = 0;
                }
                f_in_side = SIDE_BELOW;
                if (f_in_cnt >= f_low_in_time) {
                    f_in_cnt = 0;
                    f_out_cnt = 0;
                    fault_set(FAULT_GRID_F);
                    grid_f_hyst = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else {
                f_in_cnt = 0;
                f_in_side = SIDE_INSIDE;
                if (auto_test_item == AT_F_HIGH_IN || auto_test_item == AT_F_LOW_IN) {
                    auto_test_ms = 0;
                }
            }
            if (grid_freq >= limit_high_out && grid_present != 0) {
                if (f_out_cnt < 65530) {
                    f_out_cnt++;
                }
                if (f_out_side == SIDE_BELOW) {
                    f_out_cnt = 0;
                }
                f_out_side = SIDE_ABOVE;
                if (f_out_cnt >= f_high_out_time) {
                    f_in_cnt = 0;
                    f_out_cnt = 0;
                    fault_set(FAULT_GRID_F);
                    grid_f_hyst = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else if (grid_freq <= limit_low_out && grid_present != 0) {
                if (f_out_cnt < 65530) {
                    f_out_cnt++;
                }
                if (f_out_side == SIDE_ABOVE) {
                    f_out_cnt = 0;
                }
                f_out_side = SIDE_BELOW;
                if (f_out_cnt >= f_low_out_time) {
                    f_in_cnt = 0;
                    f_out_cnt = 0;
                    fault_set(FAULT_GRID_F);
                    grid_f_hyst = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else {
                f_out_cnt = 0;
                f_out_side = SIDE_INSIDE;
                if (auto_test_item == AT_F_HIGH_OUT || auto_test_item == AT_F_LOW_OUT) {
                    auto_test_ms = 0;
                }
            }
        }
    }
}

/* sets fault 0x20000000 and clears grid_connected */
void grid_voltage_check(void)
{
    long sum;
    unsigned int i;
    if (grid_connected == 1 || (grid_connected == 0 && grid_present == 1)) {
        if (grid_present == 0 && grid_code != GRID_CODE_ITALY && grid_code != 7 && grid_code != 10) {
            if (grid_loss_cnt > 22) {
                grid_v_at_fault = grid_v_rms;
                v_in_cnt = 0;
                v_out_cnt = 0;
                grid_lost = 1;
                stop_trace |= STOP_GRID_LOST;
            } else {
                grid_loss_cnt++;
            }
        } else if (grid_present == 0 && (grid_code == GRID_CODE_ITALY || grid_code == 7 || grid_code == 10)) {
            if (grid_loss_cnt2 >= 22) {
                v_in_cnt = 0;
                v_out_cnt = 0;
                grid_v_at_fault = grid_v_rms;
                grid_lost = 1;
            } else {
                grid_loss_cnt2++;
            }
        } else if (grid_lost == 1) {
            fault_clear(FAULT_GRID_LOST);
            fault_clear(FAULT_GRID_V);
            fault_clear(FAULT_GRID_F);
            v_in_cnt = 0;
            v_out_cnt = 0;
            grid_loss_cnt2 = 0;
            grid_loss_cnt = 0;
            grid_lost = 0;
        } else {
            grid_loss_cnt2 = 0;
            grid_loss_cnt = 0;
        }
        if (grid_lost == 1) {
            fault_clear(FAULT_GRID_V);
            fault_clear(FAULT_GRID_F);
            grid_connected = 0;
            return;
        }
        grid_connected = 1;
    } else {
        fault_clear(FAULT_GRID_LOST);
        fault_clear(FAULT_GRID_V);
        fault_clear(FAULT_GRID_F);
        v_in_cnt = 0;
        v_out_cnt = 0;
        grid_loss_cnt2 = 0;
        grid_loss_cnt = 0;
        return;
    }
    if ((auto_test_item == AT_V_HIGH_IN || auto_test_item == AT_V_LOW_IN || auto_test_item == AT_V_HIGH_OUT || auto_test_item == AT_V_LOW_OUT) && run_mode == RUN_ON && grid_connected == 1) {
        if (auto_test_item == AT_V_HIGH_IN) {
            limit_high_in = auto_test_limit;
            limit_low_in = v_low_in;
            limit_high_out = v_high_out;
            limit_low_out = v_low_out;
        } else if (auto_test_item == AT_V_LOW_IN) {
            limit_high_in = v_high_in;
            limit_low_in = auto_test_limit;
            limit_high_out = v_high_out;
            limit_low_out = v_low_out;
        } else if (auto_test_item == AT_V_HIGH_OUT) {
            limit_high_in = v_high_in;
            limit_low_in = v_low_in;
            limit_high_out = auto_test_limit;
            limit_low_out = v_low_out;
        } else if (auto_test_item == AT_V_LOW_OUT) {
            limit_high_in = v_high_in;
            limit_low_in = v_low_in;
            limit_high_out = v_high_out;
            limit_low_out = auto_test_limit;
        }
    } else {
        limit_high_in = v_high_in;
        limit_low_in = v_low_in;
        limit_low_out = v_low_out;
        limit_high_out = v_high_out;
    }
    grid_v_sum += (long)grid_v_rms;
    grid_v_sum_cnt++;
    if (grid_code == GRID_CODE_ITALY) {
        if (grid_v_sum_cnt >= 125) {
            grid_v_hist_idx++;
            if (grid_v_hist_idx >= 200) {
                grid_v_hist_idx = 0;
            }
            grid_v_hist[grid_v_hist_idx] = mean_u(grid_v_sum, grid_v_sum_cnt);
            grid_v_sum = 0;
            grid_v_sum_cnt = 0;
            sum = 0;
            i = 0;
            while (i < 200) {
                sum = (long)grid_v_hist[i] + sum;
                i++;
            }
            grid_v_10min = (unsigned long)(100 + sum) / 200;
        }
    } else if (grid_v_sum_cnt >= 150) {
        grid_v_hist_idx++;
        if (grid_v_hist_idx >= 200) {
            grid_v_hist_idx = 0;
        }
        grid_v_hist[grid_v_hist_idx] = mean_u(grid_v_sum, grid_v_sum_cnt);
        grid_v_sum = 0;
        grid_v_sum_cnt = 0;
        sum = 0;
        i = 0;
        while (i < 200) {
            sum = (long)grid_v_hist[i] + sum;
            i++;
        }
        grid_v_10min = (unsigned long)(100 + sum) / 200;
    }
    if ((grid_v_10min > v10min_limit && (module_h & MODH_WIDE_GRID) == 0) || (grid_v_10min > v10min_limit + 80 && (module_h & MODH_WIDE_GRID))) {
        fault_set(FAULT_GRID_V);
        v10min_tripped = 1;
        grid_v_at_fault = grid_v_rms;
        auto_test_trip_val = auto_test_limit;
        auto_test_trip_ms = auto_test_ms;
        grid_v_hyst = 100;
    } else if (v10min_tripped == 1 && v10min_limit > grid_v_10min + grid_v_hyst) {
        v10min_tripped = 0;
        fault_clear(FAULT_GRID_V);
    }
    if (v10min_tripped != 1) {
        if (fault_test(FAULT_GRID_V) != 0) {
            if (limit_high_in > grid_v_rms + grid_v_hyst && grid_v_rms > limit_low_in + grid_v_hyst && limit_high_out > grid_v_rms + grid_v_hyst && grid_v_rms > limit_low_out + grid_v_hyst) {
                v_in_cnt++;
                if (v_in_cnt >= 4) {
                    fault_clear(FAULT_GRID_V);
                    v_in_cnt = 0;
                    v_out_cnt = 0;
                }
            } else {
                v_in_cnt = 0;
            }
            if (auto_test_item == AT_V_HIGH_IN || auto_test_item == AT_V_LOW_IN || auto_test_item == AT_V_HIGH_OUT || auto_test_item == AT_V_LOW_OUT) {
                auto_test_ms = 0;
            }
        } else {
            if (grid_v_rms >= limit_high_in) {
                v_in_cnt++;
                if (v_in_cnt >= v_high_in_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    grid_v_hyst = 20;
                    v_in_cnt = 0;
                    v_out_cnt = 0;
                }
            } else if (grid_v_rms <= limit_low_in) {
                v_in_cnt++;
                if (v_in_cnt >= v_low_in_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    grid_v_hyst = 20;
                    v_in_cnt = 0;
                    v_out_cnt = 0;
                }
            } else {
                v_in_cnt = 0;
                if (auto_test_item == AT_V_HIGH_IN || auto_test_item == AT_V_LOW_IN) {
                    auto_test_ms = 0;
                }
            }
            if (grid_v_rms > limit_high_out) {
                v_out_cnt++;
                if (v_out_cnt >= v_high_out_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    grid_v_hyst = 20;
                    v_in_cnt = 0;
                    v_out_cnt = 0;
                }
            } else if (grid_v_rms <= limit_low_out) {
                v_out_cnt++;
                if (v_out_cnt >= v_low_out_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    grid_v_hyst = 20;
                    v_in_cnt = 0;
                    v_out_cnt = 0;
                }
            } else {
                v_out_cnt = 0;
                if (auto_test_item == AT_V_HIGH_OUT || auto_test_item == AT_V_LOW_OUT) {
                    auto_test_ms = 0;
                }
            }
        }
    }
}

/* DC injection against the HR limits of page 4 */
void dci_check(void)
{
    if ((module_h & MODH_NO_DCI)) {
        fault_clear(FAULT_DCI);
        fault_clear(FAULT_SENSOR);
    } else if (run_mode == RUN_ON) {
        dci_clear_cnt = 0;
        sensor_bad_cnt = 0;
        if ((unsigned long)fabs((float)inv_p_now) > 1500) {
            if (dci_settle_cnt < 1200) {
                dci_settle_cnt++;
                dci_cnt = 0;
                dci_cnt_b = 0;
            } else {
                if ((unsigned long)fabs((float)dci_mean) > (long)dci_limit) {
                    dci_cnt++;
                    if (dci_cnt >= grid_code_byte_a) {
                        dci_cnt = 0;
                        dci_cnt_b = 0;
                        fault_set(FAULT_DCI);
                        dci_at_fault = (unsigned long)fabs((float)dci_mean);
                        if (dci_fault_cnt < 3) {
                            dci_fault_cnt++;
                        }
                        if (dci_fault_cnt == 1) {
                            dci_fault_timer = 1;
                        } else if (dci_fault_cnt == 3) {
                            fault_set(FAULT_SENSOR);
                        }
                    }
                } else {
                    dci_cnt = 0;
                }
                if ((unsigned long)fabs((float)dci_mean) > (long)dci_limit_b) {
                    dci_cnt_b++;
                    if (dci_cnt_b >= grid_code_byte_b) {
                        dci_cnt_b = 0;
                        dci_cnt = 0;
                        fault_set(FAULT_DCI);
                        dci_at_fault = (unsigned long)fabs((float)dci_mean);
                    }
                } else {
                    dci_cnt_b = 0;
                }
            }
        }
    } else {
        dci_settle_cnt = 0;
        if ((unsigned long)fabs((float)(int)(inv_i_zero - 2048)) > 600 || (unsigned long)fabs((float)(int)(dci_zero - 2048)) > 800) {
            if (sensor_bad_cnt < 100) {
                sensor_bad_cnt++;
            } else {
                fault_set(FAULT_SENSOR);
                sensor_bad_cnt = 0;
            }
        } else {
            sensor_bad_cnt = 0;
        }
        if (fault_test(FAULT_DCI) != 0) {
            dci_clear_cnt++;
            if (dci_clear_cnt > 100) {
                dci_clear_cnt = 0;
                fault_clear(FAULT_DCI);
            }
        } else {
            dci_clear_cnt = 0;
        }
    }
}

/* leakage current: self test, 2.5 limits and steps */
void leak_check(void)
{
    unsigned int i;
    int diff;
    unsigned int step_rms;
    unsigned int step_mean;
    i = 0;
    step_rms = 0;
    step_mean = 0;
    diff = leak_rms_raw - leak_rms_zero;
    leak_rms = (unsigned long)fabs((float)diff);
    if (leak_rms < 27 && diff < 0) {
        leak_gain = 3847;
    } else if (leak_rms < 54 && diff < 0) {
        leak_gain = 3803;
    } else if (leak_rms < 82 && diff < 0) {
        leak_gain = 3770;
    } else if (leak_rms < 109 && diff < 0) {
        leak_gain = 3760;
    } else if (leak_rms < 130 && diff < 0) {
        leak_gain = 3750;
    } else if (diff < 0) {
        leak_gain = 3748;
    } else if (diff > 0) {
        leak_gain = 3738;
    } else {
        leak_gain = 3744;
    }
    if (diff >= 0) {
        leak_rms = cal_apply(0, (unsigned int)leak_rms, leak_gain);
    } else {
        leak_rms = -cal_apply(0, (unsigned int)leak_rms, leak_gain);
    }
    diff = leak_mean_raw - leak_mean_zero;
    leak_mean = (unsigned long)fabs((float)diff);
    if (diff >= 0) {
        leak_mean = cal_apply(0, (unsigned int)leak_mean, leak_gain);
    } else {
        leak_mean = -cal_apply(0, (unsigned int)leak_mean, leak_gain);
    }
    if ((module_h & MODH_NO_LEAK)) {
        fault_clear(FAULT_LEAK);
        fault_clear(FAULT_LEAK_TEST);
        leak_test_step = 0;
        leak_test_ok = 1;
    } else if (run_mode != RUN_ON && grid_connected == 1) {
        if (leak_test_step == 0) {
            leak_test_ok = 0;
        }
        if (leak_test_step > 501) {
            leak_test_step = 501;
        }
        if (leak_test_step < 500) {
            leak_test_step++;
            if (leak_test_step == 500) {
                leak_test_ok = 1;
            }
        }
        if (leak_test_step == 300) {
            leak_zero_cnt = 0;
            leak_rms_zero_sum = 0;
            leak_mean_zero_sum = 0;
        } else if (leak_test_step < 501) {
            if (leak_test_step > 300 && leak_test_step <= 400) {
                leak_rms_zero_sum += (long)leak_rms_raw;
                leak_mean_zero_sum += (long)leak_mean_raw;
                leak_zero_cnt++;
            } else if (leak_test_step == 401) {
                if (leak_zero_cnt != 0) {
                    leak_rms_zero = leak_rms_zero_sum / leak_zero_cnt;
                    leak_mean_zero = leak_mean_zero_sum / leak_zero_cnt;
                }
                leak_zero_cnt = 0;
                leak_rms_zero_sum = 0;
                leak_mean_zero_sum = 0;
                leak_idx = 0;
                if (leak_rms_zero > 2200 || leak_rms_zero < 1800) {
                    fault_set(FAULT_LEAK_TEST);
                    leak_at_fault = leak_rms_raw;
                }
                leak_test_set(1);
            } else if (leak_test_step == 480) {
                leak_test_set(0);
            } else if (leak_test_step > 420 && leak_test_step < 480 && ((unsigned long)fabs((float)leak_rms) < 100 || (unsigned long)fabs((float)leak_rms) > 700)) {
                if (leak_idx > 20) {
                    fault_set(FAULT_LEAK_TEST);
                    leak_at_fault = (unsigned long)fabs((float)leak_rms);
                } else {
                    leak_idx++;
                }
            }
        }
    } else if (run_mode == RUN_ON && grid_connected == 1) {
        leak_test_set(0);
        leak_idx++;
        if (leak_idx > 2) {
            leak_idx = 0;
        }
        leak_rms_ring[leak_idx] = leak_rms;
        i = 19;
        if (i != 0) {
            do {
                leak_rms_hist[i] = leak_rms_hist[i - 1];
                i--;
            } while (i != 0);
        }
        leak_rms_hist[i] = (leak_rms_ring[0] + leak_rms_ring[1] + leak_rms_ring[2]) / 3;
        leak_mean_ring[leak_idx] = leak_mean;
        i = 19;
        if (i != 0) {
            do {
                leak_mean_hist[i] = leak_mean_hist[i - 1];
                i--;
            } while (i != 0);
        }
        leak_mean_hist[i] = (leak_mean_ring[0] + leak_mean_ring[1] + leak_mean_ring[2]) / 3;
        if (leak_test_step < 501) {
            leak_test_step = 501;
        }
        if (leak_test_step < 850) {
            leak_test_step++;
        } else {
            if ((unsigned long)fabs((float)leak_rms) > 2500 || (unsigned long)fabs((float)leak_mean) > 2500) {
                leak_high_cnt++;
                if (leak_high_cnt > 6) {
                    leak_high_cnt = 0;
                    var_AC62 = 0;
                    leak_step500_cnt = 0;
                    leak_step250_cnt = 0;
                    leak_ok_cnt = 0;
                    fault_set(FAULT_LEAK);
                    leak_at_fault = leak_rms;
                }
            } else {
                leak_high_cnt = 0;
            }
            if (leak_rms >= leak_rms_hist[leak_step250_cnt + 2]) {
                step_rms = leak_rms - leak_rms_hist[leak_step250_cnt + 2];
            } else if (leak_rms < leak_rms_hist[leak_step250_cnt + 2]) {
                step_rms = leak_rms_hist[leak_step250_cnt + 2] - leak_rms;
            }
            if (leak_mean >= leak_mean_hist[leak_step250_cnt + 2]) {
                step_mean = leak_mean - leak_mean_hist[leak_step250_cnt + 2];
            } else if (leak_mean < leak_mean_hist[leak_step250_cnt + 2]) {
                step_mean = leak_mean_hist[leak_step250_cnt + 2] - leak_mean;
            }
            if (step_rms > 1300 || step_mean > 1300) {
                fault_set(FAULT_LEAK);
                leak_ok_cnt = 0;
                leak_at_fault = step_rms;
                var_AC62 = 0;
                leak_step500_cnt = 0;
                leak_step250_cnt = 0;
            } else if (step_rms > 500 || step_mean > 500) {
                var_AC62 = 0;
                leak_step500_cnt++;
                leak_step250_cnt++;
                if (leak_step500_cnt >= 6) {
                    fault_set(FAULT_LEAK);
                    leak_ok_cnt = 0;
                    leak_at_fault = step_rms;
                    var_AC62 = 0;
                    leak_step500_cnt = 0;
                    leak_step250_cnt = 0;
                }
            } else if (step_rms > 250 || step_mean > 250) {
                var_AC62 = 0;
                leak_step500_cnt = 0;
                leak_step250_cnt++;
                if (leak_step250_cnt >= 11) {
                    fault_set(FAULT_LEAK);
                    leak_ok_cnt = 0;
                    leak_at_fault = step_rms;
                    var_AC62 = 0;
                    leak_step500_cnt = 0;
                    leak_step250_cnt = 0;
                }
            } else {
                var_AC62 = 0;
                leak_step500_cnt = 0;
                leak_step250_cnt = 0;
            }
            if (leak_high_cnt == 0 && var_AC62 == 0 && leak_step500_cnt == 0 && leak_step250_cnt == 0 && step_rms < 100 && step_mean < 100) {
                if (leak_ok_cnt < 250) {
                    leak_ok_cnt++;
                } else {
                    fault_clear(FAULT_LEAK);
                }
            } else {
                leak_ok_cnt = 0;
            }
        }
    }
}

/* lowest bus voltage from the grid peak */
void bus_floor_update(void)
{
    unsigned int pv_high;
    pv_high = 0;
    if (grid_connected == 1) {
        bus_floor_cnt++;
        bus_floor_rms += (long)grid_v_rms;
        bus_floor_peak += (long)grid_v_peak;
        if (bus_floor_cnt >= 50) {
            bus_floor_rms = bus_floor_rms / bus_floor_cnt;
            bus_floor_rms = 142 * bus_floor_rms / 100 + 300;
            if (bus_floor_rms < 3600) {
                bus_floor_rms = 3600;
            } else if (bus_floor_rms > (long)bus_v_limit) {
                bus_floor_rms = bus_v_limit;
            }
            bus_floor_peak = bus_floor_peak / bus_floor_cnt;
            bus_floor_peak += 300;
            if (bus_floor_peak < 3600) {
                bus_floor_peak = 3600;
            } else if (bus_floor_peak > (long)bus_v_limit) {
                bus_floor_peak = bus_v_limit;
            }
            if (bus_floor_peak < bus_floor_rms) {
                bus_v_min_ref = bus_floor_rms;
            } else {
                bus_v_min_ref = bus_floor_peak;
            }
            bus_v_floor = bus_v_min_ref;
            bus_v_min_ref += bus_v_extra;
            bus_floor_rms = 0;
            bus_floor_peak = 0;
            bus_floor_cnt = 0;
        }
    } else {
        bus_v_floor = 3600;
        bus_v_min_ref = 3600;
    }
    if (pv_both == PV_BOTH_YES) {
        if (pv_both_time < 20) {
            bus_min_restored = 0;
            if (pv1_v >= pv2_v) {
                pv_high = pv1_v;
            } else {
                pv_high = pv2_v;
            }
            if (bus_v_min_ref < pv_high + 100) {
                bus_v_min_ref = pv_high + 100;
            }
            if (bus_v_min_ref > bus_v_limit) {
                bus_v_min_ref = bus_v_limit;
            }
        } else if (bus_min_restored == 0) {
            bus_min_restored = 1;
            bus_v_min_ref = bus_v_floor;
        }
    }
    if (mppt_running == 0) {
        if (bus_v_min_ref < 4000 && run_mode != RUN_ON) {
            bus_v_ref_idle = bus_v_min_ref + 200;
        } else {
            bus_v_ref_idle = bus_v_min_ref;
        }
        if (pv1_v > bus_v_ref_idle) {
            bus_v_ref_idle = pv1_v;
        }
        if (pv2_v > bus_v_ref_idle) {
            bus_v_ref_idle = pv2_v;
        }
        if (bus_v_ref_idle < bus_v_min_ref) {
            bus_v_ref_idle = bus_v_min_ref;
        }
        bus_v_ref = bus_v_ref_idle;
    }
}

/* phase lead by load */
void phase_lead_update(void)
{
    if (run_mode == RUN_ON && grid_connected == 1) {
        if (phase_lead_first == 1) {
            phase_lead = 30;
            phase_lead_first = 0;
        }
        if (load_percent_5k < 3) {
            phase_lead_target = 60;
        } else if (load_percent_5k >= 3 && load_percent_5k < 10) {
            phase_lead_target = 60 - ((load_percent_5k - 3) << 1);
        } else if (load_percent_5k >= 10 && load_percent_5k < 15) {
            phase_lead_target = 44 - ((load_percent_5k - 10) << 1);
        } else if (load_percent_5k >= 15 && load_percent_5k < 20) {
            phase_lead_target = 32 - ((load_percent_5k - 15) << 1);
        } else if (load_percent_5k >= 20 && load_percent_5k < 30) {
            phase_lead_target = 22 - load_percent_5k + 20;
        } else if (load_percent_5k >= 30 && load_percent_5k < 40) {
            phase_lead_target = 14 - ((load_percent_5k - 30) >> 1);
        } else if (load_percent_5k >= 40 && load_percent_5k < 50) {
            phase_lead_target = 10 - (load_percent_5k - 40) / 5;
        } else if (load_percent_5k >= 50 && load_percent_5k < 60) {
            phase_lead_target = 8 - (load_percent_5k - 50) / 5;
        } else if (load_percent_5k >= 60 && load_percent_5k < 70) {
            phase_lead_target = 7 - (load_percent_5k - 60) / 5;
        } else if (load_percent_5k >= 70 && load_percent_5k < 80) {
            phase_lead_target = 6 - (load_percent_5k - 70) / 5;
        } else if (load_percent_5k >= 80 && load_percent_5k < 90) {
            phase_lead_target = 5;
        } else if (load_percent_5k >= 90 && load_percent_5k < 95) {
            phase_lead_target = 4;
        } else if (load_percent_5k >= 95) {
            phase_lead_target = 3;
        }
        phase_lead_target = phase_lead_target * 120 / 100;
        if (phase_lead_target > 65) {
            phase_lead_target = 65;
        }
        if (phase_lead_target < 0) {
            phase_lead_target = 0;
        }
        if (phase_lead_div++ > 1) {
            phase_lead_div = 0;
            if (phase_lead > phase_lead_target) {
                phase_lead--;
            } else if (phase_lead < phase_lead_target) {
                phase_lead++;
            }
        }
    } else {
        phase_lead_first = 1;
        phase_lead = 0;
    }
}

/* no caller in the image */
void grid_ff_gain_update(void)
{
    if (load_percent_5k > 73) {
        ff_gain_target = 200;
    } else {
        ff_gain_target = 400;
    }
    if (ff_gain_div++ > 2) {
        ff_gain_div = 0;
        if (grid_ff_gain > ff_gain_target) {
            grid_ff_gain--;
        } else if (grid_ff_gain < ff_gain_target) {
            grid_ff_gain++;
        }
    }
}

/* zeroes the power measurements */
void power_meas_clear(void)
{
    inv_s_now = 0;
    inv_p_now = 0;
    inv_q_now = 0;
    inv_p_avg_sum = 0;
    inv_s_avg_sum = 0;
    power_avg_cnt = 0;
    apparent_p = 0;
    inverter_p = 0;
    reactive_p = 0;
    load_percent = 0;
    load_percent_5k = 0;
    pf_trim = 0;
}
