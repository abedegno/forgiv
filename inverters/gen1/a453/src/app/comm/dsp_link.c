// clang-format off
/* at: fault_debounce_count 0x080152AC */
/* at: dsp_link_settle_count 0x2000004E, bms_restart_send_count 0x20000052, adc_offset_state 0x200001CC, dci_trip_time 0x200001E2, dci_trip_time_it 0x200001E3, cfg_changed_flags 0x200001E4, dsp_reserved_page4_word 0x200001EA, dsp_ignored_mode_byte 0x200001F6, dsp_pv_bus_mode_byte 0x2000021B, p_eps_sample 0x200002F4, peek_addr 0x20000332, charger_temp 0x2000033C, heatsink_temp 0x20000340, batt_temp 0x20000344, drm0_run_allowed 0x20000355, meter_link_state 0x20000416, bms_update_pending 0x20000426, bms_hr3_request 0x20000429, bms_restart_request 0x20000434, cal_gains 0x20001AAF, dsp_bms_page_valid 0x20000050, dsp_bms_subpage 0x20000051, dsp_tx_flags 0x20000054, dsp_tx_crc 0x20000056, dsp_rx_timeout 0x20000059, dsp_rx_flags 0x2000005A, dsp_rx_byte 0x2000005B, dsp_rx_crc 0x2000005C, dsp_rx_crc_errs 0x2000005E, dsp_rx_ok_count 0x2000005F, pv_power_override 0x20000060, fault_flags 0x2000016C, dsp_page0_fresh 0x20000170, dc_component_dsp 0x200001B0, inv_countdown 0x200001D6, rated_power_dsp 0x200001D8, save_req_pending 0x200001EE, grid_country 0x200001F1, inv_run_mode 0x200001F4, v_ac_dsp 0x200001FA, grid_current 0x200001FE, leakage_rms_dsp 0x20000200, p_apparent_dsp 0x20000204, f_ac_dsp 0x2000020E, dsp_output_permitted 0x20000216, pf_dsp 0x20000218, load_percent_dsp 0x2000021E, bus_p_voltage 0x20000220, pv1_voltage 0x20000224, pv2_voltage 0x20000226, pv1_current 0x2000022C, pv2_current 0x2000022E, pv1_power 0x20000230, pv2_power 0x20000234, pv_input_mode_dsp 0x20000255, dsp_rx_idx 0x20000267, g_20000268 0x20000268, dsp_tx_page 0x20000269, dsp_rx_pages_seen 0x2000026A, grid_v_at_fault_dsp 0x20000274, grid_freq_at_fault_dsp 0x20000276, pv_v_at_fault_dsp 0x20000278, iso_at_fault_dsp 0x2000027A, leak_at_fault_dsp 0x2000027C, dci_at_fault_dsp 0x2000027E, temp_at_fault_dsp 0x20000280, fault_code 0x20000282, dsp_version_hr19 0x20000284, dsp_fw_version 0x20000288, auto_test_state 0x2000028B, autotest_item 0x2000028C, autotest_time 0x2000028E, autotest_trip_ms 0x20000290, autotest_set_time 0x20000294, autotest_trip_value 0x20000296, autotest_limit 0x20000298, autotest_set_limit 0x2000029A, autotest_result 0x2000029E, eeprom_dirty 0x200002A4, p_inverter_dsp 0x200002B0, p_reactive_dsp 0x200002C0, ct_sign_dsp 0x200002D2, sys_mode 0x20000312, charge_status 0x20000315, dsp_warning_word 0x20000316, charge_active 0x20000318, discharge_active 0x20000319, batt_state_dsp 0x2000031A, batt_voltage 0x2000031C, batt_current 0x2000031E, p_battery_dsp 0x20000320, batt_soc_dsp 0x20000323, batt_capacity_bms 0x20000324, batt_temp_dsp 0x20000326, bus_hv_voltage 0x20000328, eps_voltage 0x2000032A, eps_frequency 0x2000032C, peek_value 0x20000334, arm_update_state 0x20000347, dsp_flash_step 0x20000348, batt_full_flag 0x20000353, drm_power_limit 0x20000354, batt_cal_request 0x20000417, dcdc_running_dsp 0x20000418, bms_chip_version 0x2000041A, bms_fw_version 0x20000420, dsp_flash_mode 0x20000422, bms_relay_request 0x20000427, bms_present 0x2000042C, os_task_dly_idx 0x20000510, OSTCBCur 0x20000518, dsp_bms_raw 0x2000065E, dsp_rx_frame 0x20001265, dsp_tx_frame 0x20001292, cfg_settings 0x20001A06, bms_serial_bytes 0x20001E64, task_tbl 0x2000648C */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* dsp_link.c: the serial link to the TI C2000 DSP on UART4 (9600 8N1). The DSP runs the power
   stage and is the only thing that talks to the battery's BMS; the ARM sends it settings and
   commands and gets back measurements, faults and relayed BMS data.

   Entry points: task_dsp_tx (task 2, every 60 ticks), task_dsp_rx (task 1, woken by flag 8 when
   a 45-byte frame is in, else every 200 ticks); dsp_build_page and dsp_parse_page are theirs.
   Data: dsp_tx_frame (45 bytes, and up to 1034 when the firmware relays reuse it), dsp_rx_frame,
   dsp_tx_page (which of the 7 settings pages goes next), and the many globals the pages fill.
   The names of those that only the DSP explains come from D452 (d452/src/app/comm/arm_link.c).
   Neighbours: drivers/uart.c (port 3), control/monitor.c (fault helpers, which use what this
   file receives), usb/usbh_usr.c (the DSP and BMS firmware relays run inside task_dsp_rx),
   control/measure.c (bms_poll, which reads and writes dsp_bms_raw).

   Both directions are 45-byte frames with a CRC16/MODBUS over bytes 0-42, sent high byte first
   at 43-44. ARM to DSP (0x43):

     0      0x43
     1      run mode (inv_run_mode, RUN_*); D452 acts only on RUN_UPDATE
     2      fault_flags >> 4: D452 takes it as bits 4 to 11 of its own fault word
     3-6    ct_power, the power at the grid meter or CT, 32 bits, signed, 0.1 W: positive is
            export
     7      settings page number 0..6, rotating
     8-42   the page (dsp_build_page)

   DSP to ARM (0x44):

     0      0x44
     1      run mode (RUN_*)  2  charge status (CHG_*)  3-6  fault word (32 bits)
     7-8    warning word (IR57, WARN_*): byte 7 the BMS's alarm, byte 8 the DSP's battery warnings
     9      dsp_output_permitted (0 keeps the output off, inv_output_enable_ctrl)
     10-11  peek_value (HR25 when HR23 selects the DSP)
     12     telemetry page number 0..5
     13-42  the page (dsp_parse_page)

   name: descriptive (map/filenames.tsv). */
