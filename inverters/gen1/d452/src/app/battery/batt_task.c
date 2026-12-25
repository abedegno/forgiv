// cflags: -Ooff
/* batt_task.c: task2: the battery. batt_mode is 0 idle, 1 to 3 charge, 4 float, 5 discharge, 6 fault,
   7 no battery; task2 also sets the current limits and watches for overload. */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int var_AC34 = 0;
unsigned int var_AC31 = 0;
unsigned int var_AC30 = 0;
unsigned int var_AC33 = 0;
unsigned int var_AC32 = 0;
unsigned int var_AC25 = 0;
unsigned int var_AC24 = 0;
unsigned int var_AC27 = 1;
unsigned int var_AC26 = 1;
int var_AC21 = 1;
unsigned int var_AC20 = 0;
unsigned int var_AC23 = 0;
unsigned int var_AC22 = 0;
unsigned int var_AC2D = 0;
unsigned int var_AC2C = 0;
unsigned int var_AC2F = 0;
unsigned int batt_ok_cnt = 0;
unsigned int var_AC29 = 0;
unsigned int var_AC28 = 0;
unsigned int var_AC2B = 0;
unsigned int var_AC2A;
unsigned int var_AC35;
unsigned long batt_i_calc = 0;
unsigned long full_time = 0;
unsigned long charge_hold = 0;
long var_AC3A = 0;
unsigned long var_AC3C = 0;
// ebss-end

/* clears dcdc_mode and the DC converter's loops */
void dcdc_off(void)
{
    dcdc_mode = 0;
    dcdc_ctrl_clear();
}

/* the only setter with the BMS alarm rules */
void set_batt_mode(unsigned int mode)
{
    if ((bms_alarm & 8) && mode == 5 && charge_active != 1) {
        return;
    }
    if ((bms_alarm & 4)) {
        if (mode != 0 && mode <= 4) {
            return;
        }
        if (charge_active == 1 && mode == 5) {
            return;
        } else {
            ;
        }
    }
    if (run_mode != 1 && batt_mode != (long)mode && (pv_ok != 1 || run_enable != 1 || grid_connected != 1 || (hr176 & 4))) {
        connect_restart();
    }
    if (batt_ok == 1) {
        batt_mode = mode;
    } else {
        batt_mode = 7;
    }
    dcdc_off();
}

/* chooses charge, discharge or idle */
void batt_mode_select(void)
{
    if (fault_any() == 0 && warning_any() == 0) {
        if (batt_cal_request == 1) {
            if (batt_mode == 0 || batt_mode > 4) {
                set_batt_mode(1);
            }
            var_AC31 = 0;
            var_AC33 = 0;
            var_AC32 = 0;
            var_AC34 = 0;
            var_AC25 = 0;
        } else {
            if (grid_connected == 0) {
                if (batt_mode == 0 || (var_AC31 != (long)pv_ok && run_mode != 1)) {
                    if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == 1 && soc >= soc_low_latch + 1) || battery_type == 0) && batt_state_arm < 3) {
                        if (batt_mode != 5) {
                            set_batt_mode(5);
                        }
                    } else if (pv_ok == 1 && batt_full == 0) {
                        if (batt_mode == 0 || batt_mode > 4) {
                            set_batt_mode(1);
                        }
                    } else if (batt_mode != 0) {
                        set_batt_mode(0);
                    }
                }
            } else if (charge_active == 1) {
                if (batt_mode == 0 || var_AC33 != (long)charge_active || var_AC25 != (long)run_mode) {
                    if (batt_full == 0) {
                        if (run_mode == 1 || pv_ok == 1) {
                            if (batt_mode == 0 || batt_mode > 4) {
                                set_batt_mode(1);
                            }
                        } else if (batt_mode != 5) {
                            set_batt_mode(5);
                        }
                    } else if (batt_mode != 0) {
                        set_batt_mode(0);
                    }
                }
            } else if (discharge_active == 1) {
                if (batt_mode == 0 || var_AC32 != (long)discharge_active) {
                    if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == 1 && soc >= soc_low_latch + 1) || battery_type == 0) && batt_state_arm < 3) {
                        if (batt_mode != 5) {
                            set_batt_mode(5);
                        }
                    } else if (batt_mode != 0) {
                        set_batt_mode(0);
                    }
                }
            } else if (pv_ok == 1) {
                if (batt_full == 0) {
                    if (batt_mode == 0 || batt_mode > 4) {
                        set_batt_mode(1);
                    }
                } else if (batt_mode != 0) {
                    set_batt_mode(0);
                }
            } else if (pv_power_override > 300) {
                if (batt_full == 0) {
                    if (run_mode == 1) {
                        if (batt_mode == 0 || batt_mode > 4) {
                            set_batt_mode(1);
                        }
                    } else if (batt_mode != 5) {
                        set_batt_mode(5);
                    }
                } else if (batt_mode != 0) {
                    set_batt_mode(0);
                }
            } else if (batt_mode == 0 || var_AC31 != (long)pv_ok || var_AC33 != (long)charge_active || var_AC32 != (long)discharge_active || var_AC34 != (long)batt_power_mode) {
                if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == 1 && soc >= soc_low_latch + 1) || battery_type == 0) && batt_state_arm < 3 && batt_power_mode == 1) {
                    if (batt_mode != 5) {
                        set_batt_mode(5);
                    }
                } else if (batt_mode != 0) {
                    set_batt_mode(0);
                }
            }
            var_AC31 = pv_ok;
            var_AC33 = charge_active;
            var_AC32 = discharge_active;
            var_AC34 = batt_power_mode;
            var_AC25 = run_mode;
        }
    }
}

