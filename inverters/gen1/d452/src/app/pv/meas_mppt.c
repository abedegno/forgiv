// cflags: -Ooff
/* meas_mppt.c: task1, run after each grid period: voltages, currents and powers from the interrupt's sums, then
   the grid checks. The rest is the maximum power point tracking of the two PV inputs and the bus
   voltage reference, run by task3 (pv_task.c). */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int var_ADC8 = 0;
unsigned int var_ADC9 = 0;
unsigned int var_ADE5 = 0;
int var_ADE4 = 0;
unsigned int var_ADE6 = 0;
unsigned int var_ADE8 = 0;
unsigned int var_ADE7 = 0;
unsigned int var_ADE0 = 0;
unsigned int var_ADDF = 0;
unsigned int var_ADE1 = 0;
unsigned int var_ADE3 = 0;
unsigned int var_ADE2 = 0;
unsigned int var_ADEF = 0;
unsigned int var_ADEE = 0;
unsigned int var_ADF0 = 0;
unsigned int var_ADF2 = 0;
unsigned int var_ADF1 = 0;
unsigned int var_ADEA = 0;
unsigned int var_ADE9 = 0;
unsigned int var_ADEB = 0;
unsigned int var_ADED = 0;
int var_ADEC = 10;
unsigned int var_ADF3;
unsigned int var_ADD0 = 0;
int var_ADCF = 0;
unsigned int var_ADD1 = 0;
unsigned int var_ADD3 = 0;
unsigned int var_ADD2 = 0;
int var_ADCB = 0;
unsigned int var_ADCA = 0;
unsigned int var_ADCC = 0;
unsigned int var_ADCE = 0;
unsigned int var_ADCD = 0;
unsigned int var_ADDA = 0;
unsigned int var_ADD9 = 0;
unsigned int var_ADDB = 0;
unsigned int var_ADDD = 0;
unsigned int var_ADDC = 0;
unsigned int var_ADD5 = 0;
unsigned int var_ADD4 = 0;
unsigned int var_ADD6 = 0;
unsigned int var_ADD8 = 0;
unsigned int var_ADD7 = 0;
unsigned int var_ADDE = 0;
long var_ADF6 = 0;
long var_ADF4 = 0;
long var_ADFC = 0;
long var_ADFA = 0;
long var_ADFE = 0;
long var_ADF8 = 0;
// ebss-end