#include "../../include/firmware_types.h"
#include "../../include/stdperiph_types.h"
#include "../../include/a453_types.h"
#include "../../include/battery.h"
#include "../../include/board.h"
#include "../../include/dsp_link.h"
#include "../../include/eeprom.h"
#include "../../include/faults.h"
#include "../../include/measure.h"
#include "../../include/meter.h"
#include "../../include/modbus.h"
#include "../../include/schedule.h"
#include "../../include/settings.h"
#include "../../include/stdperiph.h"
#include "../../include/sys.h"
#include "../../include/tasks.h"
#include "../../include/uart.h"
#include "../../include/usb.h"

/* A debounce counter: while value > limit it returns count + 1, and from threshold on it sets
   FAULT_GRID_V_MISMATCH instead; otherwise it returns 0. dsp_link_settle_tick is its caller. */
int fault_debounce_count(int unused_fault, uchar count, int threshold, int value, int limit) {

    if (value > limit) {
        if (count >= threshold) {
            fault_set(FAULT_GRID_V_MISMATCH);
        } else {
            count++;
        }
        return count;
    }
    return 0;
}

/* Counts dsp_link_settle_count up to 500 once the ADC offsets are known (adc_offset_state 2).
   task_dsp_rx calls it after 10 good frames with pages 0-3 seen. While it counts, it compares the
   DSP's grid voltage (0.1 V) with the ARM's own ADC channel 0: more than 1000 apart for 200 calls
   sets FAULT_GRID_V_MISMATCH. After the 500 the check never runs again. */
void dsp_link_settle_tick() {
    ushort v_diff;

    if (adc_offset_state != ADC_OFFSET_SET) {
        return;
    }
    if (dsp_link_settle_count < 0x1f4) {
        dsp_link_settle_count = dsp_link_settle_count + 1;
    } else {
        return;
    }
    v_diff = abs(v_ac_dsp - adc_rms_ch0);
    ac_mismatch_count = fault_debounce_count(1, ac_mismatch_count, 200, v_diff, 1000);
}

/* Unpacks the telemetry page that starts at dsp_rx_frame[frame_idx] (12). Offsets below are
   from the page number byte; words are big-endian.

     page 0: 2 PV1 V, 4 PV1 I, 6-9 PV1 P, 10 PV2 V, 12 PV2 I, 14 inv_countdown (s to the
             connection), 16 sys_mode (1 while D452 has the grid), 17 load_percent_dsp, 19 HR3
             (num_mppt_phases: always 0x0201), 21 SOC, 22 battery V (0.01 V), 24 battery I (0.01 A),
             26 battery P in W, positive = discharge (D452 scales the current by 0.97 in a charge
             and 1.14 in a discharge), 28 battery temperature (0.1 degC, whole degrees)
     page 1: 1 grid current, 3 PF, 5 grid frequency, 7 grid voltage (0.1 V), 9-12 inverter power
             (0.1 W, signed), 13 bus voltage, 15-18 apparent power, 19 DSP version (HR19: a constant
             450), 21 ct_sign_dsp, 22 high bus voltage, 24 EPS voltage, 26 EPS frequency
     page 2: 1 pv_input_mode_dsp, 2-5 PV2 P, 6-9 rated_power_dsp (HR4/HR5), 10 BMS capacity (HR55
             read-back; 0 with no BMS or with HR109 = 0), 12 temp_at_fault_dsp, 14
             iso_at_fault_dsp, 16 battery "full" byte, 17-20 p_reactive_dsp (never negative: a
             square root), 21 BMS HR0, the chip version (HR46), 23 BMS firmware version (HR18)
     page 3: readings kept from the last fault of each kind: 1 grid frequency, 3 leakage, 5 DC
             injection, 7 PV voltage, 9 grid voltage. Then 11 leakage_rms_dsp, 13 fault code,
             14 dc_component_dsp (0 on grid), 16 DSP firmware version, 18 battery state (0), 19
             dcdc_running_dsp, 20-29 the BMS serial (BMS HR5-9; served as HR8-12)
     page 4: the auto test of grid code 4: 1 state, 2 item, 3 time, 5 moving limit, 7 trip time in
             ms, 9 result, 10 set limit, 12 trip value, 14 set time (IR225-234). 16
             bms_relay_request (from the BMS: asks for the battery firmware relay, task_schedule),
             17 BMS-present word
     page 5: 1 "BMS data valid"; when 1: 2 sub-page 0..4, 3-22 twenty raw bytes of the BMS's
             FC4 reply into dsp_bms_raw + 2 + 20 x sub-page; sub-page 4 (or above) sets the
             "reply ready" byte for bms_poll

   PV1 and PV2 power are replaced by pv_power_override / 2 while that is above 300. Pages 0-3 set
   bits 1, 2, 4, 8 of dsp_rx_pages_seen. Every page clears the DSP link fault. */
