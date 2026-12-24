/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: protocol_crc16 0x08024140, protocol_initialize 0x0802416A, pack_send_request 0x0802416C, pack_update_peers_ready 0x080241AA, pack_poll_peers 0x0802459E, pack_handle_register_write 0x080246E2, pack_reply_register_read 0x080247C2, pack_dispatch_frame 0x08024E10, pack_send_pending_settings 0x08024F1A, pack_store_register_reply 0x080241EC, pack_protocol_task 0x08025148, inverter_reply_register_write 0x080255FE, inverter_reply_input_registers 0x08025652, inverter_reply_register_read 0x0802573A, inverter_dispatch_frame 0x080257D4, inverter_reply_read_error 0x080258C0, pack_update_summary 0x0802594C, pack_balance_and_control 0x08025D3E, polled_peer 0x20000053, usb_active_class 0x20000055, model_code 0x20000084, precharge_failed 0x20000069, capacity_operating_status 0x200000A9, cycle_count 0x200000AA, soc_voltage_hold 0x200000A5, peer_restart_request 0x200000FE, measurement_maximum_cell_voltage 0x20000126, measurement_minimum_cell_voltage 0x20000128, measurement_pack_voltage 0x2000012A, auxiliary_voltage_reading 0x20000138, measurement_maximum_temperature 0x2000013E, measurement_minimum_temperature 0x20000140, charge_current_limit 0x20000144, discharge_current_limit 0x20000148, lower_voltage_current_hold 0x2000014E, upper_voltage_current_hold 0x2000014F, measurement_current 0x2000015C, measurement_cell_count 0x20000190, pack_address 0x20000191, full_capacity 0x20000194, remaining_capacity 0x2000019C, measurement_rated_capacity 0x200001B4, primary_soc 0x200001B6, displayed_soc 0x200001B7, protection_flag_bytes 0x200003A8, limit_flag_bytes 0x20000388, reply_suppressed 0x2000062C, master_rx_frame 0x20000C3A, master_tx_frame 0x20000D67, compensated_cell_voltages 0x20001568, temperature_readings 0x200015C8, reply_is_error 0x2000062D, peer_reply_length 0x2000062E, reverse_auxiliary_voltage 0x2000062F, request_length 0x20000630, poll_rx_byte 0x20000631, poll_slot 0x20000632, poll_round 0x20000633, master_rx_byte 0x20000634, protocol_idle_ticks 0x20000635, next_peer 0x20000636, poll_reply_ticks 0x20000637, poll_cycle 0x20000638, lockout_write_count 0x20000639, unflagged_pack_count 0x2000063A, last_connected_pack 0x2000063B, balance_request 0x2000063C, reconnect_stage 0x2000063D, balance_active 0x2000063E, settings_request_length 0x2000063F, settings_peer 0x20000640, request_crc 0x20000642, poll_start_ticks 0x20000644, poll_send_ticks 0x20000646, poll_interval_ticks 0x20000648, register_reply_crc 0x2000064A, peer_request_crc 0x2000064C, inverter_request_crc 0x2000064E, soc_slew_active 0x20000650, soc_slew_ticks 0x20000652, last_system_soc 0x20000654, balance_hold_ticks 0x20000656, balance_stop_ticks 0x20000658, balance_start_ticks 0x2000065A, output_settle_ticks 0x2000065C, reconnect_wait_ticks 0x2000065E, settings_request_crc 0x20000660, rated_capacity_sum 0x20000664, mean_soc 0x20000668, absent_peer_clear_ticks 0x2000066C, high_voltage_peer_ticks 0x20000670, protocol_timers 0x20000C20, protocol_clear 0x20003C8C, register_reply_data 0x20003D0E, protocol_stats 0x20003D90, protocol_flags 0x20003DF0, protocol_pack 0x20003DFC, protocol_pending 0x2000421D, protocol_out 0x2000453B, protocol_reply 0x200045D2, crc16_tbl_hi 0x0803B5C8, crc16_tbl_lo 0x0803B6C8, all_peers_ready 0x200000B4, master_rx_state 0x20000112, master_frame_length 0x20000114, date_setting 0x200006F0, capacity_voltage_hold_active 0x200000A2, settings_initialized 0x200000DB, all_packs_undervoltage 0x200000DE, all_packs_overvoltage 0x200000DF, staged_reconnect_request 0x200000E0, master_silence_ticks 0x200000E2, update_comm_hold 0x200000E4, update_mode 0x200000E7, pack_address_read 0x200000F8, model_current_class 0x20000102, inverter_reply_length 0x20000116, peer_mode_one_summary 0x20000150, peer_mode_two_summary 0x20000151, system_rated_capacity 0x200001AC, system_soc 0x200001B2, os_task_dly_idx 0x2000078A, inverter_reply_frame 0x20000DFE, task_tbl 0x2000AB5C, pb5_output_state 0x20000063, task_heartbeat_ticks 0x20000C2C, reply_enable_ticks 0x200000F6, coordination_reply_enable 0x200000E6, pc8_output_state 0x20000060, pa15_output_state 0x20000062, pb3_output_state 0x20000061, own_scaled_soc 0x200001B0, peer_auxiliary_state_present 0x2000014D, output_enable_delay 0x200000DC, balance_mode 0x200000B9, peer_hold_flags 0x20000109 */
/* I follow register-function decoding, pack requests and inverter replies here.
   This unit owns the CRC tables and seven packed peer records.
   Measurement shares the packed record layout and keeps its six-record extern view.
   match: I keep the CRC body with its callers because that affects saved-register code.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/bms_measurements.h"
#include "../../include/bms_protocol.h"
#include "../../include/bms_byte_order.h"
#include <string.h>
typedef __packed struct {
    uchar b0 : 1;
    uchar b1 : 1;
    uchar b2 : 1;
    uchar b3 : 1;
    uchar b4 : 1;
    uchar b5 : 1;
    uchar b6 : 1;
    uchar b7 : 1;
} ProtocolByteBits;
/* The control flags pack 0 sends to a pack in register 1.
   name: from what the sender and the receiver do with each bit. */
typedef __packed struct {
    ushort connect : 1;
    ushort connect_discharging : 1;
    ushort reserved_2 : 1;
    ushort write_pending : 1;
    ushort disconnect : 1;
    ushort disconnect_second : 1;
    ushort write_sent : 1;
    ushort lowest_voltage : 1;
    ushort start_precharge : 1;
    ushort held : 1;
    ushort charge_hold : 1;
    ushort reserved_11 : 1;
    ushort reserved_12 : 1;
    ushort reserved_13 : 1;
    ushort reserved_14 : 1;
    ushort reserved_15 : 1;
} ProtocolWordBits;
typedef __packed struct {
    ProtocolByteBits low, high;
} ProtocolWordBytes;
typedef __packed union {
    ushort value;
    ProtocolWordBits bits;
    ProtocolWordBytes bytes;
} ProtocolFlagWord;
typedef __packed struct {
    ProtocolFlagWord word;
} ProtocolFlag;

typedef struct {
    ushort ready, pending, error;
    uchar reserved[10];
} ProtocolStat;
typedef __packed struct {
    uint flags;
    uint spare;
    ushort rated_capacity, full_capacity, remaining_capacity, cell_count;
    uchar pad[98];
} ProtocolParams;
/* 4009 inserts three poll bytes after byte 4 and one after byte 13, adds two poll
   halfwords after the first halfword and a balance hold counter, and drops the UART word.
   4011 adds a byte after byte 12 (balance_request) and two halfwords after the hold counter. */
uchar reply_suppressed = 0;
uchar reply_is_error = 0;
uchar peer_reply_length = 0;
uchar reverse_auxiliary_voltage = 0;
uchar request_length = 8;
uchar poll_rx_byte = 0;
uchar poll_slot = 0;
uchar poll_round = 0;
uchar master_rx_byte = 0;
uchar protocol_idle_ticks = 0;
uchar next_peer = 1;
uchar poll_reply_ticks = 0;
uchar poll_cycle = 0;
uchar lockout_write_count = 0;
uchar unflagged_pack_count = 0;
uchar last_connected_pack = 0;
uchar balance_request = 0; /* 4011 */
uchar reconnect_stage = 0;
uchar balance_active = 0;
uchar settings_request_length = 8;
uchar settings_peer = 1;
ushort request_crc = 0;
ushort poll_start_ticks = 0;
ushort poll_send_ticks = 0;
ushort poll_interval_ticks = 0;
ushort register_reply_crc = 0;
ushort peer_request_crc = 0;
ushort inverter_request_crc = 0;
ushort soc_slew_active = 0;
ushort soc_slew_ticks = 0;
ushort last_system_soc = 0;
ushort balance_hold_ticks = 0;
ushort balance_stop_ticks = 0; /* 4011 */
ushort balance_start_ticks = 0; /* 4011 */
ushort output_settle_ticks = 0;
ushort reconnect_wait_ticks = 0;
ushort settings_request_crc = 0;
uint rated_capacity_sum = 0;
uint mean_soc = 0;
uint absent_peer_clear_ticks = 0;
ushort high_voltage_peer_ticks[6] = {2000, 2000, 2000, 2000, 2000, 2000};

#include "../../include/stdperiph_types.h"
#undef CONCAT11
#define CONCAT11(a, b) ((b) | (a) << 8)
/* 4009 keeps the per-peer timers outside this unit. */
extern ushort protocol_timers[6];
uchar protocol_clear[130];
uchar register_reply_data[130];
ProtocolStat protocol_stats[6];
ProtocolFlag protocol_flags[6];
#include "../../include/bms_peer_types.h"
/* 4009 keeps the protection and limit flag bytes in two arrays in the measurement unit. */
extern volatile uchar protection_flag_bytes[], limit_flag_bytes[];
BmsPeerRecord protocol_pack[7];

ProtocolParams protocol_pending[7];
uchar protocol_out[151];
uchar protocol_reply[152];
void serial_send(int, undefined4, undefined2);
void board_set_pa8(int);
int __aeabi_f2iz(float);
uint __aeabi_f2uiz(float);
ushort os_task_delay(int, undefined2, undefined2);

const uchar crc16_tbl_hi[256] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
};
const uchar crc16_tbl_lo[256] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
    0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
    0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10,
    0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C,
    0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
    0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
    0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
    0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
    0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40,
};

/* Modbus CRC-16 of length bytes. Callers send it low byte first in some frames and high byte
   first in others. */
ushort protocol_crc16(byte *data, ushort length) {
    uint table_idx, crc_hi;
    uchar crc_lo;
    crc_hi = 0xff;
    crc_lo = 0xff;
    while (length--) {
        table_idx = *data++ ^ crc_lo;
        crc_lo = crc16_tbl_hi[table_idx] ^ crc_hi;
        crc_hi = crc16_tbl_lo[table_idx];
    }
    return crc_lo | crc_hi << 8;
}

/* Empty in this build. */
void protocol_initialize(void) {

    return;
}

extern uchar master_tx_frame[];

/* Sends an 8-byte Modbus request to another pack on serial port 0. PA8 is raised first; the
   tick interrupt drops it after the last byte. The CRC goes high byte first. */
