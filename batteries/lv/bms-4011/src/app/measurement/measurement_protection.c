/* at: measurement_protection_settings 0x2000197C */
extern unsigned short measurement_protection_settings[];
/* at: peer_auxiliary_gate_word 0x200001B2 */
extern unsigned short peer_auxiliary_gate_word;
/* at: current_substitution_active 0x200000F0, current_substitution_retries 0x200000EC */
/* at: settings_initialized 0x200000DB */
extern unsigned char current_substitution_active;
extern unsigned char current_substitution_retries;
extern unsigned char afe_calibration_ready;
extern unsigned char settings_initialized;
extern unsigned char measurement_ready;
#include "../../include/bms_heating.h"
/* at: battery_heating 0x20000196 */
/* at: soc_model_curve_be_bk 0x0803B228, soc_model_curve_bj_dx 0x0803B28C, charge_rate_limits 0x0803B2F0, charge_rate_limits_pb 0x0803B3A6, discharge_rate_limits 0x0803B45C, discharge_rate_limits_pb 0x0803B4E0, ambient_rate_limits 0x0803B564, measurement_input_fault_flags 0x200002D0, primary_temperature_sensor_faults 0x200002D1, auxiliary_temperature_sensor_faults 0x200002D2, charge_overcurrent_retry_count 0x200002D3, discharge_overcurrent_retry_count 0x200002D4, capacity_full_voltage_seen 0x200002D5, soc_mean_voltage_offset 0x200002D6, soc_correction_state 0x200002D7, soc_correction_target 0x200002D8, positive_current_output_fault_ticks 0x200002D9, negative_current_output_fault_ticks 0x200002DA, operating_status_ticks 0x200002DB, capacity_empty_voltage_seen 0x200002DC, soc_rest_history_index 0x200002DD, soc_rest_positive_bin 0x200002DE, soc_rest_near_zero_bin 0x200002DF, soc_rest_negative1000_bin 0x200002E0, soc_rest_negative2000_bin 0x200002E1, soc_rest_negative3000_bin 0x200002E2, soc_high_cell_history_index 0x200002E3, soc_low_cell_history_index 0x200002E4, discharge_maximum_temperature_band 0x200002E5, discharge_minimum_temperature_band 0x200002E6, discharge_cell_voltage_band 0x200002E7, discharge_voltage_recovery_seen 0x200002E8, charge_maximum_temperature_band 0x200002E9, charge_minimum_temperature_band 0x200002EA, charge_cell_voltage_band 0x200002EB, charge_soc_difference_latch 0x200002EC, peer_charge_excess_latch 0x200002ED, peer_discharge_excess_latch 0x200002EE, peer_limit_startup_count 0x200002EF, soc_offset_mean_history_index 0x200002F0, soc_adjusted_mean_history_index 0x200002F1, capacity_full_low_current_ticks 0x200002F2, capacity_full_trip_ticks 0x200002F3, capacity_full_refresh_ticks 0x200002F4, capacity_empty_trip_ticks 0x200002F5, capacity_empty_clear_ticks 0x200002F6, capacity_deep_empty_ticks 0x200002F7, soc_correction_day_baseline 0x200002F8, soc_correction_day_count 0x200002F9, soc_correction_lock_state 0x200002FA, pack_undervoltage_limit_ticks 0x200002FB, pack_undervoltage_protection_ticks 0x200002FC, pack_undervoltage_normal_ticks 0x200002FD, cell_undervoltage_limit_ticks 0x200002FE, cell_undervoltage_protection_ticks 0x200002FF, cell_undervoltage_normal_ticks 0x20000300, pack_overvoltage_limit_ticks 0x20000301, pack_overvoltage_protection_ticks 0x20000302, pack_overvoltage_normal_ticks 0x20000303, cell_overvoltage_limit_ticks 0x20000304, cell_overvoltage_protection_ticks 0x20000305, cell_overvoltage_normal_ticks 0x20000306, discharge_overcurrent_limit_ticks 0x20000307, discharge_overcurrent_protection_ticks 0x20000308, discharge_overcurrent_normal_ticks 0x20000309, charge_overcurrent_limit_ticks 0x2000030A, charge_overcurrent_protection_ticks 0x2000030B, charge_overcurrent_normal_ticks 0x2000030C, charge_overtemperature_limit_ticks 0x2000030D, charge_overtemperature_protection_ticks 0x2000030E, charge_overtemperature_normal_ticks 0x2000030F, discharge_overtemperature_limit_ticks 0x20000310, discharge_overtemperature_protection_ticks 0x20000311, discharge_overtemperature_normal_ticks 0x20000312, charge_undertemperature_limit_ticks 0x20000313, charge_undertemperature_protection_ticks 0x20000314, charge_undertemperature_normal_ticks 0x20000315, discharge_undertemperature_limit_ticks 0x20000316, discharge_undertemperature_protection_ticks 0x20000317, discharge_undertemperature_normal_ticks 0x20000318, mosfet_overtemperature_limit_ticks 0x20000319, mosfet_overtemperature_protection_ticks 0x2000031A, mosfet_overtemperature_normal_ticks 0x2000031B, ambient_overtemperature_limit_ticks 0x2000031C, ambient_overtemperature_protection_ticks 0x2000031D, ambient_overtemperature_normal_ticks 0x2000031E, ambient_undertemperature_limit_ticks 0x2000031F, ambient_undertemperature_protection_ticks 0x20000320, ambient_undertemperature_normal_ticks 0x20000321, voltage_consistency_fault_ticks 0x20000322, temperature_sensor_fault_ticks 0x20000323, positive_current_activity_latch 0x20000324, resistance_sample_index 0x20000325, resistance_high_ticks 0x20000326, resistance_normal_ticks 0x20000327, resistance_current_range_ticks 0x20000328, threshold_clamp_active 0x20000329, protection_cycle_phase 0x2000032A, protection_cycle_reserved_word 0x2000032C, cell_voltage_step_trip_ticks 0x2000032E, cell_voltage_step_clear_ticks 0x20000330, secondary_current_zero_estimate 0x20000332, primary_current_zero_estimate 0x20000334, soc_rest_ticks 0x20000336, soc_high_positive_current_ticks 0x20000338, soc_correction_tick_divider 0x2000033A, ambient_temperature_held 0x2000033C, discharge_cell_voltage_held 0x2000033E, discharge_cell_voltage_hold_ticks 0x20000340, discharge_maximum_temperature_held 0x20000342, discharge_minimum_temperature_held 0x20000344, discharge_maximum_temperature_hold_ticks 0x20000346, discharge_minimum_temperature_hold_ticks 0x20000348, full_voltage_release_ticks 0x2000034A, charge_cell_voltage_held 0x2000034C, charge_cell_voltage_hold_ticks 0x2000034E, charge_maximum_temperature_held 0x20000350, charge_minimum_temperature_held 0x20000352, charge_maximum_temperature_hold_ticks 0x20000354, charge_minimum_temperature_hold_ticks 0x20000356, peer_charge_ramp_ticks 0x20000358, peer_charge_excess_ticks 0x2000035A, peer_discharge_ramp_ticks 0x2000035C, peer_discharge_excess_ticks 0x2000035E, peer_charge_limit_previous 0x20000360, peer_discharge_limit_previous 0x20000362, capacity_low_voltage_hold_ticks 0x20000364, capacity_hold_expiry_ticks 0x20000366, soc_correction_interval 0x20000368, soc_rest_correction_ticks 0x2000036A, soc_full_capacity_refresh_ticks 0x2000036C, soc_update_divider 0x2000036E, soc_near_full_ticks 0x20000370, soc_high_load_ticks 0x20000372, protection_cycle_aux_reserved_word 0x20000374, positive_current_activity_ticks 0x20000376, cold_low_soc_divider 0x20000378, cold_low_soc_trip_ticks 0x2000037A, cold_low_soc_clear_ticks 0x2000037C, pb_low_soc_rest_ticks 0x2000037E, pb_discharge_release_ticks 0x20000380, pack_model_check_ticks 0x20000382, pack_model_check_divider 0x20000384, peer_balance_ticks 0x20000386, limit_flag_bytes 0x20000388, resistance_estimates 0x2000038C, capacity_integrated_ticks 0x20000390, capacity_display_integrated_ticks 0x20000394, soc_rest_integrated_current 0x20000398, soc_correction_elapsed 0x2000039C, soc_correction_day_ticks 0x200003A0, cell_undervoltage_shutdown_state 0x200003A4, protection_flag_bytes 0x200003A8, protection_debounce_settings 0x200003AF, soc_fixed_mean_voltage_curve 0x200003B8, soc_model_mean_voltage_curve 0x2000041C, soc_high_cell_curve 0x20000480, soc_low_cell_curve 0x200004C6, soc_voltage_limits 0x2000051A, resistance_current_history 0x20000558, resistance_cell_voltage_history 0x20000588, soc_rest_current_history 0x200037C0, soc_high_cell_history 0x20003888, soc_low_cell_history 0x20003892, discharge_duration_ticks 0x2000389C, soc_offset_mean_history 0x200038AA, soc_adjusted_mean_history 0x200038B4, soc_voltage_hold_ticks 0x200038BE, peer_balance_trip_ticks 0x200038C8, peer_active_ticks 0x200038D4, peer_idle_ticks 0x200038E0, peer_balance_clear_ticks 0x200038EC */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I keep filtering, current/temperature conversion and protection checks in one unit.
   protection_cycle staggers some checks and publishes the measurement snapshot.
   This unit owns its filter tables, protection counters and resistance sample history.
   match: I preserve source order, repeated reads and the paired status-byte layouts.
   name: I use a descriptive filename, not a recovered original filename. */
/* Measurement, temperature, protection and current-limit control.
   Matched as one source unit: 08017E40..0801D424 text, the 08030560 const tables,
   0x2F8 initialised bytes at 20000214 and 0x28A zero-init bytes at 20003360. */
/* at: voltage_current_protection_flags 0x200003A8, temperature_protection_flags 0x200003A8, field_half_2CC 0x20000328, field_half_2CE 0x2000032A, field_timer_2F0 0x2000034C, field_timer_2F2 0x2000034E, field_timer_2F4 0x20000350, field_timer_2F6 0x20000352, width_byte_237 0x2000023F, width_byte_238 0x20000240, width_byte_239 0x20000241, width_byte_23A 0x20000242, width_byte_23B 0x20000243, width_byte_23C 0x20000244, width_byte_23D 0x20000245, width_byte_23E 0x20000246, width_byte_23F 0x20000247, width_byte_240 0x20000248, width_byte_241 0x20000249, width_byte_242 0x2000024A, width_byte_243 0x2000024B, width_byte_244 0x2000024C, width_byte_245 0x2000024D, width_byte_246 0x2000024E, width_byte_247 0x2000024F, width_byte_248 0x20000250, width_byte_249 0x20000251, width_byte_24A 0x20000252, width_byte_24B 0x20000253, width_byte_24C 0x20000254, width_byte_24D 0x20000255, width_byte_24E 0x20000256, width_byte_24F 0x20000257, width_byte_250 0x20000258, width_byte_251 0x20000259, width_byte_252 0x2000025A, width_byte_253 0x2000025B, width_byte_254 0x2000025C, width_byte_255 0x2000025D, width_byte_256 0x2000025E, width_byte_257 0x2000025F, width_byte_258 0x20000260, width_byte_259 0x20000261, width_byte_25A 0x20000262, width_byte_25B 0x20000263, width_byte_25C 0x20000264, width_byte_25D 0x20000265, width_byte_25E 0x20000266, width_byte_25F 0x20000267, width_byte_260 0x20000268, width_byte_261 0x20000269, width_byte_262 0x2000026A, width_byte_263 0x2000026B, width_byte_264 0x2000026C, width_byte_265 0x2000026D, width_byte_266 0x2000026E, width_byte_267 0x2000026F, width_byte_268 0x20000270, width_byte_269 0x20000271, width_byte_26A 0x20000272, width_byte_26B 0x20000273, width_byte_26C 0x20000274, width_byte_26D 0x20000275, width_byte_26E 0x20000276, width_byte_26F 0x20000277, width_byte_270 0x200002CC, width_byte_271 0x200003A8, width_byte_272 0x200003A8, width_half_2B2 0x2000030E, width_half_2B4 0x20000310, width_half_2B6 0x20000312, width_half_2B8 0x20000314, width_half_2BA 0x20000316, width_half_2BC 0x20000318, width_half_2BE 0x2000031A, width_half_2C0 0x2000031C, width_field_half_2C2 0x2000031E, width_half_2C4 0x20000320, width_half_2C6 0x20000322, width_half_2C8 0x20000324, width_half_2CA 0x20000326, width_half_2CC 0x20000328, width_half_2CE 0x2000032A, work_scalar_reserved_09E 0x2000030E, positive_compensation_current_floor 0x20000330, negative_compensation_current_floor 0x20000334, work_scalar_reserved_0D0 0x20000340, scalar_reserved_003 0x2000021F, scalar_reserved_008 0x20000224, positive_voltage_history_ready 0x20000227, negative_voltage_history_ready 0x20000228, positive_voltage_history_index 0x20000229, negative_voltage_history_index 0x2000022A, scalar_reserved_023 0x2000023F, power_output_status_flags 0x200003A8, scalar_reserved_060 0x200002D0, capacity_latch_flags 0x200002D2, voltage_current_limit_flags 0x20000388, scalar_reserved_064 0x200002D4, extended_limit_flags 0x200002D5, measurement_work294 0x200002F0, measurement_update_voltage_summary 0x08019C7C, measurement_convert_primary_thermistor 0x08019DEC, measurement_convert_secondary_thermistor 0x08019F5E, measurement_update_auxiliary_temperatures 0x0801A00E, measurement_update_temperature_summary 0x0801A0F6, measurement_detect_cell_voltage_steps 0x0801A19C, measurement_update_voltage_and_temperature 0x0801A216, measurement_update_current 0x0801A226, capacity_integrate_current 0x0801A61C, capacity_update_cycle_count 0x0801A8BC, capacity_update_operating_status 0x0801A9F0, capacity_latch_full_voltage 0x0801AA46, capacity_latch_empty_voltage 0x0801AC16, soc_select_model_curve 0x0801AC9C, capacity_get_full_capacity 0x0801AD20, capacity_read_full_capacity 0x0801AD26, soc_lookup_high_cell 0x0801B00C, soc_average_high_cell 0x0801B288, soc_lookup_low_cell 0x0801B306, soc_average_low_cell 0x0801B5BE, soc_correction_tick 0x0801B63C, soc_evaluate_rest_correction 0x0801AD2C, current_limit_from_ambient_temperature 0x0801B666, discharge_temperature_band 0x0801B6E4, discharge_voltage_band 0x0801B75E, discharge_limit_from_cell_conditions 0x0801B7A8, discharge_select_limit 0x0801BCB0, discharge_update_current_limit 0x0801BCE8, charge_temperature_band 0x0801BE8C, charge_voltage_band 0x0801BF56, charge_limit_from_cell_conditions 0x0801BF9C, charge_limit_from_capacity 0x0801C1D0, charge_select_limit 0x0801C25C, charge_update_current_limit 0x0801C294, pack_aggregate_current_limits 0x0801C47A, soc_lookup_adjusted_mean_voltage 0x0801C864, soc_lookup_offset_mean_voltage 0x0801CAA8, measurement_current 0x2000015C, measurement_cell_count 0x20000190, cell_adc_reference_scale 0x20000096, sampled_cell_voltages 0x20001170, compensated_cell_voltages 0x20001568, averaged_cell_adc_codes 0x200010D8, cell_adc_accumulators 0x20001130, positive_cell_resistance 0x20001190, negative_cell_resistance 0x200011A4, measurement_current_mode 0x200000A8, cell_voltage_corrections 0x200011B8, measurement_rated_capacity 0x200001B4, measurement_state_anchor 0x200002D0, adc_reference_scale 0x2000009C, independent_voltage_adc 0x20000134, independent_pack_voltage 0x20000130, auxiliary_voltage_adc 0x2000013C, auxiliary_voltage_reading 0x20000138, measurement_maximum_cell_voltage 0x20000126, measurement_minimum_cell_voltage 0x20000128, sorted_cell_voltages 0x200015A8, maximum_selected_cell_voltage 0x20000126, sorted_selected_cell_voltages 0x200015A8, minimum_selected_cell_voltage 0x20000128, maximum_reference_cell_voltage 0x2000011C, minimum_reference_cell_voltage 0x2000011E, pack_voltage_scale 0x20000158, measurement_pack_voltage 0x2000012A, mean_cell_voltage 0x2000012C, raw_temperature_samples 0x200015D2, temperature_readings 0x200015C8, measurement_maximum_temperature 0x2000013E, measurement_minimum_temperature 0x20000140, mean_temperature 0x20000142, cell_voltage_step_detected 0x20000100, current_adc_gain 0x200000C8, positive_current_scale 0x20000154, negative_current_scale 0x20000150, current_zero_calibrated 0x200000A6, primary_current_samples 0x2000176C, secondary_current_samples 0x200015DC, secondary_current_zero 0x20000180, primary_current_zero 0x20000182, secondary_current_reading 0x20000160, integrated_current 0x20000158, control_20000294 0x200002F0, remaining_capacity 0x2000019C, primary_soc 0x200001B6, displayed_soc 0x200001B7, soc_correction_gain 0x200000AC, displayed_capacity 0x2000018C, capacity_voltage_hold_active 0x200000A2, capacity_learning_active 0x200001B9, full_capacity 0x20000194, cycle_count_flags 0x200000B1, cycle_count 0x200000AA, cycle_integrated_capacity 0x20000198, capacity_operating_status 0x200000A9, full_capacity_recorded 0x200000B0, model_code 0x20000084, capacity_full_latch 0x200000A3, full_capacity_snapshot 0x200001A0, capacity_learning_ticks 0x200000BC, protection_cycle 0x0801FE52, device_registers 0x2000113C, measurement_limit_settings 0x2000194C, upper_voltage_current_hold 0x2000014F, upper_voltage_hold_latched 0x2000014C, lower_voltage_current_hold 0x2000014E, capacity_empty_latch 0x200000A4, discharge_current_limit 0x20000148, charge_current_limit 0x20000144, model_current_limit_steps 0x20000090, measurement_peer_records 0x20003DFC, peer_current_excess_threshold 0x200000BC, combined_discharge_current_limit 0x20000154, combined_charge_current_limit 0x20000152, peer_mode_one_summary 0x20000150, peer_mode_two_summary 0x20000151, peer_auxiliary_state_present 0x2000014D, __aeabi_memclr8 0x0802F6BE, __aeabi_f2iz 0x0803ACB0, __aeabi_ui2f 0x0803AD58, __ARM_scalbnf 0x0803B146, __aeabi_f2uiz 0x0803ACE8, __aeabi_i2f 0x0803AD28, __aeabi_f2d 0x0803A9EC, __aeabi_d2f 0x0803A2BC, eeprom_write_word 0x0802166E, __aeabi_ui2d 0x0803A510 */
#include "bms_measurement_types.h"
#include "../../include/bms_soc_state.h"
#include "../../include/bms_control.h"
#include "../../include/bms_measurements.h"
#include "../../include/bms_protection.h"
#include "../../include/bms_thresholds.h"
#include <stdlib.h>
const ushort soc_model_curve_be_bk[10][5] = {
    {0, 2739, 2890, 3193, 3206},  {5, 3109, 3149, 3207, 3213},  {10, 3204, 3205, 3218, 3231},
    {15, 3213, 3220, 3241, 3248}, {20, 3240, 3246, 3257, 3261}, {25, 3257, 3263, 3268, 3270},
    {30, 3273, 3278, 3276, 3276}, {35, 3289, 3286, 3281, 3279}, {40, 3294, 3288, 3282, 3280},
    {45, 3295, 3289, 3283, 3281}};

const ushort soc_model_curve_bj_dx[10][5] = {
    {0, 2765, 2909, 3200, 3206},  {5, 3135, 3162, 3207, 3220},  {10, 3205, 3206, 3228, 3243},
    {15, 3220, 3225, 3251, 3261}, {20, 3247, 3250, 3267, 3273}, {25, 3262, 3267, 3278, 3280},
    {30, 3279, 3284, 3282, 3281}, {35, 3294, 3288, 3283, 3282}, {40, 3295, 3289, 3284, 3282},
    {45, 3296, 3290, 3284, 3283}};

const ushort charge_rate_limits[7][13] = { /* 4010: a thirteenth temperature column */
    {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0, 0},
    {0, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 0, 0},
    {0, 33, 33, 50, 100, 100, 80, 60, 40, 20, 10, 0, 0},
    {0, 10, 20, 20, 20, 20, 20, 20, 20, 20, 10, 0, 0},
    {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0, 0},
    {0, 2, 2, 2, 2, 2, 2, 2, 2, 2, 2, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

/* 4010: PBJ/PBK/PBL/PBM models use their own tables. */
const ushort charge_rate_limits_pb[7][13] = {
    {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0},
    {0, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 0},
    {0, 20, 33, 50, 100, 100, 80, 75, 50, 50, 50, 30, 0},
    {0, 10, 20, 20, 20, 20, 20, 20, 20, 20, 20, 10, 0},
    {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0},
    {0, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 5, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0}};

const ushort discharge_rate_limits[6][11] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},         {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 40, 10, 10, 10, 10, 10, 10, 10, 0}, {0, 0, 50, 20, 30, 30, 30, 30, 30, 10, 0},
    {0, 0, 50, 50, 50, 50, 50, 50, 30, 10, 0}, {0, 0, 50, 80, 115, 100, 80, 50, 30, 10, 0}};

const ushort discharge_rate_limits_pb[6][11] = {
    {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},         {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 40, 10, 10, 10, 10, 10, 10, 10, 0}, {0, 0, 50, 20, 30, 30, 30, 30, 30, 30, 0},
    {0, 0, 50, 50, 50, 50, 50, 50, 30, 30, 0}, {0, 0, 50, 80, 115, 100, 80, 75, 50, 50, 0}};

const ushort ambient_rate_limits[10] = {90, 80, 70, 60, 50, 40, 30, 20, 10, 5};
/* Candidate initialized data view; source ownership remains unproved. */
/* 4009 logs each limit and protection event: sub_08024AEA builds the record (event, kind,
   flag, value, extra) and sub_08024BA2 queues it. */
void sub_08024AEA(uchar, uchar, uchar, ushort, ushort);
void sub_08024BA2(void);
extern uchar afe_config[];
/* at: afe_config 0x2000466C */
/* at: sub_08024AEA 0x08021BAE, sub_08024BA2 0x08021C66 */
extern uchar pack_address;
extern uchar pack_states[][2];

/* 4009 layout, from 0x2000027C: proved by the image code's addresses and the initial RAM.
   armcc's default --data_reorder sorts these by size, so the flag bytes are two arrays. */
uchar measurement_input_fault_flags = 0;
uchar primary_temperature_sensor_faults = 0;
uchar auxiliary_temperature_sensor_faults = 0;
uchar charge_overcurrent_retry_count = 0;
uchar discharge_overcurrent_retry_count = 0;
volatile uchar capacity_full_voltage_seen = 0;
uchar soc_mean_voltage_offset = 0;
uchar soc_correction_state = BMS_SOC_CORRECTION_IDLE;
signed char soc_correction_target = 0;
uchar positive_current_output_fault_ticks = 0;
uchar negative_current_output_fault_ticks = 0;
uchar operating_status_ticks = 0;
volatile uchar capacity_empty_voltage_seen = 0;
uchar soc_rest_history_index = 0;
uchar soc_rest_positive_bin = 0;
uchar soc_rest_near_zero_bin = 0;
uchar soc_rest_negative1000_bin = 0;
uchar soc_rest_negative2000_bin = 0;
uchar soc_rest_negative3000_bin = 0;
uchar soc_high_cell_history_index = 0;
uchar soc_low_cell_history_index = 0;
uchar discharge_maximum_temperature_band = 0;
uchar discharge_minimum_temperature_band = 0;
uchar discharge_cell_voltage_band = 0;
uchar discharge_voltage_recovery_seen = 1;
uchar charge_maximum_temperature_band = 0;
uchar charge_minimum_temperature_band = 0;
uchar charge_cell_voltage_band = 0;
uchar charge_soc_difference_latch = 0;
uchar peer_charge_excess_latch = 0;
uchar peer_discharge_excess_latch = 0;
uchar peer_limit_startup_count = 0;
uchar soc_offset_mean_history_index = 0;
uchar soc_adjusted_mean_history_index = 0;
uchar capacity_full_low_current_ticks = 0;
uchar capacity_full_trip_ticks = 0;
uchar capacity_full_refresh_ticks = 0;
uchar capacity_empty_trip_ticks = 0;
uchar capacity_empty_clear_ticks = 0;
uchar capacity_deep_empty_ticks = 0;
uchar soc_correction_day_baseline = 0;
uchar soc_correction_day_count = 0;
uchar soc_correction_lock_state = 0;
uchar pack_undervoltage_limit_ticks = 0;
uchar pack_undervoltage_protection_ticks = 0;
uchar pack_undervoltage_normal_ticks = 0;
uchar cell_undervoltage_limit_ticks = 0;
uchar cell_undervoltage_protection_ticks = 0;
uchar cell_undervoltage_normal_ticks = 0;
uchar pack_overvoltage_limit_ticks = 0;
uchar pack_overvoltage_protection_ticks = 0;
uchar pack_overvoltage_normal_ticks = 0;
uchar cell_overvoltage_limit_ticks = 0;
uchar cell_overvoltage_protection_ticks = 0;
uchar cell_overvoltage_normal_ticks = 0;
uchar discharge_overcurrent_limit_ticks = 0;
uchar discharge_overcurrent_protection_ticks = 0;
uchar discharge_overcurrent_normal_ticks = 0;
uchar charge_overcurrent_limit_ticks = 0;
uchar charge_overcurrent_protection_ticks = 0;
uchar charge_overcurrent_normal_ticks = 0;
uchar charge_overtemperature_limit_ticks = 0;
uchar charge_overtemperature_protection_ticks = 0;
uchar charge_overtemperature_normal_ticks = 0;
uchar discharge_overtemperature_limit_ticks = 0;
uchar discharge_overtemperature_protection_ticks = 0;
uchar discharge_overtemperature_normal_ticks = 0;
uchar charge_undertemperature_limit_ticks = 0;
uchar charge_undertemperature_protection_ticks = 0;
uchar charge_undertemperature_normal_ticks = 0;
uchar discharge_undertemperature_limit_ticks = 0;
uchar discharge_undertemperature_protection_ticks = 0;
uchar discharge_undertemperature_normal_ticks = 0;
uchar mosfet_overtemperature_limit_ticks = 0;
uchar mosfet_overtemperature_protection_ticks = 0;
uchar mosfet_overtemperature_normal_ticks = 0;
uchar ambient_overtemperature_limit_ticks = 0;
uchar ambient_overtemperature_protection_ticks = 0;
uchar ambient_overtemperature_normal_ticks = 0;
uchar ambient_undertemperature_limit_ticks = 0;
uchar ambient_undertemperature_protection_ticks = 0;
uchar ambient_undertemperature_normal_ticks = 0;
uchar voltage_consistency_fault_ticks = 0;
uchar temperature_sensor_fault_ticks = 0;
uchar positive_current_activity_latch = 0;
uchar resistance_sample_index = 0;
uchar resistance_high_ticks = 0;
uchar resistance_normal_ticks = 0;
uchar resistance_current_range_ticks = 0;
uchar threshold_clamp_active = 0; /* 4010 */
uchar protection_cycle_phase = 0;
ushort protection_cycle_reserved_word = 0;
ushort cell_voltage_step_trip_ticks = 0;
ushort cell_voltage_step_clear_ticks = 0;
ushort secondary_current_zero_estimate = 0;
ushort primary_current_zero_estimate = 0;
ushort soc_rest_ticks = 0;
ushort soc_high_positive_current_ticks = 0;
ushort soc_correction_tick_divider = 0;
ushort ambient_temperature_held = 0;
ushort discharge_cell_voltage_held = 4000;
ushort discharge_cell_voltage_hold_ticks = 0;
ushort discharge_maximum_temperature_held = 0;
ushort discharge_minimum_temperature_held = 0;
ushort discharge_maximum_temperature_hold_ticks = 0;
ushort discharge_minimum_temperature_hold_ticks = 0;
ushort full_voltage_release_ticks = 0;
ushort charge_cell_voltage_held = 0;
short charge_cell_voltage_hold_ticks = 0;
ushort charge_maximum_temperature_held = 0;
ushort charge_minimum_temperature_held = 0;
ushort charge_maximum_temperature_hold_ticks = 0;
ushort charge_minimum_temperature_hold_ticks = 0;
ushort peer_charge_ramp_ticks = 600;
ushort peer_charge_excess_ticks = 0;
ushort peer_discharge_ramp_ticks = 600;
ushort peer_discharge_excess_ticks = 0;
ushort peer_charge_limit_previous = 0;
ushort peer_discharge_limit_previous = 0;
ushort capacity_low_voltage_hold_ticks = 0;
ushort capacity_hold_expiry_ticks = 0;
ushort soc_correction_interval = 1800;
ushort soc_rest_correction_ticks = 0;
ushort soc_full_capacity_refresh_ticks = 0;
ushort soc_update_divider = 0;
ushort soc_near_full_ticks = 0;
ushort soc_high_load_ticks = 0;
ushort protection_cycle_aux_reserved_word = 0;
ushort positive_current_activity_ticks = 0;
ushort cold_low_soc_divider = 0;      /* 4010: the hold/release counters left with the peer logic */
short cold_low_soc_trip_ticks = 0;
short cold_low_soc_clear_ticks = 0;
ushort pb_low_soc_rest_ticks = 0;
ushort pb_discharge_release_ticks = 0;
ushort pack_model_check_ticks = 60;
ushort pack_model_check_divider = 0;
ushort peer_balance_ticks = 0;
volatile uchar limit_flag_bytes[3] = {0, 0, 0};
ushort resistance_estimates[2] = {0, 0};
int capacity_integrated_ticks = 0;
int capacity_display_integrated_ticks = 0;
int soc_rest_integrated_current = 0;
uint soc_correction_elapsed = 0;
uint soc_correction_day_ticks = 0;
uint cell_undervoltage_shutdown_state = 0;
volatile uchar protection_flag_bytes[7] = {0, 0, 0, 0, 0, 0, 0};
uchar protection_debounce_settings[8] = {0, 0, 0, 0, 0, 0, 0, 0};
ushort soc_fixed_mean_voltage_curve[10][5] = {
    {0, 2719, 2695, 2813, 2807},
    {5, 3159, 3166, 3189, 3195},
    {10, 3219, 3221, 3224, 3231},
    {15, 3237, 3239, 3246, 3253},
    {20, 3267, 3270, 3275, 3280},
    {25, 3288, 3291, 3298, 3303},
    {30, 3289, 3302, 3306, 3308},
    {35, 3305, 3304, 3307, 3309},
    {40, 3306, 3304, 3307, 3310},
    {45, 3307, 3305, 3308, 3311}};