void dsp_parse_page(uchar frame_idx) {
    uchar byte_idx;

    byte_idx = 0;
    if (dsp_rx_frame[frame_idx] == 0) {
        frame_idx = (uchar)(frame_idx + 1);
        frame_idx = (uchar)(frame_idx + 1);
        pv1_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        pv1_current = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        pv1_power =
            (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100 << 0x10) +
            (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
        frame_idx = (uchar)(frame_idx + 4);
        if (pv_power_override > 0x12c) {
            pv1_power = pv_power_override / 2;
        }
        pv2_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        pv2_current = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        inv_countdown = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        sys_mode = dsp_rx_frame[frame_idx];
        frame_idx = (uchar)(frame_idx + 1);
        load_percent_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        num_mppt_phases = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        batt_soc_dsp = dsp_rx_frame[frame_idx];
        frame_idx = (uchar)(frame_idx + 1);
        batt_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        batt_current = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        p_battery_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        batt_temp_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
        frame_idx = (uchar)(frame_idx + 2);
        dsp_rx_pages_seen = dsp_rx_pages_seen | 1;
        fault_clear(FAULT_DSP_LINK);
    } else {
        if (dsp_rx_frame[frame_idx] == 1) {
            frame_idx = (uchar)(frame_idx + 1);
            grid_current = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            pf_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            f_ac_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            v_ac_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            p_inverter_dsp =
                (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100
                                  << 0x10) +
                (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
            frame_idx = (uchar)(frame_idx + 4);
            bus_p_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            p_apparent_dsp =
                (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100
                                  << 0x10) +
                (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
            frame_idx = (uchar)(frame_idx + 4);
            dsp_version_hr19 = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            ct_sign_dsp = dsp_rx_frame[frame_idx];
            frame_idx = (uchar)(frame_idx + 1);
            bus_hv_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            eps_voltage = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            eps_frequency = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
            frame_idx = (uchar)(frame_idx + 2);
            dsp_rx_pages_seen = dsp_rx_pages_seen | 2;
            fault_clear(FAULT_DSP_LINK);
        } else {
            if (dsp_rx_frame[frame_idx] == 2) {
                frame_idx = (uchar)(frame_idx + 1);
                pv_input_mode_dsp = dsp_rx_frame[frame_idx];
                frame_idx = (uchar)(frame_idx + 1);
                pv2_power =
                    (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100
                                      << 0x10) +
                    (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
                frame_idx = (uchar)(frame_idx + 4);
                if (pv_power_override > 0x12c) {
                    pv2_power = pv_power_override / 2;
                }
                rated_power_dsp =
                    (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100
                                      << 0x10) +
                    (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
                frame_idx = (uchar)(frame_idx + 4);
                batt_capacity_bms = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                frame_idx = (uchar)(frame_idx + 2);
                temp_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                frame_idx = (uchar)(frame_idx + 2);
                iso_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                frame_idx = (uchar)(frame_idx + 2);
                batt_full_flag = dsp_rx_frame[frame_idx];
                frame_idx = (uchar)(frame_idx + 1);
                p_reactive_dsp =
                    (0xffff0000 & dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100
                                      << 0x10) +
                    (dsp_rx_frame[frame_idx + 3] + dsp_rx_frame[frame_idx + 2] * 0x100);
                frame_idx = (uchar)(frame_idx + 4);
                bms_chip_version = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                frame_idx = (uchar)(frame_idx + 2);
                bms_fw_version = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                frame_idx = (uchar)(frame_idx + 2);
                dsp_rx_pages_seen = dsp_rx_pages_seen | 4;
                fault_clear(FAULT_DSP_LINK);
            } else {
                if (dsp_rx_frame[frame_idx] == 3) {
                    frame_idx = (uchar)(frame_idx + 1);
                    grid_freq_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    leak_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    dci_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    pv_v_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    grid_v_at_fault_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    leakage_rms_dsp = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    fault_code = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    dc_component_dsp = 0;
                    dc_component_dsp =
                        (ushort)(dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100);
                    frame_idx = (uchar)(frame_idx + 2);
                    dsp_fw_version = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                    frame_idx = (uchar)(frame_idx + 2);
                    batt_state_dsp = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    dcdc_running_dsp[0] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[0] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[1] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[2] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[3] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[4] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[5] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[6] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[7] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[8] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    bms_serial_bytes[9] = dsp_rx_frame[frame_idx];
                    frame_idx = (uchar)(frame_idx + 1);
                    dsp_rx_pages_seen = dsp_rx_pages_seen | 8;
                    fault_clear(FAULT_DSP_LINK);
                } else {
                    if (dsp_rx_frame[frame_idx] == 4) {
                        frame_idx = (uchar)(frame_idx + 1);
                        auto_test_state = dsp_rx_frame[frame_idx];
                        frame_idx = (uchar)(frame_idx + 1);
                        autotest_item[0] = dsp_rx_frame[frame_idx];
                        frame_idx = (uchar)(frame_idx + 1);
                        autotest_time = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        autotest_limit = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        autotest_trip_ms = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        autotest_result[0] = dsp_rx_frame[frame_idx];
                        frame_idx = (uchar)(frame_idx + 1);
                        autotest_set_limit = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        autotest_trip_value = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        autotest_set_time = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        bms_relay_request = dsp_rx_frame[frame_idx];
                        frame_idx = (uchar)(frame_idx + 1);
                        bms_present = dsp_rx_frame[frame_idx + 1] + dsp_rx_frame[frame_idx] * 0x100;
                        frame_idx = (uchar)(frame_idx + 2);
                        fault_clear(FAULT_DSP_LINK);
                    } else {
                        if (dsp_rx_frame[frame_idx] == 5) {
                            frame_idx = (uchar)(frame_idx + 1);
                            dsp_bms_page_valid = dsp_rx_frame[frame_idx];
                            frame_idx = (uchar)(frame_idx + 1);
                            if (dsp_bms_page_valid == 1) {
                                dsp_bms_raw[153] = 0;
                                dsp_bms_subpage = dsp_rx_frame[frame_idx];
                                frame_idx = (uchar)(frame_idx + 1);
                                if (dsp_bms_subpage >= 0 && dsp_bms_subpage <= 4) {
                                    for (byte_idx = 0; byte_idx <= 0x13; byte_idx++) {
                                        (dsp_bms_raw + 2)[byte_idx + dsp_bms_subpage * 20] =
                                            dsp_rx_frame[frame_idx];
                                        frame_idx = (uchar)(frame_idx + 1);
                                    }
                                }
                                if (dsp_bms_subpage >= 4) {
                                    dsp_bms_raw[153] = 1;
                                }
                            }
                            fault_clear(FAULT_DSP_LINK);
                        }
                    }
                }
            }
        }
    }
}

/* dsp_bms_raw as a record. match: with dsp_bms_raw[132] and so on in page 6, armcc swaps r3 and r4
   in one later statement of dsp_build_page */
typedef __packed struct {
    uchar rx[132];
    uchar tx[20];
    uchar tx_pending;
    uchar rx_ready;
} bms_mailbox_t;

/* Writes settings page dsp_tx_page into dsp_tx_frame from byte frame_idx (7): the page number, then
   (offsets from the page number byte; words big-endian; settings.h says what each register is.
   (-) marks a field D452 does not use):

     page 0: 1 HR2, 3 HR61, 5 HR60 PV start voltage (1550 while HR175 = 1), 7 HR125, 8 HR1,
             10 HR50 (DRM cap), 11 HR51, 12 HR52, 14 phase_power_limit (always 100),
             15 charge_active, 16 discharge_active, 17 the battery mode: HR27, 0 while HR29 is set, or
             battery_power_mode_now with HR110 = 100 and HR27 = 1, 18 HR53 (or drm0_run_allowed for
             grid code 3 with HR41 = 1 and HR53 = 1), 19 dsp_ignored_mode_byte (-),
             20 HR122, 21 dsp_pv_bus_mode_byte, 22 HR62, 24 HR126, 25 HR33 (-), 26 f74 (-),
             27 HR54, 28 HR55, 30 charger, 32 heatsink, 34 battery temperature
     page 1: 1-4 p_eps_sample, 5 HR97, 7 HR98, 9-34 HR72, 71, 74, 73, 64, 63, 66, 65, 80, 79,
             76, 75, 78, 35 auto test state (0 or 1)
     page 2: 1-14 HR77, 68, 67, 70, 69, 82, 81, 15 cfg_changed_flags, 16 dci_trip_time,
             17 HR128, 18 HR123, 19 HR83, 21 HR121 (-), 22 HR143, 23 HR142, 24 HR144, 26 HR145,
             28 HR26, 30 HR28, 31 HR29, 32 meter_ct_age (a change of it tells D452 that the
             power in bytes 3-6 is a new reading)
     page 3: 1-24 HR130-141, 25 dci_trip_time_it, 26 f75 (-), 28 HR24 peek address,
             30 meter_ct_age, 31 HR178
     page 4: 1 meter_ct_age, 2 HR124 (-), 3 dsp_reserved_page4_word (always 0; (-)), 5 dci_limit,
             7 dci_limit_b, 9 HR175 (0 unless PV1 or PV2 is at 1550 or more), 10 HR109,
             11 HR176, 12 HR111, 13 HR112 (12 and 13 the *_limit_now pair instead
             while batt_line_res_high is set, which no live code does), 14 HR114, 15 HR115,
             16 pv_power_override, 18 HR177, 19 bms_update_pending (D452 writes BMS HR2),
             20 HR200 (BMS HR3), 21 meter_link_state (D452 also reads byte 22, which is 0 here)
     page 5: 1-24 six calibration gains, each with its offset, in the order of cal_gains_t,
             25 meter_ct_age, 26 HR201 request (BMS HR4)
     page 6: 1-12 gain_grid_i, gain_power, gain_batt_v and their offsets,
             13 BMS request flag, 14-20 the BMS request (device, 4, start, count; staged by
             bms_poll)

   Side effects: page 5 sends the HR201 request (D452 then writes 1 to the BMS's HR4, its restart)
   in 5 frames and then clears it;
   page 6 clears the BMS request flag, so each pack poll request goes out once. */
void dsp_build_page(uchar frame_idx, int unused_page) {
    ushort word_value;

    word_value = 0;
    dsp_tx_frame[frame_idx++] = dsp_tx_page;
    if (dsp_tx_page == 0) {
        dsp_tx_frame[frame_idx++] = cfg_settings.inverter_module_l >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.inverter_module_l;
        dsp_tx_frame[frame_idx++] = cfg_settings.inverter_start_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.inverter_start_time;
        if (batt_cal_request == 1) {
            word_value = 0x60e;
            dsp_tx_frame[frame_idx++] = word_value >> 8;
            dsp_tx_frame[frame_idx++] = word_value;
        } else {
            dsp_tx_frame[frame_idx++] = cfg_settings.v_pv_input_start >> 8;
            dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_pv_input_start;
        }
        dsp_tx_frame[frame_idx++] = cfg_settings.freq_watt_enable;
        dsp_tx_frame[frame_idx++] = cfg_settings.inverter_module_h >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.inverter_module_h;
        if (grid_country == 3 && cfg_settings.enable_drm_rj45 == 1 &&
            cfg_settings.active_power_rate > drm_power_limit) {
            dsp_tx_frame[frame_idx++] = drm_power_limit;
        } else {
            dsp_tx_frame[frame_idx++] = cfg_settings.active_power_rate;
        }
        dsp_tx_frame[frame_idx++] = cfg_settings.reactive_power_rate;
        dsp_tx_frame[frame_idx++] = cfg_settings.power_factor >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.power_factor;
        dsp_tx_frame[frame_idx++] = phase_power_limit;
        dsp_tx_frame[frame_idx++] = charge_active;
        dsp_tx_frame[frame_idx++] = discharge_active;
        /* HR110 = 100 with HR27 = 1: the export slots (sched_export_slots_eval) choose the mode. A
           calibration (HR29) sends 0. */
        if (cfg_settings.battery_soc_reserve == 100 && cfg_settings.battery_power_mode == 1) {
            if (cfg_settings.soc_force_adjust == CALIB_OFF && battery_power_mode_now == 1) {
                dsp_tx_frame[frame_idx++] = 1;
            } else {
                dsp_tx_frame[frame_idx++] = 0;
            }
        } else {
            if (cfg_settings.soc_force_adjust == CALIB_OFF) {
                dsp_tx_frame[frame_idx++] = cfg_settings.battery_power_mode;
            } else {
                dsp_tx_frame[frame_idx++] = 0;
            }
        }
        if (grid_country == 3 && cfg_settings.enable_drm_rj45 == 1 && cfg_settings.inverter_state == 1) {
            dsp_tx_frame[frame_idx++] = drm0_run_allowed;
        } else {
            dsp_tx_frame[frame_idx++] = cfg_settings.inverter_state;
        }
        dsp_tx_frame[frame_idx++] = dsp_ignored_mode_byte;
        dsp_tx_frame[frame_idx++] = cfg_settings.reactive_power_mode;
        dsp_tx_frame[frame_idx++] = dsp_pv_bus_mode_byte;
        dsp_tx_frame[frame_idx++] = cfg_settings.inverter_restart_delay >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.inverter_restart_delay;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_load_slope;
        dsp_tx_frame[frame_idx++] = cfg_settings.user_code;
        dsp_tx_frame[frame_idx++] = cfg_settings.f74;
        dsp_tx_frame[frame_idx++] = cfg_settings.battery_type;
        dsp_tx_frame[frame_idx++] = cfg_settings.battery_capacity >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.battery_capacity;
        dsp_tx_frame[frame_idx++] = charger_temp >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)charger_temp;
        dsp_tx_frame[frame_idx++] = heatsink_temp >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)heatsink_temp;
        dsp_tx_frame[frame_idx++] = batt_temp >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)batt_temp;
    } else if (dsp_tx_page == 1) {
        dsp_tx_frame[frame_idx++] = (uint)p_eps_sample >> 0x18;
        dsp_tx_frame[frame_idx++] = (uint)p_eps_sample >> 0x10 & 0xff;
        dsp_tx_frame[frame_idx++] = (short)p_eps_sample >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)p_eps_sample;
        dsp_tx_frame[frame_idx++] = cfg_settings.battery_low_voltage_limit >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.battery_low_voltage_limit;
        dsp_tx_frame[frame_idx++] = cfg_settings.battery_high_voltage_limit >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.battery_high_voltage_limit;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_high_in >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_high_in;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_low_in >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_low_in;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_high_in >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_high_in;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_low_in >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_low_in;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_high_out >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_high_out;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_low_out >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_low_out;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_high_out >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_high_out;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_low_out >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_low_out;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_high_c >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_high_c;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_low_c >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_low_c;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_high_in_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_high_in_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_low_in_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_low_in_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_high_in_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_high_in_time;
        if (auto_test_state <= 1) {
            dsp_tx_frame[frame_idx++] = auto_test_state;
        } else {
            dsp_tx_frame[frame_idx++] = 0;
        }
    } else if (dsp_tx_page == 2) {
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_low_in_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_low_in_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_high_out_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_high_out_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_ac_low_out_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_ac_low_out_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_high_out_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_high_out_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_low_out_time >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_low_out_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_high_c >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_high_c;
        dsp_tx_frame[frame_idx++] = cfg_settings.f_ac_low_c >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f_ac_low_c;
        dsp_tx_frame[frame_idx++] = cfg_changed_flags;
        dsp_tx_frame[frame_idx++] = dci_trip_time;
        dsp_tx_frame[frame_idx++] = cfg_settings.grid_protect_enable;
        dsp_tx_frame[frame_idx++] = cfg_settings.ofr_droop;
        dsp_tx_frame[frame_idx++] = cfg_settings.v_10_min_protection >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.v_10_min_protection;
        dsp_tx_frame[frame_idx++] = cfg_settings.hr121;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_lock_out_p;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_lock_in_p;
        dsp_tx_frame[frame_idx++] = cfg_settings.pfp_lock_in_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pfp_lock_in_v;
        dsp_tx_frame[frame_idx++] = cfg_settings.pfp_lock_out_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pfp_lock_out_v;
        dsp_tx_frame[frame_idx++] = cfg_settings.grid_port_max_power >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.grid_port_max_power;
        dsp_tx_frame[frame_idx++] = cfg_settings.enable_60hz_freq_mode;
        dsp_tx_frame[frame_idx++] = cfg_settings.soc_force_adjust;
        dsp_tx_frame[frame_idx++] = meter_ct_age;
    } else if (dsp_tx_page == 3) {
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_p1 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_p1;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_pf1 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_pf1;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_p2 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_p2;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_pf2 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_pf2;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_p3 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_p3;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_pf3 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_pf3;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_p4 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_p4;
        dsp_tx_frame[frame_idx++] = cfg_settings.pf_curve_pf4 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.pf_curve_pf4;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_v_high1 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.qu_v_high1;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_v_high2 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.qu_v_high2;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_v_low1 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.qu_v_low1;
        dsp_tx_frame[frame_idx++] = cfg_settings.qu_v_low2 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.qu_v_low2;
        dsp_tx_frame[frame_idx++] = dci_trip_time_it;
        dsp_tx_frame[frame_idx++] = cfg_settings.f75 >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.f75;
        dsp_tx_frame[frame_idx++] = peek_addr >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)peek_addr;
        dsp_tx_frame[frame_idx++] = meter_ct_age;
        dsp_tx_frame[frame_idx++] = cfg_settings.stop_on_meter_loss;
    } else if (dsp_tx_page == 4) {
        dsp_tx_frame[frame_idx++] = meter_ct_age;
        dsp_tx_frame[frame_idx++] = hr124_value;
        dsp_tx_frame[frame_idx++] = dsp_reserved_page4_word >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)dsp_reserved_page4_word;
        dsp_tx_frame[frame_idx++] = cfg_settings.dci_limit >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.dci_limit;
        dsp_tx_frame[frame_idx++] = cfg_settings.dci_limit_b >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cfg_settings.dci_limit_b;
        if (pv1_voltage >= 0x60e || pv2_voltage >= 0x60e) {
            dsp_tx_frame[frame_idx++] = batt_cal_request;
        } else {
            dsp_tx_frame[frame_idx++] = 0;
        }
        dsp_tx_frame[frame_idx++] = cfg_settings.bms_full_poll;
        dsp_tx_frame[frame_idx++] = cfg_settings.dsp_option_bits;
        if (batt_line_res_high >= 1) {
            dsp_tx_frame[frame_idx++] = batt_charge_limit_now;
        } else {
            dsp_tx_frame[frame_idx++] = cfg_settings.battery_charge_limit;
        }
        if (batt_line_res_high >= 1) {
            dsp_tx_frame[frame_idx++] = batt_discharge_limit_now;
        } else {
            dsp_tx_frame[frame_idx++] = cfg_settings.battery_discharge_limit;
        }
        dsp_tx_frame[frame_idx++] = cfg_settings.battery_discharge_min_power_reserve;
        dsp_tx_frame[frame_idx++] = cfg_settings.island_detect_keep;
        dsp_tx_frame[frame_idx++] = pv_power_override >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)pv_power_override;
        dsp_tx_frame[frame_idx++] = cfg_settings.ups_enable;
        dsp_tx_frame[frame_idx++] = bms_update_pending;
        dsp_tx_frame[frame_idx++] = bms_hr3_request;
        dsp_tx_frame[frame_idx++] = meter_link_state;
    } else if (dsp_tx_page == 5) {
        dsp_tx_frame[frame_idx++] = cal_gains.gain_pv1_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_pv1_v;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_pv1_v >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_pv1_v;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_pv1_i >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_pv1_i;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_pv1_i >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_pv1_i;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_pv2_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_pv2_v;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_pv2_v >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_pv2_v;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_pv2_i >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_pv2_i;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_pv2_i >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_pv2_i;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_bus_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_bus_v;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_bus_v >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_bus_v;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_grid_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_grid_v;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_grid_v >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_grid_v;
        dsp_tx_frame[frame_idx++] = meter_ct_age;
        dsp_tx_frame[frame_idx++] = bms_restart_request >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)bms_restart_request;
        if (bms_restart_request == 1) {
            if (bms_restart_send_count++ >= 4) {
                bms_restart_send_count = 0;
                bms_restart_request = 0;
            }
        } else {
            bms_restart_send_count = 0;
        }
    } else if (dsp_tx_page == 6) {
        dsp_tx_frame[frame_idx++] = cal_gains.gain_grid_i >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_grid_i;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_grid_i >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_grid_i;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_power >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_power;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_power >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_power;
        dsp_tx_frame[frame_idx++] = cal_gains.gain_batt_v >> 8;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.gain_batt_v;
        dsp_tx_frame[frame_idx++] = cal_gains.offset_batt_v >> 8 & 0xff;
        dsp_tx_frame[frame_idx++] = (uchar)cal_gains.offset_batt_v;
        dsp_tx_frame[frame_idx++] = dsp_bms_raw[152];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[0];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[1];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[2];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[3];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[4];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[5];
        dsp_tx_frame[frame_idx++] = ((bms_mailbox_t *)dsp_bms_raw)->tx[6];
        dsp_bms_raw[152] = 0;
    }
}