void pack_send_request(int peer_address, int function_code, int register_address,
                       int value_or_count) {
    int v1;
    uchar v2;
    int v4;
    int v5;
    ushort crc;
    v5 = &reply_suppressed;
    v4 = 8;
    request_length = v4;
    v4 = &master_tx_frame[0];
    *(uchar *)v4 = peer_address;
    *(uchar *)(v4 + 1) = function_code;
    *(uchar *)(v4 + 2) = (uint)register_address >> 8;
    *(uchar *)(v4 + 3) = register_address;
    *(uchar *)(v4 + 4) = (uint)value_or_count >> 8;
    *(uchar *)(v4 + 5) = value_or_count;
    crc = request_crc = protocol_crc16(v4, 6);
    *(uchar *)(v4 + 6) = crc >> 8;
    *(uchar *)(v4 + 7) = crc;
    board_set_pa8(1);
    v2 = request_length;
    v1 = v4;
    serial_send((0), v1, v2);
}

extern uchar all_peers_ready;
/* Sets all_peers_ready when at least one pack has replied and every pack that replied reports
   its input pin as 1. */
void pack_update_peers_ready(void) {
    uchar seen = 0;
    uchar held = 0;
    uchar i = 0;
    do {
        if (protocol_pack[i].reply_seen == 1) {
            seen++;
            if (protocol_pack[i].pin_state == 1)
                held++;
        }
        i = i + 1;
    } while (i < 6);
    if (seen == held && seen != 0) {
        all_peers_ready = 1;
        return;
    }
    all_peers_ready = 0;
}

extern uchar polled_peer;
#define protocol_pack_value (*(ushort *)(((uchar *)protocol_pack) + 0))

/* Checks the CRC of a register reply and unpacks it into the record of the pack that sent it.
   The address is limited to 1 to 6 before it is used as an index. */
void pack_store_register_reply(byte *frame, ushort data_length) {
    uint work_value;

    work_value = protocol_crc16(frame, data_length);
    register_reply_crc = (undefined2)work_value;
    if ((work_value & 0xff) == frame[data_length] && frame[data_length + 1] == work_value >> 8) {
        { unsigned int z; z = (unsigned int)(work_value == 0); }
        if ((uint)(frame[1] - BMS_MODBUS_READ_HOLDING_REGISTERS) <= 1) {
            *(undefined2 *)(&(*(uchar *)(protocol_stats)) + (uint)polled_peer * 0x10) = 1;
            if (*frame >= 6) {
                *frame = 6;
            }
            if (*frame <= 1) {
                *frame = 1;
            }
            protocol_pack[*frame].reply_seen = 1;
            work_value = 0;
            do {
                protocol_pack[*frame].identification[work_value] = frame[work_value + 4];
                work_value = work_value + 1 & 0xff;
            } while (work_value < 0x15);
            protocol_pack[*frame].pin_state = frame[0x19];
            protocol_pack[*frame].temperature_0 = BMS_READ_BE16(frame, 0x1a);
            protocol_pack[*frame].temperature_1 = BMS_READ_BE16(frame, 0x1c);
            protocol_pack[*frame].temperature_2 = BMS_READ_BE16(frame, 0x1e);
            protocol_pack[*frame].mosfet_temperature = BMS_READ_BE16(frame, 0x20);
            protocol_pack[*frame].ambient_temperature = BMS_READ_BE16(frame, 0x22);
            protocol_pack[*frame].usb_class = frame[0x24];
            protocol_pack[*frame].voltage_hold_mode = frame[0x25];
            protocol_pack[*frame].output_phase_toggle = frame[0x26];
            protocol_pack[*frame].soc_voltage_hold = frame[0x27];
            protocol_pack[*frame].charge_current_limit = BMS_READ_BE16(frame, 0x28);
            protocol_pack[*frame].discharge_current_limit = BMS_READ_BE16(frame, 0x2a);
            protocol_pack[*frame].participation_state = frame[0x2c];
            protocol_pack[*frame].soc_primary = frame[0x2d];
            protocol_pack[*frame].cell_count = frame[0x2e];
            protocol_pack[*frame].cycle_count = BMS_READ_BE16(frame, 0x2f);
            protocol_pack[*frame].auxiliary_voltage = BMS_READ_BE32(frame, 0x31);
            protocol_pack[*frame].pack_voltage = BMS_READ_BE16(frame, 0x35);
            protocol_pack[*frame].pack_current = BMS_READ_BE32(frame, 0x37);
            protocol_pack[*frame].full_capacity = BMS_READ_BE32(frame, 0x3b);
            protocol_pack[*frame].rated_capacity = BMS_READ_BE32(frame, 0x3f);
            protocol_pack[*frame].remaining_capacity = BMS_READ_BE32(frame, 0x43);
            protocol_pack[*frame].soc_secondary = frame[0x47];
            protocol_pack[*frame].voltage_current_protection_flags = frame[0x48];
            protocol_pack[*frame].temperature_protection_flags = frame[0x49];
            protocol_pack[*frame].output_status_flags = frame[0x4a];
            protocol_pack[*frame].current_direction_latch_flags = frame[0x4b];
            protocol_pack[*frame].hardware_fault_flags = frame[0x4c];
            protocol_pack[*frame].protection_inhibit_flags = frame[0x4d];
            protocol_pack[*frame].capacity_latch_flags = frame[0x4e];
            protocol_pack[*frame].voltage_current_limit_flags = frame[0x4f];
            protocol_pack[*frame].temperature_limit_flags = frame[0x50];
            protocol_pack[*frame].firmware_version = BMS_READ_BE16(frame, 0x51);
            work_value = 0;
            do {
                protocol_pack[*frame].cell_voltages[work_value] =
                    (ushort)frame[work_value * 2 + 0x54] +
                    (ushort)frame[work_value * 2 + 0x53] * 0x100;
                work_value = work_value + 1 & 0xff;
            } while (work_value < 0x10);
            protocol_pack[*frame].maximum_temperature = BMS_READ_BE16(frame, 0x73);
            protocol_pack[*frame].minimum_temperature = BMS_READ_BE16(frame, 0x75);
            protocol_pack[*frame].maximum_cell_voltage = BMS_READ_BE16(frame, 0x77);
            protocol_pack[*frame].minimum_cell_voltage = BMS_READ_BE16(frame, 0x79);
        }
    } else {
        *(undefined2 *)(&(*(uchar *)(protocol_stats)) + (uint)polled_peer * 0x10) = 0;
    }
    return;
}
#undef protocol_pack_value

extern uchar polled_peer;
extern ushort master_rx_state;
#define MASTER_RX_STATE (*(volatile ushort *)&master_rx_state)
extern ushort master_frame_length;
extern uchar master_rx_frame[];
extern uchar pack_address;
undefined4 serial_read_byte(int, undefined1 *);
extern uchar staged_reconnect_request;
/* Polls packs 1 to 5 in turn while all_peers_ready is set. Only pack 0 polls.
   pack_protocol_task has its own copy of this receive code for normal running. */
void pack_poll_peers(void) {
    ushort state;
    if (pack_address == 0) {
        if (staged_reconnect_request != 0) /* 4011: a balance request polls at once */
            poll_start_ticks = 150;
        if (poll_start_ticks++ >= 150) {
            while (serial_read_byte(0, &poll_rx_byte) == 0) {
            { unsigned int z; z = (unsigned int)((void *)&poll_slot != (void *)protocol_stats); }
                switch (state = MASTER_RX_STATE) {
                case 0:
                    if (poll_rx_byte == poll_slot) {
                        master_rx_frame[0] = poll_rx_byte;
                        MASTER_RX_STATE = 1;
                    } else {
                        protocol_stats[polled_peer].ready = 0; /* 4010: the state was left as it is */
                        master_rx_state = 0; /* 4011 */
                    }
                    break;
                case 1:
                    if (poll_rx_byte == 3 || poll_rx_byte == 4 || poll_rx_byte == 6 ||
                        poll_rx_byte == 16) {
                        master_rx_frame[1] = poll_rx_byte;
                        MASTER_RX_STATE = 2;
                    } else {
                        protocol_stats[polled_peer].ready = 0;
                        MASTER_RX_STATE = 0;
                    }
                    break;
                case 3:
                    master_rx_frame[3] = poll_rx_byte;
                    master_frame_length = poll_rx_byte + master_rx_frame[2] * 256;
                    MASTER_RX_STATE = 4;
                    break;
                default: {
                    ushort frame_length;
                    { unsigned int z; z = (unsigned int)((void *)&poll_rx_byte != (void *)&master_rx_state); }
                    master_rx_frame[state] = poll_rx_byte;
                    state = state + 1;
                    MASTER_RX_STATE = state;
                    frame_length = master_frame_length;
                    if (state >= frame_length + 6) {
                        pack_store_register_reply(master_rx_frame, (uchar)(frame_length + 4));
                        MASTER_RX_STATE = 0;
                    }
                    if (MASTER_RX_STATE > 300)
                        MASTER_RX_STATE = 0;
                } break;
                }
            }
            if (poll_send_ticks++ > 1) {
                poll_send_ticks = 0;
                polled_peer = poll_slot;
                if (polled_peer > 6)
                    polled_peer = 5;
                if (polled_peer <= 1)
                    polled_peer = 1;
                poll_slot = polled_peer;
                pack_send_request(polled_peer, BMS_MODBUS_READ_HOLDING_REGISTERS, 0, 60);
                poll_round = 0;
            }
            if (poll_round++ != 0) {
                poll_round = 0;
                if (++poll_slot >= 6) {
                    poll_slot = 1;
                    pack_update_peers_ready();
                    poll_start_ticks = 0;
                }
            }
        } else {
            poll_slot = 0;
        }
    }
}

extern uchar peer_restart_request[];
extern uchar pack_address;

static __inline uint protocol_be16(const uchar *p) {
    uchar high = p[0];
    return p[1] | ((uint)high << 8);
}
static __inline ProtocolParams *protocol_params(uint index) {
    ProtocolParams *p = protocol_pending;
    return p + index;
}
extern uchar date_setting[];
static __inline ushort *protocol_flag_word(uint i) { return &protocol_flags[i].word.value; }
/* Handles a single-register write from pack 0. Register 1 holds the control flags, 2 to 5 the
   pending settings, 6 a restart request and 0x1C to 0x1F the date. */
void pack_handle_register_write(uchar *frame) {
    ushort reg;
    ushort val;

    reg = frame[2];
    reg = reg << 8 | frame[3];
        { unsigned int z; z = (unsigned int)(reg == 0); }
    val = frame[4];
    val = val << 8 | frame[5];
    switch (reg) {
    case 0:
        break;
    case 1:
        *protocol_flag_word(pack_address) = val;
        if (protocol_flags[pack_address].word.bits.disconnect || protocol_flags[pack_address].word.bits.disconnect_second)
            lockout_write_count++;
        break;
    case 2:
        if (val < 60000) {
            protocol_pending[pack_address].rated_capacity = val;
            protocol_pending[pack_address].flags |= 1;
        }
        break;
    case 3:
        if (val < 60000) {
            protocol_pending[pack_address].full_capacity = val;
            protocol_pending[pack_address].flags |= 2;
        }
        break;
    case 4:
        if (val < 60000) {
            protocol_pending[pack_address].remaining_capacity = val;
            protocol_pending[pack_address].flags |= 4;
        }
        break;
    case 5:
        if (val >= 8 && val <= 16) {
            protocol_pending[pack_address].cell_count = val;
            protocol_pending[pack_address].flags |= 8;
        }
        break;
    case 6:
        if (val <= 1)
            (*(ushort *)(peer_restart_request)) = val;
        break;
    case 0x1c:
        date_setting[0] = val >> 8;
        date_setting[1] = val;
        break;
    case 0x1d:
        date_setting[2] = val >> 8;
        date_setting[3] = val;
        break;
    case 0x1e:
        date_setting[4] = val >> 8;
        date_setting[5] = val;
        break;
    case 0x1f:
        date_setting[6] = val >> 8;
        break;
    }
}

