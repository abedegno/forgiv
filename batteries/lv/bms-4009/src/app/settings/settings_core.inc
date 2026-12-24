/* The settings half of calibration.c's unit, kept in its own file: in 4009 one source file
   holds both (their literal pools are shared). Its at: lines are in calibration.c. */
/* One object, one symbol: the two halves share one literal pool, and armcc shares a pool
   entry only between uses of the same symbol. */
#include "../../include/bms_settings_constants.h"
#include "../../include/bms_thresholds.h"
/* Settings load from EEPROM, defaults and model temperature limits. */
/* I follow settings defaults, model presets, persistence and startup here. Calibration and the control tasks consume the shared fields.
   Entry examples: settings_initialize_defaults, settings_load, settings_save_limit_bank.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/stdperiph_types.h"
extern uchar model_code[];
extern ushort cycle_count;
extern uchar full_capacity_recorded;
extern uchar cycle_count_flags;
extern uchar pack_address_read;
extern uchar update_relay_finished;
extern uchar measurement_cell_count;
extern float full_capacity;
extern float remaining_capacity;
extern float learned_capacity;
extern uchar primary_soc;
extern uchar displayed_soc;
extern uchar recovery_soc_reference;
extern ushort log_index;
extern ushort event_log_reserved_word;
extern uchar protection_debounce_settings[];
extern ushort recovery_thresholds[];
extern ushort protection_event_counts[];
extern ushort coordination_event_counts[];
void settings_clear_counters(void);
uint eeprom_read_word(ushort);
void eeprom_write_word(ushort, ushort);
uint eeprom_write_value32(uint, float);
float eeprom_read_value32(uint);
void GPIO_ResetBits(void *, ushort);
void runtime_timer_start(int, undefined4);
void runtime_timer_stop(int);
void settings_load_limit_bank(int);
void settings_restore_factory_limits(void);
void snapshot_initialize(int);
void snapshot_publish(void);
void coordination_record_event(int);
void board_set_pc9(int);
void settings_initialize_defaults();
void settings_startup();
void settings_save_limit_bank(int factory_bank);
void settings_load();
extern uchar pack_count_setting;
extern float remaining_capacity, full_capacity, design_capacity, learned_capacity;
extern float calibration_scale_0, calibration_scale_1, calibration_scale_2, calibration_scale_3;
extern float calibration_scale_fixed;
extern short calibration_offset_0, calibration_offset_1, calibration_offset_2, calibration_offset_3;
extern ushort calibration_marker;
extern volatile uchar protection_flag_bytes[];
extern volatile uchar limit_flag_bytes[];
extern uchar pc8_output_state, pb3_output_state, pa15_output_state;
extern float full_capacity_copy, remaining_capacity_copy, capacity_reference;
extern ushort current_hold_time;
float capacity_read_full_capacity(void);

#define model_family (model_code[0])
#define model_variant (model_code[1])

/* Writes the default settings the first time the board runs, when the marker at address 0 is
   missing. */
void settings_initialize_defaults() {
    uchar model_word_index;

    model_word_index = 0;
    eeprom_write_word(BMS_EEPROM_RESET_MARKER, 0);
    if ((eeprom_read_word(0)) != BMS_SETTINGS_MARKER) {
        eeprom_write_word(2, 0);
        eeprom_write_word(4, 1);
        eeprom_write_word(6, 0x11c6);
        eeprom_write_word(8, 16000);
        eeprom_write_word(10, 0);
        eeprom_write_word(0xc, 16000);
        eeprom_write_word(0xe, 0);
        eeprom_write_word(0x10, 0);
        eeprom_write_word(0x12, 0x11c6);
        eeprom_write_word(0x14, 0);
        eeprom_write_word(0x16, 0);
        eeprom_write_word(0x18, 0x60);
        eeprom_write_word(0x1c, 0xce4);
        eeprom_write_word(0x1e, 0xce4);
        eeprom_write_value32(0x20, 1.0f);
        eeprom_write_value32(0x24, 1.0f);
        eeprom_write_value32(0x28, 1.0f);
        eeprom_write_value32(0x2c, 1.0f);
        eeprom_write_word(0x30, 0);
        eeprom_write_word(0x32, 0x10);
        eeprom_write_word(0x34, 0);
        eeprom_write_word(0x38, 0x10);
        eeprom_write_word(0x3a, 0);
        do {
            eeprom_write_word((ushort)(model_word_index << 1) + 0x3c,
                              ((uint)(&model_family)[model_word_index * 2] << 8) +
                                  (&model_variant)[model_word_index * 2]);
            model_word_index = model_word_index + 1 & 0xff;
        } while (model_word_index < 10);
        eeprom_write_word(0x6e, 0);
        eeprom_write_word(0x70, 0);
        eeprom_write_word(0x72, 0);
        eeprom_write_word(0x74, 0);
        eeprom_write_word(0x76, 0);
        settings_clear_counters();
        eeprom_write_word(0, BMS_SETTINGS_MARKER);
        return;
    }
    return;
}
#undef model_family
#undef model_variant