ushort soc_model_mean_voltage_curve[10][5] = {
    {0, 2745, 2868, 2868, 2868},
    {5, 3113, 3130, 3118, 3185},
    {10, 3207, 3208, 3208, 3203},
    {15, 3215, 3219, 3221, 3214},
    {20, 3237, 3241, 3243, 3234},
    {25, 3255, 3259, 3259, 3254},
    {30, 3270, 3276, 3275, 3264},
    {35, 3289, 3286, 3280, 3277},
    {40, 3293, 3288, 3282, 3279},
    {45, 3294, 3288, 3282, 3280}};
ushort soc_high_cell_curve[7][5] = {
    {70, 3370, 3380, 3400, 3400},
    {75, 3380, 3390, 3410, 3410},
    {80, 3390, 3450, 3470, 3480},
    {85, 3430, 3475, 3480, 3495},
    {90, 3440, 3490, 3500, 3500},
    {95, 3460, 3530, 3543, 3550},
    {100, 3650, 3650, 3650, 3650}};
ushort soc_low_cell_curve[7][6] = {
    {0, 2700, 2700, 2700, 2700, 2700},
    {5, 3000, 2990, 2940, 2870, 2850},
    {10, 3100, 3070, 3030, 2990, 2940},
    {15, 3130, 3110, 3050, 3030, 3010},
    {20, 3170, 3150, 3100, 3070, 3060},
    {25, 3200, 3170, 3155, 3140, 3125},
    {30, 3230, 3220, 3205, 3190, 3160}};
#define voltage_current_limit_flags (limit_flag_bytes[0])
#define temperature_limit_flags (limit_flag_bytes[1])
#define extended_limit_flags (limit_flag_bytes[2])
#define voltage_current_protection_flags (protection_flag_bytes[0])
#define temperature_protection_flags (protection_flag_bytes[1])
#define power_output_status_flags (protection_flag_bytes[2])
#define protection_mask_flags (protection_flag_bytes[3])
#define hardware_fault_flags (protection_flag_bytes[4])
#define protection_inhibit_flags (protection_flag_bytes[5])
#define capacity_latch_flags (protection_flag_bytes[6])
#define compensated_cell_voltages_offset_8_view                                                    \
    (*(short *)(((uchar *)compensated_cell_voltages) + 8))
#define compensated_cell_voltages_offset_14_view                                                   \
    (*(short *)(((uchar *)compensated_cell_voltages) + 14))
#define compensated_cell_voltages_offset_24_view                                                   \
    (*(short *)(((uchar *)compensated_cell_voltages) + 24))
#define compensated_cell_voltages_offset_30_view                                                   \
    (*(short *)(((uchar *)compensated_cell_voltages) + 30))

#include <string.h>
/* Candidate history layout; ownership awaits the complete unit proof. */
short soc_rest_current_history[100];
uchar soc_high_cell_history[10];
uchar soc_low_cell_history[10];

#undef compensated_cell_voltages_offset_8_view
#undef compensated_cell_voltages_offset_14_view
#undef compensated_cell_voltages_offset_24_view
#undef compensated_cell_voltages_offset_30_view

/* Filters cell samples and publishes voltage extrema, mean and pack sum. */
extern short auxiliary_voltage_samples[];
extern short auxiliary_current_samples[];
extern ushort cell_voltage_readings[];
extern float calibration_scale_fixed;
/* at: auxiliary_voltage_samples 0x20001234, auxiliary_current_samples 0x200013C4, cell_voltage_readings 0x20001588, calibration_scale_fixed 0x2000017C */
/* 4009 averages the two auxiliary channels over 200 samples, dropping the largest and the
   smallest, and keeps the cell sum, maximum and minimum in the globals as it goes. */
void measurement_update_voltage_summary(void) {
    short maximum = -9999, minimum = 9999;
    int sum = 0;
    uchar index, sort_index;
    ushort swap_value;
    float reference_scale;

    measurement_pack_voltage = 0;
    measurement_maximum_cell_voltage = 0;
    measurement_minimum_cell_voltage = 9999;
    for (index = 0; index < 200; index++) {
        sum += auxiliary_voltage_samples[index];
        if (auxiliary_voltage_samples[index] > maximum)
            maximum = auxiliary_voltage_samples[index];
        if (auxiliary_voltage_samples[index] < minimum)
            minimum = auxiliary_voltage_samples[index];
    }
    independent_voltage_adc = (short)((float)(sum - (maximum + minimum)) / 198.0f);
    reference_scale = (float)adc_reference_scale / 4096.0f;
    independent_pack_voltage = (int)((float)independent_voltage_adc * reference_scale * 20.0f);
    maximum = -9999;
    minimum = 9999;
    sum = 0;
    for (index = 0; index < 200; index++) {
        sum += auxiliary_current_samples[index];
        if (auxiliary_current_samples[index] > maximum)
            maximum = auxiliary_current_samples[index];
        if (auxiliary_current_samples[index] < minimum)
            minimum = auxiliary_current_samples[index];
    }
    auxiliary_voltage_adc = (short)((float)(sum - (maximum + minimum)) / 198.0f);
    reference_scale = (float)adc_reference_scale / 4096.0f;
    auxiliary_voltage_reading =
        (int)(((float)auxiliary_voltage_adc * reference_scale * 998.0f) / 27.0f);
    for (index = 0; index < measurement_cell_count; index++) {
        compensated_cell_voltages[index] = cell_voltage_readings[index];
        sorted_cell_voltages[index] = compensated_cell_voltages[index];
        measurement_pack_voltage += compensated_cell_voltages[index];
        if (compensated_cell_voltages[index] > measurement_maximum_cell_voltage)
            measurement_maximum_cell_voltage = compensated_cell_voltages[index];
        if (compensated_cell_voltages[index] < measurement_minimum_cell_voltage)
            measurement_minimum_cell_voltage = compensated_cell_voltages[index];
    }
    for (index = 0; index < measurement_cell_count; index++) {
        for (sort_index = 0; sort_index < measurement_cell_count - index - 1; sort_index++) {
            if (sorted_cell_voltages[sort_index] < sorted_cell_voltages[sort_index + 1]) {
                swap_value = sorted_cell_voltages[sort_index];
                sorted_cell_voltages[sort_index] = sorted_cell_voltages[sort_index + 1];
                sorted_cell_voltages[sort_index + 1] = swap_value;
            }
        }
    }
    measurement_pack_voltage = (ushort)((float)measurement_pack_voltage * calibration_scale_fixed);
    mean_cell_voltage = measurement_pack_voltage / measurement_cell_count;
}

/* Piecewise ADC-to-temperature conversion used by the temperature channels. */
int measurement_convert_primary_thermistor(uint adc_sample)

{
    if (adc_sample < 0x170) {
        return (int)(short)-((short)((uint)adc_sample * 0xf7a0 >> 0x10) + -0x54c);
    }
    if (adc_sample < 0x1db) {
        return (int)(short)-((short)((uint)adc_sample * 0xf1a0 >> 0x10) + -0x544);
    }
    if (adc_sample < 0x266) {
        return (int)(short)-((short)((uint)adc_sample * 0xb850 >> 0x10) + -0x4da);
    }
    if (adc_sample < 0x31c) {
        return (int)(short)-((short)((uint)adc_sample * 0x8c90 >> 0x10) + -0x471);
    }
    if (adc_sample < 0x3ff) {
        return (int)(short)-(((uint)adc_sample * 0x707 >> 0xc) + -0x419);
    }
    if (adc_sample < 0x510) {
        return (int)(short)-(((uint)adc_sample * 0x5dd >> 0xc) + -0x3cf);
    }
    if (adc_sample < 0x642) {
        return (int)(short)-(((uint)adc_sample * 0x53d >> 0xc) + -0x39d);
    }
    if (adc_sample < 0x77c) {
        return (int)(short)-(((uint)adc_sample * 0x518 >> 0xc) + -0x38e);
    }
    if (adc_sample < 0x8a7) {
        return (int)(short)(0x3ac - ((uint)adc_sample * 0x558 >> 0xc));
    }
    if (adc_sample < 0x9ae) {
        return (int)(short)-(((uint)adc_sample * 0x615 >> 0xc) + -0x412);
    }
    if (adc_sample < 0xa85) {
        return (int)(short)-(((uint)adc_sample * 0x776 >> 0xc) + -0x4e7);
    }
    if (adc_sample < 0xb1c) {
        return (int)(short)(0x6f0 - (short)((uint)adc_sample * 0xa8e0 >> 0x10));
    }
    if (adc_sample < 0xb87) {
        return (int)(short)-((short)((uint)adc_sample * 0xf040 >> 0x10) + -0xa09);
    }
    return (int)(short)(0x1072 - (short)((uint)adc_sample * 0x17ea0 >> 0x10));
}

/* Second piecewise ADC-to-temperature transfer curve. */
int measurement_convert_secondary_thermistor(uint adc_sample)

{
    if (adc_sample < 0x139) {
        return (int)(short)-((short)((uint)adc_sample * 0x18c10 >> 0x10) + -0x569);
    }
    if (adc_sample < 0x20d) {
        return (int)(short)-((short)((uint)adc_sample * 0xf1a0 >> 0x10) + -0x4ac);
    }
    if (adc_sample < 0x357) {
        return (int)(short)(0x3f8 - (short)((uint)adc_sample * 0x9a90 >> 0x10));
    }
    if (adc_sample < 0x4f0) {
        return (int)(short)-(((uint)adc_sample * 0x7d4 >> 0xc) + -0x396);
    }
    if (adc_sample < 0x664) {
        return (int)(short)-((short)((uint)adc_sample * 0x89f0 >> 0x10) + -0x3d5);
    }
    if (adc_sample < 0x755) {
        return (int)(short)-((short)((uint)adc_sample * 0xd3e0 >> 0x10) + -0x5ae);
    }
    return (int)(short)-((short)((uint)adc_sample * 0x1bf40 >> 0x10) + -0xc6c);
}

/* Converts MOS/ambient channels and updates their separate fault bits. */
void measurement_update_auxiliary_temperatures(void)

{
    short converted_temperature, raw_input;
    int temperature_celsius;

    raw_input = raw_temperature_samples[3];
    temperature_celsius = measurement_convert_primary_thermistor((ushort)raw_input);
    temperature_readings[3] = (short)temperature_celsius + 0xaaa;
    if (temperature_readings[3] < 0x91a) {
        temperature_readings[3] = 0x91a;
    }
    if ((int)temperature_readings[3] - 0x97fU <= 0x3b4) {
        auxiliary_temperature_sensor_faults = auxiliary_temperature_sensor_faults & 0xfe;
    } else {
        auxiliary_temperature_sensor_faults = auxiliary_temperature_sensor_faults | 1;
    }
    raw_input = raw_temperature_samples[4];
    temperature_celsius = measurement_convert_primary_thermistor((ushort)raw_input);
    converted_temperature = (short)temperature_celsius + 0xaaa;
    *(short *)(((int)temperature_readings) + 8) = converted_temperature;
    if (converted_temperature < 0x91a) {
        *(ushort *)(((int)temperature_readings) + 8) = 0x91a;
    }
    if ((int)*(short *)(((int)temperature_readings) + 8) - 0x97fU < 0x545) {
        auxiliary_temperature_sensor_faults = auxiliary_temperature_sensor_faults & 0xfd;
        return;
    }
    auxiliary_temperature_sensor_faults = auxiliary_temperature_sensor_faults | 2;
    return;
}

#define temperature_readings_view (*(ushort *)(((uchar *)temperature_readings) + 0))

static __forceinline void update_temperature_fault(int reading, uint index) {
    if (reading - 0x97fU <= 0x3b4) {
        primary_temperature_sensor_faults &= ~(1U << index);
    } else {
        primary_temperature_sensor_faults |= 1U << index;
    }
}
/* Converts four channels and publishes maximum, minimum and mean. */
void measurement_update_temperature_summary(void)

{
    short converted_temperature, raw_input;
    int temperature_reading;
    uint sensor_index;
    ushort sum = 0;

    measurement_maximum_temperature = 0;
    measurement_minimum_temperature = 9999;
    sensor_index = 0;
    do {
        raw_input = (&raw_temperature_samples[0])[sensor_index];
        temperature_reading = measurement_convert_primary_thermistor((ushort)raw_input);
        converted_temperature = (short)temperature_reading + 0xaaa;
        (&temperature_readings_view)[sensor_index] = converted_temperature;
        if (converted_temperature < 0x91a) {
            (&temperature_readings_view)[sensor_index] = 0x91a;
        }
        temperature_reading = (int)(short)(&temperature_readings_view)[sensor_index];
        update_temperature_fault(temperature_reading, sensor_index);
        sum = temperature_reading + sum;
        if (temperature_reading > (int)(uint)measurement_maximum_temperature) {
            measurement_maximum_temperature = (&temperature_readings_view)[sensor_index];
        }
        if (temperature_reading < (int)(uint)measurement_minimum_temperature) {
            measurement_minimum_temperature = (&temperature_readings_view)[sensor_index];
        }
        sensor_index = sensor_index + 1 & 0xff;
    } while (sensor_index < 4);
    mean_temperature = (short)(sum / 4);
    return;
}

#undef temperature_readings_view
#define cell_voltage_step_detected_view (*(uchar *)(((uchar *)&cell_voltage_step_detected) + 0))

/* Debounces large adjacent-cell differences with asymmetric recovery. */
void measurement_detect_cell_voltage_steps(void) {
    uchar i;
    ushort max = 0;
    ushort diff[16];
    for (i = 0; i < measurement_cell_count - 1; i++) {
        diff[i] =
            abs((short)compensated_cell_voltages[i] - (short)compensated_cell_voltages[i + 1]);
        if (diff[i] > max)
            max = diff[i];
    }
    if (max >= 800) {
        cell_voltage_step_clear_ticks = 0;
        if (cell_voltage_step_trip_ticks++ >= 5) {
            cell_voltage_step_trip_ticks = 0;
            cell_voltage_step_detected = 1;
        }
    } else {
        cell_voltage_step_trip_ticks = 0;
        if (cell_voltage_step_clear_ticks++ >= 300) {
            cell_voltage_step_clear_ticks = 0;
            cell_voltage_step_detected = 0;
        }
    }
}

#undef cell_voltage_step_detected_view

/* Runs voltage summary, temperature summary and cell-step detection. */
void measurement_update_voltage_and_temperature(void)

{
    measurement_update_voltage_summary();
    measurement_update_temperature_summary();
    measurement_detect_cell_voltage_steps();
    return;
}


/* Trims two 200-sample ADC histories and applies current calibration.
   match: The first-channel zero estimate subtracts the second-channel extrema.
   I retain that expression and the double-precision literal spellings. */
extern short calibration_offset_0, calibration_offset_1, calibration_offset_2, calibration_offset_3;
extern float calibration_scale_0, calibration_scale_1, calibration_scale_2, calibration_scale_3;
extern float high_range_current, low_range_current;
extern ushort precharge_step;
/* at: calibration_offset_0 0x20000170, calibration_offset_1 0x20000172, calibration_offset_2 0x20000174, calibration_offset_3 0x20000176, calibration_scale_0 0x20000160, calibration_scale_1 0x20000164, calibration_scale_2 0x20000168, calibration_scale_3 0x2000016C, high_range_current 0x20000184, low_range_current 0x20000188, precharge_step 0x20000064 */
/* 4009 converts both current channels with per-direction calibration scales and offsets, and
   uses the low-range channel while the high-range one reads 9.5 A or less. */
extern uchar pb5_output_state;
/* at: pb5_output_state 0x20000063 */
static __forceinline float read_first(int *sum)
{
    int max1, min1;
    int total;
    uchar i;

    max1 = -9999;
    min1 = 9999;
    total = 0;
    i = 0;
    do {
        total += secondary_current_samples[i];
        if (secondary_current_samples[i] > max1) {
            max1 = secondary_current_samples[i];
        }
        if (secondary_current_samples[i] < min1) {
            min1 = secondary_current_samples[i];
        }
        i++;
    } while (i < 200);
    total -= max1 + min1;
    *sum = total;
    if (total > 0) {
        if (pb5_output_state != 0) /* 4010: gain 3 when PB5 is set */
            return (float)total / 198.0f * ((float)adc_reference_scale / 4096.0f) * 1000.0f * 3.0f /
                          330.0f * calibration_scale_2 + calibration_offset_2;
        else
            return (float)total / 198.0f * ((float)adc_reference_scale / 4096.0f) * 1000.0f * 2.0f /
                          330.0f * calibration_scale_2 + calibration_offset_2;
    } else {
        if (pb5_output_state != 0)
            return (float)total / 198.0f * ((float)adc_reference_scale / 4096.0f) * 1000.0f * 3.0f /
                          330.0f * calibration_scale_0 + calibration_offset_0;
        else
            return (float)total / 198.0f * ((float)adc_reference_scale / 4096.0f) * 1000.0f * 2.0f /
                          330.0f * calibration_scale_0 + calibration_offset_0;
    }
}

void measurement_update_current(void) {
    int max2;
    int min2;
    int sum1;
    int sum2;
    uchar i;
    float current;
    float high;
    int high_whole;
    uchar f;

    current = read_first(&sum1);

    sum2 = 0;
    max2 = -9999;
    i = 0;
    min2 = 9999;
    do {
        sum2 += primary_current_samples[i];
        if (primary_current_samples[i] > max2) {
            max2 = primary_current_samples[i];
        }
        if (primary_current_samples[i] < min2) {
            min2 = primary_current_samples[i];
        }
        i++;
    } while (i < 200);
    if (current_zero_calibrated == 0) {
        f = capacity_latch_flags; /* match: first latch read through a function-scope local */
        /* match: an unread test of sum2 - max2 (the then-arm's first difference); gives the 198 the register the image uses */
        { uint z; z = (uint)(sum2 - max2 == 0); }
        if ((f & 8) && (capacity_latch_flags & 0x10)) {
            secondary_current_zero_estimate = (sum2 - max2 - min2) / 198;
            primary_current_zero_estimate = (sum1 - max2 - min2) / 198;
        } else {
            current_zero_calibrated = 1;
            secondary_current_zero = secondary_current_zero_estimate;
            primary_current_zero = primary_current_zero_estimate;
        }
        precharge_step = 0;
    }
    sum2 -= max2 + min2;
    if (sum2 > 0) {
        if (pb5_output_state != 0)
            high = (float)sum2 / 198.0f * ((float)adc_reference_scale / 4096.0f) *
                                     1000.0f * 3.0f / 15.0f * calibration_scale_3 + calibration_offset_3;
        else
            high = (float)sum2 / 198.0f * ((float)adc_reference_scale / 4096.0f) *
                                     1000.0f * 2.0f / 15.0f * calibration_scale_3 + calibration_offset_3;
    } else {
        if (pb5_output_state != 0)
            high = (float)sum2 / 198.0f * ((float)adc_reference_scale / 4096.0f) *
                                     1000.0f * 3.0f / 15.0f * calibration_scale_1 + calibration_offset_1;
        else
            high = (float)sum2 / 198.0f * ((float)adc_reference_scale / 4096.0f) *
                                     1000.0f * 2.0f / 15.0f * calibration_scale_1 + calibration_offset_1;
    }
    high_range_current = high;
    low_range_current = current;
    high_whole = (int)high;
    if (high_whole < 0) {
        high_whole = -high_whole;
    }
    if (high_whole <= 9500) {
        measurement_current = current;
        integrated_current = current;
    } else {
        measurement_current = high_range_current;
        integrated_current = high_range_current;
    }
    integrated_current = measurement_current - 30.0f;
}

#define capacity_learning_active_view (*(char *)(((uchar *)&capacity_learning_active) + 0))

/* Integrates current into remaining and displayed capacity with mode-dependent correction.
   match: I keep the unsigned qualifying test, wrap/cast forms and negated floating comparisons. */
static __forceinline uint capacity_rated_x8(void) { return measurement_rated_capacity * 8; }
void capacity_integrate_current(void) {
    uint cur;
    int integrated;
    float f;
    uint delta; /* default-mode rate, zero unless the current qualifies */
    uint step;  /* charge step added to the tick counter */

    delta = 0;
    integrated = (int)integrated_current;
    cur = (uint)integrated;
    if ((uint)integrated >= 201) {
        capacity_integrated_ticks = capacity_integrated_ticks + (uint)integrated;
    }
    if (capacity_integrated_ticks >= 0x15f900) {
        remaining_capacity = remaining_capacity + 1.0f;
        capacity_integrated_ticks = capacity_integrated_ticks - 0x15f900;
    } else if (capacity_integrated_ticks <= -0x15f900) {
        remaining_capacity = remaining_capacity - 1.0f;
        capacity_integrated_ticks = capacity_integrated_ticks + 0x15f900;
    }
    if (primary_soc > displayed_soc) {
        switch (measurement_current_mode) {
        case BMS_CURRENT_MODE_POSITIVE:
            if ((int)cur < 5000) {
                if ((int)cur < 500) {
                    step = (measurement_rated_capacity * 10) / 10;
                } else if ((int)cur < 1000) {
                    step = (measurement_rated_capacity * 9) / 10;
                } else if ((int)cur < 2000) {
                    step = capacity_rated_x8() / 10;
                } else if ((int)cur < 3000) {
                    step = (measurement_rated_capacity * 7) / 10;
                } else {
                    step = (measurement_rated_capacity * 6) / 10;
                }
                step = (int)(step * cur) / 1000;
            } else {
                f = (float)(int)(measurement_rated_capacity + cur);
                step = (int)(f * soc_correction_gain);
            }
            break;
        case BMS_CURRENT_MODE_NEGATIVE:
            step = (int)cur / 3;
            break;
        default:
            if (0 < (int)cur) {
                delta = (int)(measurement_rated_capacity * cur) / 1000;
            }
            step = delta;
            break;
        }
        {
            int ticks = capacity_display_integrated_ticks + step;
            capacity_display_integrated_ticks = ticks;
            if (ticks >= 0x15f900) {
                displayed_capacity = displayed_capacity + 1.0f;
                capacity_display_integrated_ticks = ticks - 0x15f900;
            } else if (ticks <= -0x15f900) {
                displayed_capacity = displayed_capacity - 1.0f;
                capacity_display_integrated_ticks = ticks + 0x15f900;
            }
        }
    } else if (primary_soc < displayed_soc) {
        if (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) {
            step = (int)cur / 3;
        } else if (measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE) {
            if ((int)cur < -5000) {
                f = (float)(int)(cur - (measurement_rated_capacity >> 2));
                step = (int)(f * soc_correction_gain);
            } else {
                if ((int)cur < -3000) {
                    step = (measurement_rated_capacity * 3) / 10;
                } else if ((int)cur < -2000) {
                    step = (measurement_rated_capacity * 5) / 10;
                } else if ((int)cur < -1000) {
                    step = (measurement_rated_capacity * 7) / 10;
                } else if ((int)cur < -500) {
                    step = (measurement_rated_capacity * 8) / 10;
                } else {
                    step = (measurement_rated_capacity * 10) / 10;
                }
                step = (int)(step * cur) / 1000;
            }
        } else {
            if ((int)cur < 0) {
                delta = (int)(cur * (measurement_rated_capacity << 1)) / 1000;
            }
            step = delta;
        }
        {
            int ticks = capacity_display_integrated_ticks + step;
            capacity_display_integrated_ticks = ticks;
            if (ticks >= 0x15f900) {
                displayed_capacity = displayed_capacity + 1.0f;
                capacity_display_integrated_ticks = ticks - 0x15f900;
            } else if (ticks <= -0x15f900) {
                displayed_capacity = displayed_capacity - 1.0f;
                capacity_display_integrated_ticks = ticks + 0x15f900;
            }
        }
    } else {
        displayed_capacity = remaining_capacity;
        capacity_display_integrated_ticks = capacity_integrated_ticks;
    }
    if (!(remaining_capacity >= 0.0f)) {
        remaining_capacity = 0.0f;
        return;
    }
    if (capacity_learning_active == 0 && !(remaining_capacity <= full_capacity)) {
        remaining_capacity = full_capacity;
        return;
    }
    if (remaining_capacity > 65535.0f) {
        remaining_capacity = 65535.0f;
    }
}

/* 4010: the packs heard (high byte) and the packs taking part (low byte); a peer counts itself. */
ushort pack_count_peers(void) {
    ushort heard = 0;
    ushort active = 0;
    uchar i = 0;

    if (pack_address == 0) {
        do {
            if (measurement_peer_records[i].reply_seen == 1)
                heard++;
            if (measurement_peer_records[i].participation_state != 0)
                active++;
            i++;
        } while (i <= 6);
    } else {
        if (measurement_peer_records[pack_address].reply_seen == 1)
            heard = 1;
        if (measurement_peer_records[pack_address].participation_state != 0)
            active = 1;
    }
    return active + heard * 256;
}

#undef capacity_learning_active_view

/* Accumulates negative current and persists cycle completion state. */
void capacity_update_cycle_count(void)

{

    if ((cycle_count_flags & 1) != 0) {
        cycle_count_flags = 0;
        cycle_count = cycle_count + 1;
        eeprom_write_word(10, cycle_count);
        eeprom_write_word(0x10, (ushort)cycle_count_flags);
    }
    if ((integrated_current < 0.0f) && ((cycle_count_flags & 1) == 0)) {
        cycle_integrated_capacity = cycle_integrated_capacity - integrated_current / 360000.0f;
        if ((double)cycle_integrated_capacity > full_capacity * 0.8) {
            if ((double)cycle_integrated_capacity > measurement_rated_capacity * 0.2) {
                cycle_integrated_capacity = 0.0f;
                cycle_count_flags = cycle_count_flags | 1;
                eeprom_write_word(0xe, (ushort)cycle_integrated_capacity);
                eeprom_write_word(0x10, (ushort)cycle_count_flags);
                return;
            }
        }
    }
    return;
}

/* Publishes an operating status from output and full-capacity latch bits. */
void capacity_update_operating_status(void)

{
    if (((int)((uint)power_output_status_flags << 0x1e) < 0) &&
        ((int)((uint)power_output_status_flags << 0x1d) < 0)) {
        operating_status_ticks++;
        if (operating_status_ticks >= 4) {
            operating_status_ticks = 4;
            capacity_operating_status = 1;
            return;
        }
        capacity_operating_status = 0;
        return;
    }
    if ((capacity_latch_flags & 1) != 0) {
        /* 4011: status 2 only while one of the two outputs is on */
        if (((int)((uint)power_output_status_flags << 0x1e) >= 0) &&
            ((int)((uint)power_output_status_flags << 0x1d) >= 0)) {
            capacity_operating_status = 0;
            return;
        }
        capacity_operating_status = 2;
        return;
    }
    capacity_operating_status = 0;
    operating_status_ticks = 0;
    return;
}

#define cell_voltage_step_detected_view (*(char *)(((uchar *)&cell_voltage_step_detected) + 0))
#define capacity_learning_active_view (*(uchar *)(((uchar *)&capacity_learning_active) + 0))
#define full_capacity_recorded_view (*(char *)(((uchar *)&full_capacity_recorded) + 0))
#define model_code_view (*(char *)(((uchar *)model_code) + 0))
#define model_code_offset_1_view (*(char *)(((uchar *)model_code) + 1))
#define capacity_full_latch_view (*(uchar *)(((uchar *)&capacity_full_latch) + 0))
#define capacity_learning_ticks_view (*(uint *)(((uchar *)&capacity_learning_ticks) + 0))

/* Latches upper-voltage limits, updates learned capacity and persists full state. */
void capacity_latch_full_voltage(void)

