// cflags: -Ooff
/* batt_task.c: task2: the battery. batt_mode is 0 idle, 1 to 3 charge, 4 float, 5 discharge, 6 fault,
   7 no battery; task2 also sets the current limits and watches for overload. */
#include "globals.h"

extern void warning_set(unsigned int bits);
extern void warning_clear(unsigned int bits);

// ebss-begin
unsigned int last_discharge_active = 0;
unsigned int last_pv_ok = 0;
unsigned int last_batt_power_mode = 0;
unsigned int last_charge_active = 0;
unsigned int batt_unused2;
unsigned int last_run_mode = 0;
unsigned int taper_cnt = 0;
unsigned int charge_step_mode1 = 1;
unsigned int charge_step_mode0 = 1;
int discharge_step = 1;
unsigned int batt_over_v_cnt = 0;
unsigned int batt_v_good_cnt = 0;
unsigned int charger_temp_cnt = 0;
unsigned int batt_temp_cnt = 0;
unsigned int last_cal_state = 0;
unsigned int led_div = 0;
unsigned int batt_ok_cnt = 0;
unsigned int overload_cnt3 = 0;
unsigned int overload_cnt2 = 0;
unsigned int var_AC2B = 0;
unsigned int batt_unused1;
unsigned int overload_cnt1 = 0;
unsigned long charge_hold = 0;
long discharge_p_ref = 0;
unsigned long no_overload_time = 0;
unsigned long batt_i_calc = 0;
unsigned long full_time = 0;
// ebss-end

/* clears dcdc_mode and the DC converter's loops */
void dcdc_off(void)
{
    dcdc_mode = DCDC_OFF;
    dcdc_ctrl_clear();
}

/* the only setter with the BMS alarm rules */
void set_batt_mode(unsigned int mode)
{
    if ((bms_alarm & BMS_ALARM_NO_DISCHARGE) && mode == BATT_DISCHARGE && charge_active != 1) {
        return;
    }
    if ((bms_alarm & BMS_ALARM_NO_CHARGE)) {
        if (mode != BATT_IDLE && mode <= BATT_FLOAT) {
            return;
        }
        if (charge_active == 1 && mode == BATT_DISCHARGE) {
            return;
        } else {
            ;
        }
    }
    if (run_mode != RUN_ON && batt_mode != (long)mode && (pv_ok != 1 || run_enable != 1 || grid_connected != 1 || (hr176 & HR176_NO_WAIT))) {
        connect_restart();
    }
    if (batt_ok == 1) {
        batt_mode = mode;
    } else {
        batt_mode = BATT_ABSENT;
    }
    dcdc_off();
}

