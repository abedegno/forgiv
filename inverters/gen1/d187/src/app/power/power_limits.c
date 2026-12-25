// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int uv_clear_limit = 150;
unsigned int uv_clear_count = 0;
union soc_flags_u soc_flags;
unsigned int full_trim_div = 0;
unsigned int ov_slow_count = 0;
unsigned int uv_set_count = 0;
unsigned int start_hold_count = 0;
unsigned int ov_clear_count = 0;
unsigned int floor_latched = 0;
unsigned int force_chg_count = 0;
unsigned int vmis_clear_count = 0;
unsigned int floor_latched_soc = 0;
unsigned int vmis_set_count = 0;
unsigned int stop2b2_reset_count = 0;
unsigned int start_permit_count = 0;
unsigned int led_count = 0;
unsigned int upgrade_end_count = 0;
unsigned int dcdc_ratio_clear_count = 0;
unsigned int battb3_clear_count = 0;
unsigned int dcdc_ratio_count = 0;
unsigned int floor_latch_clear_count = 0;
unsigned int ov_fast_count = 0;
unsigned int full_dis_count = 0;
unsigned int floor_soc = 0;
unsigned int cfg_reset_count = 0;
unsigned int full_clear_count = 0;
unsigned int full_set_count = 0;
float full_trim_integ = 0;
float chg_plim_pv = 0;
float full_trim_out = 0;
float pack_current_filt = 0;
float force_dis_cap = 0;
float force_chg_cap = 0;
float batt_power_cmd = 0;
float batt_current_cmd = 0;
float meter_import_prev = 0;
float bus_ov_derate = 0;
float chg_plim_pv_prev = 0;
float dis_highv_taper = 0;
float chg_lowv_taper = 0;
float hr19b5_chg_ramp = 0;
/* ebss-end */

/* The battery power loop: LED and reset requests, DC/DC limits, SoC floor, battery voltage
   checks, full-battery trim, the battery power setpoint and the soft start permit. */
