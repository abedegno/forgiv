// clang-format off
/* at: crc32_table_init 0x08020720, crc32_update 0x0802075E, fault_lowest_bit 0x08020786, energy_accumulate 0x080207AC, max3_u32 0x08020CEA, sched_charge_slots_eval 0x08021052, sched_discharge_slots_eval 0x08021156, batt_night_recovery_charge 0x08021480, status_outputs_update 0x0802167E, scheduler_periodic_update 0x08021730, sched_charge_discharge_eval 0x08021960, batt_auto_judge_type 0x08021A3C, batt_line_resistance_check 0x08021AA8, task_schedule 0x08021B76 */
/* at: energy_day_changed 0x20000108, rtc_ready 0x20000109, energy_save_ticks 0x20000110, sched_charge_hhmm 0x20000128, sched_discharge_hhmm 0x2000012A, discharge_slot_1_active 0x2000012C, discharge_slot_2_active 0x2000012D, sched_export_hhmm 0x2000012E, export_slot_1_active 0x20000130, export_slot_2_active 0x20000131, night_charge_active 0x20000133, night_charge_qual 0x2000013A, fault_recovery_ticks 0x2000013E, dsp_command_hold_ticks 0x2000013F, periodic_save_ticks 0x20000140, rtc_write_wait_ticks 0x20000142, usb_reset_wait_ticks 0x20000143, rtc_poll_phase 0x20000144, status_output_start_ticks 0x20000145, rtc_init_retries 0x20000149, bms_update_start_ticks 0x2000014A, bms_hr3_request_ticks 0x2000014C, eeprom_load_ok 0x200001F5, save_req_pending 0x200001F6, rtc_init_finished 0x200001F8, inv_run_mode 0x200001FC, dsp_ignored_mode_byte 0x200001FE, p_apparent_dsp 0x2000020C, pv1_voltage 0x2000022C, pv2_voltage 0x2000022E, pv1_power 0x20000238, pv2_power 0x2000023C, fault_code 0x2000028A, eeprom_dirty 0x200002AC, p_inverter_dsp 0x200002B8, p_reactive_dsp 0x200002C8, fault_recover_window 0x200002D4, eeprom_busy 0x200002D8, eeprom_busy_2 0x200002D9, load_power_estimate 0x20000304, usb_reset_state 0x20000308, sys_mode 0x2000031A, charge_status 0x2000031D, charge_active 0x20000320, discharge_active 0x20000321, batt_voltage 0x20000324, p_battery_dsp 0x20000328, batt_soc 0x2000032A, batt_soc_dsp 0x2000032B, usb_device_inserted 0x20000336, usb_start_delay 0x2000034E, usb_class_code 0x20000352, rtc_set_pending 0x20000354, usb_cdc_timer 0x20000358, dcdc_running_dsp 0x20000420, dsp_flash_mode 0x2000042A, bms_relay_request 0x2000042F, bms_hr3_request 0x20000431, bms_present 0x20000434, battery_power_mode_now 0x2000043B, discharge_min_soc_now 0x20000438, crc32_table 0x20000A0C, cfg_settings 0x20001A02, energy_totals 0x20001AE3, task_tbl 0x20006488 */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* scheduler.c: task_schedule, the 500 ms task: the clock, the charge and discharge decisions
   the ARM sends to the DSP (time slots, the charge target, the calibration, the night recovery
   charge, eco discharge), the three-phase balance limit, the battery mode, the energy counters and
   the panel indicators. Also the rest of the CRC-32 code and the integer helpers.

   Entry points: task_schedule (task 5); crc32_update (bms_fw_update_process); fault_lowest_bit
   (fault_code_update). Dead: crc32_table_init (so crc32_table stays all zero),
   batt_line_resistance_check.
   Data: its .data holds many of the shared application globals; the scheduler state
   night_charge_*, the times and flags of the slot code (sched_*_hhmm, *_slot_*_active) and the
   pass counters (*_ticks).
   Neighbours: comm/crc32_helpers.c before, usb/usb_bsp.c after; it writes charge_active,
   discharge_active and battery_power_mode_now, which comm/dsp_link.c sends to the DSP (page
   0), and phase_power_limit (page 0 too).

   Rules of the slot code: times are HHMM (hour x 100 + minute) compared with the RTC; a slot is
   active from its start to its end minute inclusive; start > end wraps past midnight. A slot with
   start == end is active for that one minute, so one left at 00:00 to 00:00 is active at 00:00
   while its enable (HR96 or HR59) is set. There is one charge slot
   (HR94/95) with a target SOC (HR116, used while HR20 is 1) and there are two discharge slots
   (HR56/57, HR44/45) without one. A charge always wins over a discharge.

   name: descriptive (map/filenames.tsv). See crc32_helpers.c for why the two parts stay apart. */
#include "../../include/firmware_types.h"
#include "../../include/stdperiph_types.h"
#include "../../include/battery.h"
#include "../../include/board.h"
#include "../../include/dsp_link.h"
#include "../../include/eeprom.h"
#include "../../include/energy.h"
#include "../../include/faults.h"
#include "../../include/measure.h"
#include "../../include/meter.h"
#include "../../include/modbus.h"
#include "../../include/rtc.h"
#include "../../include/schedule.h"
#include "../../include/settings.h"
#include "../../include/stdperiph.h"
#include "../../include/sys.h"
#include "../../include/tasks.h"
#include "../../include/usb.h"

