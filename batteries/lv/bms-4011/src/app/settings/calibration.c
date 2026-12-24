#include "../../include/bms_settings_constants.h"
#include "../../include/bms_thresholds.h"
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: settings_apply_model_presets 0x08018860, capacity_read_full_capacity 0x0801AD26, heating_state 0x2000011F, pb5_output_state 0x20000063, GPIO_ReadInputDataBit 0x08033110, can1_bus_mode 0x2000010F, settings_load_limit_bank 0x08018DC8, settings_restore_factory_limits 0x0801901C, snapshot_initialize 0x08019076, snapshot_publish 0x08019114, settings_clear_counters 0x08019218, protection_debounce_settings 0x200003AF, limit_thresholds 0x2000194C, protection_thresholds 0x2000197C, recovery_thresholds 0x20001966, model_code 0x20000084, current_adc_options 0x20000104, current_hold_time 0x200000BA, model_current_class 0x20000102, measurement_rated_capacity 0x200001B4, factory_limit_thresholds 0x0803B1C2, factory_protection_thresholds 0x0803B1DC, factory_recovery_thresholds 0x0803B1F8, measurement_cell_count 0x20000190, snapshots 0x200018FC, compensated_cell_voltages 0x20001568, temperature_readings 0x200015C8, limit_flag_bytes 0x20000388, protection_flag_bytes 0x200003A8, measurement_current 0x2000015C, measurement_pack_voltage 0x2000012A, remaining_capacity 0x2000019C, full_capacity 0x20000194, cycle_count 0x200000AA, measurement_input_fault_flags 0x200002D0, afe_balance_mask 0x200000D6, protection_event_counts 0x20001998, coordination_event_counts 0x200019A2, eeprom_read_word 0x0802164A, eeprom_write_word 0x0802166E, __aeabi_memcpy 0x08039E52, coordination_initialize_registers 0x080204AC, coordination_update_registers 0x080204FC, __aeabi_f2iz 0x0803ACB0, __aeabi_f2uiz 0x0803ACE8, heating_enabled 0x20000196, settings_initialize_defaults 0x08019284, settings_load 0x080193CC, settings_save_limit_bank 0x0801980C, settings_startup 0x08019ACE, usb_cdc_started 0x2000005B, usb_cdc_timer 0x2000005C, full_capacity_recorded 0x200000B0, cycle_count_flags 0x200000B1, pack_address_read 0x200000F8, update_relay_finished 0x200000F9, peer_mode_one_summary 0x20000150, combined_discharge_current_limit 0x20000154, integrated_current 0x20000158, design_capacity 0x20000198, calibration_offset_2 0x20000174, calibration_marker 0x20000178, learned_capacity 0x2000018C, primary_soc 0x200001B6, displayed_soc 0x200001B7, recovery_soc_reference 0x200001B8, pack_count_setting 0x200001B9, log_index 0x200001BA, event_log_reserved_word 0x200001BC, system_soc 0x200001B2, auxiliary_temperature_sensor_faults 0x200002D2, discharge_overcurrent_retry_count 0x200002D4, calibration_scale_0 0x20000160, calibration_scale_1 0x20000164, calibration_scale_2 0x20000168, calibration_scale_3 0x2000016C, calibration_scale_fixed 0x2000017C, calibration_offset_0 0x20000170, calibration_offset_1 0x20000172, calibration_offset_3 0x20000176, full_capacity_copy 0x200001A0, remaining_capacity_copy 0x200001A4, capacity_reference 0x200001A8, eeprom_read_value32 0x08021692, eeprom_write_value32 0x080216B4, __aeabi_ui2f 0x0803AD58, __aeabi_cfcmple 0x0803AD80, __aeabi_cfrcmple 0x0803AF80, pc8_output_state 0x20000060, pb3_output_state 0x20000061, pa15_output_state 0x20000062 */
/* I follow limit-bank loading, factory presets and snapshot publication here; EEPROM and measurement provide the inputs.
   Entry examples: settings_load_limit_bank, settings_restore_factory_limits, snapshot_initialize.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "bms_settings_types.h"
#define limit_cell_undervoltage BMS_LIMIT_FIELD(limit_thresholds, cell_undervoltage)
#define protection_cell_undervoltage BMS_PROTECTION_FIELD(protection_thresholds, cell_undervoltage)
#define recovery_cell_undervoltage BMS_RECOVERY_FIELD(recovery_thresholds, cell_undervoltage)
#define limit_pack_overvoltage BMS_LIMIT_FIELD(limit_thresholds, pack_overvoltage)
#define protection_pack_overvoltage BMS_PROTECTION_FIELD(protection_thresholds, pack_overvoltage)
#define recovery_pack_overvoltage BMS_RECOVERY_FIELD(recovery_thresholds, pack_overvoltage)
#define limit_pack_undervoltage BMS_LIMIT_FIELD(limit_thresholds, pack_undervoltage)
#define protection_pack_undervoltage BMS_PROTECTION_FIELD(protection_thresholds, pack_undervoltage)
#define recovery_pack_undervoltage BMS_RECOVERY_FIELD(recovery_thresholds, pack_undervoltage)
#define limit_charge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, charge_overcurrent)
#define protection_charge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, charge_overcurrent)
#define limit_discharge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, discharge_overcurrent)
#define limit_cell_overvoltage BMS_LIMIT_FIELD(limit_thresholds, cell_overvoltage)
#define protection_discharge_overcurrent                                                           \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_overcurrent)
#define recovery_cell_overvoltage BMS_RECOVERY_FIELD(recovery_thresholds, cell_overvoltage)
#define protection_cell_overvoltage BMS_PROTECTION_FIELD(protection_thresholds, cell_overvoltage)
#define limit_charge_overtemperature BMS_LIMIT_FIELD(limit_thresholds, charge_overtemperature)
#define protection_charge_overtemperature                                                          \
    BMS_PROTECTION_FIELD(protection_thresholds, charge_overtemperature)
#define recovery_charge_overtemperature                                                            \
    BMS_RECOVERY_FIELD(recovery_thresholds, charge_overtemperature)
#define limit_discharge_overtemperature                                                            \
    BMS_LIMIT_FIELD(limit_thresholds, discharge_overtemperature)
#define protection_discharge_overtemperature                                                       \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_overtemperature)
#define recovery_discharge_overtemperature                                                         \
    BMS_RECOVERY_FIELD(recovery_thresholds, discharge_overtemperature)
#define limit_charge_undertemperature BMS_LIMIT_FIELD(limit_thresholds, charge_undertemperature)
#define protection_charge_undertemperature                                                         \
    BMS_PROTECTION_FIELD(protection_thresholds, charge_undertemperature)
#define recovery_charge_undertemperature                                                           \
    BMS_RECOVERY_FIELD(recovery_thresholds, charge_undertemperature)
#define limit_discharge_undertemperature                                                           \
    BMS_LIMIT_FIELD(limit_thresholds, discharge_undertemperature)
#define protection_discharge_undertemperature                                                      \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_undertemperature)
#define recovery_discharge_undertemperature                                                        \
    BMS_RECOVERY_FIELD(recovery_thresholds, discharge_undertemperature)
#define limit_mosfet_overtemperature BMS_LIMIT_FIELD(limit_thresholds, mosfet_overtemperature)
#define protection_mosfet_overtemperature                                                          \
    BMS_PROTECTION_FIELD(protection_thresholds, mosfet_overtemperature)
#define recovery_mosfet_overtemperature                                                            \
    BMS_RECOVERY_FIELD(recovery_thresholds, mosfet_overtemperature)
#define limit_ambient_overtemperature BMS_LIMIT_FIELD(limit_thresholds, ambient_overtemperature)
#define limit_ambient_undertemperature BMS_LIMIT_FIELD(limit_thresholds, ambient_undertemperature)
#define protection_short_circuit_current                                                           \
    BMS_PROTECTION_FIELD(protection_thresholds, short_circuit_current)
#define protection_ambient_overtemperature                                                         \
    BMS_PROTECTION_FIELD(protection_thresholds, ambient_overtemperature)
#define recovery_ambient_overtemperature                                                           \
    BMS_RECOVERY_FIELD(recovery_thresholds, ambient_overtemperature)
#define protection_ambient_undertemperature                                                        \
    BMS_PROTECTION_FIELD(protection_thresholds, ambient_undertemperature)
#define recovery_ambient_undertemperature                                                          \
    BMS_RECOVERY_FIELD(recovery_thresholds, ambient_undertemperature)
#define model_family model_code[0]
#define rated_capacity measurement_rated_capacity
extern ushort current_hold_time;
#define model_variant model_code[1]

#define model_subvariant model_code[2]
extern uchar can1_bus_mode;

/* Sets the model's current class, profile and current limits from the model code and rated
   capacity, and saves the current limits. Only the PBJ, PBK, PBL and PBM models keep the
   CAN bus mode; every other model goes back to mode 0. In the other modes those models get
   cell overvoltage settings of 3600 and 3650 mV. */