#define model_family (model_code[0])
#define model_variant (model_code[1])
extern ushort model_current_class;
extern ushort measurement_rated_capacity;
#define rated_capacity measurement_rated_capacity
extern ushort limit_thresholds[];
#define limit_charge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, charge_overcurrent)
#define limit_discharge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, discharge_overcurrent)
extern ushort protection_thresholds[];
#define protection_charge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, charge_overcurrent)
#define protection_discharge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, discharge_overcurrent)

/* Loads the settings from EEPROM and replaces values that are out of range. The current limits
   are set from the model code and rated capacity and written back, so the stored ones are not
   used. */
void settings_load() {
    uint stored_word;
    uchar model_word_index;

    model_word_index = 0;
    pack_count_setting = (undefined1)(eeprom_read_word(2));
    full_capacity_recorded = (undefined1)(eeprom_read_word(4));
    remaining_capacity = ((float)((eeprom_read_word(6))));
    full_capacity = ((float)((eeprom_read_word(8))));
    cycle_count = (undefined2)(eeprom_read_word(10));
    stored_word = eeprom_read_word(0xc);
    rated_capacity = (ushort)stored_word;
    if (stored_word == 0) {
        rated_capacity = 0x157c;
    }
    design_capacity = ((float)((eeprom_read_word(0xe))));
    cycle_count_flags = (undefined1)(eeprom_read_word(0x10));
    stored_word = eeprom_read_word(0x12);
    if ((float)stored_word > full_capacity) {
        learned_capacity = remaining_capacity;
    } else {
        learned_capacity = (float)stored_word;
    }
    log_index = (undefined2)(eeprom_read_word(0x14));
    event_log_reserved_word = (undefined2)(eeprom_read_word(0x16));
    recovery_soc_reference = (byte)(eeprom_read_word(0x18));
    if ((uint)(recovery_soc_reference - 0x4b) >= 0x16) {
        recovery_soc_reference = 0x60;
    }
    stored_word = eeprom_read_word(0x76);
    calibration_marker = (undefined2)stored_word;
    if (stored_word == 0xa5a5) {
        calibration_scale_0 = eeprom_read_value32(0x20);
        if (calibration_scale_0 < 0.8f || calibration_scale_0 > 1.5f) {
            calibration_scale_0 = 1.0f;
            { unsigned int z; z = (unsigned int)(rated_capacity == 120); }
        }
        calibration_scale_1 = eeprom_read_value32(0x24);
        if (calibration_scale_1 < 0.8f || calibration_scale_1 > 1.5f) {
            calibration_scale_1 = 1.0f;
        }
        calibration_scale_2 = eeprom_read_value32(0x28);
        if (calibration_scale_2 < 0.8f || calibration_scale_2 > 1.5f) {
            calibration_scale_2 = 1.0f;
        }
        calibration_scale_3 = eeprom_read_value32(0x2c);
        if (calibration_scale_3 < 0.8f || calibration_scale_3 > 1.5f) {
            calibration_scale_3 = 1.0f;
        }
        calibration_offset_0 = (short)(eeprom_read_word(0x6e));
        if (calibration_offset_0 < -20000 || calibration_offset_0 > 20000) {
            calibration_offset_0 = 0;
        }
        calibration_offset_1 = (short)(eeprom_read_word(0x70));
        if (calibration_offset_1 < -20000 || calibration_offset_1 > 20000) {
            calibration_offset_1 = 0;
        }
        calibration_offset_2 = (short)(eeprom_read_word(0x72));
        if (calibration_offset_2 < -20000 || calibration_offset_2 > 20000) {
            calibration_offset_2 = 0;
        }
        calibration_offset_3 = (short)(eeprom_read_word(0x74));
        if (calibration_offset_3 < -20000 || calibration_offset_3 > 20000) {
            calibration_offset_3 = 0;
        }
    } else {
        calibration_scale_0 = 1.0f;
        calibration_scale_1 = 1.0f;
        calibration_scale_2 = 1.0f;
        calibration_scale_3 = 1.0f;
        calibration_offset_0 = 0;
        calibration_offset_1 = 0;
        calibration_offset_2 = 0;
        calibration_offset_3 = 0;
    }
    calibration_scale_fixed = 1.0f;
    protection_flag_bytes[5] = (undefined1)(eeprom_read_word(0x30));
    protection_flag_bytes[3] = (byte)(eeprom_read_word(0x38)) & 0x79;
    protection_flag_bytes[6] = (undefined1)(eeprom_read_word(0x3a));
    stored_word = eeprom_read_word(0x32);
    measurement_cell_count = (undefined1)stored_word;
    if ((stored_word & 0xff) - 8 >= 9) {
        measurement_cell_count = 0x10;
    }
    do {
        stored_word = eeprom_read_word((ushort)(model_word_index << 1) + 0x3c);
        (&model_family)[model_word_index * 2] = (char)(stored_word >> 8);
        (&model_variant)[model_word_index * 2] = (char)stored_word;
        { unsigned int z; z = (unsigned int)(stored_word == 0); }
        model_word_index = model_word_index + 1 & 0xff;
    } while (model_word_index < 10);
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
                { unsigned int z; z = (unsigned int)(protection_charge_overcurrent == 130); }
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
            { unsigned int z; z = (unsigned int)(rated_capacity == model_current_class); }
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
            { unsigned int z; z = (unsigned int)(model_current_class == 2); }
            limit_charge_overcurrent = rated_capacity / 200 + 10;
            protection_discharge_overcurrent = -(rated_capacity / 200 + 15);
            protection_charge_overcurrent = rated_capacity / 200 + 15;
            current_hold_time = 500;
        }
        eeprom_write_word(BMS_EEPROM_DISCHARGE_LIMIT, (uint)limit_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_DISCHARGE_PROTECTION, (uint)protection_discharge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_LIMIT, (uint)limit_charge_overcurrent);
        eeprom_write_word(BMS_EEPROM_CHARGE_PROTECTION, (uint)protection_charge_overcurrent);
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
    }
    protection_event_counts[4] = (undefined2)(eeprom_read_word(100));
    protection_event_counts[3] = (undefined2)(eeprom_read_word(0x66));
    protection_event_counts[2] = (undefined2)(eeprom_read_word(0x68));
    protection_event_counts[1] = (undefined2)(eeprom_read_word(0x6a));
    protection_event_counts[0] = (undefined2)(eeprom_read_word(0x6c));
    coordination_event_counts[0] = (undefined2)(eeprom_read_word(0x500));
    coordination_event_counts[1] = (undefined2)(eeprom_read_word(0x502));
    coordination_event_counts[2] = (undefined2)(eeprom_read_word(0x504));
    coordination_event_counts[3] = (undefined2)(eeprom_read_word(0x506));
    coordination_event_counts[4] = (undefined2)(eeprom_read_word(0x508));
    coordination_event_counts[5] = (undefined2)(eeprom_read_word(0x50a));
    coordination_event_counts[6] = (undefined2)(eeprom_read_word(0x50c));
    coordination_event_counts[7] = (undefined2)(eeprom_read_word(0x50e));
    coordination_event_counts[8] = (undefined2)(eeprom_read_word(0x510));
    coordination_event_counts[9] = (undefined2)(eeprom_read_word(0x512));
    coordination_event_counts[10] = (undefined2)(eeprom_read_word(0x514));
    coordination_event_counts[11] = (undefined2)(eeprom_read_word(0x516));
    coordination_event_counts[12] = (undefined2)(eeprom_read_word(0x518));
    if ((((float)((uint)rated_capacity))) < full_capacity) {
        if (((model_family == BMS_MODEL_FAMILY_B) && (model_variant == BMS_MODEL_VARIANT_G)) ||
            ((model_family == BMS_MODEL_FAMILY_D && ((model_variant == BMS_MODEL_VARIANT_G ||
                                                      (model_variant == BMS_MODEL_VARIANT_Y)))))) {
            if (full_capacity > 17300.0f) {
                full_capacity = 17300.0f;
            }
        } else if ((model_family == BMS_MODEL_FAMILY_D) &&
                   ((((model_variant == BMS_MODEL_VARIANT_X ||
                       (model_variant == BMS_MODEL_VARIANT_Z)) ||
                      (model_variant == BMS_MODEL_VARIANT_W)) ||
                     (model_variant == BMS_MODEL_VARIANT_F)))) {
            if (full_capacity > 20000.0f) {
                full_capacity = 20000.0f;
            }
        } else if ((model_family == 'A') && (model_variant == 'H')) {
            if (full_capacity > 20000.0f) {
                full_capacity = 20000.0f;
            }
        } else if (((float)((uint)rated_capacity + 400)) < full_capacity) {
            full_capacity = ((float)((uint)rated_capacity + 400));
        }
    }
    full_capacity_copy = full_capacity;
    remaining_capacity_copy = remaining_capacity;
    capacity_reference = capacity_read_full_capacity();
    if (full_capacity > capacity_reference) {
        full_capacity = capacity_reference;
    }
}
#undef model_family
#undef model_variant
#undef rated_capacity
#undef limit_charge_overcurrent
#undef limit_discharge_overcurrent
#undef protection_charge_overcurrent
#undef protection_discharge_overcurrent

