#include "../../include/bms_heating.h"

/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: protection_recover_voltage_limits 0x08021CCC, protection_recover_voltage_current 0x08021E70, protection_recover_temperature 0x08022186, control_clear_current_direction_latches 0x08022338, protection_recover_fault_flags 0x08022394, control_clear_negative_current_latches 0x08022674, control_update_power_outputs 0x080226BE, control_enter_positive_current_mode 0x08022D20, control_enter_negative_current_mode 0x08022D40, control_enter_idle_mode 0x08022D6A, control_update_current_mode 0x08022D92, control_apply_current_mode 0x080230B8, control_check_shutdown 0x080230D0, control_task 0x080231A4, pc8_output_state 0x20000060, pb3_output_state 0x20000061, pa15_output_state 0x20000062, precharge_limit 0x2000005E, shutdown_request_flags 0x200000A7, control_current_mode 0x200000A8, shutdown_in_progress 0x200000C1, control_activity_count 0x200000CE, control_activity_ticks 0x200000D2, applied_current_mode 0x200000D4, afe_balance_mask 0x200000D6, afe_calibration_ready 0x200000DA, settings_initialized 0x200000DB, output_enable_delay 0x200000DC, measurement_ready 0x200000FB, cell_voltage_step_detected_unsigned 0x20000100, measurement_maximum_cell_voltage 0x20000126, measurement_minimum_cell_voltage 0x20000128, measurement_pack_voltage 0x2000012A, independent_pack_voltage 0x20000130, measurement_maximum_temperature 0x2000013E, measurement_minimum_temperature 0x20000140, measurement_current 0x2000015C, measurement_cell_count 0x20000190, remaining_capacity 0x2000019C, primary_soc 0x200001B6, recovery_soc_reference 0x200001B8, event_log_index 0x200001B8, primary_temperature_sensor_faults 0x200002D1, auxiliary_temperature_sensor_faults 0x200002D2, charge_overcurrent_retry_count 0x200002D3, discharge_overcurrent_retry_count 0x200002D4, capacity_full_voltage_seen_plain 0x200002D5, voltage_current_protection_flags 0x200003A8, temperature_protection_flags 0x200003A8, power_output_status_flags 0x200003A8, hardware_fault_flags 0x200002D0, capacity_latch_flags 0x200002D2, voltage_current_limit_flags 0x20000388, temperature_limit_flags 0x200002D4, extended_limit_flags 0x200002D5, current_direction_latch_flags 0x200003A8, coordination_packet_valid 0x200005C1, os_task_dly_idx 0x2000078A, runtime_timers 0x2000113C, sorted_cell_voltages 0x200015A8, temperature_readings 0x200015C8, control_limit_settings 0x2000194C, control_recovery_thresholds 0x20001966, control_protection_thresholds 0x2000197C, control_scheduler_words 0x2000AB5C, protection_flag_bytes 0x200003A8, limit_flag_bytes 0x20000388, precharge_step 0x20000064, precharge_target 0x20000066, precharge_fail_count 0x200000D0, balance_mode 0x200000B9, auxiliary_voltage_reading 0x20000138, measurement_update_voltage_summary 0x08019C7C, runtime_timer_stop 0x08015438, event_log_build_record 0x08021BAE, event_log_flush 0x08021C66, cell_overvoltage_limit_clear_ticks 0x200005E0, cell_undervoltage_limit_clear_ticks 0x200005E1, pack_overvoltage_limit_clear_ticks 0x200005E2, pack_undervoltage_limit_clear_ticks 0x200005E3, pack_undervoltage_protection_clear_ticks 0x200005E4, charge_overcurrent_clear_ticks 0x200005E5, discharge_overcurrent_clear_ticks 0x200005E6, current_latch_clear_ticks 0x200005E7, cell_overvoltage_protection_clear_ticks 0x200005E8, cell_undervoltage_protection_clear_ticks 0x200005E9, pack_overvoltage_protection_clear_ticks 0x200005EA, cell_undervoltage_shutdown_pending 0x200005EB, discharge_undertemperature_clear_ticks 0x200005EC, mosfet_overtemperature_clear_ticks 0x200005ED, ambient_overtemperature_clear_ticks 0x200005EE, ambient_undertemperature_clear_ticks 0x200005EF, charge_overtemperature_clear_ticks 0x200005F0, discharge_overtemperature_clear_ticks 0x200005F1, charge_undertemperature_clear_ticks 0x200005F2, negative_current_latch_clear_ticks 0x200005F3, positive_current_latch_clear_ticks 0x200005F4, temperature_sensor_fault_clear_ticks 0x200005F5, voltage_consistency_fault_clear_ticks 0x200005F6, transient_fault_clear_ticks 0x200005F7, positive_current_output_fault_clear_ticks 0x200005F8, negative_current_output_fault_clear_ticks 0x200005F9, capacity_latch_clear_ticks 0x200005FA, precharge_retry_count 0x200005FB, precharge_state 0x200005FC, positive_current_mode_ticks 0x200005FD, negative_current_mode_ticks 0x200005FE, idle_current_mode_ticks 0x200005FF, heating_soc_threshold 0x20000600, control_activity_pending 0x20000602, can_mode_probe_count 0x20000604, precharge_release_ticks 0x20000606, precharge_timeout_ticks 0x20000608, precharge_fault_hold_ticks 0x2000060A, heating_low_temperature_ticks 0x2000060C, heating_discharge_ticks 0x2000060E, heating_rest_ticks 0x20000610, heating_retry_count 0x20000612, heating_charge_retry_count 0x20000614, heating_charge_rest_ticks 0x20000616, shutdown_wait_ticks 0x20000618, control_startup_ticks 0x2000061A, control_slow_task_divider 0x2000061C, coordination_startup_ticks 0x2000061E, coordination_ready 0x20000620, can_mode_probe_ticks 0x20000622, protection_run_ticks 0x20000624, protection_run_interval 0x20000626, pb5_output_state 0x20000063, learned_capacity 0x2000018C, board_set_pc9 0x08023790, peer_records 0x20003DFC, model_code 0x20000084, coordination_register_5 0x20000106, precharge_failed 0x20000069, pack_address 0x20000191, pack_states 0x20003DF0, control_update_heating 0x08022E24, heating_state 0x2000011F, heating_inhibit 0x200000B8, measurement_rated_capacity 0x200001B4, task_heartbeat_ticks 0x20000C2C, protection_apply_threshold_clamps 0x0801FCEE, can1_bus_mode 0x2000010F */
/* I follow the control tasks and their voltage checks here; they use the shared thresholds and drive hardware outputs.
   Entry examples: protection_recover_voltage_limits, protection_recover_voltage_current, protection_recover_temperature.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/bms_control.h"
#include "../../include/bms_measurements.h"
#include "../../include/bms_protection.h"
#include "../../include/bms_protocol.h"
#include "../../include/stdperiph_types.h"
#include <stdlib.h>
#include "../../include/bms_peer_types.h"
/* 4009 keeps the protection and limit flag bytes in two arrays in the measurement unit. */
extern volatile uchar protection_flag_bytes[], limit_flag_bytes[];
#define voltage_current_limit_flags (limit_flag_bytes[0])
#define temperature_limit_flags (limit_flag_bytes[1])
#define extended_limit_flags (limit_flag_bytes[2])
#define voltage_current_protection_flags (protection_flag_bytes[0])
#define temperature_protection_flags (protection_flag_bytes[1])
#define power_output_status_flags (protection_flag_bytes[2])
#define hardware_fault_flags (protection_flag_bytes[4])
#define capacity_latch_flags (protection_flag_bytes[6])
#define current_direction_latch_flags (protection_flag_bytes[3])
extern ushort precharge_step, precharge_target;
extern uchar precharge_fail_count, balance_mode;
extern int auxiliary_voltage_reading;
void measurement_update_voltage_summary(void);
void runtime_timer_stop(int);
void event_log_build_record(uchar, uchar, uchar, ushort, ushort);
void event_log_flush(void);
uchar cell_overvoltage_limit_clear_ticks = 0;
uchar cell_undervoltage_limit_clear_ticks = 0;
uchar pack_overvoltage_limit_clear_ticks = 0;
uchar pack_undervoltage_limit_clear_ticks = 0;
uchar pack_undervoltage_protection_clear_ticks = 0;
uchar charge_overcurrent_clear_ticks = 0;
uchar discharge_overcurrent_clear_ticks = 0;
uchar current_latch_clear_ticks = 0;
uchar cell_overvoltage_protection_clear_ticks = 0;
uchar cell_undervoltage_protection_clear_ticks = 0;
uchar pack_overvoltage_protection_clear_ticks = 0;
uchar cell_undervoltage_shutdown_pending = 0;
uchar discharge_undertemperature_clear_ticks = 0;
uchar mosfet_overtemperature_clear_ticks = 0;
uchar ambient_overtemperature_clear_ticks = 0;
uchar ambient_undertemperature_clear_ticks = 0;
uchar charge_overtemperature_clear_ticks = 0;
uchar discharge_overtemperature_clear_ticks = 0;
uchar charge_undertemperature_clear_ticks = 0;
uchar negative_current_latch_clear_ticks = 0;
uchar positive_current_latch_clear_ticks = 0;
uchar temperature_sensor_fault_clear_ticks = 0;
uchar voltage_consistency_fault_clear_ticks = 0;
uchar transient_fault_clear_ticks = 0;
uchar positive_current_output_fault_clear_ticks = 0;
uchar negative_current_output_fault_clear_ticks = 0;
uchar capacity_latch_clear_ticks = 0;
uchar precharge_retry_count = 0;
uchar precharge_state = 0;
uchar positive_current_mode_ticks = 0;
uchar negative_current_mode_ticks = 0;
uchar idle_current_mode_ticks = 0;
uchar heating_soc_threshold = 100; /* 4010: new, base+0x20 */
ushort control_activity_pending = 0;
ushort can_mode_probe_count = 0; /* 4010: new, base+0x24 */
ushort precharge_release_ticks = 0;
ushort precharge_timeout_ticks = 0;
ushort precharge_fault_hold_ticks = 0; /* 4010: new, base+0x2a */
ushort heating_low_temperature_ticks = 0; /* 4010: new, base+0x2c..0x36 used by the heating routine */
ushort heating_discharge_ticks = 0;
ushort heating_rest_ticks = 0;
ushort heating_retry_count = 0;
ushort heating_charge_retry_count = 0;
ushort heating_charge_rest_ticks = 0;
ushort shutdown_wait_ticks = 0;
ushort control_startup_ticks = 0;
ushort control_slow_task_divider = 0;
ushort coordination_startup_ticks = 0;
ushort coordination_ready = 0;
ushort can_mode_probe_ticks = 0; /* 4010: new, base+0x42 */
ushort protection_run_ticks = 0;
ushort protection_run_interval = 0;
extern uchar runtime_timers[];
extern uchar pc8_output_state;
extern uchar pb3_output_state;
extern uchar pa15_output_state;
extern uchar pb5_output_state;
extern ushort precharge_limit;
extern uchar precharge_failed;
extern volatile uchar shutdown_request_flags;
extern uchar control_current_mode;
extern uchar shutdown_in_progress;
extern ushort control_activity_count;
extern ushort control_activity_ticks;
extern uchar applied_current_mode;
extern ushort afe_balance_mask;
extern uchar afe_calibration_ready;
extern uchar settings_initialized;
extern ushort output_enable_delay;
extern uchar measurement_ready;
extern uchar cell_voltage_step_detected_unsigned;
extern ushort measurement_maximum_cell_voltage;
extern ushort measurement_minimum_cell_voltage;
extern ushort measurement_pack_voltage;
extern int independent_pack_voltage;
extern ushort measurement_maximum_temperature;
extern ushort measurement_minimum_temperature;
extern float measurement_current;
extern uchar measurement_cell_count;
extern float remaining_capacity;
extern uchar primary_soc;
extern uchar recovery_soc_reference;
extern ushort event_log_index;
extern uchar primary_temperature_sensor_faults;
extern uchar auxiliary_temperature_sensor_faults;
extern uchar charge_overcurrent_retry_count;
extern uchar discharge_overcurrent_retry_count;
extern uchar capacity_full_voltage_seen_plain;
extern uchar coordination_packet_valid;
extern ushort os_task_dly_idx;
extern ushort sorted_cell_voltages[];
extern short temperature_readings[];
#include "../../include/bms_thresholds.h"
extern limits_t control_limit_settings;
extern ushort control_recovery_thresholds[];
extern ushort control_protection_thresholds[];
extern ushort control_scheduler_words[];
void runtime_timer_start(int, uint);
void runtime_timer_stop(int);
void GPIO_ResetBits(void *, ushort);
void GPIO_SetBits(void *, ushort);
void board_set_control_output(int, int);
void os_task_delay(int, ushort, ushort);
void snapshot_publish(void);
uint eeprom_write_word(short, uint);
void eeprom_log_write_record(ushort *, int, int);
void board_set_pb2(int);
void board_set_pa8(int);
void board_set_pc9(int);
extern float learned_capacity;
void board_enter_standby(void);
void board_initialize_pa0_interrupt(void);
uint os_flags_pend(ushort);
void settings_startup(void);
void uart4_protocol_task(void);
void coordination_poll(void);

