// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int var_D30C = 150;
unsigned int var_D308 = 0;
union bits16_u var_D307;
unsigned int var_D30B = 0;
unsigned int var_D309 = 0;
unsigned int var_D30A = 0;
unsigned int var_D300 = 0;
unsigned int var_D301 = 0;
unsigned int var_D302 = 0;
unsigned int var_D305 = 0;
unsigned int var_D306 = 0;
unsigned int var_D303 = 0;
unsigned int var_D304 = 0;
unsigned int var_D316 = 0;
unsigned int var_D319 = 0;
unsigned int var_D314 = 0;
unsigned int var_D315 = 0;
unsigned int var_D31A = 0;
unsigned int var_D317 = 0;
unsigned int var_D318 = 0;
unsigned int var_D30F = 0;
unsigned int var_D312 = 0;
unsigned int var_D30D = 0;
unsigned int var_D30E = 0;
unsigned int var_D313 = 0;
unsigned int var_D310 = 0;
unsigned int var_D311 = 0;
float var_D31C = 0;
float var_D322 = 0;
float var_D31E = 0;
float var_D320 = 0;
float var_D330 = 0;
float var_D32E = 0;
float var_D334 = 0;
float var_D332 = 0;
float var_D336 = 0;
float var_D326 = 0;
float var_D324 = 0;
float var_D32A = 0;
float var_D328 = 0;
float var_D32C = 0;
/* ebss-end */

/* 3EC807 */
void task2_control(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x1) {
            status_led_and_reset();
            hv_current_max_set();
            ctl_voltage_limits_set();
            soc_floor();
            batt_voltage_monitor();
            full_current_trim();
            batt_power_setpoint();
            soft_start_permit();
        }
    }
}

/* 3EC81F */
void soft_start_permit(void)
{
    if (has_batt_fault() == 0) {
        if (dc_meas.hv_v < 2200.0f) {
            var_D300++;
            if (var_D300 >= 6000) {
                bms.soft_start_enable = 1;
                var_D300 = 0;
            }
        } else {
            bms.soft_start_enable = 1;
            var_D300 = 0;
        }
    } else {
        bms.soft_start_enable = 0;
        var_D300 = 0;
    }
}

/* 3EC84E */
float batt_power_blocks(float a1)
{
    unsigned int loc1;
    if ((fault_words.batt_blocks.bit.b9 == 1 || dsp_settings.battery_type != 0 && !(bms.hr19_status.all & 0x4) && var_D747 == 0) && a1 <= 3000.0f) {
        a1 = 3000.0f;
    } else if (fault_words.batt_blocks.bit.b11 == 1 && a1 < 0.0f) {
        a1 = 0.0f;
    } else if (fault_words.batt_blocks.bit.b8 == 1 && a1 > 0.0f) {
        a1 = 0.0f;
    }
    if (bms.hr19_status.bit.b5 == 1 && var_D747 == 0 && a1 > -2000.0f) {
        a1 = -2000.0f;
    }
    return a1;
}

/* 3EC8A9 */
void soc_power_limits(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (bms.soc > 90) {
        loc2 = (float)(unsigned long)(bms.soc - 90);
    }
    if (var_D753.bit.b0 == 1) {
        limitf(&loc2, 8.0f, 0.0f);
    } else {
        limitf(&loc2, 10.0f, 0.0f);
    }
    if (var_D747 != 0) {
        bms.chg_plim_soc = rating_params.batt_chg_power_max * (1.0f - loc2 * 0.075f);
    } else {
        bms.chg_plim_soc = rating_params.batt_chg_power_max * (1.0f - loc2 * 0.095f);
    }
    if (0 != bms.alarm_flags.bit.b1) {
        if (var_D747 == 0) {
            bms.chg_plim_soc = 0.0f;
        } else {
            bms.chg_plim_soc = rating_params.batt_chg_power_max * 0.05f;
        }
    }
    if (0 != bms.alarm_flags.bit.b2) {
        bms.dis_plim_soc = rating_params.batt_dis_power_max * 0.1f;
    } else {
        if (bms.soc <= 15) {
            loc0 = (float)(unsigned long)(15 - bms.soc);
        }
        limitf(&loc0, 5.0f, 0.0f);
        bms.dis_plim_soc = rating_params.batt_dis_power_max;
    }
}