void task2_control(void)
{
    unsigned long ev;
    for (;;) {
        ev = os_wait(0);
        if (ev & EVM_TICK) {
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

/* Allows the DC/DC soft start: at once when hv_v is 220.0 V or more, after 6000 passes (2 minutes)
   below that; refused while a battery fault is set. */
void soft_start_permit(void)
{
    if (has_batt_fault() == 0) {
        if (dc_meas.hv_v < 2200.0f) {
            start_hold_count++;
            if (start_hold_count >= 6000) {
                bms.soft_start_enable = 1;
                start_hold_count = 0;
            }
        } else {
            bms.soft_start_enable = 1;
            start_hold_count = 0;
        }
    } else {
        bms.soft_start_enable = 0;
        start_hold_count = 0;
    }
}

/* Applies the SoC flags to a battery power command (0.1 W, positive charges).
   batt_blocks.force_charge, or HR19 without charge_ok_2, raises it to a 300 W charge; else
   no_discharge stops discharge, or batt_full stops charge. HR19 force_discharge then makes it a
   discharge of 200 W at least. A battery calibration switches the HR19 bits off. */
float batt_power_blocks(float p)
{
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
    if ((fault_words.batt_blocks.bit.force_charge == 1 || dsp_settings.battery_type != BATT_NO_BMS && !(bms.hr19_status.all & HR19_CHARGE_OK_M) && batt_cal_stage == 0) && p <= 3000.0f) {
        p = 3000.0f;
    } else if (fault_words.batt_blocks.bit.no_discharge == 1 && p < 0.0f) {
        p = 0.0f;
    } else if (fault_words.batt_blocks.bit.batt_full == 1 && p > 0.0f) {
        p = 0.0f;
    }
    if (bms.hr19_status.bit.force_discharge == 1 && batt_cal_stage == 0 && p > -2000.0f) {
        p = -2000.0f;
    }
    return p;
}

/* The SoC taper of the battery power limits. Charge falls by 9.5 % for each percent above 90 %
   (7.5 % in a calibration), to zero on BMS alarm full. BMS alarm empty leaves 10 % of the
   discharge power; below 15 % SoC `below` is worked out and not used. */
void soc_power_limits(void)
{
    float above;
    float below;
    above = 0.0f;
    below = 0.0f;
    if (bms.soc > 90) {
        above = (float)(unsigned long)(bms.soc - 90);
    }
    if (bms_hr15.bit.charge_past_full == 1) {
        limitf(&above, 8.0f, 0.0f);
    } else {
        limitf(&above, 10.0f, 0.0f);
    }
    if (batt_cal_stage != 0) {
        bms.chg_plim_soc = rating_params.batt_chg_power_max * (1.0f - above * 0.075f);
    } else {
        bms.chg_plim_soc = rating_params.batt_chg_power_max * (1.0f - above * 0.095f);
    }
    if (0 != bms.alarm_flags.bit.full) {
        if (batt_cal_stage == 0) {
            bms.chg_plim_soc = 0.0f;
        } else {
            bms.chg_plim_soc = rating_params.batt_chg_power_max * 0.05f;
        }
    }
    if (0 != bms.alarm_flags.bit.empty) {
        bms.dis_plim_soc = rating_params.batt_dis_power_max * 0.1f;
    } else {
        if (bms.soc <= 15) {
            below = (float)(unsigned long)(15 - bms.soc);
        }
        limitf(&below, 5.0f, 0.0f);
        bms.dis_plim_soc = rating_params.batt_dis_power_max;
    }
}

/* 3EC955 */
#define MIN2F(a, b) ((a) <= (b) ? (a) : (b))
#define MIN4F(a, b, c, d) MIN2F(d, MIN2F(MIN2F(a, b), c))
/* The battery charge and discharge limits: the smallest of the current, temperature, bus
   voltage, SoC and PV limits, turned into the DC/DC stage's current bounds (v is the clamped
   hv_v). */
void current_limit_tapers(float v)
{
    float chg_fault_cap;
    float dis_fault_cap;
    float chg_p;
    float dis_p;
    float chg_i;
    float dis_i;
    float dis_limit;
    float over;
    chg_fault_cap = 0.0f;
    dis_fault_cap = 0.0f;
    chg_p = 0.0f;
    dis_p = 0.0f;
    chg_i = 0.0f;
    dis_i = 0.0f;
    dis_limit = 0.0f;
    over = 0.0f;
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        bms.x18 = 0;
        bms.max_charge_current_copy = (unsigned int)ac.batt_max_charge_current;
        ac.batt_max_discharge_current = 1500.0f + ac.batt_max_charge_current;
        bms.dis_current_cap = (dsp_settings.batt_discharge_limit_pct + 2) * dsp_settings.batt_capacity_ah;
        if ((float)(int)bms.dis_current_cap > ac.batt_max_discharge_current) {
            bms.dis_current_cap = (int)ac.batt_max_discharge_current;
        }
        bms.chg_current_cap = (dsp_settings.batt_charge_limit_pct + 2) * dsp_settings.batt_capacity_ah;
        if ((float)(int)bms.chg_current_cap > ac.batt_max_charge_current) {
            bms.chg_current_cap = (int)ac.batt_max_charge_current;
        }
        bms.limit_scale = 1;
        if (0 != bms.status2.bit.b6 || 0 != bms.status2.bit.b7) {
            chg_fault_cap = ac.batt_max_charge_current * (float)bms.limit_scale * 20.0f * 0.01f;
            bms.chg_current_limit = (float)bms.bms_charge_limit <= chg_fault_cap ? (float)bms.bms_charge_limit : chg_fault_cap;
        } else {
            chg_lowv_taper = chg_lowv_taper * 0.98f + (480.0f - dc_meas.batt_v) * 0.0225f * 0.02f;
            limitf(&chg_lowv_taper, 0.9f, 0.0f);
            bms.chg_current_limit = (int)((float)bms.bms_charge_limit * (1.0f - chg_lowv_taper));
            if (bms.chg_current_limit > bms.chg_current_cap) {
                bms.chg_current_limit = bms.chg_current_cap;
            }
        }
        dis_limit = (float)bms.bms_discharge_limit;
        if (0 != bms.status2.bit.b1 || 0 != bms.status2.bit.b3 || 0 != bms.status2.bit.b6 || 0 != bms.status2.bit.b7) {
            dis_fault_cap = ac.batt_max_discharge_current * (float)bms.limit_scale * 20.0f * 0.01f;
            bms.dis_current_limit = dis_limit <= dis_fault_cap ? dis_limit : dis_fault_cap;
        } else {
            dis_highv_taper = dis_highv_taper * 0.98f + (dc_meas.batt_v - 545.0f) * 0.02571428f * 0.02f;
            limitf(&dis_highv_taper, 0.9f, 0.0f);
            bms.dis_current_limit = (int)(dis_limit * (1.0f - dis_highv_taper));
            if (bms.dis_current_limit > bms.dis_current_cap) {
                bms.dis_current_limit = bms.dis_current_cap;
            }
        }
    } else {
        bms.chg_current_limit = 6000;
        bms.dis_current_limit = 6000;
    }
    /* match: the two limits in one expression, as the image has them: 1.00 to 80.00 A charge, 2.00 to 80.00 A discharge */
bms.chg_current_limit = (bms.chg_current_limit = bms.chg_current_limit >= 8000 ? 8000 : bms.chg_current_limit) <= 100 ? 100 : bms.chg_current_limit;
bms.dis_current_limit = (bms.dis_current_limit = bms.dis_current_limit >= 8000 ? 8000 : bms.dis_current_limit) <= 200 ? 200 : bms.dis_current_limit;
    bms.chg_plim_current = (float)(int)bms.chg_current_limit * dc_meas.batt_v * 0.01f;
    if (bms.chg_plim_current >= rating_params.batt_chg_power_max) {
        bms.chg_plim_current = rating_params.batt_chg_power_max;
    }
    bms.dis_plim_current = (float)(int)bms.dis_current_limit * dc_meas.batt_v * 0.01f;
    if (bms.dis_plim_current >= rating_params.batt_dis_power_max) {
        bms.dis_plim_current = rating_params.batt_dis_power_max;
    }
    if (dc_meas.charger_temp > rating_params.charger_temp_derate) {
        over = (dc_meas.charger_temp - rating_params.charger_temp_derate) * 0.1f;
over = (over = over >= 100.0f ? 100.0f : over) <= 0.0f ? 0.0f : over;
        bms.chg_plim_temp = rating_params.batt_chg_power_max - over * (rating_params.batt_chg_power_max * 0.05f);
        bms.dis_plim_temp = rating_params.batt_dis_power_max - over * (rating_params.batt_dis_power_max * 0.05f);
    } else {
        bms.chg_plim_temp = rating_params.batt_chg_power_max;
        bms.dis_plim_temp = rating_params.batt_dis_power_max;
    }
    if (dc_meas.bus_v >= 5200.0f) {
        bus_ov_derate = bus_ov_derate * 0.98f + (dc_meas.bus_v - 5200.0f) * 0.02f;
        limitf(&bus_ov_derate, 500.0f, 0.0f);
        bms.chg_plim_bus = rating_params.batt_chg_power_max * (1.0f - bus_ov_derate * 0.0018f);
        bms.dis_plim_bus = rating_params.batt_dis_power_max * (1.0f - bus_ov_derate * 0.0018f);
    } else {
        bus_ov_derate = 0.0f;
        bms.chg_plim_bus = rating_params.batt_chg_power_max;
        bms.dis_plim_bus = rating_params.batt_dis_power_max;
    }
    if (dsp_settings.battery_type == BATT_NO_BMS) {
        bms.chg_plim_soc = rating_params.batt_chg_power_max;
        bms.dis_plim_soc = rating_params.batt_dis_power_max;
    } else if ((bms.hr19_status.all & HR19_REPORTS_M) != 0 && bms.pack_voltage != 0) {
        soc_power_limits();
    }
    if (dsp_settings.batt_force_mode == BATT_FOLLOW || dsp_settings.batt_force_mode == BATT_FORCE_DISCHARGE) {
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
        chg_plim_pv = rating_params.batt_chg_power_max - ac.pvi_pi.u;
    } else {
        ac.pvi_pi.i = 0.0f;
        ac.pvi_pi.u = 0.0f;
        chg_plim_pv = rating_params.batt_chg_power_max;
    }
    rate_limit(&chg_plim_pv, chg_plim_pv_prev, 100.0f, -100.0f);
    limitf(&chg_plim_pv, rating_params.batt_chg_power_max, 0.0f);
    chg_plim_pv_prev = chg_plim_pv;
    chg_p = MIN4F(bms.chg_plim_temp, bms.chg_plim_current, bms.chg_plim_bus, bms.chg_plim_soc);
    dis_p = -MIN4F(bms.dis_plim_temp, bms.dis_plim_current, bms.dis_plim_bus, bms.dis_plim_soc);
    if (chg_p > chg_plim_pv) {
        chg_p = chg_plim_pv;
    }
    chg_i = chg_p * 10.0f / v;
    dis_i = dis_p * 10.0f / v;
    if (cfg2.sched_window == SCHED_NO_CHARGE) {
        chg_i = 1.0f;
    } else if (cfg2.sched_window == SCHED_NO_DISCHARGE) {
        dis_i = -1.0f;
    }
    if (bms.hr19_status.bit.force_discharge == 1 && batt_cal_stage == 0) {
        if (dis_i < -10.0f) {
            if (dc_meas.bus_v >= 5200.0f) {
                hr19b5_chg_ramp += 0.5f;
            } else {
                hr19b5_chg_ramp += -0.5f;
            }
            limitf(&hr19b5_chg_ramp, 1.0f, -5.0f);
            chg_i = hr19b5_chg_ramp;
        } else {
            chg_i = 1.0f;
        }
    }
    limitf(&chg_i, dcdc_ref.i_cmd_max, -5.0f);
    limitf(&dis_i, 0.0f, -dcdc_ref.i_cmd_max);
    DINT;
    dcdc_ref.chg_bound = chg_i;
    dcdc_ref.dis_bound = dis_i;
    EINT;
}

/* The battery power command (0.1 W, positive charges). BATT_FOLLOW: with each new meter reading,
   the present battery power less half the import, within +-the charge rating; 0 without the meter.
   BATT_FORCE_CHARGE and BATT_FORCE_DISCHARGE: a share of the rating until the target SoC. A grid
   response replaces both. Then the soft start limit, the SoC flags and the change to a DC/DC
   current. */
void batt_power_setpoint(void)
{
    float v;
    v = 0.0f;
    if (batt_cal_request != 0) {
        dsp_settings.batt_force_mode = BATT_FORCE_CHARGE;
    } else if (dsp_settings.batt_force_mode == BATT_FORCE_CHARGE && cfg2.enable_charge_target == 1 && has_pv_fault() == 1 && bms.soc > cfg2.charge_target_soc) {
        dsp_settings.batt_force_mode = BATT_FOLLOW;
    }
    if (conv_mode >= OP_GRID_PV) {
        if ((conv_mode == OP_GRID_PV && op_state == OP_GRID_PV || conv_mode == OP_GRID_BATT && op_state == OP_GRID_BATT) && has_batt_fault() == 0) {
            if (dsp_settings.batt_force_mode == BATT_FOLLOW) {
                if (meter_import_prev != rating_params.meter_import_power) {
                    batt_power_cmd = -dc_meas.batt_power - rating_params.meter_import_power * 0.5f;
                }
                meter_import_prev = rating_params.meter_import_power;
                if (dsp_settings.batt_power_mode == 0 || fault_words.batt_blocks.bit.meter_lost == 1) {
                    batt_power_cmd = 0.0f;
                }
                if (batt_power_cmd >= rating_params.batt_chg_power_max) {
                    batt_power_cmd = rating_params.batt_chg_power_max;
                }
                if (batt_power_cmd <= -rating_params.batt_chg_power_max) {
                    batt_power_cmd = -rating_params.batt_chg_power_max;
                }
            } else if (dsp_settings.batt_force_mode == BATT_FORCE_CHARGE) {
                batt_power_cmd = rating_params.batt_chg_power_max * rating_params.force_charge_pct * 0.01f;
                force_chg_cap = (float)dsp_settings.batt_capacity_ah * (float)dsp_settings.batt_charge_limit_pct * dc_meas.batt_v * 0.01f;
                if (batt_power_cmd > force_chg_cap) {
                    batt_power_cmd = force_chg_cap;
                }
                if (dsp_settings.battery_type != BATT_NO_BMS && bms.soc >= dsp_settings.charge_target_soc_now) {
                    if (batt_cal_stage != 0) {
                        batt_power_cmd = 10000.0f;
                    } else if (!(bms_hr15.all & HR15_CHARGE_PAST_FULL_M)) {
                        batt_power_cmd = 0.0f;
                    }
                }
            } else {
                batt_power_cmd = -(rating_params.batt_dis_power_max * rating_params.force_discharge_pct * 0.01f);
                force_dis_cap = -((float)dsp_settings.batt_capacity_ah * (float)dsp_settings.batt_discharge_limit_pct * dc_meas.batt_v * 0.01f);
                if (batt_power_cmd < force_dis_cap) {
                    batt_power_cmd = force_dis_cap;
                }
                if (dsp_settings.battery_type != BATT_NO_BMS && bms.soc <= dsp_settings.discharge_min_soc) {
                    if (batt_cal_stage != 0) {
                        if (bms.soc < 4) {
                            batt_power_cmd = -10000.0f;
                        }
                    } else {
                        batt_power_cmd = 0.0f;
                    }
                }
            }
        } else {
            batt_power_cmd = 0.0f;
            meter_import_prev = rating_params.meter_import_power;
        }
        if ((freq_resp.uf_active == 1 || freq_resp.ov_active == 1 || freq_resp.of_active == 1) && run_status.bit.ramp_done == 1) {
            batt_power_cmd = -freq_resp.resp_power;
        }
        if (!(run_status.all & RUN_RAMP_DONE_M) && power_limits.lim_soft_start < fabsf(batt_power_cmd)) {
            if (batt_power_cmd > 0.0f) {
                batt_power_cmd = power_limits.lim_soft_start;
            } else {
                batt_power_cmd = -power_limits.lim_soft_start;
            }
        }
        v = dc_meas.hv_v;
        limitf(&v, 5600.0f, 2000.0f);
        batt_power_cmd = batt_power_blocks(batt_power_cmd);
        batt_current_cmd = batt_power_cmd * 10.0f / v;
        limitf(&batt_current_cmd, dcdc_ref.i_cmd_max, -dcdc_ref.i_cmd_max);
        dcdc_ref.i_cmd = batt_current_cmd;
        current_limit_tapers(v);
    } else {
        batt_power_cmd = 0.0f;
        batt_current_cmd = 0.0f;
        dcdc_ref.i_cmd = 0.0f;
    }
}

/* The batt_full, no_discharge and force_charge flags from the BMS state of charge: force_charge
   after 250 passes at the floor and off 4 % above it, no_discharge at once up to 3 % above it and
   off at 7 %. Also fault_batt.bms_alarm and hr19_or_window, and the latch
   soc_flags.low_batt_latch, which goes 30000 passes (10 minutes) after both, or with a grid fault
   as soon as both are off. */
void soc_floor(void)
{
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        if ((bms.hr19_status.all & HR19_REPORTS_M) != 0 && bms.pack_voltage != 0) {
            bms.charge_voltage_copy = bms.charge_voltage;
            bms.bms_charge_limit_copy = bms.bms_charge_limit;
            if ((bms.bms_charge_limit_copy == 0 || bms.soc >= 100 || bms.status2.bit.b0 == 1 || bms.alarm_flags.bit.full == 1) && 0 == fault_words.fault_batt.bit.bms_lost) {
                full_clear_count = 0;
                full_set_count++;
                if (full_set_count >= 1500) {
                    full_set_count = 0;
                    fault_words.batt_blocks.bit.batt_full = 1;
                }
            } else if (bms.soc < 99) {
                full_set_count = 0;
                full_clear_count++;
                if (full_clear_count > 250) {
                    full_clear_count = 0;
                    fault_words.batt_blocks.bit.batt_full = 0;
                }
            }
            if (bms_hr15.bit.charge_past_full == 1 && batt_cal_stage == 0) {
                fault_words.batt_blocks.bit.batt_full = 0;
            }
            if (dsp_settings.run_mode_req == OP_GRID_PV || dsp_settings.run_mode_req == OP_GRID_BATT) {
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
            if ((bms.hr19_status.bit.hold_soc_12 == 1 || bms.hr19_status.bit.hold_soc_13 == 1) && floor_latched == 0) {
                floor_latched_soc = bms.soc;
                floor_latched = 1;
            } else if (0 == bms.hr19_status.bit.hold_soc_12 && 0 == bms.hr19_status.bit.hold_soc_13) {
                floor_latched_soc = 0;
                floor_latched = 0;
            }
            floor_soc = (unsigned int)rating_params.force_chg_soc_f;
            if (floor_soc <= floor_latched_soc) {
                floor_soc = floor_latched_soc;
            }
            if (bms.soc <= floor_soc) {
                force_chg_count++;
                if (force_chg_count >= 250) {
                    fault_words.batt_blocks.bit.force_charge = 1;
                    force_chg_count = 0;
                }
            } else if (floor_soc + 4 <= bms.soc) {
                fault_words.batt_blocks.bit.force_charge = 0;
            }
            if (floor_soc + 3 >= bms.soc) {
                fault_words.batt_blocks.bit.no_discharge = 1;
            } else if (floor_soc + 7 <= bms.soc) {
                fault_words.batt_blocks.bit.no_discharge = 0;
            }
            if (0 != bms.alarm_flags.bit.b0 || 0 != bms.alarm_flags.bit.b8 || 0 != bms.alarm_flags.bit.b3 || 0 != bms.alarm_flags.bit.b5 || 0 != bms.alarm_flags.bit.b12) {
                fault_words.fault_batt.bit.bms_alarm = 1;
            } else {
                fault_words.fault_batt.bit.bms_alarm = 0;
            }
            if (0 != bms.status2.bit.b11) {
                fault_words.batt_blocks.bit.status2_b11 = 1;
            } else {
                fault_words.batt_blocks.bit.status2_b11 = 0;
            }
            if (batt_cal_stage != 0) {
                fault_words.batt_blocks.bit.no_discharge = 0;
                fault_words.batt_blocks.bit.force_charge = 0;
                fault_words.batt_blocks.bit.batt_full = 0;
            }
        } else {
            bms.charge_voltage_copy = 580;
            bms.bms_charge_limit_copy = 100;
            fault_words.batt_blocks.bit.force_charge = 0;
            fault_words.batt_blocks.bit.no_discharge = 0;
            fault_words.batt_blocks.bit.batt_full = 0;
            fault_words.fault_batt.bit.bms_alarm = 0;
            fault_words.batt_blocks.bit.status2_b11 = 0;
        }
    } else {
        fault_words.batt_blocks.bit.batt_full = 0;
        fault_words.batt_blocks.bit.force_charge = 0;
    }
    if (cfg2.sched_window == SCHED_BATT_OFF || bms.hr19_status.bit.batt_fault == 1) {
        fault_words.fault_batt.bit.hr19_or_window = 1;
    } else {
        fault_words.fault_batt.bit.hr19_or_window = 0;
    }
    if (0 == soc_flags.bit.low_batt_latch) {
        floor_latch_clear_count = 0;
        if (fault_words.batt_blocks.bit.force_charge == 1 || fault_words.batt_blocks.bit.no_discharge == 1) {
            soc_flags.bit.low_batt_latch = 1;
        }
    } else {
        if (has_grid_fault() == 1) {
            floor_latch_clear_count = 30000;
        }
        if (0 == fault_words.batt_blocks.bit.force_charge && 0 == fault_words.batt_blocks.bit.no_discharge) {
            floor_latch_clear_count++;
            if (floor_latch_clear_count > 30000) {
                floor_latch_clear_count = 0;
                soc_flags.bit.low_batt_latch = 0;
            }
        } else {
            floor_latch_clear_count = 0;
        }
    }
}

/* With a full battery, a slow integral of the pack current gives the DC/DC current offset that
   holds the pack at zero current. */
void full_current_trim(void)
{
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        if (fault_words.batt_blocks.bit.batt_full == 1) {
            full_trim_div++;
            if (full_trim_div > 10) {
                full_trim_div = 0;
                if (bms.pack_current > -500) {
                    pack_current_filt = pack_current_filt * 0.6f + (float)(int)bms.pack_current * 0.4f;
                    full_trim_integ += pack_current_filt * 0.002f;
                    if (full_trim_integ > 20.0f) {
                        full_trim_integ = 20.0f;
                    } else if (full_trim_integ < -20.0f) {
                        full_trim_integ = -20.0f;
                    }
                    full_trim_out = pack_current_filt * 0.001f + full_trim_integ;
                } else {
                    full_dis_count++;
                    if (full_dis_count > 250) {
                        full_dis_count = 0;
                        full_trim_out = 0.0f;
                        full_trim_integ = 0.0f;
                    }
                }
            }
        } else {
            full_dis_count = 0;
            full_trim_out = 0.0f;
            full_trim_integ = 0.0f;
        }
    } else {
        full_dis_count = 0;
        full_trim_out = 0.0f;
        full_trim_integ = 0.0f;
    }
    limitf(&full_trim_out, 20.0f, 0.0f);
    DINT;
    dcdc_ref.i_offset = full_trim_out;
    EINT;
}

/* Battery faults from the measured voltage, 0.1 V: v_mismatch (5.0 V from the BMS reading; without
   a BMS under 20.0 V), under_v, over_v (1.0 V over the limit for 50 passes, 2.0 V for 2) and
   dcdc_ratio (hv_v 50.0 V from 5.5 times the battery); also the start permit. */
void batt_voltage_monitor(void)
{
    float v_max;
    v_max = 0.0f;
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        if ((bms.hr19_status.all & HR19_REPORTS_M) != 0 && dsp_settings.batt_min_voltage - 20 < bms.pack_voltage) {
            start_permit_count++;
            if (start_permit_count >= 500) {
                bms.start_permit = 1;
            }
        } else {
            bms.start_permit = 0;
            start_permit_count = 0;
        }
        if (fabsf(dc_meas.batt_v - (float)bms.pack_voltage) > 50.0f && (bms.hr19_status.all & HR19_REPORTS_M) != 0 && bms.pack_voltage != 0 && fabsf((float)(int)bms.pack_current) < 200.0f) {
            vmis_clear_count = 0;
            vmis_set_count++;
            if (vmis_set_count >= 5) {
                fault_words.fault_batt.bit.v_mismatch = 1;
                vmis_set_count = 0;
            }
        } else if (fabsf(dc_meas.batt_v - (float)bms.pack_voltage) < 30.0f) {
            vmis_set_count = 0;
            vmis_clear_count++;
            if (vmis_clear_count >= 500) {
                fault_words.fault_batt.bit.v_mismatch = 0;
                vmis_clear_count = 0;
            }
        }
    } else {
        if (dc_meas.batt_v < 200.0f) {
            vmis_clear_count = 0;
            vmis_set_count++;
            if (vmis_set_count >= 5) {
                fault_words.fault_batt.bit.v_mismatch = 1;
                vmis_set_count = 0;
            }
        } else if (dc_meas.batt_v > 300.0f) {
            vmis_set_count = 0;
            vmis_clear_count++;
            if (vmis_clear_count >= 5) {
                fault_words.fault_batt.bit.v_mismatch = 0;
                vmis_clear_count = 0;
            }
        }
        bms.start_permit = 1;
    }
    if (dc_meas.batt_v < (float)dsp_settings.batt_min_voltage) {
        if (dsp_settings.battery_type == BATT_NO_BMS || dsp_settings.battery_type != BATT_NO_BMS && (bms.hr19_status.all & HR19_REPORTS_M) != 0) {
            uv_set_count++;
            if (uv_set_count >= 5) {
                fault_words.fault_batt.bit.under_v = 1;
                uv_set_count = 0;
            }
        } else {
            uv_set_count = 0;
        }
    } else if (dc_meas.batt_v > (float)(unsigned long)(dsp_settings.batt_min_voltage + 20)) {
        if (low_batt_wake == 1) {
            uv_clear_limit = 500;
        } else {
            uv_clear_limit = 150;
        }
        uv_clear_count++;
        if (uv_clear_count >= uv_clear_limit) {
            fault_words.fault_batt.bit.under_v = 0;
            uv_clear_count = 0;
        }
    }
    if (bms_reply_count < 50 && low_batt_wake == 1) {
        uv_clear_count = 0;
        fault_words.fault_batt.bit.under_v = 1;
    }
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        v_max = (float)dsp_settings.batt_max_voltage;
    } else {
        v_max = 560.0f;
    }
    if (dc_meas.batt_v > v_max + 20.0f) {
        ov_fast_count++;
        if (ov_fast_count >= 2) {
            fault_words.fault_batt.bit.over_v = 1;
            ov_fast_count = 0;
        }
    } else if (dc_meas.batt_v > v_max + 10.0f) {
        ov_slow_count++;
        if (ov_slow_count >= 50) {
            fault_words.fault_batt.bit.over_v = 1;
            ov_slow_count = 0;
        }
    } else if (dc_meas.batt_v < v_max) {
        ov_clear_count++;
        if (ov_clear_count >= 500) {
            fault_words.fault_batt.bit.over_v = 0;
            ov_clear_count = 0;
        }
    }
    if (fault_words.fault_batt.bit.dcdc_ratio == 1) {
        dcdc_ratio_clear_count++;
        if (dcdc_ratio_clear_count >= 500) {
            fault_words.fault_batt.bit.dcdc_ratio = 0;
            dcdc_ratio_clear_count = 0;
        }
    } else if (conv_mode == OP_GRID_PV) {
        if (dc_meas.hv_v <= dc_meas.batt_v * 5.5f - 500.0f || dc_meas.hv_v >= dc_meas.batt_v * 5.5f + 500.0f) {
            dcdc_ratio_count++;
            if (dcdc_ratio_count >= 50) {
                fault_words.fault_batt.bit.dcdc_ratio = 1;
                dcdc_ratio_count = 0;
            }
        } else {
            dcdc_ratio_count = 0;
        }
    }
    if (fault_words.fault_batt.bit.cal_end == 1) {
        battb3_clear_count++;
        if (battb3_clear_count > 500) {
            battb3_clear_count = 0;
            fault_words.fault_batt.bit.cal_end = 0;
        }
    } else {
        battb3_clear_count = 0;
    }
}