{
    float rated_capacity;

    if (((voltage_current_limit_flags & 1) == 0) && ((voltage_current_limit_flags & 4) == 0) &&
        ((protection_flag_bytes[0] & 1) == 0)) { /* 4010 */
        capacity_full_voltage_seen = '\0';
    } else if ((cell_voltage_step_detected_view == '\0') && (capacity_full_voltage_seen == '\0')) {
        if (capacity_learning_active_view == 0) {
            remaining_capacity = full_capacity;
            displayed_capacity = full_capacity;
        }
        if (full_capacity_recorded_view == '\0') {
            full_capacity_recorded_view = '\x01';
            eeprom_write_word(4, (ushort)full_capacity_recorded_view);
            if (capacity_learning_active_view != 0) {
                rated_capacity = ((float)(uint)((uint)measurement_rated_capacity));
                if (rated_capacity >= remaining_capacity) {
                    full_capacity = remaining_capacity;
                } else {
                    if (((model_code_view == 'B') && (model_code_offset_1_view == 'G')) ||
                        ((model_code_view == 'D' && ((model_code_offset_1_view == 'G' ||
                                                      (model_code_offset_1_view == 'Y')))))) {
                        if (remaining_capacity > 17300.0f) {
                            full_capacity = 17300.0f;
                        } else {
                            full_capacity = remaining_capacity;
                        }
                    } else if ((model_code_view == 'D') && ((((model_code_offset_1_view == 'X' ||
                                                               (model_code_offset_1_view == 'Z')) ||
                                                              (model_code_offset_1_view == 'W')) ||
                                                             (model_code_offset_1_view == 'F')))) {
                        if (remaining_capacity > 20000.0f) {
                            full_capacity = 20000.0f;
                        } else {
                            full_capacity = remaining_capacity;
                        }
                    } else if ((model_code_view == 'A') && (model_code_offset_1_view == 'H')) {
                        if (remaining_capacity > 20000.0f) {
                            full_capacity = 20000.0f;
                        } else {
                            full_capacity = remaining_capacity;
                        }
                    } else if ((float)(measurement_rated_capacity + 400) < remaining_capacity) {
                        full_capacity = (float)(measurement_rated_capacity + 400);
                    } else {
                        full_capacity = remaining_capacity;
                    }
                }
                capacity_full_latch_view = 1;
                capacity_latch_flags = capacity_latch_flags | 1;
                if (full_capacity < (float)((uint)measurement_rated_capacity * 8 / 10)) { /* 4010 */
                    full_capacity = (float)((uint)measurement_rated_capacity * 8 / 10);
                }
                full_capacity_snapshot = full_capacity;
                capacity_learning_active_view = 0;
                capacity_learning_ticks_view = 0;
                if ((int)((uint)cycle_count_flags << 0x1e) < 0) {
                    ushort count;
                    cycle_count_flags = 0;
                    count = (ushort)(cycle_count + 1);
                    cycle_count = count;
                    cycle_integrated_capacity = 0.0f;
                    eeprom_write_word(10, count);
                    eeprom_write_word(0xe, (ushort)cycle_integrated_capacity);
                    eeprom_write_word(0x10, (ushort)cycle_count_flags);
                }
                eeprom_write_word(2, (ushort)capacity_learning_active_view);
                eeprom_write_word(6, (ushort)remaining_capacity);
                eeprom_write_word(8, (ushort)full_capacity);
            }
        }
        capacity_full_voltage_seen = '\x01';
    }
    return;
}

#undef cell_voltage_step_detected_view
#undef capacity_learning_active_view
#undef full_capacity_recorded_view
#undef model_code_view
#undef model_code_offset_1_view
#undef capacity_full_latch_view
#undef capacity_learning_ticks_view
#define cell_voltage_step_detected_view (*(char *)(((uchar *)&cell_voltage_step_detected) + 0))
#define capacity_learning_active_view (*(char *)(((uchar *)&capacity_learning_active) + 0))
#define full_capacity_recorded_view (*(uchar *)(((uchar *)&full_capacity_recorded) + 0))
#define capacity_learning_ticks_view (*(uint *)(((uchar *)&capacity_learning_ticks) + 0))

/* Latches lower-voltage limits, zeroes remaining capacity and persists empty state. */
void capacity_latch_empty_voltage(void)

{
    if (((voltage_current_limit_flags & 2) == 0) && ((voltage_current_limit_flags & 8) == 0) &&
        ((protection_flag_bytes[0] & 2) == 0)) { /* 4010 */
        capacity_empty_voltage_seen = '\0';
    } else if ((cell_voltage_step_detected_view == '\0') && (capacity_empty_voltage_seen == '\0')) {
        capacity_empty_voltage_seen = '\x01';
        if (remaining_capacity != 0.0f) {
            remaining_capacity = 0;
        }
        if (-1 < (int)((uint)cycle_count_flags << 0x1e)) {
            cycle_count_flags |= 2;
            eeprom_write_word(0x10, (ushort)cycle_count_flags);
        }
        if (capacity_learning_active_view == '\0') {
            capacity_learning_active_view = 1;
            full_capacity_recorded_view = 0;
            capacity_learning_ticks_view = 0;
            eeprom_write_word(2, (ushort)capacity_learning_active_view);
            eeprom_write_word(4, (ushort)full_capacity_recorded_view);
            eeprom_write_word(6, 0);
            return;
        }
    }
    return;
}

#undef cell_voltage_step_detected_view
#undef capacity_learning_active_view
#undef full_capacity_recorded_view
#undef capacity_learning_ticks_view
#define model_code_view (*(char *)(((uchar *)model_code) + 0))
#define model_code_offset_1_view (*(char *)(((uchar *)model_code) + 1))

/* Copies one model-specific low-SOC voltage curve into the working table. */
void soc_select_model_curve(void) {
    uchar row;
    uchar column;

    row = 0;
    if ((model_code[0] == 'B' && model_code[1] == 'J') ||
        (model_code[0] == 'D' && model_code[1] == 'X')) {
        do {
            column = 0;
            do {
                soc_model_mean_voltage_curve[row][column] = soc_model_curve_bj_dx[row][column];
                column++;
            } while (column < 5);
            row++;
        } while (row < 10);
    } else if (model_code[0] == 'B' && (model_code[1] == 'E' || model_code[1] == 'K')) {
        do {
            column = 0;
            do {
                soc_model_mean_voltage_curve[row][column] = soc_model_curve_be_bk[row][column];
                column++;
            } while (column < 5);
            row++;
        } while (row < 10);
    }
}

#undef model_code_view
#undef model_code_offset_1_view

/* Returns the full-capacity scalar. */
float capacity_get_full_capacity(void)

{
    return full_capacity;
}

/* 4009 has a second copy of the getter; the settings code calls this one. */
float capacity_read_full_capacity(void)

{
    return full_capacity;
}

/* Classifies sustained low-current history and selects a mean-voltage correction. */
uint soc_evaluate_rest_correction(void) {
    uchar ret = 0;

    if (soc_rest_ticks >= 1800) {
        if (soc_correction_state >= BMS_SOC_CORRECTION_ACTIVE &&
            soc_correction_state <= BMS_SOC_CORRECTION_SPECIAL_LAST) {
            soc_rest_positive_bin = 0;
            soc_rest_near_zero_bin = 0;
            soc_rest_negative1000_bin = 0;
            soc_rest_negative2000_bin = 0;
            soc_rest_negative3000_bin = 0;
        } else if (soc_rest_integrated_current >= 180000) {
            if (measurement_current < -200.0f) {
                soc_rest_ticks = 0;
            } else {
                ret = 2;
            }
        } else {
            ret = soc_rest_near_zero_bin;
            if (ret < soc_rest_negative1000_bin)
                ret = soc_rest_negative1000_bin;
            if (ret < soc_rest_negative2000_bin)
                ret = soc_rest_negative2000_bin;
            if (ret < soc_rest_negative3000_bin)
                ret = soc_rest_negative3000_bin;
            if (ret < soc_rest_positive_bin)
                ret = soc_rest_positive_bin;
            if (soc_rest_negative3000_bin == ret || soc_rest_integrated_current < -1800000) {
                if (measurement_rated_capacity <= 6000) {
                    soc_mean_voltage_offset = 7;
                } else if (measurement_rated_capacity <= 11000) {
                    soc_mean_voltage_offset = 5;
                } else {
                    soc_mean_voltage_offset = 4;
                }
                ret = 1;
            } else if (soc_rest_negative2000_bin == ret || soc_rest_integrated_current < -1200000) {
                if (measurement_rated_capacity <= 6000) {
                    soc_mean_voltage_offset = 5;
                } else if (measurement_rated_capacity <= 11000) {
                    soc_mean_voltage_offset = 4;
                } else {
                    soc_mean_voltage_offset = 3;
                }
                ret = 1;
            } else if (soc_rest_negative1000_bin == ret || soc_rest_integrated_current < -600000) {
                {
                    uchar idle_ties_peak;
                    idle_ties_peak = (soc_rest_near_zero_bin == ret);
                }
                if (measurement_rated_capacity <= 6000) {
                    soc_mean_voltage_offset = 4;
                } else if (measurement_rated_capacity <= 11000) {
                    soc_mean_voltage_offset = 3;
                } else {
                    soc_mean_voltage_offset = 2;
                }
                ret = 1;
            } else {
                if (soc_rest_integrated_current < -180000) {
                    if (measurement_rated_capacity <= 6000) {
                        soc_mean_voltage_offset = 2;
                    } else if (measurement_rated_capacity <= 11000) {
                        soc_mean_voltage_offset = 1;
                    } else {
                        soc_mean_voltage_offset = 1;
                    }
                } else {
                    soc_mean_voltage_offset = 0;
                }
                ret = 1;
            }
        }
        if (measurement_current < -2000.0f || measurement_current > 2000.0f ||
            displayed_soc >= 80) {
            soc_rest_ticks = 0;
            soc_rest_integrated_current = 0;
            ret = 0;
        }
    } else {
        if (measurement_current > -2000.0f && measurement_current < 2000.0f && displayed_soc < 80) {
            if (soc_rest_ticks >= 1200) {
                if (soc_rest_ticks % 10 == 0) {
                    soc_rest_current_history[soc_rest_history_index] = (int)measurement_current;
                    if (soc_rest_current_history[soc_rest_history_index] < -3000) {
                        soc_rest_negative3000_bin++;
                    } else if (soc_rest_current_history[soc_rest_history_index] < -2000) {
                        soc_rest_negative2000_bin++;
                    } else if (soc_rest_current_history[soc_rest_history_index] < -1000) {
                        soc_rest_negative1000_bin++;
                    } else if (soc_rest_current_history[soc_rest_history_index] < 300) {
                        soc_rest_near_zero_bin++;
                    } else if (soc_rest_current_history[soc_rest_history_index] < 1000) {
                        soc_rest_positive_bin++;
                    }
                    soc_rest_history_index++;
                }
                soc_rest_integrated_current += (int)measurement_current;
            } else {
                soc_rest_history_index = 0;
            }
            soc_rest_ticks++;
        } else {
            soc_rest_ticks = 0;
            soc_rest_integrated_current = 0;
            soc_rest_positive_bin = 0;
            soc_rest_near_zero_bin = 0;
            soc_rest_negative1000_bin = 0;
            soc_rest_negative2000_bin = 0;
            soc_rest_negative3000_bin = 0;
            if (measurement_current > -1000.0f && displayed_soc >= 90) {
                if (soc_high_positive_current_ticks <= 1800) {
                    soc_high_positive_current_ticks++;
                } else {
                    ret = 0x20;
                }
            } else {
                soc_high_positive_current_ticks = 0;
            }
        }
    }
    if (soc_correction_state >= BMS_SOC_CORRECTION_ACTIVE &&
        soc_correction_state <= BMS_SOC_CORRECTION_SPECIAL_LAST) {
        soc_rest_ticks = 0;
        soc_high_positive_current_ticks = 0;
        soc_rest_integrated_current = 0;
        ret = 0;
        soc_rest_positive_bin = 0;
        soc_rest_near_zero_bin = 0;
        soc_rest_negative1000_bin = 0;
        soc_rest_negative2000_bin = 0;
        soc_rest_negative3000_bin = 0;
    }
    return ret;
}

/* Interpolates SOC from the second-highest selected-cell voltage and minimum temperature. */
uchar soc_lookup_high_cell(void) {
    uchar found_columns = 0;
    uchar row;
    short column_soc[6] = {100, 100, 100, 100, 100};
    ushort temperature;
    ushort cell_voltage;

    temperature = measurement_minimum_temperature;
    cell_voltage = sorted_selected_cell_voltages[1];
    row = 1;
    do {
        if ((found_columns & 1) == 0 && soc_high_cell_curve[row][1] >= cell_voltage) {
            found_columns |= 1;
            column_soc[1] =
                (cell_voltage - soc_high_cell_curve[row - 1][1]) * 1000 /
                    (int)((float)(soc_high_cell_curve[row][1] - soc_high_cell_curve[row - 1][1]) *
                          1000.0f / 5.0f) +
                soc_high_cell_curve[row - 1][0];
        }
        if ((found_columns & 2) == 0 && soc_high_cell_curve[row][2] >= cell_voltage) {
            found_columns |= 2;
            column_soc[2] =
                (cell_voltage - soc_high_cell_curve[row - 1][2]) * 1000 /
                    (int)((float)(soc_high_cell_curve[row][2] - soc_high_cell_curve[row - 1][2]) *
                          1000.0f / 5.0f) +
                soc_high_cell_curve[row - 1][0];
        }
        if ((found_columns & 4) == 0 && soc_high_cell_curve[row][3] >= cell_voltage) {
            found_columns |= 4;
            column_soc[3] =
                (cell_voltage - soc_high_cell_curve[row - 1][3]) * 1000 /
                    (int)((float)(soc_high_cell_curve[row][3] - soc_high_cell_curve[row - 1][3]) *
                          1000.0f / 5.0f) +
                soc_high_cell_curve[row - 1][0];
        }
        if ((found_columns & 8) == 0 && soc_high_cell_curve[row][4] >= cell_voltage) {
            found_columns |= 8;
            column_soc[4] =
                (cell_voltage - soc_high_cell_curve[row - 1][4]) * 1000 /
                    (int)((float)(soc_high_cell_curve[row][4] - soc_high_cell_curve[row - 1][4]) *
                          1000.0f / 5.0f) +
                soc_high_cell_curve[row - 1][0];
        }
        row++;
    } while (row <= 6);
    if (temperature >= 3180) {
        column_soc[0] = column_soc[1];
    } else if (temperature >= 2980) {
        column_soc[0] =
            column_soc[1] + (temperature - 3180) * (column_soc[1] - column_soc[2]) / 200;
    } else if (temperature >= 2830) {
        column_soc[0] =
            column_soc[2] + (temperature - 2980) * (column_soc[2] - column_soc[3]) / 150;
    } else if (temperature >= 2780) {
        column_soc[0] = column_soc[3] + (temperature - 2830) * (column_soc[3] - column_soc[4]) / 50;
    } else if (temperature >= 2730) {
        column_soc[0] = column_soc[4] + (temperature - 2780) * (column_soc[3] - column_soc[4]) / 50;
    } else {
        column_soc[0] = column_soc[4];
    }
    if (column_soc[0] < 1) {
        return 1;
    }
    return column_soc[0];
}

/* Trimmed ten-sample average of the high-cell SOC lookup; zero input resets.
   A disabled or incomplete history returns zero. I retain the reset and trimmed-mean order. */
uint soc_average_high_cell(int enabled)

{
    uchar new_sample;
    uint sample;
    uint maximum_sample;
    uint minimum_sample;
    uint sample_index;
    uint average;
    ushort sample_sum;

    sample_sum = 0;
    sample_index = 0;
    if (enabled == 0) {
        if (soc_high_cell_history[0] != 0) {
            do {
                (&soc_high_cell_history[0])[sample_index] = 0;
                sample_index = sample_index + 1 & 0xff;
            } while (sample_index < 10);
        }
        average = 0;
    } else {
        if (soc_high_cell_history_index < 10) {
            new_sample = soc_lookup_high_cell();
            (&soc_high_cell_history[0])[soc_high_cell_history_index] = new_sample;
            soc_high_cell_history_index++;
        } else {
            soc_high_cell_history_index = 0;
            new_sample = soc_lookup_high_cell();
            (&soc_high_cell_history[0])[soc_high_cell_history_index] = new_sample;
            soc_high_cell_history_index++;
        }
        maximum_sample = (uint)soc_high_cell_history[0];
        minimum_sample = maximum_sample;
        do {
            sample = (uint)(&soc_high_cell_history[0])[sample_index];
            if (sample == 0) {
                return 0;
            }
            if (sample > maximum_sample) {
                maximum_sample = sample;
            }
            if (sample < minimum_sample) {
                minimum_sample = sample;
            }
            sample_sum = sample + sample_sum & 0xffff;
            sample_index = sample_index + 1 & 0xff;
        } while (sample_index < 10);
        sample_sum -= maximum_sample;
        sample_sum -= minimum_sample;
        average = sample_sum / 8;
        if (100 < average) {
            average = 100;
        }
        average = average & 0xff;
    }
    return average;
}

/* Interpolates SOC from selected-cell sorted index 14 and minimum temperature. */
uchar soc_lookup_low_cell(void) {
    uchar found_columns = 0;
    uchar row;
    short column_soc[6] = {100, 100, 100, 100, 100, 100};
    ushort temperature;
    ushort cell_voltage;

    temperature = measurement_minimum_temperature;
    cell_voltage = sorted_selected_cell_voltages[14];
    row = 1;
    do {
        if ((found_columns & 1) == 0 && soc_low_cell_curve[row][1] >= cell_voltage) {
            found_columns |= 1;
            column_soc[1] =
                (cell_voltage - soc_low_cell_curve[row - 1][1]) * 1000 /
                    (int)((float)(soc_low_cell_curve[row][1] - soc_low_cell_curve[row - 1][1]) *
                          1000.0f / 5.0f) +
                soc_low_cell_curve[row - 1][0];
        }
        if ((found_columns & 2) == 0 && soc_low_cell_curve[row][2] >= cell_voltage) {
            found_columns |= 2;
            column_soc[2] =
                (cell_voltage - soc_low_cell_curve[row - 1][2]) * 1000 /
                    (int)((float)(soc_low_cell_curve[row][2] - soc_low_cell_curve[row - 1][2]) *
                          1000.0f / 5.0f) +
                soc_low_cell_curve[row - 1][0];
        }
        if ((found_columns & 4) == 0 && soc_low_cell_curve[row][3] >= cell_voltage) {
            found_columns |= 4;
            column_soc[3] =
                (cell_voltage - soc_low_cell_curve[row - 1][3]) * 1000 /
                    (int)((float)(soc_low_cell_curve[row][3] - soc_low_cell_curve[row - 1][3]) *
                          1000.0f / 5.0f) +
                soc_low_cell_curve[row - 1][0];
        }
        if ((found_columns & 8) == 0 && soc_low_cell_curve[row][4] >= cell_voltage) {
            found_columns |= 8;
            column_soc[4] =
                (cell_voltage - soc_low_cell_curve[row - 1][4]) * 1000 /
                    (int)((float)(soc_low_cell_curve[row][4] - soc_low_cell_curve[row - 1][4]) *
                          1000.0f / 5.0f) +
                soc_low_cell_curve[row - 1][0];
        }
        if ((found_columns & 16) == 0 && soc_low_cell_curve[row][5] >= cell_voltage) {
            found_columns |= 16;
            column_soc[5] =
                (cell_voltage - soc_low_cell_curve[row - 1][5]) * 1000 /
                    (int)((float)(soc_low_cell_curve[row][5] - soc_low_cell_curve[row - 1][5]) *
                          1000.0f / 5.0f) +
                soc_low_cell_curve[row - 1][0];
        }
        row++;
    } while (row <= 6);
    if (temperature >= 3180) {
        column_soc[0] = column_soc[1];
    } else if (temperature >= 2980) {
        column_soc[0] =
            column_soc[1] + (temperature - 3180) * (column_soc[1] - column_soc[2]) / 200;
    } else if (temperature >= 2930) {
        column_soc[0] = column_soc[2] + (temperature - 2980) * (column_soc[2] - column_soc[3]) / 50;
    } else if (temperature >= 2830) {
        column_soc[0] =
            column_soc[3] + (temperature - 2930) * (column_soc[3] - column_soc[4]) / 100;
    } else if (temperature >= 2780) {
        column_soc[0] = column_soc[4] + (temperature - 2830) * (column_soc[4] - column_soc[5]) / 50;
    } else if (temperature >= 2730) {
        column_soc[0] = column_soc[5] + (temperature - 2780) * (column_soc[4] - column_soc[5]) / 50;
    } else {
        column_soc[0] = column_soc[5];
    }
    if (column_soc[0] < 1) {
        return 1;
    }
    return column_soc[0];
}

/* Trimmed ten-sample average of the low-cell lookup; incomplete history returns100.
   A disabled or incomplete history returns100, unlike the high-cell helper. */
uint soc_average_low_cell(int enabled)

{
    uchar new_sample;
    uint sample;
    uint maximum_sample;
    uint minimum_sample;
    uint sample_index;
    uint average;
    ushort sample_sum;

    sample_sum = 0;
    sample_index = 0;
    if (enabled == 0) {
        if (soc_low_cell_history[0] != 0) {
            do {
                (&soc_low_cell_history[0])[sample_index] = 0;
                sample_index = sample_index + 1 & 0xff;
            } while (sample_index < 10);
        }
        average = 100;
    } else {
        if (soc_low_cell_history_index < 10) {
            new_sample = soc_lookup_low_cell();
            (&soc_low_cell_history[0])[soc_low_cell_history_index] = new_sample;
            soc_low_cell_history_index++;
        } else {
            soc_low_cell_history_index = 0;
            new_sample = soc_lookup_low_cell();
            (&soc_low_cell_history[0])[soc_low_cell_history_index] = new_sample;
            soc_low_cell_history_index++;
        }
        maximum_sample = (uint)soc_low_cell_history[0];
        minimum_sample = maximum_sample;
        do {
            sample = (uint)(&soc_low_cell_history[0])[sample_index];
            if (sample == 0) {
                return 100;
            }
            if (sample > maximum_sample) {
                maximum_sample = sample;
            }
            if (sample < minimum_sample) {
                minimum_sample = sample;
            }
            sample_sum = sample + sample_sum & 0xffff;
            sample_index = sample_index + 1 & 0xff;
        } while (sample_index < 10);
        sample_sum -= maximum_sample;
        sample_sum -= minimum_sample;
        average = sample_sum / 8;
        if (100 < average) {
            average = 100;
        }
        average = average & 0xff;
    }
    return average;
}

/* Returns an alternating correction tick unless the correction state is active. */
extern uchar soc_correction_inhibit;
/* at: soc_correction_inhibit 0x2000011F */
uint soc_correction_tick(void) {
    uint result = 0;
    if (soc_correction_tick_divider++ != 0) {
        soc_correction_tick_divider = 0;
        if (soc_correction_inhibit == 0 && /* 4010 */
            soc_correction_state != BMS_SOC_CORRECTION_ACTIVE)
            result = 1;
    }
    return result;
}

#define ambient_temperature_view (*(ushort *)(((uchar *)temperature_readings) + 8))

/* Applies hysteresis and a derating table to the ambient temperature channel. */
ushort current_limit_from_ambient_temperature(void) {
    short temperature_reading;
    ushort held_temperature;
    uchar table_index;

    if ((temperature_reading = temperature_readings[4]) <
        (held_temperature = ambient_temperature_held)) {
        if (temperature_reading < held_temperature - 30) {
            held_temperature = temperature_readings[4];
            ambient_temperature_held = held_temperature;
        }
    } else {
        held_temperature = temperature_readings[4];
        ambient_temperature_held = held_temperature;
    }
    if (held_temperature > 3730) {
        return 5;
    }
    if (held_temperature >= 3640) {
        table_index = (held_temperature - 3630) / 10 - 1;
        return ambient_rate_limits[table_index];
    }
    return 115;
}

#undef ambient_temperature_view

/* Maps temperature to the eleven discharge-current lookup columns. */
uint discharge_temperature_band(uint temperature) {
    uint result = 0;
    if (temperature > 0x9e2) {
        if (temperature <= 0xa46)
            result = 1;
        else if (temperature <= 0xaaa)
            result = 2;
        else if (temperature <= 0xb72)
            result = 3;
        else if (temperature < 0xc3a)
            result = 4;
        else if (temperature < 0xc58)
            result = 5;
        else if (temperature < 0xc76)
            result = 6;
        else if (temperature < 0xc94)
            result = 7;
        else if (temperature < 0xcb2)
            result = 8;
        else if (temperature < 0xcd0)
            result = 9;
        else
            result = 10;
    }
    return result;
}

/* Maps cell voltage to the six discharge-current lookup rows. */
uint discharge_voltage_band(uint cell_voltage) {
    uint result = 0;
    if (cell_voltage > 0x7d0) {
        if (cell_voltage <= 0xb04)
            result = 1;
        else if (cell_voltage <= 0xb54)
            result = 2;
        else if (cell_voltage <= 0xbb8)
            result = 3;
        else if (cell_voltage <= 0xc1c)
            result = 4;
        else if (cell_voltage <= 0xe74)
            result = 5;
        else
            result = 5;
    }
    return result;
}

/* Combines held minimum/maximum temperature and minimum-cell voltage bands. */
ushort discharge_limit_from_cell_conditions(void) {
    ushort limits[3] = {0};
    uint max_cache;
    uint min_cache, voltage_cache;
    uint max_level, min_level, voltage_level;
    uint held;
    if (measurement_maximum_temperature >= 2980) {
        held = discharge_maximum_temperature_held;
        if (measurement_maximum_temperature < held) {
            discharge_maximum_temperature_hold_ticks++;
            if ((int)measurement_maximum_temperature < (int)held - 30) {
                max_cache = measurement_maximum_temperature;
                discharge_maximum_temperature_held = measurement_maximum_temperature;
            } else
                max_cache = held;
            if (discharge_temperature_band(measurement_maximum_temperature) == discharge_maximum_temperature_band) {
                max_cache = measurement_maximum_temperature;
                discharge_maximum_temperature_held = measurement_maximum_temperature;
            }
        } else {
            discharge_maximum_temperature_hold_ticks = 0;
            discharge_maximum_temperature_held = measurement_maximum_temperature;
            max_cache = measurement_maximum_temperature;
        }
    } else {
        held = discharge_maximum_temperature_held;
        if (measurement_maximum_temperature < held) {
            discharge_maximum_temperature_hold_ticks = 0;
            discharge_maximum_temperature_held = measurement_maximum_temperature;
            max_cache = measurement_maximum_temperature;
        } else {
            discharge_maximum_temperature_hold_ticks++;
            if (measurement_maximum_temperature > held + 10 || discharge_maximum_temperature_hold_ticks >= 600) {
                max_cache = measurement_maximum_temperature;
                discharge_maximum_temperature_held = measurement_maximum_temperature;
            } else
                max_cache = held;
            if (discharge_temperature_band(measurement_maximum_temperature) == discharge_maximum_temperature_band) {
                max_cache = measurement_maximum_temperature;
                discharge_maximum_temperature_held = measurement_maximum_temperature;
            }
        }
    }
    if (measurement_minimum_temperature >= 2980) {
        held = discharge_minimum_temperature_held;
        if (measurement_minimum_temperature < held) {
            discharge_minimum_temperature_hold_ticks++;
            if ((int)measurement_minimum_temperature < (int)held - 30) {
                min_cache = measurement_minimum_temperature;
                discharge_minimum_temperature_held = measurement_minimum_temperature;
            } else
                min_cache = held;
            if (discharge_temperature_band(measurement_minimum_temperature) == discharge_minimum_temperature_band) {
                min_cache = measurement_minimum_temperature;
                discharge_minimum_temperature_held = measurement_minimum_temperature;
            }
        } else {
            discharge_minimum_temperature_hold_ticks = 0;
            discharge_minimum_temperature_held = measurement_minimum_temperature;
            min_cache = measurement_minimum_temperature;
        }
    } else {
        held = discharge_minimum_temperature_held;
        if (measurement_minimum_temperature < held) {
            discharge_minimum_temperature_hold_ticks = 0;
            discharge_minimum_temperature_held = measurement_minimum_temperature;
            min_cache = measurement_minimum_temperature;
        } else {
            discharge_minimum_temperature_hold_ticks++;
            if (measurement_minimum_temperature > held + 10 || discharge_minimum_temperature_hold_ticks >= 600) {
                min_cache = measurement_minimum_temperature;
                discharge_minimum_temperature_held = measurement_minimum_temperature;
            } else
                min_cache = held;
            if (discharge_temperature_band(measurement_minimum_temperature) == discharge_minimum_temperature_band) {
                min_cache = measurement_minimum_temperature;
                discharge_minimum_temperature_held = measurement_minimum_temperature;
            }
        }
    }
    { uint z; z = (uint)(min_cache == 0); } /* match: unread test; gives min_cache the extra use the 4010 image's colouring needs */
    if (minimum_selected_cell_voltage < discharge_cell_voltage_held) {
        discharge_cell_voltage_hold_ticks = 0;
        discharge_cell_voltage_held = minimum_selected_cell_voltage;
        voltage_cache = minimum_selected_cell_voltage;
        discharge_voltage_recovery_seen = 0;
    } else {
        voltage_cache = discharge_cell_voltage_held;
        if (discharge_cell_voltage_hold_ticks <= 1200)
            discharge_cell_voltage_hold_ticks++;
        if (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE)
            discharge_voltage_recovery_seen = measurement_current_mode;
        if ((minimum_selected_cell_voltage > discharge_cell_voltage_held + 150 || discharge_cell_voltage_hold_ticks >= 1200) &&
            discharge_voltage_recovery_seen == 1) {
            voltage_cache = minimum_selected_cell_voltage;
            discharge_cell_voltage_held = minimum_selected_cell_voltage;
        }
        if (discharge_voltage_band(minimum_selected_cell_voltage) == discharge_cell_voltage_band) {
            voltage_cache = minimum_selected_cell_voltage;
            discharge_cell_voltage_held = minimum_selected_cell_voltage;
        }
    }
    min_level = discharge_temperature_band(min_cache);
    max_level = discharge_temperature_band(max_cache);
    voltage_level = discharge_voltage_band(voltage_cache);
    discharge_maximum_temperature_band = max_level;
    discharge_minimum_temperature_band = min_level;
    discharge_cell_voltage_band = voltage_level;
    if (model_code[0] == 'P' && model_code[1] == 'B' &&
        (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
         model_code[2] == 'M')) { /* 4010 */
        limits[1] = discharge_rate_limits_pb[voltage_level][min_level];
        limits[2] = discharge_rate_limits_pb[voltage_level][max_level];
    } else {
        limits[1] = discharge_rate_limits[voltage_level][min_level];
        limits[2] = discharge_rate_limits[voltage_level][max_level];
    }
    if (limits[1] > limits[2])
        limits[0] = limits[2];
    else
        limits[0] = limits[1];
    return limits[0];
}