/* 3EC955 */
#define MIN2F(a, b) ((a) <= (b) ? (a) : (b))
#define MIN4F(a, b, c, d) MIN2F(d, MIN2F(MIN2F(a, b), c))
void current_limit_tapers(float a1)
{
    float loc14;
    float loc12;
    float loc10;
    float loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc14 = 0.0f;
    loc12 = 0.0f;
    loc10 = 0.0f;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (dsp_settings.battery_type != 0) {
        bms.x18 = 0;
        bms.max_charge_current_copy = (unsigned int)ac.batt_max_charge_current;
        ac.batt_max_discharge_current = 1500.0f + ac.batt_max_charge_current;
        bms.x05 = (dsp_settings.batt_discharge_limit_pct + 2) * dsp_settings.batt_capacity_ah;
        if ((float)(int)bms.x05 > ac.batt_max_discharge_current) {
            bms.x05 = (int)ac.batt_max_discharge_current;
        }
        bms.x04 = (dsp_settings.batt_charge_limit_pct + 2) * dsp_settings.batt_capacity_ah;
        if ((float)(int)bms.x04 > ac.batt_max_charge_current) {
            bms.x04 = (int)ac.batt_max_charge_current;
        }
        bms.limit_scale = 1;
        if (0 != bms.status2.bit.b6 || 0 != bms.status2.bit.b7) {
            loc14 = ac.batt_max_charge_current * (float)bms.limit_scale * 20.0f * 0.01f;
            bms.x06 = (float)bms.bms_charge_limit <= loc14 ? (float)bms.bms_charge_limit : loc14;
        } else {
            var_D328 = var_D328 * 0.98f + (480.0f - dc_meas.batt_v) * 0.0225f * 0.02f;
            limitf(&var_D328, 0.9f, 0.0f);
            bms.x06 = (int)((float)bms.bms_charge_limit * (1.0f - var_D328));
            if (bms.x06 > bms.x04) {
                bms.x06 = bms.x04;
            }
        }
        loc2 = (float)bms.bms_discharge_limit;
        if (0 != bms.status2.bit.b1 || 0 != bms.status2.bit.b3 || 0 != bms.status2.bit.b6 || 0 != bms.status2.bit.b7) {
            loc12 = ac.batt_max_discharge_current * (float)bms.limit_scale * 20.0f * 0.01f;
            bms.x07 = loc2 <= loc12 ? loc2 : loc12;
        } else {
            var_D32A = var_D32A * 0.98f + (dc_meas.batt_v - 545.0f) * 0.02571428f * 0.02f;
            limitf(&var_D32A, 0.9f, 0.0f);
            bms.x07 = (int)(loc2 * (1.0f - var_D32A));
            if (bms.x07 > bms.x05) {
                bms.x07 = bms.x05;
            }
        }
    } else {
        bms.x06 = 6000;
        bms.x07 = 6000;
    }
bms.x06 = (bms.x06 = bms.x06 >= 8000 ? 8000 : bms.x06) <= 100 ? 100 : bms.x06;
bms.x07 = (bms.x07 = bms.x07 >= 8000 ? 8000 : bms.x07) <= 200 ? 200 : bms.x07;
    bms.chg_plim_current = (float)(int)bms.x06 * dc_meas.batt_v * 0.01f;
    if (bms.chg_plim_current >= rating_params.batt_chg_power_max) {
        bms.chg_plim_current = rating_params.batt_chg_power_max;
    }
    bms.dis_plim_current = (float)(int)bms.x07 * dc_meas.batt_v * 0.01f;
    if (bms.dis_plim_current >= rating_params.batt_dis_power_max) {
        bms.dis_plim_current = rating_params.batt_dis_power_max;
    }
    if (dc_meas.charger_temp > rating_params.charger_temp_derate) {
        loc0 = (dc_meas.charger_temp - rating_params.charger_temp_derate) * 0.1f;
loc0 = (loc0 = loc0 >= 100.0f ? 100.0f : loc0) <= 0.0f ? 0.0f : loc0;
        bms.chg_plim_temp = rating_params.batt_chg_power_max - loc0 * (rating_params.batt_chg_power_max * 0.05f);
        bms.dis_plim_temp = rating_params.batt_dis_power_max - loc0 * (rating_params.batt_dis_power_max * 0.05f);
    } else {
        bms.chg_plim_temp = rating_params.batt_chg_power_max;
        bms.dis_plim_temp = rating_params.batt_dis_power_max;
    }
    if (dc_meas.bus_v >= 5200.0f) {
        var_D326 = var_D326 * 0.98f + (dc_meas.bus_v - 5200.0f) * 0.02f;
        limitf(&var_D326, 500.0f, 0.0f);
        bms.chg_plim_bus = rating_params.batt_chg_power_max * (1.0f - var_D326 * 0.0018f);
        bms.dis_plim_bus = rating_params.batt_dis_power_max * (1.0f - var_D326 * 0.0018f);
    } else {
        var_D326 = 0.0f;
        bms.chg_plim_bus = rating_params.batt_chg_power_max;
        bms.dis_plim_bus = rating_params.batt_dis_power_max;
    }
    if (dsp_settings.battery_type == 0) {
        bms.chg_plim_soc = rating_params.batt_chg_power_max;
        bms.dis_plim_soc = rating_params.batt_dis_power_max;
    } else if ((bms.hr19_status.all & 3) != 0 && bms.pack_voltage != 0) {
        soc_power_limits();
    }
    if (dsp_settings.batt_force_mode == 0 || dsp_settings.batt_force_mode == 2) {
        ac.pvi_pi.e = (dc_meas.pv_p - rating_params.pv_power_rated) * 0.01f;
        ac.pvi_pi.kp = 0.3125f;
        ac.pvi_pi.ki = 0.1f;
        ac.pvi_pi.kd = 0.0f;
        ac.pvi_pi.umax = 11500.0f;
        ac.pvi_pi.umin = -11500.0f;
        pi_step(&ac.pvi_pi);
        if (ac.pvi_pi.u > 11500.0f) {
            ac.pvi_pi.u = 11500.0f;
        } else if (ac.pvi_pi.u < -11500.0f) {
            ac.pvi_pi.u = -11500.0f;
        }
        var_D322 = rating_params.batt_chg_power_max - ac.pvi_pi.u;
    } else {
        ac.pvi_pi.i = 0.0f;
        ac.pvi_pi.u = 0.0f;
        var_D322 = rating_params.batt_chg_power_max;
    }
    rate_limit(&var_D322, var_D324, 100.0f, -100.0f);
    limitf(&var_D322, rating_params.batt_chg_power_max, 0.0f);
    var_D324 = var_D322;
    loc10 = MIN4F(bms.chg_plim_temp, bms.chg_plim_current, bms.chg_plim_bus, bms.chg_plim_soc);
    loc8 = -MIN4F(bms.dis_plim_temp, bms.dis_plim_current, bms.dis_plim_bus, bms.dis_plim_soc);
    if (loc10 > var_D322) {
        loc10 = var_D322;
    }
    loc6 = loc10 * 10.0f / a1;
    loc4 = loc8 * 10.0f / a1;
    if (cfg2.sched_window == 1) {
        loc6 = 1.0f;
    } else if (cfg2.sched_window == 2) {
        loc4 = -1.0f;
    }
    if (bms.hr19_status.bit.b5 == 1 && var_D747 == 0) {
        if (loc4 < -10.0f) {
            if (dc_meas.bus_v >= 5200.0f) {
                var_D32C += 0.5f;
            } else {
                var_D32C += -0.5f;
            }
            limitf(&var_D32C, 1.0f, -5.0f);
            loc6 = var_D32C;
        } else {
            loc6 = 1.0f;
        }
    }
    limitf(&loc6, dcdc_ref.i_cmd_max, -5.0f);
    limitf(&loc4, 0.0f, -dcdc_ref.i_cmd_max);
    DINT;
    dcdc_ref.chg_bound = loc6;
    dcdc_ref.dis_bound = loc4;
    EINT;
}