/* The DC/DC stage's battery voltage limits: 56.0 V and 46.0 V. */
void ctl_voltage_limits_set(void)
{
    dcdc_ref.batt_v_max = 560.0f;
    dcdc_ref.batt_v_min = 460.0f;
}

/* The DC/DC stage's current limit, 15.0 A. */
void hv_current_max_set(void)
{
    dcdc_ref.i_cmd_max = 150.0f;
}

/* Blinks the LED (GPIO22), every 15 passes with a BMS and every 50 without, and raises the reset
   line (GPIO27) 15 s after a settings change, 5 s after the "END" tag of a firmware update, after
   30000 passes (10 minutes) without the ARM link, or after 15000 passes (5 minutes) of
   bms_relay_active. */
void status_led_and_reset(void)
{
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        led_count++;
        if (led_count >= 15) {
            led_count = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    } else {
        led_count++;
        if (led_count >= 50) {
            led_count = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    }
    if (dsp_settings.cfg_changed_flags != 0) {
        cfg_reset_count++;
        if (cfg_reset_count > 750) {
            cfg_reset_count = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        cfg_reset_count = 0;
    }
    if (sci_end_tag[0] == 69 && sci_end_tag[1] == 78 && sci_end_tag[2] == 68) {
        if (upgrade_end_count < 250) {
            upgrade_end_count++;
        } else {
            upgrade_end_count = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        upgrade_end_count = 0;
    }
    if (fault_words.fault_stop2.bit.arm_link_lost == 1) {
        if (stop2b2_reset_count < 30000) {
            stop2b2_reset_count++;
        } else {
            stop2b2_reset_count = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        stop2b2_reset_count = 0;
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