/* Task 2 (priority 2), every 60 ticks: when the last frame has gone (flag 0x10 from the UART4
   transmit interrupt) and no firmware relay is running, builds and sends one 0x43 frame (layout
   in the file header) with the next settings page. fault_code_update runs first, so byte 2 has
   the current faults. */
void task_dsp_tx() {
    uchar i;

    task_tbl[TASK_DSP_TX].FlagsRdy |= EV_DSP_SENT;
    /* match: the low byte of FlagsRdy, loaded signed; (sbyte)OSTCBCur->FlagsRdy loads the
       halfword */
    dsp_tx_flags = *(sbyte *)&OSTCBCur->FlagsRdy;
    while (1) {
        if (dsp_flash_mode != 1 && dsp_flash_step < DSP_UPD_ENTER && (dsp_tx_flags & EV_DSP_SENT) != 0) {
            for (i = 0; i < DSP_FRAME_LEN; i++) {
                dsp_tx_frame[i] = 0;
            }
            fault_code_update();
            dsp_tx_frame[0] = DSP_FRAME_TX;
            dsp_tx_frame[1] = inv_run_mode;
            dsp_tx_frame[2] = fault_flags >> 4;
            dsp_tx_frame[3] = (uint)ct_power >> 24;
            dsp_tx_frame[4] = (uint)ct_power >> 16;
            dsp_tx_frame[5] = (uint)ct_power >> 8;
            dsp_tx_frame[6] = ct_power;
            dsp_build_page(7, dsp_tx_page);
            if (dsp_tx_page < 6) {
                dsp_tx_page++;
            } else {
                dsp_tx_page = 0;
            }
            dsp_tx_crc = crc16_modbus(dsp_tx_frame, DSP_FRAME_CRC);
            dsp_tx_frame[DSP_FRAME_CRC] = dsp_tx_crc / 256;
            dsp_tx_frame[DSP_FRAME_CRC + 1] = dsp_tx_crc % 256;
            g_20000268 = 0;
            uart_tx_start(3, dsp_tx_frame, DSP_FRAME_LEN);
            task_tbl[TASK_DSP_TX].FlagsRdy &= ~EV_DSP_SENT;
        }
        task_tbl[TASK_DSP_TX].count = 0;
        task_tbl[TASK_DSP_TX].period = 0x3c;
        dsp_tx_flags = os_flags_pend(0);
    }
}