/* 3ECDB4 */
void batt_power_setpoint(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_D749 != 0) {
        dsp_settings.batt_force_mode = 1;
    } else if (dsp_settings.batt_force_mode == 1 && cfg2.enable_charge_target == 1 && has_pv_fault() == 1 && bms.soc > cfg2.charge_target_soc) {
        dsp_settings.batt_force_mode = 0;
    }
    if (var_C001 >= 5) {
        if ((var_C001 == 5 && var_CF90 == 5 || var_C001 == 6 && var_CF90 == 6) && has_batt_fault() == 0) {
            if (dsp_settings.batt_force_mode == 0) {
                if (var_D336 != rating_params.arm_batt_setpoint) {
                    var_D334 = -dc_meas.batt_power - rating_params.arm_batt_setpoint * 0.5f;
                }
                var_D336 = rating_params.arm_batt_setpoint;
                if (dsp_settings.batt_power_mode == 0 || fault_words.batt_blocks.bit.b2 == 1) {
                    var_D334 = 0.0f;
                }
                if (var_D334 >= rating_params.batt_chg_power_max) {
                    var_D334 = rating_params.batt_chg_power_max;
                }
                if (var_D334 <= -rating_params.batt_chg_power_max) {
                    var_D334 = -rating_params.batt_chg_power_max;
                }
            } else if (dsp_settings.batt_force_mode == 1) {
                var_D334 = rating_params.batt_chg_power_max * rating_params.force_charge_pct * 0.01f;
                var_D32E = (float)dsp_settings.batt_capacity_ah * (float)dsp_settings.batt_charge_limit_pct * dc_meas.batt_v * 0.01f;
                if (var_D334 > var_D32E) {
                    var_D334 = var_D32E;
                }
                if (dsp_settings.battery_type != 0 && bms.soc >= dsp_settings.charge_target_soc_now) {
                    if (var_D747 != 0) {
                        var_D334 = 10000.0f;
                    } else if (!(var_D753.all & 0x1)) {
                        var_D334 = 0.0f;
                    }
                }
            } else {
                var_D334 = -(rating_params.batt_dis_power_max * rating_params.force_discharge_pct * 0.01f);
                var_D330 = -((float)dsp_settings.batt_capacity_ah * (float)dsp_settings.batt_discharge_limit_pct * dc_meas.batt_v * 0.01f);
                if (var_D334 < var_D330) {
                    var_D334 = var_D330;
                }
                if (dsp_settings.battery_type != 0 && bms.soc <= dsp_settings.discharge_min_soc) {
                    if (var_D747 != 0) {
                        if (bms.soc < 4) {
                            var_D334 = -10000.0f;
                        }
                    } else {
                        var_D334 = 0.0f;
                    }
                }
            }
        } else {
            var_D334 = 0.0f;
            var_D336 = rating_params.arm_batt_setpoint;
        }
        if ((freq_resp.x07 == 1 || freq_resp.x14 == 1 || freq_resp.x11 == 1) && var_D601.bit.b4 == 1) {
            var_D334 = -freq_resp.x16;
        }
        if (!(var_D601.all & 0x10) && power_limits.lim_soft_start < fabsf(var_D334)) {
            if (var_D334 > 0.0f) {
                var_D334 = power_limits.lim_soft_start;
            } else {
                var_D334 = -power_limits.lim_soft_start;
            }
        }
        loc0 = dc_meas.hv_v;
        limitf(&loc0, 5600.0f, 2000.0f);
        var_D334 = batt_power_blocks(var_D334);
        var_D332 = var_D334 * 10.0f / loc0;
        limitf(&var_D332, dcdc_ref.i_cmd_max, -dcdc_ref.i_cmd_max);
        dcdc_ref.i_cmd = var_D332;
        current_limit_tapers(loc0);
    } else {
        var_D334 = 0.0f;
        var_D332 = 0.0f;
        dcdc_ref.i_cmd = 0.0f;
    }
}