/* Selects the discharge rate ceiling from rated capacity. */
extern uchar heating_inhibit, v_200000B9;
/* at: heating_inhibit 0x200000B8, v_200000B9 0x200000B9, discharge_limit_from_capacity 0x0801B9CE */
ushort discharge_duration_ticks[7];

#define model_code_view (*(char *)(((uchar *)model_code) + 0))
#define model_code_offset_1_view (*(char *)(((uchar *)model_code) + 1))
#define limit_discharge_overcurrent BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overcurrent)
/* 4009 replaces the rated-capacity limit with a model limit: the A and P families' B variant
   discharge at up to 115 A, and the A family's C and H variants fall back to 60 A once the
   discharge current has stayed high for too long. Counters 0 to 2 time the current above three
   levels, 3 the time below the lowest, 4 a hot MOSFET, 5 the fallbacks and 6 the second
   counter's hold. */
uint discharge_limit_from_capacity(void) {
    ushort limit = 0;
    ushort discharge_amps = 0;

    if (model_code_view == 'A' && model_code_offset_1_view == 'B') {
        return 115;
    }
    if (model_code_view == 'P' && model_code_offset_1_view == 'B' && model_code[2] == 'G') { /* 4010 */
        return 115;
    }
    if (model_code_view == 'A' && model_code_offset_1_view == 'C') {
        if (measurement_current < 0.0f) {
            discharge_amps = abs((int)measurement_current) / 1000;
        }
        if (discharge_amps < 60) {
            discharge_duration_ticks[3]++;
            { uint z; z = (uint)(discharge_amps == 0); }
        } else {
            discharge_duration_ticks[3] = 0;
            if (discharge_amps >= 100) {
                discharge_duration_ticks[0]++;
            }
            if (discharge_amps >= 80) {
                discharge_duration_ticks[1]++;
            }
            if (discharge_amps >= 65) {
                discharge_duration_ticks[2]++;
            }
            if (temperature_readings[4] >= 0xe2e) {
                discharge_duration_ticks[4]++;
            }
        }
        /* match: an unread repeat of the arm's model test keeps model_code[1] live here; gives the
           image's hoisted-value spill choice (ticks[6] + 1 in fp) */
        { uint z; z = (uint)(model_code_offset_1_view == 'C'); }
        if (discharge_duration_ticks[1] > 20) {
            if (discharge_duration_ticks[6] < 720) {
                discharge_duration_ticks[6]++;
            } else {
                discharge_duration_ticks[1] = 360;
            }
        }
        if (discharge_duration_ticks[3] >= 3600 || discharge_duration_ticks[5] >= 3600) {
            memset(discharge_duration_ticks, 0, sizeof(discharge_duration_ticks));
        }
        if (discharge_duration_ticks[0] >= 300 || discharge_duration_ticks[1] >= 360 ||
            discharge_duration_ticks[2] >= 480 || discharge_duration_ticks[4] >= 5 ||
            primary_soc < 20 || (primary_soc < 50 && measurement_minimum_temperature < 0xba4) ||
            (heating_inhibit | v_200000B9) == 0) {
            if (discharge_duration_ticks[4] >= 5) {
                limit = 70;
            } else {
                limit = 70;
            }
            discharge_duration_ticks[5]++;
        } else {
            limit = abs(limit_discharge_overcurrent);
        }
        return (ushort)(limit - 10);
    }
    if (model_code_view == 'A' && model_code_offset_1_view == 'H') {
        if (measurement_current < 0.0f) {
            discharge_amps = abs((int)measurement_current) / 1000;
        }
        if (discharge_amps < 120) {
            discharge_duration_ticks[3]++;
        } else {
            discharge_duration_ticks[3] = 0;
            if (discharge_amps >= 150) {
                discharge_duration_ticks[0]++;
            }
            if (discharge_amps >= 135) {
                discharge_duration_ticks[1]++;
            }
            if (discharge_amps >= 125) {
                discharge_duration_ticks[2]++;
            }
            if (temperature_readings[4] >= 0xe2e) {
                discharge_duration_ticks[4]++;
            }
        }
        if (discharge_duration_ticks[1] > 20) {
            if (discharge_duration_ticks[6] < 720) {
                discharge_duration_ticks[6]++;
            } else {
                discharge_duration_ticks[1] = 360;
            }
        }
        if (discharge_duration_ticks[3] >= 3600 || discharge_duration_ticks[5] >= 3600) {
            memset(discharge_duration_ticks, 0, sizeof(discharge_duration_ticks));
        }
        if (discharge_duration_ticks[0] >= 300 || discharge_duration_ticks[1] >= 360 ||
            discharge_duration_ticks[2] >= 480 || discharge_duration_ticks[4] >= 5 ||
            primary_soc < 20 || (primary_soc < 50 && measurement_minimum_temperature < 0xba4) ||
            (heating_inhibit | v_200000B9) == 0) {
            if (discharge_duration_ticks[4] >= 5) {
                limit = 70;
            } else {
                limit = 70;
            }
            discharge_duration_ticks[5]++;
        } else {
            limit = 85;
        }
        return (ushort)(limit - 10);
    }
    if (model_code_view == 'P' && model_code_offset_1_view == 'B' &&
        (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
         model_code[2] == 'M')) { /* 4010 */
        if (model_code[2] == 'J') {
            limit = 100;
        } else if (model_code[2] == 'K') {
            limit = 80;
        } else if (model_code[2] == 'L') {
            limit = 80;
        } else if (model_code[2] == 'M') {
            limit = 100;
        }
        return limit;
    }
    return 50;
}
#undef model_code_view
#undef model_code_offset_1_view
#undef limit_discharge_overcurrent

/* Selects the minimum ambient, cell-condition and capacity discharge rate. */
static uint discharge_select_limit(void) {
    ushort limits[3] = {0};
    uint capacity;
    limits[0] = current_limit_from_ambient_temperature();
    limits[1] = discharge_limit_from_cell_conditions();
    capacity = discharge_limit_from_capacity();
    limits[2] = (ushort)capacity;
    if (limits[0] > limits[1]) {
        if (limits[1] <= capacity)
            return limits[1];
    } else if (limits[0] <= capacity)
        return limits[0];
    return capacity;
}

#define limit_cell_overvoltage BMS_LIMIT_FIELD(measurement_limit_settings, cell_overvoltage)
#define limit_discharge_overcurrent                                                                \
    BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overcurrent)

/* Scales the selected rate and caps it using the discharge-overcurrent setting. */
extern uchar v_200000EC, v_200000E9;
/* at: v_200000EC 0x200000E7, v_200000E9 0x200000E4 */
void discharge_update_current_limit(void) {
    uint current_limit;
    uint capacity;
    int configured_limit;

    current_limit = discharge_select_limit();
    /* 4010: a capacity per model in place of a multiplier */
    if (model_code[0] == 'A' && model_code[1] == 'C')
        capacity = 10000;
    else if (model_code[0] == 'A' && model_code[1] == 'H')
        capacity = 20000;
    else if ((model_code[0] == 'A' && model_code[1] == 'B') ||
             (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G') ||
             (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'J'))
        capacity = 10000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'K')
        capacity = 20000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'L')
        capacity = 20000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'M')
        capacity = 10000;
    else
        capacity = measurement_rated_capacity;
    current_limit = capacity * current_limit * 100 / 1000;
    if ((voltage_current_limit_flags & 1) || (voltage_current_limit_flags & 4)) {
        upper_voltage_current_hold = 1;
        upper_voltage_hold_latched = 1;
        lower_voltage_current_hold = 0;
    } else if (upper_voltage_hold_latched == 1) {
        if (measurement_limit_settings[0] - 150 > measurement_maximum_cell_voltage) {
            upper_voltage_current_hold = 0;
        }
        if (measurement_minimum_cell_voltage < 3340) {
            if (full_voltage_release_ticks++ >= 60) {
                full_voltage_release_ticks = 0;
                upper_voltage_current_hold = 0;
                upper_voltage_hold_latched = 0;
            }
        } else {
            full_voltage_release_ticks = 0;
        }
        /* match: an unread repeat of the arm's latch test; gives the image's r7/ip choice */
        { uint z; z = (uint)(upper_voltage_hold_latched == 1); }
        if (measurement_limit_settings[0] - 130 < measurement_maximum_cell_voltage &&
            upper_voltage_current_hold == 0) {
            upper_voltage_current_hold = 1;
            full_voltage_release_ticks = 0;
        }
    } else if (upper_voltage_current_hold != 0 && /* 4010 */
               measurement_limit_settings[0] - 150 > measurement_maximum_cell_voltage &&
               measurement_minimum_cell_voltage < 3340) {
        upper_voltage_current_hold = 0;
        upper_voltage_hold_latched = 0;
    }
    if ((extended_limit_flags & 1) && capacity * 10 / 10 < current_limit) {
        current_limit = capacity * 10 / 10;
    }
    if (v_200000EC == 1 || v_200000E9 == 1) /* 4010: no discharge limit during an update */
        current_limit = 0;
    configured_limit = abs(*(short *)((uchar *)measurement_limit_settings + 10)) * 1000;
    if (current_limit > configured_limit) {
        current_limit = configured_limit;
    }
    discharge_current_limit = current_limit;
}

#undef limit_cell_overvoltage
#undef limit_discharge_overcurrent

/* Maps temperature to the twelve charge-current lookup columns. */
uint charge_temperature_band(uint temperature) {
    uint result = 0;
    if (temperature > 0xaaa) {
        if (temperature <= 0xadc)
            result = 1;
        else if (temperature <= 0xb0e)
            result = 2;
        else if (temperature <= 0xb72)
            result = 3;
        else if (temperature <= 0xbd6)
            result = 4;
        else if (temperature <= 0xc3a)
            result = 5;
        else if (temperature < 0xc4e)
            result = 6;
        else if (temperature < 0xc62)
            result = 7;
        else if (temperature < 0xc76)
            result = 8;
        else if (temperature < 0xc8a)
            result = 9;
        else if (temperature < 0xc9e)
            result = 10;
        else if (temperature < 0xcd0) /* 4010 */
            result = 11;
        else
            result = 12;
    }
    return result;
}

/* Maps cell voltage to the seven charge-current lookup rows. */
uint charge_voltage_band(uint cell_voltage) {
    uint result = 0;
    if (cell_voltage > 0x7d0) {
        if (cell_voltage <= 0xaf0)
            result = 1;
        else if (cell_voltage <= 0xdac)
            result = 2;
        else if (cell_voltage <= 0xdde)
            result = 3;
        else if (cell_voltage <= 0xe10)
            result = 4;
        else if (cell_voltage <= 0xe42)
            result = 5;
        else
            result = 6;
    }
    return result;
}

/* Combines held temperature extrema and maximum-cell voltage bands.
   match: The voltage-hysteresis branch calls the temperature-band helper.
   I retain that call before the final voltage-band lookup. */
ushort charge_limit_from_cell_conditions(void) {
    ushort limits[3] = {0};
    uint max_cache;
    uint min_cache, voltage_cache;
    uint min_level, max_level, voltage_level;
    uint held;
    if (measurement_maximum_temperature >= 2980) {
        held = charge_maximum_temperature_held;
        if (measurement_maximum_temperature < held) {
            charge_maximum_temperature_hold_ticks++;
            /* match: two unread uses of held (the allocator replay asked for +64 on this web) */
            { uint z; z = (uint)(held == 0); }
            { uint z; z = (uint)(held == 1); }
            if ((int)measurement_maximum_temperature < (int)held - 20) {
                max_cache = measurement_maximum_temperature;
                charge_maximum_temperature_held = measurement_maximum_temperature;
            } else
                max_cache = held;
            if (charge_temperature_band(measurement_maximum_temperature) == charge_maximum_temperature_band) {
                max_cache = measurement_maximum_temperature;
                charge_maximum_temperature_held = measurement_maximum_temperature;
            }
        } else {
            charge_maximum_temperature_hold_ticks = 0;
            charge_maximum_temperature_held = measurement_maximum_temperature;
            max_cache = measurement_maximum_temperature;
        }
    } else {
        held = charge_maximum_temperature_held;
        if (measurement_maximum_temperature < held) {
            charge_maximum_temperature_hold_ticks = 0;
            charge_maximum_temperature_held = measurement_maximum_temperature;
            max_cache = measurement_maximum_temperature;
        } else {
            charge_maximum_temperature_hold_ticks++;
            if (measurement_maximum_temperature > held + 10 || charge_maximum_temperature_hold_ticks >= 600) {
                max_cache = measurement_maximum_temperature;
                charge_maximum_temperature_held = measurement_maximum_temperature;
            } else
                max_cache = held;
            if (charge_temperature_band(measurement_maximum_temperature) == charge_maximum_temperature_band) {
                max_cache = measurement_maximum_temperature;
                charge_maximum_temperature_held = measurement_maximum_temperature;
            }
        }
    }
    if (measurement_minimum_temperature >= 2980) {
        held = charge_minimum_temperature_held;
        if (measurement_minimum_temperature < held) {
            charge_minimum_temperature_hold_ticks++;
            if ((int)measurement_minimum_temperature < (int)held - 20) {
                min_cache = measurement_minimum_temperature;
                charge_minimum_temperature_held = measurement_minimum_temperature;
            } else
                min_cache = held;
            if (charge_temperature_band(measurement_minimum_temperature) == charge_minimum_temperature_band) {
                min_cache = measurement_minimum_temperature;
                charge_minimum_temperature_held = measurement_minimum_temperature;
            }
        } else {
            charge_minimum_temperature_hold_ticks = 0;
            charge_minimum_temperature_held = measurement_minimum_temperature;
            min_cache = measurement_minimum_temperature;
        }
    } else {
        held = charge_minimum_temperature_held;
        if (measurement_minimum_temperature < held) {
            charge_minimum_temperature_hold_ticks = 0;
            charge_minimum_temperature_held = measurement_minimum_temperature;
            min_cache = measurement_minimum_temperature;
        } else {
            charge_minimum_temperature_hold_ticks++;
            if (measurement_minimum_temperature > held + 10 || charge_minimum_temperature_hold_ticks >= 600) {
                min_cache = measurement_minimum_temperature;
                charge_minimum_temperature_held = measurement_minimum_temperature;
            } else
                min_cache = held;
            if (charge_temperature_band(measurement_minimum_temperature) == charge_minimum_temperature_band) {
                min_cache = measurement_minimum_temperature;
                charge_minimum_temperature_held = measurement_minimum_temperature;
            }
        }
    }
    if (measurement_maximum_cell_voltage < charge_cell_voltage_held) {
        held = charge_cell_voltage_held;
        charge_cell_voltage_hold_ticks++;
        if ((int)measurement_maximum_cell_voltage < (int)held - 150 &&
            measurement_maximum_cell_voltage <= 3400) {
            voltage_cache = measurement_maximum_cell_voltage;
            charge_cell_voltage_held = measurement_maximum_cell_voltage;
        } else
            voltage_cache = held;
        if (charge_voltage_band(measurement_maximum_cell_voltage) == charge_cell_voltage_band) { /* 4011: was the temperature band */
            voltage_cache = measurement_maximum_cell_voltage;
            charge_cell_voltage_held = measurement_maximum_cell_voltage;
        }
    } else {
        charge_cell_voltage_hold_ticks = 0;
        charge_cell_voltage_held = measurement_maximum_cell_voltage;
        voltage_cache = measurement_maximum_cell_voltage;
    }
    min_level = charge_temperature_band(min_cache);
    max_level = charge_temperature_band(max_cache);
    voltage_level = charge_voltage_band(voltage_cache);
    charge_maximum_temperature_band = max_level;
    charge_minimum_temperature_band = min_level;
    charge_cell_voltage_band = voltage_level;
    if (model_code[0] == 'A' && model_code[1] == 'H') {
        limits[1] = charge_rate_limits[voltage_level][min_level];
        limits[2] = charge_rate_limits[voltage_level][max_level];
        if (voltage_level == 2) {
            if ((min_level == 5 || min_level == 6) && limits[1] > 50) { /* 4010: 4 dropped */
                limits[1] = 50;
            }
            if ((max_level == 5 || max_level == 6) && limits[2] > 50) {
                limits[2] = 50;
            }
        }
    } else if (model_code[0] == 'P' && model_code[1] == 'B' &&
               (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
                model_code[2] == 'M')) {
        limits[1] = charge_rate_limits_pb[voltage_level][min_level];
        limits[2] = charge_rate_limits_pb[voltage_level][max_level];
    } else {
        limits[1] = charge_rate_limits[voltage_level][min_level];
        limits[2] = charge_rate_limits[voltage_level][max_level];
    }
    { /* match: both limits read into locals before the compare (the image loads limits[1] first) */
        ushort a = limits[1], b = limits[2];
        if (a > b)
            limits[0] = b;
        else
            limits[0] = a;
    }
    return limits[0];
}

/* Selects the charge rate ceiling from rated capacity. */
uint charge_limit_from_capacity(void)

{
    uint result = 0;

    if (model_code[0] == 'A' && model_code[1] == 'B') {
        return 100;
    }
    if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G') {
        return 100;
    }
    if (model_code[0] == 'A' && model_code[1] == 'C') {
        return 60;
    }
    if (model_code[0] == 'A' && model_code[1] == 'H') {
        return 60;
    }
    if (model_code[0] == 'P' && model_code[1] == 'B' &&
        (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
         model_code[2] == 'M')) { /* 4010 */
        if (model_code[2] == 'J')
            return 100;
        if (model_code[2] == 'K')
            return 80;
        if (model_code[2] == 'L')
            return 80;
        if (model_code[2] == 'M')
            return 100;
    } else {
        result = 50;
    }
    return result;
}

/* Selects the minimum ambient, cell-condition and capacity charge rate. */
uint charge_select_limit(void) {
    ushort limits[3] = {0};
    uint capacity;
    limits[0] = current_limit_from_ambient_temperature();
    limits[1] = charge_limit_from_cell_conditions();
    capacity = charge_limit_from_capacity();
    limits[2] = (ushort)capacity;
    if (limits[0] > limits[1]) {
        if (limits[1] <= capacity)
            return limits[1];
    } else if (limits[0] <= capacity)
        return limits[0];
    return capacity;
}

#define capacity_full_latch_view (*(char *)(((uchar *)&capacity_full_latch) + 0))
#define model_code_view (*(char *)(((uchar *)model_code) + 0))
#define limit_charge_overcurrent                                                                   \
    ((ushort)BMS_LIMIT_FIELD(measurement_limit_settings, charge_overcurrent))

/* Scales the selected rate and caps it using the charge-overcurrent setting. */
void charge_update_current_limit(void) {
    uint limit;
    uint scale;
    uint configured_limit;

    limit = charge_select_limit();
    if (model_code[0] == 'A' && model_code[1] == 'C')
        scale = 10000;
    else if (model_code[0] == 'A' && model_code[1] == 'H')
        scale = 20000;
    else if ((model_code[0] == 'A' && model_code[1] == 'B') ||
             (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G') ||
             (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'J'))
        scale = 10000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'K')
        scale = 20000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'L')
        scale = 20000;
    else if (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'M')
        scale = 10000;
    else
        scale = measurement_rated_capacity;
    limit = scale * limit * 100 / 1000;
    if ((voltage_current_limit_flags & 2) || (voltage_current_limit_flags & 8)) {
        upper_voltage_current_hold = 0;
        lower_voltage_current_hold = 1;
    } else {
        lower_voltage_current_hold = 0;
    }
    if ((extended_limit_flags & 1) && scale * 10 / 10 < limit) {
        limit = scale * 10 / 10;
    }
    if (primary_soc > displayed_soc && primary_soc >= 98 &&
        measurement_rated_capacity * 2 / 10 < limit) {
        limit = measurement_rated_capacity * 2 / 10;
    }
    if (primary_soc - displayed_soc + 1U > 2) {
        if ((primary_soc > displayed_soc && primary_soc > 50) || charge_soc_difference_latch == 1) {
            charge_soc_difference_latch = 1;
            if (scale * 33 / 10 < limit) {
                limit = scale * 33 / 10;
            }
            if (primary_soc - displayed_soc + 2U <= 4 &&
                measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE) {
                charge_soc_difference_latch = 0;
            }
        }
    } else {
        if (charge_soc_difference_latch == 1) {
            if (scale * 33 / 10 < limit) {
                limit = scale * 33 / 10;
            }
            if (measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE) {
                charge_soc_difference_latch = 0;
            }
        } else {
            charge_soc_difference_latch = 0;
        }
    }
    if (capacity_full_latch == 1) {
        limit = 0;
    }
    if (v_200000EC == 1 || v_200000E9 == 1) /* 4010 */
        limit = 0;
    configured_limit = measurement_limit_settings[4] * 1000;
    if (limit > configured_limit) {
        limit = configured_limit;
    }
    charge_current_limit = limit;
}

#undef capacity_full_latch_view
#undef model_code_view
#undef limit_charge_overcurrent
#define first_peer_participation_state_view (*(uchar *)(((uchar *)&measurement_peer_records) + 141))

extern uchar status_flags_2000011F[];

/* Aggregates six peer limits, excess currents and participation flags. */
/* 4010 and 4011 images: the excess threshold read here is the halfword at 0x200000BA (current_hold_time,
   the setting the settings code sets to 1000), not peer_current_excess_threshold at 0x200000BC */
extern ushort current_hold_time;
void pack_aggregate_current_limits(void) {
    uchar peer_index = 0;
    uchar participating_count = 0;
    uchar minimum_charge_peer = 0;
    uchar minimum_discharge_peer = 0;
    ushort charge_excess = 0;
    ushort discharge_excess = 0;
    ushort maximum_pack_voltage = 0;
    ushort minimum_charge_limit;
    ushort maximum_charge_limit;
    ushort minimum_discharge_limit;
    ushort maximum_discharge_limit;
    ushort excess_current;
    int peer_current;
    ushort capacity_limit;
    ushort combined_limit;
    ushort heating_limit;
    ushort minimum_pack_voltage = 0;

    maximum_charge_limit = measurement_peer_records[0].charge_current_limit;
    do {
        if (measurement_peer_records[peer_index].participation_state == 1) {
            minimum_charge_limit = measurement_peer_records[peer_index].charge_current_limit;
            break;
        }
        minimum_charge_limit = maximum_charge_limit;
        peer_index++;
    } while (peer_index < 6);
    minimum_discharge_limit = measurement_peer_records[0].discharge_current_limit;
    maximum_discharge_limit = minimum_discharge_limit;
    for (peer_index = 0; peer_index < 6; peer_index++) {
        excess_current = 0;
        if (measurement_peer_records[peer_index].participation_state == 1) {
            if (measurement_peer_records[peer_index].charge_current_limit < minimum_charge_limit) {
                minimum_charge_limit = measurement_peer_records[peer_index].charge_current_limit;
                minimum_charge_peer = peer_index;
            }
            if (measurement_peer_records[peer_index].discharge_current_limit <
                minimum_discharge_limit) {
                minimum_discharge_limit =
                    measurement_peer_records[peer_index].discharge_current_limit;
                minimum_discharge_peer = peer_index;
            }
            if (measurement_peer_records[peer_index].charge_current_limit > maximum_charge_limit) {
                maximum_charge_limit = measurement_peer_records[peer_index].charge_current_limit;
            }
            if (measurement_peer_records[peer_index].discharge_current_limit >
                maximum_discharge_limit) {
                maximum_discharge_limit =
                    measurement_peer_records[peer_index].discharge_current_limit;
            }
            participating_count++;
            peer_current = measurement_peer_records[peer_index].pack_current / 10;
            if (peer_current >= 0) {
                if (measurement_peer_records[peer_index].charge_current_limit < peer_current) {
                    excess_current = abs(peer_current -
                                         measurement_peer_records[peer_index].charge_current_limit);
                }
                charge_excess += excess_current;
            } else {
                if (abs(peer_current) >
                    measurement_peer_records[peer_index].discharge_current_limit) {
                    excess_current =
                        abs(abs(peer_current) -
                            measurement_peer_records[peer_index].discharge_current_limit);
                }
                discharge_excess += excess_current;
            }
            if (participating_count == 1) {
                maximum_pack_voltage = measurement_peer_records[peer_index].pack_voltage;
                minimum_pack_voltage = measurement_peer_records[peer_index].pack_voltage;
            }
            if (measurement_peer_records[peer_index].pack_voltage > maximum_pack_voltage) {
                maximum_pack_voltage = measurement_peer_records[peer_index].pack_voltage;
            }
            if (measurement_peer_records[peer_index].pack_voltage < minimum_pack_voltage) {
                minimum_pack_voltage = measurement_peer_records[peer_index].pack_voltage;
            }
        }
    }
    if (participating_count == 0) {
        participating_count = 1;
    }
    /* match: an unread use of maximum_discharge_limit; without it the allocator spills it in
       place of the pack-voltage extremes (0x10 bytes shorter). */
    { uint z; z = (uint)(maximum_discharge_limit == 0); }
    capacity_limit = ((int)measurement_peer_records[minimum_charge_peer].rated_capacity) * 40 / 100;
    combined_limit = minimum_charge_limit * participating_count;
    if (combined_limit < maximum_charge_limit && minimum_charge_limit > capacity_limit) {
        combined_limit = maximum_charge_limit;
    }
    if (combined_limit > charge_excess) {
        if (charge_excess >= current_hold_time && peer_charge_excess_latch == 0) {
            peer_charge_excess_ticks++;
            if (peer_charge_excess_ticks > 1) {
                peer_charge_ramp_ticks = 0;
                peer_charge_excess_ticks = 0;
                peer_charge_excess_latch = 1;
                if (peer_charge_limit_previous > charge_excess) {
                    combined_charge_current_limit = peer_charge_limit_previous - charge_excess;
                } else {
                    combined_charge_current_limit = 0;
                }
            }
        } else {
            peer_charge_excess_ticks = 0;
            if (peer_charge_ramp_ticks < 300) {
                peer_charge_ramp_ticks++;
                if (peer_charge_ramp_ticks >= 10) {
                    peer_charge_excess_latch = 0;
                }
                combined_charge_current_limit = peer_charge_limit_previous;
            } else {
                peer_charge_ramp_ticks = 290;
                if (peer_limit_startup_count <= 5) {
                    combined_charge_current_limit = combined_limit;
                    peer_charge_limit_previous = combined_limit;
                }
                if (peer_charge_limit_previous < combined_limit) {
                    combined_charge_current_limit = peer_charge_limit_previous + 1000;
                } else {
                    combined_charge_current_limit = combined_limit;
                }
            }
        }
    } else {
        peer_charge_excess_ticks = 0;
        peer_charge_ramp_ticks = 600;
        combined_charge_current_limit = 0;
    }
    if (combined_charge_current_limit > combined_limit) {
        combined_charge_current_limit = combined_limit;
    }
    peer_charge_limit_previous = combined_charge_current_limit;
    capacity_limit =
        ((int)measurement_peer_records[minimum_discharge_peer].rated_capacity) * 40 / 100;
    combined_limit = minimum_discharge_limit * participating_count;
    if (combined_limit < maximum_discharge_limit && minimum_discharge_limit > capacity_limit) {
        combined_limit = maximum_discharge_limit;
    }
    if (combined_limit > discharge_excess) {
        if (discharge_excess >= current_hold_time && peer_discharge_excess_latch == 0) {
            peer_discharge_excess_ticks++;
            if (peer_discharge_excess_ticks > 1) {
                peer_discharge_ramp_ticks = 0;
                peer_discharge_excess_ticks = 0;
                peer_discharge_excess_latch = 1;
                if (peer_discharge_limit_previous > discharge_excess) {
                    combined_discharge_current_limit =
                        peer_discharge_limit_previous - discharge_excess;
                } else {
                    combined_discharge_current_limit = 0;
                }
            }
        } else {
            peer_discharge_excess_ticks = 0;
            if (peer_discharge_ramp_ticks < 300) {
                peer_discharge_ramp_ticks++;
                if (peer_discharge_ramp_ticks >= 10) {
                    peer_discharge_excess_latch = 0;
                }
                combined_discharge_current_limit = peer_discharge_limit_previous;
            } else {
                peer_discharge_ramp_ticks = 290;
                if (peer_limit_startup_count <= 5) {
                    combined_discharge_current_limit = combined_limit;
                    peer_discharge_limit_previous = combined_limit;
                }
                if (peer_discharge_limit_previous < combined_limit) {
                    combined_discharge_current_limit = peer_discharge_limit_previous + 1000;
                } else {
                    combined_discharge_current_limit = combined_limit;
                }
            }
        }
    } else {
        peer_discharge_excess_ticks = 0;
        peer_discharge_ramp_ticks = 600;
        combined_discharge_current_limit = 0;
    }
    if (combined_discharge_current_limit > combined_limit) {
        combined_discharge_current_limit = combined_limit;
    }
    peer_discharge_limit_previous = combined_discharge_current_limit;
    if (status_flags_2000011F[2] != 0) { /* 4010 */
        capacity_limit = measurement_rated_capacity * 30 / 100;
        if (combined_charge_current_limit > capacity_limit) {
            combined_charge_current_limit = capacity_limit;
        }
    } else if (status_flags_2000011F[1] != 0) {
        combined_discharge_current_limit = measurement_rated_capacity * 40 / 100;
    }
    if (peer_limit_startup_count <= 5) {
        peer_limit_startup_count++;
    }
    participating_count = 0;
    for (peer_index = 0; peer_index < 6; peer_index++) {
        if (measurement_peer_records[peer_index].voltage_hold_mode == 1) {
            participating_count++;
        } else if (measurement_peer_records[peer_index].voltage_hold_mode == 2) {
            participating_count = 0;
        }
    }
    if (participating_count != 0) {
        peer_mode_one_summary = 1;
    } else {
        peer_mode_one_summary = 0;
    }
    participating_count = 0;
    for (peer_index = 0; peer_index < 6; peer_index++) {
        if (measurement_peer_records[peer_index].voltage_hold_mode == 2) {
            participating_count++;
        } else if (measurement_peer_records[peer_index].voltage_hold_mode == 1) {
            participating_count = 0;
        }
    }
    if (participating_count != 0) {
        peer_mode_two_summary = 1;
    } else {
        peer_mode_two_summary = 0;
    }
    participating_count = 0;
    for (peer_index = 0; peer_index < 6; peer_index++) {
        if (measurement_peer_records[peer_index].soc_voltage_hold == 1) {
            participating_count++;
        }
    }
    if (participating_count != 0) {
        peer_auxiliary_state_present = 1;
    } else {
        peer_auxiliary_state_present = 0;
    }
}

