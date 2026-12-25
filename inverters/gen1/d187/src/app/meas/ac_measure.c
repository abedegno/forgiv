// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
int var_D187 = 0;
int var_D188 = 0;
unsigned int var_D18B = 0;
unsigned int var_D18C;
unsigned int var_D189;
unsigned int var_D183 = 0;
unsigned int var_D181 = 0;
unsigned int var_D182 = 0;
unsigned int var_D180 = 0;
unsigned int var_D186 = 0;
unsigned int var_D18A = 0;
unsigned int var_D184 = 0;
unsigned int var_D185 = 0;
unsigned int var_D196 = 0;
unsigned int var_D197 = 0;
unsigned int var_D194 = 0;
unsigned int var_D195 = 0;
unsigned int var_D19A = 0;
unsigned int var_D19B;
unsigned int var_D198 = 0;
unsigned int var_D18F = 0;
unsigned int var_D190 = 0;
unsigned int var_D192 = 0;
unsigned int var_D191 = 0;
unsigned int var_D199 = 0;
unsigned int var_D193 = 0;
unsigned int var_D18E = 0;
unsigned int var_D18D = 0;
float var_D19C = 0;
unsigned long var_D1AC;
float var_D19E = 0;
float var_D1B0 = 2300.0f;
float var_D1A8 = 0;
float var_D1AA = 0;
unsigned long var_D1A2 = 0;
float var_D1A0 = 0;
unsigned long var_D1A6 = 0;
float var_D1A4 = 0;
unsigned long var_D1AE = 0;
unsigned long var_D1B2[3] = {1200000, 1200000, 1200000};
/* ebss-end */