/* 3ECF97 */
void soc_floor(void)
{
    if (dsp_settings.battery_type != 0) {
        if ((bms.hr19_status.all & 3) != 0 && bms.pack_voltage != 0) {
            bms.x02 = bms.charge_voltage;
            bms.bms_charge_limit_copy = bms.bms_charge_limit;
            if ((bms.bms_charge_limit_copy == 0 || bms.soc >= 100 || bms.status2.bit.b0 == 1 || bms.alarm_flags.bit.b1 == 1) && 0 == fault_words.fault_batt.bit.b9) {
                var_D310 = 0;
                var_D311++;
                if (var_D311 >= 1500) {
                    var_D311 = 0;
                    fault_words.batt_blocks.bit.b8 = 1;
                }
            } else if (bms.soc < 99) {
                var_D311 = 0;
                var_D310++;
                if (var_D310 > 250) {
                    var_D310 = 0;
                    fault_words.batt_blocks.bit.b8 = 0;
                }
            }
            if (var_D753.bit.b0 == 1 && var_D747 == 0) {
                fault_words.batt_blocks.bit.b8 = 0;
            }
            if (dsp_settings.run_mode_req == 5 || dsp_settings.run_mode_req == 6) {
                if (dsp_settings.discharge_min_soc > dsp_settings.soc_reserve) {
                    dsp_settings.soc_reserve = dsp_settings.discharge_min_soc;
                }
                if (dsp_settings.soc_reserve > 4) {
                    rating_params.force_chg_soc_f = (float)(unsigned long)(dsp_settings.soc_reserve - 3);
                } else {
                    rating_params.force_chg_soc_f = 1.0f;
                }
            } else {
                rating_params.force_chg_soc_f = 1.0f;
            }
            if ((bms.hr19_status.bit.b12 == 1 || bms.hr19_status.bit.b13 == 1) && var_D302 == 0) {
                var_D303 = bms.soc;
                var_D302 = 1;
            } else if (0 == bms.hr19_status.bit.b12 && 0 == bms.hr19_status.bit.b13) {
                var_D303 = 0;
                var_D302 = 0;
            }
            var_D30E = (unsigned int)rating_params.force_chg_soc_f;
            if (var_D30E <= var_D303) {
                var_D30E = var_D303;
            }
            if (bms.soc <= var_D30E) {
                var_D305++;
                if (var_D305 >= 250) {
                    fault_words.batt_blocks.bit.b9 = 1;
                    var_D305 = 0;
                }
            } else if (var_D30E + 4 <= bms.soc) {
                fault_words.batt_blocks.bit.b9 = 0;
            }
            if (var_D30E + 3 >= bms.soc) {
                fault_words.batt_blocks.bit.b11 = 1;
            } else if (var_D30E + 7 <= bms.soc) {
                fault_words.batt_blocks.bit.b11 = 0;
            }
            if (0 != bms.alarm_flags.bit.b0 || 0 != bms.alarm_flags.bit.b8 || 0 != bms.alarm_flags.bit.b3 || 0 != bms.alarm_flags.bit.b5 || 0 != bms.alarm_flags.bit.b12) {
                fault_words.fault_batt.bit.b8 = 1;
            } else {
                fault_words.fault_batt.bit.b8 = 0;
            }
            if (0 != bms.status2.bit.b11) {
                fault_words.batt_blocks.bit.b10 = 1;
            } else {
                fault_words.batt_blocks.bit.b10 = 0;
            }
            if (var_D747 != 0) {
                fault_words.batt_blocks.bit.b11 = 0;
                fault_words.batt_blocks.bit.b9 = 0;
                fault_words.batt_blocks.bit.b8 = 0;
            }
        } else {
            bms.x02 = 580;
            bms.bms_charge_limit_copy = 100;
            fault_words.batt_blocks.bit.b9 = 0;
            fault_words.batt_blocks.bit.b11 = 0;
            fault_words.batt_blocks.bit.b8 = 0;
            fault_words.fault_batt.bit.b8 = 0;
            fault_words.batt_blocks.bit.b10 = 0;
        }
    } else {
        fault_words.batt_blocks.bit.b8 = 0;
        fault_words.batt_blocks.bit.b9 = 0;
    }
    if (cfg2.sched_window == 3 || bms.hr19_status.bit.b4 == 1) {
        fault_words.fault_batt.bit.b15 = 1;
    } else {
        fault_words.fault_batt.bit.b15 = 0;
    }
    if (0 == var_D307.bit.b3) {
        var_D30F = 0;
        if (fault_words.batt_blocks.bit.b9 == 1 || fault_words.batt_blocks.bit.b11 == 1) {
            var_D307.bit.b3 = 1;
        }
    } else {
        if (has_grid_fault() == 1) {
            var_D30F = 30000;
        }
        if (0 == fault_words.batt_blocks.bit.b9 && 0 == fault_words.batt_blocks.bit.b11) {
            var_D30F++;
            if (var_D30F > 30000) {
                var_D30F = 0;
                var_D307.bit.b3 = 0;
            }
        } else {
            var_D30F = 0;
        }
    }
}