#undef first_peer_participation_state_view

/* Interpolates the model curve using the mean cell voltage plus a learned offset.
   match: I retain the ushort casts on both ternary arms before interpolation. */
uchar soc_lookup_adjusted_mean_voltage(void) {
    uchar found_columns = 0;
    uchar row;
    short column_soc[5] = {25, 25, 25, 25, 25};
    ushort temperature;
    ushort adjusted_cell_voltage;

    adjusted_cell_voltage = soc_mean_voltage_offset == 0
                                ? (ushort)(mean_cell_voltage - 5)
                                : (ushort)(mean_cell_voltage + soc_mean_voltage_offset);
    temperature = measurement_minimum_temperature;
    row = 1;
    do {
        if ((found_columns & 1) == 0 &&
            soc_model_mean_voltage_curve[row][1] >= adjusted_cell_voltage) {
            found_columns |= 1;
            column_soc[1] = (adjusted_cell_voltage - soc_model_mean_voltage_curve[row - 1][1]) *
                                1000 /
                                (int)((float)(soc_model_mean_voltage_curve[row][1] -
                                              soc_model_mean_voltage_curve[row - 1][1]) *
                                      1000.0f / 5.0f) +
                            soc_model_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 2) == 0 &&
            soc_model_mean_voltage_curve[row][2] >= adjusted_cell_voltage) {
            found_columns |= 2;
            column_soc[2] = (adjusted_cell_voltage - soc_model_mean_voltage_curve[row - 1][2]) *
                                1000 /
                                (int)((float)(soc_model_mean_voltage_curve[row][2] -
                                              soc_model_mean_voltage_curve[row - 1][2]) *
                                      1000.0f / 5.0f) +
                            soc_model_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 4) == 0 &&
            soc_model_mean_voltage_curve[row][3] >= adjusted_cell_voltage) {
            found_columns |= 4;
            column_soc[3] = (adjusted_cell_voltage - soc_model_mean_voltage_curve[row - 1][3]) *
                                1000 /
                                (int)((float)(soc_model_mean_voltage_curve[row][3] -
                                              soc_model_mean_voltage_curve[row - 1][3]) *
                                      1000.0f / 5.0f) +
                            soc_model_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 8) == 0 &&
            soc_model_mean_voltage_curve[row][4] >= adjusted_cell_voltage) {
            found_columns |= 8;
            column_soc[4] = (adjusted_cell_voltage - soc_model_mean_voltage_curve[row - 1][4]) *
                                1000 /
                                (int)((float)(soc_model_mean_voltage_curve[row][4] -
                                              soc_model_mean_voltage_curve[row - 1][4]) *
                                      1000.0f / 5.0f) +
                            soc_model_mean_voltage_curve[row - 1][0];
        }
        row++;
    } while (row <= 6);
    if (temperature >= 2980) {
        column_soc[0] =
            column_soc[1] + (temperature - 3180) * (column_soc[1] - column_soc[2]) / 200;
    } else if (temperature >= 2830) {
        column_soc[0] =
            column_soc[2] + (temperature - 2980) * (column_soc[2] - column_soc[3]) / 150;
    } else if (temperature >= 2780) {
        column_soc[0] = column_soc[3] + (temperature - 2830) * (column_soc[3] - column_soc[4]) / 50;
    } else if (temperature >= 2730) {
        column_soc[0] = column_soc[4] + (temperature - 2780) * (column_soc[3] - column_soc[4]) / 50;
    } else {
        column_soc[0] = column_soc[4];
    }
    if (column_soc[0] < 1) {
        return 1;
    }
    return column_soc[0];
}

/* Interpolates the fixed low-SOC curve using mean cell voltage plus15. */
uchar soc_lookup_offset_mean_voltage(void) {
    uchar found_columns = 0;
    uchar row;
    short column_soc[5] = {25, 25, 25, 25, 25};
    ushort temperature;
    ushort adjusted_cell_voltage;

    temperature = measurement_minimum_temperature;
    adjusted_cell_voltage = mean_cell_voltage + 15;
    row = 1;
    do {
        if ((found_columns & 1) == 0 &&
            soc_fixed_mean_voltage_curve[row][1] >= adjusted_cell_voltage) {
            found_columns |= 1;
            column_soc[1] = (adjusted_cell_voltage - soc_fixed_mean_voltage_curve[row - 1][1]) *
                                1000 /
                                (int)((float)(soc_fixed_mean_voltage_curve[row][1] -
                                              soc_fixed_mean_voltage_curve[row - 1][1]) *
                                      1000.0f / 5.0f) +
                            soc_fixed_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 2) == 0 &&
            soc_fixed_mean_voltage_curve[row][2] >= adjusted_cell_voltage) {
            found_columns |= 2;
            column_soc[2] = (adjusted_cell_voltage - soc_fixed_mean_voltage_curve[row - 1][2]) *
                                1000 /
                                (int)((float)(soc_fixed_mean_voltage_curve[row][2] -
                                              soc_fixed_mean_voltage_curve[row - 1][2]) *
                                      1000.0f / 5.0f) +
                            soc_fixed_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 4) == 0 &&
            soc_fixed_mean_voltage_curve[row][3] >= adjusted_cell_voltage) {
            found_columns |= 4;
            column_soc[3] = (adjusted_cell_voltage - soc_fixed_mean_voltage_curve[row - 1][3]) *
                                1000 /
                                (int)((float)(soc_fixed_mean_voltage_curve[row][3] -
                                              soc_fixed_mean_voltage_curve[row - 1][3]) *
                                      1000.0f / 5.0f) +
                            soc_fixed_mean_voltage_curve[row - 1][0];
        }
        if ((found_columns & 8) == 0 &&
            soc_fixed_mean_voltage_curve[row][4] >= adjusted_cell_voltage) {
            ushort upper_voltage = soc_fixed_mean_voltage_curve[row][4];
            found_columns |= 8;
            column_soc[4] =
                (adjusted_cell_voltage - soc_fixed_mean_voltage_curve[row - 1][4]) * 1000 /
                    (int)((float)(upper_voltage - soc_fixed_mean_voltage_curve[row - 1][4]) *
                          1000.0f / 5.0f) +
                soc_fixed_mean_voltage_curve[row - 1][0];
        }
        row++;
    } while (row <= 6);
    if (temperature >= 2980) {
        column_soc[0] =
            column_soc[1] + (temperature - 3180) * (column_soc[1] - column_soc[2]) / 200;
    } else if (temperature >= 2830) {
        column_soc[0] =
            column_soc[2] + (temperature - 2980) * (column_soc[2] - column_soc[3]) / 150;
    } else if (temperature >= 2780) {
        column_soc[0] = column_soc[3] + (temperature - 2830) * (column_soc[3] - column_soc[4]) / 50;
    } else if (temperature >= 2730) {
        column_soc[0] = column_soc[4] + (temperature - 2780) * (column_soc[3] - column_soc[4]) / 50;
    } else {
        column_soc[0] = column_soc[4];
    }
    if (column_soc[0] < 1) {
        return 1;
    }
    return column_soc[0];
}

/* ---- protection ---- */
/* at: capacity_hold_inhibit 0x20000191, soc_voltage_hold 0x200000A5, measurement_protection_settings 0x2000197C, protection_event_counts 0x20001998, peer_command_bytes 0x20003D64 */
extern uchar capacity_hold_inhibit;
extern char soc_voltage_hold;
extern ushort measurement_protection_settings[];
extern ushort protection_event_counts[];
extern uchar peer_command_bytes[];
#define true 1
#define false 0
int abs(int);
/* at: soc_average_offset_mean_voltage 0x0801CCFC, soc_average_adjusted_mean_voltage 0x0801CD6A, pack_update_peer_participation_flags 0x0801CDD6, capacity_update_full_voltage_latches 0x0801CE52, soc_update_voltage_hold 0x0801D096, capacity_update_empty_voltage_latches 0x0801D3F6, capacity_update_soc 0x0801E204, protection_update_pack_undervoltage 0x0801E3EC, protection_update_cell_undervoltage 0x0801E558, protection_update_pack_overvoltage 0x0801E91A, protection_update_cell_overvoltage 0x0801EA32, protection_update_voltage 0x0801EB96, protection_update_discharge_overcurrent 0x0801EBAA, protection_update_charge_overcurrent 0x0801ED30, protection_update_current 0x0801EEA8, protection_update_charge_overtemperature 0x0801EEB4, protection_update_discharge_overtemperature 0x0801EFF4, protection_update_charge_undertemperature 0x0801F106, protection_update_discharge_undertemperature 0x0801F22C, protection_update_charge_discharge_temperature 0x0801F33E, protection_update_mosfet_overtemperature 0x0801F352, protection_update_ambient_overtemperature 0x0801F45C, protection_update_ambient_undertemperature 0x0801F540, protection_update_ambient_temperature 0x0801F624, protection_update_temperature 0x0801F630, protection_check_voltage_consistency 0x0801F658, protection_check_current_output_consistency 0x0801F6FA, protection_check_temperature_sensor_faults 0x0801F836, protection_get_voltage_current_flags 0x0801F888, protection_track_positive_current 0x0801F88E, protection_check_peer_balance 0x0801F8EE, measurement_estimate_cell_resistance 0x0801FACA */
/* at: g_2000009F 0x200000A8, g_200000A4 0x200000A4, g_200000AA 0x200000A2, g_200000AB 0x200000A3, g_200000AC 0x200000A4, g_200000AD 0x200000A5, g_200000B0 0x200000BC, g_200000F6 0x20000100, g_2000010C 0x20000126, g_2000010E 0x20000128, g_20000110 0x2000012A, g_20000112 0x2000012C, g_20000114 0x20000126, g_20000118 0x2000011C, g_2000011A 0x2000011E, g_2000011C 0x20000120, g_2000012A 0x2000013E, g_2000012C 0x20000140, g_2000012E 0x20000142, g_20000139 0x2000014F, g_2000013A 0x2000014C, g_20000148 0x2000015C, g_20000162 0x20000190, g_20000163 0x20000191, g_20000164 0x20000194, g_2000016C 0x2000019C, g_20000170 0x20000174, g_20000178 0x2000018C, g_20000182 0x200001B4, g_20000184 0x200001B6, g_20000185 0x200001B7, g_20000187 0x200001B9, g_20000214 0x200002D0, g_20000294 0x200002F0, g_200002F0 0x2000034C, g_200002F8 0x200003AF, g_20000F9C 0x2000113C, g_200010D4 0x200015A8, g_200010F4 0x200015A8, g_2000119E 0x200015C8, limit_cell_overvoltage 0x2000194C, g_20001552 0x2000197C, g_2000156E 0x20001998, g_200035CC 0x200038AA, g_200035E0 0x200038BE, g_20003D40 0x20003D64, g_20003D52 0x20003DFC */
uchar soc_lookup_offset_mean_voltage(void);
uchar soc_lookup_adjusted_mean_voltage(void);
float capacity_get_full_capacity(void);
uint soc_average_high_cell(int);
uint soc_average_low_cell(int);
uint soc_correction_tick(void);
uint soc_evaluate_rest_correction(void);
void discharge_update_current_limit(void);
void charge_update_current_limit(void);
void pack_aggregate_current_limits(void);
uint soc_update_voltage_average(uint, uint, int);
uint soc_classify_current_rate(uint, uint);
uint sub_0802E3D8(uint, int);
uint sub_0802F6EE(uint, uint, int);
void sub_0802FA44(uint, uint, uint);
int sub_0802FDCC(uint, uint);
float capacity_read_full_capacity(void);
extern float capacity_reference;
/* at: soc_update_voltage_average 0x0802B912, soc_classify_current_rate 0x0802CD26, sub_0802E3D8 0x0802B990, sub_0802F6EE 0x0802CCA6, sub_0802FA44 0x0802CFFC, sub_0802FDCC 0x0802D384, capacity_reference 0x200001A8 */
void capacity_update_operating_status(void);
void capacity_latch_full_voltage(void);
void capacity_latch_empty_voltage(void);
void runtime_timer_start(int, uint);
void coordination_record_event(int);
void GPIO_ResetBits(void *, ushort);
void capacity_update_empty_voltage_latches();
void pack_update_peer_participation_flags();
void capacity_update_full_voltage_latches();
void capacity_update_soc();
void soc_update_voltage_hold();
void measurement_estimate_cell_resistance();
void protection_update_cold_low_soc();
void protection_update_pb_current_flags(void);
ushort pack_count_peers(void);
extern uchar can1_bus_mode;
/* at: can1_bus_mode 0x2000010F, pack_count_peers 0x0801A866, protection_update_pb_current_flags 0x0801E026, protection_update_cold_low_soc 0x0801E186 */
void protection_check_current_output_consistency();
void protection_track_positive_current();
uint soc_average_offset_mean_voltage();
void soc_reconcile_capacity();
uint soc_average_adjusted_mean_voltage();
void protection_check_temperature_sensor_faults();
void protection_check_voltage_consistency();

/* Provisional RAM tables inferred from references; ownership needs full unit proof. */

uchar soc_offset_mean_history[10];
uchar soc_adjusted_mean_history[10];
ushort soc_voltage_hold_ticks[5];

/* Trimmed ten-sample average of the fixed mean-voltage SOC lookup. */
uint soc_average_offset_mean_voltage() {
    uint sample;
    uint maximum_sample;
    uint minimum_sample;
    uint sample_index;
    uint average;
    ushort sample_sum;

    sample_sum = 0;
    sample_index = 0;
    if (soc_offset_mean_history_index < 10) {
        (&soc_offset_mean_history[0])[soc_offset_mean_history_index] =
            (soc_lookup_offset_mean_voltage());
        soc_offset_mean_history_index++;
    } else {
        soc_offset_mean_history_index = 0;
        (&soc_offset_mean_history[0])[soc_offset_mean_history_index] =
            (soc_lookup_offset_mean_voltage());
        soc_offset_mean_history_index++;
    }
    maximum_sample = (uint)soc_offset_mean_history[0];
    minimum_sample = maximum_sample;
    do {
        sample = (uint)(&soc_offset_mean_history[0])[sample_index];
        if (sample == 0) {
            return 100;
        }
        if (sample > maximum_sample) {
            maximum_sample = sample;
        }
        if (sample < minimum_sample) {
            minimum_sample = sample;
        }
        sample_sum = sample + sample_sum & 0xffff;
        sample_index = sample_index + 1 & 0xff;
    } while (sample_index < 10);
    sample_sum = (sample_sum - maximum_sample) - minimum_sample;
    average = sample_sum / 8;
    if (average > 100) {
        average = 100;
    }
    return average & 0xff;
}

/* Trimmed ten-sample average of the adjusted mean-voltage SOC lookup. */
uint soc_average_adjusted_mean_voltage() {
    uint sample;
    uint maximum_sample;
    uint minimum_sample;
    uint sample_index;
    uint average;
    ushort sample_sum;

    sample_sum = 0;
    sample_index = 0;
    if (soc_adjusted_mean_history_index < 10) {
        (&soc_adjusted_mean_history[0])[soc_adjusted_mean_history_index] =
            (soc_lookup_adjusted_mean_voltage());
        soc_adjusted_mean_history_index++;
    } else {
        soc_adjusted_mean_history_index = 0;
        (&soc_adjusted_mean_history[0])[soc_adjusted_mean_history_index] =
            (soc_lookup_adjusted_mean_voltage());
        soc_adjusted_mean_history_index++;
    }
    maximum_sample = (uint)soc_adjusted_mean_history[0];
    minimum_sample = maximum_sample;
    do {
        sample = (uint)(&soc_adjusted_mean_history[0])[sample_index];
        if (sample == 0) {
            return 100;
        }
        if (sample > maximum_sample) {
            maximum_sample = sample;
        }
        if (sample < minimum_sample) {
            minimum_sample = sample;
        }
        sample_sum = sample + sample_sum & 0xffff;
        sample_index = sample_index + 1 & 0xff;
    } while (sample_index < 10);
    average = ((sample_sum - maximum_sample) - minimum_sample & 0x7ff) >> 3;
    if (average > 100) {
        average = 100;
    }
    return average;
}

#define first_peer_condition_flags_view (*(uchar *)((uchar *)measurement_peer_records + 76))
#define first_peer_participation_state_view (*(uchar *)((uchar *)measurement_peer_records + 141))

typedef union {
    uchar value;
    struct {
        uchar b0 : 1, b1 : 1, b2 : 1, b3 : 1, b4 : 1, b5 : 1, b6 : 1, b7 : 1;
    } bit;
} BatteryFlags;
/* Counts participating peers and updates per-peer coordination bits. */
#undef capacity_latch_flags
void pack_update_peer_participation_flags() {
    uint peer_index;
    uint participating_count;
    uint standby_count;

    peer_index = 0;
    participating_count = 0;
    standby_count = 0;
    do {
        if (measurement_peer_records[peer_index].participation_state != '\0') {
            participating_count = participating_count + 1 & 0xff;
        }
        if (measurement_peer_records[peer_index].participation_state == '\x02') {
            standby_count = standby_count + 1 & 0xff;
        }
        peer_index = peer_index + 1 & 0xff;
    } while (peer_index < 6);
    peer_index = 0;
    do {
        if (((measurement_peer_records[peer_index].capacity_latch_flags & 1) != 0) &&
            (measurement_peer_records[peer_index].participation_state == 1) &&
            ((participating_count - standby_count) + 1 > 2)) {
            ((BatteryFlags *)&pack_states[peer_index][1])->bit.b2 = 1;
            ((BatteryFlags *)&pack_states[peer_index][0])->bit.b3 = 1;
        } else {
            ((BatteryFlags *)&pack_states[peer_index][1])->bit.b2 = 0;
        }
        peer_index = (peer_index + 1) & 255;
    } while (peer_index < 5); /* 4011: was 6 */
}
#define capacity_latch_flags (protection_flag_bytes[6])

#undef first_peer_condition_flags_view
#undef first_peer_participation_state_view

#define capacity_full_latch_view capacity_full_latch
#define capacity_learning_active_view capacity_learning_active

/* Debounces high-cell voltage and current conditions for full-capacity state. */
void capacity_update_full_voltage_latches(void) {
    ushort release_voltage;
    int current;
    ushort cell_voltage;
    uint capacity_step;

    release_voltage = 3450;
    current = measurement_current;
    cell_voltage = measurement_maximum_cell_voltage;
    capacity_step = measurement_rated_capacity / 10;
    if (capacity_learning_active == 0 && cell_voltage > 3610 && abs(current) < capacity_step * 8) {
        if (capacity_full_low_current_ticks++ >= 100) {
            capacity_full_low_current_ticks = 0;
            if (remaining_capacity < full_capacity) {
                remaining_capacity = full_capacity;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
            }
            if (capacity_full_latch == 0) {
                capacity_full_latch = 0x10;
            }
        }
    } else {
        capacity_full_low_current_ticks = 0;
    }
    if (capacity_learning_active == 0 &&
        ((cell_voltage > 3650 && abs(current) < capacity_step * 50) || cell_voltage > 3700)) {
        if (capacity_full_trip_ticks++ >= 10) {
            capacity_full_trip_ticks = 0;
            if (remaining_capacity < full_capacity) {
                remaining_capacity = full_capacity;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
            }
            capacity_full_latch = 1;
            capacity_latch_flags |= 1;
        }
    } else {
        capacity_full_trip_ticks = 0;
    }
    if ((primary_soc <= 98 && cell_voltage <= 3350) || cell_voltage <= 3310) { /* 4011: third test */
        capacity_latch_flags &= ~1;
        capacity_latch_flags &= ~2;
        capacity_full_latch = 0;
    }
    if (upper_voltage_hold_latched == 1 && capacity_full_latch == 1 && cell_voltage > 3360) {
        if (capacity_full_refresh_ticks++ >= 10) {
            capacity_full_refresh_ticks = 0;
            remaining_capacity = full_capacity;
            primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
        }
    } else {
        capacity_full_refresh_ticks = 0;
    }
    if (capacity_hold_inhibit != 0) {
        return;
    }
    if (measurement_maximum_temperature >= 3030) {
        release_voltage = 3430;
    }
    if (cell_voltage < 3450 && abs(current) > capacity_step * 15 &&
        measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) {
        capacity_low_voltage_hold_ticks++;
    } else {
        capacity_low_voltage_hold_ticks = 0;
        if (capacity_voltage_hold_active != 0 && cell_voltage > release_voltage) {
            capacity_voltage_hold_active = 0;
        }
    }
    if (capacity_low_voltage_hold_ticks > 3000) {
        capacity_low_voltage_hold_ticks = 0;
        capacity_voltage_hold_active = 1;
    }
    if (capacity_voltage_hold_active != 0) {
        if (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) {
            if (capacity_hold_expiry_ticks++ >= 36000) {
                capacity_voltage_hold_active = 0;
                capacity_hold_expiry_ticks = 0;
            }
        }
    } else {
        capacity_hold_expiry_ticks = 0;
    }
}
#undef capacity_full_latch_view
#undef capacity_learning_active_view


ushort soc_voltage_limits[5][6] = {
    {0, 3330, 3330, 3330, 3330, 3330},
    {1, 3375, 3380, 3385, 3400, 3410},
    {2, 3380, 3385, 3390, 3430, 3450},
    {3, 3385, 3390, 3410, 3470, 3520},
    {4, 3405, 3415, 3440, 3510, 3550}};
#define PABS(x) (uint) abs((int)x)
/* Uses current-duration and temperature bands to latch a voltage-hold state. */
void soc_update_voltage_hold() {
    ushort temperature_or_voltage;
    uint current_or_index;
    int temperature_band;
    int current_duration_band;
    ushort release_voltage;
    uint capacity_step;

    current_duration_band = 0;
    release_voltage = 0xd48;
    if (mean_temperature >= 2980) {
        temperature_or_voltage = measurement_maximum_temperature;
    } else {
        temperature_or_voltage = measurement_minimum_temperature;
    }
    capacity_step = measurement_rated_capacity / 10;
    current_or_index = ((int)(measurement_current));
    if ((measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) || (-500 < (int)current_or_index)) {
        if (PABS(current_or_index) < (capacity_step << 2)) {
            soc_voltage_hold_ticks[0]++;
            soc_voltage_hold_ticks[1] = 0;
            soc_voltage_hold_ticks[2] = 0;
            soc_voltage_hold_ticks[3] = 0;
            soc_voltage_hold_ticks[4] = 0;
        } else if (PABS(current_or_index) < (capacity_step * 10)) {
            soc_voltage_hold_ticks[0]++;
            soc_voltage_hold_ticks[1]++;
            soc_voltage_hold_ticks[2] = 0;
            soc_voltage_hold_ticks[3] = 0;
            soc_voltage_hold_ticks[4] = 0;
        } else if (PABS(current_or_index) < (capacity_step * 20)) {
            soc_voltage_hold_ticks[0]++;
            soc_voltage_hold_ticks[1]++;
            soc_voltage_hold_ticks[2]++;
            soc_voltage_hold_ticks[3] = 0;
            soc_voltage_hold_ticks[4] = 0;
        } else if (PABS(current_or_index) < (capacity_step * 33)) {
            soc_voltage_hold_ticks[0]++;
            soc_voltage_hold_ticks[1]++;
            soc_voltage_hold_ticks[2]++;
            soc_voltage_hold_ticks[3]++;
            soc_voltage_hold_ticks[4] = 0;
        } else if (PABS(current_or_index) < (capacity_step * 50)) {
            soc_voltage_hold_ticks[0]++;
            soc_voltage_hold_ticks[1]++;
            soc_voltage_hold_ticks[2]++;
            soc_voltage_hold_ticks[3]++;
            soc_voltage_hold_ticks[4]++;
        } else {
            soc_voltage_hold_ticks[0] = 0;
            soc_voltage_hold_ticks[1] = 0;
            soc_voltage_hold_ticks[2] = 0;
            soc_voltage_hold_ticks[3] = 0;
            soc_voltage_hold_ticks[4] = 0;
        }
        if (soc_voltage_hold_ticks[4] >= 600) {
            current_duration_band = 4;
            if (soc_voltage_hold_ticks[0] >= 3600)
                soc_voltage_hold_ticks[0] = 3600;
            current_or_index = 1;
            do {
                if ((&soc_voltage_hold_ticks[0])[current_or_index] >= 600)
                    (&soc_voltage_hold_ticks[0])[current_or_index] = 600;
                current_or_index = (current_or_index + 1) & 255;
            } while (current_or_index < 5);
        } else if (soc_voltage_hold_ticks[3] >= 600) {
            current_duration_band = 3;
            if (soc_voltage_hold_ticks[0] >= 3600)
                soc_voltage_hold_ticks[0] = 3600;
            current_or_index = 1;
            do {
                if ((&soc_voltage_hold_ticks[0])[current_or_index] >= 600)
                    (&soc_voltage_hold_ticks[0])[current_or_index] = 600;
                current_or_index = (current_or_index + 1) & 255;
            } while (current_or_index < 5);
        } else if (soc_voltage_hold_ticks[2] >= 600) {
            current_duration_band = 2;
            if (soc_voltage_hold_ticks[0] >= 3600)
                soc_voltage_hold_ticks[0] = 3600;
            current_or_index = 1;
            do {
                if ((&soc_voltage_hold_ticks[0])[current_or_index] >= 600)
                    (&soc_voltage_hold_ticks[0])[current_or_index] = 600;
                current_or_index = (current_or_index + 1) & 255;
            } while (current_or_index < 5);
        } else if (soc_voltage_hold_ticks[1] >= 600) {
            current_duration_band = 1;
            if (soc_voltage_hold_ticks[0] >= 3600)
                soc_voltage_hold_ticks[0] = 3600;
            current_or_index = 1;
            do {
                if ((&soc_voltage_hold_ticks[0])[current_or_index] >= 600)
                    (&soc_voltage_hold_ticks[0])[current_or_index] = 600;
                current_or_index = (current_or_index + 1) & 255;
            } while (current_or_index < 5);
        } else if (soc_voltage_hold_ticks[0] >= 3600) {
            current_duration_band = 5;
            if (soc_voltage_hold_ticks[0] >= 3600)
                soc_voltage_hold_ticks[0] = 3600;
            current_or_index = 1;
            do {
                if ((&soc_voltage_hold_ticks[0])[current_or_index] >= 600)
                    (&soc_voltage_hold_ticks[0])[current_or_index] = 600;
                current_or_index = (current_or_index + 1) & 255;
            } while (current_or_index < 5);
        }

    } else {
        soc_voltage_hold_ticks[0] = 0;
        soc_voltage_hold_ticks[1] = 0;
        soc_voltage_hold_ticks[2] = 0;
        soc_voltage_hold_ticks[3] = 0;
        soc_voltage_hold_ticks[4] = 0;
    }
    if (temperature_or_voltage > 3180)
        temperature_band = 1;
    else if (temperature_or_voltage > 3080)
        temperature_band = 2;
    else if (temperature_or_voltage > 2980)
        temperature_band = 3;
    else if (temperature_or_voltage > 2830)
        temperature_band = 4;
    else if (temperature_or_voltage > 2780)
        temperature_band = 5;
    else if (temperature_or_voltage > 2730)
        temperature_band = 5;
    else
        temperature_band = 0;
    if ((temperature_band - 1U <= 4) && (current_duration_band - 1U <= 3)) {
        temperature_or_voltage = soc_voltage_limits[current_duration_band][temperature_band];
        release_voltage = temperature_or_voltage + 0x14;
    } else if (current_duration_band == 5) {
        temperature_or_voltage = soc_voltage_limits[0][temperature_band];
        release_voltage = 0xd2a;
    } else {
        temperature_or_voltage = 0;
    }
    if ((maximum_selected_cell_voltage < temperature_or_voltage) ||
        (capacity_voltage_hold_active == '\x01')) {
        soc_voltage_hold = '\x01';
    } else if ((maximum_selected_cell_voltage >= release_voltage) && (soc_voltage_hold == '\x01')) {
        soc_voltage_hold = '\0';
        soc_voltage_hold_ticks[0] = 0;
        soc_voltage_hold_ticks[1] = 0;
        soc_voltage_hold_ticks[2] = 0;
        soc_voltage_hold_ticks[3] = 0;
        soc_voltage_hold_ticks[4] = 0;
    }
    if ((voltage_current_limit_flags & 1) != 0 || (voltage_current_limit_flags & 4) != 0 ||
        (temperature_limit_flags & 1) != 0 || (voltage_current_protection_flags & 1) != 0 ||
        (voltage_current_protection_flags & 4) != 0 || (temperature_protection_flags & 1) != 0 ||
        upper_voltage_current_hold != 0) {
        soc_voltage_hold = '\0';
        soc_voltage_hold_ticks[0] = 0;
        soc_voltage_hold_ticks[1] = 0;
        soc_voltage_hold_ticks[2] = 0;
        soc_voltage_hold_ticks[3] = 0;
        soc_voltage_hold_ticks[4] = 0;
    }
    return;
}