/* Clears four voltage limit bits after hysteresis and fifty qualifying checks. */
void protection_recover_voltage_limits(void) {
    uint i;

    if (voltage_current_limit_flags != 0) {
        i = 0;
        do {
            switch ((uint)voltage_current_limit_flags & 1 << i) {
            case 1:
                if ((control_limit_settings.cell_overvoltage >= measurement_maximum_cell_voltage ||
                     sorted_cell_voltages[1] < control_limit_settings.cell_overvoltage) &&
                    (measurement_maximum_cell_voltage <= 3700 ||
                     cell_voltage_step_detected_unsigned != 0)) {
                    if (control_limit_settings.cell_overvoltage - 100 >
                            measurement_maximum_cell_voltage &&
                        sorted_cell_voltages[1] < control_limit_settings.cell_overvoltage - 100) {
                        if (++cell_overvoltage_limit_clear_ticks >= 50) {
                            cell_overvoltage_limit_clear_ticks = 0;
                            voltage_current_limit_flags &= ~0x1;
                        }
                    } else {
                        cell_overvoltage_limit_clear_ticks = 0;
                    }
                }
                break;
            case 2:
                if ((control_limit_settings.cell_undervoltage <= measurement_minimum_cell_voltage ||
                     sorted_cell_voltages[measurement_cell_count - 2] >
                         control_limit_settings.cell_undervoltage) &&
                    (measurement_minimum_cell_voltage > 0x95f ||
                     cell_voltage_step_detected_unsigned != 0)) {
                    if (control_limit_settings.cell_undervoltage + 100U <
                            measurement_minimum_cell_voltage &&
                        sorted_cell_voltages[measurement_cell_count - 2] >
                            control_limit_settings.cell_undervoltage + 100U) {
                        if (++cell_undervoltage_limit_clear_ticks >= 50) {
                            cell_undervoltage_limit_clear_ticks = 0;
                            voltage_current_limit_flags &= ~0x2;
                        }
                    } else {
                        cell_undervoltage_limit_clear_ticks = 0;
                    }
                }
                break;
            case 4:
                if (control_limit_settings.pack_overvoltage - 1600 > measurement_pack_voltage) {
                    if (++pack_overvoltage_limit_clear_ticks >= 50) {
                        pack_overvoltage_limit_clear_ticks = 0;
                        voltage_current_limit_flags &= ~0x4;
                    }
                } else {
                    pack_overvoltage_limit_clear_ticks = 0;
                }
                break;
            case 8:
                if (control_limit_settings.pack_undervoltage + 1600U < measurement_pack_voltage) {
                    if (++pack_undervoltage_limit_clear_ticks >= 50) {
                        pack_undervoltage_limit_clear_ticks = 0;
                        voltage_current_limit_flags &= ~0x8;
                    }
                } else {
                    pack_undervoltage_limit_clear_ticks = 0;
                }
                break;
            }
            i = i + 1 & 0xff;
        } while (i < 8);
    }
}