/* batt_mode 0 */
void batt_mode0_idle(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    dcdc_off();
}

/* batt_mode 1 */
void batt_mode1_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    batt_v_target = batt_high_v_limit;
    charge_hold = 0;
    if (batt_v >= (unsigned int)((unsigned long)batt_high_v_limit * 80 / 100)) {
        batt_mode = 2;
    }
}

/* batt_mode 2 */
void batt_mode2_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    charge_hold = 0;
    if (batt_v >= batt_high_v_limit || (battery_type == 1 && soc == 100)) {
        batt_mode = 3;
        batt_v_target = batt_v + 10;
    }
}

/* batt_mode 3 */
void batt_mode3_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    charge_hold += 1;
    if (battery_type == 1 && soc == 100 && charge_hold > 30000) {
        charge_hold = 0;
        batt_full = 1;
        full_soc = soc;
        set_batt_mode(0);
    }
    if (charge_batt_i > -100) {
        if (charge_i_ref < charge_batt_i - 50) {
            var_AC24++;
            if (var_AC24 > 15000) {
                var_AC24 = 0;
                charge_hold = 0;
                if (battery_type == 1) {
                    batt_full = 1;
                    full_soc = soc;
                    set_batt_mode(0);
                } else {
                    batt_mode = 4;
                }
            }
        } else {
            var_AC24 = 0;
        }
    } else {
        var_AC24 = 0;
    }
}

/* batt_mode 4 */
void batt_mode4_float(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    charge_hold += 1;
    if (charge_hold > 30000) {
        charge_hold = 0;
        batt_full = 1;
        set_batt_mode(0);
    }
}

/* batt_mode 5 */
void batt_mode5_discharge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(6);
    } else if (fault_any() != 0) {
        set_batt_mode(0);
    }
    if (run_mode == 1) {
        if (battery_type == 1 && soc <= soc_min) {
            soc_low_latch = soc_min;
            set_batt_mode(0);
        } else if (batt_v < batt_low_v_limit) {
            soc_low_latch = soc;
            if (soc_low_latch >= soc_min + 3) {
                soc_low_latch = soc_min + 3;
            }
            if (soc_low_latch <= soc_min) {
                soc_low_latch = soc_min;
            }
            if (batt_state_arm < 10) {
                batt_state_arm++;
            }
            set_batt_mode(0);
            batt_low_v_raise += 100;
            if (batt_low_v_raise > 300) {
                batt_low_v_raise = 300;
            }
        }
    }
}

/* batt_mode 6 */
void batt_mode6_fault(void)
{
    if (warning_any() == 0) {
        set_batt_mode(0);
    }
    dcdc_off();
}