/* 3ED116 */
void full_current_trim(void)
{
    if (dsp_settings.battery_type != 0) {
        if (fault_words.batt_blocks.bit.b8 == 1) {
            var_D30B++;
            if (var_D30B > 10) {
                var_D30B = 0;
                if (bms.pack_current > -500) {
                    var_D320 = var_D320 * 0.6f + (float)(int)bms.pack_current * 0.4f;
                    var_D31C += var_D320 * 0.002f;
                    if (var_D31C > 20.0f) {
                        var_D31C = 20.0f;
                    } else if (var_D31C < -20.0f) {
                        var_D31C = -20.0f;
                    }
                    var_D31E = var_D320 * 0.001f + var_D31C;
                } else {
                    var_D30D++;
                    if (var_D30D > 250) {
                        var_D30D = 0;
                        var_D31E = 0.0f;
                        var_D31C = 0.0f;
                    }
                }
            }
        } else {
            var_D30D = 0;
            var_D31E = 0.0f;
            var_D31C = 0.0f;
        }
    } else {
        var_D30D = 0;
        var_D31E = 0.0f;
        var_D31C = 0.0f;
    }
    limitf(&var_D31E, 20.0f, 0.0f);
    DINT;
    dcdc_ref.i_offset = var_D31E;
    EINT;
}