/* Recovers voltage/current protection bits with per-condition counters and timers. */
void protection_recover_voltage_current(void) {
    uchar i;

    if (voltage_current_protection_flags != 0) {
        for (i = 0; i < 8; i++) {
            switch (voltage_current_protection_flags & 1 << i) {
            case 1:
                if (measurement_maximum_cell_voltage <
                        BMS_RECOVERY_FIELD(control_recovery_thresholds, cell_overvoltage) ||
                    measurement_maximum_cell_voltage <
                        BMS_PROTECTION_FIELD(control_protection_thresholds, cell_overvoltage) - 100 ||
                    (primary_soc < recovery_soc_reference &&
                     measurement_maximum_cell_voltage <
                         BMS_PROTECTION_FIELD(control_protection_thresholds, cell_overvoltage) &&
                     capacity_full_voltage_seen_plain != 0)) {
                    if (++cell_overvoltage_protection_clear_ticks >= 4) {
                        cell_overvoltage_protection_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x1;
                    }
                } else {
                    cell_overvoltage_protection_clear_ticks = 0;
                }
                break;
            case 2:
                if (runtime_timers[105] != 0) {
                    cell_undervoltage_shutdown_pending = 1;
                    runtime_timer_stop(13);
                    runtime_timer_stop(26);
                    applied_current_mode = BMS_CURRENT_MODE_IDLE;
                }
                if (measurement_minimum_cell_voltage <=
                        BMS_PROTECTION_FIELD(control_protection_thresholds, cell_undervoltage) - 100 && /* 4010: was 2200 */
                    cell_undervoltage_shutdown_pending == 1) {
                    cell_undervoltage_shutdown_pending = 0;
                    shutdown_request_flags |= 2;
                }
                if (BMS_RECOVERY_FIELD(control_recovery_thresholds, cell_undervoltage) <
                        measurement_minimum_cell_voltage ||
                    measurement_current > 3000.0f) {
                    cell_undervoltage_shutdown_pending = 0;
                    if (++cell_undervoltage_protection_clear_ticks >= 4) {
                        cell_undervoltage_protection_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x2;
                        precharge_failed = 0; /* 4010 */
                        precharge_step = 0;
                        if ((voltage_current_protection_flags & 8) == 0) {
                            shutdown_request_flags &= 0xfd;
                        }
                    }
                } else {
                    cell_undervoltage_protection_clear_ticks = 0;
                }
                break;
            case 4:
                if (measurement_pack_voltage <
                        BMS_RECOVERY_FIELD(control_recovery_thresholds, pack_overvoltage) ||
                    measurement_pack_voltage <
                        BMS_PROTECTION_FIELD(control_protection_thresholds, pack_overvoltage) -
                            1000 ||
                    (primary_soc < recovery_soc_reference &&
                     measurement_pack_voltage <
                         BMS_PROTECTION_FIELD(control_protection_thresholds, pack_overvoltage) &&
                     capacity_full_voltage_seen_plain != 0)) {
                    if (++pack_overvoltage_protection_clear_ticks >= 4) {
                        pack_overvoltage_protection_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x4;
                    }
                } else {
                    pack_overvoltage_protection_clear_ticks = 0;
                }
                break;
            case 8:
                if (runtime_timers[105] != 0) {
                    shutdown_request_flags |= 2;
                    runtime_timer_stop(13);
                }
                if (BMS_RECOVERY_FIELD(control_recovery_thresholds, pack_undervoltage) <
                        measurement_pack_voltage ||
                    measurement_current > 3000.0f) {
                    if (++pack_undervoltage_protection_clear_ticks >= 4) {
                        pack_undervoltage_protection_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x8;
                        precharge_failed = 0; /* 4010 */
                        precharge_step = 0;
                        if ((voltage_current_protection_flags & 2) == 0) {
                            shutdown_request_flags &= 0xfd;
                        }
                    }
                } else {
                    pack_undervoltage_protection_clear_ticks = 0;
                }
                break;
            case 16:
                if (!((runtime_timers[81] == 0 || charge_overcurrent_retry_count >= 10) &&
                      measurement_current >= -3000.0f &&
                      (current_direction_latch_flags & 0x80) == 0)) {
                    if (++charge_overcurrent_clear_ticks >= 4) {
                        charge_overcurrent_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x10;
                        runtime_timer_start(10, 1200);
                    }
                } else {
                    charge_overcurrent_clear_ticks = 0;
                }
                break;
            case 32:
                if (!((runtime_timers[89] == 0 || discharge_overcurrent_retry_count >= 10) &&
                      measurement_current <= 3000.0f &&
                      (current_direction_latch_flags & 0x80) == 0)) {
                    if (++discharge_overcurrent_clear_ticks >= 4) {
                        discharge_overcurrent_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x20;
                        precharge_failed = 0; /* 4010 */
                        precharge_step = 0;
                        runtime_timer_start(11, 1200);
                    }
                } else {
                    discharge_overcurrent_clear_ticks = 0;
                }
                break;
            case 64:
                break;
            case 128:
                if (!(runtime_timers[113] == 0 && measurement_current >= -3000.0f)) {
                    if (++current_latch_clear_ticks >= 4) {
                        current_latch_clear_ticks = 0;
                        voltage_current_protection_flags &= ~0x80;
                        runtime_timer_stop(14);
                    }
                } else {
                    current_latch_clear_ticks = 0;
                }
                break;
            }
        }
    }
}