/* follows ct_power while charging */
void charge_i_ref_step(void)
{
    discharge_i_ref = 0;
    if ((unsigned long)fabs((float)inv_p_now) > (power_limit << 10) >> 10 && inv_p_now < 0 && grid_connected == 1) {
        if (charge_i_ref < -5) {
            charge_i_ref += 5;
        } else {
            charge_i_ref = 0;
        }
    } else if (charge_p_max > -dcdc_p && batt_i_limit > -batt_i) {
        if (charge_active == 1 || (batt_cal_request == 1 && grid_connected == 1)) {
            if (dcdc_i_max > -charge_i_ref) {
                charge_i_ref--;
            }
        } else if (ct_step_batt != 0) {
            if (ct_step_batt == 1) {
                ct_step_batt = 2;
                if (ct_power < 0 || (inv_p_now < 0 && pv_power_override <= 300)) {
                    if (ct_power < -5000) {
                        var_AC27 = 50;
                    } else if (ct_power < -2000) {
                        var_AC27 = 20;
                    } else if (ct_power < -1000) {
                        var_AC27 = 10;
                    } else {
                        var_AC27 = 5;
                    }
                    charge_i_ref += var_AC27;
                    if (charge_i_ref > 0) {
                        charge_i_ref = 0;
                    }
                } else {
                    if (ct_power > 5000) {
                        var_AC27 = 50;
                    } else if (ct_power > 2000) {
                        var_AC27 = 20;
                    } else if (ct_power > 1000) {
                        var_AC27 = 10;
                    } else {
                        var_AC27 = 5;
                    }
                    charge_i_ref -= var_AC27;
                    if (dcdc_i_max < -charge_i_ref) {
                        charge_i_ref = -dcdc_i_max;
                    }
                }
            }
        } else if (batt_power_mode == 0) {
            if (ct_step_eco == 1) {
                ct_step_eco = 2;
                if (ct_power <= 0) {
                    if (ct_power < -5000) {
                        var_AC26 = 50;
                    } else if (ct_power < -2000) {
                        var_AC26 = 20;
                    } else if (ct_power < -1000) {
                        var_AC26 = 10;
                    } else {
                        var_AC26 = 5;
                    }
                    charge_i_ref += var_AC26;
                    if (charge_i_ref > 0) {
                        charge_i_ref = 0;
                    }
                } else {
                    if (ct_power > 5000) {
                        var_AC26 = 50;
                    } else if (ct_power > 2000) {
                        var_AC26 = 20;
                    } else if (ct_power > 1000) {
                        var_AC26 = 10;
                    } else {
                        var_AC26 = 5;
                    }
                    charge_i_ref -= var_AC26;
                    if (dcdc_i_max < -charge_i_ref) {
                        charge_i_ref = -dcdc_i_max;
                    }
                }
            }
        } else if (inv_p_now < 0 && pv_power_override <= 300) {
            if (charge_i_ref < 0) {
                charge_i_ref++;
            }
        } else if (dcdc_i_max > -charge_i_ref) {
            charge_i_ref--;
        }
    } else {
        if (charge_i_ref < 0) {
            charge_i_ref++;
        }
        if (grid_connected == 0 && pv_stage_on == 1) {
            pv_curtail = 1;
        }
    }
}

/* follows ct_power while discharging */
void discharge_i_ref_step(void)
{
    charge_i_ref = 0;
    if ((unsigned long)fabs((float)inv_p_now) + 1500 > (power_limit << 10) >> 10) {
        if (discharge_i_ref > 5) {
            discharge_i_ref -= 5;
        } else {
            discharge_i_ref = 0;
        }
    } else if (dcdc_p < discharge_p_max && batt_i < batt_i_limit && bus_v < bus_v_ref + 200) {
        if (ct_step_batt != 0) {
            if (ct_step_batt == 1) {
                ct_step_batt = 2;
                if (ct_power > 0) {
                    if (ct_power > 5000) {
                        var_AC21 = 50;
                    } else if (ct_power > 2000) {
                        var_AC21 = 20;
                    } else if (ct_power > 1000) {
                        var_AC21 = 10;
                    } else {
                        var_AC21 = 5;
                    }
                    if (discharge_i_ref > var_AC21) {
                        discharge_i_ref -= var_AC21;
                    } else {
                        discharge_i_ref = 0;
                    }
                } else {
                    if (ct_power < -5000) {
                        var_AC21 = 50;
                    } else if (ct_power < -2000) {
                        var_AC21 = 20;
                    } else if (ct_power < -1000) {
                        var_AC21 = 10;
                    } else {
                        var_AC21 = 5;
                    }
                    discharge_i_ref += var_AC21;
                    if (discharge_i_ref > dcdc_i_max) {
                        discharge_i_ref = dcdc_i_max;
                    }
                }
            }
        } else if (discharge_i_ref < dcdc_i_max) {
            discharge_i_ref++;
        }
    } else if (discharge_i_ref > 0) {
        discharge_i_ref--;
    }
    if (grid_connected == 0) {
        discharge_i_ref = dcdc_i_max;
    }
}