extern ushort limit_thresholds[];
#define limit_cell_undervoltage BMS_LIMIT_FIELD(limit_thresholds, cell_undervoltage)
#define limit_pack_overvoltage BMS_LIMIT_FIELD(limit_thresholds, pack_overvoltage)
#define limit_pack_undervoltage BMS_LIMIT_FIELD(limit_thresholds, pack_undervoltage)
#define limit_charge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, charge_overcurrent)
#define limit_discharge_overcurrent BMS_LIMIT_FIELD(limit_thresholds, discharge_overcurrent)
#define limit_charge_overtemperature BMS_LIMIT_FIELD(limit_thresholds, charge_overtemperature)
#define limit_discharge_overtemperature BMS_LIMIT_FIELD(limit_thresholds, discharge_overtemperature)
#define limit_charge_undertemperature BMS_LIMIT_FIELD(limit_thresholds, charge_undertemperature)
#define limit_discharge_undertemperature BMS_LIMIT_FIELD(limit_thresholds, discharge_undertemperature)
#define limit_mosfet_overtemperature BMS_LIMIT_FIELD(limit_thresholds, mosfet_overtemperature)
#define limit_ambient_overtemperature BMS_LIMIT_FIELD(limit_thresholds, ambient_overtemperature)
#define limit_ambient_undertemperature BMS_LIMIT_FIELD(limit_thresholds, ambient_undertemperature)
#define limit_cell_overvoltage BMS_LIMIT_FIELD(limit_thresholds, cell_overvoltage)
#define recovery_cell_undervoltage BMS_RECOVERY_FIELD(recovery_thresholds, cell_undervoltage)
#define recovery_pack_overvoltage BMS_RECOVERY_FIELD(recovery_thresholds, pack_overvoltage)
#define recovery_pack_undervoltage BMS_RECOVERY_FIELD(recovery_thresholds, pack_undervoltage)
#define recovery_charge_overtemperature BMS_RECOVERY_FIELD(recovery_thresholds, charge_overtemperature)
#define recovery_discharge_overtemperature BMS_RECOVERY_FIELD(recovery_thresholds, discharge_overtemperature)
#define recovery_charge_undertemperature BMS_RECOVERY_FIELD(recovery_thresholds, charge_undertemperature)
#define recovery_discharge_undertemperature                                                        \
    BMS_RECOVERY_FIELD(recovery_thresholds, discharge_undertemperature)