/* chooses charge, discharge or idle */
void batt_mode_select(void)
{
    if (fault_any() == 0 && warning_any() == 0) {
        if (batt_cal_request == 1) {
            if (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT) {
                set_batt_mode(BATT_CHARGE_START);
            }
            last_pv_ok = 0;
            last_charge_active = 0;
            last_discharge_active = 0;
            last_batt_power_mode = 0;
            last_run_mode = 0;
        } else {
            if (grid_connected == 0) {
                if (batt_mode == BATT_IDLE || (last_pv_ok != (long)pv_ok && run_mode != RUN_ON)) {
                    if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == BATT_TYPE_LITHIUM && soc >= soc_low_latch + 1) || battery_type == BATT_TYPE_LEAD) && batt_state_arm < 3) {
                        if (batt_mode != BATT_DISCHARGE) {
                            set_batt_mode(BATT_DISCHARGE);
                        }
                    } else if (pv_ok == 1 && batt_full == 0) {
                        if (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT) {
                            set_batt_mode(BATT_CHARGE_START);
                        }
                    } else if (batt_mode != BATT_IDLE) {
                        set_batt_mode(BATT_IDLE);
                    }
                }
            } else if (charge_active == 1) {
                if (batt_mode == BATT_IDLE || last_charge_active != (long)charge_active || last_run_mode != (long)run_mode) {
                    if (batt_full == 0) {
                        if (run_mode == RUN_ON || pv_ok == 1) {
                            if (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT) {
                                set_batt_mode(BATT_CHARGE_START);
                            }
                        } else if (batt_mode != BATT_DISCHARGE) {
                            set_batt_mode(BATT_DISCHARGE);
                        }
                    } else if (batt_mode != BATT_IDLE) {
                        set_batt_mode(BATT_IDLE);
                    }
                }
            } else if (discharge_active == 1) {
                if (batt_mode == BATT_IDLE || last_discharge_active != (long)discharge_active) {
                    if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == BATT_TYPE_LITHIUM && soc >= soc_low_latch + 1) || battery_type == BATT_TYPE_LEAD) && batt_state_arm < 3) {
                        if (batt_mode != BATT_DISCHARGE) {
                            set_batt_mode(BATT_DISCHARGE);
                        }
                    } else if (batt_mode != BATT_IDLE) {
                        set_batt_mode(BATT_IDLE);
                    }
                }
            } else if (pv_ok == 1) {
                if (batt_full == 0) {
                    if (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT) {
                        set_batt_mode(BATT_CHARGE_START);
                    }
                } else if (batt_mode != BATT_IDLE) {
                    set_batt_mode(BATT_IDLE);
                }
            } else if (pv_power_override > 300) {
                if (batt_full == 0) {
                    if (run_mode == RUN_ON) {
                        if (batt_mode == BATT_IDLE || batt_mode > BATT_FLOAT) {
                            set_batt_mode(BATT_CHARGE_START);
                        }
                    } else if (batt_mode != BATT_DISCHARGE) {
                        set_batt_mode(BATT_DISCHARGE);
                    }
                } else if (batt_mode != BATT_IDLE) {
                    set_batt_mode(BATT_IDLE);
                }
            } else if (batt_mode == BATT_IDLE || last_pv_ok != (long)pv_ok || last_charge_active != (long)charge_active || last_discharge_active != (long)discharge_active || last_batt_power_mode != (long)batt_power_mode) {
                if (batt_v >= batt_low_v_limit + batt_low_v_raise && ((battery_type == BATT_TYPE_LITHIUM && soc >= soc_low_latch + 1) || battery_type == BATT_TYPE_LEAD) && batt_state_arm < 3 && batt_power_mode == 1) {
                    if (batt_mode != BATT_DISCHARGE) {
                        set_batt_mode(BATT_DISCHARGE);
                    }
                } else if (batt_mode != BATT_IDLE) {
                    set_batt_mode(BATT_IDLE);
                }
            }
            last_pv_ok = pv_ok;
            last_charge_active = charge_active;
            last_discharge_active = discharge_active;
            last_batt_power_mode = batt_power_mode;
            last_run_mode = run_mode;
        }
    }
}

/* batt_mode 0 */
void batt_mode0_idle(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    dcdc_off();
}

/* batt_mode 1 */
void batt_mode1_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    batt_v_target = batt_high_v_limit;
    charge_hold = 0;
    if (batt_v >= (unsigned int)((unsigned long)batt_high_v_limit * 80 / 100)) {
        batt_mode = BATT_CHARGE_MAIN;
    }
}

/* batt_mode 2 */
void batt_mode2_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    charge_hold = 0;
    if (batt_v >= batt_high_v_limit || (battery_type == BATT_TYPE_LITHIUM && soc == 100)) {
        batt_mode = BATT_CHARGE_END;
        batt_v_target = batt_v + 10;
    }
}

/* batt_mode 3 */
void batt_mode3_charge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    charge_hold += 1;
    if (battery_type == BATT_TYPE_LITHIUM && soc == 100 && charge_hold > 30000) {
        charge_hold = 0;
        batt_full = 1;
        full_soc = soc;
        set_batt_mode(BATT_IDLE);
    }
    if (charge_batt_i > -100) {
        if (charge_i_ref < charge_batt_i - 50) {
            taper_cnt++;
            if (taper_cnt > 15000) {
                taper_cnt = 0;
                charge_hold = 0;
                if (battery_type == BATT_TYPE_LITHIUM) {
                    batt_full = 1;
                    full_soc = soc;
                    set_batt_mode(BATT_IDLE);
                } else {
                    batt_mode = BATT_FLOAT;
                }
            }
        } else {
            taper_cnt = 0;
        }
    } else {
        taper_cnt = 0;
    }
}

/* batt_mode 4 */
void batt_mode4_float(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    charge_hold += 1;
    if (charge_hold > 30000) {
        charge_hold = 0;
        batt_full = 1;
        set_batt_mode(BATT_IDLE);
    }
}

