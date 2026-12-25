// cflags: -Ooff
/* grid_ctrl.c: Grid protection and the power limits: reactive power modes, the thirteen limits behind
   power_limit, over-frequency derating, the Italian auto test, the grid voltage and frequency
   checks, DC injection and leakage current. task1 (pv/meas_mppt.c) calls them. */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int var_AC46 = 0;
unsigned int var_AC47 = 0;
unsigned int var_AC4A = 0;
unsigned int var_AC44 = 0;
unsigned int var_AC43 = 1;
unsigned int var_AC49;
unsigned int var_AC41 = 0;
unsigned int var_AC40 = 1;
unsigned int var_AC45 = 0;
unsigned int var_AC42 = 0;
unsigned int var_AC48 = 0;
unsigned int var_AC6E = 0;
unsigned int var_AC6A = 0;
unsigned int leak_test_step = 0;
unsigned int grid_v_avg = 0;
unsigned int var_AC6C = 0;
unsigned int leak_rms_zero = 2011;
unsigned int var_AC69 = 0;
unsigned int var_AC64 = 0;
unsigned int var_AC65 = 0;
unsigned int var_AC6D = 0;
unsigned int leak_mean_zero = 2011;
unsigned int var_AC68 = 0;
unsigned int var_AC7A = 0;
int var_AC75 = 0;
unsigned int var_AC76 = 0;
unsigned int var_AC7B = 0;
unsigned int var_AC78 = 0;
unsigned int var_AC71 = 0;
unsigned int var_AC74 = 0;
unsigned int var_AC6F = 0;
unsigned int var_AC70 = 0;
unsigned int var_AC79 = 0;
unsigned int freq_state = 0;
unsigned int var_AC73 = 0;
int var_AC53 = 0;
unsigned int var_AC56 = 0;
unsigned int var_AC51 = 1;
unsigned int var_AC52 = 0;
unsigned int var_AC5F = 0;
unsigned int var_AC54 = 0;
unsigned int var_AC4D = 0;
unsigned int var_AC50 = 0;
unsigned int var_AC4B;
unsigned int var_AC4C = 0;
unsigned int var_AC55 = 0;
unsigned int var_AC4E = 0;
unsigned int var_AC4F = 0;
unsigned int var_AC62 = 0;
unsigned int var_AC5D = 0;
unsigned int var_AC5E = 0;
unsigned int var_AC63 = 0;
unsigned int var_AC60 = 0;
unsigned int var_AC59 = 0;
unsigned int var_AC5C = 0;
int var_AC57 = 0;
unsigned int var_AC58 = 0;
unsigned int var_AC61 = 0;
unsigned int var_AC5A = 0;
unsigned int var_AC5B = 0;
unsigned long var_AC88 = 0;
unsigned long var_AC8A = 0;
long var_AC7E = 0;
long var_AC7C;
unsigned long restart_p = 0;
unsigned long var_AC84 = 0;
long var_AC82;
unsigned long freq_p_start = 0;
unsigned long var_AC9A = 0;
unsigned long var_AC98 = 0;
unsigned long var_AC9C = 0;
long var_ACA0 = 0;
long derate_p = 0;
long var_ACA2 = 0;
long var_AC8E;
unsigned long var_AC8C = 0;
unsigned long freq_p = 0;
long temp_p = 0;
unsigned long ramp_p = 0;
long grid_v_p = 0;
int var_ACA8[4] = {0};
int var_ACA4[4] = {0};
int var_ACC0[20] = {0};
int var_ACAC[20] = {0};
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
    var_AC9C += (long)grid_v_rms;
    var_AC78++;
        if (var_AC78 >= 8) {
        grid_v_avg = var_AC9C >> 3;
        var_AC78 = 0;
        var_AC9C = 0;
    }
    q_max = 492;
    if (grid_v_avg > hr139) {
        q = q_max;
        q_target = (long)q * rated_power_b + 512 >> 10;
        react_peak_last = react_peak;
        var_AC75 = (14 * q_target + (grid_v_rms >> 1)) / (long)grid_v_rms;
        if (var_AC75 - react_peak_last > 5) {
            react_peak = react_peak_last + 5;
        } else if (var_AC75 - react_peak_last < -5) {
            react_peak = react_peak_last - 5;
        } else {
            react_peak = var_AC75;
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
            var_AC75 = (14 * q_target + (grid_v_rms >> 1)) / (long)grid_v_rms;
            if (var_AC75 - react_peak_last > 5) {
                react_peak = react_peak_last + 5;
            } else if (var_AC75 - react_peak_last < -5) {
                react_peak = react_peak_last - 5;
            } else {
                react_peak = var_AC75;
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
            var_AC75 = (14 * q_target - (grid_v_rms >> 1)) / (long)grid_v_rms;
            if (react_peak_last - var_AC75 > 5) {
                react_peak = react_peak_last - 5;
            } else if (react_peak_last - var_AC75 < -5) {
                react_peak = react_peak_last + 5;
            } else {
                react_peak = var_AC75;
            }
            reactive_on = 1;
        }
    } else {
        q = -q_max;
        q_target = (long)q * rated_power_b - 512 >> 10;
        react_peak_last = react_peak;
        var_AC75 = (14 * q_target - (grid_v_rms >> 1)) / (long)grid_v_rms;
        if (react_peak_last - var_AC75 > 5) {
            react_peak = react_peak_last - 5;
        } else if (react_peak_last - var_AC75 < -5) {
            react_peak = react_peak_last + 5;
        } else {
            react_peak = var_AC75;
        }
        reactive_on = 1;
    }
}

