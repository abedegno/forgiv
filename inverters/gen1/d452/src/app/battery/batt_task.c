// cflags: -Ooff
/* batt_task.c: task2: the battery. The modes are in battery.h. task2 also sets the current limits and
   watches for overload. */
#include "globals.h"

/* match: these callers take an unsigned int; util.c defines both with a long */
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

/* Turns the battery converter off: clears dcdc_mode, and its loops through dcdc_ctrl_clear. */
void dcdc_off(void)
{
    dcdc_mode = DCDC_OFF;
    dcdc_ctrl_clear();
}

/* Changes batt_mode and turns the converter off, so that the new mode starts from zero. A BMS alarm
   refuses a mode: BMS_ALARM_NO_DISCHARGE the discharge (not in a forced charge),
   BMS_ALARM_NO_CHARGE the charge modes and, in a forced charge, the discharge. The call then
   changes nothing. Without a battery the mode becomes BATT_ABSENT. While the inverter does not run,
   a change also restarts the connection countdown, unless PV on grid is ready and HR176_RESTART_WAIT is
   clear. The charge steps and ups_transfer write batt_mode directly. */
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
    if (run_mode != RUN_ON && batt_mode != (long)mode && (pv_ok != 1 || run_enable != 1 || grid_connected != 1 || (hr176 & HR176_RESTART_WAIT))) {
        connect_restart();
    }
    if (batt_ok == 1) {
        batt_mode = mode;
    } else {
        batt_mode = BATT_ABSENT;
    }
    dcdc_off();
}

/* Chooses charge, discharge or idle, only without a fault or a warning. In this order: calibration
   (charge), off grid (discharge if the battery has enough, else charge from PV), charge_active,
   discharge_active, PV present, pv_power_override above 300, and last batt_power_mode 1
   (discharge). "Enough" is a voltage above the low limit plus batt_low_v_raise and, for lithium, a
   state of charge above soc_low_latch. */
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

/* BATT_IDLE: keeps the converter off; a warning moves to BATT_STOPPED. */
void batt_mode0_idle(void)
{
    if (warning_any() != 0) {
        set_batt_mode(BATT_STOPPED);
    } else if (fault_any() != 0) {
        set_batt_mode(BATT_IDLE);
    }
    dcdc_off();
}

/* BATT_CHARGE_START: sets the voltage target; at 80 % of the charge voltage goes to
   BATT_CHARGE_MAIN. */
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

/* BATT_CHARGE_MAIN: at the charge voltage, or at 100 % for lithium, goes to BATT_CHARGE_END and
   sets the target 0.10 V above the voltage of that moment. */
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

/* BATT_CHARGE_END: lithium is full after 30000 passes (10 minutes) at 100 %. The charge also ends
   after 15000 passes (5 minutes) in which the voltage loop asks for less than 100 counts (about 1 A
   at the converter's high side) and at least 50 less than charge_i_ref: lithium is then full,
   lead-acid goes to BATT_FLOAT. */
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

/* BATT_FLOAT: full after 30000 passes, 10 minutes. */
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

/* BATT_DISCHARGE: while running, stops at soc_min (lithium) or below batt_low_v_limit. A stop by
   voltage makes the next discharge harder: soc_low_latch becomes the state of charge, kept between
   soc_min and soc_min + 3, and batt_low_v_raise grows by 1.00 V, up to 3.00 V. */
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

/* BATT_STOPPED, and any unknown mode: converter off until every warning is gone, then BATT_IDLE. */
void batt_mode6_fault(void)
{
    if (warning_any() == 0) {
        set_batt_mode(BATT_IDLE);
    }
    dcdc_off();
}

/* Moves charge_i_ref one step, every 20 ms while charging. It is negative, in ADC counts of about
   0.01 A on the high side of the converter:
   - back by 5 when the inverter takes more from the grid than power_limit,
   - 1 further towards dcdc_i_max in a forced charge or a calibration on grid,
   - otherwise one step for each new meter reading, 5, 10, 20 or 50 by the size of ct_power (limits
     100, 200 and 500 W): towards more charge on export, towards less on import. With CT_STEP_OFF
     and batt_power_mode 1 it moves by 1.
   At charge_p_max or batt_i_limit it goes back by 1; off grid it then asks the PV trackers to hold
   back (pv_curtail). */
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

/* Moves discharge_i_ref one step, every 20 ms while discharging, in the same counts: back by 5
   within 150 W of power_limit; one step of 5, 10, 20 or 50 for each new meter reading, up on import
   (ct_power negative) and down on export; back by 1 at discharge_p_max or batt_i_limit. Off grid it
   is dcdc_i_max: the bus voltage loop in control_isr then chooses the current. */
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

/* Zeroes the discharge loops of control_isr. */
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

/* Zeroes the charge loops of control_isr, and the high-side precharge unless discharging. */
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

/* Zeroes both directions and both current references, and asks control_isr for a reset
   (dcdc_reset). */
void dcdc_ctrl_clear(void)
{
    charge_i_ref = 0;
    discharge_i_ref = 0;
    dcdc_reset = 1;
    dcdc_running = 0;
    discharge_ctrl_clear();
    charge_ctrl_clear();
}

/* Clears the loops and starts the converter in the charge direction. */
void dcdc_start_charge(void)
{
    dcdc_ctrl_clear();
    dcdc_mode = DCDC_CHARGE;
}

/* Clears the loops and starts the converter in the discharge direction. */
void dcdc_start_discharge(void)
{
    dcdc_ctrl_clear();
    dcdc_mode = DCDC_DISCHARGE;
}

/* WARN_BATT_V after 3 passes above batt_high_v_set; cleared after 250 passes (5 s) more than 1.00 V
   below it. batt_high_v_set is the limit before the 5 % that soc_force_adjust adds. */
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

/* WARN_CHARGER_TEMP after 20 passes above 80.0 C, cleared after 20 below 75.0 C. */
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

/* WARN_BATT_TEMP after 20 passes above 50.0 C (lithium 55.0 C), cleared after 20 more than 3.0 C
   below that. MODH_NO_BATT_TEMP switches it off. */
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

/* Forgets the BMS readings, the full and empty latches and the voltage raise. */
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

/* Every 20 ms: the battery. batt_ok after 250 passes (5 s) above 20.00 V. Then the mode and its
   function, the current reference step, the warnings, the limits and the overload test.
   - batt_i_limit is batt_capacity times discharge_limit or charge_limit, at most 50.00 A; outside
     discharge it is 10.00 A up to 48.00 V and from 56.50 V. bms_hr25 lowers it only for lithium
     with bms_full_poll 1 (charge) or 2 (both).
   - FAULT_OVERLOAD above 200 % for 5 passes, 150 % for 250 or 110 % for 500; it holds for 40, 20 or
     10 s. The fifth overload stays: only 10 minutes of running without one clear the count. */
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