extern uchar usb_active_class;
extern uchar model_code;
extern uchar precharge_failed;
extern uchar capacity_operating_status;
extern ushort cycle_count;
extern uchar soc_voltage_hold;
extern int auxiliary_voltage_reading;
extern uint charge_current_limit;
extern uint discharge_current_limit;
extern uchar lower_voltage_current_hold;
extern uchar upper_voltage_current_hold;
extern float full_capacity;
extern float remaining_capacity;
extern ushort measurement_rated_capacity;
extern uchar primary_soc;
extern uchar displayed_soc;
extern ushort compensated_cell_voltages;
extern ushort temperature_readings[];

static __inline uint protocol_word(ushort v) {
    return v;
}
uchar GPIO_ReadInputDataBit(void *, ushort);
/* Builds the reply to a register read. A read may cover up to 60 registers and may not cross a
   multiple of 60. A bad range gets the error reply 0x83. */
void pack_reply_register_read(int request_address) {
    uchar *cell_bytes;
    ushort index;
    uchar high;
    ushort cell_voltage;
    uchar invalid_request;
    uint work_value;
    ushort reply_length;
    uint start_register;
    uint register_count;

    invalid_request = false;
    high = *(uchar *)(request_address + 2);
    start_register = *(uchar *)(request_address + 3) | ((uint)high << 8);
    high = *(uchar *)(request_address + 4);
    register_count = *(uchar *)(request_address + 5) | ((uint)high << 8);
    if ((register_count > 0x3c) || (register_count == 0)) {
        invalid_request = true;
    }
    if ((start_register / 0x3c + 1) * 0x3c < start_register + register_count) {
        invalid_request = true;
    }
    if (invalid_request == 1) {
        protocol_reply[1] = 0x83;
        work_value = protocol_crc16(&protocol_reply[0], 0x10);
        protocol_reply[2] = (undefined1)work_value;
        protocol_reply[3] = (undefined1)(work_value >> 8);
        reply_is_error = 1;
    } else {
        uchar pin_state = GPIO_ReadInputDataBit((void *)0x40010800, 2);
        work_value = 0;
        do {
            register_reply_data[work_value] = 0;
            work_value = work_value + 1 & 0xffff;
        } while (work_value < 0x78);
        if (start_register < 0x3c) {
            work_value = 0;
            do {
                register_reply_data[work_value] = (&model_code)[work_value];
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 0x15);
            register_reply_data[21] = pin_state;
            register_reply_data[22] = (undefined1)(temperature_readings[0] >> 8);
            register_reply_data[23] = (undefined1)temperature_readings[0];
            register_reply_data[24] = (undefined1)(temperature_readings[1] >> 8);
            register_reply_data[25] = (undefined1)temperature_readings[1];
            register_reply_data[26] = (undefined1)(temperature_readings[2] >> 8);
            register_reply_data[27] = (undefined1)temperature_readings[2];
            register_reply_data[28] = (undefined1)(temperature_readings[3] >> 8);
            register_reply_data[29] = (undefined1)temperature_readings[3];
            register_reply_data[30] = (undefined1)(temperature_readings[4] >> 8);
            register_reply_data[31] = (undefined1)temperature_readings[4];
            register_reply_data[32] = usb_active_class;
            if (lower_voltage_current_hold == '\x01') {
                register_reply_data[33] = 1;
            } else if (upper_voltage_current_hold == '\x01') {
                register_reply_data[33] = 2;
            } else {
                register_reply_data[33] = 0;
            }
            register_reply_data[34] = precharge_failed;
            register_reply_data[35] = soc_voltage_hold;
            register_reply_data[36] = (undefined1)(charge_current_limit / 10 >> 8);
            register_reply_data[37] = (undefined1)(charge_current_limit / 10);
            register_reply_data[38] = (undefined1)(discharge_current_limit / 10 >> 8);
            register_reply_data[39] = (undefined1)(discharge_current_limit / 10);
            register_reply_data[40] = capacity_operating_status;
            register_reply_data[41] = primary_soc;
            register_reply_data[42] = measurement_cell_count;
            register_reply_data[43] = (undefined1)((ushort)cycle_count >> 8);
            register_reply_data[44] = (undefined1)cycle_count;
            register_reply_data[45] = (undefined1)((uint)auxiliary_voltage_reading >> 0x18);
            register_reply_data[46] = (undefined1)((uint)auxiliary_voltage_reading >> 0x10);
            register_reply_data[47] = (undefined1)((uint)auxiliary_voltage_reading >> 8);
            register_reply_data[48] = (undefined1)auxiliary_voltage_reading;
            register_reply_data[49] = (undefined1)((ushort)measurement_pack_voltage >> 8);
            register_reply_data[50] = (undefined1)measurement_pack_voltage;
            work_value = __aeabi_f2iz(measurement_current);
            register_reply_data[51] = (undefined1)(work_value >> 0x18);
            register_reply_data[52] = (undefined1)(work_value >> 0x10);
            register_reply_data[53] = (undefined1)(work_value >> 8);
            register_reply_data[54] = (undefined1)work_value;
            work_value = __aeabi_f2uiz(full_capacity);
            register_reply_data[55] = (undefined1)(work_value >> 0x18);
            register_reply_data[56] = (undefined1)(work_value >> 0x10);
            register_reply_data[57] = (undefined1)(work_value >> 8);
            register_reply_data[58] = (undefined1)work_value;
            work_value = protocol_word(measurement_rated_capacity);
            register_reply_data[59] = work_value >> 24;
            register_reply_data[60] = work_value >> 16;
            register_reply_data[61] = work_value >> 8;
            register_reply_data[62] = work_value;
            work_value = __aeabi_f2uiz(remaining_capacity);
            register_reply_data[63] = (undefined1)(work_value >> 0x18);
            register_reply_data[64] = (undefined1)(work_value >> 0x10);
            register_reply_data[65] = (undefined1)(work_value >> 8);
            register_reply_data[66] = (undefined1)work_value;
            register_reply_data[67] = displayed_soc;
            register_reply_data[68] = protection_flag_bytes[0];
            register_reply_data[69] = protection_flag_bytes[1];
            register_reply_data[70] = protection_flag_bytes[2];
            register_reply_data[71] = protection_flag_bytes[3];
            register_reply_data[72] = protection_flag_bytes[4];
            register_reply_data[73] = protection_flag_bytes[5];
            register_reply_data[74] = protection_flag_bytes[6];
            register_reply_data[75] = limit_flag_bytes[0];
            register_reply_data[76] = limit_flag_bytes[1];
            register_reply_data[77] = 0xf;
            register_reply_data[78] = 0xab; /* 4010: was 0xa9; 4011: 0xab */
            work_value = 0;
            do {
                cell_bytes = &register_reply_data[0] + work_value * 2;
                cell_voltage = (&compensated_cell_voltages)[work_value];
                cell_bytes[79] = (ushort)cell_voltage >> 8;
                cell_bytes[80] = cell_voltage;
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 0x10);
            register_reply_data[111] = (undefined1)((ushort)measurement_maximum_temperature >> 8);
            register_reply_data[112] = (undefined1)measurement_maximum_temperature;
            register_reply_data[113] = (undefined1)((ushort)measurement_minimum_temperature >> 8);
            register_reply_data[114] = (undefined1)measurement_minimum_temperature;
            register_reply_data[115] = (undefined1)((ushort)measurement_maximum_cell_voltage >> 8);
            register_reply_data[116] = (undefined1)measurement_maximum_cell_voltage;
            register_reply_data[117] = (undefined1)((ushort)measurement_minimum_cell_voltage >> 8);
            register_reply_data[118] = (undefined1)measurement_minimum_cell_voltage;
            register_reply_data[119] = 0;
            index = (ushort)(start_register * 2);
            reply_length = 4;
            for (; index < start_register * 2 + register_count * 2; index++, reply_length++) {
                protocol_reply[reply_length] = register_reply_data[index];
            }
        } else if (start_register < 0x78) {
            register_reply_data[0] = 0;
            register_reply_data[1] = 0;
            register_reply_data[2] = 0;
            register_reply_data[3] = 0;
            register_reply_data[4] = 0;
            register_reply_data[5] = 0;
            register_reply_data[6] = 0;
            register_reply_data[7] = 0;
            register_reply_data[8] = 0;
            register_reply_data[9] = 0;
            register_reply_data[10] = 0;
            register_reply_data[11] = 0;
            register_reply_data[12] = 0;
            register_reply_data[13] = 0;
            register_reply_data[14] = 0;
            register_reply_data[15] = 0;
            work_value = 0;
            do {
                (&register_reply_data[16])[work_value] = 0;
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 10);
            work_value = 0;
            do {
                (&register_reply_data[26])[work_value] = 0;
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 10);
            register_reply_data[36] = 0;
            register_reply_data[37] = 0;
            register_reply_data[38] = 0;
            register_reply_data[39] = 0;
            register_reply_data[40] = 0;
            register_reply_data[41] = 0;
            register_reply_data[42] = 0;
            register_reply_data[43] = 0;
            register_reply_data[44] = 0;
            register_reply_data[45] = 0;
            register_reply_data[46] = 0;
            register_reply_data[47] = 0;
            register_reply_data[48] = 0;
            register_reply_data[49] = 0;
            register_reply_data[50] = 0;
            register_reply_data[51] = 0;
            register_reply_data[52] = 0;
            register_reply_data[53] = 0;
            register_reply_data[54] = 0;
            register_reply_data[55] = 0;
            register_reply_data[56] = 0;
            register_reply_data[57] = 0;
            register_reply_data[58] = 0;
            register_reply_data[59] = 0;
            register_reply_data[60] = 0;
            register_reply_data[61] = 0;
            register_reply_data[62] = 0;
            register_reply_data[63] = 0;
            register_reply_data[64] = 0;
            register_reply_data[65] = 0;
            register_reply_data[66] = 0;
            register_reply_data[67] = 0;
            register_reply_data[68] = 0;
            register_reply_data[69] = 0;
            register_reply_data[70] = 0;
            register_reply_data[71] = 0;
            register_reply_data[72] = 0;
            register_reply_data[73] = 0;
            register_reply_data[74] = 0;
            register_reply_data[75] = 0;
            register_reply_data[76] = 0;
            register_reply_data[77] = 0;
            register_reply_data[78] = 0;
            register_reply_data[79] = 0;
            register_reply_data[80] = 0;
            register_reply_data[81] = 0;
            register_reply_data[82] = 0;
            register_reply_data[83] = 0;
            register_reply_data[84] = 0;
            register_reply_data[85] = 0;
            register_reply_data[86] = 0;
            register_reply_data[87] = 0;
            register_reply_data[88] = 0;
            register_reply_data[89] = 0;
            register_reply_data[90] = 0;
            register_reply_data[91] = 0;
            register_reply_data[92] = 0;
            register_reply_data[93] = 0;
            register_reply_data[94] = 0;
            register_reply_data[95] = 0;
            register_reply_data[100] = 0;
            register_reply_data[101] = 0;
            register_reply_data[102] = 0;
            register_reply_data[103] = 0;
            register_reply_data[104] = 0;
            register_reply_data[105] = 0;
            register_reply_data[106] = 0;
            register_reply_data[107] = 0;
            register_reply_data[108] = 0;
            register_reply_data[109] = 0;
            register_reply_data[110] = 0;
            register_reply_data[111] = 0;
            register_reply_data[112] = 0;
            register_reply_data[113] = 0;
            register_reply_data[114] = 0;
            register_reply_data[115] = 0;
            register_reply_data[116] = 0;
            register_reply_data[117] = 0;
            register_reply_data[118] = 0;
            register_reply_data[119] = 0;
            index = (ushort)(start_register * 2 - 0x78);
            reply_length = 4;
            for (; (int)index < (int)(start_register * 2 + register_count * 2 + -0x78);
                 index++, reply_length++) {
                protocol_reply[reply_length] = register_reply_data[index];
            }
        } else if (start_register < 0xb4) {
            register_reply_data[0] = 0;
            register_reply_data[1] = 0;
            register_reply_data[2] = 0;
            register_reply_data[3] = 0;
            register_reply_data[4] = 0;
            register_reply_data[5] = 0;
            register_reply_data[6] = 0;
            register_reply_data[7] = 0;
            register_reply_data[8] = 0;
            register_reply_data[9] = 0;
            register_reply_data[10] = 0;
            register_reply_data[11] = 0;
            register_reply_data[12] = 0;
            register_reply_data[13] = 0;
            register_reply_data[14] = 0;
            register_reply_data[15] = 0;
            work_value = 0;
            do {
                (&register_reply_data[16])[work_value] = 0;
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 10);
            work_value = 0;
            do {
                (&register_reply_data[26])[work_value] = 0;
                work_value = work_value + 1 & 0xffff;
            } while (work_value < 10);
            register_reply_data[36] = 0;
            register_reply_data[37] = 0;
            register_reply_data[38] = 0;
            register_reply_data[39] = 0;
            register_reply_data[40] = 0;
            register_reply_data[41] = 0;
            register_reply_data[42] = 0;
            register_reply_data[43] = 0;
            register_reply_data[44] = 0;
            register_reply_data[45] = 0;
            register_reply_data[46] = 0;
            register_reply_data[47] = 0;
            register_reply_data[48] = 0;
            register_reply_data[49] = 0;
            register_reply_data[50] = 0;
            register_reply_data[51] = 0;
            register_reply_data[52] = 0;
            register_reply_data[53] = 0;
            register_reply_data[54] = 0;
            register_reply_data[55] = 0;
            register_reply_data[56] = 0;
            register_reply_data[57] = 0;
            register_reply_data[58] = 0;
            register_reply_data[59] = 0;
            register_reply_data[60] = 0;
            register_reply_data[61] = 0;
            register_reply_data[62] = 0;
            register_reply_data[63] = 0;
            register_reply_data[64] = 0;
            register_reply_data[65] = 0;
            register_reply_data[66] = 0;
            register_reply_data[67] = 0;
            register_reply_data[68] = 0;
            register_reply_data[69] = 0;
            register_reply_data[70] = 0;
            register_reply_data[71] = 0;
            register_reply_data[72] = 0;
            register_reply_data[73] = 0;
            register_reply_data[74] = 0;
            register_reply_data[75] = 0;
            register_reply_data[76] = 0;
            register_reply_data[77] = 0;
            register_reply_data[78] = 0;
            register_reply_data[79] = 0;
            register_reply_data[80] = 0;
            register_reply_data[81] = 0;
            register_reply_data[82] = 0;
            register_reply_data[83] = 0;
            register_reply_data[84] = 0;
            register_reply_data[85] = 0;
            register_reply_data[86] = 0;
            register_reply_data[87] = 0;
            register_reply_data[88] = 0;
            register_reply_data[89] = 0;
            register_reply_data[90] = 0;
            register_reply_data[91] = 0;
            register_reply_data[92] = 0;
            register_reply_data[93] = 0;
            register_reply_data[94] = 0;
            register_reply_data[95] = 0;
            register_reply_data[100] = 0;
            register_reply_data[101] = 0;
            register_reply_data[102] = 0;
            register_reply_data[103] = 0;
            register_reply_data[104] = 0;
            register_reply_data[105] = 0;
            register_reply_data[106] = 0;
            register_reply_data[107] = 0;
            register_reply_data[108] = 0;
            register_reply_data[109] = 0;
            register_reply_data[110] = 0;
            register_reply_data[111] = 0;
            register_reply_data[112] = 0;
            register_reply_data[113] = 0;
            register_reply_data[114] = 0;
            register_reply_data[115] = 0;
            register_reply_data[116] = 0;
            register_reply_data[117] = 0;
            register_reply_data[118] = 0;
            register_reply_data[119] = 0;
            index = (ushort)(start_register * 2 - 0xf0);
            reply_length = 4;
            for (; (int)index < (int)(start_register * 2 + register_count * 2 + -0xf0);
                 index++, reply_length++) {
                protocol_reply[reply_length] = register_reply_data[index];
            }
        }
        if (reply_length > 0x96) {
            reply_length = 0x96;
        }
        work_value = protocol_crc16(&protocol_reply[0], reply_length);
        protocol_reply[reply_length] = (char)work_value;
        (&protocol_reply[1])[reply_length] = (char)(work_value >> 8);
    }
    return;
}