/* 3EDD9D */
void task1_ac_measure(void)
{
    unsigned long loc0;
    init_ac_meas();
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x2) {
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
            current2_rms();
            grid_power_pf_calc();
            grid_power_limit_pi();
            grid_freq_detect(var_D19B);
            grid_loss_watchdog_kick();
        }
        if (loc0 & 0x4) {
            if (ac_sums.n_eps != 0) {
                ac_sums.inv_n_eps = 1.0f / (float)ac_sums.n_eps;
            }
            eps_voltage_rms();
            eps_current_rms();
            clear_d272();
            eps_power_calc();
            eps_voltage_control();
        }
        if (loc0 & 0x1) {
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

/* 3EDDFD */
void arm_power_check(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (dsp_settings.batt_force_mode == 1) {
        loc2 = rating_params.rated_power * 0.9f;
        loc0 = rating_params.rated_power * 1.5f;
    } else {
        loc2 = rating_params.rated_power * 1.1f;
        loc0 = rating_params.rated_power * 1.5f;
    }
    if (var_CF90 != 7 && var_CF90 != 8) {
        if (ac.arm_power > loc0) {
            fault_words.batt_blocks.bit.b7 = 1;
            var_D187++;
            var_D188++;
            if (var_D188 >= 25) {
                var_D188 = 0;
                relay_ctl.relay_c = 1;
                var_D90E.bit.b3 = 1;
            }
        } else if (ac.arm_power > loc2) {
            fault_words.batt_blocks.bit.b7 = 1;
            var_D188 = 0;
            var_D187++;
            if (var_D187 >= 500) {
                var_D187 = 0;
                relay_ctl.relay_c = 1;
                var_D90E.bit.b3 = 1;
            }
        } else {
            var_D187--;
            var_D188--;
            if (var_D187 < 0) {
                var_D187 = 0;
            }
            if (var_D188 < 0) {
                var_D188 = 0;
            }
        }
        if (relay_ctl.relay_c == 1) {
            var_D1AE += 1;
            if (var_D1AE > 1500) {
                if (var_D196 < 2) {
                    var_D196++;
                    var_D1AE = 0;
                    relay_ctl.relay_c = 0;
                    var_D90E.bit.b3 = 0;
                } else if (var_D1AE > 180000) {
                    var_D196 = 0;
                    var_D1AE = 0;
                    relay_ctl.relay_c = 0;
                    var_D90E.bit.b3 = 0;
                }
            }
        }
    } else {
        if (0 == var_CF8F.bit.b3) {
            var_D196 = 0;
            var_D1AE = 0;
        }
        var_D90E.bit.b3 = 0;
    }
}

/* 3EDEB8 */
void select_state(void)
{
    if (dsp_settings.arm_run_mode == 4) {
        dsp_settings.run_mode_req = dsp_settings.arm_run_mode;
    } else if (dsp_settings.inverter_enable == 0 || dsp_settings.cfg_changed_flags != 0 || var_D744 != 0) {
        dsp_settings.run_mode_req = 0;
    } else if (fault_words.fault_stop1.byte.lo == 0 && 0 == fault_words.fault_stop1.byte.hi && fault_words.fault_stop2.byte.lo == 0 && 0 == fault_words.fault_stop2.byte.hi) {
        if (var_D74A == 1 && fault_words.x04.byte.lo == 0 && 0 == fault_words.x04.byte.hi) {
            dsp_settings.run_mode_req = 7;
        } else if (0 == fault_words.fault_grid1.byte.hi && fault_words.x01.byte.lo == 0 && 0 == fault_words.x01.byte.hi && fault_words.x02.byte.lo == 0 && fault_words.x04.byte.lo == 0 && 0 == fault_words.x04.byte.hi) {
            dsp_settings.run_mode_req = 5;
        } else if (0 == fault_words.fault_grid1.byte.hi && fault_words.x01.byte.lo == 0 && 0 == fault_words.x01.byte.hi && fault_words.x02.byte.lo == 0 && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && (fault_words.x04.byte.lo != 0 || 0 != fault_words.x04.byte.hi)) {
            dsp_settings.run_mode_req = 6;
        } else if ((0 != fault_words.fault_grid1.byte.hi || fault_words.x01.byte.lo != 0 || 0 != fault_words.x01.byte.hi || fault_words.x02.byte.lo != 0) && 0 == fault_words.x02.byte.hi && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && fault_words.x04.byte.lo == 0 && 0 == fault_words.x04.byte.hi) {
            dsp_settings.run_mode_req = 7;
        } else if ((0 != fault_words.fault_grid1.byte.hi || fault_words.x01.byte.lo != 0 || 0 != fault_words.x01.byte.hi || fault_words.x02.byte.lo != 0) && 0 == fault_words.x02.byte.hi && fault_words.fault_batt.byte.lo == 0 && 0 == fault_words.fault_batt.byte.hi && (fault_words.x04.byte.lo != 0 || 0 != fault_words.x04.byte.hi)) {
            if (0 == var_D600.bit.b9) {
                dsp_settings.run_mode_req = 0;
            } else {
                dsp_settings.run_mode_req = 8;
            }
        } else {
            dsp_settings.run_mode_req = 0;
        }
    } else {
        dsp_settings.run_mode_req = 3;
    }
}

/* 3EDF8F */
void eps_voltage_rms(void)
{
    ac.eps_v = sqrt(ac_sums.eps_v_sq * ac_sums.inv_n_eps);
    ac.eps_v_filt = ac.eps_v_filt * 0.7f + ac.eps_v * 0.3f;
}

/* 3EDFB2 */
void eps_current_rms(void)
{
    ac.eps_i = sqrt(ac_sums.eps_i_sq * ac_sums.inv_n_eps);
}

/* 3EDFC1 */
void clear_d272(void)
{
    ac.eps_dc = 0.0f;
}

/* 3EDFC7 */
void eps_power_calc(void)
{
    ac.eps_p = ac_sums.eps_p * ac_sums.inv_n_eps * 0.1f;
    ac.eps_s = ac.eps_v * ac.eps_i * 0.1f;
    if (var_CF90 != 7 && var_CF90 != 8) {
        ac.eps_i = 0.0f;
        ac.eps_p = 0.0f;
        ac.eps_s = 0.0f;
    }
}

/* 3EDFF9 */
void grid_voltage_rms(void)
{
    ac.grid_v_raw = sqrt(ac_sums.grid_v_sq * ac_sums.inv_n_grid);
    ac.grid_v_cal = ac.grid_v_raw * (float)cfg.cal_grid_v * 0.0009765625f;
    ac.grid_v = ac.grid_v * 0.9f + ac.grid_v_cal * 0.1f;
}

/* 3EE02A */
void grid_freq_measure(void)
{
    unsigned int loc3;
    unsigned long loc2;
    unsigned long loc0;
    var_D189++;
    if (var_D189 >= 3) {
        var_D189 = 0;
    }
    var_D1B2[var_D189] = var_C020;
    var_D1AC = median3ul(var_D1B2[0], var_D1B2[1], var_D1B2[2]);
    if (var_D1AC == 0) {
        var_D19B = 0;
    } else {
var_D19B = 4500000000LL / (var_D1AC >> 1) + 2;
    }
    if (var_D19B < 4100) {
        var_D19B = 0;
    }
}

/* 3EE065 */
void clear_d266(void)
{
    ac.x26 = 0.0f;
}

/* 3EE06B */
void clear_d264(void)
{
    ac.x24 = 0.0f;
}

/* 3EE071 */
void inv_voltage_rms(void)
{
    ac.inv_v = sqrt(ac_sums.inv_v_sq * ac_sums.inv_n_grid);
}

/* 3EE080 */
void grid_current_rms(void)
{
    ac.grid_i = sqrt(ac_sums.grid_i_sq * ac_sums.inv_n_grid);
}

/* 3EE08F */
void dc_component_calc(void)
{
    ac.dc_component = ac_sums.dc_sum * dc_acc.inv_n;
}

/* 3EE09E */
void current2_rms(void)
{
    ac.i2 = sqrt(ac_sums.leak_i_sq * ac_sums.inv_n_grid);
    var_C009 = (unsigned int)ac.i2;
    ac.i2_k = ac.i2 * 0.001f;
}

/* 3EE0C3 */
void grid_power_filter(void)
{
    if (var_CF90 >= 5) {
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

/* 3EE15B */
void eps_output_check(void)
{
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc3 = 0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    if ((var_CF90 == 7 || var_CF90 == 8) && var_D600.bit.b9 == 1) {
        loc3 = (unsigned int)(rating_params.grid_v_nominal * 0.85f);
        loc2 = (unsigned int)(rating_params.grid_v_nominal * 0.8f);
        loc1 = 50;
        loc0 = 25;
        if (ac.eps_v > rating_params.grid_v_nominal * 1.1f) {
            var_D186++;
            if (var_D186 > 50) {
                var_D186 = 0;
                fault_words.x02.bit.b13 = 1;
            }
        } else {
            var_D186 = 0;
        }
        if (ac.eps_v > rating_params.grid_v_nominal * 1.2f) {
            var_D180++;
            if (var_D180 > 25) {
                var_D180 = 0;
                fault_words.x02.bit.b13 = 1;
            }
        } else {
            var_D180 = 0;
        }
        if (ac.eps_s > rating_params.rated_power * 1.1f) {
            fault_words.batt_blocks.bit.b7 = 1;
            var_D183++;
            if (var_D183 > 150) {
                var_D183 = 0;
                fault_words.x02.bit.b12 = 1;
            }
        } else {
            var_D183 = 0;
        }
        if (ac.eps_s > rating_params.rated_power * 1.5f) {
            fault_words.batt_blocks.bit.b7 = 1;
            var_D199++;
            if (var_D199 > 5) {
                var_D199 = 0;
                fault_words.x02.bit.b12 = 1;
            }
        } else {
            var_D199 = 0;
        }
        if (ac.eps_v < (float)loc3) {
            var_D181++;
            if (var_D181 > loc1) {
                var_D181 = 0;
                fault_words.x02.bit.b8 = 1;
            }
        } else {
            var_D181 = 0;
        }
        if (ac.eps_v < (float)loc2) {
            var_D184++;
            if (var_D184 > loc0) {
                var_D184 = 0;
                fault_words.x02.bit.b8 = 1;
            }
        } else {
            var_D184 = 0;
        }
        if (ac.eps_v < 400.0f && ac.eps_i > 150.0f) {
            var_D194++;
            if (var_D194 >= 5) {
                var_D194 = 0;
                fault_words.fault_stop1.bit.b8 = 1;
            }
        }
    }
    if (var_CF90 == 5 || var_CF90 == 6) {
        var_D195 = 0;
        var_D601.bit.b6 = 0;
    }
    if (fault_words.x02.bit.b13 == 1) {
        var_D18B++;
        if (var_D18B > 1500) {
            var_D18B = 0;
            fault_words.x02.bit.b13 = 0;
        }
    }
    if (fault_words.x02.bit.b12 == 1) {
        var_D182++;
        if (var_D182 > 1500) {
            var_D182 = 0;
            fault_words.x02.bit.b12 = 0;
        }
    }
    if (fault_words.batt_blocks.bit.b7 == 1) {
        var_D185++;
        if (var_D185 > 1500) {
            var_D185 = 0;
            fault_words.batt_blocks.bit.b7 = 0;
        }
    }
    if (fault_words.x02.bit.b8 == 1) {
        var_D18A++;
        if (var_D18A > 1500) {
            var_D18A = 0;
            var_D195++;
            if (var_D195 >= 3) {
                var_D601.bit.b6 = 1;
            }
            if (var_CF8F.bit.b1 != 1 || var_D601.bit.b6 != 1) {
                fault_words.x02.bit.b8 = 0;
            }
        }
    } else if (fault_words.x02.bit.b11 == 1) {
        var_D18A++;
        if (var_D18A > 1500) {
            var_D18A = 0;
            var_D195++;
            if (var_D195 >= 3) {
                var_D601.bit.b6 = 1;
            }
            if (var_CF8F.bit.b1 != 1 || var_D601.bit.b6 != 1) {
                fault_words.x02.bit.b11 = 0;
            }
        }
    } else {
        var_D18A = 0;
    }
    if (var_D601.bit.b6 == 1) {
        var_D1A2 += 1;
        if (var_D1A2 > 180000) {
            var_D1A2 = 0;
            var_D195 = 0;
            var_D601.bit.b6 = 0;
        }
    } else {
        var_D1A2 = 0;
    }
}

/* 3EE30F */
void eps_dc_offset_trim(void)
{
    if (var_CF90 == 7 || var_CF90 == 8) {
        var_D19A++;
        if (var_D19A > 500) {
            var_D19A = 500;
            var_D1A0 = var_D1A0 * 0.9f + ac.eps_dc * 0.1f;
            if (var_D1A0 > 300.0f) {
                var_D1AA += -1.0f;
            } else if (var_D1A0 < -300.0f) {
                var_D1AA += 1.0f;
            }
            if (var_D1AA > 100.0f) {
                var_D1AA = 100.0f;
            } else if (var_D1AA < -100.0f) {
                var_D1AA = -100.0f;
            }
        }
    } else {
        var_D1AA = 0.0f;
        var_D19A = 0;
    }
    DINT;
    eps_vctl_blk.dc_trim = 0.0f;
    EINT;
}

/* 3EE371 */
void bus_voltage_ref_update(void)
{
    float loc0;
    loc0 = 0.0f;
    loc0 = ac.grid_v * 1.4142135f + 400.0f;
    limitf(&loc0, 4200.0f, 3700.0f);
    dc_meas.bus_v_ref = 4300.0f;
    if (cfg.pv_bus_mode != 0) {
        dc_meas.bus_v_ref = loc0;
    }
    if (dsp_settings.run_mode_req >= 7 || var_CF90 == 7 || var_CF90 == 8) {
        dc_meas.bus_v_ref = 4000.0f;
    }
    rate_limit(&dc_meas.bus_v_ref, dc_meas.bus_v_ref_prev, 50.0f, -50.0f);
    dc_meas.bus_v_ref_prev = dc_meas.bus_v_ref;
}

/* 3EE3C6 */
void grid_freq_detect(unsigned int a1)
{
    if (var_D18C == 0) {
        if (a1 > 4600 && a1 < 5400) {
            var_D198 = 0;
            var_D197++;
            if (var_D197 > 25) {
                var_D197 = 0;
                dsp_settings.grid_60hz = 0;
                grid_freq_setup(dsp_settings.grid_60hz);
                var_D18C = 1;
            }
        } else if (a1 > 5600 && a1 < 6400) {
            var_D197 = 0;
            var_D198++;
            if (var_D198 > 25) {
                var_D198 = 0;
                dsp_settings.grid_60hz = 1;
                grid_freq_setup(dsp_settings.grid_60hz);
                var_D18C = 1;
            }
        } else {
            var_D197 = 0;
            var_D198 = 0;
            var_D18C = 0;
        }
    }
}

/* 3EE401 */
void relay_test_check(void)
{
    if (var_CF8F.bit.b4 == 1) {
        var_D1A4 = ac.inv_v - ac.grid_v;
        if (fabsf(var_D1A4) > 300.0f) {
            var_D191++;
            if (var_D191 >= 10) {
                var_D191 = 0;
                var_D18E++;
                if (var_D18E >= 5) {
                    var_D18E = 0;
                    fault_words.fault_stop1.bit.b11 = 1;
                } else {
                    os_post(0, 4);
                }
            }
        } else {
            var_D191 = 0;
        }
    } else {
        var_D191 = 0;
    }
    if (var_CF8F.bit.b5 == 1) {
        if (ac.inv_v > 1600.0f || ac.eps_v < 1600.0f) {
            var_D190++;
            if (var_D190 >= 10) {
                var_D190 = 0;
                var_D18E++;
                if (var_D18E >= 5) {
                    var_D18E = 0;
                    fault_words.fault_stop1.bit.b11 = 1;
                } else {
                    os_post(0, 4);
                }
            }
        } else {
            var_D190 = 0;
        }
    } else {
        var_D190 = 0;
    }
    if (fault_words.fault_stop1.bit.b11 == 1) {
        var_D1A6 += 1;
        if (var_D1A6 > 180000) {
            var_D1A6 = 0;
            fault_words.fault_stop1.bit.b11 = 0;
            var_D193++;
            if (var_D193 > 2) {
                var_D193 = 2;
            }
        }
    }
}

/* 3EE487 */
void grid_loss_watchdog(unsigned int a1)
{
    ac.xA2++;
    if (ac.xA2 > a1) {
        ac.xA2 = 0;
        var_CF8F.bit.b8 = 1;
        os_post(0, 2);
    }
    if (var_CF8F.bit.b8 == 1) {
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
        var_C020 = 0;
        var_C014 = 0;
        var_D18C = 0;
    }
}

/* 3EE4C9 */
void grid_loss_watchdog_kick(void)
{
    var_D18D++;
    if (var_D18D > 2) {
        var_D18D = 0;
        var_CF8F.bit.b8 = 0;
    }
    ac.xA2 = 0;
}

/* 3EE4D8 */
void grid_power_pf_calc(void)
{
    if (ac_sums.n_grid != 0) {
        ac.active_p_raw = ac_sums.grid_p * 0.1f / (float)ac_sums.n_grid;
        ac.active_p = ac.active_p_raw * (float)cfg.cal_power * 0.0009765625f;
    }
    var_D19C = ac.active_p;
    if (cfg.q_mode <= 3) {
        var_D19E = (float)(int)ac.pf_code;
        var_D19E = fabsf(1000.0f - var_D19E * 0.1f);
        if (0.0f != var_D19E) {
            var_D1A8 = var_D19C * 1000.0f / var_D19E;
        } else {
            var_D1A8 = var_D19C;
        }
        ac.apparent_p = fabsf(var_D1A8 * 1.004f);
    } else {
        ac.apparent_p = sqrt(ac.active_p * ac.active_p + q_ref.q_setpoint * q_ref.q_setpoint);
        if (grid_ictl_blk.q_cmd > 5.0f) {
            if (ac.apparent_p != 0.0f) {
                ac.pf_x1000 = -(int)(var_D19C * 1000.0f / ac.apparent_p);
            }
        } else if (grid_ictl_blk.q_cmd < -5.0f) {
            if (ac.apparent_p != 0.0f) {
                ac.pf_x1000 = (int)(var_D19C * 1000.0f / ac.apparent_p);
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

/* 3EE5B5 */
void eps_voltage_control(void)
{
    if (var_C01C == 1 && (var_CF90 == 8 || var_CF90 == 7) || var_CF90 == 6 || var_CF90 == 5) {
        var_D1B0 += 100.0f;
        if (var_D1B0 >= rating_params.grid_v_nominal) {
            var_D1B0 = rating_params.grid_v_nominal;
        }
    } else {
        var_D192 = 0;
        var_D1B0 = 500.0f;
        ac.eps_pi.u = 0.0f;
        ac.eps_pi.i = 0.0f;
        ac.eps_pi.u = 0.0f;
    }
    ac.eps_v_ref = var_D1B0;
    if ((var_CF90 == 7 || var_CF90 == 8) && eps_vctl_blk.ramp_done == 1) {
        var_D192++;
        if (var_D192 > 50) {
            var_D192 = 50;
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
        var_D192 = 0;
        ac.eps_pi.i = 0.0f;
        ac.eps_pi.u = 0.0f;
    }
    DINT;
    eps_vctl_blk.amp_trim = ac.eps_pi.u;
    EINT;
}

/* 3EE67F */
void grid_power_limit_pi(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        var_D18F++;
        if (var_D18F >= 150) {
            var_D18F = 150;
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
        var_D18F = 0;
        ac.grid_pi.i = 0.0f;
        ac.grid_pi.u = 0.0f;
    }
    ac.grid_pi_out = ac.grid_pi.u;
}

/* 3EE6F0 */
void init_ac_meas(void)
{
    memset(&ac_sums_isr, 0, sizeof(ac_sums_isr));
    memset(&ac_sums, 0, sizeof(ac_sums));
    memset(&ac, 0, sizeof(ac));
    ac.batt_max_charge_current = 6000.0f;
    ac_sums.n_eps = 384;
    ac_sums_isr.n_eps = 384;
}