/* Dead. Would build the 256-entry reflected CRC-32 table at crc32_table from a polynomial. With
   no caller the table stays zero, so crc32_update does not compute a CRC (a316/docs/findings.md).
   */
void crc32_table_init(int polynomial) {
    int table_index;
    int remainder;
    int bit_index;

    polynomial = bit_reflect(polynomial, 0x20);
    for (table_index = 0; table_index <= 0xff; table_index++) {
        remainder = table_index;
        for (bit_index = 0; bit_index < 8; bit_index++) {
            if ((remainder & 1) != 0) {
                remainder = polynomial ^ (uint)remainder >> 1;
            } else {
                remainder = (uint)remainder >> 1;
            }
        }
        crc32_table[table_index] = remainder;
    }
}

/* Table-driven CRC-32 update over length bytes. With crc32_table all zero (see crc32_table_init)
   every step is crc >> 8, so after four bytes the value is 0 whatever the data. */
void crc32_update(uint *crc, byte *data, int length) {
    uint index = 0;

    for (index = 0; (int)index < length; index = index + 1 & 0xffff) {
        *crc = crc32_table[(byte)(*data++ ^ (byte)*crc)] ^ *crc >> 8;
    }
    return;
}

/* The number (1-32) of the lowest set bit of the fault flags, 0 when none is set. */
int fault_lowest_bit(int flags) {
    uchar bit_number;
    int bit_mask;

    if (flags == 0) {
        return 0;
    }
    bit_number = 1;
    bit_mask = 1;
    while (bit_number <= 0x20) {
        if ((flags & bit_mask) != 0) {
            return bit_number;
        }
        bit_number++;
        bit_mask = bit_mask << 1;
    }
    return 0;
}

/* Every 500 ms: integrates the powers into the energy counters of block 4. Each accumulator gets
   power / 2 per call and every 3,600,000 in it moves one unit into the day and total counters
   (0.1 kWh with powers in 0.1 W, inference). At a new RTC date the day counters are cleared and
   each meter's readings become the day's start values.
   - grid import and export from ct_power (the CT power, or meter 1's while it answers) at all times;
   - in run mode 1 (or while the DSP says its battery converter runs, dcdc_running_dsp): PV1 and
     PV2 at 96 % of the DSP's PV power, the
     inverter in and out, battery charge and discharge (from the DSP's battery power in W x 10,
     positive = discharge), p_reactive_dsp and load_power_estimate, and the work time;
   - block 4 is saved every 43200 calls (6 h) while running and when the inverter stops after
     running more than 60 s; a new day only marks it dirty, so the next periodic save writes it.
   Day counters stop at 32700 (PV and reactive at 65530). */