extern uchar pack_address;
extern ushort os_task_dly_idx;
extern uchar master_rx_frame[];

extern ushort output_enable_delay;
/* Checks an 8-byte request from pack 0 and answers it. The CRC arrives high byte first.
   Register writes get no reply, because the write case sets reply_suppressed. */
void pack_dispatch_frame(byte *frame, uchar length) {
    uchar mine = 0;
    uchar ok = 0;
    uint crc;
    uint i;
    uchar fc;

    crc = protocol_crc16(frame, 6);
    peer_request_crc = crc;
    if ((crc & 0xff) == frame[7] && frame[6] == crc >> 8)
        ok = 1;
    if (ok == 1) {
        if (frame[0] == pack_address || frame[0] == 0)
            mine = 1;
        if (mine == 1 && output_enable_delay > 25) {
            protocol_reply[0] = pack_address;
            protocol_reply[1] = frame[1];
            fc = frame[1];
            if (frame[1] >= BMS_MODBUS_READ_HOLDING_REGISTERS &&
                fc <= BMS_MODBUS_WRITE_SINGLE_REGISTER) {
                if (frame[1] == BMS_MODBUS_READ_HOLDING_REGISTERS)
                    pack_reply_register_read((int)frame);
                else if (frame[1] == BMS_MODBUS_WRITE_SINGLE_REGISTER) {
                    pack_handle_register_write(frame);
                    reply_suppressed = 1;
                } else
                    reply_suppressed = 1;
            } else
                reply_suppressed = 1;
            if (reply_suppressed == 1) {
                reply_suppressed = 0;
                return;
            }
            if (frame[1] == BMS_MODBUS_WRITE_SINGLE_REGISTER)
                peer_reply_length = 8;
            else {
                crc = (master_rx_frame[4] * 256 + master_rx_frame[5]) * 2 & 0xffff;
                protocol_reply[2] = crc >> 8;
                protocol_reply[3] = crc;
                peer_reply_length = crc + 6;
            }
            for (i = 0; i < peer_reply_length; i = i + 1 & 0xff)
                protocol_out[i] = protocol_reply[i];
            board_set_pa8(1);
            os_task_delay((uint)(byte)os_task_dly_idx, 10, 5);
            serial_send(0, protocol_out, peer_reply_length);
        }
    }
}

extern uchar master_tx_frame[];

/* Sends one pending setting to one pack for each call, lowest flag bit first. When a pack has
   none left it moves to the next pack. */
void pack_send_pending_settings(void) {
    uint crc;
    ushort reg, value;
    settings_request_length = 8;
    master_tx_frame[0] = settings_peer;
    master_tx_frame[1] = BMS_MODBUS_WRITE_SINGLE_REGISTER;
    if (protocol_pending[settings_peer].flags != 0) {
        if (protocol_pending[settings_peer].flags & 1) {
            protocol_pending[settings_peer].flags &= ~1U;
            reg = 2;
            value = protocol_pending[settings_peer].rated_capacity;
            protocol_pending[settings_peer].rated_capacity = 0;
        } else if (protocol_pending[settings_peer].flags & 2) {
            protocol_pending[settings_peer].flags &= ~2U;
            reg = 3;
            value = protocol_pending[settings_peer].full_capacity;
            protocol_pending[settings_peer].full_capacity = 0;
        } else if (protocol_pending[settings_peer].flags & 4) {
            protocol_pending[settings_peer].flags &= ~4U;
            reg = 4;
            value = protocol_pending[settings_peer].remaining_capacity;
            protocol_pending[settings_peer].remaining_capacity = 0;
        } else if (protocol_pending[settings_peer].flags & 8) {
            protocol_pending[settings_peer].flags &= ~8U;
            reg = 5;
            value = protocol_pending[settings_peer].cell_count;
            protocol_pending[settings_peer].cell_count = 0;
        } else if (protocol_pending[settings_peer].flags & 16) {
            protocol_pending[settings_peer].flags &= ~16U;
            reg = 6;
            value = 1;
        } else if (protocol_pending[settings_peer].flags & (1U << 5))
            protocol_pending[settings_peer].flags &= ~(1U << 5);
        else if (protocol_pending[settings_peer].flags & (1U << 6))
            protocol_pending[settings_peer].flags &= ~(1U << 6);
        else if (protocol_pending[settings_peer].flags & (1U << 7))
            protocol_pending[settings_peer].flags &= ~(1U << 7);
        else if (protocol_pending[settings_peer].flags & (1U << 8))
            protocol_pending[settings_peer].flags &= ~(1U << 8);
        else if (protocol_pending[settings_peer].flags & (1U << 9))
            protocol_pending[settings_peer].flags &= ~(1U << 9);
        else if (protocol_pending[settings_peer].flags & (1U << 10))
            protocol_pending[settings_peer].flags &= ~(1U << 10);
        else if (protocol_pending[settings_peer].flags & (1U << 11))
            protocol_pending[settings_peer].flags &= ~(1U << 11);
        else if (protocol_pending[settings_peer].flags & (1U << 12))
            protocol_pending[settings_peer].flags &= ~(1U << 12);
        else if (protocol_pending[settings_peer].flags & (1U << 13))
            protocol_pending[settings_peer].flags &= ~(1U << 13);
        else if (protocol_pending[settings_peer].flags & (1U << 14))
            protocol_pending[settings_peer].flags &= ~(1U << 14);
        else if (protocol_pending[settings_peer].flags & (1U << 15))
            protocol_pending[settings_peer].flags &= ~(1U << 15);
        else if (protocol_pending[settings_peer].flags & (1U << 16))
            protocol_pending[settings_peer].flags &= ~(1U << 16);
        else if (protocol_pending[settings_peer].flags & (1U << 17))
            protocol_pending[settings_peer].flags &= ~(1U << 17);
        else if (protocol_pending[settings_peer].flags & (1U << 18))
            protocol_pending[settings_peer].flags &= ~(1U << 18);
        else if (protocol_pending[settings_peer].flags & (1U << 19))
            protocol_pending[settings_peer].flags &= ~(1U << 19);
        else if (protocol_pending[settings_peer].flags & (1U << 20))
            protocol_pending[settings_peer].flags &= ~(1U << 20);
        else if (protocol_pending[settings_peer].flags & (1U << 21))
            protocol_pending[settings_peer].flags &= ~(1U << 21);
        else if (protocol_pending[settings_peer].flags & (1U << 22))
            protocol_pending[settings_peer].flags &= ~(1U << 22);
        else if (protocol_pending[settings_peer].flags & (1U << 23))
            protocol_pending[settings_peer].flags &= ~(1U << 23);
        else if (protocol_pending[settings_peer].flags & (1U << 24))
            protocol_pending[settings_peer].flags &= ~(1U << 24);
        else if (protocol_pending[settings_peer].flags & (1U << 25))
            protocol_pending[settings_peer].flags &= ~(1U << 25);
        else if (protocol_pending[settings_peer].flags & (1U << 26))
            protocol_pending[settings_peer].flags &= ~(1U << 26);
        else if (protocol_pending[settings_peer].flags & (1U << 27))
            protocol_pending[settings_peer].flags &= ~(1U << 27);
        else if (protocol_pending[settings_peer].flags & (1U << 28)) {
            protocol_pending[settings_peer].flags &= ~(1U << 28);
            reg = 0x1c;
            value = date_setting[0] << 8 | date_setting[1];
        }
        else if (protocol_pending[settings_peer].flags & (1U << 29)) {
            protocol_pending[settings_peer].flags &= ~(1U << 29);
            reg = 0x1d;
            value = date_setting[2] << 8 | date_setting[3];
        }
        else if (protocol_pending[settings_peer].flags & (1U << 30)) {
            protocol_pending[settings_peer].flags &= ~(1U << 30);
            reg = 0x1e;
            value = date_setting[4] << 8 | date_setting[5];
        }
        else if (protocol_pending[settings_peer].flags & (1U << 31)) {
            protocol_pending[settings_peer].flags &= ~(1U << 31);
            reg = 0x1f;
            value = date_setting[6] << 8;
        }
        master_tx_frame[2] = reg >> 8;
    master_tx_frame[3] = reg;
    master_tx_frame[4] = value >> 8;
    master_tx_frame[5] = value;
    crc = protocol_crc16(master_tx_frame, 6);
    settings_request_crc = crc;
    master_tx_frame[6] = crc >> 8;
    master_tx_frame[7] = crc;
    board_set_pa8(1);
    serial_send(0, master_tx_frame, settings_request_length);
    } else {
        if (++settings_peer >= 6)
            settings_peer = 1;
    }
}