#define recovery_mosfet_overtemperature BMS_RECOVERY_FIELD(recovery_thresholds, mosfet_overtemperature)
#define recovery_ambient_overtemperature BMS_RECOVERY_FIELD(recovery_thresholds, ambient_overtemperature)
#define recovery_ambient_undertemperature BMS_RECOVERY_FIELD(recovery_thresholds, ambient_undertemperature)
#define recovery_cell_overvoltage BMS_RECOVERY_FIELD(recovery_thresholds, cell_overvoltage)
extern ushort protection_thresholds[];
#define protection_cell_undervoltage BMS_PROTECTION_FIELD(protection_thresholds, cell_undervoltage)
#define protection_pack_overvoltage BMS_PROTECTION_FIELD(protection_thresholds, pack_overvoltage)
#define protection_pack_undervoltage BMS_PROTECTION_FIELD(protection_thresholds, pack_undervoltage)
#define protection_charge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, charge_overcurrent)
#define protection_discharge_overcurrent BMS_PROTECTION_FIELD(protection_thresholds, discharge_overcurrent)
#define protection_short_circuit_current BMS_PROTECTION_FIELD(protection_thresholds, short_circuit_current)
#define protection_charge_overtemperature BMS_PROTECTION_FIELD(protection_thresholds, charge_overtemperature)
#define protection_discharge_overtemperature                                                       \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_overtemperature)
#define protection_charge_undertemperature BMS_PROTECTION_FIELD(protection_thresholds, charge_undertemperature)
#define protection_discharge_undertemperature                                                      \
    BMS_PROTECTION_FIELD(protection_thresholds, discharge_undertemperature)