#undef PABS

/* Debounces low cell/pack voltage and clears capacity at the deeper threshold. */
void capacity_update_empty_voltage_latches(void) {
    ushort cell_voltage = measurement_minimum_cell_voltage;

    if (cell_voltage < 2800 || measurement_pack_voltage < 45200) {
        capacity_empty_clear_ticks = 0;
        if (capacity_empty_trip_ticks++ >= 10) {
            capacity_empty_trip_ticks = 0;
            capacity_empty_latch = 1;
        }
    } else if (cell_voltage > 3100 || measurement_pack_voltage > 50000) {
        capacity_empty_trip_ticks = 0;
        if (capacity_empty_clear_ticks++ >= 10) {
            capacity_empty_clear_ticks = 0;
            capacity_empty_latch = 0;
        }
    } else {
        capacity_empty_clear_ticks = 0;
        capacity_empty_trip_ticks = 0;
    }
    if (((measurement_minimum_cell_voltage < 2580 &&
          sorted_cell_voltages[measurement_cell_count - 2] < 2600) ||
         measurement_minimum_cell_voltage < 2390 || measurement_pack_voltage < 44800) &&
        capacity_empty_latch != 2) {
        if (capacity_deep_empty_ticks++ >= 10) {
            capacity_deep_empty_ticks = 0;
            capacity_empty_latch = 2;
            remaining_capacity = 0;
            displayed_capacity = 0;
            primary_soc = 0;
            displayed_soc = 0;
        }
    } else {
        capacity_deep_empty_ticks = 0;
    }
}

#define capacity_learning_active_view capacity_learning_active

/* Reconciles integrated capacity with high, low and mean-voltage SOC estimates.
   match: I retain the initialized address diagnostics, staged updates and correction-state order. */
void soc_reconcile_capacity(void) {
    uint soc_estimate;
    uchar correction_override;
    uchar low_soc_ready;
    int correction_due;
    int soc_difference_limit;
    int reset_voltage;
    uint rest_correction;
    uint capacity_step;
    int current;

    soc_estimate = 0;
    correction_override = 0;
    low_soc_ready = 0;
    reset_voltage = 0;
    capacity_update_full_voltage_latches();
    capacity_update_empty_voltage_latches();
    if (++soc_update_divider < 10) {
        return;
    }
    soc_update_divider = 0;
    capacity_step = measurement_rated_capacity / 10;
    charge_update_current_limit();
    discharge_update_current_limit();
    soc_update_voltage_hold();
    correction_due = soc_correction_tick();
    rest_correction = soc_evaluate_rest_correction();
    if (rest_correction != 0 && rest_correction != 0x20 && displayed_soc < 80) {
        soc_rest_correction_ticks++;
        if (measurement_minimum_temperature <= 2730) {
            soc_correction_state = BMS_SOC_CORRECTION_BLOCKED;
            soc_rest_correction_ticks = 0;
        }
        if (rest_correction == 2) {
            soc_correction_state = BMS_SOC_CORRECTION_BLOCKED;
        } else if (rest_correction == 1 || rest_correction >= 16) {
            soc_estimate = soc_average_adjusted_mean_voltage();
            if (rest_correction == 16 && soc_correction_lock_state != 0) {
                correction_override = 1;
            }
        }
        if (soc_rest_correction_ticks >= 20) {
            soc_correction_target = soc_estimate;
            if (!((soc_estimate <= 15 || primary_soc <= 15) && soc_estimate < 100 &&
                  (soc_correction_lock_state != 1 || correction_override))) {
                soc_correction_state = BMS_SOC_CORRECTION_BLOCKED;
                { unsigned int z; z = (unsigned int)(primary_soc == 0); }
                soc_rest_correction_ticks = 0;
            } else {
                if (soc_estimate > 30) {
                    soc_estimate = 30;
                    soc_correction_lock_state = 2;
                } else {
                    soc_correction_lock_state = 0;
                }
                if (primary_soc - soc_estimate + 3 <= 6 ||
                    soc_correction_state == BMS_SOC_CORRECTION_ACTIVE) {
                    soc_correction_state = BMS_SOC_CORRECTION_SETTLED;
                    soc_rest_correction_ticks = 0;
                    soc_correction_lock_state = 0;
                } else {
                    soc_correction_interval = 1800;
                    if (soc_estimate > 15) {
                        soc_estimate = 15;
                    }
                    soc_correction_target = soc_estimate;
                    { unsigned int z; z = (unsigned int)(reset_voltage == 0); }
                    full_capacity_snapshot = capacity_get_full_capacity();
                    remaining_capacity =
                        (float)(soc_correction_target + 0.5) * full_capacity / 100.0f;
                    primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                    soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                    soc_rest_correction_ticks = 0;
                    soc_correction_gain = 2.0f;
                }
            }
        }
    } else if (rest_correction == 0x20) {
        if (measurement_minimum_temperature <= 2730) {
            soc_correction_state = BMS_SOC_CORRECTION_BLOCKED;
        } else if (mean_cell_voltage <= 3300 && primary_soc >= 90) {
            remaining_capacity = full_capacity * 80.5f / 100.0f;
            primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
            soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
            soc_correction_interval = 120;
            soc_correction_gain = 2.0f;
        } else if (mean_cell_voltage > 3320) {
            soc_correction_state = BMS_SOC_CORRECTION_SETTLED;
        }
    } else if (correction_due != 0) {
        if (measurement_minimum_temperature <= 2730 ||
            abs((int)measurement_current) >= capacity_step * 60) {
            soc_estimate = soc_average_high_cell(0);
        } else {
            soc_estimate = soc_average_high_cell(1);
        }
        if (primary_soc >= 90) {
            soc_difference_limit = 2;
        } else {
            soc_difference_limit = 2;
        }
        if (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) {
            if (primary_soc >= 90 && soc_estimate < 75) {
                if (abs((int)measurement_current) > capacity_step * 33) {
                    soc_high_load_ticks++;
                } else {
                    soc_high_load_ticks = 0;
                }
                if (soc_high_load_ticks > 600) {
                    remaining_capacity = full_capacity * 85.5f / 100.0f;
                    primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                    soc_correction_elapsed = 0;
                    soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                    soc_correction_gain = 2.0f;
                    soc_correction_interval = 600;
                }
            } else {
                soc_high_load_ticks = 0;
            }
        }
        if (!(abs(primary_soc - soc_estimate) < soc_difference_limit ||
              primary_soc >= soc_estimate || soc_estimate < 85 ||
              measurement_pack_voltage <= 54500 || capacity_learning_active != 0)) {
            if (!(extended_limit_flags & 0x20) ||
                ((extended_limit_flags & 0x20) && soc_estimate >= 95)) {
                soc_near_full_ticks = 0;
                remaining_capacity = (float)(soc_estimate + 0.5) * full_capacity / 100.0f;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                if (soc_estimate >= 95) {
                    soc_correction_gain = 4.0f;
                } else {
                    soc_correction_gain = 3.0f;
                }
                soc_correction_interval = 120;
                return;
            }
        } else {
            if (measurement_pack_voltage > 54100 && measurement_minimum_cell_voltage > 3350 &&
                abs((int)measurement_current) < 1500 && primary_soc < 95) {
                if (300 <= soc_near_full_ticks++) {
                    soc_near_full_ticks = 0;
                    remaining_capacity = full_capacity * 98.0f / 100.0f;
                    primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                    soc_correction_elapsed = 0;
                    soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                    soc_correction_gain = 3.0f;
                    soc_correction_interval = 120;
                    return;
                }
            } else {
                soc_near_full_ticks = 0;
            }
        }
        if (measurement_minimum_temperature <= 2730) {
            soc_estimate = 0xff;
        } else {
            soc_estimate = sub_0802E3D8(0, (int)measurement_current);
        }
        if (soc_estimate <= 10) {
            reset_voltage = sorted_selected_cell_voltages[1];
            soc_estimate = soc_update_voltage_average(
                reset_voltage, measurement_minimum_temperature, soc_estimate);
            soc_correction_target = soc_estimate;
            if (soc_estimate < 70 ||
                (abs((int)measurement_current) >= capacity_step * 33 &&
                 measurement_minimum_temperature - 2730U <= 150 && soc_estimate < 90)) {
                soc_estimate = 70;
            }
            if (soc_estimate > 85 && soc_estimate - primary_soc + 4 > 8 &&
                soc_estimate > primary_soc && capacity_learning_active == 0 &&
                soc_correction_state != BMS_SOC_CORRECTION_ACTIVE &&
                measurement_minimum_temperature > 2730 &&
                (!(extended_limit_flags & 0x20) ||
                 ((extended_limit_flags & 0x20) && soc_estimate >= 95))) {
                remaining_capacity = (float)(soc_estimate + 0.5) * full_capacity / 100.0f;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                soc_correction_gain = 3.0f;
                { unsigned int z; z = (unsigned int)(primary_soc == displayed_soc); }
                soc_correction_interval = 10;
                return;
            }
        } else {
            soc_update_voltage_average(reset_voltage, measurement_minimum_temperature, soc_estimate);
        }
        if (measurement_minimum_temperature <= 2730 ||
            abs((int)measurement_current) >= capacity_step * 50) {
            soc_estimate = soc_average_low_cell(0);
        } else {
            soc_estimate = soc_average_low_cell(1);
            { unsigned int z; z = (unsigned int)(primary_soc == displayed_soc); }
        }
        if (primary_soc - soc_estimate + 2 > 4 && primary_soc > soc_estimate &&
            soc_estimate <= 15 && measurement_pack_voltage < 50000) {
            if (!(extended_limit_flags & 0x20) ||
                ((extended_limit_flags & 0x20) && soc_estimate <= 5)) {
                remaining_capacity = (float)(soc_estimate + 0.5) * full_capacity / 100.0f;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                if (soc_estimate <= 6) {
                { unsigned int z; z = (unsigned int)(displayed_soc == 0); }
                    soc_correction_gain = 3.0f;
                } else {
                    soc_correction_gain = 2.0f;
                }
                if ((uint)(primary_soc - displayed_soc + 9) > 18) {
                    soc_correction_gain = 2.0f;
                }
                soc_correction_interval = 120;
                return;
            }
        } else if (sub_0802FDCC(soc_estimate, capacity_step) != 0 &&
                   primary_soc - soc_estimate + 2 > 4 && primary_soc > soc_estimate &&
                   (!(extended_limit_flags & 0x20) ||
                    ((extended_limit_flags & 0x20) && soc_estimate <= 5))) {
            remaining_capacity = (float)(soc_estimate + 0.5) * full_capacity / 100.0f;
            primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
            soc_correction_elapsed = 0;
            soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
            soc_correction_gain = 2.0f;
            if ((uint)(primary_soc - displayed_soc + 9) > 18) {
                soc_correction_gain = 3.0f;
            }
            soc_correction_interval = 120;
            return;
        }
        if (measurement_minimum_temperature <= 2630) {
            soc_estimate = 0xff;
        } else {
            soc_estimate = soc_classify_current_rate(measurement_minimum_cell_voltage,
                                                     (int)measurement_current);
        }
        if (soc_estimate <= 10) {
            reset_voltage = sorted_selected_cell_voltages[14];
            soc_estimate = sub_0802F6EE(
                reset_voltage, measurement_minimum_temperature, soc_estimate);
            soc_correction_target = soc_estimate;
            if (soc_estimate >= 40) {
                if (soc_correction_lock_state != 0) {
                    correction_override = 1;
                }
                soc_estimate = 30;
            }
            if (soc_estimate <= 30 && soc_estimate - primary_soc + 4 > 8 &&
                soc_estimate > primary_soc && soc_correction_state != BMS_SOC_CORRECTION_ACTIVE &&
                (soc_correction_lock_state == 0 || correction_override == 1)) {
                remaining_capacity = (float)(soc_estimate + 0.5) * full_capacity / 100.0f;
                primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_ACTIVE;
                soc_correction_gain = 2.0f;
                { unsigned int z; z = (unsigned int)(displayed_soc == 0); }
                { unsigned int z; z = (unsigned int)(primary_soc == 0); }
                if ((uint)(primary_soc - displayed_soc + 9) > 18) {
                    soc_correction_gain = 3.0f;
                }
                soc_correction_interval = 10;
                return;
            }
        } else {
            sub_0802F6EE(reset_voltage, measurement_minimum_temperature, soc_estimate);
        }
        sub_0802FA44(reset_voltage, measurement_minimum_temperature, 0xff);
    } else {
        soc_rest_correction_ticks = 0;
        if (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE) {
            if (soc_correction_state != BMS_SOC_CORRECTION_ACTIVE) {
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_POSITIVE_CURRENT;
            }
        } else if (measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE) {
            if (soc_correction_state != BMS_SOC_CORRECTION_ACTIVE) {
                soc_correction_elapsed = 0;
                soc_correction_state = BMS_SOC_CORRECTION_NEGATIVE_CURRENT;
                { unsigned int z; z = (unsigned int)(primary_soc == soc_estimate); }
            }
        } else if (soc_correction_state != BMS_SOC_CORRECTION_ACTIVE) {
            soc_correction_elapsed = 0;
            soc_correction_state = BMS_SOC_CORRECTION_IDLE;
        }
        if (soc_correction_state == BMS_SOC_CORRECTION_ACTIVE || displayed_soc != primary_soc) {
            if (soc_correction_elapsed++ >= soc_correction_interval ||
                displayed_soc == primary_soc) {
                soc_correction_state = BMS_SOC_CORRECTION_SETTLED;
                soc_correction_elapsed = 0;
            }
        } else {
            soc_correction_elapsed = 0;
        }
    }
    if (++soc_full_capacity_refresh_ticks >= 10) {
        soc_full_capacity_refresh_ticks = 0;
        full_capacity_snapshot = capacity_get_full_capacity();
        capacity_reference = capacity_read_full_capacity();
        if (full_capacity > capacity_reference) {
            full_capacity = capacity_reference;
        }
    }
    pack_aggregate_current_limits();
    if (soc_correction_state == BMS_SOC_CORRECTION_ACTIVE && soc_correction_target < 90) {
        if (soc_correction_lock_state == 0) {
            soc_correction_lock_state = 1;
        }
        soc_correction_day_baseline = 0;
        soc_correction_day_count = 0;
        soc_correction_day_ticks = 0;
    }
    if (soc_correction_day_baseline != soc_correction_day_count) {
        soc_correction_day_baseline = 0;
        soc_correction_day_count = 0;
        if (soc_correction_lock_state != 0) {
            soc_correction_lock_state = 0;
        }
    }
    if (soc_correction_day_ticks++ >= 86400) {
        soc_correction_day_ticks = 0;
        soc_correction_day_count++;
    }
}

#undef capacity_learning_active_view

extern uchar v_2000010C, precharge_failed;
extern ushort v_2000010A;
/* at: v_2000010C 0x20000108, v_2000010A 0x20000106, precharge_failed 0x20000069, protection_check_pack_models 0x0801DE5C, protection_update_pb_current_flags 0x0801E026 */

/* New in 4009: the A and P families' B variant may only run in parallel with packs of the same
   variant. Hardware fault bit 5 is raised after two minutes without a peer of the expected kind,
   or at once for a peer of the wrong kind. */