/* 3ED1A9 */
void batt_voltage_monitor(void)
{
    float loc0;
    loc0 = 0.0f;
    if (dsp_settings.battery_type != 0) {
        if ((bms.hr19_status.all & 3) != 0 && dsp_settings.batt_min_voltage - 20 < bms.pack_voltage) {
            var_D319++;
            if (var_D319 >= 500) {
                bms.start_permit = 1;
            }
        } else {
            bms.start_permit = 0;
            var_D319 = 0;
        }
        if (fabsf(dc_meas.batt_v - (float)bms.pack_voltage) > 50.0f && (bms.hr19_status.all & 3) != 0 && bms.pack_voltage != 0 && fabsf((float)(int)bms.pack_current) < 200.0f) {
            var_D306 = 0;
            var_D304++;
            if (var_D304 >= 5) {
                fault_words.fault_batt.bit.b1 = 1;
                var_D304 = 0;
            }
        } else if (fabsf(dc_meas.batt_v - (float)bms.pack_voltage) < 30.0f) {
            var_D304 = 0;
            var_D306++;
            if (var_D306 >= 500) {
                fault_words.fault_batt.bit.b1 = 0;
                var_D306 = 0;
            }
        }
    } else {
        if (dc_meas.batt_v < 200.0f) {
            var_D306 = 0;
            var_D304++;
            if (var_D304 >= 5) {
                fault_words.fault_batt.bit.b1 = 1;
                var_D304 = 0;
            }
        } else if (dc_meas.batt_v > 300.0f) {
            var_D304 = 0;
            var_D306++;
            if (var_D306 >= 5) {
                fault_words.fault_batt.bit.b1 = 0;
                var_D306 = 0;
            }
        }
        bms.start_permit = 1;
    }
    if (dc_meas.batt_v < (float)dsp_settings.batt_min_voltage) {
        if (dsp_settings.battery_type == 0 || dsp_settings.battery_type != 0 && (bms.hr19_status.all & 3) != 0) {
            var_D30A++;
            if (var_D30A >= 5) {
                fault_words.fault_batt.bit.b2 = 1;
                var_D30A = 0;
            }
        } else {
            var_D30A = 0;
        }
    } else if (dc_meas.batt_v > (float)(unsigned long)(dsp_settings.batt_min_voltage + 20)) {
        if (var_D74A == 1) {
            var_D30C = 500;
        } else {
            var_D30C = 150;
        }
        var_D308++;
        if (var_D308 >= var_D30C) {
            fault_words.fault_batt.bit.b2 = 0;
            var_D308 = 0;
        }
    }
    if (var_D75C < 50 && var_D74A == 1) {
        var_D308 = 0;
        fault_words.fault_batt.bit.b2 = 1;
    }
    if (dsp_settings.battery_type != 0) {
        loc0 = (float)dsp_settings.batt_max_voltage;
    } else {
        loc0 = 560.0f;
    }
    if (dc_meas.batt_v > loc0 + 20.0f) {
        var_D312++;
        if (var_D312 >= 2) {
            fault_words.fault_batt.bit.b6 = 1;
            var_D312 = 0;
        }
    } else if (dc_meas.batt_v > loc0 + 10.0f) {
        var_D309++;
        if (var_D309 >= 50) {
            fault_words.fault_batt.bit.b6 = 1;
            var_D309 = 0;
        }
    } else if (dc_meas.batt_v < loc0) {
        var_D301++;
        if (var_D301 >= 500) {
            fault_words.fault_batt.bit.b6 = 0;
            var_D301 = 0;
        }
    }
    if (fault_words.fault_batt.bit.b4 == 1) {
        var_D31A++;
        if (var_D31A >= 500) {
            fault_words.fault_batt.bit.b4 = 0;
            var_D31A = 0;
        }
    } else if (var_C001 == 5) {
        if (dc_meas.hv_v <= dc_meas.batt_v * 5.5f - 500.0f || dc_meas.hv_v >= dc_meas.batt_v * 5.5f + 500.0f) {
            var_D318++;
            if (var_D318 >= 50) {
                fault_words.fault_batt.bit.b4 = 1;
                var_D318 = 0;
            }
        } else {
            var_D318 = 0;
        }
    }
    if (fault_words.fault_batt.bit.b3 == 1) {
        var_D317++;
        if (var_D317 > 500) {
            var_D317 = 0;
            fault_words.fault_batt.bit.b3 = 0;
        }
    } else {
        var_D317 = 0;
    }
}