void energy_accumulate() {

    if (energy_totals.last_day != rtc_time.date) {
        energy_new_day = 1;
        energy_new_day_2 = 0;
        energy_totals.last_day = rtc_time.date;
        energy_totals.inv_out_day = 0;
        energy_totals.inv_in_day = 0;
        energy_totals.reactive_day = 0;
        energy_totals.pv1_day = 0;
        energy_totals.pv2_day = 0;
        energy_totals.batt_charge_day = 0;
        energy_totals.batt_discharge_day = 0;
        energy_totals.grid_out_day = 0;
        energy_totals.grid_in_day = 0;
        energy_totals.load_day = 0;
        energy_totals.meter2_import_start = meter2_e_import;
        energy_totals.meter2_export_start = meter2_e_export;
        energy_totals.meter1_import_start = meter1_e_import;
        energy_totals.meter1_export_start = meter1_e_export;
        energy_day_changed[0] = 1;
    }
    if (ct_power >= 0) {
        energy_totals.grid_out_acc = energy_totals.grid_out_acc + ct_power / 2;
        if (energy_totals.grid_out_acc >= ENERGY_UNIT) {
            energy_totals.grid_out_day = energy_totals.grid_out_day + 1;
            if (energy_totals.grid_out_day >= 0x7fbc)
                energy_totals.grid_out_day = 0x7fbc;
            energy_totals.grid_out_total = energy_totals.grid_out_total + 1;
            energy_totals.grid_out_acc = energy_totals.grid_out_acc - ENERGY_UNIT;
        }
    } else {
        energy_totals.grid_in_acc = energy_totals.grid_in_acc + ct_power / 2;
        if (energy_totals.grid_in_acc <= -ENERGY_UNIT) {
            energy_totals.grid_in_day = energy_totals.grid_in_day + 1;
            if (energy_totals.grid_in_day >= 0x7fbc)
                energy_totals.grid_in_day = 0x7fbc;
            energy_totals.grid_in_total = energy_totals.grid_in_total + 1;
            energy_totals.grid_in_acc = energy_totals.grid_in_acc + ENERGY_UNIT;
        }
    }
    if (inv_run_mode == RUN_NORMAL || dcdc_running_dsp[0] == 1) {
        energy_save_ticks = energy_save_ticks + 1;
        if (energy_save_ticks > 43200) {
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            save_req_pending = 1;
            energy_save_ticks = 0;
        }
        if (energy_day_changed[0] == 1) {
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            energy_day_changed[0] = 0;
        }
        energy_totals.pv1_acc = (uint)pv1_power * 96 / 200 + energy_totals.pv1_acc;
        if (energy_totals.pv1_acc >= ENERGY_UNIT) {
            energy_totals.pv1_day = energy_totals.pv1_day + 1;
            if (energy_totals.pv1_day >= 0xfffa)
                energy_totals.pv1_day = 0xfffa;
            energy_totals.pv1_total = energy_totals.pv1_total + 1;
            energy_totals.pv_total = energy_totals.pv_total + 1;
            energy_totals.pv1_acc = energy_totals.pv1_acc - ENERGY_UNIT;
        }
        energy_totals.pv2_acc = (uint)pv2_power * 96 / 200 + energy_totals.pv2_acc;
        if (energy_totals.pv2_acc >= ENERGY_UNIT) {
            energy_totals.pv2_day = energy_totals.pv2_day + 1;
            if (energy_totals.pv2_day >= 0xfffa)
                energy_totals.pv2_day = 0xfffa;
            energy_totals.pv2_total = energy_totals.pv2_total + 1;
            energy_totals.pv_total = energy_totals.pv_total + 1;
            energy_totals.pv2_acc = energy_totals.pv2_acc - ENERGY_UNIT;
        }
        energy_totals.reactive_acc = energy_totals.reactive_acc + p_reactive_dsp / 2;
        if (energy_totals.reactive_acc >= ENERGY_UNIT) {
            energy_totals.reactive_day = energy_totals.reactive_day + 1;
            if (energy_totals.reactive_day >= 0xfffa)
                energy_totals.reactive_day = 0xfffa;
            energy_totals.reactive_total = energy_totals.reactive_total + 1;
            energy_totals.reactive_acc = energy_totals.reactive_acc - ENERGY_UNIT;
        }
        if (p_inverter_dsp >= 0) {
            energy_totals.inv_out_acc = energy_totals.inv_out_acc + p_inverter_dsp / 2;
            if (energy_totals.inv_out_acc >= ENERGY_UNIT) {
                energy_totals.inv_out_day = energy_totals.inv_out_day + 1;
                if (energy_totals.inv_out_day >= 0x7fbc)
                    energy_totals.inv_out_day = 0x7fbc;
                energy_totals.inv_out_total = energy_totals.inv_out_total + 1;
                energy_totals.inv_out_acc = energy_totals.inv_out_acc - ENERGY_UNIT;
            }
        } else {
            energy_totals.inv_in_acc = energy_totals.inv_in_acc + p_inverter_dsp / 2;
            if (energy_totals.inv_in_acc <= -ENERGY_UNIT) {
                energy_totals.inv_in_day = energy_totals.inv_in_day + 1;
                if (energy_totals.inv_in_day >= 0x7fbc)
                    energy_totals.inv_in_day = 0x7fbc;
                energy_totals.inv_in_total = energy_totals.inv_in_total + 1;
                energy_totals.inv_in_acc = energy_totals.inv_in_acc + ENERGY_UNIT;
            }
        }
        if (p_battery_dsp >= 0) {
            energy_totals.batt_discharge_acc =
                energy_totals.batt_discharge_acc + p_battery_dsp * 10 / 2;
            if (energy_totals.batt_discharge_acc >= ENERGY_UNIT) {
                energy_totals.batt_discharge_day = energy_totals.batt_discharge_day + 1;
                if (energy_totals.batt_discharge_day >= 0x7fbc)
                    energy_totals.batt_discharge_day = 0x7fbc;
                energy_totals.batt_discharge_total = energy_totals.batt_discharge_total + 1;
                energy_totals.batt_discharge_acc = energy_totals.batt_discharge_acc - ENERGY_UNIT;
            }
        } else {
            energy_totals.batt_charge_acc = energy_totals.batt_charge_acc + p_battery_dsp * 10 / 2;
            if (energy_totals.batt_charge_acc <= -ENERGY_UNIT) {
                energy_totals.batt_charge_day = energy_totals.batt_charge_day + 1;
                if (energy_totals.batt_charge_day >= 0x7fbc)
                    energy_totals.batt_charge_day = 0x7fbc;
                energy_totals.batt_charge_total = energy_totals.batt_charge_total + 1;
                energy_totals.batt_charge_acc = energy_totals.batt_charge_acc + ENERGY_UNIT;
            }
        }
        energy_totals.load_acc = energy_totals.load_acc + load_power_estimate / 2;
        if (energy_totals.load_acc >= ENERGY_UNIT) {
            energy_totals.load_day = energy_totals.load_day + 1;
            if (energy_totals.load_day >= 0x7fbc)
                energy_totals.load_day = 0x7fbc;
            energy_totals.load_total = energy_totals.load_total + 1;
            energy_totals.load_acc = energy_totals.load_acc - ENERGY_UNIT;
        }
        energy_totals.work_time = energy_totals.work_time + 1;
    } else {
        p_inverter_dsp = 0;
        p_apparent_dsp = 0;
        if (energy_save_ticks > 120) {
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            save_req_pending = 1;
        }
        energy_save_ticks = 0;
    }
}

/* The largest of three values. The callers' second and third are cut to 16 bits, so a power of
   65536 or more (6.5 kW) compares wrongly in phase_balance_limit. */
uint max3_u32(uint first, ushort second, ushort third) {

    if (first >= second && first >= third) {
        return first;
    }
    if (second >= first && second >= third) {
        return second;
    }
    return third;
}