#define protection_mosfet_overtemperature BMS_PROTECTION_FIELD(protection_thresholds, mosfet_overtemperature)
#define protection_ambient_overtemperature BMS_PROTECTION_FIELD(protection_thresholds, ambient_overtemperature)
#define protection_ambient_undertemperature                                                        \
    BMS_PROTECTION_FIELD(protection_thresholds, ambient_undertemperature)
#define protection_cell_overvoltage BMS_PROTECTION_FIELD(protection_thresholds, cell_overvoltage)

/* Writes the limits in RAM to a bank, but only if the bank has no marker yet. */
void settings_save_limit_bank(int factory_bank) {
    ushort bank_offset;

    if (factory_bank == 0) {
        bank_offset = 0x80;
    } else {
        bank_offset = 0x200;
    }
    if ((eeprom_read_word(bank_offset)) != BMS_LIMIT_BANK_MARKER) {
        eeprom_write_word(bank_offset + 2, (uint)limit_cell_overvoltage);
        eeprom_write_word(bank_offset + 4, (uint)protection_cell_overvoltage);
        eeprom_write_word(bank_offset + 6, (uint)recovery_cell_overvoltage);
        eeprom_write_word(bank_offset + 8, (uint)protection_debounce_settings[0]);
        eeprom_write_word(bank_offset + 10, (uint)limit_cell_undervoltage);
        eeprom_write_word(bank_offset + 0xc, (uint)protection_cell_undervoltage);
        eeprom_write_word(bank_offset + 0xe, (uint)recovery_cell_undervoltage);
        eeprom_write_word(bank_offset + 0x10, (uint)protection_debounce_settings[1]);
        eeprom_write_word(bank_offset + 0x12, (uint)limit_pack_overvoltage);
        eeprom_write_word(bank_offset + 0x14, (uint)protection_pack_overvoltage);
        eeprom_write_word(bank_offset + 0x16, (uint)recovery_pack_overvoltage);
        eeprom_write_word(bank_offset + 0x18, (uint)protection_debounce_settings[2]);
        eeprom_write_word(bank_offset + 0x1a, (uint)limit_pack_undervoltage);
        eeprom_write_word(bank_offset + 0x1c, (uint)protection_pack_undervoltage);
        eeprom_write_word(bank_offset + 0x1e, (uint)recovery_pack_undervoltage);
        eeprom_write_word(bank_offset + 0x20, (uint)protection_debounce_settings[3]);
        eeprom_write_word(bank_offset + 0x22, (uint)limit_charge_overcurrent);
        eeprom_write_word(bank_offset + 0x24, (uint)protection_charge_overcurrent);
        eeprom_write_word(bank_offset + 0x26, (uint)protection_debounce_settings[4]);
        eeprom_write_word(bank_offset + 0x28, (uint)limit_discharge_overcurrent);
        eeprom_write_word(bank_offset + 0x2a, (uint)protection_discharge_overcurrent);
        eeprom_write_word(bank_offset + 0x2c, (uint)protection_debounce_settings[5]);
        eeprom_write_word(bank_offset + 0x2e, (uint)limit_charge_overtemperature);
        eeprom_write_word(bank_offset + 0x30, (uint)protection_charge_overtemperature);
        eeprom_write_word(bank_offset + 0x32, (uint)recovery_charge_overtemperature);
        eeprom_write_word(bank_offset + 0x34, (uint)limit_discharge_overtemperature);
        eeprom_write_word(bank_offset + 0x36, (uint)protection_discharge_overtemperature);
        eeprom_write_word(bank_offset + 0x38, (uint)recovery_discharge_overtemperature);
        eeprom_write_word(bank_offset + 0x3a, (uint)limit_charge_undertemperature);
        eeprom_write_word(bank_offset + 0x3c, (uint)protection_charge_undertemperature);
        eeprom_write_word(bank_offset + 0x3e, (uint)recovery_charge_undertemperature);
        eeprom_write_word(bank_offset + 0x40, (uint)limit_discharge_undertemperature);
        eeprom_write_word(bank_offset + 0x42, (uint)protection_discharge_undertemperature);
        eeprom_write_word(bank_offset + 0x44, (uint)recovery_discharge_undertemperature);
        eeprom_write_word(bank_offset + 0x46, (uint)limit_mosfet_overtemperature);
        eeprom_write_word(bank_offset + 0x48, (uint)protection_mosfet_overtemperature);
        eeprom_write_word(bank_offset + 0x4a, (uint)recovery_mosfet_overtemperature);
        eeprom_write_word(bank_offset + 0x4c, (uint)limit_ambient_overtemperature);
        eeprom_write_word(bank_offset + 0x4e, (uint)limit_ambient_undertemperature);
        eeprom_write_word(bank_offset + 0x50, (uint)protection_short_circuit_current);
        eeprom_write_word(bank_offset + 0x52, (uint)protection_debounce_settings[6]);
        eeprom_write_word(bank_offset + 0x54, (uint)protection_debounce_settings[7]);
        eeprom_write_word(bank_offset + 0x70, (uint)protection_ambient_overtemperature);
        eeprom_write_word(bank_offset + 0x72, (uint)recovery_ambient_overtemperature);
        eeprom_write_word(bank_offset + 0x74, (uint)protection_ambient_undertemperature);
        eeprom_write_word(bank_offset + 0x76, (uint)recovery_ambient_undertemperature);
        eeprom_write_word(bank_offset, BMS_LIMIT_BANK_MARKER);
        return;
    }
    return;
}
#undef limit_cell_undervoltage
#undef limit_pack_overvoltage
#undef limit_pack_undervoltage
#undef limit_charge_overcurrent
#undef limit_discharge_overcurrent
#undef limit_charge_overtemperature
#undef limit_discharge_overtemperature
#undef limit_charge_undertemperature
#undef limit_discharge_undertemperature
#undef limit_mosfet_overtemperature
#undef limit_ambient_overtemperature
#undef limit_ambient_undertemperature
#undef limit_cell_overvoltage
#undef recovery_cell_undervoltage
#undef recovery_pack_overvoltage
#undef recovery_pack_undervoltage
#undef recovery_charge_overtemperature
#undef recovery_discharge_overtemperature
#undef recovery_charge_undertemperature
#undef recovery_discharge_undertemperature
#undef recovery_mosfet_overtemperature
#undef recovery_ambient_overtemperature
#undef recovery_ambient_undertemperature
#undef recovery_cell_overvoltage
#undef protection_cell_undervoltage
#undef protection_pack_overvoltage
#undef protection_pack_undervoltage
#undef protection_charge_overcurrent
#undef protection_discharge_overcurrent
#undef protection_short_circuit_current
#undef protection_charge_overtemperature
#undef protection_discharge_overtemperature
#undef protection_charge_undertemperature
#undef protection_discharge_undertemperature
#undef protection_mosfet_overtemperature
#undef protection_ambient_overtemperature
#undef protection_ambient_undertemperature
#undef protection_cell_overvoltage