void protection_check_pack_models(void) {
    uchar peer_index = 0;

    if (++pack_model_check_divider >= 10) {
        pack_model_check_divider = 0;
        if (v_2000010C == 1) {
            if ((model_code[0] == 'A' && model_code[1] == 'B') ||
                (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G') ||
                (model_code[0] == 'P' && model_code[1] == 'B' &&
                 (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
                  model_code[2] == 'M') &&
                 can1_bus_mode == 0)) { /* 4010 */
                v_2000010A = 1;
            } else {
                v_2000010A = 0;
            }
        }
        if (!(hardware_fault_flags & 0x20) && v_2000010C != 1 && pack_address == 0) {
            if ((model_code[0] == 'A' && model_code[1] == 'B') ||
                (model_code[0] == 'P' && model_code[1] == 'B' && model_code[2] == 'G')) {
                if (v_2000010A == 0) {
                    if (pack_model_check_ticks++ >= 120) {
                        pack_model_check_ticks = 0;
                        hardware_fault_flags |= 0x20;
                        sub_08024AEA(3, 5, 0, v_2000010A, 0);
                        sub_08024BA2();
                        return;
                    }
                } else {
                    pack_model_check_ticks = 0;
                    do {
                        BmsPeerRecord *peer = &measurement_peer_records[peer_index];
                        if (peer->reply_seen == 1 &&
                            ((peer->identification[0] == 'A' && peer->identification[1] != 'B') ||
                             (peer->identification[0] != 'P' && peer->identification[1] != 'B'))) {
                            hardware_fault_flags |= 0x20;
                            sub_08024AEA(3, 5, 0, v_2000010A, 1);
                            sub_08024BA2();
                        }
                        peer_index++;
                    } while (peer_index < 6);
                }
            } else if (model_code[0] == 'P' && model_code[1] == 'B' &&
                       (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
                        model_code[2] == 'M')) { /* 4010: PB models skip the check */
            } else if (v_2000010A == 1) {
                if (pack_model_check_ticks++ >= 120) {
                    pack_model_check_ticks = 0;
                    hardware_fault_flags |= 0x20;
                    sub_08024AEA(3, 5, 0, v_2000010A, 0);
                    sub_08024BA2();
                    return;
                }
            } else {
                pack_model_check_ticks = 0;
                do {
                    BmsPeerRecord *peer = &measurement_peer_records[peer_index];
                    if (peer->reply_seen == 1 &&
                        (peer->identification[0] == 'A' || peer->identification[0] == 'P') &&
                        peer->identification[1] == 'B') {
                        hardware_fault_flags |= 0x20;
                        sub_08024AEA(3, 5, 0, v_2000010A, 1);
                        sub_08024BA2();
                    }
                    peer_index++;
                } while (peer_index < 6);
            }
        }
    }
}

/* 4009 adds a hold state in front: after three minutes of a request (v_200000B9) the pack sets
   extended limit bit 3 until three minutes pass without limit bit 0, then a short release. */
/* 4010: PB models flag packs that carry little current, and latch a low-SOC rest state that a
   discharge above 1 A or the pack's own flag releases. */
void protection_update_pb_current_flags(void) {
    int total = 0;
    ushort i = 0;
    ushort count;
    int current;

    if (model_code[0] == 'P' && model_code[1] == 'B' &&
        (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
         model_code[2] == 'M')) {
        if (pack_address == 0) {
            count = (ushort)(pack_count_peers() >> 8);
            /* 4011: only the packs heard, and only on a change; the pack current is read at each
               use (a `current` local or a `flags` copy gave other registers) */
            for (i = 0; i < count; i++) {
                total += measurement_peer_records[i].pack_current;
                if (measurement_peer_records[i].pack_current < 250) {
                    if (pack_states[i][1] & 8) {
                        pack_states[i][0] |= 8;
                        pack_states[i][1] &= ~8;
                    }
                }
            }
            if (count >= 6)
                count = 6;
            if (total >= count * 1000) {
                for (i = 0; i < count; i++) {
                    if (!(pack_states[i][1] & 8)) {
                        pack_states[i][0] |= 8;
                        pack_states[i][1] |= 8;
                    }
                }
            }
        }
        if (extended_limit_flags & 2) {
            if ((measurement_current >= 1000.0f && pb_discharge_release_ticks++ >= 20) ||
                (pack_states[pack_address][1] & 8)) {
                /* match: an unread pack_address test; gives 1000.0f r4 and the tick increment r5 */
                { uint z; z = (uint)(pack_address == 0); }

                pack_states[pack_address][1] &= ~8;
                extended_limit_flags &= ~2;
                precharge_failed = 0;
                precharge_step = 0;
                pb_discharge_release_ticks = 0;
            } else if (measurement_current < 1000.0f) {
                pb_discharge_release_ticks = 0;
            }
        } else if (primary_soc <= 5) {
            if (measurement_current < 250.0f && pb_low_soc_rest_ticks++ > 1799) {
                if (measurement_minimum_cell_voltage < 3100) {
                    extended_limit_flags |= 2;
                    pb_low_soc_rest_ticks = 0;
                } else {
                    pb_low_soc_rest_ticks = 1800;
                }
            }
        } else {
            pb_low_soc_rest_ticks = 0;
        }
    } else {
        extended_limit_flags &= ~2;
    }
}

void protection_update_cold_low_soc(void) {
    if (++cold_low_soc_divider >= 10) {
        cold_low_soc_divider = 0;
        if (extended_limit_flags & 0x10) {
            if ((primary_soc > 6 || measurement_minimum_temperature >= 2740) &&
                ++cold_low_soc_clear_ticks >= 4) {
                cold_low_soc_clear_ticks = 0;
                extended_limit_flags &= ~0x10;
                precharge_failed = 0;
                precharge_step = 0;
            }
            cold_low_soc_trip_ticks = 0;
        } else {
            cold_low_soc_clear_ticks = 0;
            if (primary_soc <= 4 && measurement_minimum_temperature < 2730) {
                if (++cold_low_soc_trip_ticks >= 20) {
                    cold_low_soc_trip_ticks = 0;
                    extended_limit_flags |= 0x10;
                }
            } else {
                cold_low_soc_trip_ticks = 0;
            }
        }
    }
}

#define capacity_full_latch_view capacity_full_latch
#define capacity_learning_ticks_view capacity_learning_ticks
#define capacity_learning_active_view capacity_learning_active

/* Runs capacity latches and reconciliation, then publishes primary and displayed SOC. */
void capacity_update_soc(void) {
    if (++capacity_learning_ticks >= 3456000) {
        capacity_learning_ticks = 0;
        if (capacity_learning_active != 0) {
            capacity_learning_active = 0;
            eeprom_write_word(2, capacity_learning_active);
        }
    }
    capacity_latch_full_voltage();
    capacity_latch_empty_voltage();
    soc_reconcile_capacity();
    capacity_update_operating_status();
    protection_update_cold_low_soc();
    if (can1_bus_mode != 0) /* 4010 */
        protection_update_pb_current_flags();
    protection_check_pack_models();
    if (remaining_capacity >= full_capacity) {
        primary_soc = 100;
        if (capacity_full_latch == 1) {
            displayed_soc = 100;
        } else if (displayed_soc >= 100) {
            displayed_soc = primary_soc; /* 4010: copies the 100 just stored (0x64 web of the image) */
        } else {
            displayed_soc = displayed_capacity / full_capacity * 100.0f + 0.5;
        }
        if (measurement_rated_capacity >= remaining_capacity &&
            remaining_capacity >= full_capacity) {
            full_capacity = remaining_capacity;
        }
        if (capacity_voltage_hold_active != 0 && measurement_rated_capacity < remaining_capacity &&
            remaining_capacity > full_capacity) {
            /* 4011: AH models clamp at 20000, others at the rated capacity + 400 */
            if (model_code[0] == 'A' && model_code[1] == 'H') {
                if (remaining_capacity > 20000.0f)
                    remaining_capacity = 20000.0f;
            } else if ((float)(measurement_rated_capacity + 400) < remaining_capacity) {
                remaining_capacity = (float)(measurement_rated_capacity + 400);
            }
        }
    } else {
        primary_soc = remaining_capacity / full_capacity * 100.0f + 0.5;
        displayed_soc = displayed_capacity / full_capacity * 100.0f + 0.5;
        if (displayed_soc >= 100) { /* 4010 */
            displayed_soc = 100;
        }
    }
}
#undef capacity_full_latch_view
#undef capacity_learning_ticks_view
#undef capacity_learning_active_view

extern uchar g_20000F9C[];
#define undervoltage_shutdown_option (*(volatile uchar *)(g_20000F9C + 104))
#define undervoltage_shutdown_delay (*(volatile uint *)(g_20000F9C + 108))
extern uchar limit_cell_overvoltage[];
/* 4011 image: one pool word 0x2000194C serves this function and cell_undervoltage, so both read
   the settings block through the same struct object (two symbols gave two pool words) */
/* at: measurement_limits 0x2000194C */
extern BmsLimitThresholds measurement_limits;
#define limit_pack_undervoltage (measurement_limits.pack_undervoltage)
#define protection_pack_undervoltage                                                               \
    BMS_PROTECTION_FIELD(measurement_protection_settings, pack_undervoltage)

void protection_update_pack_undervoltage() {

    if (((int)((uint)protection_inhibit_flags << 0x1c) < 0) || (measurement_current > 300.0f)) {
        pack_undervoltage_limit_ticks = 0;
        pack_undervoltage_protection_ticks = 0;
        pack_undervoltage_normal_ticks = 0;
        if ((int)((uint)protection_inhibit_flags << 0x1c) < 0) {
            voltage_current_limit_flags =
                voltage_current_limit_flags & ~BMS_LIMIT_PACK_UNDERVOLTAGE;
        }
        return;
    }
    {
        uchar debounce_limit;
        if (measurement_pack_voltage < limit_pack_undervoltage) {
            pack_undervoltage_normal_ticks = 0;
            if (-1 < (int)((uint)voltage_current_limit_flags
                           << BMS_LIMIT_PACK_UNDERVOLTAGE_SIGN_SHIFT)) {
                pack_undervoltage_limit_ticks = pack_undervoltage_limit_ticks + 1;
                if ((pack_undervoltage_limit_ticks >= 250) ||
                    (protection_debounce_settings[3] <= pack_undervoltage_limit_ticks)) {
                    pack_undervoltage_limit_ticks = 0;
                    voltage_current_limit_flags =
                        voltage_current_limit_flags | BMS_LIMIT_PACK_UNDERVOLTAGE;
                    sub_08024AEA(1, 3, 0, measurement_pack_voltage / 10, 0);
                    sub_08024BA2();
                }
            }
        } else {
            pack_undervoltage_limit_ticks = 0;
            if (((int)((uint)voltage_current_limit_flags
                       << BMS_LIMIT_PACK_UNDERVOLTAGE_SIGN_SHIFT) < 0) &&
                (pack_undervoltage_normal_ticks = pack_undervoltage_normal_ticks + 1,
                 0xfa < pack_undervoltage_normal_ticks)) {
                pack_undervoltage_normal_ticks = 0;
            }
        }
        if ((int)((uint)voltage_current_protection_flags
                  << BMS_PROTECTION_PACK_UNDERVOLTAGE_SIGN_SHIFT) < 0) {
            pack_undervoltage_protection_ticks = 0;
        } else {
            if (protection_pack_undervoltage > measurement_pack_voltage) {
                pack_undervoltage_protection_ticks = pack_undervoltage_protection_ticks + 1;
                if ((pack_undervoltage_protection_ticks >= 250) ||
                    (protection_debounce_settings[3] <= pack_undervoltage_protection_ticks)) {
                    pack_undervoltage_protection_ticks = 0;
                    voltage_current_protection_flags =
                        voltage_current_protection_flags | BMS_PROTECTION_PACK_UNDERVOLTAGE;
                    sub_08024AEA(2, 3, 0, measurement_pack_voltage / 10, 0);
                    sub_08024BA2();
                    if (undervoltage_shutdown_option == '\0') {
                        if (measurement_pack_voltage < 35000) { /* 4010: was 15000 */
                            runtime_timer_start(0xd, 72000);
                        } else {
                            runtime_timer_start(0xd, 0x23280);
                        }
                    } else if (measurement_pack_voltage < 35000) { /* 4010 */
                        if (undervoltage_shutdown_delay > 72000)
                            runtime_timer_start(0xd, 72000);
                    } else if (undervoltage_shutdown_delay > 0x23280)
                        runtime_timer_start(0xd, 0x23280);
                    protection_event_counts[3] = protection_event_counts[3] + 1;
                    eeprom_write_word(0x66, protection_event_counts[3]);
                    coordination_record_event(5);
                    return;
                }
            } else {
                pack_undervoltage_protection_ticks = 0;
            }
        }
        return;
    }
}
#undef undervoltage_shutdown_option
#undef undervoltage_shutdown_delay
#undef limit_pack_undervoltage
#undef protection_pack_undervoltage

#define gpio_a_byte_view (*(volatile uchar *)0x40010800)
#define cell_voltage_step_detected_view cell_voltage_step_detected
extern uchar g_20000F9C[];
#define undervoltage_shutdown_option (*(volatile uchar *)(g_20000F9C + 104))
#define undervoltage_shutdown_delay (*(volatile uint *)(g_20000F9C + 108))
extern uchar limit_cell_overvoltage[];
/* 4010 image: the limit is read in each arm as a field of the settings block taken as a struct
   object; armcc hoists that load out of both arms (after the other hoisted values), which it
   does not do for a read through the array cast or for a `limit` local */
#define limit_cell_undervoltage (measurement_limits.cell_undervoltage)
#define protection_cell_undervoltage                                                               \
    BMS_PROTECTION_FIELD(measurement_protection_settings, cell_undervoltage)

void protection_update_cell_undervoltage(void) {
    uchar flag = protection_inhibit_flags;

    if ((flag & 2) || measurement_current > 300.0f) {
        cell_undervoltage_limit_ticks = 0;
        cell_undervoltage_protection_ticks = 0;
        cell_undervoltage_normal_ticks = 0;
        if (protection_inhibit_flags & 2) {
            voltage_current_limit_flags &= ~BMS_LIMIT_CELL_UNDERVOLTAGE;
        }
        return;
    }
    if (model_code[0] == 'P' && model_code[1] == 'B' &&
        (model_code[2] == 'J' || model_code[2] == 'K' || model_code[2] == 'L' ||
         model_code[2] == 'M')) {
        /* 4010: PB models trip 50 mV above the setting while a second cell is close */
        if ((limit_cell_undervoltage + 50 > measurement_minimum_cell_voltage &&
             sorted_cell_voltages[measurement_cell_count - 2] <= limit_cell_undervoltage + 50) ||
            (limit_cell_undervoltage > measurement_minimum_cell_voltage &&
             cell_voltage_step_detected_view == 0)) {
            cell_undervoltage_normal_ticks = 0;
            if (!(voltage_current_limit_flags & BMS_LIMIT_CELL_UNDERVOLTAGE)) {
                cell_undervoltage_limit_ticks++;
                if (cell_undervoltage_limit_ticks >= 250 ||
                    cell_undervoltage_limit_ticks >= protection_debounce_settings[1]) {
                    cell_undervoltage_limit_ticks = 0;
                    voltage_current_limit_flags |= BMS_LIMIT_CELL_UNDERVOLTAGE;
                    sub_08024AEA(1, 1, 0, measurement_minimum_cell_voltage,
                                 sorted_cell_voltages[measurement_cell_count - 2]);
                    sub_08024BA2();
                }
            }
        } else {
            cell_undervoltage_limit_ticks = 0;
            if (voltage_current_limit_flags & BMS_LIMIT_CELL_UNDERVOLTAGE) {
                if (++cell_undervoltage_normal_ticks > 250) {
                    cell_undervoltage_normal_ticks = 0;
                }
            }
        }
        if (voltage_current_protection_flags & BMS_PROTECTION_CELL_UNDERVOLTAGE) {
            cell_undervoltage_protection_ticks = 0;
        } else if ((measurement_minimum_cell_voltage < protection_cell_undervoltage + 50 &&
                    sorted_cell_voltages[measurement_cell_count - 2] <=
                        protection_cell_undervoltage + 50) ||
                   measurement_minimum_cell_voltage < protection_cell_undervoltage) {
            cell_undervoltage_protection_ticks++;
            if (cell_undervoltage_protection_ticks >= 250 ||
                cell_undervoltage_protection_ticks >= protection_debounce_settings[1]) {
                cell_undervoltage_protection_ticks = 0;
                voltage_current_protection_flags |= BMS_PROTECTION_CELL_UNDERVOLTAGE;
                sub_08024AEA(2, 1, 0, measurement_minimum_cell_voltage,
                             sorted_cell_voltages[measurement_cell_count - 2]);
                sub_08024BA2();
                if (undervoltage_shutdown_option == 0) {
                    if ((int)measurement_minimum_cell_voltage <
                        (int)(protection_cell_undervoltage - 500)) {
                        runtime_timer_start(13, 72000);
                    } else {
                        runtime_timer_start(13, 144000);
                        afe_config[6] = 0;
                    }
                } else if ((int)measurement_minimum_cell_voltage <
                           (int)(protection_cell_undervoltage - 500)) {
                    if (undervoltage_shutdown_delay > 72000)
                        runtime_timer_start(13, 72000);
                } else if (undervoltage_shutdown_delay > 144000) {
                    runtime_timer_start(13, 144000);
                    afe_config[6] = 0;
                }
                cell_undervoltage_shutdown_state = 1;
                protection_event_counts[3]++;
                eeprom_write_word(0x66, protection_event_counts[3]);
                coordination_record_event(5);
                return;
            }
        } else {
            cell_undervoltage_protection_ticks = 0;
        }
    } else {
        if ((limit_cell_undervoltage > measurement_minimum_cell_voltage &&
             sorted_cell_voltages[measurement_cell_count - 2] <= limit_cell_undervoltage) ||
            (measurement_minimum_cell_voltage < 2400 && cell_voltage_step_detected_view == 0)) {
            cell_undervoltage_normal_ticks = 0;
            if (!(voltage_current_limit_flags & BMS_LIMIT_CELL_UNDERVOLTAGE)) {
                cell_undervoltage_limit_ticks++;
                if (cell_undervoltage_limit_ticks >= 250 ||
                    cell_undervoltage_limit_ticks >= protection_debounce_settings[1]) {
                    cell_undervoltage_limit_ticks = 0;
                    voltage_current_limit_flags |= BMS_LIMIT_CELL_UNDERVOLTAGE;
                    sub_08024AEA(1, 1, 0, measurement_minimum_cell_voltage,
                                 sorted_cell_voltages[measurement_cell_count - 2]);
                    sub_08024BA2();
                }
            }
        } else {
            cell_undervoltage_limit_ticks = 0;
            if (voltage_current_limit_flags & BMS_LIMIT_CELL_UNDERVOLTAGE) {
                if (++cell_undervoltage_normal_ticks > 250) {
                    cell_undervoltage_normal_ticks = 0;
                }
            }
        }
        if (voltage_current_protection_flags & BMS_PROTECTION_CELL_UNDERVOLTAGE) {
            cell_undervoltage_protection_ticks = 0;
        } else if ((measurement_minimum_cell_voltage < protection_cell_undervoltage &&
                    sorted_cell_voltages[measurement_cell_count - 2] <= protection_cell_undervoltage) ||
                   measurement_minimum_cell_voltage < 2000) {
            cell_undervoltage_protection_ticks++;
            if (cell_undervoltage_protection_ticks >= 250 ||
                cell_undervoltage_protection_ticks >= protection_debounce_settings[1]) {
                cell_undervoltage_protection_ticks = 0;
                voltage_current_protection_flags |= BMS_PROTECTION_CELL_UNDERVOLTAGE;
                sub_08024AEA(2, 1, 0, measurement_minimum_cell_voltage,
                             sorted_cell_voltages[measurement_cell_count - 2]);
                sub_08024BA2();
                if (undervoltage_shutdown_option == 0) {
                    if (measurement_minimum_cell_voltage < 1500) {
                        runtime_timer_start(13, 72000);
                    } else {
                        runtime_timer_start(13, 144000);
                        afe_config[6] = 0;
                    }
                } else if (measurement_minimum_cell_voltage < 1500) {
                    if (undervoltage_shutdown_delay > 72000)
                        runtime_timer_start(13, 72000);
                } else if (undervoltage_shutdown_delay > 144000) {
                    runtime_timer_start(13, 144000);
                    afe_config[6] = 0;
                }
                cell_undervoltage_shutdown_state = 1;
                protection_event_counts[3]++;
                eeprom_write_word(0x66, protection_event_counts[3]);
                coordination_record_event(5);
                return;
            }
        } else {
            cell_undervoltage_protection_ticks = 0;
        }
    }
}
#undef gpio_a_byte_view
#undef cell_voltage_step_detected_view
#undef undervoltage_shutdown_option
#undef undervoltage_shutdown_delay
#undef limit_cell_undervoltage
#undef protection_cell_undervoltage

extern uchar limit_cell_overvoltage[];
#define limit_pack_overvoltage BMS_LIMIT_FIELD(measurement_limit_settings, pack_overvoltage)
#define protection_pack_overvoltage                                                                \
    BMS_PROTECTION_FIELD(measurement_protection_settings, pack_overvoltage)

void protection_update_pack_overvoltage(void) {
    if (protection_inhibit_flags & 4) {
        pack_overvoltage_limit_ticks = 0;
        pack_overvoltage_protection_ticks = 0;
        pack_overvoltage_normal_ticks = 0;
        voltage_current_limit_flags &= ~BMS_LIMIT_PACK_OVERVOLTAGE;
        return;
    }
    if (limit_pack_overvoltage < measurement_pack_voltage) {
        pack_overvoltage_normal_ticks = 0;
        if (!(voltage_current_limit_flags & BMS_LIMIT_PACK_OVERVOLTAGE)) {
            pack_overvoltage_limit_ticks++;
            if (pack_overvoltage_limit_ticks >= 250 ||
                pack_overvoltage_limit_ticks >= protection_debounce_settings[2]) {
                pack_overvoltage_limit_ticks = 0;
                voltage_current_limit_flags |= BMS_LIMIT_PACK_OVERVOLTAGE;
                sub_08024AEA(1, 4, 0, measurement_pack_voltage / 10, 0);
                sub_08024BA2();
            }
        }
    } else {
        pack_overvoltage_limit_ticks = 0;
        if (voltage_current_limit_flags & BMS_LIMIT_PACK_OVERVOLTAGE) {
            pack_overvoltage_normal_ticks++;
            if (pack_overvoltage_normal_ticks > 250) {
                pack_overvoltage_normal_ticks = 0;
            }
        }
    }
    if (voltage_current_protection_flags & BMS_PROTECTION_PACK_OVERVOLTAGE) {
        pack_overvoltage_protection_ticks = 0;
        return;
    }
    if (measurement_pack_voltage > protection_pack_overvoltage ||
        measurement_pack_voltage >= 59000) {
        pack_overvoltage_protection_ticks++;
        if (pack_overvoltage_protection_ticks >= 250 ||
            pack_overvoltage_protection_ticks >= protection_debounce_settings[2]) {
            pack_overvoltage_protection_ticks = 0;
            voltage_current_protection_flags |= BMS_PROTECTION_PACK_OVERVOLTAGE;
            sub_08024AEA(2, 4, 0, measurement_pack_voltage / 10, 0);
            sub_08024BA2();
            protection_event_counts[4]++;
            eeprom_write_word(100, protection_event_counts[4]);
            coordination_record_event(2);
        }
    } else {
        pack_overvoltage_protection_ticks = 0;
    }
}
#undef limit_pack_overvoltage
#undef protection_pack_overvoltage

#define cell_voltage_step_detected_view cell_voltage_step_detected
extern uchar limit_cell_overvoltage[];
#define limit_cell_overvoltage BMS_LIMIT_FIELD(measurement_limit_settings, cell_overvoltage)
#define protection_cell_overvoltage                                                                \
    BMS_PROTECTION_FIELD(measurement_protection_settings, cell_overvoltage)

void protection_update_cell_overvoltage() {

    if ((protection_inhibit_flags & 1) == 0) {
        if ((((limit_cell_overvoltage < measurement_maximum_cell_voltage) &&
              (sorted_cell_voltages[1] >= limit_cell_overvoltage)) ||
             ((limit_cell_overvoltage + 50 < measurement_maximum_cell_voltage && /* 4011: was 3700 */
               (cell_voltage_step_detected_view == '\0'))))) {
            cell_overvoltage_normal_ticks = 0;
            if (((voltage_current_limit_flags & BMS_LIMIT_CELL_OVERVOLTAGE) == 0) &&
                ((cell_overvoltage_limit_ticks = cell_overvoltage_limit_ticks + 1,
                  cell_overvoltage_limit_ticks >= 250 ||
                      (protection_debounce_settings[0] <= cell_overvoltage_limit_ticks)))) {
                cell_overvoltage_limit_ticks = 0;
                voltage_current_limit_flags =
                    voltage_current_limit_flags | BMS_LIMIT_CELL_OVERVOLTAGE;
                    sub_08024AEA(1, 2, 0, measurement_maximum_cell_voltage, sorted_cell_voltages[1]);
                    sub_08024BA2();
            }
        } else {
            cell_overvoltage_limit_ticks = 0;
            if (((voltage_current_limit_flags & BMS_LIMIT_CELL_OVERVOLTAGE) != 0) &&
                (++cell_overvoltage_normal_ticks > 250)) {
                cell_overvoltage_normal_ticks = 0;
            }
        }
        if ((voltage_current_protection_flags & BMS_PROTECTION_CELL_OVERVOLTAGE) == 0) {
            if ((((protection_cell_overvoltage < measurement_maximum_cell_voltage) &&
                  (sorted_cell_voltages[1] >= protection_cell_overvoltage)) ||
                 (protection_cell_overvoltage + 50 < measurement_maximum_cell_voltage))) { /* 4011: was 3750 */
                cell_overvoltage_protection_ticks = cell_overvoltage_protection_ticks + 1;
                if ((cell_overvoltage_protection_ticks >= 250) ||
                    (protection_debounce_settings[0] <= cell_overvoltage_protection_ticks)) {
                    cell_overvoltage_protection_ticks = 0;
                    voltage_current_protection_flags =
                        voltage_current_protection_flags | BMS_PROTECTION_CELL_OVERVOLTAGE;
                        sub_08024AEA(2, 2, 0, measurement_maximum_cell_voltage, sorted_cell_voltages[1]);
                        sub_08024BA2();
                    protection_event_counts[4] = protection_event_counts[4] + 1;
                    eeprom_write_word(100, protection_event_counts[4]);
                    coordination_record_event(2);
                    return;
                }
            } else {
                cell_overvoltage_protection_ticks = 0;
            }
        } else {
            cell_overvoltage_protection_ticks = 0;
        }
    } else {
        cell_overvoltage_limit_ticks = 0;
        cell_overvoltage_protection_ticks = 0;
        cell_overvoltage_normal_ticks = 0;
        voltage_current_limit_flags =
            voltage_current_limit_flags & ~BMS_LIMIT_CELL_OVERVOLTAGE;
    }
    return;
}
#undef cell_voltage_step_detected_view
#undef limit_cell_overvoltage
#undef protection_cell_overvoltage

/* Runs four cell/pack over/undervoltage checks. */
void protection_update_voltage() {

    protection_update_cell_overvoltage();
    protection_update_cell_undervoltage();
    protection_update_pack_overvoltage();
    protection_update_pack_undervoltage();
    return;
}

extern uchar g_20000F9C[];
#define discharge_overcurrent_retry_option (*(sbyte *)(g_20000F9C + 89))
extern uchar limit_cell_overvoltage[];
#define limit_discharge_overcurrent                                                                \
    BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overcurrent)
#define protection_discharge_overcurrent                                                           \
    BMS_PROTECTION_FIELD(measurement_protection_settings, discharge_overcurrent)

void protection_update_discharge_overcurrent() {

    if ((int)((uint)protection_inhibit_flags << 0x1a) < 0) {
        discharge_overcurrent_limit_ticks = 0;
        discharge_overcurrent_protection_ticks = 0;
        discharge_overcurrent_normal_ticks = 0;
        voltage_current_limit_flags =
            voltage_current_limit_flags | BMS_LIMIT_DISCHARGE_OVERCURRENT;
    } else {

        if (measurement_current < (float)limit_discharge_overcurrent * 1000.0f) {
            discharge_overcurrent_normal_ticks = 0;
            if ((-1 < (int)((uint)voltage_current_limit_flags
                            << BMS_LIMIT_DISCHARGE_OVERCURRENT_SIGN_SHIFT)) &&
                ((discharge_overcurrent_limit_ticks = discharge_overcurrent_limit_ticks + 1,
                  discharge_overcurrent_limit_ticks >= 250 ||
                      (protection_debounce_settings[5] < discharge_overcurrent_limit_ticks)))) {
                      { unsigned int z; z = (unsigned int)((void *)&discharge_overcurrent_limit_ticks != (void *)&discharge_overcurrent_protection_ticks); }
                discharge_overcurrent_limit_ticks = 0;
                voltage_current_limit_flags =
                    voltage_current_limit_flags | BMS_LIMIT_DISCHARGE_OVERCURRENT;
                sub_08024AEA(1, 6, 0, (int)(measurement_current / 1000.0f), 0);
                sub_08024BA2();
            }
        } else {
            discharge_overcurrent_limit_ticks = 0;
            if (((int)((uint)voltage_current_limit_flags
                       << BMS_LIMIT_DISCHARGE_OVERCURRENT_SIGN_SHIFT) < 0) &&
                (++discharge_overcurrent_normal_ticks > 100)) {
                discharge_overcurrent_normal_ticks = 0;
                voltage_current_limit_flags =
                    voltage_current_limit_flags & ~BMS_LIMIT_DISCHARGE_OVERCURRENT;
            }
        }
        if ((int)((uint)voltage_current_protection_flags
                  << BMS_PROTECTION_DISCHARGE_OVERCURRENT_SIGN_SHIFT) < 0) {
            discharge_overcurrent_protection_ticks = 0;
        } else {

            if (measurement_current < (float)protection_discharge_overcurrent * 1000.0f) {
                int rated_limit;
                discharge_overcurrent_protection_ticks = discharge_overcurrent_protection_ticks + 1;
                rated_limit = measurement_rated_capacity * 15000;
                if ((discharge_overcurrent_protection_ticks >= 250) ||
                    (protection_debounce_settings[5] < discharge_overcurrent_protection_ticks) ||
                    abs((int)measurement_current) > rated_limit) { /* 4010 */
                    discharge_overcurrent_protection_ticks = 0;
                    voltage_current_protection_flags =
                        voltage_current_protection_flags | BMS_PROTECTION_DISCHARGE_OVERCURRENT;
                    sub_08024AEA(2, 6, 0, (int)(measurement_current / 1000.0f), 0);
                    sub_08024BA2();
                    if (discharge_overcurrent_retry_option != 0) {
                        discharge_overcurrent_retry_count = 0;
                    } else {
                        discharge_overcurrent_retry_count++;
                    }
                    runtime_timer_start(0xb, 0x960);
                    protection_event_counts[2] = protection_event_counts[2] + 1;
                    eeprom_write_word(0x68, protection_event_counts[2]);
                    coordination_record_event(0);
                    return;
                }
            } else {
                discharge_overcurrent_protection_ticks = 0;
            }
        }
    }
    return;
}
#undef discharge_overcurrent_retry_option
#undef limit_discharge_overcurrent
#undef protection_discharge_overcurrent

extern uchar g_20000F9C[];
#define charge_overcurrent_retry_option (*(sbyte *)(g_20000F9C + 81))
extern uchar limit_cell_overvoltage[];
#define limit_charge_overcurrent                                                                   \
    ((ushort)BMS_LIMIT_FIELD(measurement_limit_settings, charge_overcurrent))
#define protection_charge_overcurrent                                                              \
    ((ushort)BMS_PROTECTION_FIELD(measurement_protection_settings, charge_overcurrent))

void protection_update_charge_overcurrent() {

    if ((int)((uint)protection_inhibit_flags << 0x1b) < 0) {
        charge_overcurrent_limit_ticks = 0;
        charge_overcurrent_protection_ticks = 0;
        charge_overcurrent_normal_ticks = 0;
        voltage_current_limit_flags =
            voltage_current_limit_flags & ~BMS_LIMIT_CHARGE_OVERCURRENT;
    } else {

        if (measurement_current > (float)(ushort)limit_charge_overcurrent * 1000.0f) {
            charge_overcurrent_normal_ticks = 0;
            if ((-1 < (int)((uint)voltage_current_limit_flags
                            << BMS_LIMIT_CHARGE_OVERCURRENT_SIGN_SHIFT)) &&
                ((charge_overcurrent_limit_ticks = charge_overcurrent_limit_ticks + 1,
                  charge_overcurrent_limit_ticks >= 250 ||
                      (protection_debounce_settings[4] <= charge_overcurrent_limit_ticks)))) {
                charge_overcurrent_limit_ticks = 0;
                voltage_current_limit_flags =
                    voltage_current_limit_flags | BMS_LIMIT_CHARGE_OVERCURRENT;
                sub_08024AEA(1, 5, 0, (uint)(measurement_current / 1000.0f), 0);
                sub_08024BA2();
            }
        } else {
            charge_overcurrent_limit_ticks = 0;
            if (((int)((uint)voltage_current_limit_flags
                       << BMS_LIMIT_CHARGE_OVERCURRENT_SIGN_SHIFT) < 0) &&
                (++charge_overcurrent_normal_ticks > 100)) {
                charge_overcurrent_normal_ticks = 0;
                voltage_current_limit_flags =
                    voltage_current_limit_flags & ~BMS_LIMIT_CHARGE_OVERCURRENT;
            }
        }
        if ((int)((uint)voltage_current_protection_flags
                  << BMS_PROTECTION_CHARGE_OVERCURRENT_SIGN_SHIFT) < 0) {
            charge_overcurrent_protection_ticks = 0;
        } else {

            if (measurement_current > (float)(ushort)protection_charge_overcurrent * 1000.0f) {
                int rated_limit;
                charge_overcurrent_protection_ticks = charge_overcurrent_protection_ticks + 1;
                rated_limit = measurement_rated_capacity * 15000;
                if ((charge_overcurrent_protection_ticks >= 250) ||
                    (protection_debounce_settings[4] <= charge_overcurrent_protection_ticks) ||
                    measurement_current > rated_limit) { /* 4010 */
                    charge_overcurrent_protection_ticks = 0;
                    voltage_current_protection_flags =
                        voltage_current_protection_flags | BMS_PROTECTION_CHARGE_OVERCURRENT;
                    sub_08024AEA(2, 5, 0, (uint)(measurement_current / 1000.0f), 0);
                    sub_08024BA2();
                    if (charge_overcurrent_retry_option != 0) {
                        charge_overcurrent_retry_count = 0;
                    } else {
                        charge_overcurrent_retry_count++;
                    }
                    runtime_timer_start(10, 0x960);
                    protection_event_counts[2] = protection_event_counts[2] + 1;
                    eeprom_write_word(0x68, protection_event_counts[2]);
                    return;
                }
            } else {
                charge_overcurrent_protection_ticks = 0;
            }
        }
    }
    return;
}
#undef charge_overcurrent_retry_option
#undef limit_charge_overcurrent
#undef protection_charge_overcurrent

/* Runs charge and discharge overcurrent checks. */
void protection_update_current() {

    protection_update_charge_overcurrent();
    protection_update_discharge_overcurrent();
    return;
}

extern uchar limit_cell_overvoltage[];
#define limit_charge_overtemperature                                                               \
    BMS_LIMIT_FIELD(measurement_limit_settings, charge_overtemperature)
#define protection_charge_overtemperature                                                          \
    BMS_PROTECTION_FIELD(measurement_protection_settings, charge_overtemperature)

