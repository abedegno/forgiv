#include "../../include/bms_settings_constants.h"
#include "../../include/bms_thresholds.h"
/* Battery settings, factory calibration limits and snapshot publication. */
/* at: settings_load_limit_bank 0x0801798C, settings_restore_factory_limits 0x080180AA, snapshot_initialize 0x0801858E, snapshot_publish 0x08018618, settings_clear_counters 0x08018712, protection_debounce_settings 0x2000035B, limit_thresholds 0x200018BC, protection_thresholds 0x200018EC, recovery_thresholds 0x200018D6, model_code 0x20000084, current_adc_options 0x20000108, current_hold_time 0x200000BC, model_current_class 0x20000106, measurement_rated_capacity 0x200001B2, factory_limit_thresholds 0x0803955A, factory_protection_thresholds 0x08039574, factory_recovery_thresholds 0x08039590, measurement_cell_count 0x20000190, snapshots 0x2000186C, compensated_cell_voltages 0x200014D8, temperature_readings 0x20001538, limit_flag_bytes 0x20000332, protection_flag_bytes 0x20000354, measurement_current 0x2000015C, measurement_pack_voltage 0x20000128, remaining_capacity 0x2000019C, full_capacity 0x20000194, cycle_count 0x200000AC, afe_balance_mask 0x200000DA, protection_event_counts 0x20001908, coordination_event_counts 0x20001912, eeprom_read_word 0x0802457E, eeprom_write_word 0x080245A2, __aeabi_memcpy 0x080381EA, coordination_initialize_registers 0x0802341C, coordination_update_registers 0x0802346C, __aeabi_f2iz 0x08039048, __aeabi_f2uiz 0x08039080 */
/* at:  */
/* at: settings_initialize_defaults 0x0801877E, settings_load 0x080188C8, settings_save_limit_bank 0x0801919A, settings_startup 0x08019444 */
/* at: model_code 0x20000084, cycle_count 0x200000AC, full_capacity_recorded 0x200000B4, cycle_count_flags 0x200000B5, pack_address_read 0x200000FC, update_relay_finished 0x200000FD, model_current_class 0x20000106, measurement_cell_count 0x20000190, full_capacity 0x20000194, remaining_capacity 0x2000019C, calibration_offset_2 0x20000174, calibration_marker 0x20000178, learned_capacity 0x2000018C, measurement_rated_capacity 0x200001B2, primary_soc 0x200001B4, displayed_soc 0x200001B5, recovery_soc_reference 0x200001B6, log_index 0x200001B8, event_log_reserved_word 0x200001BA, protection_debounce_settings 0x2000035B, limit_thresholds 0x200018BC, recovery_thresholds 0x200018D6, protection_thresholds 0x200018EC, protection_event_counts 0x20001908, coordination_event_counts 0x20001912 */
/* at: pack_count_setting 0x200001B7, design_capacity 0x20000198, learned_capacity 0x2000018C, calibration_scale_0 0x20000160, calibration_scale_1 0x20000164, calibration_scale_2 0x20000168, calibration_scale_3 0x2000016C, calibration_scale_fixed 0x2000017C, calibration_offset_0 0x20000170, calibration_offset_1 0x20000172, calibration_offset_2 0x20000174, calibration_offset_3 0x20000176, calibration_marker 0x20000178, pc8_output_state 0x20000060, pb3_output_state 0x20000061, pa15_output_state 0x20000062, full_capacity_copy 0x200001A0, remaining_capacity_copy 0x200001A4, capacity_reference 0x200001A8, eeprom_read_value32 0x080245C6, eeprom_write_value32 0x080245E8 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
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
    if (model_family == BMS_MODEL_FAMILY_B) {
        current_adc_options = 0;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 70;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 75;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else {
            model_current_class = 2;
            if (rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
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
        current_adc_options = 1;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 85;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 90;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else if (((((model_variant == BMS_MODEL_VARIANT_W) ||
                      (model_variant == BMS_MODEL_VARIANT_X)) ||
                     (model_variant == BMS_MODEL_VARIANT_Z)) ||
                    (model_variant == BMS_MODEL_VARIANT_F)) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_EXTENDED)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 93;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 93;
        } else {
            model_current_class = 2;
            if (rated_capacity >= BMS_MODEL_CAPACITY_STANDARD) {
                limit_discharge_overcurrent = -90;
                limit_charge_overcurrent = 85;
                protection_discharge_overcurrent = -95;
                protection_charge_overcurrent = 90;
            } else {
                limit_discharge_overcurrent = -(rated_capacity / 200 + 5);
                limit_charge_overcurrent = rated_capacity / 200 + 5;
                protection_discharge_overcurrent = -(rated_capacity / 200 + 10);
                protection_charge_overcurrent = rated_capacity / 200 + 10;
            }
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'F') {
        current_adc_options = 1;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 85;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 90;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 90;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 95;
        } else if (((((model_variant == BMS_MODEL_VARIANT_W) ||
                      (model_variant == BMS_MODEL_VARIANT_X)) ||
                     (model_variant == BMS_MODEL_VARIANT_Z)) ||
                    (model_variant == BMS_MODEL_VARIANT_F)) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_EXTENDED)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -120;
            limit_charge_overcurrent = 120;
            protection_discharge_overcurrent = -130;
            protection_charge_overcurrent = 130;
        } else if ((model_variant == BMS_MODEL_VARIANT_F) && (rated_capacity == 10800)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 70;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 75;
        } else if (model_variant == 'E') {
            model_current_class = 4;
            limit_discharge_overcurrent = -120;
            limit_charge_overcurrent = 120;
            protection_discharge_overcurrent = -130;
            protection_charge_overcurrent = 130;
        } else {
            model_current_class = 4;
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'A') {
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
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'P') {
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
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else {
        current_adc_options = 0;
        model_current_class = 2;
        if (rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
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

/* Loads the factory bank if one is stored. Otherwise it uses the built-in tables, and picks the
   current limits from the model code and rated capacity. */