/* Limits this inverter's output so that three inverters on three phases stay in balance. Only with
   grid code 7 and HR168 = 1, 2 or 3 (the phase this one is on); otherwise the limit is 100 %.
   phase_power_limit goes to the DSP on page 0.

   The other two inverters' powers arrive as writes of HR169-171 (modbus_fc06_write_reg). Once all
   three are in, or after 2400 passes (20 min) without a full set, it takes the largest difference
   between two phases. Above 43000 (4.3 kW) the limit becomes the
   present output as a percentage of HR4/HR5, less 2 when this phase is the highest; at or below
   it the limit goes up by 2 to 100. On phase 1 it sets phase_poll_due every 20 passes; nothing in
   this image reads that flag. */
void phase_balance_limit() {
    uint worst = 0;

    if (cfg_settings.balance_phase == 0 || grid_country != 7) {
        phase_power_limit = 100;
        return;
    }
    if (cfg_settings.balance_phase == 1) {
        phase_balance_ticks = phase_balance_ticks + 1;
        if (phase_balance_ticks == 20) {
            phase_balance_ticks = 0;
            phase_poll_due = 1;
        }
    }
    if (phase_data_age_ticks < 2400) {
        phase_data_age_ticks = phase_data_age_ticks + 1;
    }
    if (phase_data_age_ticks >= 2400) {
        phase_data_age_ticks = 2400;
    }
    if (phase_rx_count == 4 || phase_data_age_ticks == 2400) {
        if (cfg_settings.balance_phase == 1) {
            phase1_power = p_apparent_dsp;
            phase1_fault = fault_code;
        } else if (cfg_settings.balance_phase == 2) {
            phase2_power = p_apparent_dsp;
            phase2_fault = fault_code;
        } else if (cfg_settings.balance_phase == 3) {
            phase3_power = p_apparent_dsp;
            phase3_fault = fault_code;
        }
        if (cfg_settings.balance_phase > 0) {
            if (abs(phase1_power - phase2_power) > worst) {
                worst = abs(phase1_power - phase2_power);
            }
            if (abs(phase1_power - phase3_power) > worst) {
                worst = abs(phase1_power - phase3_power);
            }
            if (abs(phase2_power - phase3_power) > worst) {
                worst = abs(phase2_power - phase3_power);
            }
            if (worst > 43000) {
                phase_balance_ticks = 16;
                phase_power_limit = p_inverter_dsp * 100 / rated_power_dsp;
                if (max3_u32(phase1_power, phase2_power, phase3_power) <= p_apparent_dsp) {
                    if (phase_power_limit > 1) {
                        phase_power_limit = phase_power_limit - 2;
                    }
                }
            } else {
                phase_balance_ticks = 16;
                phase_power_limit = phase_power_limit + 2;
            }
            if (phase_power_limit > 100) {
                phase_power_limit = 100;
            }
        }
        phase1_fault = 0;
        phase2_fault = 0;
        phase3_fault = 0;
        phase_data_age_ticks = 0;
        phase_rx_count = 0;
    }
}

/* Two reasons to charge outside the slots, one of which works:
   - lithium at SOC 0 for 120 passes (60 s) with no calibration: soc_zero_charge turns charge_active
     on, until SOC is 5 or more;
   - HR20 = 1, SOC below HR116 and HR27 = 1 between 01:00 and 05:59 for 120 passes:
     night_window_charge becomes 1, but nothing reads it. */
void charge_target_window_eval() {
    charge_target_hhmm = rtc_time.min + rtc_time.hour * 100;
    if (cfg_settings.battery_type == BATT_BMS && cfg_settings.soc_force_adjust == CALIB_OFF) {
        if (batt_soc_dsp == 0) {
            soc_zero_ticks = soc_zero_ticks + 1;
            if (soc_zero_ticks >= 120) {
                soc_zero_ticks = 120;
                soc_zero_charge = 1;
            }
        }
        if (batt_soc_dsp >= 5) {
            soc_zero_charge = 0;
            soc_zero_ticks = 0;
        }
    }
    if (cfg_settings.enable_charge_target == 1 && cfg_settings.charge_target_soc > batt_soc_dsp &&
        cfg_settings.battery_power_mode == 1) {
        if (charge_target_hhmm >= 100 && charge_target_hhmm < 600) {
            night_window_ticks = night_window_ticks + 1;
            if (night_window_ticks >= 120) {
                night_window_charge = 1;
                night_window_ticks = 120;
            }
        } else {
            night_window_charge = 0;
            night_window_ticks = 0;
            night_window_unused = 0;
        }
    } else {
        night_window_ticks = 0;
        night_window_charge = 0;
        night_window_unused = 0;
    }
    charge_active = charge_active | soc_zero_charge;
}

/* charge_active = 1 inside the one charge slot (HR94/95), with HR96 = 1 and on grid
   (sys_mode 1). With HR20 = 1 the ARM itself stops at the target SOC (HR116): a slot within one day
   charges while SOC is below HR116 - 1, a slot past midnight while SOC is below HR116 and HR27 is
   1. */