/* batt_mode 5 */
void batt_mode5_discharge(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    if (run_mode == RUN_ON) {
        if (battery_type == BATT_TYPE_LITHIUM && soc <= soc_min) {
            soc_low_latch = soc_min;
            set_batt_mode(BATT_IDLE);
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
            set_batt_mode(BATT_IDLE);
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
        set_batt_mode(BATT_IDLE);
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
        } else if (ct_step_mode1 != CT_STEP_OFF) {
            if (ct_step_mode1 == CT_STEP_NEW) {
                ct_step_mode1 = CT_STEP_USED;
                if (ct_power < 0 || (inv_p_now < 0 && pv_power_override <= 300)) {
                    if (ct_power < -5000) {
                        charge_step_mode1 = 50;
                    } else if (ct_power < -2000) {
                        charge_step_mode1 = 20;
                    } else if (ct_power < -1000) {
                        charge_step_mode1 = 10;
                    } else {
                        charge_step_mode1 = 5;
                    }
                    charge_i_ref += charge_step_mode1;
                    if (charge_i_ref > 0) {
                        charge_i_ref = 0;
                    }
                } else {
                    if (ct_power > 5000) {
                        charge_step_mode1 = 50;
                    } else if (ct_power > 2000) {
                        charge_step_mode1 = 20;
                    } else if (ct_power > 1000) {
                        charge_step_mode1 = 10;
                    } else {
                        charge_step_mode1 = 5;
                    }
                    charge_i_ref -= charge_step_mode1;
                    if (dcdc_i_max < -charge_i_ref) {
                        charge_i_ref = -dcdc_i_max;
                    }
                }
            }
        } else if (batt_power_mode == 0) {
            if (ct_step_mode0 == CT_STEP_NEW) {
                ct_step_mode0 = CT_STEP_USED;
                if (ct_power <= 0) {
                    if (ct_power < -5000) {
                        charge_step_mode0 = 50;
                    } else if (ct_power < -2000) {
                        charge_step_mode0 = 20;
                    } else if (ct_power < -1000) {
                        charge_step_mode0 = 10;
                    } else {
                        charge_step_mode0 = 5;
                    }
                    charge_i_ref += charge_step_mode0;
                    if (charge_i_ref > 0) {
                        charge_i_ref = 0;
                    }
                } else {
                    if (ct_power > 5000) {
                        charge_step_mode0 = 50;
                    } else if (ct_power > 2000) {
                        charge_step_mode0 = 20;
                    } else if (ct_power > 1000) {
                        charge_step_mode0 = 10;
                    } else {
                        charge_step_mode0 = 5;
                    }
                    charge_i_ref -= charge_step_mode0;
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
        if (ct_step_mode1 != CT_STEP_OFF) {
            if (ct_step_mode1 == CT_STEP_NEW) {
                ct_step_mode1 = CT_STEP_USED;
                if (ct_power > 0) {
                    if (ct_power > 5000) {
                        discharge_step = 50;
                    } else if (ct_power > 2000) {
                        discharge_step = 20;
                    } else if (ct_power > 1000) {
                        discharge_step = 10;
                    } else {
                        discharge_step = 5;
                    }
                    if (discharge_i_ref > discharge_step) {
                        discharge_i_ref -= discharge_step;
                    } else {
                        discharge_i_ref = 0;
                    }
                } else {
                    if (ct_power < -5000) {
                        discharge_step = 50;
                    } else if (ct_power < -2000) {
                        discharge_step = 20;
                    } else if (ct_power < -1000) {
                        discharge_step = 10;
                    } else {
                        discharge_step = 5;
                    }
                    discharge_i_ref += discharge_step;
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
    discharge_bus_err = 0;
    discharge_bus_err_last = 0;
    discharge_bus_i = 0;
    discharge_bus_i_rem = 0;
    discharge_bus_i_last = 0;
    discharge_i_err = 0;
    discharge_i_err_last = 0;
    discharge_i_use = 0;
    discharge_duty_out = 0;
    discharge_duty_rem = 0;
    discharge_duty = 0;
    discharge_duty_last = 0;
    discharge_lv_duty = 0;
}

/* zeroes the charge loops */
void charge_ctrl_clear(void)
{
    charge_v_err = 0;
    charge_v_err_last = 0;
    charge_batt_i = 0;
    charge_batt_i_rem = 0;
    charge_batt_i_last = 0;
    charge_i_err = 0;
    charge_i_err_last = 0;
    charge_i_use = 0;
    charge_duty_out = 0;
    charge_duty_rem = 0;
    charge_duty = 0;
    charge_duty_last = 0;
    charge_lv_duty = 0;
    charge_bus_err = 0;
    charge_bus_err_last = 0;
    charge_bus_i = 0;
    charge_bus_i_rem = 0;
    charge_bus_i_last = 0;
    if (dcdc_mode != DCDC_DISCHARGE) {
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
    dcdc_mode = DCDC_CHARGE;
}

/* dcdc_mode 2 */
void dcdc_start_discharge(void)
{
    dcdc_ctrl_clear();
    dcdc_mode = DCDC_DISCHARGE;
}

/* warning bit 1 */
void batt_over_v_check(void)
{
    if (batt_v > batt_high_v_set) {
        batt_over_v_cnt++;
        if (batt_over_v_cnt == 3) {
            warning_set(WARN_BATT_V);
            batt_over_v_cnt = 0;
        }
    } else {
        batt_over_v_cnt = 0;
    }
    if (batt_high_v_set > batt_v + 100) {
        batt_v_good_cnt++;
        if (batt_v_good_cnt == 250) {
            warning_clear(WARN_BATT_V);
            batt_v_good_cnt = 0;
        }
    } else {
        batt_v_good_cnt = 0;
    }
}

/* warning bit 7 */
void charger_temp_check(void)
{
    if (charger_temp > 800) {
        if (charger_temp_cnt >= 20) {
            warning_set(WARN_CHARGER_TEMP);
        } else if (charger_temp_cnt < 20) {
            charger_temp_cnt++;
        }
    } else if (charger_temp + 50 < 800) {
        if (charger_temp_cnt == 0) {
            warning_clear(WARN_CHARGER_TEMP);
        } else if (charger_temp_cnt != 0) {
            charger_temp_cnt--;
        }
    }
}

/* warning bit 6; the limit is 5.0 C higher for lithium */
void batt_temp_check(void)
{
    if ((module_h & MODH_NO_BATT_TEMP)) {
        warning_clear(WARN_BATT_TEMP);
    } else if (batt_temp > battery_type * 50 + 500) {
        if (batt_temp_cnt >= 20) {
            warning_set(WARN_BATT_TEMP);
        } else if (batt_temp_cnt < 20) {
            batt_temp_cnt++;
        }
    } else if (batt_temp + 30 < (int)((unsigned int)battery_type * 50 + 500)) {
        if (batt_temp_cnt == 0) {
            warning_clear(WARN_BATT_TEMP);
        } else if (batt_temp_cnt != 0) {
            batt_temp_cnt--;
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
    while (arm_pages_seen != ARM_PAGES_ALL) {
        os_wait(0);
    }
    set_batt_mode(BATT_IDLE);
    for (;;) {
        events = os_wait(0);
        led_div++;
        if ((led_div >= 15 && battery_type == BATT_TYPE_LITHIUM) || (led_div >= 50 && battery_type == BATT_TYPE_LEAD)) {
            led_div = 0;
            led_set(PIN_TOGGLE);
        }
        if (batt_cal_request != (long)last_cal_state) {
            set_run_mode(RUN_WAIT);
            set_batt_mode(BATT_IDLE);
            stop_trace |= STOP_CAL_CHANGE;
        }
        if (batt_cal_request == 1) {
            bms_good_cnt = 5;
        }
        last_cal_state = batt_cal_request;
        if (batt_v > 2000 || last_cal_state == 1) {
            if (batt_ok_cnt < 250) {
                batt_ok_cnt++;
            } else {
                batt_ok = 1;
                if (batt_full == 1 && soc_force_adjust == 0) {
                    if (full_time < 900000) {
                        full_time += 1;
                    }
                    if ((battery_type == BATT_TYPE_LITHIUM && full_soc > soc + 2) || (battery_type == BATT_TYPE_LEAD && batt_v < (unsigned int)((unsigned long)batt_high_v_limit * 93 / 100)) || full_time >= 900000) {
                        batt_full = 0;
                    }
                } else {
                    full_time = 0;
                }
                if ((battery_type == BATT_TYPE_LITHIUM && bms_good_cnt >= 5 && (bms_status & BMS_STATUS_LOW2) > 0) || battery_type == BATT_TYPE_LEAD || batt_cal_request == 1) {
                    batt_mode_select();
                }
                pv_curtail = 0;
                if (dcdc_mode == DCDC_CHARGE && charge_lv_duty == LV_DUTY_FULL) {
                    charge_i_ref_step();
                } else if (dcdc_mode == DCDC_DISCHARGE && discharge_lv_duty == LV_DUTY_FULL) {
                    discharge_i_ref_step();
                } else {
                    charge_i_ref = 0;
                    discharge_i_ref = 0;
                }
                if (battery_type == BATT_TYPE_LITHIUM && bms_good_cnt >= 5 && (bms_status & BMS_STATUS_LOW2) == 0 && batt_cal_request == 0) {
                    warning_set(WARN_BMS_STATUS);
                } else {
                    warning_clear(WARN_BMS_STATUS);
                }
                if (battery_type == BATT_TYPE_LITHIUM) {
                    if ((batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) || charge_active == 1) {
                        if ((bms_alarm & BMS_ALARM_NO_CHARGE)) {
                            batt_full = 1;
                            full_soc = soc;
                            set_batt_mode(BATT_IDLE);
                        }
                    } else if (batt_mode == BATT_DISCHARGE && charge_active == 0 && (bms_alarm & BMS_ALARM_NO_DISCHARGE)) {
                        soc_low_latch = soc;
                        if (soc_low_latch >= soc_min + 3) {
                            soc_low_latch = soc_min + 3;
                        }
                        if (soc_low_latch <= soc_min) {
                            soc_low_latch = soc_min;
                        }
                        set_batt_mode(BATT_IDLE);
                    }
                }
                switch (batt_mode) {
                case BATT_IDLE:
                    batt_mode0_idle();
                    break;
                case BATT_CHARGE_START:
                    batt_mode1_charge();
                    break;
                case BATT_CHARGE_MAIN:
                    batt_mode2_charge();
                    break;
                case BATT_CHARGE_END:
                    batt_mode3_charge();
                    break;
                case BATT_FLOAT:
                    batt_mode4_float();
                    break;
                case BATT_DISCHARGE:
                    batt_mode5_discharge();
                    break;
                case BATT_STOPPED:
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
            if (batt_mode != BATT_ABSENT) {
                set_batt_mode(BATT_ABSENT);
            }
        }
        if (batt_mode == BATT_DISCHARGE) {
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
        if (batt_cal_request == 0 && battery_type == BATT_TYPE_LITHIUM && ((bms_full_poll == BMS_POLL_FULL && batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) || bms_full_poll == BMS_POLL_SPLIT) && batt_i_limit > bms_hr25) {
            batt_i_limit = bms_hr25;
        }
        if (batt_mode == BATT_DISCHARGE) {
            discharge_p_max = (long)batt_i_limit * 50 / 10;
            charge_p_max = 25000;
        } else if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT) {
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
        if (batt_mode == BATT_CHARGE_START || (batt_mode == BATT_DISCHARGE && run_mode != RUN_ON)) {
            dcdc_i_max = 190;
        } else {
            dcdc_i_max = 1900;
        }
        if (grid_connected == 0) {
            discharge_p_ref = discharge_p_max;
        } else {
            discharge_p_ref = 25000;
        }
        if (inv_state == INV_EPS && grid_connected == 0 && run_mode == RUN_ON) {
            if (ups.active == 1) {
                ups_run_time = 0;
                ups_run_time2 = 0;
            } else {
                if (ups_run_time < 25) {
                    ups_run_time++;
                }
                if (ups_run_time2 < 10) {
                    ups_run_time2++;
                }
            }
        } else if (run_mode != RUN_ON) {
            ups_run_time = 0;
            ups_run_time2 = 0;
        }
        if (dcdc_p > (20 * discharge_p_ref) / 10 || (relay_v_rms < 1700 && ups_run_time >= 25 && ups.enable != 1)) {
            if (ups.active != 1) {
                if (overload_cnt1 < 4) {
                    overload_cnt1++;
                } else {
                    overload_cnt1 = 0;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_wait = 2000;
                    overload_trace |= OVL_200;
                }
            }
        } else if (dcdc_p > (15 * discharge_p_ref) / 10 || eps_p_arm > (15 * discharge_p_ref) / 10) {
            if (ups.active != 1) {
                if (overload_cnt2 < 250) {
                    overload_cnt2++;
                } else {
                    overload_cnt2 = 0;
                    overload_wait = 1000;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_trace |= OVL_150;
                }
            }
        } else if (dcdc_p > 11 * discharge_p_ref / 10 || eps_p_arm > 11 * discharge_p_ref / 10) {
            if (ups.active != 1) {
                if (overload_cnt3 < 500) {
                    overload_cnt3++;
                } else {
                    overload_cnt3 = 0;
                    overload_wait = 500;
                    if (fault_test(FAULT_OVERLOAD) == 0 && overload_cnt < 5) {
                        overload_cnt++;
                    }
                    fault_set(FAULT_OVERLOAD);
                    overload_trace |= OVL_110;
                }
            }
        } else {
            overload_cnt3 = 0;
            overload_cnt2 = 0;
            var_AC2B = 0;
            if (run_mode == RUN_ON) {
                if (no_overload_time < 30000) {
                    no_overload_time += 1;
                } else {
                    overload_cnt = 0;
                }
            } else {
                no_overload_time = 0;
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