/* Recovers seven temperature protection bits with four qualifying checks. */
void protection_recover_temperature(void) {
    uint bit_index;

    if (temperature_protection_flags != 0) {
        bit_index = 0;
        {

            do {
                switch ((uint)temperature_protection_flags & 1 << bit_index) {
                case 1: {
                    if ((measurement_maximum_temperature <
                         BMS_RECOVERY_FIELD(control_recovery_thresholds, charge_overtemperature)) ||
                        (measurement_current < -3000.0f)) {
                        charge_overtemperature_clear_ticks = charge_overtemperature_clear_ticks + 1;
                        if (charge_overtemperature_clear_ticks >= 4) {
                            charge_overtemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x1;
                        }
                    } else {
                        charge_overtemperature_clear_ticks = 0;
                    }
                } break;
                case 2: {
                    if ((measurement_maximum_temperature <
                         BMS_RECOVERY_FIELD(control_recovery_thresholds,
                                            discharge_overtemperature)) ||
                        (measurement_current > 3000.0f)) {
                        discharge_overtemperature_clear_ticks =
                            discharge_overtemperature_clear_ticks + 1;
                        if (discharge_overtemperature_clear_ticks >= 4) {
                            discharge_overtemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x2;
                            precharge_failed = 0; /* 4010 */
                            precharge_step = 0;
                        }
                    } else {
                        discharge_overtemperature_clear_ticks = 0;
                    }
                } break;
                case 4: {
                    if ((BMS_RECOVERY_FIELD(control_recovery_thresholds, charge_undertemperature) <
                         measurement_minimum_temperature) ||
                        (measurement_current < -3000.0f)) {
                        charge_undertemperature_clear_ticks =
                            charge_undertemperature_clear_ticks + 1;
                        if (charge_undertemperature_clear_ticks >= 4) {
                            charge_undertemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x4;
                        }
                    } else {
                        charge_undertemperature_clear_ticks = 0;
                    }
                } break;
                case 8: {
                    if ((BMS_RECOVERY_FIELD(control_recovery_thresholds,
                                            discharge_undertemperature) <
                         measurement_minimum_temperature) ||
                        (measurement_current > 3000.0f)) {
                        discharge_undertemperature_clear_ticks =
                            discharge_undertemperature_clear_ticks + 1;
                        if (discharge_undertemperature_clear_ticks >= 4) {
                            discharge_undertemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x8;
                            precharge_failed = 0; /* 4010 */
                            precharge_step = 0;
                        }
                    } else {
                        discharge_undertemperature_clear_ticks = 0;
                    }
                } break;
                case 16: {
                    if ((int)temperature_readings[3] <
                        (int)(uint)BMS_RECOVERY_FIELD(control_recovery_thresholds,
                                                      mosfet_overtemperature)) {
                        mosfet_overtemperature_clear_ticks = mosfet_overtemperature_clear_ticks + 1;
                        if (mosfet_overtemperature_clear_ticks >= 4) {
                            mosfet_overtemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x10;
                            precharge_failed = 0; /* 4010 */
                            precharge_step = 0;
                        }
                    } else {
                        mosfet_overtemperature_clear_ticks = 0;
                    }
                } break;
                case 32: {
                    if ((int)temperature_readings[4] <
                        (int)(uint)BMS_RECOVERY_FIELD(control_recovery_thresholds,
                                                      ambient_overtemperature)) {
                        ambient_overtemperature_clear_ticks =
                            ambient_overtemperature_clear_ticks + 1;
                        if (ambient_overtemperature_clear_ticks >= 4) {
                            ambient_overtemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x20;
                            precharge_failed = 0; /* 4010 */
                            precharge_step = 0;
                        }
                    } else {
                        ambient_overtemperature_clear_ticks = 0;
                    }
                } break;
                case 64: {
                    if ((int)temperature_readings[4] >
                        (int)(uint)BMS_RECOVERY_FIELD(control_recovery_thresholds,
                                                      ambient_undertemperature)) {
                        ambient_undertemperature_clear_ticks =
                            ambient_undertemperature_clear_ticks + 1;
                        if (ambient_undertemperature_clear_ticks >= 4) {
                            ambient_undertemperature_clear_ticks = 0;
                            temperature_protection_flags &= ~0x40;
                            precharge_failed = 0; /* 4010 */
                            precharge_step = 0;
                        }
                    } else {
                        ambient_undertemperature_clear_ticks = 0;
                    }
                } break;
                default:
                    break;
                }
                bit_index = bit_index + 1 & 0xff;
            } while (bit_index < 8);
        }
    }
    return;
}

/* Clears direction latch bits after opposite-sign current. */
void control_clear_current_direction_latches(void) {
    if (current_direction_latch_flags & 2) {
        if (measurement_current < -3000.0f) {
            if (++negative_current_latch_clear_ticks >= 4) {
                negative_current_latch_clear_ticks = 0;
                current_direction_latch_flags &= ~0x2;
            }
        } else
            negative_current_latch_clear_ticks = 0;
    }
    if (current_direction_latch_flags & 4) {
        if (measurement_current > 3000.0f) {
            if (++positive_current_latch_clear_ticks >= 4) {
                positive_current_latch_clear_ticks = 0;
                current_direction_latch_flags &= ~0x4;
            }
        } else
            positive_current_latch_clear_ticks = 0;
    }
}

/* Recovers current/output, sensor and voltage-consistency fault bits. */
extern BmsPeerRecord peer_records[6];
extern uchar model_code[];
extern ushort coordination_register_5, precharge_step;
extern uchar precharge_failed, pack_address;
extern uchar pack_states[][2];
/* 4009: the model check (bit 5) and the peer-balance fault (bit 6) recover here. The bit 5
   case reuses the loop index for its peer loop, as the original does. */