void settings_apply_model_presets(void)
{
    if (model_family == BMS_MODEL_FAMILY_B) {
        can1_bus_mode = 0;
        current_adc_options = 0;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (measurement_rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 70;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 75;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (measurement_rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else {
            model_current_class = 2;
            if (measurement_rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
                limit_discharge_overcurrent = -31;
                limit_charge_overcurrent = 31;
                protection_discharge_overcurrent = -36;
                protection_charge_overcurrent = 36;
            } else {
                limit_discharge_overcurrent = -70;
                limit_charge_overcurrent = 70;
                protection_discharge_overcurrent = -75;
                protection_charge_overcurrent = 75;
            }
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == BMS_MODEL_FAMILY_D) {
        can1_bus_mode = 0;
        current_adc_options = 1;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (measurement_rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 85;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 90;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (measurement_rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else if (((((model_variant == BMS_MODEL_VARIANT_W) ||
                      (model_variant == BMS_MODEL_VARIANT_X)) ||
                     (model_variant == BMS_MODEL_VARIANT_Z)) ||
                    (model_variant == BMS_MODEL_VARIANT_F)) &&
                   (measurement_rated_capacity == BMS_MODEL_CAPACITY_EXTENDED)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else {
            model_current_class = 2;
            if (measurement_rated_capacity >= BMS_MODEL_CAPACITY_STANDARD) {
                limit_discharge_overcurrent = -90;
                limit_charge_overcurrent = 85;
                protection_discharge_overcurrent = -95;
                protection_charge_overcurrent = 90;
            } else {
                limit_discharge_overcurrent = -(measurement_rated_capacity / 200 + 5);
                limit_charge_overcurrent = measurement_rated_capacity / 200 + 5;
                protection_discharge_overcurrent = -(measurement_rated_capacity / 200 + 10);
                protection_charge_overcurrent = measurement_rated_capacity / 200 + 10;
            }
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (((model_family == BMS_MODEL_FAMILY_P) && (model_variant == 'B')) &&
               ((model_subvariant == 'J') || (model_subvariant == 'K') ||
                (model_subvariant == 'L') || (model_subvariant == 'M'))) {
        if (model_subvariant == 'J') {
            model_current_class = 4;
            limit_discharge_overcurrent = -115;
            limit_charge_overcurrent = 115;
            protection_discharge_overcurrent = -125;
            protection_charge_overcurrent = 125;
        } else if (model_subvariant == 'K') {
            model_current_class = 4;
            limit_discharge_overcurrent = -180;
            limit_charge_overcurrent = 180;
            protection_discharge_overcurrent = -200;
            protection_charge_overcurrent = 200;
        } else if (model_subvariant == 'L') {
            model_current_class = 4;
            limit_discharge_overcurrent = -180;
            limit_charge_overcurrent = 180;
            protection_discharge_overcurrent = -200;
            protection_charge_overcurrent = 200;
        } else if (model_subvariant == 'M') {
            model_current_class = 4;
            limit_discharge_overcurrent = -115;
            limit_charge_overcurrent = 115;
            protection_discharge_overcurrent = -125;
            protection_charge_overcurrent = 125;
        } else {
            model_current_class = 4;
            limit_discharge_overcurrent = -(measurement_rated_capacity / 200 + 10);
            limit_charge_overcurrent = measurement_rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(measurement_rated_capacity / 200 + 15);
            protection_charge_overcurrent = measurement_rated_capacity / 200 + 15;
        }
        limit_cell_undervoltage = 2800;
        protection_cell_undervoltage = 2600;
        recovery_cell_undervoltage = 2700;
        eeprom_write_word(0x8a, (uint)limit_cell_undervoltage);
        eeprom_write_word(0x8c, (uint)protection_cell_undervoltage);
        eeprom_write_word(0x8e, (uint)recovery_cell_undervoltage);
        limit_pack_undervoltage = 45200;
        protection_pack_undervoltage = 44800;
        recovery_pack_undervoltage = 46100;
        eeprom_write_word(0x9a, (uint)limit_pack_undervoltage);
        eeprom_write_word(0x9c, (uint)protection_pack_undervoltage);
        eeprom_write_word(0x9e, (uint)recovery_pack_undervoltage);
        protection_pack_overvoltage = 57600;
        recovery_pack_overvoltage = 54000;
        eeprom_write_word(0x94, (uint)protection_pack_overvoltage);
        eeprom_write_word(0x96, (uint)recovery_pack_overvoltage);
        limit_charge_undertemperature = 2750;
        protection_charge_undertemperature = 2730;
        recovery_charge_undertemperature = 2760;
        eeprom_write_word(0xba, (uint)limit_charge_undertemperature);
        eeprom_write_word(0xbc, (uint)protection_charge_undertemperature);
        eeprom_write_word(0xbe, (uint)recovery_charge_undertemperature);
        limit_charge_overtemperature = 3280;
        protection_charge_overtemperature = 3310;
        recovery_charge_overtemperature = 3280;
        eeprom_write_word(0xae, (uint)limit_charge_overtemperature);
        eeprom_write_word(0xb0, (uint)protection_charge_overtemperature);
        eeprom_write_word(0xb2, (uint)recovery_charge_overtemperature);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        eeprom_write_word(0xa6, (uint)protection_debounce_settings[4]);
        eeprom_write_word(0xac, (uint)protection_debounce_settings[5]);
        if (can1_bus_mode != 0) { /* 4011: inverter bus modes get lower cell overvoltage settings */
            limit_cell_overvoltage = 3600;
            protection_cell_overvoltage = 3650;
        }
        return;
    } else if (model_family == 'A') {
        can1_bus_mode = 0;
        current_adc_options = 1;
        if (model_variant == 'B') {
            model_current_class = 4;
            limit_discharge_overcurrent = -125;
            limit_charge_overcurrent = 110;
            protection_discharge_overcurrent = -130;
            protection_charge_overcurrent = 115;
            current_hold_time = 1000;
        } else if (model_variant == 'C') {
            model_current_class = 4;
            limit_discharge_overcurrent = -110;
            limit_charge_overcurrent = 100;
            protection_discharge_overcurrent = -120;
            protection_charge_overcurrent = 110;
            current_hold_time = 500;
        } else if (model_variant == 'H') {
            model_current_class = 4;
            limit_discharge_overcurrent = -160;
            limit_charge_overcurrent = 150;
            protection_discharge_overcurrent = -180;
            protection_charge_overcurrent = 180;
            current_hold_time = 1000;
        } else {
            model_current_class = 2;
            limit_discharge_overcurrent = -(measurement_rated_capacity / 200 + 10);
            limit_charge_overcurrent = measurement_rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(measurement_rated_capacity / 200 + 15);
            protection_charge_overcurrent = measurement_rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if ((model_family == 'P') && (model_subvariant == 'G')) {
        can1_bus_mode = 0; /* 4011 */
        current_adc_options = 1;
        if (model_variant == 'B') {
            model_current_class = 4;
            limit_discharge_overcurrent = -125;
            limit_charge_overcurrent = 110;
            protection_discharge_overcurrent = -130;
            protection_charge_overcurrent = 115;
            current_hold_time = 1000;
        } else {
            model_current_class = 2;
            limit_discharge_overcurrent = -(measurement_rated_capacity / 200 + 10);
            limit_charge_overcurrent = measurement_rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(measurement_rated_capacity / 200 + 15);
            protection_charge_overcurrent = measurement_rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else {
        can1_bus_mode = 0;
        current_adc_options = 0;
        model_current_class = 2;
        if (measurement_rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
            limit_discharge_overcurrent = -31;
            limit_charge_overcurrent = 31;
            protection_discharge_overcurrent = -36;
            protection_charge_overcurrent = 36;
        } else {
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 70;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 75;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    }
}

/* Reads one bank of limits from EEPROM: the working bank at 0x80, or the factory bank at 0x200
   when factory_bank is nonzero. */
void settings_load_limit_bank(int factory_bank)

{
    uint stored_word;
    short bank_offset;

    if (factory_bank == 0) {
        bank_offset = 0x80;
    } else {
        bank_offset = 0x200;
    }
    stored_word = eeprom_read_word(bank_offset + 2);
    limit_cell_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 4);
    protection_cell_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 6);
    recovery_cell_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 8);
    protection_debounce_settings[0] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 10);
    limit_cell_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0xc);
    protection_cell_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0xe);
    recovery_cell_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x10);
    protection_debounce_settings[1] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x12);
    limit_pack_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x14);
    protection_pack_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x16);
    recovery_pack_overvoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x18);
    protection_debounce_settings[2] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x1a);
    limit_pack_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x1c);
    protection_pack_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x1e);
    recovery_pack_undervoltage = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x20);
    protection_debounce_settings[3] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x22);
    limit_charge_overcurrent = (ushort)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x24);
    protection_charge_overcurrent = (ushort)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x26);
    protection_debounce_settings[4] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x28);
    limit_discharge_overcurrent = (ushort)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x2a);
    protection_discharge_overcurrent = (ushort)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x2c);
    protection_debounce_settings[5] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x2e);
    limit_charge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x30);
    protection_charge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x32);
    recovery_charge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x34);
    limit_discharge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x36);
    protection_discharge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x38);
    recovery_discharge_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x3a);
    limit_charge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x3c);
    protection_charge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x3e);
    recovery_charge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x40);
    limit_discharge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x42);
    protection_discharge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x44);
    recovery_discharge_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x46);
    limit_mosfet_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x48);
    protection_mosfet_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x4a);
    recovery_mosfet_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x4c);
    limit_ambient_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x4e);
    limit_ambient_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x50);
    protection_short_circuit_current = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x52);
    protection_debounce_settings[6] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x54);
    protection_debounce_settings[7] = (undefined1)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x70);
    protection_ambient_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x72);
    recovery_ambient_overtemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x74);
    protection_ambient_undertemperature = (undefined2)stored_word;
    stored_word = eeprom_read_word(bank_offset + 0x76);
    recovery_ambient_undertemperature = (undefined2)stored_word;
    settings_apply_model_presets();
}