/* 3ED357 */
void ctl_voltage_limits_set(void)
{
    dcdc_ref.batt_v_max = 560.0f;
    dcdc_ref.batt_v_min = 460.0f;
}

/* 3ED362 */
void hv_current_max_set(void)
{
    dcdc_ref.i_cmd_max = 150.0f;
}

/* 3ED369 */
void status_led_and_reset(void)
{
    if (dsp_settings.battery_type != 0) {
        var_D314++;
        if (var_D314 >= 15) {
            var_D314 = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    } else {
        var_D314++;
        if (var_D314 >= 50) {
            var_D314 = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    }
    if (dsp_settings.cfg_changed_flags != 0) {
        var_D313++;
        if (var_D313 > 750) {
            var_D313 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D313 = 0;
    }
    if (sci_end_tag[0] == 69 && sci_end_tag[1] == 78 && sci_end_tag[2] == 68) {
        if (var_D315 < 250) {
            var_D315++;
        } else {
            var_D315 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D315 = 0;
    }
    if (fault_words.fault_stop2.bit.b2 == 1) {
        if (var_D316 < 30000) {
            var_D316++;
        } else {
            var_D316 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D316 = 0;
    }
    if (bms_relay_active == 1) {
        bms_relay_idle++;
        if (bms_relay_idle > 15000) {
            bms_relay_idle = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        bms_relay_idle = 0;
    }
}