void protection_recover_fault_flags(void) {
    uchar i;
    if (hardware_fault_flags != 0) {
        for (i = 0; i < 8; i++) {
            switch (hardware_fault_flags & 1 << i) {
            case 1:
                if ((power_output_status_flags & 2) != 0 || measurement_current != 0) {
                    positive_current_output_fault_clear_ticks = 0;
                } else if (++positive_current_output_fault_clear_ticks >= 4) {
                    positive_current_output_fault_clear_ticks = 0;
                    hardware_fault_flags &= ~0x1;
                }
                break;
            case 2:
                if ((power_output_status_flags & 4) != 0 || measurement_current != 0) {
                    negative_current_output_fault_clear_ticks = 0;
                } else if (++negative_current_output_fault_clear_ticks >= 4) {
                    negative_current_output_fault_clear_ticks = 0;
                    hardware_fault_flags &= ~0x2;
                }
                break;
            case 4:
                if ((primary_temperature_sensor_faults | auxiliary_temperature_sensor_faults) !=
                    0) {
                    temperature_sensor_fault_clear_ticks = 0;
                } else if (++temperature_sensor_fault_clear_ticks >= 4) {
                    temperature_sensor_fault_clear_ticks = 0;
                    hardware_fault_flags &= ~0x4;
                    precharge_failed = 0; /* 4010 */
                    precharge_step = 0;
                }
                break;
            case 16:
                if (measurement_maximum_cell_voltage < measurement_minimum_cell_voltage + 500 &&
                    measurement_minimum_cell_voltage > 1000 && measurement_pack_voltage > 15000 &&
                    abs(independent_pack_voltage) + 5000 > measurement_pack_voltage &&
                    independent_pack_voltage < measurement_pack_voltage + 5000) {
                    if (++voltage_consistency_fault_clear_ticks >= 4) {
                        voltage_consistency_fault_clear_ticks = 0;
                        hardware_fault_flags &= ~0x10;
                        precharge_failed = 0; /* 4010 */
                        precharge_step = 0;
                    }
                } else {
                    voltage_consistency_fault_clear_ticks = 0;
                }
                break;
            case 32:
                if ((model_code[0] == 'A' && model_code[1] == 'B') ||
                    (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G')) { /* 4010 */
                    if (coordination_register_5 == 0) {
                        transient_fault_clear_ticks = 0;
                    } else {
                        if (++transient_fault_clear_ticks >= 4) {
                            transient_fault_clear_ticks = 0;
                            hardware_fault_flags &= ~0x20;
                            precharge_failed = 0;
                            precharge_step = 0;
                        }
                        for (i = 0; i < 6; i++) {
                            if (peer_records[i].reply_seen == 1 &&
                                ((peer_records[i].identification[0] == 'A' &&
                                  peer_records[i].identification[1] != 'B') ||
                                 (peer_records[i].identification[0] != 'P' &&
                                  peer_records[i].identification[1] != 'B'))) {
                                transient_fault_clear_ticks = 0;
                            }
                        }
                    }
                } else if (model_code[0] == 'P' && model_code[1] == 'B' &&
                           (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
                            model_code[2] == 'M')) { /* 4010: new models clear without the peer scan */
                    if (++transient_fault_clear_ticks >= 4) {
                        transient_fault_clear_ticks = 0;
                        hardware_fault_flags &= ~0x20;
                        precharge_failed = 0;
                        precharge_step = 0;
                    }
                } else if (coordination_register_5 == 0) {
                    if (++transient_fault_clear_ticks >= 4) {
                        transient_fault_clear_ticks = 0;
                        hardware_fault_flags &= ~0x20;
                        precharge_failed = 0;
                        precharge_step = 0;
                    }
                    for (i = 0; i < 6; i++) {
                        if (peer_records[i].reply_seen == 1 &&
                            (peer_records[i].identification[0] == 'A' ||
                             peer_records[i].identification[0] == 'P') &&
                            peer_records[i].identification[1] == 'B') {
                            transient_fault_clear_ticks = 0;
                        }
                    }
                } else {
                    transient_fault_clear_ticks = 0;
                }
                break;
            case 64:
                if (!(pack_states[pack_address][1] & 2)) {
                    hardware_fault_flags &= ~0x40;
                }
                break;
            }
        }
    }
}

/* Clears full-state latch bits after sustained negative current. */
void control_clear_negative_current_latches(void) {
    if ((capacity_latch_flags & 1) || (capacity_latch_flags & 2)) {
        if (measurement_current < -250.0f) {
            capacity_latch_clear_ticks++;
            if (capacity_latch_clear_ticks >= 4) {
                capacity_latch_clear_ticks = 0;
                capacity_latch_flags &= ~0x1;
                capacity_latch_flags &= ~0x2;
                capacity_latch_flags &= ~0x10;
            }
        } else
            capacity_latch_clear_ticks = 0;
    }
}

#define gpio_a_byte_view (*(volatile uchar *)0x40010800)
#define gpio_b_byte_view (*(volatile uchar *)0x40010C00)
#define gpio_c_byte_view (*(volatile uchar *)0x40011000)
/* 4009 replaces the output control with a precharge sequence: the precharge relay (PC8) closes
   first and the main relay (PA15) follows once the bus voltage reaches 80% of the pack's; the
   sequence fails if the bus stays under 4% (a short) or the retry runs out. PB3 is the
   discharge output. */
void control_update_power_outputs(void) {
    if (runtime_timers[65] != '\0') {
        runtime_timer_start(8, 0x14);
        protection_recover_voltage_current();
        protection_recover_temperature();
        control_clear_current_direction_latches();
        protection_recover_fault_flags();
        control_clear_negative_current_latches();
        protection_recover_voltage_limits();
    }
    if (precharge_state == 0 && (pack_states[pack_address][1] & 1)) {
        precharge_step = 0;
        precharge_failed = 0;
        if ((voltage_current_protection_flags & 0x40) && precharge_fail_count < 10) {
            voltage_current_protection_flags &= ~0x40;
            if (runtime_timers[0x60] == 1) {
                runtime_timer_stop(0xc);
            }
        }
    }
    if (precharge_state == 0) {
        if (output_enable_delay >= 25 && (pack_states[pack_address][1] & 1)) {
            if (precharge_step == 0) {
                precharge_state = 1;
            }
            if (precharge_step == 0) {
                if (pack_states[pack_address][0] & 0x80) {
                    precharge_limit = 603;
                } else {
                    precharge_limit = 1203;
                }
                precharge_target = precharge_limit;
            }
        }
    } else if (precharge_state == 1) {
        if ((int)precharge_step >= (int)(precharge_target - 3)) {
            precharge_state = 2;
        }
        if (precharge_timeout_ticks++ >= 4000) {
            precharge_state = 0;
            precharge_timeout_ticks = 0;
        }
    } else if (precharge_failed == 1) {
        if (precharge_release_ticks++ >= 400) {
            precharge_state = 0;
            pack_states[pack_address][1] &= ~1;
            pack_states[pack_address][0] &= ~0x80;
        }
    } else {
        precharge_release_ticks = 0;
    }
    if ((voltage_current_protection_flags & 0x6a) == 0 && /* 4010: was 0x6f */ (temperature_protection_flags & 0x7a) == 0 &&
        (hardware_fault_flags & 0x7c) == 0 && !(current_direction_latch_flags & 4) &&
        !(capacity_latch_flags & 8) && !(extended_limit_flags & 0x12) && /* 4010: was 0x10 */ output_enable_delay >= 25 &&
        !(shutdown_request_flags & 0x10)) {
        if ((int)precharge_step < (int)(precharge_target - 3)) {
            measurement_update_voltage_summary();
            GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
            pa15_output_state = 0;
            power_output_status_flags &= ~4;
            GPIO_SetBits(&gpio_c_byte_view, 0x100);
            pc8_output_state = 1;
            precharge_step++;
            if ((double)auxiliary_voltage_reading < measurement_pack_voltage * 0.04 &&
                precharge_step >= 603) {
                precharge_failed = 1;
                precharge_retry_count = 0;
                control_activity_count = 0;
                voltage_current_protection_flags |= 0x40;
                event_log_build_record(2, 0xe, 0, (uint)(measurement_current / 1000.0f), 1);
                event_log_flush();
                power_output_status_flags &= ~2;
                power_output_status_flags &= ~4;
                GPIO_ResetBits(&gpio_b_byte_view, 8);
                pb3_output_state = 0;
                GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
                pa15_output_state = 0;
                GPIO_ResetBits(&gpio_c_byte_view, 0x100);
                pc8_output_state = 0;
                precharge_fail_count++;
                if (runtime_timers[0x60] == 0) {
                    runtime_timer_start(0xc, 72000);
                }
                if (pack_states[pack_address][1] & 1) {
                    pack_states[pack_address][1] &= ~1;
                }
            }
        } else if (precharge_step <= precharge_target) {
            measurement_update_voltage_summary();
            precharge_step++;
            if ((double)auxiliary_voltage_reading < measurement_pack_voltage * 0.8) {
                if (precharge_step == precharge_target - 2) {
                    precharge_retry_count++;
                }
                /* match: an unread test of the retry count (registers of the target compare) */
                { uint z; z = (uint)(precharge_retry_count == 0); }
                precharge_target = precharge_limit;
                if ((double)auxiliary_voltage_reading < measurement_pack_voltage * 0.04 ||
                    precharge_retry_count >= 2) {
                    precharge_failed = 1;
                    precharge_retry_count = 0;
                    control_activity_count = 0;
                    voltage_current_protection_flags |= 0x40;
                    event_log_build_record(2, 0xe, 0, (uint)(measurement_current / 1000.0f), 2);
                    event_log_flush();
                    power_output_status_flags &= ~2;
                    power_output_status_flags &= ~4;
                    GPIO_ResetBits(&gpio_b_byte_view, 8);
                    pb3_output_state = 0;
                    GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
                    pa15_output_state = 0;
                    GPIO_ResetBits(&gpio_c_byte_view, 0x100);
                    pc8_output_state = 0;
                    precharge_fail_count++;
                    if (runtime_timers[0x60] == 0) {
                        runtime_timer_start(0xc, 72000);
                    }
                    if (pack_states[pack_address][1] & 1) {
                        pack_states[pack_address][1] &= ~1;
                    }
                } else if (pack_states[pack_address][0] & 0x80) {
                    GPIO_SetBits(&gpio_a_byte_view, 0x8000);
                    pa15_output_state = 1;
                    GPIO_SetBits(&gpio_c_byte_view, 0x100);
                    pc8_output_state = 1;
                }
            } else {
                precharge_target = 13;
                if (pack_states[pack_address][0] & 0x80) {
                    GPIO_SetBits(&gpio_a_byte_view, 0x8000);
                    pa15_output_state = 1;
                    GPIO_SetBits(&gpio_c_byte_view, 0x100);
                    pc8_output_state = 1;
                }
            }
            precharge_fault_hold_ticks = 0; /* 4010 */
        } else {
            if (((pack_states[pack_address][1] & 1) && !(pack_states[pack_address][0] & 0x80)) ||
                precharge_step >= precharge_limit + 2) {
                power_output_status_flags &= ~2;
                GPIO_ResetBits(&gpio_b_byte_view, 8);
                pb3_output_state = 0;
                GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
                pa15_output_state = 0;
                GPIO_ResetBits(&gpio_c_byte_view, 0x100);
                pc8_output_state = 0;
                if (precharge_state == 0) {
                    precharge_step = precharge_limit + 1;
                } else {
                    precharge_step = precharge_limit + 2;
                }
                capacity_latch_flags |= 8;
                capacity_latch_flags |= 0x10;
            } else {
                GPIO_ResetBits(&gpio_c_byte_view, 0x100);
                pc8_output_state = 0;
                power_output_status_flags |= 4;
                GPIO_SetBits(&gpio_a_byte_view, 0x8000);
                pa15_output_state = 1;
                precharge_step = precharge_limit + 1;
            }
            if (pack_states[pack_address][1] & 1) {
                pack_states[pack_address][1] &= ~1;
            }
            precharge_failed = 1;
            if (precharge_fault_hold_ticks++ >= 1600) { /* 4010; 4011: was 12000 */
                precharge_fault_hold_ticks = 1600;
                precharge_retry_count = 0;
            }
        }
    } else {
        if (output_enable_delay > 25) {
            output_enable_delay = 100;
        }
        power_output_status_flags &= ~4;
        GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
        pa15_output_state = 0;
        GPIO_ResetBits(&gpio_c_byte_view, 0x100);
        pc8_output_state = 0;
        if (precharge_state != 1 && balance_mode != 2 && precharge_failed == 1) { /* 4010: third test */
            precharge_step = precharge_limit + 1;
        }
        capacity_latch_flags |= 8;
        if (precharge_retry_count != 0) { /* 4011: the retry count also expires with the outputs off */
            if (precharge_fault_hold_ticks++ >= 1600) {
                precharge_fault_hold_ticks = 1600;
                precharge_retry_count = 0;
            }
        }
    }

    if ((voltage_current_protection_flags & 0xd5) == 0 && (temperature_protection_flags & 0x75) == 0 &&
        (hardware_fault_flags & 0x6c) == 0 && /* 4011: was 0x7c */ !(current_direction_latch_flags & 2) &&
        !(capacity_latch_flags & 0x10) && !(capacity_latch_flags & 2) && output_enable_delay >= 25 &&
        !(shutdown_request_flags & 0x10)) {
        power_output_status_flags |= 2;
        GPIO_SetBits(&gpio_b_byte_view, 8);
        pb3_output_state = 1;
    } else {
        power_output_status_flags &= ~2;
        capacity_latch_flags |= 0x10;
        GPIO_ResetBits(&gpio_b_byte_view, 8);
        pb3_output_state = 0;
    }
    /* 4010: any of these faults holds the precharge off */
    if ((voltage_current_protection_flags & 0x2a) != 0 || (temperature_protection_flags & 0x7a) != 0 ||
        (extended_limit_flags & 0x10) || (hardware_fault_flags & 0x7c) != 0) {
        precharge_failed = 1;
    }
}
#undef gpio_a_byte_view
#undef gpio_b_byte_view
#undef gpio_c_byte_view
#undef gpio_b_byte_view
#undef gpio_c_byte_view
#undef gpio_d_byte_view

/* Enters current mode1 and stops its transition timer. */
void control_enter_positive_current_mode(void) {
    if (applied_current_mode != control_current_mode) {
        applied_current_mode = BMS_CURRENT_MODE_POSITIVE;
        power_output_status_flags &= ~0x8;
    }
    runtime_timer_stop(0x1a);
}

/* Enters current mode2 and resets balancing/temperature flags. */
void control_enter_negative_current_mode(void) {
    if (applied_current_mode != control_current_mode) {
        applied_current_mode = BMS_CURRENT_MODE_NEGATIVE;
        power_output_status_flags |= 8;
        power_output_status_flags &= ~0x80;
        afe_balance_mask = 0;
    }
}

/* Enters current mode0 and clears balancing/temperature flags. */
void control_enter_idle_mode(void) {
    if (applied_current_mode != control_current_mode) {
        applied_current_mode = BMS_CURRENT_MODE_IDLE;
        power_output_status_flags &= ~0x8;
        power_output_status_flags &= ~0x80;
        afe_balance_mask = 0;
    }
}

static __inline float read_measured_current(void) {
    return measurement_current;
}

/* Picks the current mode from the measured current. 4010 no longer skips this while a
   protection flag is set. */
void control_update_current_mode(void) {
    if (measurement_current > 250.0f) {
        idle_current_mode_ticks = 0;
        negative_current_mode_ticks = 0;
        if (!(power_output_status_flags & 2)) {
            control_current_mode = BMS_CURRENT_MODE_IDLE;
            return;
        }
        {
            if (control_current_mode != BMS_CURRENT_MODE_POSITIVE &&
                ++positive_current_mode_ticks >= 5) {
                positive_current_mode_ticks = 0;
                control_current_mode = BMS_CURRENT_MODE_POSITIVE;
            }
        }
    } else if (measurement_current < -250.0f) {
        idle_current_mode_ticks = 0;
        positive_current_mode_ticks = 0;
        if (!(power_output_status_flags & 4)) {
            control_current_mode = BMS_CURRENT_MODE_IDLE;
            return;
        }
        {
            if (control_current_mode != BMS_CURRENT_MODE_NEGATIVE &&
                ++negative_current_mode_ticks >= 5) {
                negative_current_mode_ticks = 0;
                control_current_mode = BMS_CURRENT_MODE_NEGATIVE;
            }
        }
    } else {
        positive_current_mode_ticks = 0;
        negative_current_mode_ticks = 0;
        if (control_current_mode != BMS_CURRENT_MODE_IDLE) {
            if (measurement_current < 200.0f && measurement_current > -200.0f) {
                if (++idle_current_mode_ticks >= 5) {
                    idle_current_mode_ticks = 0;
                    control_current_mode = BMS_CURRENT_MODE_IDLE;
                }
            } else
                idle_current_mode_ticks = 0;
        }
    }
}


extern uchar heating_state[4];
extern uchar heating_inhibit;
extern ushort measurement_rated_capacity;

/* New in 4010. Runs four heater state bytes from the lowest temperature, the state of
   charge and the current: 0 heating enabled, 1 discharge stage (its value 1, 2 or 4 depends
   on how cold it is), 2 charge stage, 3 finished or failed, which clears all four on the
   next pass. Below 2 degrees C a discharge stage starts if the state of charge allows it.
   The stage ends at 5 degrees C, or after 1200 passes with discharge current, and the
   charge stage then restores the state of charge. Without enough current a stage gives up
   after 900 passes, and after repeated failures sets byte 3. I found no code in this image
   that sets byte 0. name: the names are mine; "heating" is my reading of the temperature
   limits. */
void control_update_heating(void) {
    ushort temperature;
    int current;
    int capacity;

    if (heating_state[3] == 1) {
        heating_state[2] = 0;
        heating_state[1] = 0;
        heating_state[3] = 0;
        heating_state[0] = 0;
    } else if (heating_inhibit != 0) {
        heating_state[1] = 0;
        heating_state[2] = 0;
    } else {
        temperature = measurement_minimum_temperature;
        current = (int)measurement_current;
        capacity = measurement_rated_capacity / 10;
        if (temperature < 2750) {
            if (heating_low_temperature_ticks < 100) {
                heating_low_temperature_ticks++;
            } else {
                if (temperature <= 2630) {
                    heating_state[2] = 0;
                    heating_state[1] = 0;
                    heating_state[3] = 1;
                }
                if (heating_state[1] == 0) {
                    if (temperature > 2710 && primary_soc >= 33) {
                        heating_state[1] = 1;
                        heating_state[2] = 0;
                        heating_soc_threshold = primary_soc;
                    } else if (temperature > 2680 && primary_soc >= 40) {
                        heating_state[1] = 2;
                        heating_state[2] = 0;
                        heating_soc_threshold = primary_soc;
                    } else if (temperature > 2630 && primary_soc >= 55) {
                        heating_state[1] = 4;
                        heating_state[2] = 0;
                        heating_soc_threshold = primary_soc;
                    } else {
                        heating_state[1] = 0; /* 4011 */
                        heating_state[2] = 0;
                        heating_state[3] = 1;
                    }
                }
            }
        } else {
            heating_low_temperature_ticks = 0;
            if (heating_state[1] != 0) {
                if (heating_discharge_ticks >= 1200 || temperature >= 2780) {
                    heating_discharge_ticks = 0;
                    heating_state[2] = 1;
                    heating_state[1] = 0;
                }
            } else if (heating_state[2] == 0 && primary_soc < 33) {
                heating_state[2] = 2;
                heating_soc_threshold = 33;
            }
        }
        if (heating_state[1] != 0) {
            if (abs(current) >= capacity * 20 && current < 0 && primary_soc > 4) {
                heating_rest_ticks = 0;
                heating_discharge_ticks++;
                heating_retry_count = 0;
            } else {
                heating_discharge_ticks = 0;
                if (heating_rest_ticks++ > 900 || primary_soc <= 4) {
                    heating_rest_ticks = 0;
                    heating_state[2] = 0;
                    heating_state[1] = 0;
                    if (primary_soc <= 4 && temperature < 2750) {
                        shutdown_request_flags |= 2;
                        heating_state[3] = 1;
                    } else if (temperature >= 2750) {
                        heating_state[2] = 1;
                    }
                    if (heating_retry_count++ >= 3) {
                        heating_retry_count = 0;
                        heating_state[3] = 1;
                    }
                }
            }
        } else if (heating_state[2] != 0) {
            if (primary_soc >= heating_soc_threshold && temperature >= 2780) {
                heating_state[2] = 0;
                heating_state[1] = 0; /* 4011 */
                heating_state[0] = 0;
            }
            if (abs(current) >= capacity * 20 && current > 0) {
                heating_charge_retry_count = 0;
                heating_charge_rest_ticks = 0;
                if (primary_soc >= heating_soc_threshold) {
                    if (temperature >= 2780) {
                        heating_state[2] = 0;
                        heating_state[1] = 0; /* 4011 */
                        heating_state[0] = 0;
                    } else {
                        heating_state[1] = 1;
                        if (heating_state[2] == 2) {
                            heating_state[2] = 0;
                            heating_state[1] = 0;
                            heating_state[0] = 0;
                        }
                        heating_state[2] = 0;
                    }
                } else if (temperature >= 2750) {
                    if (primary_soc >= 100) {
                        heating_state[2] = 0;
                        heating_state[1] = 0; /* 4011 */
                        heating_charge_rest_ticks = 0;
                        heating_state[0] = 0;
                    }
                } else if (heating_state[2] == 2) {
                    heating_state[2] = 0;
                    heating_state[1] = 0; /* 4011 */
                    heating_state[3] = 1;
                } else {
                    heating_state[2] = 0;
                    heating_state[1] = 1;
                }
            } else if (heating_charge_rest_ticks++ > 900) {
                heating_state[2] = 0;
                heating_state[1] = 0; /* 4011 */
                heating_charge_rest_ticks = 0;
                if (heating_charge_retry_count++ >= 3) {
                    heating_charge_retry_count = 0;
                    heating_state[3] = 1;
                }
            }
        }
    }
}

/* Dispatches the three current-mode transition handlers. */
void control_apply_current_mode(void) {

    if (control_current_mode == BMS_CURRENT_MODE_IDLE) {
        control_enter_idle_mode();
        return;
    }
    if (control_current_mode != BMS_CURRENT_MODE_POSITIVE) {
        if (control_current_mode == BMS_CURRENT_MODE_NEGATIVE) {
            control_enter_negative_current_mode();
            return;
        }
        return;
    }
    control_enter_positive_current_mode();
    return;
}

#define gpio_a_byte_view (*(volatile uchar *)0x40010800)
#define gpio_b_byte_view (*(volatile uchar *)0x40010C00)
#define gpio_c_byte_view (*(volatile uchar *)0x40011000)
#define coordination_reset_option (*(volatile uchar *)(runtime_timers + 209))

/* Persists state, disables outputs and enters board standby when requested. */
void control_check_shutdown(void) {
    if (coordination_reset_option != '\0') {
        coordination_packet_valid = 0;
        runtime_timer_stop(0x1a);
    }
    if (shutdown_request_flags == 0) {
        shutdown_wait_ticks = 0;
    } else if (shutdown_request_flags != 0x10) {
        if (shutdown_wait_ticks == 0) {
            runtime_timer_stop(0x1a);
            shutdown_in_progress = 1;
            power_output_status_flags |= 0x40;
            power_output_status_flags |= 0x80;
        }
        if (shutdown_wait_ticks++ >= 1000) {
            shutdown_request_flags |= 0x10;
            GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
            pa15_output_state = 0;
            GPIO_ResetBits(&gpio_b_byte_view, 8);
            pb3_output_state = 0;
            GPIO_ResetBits(&gpio_c_byte_view, 0x100);
            pc8_output_state = 0;
            board_set_pb2(0);
            board_set_pa8(0);
            board_initialize_pa0_interrupt();
            board_set_pc9(0);
            eeprom_write_word(6, (ushort)remaining_capacity);
            eeprom_write_word(0x12, (ushort)learned_capacity);
            os_task_delay((uint)(byte)os_task_dly_idx, 100, 10);
            board_enter_standby();
        }
    }
}
#undef gpio_a_byte_view
#undef gpio_b_byte_view
#undef gpio_c_byte_view
#undef coordination_reset_option

#define gpio_a_byte_view (*(volatile uchar *)0x40010800)
#define gpio_b_byte_view (*(volatile uchar *)0x40010C00)
#define gpio_c_byte_view (*(volatile uchar *)0x40011000)
extern ushort task_heartbeat_ticks[7];
void inverter_ascii_task(void);
void inverter_mode2_task(void);
void inverter_mode3_task(void);

void protection_apply_threshold_clamps(void);
extern uchar can1_bus_mode;

/* The control task: start-up, current measurement, the protection cycle, the power outputs,
   the pack control, UART4's slow step, and the inverter protocol task that the CAN bus mode
   selects. In mode 0xFF, once something has been received, the probe moves on every 1000
   passes and falls back to mode 0 after the last protocol. match: I keep the start-up
   delays and the order of the calls as in the image. */
void control_task(void) {

    ushort activity_ticks;
    while (1) {
        os_flags_pend(0);
        activity_ticks = control_activity_ticks;
        if (activity_ticks < 2000 && control_activity_count != 0) {
            control_activity_ticks = activity_ticks + 1;
        } else {
            control_activity_ticks = 0;
            control_activity_count = 0;
        }
        if (control_activity_pending == 1) {
            control_activity_pending = 0;
            control_activity_count = control_activity_count + 1;
        }
        if (settings_initialized == '\0') {
            /* match: dead compare; the extra references make armcc keep both addresses in registers across the loop */
            { unsigned int z; z = (unsigned int)((void *)&settings_initialized != (void *)&can1_bus_mode); }
            settings_startup();
            settings_initialized = '\x01';
        }
        control_apply_current_mode();
        measurement_update_current();
        if (control_startup_ticks < 1000) {
            control_startup_ticks = control_startup_ticks + 1;
        } else if (afe_calibration_ready == '\x01') {
            if (control_activity_count != 0) {
                protection_run_interval = 40;
                protection_run_ticks = 0;
            }
            if (protection_run_ticks++ >= protection_run_interval) {
                protection_run_ticks = 0;
                protection_run_interval = 0;
                measurement_ready = 1;
                protection_cycle();
            }
            control_update_power_outputs();
        } else {
            power_output_status_flags &= ~2;
            capacity_latch_flags |= 8;
            capacity_latch_flags |= 0x10;
            GPIO_ResetBits(&gpio_c_byte_view, 0x100);
            pc8_output_state = 0;
            GPIO_ResetBits(&gpio_a_byte_view, 0x8000);
            pa15_output_state = 0;
            GPIO_ResetBits(&gpio_b_byte_view, 8);
            pb3_output_state = 0;
        }
        pack_balance_and_control();
        if (control_slow_task_divider++ > 4) {
            control_slow_task_divider = 0;
            uart4_protocol_task();
        }
        if (coordination_startup_ticks < 2000) {
            coordination_startup_ticks = coordination_startup_ticks + 1;
        } else {
            coordination_ready = 1;
        }
        if ((settings_initialized == '\x01') && (coordination_ready == 1)) {
            /* 4010: the port follows the CAN bus mode, with a probe that falls back to mode 0 */
            switch (can1_bus_mode) {
            case 0:
                coordination_poll();
                break;
            case 1:
                inverter_ascii_task();
                break;
            case 2:
                inverter_mode2_task();
                break;
            case 3:
                inverter_mode3_task();
                break;
            default: /* 4011: no coordination poll while probing */
                /* match: an unread test of the bus mode (entry load order of &can1_bus_mode) */
                { uint z; z = (uint)(can1_bus_mode == 0); }
                if (can1_bus_mode == 0xff) {
                    ushort count = can_mode_probe_count;
                    if (count > 0xff) {
                        can_mode_probe_ticks++;
                        if (can_mode_probe_ticks % 1000 == 0)
                            can_mode_probe_count = count + 1;
                        if (can_mode_probe_count >= 0x106) {
                            can1_bus_mode = 0;
                            can_mode_probe_ticks = 0;
                            can_mode_probe_count = 0x100;
                        }
                    }
                }
                break;
            }
            if (model_code[0] == 'P' && model_code[1] == 'B' &&
                (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' || model_code[2] == 'M'))
                protection_apply_threshold_clamps();
        }
        control_check_shutdown();
        task_heartbeat_ticks[0] = 0;
        control_scheduler_words[6] = 0;
        control_scheduler_words[5] = 5;
    }
}
#undef gpio_a_byte_view
#undef gpio_b_byte_view
#undef gpio_c_byte_view