#undef limit_cell_undervoltage
#undef protection_cell_undervoltage
#undef recovery_cell_undervoltage
#undef limit_pack_overvoltage
#undef protection_pack_overvoltage
#undef recovery_pack_overvoltage
#undef limit_pack_undervoltage
#undef protection_pack_undervoltage
#undef recovery_pack_undervoltage
#undef limit_charge_overcurrent
#undef protection_charge_overcurrent
#undef limit_discharge_overcurrent
#undef limit_cell_overvoltage
#undef protection_discharge_overcurrent
#undef recovery_cell_overvoltage
#undef protection_cell_overvoltage
#undef limit_charge_overtemperature
#undef protection_charge_overtemperature
#undef recovery_charge_overtemperature
#undef limit_discharge_overtemperature
#undef protection_discharge_overtemperature
#undef recovery_discharge_overtemperature
#undef limit_charge_undertemperature
#undef protection_charge_undertemperature
#undef recovery_charge_undertemperature
#undef limit_discharge_undertemperature
#undef protection_discharge_undertemperature
#undef recovery_discharge_undertemperature
#undef limit_mosfet_overtemperature
#undef protection_mosfet_overtemperature
#undef recovery_mosfet_overtemperature
#undef limit_ambient_overtemperature
#undef limit_ambient_undertemperature
#undef protection_short_circuit_current
#undef protection_ambient_overtemperature
#undef recovery_ambient_overtemperature
#undef protection_ambient_undertemperature
#undef recovery_ambient_undertemperature
#undef model_family
#undef rated_capacity
#undef model_variant
#define model_family model_code[0]
#define rated_capacity measurement_rated_capacity
#define limit_discharge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, discharge_overcurrent)
#define limit_charge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, charge_overcurrent)
#define protection_discharge_overcurrent                                                           \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_overcurrent)
#define protection_charge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, charge_overcurrent)
#define model_variant model_code[1]
#define limit_cell_overvoltage BMS_LIMIT_FIELD(limit_thresholds, cell_overvoltage)
#define recovery_cell_overvoltage BMS_RECOVERY_FIELD(recovery_thresholds, cell_overvoltage)
#define protection_cell_overvoltage BMS_PROTECTION_FIELD(protection_thresholds, cell_overvoltage)