/* Task 1 (priority 1). Three jobs:
   - the battery firmware relay (dsp_flash_mode 1): bms_fw_update_process every 100 ticks;
   - the DSP firmware update (dsp_flash_step > 0) and the ARM self-update flag: save the energy
     counters, set run mode 4, stop tasks 0, 4 and 5 (measure, monitor, schedule) and TIM3, and
     run dsp_fw_update_process every 10 ticks;
   - otherwise, on flag 8 (45 bytes of a 0x44 frame in), check the CRC and take run mode, charge
     status, faults (the DSP's bits with the ARM's own bits 6-11 kept), the warning word, then the
     page. The 51st bad frame in a row, or the 51st wake-up without a frame, sets the DSP link
     fault (0x80).

   The calibration (HR29 soc_force_adjust) is advanced here, on every good frame while HR29 is
   non-zero: WARN_BMS_NO_DISCHARGE sets CALIB_EMPTY; otherwise WARN_BMS_NO_CHARGE or WARN_BATT_V
   sets CALIB_FULL; CALIB_COMPLETE ends it (0). Each change is saved. In D452 the first two are bits
   3 and 2 of BMS HR20 and the third is its own battery over-voltage warning.

   The CRC is checked on every flag-8 wake-up over whatever is in dsp_rx_frame; dsp_rx_idx is
   then reset whether or not a whole frame came in. */
