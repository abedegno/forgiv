// cflags: -Ooff
/* arm_link.c: The link to the ARM on SCI-A: 45-byte frames both ways, first byte 'D' to the ARM and 'C' from it,
   CRC16 in the last two bytes, high byte first. task5 sends one of six telemetry pages every 60 ms,
   task4 receives one of seven settings pages. The A451 source has the other side
   (a451/src/app/comm/dsp_link.c) and lists what each page holds. */
#include "globals.h"

// ebss-begin
unsigned int meter_ct_age = 0;
unsigned int last_ct_age = 0;
unsigned int last_soc_force_adjust = 0;
unsigned int bms_relay_part = 0;
unsigned int bms_relay_idx = 0;
unsigned int arm_settings_ready = 0;
unsigned int arm_rx_idle_cnt = 0;
unsigned int arm_last_crc = 0;
// ebss-end

/* The Modbus CRC-16 of len bytes, by table. The low byte of the result goes first on a Modbus line. */
unsigned int crc16(unsigned int *p, unsigned int len)
{
    unsigned int lo = 0xFF;
    unsigned int hi = 0xFF;
    unsigned int i;
    while (len--) {
        i = hi ^ *p++;
        hi = lo ^ auchCRCHi[i];
        lo = auchCRCLo[i];
    }
    return lo << 8 | hi;
}