static __inline BmsProtectionThresholds *protection_view(void) { return (BmsProtectionThresholds *)protection_thresholds; }

/* Loads the factory bank if one is stored. Otherwise it uses the built-in tables and then
   applies the model presets. */
void settings_restore_factory_limits(void)

{
    uint marker_word;

    marker_word = eeprom_read_word(0x200);
    if (marker_word == BMS_LIMIT_BANK_MARKER) {
        settings_load_limit_bank(1);
        return;
    }
    protection_debounce_settings[0] = 10;
    protection_debounce_settings[1] = 10;
    protection_debounce_settings[2] = 10;
    protection_debounce_settings[3] = 10;
    protection_debounce_settings[4] = 30;
    protection_debounce_settings[5] = 30;
    protection_debounce_settings[6] = 4;
    protection_debounce_settings[7] = 6;
    __aeabi_memcpy((uint *)&limit_cell_overvoltage, (uint *)factory_limit_thresholds, 0x1a);
    __aeabi_memcpy((uint *)&protection_cell_overvoltage, (uint *)factory_protection_thresholds, 0x1c);
    __aeabi_memcpy((uint *)&recovery_cell_overvoltage, (uint *)factory_recovery_thresholds, 0x16);
    settings_apply_model_presets();
}

#undef model_family
#undef rated_capacity
#undef limit_discharge_overcurrent
#undef limit_charge_overcurrent
#undef protection_discharge_overcurrent
#undef protection_charge_overcurrent
#undef model_variant
#undef limit_cell_overvoltage
#undef recovery_cell_overvoltage
#undef protection_cell_overvoltage
/* Clears a snapshot and sets its cell and temperature counts. 0xAAA is 0 degrees C in tenths of
   a kelvin. */