void sched_charge_slots_eval() {
    if (cfg_settings.enable_charge == 0 || sys_mode == 0) {
        charge_active = 0;
        return;
    }
    sched_charge_hhmm = rtc_time.min + rtc_time.hour * 100;
    if (cfg_settings.charge_slot_1_start <= cfg_settings.charge_slot_1_end) {
        if (cfg_settings.charge_slot_1_start <= sched_charge_hhmm &&
            cfg_settings.charge_slot_1_end >= sched_charge_hhmm) {
            if (cfg_settings.enable_charge_target == 1) {
                if (cfg_settings.charge_target_soc - 1 > batt_soc_dsp) {
                    charge_active = 1;
                } else {
                    charge_active = 0;
                }
            } else {
                charge_active = 1;
            }
        } else {
            charge_active = 0;
        }
    } else {
        if ((cfg_settings.charge_slot_1_start <= sched_charge_hhmm && sched_charge_hhmm <= 2400) ||
            (sched_charge_hhmm >= 0 &&
             cfg_settings.charge_slot_1_end >= sched_charge_hhmm)) {
            if (cfg_settings.enable_charge_target == 1) {
                if (cfg_settings.charge_target_soc > batt_soc_dsp &&
                    cfg_settings.battery_power_mode == 1) {
                    charge_active = 1;
                } else {
                    charge_active = 0;
                }
            } else {
                charge_active = 1;
            }
        } else {
            charge_active = 0;
        }
    }
    return;
}

/* discharge_active = 1 inside discharge slot 1 (HR56/57) or 2 (HR44/45), with HR59 = 1, on grid
   and no charge. With a 100 % reserve (HR110) and HR27 = 1 the slots are left to
   sched_export_slots_eval. */
void sched_discharge_slots_eval() {
    if (cfg_settings.enable_discharge == 0 || sys_mode == 0 || charge_active == 1) {
        discharge_active = 0;
        return;
    }
    sched_discharge_hhmm = rtc_time.min + rtc_time.hour * 100;
    if (cfg_settings.enable_discharge == 1 &&
        (cfg_settings.battery_soc_reserve != 100 || cfg_settings.battery_power_mode != 1)) {
        if (cfg_settings.discharge_slot_1_start <= cfg_settings.discharge_slot_1_end) {
            if (cfg_settings.discharge_slot_1_start <= sched_discharge_hhmm &&
                cfg_settings.discharge_slot_1_end >= sched_discharge_hhmm) {
                discharge_active = 1;
                discharge_slot_1_active = 1;
            } else {
                discharge_slot_1_active = 0;
            }
        } else {
            if ((cfg_settings.discharge_slot_1_start <= sched_discharge_hhmm &&
                 sched_discharge_hhmm <= 2400) ||
                (sched_discharge_hhmm >= 0 &&
                 cfg_settings.discharge_slot_1_end >= sched_discharge_hhmm)) {
                discharge_active = 1;
                discharge_slot_1_active = 1;
            } else {
                discharge_slot_1_active = 0;
            }
        }
        if (cfg_settings.discharge_slot_2_start <= cfg_settings.discharge_slot_2_end) {
            if (cfg_settings.discharge_slot_2_start <= sched_discharge_hhmm &&
                cfg_settings.discharge_slot_2_end >= sched_discharge_hhmm) {
                discharge_active = 1;
                discharge_slot_2_active = 1;
            } else {
                discharge_slot_2_active = 0;
            }
        } else {
            if ((cfg_settings.discharge_slot_2_start <= sched_discharge_hhmm &&
                 sched_discharge_hhmm <= 2400) ||
                (sched_discharge_hhmm >= 0 &&
                 cfg_settings.discharge_slot_2_end >= sched_discharge_hhmm)) {
                discharge_active = 1;
                discharge_slot_2_active = 1;
            } else {
                discharge_slot_2_active = 0;
            }
        }
    } else {
        discharge_slot_1_active = 0;
        discharge_slot_2_active = 0;
    }
    if (discharge_slot_1_active == 0 && discharge_slot_2_active == 0) {
        discharge_active = 0;
    }
    return;
}

/* The battery power mode for the DSP, normally HR27. With HR110 = 100 and HR27 = 1 it is 1 inside
   the discharge slots and 0 outside them, whatever HR59 says. It also works out a discharge stop
   SOC, 4 % inside those slots and HR110 otherwise, which batt_night_recovery_charge uses for the
   eco discharge; the DSP gets HR114 on page 4 instead. */
void sched_export_slots_eval() {
    sched_export_hhmm = rtc_time.min + rtc_time.hour * 100;
    if (cfg_settings.battery_soc_reserve == 100 && cfg_settings.battery_power_mode == 1) {
        if (cfg_settings.discharge_slot_1_start <= cfg_settings.discharge_slot_1_end) {
            if (cfg_settings.discharge_slot_1_start <= sched_export_hhmm &&
                cfg_settings.discharge_slot_1_end >= sched_export_hhmm) {
                export_slot_1_active = 1;
            } else {
                export_slot_1_active = 0;
            }
        } else {
            if ((cfg_settings.discharge_slot_1_start <= sched_export_hhmm &&
                 sched_export_hhmm <= 2400) ||
                (sched_export_hhmm >= 0 &&
                 cfg_settings.discharge_slot_1_end >= sched_export_hhmm)) {
                export_slot_1_active = 1;
            } else {
                export_slot_1_active = 0;
            }
        }
        if (cfg_settings.discharge_slot_2_start <= cfg_settings.discharge_slot_2_end) {
            if (cfg_settings.discharge_slot_2_start <= sched_export_hhmm &&
                cfg_settings.discharge_slot_2_end >= sched_export_hhmm) {
                export_slot_2_active = 1;
            } else {
                export_slot_2_active = 0;
            }
        } else {
            if ((cfg_settings.discharge_slot_2_start <= sched_export_hhmm &&
                 sched_export_hhmm <= 2400) ||
                (sched_export_hhmm >= 0 &&
                 cfg_settings.discharge_slot_2_end >= sched_export_hhmm)) {
                export_slot_2_active = 1;
            } else {
                export_slot_2_active = 0;
            }
        }
        if (export_slot_1_active == 1 || export_slot_2_active == 1) {
            discharge_min_soc_now = 4;
            battery_power_mode_now = 1;
        } else {
            discharge_min_soc_now = cfg_settings.battery_soc_reserve;
            battery_power_mode_now = 0;
        }
    } else {
        discharge_min_soc_now = cfg_settings.battery_soc_reserve;
        battery_power_mode_now = cfg_settings.battery_power_mode;
    }
}