void GPIO_ResetBits(void *, ushort);
uint os_flags_pend(ushort);
void serial_rx_initialize(int, uint);
void firmware_relay_poll(void);
void firmware_flash_relay_poll(void);
extern uchar pb5_output_state;
void board_set_pa8(int);
void serial_send(int, undefined4, undefined2);
undefined4 *__aeabi_memclr(undefined4 *, uint);
float __aeabi_ui2f(uint);
void pack_update_peer_participation_flags(void);

extern ushort task_heartbeat_ticks[], reply_enable_ticks;
extern uchar coordination_reply_enable, pc8_output_state, pa15_output_state, pb3_output_state;
extern uchar polled_peer;
extern ushort master_silence_ticks;
extern uchar update_comm_hold;
extern uchar update_mode;
extern uchar pack_address_read;
extern uchar pack_address;
extern uchar master_rx_frame[];
#define protocol_stats (*(uchar *)(((uchar *)protocol_timers) + 272))
#define protocol_pack (*(ushort *)((uchar *)protocol_flags + 18))
extern uchar task_tbl[];

#undef protocol_stats
#undef protocol_pack
/* The pack-to-pack protocol task. Pack 0 polls the others and sends them control flags and
   settings; the other packs listen and reply. During a firmware update it runs the update relay
   instead. A pack that hears nothing for 1200 passes switches its outputs off. */