/* after each grid period */
void task1(void)
{
    unsigned int events;
    while (arm_pages_seen != 127) {
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if ((events & 2) || (events & 4)) {
            if ((events & 2)) {
                if (grid_period_ok_cnt < 10) {
                    grid_period_ok_cnt += 2;
                }
            } else if ((events & 4) && grid_period_ok_cnt != 0) {
                grid_period_ok_cnt--;
            }
            if (grid_present == 1) {
                grid_v_rms = rms32(var_A848, grid_samples);
                grid_v_rms = cal_apply((long)cal_offset5 * 10, grid_v_rms, cal_gain5);
                if (run_mode == 1 && grid_connected == 1 && grid_v_rms > 1000) {
                    grid_v_rms -= (unsigned int)(20 * (unsigned long)fabs((float)inverter_p) / 50000);
                }
                leak_mean_raw = mean_u(var_A86C, grid_samples);
                leak_rms_raw = rms64(var_A8D4, grid_samples);
                grid_v_peak = mean_u(var_A882, peak_samples);
                dci_mean = mean_i(var_A8B6, grid_samples);
                leak_check();
                freq_jump_check();
                dci_check();
                var_AC58 = 0;
                if (grid_v_rms >= 2300) {
                    var_A6A3 = grid_v_rms - 2300;
                } else {
                    var_A6A3 = 2300 - grid_v_rms;
                }
                if (var_A6A3 <= 0) {
                    var_A6A3 = 0;
                } else if (var_A6A3 >= 500) {
                    var_A6A3 = 500;
                }
                var_A6A2 = var_A6A3 / 10;
                if (var_A6A2 >= 50) {
                    var_A6A2 = 50;
                } else if (var_A6A2 == 0) {
                    var_A6A2 = 0;
                }
                if (grid_v_rms >= 2300) {
                    grid_ff_scale = grid_ff_high_tbl[var_A6A2];
                } else {
                    grid_ff_scale = grid_ff_low_tbl[var_A6A2];
                }
            } else {
                dci_trim = 0;
                leak_test_ok = 1;
                grid_v_rms = 0;
                grid_v_peak = 0;
                grid_cycle_cnt = 0;
                var_A6AE = 0;
                var_A6AA = 0;
                freq_shift_on = 0;
            }
            eps_v_rms = rms32(var_A858, grid_samples);
            relay_v_rms = rms32(var_A856, grid_samples);
            grid_i_rms = rms64(var_A8D8, grid_samples);
            grid_i_rms = cal_apply((long)cal_offset6 * 100, grid_i_rms, cal_gain6);
            pv1_i = rms32(var_A852, grid_samples);
            pv1_i_raw = pv1_i;
            pv1_i = cal_apply((long)cal_offset1 * 100, pv1_i, cal_gain1);
            pv2_i = rms32(var_A84E, grid_samples);
            pv2_i_raw = pv2_i;
            pv2_i = cal_apply((long)cal_offset3 * 100, pv2_i, cal_gain3);
            dcdc_i = mean_i(var_A850, grid_samples);
            if (batt_mode != 0 && batt_mode <= 4) {
                if (dcdc_i > 0) {
                    dcdc_i = 0;
                }
            } else if (batt_mode == 5) {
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
                inv_p_now = var_A85C / (long)grid_samples / 100;
                inv_p_now = cal_apply_l(inv_p_now, cal_gain7, (long)cal_offset7 * 10);
            }
            if ((unsigned long)fabs((float)inv_s_now) > (unsigned long)fabs((float)inv_p_now)) {
                inv_q_now = (long)rms32(inv_s_now * inv_s_now - inv_p_now * inv_p_now, 1);
            } else {
                inv_q_now = 0;
            }
            if (batt_mode != 0 && batt_mode <= 4) {
                batt_i = 970 * dcdc_p / batt_v;
            } else if (batt_mode == 5) {
                batt_i = 1140 * dcdc_p / batt_v;
            } else {
                batt_i = 1000 * dcdc_p / batt_v;
            }
            batt_p_now = (long)batt_i * batt_v / 10000;
            if (var_AC56 < 50) {
                var_AC56++;
                var_ACA0 += (long)batt_p_now;
            } else {
                batt_p = var_ACA0 / (long)var_AC56;
                var_ACA0 = 0;
                var_AC56 = 0;
            }
            if (var_A82A < 50) {
                var_A89C += inv_p_now;
                var_A8AC += inv_s_now;
                var_A82A++;
            } else {
                inverter_p = var_A89C / (long)var_A82A;
                apparent_p = var_A8AC / var_A82A;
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
                var_A89C = 0;
                var_A8AC = 0;
                var_A82A = 0;
            }
        } else if ((events & 1)) {
            var_AC58++;
            if (var_AC58 == 1) {
                var_AC58 = 0;
                grid_present = 0;
                grid_period_ok_cnt = 0;
                grid_v_rms = 0;
                grid_v_peak = 0;
                relay_v_rms = 0;
                grid_i_rms = 0;
                grid_cycle_cnt = 0;
                pv1_i = 0;
                pv2_i = 0;
                var_A6AA = 0;
                var_A6AE = 0;
                freq_shift_on = 0;
                power_meas_clear();
            }
        }
        if (run_mode != 1) {
            power_meas_clear();
        }
        grid_freq_update();
        eps_freq_update();
        if (grid_code == 4) {
            auto_test_run();
        }
        if (var_AC55 < 5) {
            var_AC55++;
        }
        if (var_AC55 == 5) {
            grid_voltage_check();
            grid_freq_check();
            bus_floor_update();
            power_limit_update();
            phase_lead_update();
            if ((module_h & 8)) {
                fault_clear(FAULT_RELAY);
            }
        }
        os_tcb[1].count = 0;
        os_tcb[1].period = 25;
    }
}