/* Night recovery charge, between 01:00 and 04:59 on grid with no charge active. It starts after
   60 passes (30 s) of a flat battery: lithium with SOC 0 or SOC + 10 <= HR114, lead acid with V
   < HR97 - 5.00 V. It then sets charge_active for HR108 x 120 passes (HR108 minutes); for
   lithium it stops as soon as SOC >= HR114. Once it has run it does not start again before the
   next night.

   Then the eco discharge: with no charge, no discharge slot and HR27 = 1, discharge_active follows
   eco_discharge_state. That becomes 1 after 30 passes (15 s) with SOC above discharge_min_soc_now,
   the battery above HR97 and the load above the PV power, and 0 after 30 passes with one of the
   first two gone or the PV power more than 1500 above the load. */
void batt_night_recovery_charge() {
    if (sys_mode == 0) {
        return;
    }
    if (charge_active == 0 && rtc_time.hour >= 1 && rtc_time.hour <= 4) {
        if (night_charge_active == 0) {
            if ((cfg_settings.battery_low_voltage_limit > batt_voltage + 500 &&
                     cfg_settings.battery_type == BATT_NO_BMS ||
                 (batt_soc == 0 ||
                  cfg_settings.battery_discharge_min_power_reserve >= batt_soc + 10) &&
                     cfg_settings.battery_type == BATT_BMS) &&
                night_charge_timer == 0) {
                if (night_charge_qual < 60) {
                    night_charge_qual = night_charge_qual + 1;
                } else {
                    night_charge_qual = 0;
                    night_charge_active = 1;
                }
            } else {
                night_charge_qual = 0;
            }
        } else {
            night_charge_qual = 0;
            if (cfg_settings.battery_type == BATT_BMS &&
                cfg_settings.battery_discharge_min_power_reserve <= batt_soc) {
                night_charge_timer = cfg_settings.night_charge_minutes * 120;
            }
            if (night_charge_timer < cfg_settings.night_charge_minutes * 120) {
                night_charge_timer = night_charge_timer + 1;
            } else {
                night_charge_active = 0;
            }
        }
        charge_active = night_charge_active;
    } else {
        if (rtc_time.hour < 1 || rtc_time.hour > 4) {
            night_charge_timer = 0;
        }
        night_charge_active = 0;
        night_charge_qual = 0;
    }
    if (charge_active == 1) {
        return;
    }
    if (discharge_active == 0 && cfg_settings.battery_power_mode == 1) {
        if (eco_discharge_state == 0) {
            if (batt_soc > discharge_min_soc_now &&
                cfg_settings.battery_low_voltage_limit < batt_voltage &&
                (int)(pv1_power + pv2_power - load_power_estimate) < 0) {
                if (eco_discharge_on_ticks < 30) {
                    eco_discharge_on_ticks = eco_discharge_on_ticks + 1;
                } else {
                    eco_discharge_off_ticks = 0;
                    eco_discharge_state = 1;
                }
            } else {
                eco_discharge_on_ticks = 0;
            }
        } else {
            if (batt_soc <= discharge_min_soc_now ||
                cfg_settings.battery_low_voltage_limit >= batt_voltage ||
                (int)(pv1_power + pv2_power - load_power_estimate) > 1500) {
                if (eco_discharge_off_ticks < 30) {
                    eco_discharge_off_ticks = eco_discharge_off_ticks + 1;
                } else {
                    eco_discharge_on_ticks = 0;
                    eco_discharge_state = 0;
                }
            } else {
                eco_discharge_off_ticks = 0;
            }
        }
        discharge_active = eco_discharge_state;
    } else {
        eco_discharge_state = 0;
        eco_discharge_on_ticks = 0;
        eco_discharge_off_ticks = 0;
    }
}

/* The panel indicators: PB12 load above 50 W, PB13 PV (pv_input_mode_dsp set, or
   pv_power_override above 300), PB14/PB15 the grid by the sign of ct_power (PB14 exporting or
   zero, PB15 importing; both off when off grid), PC6/PC7 the charge status (1-4 or not; both off
   at 7). */
void status_outputs_update() {

    if (load_power_estimate > 0x1f4) {
        panel_led_load_set(1);
    } else {
        panel_led_load_set(0);
    }
    if (pv_input_mode_dsp > 0 || pv_power_override > 300) {
        panel_led_pv_set(1);
    } else {
        panel_led_pv_set(0);
    }
    if (sys_mode == 0) {
        panel_led_export_set(0);
        panel_led_import_set(0);
    } else {
        if (ct_power >= 0) {
            panel_led_export_set(1);
            panel_led_import_set(0);
        } else {
            panel_led_export_set(0);
            panel_led_import_set(1);
        }
    }
    if (charge_status == CHG_BATT_ABSENT) {
        panel_led_pc7_set(0);
        panel_led_pc6_set(0);
    } else {
        if (charge_status >= CHG_START && charge_status <= CHG_FLOAT) {
            panel_led_pc7_set(0);
            panel_led_pc6_set(1);
        } else {
            panel_led_pc7_set(1);
            panel_led_pc6_set(0);
        }
    }
}