void snapshot_initialize(int index) {
    uchar i;
    BmsSnapshot *p;
    (p = &snapshots[index])->active = 0;
    p->cell_count = (*(uchar *)(((uchar *)&measurement_cell_count) + 0));
    for (i = 0; i < p->cell_count; i++)
        p->cells[i] = 0;
    i = 5;
    p->temp_count = i;
    for (i = 0; i < p->temp_count; i++)
        p->temperatures[i] = 0xaaa;
    snapshots[index].voltage = 0;
    snapshots[index].current = 0;
    snapshots[index].soc = 0;
    snapshots[index].config = 3;
    snapshots[index].capacity = 0;
    snapshots[index].cycles = 0;
    snapshots[index].rated = 0;
    snapshots[index].flags[0] = 0;
    snapshots[index].flags[1] = 0;
    snapshots[index].flags[2] = 0;
    snapshots[index].flags[3] = 0;
    snapshots[index].flags[4] = 0;
    snapshots[index].flags[5] = 0;
    snapshots[index].flags[6] = 0;
    snapshots[index].flags[7] = 0;
    snapshots[index].flags[8] = 0;
    coordination_initialize_registers();
}
#define rated_capacity measurement_rated_capacity

extern volatile uchar limit_flag_bytes[];
extern volatile uchar protection_flag_bytes[];