void task_dsp_rx() {

    uchar page_idx = 0;
    int fault_word = 0;

    dsp_rx_flags = *(sbyte *)&OSTCBCur->FlagsRdy;
    uart_rx_reset(3, DSP_FRAME_LEN);
    while (1) {
        if (dsp_flash_mode == 1) {
            bms_fw_update_process();
            task_tbl[TASK_DSP_RX].count = 0;
            task_tbl[TASK_DSP_RX].period = 0x64;
        } else {
            if (arm_update_state > ARM_UPD_NONE && (dsp_flash_step == DSP_UPD_NONE || dsp_flash_step == DSP_UPD_DONE)) {
                arm_fw_update_arm_bootflag();
            }
            if (dsp_flash_step > DSP_UPD_NONE) {
                if (inv_run_mode != RUN_UPDATE) {
                    eeprom_dirty = eeprom_dirty | EE_ENERGY;
                    save_req_pending = 1;
                    for (page_idx = 0; page_idx < 5; page_idx++) {
                        os_task_delay((uchar)os_task_dly_idx, 0x7d0, 0xa);
                        usb_read_msn_file();
                        if (eeprom_dirty == 0) {
                            break;
                        }
                    }
                }
                inv_run_mode = RUN_UPDATE;
            }
            if (inv_run_mode == RUN_UPDATE) {
                task_tbl[TASK_MEASURE].period = 0;
                task_tbl[TASK_MONITOR].period = 0;
                task_tbl[TASK_SCHEDULE].period = 0;
                TIM_ITConfig(TIM3_BASE, 1, 0);
                TIM_Cmd(TIM3_BASE, 0);
                dsp_fw_update_process();
                task_tbl[TASK_DSP_RX].FlagsRdy = task_tbl[TASK_DSP_RX].FlagsRdy & ~EV_DSP_FRAME;
                task_tbl[TASK_DSP_RX].count = 0;
                task_tbl[TASK_DSP_RX].period = 0xa;
            } else {
                if ((dsp_rx_flags & EV_DSP_FRAME) != 0) {
                    while (uart_rx_getc(3, &dsp_rx_byte) == 0) {
                        if (dsp_rx_idx == 0) {
                            if (dsp_rx_byte == DSP_FRAME_RX) {
                                dsp_rx_frame[0] = dsp_rx_byte;
                                dsp_rx_idx = dsp_rx_idx + 1;
                            }
                        } else if (dsp_rx_idx < DSP_FRAME_LEN) {
                            dsp_rx_frame[dsp_rx_idx] = dsp_rx_byte;
                            dsp_rx_idx = dsp_rx_idx + 1;
                        }
                    }
                    dsp_rx_crc = dsp_rx_frame[DSP_FRAME_CRC + 1] + dsp_rx_frame[DSP_FRAME_CRC] * 0x100;
                    if (crc16_modbus(&dsp_rx_frame[0], DSP_FRAME_CRC) == dsp_rx_crc) {
                        inv_run_mode = dsp_rx_frame[1];
                        charge_status = dsp_rx_frame[2];
                        fault_word =
                            (0xffff0000 & dsp_rx_frame[4] + dsp_rx_frame[3] * 0x100 << 0x10) +
                            (dsp_rx_frame[6] + dsp_rx_frame[5] * 0x100);
                        *(int *)&fault_flags = (fault_word & -4033) + (fault_flags & 0xfc0);
                        dsp_warning_word = dsp_rx_frame[8] + dsp_rx_frame[7] * 0x100;
                        fault_check_mode();
                        if (cfg_settings.soc_force_adjust > CALIB_OFF) {
                            if (dsp_warning_test(WARN_BMS_NO_DISCHARGE) != 0) {
                                cfg_settings.soc_force_adjust = cfg_settings.soc_force_adjust | CALIB_EMPTY;
                                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                                save_req_pending = 1;
                            } else {
                                if (dsp_warning_test(WARN_BMS_NO_CHARGE) != 0 || dsp_warning_test(WARN_BATT_V) != 0) {
                                    cfg_settings.soc_force_adjust =
                                        cfg_settings.soc_force_adjust | CALIB_FULL;
                                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                                    save_req_pending = 1;
                                }
                            }
                            if (cfg_settings.soc_force_adjust >= CALIB_COMPLETE) {
                                cfg_settings.soc_force_adjust = CALIB_OFF;
                                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                                save_req_pending = 1;
                            }
                        }
                        dsp_output_permitted = dsp_rx_frame[9];
                        peek_value = (short)(dsp_rx_frame[11] + dsp_rx_frame[10] * 0x100);
                        dsp_parse_page(0xc);
                        dsp_rx_crc_errs = 0;
                        if (dsp_rx_ok_count < 0xa) {
                            dsp_rx_ok_count = dsp_rx_ok_count + 1;
                        }
                    } else {
                        dsp_rx_crc_errs = dsp_rx_crc_errs + 1;
                        if (dsp_rx_crc_errs > 0x32) {
                            uart_rx_reset(3, DSP_FRAME_LEN);
                            dsp_rx_crc_errs = 0;
                            fault_set(FAULT_DSP_LINK);
                        }
                    }
                    dsp_rx_timeout = 0;
                    dsp_rx_idx = 0;
                } else {
                    dsp_rx_timeout = dsp_rx_timeout + 1;
                    if (dsp_rx_timeout > 0x32) {
                        uart_rx_reset(3, DSP_FRAME_LEN);
                        dsp_rx_timeout = 0;
                        fault_set(FAULT_DSP_LINK);
                        dsp_rx_idx = 0;
                    }
                }
                if (dsp_rx_ok_count >= 0xa && dsp_rx_pages_seen >= 0xf) {
                    dsp_link_settle_tick();
                }
                task_tbl[TASK_DSP_RX].FlagsRdy = task_tbl[TASK_DSP_RX].FlagsRdy & ~EV_DSP_FRAME;
                task_tbl[TASK_DSP_RX].count = 0;
                task_tbl[TASK_DSP_RX].period = 0xc8;
            }
        }
        dsp_rx_flags = os_flags_pend(0);
    }
}