/* The housekeeping of each 500 ms pass of task_schedule:
   - PC9 to 1 after the first 3 s;
   - the clock: RTC_Get every second pass, unless a clock write is pending or an update runs; a
     pending clock write is given up after 60 s;
   - the dongle watchdog (USB CDC, not a stick): usb_cdc_timer counts passes since the last
     good request; at 120 (60 s) it sends 302 bytes of an uninitialised stack buffer to the dongle;
     at 1440 (12 min) it switches the OTG FS clock off and restarts USB (usb_reset_state);
   - a save request every 360 passes (3 min);
   - a grid fault (FAULT_CODE_GRID_*) held for 6 passes opens fault_recover_window;
   - dsp_ignored_mode_byte goes from 100 to 1 after 3 passes;
   - the energy counters once the RTC runs. */
void scheduler_periodic_update() {
    uchar cdc_data[304];

    if (status_output_start_ticks < 6) {
        status_output_start_ticks = status_output_start_ticks + 1;
    } else {
        gpio_pc9_set(1);
    }
    if (usb_start_delay < 0x14) {
        usb_start_delay = usb_start_delay + 1;
    }
    if (rtc_poll_phase == 0) {
        rtc_poll_phase = 1;
    } else {
        rtc_poll_phase = 0;
        if (rtc_set_pending == 0 && inv_run_mode != RUN_UPDATE) {
            RTC_Get();
        }
    }
    if (usb_class_code != USB_CLASS_MSC) {
        if (usb_cdc_timer < 0x5a0) {
            usb_cdc_timer = usb_cdc_timer + 1;
            if (usb_cdc_timer == 0x78 && usb_device_inserted == USB_CLASS_CDC) {
                CDC_SendData(cdc_data, 0x12e);
            }
        } else {
            usb_cdc_timer = 0;
            usb_reset_state = USB_RESET_REQUESTED;
            RCC_AHBPeriphClockCmd(0x1000, 0);
            usb_reset_wait_ticks = 0;
        }
        if (usb_reset_state == USB_RESET_REQUESTED) {
            if (usb_reset_wait_ticks < 0xd) {
                usb_reset_wait_ticks = usb_reset_wait_ticks + 1;
            } else {
                usb_reset_wait_ticks = 0;
                usb_reset_state = USB_RESET_COUNT;
                usb_cdc_timer = 0;
            }
        }
    } else {
        usb_reset_state = USB_RESET_NONE;
        usb_cdc_timer = 0;
    }
    if (rtc_set_pending > 0) {
        if (rtc_write_wait_ticks < 0x78) {
            rtc_write_wait_ticks = rtc_write_wait_ticks + 1;
        } else {
            rtc_write_wait_ticks = 0;
            rtc_set_pending = 0;
        }
    } else {
        rtc_write_wait_ticks = 0;
    }
    periodic_save_ticks = periodic_save_ticks + 1;
    if (periodic_save_ticks >= 0x168) {
        periodic_save_ticks = 0;
        save_req_pending = 1;
    }
    if (fault_code == FAULT_CODE_GRID_V || fault_code == FAULT_CODE_GRID_F || fault_code == FAULT_CODE_GRID_LOST) {
        if (fault_recovery_ticks < 8) {
            fault_recovery_ticks = fault_recovery_ticks + 1;
        }
        if (fault_recovery_ticks == 6) {
            fault_recover_window = 1;
        }
    } else {
        fault_recovery_ticks = 0;
        fault_recover_window = 0;
    }
    if (dsp_ignored_mode_byte == 0x64) {
        if (dsp_command_hold_ticks <= 2) {
            dsp_command_hold_ticks = dsp_command_hold_ticks + 1;
        }
        if (dsp_command_hold_ticks > 2) {
            dsp_ignored_mode_byte = 1;
        }
    }
    if (rtc_ready[0] == 1) {
        energy_accumulate();
    }
}

/* The normal mode: the charge and discharge slots, then the calibration (HR29 non-zero, on
   grid): bit 1 clear means discharge, bit 1 set and bit 2 clear means charge (task_dsp_rx moves
   the bits on). While HR29 is 3 and there is no discharge, batt_voltage from 35000 to 42000 sets
   HR175 (batt_cal_request), and 33000 or less or 44000 or more clears it. In batt_voltage's
   0.01 V those are 330 to 440 V, far above a 48 V pack, so with such a pack HR175 is not set here.
   Without a calibration the night recovery charge. A charge cancels a discharge. */