/* Fills the frame from place off with telemetry page 0 to 5. dsp_link.c of A451 has the reader. */
void arm_tx_build(unsigned int off, unsigned int page)
{
    arm_tx_frame[off++] = arm_tx_page & 255;
    if (arm_tx_page == 0) {
        arm_tx_frame[off++] = 0;
        arm_tx_frame[off++] = (pv1_v & 0xFF00) >> 8;
        arm_tx_frame[off++] = pv1_v & 255;
        arm_tx_frame[off++] = (pv1_i & 0xFF00) >> 8;
        arm_tx_frame[off++] = pv1_i & 255;
        arm_tx_frame[off++] = (pv1_p >> 24) & 255;
        arm_tx_frame[off++] = (pv1_p >> 16) & 255;
        arm_tx_frame[off++] = (pv1_p >> 8) & 255;
        arm_tx_frame[off++] = pv1_p & 255;
        arm_tx_frame[off++] = (pv2_v & 0xFF00) >> 8;
        arm_tx_frame[off++] = pv2_v & 255;
        arm_tx_frame[off++] = (pv2_i & 0xFF00) >> 8;
        arm_tx_frame[off++] = pv2_i & 255;
        arm_tx_frame[off++] = (connect_countdown + 1) >> 9 & 255;
        arm_tx_frame[off++] = (connect_countdown + 1) >> 1 & 255;
        arm_tx_frame[off++] = grid_connected;
        arm_tx_frame[off++] = (load_percent & 0xFF00) >> 8;
        arm_tx_frame[off++] = load_percent & 255;
        arm_tx_frame[off++] = (p_active_arm & 0xFF00) >> 8;
        arm_tx_frame[off++] = p_active_arm & 255;
        arm_tx_frame[off++] = bms_soc;
        arm_tx_frame[off++] = (batt_v & 0xFF00) >> 8;
        arm_tx_frame[off++] = batt_v & 255;
        arm_tx_frame[off++] = (batt_i >> 8) & 255;
        arm_tx_frame[off++] = batt_i & 255;
        arm_tx_frame[off++] = (batt_p >> 8) & 255;
        arm_tx_frame[off++] = batt_p & 255;
        arm_tx_frame[off++] = (bms_temp_x10 >> 8) & 255;
        arm_tx_frame[off++] = bms_temp_x10 & 255;
    } else if (arm_tx_page == 1) {
        arm_tx_frame[off++] = (grid_i_rms & 0xFF00) >> 8;
        arm_tx_frame[off++] = grid_i_rms & 255;
        pf_word = 10000 - pf_x1000 * 10;
        arm_tx_frame[off++] = (pf_word >> 8) & 255;
        arm_tx_frame[off++] = pf_word & 255;
        arm_tx_frame[off++] = (grid_freq & 0xFF00) >> 8;
        arm_tx_frame[off++] = grid_freq & 255;
        arm_tx_frame[off++] = (grid_v_rms & 0xFF00) >> 8;
        arm_tx_frame[off++] = grid_v_rms & 255;
        arm_tx_frame[off++] = (int)(inverter_p >> 24) & 255;
        arm_tx_frame[off++] = (int)(inverter_p >> 16) & 255;
        arm_tx_frame[off++] = (int)(inverter_p >> 8) & 255;
        arm_tx_frame[off++] = inverter_p & 255;
        arm_tx_frame[off++] = (bus_v & 0xFF00) >> 8;
        arm_tx_frame[off++] = bus_v & 255;
        arm_tx_frame[off++] = (apparent_p >> 24) & 255;
        arm_tx_frame[off++] = (apparent_p >> 16) & 255;
        arm_tx_frame[off++] = (apparent_p >> 8) & 255;
        arm_tx_frame[off++] = apparent_p & 255;
        arm_tx_frame[off++] = 1;
        arm_tx_frame[off++] = 194;
        arm_tx_frame[off++] = ct_sign;
        arm_tx_frame[off++] = (hv_v & 0xFF00) >> 8;
        arm_tx_frame[off++] = hv_v & 255;
        arm_tx_frame[off++] = (eps_v_rms & 0xFF00) >> 8;
        arm_tx_frame[off++] = eps_v_rms & 255;
        arm_tx_frame[off++] = (eps_freq & 0xFF00) >> 8;
        arm_tx_frame[off++] = eps_freq & 255;
    } else if (arm_tx_page == 2) {
        arm_tx_frame[off++] = pv_input_mode;
        arm_tx_frame[off++] = (pv2_p >> 24) & 255;
        arm_tx_frame[off++] = (pv2_p >> 16) & 255;
        arm_tx_frame[off++] = (pv2_p >> 8) & 255;
        arm_tx_frame[off++] = pv2_p & 255;
        arm_tx_frame[off++] = (int)(rated_power >> 24) & 255;
        arm_tx_frame[off++] = (int)(rated_power >> 16) & 255;
        arm_tx_frame[off++] = (int)(rated_power >> 8) & 255;
        arm_tx_frame[off++] = rated_power & 255;
        if (battery_type == BATT_TYPE_LITHIUM && bms_full_poll != BMS_POLL_SHORT) {
            arm_tx_frame[off++] = (bms_capacity & 0xFF00) >> 8;
            arm_tx_frame[off++] = bms_capacity & 255;
        } else {
            arm_tx_frame[off++] = 0;
            arm_tx_frame[off++] = 0;
        }
        arm_tx_frame[off++] = (temp_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = temp_at_fault & 255;
        arm_tx_frame[off++] = (iso_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = iso_at_fault & 255;
        arm_tx_frame[off++] = batt_full;
        arm_tx_frame[off++] = (reactive_p >> 24) & 255;
        arm_tx_frame[off++] = (reactive_p >> 16) & 255;
        arm_tx_frame[off++] = (reactive_p >> 8) & 255;
        arm_tx_frame[off++] = reactive_p & 255;
        arm_tx_frame[off++] = (bms_hr0 & 0xFF00) >> 8;
        arm_tx_frame[off++] = bms_hr0 & 255;
        arm_tx_frame[off++] = (bms_fw_version & 0xFF00) >> 8;
        arm_tx_frame[off++] = bms_fw_version & 255;
    } else if (arm_tx_page == 3) {
        arm_tx_frame[off++] = (grid_freq_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = grid_freq_at_fault & 255;
        arm_tx_frame[off++] = (leak_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = leak_at_fault & 255;
        arm_tx_frame[off++] = (dci_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = dci_at_fault & 255;
        arm_tx_frame[off++] = (pv_v_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = pv_v_at_fault & 255;
        arm_tx_frame[off++] = (grid_v_at_fault & 0xFF00) >> 8;
        arm_tx_frame[off++] = grid_v_at_fault & 255;
        arm_tx_frame[off++] = (leak_rms >> 8) & 255;
        arm_tx_frame[off++] = leak_rms & 255;
        arm_tx_frame[off++] = fault_code & 255;
        arm_tx_frame[off++] = (unsigned int)((unsigned long)fabs((float)dci_mean) >> 8) & 255;
        arm_tx_frame[off++] = (unsigned int)(unsigned long)fabs((float)dci_mean) & 255;
        arm_tx_frame[off++] = (version & 0xFF00) >> 8;
        arm_tx_frame[off++] = version & 255;
        arm_tx_frame[off++] = batt_state_arm & 255;
        arm_tx_frame[off++] = dcdc_running & 255;
        arm_tx_frame[off++] = bms_serial[0] & 255;
        arm_tx_frame[off++] = bms_serial[1] & 255;
        arm_tx_frame[off++] = bms_serial[2] & 255;
        arm_tx_frame[off++] = bms_serial[3] & 255;
        arm_tx_frame[off++] = bms_serial[4] & 255;
        arm_tx_frame[off++] = bms_serial[5] & 255;
        arm_tx_frame[off++] = bms_serial[6] & 255;
        arm_tx_frame[off++] = bms_serial[7] & 255;
        arm_tx_frame[off++] = bms_serial[8] & 255;
        arm_tx_frame[off++] = bms_serial[9] & 255;
    } else if (arm_tx_page == 4) {
        if (auto_test_result == AT_FINISHED) {
            auto_test_state = AT_OFF;
        }
        if (auto_test_result == AT_NOT_TESTED || auto_test_result == AT_FAILED) {
            auto_test_state = AT_OFF;
        }
        arm_tx_frame[off++] = auto_test_state & 255;
        arm_tx_frame[off++] = auto_test_item & 255;
        arm_tx_frame[off++] = (auto_test_time & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_time & 255;
        arm_tx_frame[off++] = (auto_test_limit & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_limit & 255;
        arm_tx_frame[off++] = (auto_test_trip_ms & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_trip_ms & 255;
        arm_tx_frame[off++] = auto_test_result & 255;
        arm_tx_frame[off++] = (auto_test_set_limit & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_set_limit & 255;
        arm_tx_frame[off++] = (auto_test_trip_val & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_trip_val & 255;
        arm_tx_frame[off++] = (auto_test_set_time & 0xFF00) >> 8;
        arm_tx_frame[off++] = auto_test_set_time & 255;
        if (bms_update_request == 1) {
            arm_tx_frame[off++] = bms_update_request;
            bms_update_active = 1;
        } else {
            bms_update_active = 0;
            arm_tx_frame[off++] = 0;
        }
        arm_tx_frame[off++] = (bms_present & 0xFF00) >> 8;
        arm_tx_frame[off++] = bms_present & 255;
    } else if (arm_tx_page == 5) {
        arm_tx_frame[off++] = bms_relay.reply_ready;
        if (bms_relay.reply_ready == 1) {
            arm_tx_frame[off++] = bms_relay_part;
            if (bms_relay_part <= 4) {
                bms_relay_idx = 0;
                while (bms_relay_idx <= 19) {
                    arm_tx_frame[off++] = bms_relay.buf[bms_relay_idx + bms_relay_part * 20];
                    bms_relay_idx++;
                }
                bms_relay_part++;
                if (bms_relay_part > 4) {
                    bms_relay_part = 0;
                    bms_relay.reply_ready = 0;
                }
            }
        }
    }
}

/* Ratings by model_code: 36, 46 and 50 are 3.6, 4.6 and 5 kW, any other gets 3.6 kW. Bus limit
   580.0 V, PV current 11.00 A. Then puts the state back to that of a start. Called once, when all
   settings pages are in. The other modulation mode gets ratings of 1; nothing selects it. */
void model_limits_set(void)
{
    if (modulation_mode == 0) {
        ct_sign = 1;
        switch (model_code) {
        case 36:
            bus_v_limit = 5800;
            bus_v_derate_start = 5500;
            pv_i_max = 1100;
            rated_i = 1714;
            rated_power = 36000;
            rated_power_b = 36000;
            var_A7E4 = 0;
            break;
        case 46:
            bus_v_limit = 5800;
            bus_v_derate_start = 5500;
            pv_i_max = 1100;
            rated_i = 2190;
            rated_power = 46000;
            rated_power_b = 46000;
            var_A7E4 = 0;
            break;
        case 50:
            bus_v_limit = 5800;
            bus_v_derate_start = 5500;
            pv_i_max = 1100;
            rated_i = 2381;
            rated_power = 50000;
            rated_power_b = 50000;
            var_A7E4 = 0;
            break;
        default:
            bus_v_limit = 5800;
            bus_v_derate_start = 5500;
            pv_i_max = 1100;
            rated_i = 1714;
            rated_power = 36000;
            rated_power_b = 36000;
            var_A7E4 = 0;
            break;
        }
    } else {
        bus_v_limit = 5000;
        bus_v_derate_start = 4500;
        pv_i_max = 1;
        rated_i = 1;
        rated_power = 1;
        rated_power_b = 1;
        var_A7E4 = 1;
    }
    pv_v_min = 1200;
    pv_v_off = 1000;
    connect_restart();
    fault_word = 0;
    batt_warning = 0;
    set_run_mode(RUN_WAIT);
    set_batt_mode(BATT_IDLE);
    batt_vars_clear();
    grid_v_hyst = 20;
    grid_f_hyst = 0;
    if (grid_code == GRID_CODE_ITALY) {
        reconnect_ramp = RAMP_ON;
    } else {
        reconnect_ramp = RAMP_NONE;
    }
}

/* Takes one settings page out of the frame; off is the place of its number, 0 to 6. Pages 0 to 6 as
   in dsp_link.c of A451. Changes on the way: a forced charge or discharge counts only on grid; the
   start and restart delays are doubled, to units of 0.5 s; unused_mode_byte is always 1; with
   soc_force_adjust the charge voltage is 5 % higher and the low limit 86 %. */
void arm_rx_parse(unsigned int off)
{
    unsigned int relay_flag;
    relay_flag = 0;
    if (arm_rx_frame[off] == 0) {
        off++;
        grid_code = arm_rx_frame[off];
        off++;
        model_code = arm_rx_frame[off];
        off++;
        start_delay = ((arm_rx_frame[off] << 8) + arm_rx_frame[off + 1]) << 1;
        off += 2;
        pv_start_v = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr125 = arm_rx_frame[off];
        off++;
        module_h = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        active_rate = arm_rx_frame[off];
        off++;
        reactive_rate = arm_rx_frame[off];
        off++;
        pf_setting = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        phase_power_limit = arm_rx_frame[off];
        off++;
        charge_active = arm_rx_frame[off];
        off++;
        discharge_active = arm_rx_frame[off];
        off++;
        if (grid_connected == 0) {
            charge_active = 0;
            discharge_active = 0;
        }
        batt_power_mode = arm_rx_frame[off];
        off++;
        inverter_on = arm_rx_frame[off];
        off++;
        unused_mode_byte = arm_rx_frame[off];
        unused_mode_byte = 1;
        off++;
        hr122 = arm_rx_frame[off];
        pf_mode = hr122;
        off++;
        pv_bus_mode = arm_rx_frame[off];
        off++;
        restart_delay = ((arm_rx_frame[off] << 8) + arm_rx_frame[off + 1]) << 1;
        off += 2;
        hr126 = arm_rx_frame[off];
        off++;
        user_code = arm_rx_frame[off];
        off++;
        off++;
        battery_type = arm_rx_frame[off];
        off++;
        batt_capacity = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        if (battery_type == BATT_TYPE_LITHIUM && bms_full_poll != BMS_POLL_SHORT && bms_good_cnt >= 5) {
            batt_capacity = bms_capacity;
        }
        charger_temp = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        heatsink_temp = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        batt_temp = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        arm_pages_seen |= ARM_PAGE0_SEEN;
    } else if (arm_rx_frame[off] == 1) {
        off++;
        eps_p_arm = ((unsigned long)((arm_rx_frame[off] << 8) + arm_rx_frame[off + 1]) << 16 & 0xFFFF0000) + ((arm_rx_frame[off + 2] << 8) + arm_rx_frame[off + 3]);
        off += 4;
        batt_low_v_limit = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        batt_high_v_limit = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        batt_high_v_96pct = (unsigned long)batt_high_v_limit * 96 / 100;
        off += 2;
        batt_high_v_set = batt_high_v_limit;
        if (soc_force_adjust != 0) {
            batt_high_v_limit = (unsigned long)batt_high_v_limit * 105 / 100;
            batt_low_v_limit = (unsigned long)batt_low_v_limit * 86 / 100;
        }
        v_high_in = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_low_in = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_high_in = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_low_in = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_high_out = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_low_out = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_high_out = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_low_out = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_high_c = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_low_c = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_high_in_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_low_in_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_high_in_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        if (auto_test_state == AT_OFF) {
            auto_test_state = arm_rx_frame[off];
            off++;
        } else {
            off++;
        }
        arm_pages_seen |= ARM_PAGE1_SEEN;
    } else if (arm_rx_frame[off] == 2) {
        off++;
        f_low_in_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_high_out_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        v_low_out_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_high_out_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_low_out_time = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_high_c = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        f_low_c = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cfg_changed_flags = arm_rx_frame[off];
        off++;
        grid_code_byte_a = arm_rx_frame[off];
        off++;
        hr128 = arm_rx_frame[off];
        off++;
        hr123 = arm_rx_frame[off];
        off++;
        v10min_limit = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr121 = arm_rx_frame[off];
        off++;
        hr143 = arm_rx_frame[off];
        off++;
        hr142 = arm_rx_frame[off];
        off++;
        hr144 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr145 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        grid_port_max_power = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        enable_60hz = arm_rx_frame[off];
        off++;
        soc_force_adjust = arm_rx_frame[off];
        if (battery_type == BATT_TYPE_LEAD) {
            soc_force_adjust = 0;
        }
        if (soc_force_adjust != 0 && last_soc_force_adjust == 0) {
            batt_vars_clear();
        }
        last_soc_force_adjust = soc_force_adjust;
        off++;
        meter_ct_age = arm_rx_frame[off];
        off++;
        arm_pages_seen |= ARM_PAGE2_SEEN;
    } else if (arm_rx_frame[off] == 3) {
        off++;
        hr130 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr131 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr132 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr133 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr134 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr135 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr136 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr137 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr138 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr139 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr140 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        hr141 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        grid_code_byte_b = arm_rx_frame[off];
        off++;
        off += 2;
        peek_addr = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        if (peek_addr < 0x8000) {
            peek_addr = 0x8000;
        } else if (peek_addr > 0xC000) {
            peek_addr = 0xC000;
        }
        meter_ct_age = arm_rx_frame[off];
        off++;
        hr178 = arm_rx_frame[off];
        off++;
        arm_pages_seen |= ARM_PAGE3_SEEN;
    } else if (arm_rx_frame[off] == 4) {
        off++;
        meter_ct_age = arm_rx_frame[off];
        off++;
        hr124 = arm_rx_frame[off];
        off++;
        reserved_page4_word = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        dci_limit = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        dci_limit_b = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        batt_cal_request = arm_rx_frame[off];
        off++;
        bms_full_poll = arm_rx_frame[off];
        off++;
        hr176 = arm_rx_frame[off];
        off++;
        charge_limit = arm_rx_frame[off];
        off++;
        discharge_limit = arm_rx_frame[off];
        off++;
        soc_min = arm_rx_frame[off];
        off++;
        hr115 = arm_rx_frame[off];
        off++;
        pv_power_override = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        ups.enable = arm_rx_frame[off];
        off++;
        bms_update_pending = arm_rx_frame[off];
        off++;
        hr200_request = arm_rx_frame[off];
        off++;
        meter_link_state = arm_rx_frame[off];
        off++;
        page4_byte22 = arm_rx_frame[off];
        off++;
        arm_pages_seen |= ARM_PAGE4_SEEN;
    } else if (arm_rx_frame[off] == 5) {
        off++;
        cal_gain0 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset0 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain1 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset1 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain2 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset2 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain3 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset3 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain4 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset4 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain5 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset5 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        meter_ct_age = arm_rx_frame[off];
        off++;
        hr201_request = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        arm_pages_seen |= ARM_PAGE5_SEEN;
    } else if (arm_rx_frame[off] == 6) {
        off++;
        cal_gain6 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset6 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain7 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset7 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_gain8 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        cal_offset8 = (arm_rx_frame[off] << 8) + arm_rx_frame[off + 1];
        off += 2;
        relay_flag = arm_rx_frame[off];
        off++;
        if (relay_flag == 1) {
            bms_relay.request = 1;
            bms_relay.dev = arm_rx_frame[off];
            off++;
            bms_relay.func = arm_rx_frame[off];
            off++;
            bms_relay.start_h = arm_rx_frame[off];
            off++;
            bms_relay.start_l = arm_rx_frame[off];
            off++;
            bms_relay.count_h = arm_rx_frame[off];
            off++;
            bms_relay.count_l = arm_rx_frame[off];
            off++;
        }
        arm_pages_seen |= ARM_PAGE6_SEEN;
    }
}

/* Every 60 ms: sends the next telemetry page, 0 to 5 in turn, with the state and the faults in
   front. */
void task5(void)
{
    unsigned int events;
    unsigned int crc;
    unsigned int i;
    unsigned int warning;
    warning = 0;
    for (;;) {
        events = os_wait(0);
        if (bms_update_active == 1) {
            os_tcb[5].count = 0;
            os_tcb[5].period = 60;
        } else {
            for (i = 0; i < ARM_FRAME_LEN; i++) {
                arm_tx_frame[i] = 0;
            }
            if (SciaRegs.SCIHBAUD != 2) {
                arm_tx_frame[0] = ARM_FRAME_TO_ARM;
                arm_tx_frame[1] = run_mode;
                arm_tx_frame[2] = batt_mode;
                arm_tx_frame[3] = (fault_word >> 24) & 255;
                arm_tx_frame[4] = (fault_word >> 16) & 255;
                arm_tx_frame[5] = (fault_word >> 8) & 255;
                arm_tx_frame[6] = fault_word & 255;
                warning = (batt_warning & 255) | (bms_alarm << 8);
                arm_tx_frame[7] = (warning >> 8) & 255;
                arm_tx_frame[8] = warning & 255;
                arm_tx_frame[9] = output_permitted;
                peek_value = *(int *)peek_addr;
                arm_tx_frame[10] = (peek_value >> 8) & 255;
                arm_tx_frame[11] = peek_value & 255;
                arm_tx_build(12, arm_tx_page);
                arm_tx_page++;
                if (arm_tx_page > ARM_TX_LAST_PAGE) {
                    if (auto_test_state == AT_OFF) {
                        arm_tx_page = 0;
                    } else if (arm_tx_page > ARM_TX_LAST_PAGE) {
                        arm_tx_page = 0;
                    }
                }
                crc = crc16(arm_tx_frame, ARM_FRAME_CRC);
                arm_tx_frame[ARM_FRAME_CRC] = crc >> 8;
                arm_tx_frame[44] = crc & 255;
                arm_tx_idx = 0;
                SciaRegs.SCICTL2.bit.TXINTENA = 1;
                SciaRegs.SCITXBUF = arm_tx_frame[arm_tx_idx];
                arm_tx_idx++;
            }
            os_tcb[5].count = 0;
            os_tcb[5].period = 60;
        }
    }
}

/* Runs for each frame from the ARM (EVM_ARM_FRAME), and every 200 ms without one. A good frame that
   differs from the last brings the ARM's fault bits, the meter power and one settings page; byte 1
   equal to RUN_UPDATE starts the firmware update. FAULT_ARM_LINK comes after 53 passes without a
   frame, about 11 s (153 passes from the start), and goes after 6 good frames. match: "empty" is
   only set. */
void task4(void)
{
    unsigned int events;
    unsigned int empty;
    unsigned int c;
    unsigned int crc;
    unsigned int good;
    good = 0;
    ring_reset(0, ARM_FRAME_LEN);
    for (;;) {
        events = os_wait(0);
        if (bms_update_active == 1) {
            fault_clear(FAULT_ARM_LINK);
        } else {
            if ((events & EVM_ARM_FRAME)) {
                while ((empty = ring_read(0, &c)) == 0) {
                    if (arm_rx_idx == 0) {
                        if (c == ARM_FRAME_FROM_ARM) {
                            arm_rx_frame[0] = c;
                            if (arm_rx_idx < 200) {
                                arm_rx_idx++;
                            } else {
                                arm_rx_idx = 0;
                            }
                        }
                    } else if (arm_rx_idx < ARM_FRAME_LEN) {
                        arm_rx_frame[arm_rx_idx] = c;
                        arm_rx_idx++;
                    }
                }
                crc = (arm_rx_frame[ARM_FRAME_CRC] << 8) + arm_rx_frame[44];
                if (crc == (long)crc16(arm_rx_frame, ARM_FRAME_CRC)) {
                    if (arm_last_crc != (long)crc) {
                        arm_last_crc = crc;
                        if (arm_rx_frame[1] == RUN_UPDATE) {
                            enter_update();
                        }
                        fault_word = (fault_word & FAULT_DSP_BITS) + (arm_rx_frame[2] << 4);
                        if (fault_any() != 0) {
                            set_run_mode(RUN_FAULT);
                            if (warning_any() == 0) {
                                set_batt_mode(BATT_IDLE);
                            }
                        }
                        ct_power = ((unsigned long)((arm_rx_frame[3] << 8) + arm_rx_frame[4]) << 16 & 0xFFFF0000) + ((arm_rx_frame[5] << 8) + arm_rx_frame[6]);
                        if (meter_link_state == 1 && hr178 == 1) {
                            set_run_mode(RUN_WAIT);
                            set_batt_mode(BATT_IDLE);
                        }
                        if (batt_power_mode == 1 && grid_connected == 1 && run_mode == RUN_ON) {
                            if (last_ct_age != (long)meter_ct_age) {
                                ct_step_mode1 = CT_STEP_NEW;
                            }
                        } else {
                            ct_step_mode1 = CT_STEP_OFF;
                        }
                        if (grid_connected == 1 && run_mode == RUN_ON) {
                            if (last_ct_age != (long)meter_ct_age) {
                                ct_step_export = CT_STEP_NEW;
                            }
                        } else {
                            ct_step_export = CT_STEP_OFF;
                        }
                        if (grid_connected == 1 && run_mode == RUN_ON && batt_power_mode == 0) {
                            if (last_ct_age != (long)meter_ct_age) {
                                ct_step_mode0 = CT_STEP_NEW;
                            }
                        } else {
                            ct_step_mode0 = CT_STEP_OFF;
                        }
                        last_ct_age = meter_ct_age;
                        arm_rx_parse(7);
                        if (arm_settings_ready == 0 && arm_pages_seen == ARM_PAGES_ALL) {
                            model_limits_set();
                            arm_settings_ready = 1;
                        }
                    } else {
                        ring_reset(0, ARM_FRAME_LEN);
                    }
                    arm_rx_idle_cnt = 100;
                    if (fault_test(FAULT_ARM_LINK) != 0) {
                        good++;
                        if (good > 5) {
                            good = 0;
                            fault_clear(FAULT_ARM_LINK);
                        }
                    }
                }
                arm_rx_idx = 0;
            } else {
                arm_rx_idle_cnt++;
                if (arm_rx_idle_cnt > 152) {
                    arm_rx_idle_cnt = 100;
                    ring_reset(0, ARM_FRAME_LEN);
                    fault_set(FAULT_ARM_LINK);
                    arm_rx_idx = 0;
                }
            }
            os_tcb[4].events &= 65527;
            os_tcb[4].count = 0;
            os_tcb[4].period = 200;
        }
    }
}