void protection_update_charge_overtemperature() {

    if (((int)((uint)protection_inhibit_flags << 0x19) < 0) ||
        (measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE)) {
        charge_overtemperature_limit_ticks = 0;
        charge_overtemperature_protection_ticks = 0;
        charge_overtemperature_normal_ticks = 0;
        temperature_limit_flags =
            temperature_limit_flags & ~BMS_LIMIT_CHARGE_OVERTEMPERATURE;
        return;
    }
    if (limit_charge_overtemperature < measurement_maximum_temperature) {
        charge_overtemperature_normal_ticks = 0;
        if ((((temperature_limit_flags & BMS_LIMIT_CHARGE_OVERTEMPERATURE) == 0) &&
             (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE)) &&
            (++charge_overtemperature_limit_ticks >= 4)) {
            charge_overtemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_CHARGE_OVERTEMPERATURE;
            sub_08024AEA(1, 7, 0, measurement_maximum_temperature - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        charge_overtemperature_limit_ticks = 0;
        if (((temperature_limit_flags & BMS_LIMIT_CHARGE_OVERTEMPERATURE) != 0) &&
            (++charge_overtemperature_normal_ticks > 4)) {
            charge_overtemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_CHARGE_OVERTEMPERATURE;
        }
    }
    if ((temperature_protection_flags & BMS_PROTECTION_CHARGE_OVERTEMPERATURE) != 0 ||
        measurement_current <= 0.0f) {
        charge_overtemperature_protection_ticks = 0;
        return;
    }
    if (protection_charge_overtemperature < measurement_maximum_temperature) {
        if (++charge_overtemperature_protection_ticks >= 4) {
            charge_overtemperature_protection_ticks = 0;
            temperature_protection_flags |= BMS_PROTECTION_CHARGE_OVERTEMPERATURE;
            sub_08024AEA(2, 7, 0, measurement_maximum_temperature - 0xaaa, 0);
            sub_08024BA2();
            protection_event_counts[1]++;
            eeprom_write_word(0x6a, protection_event_counts[1]);
            coordination_record_event(6);
        }
    } else {
        charge_overtemperature_protection_ticks = 0;
    }
}

#undef limit_charge_overtemperature
#undef protection_charge_overtemperature

extern uchar limit_cell_overvoltage[];
#define limit_discharge_overtemperature                                                            \
    BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overtemperature)
#define protection_discharge_overtemperature                                                       \
    BMS_PROTECTION_FIELD(measurement_protection_settings, discharge_overtemperature)

void protection_update_discharge_overtemperature() {

    if (((int)((uint)protection_inhibit_flags << 0x19) < 0) ||
        (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE)) {
        discharge_overtemperature_limit_ticks = 0;
        discharge_overtemperature_protection_ticks = 0;
        discharge_overtemperature_normal_ticks = 0;
        temperature_limit_flags =
            temperature_limit_flags & ~BMS_LIMIT_DISCHARGE_OVERTEMPERATURE;
        return;
    }
    if (limit_discharge_overtemperature < measurement_maximum_temperature) {
        discharge_overtemperature_normal_ticks = 0;
        if ((-1 < (int)((uint)temperature_limit_flags
                        << BMS_LIMIT_DISCHARGE_OVERTEMPERATURE_SIGN_SHIFT)) &&
            (++discharge_overtemperature_limit_ticks >= 4)) {
            discharge_overtemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_DISCHARGE_OVERTEMPERATURE;
            sub_08024AEA(1, 8, 0, measurement_maximum_temperature - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        discharge_overtemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags
                   << BMS_LIMIT_DISCHARGE_OVERTEMPERATURE_SIGN_SHIFT) < 0) &&
            (++discharge_overtemperature_normal_ticks > 4)) {
            discharge_overtemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_DISCHARGE_OVERTEMPERATURE;
        }
    }
    if (((int)((uint)temperature_protection_flags
               << BMS_PROTECTION_DISCHARGE_OVERTEMPERATURE_SIGN_SHIFT) < 0) ||
        (measurement_current >= 0.0f)) {
        discharge_overtemperature_protection_ticks = 0;
    } else {
        if (protection_discharge_overtemperature < measurement_maximum_temperature) {
            if (++discharge_overtemperature_protection_ticks >= 4) {
                discharge_overtemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_DISCHARGE_OVERTEMPERATURE;
                sub_08024AEA(2, 8, 0, measurement_maximum_temperature - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                coordination_record_event(7);
                return;
            }
        } else {
            discharge_overtemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef limit_discharge_overtemperature
#undef protection_discharge_overtemperature

extern uchar limit_cell_overvoltage[];
#define limit_charge_undertemperature                                                              \
    BMS_LIMIT_FIELD(measurement_limit_settings, charge_undertemperature)
#define protection_charge_undertemperature                                                         \
    BMS_PROTECTION_FIELD(measurement_protection_settings, charge_undertemperature)

void protection_update_charge_undertemperature() {

    if (((int)((uint)protection_inhibit_flags << 0x18) < 0) ||
        (measurement_current_mode == BMS_CURRENT_MODE_NEGATIVE)) {
        charge_undertemperature_limit_ticks = 0;
        charge_undertemperature_protection_ticks = 0;
        charge_undertemperature_normal_ticks = 0;
        temperature_limit_flags =
            temperature_limit_flags & ~BMS_LIMIT_CHARGE_UNDERTEMPERATURE;
        return;
    }
    if (limit_charge_undertemperature > measurement_minimum_temperature) {
        charge_undertemperature_normal_ticks = 0;
        if (((-1 < (int)((uint)temperature_limit_flags
                         << BMS_LIMIT_CHARGE_UNDERTEMPERATURE_SIGN_SHIFT)) &&
             (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE)) &&
            (++charge_undertemperature_limit_ticks >= 4)) {
            charge_undertemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_CHARGE_UNDERTEMPERATURE;
            sub_08024AEA(1, 9, 0, measurement_maximum_temperature - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        charge_undertemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags << BMS_LIMIT_CHARGE_UNDERTEMPERATURE_SIGN_SHIFT) <
             0) &&
            (++charge_undertemperature_normal_ticks > 4)) {
            charge_undertemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_CHARGE_UNDERTEMPERATURE;
        }
    }
    if (((int)((uint)temperature_protection_flags
               << BMS_PROTECTION_CHARGE_UNDERTEMPERATURE_SIGN_SHIFT) < 0) ||
        (measurement_current <= 0.0f)) {
        charge_undertemperature_protection_ticks = 0;
    } else {
        if (protection_charge_undertemperature > measurement_minimum_temperature) {
            if (++charge_undertemperature_protection_ticks >= 4) {
                charge_undertemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_CHARGE_UNDERTEMPERATURE;
                sub_08024AEA(2, 9, 0, measurement_maximum_temperature - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                coordination_record_event(8);
                return;
            }
        } else {
            charge_undertemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef limit_charge_undertemperature
#undef protection_charge_undertemperature

extern uchar limit_cell_overvoltage[];
#define limit_discharge_undertemperature                                                           \
    BMS_LIMIT_FIELD(measurement_limit_settings, discharge_undertemperature)
#define protection_discharge_undertemperature                                                      \
    BMS_PROTECTION_FIELD(measurement_protection_settings, discharge_undertemperature)

void protection_update_discharge_undertemperature() {

    if (((int)((uint)protection_inhibit_flags << 0x18) < 0) ||
        (measurement_current_mode == BMS_CURRENT_MODE_POSITIVE)) {
        discharge_undertemperature_limit_ticks = 0;
        discharge_undertemperature_protection_ticks = 0;
        discharge_undertemperature_normal_ticks = 0;
        temperature_limit_flags =
            temperature_limit_flags & ~BMS_LIMIT_DISCHARGE_UNDERTEMPERATURE;
        return;
    }
    if (limit_discharge_undertemperature > measurement_minimum_temperature) {
        discharge_undertemperature_normal_ticks = 0;
        if ((-1 < (int)((uint)temperature_limit_flags
                        << BMS_LIMIT_DISCHARGE_UNDERTEMPERATURE_SIGN_SHIFT)) &&
            (++discharge_undertemperature_limit_ticks >= 4)) {
            discharge_undertemperature_limit_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags | BMS_LIMIT_DISCHARGE_UNDERTEMPERATURE;
            sub_08024AEA(1, 10, 0, measurement_minimum_temperature - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        discharge_undertemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags
                   << BMS_LIMIT_DISCHARGE_UNDERTEMPERATURE_SIGN_SHIFT) < 0) &&
            (++discharge_undertemperature_normal_ticks > 4)) {
            discharge_undertemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_DISCHARGE_UNDERTEMPERATURE;
        }
    }
    if (((int)((uint)temperature_protection_flags
               << BMS_PROTECTION_DISCHARGE_UNDERTEMPERATURE_SIGN_SHIFT) < 0) ||
        (measurement_current >= 0.0f)) {
        discharge_undertemperature_protection_ticks = 0;
    } else {
        if (protection_discharge_undertemperature > measurement_minimum_temperature) {
            if (++discharge_undertemperature_protection_ticks >= 4) {
                discharge_undertemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_DISCHARGE_UNDERTEMPERATURE;
                sub_08024AEA(2, 10, 0, measurement_minimum_temperature - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                coordination_record_event(9);
                return;
            }
        } else {
            discharge_undertemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef limit_discharge_undertemperature
#undef protection_discharge_undertemperature

/* Runs four charge/discharge temperature checks. */
void protection_update_charge_discharge_temperature() {

    protection_update_charge_overtemperature();
    protection_update_discharge_overtemperature();
    protection_update_charge_undertemperature();
    protection_update_discharge_undertemperature();
    return;
}

extern uchar temperature_readings_view[];
extern uchar limit_cell_overvoltage[];
#define limit_mosfet_overtemperature                                                               \
    BMS_LIMIT_FIELD(measurement_limit_settings, mosfet_overtemperature)
#define protection_mosfet_overtemperature                                                          \
    BMS_PROTECTION_FIELD(measurement_protection_settings, mosfet_overtemperature)

void protection_update_mosfet_overtemperature() {

    if ((int)temperature_readings[3] > (int)(uint)limit_mosfet_overtemperature) {
        mosfet_overtemperature_normal_ticks = 0;
        if ((-1 <
             (int)((uint)temperature_limit_flags << BMS_LIMIT_MOSFET_OVERTEMPERATURE_SIGN_SHIFT)) &&
            (++mosfet_overtemperature_limit_ticks >= 4)) {
            mosfet_overtemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_MOSFET_OVERTEMPERATURE;
            sub_08024AEA(1, 13, 0, temperature_readings[3] - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        mosfet_overtemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags << BMS_LIMIT_MOSFET_OVERTEMPERATURE_SIGN_SHIFT) <
             0) &&
            (++mosfet_overtemperature_normal_ticks > 4)) {
            mosfet_overtemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_MOSFET_OVERTEMPERATURE;
        }
    }
    if ((int)((uint)temperature_protection_flags
              << BMS_PROTECTION_MOSFET_OVERTEMPERATURE_SIGN_SHIFT) < 0) {
        mosfet_overtemperature_protection_ticks = 0;
    } else {
        if ((int)temperature_readings[3] > (int)(uint)protection_mosfet_overtemperature) {
            if (++mosfet_overtemperature_protection_ticks >= 4) {
                mosfet_overtemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_MOSFET_OVERTEMPERATURE;
                sub_08024AEA(2, 13, 0, temperature_readings[3] - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                return;
            }
        } else {
            mosfet_overtemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef limit_mosfet_overtemperature
#undef protection_mosfet_overtemperature

extern uchar temperature_readings_view[];
#define ambient_temperature_view (*(short *)((uchar *)temperature_readings + 8))
extern uchar limit_cell_overvoltage[];
#define limit_ambient_overtemperature                                                              \
    BMS_LIMIT_FIELD(measurement_limit_settings, ambient_overtemperature)
#define protection_ambient_overtemperature                                                         \
    BMS_PROTECTION_FIELD(measurement_protection_settings, ambient_overtemperature)

void protection_update_ambient_overtemperature() {

    if ((int)ambient_temperature_view > (int)(uint)limit_ambient_overtemperature) {
        ambient_overtemperature_normal_ticks = 0;
        if ((-1 < (int)((uint)temperature_limit_flags
                        << BMS_LIMIT_AMBIENT_OVERTEMPERATURE_SIGN_SHIFT)) &&
            (++ambient_overtemperature_limit_ticks >= 4)) {
            ambient_overtemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_AMBIENT_OVERTEMPERATURE;
            sub_08024AEA(1, 11, 0, ambient_temperature_view - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        ambient_overtemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags << BMS_LIMIT_AMBIENT_OVERTEMPERATURE_SIGN_SHIFT) <
             0) &&
            (++ambient_overtemperature_normal_ticks > 4)) {
            ambient_overtemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_AMBIENT_OVERTEMPERATURE;
        }
    }
    if ((int)((uint)temperature_protection_flags
              << BMS_PROTECTION_AMBIENT_OVERTEMPERATURE_SIGN_SHIFT) < 0) {
        ambient_overtemperature_protection_ticks = 0;
    } else {
        if ((int)ambient_temperature_view > (int)(uint)protection_ambient_overtemperature) {
            if (++ambient_overtemperature_protection_ticks >= 4) {
                ambient_overtemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_AMBIENT_OVERTEMPERATURE;
                sub_08024AEA(2, 11, 0, ambient_temperature_view - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                return;
            }
        } else {
            ambient_overtemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef ambient_temperature_view
#undef limit_ambient_overtemperature
#undef protection_ambient_overtemperature

extern uchar temperature_readings_view[];
#define ambient_temperature_view (*(short *)((uchar *)temperature_readings + 8))
extern uchar limit_cell_overvoltage[];
#define limit_ambient_undertemperature                                                             \
    BMS_LIMIT_FIELD(measurement_limit_settings, ambient_undertemperature)
#define protection_ambient_undertemperature                                                        \
    BMS_PROTECTION_FIELD(measurement_protection_settings, ambient_undertemperature)

void protection_update_ambient_undertemperature() {

    if ((int)ambient_temperature_view < (int)(uint)limit_ambient_undertemperature) {
        ambient_undertemperature_normal_ticks = 0;
        if ((-1 < (int)((uint)temperature_limit_flags
                        << BMS_LIMIT_AMBIENT_UNDERTEMPERATURE_SIGN_SHIFT)) &&
            (++ambient_undertemperature_limit_ticks >= 4)) {
            ambient_undertemperature_limit_ticks = 0;
            temperature_limit_flags = temperature_limit_flags | BMS_LIMIT_AMBIENT_UNDERTEMPERATURE;
            sub_08024AEA(1, 12, 0, ambient_temperature_view - 0xaaa, 0);
            sub_08024BA2();
        }
    } else {
        ambient_undertemperature_limit_ticks = 0;
        if (((int)((uint)temperature_limit_flags << BMS_LIMIT_AMBIENT_UNDERTEMPERATURE_SIGN_SHIFT) <
             0) &&
            (++ambient_undertemperature_normal_ticks > 4)) {
            ambient_undertemperature_normal_ticks = 0;
            temperature_limit_flags =
                temperature_limit_flags & ~BMS_LIMIT_AMBIENT_UNDERTEMPERATURE;
        }
    }
    if ((int)((uint)temperature_protection_flags
              << BMS_PROTECTION_AMBIENT_UNDERTEMPERATURE_SIGN_SHIFT) < 0) {
        ambient_undertemperature_protection_ticks = 0;
    } else {
        if ((int)ambient_temperature_view < (int)(uint)protection_ambient_undertemperature) {
            if (++ambient_undertemperature_protection_ticks >= 4) {
                ambient_undertemperature_protection_ticks = 0;
                temperature_protection_flags =
                    temperature_protection_flags | BMS_PROTECTION_AMBIENT_UNDERTEMPERATURE;
                sub_08024AEA(2, 12, 0, ambient_temperature_view - 0xaaa, 0);
                sub_08024BA2();
                protection_event_counts[1] = protection_event_counts[1] + 1;
                eeprom_write_word(0x6a, protection_event_counts[1]);
                return;
            }
        } else {
            ambient_undertemperature_protection_ticks = 0;
        }
    }
    return;
}
#undef ambient_temperature_view
#undef limit_ambient_undertemperature
#undef protection_ambient_undertemperature

/* Runs ambient over/undertemperature checks. */
void protection_update_ambient_temperature() {

    protection_update_ambient_overtemperature();
    protection_update_ambient_undertemperature();
    return;
}

/* Gates charge/discharge, MOS and ambient checks on sensor status.
   Sensor-status bits gate the groups independently; I keep their original test forms. */
void protection_update_temperature() {

    if (primary_temperature_sensor_faults == '\0') {
        protection_update_charge_discharge_temperature();
    }
    if ((auxiliary_temperature_sensor_faults & 1) == 0) {
        protection_update_mosfet_overtemperature();
    }
    if (-1 < (int)((uint)auxiliary_temperature_sensor_faults << 0x1e)) {
        protection_update_ambient_temperature();
        return;
    }
    return;
}

int abs(int);
/* Compares cell spread and pack voltage against the independent voltage reading.
   The input fault becomes persistent only after twenty failed checks. */
void protection_check_voltage_consistency(void) {
    if (!(hardware_fault_flags & 0x10)) {
        if (measurement_maximum_cell_voltage > measurement_minimum_cell_voltage + 1000 ||
            measurement_minimum_cell_voltage < 500 || measurement_pack_voltage < 10000 ||
            abs(independent_pack_voltage) + 5000 < measurement_pack_voltage ||
            independent_pack_voltage > measurement_pack_voltage + 5000) {
            measurement_input_fault_flags |= 1;
            if (++voltage_consistency_fault_ticks >= 20) {
                voltage_consistency_fault_ticks = 0;
                hardware_fault_flags |= 0x10;
                sub_08024AEA(3, 4, 0, independent_pack_voltage / 10, measurement_pack_voltage / 10);
                sub_08024BA2();
            } else {
                measurement_input_fault_flags &= 0xfe;
            }
        } else {
            voltage_consistency_fault_ticks = 0;
        }
    }
}

/* Debounces current flow while the corresponding output status is disabled. */
void protection_check_current_output_consistency() {
    protection_cycle_aux_reserved_word = 10;
    if (!(power_output_status_flags & 2) &&
        (low_range_current > 2000.0f || high_range_current > 3000.0f) &&
        !(hardware_fault_flags & 1)) {
        if (++positive_current_output_fault_ticks >= 10) {
            positive_current_output_fault_ticks = 0;
            hardware_fault_flags |= 1;
            sub_08024AEA(3, 2, 0, (uint)(low_range_current / 1000.0f),
                         (uint)(high_range_current / 1000.0f));
            sub_08024BA2();
        }
    } else
        positive_current_output_fault_ticks = 0;
    if (!(power_output_status_flags & 4) &&
        (low_range_current < -2000.0f || high_range_current < -3000.0f) &&
        !(hardware_fault_flags & 2)) {
        if (++negative_current_output_fault_ticks >= protection_cycle_aux_reserved_word) {
            negative_current_output_fault_ticks = 0;
            hardware_fault_flags = hardware_fault_flags | 2;
            sub_08024AEA(3, 1, 0, (uint)(low_range_current / 1000.0f),
                         (uint)(high_range_current / 1000.0f));
            sub_08024BA2();
        }
        return;
    }
    negative_current_output_fault_ticks = 0;
    return;
}

/* Latches a fault after sustained primary or auxiliary sensor faults. */
void protection_check_temperature_sensor_faults() {

    if (-1 < (int)((uint)hardware_fault_flags << 0x1d)) {
        if ((primary_temperature_sensor_faults | auxiliary_temperature_sensor_faults) == 0) {
            temperature_sensor_fault_ticks = 0;
            return;
        }
        if (++temperature_sensor_fault_ticks >= 10) {
            temperature_sensor_fault_ticks = 0;
            hardware_fault_flags = hardware_fault_flags | 4;
            sub_08024AEA(3, 3, 0, primary_temperature_sensor_faults,
                         auxiliary_temperature_sensor_faults);
            sub_08024BA2();
        }
    }
    return;
}

/* Returns the voltage/current protection byte. */
uchar protection_get_voltage_current_flags() {

    return voltage_current_protection_flags;
}

/* Tracks sustained positive current and logs event10.
   The activation and clearing delays differ; I do not assign time units to these counts. */
void protection_track_positive_current(void) {
    if (positive_current_activity_latch == 0) {
        if (measurement_current > 0.0f) {
            if (++positive_current_activity_ticks > 600) {
                positive_current_activity_ticks = 0;
                positive_current_activity_latch = 1;
                coordination_record_event(10);
            }
        } else {
            positive_current_activity_ticks = 0;
        }
    } else if (measurement_current <= 0.0f) {
        if (++positive_current_activity_ticks > 10) {
            positive_current_activity_ticks = 0;
            positive_current_activity_latch = 0;
        }
    } else {
        positive_current_activity_ticks = 0;
    }
}

int resistance_current_history[12] = {0xffff};
ushort resistance_cell_voltage_history[2][12] = {0xffff};


extern uchar peer_imbalance_flags[6];
/* at: peer_imbalance_flags 0x20000109, pack_address 0x20000191, pack_states 0x20003DF0 */
ushort peer_balance_trip_ticks[6];
ushort peer_active_ticks[6];
ushort peer_idle_ticks[6];
ushort peer_balance_clear_ticks[6];

/* New in 4009: every tenth cycle, flags a parallel pack whose voltage sits more than 0.5 V
   from the others while it carries almost no current, and raises hardware fault bit 6 when
   this pack's own state asks for it. */
void protection_check_peer_balance(void) {
    uchar peer_index = 0;
    int current_sum = 0;
    ushort minimum_voltage = measurement_peer_records[0].pack_voltage;
    ushort maximum_voltage = minimum_voltage;
    int minimum_current = measurement_peer_records[0].pack_current;
    int peer_current;
    ushort peer_voltage;

    if (++peer_balance_ticks < 10) {
        return;
    }
    peer_balance_ticks = 0;
    do {
        if (measurement_peer_records[peer_index].participation_state == 1) {
            peer_current = measurement_peer_records[peer_index].pack_current;
            current_sum += peer_current / 100;
            peer_voltage = measurement_peer_records[peer_index].pack_voltage;
            if (peer_voltage < minimum_voltage) {
                minimum_voltage = peer_voltage;
            }
            if (peer_voltage > maximum_voltage) {
                maximum_voltage = peer_voltage;
            }
            if (peer_current < minimum_current) {
                minimum_current = peer_current;
            }
            if (abs(peer_current) >= 100) {
                peer_idle_ticks[peer_index] = 0;
                if (peer_active_ticks[peer_index] < 100) {
                    peer_active_ticks[peer_index]++;
                }
            } else {
                if (peer_idle_ticks[peer_index]++ > 14400) {
                    peer_active_ticks[peer_index] = 0;
                    peer_idle_ticks[peer_index] = 0;
                }
            }
        }
        peer_index++;
    } while (peer_index < 6);
    if (abs(current_sum) > 20 || abs(minimum_current) > 1000) {
        for (peer_index = 0; peer_index < 6; peer_index++) {
            if (measurement_peer_records[peer_index].participation_state == 1) {
                peer_voltage = measurement_peer_records[peer_index].pack_voltage;
                if (((uint)(peer_voltage - minimum_voltage + 500) > 1000 ||
                     (uint)(peer_voltage - maximum_voltage + 500) > 1000) &&
                    abs(measurement_peer_records[peer_index].pack_current) < 100 &&
                    measurement_peer_records[peer_index].output_phase_toggle == 1) {
                    if ((current_sum > 20 &&
                         measurement_peer_records[peer_index].maximum_cell_voltage > 3400) ||
                        (current_sum < -20 &&
                         measurement_peer_records[peer_index].minimum_cell_voltage < 3000) ||
                        peer_active_ticks[peer_index] >= 20) {
                        peer_balance_clear_ticks[peer_index] = 0;
                    } else {
                        peer_balance_clear_ticks[peer_index] = 0;
                        if (++peer_balance_trip_ticks[peer_index] >= 10) {
                            peer_balance_trip_ticks[peer_index] = 0;
                            peer_imbalance_flags[peer_index] = 1;
                        }
                    }
                } else {
                    peer_balance_trip_ticks[peer_index] = 0;
                    if (peer_imbalance_flags[peer_index] != 0 &&
                        abs(measurement_peer_records[peer_index].pack_current) > 1000) {
                        if (++peer_balance_clear_ticks[peer_index] >= 10) {
                            peer_balance_clear_ticks[peer_index] = 0;
                            peer_imbalance_flags[peer_index] = 0;
                        }
                    }
                }
            }
        }
    }
    if (!(hardware_fault_flags & 0x40) && (pack_states[pack_address][1] & 2)) {
        hardware_fault_flags |= 0x40;
        sub_08024AEA(3, 6, 0, 1, 0);
        sub_08024BA2();
    }
}

/* Estimates voltage/current range ratios over twelve samples.
   The current and voltage extrema need not be paired samples; this is a range estimate.
   match: Each history initializer sets only its first element to 0xffff; the rest start at zero. */
void measurement_estimate_cell_resistance(void) {
    uchar sample_index;
    int maximum_current;
    int minimum_current;
    ushort maximum_high_cell;
    ushort minimum_high_cell;
    ushort maximum_low_cell;
    ushort minimum_low_cell;
    int current_range;
    ushort high_cell_range;
    ushort low_cell_range;
    int current_amperes;

    sample_index = 0;
    if (primary_soc < 30 || primary_soc > 80 || measurement_minimum_temperature < 2780 ||
        measurement_minimum_temperature > 3130 || measurement_maximum_cell_voltage > 3400) { /* 4010 */
        if (resistance_cell_voltage_history[0][0] != 0xffff) {
            for (sample_index = 0; sample_index < 12; sample_index++) {
                resistance_cell_voltage_history[0][sample_index] = 0xffff;
                resistance_cell_voltage_history[1][sample_index] = 0xffff;
                resistance_current_history[sample_index] = 0xffff;
            }
        }
        return;
    }
    current_amperes = (int)measurement_current / 1000;
    resistance_current_history[resistance_sample_index] = current_amperes;
    resistance_cell_voltage_history[0][resistance_sample_index] = measurement_maximum_cell_voltage;
    resistance_cell_voltage_history[1][resistance_sample_index] = measurement_minimum_cell_voltage;
    if (resistance_sample_index < 11) {
        resistance_sample_index++;
    } else {
        resistance_sample_index = 0;
    }
    if (resistance_cell_voltage_history[0][11] < 0xffff &&
        resistance_cell_voltage_history[1][11] < 0xffff && resistance_current_history[0] < 0xffff) {
        maximum_current = resistance_current_history[0];
        minimum_current = resistance_current_history[0];
        maximum_high_cell = resistance_cell_voltage_history[0][0];
        minimum_high_cell = resistance_cell_voltage_history[0][0];
        maximum_low_cell = resistance_cell_voltage_history[1][0];
        minimum_low_cell = resistance_cell_voltage_history[1][0];
        for (sample_index = 0; sample_index < 12; sample_index++) {
            if (resistance_current_history[sample_index] < minimum_current) {
                minimum_current = resistance_current_history[sample_index];
            }
            if (resistance_current_history[sample_index] > maximum_current) {
                maximum_current = resistance_current_history[sample_index];
            }
            if (resistance_cell_voltage_history[0][sample_index] > maximum_high_cell) {
                maximum_high_cell = resistance_cell_voltage_history[0][sample_index];
            }
            if (resistance_cell_voltage_history[0][sample_index] < minimum_high_cell) {
                minimum_high_cell = resistance_cell_voltage_history[0][sample_index];
            }
            if (resistance_cell_voltage_history[1][sample_index] > maximum_low_cell) {
                maximum_low_cell = resistance_cell_voltage_history[1][sample_index];
            }
            if (resistance_cell_voltage_history[1][sample_index] < minimum_low_cell) {
                minimum_low_cell = resistance_cell_voltage_history[1][sample_index];
            }
        }
        current_range = maximum_current - minimum_current;
        high_cell_range = maximum_high_cell - minimum_high_cell;
        low_cell_range = maximum_low_cell - minimum_low_cell;
        if (abs(current_range) >= 5) {
            if (++resistance_current_range_ticks < 10) {
                return;
            }
        } else {
            resistance_current_range_ticks = 0;
            return;
        }
        resistance_current_range_ticks = 0;
        for (sample_index = 0; sample_index < 12; sample_index++) {
            resistance_cell_voltage_history[0][sample_index] = 0xffff;
            resistance_cell_voltage_history[1][sample_index] = 0xffff;
            resistance_current_history[sample_index] = 0xffff;
        }
        resistance_estimates[0] = high_cell_range * 1000 / abs(current_range);
        resistance_estimates[1] = low_cell_range * 1000 / abs(current_range);
        if ((resistance_estimates[0] > 2000 || resistance_estimates[1] > 2000) &&
            !(extended_limit_flags & 0x20)) {
            resistance_normal_ticks = 0;
            if (++resistance_high_ticks >= 2) {
                resistance_high_ticks = 0;
                extended_limit_flags |= 0x20;
                sub_08024AEA(3, 5, 0, resistance_estimates[0], resistance_estimates[1]);
                sub_08024BA2();
            }
        } else if (resistance_estimates[0] < 1000 && resistance_estimates[1] < 1000) {
            resistance_high_ticks = 0;
            if (++resistance_normal_ticks >= 10) {
                resistance_normal_ticks = 0;
                extended_limit_flags &= ~0x20;
            }
        } else {
            resistance_high_ticks = 0;
            resistance_normal_ticks = 0;
        }
    }
}

extern const uchar c_080304FA[], c_08030514[], c_08030530[];
extern ushort measurement_recovery_settings[];
extern ushort current_hold_time;
void settings_apply_model_presets(void);
void __aeabi_memcpy(void *, const void *, uint);
/* at: c_080304FA 0x0803B1C2, c_08030514 0x0803B1DC, c_08030530 0x0803B1F8, measurement_recovery_settings 0x20001966, current_hold_time 0x200000BA, settings_apply_model_presets 0x08018860, protection_apply_threshold_clamps 0x0801FCEE */

/* 4010: while limit flag 0 of byte 2 is set, the thresholds are clamped to safe values; when it
   clears, the defaults are copied back and the model presets applied again. */
void protection_apply_threshold_clamps(void) {
    if (limit_flag_bytes[2] & 1) {
        if (threshold_clamp_active == 0) {
            threshold_clamp_active = 1;
            if (measurement_limit_settings[0] > 0xe10) /* 4011: was 0xe42 */
                measurement_limit_settings[0] = 0xe10;
            if (measurement_limit_settings[1] < 0xaf0)
                measurement_limit_settings[1] = 0xaf0;
            if (model_code[0] == 'P' && model_code[1] == 'B' &&
                (model_code[2] == 'J' || model_code[2] == 'M')) {
                if ((uint)(BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overcurrent) + 100) > 200)
                    BMS_LIMIT_FIELD(measurement_limit_settings, discharge_overcurrent) = -100;
                if (measurement_limit_settings[4] > 100)
                    measurement_limit_settings[4] = 100;
                if ((uint)(BMS_PROTECTION_FIELD(measurement_protection_settings, discharge_overcurrent) + 110) > 220)
                    BMS_PROTECTION_FIELD(measurement_protection_settings, discharge_overcurrent) = -110;
                if (measurement_protection_settings[4] > 110)
                    measurement_protection_settings[4] = 110;
            }
            if (measurement_protection_settings[3] < 45000)
                measurement_protection_settings[3] = 45000;
            if (measurement_protection_settings[1] < 0xaf0)
                measurement_protection_settings[1] = 0xaf0;
            if (measurement_protection_settings[2] > 0xe100)
                measurement_protection_settings[2] = 0xe100;
            if (measurement_protection_settings[0] > 0xe42)
                measurement_protection_settings[0] = 0xe42;
            if (measurement_protection_settings[7] > 0xcd0)
                measurement_protection_settings[7] = 0xcd0;
            if (measurement_protection_settings[8] > 0xcd0)
                measurement_protection_settings[8] = 0xcd0;
            if (measurement_protection_settings[9] < 0xaaa)
                measurement_protection_settings[9] = 0xaaa;
            if (measurement_recovery_settings[6] < 0xac8)
                measurement_recovery_settings[6] = 0xac8;
            if (measurement_recovery_settings[5] > 0xc9e)
                measurement_recovery_settings[5] = 0xc9e;
            if (measurement_recovery_settings[4] > 0xc9e)
                measurement_recovery_settings[4] = 0xc9e;
            if (measurement_recovery_settings[2] > 0xd4e4)
                measurement_recovery_settings[2] = 0xd4e4;
            if (measurement_recovery_settings[0] > 0xd7a)
                measurement_recovery_settings[0] = 0xd7a;
            if (measurement_recovery_settings[3] < 47000)
                measurement_recovery_settings[3] = 47000;
            if (measurement_recovery_settings[1] < 3000)
                measurement_recovery_settings[1] = 3000;
            current_hold_time = 1000;
        }
    } else {
        if (threshold_clamp_active == 1) {
            threshold_clamp_active = 0;
            __aeabi_memcpy((uint *)&measurement_limit_settings[0], (uint *)c_080304FA, 0x1a);
            __aeabi_memcpy((uint *)&measurement_protection_settings[0], (uint *)c_08030514, 0x1c);
            __aeabi_memcpy((uint *)&measurement_recovery_settings[0], (uint *)c_08030530, 0x16);
            settings_apply_model_presets();
        }
    }
}


extern uchar device_registers[];
void snapshot_publish(void);

/* Runs staggered sensing/protection checks then publishes snapshot.
   match: I retain the two unused halfword reads and the original call order. */
extern uchar status_flags_2000011F[];
void control_update_heating(void);
/* at: status_flags_2000011F 0x2000011F, control_update_heating 0x08022E24 */
void protection_cycle(void) {
    ushort unused_reserved_word;

    if (device_registers[57] == 0) {
        return;
    }
    runtime_timer_start(7, 4);
    unused_reserved_word = protection_cycle_reserved_word;
    protection_cycle_phase++;
    if (protection_cycle_phase == 1) {
        measurement_update_voltage_and_temperature();
    } else if (protection_cycle_phase == 2) {
        measurement_update_auxiliary_temperatures();
        protection_check_temperature_sensor_faults();
        protection_update_temperature();
    } else if (protection_cycle_phase == 3) {
        protection_check_current_output_consistency();
    } else {
        protection_cycle_phase = 0;
    }
    capacity_update_cycle_count();
    capacity_update_soc();
    protection_check_voltage_consistency();
    protection_update_voltage();
    protection_update_current();
    protection_check_peer_balance();
    /* 4011: the cell resistance estimate is no longer run from here */
    protection_track_positive_current();
    control_update_current_mode();
    snapshot_publish();
    if (status_flags_2000011F[0] != 0) { /* 4010 */
        control_update_heating();
        return;
    }
    status_flags_2000011F[1] = 0;
    status_flags_2000011F[2] = 0;
}