void sched_charge_discharge_eval() {

    sched_charge_slots_eval();
    sched_discharge_slots_eval();
    charge_target_window_eval();
    sched_export_slots_eval();
    if ((cfg_settings.soc_force_adjust > CALIB_OFF) && (sys_mode == 1)) {
        if ((cfg_settings.soc_force_adjust & 2) == 0) {
            discharge_active = 1;
            charge_active = '\0';
        } else if ((cfg_settings.soc_force_adjust & 4) == 0) {
            discharge_active = 0;
            charge_active = '\x01';
        }
        if (batt_voltage <= 42000 && batt_voltage >= 35000 && discharge_active == 0 &&
            batt_cal_request_prev == 0 && cfg_settings.soc_force_adjust == CALIB_EMPTY_DONE) {
            batt_cal_request = 1;
        } else if ((batt_voltage >= 44000 || batt_voltage <= 33000) && discharge_active == 0 &&
                   batt_cal_request_prev == 1) {
            batt_cal_request = 0;
        }
        batt_cal_request_prev = batt_cal_request;
    }
    if (cfg_settings.soc_force_adjust == CALIB_OFF) {
        batt_night_recovery_charge();
    }
    if (charge_active == '\x01') {
        discharge_active = 0;
    }
    return;
}

/* Called on every pass of task_schedule. With HR58 = 1 it switches to no BMS (HR54 = 0, 125 Ah,
   HR111 = 20, HR29 = 0) when the DSP reports no BMS, and back to lithium (HR111 = 50) when it
   reports one. Each change marks the settings for saving. */
void batt_auto_judge_type() {

    if (cfg_settings.enable_auto_judge_battery_type == '\x01') {
        if (bms_present == 0) {
            if (cfg_settings.battery_type == BATT_BMS) {
                cfg_settings.battery_type = BATT_NO_BMS;
                cfg_settings.soc_force_adjust = CALIB_OFF;
                cfg_settings.battery_charge_limit = 0x14;
                cfg_settings.battery_capacity = 0x7d;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else if ((bms_present == 1) && (cfg_settings.battery_type == BATT_NO_BMS)) {
            cfg_settings.battery_type = BATT_BMS;
            cfg_settings.battery_charge_limit = 0x32;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        }
    }
    return;
}

/* Dead: no caller. With HR179 set it would compare the inverter's battery voltage with the first
   BMS module's to get the resistance of the battery cable, and above 500 (mOhm if the units are
   0.01 V and 0.01 A, inference) for 60 passes at 10 A or more set batt_line_res_high, with both
   limits 20. */
int batt_line_resistance_check() {
    if (cfg_settings.line_res_check_enable == 0) {
        batt_line_res_high = 0;
        batt_charge_limit_now = cfg_settings.battery_charge_limit;
        batt_discharge_limit_now = cfg_settings.battery_discharge_limit;
        return 0;
    }
    batt_module_voltage = bms_modules[0].v_out / 10;
    batt_line_resistance = abs((batt_voltage - batt_module_voltage) * 1000 / batt_current);
    if (batt_line_resistance > 500 && bms_present == 1 && abs(batt_current) >= 1000) {
        if (++batt_line_res_ticks > 60) {
            batt_line_res_high = 1;
            batt_charge_limit_now = 20;
            batt_discharge_limit_now = 20;
        }
    } else {
        batt_line_res_ticks = 0;
        batt_line_res_high = 0;
        batt_charge_limit_now = cfg_settings.battery_charge_limit;
        batt_discharge_limit_now = cfg_settings.battery_discharge_limit;
    }
}

/* Task 5 (priority 5), every 500 ticks:
   - bms_relay_request (DSP page 4 byte 16) set for 5 passes starts the battery firmware relay
     (dsp_flash_mode = 1);
   - HR200 (the BMS HR3 request) is cleared after 240 passes (120 s);
   - the RTC is started once the settings are loaded;
   - the charge and discharge decision: the slots and calibration, nothing at charge
     status 7;
   - scheduler_periodic_update, the panel indicators, phase_balance_limit, batt_auto_judge_type. */
void task_schedule() {

    while (1) {
        if (bms_relay_request >= 1) {
            if (bms_update_start_ticks++ >= 4) {
                bms_update_start_ticks = 4;
                dsp_flash_mode = 1;
            }
        } else {
            bms_update_start_ticks = 0;
        }
        if (bms_hr3_request == 1) {
            if (bms_hr3_request_ticks++ >= 0xf0) {
                bms_hr3_request_ticks = 0;
                bms_hr3_request = 0;
            }
        } else {
            bms_hr3_request_ticks = 0;
        }
        if (usb_reset_state >= USB_RESET_COUNT && usb_reset_state < USB_RESET_END) {
            usb_reset_state = usb_reset_state + 1;
        }
        if (rtc_ready[0] == 0 && eeprom_busy == 0 && eeprom_load_ok == EE_TASKS_STARTED) {
            eeprom_busy_2 = 1;
            if (RTC_Init() != 0) {
                eeprom_busy_2 = 0;
                rtc_init_finished = 1;
                rtc_ready[0] = 1;
            } else {
                rtc_init_retries = rtc_init_retries + 1;
                if (rtc_init_retries > 1) {
                    rtc_ready[0] = 1;
                    rtc_init_retries = 0;
                    rtc_init_finished = 1;
                    eeprom_busy_2 = 0;
                }
            }
        }
        if (charge_status != CHG_BATT_ABSENT) {
            sched_charge_discharge_eval();
        } else {
            discharge_active = 0;
            charge_active = 0;
        }
        scheduler_periodic_update();
        status_outputs_update();
        phase_balance_limit();
        batt_auto_judge_type();
        task_tbl[TASK_SCHEDULE].count = 0;
        task_tbl[TASK_SCHEDULE].period = 0x1f4;
        os_flags_pend(0);
    }
}