/* starts the PV current references at the measured current */
void pv_i_ref_preload(void)
{
    if (pv_input_mode == 3) {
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

/* perturb and observe step */
void pv1_mppt_step(void)
{
    var_ADFA = var_ADFC;
    if (var_ADFC > (long)var_ADCB + var_ADF8) {
        var_ADEE = 0;
        if (var_ADD4 != 0) {
            var_ADD4--;
        }
        if (var_ADD4 > 1) {
            var_ADD4 = 1;
        }
    } else if (var_ADF8 > (long)var_ADCB + var_ADFC) {
        var_ADEE = 0;
        if (var_ADD4 < 3) {
            var_ADD4++;
        }
        if (var_ADD4 < 2) {
            var_ADD4 = 2;
        }
    } else {
        var_ADEE++;
        if (var_ADEE > 3) {
            var_ADEE = 0;
            var_ADD4 = 3;
        }
    }
    if (pv_input_mode != 3) {
        if (pv1_i < pv1_i_start + 30 && pv1_v > var_ADE8) {
            var_ADD4 = 0;
            pv1_v_last = pv1_v_ref + 5;
            var_ADC8 = 30;
        }
    } else if (pv1_i + pv2_i < pv1_i_start + pv2_i_start + 40 && pv1_v > var_ADE8) {
        var_ADD4 = 0;
        pv1_v_last = pv1_v_ref + 5;
        var_ADC8 = 30;
    }
    if (var_ADD4 == 0 || var_ADD4 == 3) {
        var_ADF8 = var_ADFC;
    }
    if (pv1_boost_on != (long)var_ADEB) {
        var_ADEB = pv1_boost_on;
        var_ADD4 = 0;
        var_ADF8 = 0;
    }
    if (var_ADD4 == 3) {
        var_ADD4 = 2;
        if (var_ADD1 > 10) {
            var_ADD1 = 580;
        }
        if (pv1_v_ref < pv1_v_last) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v + var_ADC8;
                if (var_ADF2 == 2) {
                    pv1_v_ref = pv1_v + var_ADC8 * 3;
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = bus_v + var_ADC8;
                if (var_ADF2 == 2) {
                    pv1_v_ref = bus_v + var_ADC8 * 3;
                }
            }
            var_ADF2 = 1;
        } else {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                if (pv1_v_ref > pv_v_min + var_ADC8) {
                    pv1_v_ref = pv1_v - var_ADC8;
                    if (var_ADF2 == 1) {
                        pv1_v_ref = pv1_v - var_ADC8 * 3;
                    }
                } else {
                    pv1_v_ref = pv_v_min + (var_ADC8 >> 1);
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                if (pv1_v_ref > pv_v_min + var_ADC8) {
                    pv1_v_ref = bus_v - var_ADC8;
                    if (var_ADF2 == 1) {
                        pv1_v_ref = bus_v - var_ADC8 * 3;
                    }
                } else {
                    pv1_v_ref = pv_v_min + (var_ADC8 >> 1);
                }
            }
            var_ADF2 = 2;
        }
    } else if (var_ADD4 == 0) {
        var_ADD4 = 1;
        if (pv1_v_ref <= pv1_v_last) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                if (pv1_v_ref > pv_v_min + var_ADC8) {
                    pv1_v_ref = pv1_v - var_ADC8;
                } else {
                    pv1_v_ref = pv_v_min + (var_ADC8 >> 1);
                }
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                if (pv1_v_ref > pv_v_min + var_ADC8) {
                    pv1_v_ref = bus_v - var_ADC8;
                } else {
                    pv1_v_ref = pv_v_min + (var_ADC8 >> 1);
                }
            }
            var_ADF2 = 3;
        } else {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v + var_ADC8;
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = bus_v + var_ADC8;
            }
            var_ADF2 = 4;
        }
    }
}