void pack_protocol_task(void) {
    uchar i;
    ushort state;
    board_set_pa8(0);
    serial_rx_initialize(0, 150);
    protocol_initialize();
    for (i = 0; i < 6; i++)
        protocol_timers[i] = 0;
    while (1) {
        os_flags_pend(0);
        if (all_peers_ready == 1 && pack_address_read == 1) {
            if (update_mode != 1 && update_comm_hold != 1) {
                for (i = 1; i < 6; i++)
                    if (protocol_timers[i]++ >= 600) {
                        protocol_timers[i] = 0;
                        poll_reply_ticks = 0;
                        protocol_pack[i].reply_seen = 0;
                    }
                pack_poll_peers();
            }
            task_heartbeat_ticks[2] = 0;
            (*(ushort *)(task_tbl + 52)) = 0;
            (*(ushort *)(task_tbl + 50)) = 200;
        } else if (pack_address_read != 1) {
            task_heartbeat_ticks[2] = 0;
            (*(ushort *)(task_tbl + 52)) = 0;
            (*(ushort *)(task_tbl + 50)) = 50;
        } else if (update_mode == 1 || update_comm_hold == 1) {
            MASTER_RX_STATE = 0;
            coordination_reply_enable = 0;
            reply_enable_ticks = 0;
            serial_rx_initialize(0, 150);
            if (pack_address == 0 && update_mode == 1) {
                if (pb5_output_state) /* 4010: relay from the external flash when PB5 is set */
                    firmware_flash_relay_poll();
                else
                    firmware_relay_poll();
            }
            task_heartbeat_ticks[2] = 0;
            (*(ushort *)(task_tbl + 52)) = 0;
            (*(ushort *)(task_tbl + 50)) = 200;
        } else {
            if (reply_enable_ticks++ >= 1000) {
                reply_enable_ticks = 1000;
                coordination_reply_enable = 1;
            }
            if (pack_address == 0) {
                while (serial_read_byte(0, &master_rx_byte) == 0) {
                    switch (state = MASTER_RX_STATE) {
                    case 0:
                        if (master_rx_byte == next_peer) {
                            master_rx_frame[0] = master_rx_byte;
                            MASTER_RX_STATE = 1;
                        } else {
                            ((ProtocolStat *)protocol_stats)[polled_peer].ready = 0; /* 4010: the state was left as it is */
                            MASTER_RX_STATE = 0; /* 4011 */
                        }
                        break;
                    case 1:
                        if (master_rx_byte == 3 || master_rx_byte == 4 || master_rx_byte == 6 ||
                            master_rx_byte == 16) {
                            /* match: unread reads of the length bytes; give the image's r1/r0 in case 3 */
                            { uint z; z = (uint)(master_rx_frame[2] == 0); }
                            { uint z; z = (uint)(master_rx_frame[3] == 0); }
                            master_rx_frame[1] = master_rx_byte;
                            MASTER_RX_STATE = 2;
                        } else {
                            ((ProtocolStat *)protocol_stats)[polled_peer].ready = 0;
                            MASTER_RX_STATE = 0;
                        }
                        break;
                    case 3:
                        master_rx_frame[3] = master_rx_byte;
                        master_frame_length = master_rx_byte + master_rx_frame[2] * 256;
                        MASTER_RX_STATE = 4;
                        break;
                    default: {
                        ushort frame_length;
                        master_rx_frame[state] = master_rx_byte;
                        state = state + 1;
                        MASTER_RX_STATE = state;
                        frame_length = master_frame_length;
                        if (state >= frame_length + 6) {
                            pack_store_register_reply(master_rx_frame, (uchar)(frame_length + 4));
                            MASTER_RX_STATE = 0;
                        }
                        if (MASTER_RX_STATE > 300)
                            MASTER_RX_STATE = 0;
                    } break;
                    }
                    protocol_idle_ticks = 0;
                }
                if (poll_interval_ticks++ >= 3) { /* 4011: was > 3 */
                    poll_interval_ticks = 0;
                    if (++poll_cycle >= 6)
                        poll_cycle = 0;
                    polled_peer = next_peer;
                    if (polled_peer >= 6) /* 4011: was > 6, and the second test was not an else */
                        polled_peer = 5;
                    else if (polled_peer <= 1)
                        polled_peer = 1;
                    /* 4011: back to pack 1 while it holds a pending command */
                    if (((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_pending &&
                        ((ProtocolFlag *)protocol_flags)[1].word.bits.write_pending &&
                        !((ProtocolFlag *)protocol_flags)[1].word.bits.write_sent &&
                        ((ProtocolFlag *)protocol_flags)[1].word.bits.start_precharge) {
                        next_peer = 1;
                        polled_peer = 1;
                    }
                    if (((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_pending &&
                        !((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_sent) {
                        ((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_sent = 1;
                        ((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_pending = 0;
                        pack_send_request(
                            next_peer, BMS_MODBUS_WRITE_SINGLE_REGISTER, 1,
                            *protocol_flag_word(polled_peer));
                        ((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.connect = 0;
                        ((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.connect_discharging = 0;
                        continue;
                    } else if (poll_cycle == 5) {
                        pack_send_pending_settings();
                        continue;
                    } else {
                        ((ProtocolFlag *)protocol_flags)[polled_peer].word.bits.write_sent = 0;
                        pack_send_request(next_peer, BMS_MODBUS_READ_HOLDING_REGISTERS, 0, 60);
                        ((ProtocolStat *)protocol_stats)[polled_peer].pending = 1;
                        poll_reply_ticks = 0;
                    }
                }
                if (poll_reply_ticks++ >= 2 &&
                    ((ProtocolStat *)protocol_stats)[polled_peer].pending == 1) {
                    ProtocolStat *stat;
                    uchar slot;
                    poll_reply_ticks = 0;
                    if (++next_peer >= 5) { /* 4011: was 6 */
                        next_peer = 1;
                        pack_update_peers_ready();
                    }
                    slot = polled_peer;
                    stat = ((ProtocolStat *)protocol_stats) + slot;
                    if (stat->ready == 1 && stat->pending == 1) {
                        stat->error = 0;
                        stat->pending = 0;
                        stat->ready = 0;
                        protocol_idle_ticks = 0;
                        protocol_timers[slot] = 0;
                    }
                }
                for (i = 1; i < 6; i++)
                    if (protocol_timers[i]++ >= 2400) {
                        protocol_timers[i] = 0;
                        poll_reply_ticks = 0;
                        ((ProtocolStat *)protocol_stats)[i].error = 0;
                        ((ProtocolStat *)protocol_stats)[i].pending = 0;
                        protocol_pack[i].reply_seen = 0;
                        ((ProtocolStat *)protocol_stats)[i].ready = 0;
                    }
                protocol_idle_ticks++;
            } else {
                while (serial_read_byte(0, &master_rx_byte) == 0) {
                    switch (state = MASTER_RX_STATE) {
                    case 0:
                        if (master_rx_byte == pack_address) {
                            master_rx_frame[0] = master_rx_byte;
                            MASTER_RX_STATE = 1;
                        } else /* 4010: no reset of the state on a foreign address; 4011: reset again */
                            MASTER_RX_STATE = 0;
                        break;
                    case 1:
                        if (master_rx_byte == 3 || master_rx_byte == 4 || master_rx_byte == 16 ||
                            master_rx_byte == 17) {
                            master_rx_frame[1] = master_rx_byte;
                            MASTER_RX_STATE = 2;
                        } else if (master_rx_byte == 6) {
                            master_rx_frame[1] = master_rx_byte;
                            MASTER_RX_STATE = 2;
                        } else
                            MASTER_RX_STATE = 0;
                        break;
                    default:
                        master_silence_ticks = 0;
                        master_frame_length = 8;
                        master_rx_frame[state] = master_rx_byte;
                        state = state + 1;
                        MASTER_RX_STATE = state;
                        if (state >= 8) {
                            /* match: a plain read; a volatile one changes the code size. */
                            ushort received = master_rx_state;
                            pack_dispatch_frame(master_rx_frame, (uchar)state);
                            MASTER_RX_STATE = 0;
                        }
                        if (MASTER_RX_STATE > 300)
                            MASTER_RX_STATE = 0;
                        break;
                    }
                    protocol_idle_ticks = 0;
                }
                if (pack_address) {
                    if (master_silence_ticks++ >= 1200) {
                        master_silence_ticks = 1200;
                        protection_flag_bytes[6] |= 8;
                        protection_flag_bytes[6] |= 0x10;
                        GPIO_ResetBits(&(*(volatile uchar *)0x40011000), 0x100);
                        pc8_output_state = 0;
                        GPIO_ResetBits(&(*(volatile uchar *)0x40010800), 0x8000);
                        pa15_output_state = 0;
                        GPIO_ResetBits(&(*(volatile uchar *)0x40010C00), 8);
                        pb3_output_state = 0;
                        limit_flag_bytes[2] |= 1;
                    } else {
                        limit_flag_bytes[2] &= ~1;
                    }
                }
                protocol_idle_ticks++;
            }
            task_heartbeat_ticks[2] = 0;
            (*(ushort *)(task_tbl + 52)) = 0;
            (*(ushort *)(task_tbl + 50)) = 50;
        }
    }
}

#undef protocol_stats
#undef protocol_pack

extern uchar inverter_reply_frame[];

/* Builds the 18-byte echo of a register write. The error branch cannot run, because error is
   never set. */
void inverter_reply_register_write(uchar *frame) {
    uchar error = 0, i;
    uint crc;
    for (i = 0; i < 10; i++)
        inverter_reply_frame[i + 2] = 0;
    for (i = 0; i < 4; i++)
        inverter_reply_frame[i + 12] = ((uchar *)frame)[i + 2];
    if (error) {
        inverter_reply_frame[1] = 0x86;
        crc = protocol_crc16(inverter_reply_frame, 16);
        inverter_reply_frame[16] = crc;
        inverter_reply_frame[17] = crc >> 8;
        reply_is_error = 1;
    } else {
        crc = protocol_crc16(inverter_reply_frame, 16);
        inverter_reply_frame[16] = crc;
        inverter_reply_frame[17] = crc >> 8;
    }
}

extern uchar inverter_reply_frame[];

/* Builds the reply to a read of input registers. match: length is never set in this build, and
   no register data is copied into the reply. */
void inverter_reply_input_registers(uchar *frame) {
    ushort i;
    ushort length;
    uchar error = 0;
    uint start, count, crc;
    start = protocol_be16(frame + 2);
    count = protocol_be16(frame + 4);
    if (count > 60 || count == 0)
        error = 1;
    if ((start / 60 + 1) * 60 < start + count)
        error = 1;
    for (i = 0; i < 10; i++)
        inverter_reply_frame[i + 2] = 0;
    for (i = 0; i < 4; i++)
        inverter_reply_frame[i + 12] = ((uchar *)frame)[i + 2];
    if (error != 1) {
        for (i = 0; i < 120; i++)
            protocol_clear[i] = 0;
        if (length > 150)
            length = 150;
        crc = protocol_crc16(inverter_reply_frame, length);
        inverter_reply_frame[length] = crc;
        inverter_reply_frame[length + 1] = crc >> 8;
    } else {
        inverter_reply_frame[1] = 132;
        crc = protocol_crc16(inverter_reply_frame, 16);
        inverter_reply_frame[16] = crc;
        inverter_reply_frame[17] = crc >> 8;
        reply_is_error = 1;
    }
}

extern uchar inverter_reply_frame[];

/* Builds the reply to a read of holding registers. match: length is never set in this build,
   and no register data is copied into the reply. */
void inverter_reply_register_read(uchar *frame) {
    ushort i;
    ushort length;
    uchar error = 0;
    uint start, count, crc;
    start = protocol_be16(frame + 2);
    count = protocol_be16(frame + 4);
    if (count > 60 || count == 0)
        error = 1;
    if ((start / 60 + 1) * 60 < start + count)
        error = 1;
    for (i = 0; i < 10; i++)
        inverter_reply_frame[i + 2] = 0;
    for (i = 0; i < 4; i++)
        inverter_reply_frame[i + 12] = ((uchar *)frame)[i + 2];
    if (error != 1) {
        for (i = 0; i < 120; i++)
            protocol_clear[i] = 0;
        if (length > 150)
            length = 150;
        crc = protocol_crc16(inverter_reply_frame, length);
        inverter_reply_frame[length] = crc;
        inverter_reply_frame[length + 1] = crc >> 8;
    } else {
        inverter_reply_frame[1] = 131;
        crc = protocol_crc16(inverter_reply_frame, 16);
        inverter_reply_frame[16] = crc;
        inverter_reply_frame[17] = crc >> 8;
        reply_is_error = 1;
    }
}

extern uchar polled_peer;
extern uchar inverter_reply_length;
extern ushort os_task_dly_idx;
extern uchar master_tx_frame[];
extern uchar inverter_reply_frame[];

/* Checks an 8-byte Modbus request, builds the reply for its function code and sends it. A
   broadcast write gets no reply. Replies are limited to 150 bytes. */
void inverter_dispatch_frame(byte *frame) {
    uchar mine = 0;
    uchar ok = 0;
    uint crc;
    uint i;

    crc = protocol_crc16(frame, 6);
    inverter_request_crc = crc;
    if ((crc & 0xff) == frame[7] && frame[6] == crc >> 8)
        ok = 1;
    if (ok == 1) {
        if (frame[0] == polled_peer || frame[0] == 0)
            mine = 1;
        if (mine == 1) {
            inverter_reply_frame[0] = polled_peer;
            inverter_reply_frame[1] = frame[1];
            if (frame[1] >= BMS_MODBUS_READ_HOLDING_REGISTERS &&
                frame[1] <= BMS_MODBUS_WRITE_SINGLE_REGISTER) {
                if (frame[1] == BMS_MODBUS_READ_HOLDING_REGISTERS)
                    inverter_reply_register_read(frame);
                else if (frame[1] == BMS_MODBUS_READ_INPUT_REGISTERS)
                    inverter_reply_input_registers(frame);
                else if (frame[1] == BMS_MODBUS_WRITE_SINGLE_REGISTER) {
                    inverter_reply_register_write(frame);
                    if (frame[0] == 0)
                        reply_suppressed = 1;
                } else
                    reply_suppressed = 1;
            } else
                reply_suppressed = 1;
            if (reply_suppressed == 1) {
                reply_suppressed = 0;
                return;
            }
            if (inverter_reply_frame[1] == BMS_MODBUS_WRITE_SINGLE_REGISTER)
                inverter_reply_length = 0x12;
            else
                inverter_reply_length = inverter_reply_frame[15] * 2 + 0x12;
            if (reply_is_error == 1) {
                inverter_reply_length = 0x12;
                reply_is_error = 0;
            }
            if (inverter_reply_length > 0x96)
                inverter_reply_length = 0x96;
            for (i = 0; i < inverter_reply_length; i = i + 1 & 0xff)
                master_tx_frame[i] = inverter_reply_frame[i];
            board_set_pa8(1);
            os_task_delay((uint)(byte)os_task_dly_idx, 3, 5);
            serial_send(0, master_tx_frame, inverter_reply_length);
        }
    }
}

extern uchar inverter_reply_frame[];

/* Like inverter_reply_input_registers, but it does not clear the register buffer. match: length
   is never set. */
void inverter_reply_read_error(uchar *frame) {
    ushort i;
    ushort length;
    uchar error = 0;
    uint start, count, crc;
    start = protocol_be16(frame + 2);
    count = protocol_be16(frame + 4);
    if (count > 60 || count == 0)
        error = 1;
    if ((start / 60 + 1) * 60 < start + count)
        error = 1;
    for (i = 0; i < 10; i++)
        inverter_reply_frame[i + 2] = 0;
    for (i = 0; i < 4; i++)
        inverter_reply_frame[i + 12] = ((uchar *)frame)[i + 2];
    if (error != 1) {

        if (length > 150)
            length = 150;
        crc = protocol_crc16(inverter_reply_frame, length);
        inverter_reply_frame[length] = crc;
        inverter_reply_frame[length + 1] = crc >> 8;
    } else {
        inverter_reply_frame[1] = 132;
        crc = protocol_crc16(inverter_reply_frame, 16);
        inverter_reply_frame[16] = crc;
        inverter_reply_frame[17] = crc >> 8;
        reply_is_error = 1;
    }
}

extern uchar capacity_voltage_hold_active, settings_initialized, all_packs_undervoltage, all_packs_overvoltage, peer_mode_one_summary, peer_mode_two_summary, pack_address,
    displayed_soc;
extern ushort model_current_class, system_soc, measurement_rated_capacity;
extern float system_rated_capacity;
#define ABS(x) ((x) >= 0 ? (x) : -(x))
extern ushort own_scaled_soc;
extern uchar peer_auxiliary_state_present;

/* Scales this pack's own state of charge for the model's current class, then works out the
   totals for the whole system. Pack 0 adds up rated capacity, averages the scaled state of
   charge of the packs taking part, and moves the published value one percent at a time. The
   other packs publish their own values. */
void pack_update_summary(void) {
    uchar n = 0;
    int cur = 0;
    ushort cnt;
    uchar nalarm;
    uchar nprot;
    ushort soc = 0;
    ushort sum;
    uchar i;
    short d;
    ushort lim;
    uchar address;

    if (pack_address > 6)
        pack_address = 5;
    /* 4011 (5.06u6) keeps this store of a value just tested; 4010's 5.06u3 dropped it */
    if (pack_address == 0)
        pack_address = 0;
    /* 4010: the display scaling now runs first, on the pack's own state of charge */
    mean_soc = displayed_soc;
    if (mean_soc > 100)
        mean_soc = 100;
    if (model_current_class & 1) {
        if (mean_soc > 9) {
            if (mean_soc >= 96)
                soc = 100;
            else
                soc = 4 + ((mean_soc - 9) * 283 >> 8);
        } else if (mean_soc == 0)
            soc = 0;
        else
            soc = 4 - ((9 - mean_soc) * 114 >> 8);
    } else if (model_current_class & 2) {
        if (mean_soc > 15) {
            if (mean_soc >= 95)
                soc = 100;
            else
                soc = 4 + ((mean_soc - 15) * 307 >> 8);
        } else if (mean_soc == 0)
            soc = 0;
        else
            soc = 4 - ((15 - mean_soc) * 68 >> 8);
    } else if (model_current_class & 4) {
        if (mean_soc > 4) {
            if (mean_soc >= 97)
                soc = 100;
            else
                soc = 4 + ((mean_soc - 4) * 266 >> 8); /* 4010: was 264 */
        } else if (mean_soc == 0)
            soc = 0;
        else
            soc = 4 - ((4 - mean_soc) * 299 >> 8);
    }
    if (soc >= 100)
        soc = 100;
    own_scaled_soc = soc;
    if (pack_address == 0) {
        if (absent_peer_clear_ticks++ > 500) {
            absent_peer_clear_ticks = 0;
            for (i = 1; i < 6; i++) {
                if (protocol_pack[i].reply_seen == 0)
                    memset(&protocol_pack[i], 0, sizeof(protocol_pack[i]));
            }
        }
        cnt = 0;
        nalarm = 0;
        nprot = 0;
        rated_capacity_sum = 0;
        sum = 0;
        unflagged_pack_count = 0;
        for (i = 0; i < 6; i++) {
            if (protocol_pack[i].participation_state) {
                rated_capacity_sum += protocol_pack[i].rated_capacity;
                sum += protocol_pack[i].soc_secondary;
                n++;
                cur += protocol_pack[i].pack_current;
            }
            if (protocol_pack[i].participation_state) {
                cnt++;
                if (((protocol_pack[i].voltage_current_limit_flags & 8) == 8) ||
                    ((protocol_pack[i].voltage_current_limit_flags & 2) == 2) ||
                    ((protocol_pack[i].voltage_current_protection_flags & 8) == 8) ||
                    ((protocol_pack[i].voltage_current_protection_flags & 2) == 2) ||
                    ((protocol_pack[i].reserved_134 & 8) == 8) ||
                    ((protocol_pack[i].reserved_132 & 2) == 2)) {
                    nalarm++;
                    if (((protocol_pack[i].voltage_current_limit_flags & 8) == 8) || ((protocol_pack[i].voltage_current_limit_flags & 2) == 2))
                        protocol_pack[i].reserved_134 =
                            protocol_pack[i].voltage_current_limit_flags;
                    if (((protocol_pack[i].voltage_current_protection_flags & 8) == 8) || ((protocol_pack[i].voltage_current_protection_flags & 2) == 2))
                        protocol_pack[i].reserved_132 =
                            protocol_pack[i].voltage_current_protection_flags;
                }
                if (((protocol_pack[i].voltage_current_limit_flags & 4) == 4) ||
                    ((protocol_pack[i].voltage_current_limit_flags & 1) == 1) ||
                    ((protocol_pack[i].voltage_current_protection_flags & 4) == 4) ||
                    ((protocol_pack[i].voltage_current_protection_flags & 1) == 1) ||
                    ((protocol_pack[i].capacity_latch_flags & 2) == 2) || /* 4011 */
                    ((protocol_pack[i].reserved_134 & 4) == 4) ||
                    ((protocol_pack[i].reserved_132 & 1) == 1)) {
                    nprot++;
                    if (((protocol_pack[i].voltage_current_limit_flags & 4) == 4) || ((protocol_pack[i].voltage_current_limit_flags & 1) == 1))
                        protocol_pack[i].reserved_134 =
                            protocol_pack[i].voltage_current_limit_flags;
                    if (((protocol_pack[i].voltage_current_protection_flags & 4) == 4) || ((protocol_pack[i].voltage_current_protection_flags & 1) == 1))
                        protocol_pack[i].reserved_132 =
                            protocol_pack[i].voltage_current_protection_flags;
                }
                if (!((protocol_pack[i].output_status_flags & 2) == 2) &&
                    !((protocol_pack[i].output_status_flags & 4) == 4))
                    unflagged_pack_count++;
            }
        }
        if (cnt == 0) /* 4011 */
            cnt = 1;
        if (nalarm >= cnt) {
            all_packs_undervoltage = 1;
            all_packs_overvoltage = 0;
        } else
            all_packs_undervoltage = 0;
        if (nprot >= cnt) {
            all_packs_overvoltage = 1;
            all_packs_undervoltage = 0;
        } else
            all_packs_overvoltage = 0;
        if (n == 0) { /* 4011: no longer also when settings_initialized is clear */
            system_rated_capacity = measurement_rated_capacity;
            soc = own_scaled_soc;
        } else {
            system_rated_capacity = rated_capacity_sum;
            soc = sum / n;
        }
        if ((peer_mode_two_summary == 1 && last_system_soc == 100) ||
            (peer_mode_one_summary == 1 && last_system_soc == 0)) {
            system_soc = last_system_soc;
        } else {
            d = soc - system_soc;
            if (ABS(d) > 1 || soc_slew_active == 1) {
                if (soc_slew_active == 0) {
                    system_soc = d / ABS(d) + system_soc;
                    soc_slew_active = 1;
                    soc_slew_ticks = 0;
                } else if (soc_slew_active == 1) {
                    if (ABS(d) > 5)
                        lim = 1200;
                    else if (ABS(d) > 1)
                        lim = 1500;
                    else
                        lim = 6000;
                    if (cur > 5000 && d < 0)
                        soc_slew_ticks = 0;
                    else if (cur < -5000 && d > 0)
                        soc_slew_ticks = 0;
                    if (soc_slew_ticks++ > lim) {
                        system_soc = d / ABS(d) + system_soc;
                        soc_slew_ticks = 0;
                    }
                    if (soc == system_soc)
                        soc_slew_active = 0;
                }
            } else {
                system_soc = soc;
                soc_slew_active = 0;
                soc_slew_ticks = 0;
            }
            last_system_soc = system_soc;
        }
    } else {
        all_packs_undervoltage = 1;
        all_packs_overvoltage = 1;
        system_rated_capacity = measurement_rated_capacity;
        system_soc = soc;
    }
    if (system_soc >= 100) {
        if (peer_auxiliary_state_present == 0)
            system_soc = 100;
        else
            system_soc = 99;
    }
}

extern uchar staged_reconnect_request;
void pack_update_peer_participation_flags(void);
#define FL(i) (&protocol_flags[i].word.bits)
extern uchar balance_mode, peer_hold_flags[];

/* Decides which packs may connect. Pack 0 finds the lowest voltage among the packs without
   blocking flags and connects packs that lie within a window around it; the window depends
   on the current for each connected pack. While no pack is connected it lets the lowest one
   start and holds off packs that are too high. A staged reconnect request first disconnects
   every pack and then connects them again from the lowest voltage up. The control flags it
   sets are sent to the others, which act on the flags they receive. */
void pack_balance_and_control(void) {
    uchar i;
    uchar j;
    ushort low;

    uint minimum;
    uchar any_unphased = 0;
    uint selected = 0;
    uchar count = 1;
    uchar active = 0;
    int current;

    if (pack_address != 0) {
        if (FL(pack_address)->connect) {
            FL(pack_address)->connect = 0;
            protection_flag_bytes[6] &= ~8;
            protection_flag_bytes[6] &= ~0x10;
        }
        if (FL(pack_address)->connect_discharging) {
            FL(pack_address)->connect_discharging = 0;
            protection_flag_bytes[6] &= ~8;
            protection_flag_bytes[6] &= ~0x10;
        }
        if (FL(pack_address)->disconnect) {
            FL(pack_address)->disconnect = 0;
            protection_flag_bytes[6] |= 8;
            protection_flag_bytes[6] |= 0x10;
            GPIO_ResetBits((void *)0x40011000, 0x100);
            pc8_output_state = 0;
            GPIO_ResetBits((void *)0x40010800, 0x8000);
            pa15_output_state = 0;
            GPIO_ResetBits((void *)0x40010C00, 8);
            pb3_output_state = 0;
        }

        if (FL(pack_address)->disconnect_second) {
            FL(pack_address)->disconnect_second = 0;
            protection_flag_bytes[6] |= 8;
            protection_flag_bytes[6] |= 0x10;
            GPIO_ResetBits((void *)0x40011000, 0x100);
            pc8_output_state = 0;
            GPIO_ResetBits((void *)0x40010800, 0x8000);
            pa15_output_state = 0;
            GPIO_ResetBits((void *)0x40010C00, 8);
            pb3_output_state = 0;
        }

        if (FL(pack_address)->charge_hold && (protection_flag_bytes[6] & 1)) {
            FL(pack_address)->charge_hold = 0;
            protection_flag_bytes[6] |= 2;
        }
    } else if (output_settle_ticks++ < 2000) {
        protection_flag_bytes[6] |= 8;
        protection_flag_bytes[6] |= 0x10;
    } else {
        output_settle_ticks = 2000;
        if (output_enable_delay >= 25) {
            if ((limit_flag_bytes[2] & 0x10) || (limit_flag_bytes[2] & 2) ||
                (limit_flag_bytes[2] & 8) || (protection_flag_bytes[4] & 0x20))
                balance_active = 0;
            /* 4011: a balance request latches until the sequence ends */
            if (staged_reconnect_request == 1)
                balance_request = 1;
            if (balance_request == 1) {
                balance_active = 0;
                balance_start_ticks = 60000;
                if (reconnect_stage == 0) {
                    protection_flag_bytes[6] |= 8;
                    protection_flag_bytes[6] |= 0x10;
                    for (i = 1; i < 5; i++) { /* 4011: five peers, was six */
                        FL(i)->connect = 0;
                        FL(i)->connect_discharging = 0;
                        FL(i)->disconnect = 1;
                        FL(i)->disconnect_second = 1;
                        FL(i)->write_pending = 1;
                    }
                    reconnect_wait_ticks = 0;
                    reconnect_stage = 1;
                } else if (reconnect_stage == 1) {
                    for (i = 1; i < 5; i++) {
                        if (FL(i)->write_pending)
                            return;
                    }
                    if (reconnect_wait_ticks++ >= 2000) { /* 4011: was 4000 */
                        reconnect_wait_ticks = 0;
                        reconnect_stage = 2;
                    }
                } else if (reconnect_stage == 2) {
                    if (measurement_pack_voltage >= 25000)
                        low = measurement_pack_voltage;
                    else
                        low = 25000;
                    for (i = 0; i < 5; i++) {
                        if (protocol_pack[i].pack_voltage < low &&
                            protocol_pack[i].pack_voltage >= 25000)
                            low = protocol_pack[i].pack_voltage;
                    }
                    if ((int)(auxiliary_voltage_reading - measurement_pack_voltage) < 2500 &&
                        (low == measurement_pack_voltage || low == 25000)) {
                        protection_flag_bytes[6] &= ~8;
                        protection_flag_bytes[6] &= ~0x10;
                    } else {
                        for (i = 1; i < 5; i++) {
                            if (protocol_pack[i].pack_voltage == low &&
                                (int)(auxiliary_voltage_reading - protocol_pack[i].pack_voltage) < 2500) {
                                FL(i)->connect = 1;
                                FL(i)->write_pending = 1;
                                FL(i)->disconnect = 0;
                                FL(i)->disconnect_second = 0;
                            }
                        }
                    }
                    reconnect_stage = 3;
                } else if (reconnect_stage == 3) {
                    if (measurement_pack_voltage >= 25000)
                        low = measurement_pack_voltage;
                    else
                        low = 25000;
                    for (i = 0; i < 5; i++) {
                        if (protocol_pack[i].pack_voltage < low &&
                            protocol_pack[i].pack_voltage >= 25000)
                            low = protocol_pack[i].pack_voltage;
                    }
                    if ((int)(auxiliary_voltage_reading - measurement_pack_voltage) < 2500 &&
                        (low == measurement_pack_voltage || low == 25000)) {
                        protection_flag_bytes[6] &= ~8;
                        protection_flag_bytes[6] &= ~0x10;
                    } else {
                        for (i = 1; i < 5; i++) {
                            if (protocol_pack[i].pack_voltage == low &&
                                (int)(auxiliary_voltage_reading - protocol_pack[i].pack_voltage) < 2500) {
                                if (i != last_connected_pack) {
                                    FL(i)->connect = 1;
                                    FL(i)->write_pending = 1;
                                    FL(i)->disconnect = 0;
                                    FL(i)->disconnect_second = 0;
                                    last_connected_pack = i;
                                } else if (protocol_pack[i].voltage_current_protection_flags & 0xa) {
                                    FL(i)->connect = 1;
                                    FL(i)->write_pending = 1;
                                    FL(i)->disconnect = 0;
                                    FL(i)->disconnect_second = 0;
                                }
                            }
                        }
                    }
                    if (staged_reconnect_request == 0)
                        reconnect_stage = 4;
                } else {
                    protection_flag_bytes[6] |= 8;
                    protection_flag_bytes[6] |= 0x10;
                    for (i = 1; i < 5; i++) {
                        FL(i)->connect = 0;
                        FL(i)->connect_discharging = 0;
                        FL(i)->disconnect = 1;
                        FL(i)->disconnect_second = 1;
                        FL(i)->write_pending = 1;
                    }
                    if (++balance_stop_ticks >= 2000) {
                        balance_stop_ticks = 0;
                        balance_request = 0;
                        reconnect_stage = 0;
                    }
                }
            } else {
                reconnect_stage = 0;
                staged_reconnect_request = 0;
                if (protocol_pack[0].participation_state != 0)
                    active++;
                for (i = 1; i < 5; i++) {
                    if (protocol_pack[i].auxiliary_voltage < -5000) {
                        for (j = 1; j < 5; j++) {
                            FL(j)->disconnect = 0;
                            FL(j)->disconnect_second = 0;
                            FL(j)->connect = 0;
                            FL(j)->connect_discharging = 0;
                            FL(j)->write_pending = 1;
                        }
                        protection_flag_bytes[6] |= 8;
                        protection_flag_bytes[6] |= 0x10;
                        reverse_auxiliary_voltage = 1;
                    }
                    if (protocol_pack[i].reply_seen == 1)
                        count++;
                    if (protocol_pack[i].participation_state != 0)
                        active++;
                }
                if (count > 6)
                    count = 6;
                /* 4011: a pack that nobody joins rests once its auxiliary voltage is high */
                if (balance_start_ticks++ <= 60000) {
                    if (active == 0 && auxiliary_voltage_reading >= 54000)
                        return;
                } else
                    balance_start_ticks = 60000;
                if (reverse_auxiliary_voltage != 1) {
                    minimum = 0xffff;
                    current = 0;
                    for (i = 0; i < count; i++) {
                        if (protocol_pack[i].pack_voltage < minimum &&
                            protocol_pack[i].reply_seen == 1 &&
                            (protocol_pack[i].voltage_current_protection_flags & 0x2a) == 0 &&
                            (protocol_pack[i].temperature_protection_flags & 0x7a) == 0 &&
                            (protocol_pack[i].extended_limit_flags & 0x12) == 0 &&
                            (protocol_pack[i].hardware_fault_flags & 0x7c) == 0 &&
                            protocol_pack[i].pack_voltage != 0)
                            minimum = protocol_pack[i].pack_voltage;
                        current += protocol_pack[i].pack_current;
                    }
                    if (count == 1 || minimum == 0xffff)
                        minimum = protocol_pack[0].pack_voltage;
                    for (i = 0; i < count; i++) {
                        if (protocol_pack[i].output_phase_toggle == 0 &&
                            protocol_pack[i].reply_seen == 1 &&
                            protocol_pack[i].pack_voltage != 0)
                            any_unphased = 1;
                        if (balance_active == 0 && any_unphased == 0) {
                            FL(i)->disconnect = 0;
                            FL(i)->disconnect_second = 0;
                            if (current <= active * 1000 && current >= active * -1000) {
                                if (protocol_pack[i].pack_voltage < minimum + 1000 &&
                                    (int)protocol_pack[i].pack_voltage > (int)(minimum - 1000) &&
                                    (((protocol_pack[i].capacity_latch_flags & 8) == 8) ||
                                  ((protocol_pack[i].capacity_latch_flags & 0x10) == 0x10))) {
                                    FL(i)->connect = 1;
                                    FL(i)->write_pending = 1;
                                }
                            } else if (current > active * 1000) {
                                if (protocol_pack[i].pack_voltage < minimum + 500 &&
                                    (int)protocol_pack[i].pack_voltage > (int)(minimum - 1000) &&
                                    (((protocol_pack[i].capacity_latch_flags & 8) == 8) ||
                                  ((protocol_pack[i].capacity_latch_flags & 0x10) == 0x10))) {
                                    FL(i)->connect = 1;
                                    FL(i)->write_pending = 1;
                                }
                            } else if (current < active * -1000 &&
                                       protocol_pack[i].pack_voltage < minimum + 1000 &&
                                       (int)protocol_pack[i].pack_voltage > (int)(minimum - 500) &&
                                       (((protocol_pack[i].capacity_latch_flags & 8) == 8) ||
                                  ((protocol_pack[i].capacity_latch_flags & 0x10) == 0x10))) {
                                FL(i)->connect_discharging = 1;
                                FL(i)->write_pending = 1;
                            }
                        }
                    }
                    if (balance_active == 1) {
                        if (balance_hold_ticks++ >= 4000 ||
                            ((protection_flag_bytes[0] & 0x40) && balance_hold_ticks >= 2000)) {
                            balance_hold_ticks = 0;
                            balance_active = 0;
                            for (i = 0; i < count; i++)
                                FL(i)->start_precharge = 0;
                        }
                    } else
                        balance_hold_ticks = 0;
                    if (any_unphased == 1 && balance_active == 0) { /* 4011: no longer needs active == 0 */
                        balance_active = any_unphased;
                        for (i = 0; i < count; i++) {
                            if (protocol_pack[i].reply_seen == 1) {
                                if (protocol_pack[i].pack_voltage == minimum) {
                                    FL(i)->lowest_voltage = 1;
                                    FL(i)->start_precharge = 1;
                                    FL(i)->connect = 1;
                                    FL(i)->disconnect = 0;
                                    FL(i)->disconnect_second = 0;
                                    FL(i)->write_pending = 1;
                                } else {
                                    FL(i)->lowest_voltage = 0;
                                    if ((protocol_pack[i].voltage_current_protection_flags & 0x2a) == 0 &&
                                        (protocol_pack[i].temperature_protection_flags & 0x7a) == 0 &&
                                        (protocol_pack[i].extended_limit_flags & 0x12) == 0 &&
                                        (protocol_pack[i].hardware_fault_flags & 0x7c) == 0) {
                                        FL(i)->start_precharge = 1;
                                        FL(i)->connect = 1;
                                        FL(i)->disconnect = 0;
                                        FL(i)->disconnect_second = 0;
                                        FL(i)->write_pending = 1;
                                    } else {
                                        FL(i)->start_precharge = 0;
                                        FL(i)->connect = 0;
                                        FL(i)->disconnect = 1;
                                        FL(i)->disconnect_second = 0;
                                        FL(i)->write_pending = 1;
                                    }
                                }
                            } else {
                                FL(i)->connect = 0;
                                FL(i)->connect_discharging = 0;
                                FL(i)->disconnect = 1;
                                FL(i)->disconnect_second = 1;
                                FL(i)->write_pending = 1;
                            }
                            if (balance_mode == 1 || (protection_flag_bytes[4] & 0x20)) {
                                FL(i)->connect = 0;
                                FL(i)->connect_discharging = 0;
                                FL(i)->disconnect = 1;
                                FL(i)->disconnect_second = 1;
                                FL(i)->write_pending = 1;
                            }
                        }
                    } else if (any_unphased == 0) {
                        selected = minimum; /* 4011: was the own pack voltage when none was selected */
                        for (i = 0; i < count; i++) {
                            ushort v = protocol_pack[i].pack_voltage;
                            if (v < selected && protocol_pack[i].participation_state == 1)
                                selected = v;
                        }
                        for (i = 0; i < count; i++) {
                            if (protocol_pack[i].pack_voltage > selected + 4000) {
                                high_voltage_peer_ticks[i]++;
                                if (high_voltage_peer_ticks[i] >= 2000) {
                                    high_voltage_peer_ticks[i] = 2000;
                                    /* match: an unread read of held (gives the start_precharge test below its registers) */
                                    { uint z; z = (uint)(FL(i)->held); }
                                    if (((protocol_pack[i].output_status_flags & 4) == 4) ||
                                        ((protocol_pack[i].output_status_flags & 2) == 2)) {
                                        FL(i)->connect = 0;
                                        FL(i)->connect_discharging = 0;
                                        FL(i)->disconnect = 1;
                                        FL(i)->disconnect_second = 1;
                                        FL(i)->write_pending = 1;
                                    }
                                }
                            } else {
                                high_voltage_peer_ticks[i] = 0;
                                if (peer_hold_flags[i] != 0) {
                                    if (((protocol_pack[i].output_status_flags & 4) == 4) ||
                                        ((protocol_pack[i].output_status_flags & 2) == 2)) {
                                        FL(i)->connect = 0;
                                        FL(i)->connect_discharging = 0;
                                        FL(i)->disconnect = 1;
                                        FL(i)->disconnect_second = 1;
                                        FL(i)->held = 1;
                                        FL(i)->write_pending = 1;
                                    }
                                } else {
                                    FL(i)->held = 0;
                                }
                            }
                            if (FL(i)->start_precharge)
                                FL(i)->start_precharge = 0;
                            if (protocol_pack[i].pack_voltage == minimum)
                                FL(i)->lowest_voltage = 1;
                            else
                                FL(i)->lowest_voltage = 0;
                            if ((balance_mode == 1 || (protection_flag_bytes[4] & 0x20)) &&
                                (((protocol_pack[i].output_status_flags & 4) == 4) ||
                                 ((protocol_pack[i].output_status_flags & 2) == 2))) {
                                FL(i)->connect = 0;
                                FL(i)->connect_discharging = 0;
                                FL(i)->disconnect = 1;
                                FL(i)->disconnect_second = 1;
                                FL(i)->write_pending = 1;
                            }
                        }
                    }
                    if (FL(pack_address)->disconnect || FL(pack_address)->disconnect_second) {
                        FL(pack_address)->disconnect = 0;
                        FL(pack_address)->disconnect_second = 0;
                        protection_flag_bytes[6] |= 8;
                        protection_flag_bytes[6] |= 0x10;
                        GPIO_ResetBits((void *)0x40011000, 0x100);
                        pc8_output_state = 0;
                        GPIO_ResetBits((void *)0x40010800, 0x8000);
                        pa15_output_state = 0;
                        GPIO_ResetBits((void *)0x40010C00, 8);
                        pb3_output_state = 0;
                    } else if (FL(pack_address)->connect || FL(pack_address)->connect_discharging) {
                        FL(pack_address)->connect = 0;
                        FL(pack_address)->connect_discharging = 0;
                        protection_flag_bytes[6] &= ~8;
                        protection_flag_bytes[6] &= ~0x10;
                    }
                    pack_update_peer_participation_flags();
                    /* match: an unread test of the pack address (address and value registers of the charge_hold test) */
                    { unsigned int z; z = (unsigned int)(pack_address == 0); }
                    if (FL(pack_address)->charge_hold && (protection_flag_bytes[6] & 1)) {
                        FL(pack_address)->charge_hold = 0;
                        protection_flag_bytes[6] |= 2;
                    }
                }
            }
        }
    }
}