/* zeroes the discharge loops */
void discharge_ctrl_clear(void)
{
    var_A694 = 0;
    var_A697 = 0;
    discharge_bus_i = 0;
    var_A691 = 0;
    var_A690 = 0;
    discharge_i_err = 0;
    var_A692 = 0;
    discharge_i_use = 0;
    discharge_duty_out = 0;
    var_A69F = 0;
    discharge_duty = 0;
    var_A699 = 0;
    discharge_lv_duty = 0;
}

/* zeroes the charge loops */
void charge_ctrl_clear(void)
{
    charge_v_err = 0;
    var_A681 = 0;
    charge_batt_i = 0;
    var_A683 = 0;
    var_A682 = 0;
    charge_i_err = 0;
    var_A68C = 0;
    charge_i_use = 0;
    charge_duty_out = 0;
    var_A689 = 0;
    charge_duty = 0;
    var_A68B = 0;
    charge_lv_duty = 0;
    var_A69B = 0;
    var_A69A = 0;
    charge_bus_i = 0;
    var_A684 = 0;
    var_A687 = 0;
    if (dcdc_mode != 2) {
        hv_precharge_duty = 0;
        hv_precharge_done = 0;
    }
}

/* zeroes both */
void dcdc_ctrl_clear(void)
{
    charge_i_ref = 0;
    discharge_i_ref = 0;
    dcdc_reset = 1;
    dcdc_running = 0;
    discharge_ctrl_clear();
    charge_ctrl_clear();
}

/* dcdc_mode 1 */
void dcdc_start_charge(void)
{
    dcdc_ctrl_clear();
    dcdc_mode = 1;
}

/* dcdc_mode 2 */
void dcdc_start_discharge(void)
{
    dcdc_ctrl_clear();
    dcdc_mode = 2;
}

/* warning bit 1 */
void batt_over_v_check(void)
{
    if (batt_v > batt_high_v_set) {
        var_AC20++;
        if (var_AC20 == 3) {
            warning_set(WARN_BATT_V);
            var_AC20 = 0;
        }
    } else {
        var_AC20 = 0;
    }
    if (batt_high_v_set > batt_v + 100) {
        var_AC23++;
        if (var_AC23 == 250) {
            warning_clear(WARN_BATT_V);
            var_AC23 = 0;
        }
    } else {
        var_AC23 = 0;
    }
}

/* warning bit 7 */
void charger_temp_check(void)
{
    if (charger_temp > 800) {
        if (var_AC22 >= 20) {
            warning_set(WARN_CHARGER_TEMP);
        } else if (var_AC22 < 20) {
            var_AC22++;
        }
    } else if (charger_temp + 50 < 800) {
        if (var_AC22 == 0) {
            warning_clear(WARN_CHARGER_TEMP);
        } else if (var_AC22 != 0) {
            var_AC22--;
        }
    }
}

/* warning bit 6; the limit is 5.0 C higher for lithium */
void batt_temp_check(void)
{
    if ((module_h & 16)) {
        warning_clear(WARN_BATT_TEMP);
    } else if (batt_temp > battery_type * 50 + 500) {
        if (var_AC2D >= 20) {
            warning_set(WARN_BATT_TEMP);
        } else if (var_AC2D < 20) {
            var_AC2D++;
        }
    } else if (batt_temp + 30 < (int)((unsigned int)battery_type * 50 + 500)) {
        if (var_AC2D == 0) {
            warning_clear(WARN_BATT_TEMP);
        } else if (var_AC2D != 0) {
            var_AC2D--;
        }
    }
}