/* perturb and observe step */
void pv2_mppt_step(void)
{
    var_ADFE = var_ADF4;
    if (var_ADF4 > (long)var_ADCF + var_ADF6) {
        var_ADDA = 0;
        if (var_ADE9 != 0) {
            var_ADE9--;
        }
        if (var_ADE9 > 1) {
            var_ADE9 = 1;
        }
    } else if (var_ADF6 > (long)var_ADCF + var_ADF4) {
        var_ADDA = 0;
        if (var_ADE9 < 3) {
            var_ADE9++;
        }
        if (var_ADE9 < 2) {
            var_ADE9 = 2;
        }
    } else {
        var_ADDA++;
        if (var_ADDA > 3) {
            var_ADDA = 0;
            var_ADE9 = 3;
        }
    }
    if (pv_input_mode != 3) {
        if (pv2_i < pv2_i_start + 30 && pv2_v > var_ADF0) {
            var_ADE9 = 0;
            pv2_v_last = pv2_v_ref + 5;
            var_ADCE = 30;
        }
    } else if (pv1_i + pv2_i < pv1_i_start + pv2_i_start + 40 && pv2_v > var_ADF0) {
        var_ADE9 = 0;
        pv2_v_last = pv2_v_ref + 5;
        var_ADCE = 30;
    }
    if (var_ADE9 == 0 || var_ADE9 == 3) {
        var_ADF6 = var_ADF4;
    }
    if (pv2_boost_on != (long)var_ADED) {
        var_ADED = pv2_boost_on;
        var_ADE9 = 0;
        var_ADF6 = 0;
    }
    if (var_ADE9 == 3) {
        var_ADE9 = 2;
        if (var_ADCD > 10) {
            var_ADCD = 580;
        }
        if (pv2_v_ref < pv2_v_last) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v + var_ADCE;
                if (var_ADF1 == 2) {
                    pv2_v_ref = pv2_v + var_ADCE * 3;
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = bus_v + var_ADCE;
                if (var_ADF1 == 2) {
                    pv2_v_ref = bus_v + var_ADCE * 3;
                }
            }
            var_ADF1 = 1;
        } else {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                if (pv2_v_ref > pv_v_min + var_ADCE) {
                    pv2_v_ref = pv2_v - var_ADCE;
                    if (var_ADF1 == 1) {
                        pv2_v_ref = pv2_v - var_ADCE * 3;
                    }
                } else {
                    pv2_v_ref = pv_v_min + (var_ADCE >> 1);
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                if (pv2_v_ref > pv_v_min + var_ADCE) {
                    pv2_v_ref = bus_v - var_ADCE;
                    if (var_ADF1 == 1) {
                        pv2_v_ref = bus_v - var_ADCE * 3;
                    }
                } else {
                    pv2_v_ref = pv_v_min + (var_ADCE >> 1);
                }
            }
            var_ADF1 = 2;
        }
    } else if (var_ADE9 == 0) {
        var_ADE9 = 1;
        if (pv2_v_ref <= pv2_v_last) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                if (pv2_v_ref > pv_v_min + var_ADCE) {
                    pv2_v_ref = pv2_v - var_ADCE;
                } else {
                    pv2_v_ref = pv_v_min + (var_ADCE >> 1);
                }
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                if (pv2_v_ref > pv_v_min + var_ADCE) {
                    pv2_v_ref = bus_v - var_ADCE;
                } else {
                    pv2_v_ref = pv_v_min + (var_ADCE >> 1);
                }
            }
            var_ADF1 = 3;
        } else {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v + var_ADCE;
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = bus_v + var_ADCE;
            }
            var_ADF1 = 4;
        }
    }
}

/* clears the tracker state */
void pv1_mppt_clear(void)
{
    var_ADCA = 0;
    var_ADFC = 0;
    var_ADF8 = 0;
    var_ADD4 = 0;
    var_ADF2 = 0;
}

/* clears the tracker state */
void pv2_mppt_clear(void)
{
    var_ADD0 = 0;
    var_ADF4 = 0;
    var_ADF6 = 0;
    var_ADE9 = 0;
    var_ADF1 = 0;
}