extern ushort limit_thresholds[];
#define limit_pack_overvoltage BMS_LIMIT_FIELD(limit_thresholds, pack_overvoltage)

static __inline float read_capacity(void) {
    return full_capacity;
}

static __forceinline float pct_ratio(float numerator, float denominator) {
    return numerator / denominator;
}
/* Loads the settings at start-up, switches the outputs off, starts the timers and works out the
   first state of charge. A stored pack overvoltage limit below 57500 mV is raised to 57500. */
void settings_startup() {
    float scale, numerator, quotient;
    uint startup_value;

    board_set_pc9(1);
    protection_flag_bytes[0] = 0;
    protection_flag_bytes[1] = 0;
    protection_flag_bytes[2] = 0;
    protection_flag_bytes[3] = 0;
    protection_flag_bytes[4] = 0;
    protection_flag_bytes[5] = 0;
    protection_flag_bytes[6] = 0;
    limit_flag_bytes[0] = 0;
    limit_flag_bytes[1] = 0;
    limit_flag_bytes[2] = 0;
    settings_initialize_defaults();
    settings_load();
    settings_restore_factory_limits();
    settings_save_limit_bank(0);
    settings_load_limit_bank(0);
    startup_value = eeprom_read_word(0x92);
    limit_pack_overvoltage = (undefined2)startup_value;
    if (startup_value < 0xe09c) {
        limit_pack_overvoltage = 0xe09c;
        eeprom_write_word(0x92, 0xe09c);
    }
    startup_value = 0;
    do {
        snapshot_initialize(startup_value);
        startup_value = (uchar)(startup_value + 1);
    } while (startup_value == 0);
    startup_value = 0;
    do {
        runtime_timer_stop(startup_value);
        startup_value = startup_value + 1 & 0xff;
    } while (startup_value < 0x1f);
    runtime_timer_start(7, 1);
    runtime_timer_start(8, 0x14);
    runtime_timer_start(0x10, 72000);
    runtime_timer_start(0x15, 400);
    protection_flag_bytes[2] &= ~4;
    GPIO_ResetBits(&(*(volatile uchar *)0x40011000), 0x100);
    pc8_output_state = 0;
    GPIO_ResetBits((void *)0x40010800, 0x8000);
    pa15_output_state = 0;
    GPIO_ResetBits(&(*(volatile uchar *)0x40010C00), 8);
    pb3_output_state = 0;
    protection_flag_bytes[6] |= 8;
    protection_flag_bytes[6] |= 0x10;
    primary_soc = (uchar)(remaining_capacity / full_capacity * 100 + 0.5);
    displayed_soc = (uchar)(learned_capacity / full_capacity * 100 + 0.5);
    snapshot_publish();
    coordination_record_event(0xc);
    pack_address_read = 0;
    update_relay_finished = 0;
    return;
}
#undef limit_pack_overvoltage