/* Copies the current measurements and flags into snapshot 0. Current is stored in units of 10
   mA. */
void snapshot_publish(void)

{
    uint snapshot_value;
    short current_word;

    if ((limit_flag_bytes[0] == '\0') && (limit_flag_bytes[1] == '\0')) {
        (*(uchar *)(((uchar *)snapshots) + 0)) = 0;
    } else {
        (*(uchar *)(((uchar *)snapshots) + 0)) = 1;
    }
    for (snapshot_value = 0; snapshot_value < (*(uchar *)(((uchar *)snapshots) + 1));
         snapshot_value = snapshot_value + 1 & 0xff) {
        (&(*(ushort *)(((uchar *)snapshots) + 2)))[snapshot_value] = compensated_cell_voltages[snapshot_value];
    }
    for (snapshot_value = 0; snapshot_value < (*(uchar *)(((uchar *)snapshots) + 34));
         snapshot_value = snapshot_value + 1 & 0xff) {
        (&(*(ushort *)(((uchar *)snapshots) + 36)))[snapshot_value] = temperature_readings[snapshot_value];
    }
    if (measurement_current > 0.0f && measurement_current < 5000.0f) {
        current_word = __aeabi_f2iz((measurement_current + 50.0f) / 10.0f);
        (*(ushort *)(((uchar *)snapshots) + 56)) = (undefined2)current_word;
    } else if (measurement_current < 0.0f && measurement_current > -5000.0f) {
        current_word = __aeabi_f2iz((measurement_current - 50.0f) / 10.0f);
        (*(ushort *)(((uchar *)snapshots) + 56)) = (undefined2)current_word;
    } else {
        current_word = __aeabi_f2iz(measurement_current / 10.0f);
        (*(ushort *)(((uchar *)snapshots) + 56)) = (undefined2)current_word;
    }
    (*(ushort *)(((uchar *)snapshots) + 58)) = measurement_pack_voltage;
    snapshot_value = __aeabi_f2uiz(remaining_capacity);
    (*(ushort *)(((uchar *)snapshots) + 60)) = (undefined2)snapshot_value;
    (*(uchar *)(((uchar *)snapshots) + 62)) = 3;
    snapshot_value = __aeabi_f2uiz(full_capacity);
    (*(ushort *)(((uchar *)snapshots) + 64)) = (undefined2)snapshot_value;
    (*(ushort *)(((uchar *)snapshots) + 66)) = cycle_count;
    (*(ushort *)(((uchar *)snapshots) + 68)) = rated_capacity;
    (*(uchar *)(((uchar *)snapshots) + 70)) = protection_flag_bytes[0];
    (*(uchar *)(((uchar *)snapshots) + 71)) = protection_flag_bytes[1];
    (*(uchar *)(((uchar *)snapshots) + 72)) = protection_flag_bytes[2];
    (*(uchar *)(((uchar *)snapshots) + 73)) = protection_flag_bytes[3];
    (*(uchar *)(((uchar *)snapshots) + 74)) = protection_flag_bytes[4];
    (*(uchar *)(((uchar *)snapshots) + 75)) = (undefined1)afe_balance_mask;
    (*(uchar *)(((uchar *)snapshots) + 76)) = (undefined1)((ushort)afe_balance_mask >> 8);
    (*(uchar *)(((uchar *)snapshots) + 77)) = limit_flag_bytes[0];
    (*(uchar *)(((uchar *)snapshots) + 78)) = limit_flag_bytes[1];
    if (can1_bus_mode == 0) {
        coordination_update_registers();
    }
    return;
}