/* power averaging, curtailment, then pv1_mppt_step */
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
    if ((((long)pv_i_max << 10 >> 10 < pv1_i || bus_v > bus_v_ref + 200 || (unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) && ((bus_ramp_state == 2 && discharge_bus_i <= 0) || (grid_connected == 0 && dcdc_mode == 1))) || pv_curtail == 1) {
        if ((long)pv_i_max << 10 >> 10 < pv1_i || bus_v > bus_v_ref + 200 || pv_curtail == 1) {
            var_ADEA = 1;
        }
        if ((unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) {
            var_A6C7 = 1;
        }
        if (pv1_bypass == 0) {
            pv1_v_last = pv1_v;
            if (var_ADEA == 1) {
                pv1_v_ref = pv1_v + (var_ADEC << 1);
            } else if (hr178 == 1) {
                pv1_v_ref += 5;
            } else {
                pv1_v_ref = pv1_v + var_ADEC;
            }
        } else if (pv1_bypass == 1) {
            pv1_v_last = bus_v;
            if (var_ADEA == 1) {
                pv1_v_ref = bus_v + (var_ADEC << 1);
            } else {
                pv1_v_ref = bus_v + var_ADEC;
            }
        }
        pv1_mppt_clear();
        var_ADD1 = 580;
    } else {
        if (var_ADEA == 1 || var_A6C7 == 1) {
            if (pv1_bypass == 0) {
                pv1_v_last = pv1_v;
                pv1_v_ref = pv1_v_last - var_ADEC;
            } else if (pv1_bypass == 1) {
                pv1_v_last = bus_v;
                pv1_v_ref = pv1_v_last - var_ADEC;
            }
            pv1_mppt_clear();
        }
        var_ADEA = 0;
        var_A6C7 = 0;
    }
    if (var_ADCA < 15) {
        var_ADCA++;
        if (var_ADCA + 7 >= 15) {
            if (pv_input_mode == 3) {
                var_ADFC = var_ADFC + pv1_p_now + pv2_p_now;
            } else {
                var_ADFC += pv1_p_now;
            }
        }
    } else {
        var_ADC8 = var_ADC9 / (var_ADD1 + 20);
        if (var_ADC8 < 15) {
            var_ADC8 = 15;
        }
        if (var_ADC8 > 50) {
            var_ADC8 = 50;
        }
        if (var_ADD1 < 580) {
            var_ADD1 += 2;
        }
        var_ADCB = 10;
        if (var_A6C7 == 0 && var_ADEA == 0) {
            pv1_mppt_step();
        } else {
            var_ADD4 = 1;
        }
        var_ADCA = 0;
        var_ADFC = 0;
    }
    if (pv1_bypass == 0) {
        pv1_v_ref = clamp(pv1_v - 50, pv1_v_ref, var_ADC9 + 30);
    } else if (pv1_bypass == 1) {
        pv1_v_ref = clamp(bus_v - 50, pv1_v_ref, var_ADC9 + 100);
        pv1_v_ref = clamp(bus_v - 50, pv1_v_ref, pv1_v + 130);
    }
}

/* power averaging, curtailment, then pv2_mppt_step */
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
    if ((((long)pv_i_max << 10 >> 10 < pv2_i || bus_v > bus_v_ref + 200 || (unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) && ((bus_ramp_state == 2 && discharge_bus_i <= 0) || (grid_connected == 0 && dcdc_mode == 1))) || pv_curtail == 1) {
        if ((long)pv_i_max << 10 >> 10 < pv2_i || bus_v > bus_v_ref + 200 || pv_curtail == 1) {
            var_ADE5 = 1;
        }
        if ((unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 || (rated_power_b < (unsigned long)margin + inv_s_now && ct_sign != 0 && check_s != 0) || rated_power < (unsigned long)fabs((float)inv_p_now) + margin) {
            var_A6C7 = 1;
        }
        if (pv2_bypass == 0) {
            pv2_v_last = pv2_v;
            if (var_ADE5 == 1) {
                pv2_v_ref = pv2_v + (var_ADEC << 1);
            } else if (hr178 == 1) {
                pv2_v_ref += 5;
            } else {
                pv2_v_ref = pv2_v + var_ADEC;
            }
        } else if (pv2_bypass == 1) {
            pv2_v_last = bus_v;
            if (var_ADE5 == 1) {
                pv2_v_ref = bus_v + (var_ADEC << 1);
            } else {
                pv2_v_ref = bus_v + var_ADEC;
            }
        }
        pv2_mppt_clear();
        var_ADCD = 580;
    } else {
        if (var_ADE5 == 1 || var_A6C7 == 1) {
            if (pv2_bypass == 0) {
                pv2_v_last = pv2_v;
                pv2_v_ref = pv2_v_last - var_ADEC;
            } else if (pv2_bypass == 1) {
                pv2_v_last = bus_v;
                pv2_v_ref = pv2_v_last - var_ADEC;
            }
            pv2_mppt_clear();
        }
        var_ADE5 = 0;
        var_A6C7 = 0;
    }
    if (var_ADD0 < 15) {
        var_ADD0++;
        if (var_ADD0 + 7 >= 15) {
            if (pv_input_mode == 3) {
                var_ADF4 = var_ADF4 + pv1_p_now + pv2_p_now;
            } else {
                var_ADF4 += pv2_p_now;
            }
        }
    } else {
        var_ADCE = var_ADD3 / (var_ADCD + 20);
        if (var_ADCE < 15) {
            var_ADCE = 15;
        }
        if (var_ADCE > 50) {
            var_ADCE = 50;
        }
        if (var_ADCD < 580) {
            var_ADCD += 2;
        }
        var_ADCF = 10;
        if (var_A6C7 == 0 && var_ADE5 == 0) {
            pv2_mppt_step();
        } else {
            var_ADE9 = 1;
        }
        var_ADD0 = 0;
        var_ADF4 = 0;
    }
    if (pv2_bypass == 0) {
        pv2_v_ref = clamp(pv2_v - 50, pv2_v_ref, var_ADD3 + 30);
    } else if (pv2_bypass == 1) {
        pv2_v_ref = clamp(bus_v - 50, pv2_v_ref, var_ADD3 + 100);
        pv2_v_ref = clamp(bus_v - 50, pv2_v_ref, pv2_v + 130);
    }
}

/* bus reference from the PV references */
void bus_v_ref_update(void)
{
    if (grid_connected == 0 && run_mode == 1) {
        if (pv1_v_ref > pv2_v_ref) {
            var_ADD5 = pv1_v_ref + 100;
        } else {
            var_ADD5 = pv2_v_ref + 100;
        }
        if (var_ADD5 < bus_v_min_ref) {
            var_ADD5 = bus_v_min_ref;
        }
        bus_v_ref = var_ADD5;
    } else {
        if (pv_input_mode != (long)var_ADDB) {
            var_ADD9 = 0;
        }
        if (bus_v_min_ref < bus_v_limit) {
            var_ADD6 = bus_v_limit - bus_v_min_ref;
            if (var_ADD6 > 200) {
                var_ADD6 = 200;
            }
        } else {
            var_ADD6 = 0;
        }
        if (var_ADD9 == 1) {
            if (var_ADE1 >= 3) {
                var_ADE1 -= 3;
            }
            if (var_ADE1 < 3) {
                var_ADE1 = 0;
            }
        } else {
            var_ADE1 = 0;
        }
        if (pv_input_mode == 1) {
            if (pv1_boost_on == 0) {
                if (pv1_v_ref >= bus_v_min_ref - 70) {
                    bus_v_ref = pv1_v_ref;
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    pv1_mppt_clear();
                    pv2_mppt_clear();
                    bus_v_ref = bus_v_min_ref + var_ADE1;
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
            } else if (pv1_v_ref < bus_v_min_ref + var_ADE1 && pv1_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + var_ADE1;
            } else {
                pv1_boost_idle = 0;
                bus_v_ref = pv1_v_ref;
            }
        } else if (pv_input_mode == 2) {
            if (pv2_boost_on == 0) {
                if (pv2_v_ref >= bus_v_min_ref - 70) {
                    bus_v_ref = pv2_v_ref;
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    pv1_mppt_clear();
                    pv2_mppt_clear();
                    bus_v_ref = bus_v_min_ref + var_ADE1;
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
            } else if (pv2_v_ref < bus_v_min_ref + var_ADE1 && pv2_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + var_ADE1;
            } else {
                pv2_boost_idle = 0;
                bus_v_ref = pv2_v_ref;
            }
        } else if (pv_input_mode == 3) {
            if (pv_lead_input == 1) {
                if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                    if (pv1_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv1_v_ref;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        bus_v_ref = bus_v_min_ref + var_ADE1;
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
                } else if (pv1_v_ref < bus_v_min_ref + var_ADE1 && pv1_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + var_ADE1;
                } else {
                    pv1_boost_idle = 0;
                    bus_v_ref = pv1_v_ref;
                }
            } else if (pv_lead_input == 2) {
                if (pv1_boost_on == 0 && pv2_boost_on == 0) {
                    if (pv2_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv2_v_ref;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        bus_v_ref = bus_v_min_ref + var_ADE1;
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
                } else if (pv2_v_ref < bus_v_min_ref + var_ADE1 && pv2_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + var_ADE1;
                } else {
                    pv2_boost_idle = 0;
                    bus_v_ref = pv2_v_ref;
                }
            }
        } else if (pv_input_mode == 4) {
            if (pv1_v_ref >= pv2_v_ref) {
                if (pv1_boost_on == 0) {
                    if (pv1_v_ref >= bus_v_min_ref - 70) {
                        bus_v_ref = pv1_v_ref;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        bus_v_ref = bus_v_min_ref + var_ADE1;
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
                } else if (pv1_v_ref < bus_v_min_ref + var_ADE1 && pv1_boost_idle == 0) {
                    bus_v_ref = bus_v_min_ref + var_ADE1;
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
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    bus_v_ref = bus_v_min_ref + var_ADE1;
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
            } else if (pv2_v_ref < bus_v_min_ref + var_ADE1 && pv2_boost_idle == 0) {
                bus_v_ref = bus_v_min_ref + var_ADE1;
            } else {
                pv2_boost_idle = 0;
                pv2_v_last = bus_v;
                if (pv2_v <= bus_v + pv2_v_ref) {
                    pv2_v_ref = bus_v + pv2_v_ref - pv2_v;
                }
                bus_v_ref = pv2_v_ref;
            }
        }
        var_ADDB = pv_input_mode;
    }
    if (bus_v_ref > bus_v_limit) {
        bus_v_ref = bus_v_limit;
    }
}

/* boost on or bypassed by PV and bus reference */
void boost_select(void)
{
    if (var_ADE2 < 6000) {
        var_ADE2++;
    } else {
        var_ADE2 = 0;
        var_ADD7 = 0;
        var_ADE3 = 0;
    }
    if (pv_input_mode == 1) {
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
        if (pv1_boost_on != (long)var_ADD8) {
            if (var_ADD7 < 10) {
                var_ADD7++;
            }
            if (var_ADD7 > 7) {
                var_ADD7 = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        var_ADD8 = pv1_boost_on;
    } else if (pv_input_mode == 2) {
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
        if (pv2_boost_on != (long)var_ADE0) {
            if (var_ADE3 < 10) {
                var_ADE3++;
            }
            if (var_ADE3 > 7) {
                var_ADE3 = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        var_ADE0 = pv2_boost_on;
    } else if (pv_input_mode == 4) {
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
            var_ADD8 = 1;
        } else {
            var_ADD8 = 0;
        }
        if (var_ADD8 != (long)var_ADE0) {
            if (var_ADE3 < 10) {
                var_ADE3++;
            }
            if (var_ADE3 > 7) {
                var_ADE3 = 0;
                if (bus_v_extra == 0) {
                    bus_v_extra = 150;
                } else {
                    bus_v_extra = 0;
                }
            }
        }
        var_ADE0 = var_ADD8;
    } else if (pv_input_mode == 3) {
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
            if (pv1_boost_on != (long)var_ADD8) {
                if (var_ADD7 < 10) {
                    var_ADD7++;
                }
                if (var_ADD7 > 7) {
                    var_ADD7 = 0;
                    if (bus_v_extra == 0) {
                        bus_v_extra = 150;
                    } else {
                        bus_v_extra = 0;
                    }
                }
            }
            var_ADD8 = pv1_boost_on;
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
            if (pv2_boost_on != (long)var_ADE0) {
                if (var_ADE3 < 10) {
                    var_ADE3++;
                }
                if (var_ADE3 > 7) {
                    var_ADE3 = 0;
                    if (bus_v_extra == 0) {
                        bus_v_extra = 150;
                    } else {
                        bus_v_extra = 0;
                    }
                }
            }
            var_ADE0 = pv2_boost_on;
        }
    }
}

/* chooses pv_input_mode from the two PV voltages */
void pv_input_mode_update(void)
{
    if (pv1_v > pv_v_min - 100 && pv2_v > pv_v_min - 100) {
        pv_both = 4;
        if (pv_both_time < 20) {
            bus_floor_update();
            pv_mode_state = 2;
            pv_input_mode = 2;
        } else if (pv_input_mode < 3 && grid_connected == 1) {
            mppt_state = 1;
            pv_mode_state = 3;
            pv_input_mode = 3;
            pv_diff_cnt = 0;
        }
    } else if (pv1_v > pv_v_min - 100) {
        if (pv_input_mode >= 3 && grid_connected == 1) {
            mppt_state = 1;
        }
        pv_mode_state = 3;
        pv_input_mode = 1;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = 0;
    } else if (pv2_v > pv_v_min - 100) {
        if (pv_input_mode >= 3 && grid_connected == 1) {
            mppt_state = 1;
        }
        pv_mode_state = 3;
        pv_input_mode = 2;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = 0;
    } else {
        pv_mode_state = 1;
        pv_input_mode = 0;
        pv_diff_cnt = 0;
        pv_both_time = 0;
        pv_both = 0;
    }
    if (pv_bus_mode_now == 0 && inverter_on != 0) {
        if (grid_connected == 0) {
            return;
        } else if (pv_mode_state == 2) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(pv1_v - pv2_v - var_ADE4)) > 90) {
                if (pv_diff_cnt < 10) {
                    pv_diff_cnt++;
                } else {
                    pv_input_mode = 4;
                    mppt_state = 1;
                    pv_both_time = 20;
                    pv_mode_state = 3;
                    pv_diff_cnt = 0;
                }
            } else {
                pv_diff_cnt = 0;
            }
        } else if (pv_mode_state == 3 && pv_input_mode == 3) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(pv1_v - pv2_v - var_ADE4)) > 150) {
                if (pv_diff_cnt < 20) {
                    pv_diff_cnt++;
                } else {
                    pv_input_mode = 4;
                    mppt_state = 1;
                    pv_both_time = 20;
                    pv_mode_state = 3;
                }
            } else {
                pv_diff_cnt = 0;
            }
        } else {
            pv_diff_cnt = 0;
        }
    }
}

/* ramps inv_i_max and the PV current caps */
void current_ramp_update(void)
{
    unsigned int wait1;
    unsigned int wait2;
    if (inv_state == 1) {
        inv_i_max += 5;
        if (inv_i_max > inv_i_limit) {
            inv_i_max = inv_i_limit;
        }
    } else if (inv_state == 2) {
        inv_i_max = inv_i_limit;
    } else {
        inv_i_max = 200;
        phase_lead = 0;
    }
    if (mppt_running == 1) {
        var_ADDD++;
        var_ADDC++;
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
        if (pv_input_mode == 3) {
            if (pv_lead_input == 1) {
                wait2 = wait1;
            } else {
                wait1 = wait2;
            }
        }
        if (var_ADDD >= wait1) {
            var_ADDD = 0;
            if (pv_input_mode == 4) {
                pv1_i_cap++;
            } else {
                pv1_i_cap += 2;
            }
        }
        if (var_ADDC >= wait2) {
            var_ADDC = 0;
            if (pv_input_mode == 4) {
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

/* start and run of the trackers */
void mppt_run(void)
{
    if (pv_stage_on == 0) {
        mppt_state = 1;
        var_ADDF = 0;
        var_ADE7 = 0;
        mppt_running = 0;
        var_ADC9 = 0;
        var_ADD3 = 0;
        pv1_v_ref = 0;
        pv2_v_ref = 0;
    } else {
        if (mppt_state == 1) {
            pv_stage_restart();
            if (var_ADDF < 10) {
                var_ADDF++;
                return;
            }
            if (trip_timer != 0) {
                return;
            }
            var_ADDF = 0;
            pv1_bypass = 0;
            pv2_bypass = 0;
            var_ADE6 = 0;
            var_ADEF = 0;
            var_ADE7 = 0;
            mppt_state = 2;
            var_ADD1 = 1;
            var_ADCD = 1;
            var_ADF2 = 0;
            var_ADF1 = 0;
            var_ADC9 = pv1_v;
            var_ADD3 = pv2_v;
            pv1_v_last = var_ADC9;
            if (pv1_v_last > 50) {
                pv1_v_ref = pv1_v_last - 50;
            } else {
                pv1_v_ref = 0;
            }
            pv2_v_last = var_ADD3;
            if (pv2_v_last > 50) {
                pv2_v_ref = pv2_v_last - 50;
            } else {
                pv2_v_ref = 0;
            }
            pv_i_ref_preload();
            var_ADEC = 10;
            if (var_ADDE == 0) {
                var_ADDE = 1;
                var_ADE4 = pv1_v - pv2_v;
                if (var_ADE4 > 200) {
                    var_ADE4 = 200;
                }
                if (var_ADE4 < -200) {
                    var_ADE4 = 65336;
                }
            }
            if (pv_input_mode >= 3 && pv_input_mode == 3) {
                if (pv1_v >= pv2_v && pv2_v > pv_v_min + 100) {
                    pv_lead_input = 2;
                } else {
                    pv_lead_input = 1;
                }
                pv_lead_input = 2;
            }
        } else {
            if (pv1_bypass == 0) {
                if (var_ADC9 < pv1_v) {
                    var_ADC9 = pv1_v;
                }
            } else if (pv1_bypass == 1 && var_ADC9 < pv1_v + 30) {
                var_ADC9 = pv1_v + 30;
            }
            if (pv2_bypass == 0) {
                if (var_ADD3 < pv2_v) {
                    var_ADD3 = pv2_v;
                }
            } else if (pv2_bypass == 1 && var_ADD3 < pv2_v + 30) {
                var_ADD3 = pv2_v + 30;
            }
            var_ADE8 = ((unsigned long)var_ADC9 << 3) / 10;
            var_ADF0 = ((unsigned long)var_ADD3 << 3) / 10;
            if (var_ADC9 < pv_v_min + 50) {
                var_ADC9 = pv_v_min + 50;
            }
            if (var_ADD3 < pv_v_min + 50) {
                var_ADD3 = pv_v_min + 50;
            }
            if (var_ADE8 < pv_v_min + 50) {
                var_ADE8 = pv_v_min + 50;
            }
            if (var_ADF0 < pv_v_min + 50) {
                var_ADF0 = pv_v_min + 50;
            }
            if (mppt_state == 2) {
                mppt_state++;
            }
            if (power_limit < 7000) {
                var_ADEC = 5;
            } else {
                var_ADEC = 10;
            }
            if (pv_input_mode == 1) {
                pv1_mppt();
            } else if (pv_input_mode == 2) {
                pv2_mppt();
            } else if (pv_input_mode == 3) {
                if (pv_lead_input == 1) {
                    pv1_mppt();
                } else if (pv_lead_input == 2) {
                    pv2_mppt();
                }
            } else if (pv_input_mode == 4) {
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