/* chooses pf_x1000 by HR122 */
void reactive_mode_update(void)
{
    unsigned long s4;
    if (pf_mode == 0 || grid_code == 11) {
        reactive_on = 0;
        pf_x1000 = 1000;
        var_AC76 = 0;
    } else if (pf_mode == 1) {
        if ((grid_code == 4 && load_percent >= 8) || (grid_code == 7 && load_percent >= 8)) {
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
        var_AC76 = 0;
    } else if (pf_mode == 2) {
        if (grid_code == 4) {
            if (grid_v_rms > hr144 && load_percent >= 50) {
                var_AC76 = 1;
            } else if (grid_v_rms < hr145 || load_percent < 50) {
                var_AC76 = 0;
            }
        } else if (grid_code == 7) {
            if (load_percent >= 50) {
                var_AC76 = 1;
            } else {
                var_AC76 = 0;
            }
        }
        if (var_AC76 == 1) {
            if (grid_code == 7) {
                pf_x1000 = 1080 - (unsigned int)(((unsigned long)load_percent << 4) / 10);
                if (pf_x1000 < 920) {
                    pf_x1000 = 920;
                }
            } else if (grid_code == 4) {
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
    } else if (pf_mode == 3) {
        if (grid_code == 4) {
            if (grid_v_rms > hr144) {
                var_AC76 = 1;
            } else if (grid_v_rms < hr145) {
                var_AC76 = 0;
            }
        }
        if (var_AC76 == 1 || grid_code != 4) {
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
    } else if (pf_mode == 4 || pf_mode == 5) {
        if (reactive_rate != 0 && reactive_rate <= 50) {
            q_target = (unsigned long)fabs((float)inv_p_now) * reactive_rate / 100;
            s4 = (long)rms32(100 * ((long)reactive_rate * reactive_rate) + 1000000, 1);
            pf_x1000 = 1000000 / s4;
            if (pf_mode != 4 && pf_mode == 5) {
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
        var_AC76 = 0;
    } else if (pf_mode == 6) {
        if (grid_code == 4) {
            if (load_percent > hr142) {
                var_AC7B = 1;
            } else if (load_percent < hr143 && var_AC7B == 1) {
                var_AC79++;
                if (var_AC79 > 25) {
                    var_AC7B = 0;
                    var_AC79 = 0;
                }
            }
            if (var_AC7B == 1) {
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
        var_AC76 = 0;
    }
}

/* limits from HR50, phase_power_limit and the power factor */
void rated_limits_update(void)
{
    long s4;
    long s6;
    s4 = 0;
    s6 = 0;
    s4 = rated_power_b;
    active_rate = clamp(0, active_rate, 100);
    limit_active_rate = (long)active_rate * rated_power / 100;
    phase_power_limit = clamp(0, phase_power_limit, 100);
    limit_phase = (long)phase_power_limit * rated_power / 100;
    limit_phase += 200;
    if (run_mode == 1 && grid_connected == 1 && ct_sign == 1) {
        reactive_mode_update();
    } else {
        reactive_on = 0;
    }
    if (reactive_on == 1) {
        s4 = (unsigned long)fabs((float)pf_x1000) * rated_power_b / 1000;
        if (s4 < rated_power_b) {
            limit_pf = s4;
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
    unsigned long s2;
    if (bus_v > bus_v_derate_start) {
        if (bus_v_limit > bus_v_derate_start && bus_v < bus_v_limit) {
            s2 = 500 * ((unsigned long)bus_v - bus_v_derate_start) / ((long)bus_v_limit - bus_v_derate_start);
        } else {
            s2 = 500;
        }
        if (s2 > 500) {
            s2 = 500;
        }
        limit_bus_v = (1000 - s2) * rated_power / 1000;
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
    if (run_mode == 1 && grid_v_rms > grid_v_derate_start) {
        var_AC7A = (unsigned long)(grid_v_rms - grid_v_derate_start) * 100 / (v_high_in - grid_v_derate_start);
        if (var_AC7A > 50) {
            if (var_AC7A < 80) {
                var_AC6F = 0;
                derate_p = (long)fabs((float)inv_p_now);
                limit_grid_v = derate_p;
                derate_p += 200;
                if (derate_p > rated_power) {
                    derate_p = rated_power;
                }
            } else if (var_AC6F < 50) {
                var_AC6F++;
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
            var_AC6F = 0;
            limit_grid_v = derate_p;
            derate_p += 200;
            if (derate_p > rated_power) {
                derate_p = rated_power;
            }
        }
    } else {
        var_AC6F = 0;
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
    } else if (ct_step_export != 0) {
        if (ct_step_export == 1) {
            ct_step_export = 2;
            if (var_AC70 != (long)grid_port_max_power && inv_p_now > 0) {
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
            var_AC70 = grid_port_max_power;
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
        if (var_AC6D >= 20) {
            fault_set(FAULT_HEATSINK);
            temp_at_fault = heatsink_temp;
        } else if (var_AC6D < 20) {
            var_AC6D++;
        }
    } else if (heatsink_temp + 50 < 800) {
        if (var_AC6D == 0) {
            fault_clear(FAULT_HEATSINK);
        } else if (var_AC6D != 0) {
            var_AC6D--;
        }
    }
    limit_temp = temp_p;
}

/* power ramp after a fault for grid code 2 */
void restart_ramp_update(void)
{
    long s4;
    s4 = 0;
    if (fault_word != 0 && var_AC7E == 0) {
        restart_after_fault = 1;
    }
    var_AC7E = fault_word;
    if (grid_code == 2) {
        if (restart_after_fault == 1 && run_mode == 0 && grid_connected == 1) {
            restart_p = rated_power / 0x1900;
            var_AC6E = 0;
            var_AC73 = 0;
        } else if ((restart_after_fault == 1 || var_AC6E == 1) && run_mode == 1 && grid_connected == 1) {
            restart_after_fault = 0;
            var_AC6E = 1;
            s4 = rated_power / 6000;
            if (s4 == 0) {
                s4 = 1;
            }
            if (var_AC73++ >= 5) {
                var_AC73 = 0;
                restart_p += s4;
            }
            if (restart_p >= rated_power) {
                restart_p = rated_power;
            }
        } else {
            restart_p = rated_power;
        }
    } else {
        var_AC6E = 0;
        restart_p = rated_power;
    }
    limit_restart = restart_p;
}

/* sets the limit to the rating */
void spare_limit_update(void)
{
    long s2;
    s2 = 0;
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
    if ((grid_code == 4 || grid_code == 7 || grid_code == 8) && hr125 == 1) {
        low = 4990;
        high = 5010;
        if ((module_h & 128)) {
            low = 4980;
            high = 5020;
        } else {
            low = 4990;
            high = 5010;
        }
        if (run_mode == 0) {
            if (reconnect_ramp != 0) {
                if (grid_code == 4) {
                    ramp_p = rated_power / 3200;
                } else if (grid_code == 7) {
                    ramp_p = rated_power / 0x1900;
                } else {
                    ramp_p = rated_power;
                    reconnect_ramp = 0;
                }
            } else {
                ramp_p = rated_power;
            }
            freq_p = rated_power;
            freq_p_start = 0;
            freq_state = 0;
            var_AC74 = 0;
        } else if (run_mode == 1 && grid_connected == 1 && var_AC71 == 0) {
            if (grid_code == 4) {
                if (grid_freq > 5030 && hr123 != 0) {
                    if (var_AC4A < 5) {
                        var_AC4A++;
                    }
                    if (var_AC4A >= 5) {
                        if (freq_state < 11) {
                            freq_p_start = (unsigned long)fabs((float)inverter_p);
                            if (freq_p_start > rated_power) {
                                freq_p_start = rated_power;
                            }
                        }
                        freq_state = 11;
                        percent = (long)((grid_freq * 20 + 30472) / hr123);
                        if (percent > 100) {
                            percent = 100;
                        }
                        percent = (100 - percent) * freq_p_start / 100;
                        if (percent < freq_p) {
                            freq_p = percent;
                        }
                    }
                    var_AC50 = 0;
                } else if (freq_state != 0) {
                    if (freq_state == 4) {
                        step = (freq_p_start << 5) / 3200;
                        if (step == 0) {
                            step = 1;
                        }
                        step = var_AC8C + step;
                        freq_p += step >> 5;
                        var_AC8C = step & 31;
                        if (freq_p >= freq_p_start) {
                            freq_state = 0;
                            ramp_p = freq_p;
                            freq_p = rated_power;
                            reconnect_ramp = 2;
                            var_AC74 = 0;
                            var_AC4A = 0;
                        }
                        var_AC50 = 0;
                    } else if (grid_freq > low && grid_freq < high) {
                        freq_state = 3;
                        var_AC50++;
                        if (var_AC50 >= 3000) {
                            freq_state = 4;
                            var_AC50 = 0;
                            var_AC4A = 0;
                        }
                    } else {
                        freq_state = 2;
                        var_AC50 = 0;
                    }
                }
            } else if (grid_code == 7) {
                if (grid_freq > 5020 && grid_freq <= 5150) {
                    if (freq_state < 11) {
                        freq_p_start = (unsigned long)fabs((float)inverter_p);
                        if (freq_p_start > rated_power) {
                            freq_p_start = rated_power;
                        }
                    }
                    freq_state = 11;
                    percent = (long)((grid_freq * 20 + 30672) / 50);
                    if (percent > 100) {
                        percent = 100;
                    }
                    freq_p = (100 - percent) * freq_p_start / 100;
                    var_AC74 = 0;
                } else if (freq_state == 11) {
                    freq_p = rated_power;
                    ramp_p = (unsigned long)fabs((float)inverter_p) + rated_power / 0x1900;
                    if (ramp_p > rated_power) {
                        ramp_p = rated_power;
                    }
                    reconnect_ramp = 2;
                    var_AC74 = 0;
                    freq_state = 0;
                }
            } else if (grid_code == 8) {
                if (model_code <= 46) {
                    if (grid_freq > 5040) {
                        if (freq_state < 11) {
                            freq_p_start = (unsigned long)fabs((float)inverter_p);
                            if (freq_p_start > rated_power) {
                                freq_p_start = rated_power;
                            }
                            freq_p = freq_p_start;
                        }
                        freq_state = 11;
                        percent = ((unsigned long)grid_freq * 200 - 1008000) / 100;
                        if (percent > 1000) {
                            percent = 1000;
                        }
                        freq_p = (1000 - percent) * freq_p_start / 1000;
                        var_AC74 = 0;
                    } else if (freq_state == 11) {
                        freq_p = rated_power;
                        var_AC48 = 0;
                        ramp_p = (unsigned long)fabs((float)inverter_p) + (5 * rated_power) / 10000;
                        if (ramp_p > rated_power) {
                            ramp_p = rated_power;
                        }
                        reconnect_ramp = 2;
                        var_AC74 = 0;
                        if (grid_freq < 5020) {
                            freq_state = 0;
                        }
                    }
                } else if (grid_freq > 5040) {
                    if (freq_state < 11) {
                        freq_p_start = (unsigned long)fabs((float)inverter_p);
                        if (freq_p_start > rated_power) {
                            freq_p_start = rated_power;
                        }
                        freq_p = freq_p_start;
                    }
                    freq_state = 11;
                    percent = ((unsigned long)grid_freq * 10000 - 0x3010B00) / hr123;
                    if (percent >= freq_p_start) {
                        percent = freq_p_start;
                    }
                    var_AC84 = freq_p_start - percent;
                    var_A73B = grid_freq;
                    if (var_A730 == 1) {
                        if (var_A73B >= 0x1400) {
                            ramp_rate_mode = 1;
                        } else if (var_A73B <= 5090) {
                            ramp_rate_mode = 2;
                        }
                    } else {
                        ramp_rate_mode = 0;
                    }
                    if (ramp_rate_mode == 1) {
                        if (freq_p > var_AC84) {
                            freq_p -= (6 * rated_power) / 10000;
                        } else {
                            freq_p += (6 * rated_power) / 10000;
                        }
                    } else if (ramp_rate_mode == 2) {
                        if (freq_p > var_AC84) {
                            freq_p -= 3 * rated_power / 10000;
                        } else {
                            freq_p += 3 * rated_power / 10000;
                        }
                    } else {
                        freq_p = var_AC84;
                    }
                    if (freq_p > rated_power) {
                        freq_p = rated_power;
                    }
                    var_AC74 = 0;
                } else if (freq_state == 11) {
                    freq_p = rated_power;
                    var_AC48 = 0;
                    ramp_p = (unsigned long)fabs((float)inverter_p);
                    if (ramp_p > freq_p) {
                        ramp_p = freq_p;
                    }
                    reconnect_ramp = 2;
                    var_AC74 = 0;
                    if (grid_freq < 5020) {
                        freq_state = 0;
                    }
                }
            }
        }
        if (run_mode == 1 && grid_connected == 1) {
            var_AC71++;
            if (var_AC71 >= 5) {
                var_AC71 = 0;
            }
        }
        if (var_A730 == 0) {
            ramp_rate_mode = 0;
        }
        if (reconnect_ramp == 2) {
            var_AC74++;
            if (var_AC74 >= 5) {
                if (grid_code == 4) {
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
                    if (ramp_rate_mode == 1) {
                        ramp_p += (6 * rated_power) / 10000;
                    } else if (ramp_rate_mode == 2) {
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
                    reconnect_ramp = 0;
                }
                var_AC74 = 0;
            }
        } else {
            ramp_p = rated_power;
            var_AC74 = 0;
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
    long s4;
    long s6;
    if (grid_connected == 1) {
        s4 = (unsigned long)grid_v_rms * rated_i / 100;
        if (grid_v_peak > (unsigned long)grid_v_rms * 142 / 100 + 500) {
            s6 = rated_power / 2;
        } else {
            s6 = rated_power;
        }
        if (s4 <= s6) {
            limit_current = s4;
        } else {
            limit_current = s6;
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
    case 1:
    case 5:
        if (auto_test_limit < 20) {
            return;
        }
        auto_test_limit -= 20;
        return;
    case 2:
        auto_test_limit += 20;
        return;
    case 6:
        auto_test_limit += 50;
        return;
    case 3:
    case 7:
        if (auto_test_limit < 99) {
            return;
        }
        auto_test_limit -= 5;
        return;
    case 4:
    case 8:
        auto_test_limit += 5;
        return;
    }
}

/* Italian auto test; called for grid code 4 only */
void auto_test_run(void)
{
    if (auto_test_state == 0) {
        auto_test_limit = 0;
        auto_test_item = 0;
        auto_test_result = 0;
    } else if (auto_test_state == 1) {
        auto_test_state = 2;
        auto_test_item = 0;
        auto_test_result = 0;
        auto_test_time = 0;
        auto_test_ms = 0;
        auto_test_trip_ms = 0;
        auto_test_trip_val = 0;
        auto_test_limit = 0;
        auto_test_wait = 0;
        var_AC4E = 0;
    } else if (auto_test_state == 2) {
        if (run_mode == 1 && grid_connected == 1) {
            var_AC4E = 0;
            if (auto_test_wait < 250) {
                if (auto_test_wait == 0) {
                    if (auto_test_item <= 8) {
                        auto_test_item++;
                    }
                    auto_test_result = 0;
                    auto_test_ms = 0;
                    var_AC4F = 27;
                    switch (auto_test_item) {
                    case 1:
                        auto_test_limit = v_high_in;
                        var_AC4C = v_high_in_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = v_high_in;
                        break;
                    case 2:
                        auto_test_limit = v_low_in;
                        var_AC4C = v_low_in_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = v_low_in;
                        break;
                    case 3:
                        auto_test_limit = f_high_in;
                        var_AC4C = f_high_in_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = f_high_in;
                        break;
                    case 4:
                        auto_test_limit = f_low_in;
                        var_AC4C = f_low_in_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = f_low_in;
                        break;
                    case 5:
                        auto_test_limit = v_high_out;
                        var_AC4C = v_high_out_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = v_high_out;
                        break;
                    case 6:
                        auto_test_limit = v_low_out;
                        var_AC4C = v_low_out_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = v_low_out;
                        break;
                    case 7:
                        auto_test_limit = f_high_out;
                        var_AC4C = f_high_out_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = f_high_out;
                        break;
                    case 8:
                        auto_test_limit = f_low_out;
                        var_AC4C = f_low_out_time * 20;
                        auto_test_set_time = var_AC4C;
                        auto_test_set_limit = f_low_out;
                        break;
                    default:
                        auto_test_result = 5;
                        break;
                    }
                } else if (auto_test_wait == 249) {
                    auto_test_result = 1;
                }
                auto_test_wait++;
                auto_test_time = 0;
            } else if (auto_test_wait == 250) {
                auto_test_wait++;
                auto_test_step();
                auto_test_time++;
                if (auto_test_time > 300) {
                    auto_test_result = 4;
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
                    if (var_AC4C > auto_test_trip_ms + var_AC4F || auto_test_trip_ms > var_AC4C + var_AC4F) {
                        auto_test_result = 4;
                    } else {
                        auto_test_result = 2;
                    }
                } else {
                    auto_test_result = 3;
                }
                var_AC4E++;
                if (var_AC4E > 500) {
                    auto_test_result = 3;
                }
            } else if (run_mode == 0) {
                var_AC4E++;
                if (var_AC4E > 5000) {
                    auto_test_result = 3;
                }
            } else {
                auto_test_result = 3;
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
    } else if (grid_connected == 1 && grid_cycle_cnt >= 10 && (hr128 != 0 || auto_test_state != 0)) {
        if ((auto_test_item == 3 || auto_test_item == 4 || auto_test_item == 7 || auto_test_item == 8) && run_mode == 1 && grid_connected == 1) {
            if (auto_test_item == 3) {
                limit_high_in = auto_test_limit;
                limit_low_in = f_low_in;
                limit_high_out = f_high_out;
                limit_low_out = f_low_out;
            } else if (auto_test_item == 4) {
                limit_high_in = f_high_in;
                limit_low_in = auto_test_limit;
                limit_high_out = f_high_out;
                limit_low_out = f_low_out;
            } else if (auto_test_item == 7) {
                limit_high_in = f_high_in;
                limit_low_in = f_low_in;
                limit_high_out = auto_test_limit;
                limit_low_out = f_low_out;
                hr121 = 3;
            } else if (auto_test_item == 8) {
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
            if (auto_test_item == 8) {
                hr121 = 0;
            }
        }
        if (grid_code != 4) {
            hr121 = 0;
        }
        if (fault_test(FAULT_GRID_F) != 0) {
            if (limit_high_in > grid_freq + var_A7B1 && limit_low_in < grid_freq - var_A7B1 && limit_high_out > grid_freq + var_A7B1 && limit_low_out < grid_freq - var_A7B1) {
                var_AC4D++;
                if (var_AC4D >= 250) {
                    fault_clear(FAULT_GRID_F);
                    var_AC4D = 0;
                    var_AC42 = 0;
                }
            } else {
                var_AC4D = 0;
                var_AC42 = 0;
            }
            var_AC43 = 1;
            var_AC40 = 1;
            if (auto_test_item == 3 || auto_test_item == 4 || auto_test_item == 7 || auto_test_item == 8) {
                auto_test_ms = 0;
            }
        } else {
            if (grid_freq >= limit_high_in && grid_present != 0) {
                if (var_AC4D < 65530) {
                    var_AC4D++;
                }
                if (var_AC43 == 2) {
                    var_AC4D = 0;
                }
                var_AC43 = 0;
                if (var_AC4D >= f_high_in_time) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    fault_set(FAULT_GRID_F);
                    var_A7B1 = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else if (grid_freq <= limit_low_in && grid_present != 0) {
                if (var_AC4D < 65530) {
                    var_AC4D++;
                }
                if (var_AC43 == 0) {
                    var_AC4D = 0;
                }
                var_AC43 = 2;
                if (var_AC4D >= f_low_in_time) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    fault_set(FAULT_GRID_F);
                    var_A7B1 = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else {
                var_AC4D = 0;
                var_AC43 = 1;
                if (auto_test_item == 3 || auto_test_item == 4) {
                    auto_test_ms = 0;
                }
            }
            if (grid_freq >= limit_high_out && grid_present != 0) {
                if (var_AC42 < 65530) {
                    var_AC42++;
                }
                if (var_AC40 == 2) {
                    var_AC42 = 0;
                }
                var_AC40 = 0;
                if (var_AC42 >= f_high_out_time) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    fault_set(FAULT_GRID_F);
                    var_A7B1 = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else if (grid_freq <= limit_low_out && grid_present != 0) {
                if (var_AC42 < 65530) {
                    var_AC42++;
                }
                if (var_AC40 == 0) {
                    var_AC42 = 0;
                }
                var_AC40 = 2;
                if (var_AC42 >= f_low_out_time) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    fault_set(FAULT_GRID_F);
                    var_A7B1 = 2;
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_freq_at_fault = grid_freq;
                }
            } else {
                var_AC42 = 0;
                var_AC40 = 1;
                if (auto_test_item == 7 || auto_test_item == 8) {
                    auto_test_ms = 0;
                }
            }
        }
    }
}

/* sets fault 0x20000000 and clears grid_connected */
void grid_voltage_check(void)
{
    long s2;
    unsigned int s3;
    if (grid_connected == 1 || (grid_connected == 0 && grid_present == 1)) {
        if (grid_present == 0 && grid_code != 4 && grid_code != 7 && grid_code != 10) {
            if (var_AC45 > 22) {
                grid_v_at_fault = grid_v_rms;
                var_AC41 = 0;
                var_AC46 = 0;
                grid_lost = 1;
                stop_trace |= 0x8000;
            } else {
                var_AC45++;
            }
        } else if (grid_present == 0 && (grid_code == 4 || grid_code == 7 || grid_code == 10)) {
            if (var_AC47 >= 22) {
                var_AC41 = 0;
                var_AC46 = 0;
                grid_v_at_fault = grid_v_rms;
                grid_lost = 1;
            } else {
                var_AC47++;
            }
        } else if (grid_lost == 1) {
            fault_clear(FAULT_GRID_LOST);
            fault_clear(FAULT_GRID_V);
            fault_clear(FAULT_GRID_F);
            var_AC41 = 0;
            var_AC46 = 0;
            var_AC47 = 0;
            var_AC45 = 0;
            grid_lost = 0;
        } else {
            var_AC47 = 0;
            var_AC45 = 0;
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
        var_AC41 = 0;
        var_AC46 = 0;
        var_AC47 = 0;
        var_AC45 = 0;
        return;
    }
    if ((auto_test_item == 1 || auto_test_item == 2 || auto_test_item == 5 || auto_test_item == 6) && run_mode == 1 && grid_connected == 1) {
        if (auto_test_item == 1) {
            limit_high_in = auto_test_limit;
            limit_low_in = v_low_in;
            limit_high_out = v_high_out;
            limit_low_out = v_low_out;
        } else if (auto_test_item == 2) {
            limit_high_in = v_high_in;
            limit_low_in = auto_test_limit;
            limit_high_out = v_high_out;
            limit_low_out = v_low_out;
        } else if (auto_test_item == 5) {
            limit_high_in = v_high_in;
            limit_low_in = v_low_in;
            limit_high_out = auto_test_limit;
            limit_low_out = v_low_out;
        } else if (auto_test_item == 6) {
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
    var_ACA2 += (long)grid_v_rms;
    var_AC6C++;
    if (grid_code == 4) {
        if (var_AC6C >= 125) {
            var_AC6A++;
            if (var_AC6A >= 200) {
                var_AC6A = 0;
            }
            grid_v_hist[var_AC6A] = mean_u(var_ACA2, var_AC6C);
            var_ACA2 = 0;
            var_AC6C = 0;
            s2 = 0;
            s3 = 0;
            while (s3 < 200) {
                s2 = (long)grid_v_hist[s3] + s2;
                s3++;
            }
            var_A7BA = (unsigned long)(100 + s2) / 200;
        }
    } else if (var_AC6C >= 150) {
        var_AC6A++;
        if (var_AC6A >= 200) {
            var_AC6A = 0;
        }
        grid_v_hist[var_AC6A] = mean_u(var_ACA2, var_AC6C);
        var_ACA2 = 0;
        var_AC6C = 0;
        s2 = 0;
        s3 = 0;
        while (s3 < 200) {
            s2 = (long)grid_v_hist[s3] + s2;
            s3++;
        }
        var_A7BA = (unsigned long)(100 + s2) / 200;
    }
    if ((var_A7BA > v10min_limit && (module_h & 128) == 0) || (var_A7BA > v10min_limit + 80 && (module_h & 128))) {
        fault_set(FAULT_GRID_V);
        var_AC44 = 1;
        grid_v_at_fault = grid_v_rms;
        auto_test_trip_val = auto_test_limit;
        auto_test_trip_ms = auto_test_ms;
        var_A7A8 = 100;
    } else if (var_AC44 == 1 && v10min_limit > var_A7BA + var_A7A8) {
        var_AC44 = 0;
        fault_clear(FAULT_GRID_V);
    }
    if (var_AC44 != 1) {
        if (fault_test(FAULT_GRID_V) != 0) {
            if (limit_high_in > grid_v_rms + var_A7A8 && grid_v_rms > limit_low_in + var_A7A8 && limit_high_out > grid_v_rms + var_A7A8 && grid_v_rms > limit_low_out + var_A7A8) {
                var_AC41++;
                if (var_AC41 >= 4) {
                    fault_clear(FAULT_GRID_V);
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC41 = 0;
            }
            if (auto_test_item == 1 || auto_test_item == 2 || auto_test_item == 5 || auto_test_item == 6) {
                auto_test_ms = 0;
            }
        } else {
            if (grid_v_rms >= limit_high_in) {
                var_AC41++;
                if (var_AC41 >= v_high_in_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else if (grid_v_rms <= limit_low_in) {
                var_AC41++;
                if (var_AC41 >= v_low_in_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC41 = 0;
                if (auto_test_item == 1 || auto_test_item == 2) {
                    auto_test_ms = 0;
                }
            }
            if (grid_v_rms > limit_high_out) {
                var_AC46++;
                if (var_AC46 >= v_high_out_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else if (grid_v_rms <= limit_low_out) {
                var_AC46++;
                if (var_AC46 >= v_low_out_time) {
                    if (hr128 == 1) {
                        fault_set(FAULT_GRID_V);
                    }
                    auto_test_trip_val = auto_test_limit;
                    auto_test_trip_ms = auto_test_ms;
                    grid_v_at_fault = grid_v_rms;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC46 = 0;
                if (auto_test_item == 5 || auto_test_item == 6) {
                    auto_test_ms = 0;
                }
            }
        }
    }
}

/* DC injection against the HR limits of page 4 */
void dci_check(void)
{
    if ((module_h & 4)) {
        fault_clear(FAULT_DCI);
        fault_clear(FAULT_SENSOR);
    } else if (run_mode == 1) {
        var_AC59 = 0;
        var_AC5A = 0;
        if ((unsigned long)fabs((float)inv_p_now) > 1500) {
            if (var_AC61 < 1200) {
                var_AC61++;
                var_AC5B = 0;
                var_AC5C = 0;
            } else {
                if ((unsigned long)fabs((float)dci_mean) > (long)dci_limit) {
                    var_AC5B++;
                    if (var_AC5B >= grid_code_byte_a) {
                        var_AC5B = 0;
                        var_AC5C = 0;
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
                    var_AC5B = 0;
                }
                if ((unsigned long)fabs((float)dci_mean) > (long)dci_limit_b) {
                    var_AC5C++;
                    if (var_AC5C >= grid_code_byte_b) {
                        var_AC5C = 0;
                        var_AC5B = 0;
                        fault_set(FAULT_DCI);
                        dci_at_fault = (unsigned long)fabs((float)dci_mean);
                    }
                } else {
                    var_AC5C = 0;
                }
            }
        }
    } else {
        var_AC61 = 0;
        if ((unsigned long)fabs((float)(int)(inv_i_zero - 2048)) > 600 || (unsigned long)fabs((float)(int)(dci_zero - 2048)) > 800) {
            if (var_AC5A < 100) {
                var_AC5A++;
            } else {
                fault_set(FAULT_SENSOR);
                var_AC5A = 0;
            }
        } else {
            var_AC5A = 0;
        }
        if (fault_test(FAULT_DCI) != 0) {
            var_AC59++;
            if (var_AC59 > 100) {
                var_AC59 = 0;
                fault_clear(FAULT_DCI);
            }
        } else {
            var_AC59 = 0;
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
        var_A81C = 3847;
    } else if (leak_rms < 54 && diff < 0) {
        var_A81C = 3803;
    } else if (leak_rms < 82 && diff < 0) {
        var_A81C = 3770;
    } else if (leak_rms < 109 && diff < 0) {
        var_A81C = 3760;
    } else if (leak_rms < 130 && diff < 0) {
        var_A81C = 3750;
    } else if (diff < 0) {
        var_A81C = 3748;
    } else if (diff > 0) {
        var_A81C = 3738;
    } else {
        var_A81C = 3744;
    }
    if (diff >= 0) {
        leak_rms = cal_apply(0, (unsigned int)leak_rms, var_A81C);
    } else {
        leak_rms = -cal_apply(0, (unsigned int)leak_rms, var_A81C);
    }
    diff = leak_mean_raw - leak_mean_zero;
    leak_mean = (unsigned long)fabs((float)diff);
    if (diff >= 0) {
        leak_mean = cal_apply(0, (unsigned int)leak_mean, var_A81C);
    } else {
        leak_mean = -cal_apply(0, (unsigned int)leak_mean, var_A81C);
    }
    if ((module_h & 2)) {
        fault_clear(FAULT_LEAK);
        fault_clear(FAULT_LEAK_TEST);
        leak_test_step = 0;
        leak_test_ok = 1;
    } else if (run_mode != 1 && grid_connected == 1) {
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
            var_AC64 = 0;
            var_AC98 = 0;
            var_AC9A = 0;
        } else if (leak_test_step < 501) {
            if (leak_test_step > 300 && leak_test_step <= 400) {
                var_AC98 += (long)leak_rms_raw;
                var_AC9A += (long)leak_mean_raw;
                var_AC64++;
            } else if (leak_test_step == 401) {
                if (var_AC64 != 0) {
                    leak_rms_zero = var_AC98 / var_AC64;
                    leak_mean_zero = var_AC9A / var_AC64;
                }
                var_AC64 = 0;
                var_AC98 = 0;
                var_AC9A = 0;
                var_AC5F = 0;
                if (leak_rms_zero > 2200 || leak_rms_zero < 1800) {
                    fault_set(FAULT_LEAK_TEST);
                    leak_at_fault = leak_rms_raw;
                }
                leak_test_set(1);
            } else if (leak_test_step == 480) {
                leak_test_set(0);
            } else if (leak_test_step > 420 && leak_test_step < 480 && ((unsigned long)fabs((float)leak_rms) < 100 || (unsigned long)fabs((float)leak_rms) > 700)) {
                if (var_AC5F > 20) {
                    fault_set(FAULT_LEAK_TEST);
                    leak_at_fault = (unsigned long)fabs((float)leak_rms);
                } else {
                    var_AC5F++;
                }
            }
        }
    } else if (run_mode == 1 && grid_connected == 1) {
        leak_test_set(0);
        var_AC5F++;
        if (var_AC5F > 2) {
            var_AC5F = 0;
        }
        var_ACA8[var_AC5F] = leak_rms;
        i = 19;
        if (i != 0) {
            do {
                var_ACAC[i] = var_ACAC[i - 1];
                i--;
            } while (i != 0);
        }
        var_ACAC[i] = (var_ACA8[0] + var_ACA8[1] + var_ACA8[2]) / 3;
        var_ACA4[var_AC5F] = leak_mean;
        i = 19;
        if (i != 0) {
            do {
                var_ACC0[i] = var_ACC0[i - 1];
                i--;
            } while (i != 0);
        }
        var_ACC0[i] = (var_ACA4[0] + var_ACA4[1] + var_ACA4[2]) / 3;
        if (leak_test_step < 501) {
            leak_test_step = 501;
        }
        if (leak_test_step < 850) {
            leak_test_step++;
        } else {
            if ((unsigned long)fabs((float)leak_rms) > 2500 || (unsigned long)fabs((float)leak_mean) > 2500) {
                var_AC65++;
                if (var_AC65 > 6) {
                    var_AC65 = 0;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                    var_AC69 = 0;
                    fault_set(FAULT_LEAK);
                    leak_at_fault = leak_rms;
                }
            } else {
                var_AC65 = 0;
            }
            if (leak_rms >= var_ACAC[var_AC68 + 2]) {
                step_rms = leak_rms - var_ACAC[var_AC68 + 2];
            } else if (leak_rms < var_ACAC[var_AC68 + 2]) {
                step_rms = var_ACAC[var_AC68 + 2] - leak_rms;
            }
            if (leak_mean >= var_ACC0[var_AC68 + 2]) {
                step_mean = leak_mean - var_ACC0[var_AC68 + 2];
            } else if (leak_mean < var_ACC0[var_AC68 + 2]) {
                step_mean = var_ACC0[var_AC68 + 2] - leak_mean;
            }
            if (step_rms > 1300 || step_mean > 1300) {
                fault_set(FAULT_LEAK);
                var_AC69 = 0;
                leak_at_fault = step_rms;
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68 = 0;
            } else if (step_rms > 500 || step_mean > 500) {
                var_AC62 = 0;
                var_AC63++;
                var_AC68++;
                if (var_AC63 >= 6) {
                    fault_set(FAULT_LEAK);
                    var_AC69 = 0;
                    leak_at_fault = step_rms;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                }
            } else if (step_rms > 250 || step_mean > 250) {
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68++;
                if (var_AC68 >= 11) {
                    fault_set(FAULT_LEAK);
                    var_AC69 = 0;
                    leak_at_fault = step_rms;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                }
            } else {
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68 = 0;
            }
            if (var_AC65 == 0 && var_AC62 == 0 && var_AC63 == 0 && var_AC68 == 0 && step_rms < 100 && step_mean < 100) {
                if (var_AC69 < 250) {
                    var_AC69++;
                } else {
                    fault_clear(FAULT_LEAK);
                }
            } else {
                var_AC69 = 0;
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
        var_AC60++;
        var_AC8A += (long)grid_v_rms;
        var_AC88 += (long)grid_v_peak;
        if (var_AC60 >= 50) {
            var_AC8A = var_AC8A / var_AC60;
            var_AC8A = 142 * var_AC8A / 100 + 300;
            if (var_AC8A < 3600) {
                var_AC8A = 3600;
            } else if (var_AC8A > (long)bus_v_limit) {
                var_AC8A = bus_v_limit;
            }
            var_AC88 = var_AC88 / var_AC60;
            var_AC88 += 300;
            if (var_AC88 < 3600) {
                var_AC88 = 3600;
            } else if (var_AC88 > (long)bus_v_limit) {
                var_AC88 = bus_v_limit;
            }
            if (var_AC88 < var_AC8A) {
                bus_v_min_ref = var_AC8A;
            } else {
                bus_v_min_ref = var_AC88;
            }
            bus_v_floor = bus_v_min_ref;
            bus_v_min_ref += bus_v_extra;
            var_AC8A = 0;
            var_AC88 = 0;
            var_AC60 = 0;
        }
    } else {
        bus_v_floor = 3600;
        bus_v_min_ref = 3600;
    }
    if (pv_both == 4) {
        if (pv_both_time < 20) {
            var_AC5D = 0;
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
        } else if (var_AC5D == 0) {
            var_AC5D = 1;
            bus_v_min_ref = bus_v_floor;
        }
    }
    if (mppt_running == 0) {
        if (bus_v_min_ref < 4000 && run_mode != 1) {
            var_AC5E = bus_v_min_ref + 200;
        } else {
            var_AC5E = bus_v_min_ref;
        }
        if (pv1_v > var_AC5E) {
            var_AC5E = pv1_v;
        }
        if (pv2_v > var_AC5E) {
            var_AC5E = pv2_v;
        }
        if (var_AC5E < bus_v_min_ref) {
            var_AC5E = bus_v_min_ref;
        }
        bus_v_ref = var_AC5E;
    }
}

/* phase lead by load */
void phase_lead_update(void)
{
    if (run_mode == 1 && grid_connected == 1) {
        if (var_AC51 == 1) {
            phase_lead = 30;
            var_AC51 = 0;
        }
        if (load_percent_5k < 3) {
            var_AC53 = 60;
        } else if (load_percent_5k >= 3 && load_percent_5k < 10) {
            var_AC53 = 60 - ((load_percent_5k - 3) << 1);
        } else if (load_percent_5k >= 10 && load_percent_5k < 15) {
            var_AC53 = 44 - ((load_percent_5k - 10) << 1);
        } else if (load_percent_5k >= 15 && load_percent_5k < 20) {
            var_AC53 = 32 - ((load_percent_5k - 15) << 1);
        } else if (load_percent_5k >= 20 && load_percent_5k < 30) {
            var_AC53 = 22 - load_percent_5k + 20;
        } else if (load_percent_5k >= 30 && load_percent_5k < 40) {
            var_AC53 = 14 - ((load_percent_5k - 30) >> 1);
        } else if (load_percent_5k >= 40 && load_percent_5k < 50) {
            var_AC53 = 10 - (load_percent_5k - 40) / 5;
        } else if (load_percent_5k >= 50 && load_percent_5k < 60) {
            var_AC53 = 8 - (load_percent_5k - 50) / 5;
        } else if (load_percent_5k >= 60 && load_percent_5k < 70) {
            var_AC53 = 7 - (load_percent_5k - 60) / 5;
        } else if (load_percent_5k >= 70 && load_percent_5k < 80) {
            var_AC53 = 6 - (load_percent_5k - 70) / 5;
        } else if (load_percent_5k >= 80 && load_percent_5k < 90) {
            var_AC53 = 5;
        } else if (load_percent_5k >= 90 && load_percent_5k < 95) {
            var_AC53 = 4;
        } else if (load_percent_5k >= 95) {
            var_AC53 = 3;
        }
        var_AC53 = var_AC53 * 120 / 100;
        if (var_AC53 > 65) {
            var_AC53 = 65;
        }
        if (var_AC53 < 0) {
            var_AC53 = 0;
        }
        if (var_AC54++ > 1) {
            var_AC54 = 0;
            if (phase_lead > var_AC53) {
                phase_lead--;
            } else if (phase_lead < var_AC53) {
                phase_lead++;
            }
        }
    } else {
        var_AC51 = 1;
        phase_lead = 0;
    }
}

/* no caller in the image */
void grid_ff_gain_update(void)
{
    if (load_percent_5k > 73) {
        var_AC57 = 200;
    } else {
        var_AC57 = 400;
    }
    if (var_AC52++ > 2) {
        var_AC52 = 0;
        if (grid_ff_gain > var_AC57) {
            grid_ff_gain--;
        } else if (grid_ff_gain < var_AC57) {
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
    var_A89C = 0;
    var_A8AC = 0;
    var_A82A = 0;
    apparent_p = 0;
    inverter_p = 0;
    reactive_p = 0;
    load_percent = 0;
    load_percent_5k = 0;
    pf_trim = 0;
}