#undef rated_capacity

/* Clears the protection and coordination event counts in RAM and EEPROM. */
void settings_clear_counters(void)

{
    uchar event_index;

    protection_event_counts[4] = 0;
    protection_event_counts[3] = 0;
    protection_event_counts[2] = 0;
    protection_event_counts[1] = 0;
    protection_event_counts[0] = 0;
    eeprom_write_word(100, 0);
    eeprom_write_word(0x66, 0);
    eeprom_write_word(0x68, 0);
    eeprom_write_word(0x6a, 0);
    eeprom_write_word(0x6c, 0);
    coordination_event_counts[0] = 0;
    coordination_event_counts[1] = 0;
    coordination_event_counts[2] = 0;
    coordination_event_counts[3] = 0;
    coordination_event_counts[4] = 0;
    coordination_event_counts[5] = 0;
    coordination_event_counts[6] = 0;
    coordination_event_counts[7] = 0;
    coordination_event_counts[8] = 0;
    coordination_event_counts[9] = 0;
    coordination_event_counts[10] = 0;
    coordination_event_counts[11] = 0;
    coordination_event_counts[12] = 0;
    event_index = 0;
    do {
        eeprom_write_word(event_index * 2 + 0x500, 0);
        event_index = event_index + 1 & 0xff;
    } while (event_index < 0xd);
    return;
}

#include "settings_core.inc"