void settings_restore_factory_limits(void)

{
    uint marker_word;

    marker_word = eeprom_read_word(0x200);
        { unsigned int z; z = (unsigned int)(marker_word == 0); }
    if (marker_word == BMS_LIMIT_BANK_MARKER) {
        settings_load_limit_bank(1);
        return;
    }
    protection_debounce_settings[0] = 10;
    protection_debounce_settings[1] = 10;
    protection_debounce_settings[2] = 10;
    protection_debounce_settings[3] = 10;
    protection_debounce_settings[4] = 10;
    protection_debounce_settings[5] = 10;
    protection_debounce_settings[6] = 4;
    protection_debounce_settings[7] = 6;
    __aeabi_memcpy((uint *)&limit_cell_overvoltage, (uint *)factory_limit_thresholds, 0x1a);
    __aeabi_memcpy((uint *)&protection_cell_overvoltage, (uint *)factory_protection_thresholds, 0x1c);
    __aeabi_memcpy((uint *)&recovery_cell_overvoltage, (uint *)factory_recovery_thresholds, 0x16);
    if (model_family == BMS_MODEL_FAMILY_B) {
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 0x46;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 0x4b;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 0x5d;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 0x5d;
        } else if (rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
            limit_discharge_overcurrent = -31;
            limit_charge_overcurrent = 0x1f;
            protection_discharge_overcurrent = -36;
            protection_charge_overcurrent = 0x24;
        } else {
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 0x46;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 0x4b;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == BMS_MODEL_FAMILY_D) {
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 0x55;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 0x5a;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 0x5d;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 0x5d;
        } else if (((((model_variant == BMS_MODEL_VARIANT_W) ||
                      (model_variant == BMS_MODEL_VARIANT_X)) ||
                     (model_variant == BMS_MODEL_VARIANT_Z)) ||
                    (model_variant == BMS_MODEL_VARIANT_F)) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_EXTENDED)) {
            limit_discharge_overcurrent = -95;
            limit_charge_overcurrent = 0x5d;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 0x5d;
        } else if (rated_capacity >= BMS_MODEL_CAPACITY_STANDARD) {
            {
                int charge_min = -90;
                int charge_max = 0x55;
                int discharge_min = -95;
                int discharge_max = 0x5a;
                limit_discharge_overcurrent = charge_min;
                limit_charge_overcurrent = charge_max;
                protection_discharge_overcurrent = discharge_min;
                protection_charge_overcurrent = discharge_max;
            }
        } else {
            limit_discharge_overcurrent = -(rated_capacity / 200 + 5);
            limit_charge_overcurrent = rated_capacity / 200 + 5;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 10);
            protection_charge_overcurrent = rated_capacity / 200 + 10;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'F') {
        current_adc_options = 1;
        if ((model_variant == BMS_MODEL_VARIANT_G) &&
            (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 1;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 85;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 90;
        } else if ((model_variant == BMS_MODEL_VARIANT_Y) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_STANDARD)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -90;
            limit_charge_overcurrent = 90;
            protection_discharge_overcurrent = -95;
            protection_charge_overcurrent = 95;
        } else if (((((model_variant == BMS_MODEL_VARIANT_W) ||
                      (model_variant == BMS_MODEL_VARIANT_X)) ||
                     (model_variant == BMS_MODEL_VARIANT_Z)) ||
                    (model_variant == BMS_MODEL_VARIANT_F)) &&
                   (rated_capacity == BMS_MODEL_CAPACITY_EXTENDED)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -120;
            limit_charge_overcurrent = 120;
            protection_discharge_overcurrent = -130;
            protection_charge_overcurrent = 130;
        } else if ((model_variant == BMS_MODEL_VARIANT_F) && (rated_capacity == 10800)) {
            model_current_class = 4;
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 70;
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 75;
        } else if (model_variant == 'E') {
            model_current_class = 4;
            limit_discharge_overcurrent = -120;
            limit_charge_overcurrent = 120;
            protection_view()->discharge_overcurrent = -130;
            protection_view()->charge_overcurrent = 130;
        } else {
            model_current_class = 4;
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'A') {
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
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else if (model_family == 'P') {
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
            limit_discharge_overcurrent = -(rated_capacity / 200 + 10);
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    } else {
        if (rated_capacity <= BMS_LOW_CAPACITY_CUTOFF) {
            limit_discharge_overcurrent = -31;
            limit_charge_overcurrent = 0x1f;
            protection_discharge_overcurrent = -36;
            protection_charge_overcurrent = 0x24;
        } else {
            limit_discharge_overcurrent = -70;
            limit_charge_overcurrent = 0x46;
            { unsigned int z; z = (unsigned int)(limit_discharge_overcurrent == protection_discharge_overcurrent); }
            protection_discharge_overcurrent = -75;
            protection_charge_overcurrent = 0x4b;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
        return;
    }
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
    coordination_update_registers();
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