/* clears the BMS readings and latches */
void batt_vars_clear(void)
{
    bms_hr17 = 0;
    bms_hr18 = 0;
    bms_status = 0;
    bms_alarm_masked = 0;
    bms_alarm = 0;
    soc = 0;
    bms_hr22 = 0;
    bms_hr23 = 0;
    bms_temp_x10 = 0;
    bms_hr25 = 0;
    var_A71D = 0;
    bms_good_cnt = 0;
    batt_low_v_raise = 0;
    soc_low_latch = soc_min;
    batt_full = 0;
    full_soc = 100;
    batt_state_arm = 0;
    pv_curtail = 0;
}

/* every 20 ticks: the battery */
void task2(void)
{
    unsigned int events;
    while (arm_pages_seen != 127) {
        os_wait(0);
    }
    set_batt_mode(0);
    for (;;) {
        events = os_wait(0);
        var_AC2F++;
        if ((var_AC2F >= 15 && battery_type == 1) || (var_AC2F >= 50 && battery_type == 0)) {
            var_AC2F = 0;
            led_set(2);
        }
        if (batt_cal_request != (long)var_AC2C) {
            set_run_mode(0);
            set_batt_mode(0);
            stop_trace |= 1;
        }
        if (batt_cal_request == 1) {
            bms_good_cnt = 5;
        }
        var_AC2C = batt_cal_request;
        if (batt_v > 2000 || var_AC2C == 1) {
            if (batt_ok_cnt < 250) {
                batt_ok_cnt++;
            } else {
                batt_ok = 1;
                if (batt_full == 1 && soc_force_adjust == 0) {
                    if (full_time < 900000) {
                        full_time += 1;
                    }
                    if ((battery_type == 1 && full_soc > soc + 2) || (battery_type == 0 && batt_v < (unsigned int)((unsigned long)batt_high_v_limit * 93 / 100)) || full_time >= 900000) {
                        batt_full = 0;
                    }
                } else {
                    full_time = 0;
                }
                if ((battery_type == 1 && bms_good_cnt >= 5 && (bms_status & 3) > 0) || battery_type == 0 || batt_cal_request == 1) {
                    batt_mode_select();
                }
                pv_curtail = 0;
                if (dcdc_mode == 1 && charge_lv_duty == 766) {
                    charge_i_ref_step();
                } else if (dcdc_mode == 2 && discharge_lv_duty == 766) {
                    discharge_i_ref_step();
                } else {
                    charge_i_ref = 0;
                    discharge_i_ref = 0;
                }
                if (battery_type == 1 && bms_good_cnt >= 5 && (bms_status & 3) == 0 && batt_cal_request == 0) {
                    warning_set(WARN_BMS_STATUS);
                } else {
                    warning_clear(WARN_BMS_STATUS);
                }
                if (battery_type == 1) {
                    if ((batt_mode != 0 && batt_mode <= 4) || charge_active == 1) {
                        if ((bms_alarm & 4)) {
                            batt_full = 1;
                            full_soc = soc;
                            set_batt_mode(0);
                        }
                    } else if (batt_mode == 5 && charge_active == 0 && (bms_alarm & 8)) {
                        soc_low_latch = soc;
                        if (soc_low_latch >= soc_min + 3) {
                            soc_low_latch = soc_min + 3;
                        }
                        if (soc_low_latch <= soc_min) {
                            soc_low_latch = soc_min;
                        }
                        set_batt_mode(0);
                    }
                }
                switch (batt_mode) {
                case 0:
                    batt_mode0_idle();
                    break;
                case 1:
                    batt_mode1_charge();
                    break;
                case 2:
                    batt_mode2_charge();
                    break;
                case 3:
                    batt_mode3_charge();
                    break;
                case 4:
                    batt_mode4_float();
                    break;
                case 5:
                    batt_mode5_discharge();
                    break;
                case 6:
                    batt_mode6_fault();
                    break;
                default:
                    batt_mode6_fault();
                    break;
                }
                batt_warning = (batt_warning & 255) | (bms_alarm_masked << 8);
                batt_over_v_check();
                charger_temp_check();
                batt_temp_check();
            }
        } else {
            batt_ok_cnt = 0;
            batt_warning = 0;
            batt_ok = 0;
            batt_vars_clear();
            if (batt_mode != 7) {
                set_batt_mode(7);
            }
        }
        if (batt_mode == 5) {
            batt_i_calc = (long)batt_capacity * discharge_limit;
        } else {
            if (batt_v <= 4800) {
                batt_i_calc = 1000;
            } else if (batt_v > 4800 && batt_v < 5650) {
                batt_i_calc = (long)batt_capacity * charge_limit;
            }
            if (batt_v >= 5650) {
                batt_i_calc = 1000;
            }
        }
        if (batt_i_calc > 30000) {
            batt_i_calc = 30000;
        }
        batt_i_limit = batt_i_calc;
        batt_i_limit = clamp(0, batt_i_limit, 5000);
        if (batt_cal_request == 0 && battery_type == 1 && ((bms_full_poll == 1 && batt_mode != 0 && batt_mode <= 4) || bms_full_poll == 2) && batt_i_limit > bms_hr25) {
            batt_i_limit = bms_hr25;
        }
        if (batt_mode == 5) {
            discharge_p_max = (long)batt_i_limit * 50 / 10;
            charge_p_max = 25000;
        } else if (batt_mode != 0 && batt_mode <= 4) {
            discharge_p_max = 25000;
            charge_p_max = (long)batt_i_limit * 50 / 10;
        } else {
            discharge_p_max = 25000;
            charge_p_max = 25000;
        }
        if (discharge_p_max > 25000) {
            discharge_p_max = 25000;
        }
        if (charge_p_max > 25000) {
            charge_p_max = 25000;
        }
        if (batt_mode == 1 || (batt_mode == 5 && run_mode != 1)) {
            dcdc_i_max = 190;
        } else {
            dcdc_i_max = 1900;
        }
        if (grid_connected == 0) {
            var_AC3A = discharge_p_max;
        } else {
            var_AC3A = 25000;
        }
        if (inv_state == 2 && grid_connected == 0 && run_mode == 1) {
            if (ups.active == 1) {
                ups_run_time = 0;
                var_A728 = 0;
            } else {
                if (ups_run_time < 25) {
                    ups_run_time++;
                }
                if (var_A728 < 10) {
                    var_A728++;
                }
            }
        } else if (run_mode != 1) {
            ups_run_time = 0;
            var_A728 = 0;
        }
        if (dcdc_p > (20 * var_AC3A) / 10 || (relay_v_rms < 1700 && ups_run_time >= 25 && ups.enable != 1)) {
            if (ups.active != 1) {
                if (var_AC30 < 4) {
                    var_AC30++;
                } else {
                    var_AC30 = 0;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_wait = 2000;
                    overload_trace |= 2;
                }
            }
        } else if (dcdc_p > (15 * var_AC3A) / 10 || eps_p_arm > (15 * var_AC3A) / 10) {
            if (ups.active != 1) {
                if (var_AC28 < 250) {
                    var_AC28++;
                } else {
                    var_AC28 = 0;
                    overload_wait = 1000;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_trace |= 4;
                }
            }
        } else if (dcdc_p > 11 * var_AC3A / 10 || eps_p_arm > 11 * var_AC3A / 10) {
            if (ups.active != 1) {
                if (var_AC29 < 500) {
                    var_AC29++;
                } else {
                    var_AC29 = 0;
                    overload_wait = 500;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_trace |= 8;
                }
            }
        } else {
            var_AC29 = 0;
            var_AC28 = 0;
            var_AC2B = 0;
            if (run_mode == 1) {
                if (var_AC3C < 30000) {
                    var_AC3C += 1;
                } else {
                    overload_cnt = 0;
                }
            } else {
                var_AC3C = 0;
            }
            if (overload_wait != 0) {
                overload_wait--;
            } else if (overload_cnt < 5) {
                fault_clear(FAULT_OVERLOAD);
            }
        }
        os_tcb[2].count = 0;
        os_tcb[2].period = 20;
    }
}
