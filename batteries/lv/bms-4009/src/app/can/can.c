/* CAN: CAN1 to the inverter and CAN2 between the packs of a stack. CAN1 carries a cycle of
   status frames and the inverter's requests; CAN2 carries the pack coordination, register
   and firmware relay messages.
   4009: new. The set-up and send routines follow the common ALIENTEK CAN example, for both
   controllers, with extended identifiers.
   name: I use descriptive names. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast -DSTM32F10X_CL -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x */
/* at: can2_send 0x0802B088, can1_send 0x0802B0E8, can1_send_status_frame 0x0802B146, can1_send_peer_frame 0x0802B3C8, can1_send_heartbeat 0x0802B90C, can1_transmit_task 0x0802B938, can_handle_update_command 0x0802B98A, can1_send_update_reply 0x0802BD98, can1_receive 0x0802BE00, can1_task 0x0802C27C, can2_send_date 0x0802C2C4, can2_send_heartbeat 0x0802C306, can2_receive_relay_ack 0x0802C362, can2_receive 0x0802C3FC, can2_send_command 0x0802C790, can2_poll_peers 0x0802C7FA, can2_task 0x0802C910, can2_send_own_frame 0x0802C93C, can2_send_update_reply 0x0802CD34, can2_receive_update 0x0802CDDE, can2_send_ack 0x0802CEEA, can2_slave_receive 0x0802CF26, can2_slave_poll 0x0802D004, can2_stack_task 0x0802D0D8, can_send_frame 0x0802D178, can_load_inverter_settings 0x0802D1C6, can_task 0x0802D660 */
/* at: can_reply_frames 0x20000630, can_update_receiving 0x20000631, can_reply_pending 0x20000632, can_update_done 0x20000633, can_tx_dlc 0x20000634, can_frame_index 0x20000635, can_peer_dlc 0x20000636, can_peer_index 0x20000637, can_peer_frame 0x20000638, can_peer_calibration_step 0x20000639, can_peer_slow_count 0x2000063A, can1_phase 0x2000063B, can_block_count 0x2000063C, can_rx_index 0x2000063D, can_rx_error 0x2000063E, can2_date_target 0x2000063F, can2_rx_index 0x20000640, can2_peer 0x20000641, can2_phase 0x20000642, can2_own_dlc 0x20000643, can2_own_frame 0x20000644, can2_update_error 0x20000645, can2_update_index 0x20000646, can2_hold_count 0x20000647, can2_release_count 0x20000648, can2_slave_phase 0x20000649, can_hold_ticks 0x2000064A, can2_heartbeat_timeout 0x2000064C, can_reply_length 0x2000064E, can1_heartbeat_count 0x20000650, can1_heartbeat_ticks 0x20000652, can_last_block 0x20000654, can_rx_length 0x20000656, can_rx_frames 0x20000658, can_rx_sequence 0x2000065A, can_update_timeout 0x2000065C, can2_heartbeat_count 0x2000065E, can2_rx_length 0x20000660, can2_rx_frames 0x20000662, can2_update_length 0x20000664, can2_update_frames 0x20000666, can2_update_sequence 0x20000668, can2_slave_heartbeat_ticks 0x2000066A, can2_update_timeout 0x2000066C, can_startup_ticks 0x2000066E, can_startup_done 0x20000670, can_inverter_flags 0x20000672, can_tx_id 0x20000674, can_peer_id 0x20000678, can_update_size 0x2000067C, can_update_crc 0x20000680, can_update_received 0x20000684, can2_command_id 0x20000688, can2_own_id 0x2000068C, can2_ack_id 0x20000690, can_relay_id 0x20000694, date_setting 0x20000698, can_frame_data 0x2000069F, can_peer_data 0x200006A7, can2_own_data 0x200006AF, can_reply 0x20004954, can_update_rx 0x20004968, can2_rx_buffer 0x20004A70, can2_peer_ticks 0x20004AA2, can2_update_rx 0x20004AAE */
/* at: CAN_Transmit 0x080306AC, CAN_TransmitStatus 0x08030762 */
/* at: published_status_word 0x20000566, published_fault_word 0x20000568, update_acknowledged 0x200000F5, coordination_reply_enable 0x200000EB, update_comm_hold 0x200000E9, master_update_block_ready 0x200000EA, update_block_ready 0x200000ED, pack_address 0x20000191, update_idle_ticks 0x200000F8, reply_enable_ticks 0x200000FA, firmware_update_payload 0x200019D1, coordination_hold 0x200000B7, heating_inhibit 0x200000B9, staged_reconnect_request 0x200000E4, update_request 0x200000F4, update_start_request 0x200000FE, fw_length_ready 0x200000F1, restart_request 0x20000100, coordination_register_5 0x2000010A, measurement_rated_capacity 0x200001B2, all_peers_ready 0x200000B8, update_mode 0x200000EC, protocol_timers 0x20000B94, pack_states 0x20003FBA, polled_peer 0x20000053, firmware_can_relay_poll 0x08016AF6, GPIO_ReadInputDataBit 0x080314A8, GPIO_ResetBits 0x080314D4, pack_handle_register_write 0x080272AC, update_end_received 0x200000F2, can2_link_active 0x200000B6, pc8_output_state 0x20000060, pb3_output_state 0x20000061, pa15_output_state 0x20000062, update_timeout_ticks 0x200000F6, master_silence_ticks 0x200000E6, protection_flag_bytes 0x20000354, output_enable_delay 0x200000E0, settings_initialized 0x200000DF, task_heartbeat_ticks 0x20000BA0, control_scheduler_words 0x20007AD8, os_flags_pend 0x08032FBC, eeprom_write_word 0x080245A2, eeprom_write_value32 0x080245E8, eeprom_read_word 0x0802457E, limit_thresholds 0x200018BC, protection_thresholds 0x200018EC, current_adc_options 0x20000108, model_current_class 0x20000106, peer_current_excess_threshold 0x200000BC, calibration_marker 0x20000178, shutdown_request_flags 0x200000A7, limit_flag_bytes 0x20000332, protocol_crc16 0x08026D14, firmware_can_ack 0x08016A60, model_code 0x20000084, protocol_pack 0x20003FC6, measurement_current 0x2000015C, system_soc 0x200001B0, measurement_minimum_temperature 0x20000140, system_rated_capacity 0x200001AC, combined_charge_current_limit 0x20000152, combined_discharge_current_limit 0x20000154, rtc_time 0x20000119, calibration_scale_0 0x20000160, calibration_scale_1 0x20000164, calibration_scale_2 0x20000168, calibration_scale_3 0x2000016C, calibration_offset_0 0x20000170, calibration_offset_1 0x20000172, calibration_offset_2 0x20000174, calibration_offset_3 0x20000176 */
#include "../../include/ghidra_types.h"
#include "stm32f10x_can.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_rcc.h"
#include "misc.h"
#include "../../include/bms_peer_types.h"

/* The extended identifier of the CAN1 frames. */
typedef union {
    uint word;
    struct {
        uchar source;
        uchar target;
        ushort command : 5;
        ushort group : 5;
        ushort kind : 3;
        ushort reserved : 3;
    } f;
} CanId;

/* The overcurrent fields of the limit and protection threshold blocks. */
typedef struct {
    short reserved[4];
    short charge_overcurrent;
    short discharge_overcurrent;
} CurrentThresholds;
extern CurrentThresholds limit_thresholds, protection_thresholds;

extern ushort published_status_word, published_fault_word;
extern uchar update_acknowledged;
extern uchar coordination_reply_enable, update_comm_hold, master_update_block_ready, update_block_ready, pack_address;
extern ushort update_idle_ticks, reply_enable_ticks;
extern uchar firmware_update_payload[];
extern uchar coordination_hold, heating_inhibit, staged_reconnect_request, update_request, update_start_request, fw_length_ready;
extern ushort restart_request, coordination_register_5, measurement_rated_capacity;
extern uchar all_peers_ready, update_mode;
extern ushort protocol_timers[];
extern uchar pack_states[][2];
extern uchar polled_peer;
void firmware_can_relay_poll(void);
uchar GPIO_ReadInputDataBit(GPIO_TypeDef *GPIOx, ushort GPIO_Pin);
void GPIO_ResetBits(GPIO_TypeDef *GPIOx, ushort GPIO_Pin);
void pack_handle_register_write(uchar *frame);
extern uchar update_block_ready, update_end_received, can2_link_active, pc8_output_state, pb3_output_state, pa15_output_state;
extern ushort update_timeout_ticks, master_silence_ticks, output_enable_delay;
extern uchar settings_initialized;
extern ushort task_heartbeat_ticks[], control_scheduler_words[];
uint os_flags_pend(ushort);
void can_load_inverter_settings(void);
void eeprom_write_word(ushort addr, ushort value);
void eeprom_write_value32(ushort addr, float value);
ushort eeprom_read_word(ushort addr);
extern ushort current_adc_options, model_current_class, peer_current_excess_threshold;
extern ushort calibration_marker;
extern uchar shutdown_request_flags;
extern volatile uchar protection_flag_bytes[];
extern uchar limit_flag_bytes[];
ushort protocol_crc16(uchar *data, ushort length);
void firmware_can_ack(uchar command, uchar peer);
#include <string.h>
extern uchar model_code[];
extern BmsPeerRecord protocol_pack[];
extern float measurement_current;
extern ushort system_soc;
extern ushort measurement_minimum_temperature;
extern float system_rated_capacity;
extern ushort combined_charge_current_limit, combined_discharge_current_limit;
extern uchar rtc_time[];
extern float calibration_scale_0, calibration_scale_1, calibration_scale_2, calibration_scale_3;
extern short calibration_offset_0, calibration_offset_1, calibration_offset_2, calibration_offset_3;

/* The unit's initialised data, smallest first as armcc places it. */
uchar can_reply_frames = 0;
uchar can_update_receiving = 0;
uchar can_reply_pending = 0;
uchar can_update_done = 0;
uchar can_tx_dlc = 0;
uchar can_frame_index = 0;
uchar can_peer_dlc = 0;
uchar can_peer_index = 0;
uchar can_peer_frame = 0;
uchar can_peer_calibration_step = 0;
uchar can_peer_slow_count = 0;
uchar can1_phase = 0;
uchar can_block_count = 0;
uchar can_rx_index = 0;
uchar can_rx_error = 0;
uchar can2_date_target = 0;
uchar can2_rx_index = 0;
uchar can2_peer = 1;
uchar can2_phase = 0;
uchar can2_own_dlc = 0;
uchar can2_own_frame = 0;
uchar can2_update_error = 0;
uchar can2_update_index = 0;
uchar can2_hold_count = 0;
uchar can2_release_count = 0;
uchar can2_slave_phase = 0;
ushort can_hold_ticks = 0;
ushort can2_heartbeat_timeout = 0;
ushort can_reply_length = 0;
ushort can1_heartbeat_count = 0;
ushort can1_heartbeat_ticks = 0;
ushort can_last_block = 0xff;
ushort can_rx_length = 0;
ushort can_rx_frames = 0;
ushort can_rx_sequence = 0;
ushort can_update_timeout = 0;
ushort can2_heartbeat_count = 0;
ushort can2_rx_length = 0;
ushort can2_rx_frames = 0;
ushort can2_update_length = 0;
ushort can2_update_frames = 0;
ushort can2_update_sequence = 0;
ushort can2_slave_heartbeat_ticks = 0;
ushort can2_update_timeout = 0;
ushort can_startup_ticks = 0;
ushort can_startup_done = 0;
ushort can_inverter_flags[1] = {0};
uint can_tx_id = 0;
uint can_peer_id = 0;
uint can_update_size = 0;
uint can_update_crc = 0;
uint can_update_received = 0;
uint can2_command_id = 0;
uint can2_own_id = 0;
uint can2_ack_id = 0;
uint can_relay_id = 0;
uchar date_setting[7] = {0};
uchar can_frame_data[8] = {0};
uchar can_peer_data[8] = {0};
uchar can2_own_data[8] = {0};

/* Uninitialised data. */
uchar can_reply[20];
uchar can_update_rx[264];
uchar can2_rx_buffer[50];
ushort can2_peer_ticks[6];
uchar can2_update_rx[264];

/* Sends one extended frame on CAN2; returns 1 if the mailbox did not finish in time. */
uchar can2_send(uint id, uchar *msg, uchar len) {
    uchar mbox;
    ushort i = 0;
    CanTxMsg TxMessage;

    TxMessage.StdId = id;
    TxMessage.ExtId = id;
    TxMessage.IDE = CAN_Id_Extended;
    TxMessage.RTR = 0;
    TxMessage.DLC = len;
    for (i = 0; i < len; i++)
        TxMessage.Data[i] = msg[i];
    mbox = CAN_Transmit(CAN2, &TxMessage);
    i = 0;
    while (CAN_TransmitStatus(CAN2, mbox) == CAN_TxStatus_Failed && i < 0xfff)
        i++;
    if (i >= 0xfff)
        return 1;
    return 0;
}

/* Sends one extended frame on CAN1; returns 1 if the mailbox did not finish in time. */
uchar can1_send(uint id, uchar *msg, uchar len) {
    uchar mbox;
    ushort i = 0;
    CanTxMsg TxMessage;

    TxMessage.StdId = id;
    TxMessage.ExtId = id;
    TxMessage.IDE = CAN_Id_Extended;
    TxMessage.RTR = 0;
    TxMessage.DLC = len;
    for (i = 0; i < len; i++)
        TxMessage.Data[i] = msg[i];
    mbox = CAN_Transmit(CAN1, &TxMessage);
    i = 0;
    while (CAN_TransmitStatus(CAN1, mbox) == CAN_TxStatus_Failed && i < 0xfff)
        i++;
    if (i >= 0xfff)
        return 1;
    return 0;
}

/* Sends the next of the eleven CAN1 status frames (group 1: version and model code; group
   2: voltage, current, SOC and temperature, then the capacity; group 3: status and fault
   words, then the limits; group 4: the clock). */
void can1_send_status_frame(void) {
    uchar i = 0;
    ushort voltage = 0;
    ushort value;
    CanId id;

    id.word = 0;
    id.f.source = 0x40;
    id.f.target = 0xa0;
    id.f.kind = 2;
    switch (can_frame_index) {
    case 0:
    case 1:
    case 2:
    case 3:
        id.f.command = can_frame_index;
        id.f.group = 1;
        if (id.f.command == 0) {
            can_frame_data[0] = 0;
            can_frame_data[1] = 0x65;
            can_frame_data[2] = 0x0f;
            can_frame_data[3] = 0xa9;
            for (i = 5; i < 8; i++)
                can_frame_data[i] = 0;
        } else if (id.f.command == 1) {
            for (i = 0; i < 8; i++)
                can_frame_data[i] = model_code[i];
        } else if (id.f.command == 2) {
            for (i = 0; i < 8; i++)
                can_frame_data[i] = model_code[i + 8];
        } else if (id.f.command == 3) {
            for (i = 0; i < 5; i++)
                can_frame_data[i] = model_code[i + 16];
            for (i = 5; i < 8; i++)
                can_frame_data[i] = 0;
        }
        can_tx_id = id.word;
        can_tx_dlc = 8;
        break;
    case 4:
    case 5:
        id.f.command = can_frame_index - 4;
        id.f.group = 2;
        if (id.f.command == 0) {
            for (i = 0; i < 6; i++) {
                if (protocol_pack[i].participation_state == 1)
                    voltage = protocol_pack[i].auxiliary_voltage;
            }
            value = voltage / 10;
            can_frame_data[0] = value >> 8;
            can_frame_data[1] = value;
            value = (int)(measurement_current / 10);
            can_frame_data[2] = value >> 8;
            can_frame_data[3] = value;
            value = system_soc;
            can_frame_data[4] = value >> 8;
            can_frame_data[5] = value;
            value = (measurement_minimum_temperature - 2730) / 10;
            can_frame_data[6] = value >> 8;
            can_frame_data[7] = value;
        } else if (id.f.command == 1) {
            value = system_rated_capacity / 100;
            can_frame_data[0] = value >> 8;
            can_frame_data[1] = value;
            for (i = 2; i < 8; i++)
                can_frame_data[i] = 0;
        }
        can_tx_id = id.word;
        can_tx_dlc = 8;
        break;
    case 6:
    case 7:
        id.f.command = can_frame_index - 6;
        id.f.group = 3;
        if (id.f.command == 0) {
            can_frame_data[0] = published_status_word >> 8;
            can_frame_data[1] = published_status_word;
            can_frame_data[2] = published_fault_word >> 8;
            can_frame_data[3] = published_fault_word;
            can_frame_data[4] = 0;
            can_frame_data[5] = 0;
            can_frame_data[6] = 0;
            can_frame_data[7] = update_acknowledged;
        } else {
            value = limit_thresholds.charge_overcurrent * 100;
            can_frame_data[0] = value >> 8;
            can_frame_data[1] = value;
            value = combined_charge_current_limit;
            can_frame_data[2] = value >> 8;
            can_frame_data[3] = value;
            value = combined_discharge_current_limit;
            can_frame_data[4] = value >> 8;
            can_frame_data[5] = value;
            can_frame_data[6] = 0;
            can_frame_data[7] = update_acknowledged;
        }
        can_tx_id = id.word;
        can_tx_dlc = 8;
        break;
    case 8:
        id.f.command = 0;
        id.f.group = 4;
        can_frame_data[0] = rtc_time[0];
        can_frame_data[1] = rtc_time[1];
        can_frame_data[2] = rtc_time[2];
        can_frame_data[3] = rtc_time[3];
        can_frame_data[4] = rtc_time[4];
        value = rtc_time[5] + 2000;
        can_frame_data[5] = value >> 8;
        can_frame_data[6] = value;
        can_frame_data[7] = 0;
        can_tx_id = id.word;
        can_tx_dlc = 8;
        break;
    default:
        id.f.command = 0;
        id.f.group = 3;
        can_frame_data[0] = published_status_word >> 8;
        can_frame_data[1] = published_status_word;
        can_frame_data[2] = published_fault_word >> 8;
        can_frame_data[3] = published_fault_word;
        can_frame_data[4] = 0;
        can_frame_data[5] = 0;
        can_frame_data[6] = 0;
        can_frame_data[7] = update_acknowledged;
        can_tx_id = id.word;
        can_tx_dlc = 8;
        break;
    }
    if (can_frame_index++ >= 10)
        can_frame_index = 0;
    can1_send(can_tx_id, can_frame_data, can_tx_dlc);
}

/* Sends the next of the 21 CAN1 frames that describe one peer pack (the source byte is the
   peer number plus one), then moves on to the next peer that has replied. Group 10: firmware
   version and identification; 11: cell count, USB class, cycles and reply flag; 12: voltage,
   current, capacities, SOC, temperature and cell extremes (every fourth time, the
   independent voltage); 13: flag bytes, cell voltages, temperatures and, in turn, the
   current calibrations. */
/* The record of the peer whose frames are being sent. Every use derives the pointer again,
   base first and then the index. */
static __forceinline BmsPeerRecord *can_peer_record(void) {
    BmsPeerRecord *p = protocol_pack;
    p += can_peer_index;
    return p;
}

/* Sends one of 21 status frames for one pack record on CAN1, then moves to the next frame.
   After the last frame it moves to the next pack that has a record. Temperatures go out as
   tenths of a degree, with the 2730 offset removed. */
void can1_send_peer_frame(void) {
    uchar i = 0;
    uchar frame;
    uint value;
    CanId id;

    id.word = 0;
    id.f.source = can_peer_index + 1;
    id.f.target = 0xa0;
    id.f.kind = 2;
    frame = can_peer_frame;
    switch (frame) {
    case 0:
    case 1:
    case 2:
    case 3:
        id.f.command = can_peer_frame;
        id.f.group = 10;
        if (id.f.command == 0) {
            can_peer_data[0] = 0;
            can_peer_data[1] = 0;
            can_peer_data[2] = can_peer_record()->firmware_version >> 8;
            can_peer_data[3] = can_peer_record()->firmware_version;
            for (i = 5; i < 8; i++)
                can_peer_data[i] = 0;
        } else if (id.f.command == 1) {
            for (i = 0; i < 8; i++)
                can_peer_data[i] = can_peer_record()->identification[i];
        } else if (id.f.command == 2) {
            for (i = 0; i < 8; i++)
                can_peer_data[i] = can_peer_record()->identification[i + 8];
        } else if (id.f.command == 3) {
            for (i = 0; i < 5; i++)
                can_peer_data[i] = can_peer_record()->identification[i + 16];
            for (i = 5; i < 8; i++)
                can_peer_data[i] = 0;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 4:
        id.f.command = can_peer_frame - 4;
        id.f.group = 11;
        if (id.f.command == 0) {
            can_peer_data[0] = 0;
            can_peer_data[1] = can_peer_record()->cell_count;
            can_peer_data[2] = 0;
            can_peer_data[3] = can_peer_record()->usb_class;
            can_peer_data[4] = can_peer_record()->cycle_count >> 8;
            can_peer_data[5] = can_peer_record()->cycle_count;
            can_peer_data[6] = can_peer_record()->reply_seen >> 8;
            can_peer_data[7] = can_peer_record()->reply_seen;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        id.f.command = can_peer_frame - 8;
        id.f.group = 12;
        if (can_peer_frame == 11 && can_peer_slow_count++ >= 3) {
            can_peer_slow_count = 0;
            id.f.command = 4;
        }
        if (id.f.command == 0) {
            value = can_peer_record()->auxiliary_voltage;
            can_peer_data[0] = value >> 24;
            can_peer_data[1] = value >> 16;
            can_peer_data[2] = value >> 8;
            can_peer_data[3] = value;
            value = can_peer_record()->pack_current;
            can_peer_data[4] = value >> 24;
            can_peer_data[5] = value >> 16;
            can_peer_data[6] = value >> 8;
            can_peer_data[7] = value;
        } else if (id.f.command == 1) {
            can_peer_data[0] = can_peer_record()->pack_voltage >> 8;
            can_peer_data[1] = can_peer_record()->pack_voltage;
            value = can_peer_record()->full_capacity;
            can_peer_data[2] = value >> 24;
            can_peer_data[3] = value >> 16;
            can_peer_data[4] = value >> 8;
            can_peer_data[5] = value;
            can_peer_data[6] = can_peer_record()->soc_secondary;
            can_peer_data[7] = can_peer_record()->soc_primary;
        } else if (id.f.command == 2) {
            value = can_peer_record()->rated_capacity;
            can_peer_data[0] = value >> 24;
            can_peer_data[1] = value >> 16;
            can_peer_data[2] = value >> 8;
            can_peer_data[3] = value;
            value = can_peer_record()->remaining_capacity;
            can_peer_data[4] = value >> 24;
            can_peer_data[5] = value >> 16;
            can_peer_data[6] = value >> 8;
            can_peer_data[7] = value;
        } else if (id.f.command == 3) {
            value = can_peer_record()->maximum_temperature - 2730;
            can_peer_data[0] = value >> 8;
            can_peer_data[1] = value;
            value = can_peer_record()->minimum_temperature - 2730;
            can_peer_data[2] = value >> 8;
            can_peer_data[3] = value;
            can_peer_data[4] = can_peer_record()->maximum_cell_voltage >> 8;
            can_peer_data[5] = can_peer_record()->maximum_cell_voltage;
            can_peer_data[6] = can_peer_record()->minimum_cell_voltage >> 8;
            can_peer_data[7] = can_peer_record()->minimum_cell_voltage;
        } else if (id.f.command == 4) {
            value = *(uint *)can_peer_record()->reserved_33;
            can_peer_data[0] = value >> 24;
            can_peer_data[1] = value >> 16;
            can_peer_data[2] = value >> 8;
            can_peer_data[3] = value;
            for (i = 4; i < 8; i++)
                can_peer_data[i] = 0;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 12:
    case 13:
        id.f.command = can_peer_frame - 12;
        id.f.group = 13;
        if (id.f.command == 0) {
            can_peer_data[0] = can_peer_record()->voltage_current_protection_flags;
            can_peer_data[1] = can_peer_record()->temperature_protection_flags;
            can_peer_data[2] = can_peer_record()->output_status_flags;
            can_peer_data[3] = can_peer_record()->current_direction_latch_flags;
            can_peer_data[4] = can_peer_record()->hardware_fault_flags;
            can_peer_data[5] = can_peer_record()->protection_inhibit_flags;
            can_peer_data[6] = can_peer_record()->capacity_latch_flags;
            can_peer_data[7] = 0;
        } else if (id.f.command == 1) {
            can_peer_data[0] = can_peer_record()->voltage_current_limit_flags;
            can_peer_data[1] = can_peer_record()->temperature_limit_flags;
            can_peer_data[2] = can_peer_record()->extended_limit_flags;
            for (i = 3; i < 8; i++)
                can_peer_data[i] = 0;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        id.f.command = can_peer_frame - 12;
        id.f.group = 13;
        i = id.f.command - 2;
        can_peer_data[0] = can_peer_record()->cell_voltages[i * 4] >> 8;
        can_peer_data[1] = can_peer_record()->cell_voltages[i * 4];
        can_peer_data[2] = can_peer_record()->cell_voltages[i * 4 + 1] >> 8;
        can_peer_data[3] = can_peer_record()->cell_voltages[i * 4 + 1];
        can_peer_data[4] = can_peer_record()->cell_voltages[i * 4 + 2] >> 8;
        can_peer_data[5] = can_peer_record()->cell_voltages[i * 4 + 2];
        can_peer_data[6] = can_peer_record()->cell_voltages[i * 4 + 3] >> 8;
        can_peer_data[7] = can_peer_record()->cell_voltages[i * 4 + 3];
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 18:
    case 19:
        id.f.command = can_peer_frame - 12;
        id.f.group = 13;
        if (id.f.command == 6) {
            value = can_peer_record()->temperature_0 - 2730;
            can_peer_data[0] = value >> 8;
            can_peer_data[1] = value;
            value = can_peer_record()->temperature_1 - 2730;
            can_peer_data[2] = value >> 8;
            can_peer_data[3] = value;
            value = can_peer_record()->temperature_2 - 2730;
            can_peer_data[4] = value >> 8;
            can_peer_data[5] = value;
            value = can_peer_record()->mosfet_temperature - 2730;
            can_peer_data[6] = value >> 8;
            can_peer_data[7] = value;
        } else if (id.f.command == 7) {
            value = can_peer_record()->ambient_temperature - 2730;
            can_peer_data[0] = value >> 8;
            can_peer_data[1] = value;
            for (i = 2; i < 8; i++)
                can_peer_data[i] = 0;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    case 20:
        id.f.group = 13;
        if (can_peer_calibration_step == 0) {
            can_peer_calibration_step = 1;
            id.f.command = 9;
            value = (int)(calibration_scale_2 * 10000);
            can_peer_data[0] = value >> 8;
            can_peer_data[1] = value;
            can_peer_data[2] = calibration_offset_2 >> 8;
            can_peer_data[3] = calibration_offset_2;
            value = (int)(calibration_scale_3 * 10000);
            can_peer_data[4] = value >> 8;
            can_peer_data[5] = value;
            can_peer_data[6] = calibration_offset_3 >> 8;
            can_peer_data[7] = calibration_offset_3;
        } else if (can_peer_calibration_step == 1) {
            can_peer_calibration_step = 2;
            id.f.command = 10;
            value = (int)(calibration_scale_0 * 10000);
            can_peer_data[0] = value >> 8;
            can_peer_data[1] = value;
            can_peer_data[2] = calibration_offset_0 >> 8;
            can_peer_data[3] = calibration_offset_0;
            value = (int)(calibration_scale_1 * 10000);
            can_peer_data[4] = value >> 8;
            can_peer_data[5] = value;
            can_peer_data[6] = calibration_offset_1 >> 8;
            can_peer_data[7] = calibration_offset_1;
        } else if (can_peer_calibration_step == 2) {
            can_peer_calibration_step = 0;
            id.f.command = 11;
            can_peer_data[0] = 0;
            for (i = 1; i < 8; i++)
                can_peer_data[i] = 0;
        }
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    default:
        id.f.command = 0;
        id.f.group = 13;
        can_peer_data[0] = can_peer_record()->voltage_current_protection_flags;
        can_peer_data[1] = can_peer_record()->temperature_protection_flags;
        can_peer_data[2] = can_peer_record()->output_status_flags;
        can_peer_data[3] = can_peer_record()->current_direction_latch_flags;
        can_peer_data[4] = can_peer_record()->hardware_fault_flags;
        can_peer_data[5] = can_peer_record()->protection_inhibit_flags;
        can_peer_data[6] = can_peer_record()->capacity_latch_flags;
        can_peer_data[7] = 0;
        can_peer_id = id.word;
        can_peer_dlc = 8;
        break;
    }
    if (can_peer_frame++ >= 20) {
        can_peer_frame = 0;
        can_peer_index++;
    }
    for (i = can_peer_index; i < 6; i++) {
        if (protocol_pack[i].reply_seen == 1)
            break;
    }
    if (can_peer_index >= 6)
        can_peer_index = 0;
    else if (protocol_pack[i].reply_seen != 1)
        can_peer_index = 0;
    else
        can_peer_index = i;
    can1_send(can_peer_id, can_peer_data, can_peer_dlc);
}

/* Sends the CAN1 heartbeat: one byte that counts 0 to 255. */
void can1_send_heartbeat(void) {
    uchar data[8] = {0};
    uint id;

    if (can1_heartbeat_count++ >= 0xff)
        can1_heartbeat_count = 0;
    data[0] = can1_heartbeat_count;
    id = 0x31a040;
    can1_send(id, data, 1);
}

/* CAN1 transmit scheduler, one step per call: status frame, peer frame, heartbeat (every
   1000th call) and the status frame again, in a cycle of six. While coordination_reply_enable is 0 only
   the heartbeat is sent. */
void can1_transmit_task(void) {
    if (coordination_reply_enable == 0)
        can1_phase = 2;
    if (can1_phase == 0) {
        can1_send_status_frame();
    } else if (can1_phase == 1) {
        can1_send_peer_frame();
    } else if (can1_phase == 2) {
        if (can1_heartbeat_ticks++ >= 1000) {
            can1_heartbeat_ticks = 0;
            can1_send_heartbeat();
        }
    } else {
        can1_send_status_frame();
    }
    if (can1_phase++ >= 5)
        can1_phase = 0;
}

/* Firmware update commands, from CAN1 or CAN2 (addressed is 0 for a broadcast, which must
   come from the master at 0x40). 0x20 starts an update (and, from the master, pauses the
   pack exchange) and reports version 4009; 0x21 to 0x23 take the image size, its CRC and
   the end; 0x24 reports progress (100); 0x25 carries a numbered block of payload, four of
   which fill a page (the master or a peer then flags the page as ready); 0x26 is echoed. A
   bad address or command gets a short error reply. Each reply is built in can_reply with a
   CRC, to be sent in can_reply_frames frames. */
void can_handle_update_command(uchar *frame, uchar addressed) {
    ushort i = 0;
    uchar error = 0;
    uchar command = frame[1];
    ushort crc;
    ushort block;
    ushort count = 0;

    if (addressed == 0 && frame[0] != 0x40) {
        error = 1;
    } else if (addressed != 0 && frame[0] != pack_address) {
        error = 1;
    } else {
        switch (command) {
        case 0x20:
            can_last_block = 0xff;
            if (frame[5] == 1) {
                if (frame[0] == 0x40) {
                    coordination_reply_enable = 0;
                    update_idle_ticks = 0;
                    reply_enable_ticks = 0;
                    update_comm_hold = 1;
                }
                can_reply[0] = frame[0];
                can_reply[1] = frame[1];
                can_reply[2] = 0;
                can_reply[3] = 8;
                for (i = 4; i < 10; i++)
                    can_reply[i] = 0;
                can_reply[10] = 0x0f;
                can_reply[11] = 0xa9;
                crc = protocol_crc16(can_reply, 12);
                can_reply[12] = crc >> 8;
                { unsigned int z; z = (unsigned int)(i == 0); }
                can_reply[13] = crc;
                can_reply_length = can_reply[2] * 256 + 6 + can_reply[3];
                can_reply_frames = (can_reply_length - 1) / 8 + 1;
                can_reply_pending = 1;
                can_update_received = 0;
                can_update_size = 0;
                can_update_crc = 0;
            } else {
                error = 1;
            }
            break;
        case 0x21:
        case 0x22:
        case 0x23:
            can_reply_length = frame[2] * 256 + 4 + frame[3];
            if (can_reply_length >= 15)
                return;
            for (; i < can_reply_length; i++)
                can_reply[i] = frame[i];
            if (command == 0x21)
                can_update_size = frame[4] * 0x1000000 + frame[5] * 0x10000 + frame[6] * 0x100 +
                                  frame[7];
            else if (command == 0x22)
                can_update_crc = frame[4] * 0x1000000 + frame[5] * 0x10000 + frame[6] * 0x100 +
                                 frame[7];
            crc = protocol_crc16(can_reply, can_reply_length);
            can_reply[can_reply_length] = crc >> 8;
            can_reply[can_reply_length + 1] = crc;
            can_reply_length += 2;
            can_reply_frames = (can_reply_length - 1) / 8 + 1;
            can_reply_pending = 1;
            if (can_reply[1] == 0x23) {
                can_block_count = 0;
                can_update_received = 0;
                can_update_done = 1;
            }
            break;
        case 0x24:
            can_reply[0] = frame[0];
            can_reply[1] = frame[1];
            can_reply[2] = 0;
            can_reply[3] = 1;
            can_reply[4] = 100;
            can_reply_length = 5;
            crc = protocol_crc16(can_reply, can_reply_length);
            can_reply[can_reply_length] = crc >> 8;
            can_reply[can_reply_length + 1] = crc;
            can_reply_length += 2;
            can_reply_frames = (can_reply_length - 1) / 8 + 1;
            can_reply_pending = 1;
            can_block_count = 0;
            can_update_received = 0;
            break;
        case 0x25:
            if (frame[0] == 0x40) {
                coordination_reply_enable = 0;
                update_idle_ticks = 0;
                reply_enable_ticks = 0;
                update_comm_hold = 1;
            }
            can_reply[0] = frame[0];
            can_reply[1] = frame[1];
            can_reply[2] = 0;
            { unsigned int z; z = (unsigned int)(i == 0); }
            can_reply[3] = 2;
            can_reply[4] = frame[4];
            can_reply[5] = frame[5];
            block = frame[4] * 256 + frame[5];
            can_reply_length = 6;
            count = frame[2] * 256 + frame[3] - 2;
            crc = protocol_crc16(can_reply, can_reply_length);
            can_reply[can_reply_length] = crc >> 8;
            can_reply[can_reply_length + 1] = crc;
            can_reply_length += 2;
            can_reply_frames = (can_reply_length - 1) / 8 + 1;
            if (can_last_block != block) {
                for (; i < count; i++)
                    firmware_update_payload[can_block_count * 256 + i] = frame[6 + i];
                can_block_count++;
                can_update_received += count;
                if (can_block_count >= 4) {
                    can_block_count = 0;
                    if (pack_address == 0)
                        master_update_block_ready = 1;
                    else
                        update_block_ready = 1;
                    can_reply_pending = 0;
                } else if (can_update_received >= can_update_size) {
                    can_block_count = 0;
                    if (pack_address == 0)
                        master_update_block_ready = 1;
                    else
                        update_block_ready = 1;
                    can_reply_pending = 0;
                } else {
                    can_reply_pending = 1;
                }
            } else {
                can_reply_pending = 1;
            }
            can_last_block = block;
            break;
        case 0x26:
            can_last_block = 0xff;
            can_reply_length = frame[2] * 256 + 4 + frame[3];
            if (can_reply_length >= 15)
                return;
            for (; i < can_reply_length; i++)
                can_reply[i] = frame[i];
            crc = protocol_crc16(can_reply, can_reply_length);
            can_reply[can_reply_length] = crc >> 8;
            can_reply[can_reply_length + 1] = crc;
            can_reply_length += 2;
            can_reply_frames = (can_reply_length - 1) / 8 + 1;
            can_reply_pending = 1;
            break;
        default:
            error = 1;
            break;
        }
    }
    if (error) {
        can_reply[0] = frame[0];
        can_reply[1] = (command & 0x0f) | 0xa0;
        can_reply[2] = 1;
        crc = protocol_crc16(can_reply, 3);
        can_reply[3] = crc;
        can_reply[4] = crc >> 8;
        can_reply_length = 5;
        can_reply_frames = (can_reply_length - 1) / 8 + 1;
        can_reply_pending = 1;
    }
}

/* Sends the pending update reply on CAN1, at most two frames; an echo (0x26) also flags the
   end of the transfer to the USB side. */
void can1_send_update_reply(void) {
    uchar i = 0;
    uchar j;
    uchar len;
    uchar data[8] = {0};
    uint id;

    for (; i < can_reply_frames; i++) {
        if (i > 1)
            break;
        for (j = 0; j < 8; j++)
            data[j] = can_reply[j + i * 8];
        if (can_reply[1] == 0x26) {
            fw_length_ready = 1;
            can_update_receiving = 0;
        }
        if ((can_reply_length - i * 8) / 8 != 0)
            len = 8;
        else
            len = can_reply_length & 7;
        id = 0x3c0a040;
        can1_send(id, data, len);
    }
}

/* CAN1 receive (FIFO 0): requests from the inverter (source 0xA0) to this pack. */
void can1_receive(CanRxMsg *msg) {
    uchar data[8] = {0};
    uchar i = 0;
    CanId id;
    ushort crc;
    uchar source;
    uchar target;
    uint frame_id;
    short value;
    float scale;

    id.word = msg->ExtId;
    source = id.f.source;
    target = id.f.target;
    if (source == 0xa0 && (target == 0x40 || target == 1)) {
        id.word = 0;
        id.f.source = 0x40;
        id.f.target = 0xa0;
        id.f.kind = 2;
        switch (msg->ExtId) {
        case 0x0a8040a0:
            can_reply_pending = 0;
            if (msg->Data[1] <= 1) {
                staged_reconnect_request = msg->Data[1];
                heating_inhibit = 0;
            } else if (msg->Data[1] & 2) {
                heating_inhibit = 1;
            }
            if (msg->Data[2] < 10)
                update_request = msg->Data[2];
            else
                update_request = 0;
            if (msg->Data[3] <= 1)
                update_start_request = msg->Data[3];
            if (msg->Data[4] <= 1)
                restart_request = msg->Data[4];
            coordination_register_5 = msg->Data[5];
            id.f.command = 0;
            id.f.group = 20;
            do {
                data[i] = 0;
                i++;
            } while (i < 8);
            if ((model_code[0] == 'A' || model_code[0] == 'P') && model_code[1] == 'B')
                data[5] = 1;
            else
                data[5] = 0;
            frame_id = id.word;
            can1_send(frame_id, data, 8);
            break;
        case 0x094201a0:
            do {
                model_code[i + 8] = msg->Data[i];
                i++;
            } while (i < 2);
            for (i = 0; i < 10; i++)
                model_code[i + 10] = ' ';
            can_inverter_flags[0] |= 2;
            break;
        case 0x003140a0:
            can_hold_ticks = 0;
            coordination_hold = 1;
            break;
        case 0x03c040a0:
            date_setting[6] = 0;
            can_reply_pending = 0;
            can_update_receiving = 1;
            if (msg->Data[0] == can_update_rx[0] &&
                (msg->Data[1] & 0x0f) == (can_update_rx[1] & 0x0f) &&
                msg->Data[2] == can_update_rx[2] && msg->Data[3] == can_update_rx[3] &&
                ((msg->Data[4] == can_update_rx[4] && msg->Data[5] == can_update_rx[5]) ||
                 msg->Data[4] * 256 + msg->Data[5] - can_rx_sequence == 1)) {
                can_rx_error = 0;
                can_rx_frames = 0;
                can_rx_index = 0;
            } else if (can_rx_error != 0) {
                return;
            }
            if (can_rx_frames == 0) {
                can_rx_length = msg->Data[2] << 8;
                can_rx_length |= msg->Data[3];
                can_rx_frames = (can_rx_length + 5) / 8 + 1;
                can_rx_index = 0;
            }
            if (can_rx_length > 0x102 || can_rx_index > 0x20) {
                can_rx_frames = 0;
            } else {
                do {
                    can_update_rx[i + can_rx_index * 8] = msg->Data[i];
                    i++;
                } while (i < 8);
                can_rx_index++;
                if (can_rx_index >= can_rx_frames) {
                    if (can_rx_index == can_rx_frames) {
                        crc = protocol_crc16(can_update_rx, can_rx_length + 4);
                        if (can_update_rx[can_rx_length + 5] == (uchar)crc &&
                            can_update_rx[can_rx_length + 4] == crc >> 8) {
                            can_rx_sequence = can_update_rx[4] * 256 + can_update_rx[5];
                            if (master_update_block_ready == 0)
                                can_handle_update_command(can_update_rx, pack_address);
                        } else {
                            can_update_rx[1] = (can_update_rx[1] & 0x0f) | 0xa0;
                            can_handle_update_command(can_update_rx, pack_address);
                            can_rx_error = 1;
                        }
                        can_rx_frames = 0;
                        can_rx_index = 0;
                    } else {
                        can_rx_frames = 0;
                        can_rx_index = 0;
                    }
                }
            }
            break;
        case 0x003040a0:
            memcpy(date_setting, msg->Data, 6);
            date_setting[6] = 0xaa;
            break;
        case 0x094101a0:
            can_inverter_flags[0] |= 1;
            do {
                model_code[i] = msg->Data[i];
                i++;
            } while (i < 8);
            break;
        case 0x098201a0:
            can_inverter_flags[0] |= 4;
            measurement_rated_capacity = msg->Data[2] * 256 + msg->Data[3];
            break;
        case 0x09a901a0:
            can_inverter_flags[0] |= 8;
            value = msg->Data[0] * 256 + msg->Data[1];
            scale = value / 10000.0f;
            calibration_scale_2 = scale;
            if (scale < 0.8f || scale > 1.5f)
                calibration_scale_2 = 1.0f;
            value = msg->Data[2] * 256 + msg->Data[3];
            calibration_offset_2 = value;
            if (value > 20000 || value < -20000)
                calibration_offset_2 = 0;
            value = msg->Data[4] * 256 + msg->Data[5];
            scale = value / 10000.0f;
            calibration_scale_3 = scale;
            if (scale < 0.8f || scale > 1.5f)
                calibration_scale_3 = 1.0f;
            value = msg->Data[6] * 256 + msg->Data[7];
            calibration_offset_3 = value;
            if (value > 20000 || value < -20000)
                calibration_offset_3 = 0;
            break;
        case 0x09aa01a0:
            can_inverter_flags[0] |= 0x10;
            value = msg->Data[0] * 256 + msg->Data[1];
            scale = value / 10000.0f;
            calibration_scale_0 = scale;
            if (scale < 0.8f || scale > 1.5f)
                calibration_scale_0 = 1.0f;
            value = msg->Data[2] * 256 + msg->Data[3];
            calibration_offset_0 = value;
            if (value > 20000 || value < -20000)
                calibration_offset_0 = 0;
            value = msg->Data[4] * 256 + msg->Data[5];
            scale = value / 10000.0f;
            calibration_scale_1 = scale;
            if (scale < 0.8f || scale > 1.5f)
                calibration_scale_1 = 1.0f;
            value = msg->Data[6] * 256 + msg->Data[7];
            calibration_offset_1 = value;
            if (value > 20000 || value < -20000)
                calibration_offset_1 = 0;
            break;
        case 0x09ab01a0:
            if (msg->Data[0] == 3)
                can_inverter_flags[0] |= 0x20;
            if (msg->Data[0] == 2)
                can_inverter_flags[0] |= 0x40;
            if (msg->Data[1] == 1)
                can_inverter_flags[0] |= 0x80;
            else
                can_inverter_flags[0] &= ~0x80;
            break;
        }
    }
}

/* CAN1 step of the CAN task: while an update is in progress, send its pending reply (or
   give up after 6000 idle steps); otherwise run the transmit scheduler. A stack hold
   expires after 6000 steps. */
void can1_task(void) {
    if (can_update_receiving == 1) {
        if (can_reply_pending != 0) {
            can_update_timeout = 0;
            can_reply_pending = 0;
            can1_send_update_reply();
        } else if (can_update_timeout++ >= 6000) {
            can_update_receiving = 0;
            coordination_hold = 0;
        }
    } else {
        can1_transmit_task();
    }
    if (can_hold_ticks++ >= 6000) {
        can_hold_ticks = 0;
        coordination_hold = 0;
    }
}

/* Passes the clock set by the inverter to the next peer on CAN2 (targets 1 to 5). */
void can2_send_date(void) {
    uchar data[8] = {0};
    CanId id;
    uint frame_id;
    uchar length;

    id.word = 0x3040a0;
    id.f.source = 0;
    id.f.target = can2_date_target + 1;
    can2_date_target++;
    if (can2_date_target >= 6)
        can2_date_target = 0;
    frame_id = id.word;
    length = 7;
    memcpy(data, date_setting, 7);
    can2_send(frame_id, data, length);
}

/* Sends the CAN2 heartbeat to a peer: a count of 0 to 255 (255 while update_comm_hold is set). */
void can2_send_heartbeat(uchar target) {
    uchar data[8] = {0};
    CanId id;
    uint frame_id;

    id.word = 0;
    if (can2_heartbeat_count++ >= 0xff)
        can2_heartbeat_count = 0;
    if (update_comm_hold == 1)
        can2_heartbeat_count = 0xff;
    data[0] = can2_heartbeat_count;
    id.f.source = pack_address;
    id.f.target = target;
    id.f.kind = 0;
    id.f.command = 0x11;
    id.f.group = 1;
    frame_id = id.word;
    can2_send(frame_id, data, 1);
}

/* Collects a relay acknowledgement from CAN2 (up to five frames); when complete and its CRC
   is good, passes it to the relay. Returns 1 if the message is too long or its CRC fails. */
int can2_receive_relay_ack(uchar *data) {
    int error = 0;
    uchar i = 0;
    ushort crc;

    if (can2_rx_frames == 0) {
        can2_rx_length = data[2] << 8;
        can2_rx_length |= data[3];
        can2_rx_frames = (can2_rx_length + 5) / 8 + 1;
        can2_rx_index = 0;
    }
    if (can2_rx_length > 0x28 || can2_rx_index >= 5) {
        can2_rx_frames = 0;
        can2_rx_index = 0;
        return 1;
    }
    do {
        can2_rx_buffer[i + can2_rx_index * 8] = data[i];
        i++;
    } while (i < 8);
    can2_rx_index++;
    if (can2_rx_index >= can2_rx_frames) {
        if (can2_rx_index == can2_rx_frames) {
            crc = protocol_crc16(can2_rx_buffer, can2_rx_length + 4);
            if (can2_rx_buffer[can2_rx_length + 5] == (uchar)crc &&
                can2_rx_buffer[can2_rx_length + 4] == crc >> 8)
                firmware_can_ack(can2_rx_buffer[1], can2_rx_buffer[0]);
            else
                error = 1;
            can2_rx_frames = 0;
            can2_rx_index = 0;
        } else {
            can2_rx_frames = 0;
            can2_rx_index = 0;
        }
    }
    return error;
}

/* CAN2 receive (FIFO 1): messages from the other packs of the stack (sources and targets 0
   to 6). Kind 0 carries the heartbeat (answered once every pack is ready and no update
   runs) and relay acknowledgements; kind 2 carries the peers' records in the CAN1 peer
   frame layout (groups 10 to 13), stored into protocol_pack. */
void can2_receive(CanRxMsg *msg) {
    uchar i = 0;
    uchar data[8] = {0};
    CanId id;
    uchar kind;
    uchar group;
    uchar command;
    uchar source;
    uchar target;
    uchar k;
    uint frame_id;

    id.word = msg->ExtId;
    kind = id.f.kind;
    group = id.f.group;
    command = id.f.command;
    source = id.f.source;
    target = id.f.target;
    if ((kind == 2 || kind == 0) && source <= 6 && target <= 6) {
        if (kind == 0) {
            if (group == 1) {
                protocol_timers[source] = 0;
                data[0] = msg->Data[0];
                id.f.source = 0;
                id.f.target = source;
                id.f.kind = 0;
                id.f.command = 0x11;
                id.f.group = 1;
                frame_id = id.word;
                if (all_peers_ready != 0 && (update_mode | update_comm_hold) == 0)
                    can2_send(frame_id, data, 1);
                can2_heartbeat_timeout = 0;
            } else if (group == 0x1e) {
                protocol_timers[source] = 0;
                can2_receive_relay_ack(msg->Data);
            }
        } else if (kind == 2) {
            if (group == 10) {
                if (command == 0) {
                    protocol_pack[source].pin_state = msg->Data[0];
                    protocol_pack[source].firmware_version = msg->Data[2] * 256 + msg->Data[3];
                } else if (command >= 1 && command <= 2) {
                    do {
                        protocol_pack[source].identification[i + (command - 1) * 8] = msg->Data[i];
                        i++;
                    } while (i < 8);
                } else if (command == 3) {
                    do {
                        protocol_pack[source].identification[i + (command - 1) * 8] = msg->Data[i];
                        i++;
                    } while (i < 4);
                }
            } else if (group == 11) {
                protocol_pack[source].cell_count = msg->Data[0] * 256 + msg->Data[1];
                protocol_pack[source].usb_class = msg->Data[2] * 256 + msg->Data[3];
                protocol_pack[source].cycle_count = msg->Data[4] * 256 + msg->Data[5];
                protocol_pack[source].reply_seen = msg->Data[6] * 256 + msg->Data[7];
            } else if (group == 12) {
                if (command == 0) {
                    protocol_pack[source].auxiliary_voltage =
                        msg->Data[0] * 0x1000000 + msg->Data[1] * 0x10000 + msg->Data[2] * 0x100 +
                        msg->Data[3];
                    protocol_pack[source].pack_current =
                        msg->Data[4] * 0x1000000 + msg->Data[5] * 0x10000 + msg->Data[6] * 0x100 +
                        msg->Data[7];
                } else if (command == 1) {
                    protocol_pack[source].pack_voltage = msg->Data[0] * 256 + msg->Data[1];
                    protocol_pack[source].full_capacity =
                        msg->Data[2] * 0x1000000 + msg->Data[3] * 0x10000 + msg->Data[4] * 0x100 +
                        msg->Data[5];
                    protocol_pack[source].soc_primary = msg->Data[6];
                    protocol_pack[source].soc_secondary = msg->Data[7];
                } else if (command == 2) {
                    protocol_pack[source].rated_capacity =
                        msg->Data[0] * 0x1000000 + msg->Data[1] * 0x10000 + msg->Data[2] * 0x100 +
                        msg->Data[3];
                    protocol_pack[source].remaining_capacity =
                        msg->Data[4] * 0x1000000 + msg->Data[5] * 0x10000 + msg->Data[6] * 0x100 +
                        msg->Data[7];
                } else if (command == 3) {
                    protocol_pack[source].maximum_temperature = msg->Data[0] * 256 + msg->Data[1];
                    protocol_pack[source].minimum_temperature = msg->Data[2] * 256 + msg->Data[3];
                    protocol_pack[source].maximum_cell_voltage = msg->Data[4] * 256 + msg->Data[5];
                    protocol_pack[source].minimum_cell_voltage = msg->Data[6] * 256 + msg->Data[7];
                }
            } else if (group == 13) {
                if (command == 0) {
                    protocol_pack[source].voltage_current_protection_flags = msg->Data[0];
                    protocol_pack[source].temperature_protection_flags = msg->Data[1];
                    protocol_pack[source].output_status_flags = msg->Data[2];
                    protocol_pack[source].current_direction_latch_flags = msg->Data[3];
                    protocol_pack[source].hardware_fault_flags = msg->Data[4];
                    protocol_pack[source].protection_inhibit_flags = msg->Data[5];
                    protocol_pack[source].capacity_latch_flags = msg->Data[6];
                } else if (command == 1) {
                    protocol_pack[source].voltage_current_limit_flags = msg->Data[0];
                    protocol_pack[source].temperature_limit_flags = msg->Data[1];
                } else if (command >= 2 && command <= 5) {
                    k = (command - 2) * 4;
                    protocol_pack[source].cell_voltages[k] = msg->Data[0] * 256 + msg->Data[1];
                    protocol_pack[source].cell_voltages[k + 1] = msg->Data[2] * 256 + msg->Data[3];
                    protocol_pack[source].cell_voltages[k + 2] = msg->Data[4] * 256 + msg->Data[5];
                    protocol_pack[source].cell_voltages[k + 3] = msg->Data[6] * 256 + msg->Data[7];
                } else if (command == 6) {
                    protocol_pack[source].temperature_0 = msg->Data[0] * 256 + msg->Data[1];
                    protocol_pack[source].temperature_1 = msg->Data[2] * 256 + msg->Data[3];
                    protocol_pack[source].temperature_2 = msg->Data[4] * 256 + msg->Data[5];
                    protocol_pack[source].mosfet_temperature = msg->Data[6] * 256 + msg->Data[7];
                } else if (command == 7) {
                    protocol_pack[source].ambient_temperature = msg->Data[0] * 256 + msg->Data[1];
                } else if (command == 8) {
                    protocol_pack[source].participation_state = msg->Data[0];
                    protocol_pack[source].voltage_hold_mode = msg->Data[1];
                    protocol_pack[source].charge_current_limit = msg->Data[2] * 256 + msg->Data[3];
                    protocol_pack[source].discharge_current_limit = msg->Data[4] * 256 + msg->Data[5];
                    protocol_pack[source].output_phase_toggle = msg->Data[6];
                }
            }
        }
    }
}

/* Sends a six-byte command to a peer on CAN2 (group 5): target, command, two words and a
   CRC. The identifier is kept for the retry. */
void can2_send_command(uchar target, uchar command, ushort first, ushort second) {
    uchar data[8] = {0};
    CanId id;
    ushort crc;

    id.word = 0;
    id.f.source = 0;
    id.f.target = target;
    id.f.kind = 2;
    id.f.command = 0;
    id.f.group = 5;
    data[0] = target;
    data[1] = command;
    data[2] = first >> 8;
    data[3] = first;
    data[4] = second >> 8;
    data[5] = second;
    crc = protocol_crc16(data, 6);
    data[6] = crc >> 8;
    data[7] = crc;
    can2_command_id = id.word;
    can2_send(can2_command_id, data, 8);
}

/* Master side of CAN2, one peer (1 to 5) per call. A peer that has not replied gets a
   heartbeat every 25 calls; one that has gets a pending state command, or else the clock and
   a heartbeat in a four-step cycle. While update_comm_hold is set only heartbeats are sent. */
void can2_poll_peers(void) {
    if (update_comm_hold == 1) {
        if (can2_peer_ticks[can2_peer]++ >= 25) {
            can2_peer_ticks[can2_peer] = 0;
            can2_send_heartbeat(can2_peer);
        }
        if (++can2_peer >= 6)
            can2_peer = 1;
        return;
    }
    if (protocol_pack[can2_peer].reply_seen == 1) {
        if ((pack_states[can2_peer][0] & 8) && !(pack_states[polled_peer][0] & 0x40)) {
            pack_states[can2_peer][0] |= 0x40;
            pack_states[can2_peer][0] &= ~8;
            can2_send_command(can2_peer, 6, 1, *(__packed ushort *)pack_states[can2_peer]);
            pack_states[can2_peer][0] &= ~1;
            pack_states[can2_peer][0] &= ~2;
        } else {
            switch (can2_phase) {
            case 0:
                can2_send_date();
                break;
            case 1:
                break;
            case 2:
                break;
            case 3:
                if (can2_peer_ticks[can2_peer]++ >= 6) {
                    can2_peer_ticks[can2_peer] = 0;
                    can2_send_heartbeat(can2_peer);
                }
                break;
            }
            if (can2_phase++ >= 3)
                can2_phase = 0;
        }
    } else if (can2_peer_ticks[can2_peer]++ >= 25) {
        can2_peer_ticks[can2_peer] = 0;
        can2_send_heartbeat(can2_peer);
    }
    if (++can2_peer >= 6)
        can2_peer = 1;
}

/* CAN2 step of the CAN task: during an update the firmware relay runs instead; otherwise the
   peers are polled, and replies are enabled after 5000 quiet steps. */
void can2_task(void) {
    if (update_mode == 1) {
        reply_enable_ticks = 0;
        coordination_reply_enable = 0;
        firmware_can_relay_poll();
        return;
    }
    if (reply_enable_ticks++ >= 5000) {
        reply_enable_ticks = 5000;
        coordination_reply_enable = 1;
    }
    can2_poll_peers();
}

/* Sends the next of the 22 CAN2 frames that publish this pack's own record to the stack, in
   the CAN1 peer frame layout (temperatures raw, the PA2 pin in the version frame, and the
   limits and states in group 13 command 8). */
void can2_send_own_frame(void) {
    uchar i = 0;
    uchar address = pack_address;
    BmsPeerRecord *peer;
    uint value;
    CanId id;

    id.word = 0;
    id.f.source = pack_address;
    id.f.target = 0;
    id.f.kind = 2;
    switch (can2_own_frame) {
    case 0:
    case 1:
    case 2:
    case 3:
        id.f.command = can2_own_frame;
        id.f.group = 10;
        if (id.f.command == 0) {
            can2_own_data[0] = GPIO_ReadInputDataBit(GPIOA, 2);
            can2_own_data[1] = 0;
            can2_own_data[2] = protocol_pack[address].firmware_version >> 8;
            can2_own_data[3] = protocol_pack[address].firmware_version;
            for (i = 4; i < 8; i++)
                can2_own_data[i] = 0;
        } else if (id.f.command == 1) {
            do {
                can2_own_data[i] = protocol_pack[address].identification[i];
                i++;
            } while (i < 8);
        } else if (id.f.command == 2) {
            do {
                can2_own_data[i] = protocol_pack[address].identification[i + 8];
                i++;
            } while (i < 8);
        } else if (id.f.command == 3) {
            do {
                can2_own_data[i] = protocol_pack[address].identification[i + 16];
                i++;
            } while (i < 4);
            for (i = 4; i < 8; i++)
                can2_own_data[i] = 0;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 4:
        id.f.command = can2_own_frame - 4;
        id.f.group = 11;
        peer = &protocol_pack[address];
        if (id.f.command == 0) {
            can2_own_data[0] = 0;
            can2_own_data[1] = peer->cell_count;
            can2_own_data[2] = 0;
            can2_own_data[3] = peer->usb_class;
            can2_own_data[4] = peer->cycle_count >> 8;
            can2_own_data[5] = peer->cycle_count;
            can2_own_data[6] = peer->reply_seen >> 8;
            can2_own_data[7] = peer->reply_seen;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 8:
    case 9:
    case 10:
    case 11:
        id.f.command = can2_own_frame - 8;
        id.f.group = 12;
        peer = &protocol_pack[address];
        if (id.f.command == 0) {
            value = peer->auxiliary_voltage;
            can2_own_data[0] = value >> 24;
            can2_own_data[1] = value >> 16;
            can2_own_data[2] = value >> 8;
            can2_own_data[3] = value;
            value = peer->pack_current;
            can2_own_data[4] = value >> 24;
            can2_own_data[5] = value >> 16;
            can2_own_data[6] = value >> 8;
            can2_own_data[7] = value;
        } else if (id.f.command == 1) {
            can2_own_data[0] = peer->pack_voltage >> 8;
            can2_own_data[1] = peer->pack_voltage;
            value = peer->full_capacity;
            can2_own_data[2] = value >> 24;
            can2_own_data[3] = value >> 16;
            can2_own_data[4] = value >> 8;
            can2_own_data[5] = value;
            can2_own_data[6] = peer->soc_primary;
            can2_own_data[7] = peer->soc_secondary;
        } else if (id.f.command == 2) {
            value = peer->rated_capacity;
            can2_own_data[0] = value >> 24;
            can2_own_data[1] = value >> 16;
            can2_own_data[2] = value >> 8;
            can2_own_data[3] = value;
            value = peer->remaining_capacity;
            can2_own_data[4] = value >> 24;
            can2_own_data[5] = value >> 16;
            can2_own_data[6] = value >> 8;
            can2_own_data[7] = value;
        } else if (id.f.command == 3) {
            can2_own_data[0] = peer->maximum_temperature >> 8;
            can2_own_data[1] = peer->maximum_temperature;
            can2_own_data[2] = peer->minimum_temperature >> 8;
            can2_own_data[3] = peer->minimum_temperature;
            can2_own_data[4] = peer->maximum_cell_voltage >> 8;
            can2_own_data[5] = peer->maximum_cell_voltage;
            can2_own_data[6] = peer->minimum_cell_voltage >> 8;
            can2_own_data[7] = peer->minimum_cell_voltage;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 12:
    case 13:
        id.f.command = can2_own_frame - 12;
        id.f.group = 13;
        peer = &protocol_pack[address];
        if (id.f.command == 0) {
            can2_own_data[0] = peer->voltage_current_protection_flags;
            can2_own_data[1] = peer->temperature_protection_flags;
            can2_own_data[2] = peer->output_status_flags;
            can2_own_data[3] = peer->current_direction_latch_flags;
            can2_own_data[4] = peer->hardware_fault_flags;
            can2_own_data[5] = peer->protection_inhibit_flags;
            can2_own_data[6] = peer->capacity_latch_flags;
            can2_own_data[7] = 0;
        } else if (id.f.command == 1) {
            can2_own_data[0] = peer->voltage_current_limit_flags;
            can2_own_data[1] = peer->temperature_limit_flags;
            for (i = 2; i < 8; i++)
                can2_own_data[i] = 0;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 14:
    case 15:
    case 16:
    case 17:
        id.f.command = can2_own_frame - 12;
        id.f.group = 13;
        peer = &protocol_pack[address];
        i = id.f.command - 2;
        can2_own_data[0] = peer->cell_voltages[i * 4] >> 8;
        can2_own_data[1] = peer->cell_voltages[i * 4];
        can2_own_data[2] = peer->cell_voltages[i * 4 + 1] >> 8;
        can2_own_data[3] = peer->cell_voltages[i * 4 + 1];
        can2_own_data[4] = peer->cell_voltages[i * 4 + 2] >> 8;
        can2_own_data[5] = peer->cell_voltages[i * 4 + 2];
        can2_own_data[6] = peer->cell_voltages[i * 4 + 3] >> 8;
        can2_own_data[7] = peer->cell_voltages[i * 4 + 3];
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 18:
    case 19:
        id.f.command = can2_own_frame - 12;
        id.f.group = 13;
        peer = &protocol_pack[address];
        if (id.f.command == 6) {
            can2_own_data[0] = peer->temperature_0 >> 8;
            can2_own_data[1] = peer->temperature_0;
            can2_own_data[2] = peer->temperature_1 >> 8;
            can2_own_data[3] = peer->temperature_1;
            can2_own_data[4] = peer->temperature_2 >> 8;
            can2_own_data[5] = peer->temperature_2;
            can2_own_data[6] = peer->mosfet_temperature >> 8;
            can2_own_data[7] = peer->mosfet_temperature;
        } else if (id.f.command == 7) {
            can2_own_data[0] = peer->ambient_temperature >> 8;
            can2_own_data[1] = peer->ambient_temperature;
            for (i = 2; i < 8; i++)
                can2_own_data[i] = 0;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    case 20:
        id.f.command = can2_own_frame - 12;
        id.f.group = 13;
        peer = &protocol_pack[address];
        if (id.f.command == 8) {
            can2_own_data[0] = peer->participation_state;
            can2_own_data[1] = peer->voltage_hold_mode;
            can2_own_data[2] = peer->charge_current_limit >> 8;
            can2_own_data[3] = peer->charge_current_limit;
            can2_own_data[4] = peer->discharge_current_limit >> 8;
            can2_own_data[5] = peer->discharge_current_limit;
            can2_own_data[6] = peer->output_phase_toggle;
            can2_own_data[7] = 0;
        }
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    default:
        id.f.command = 0;
        id.f.group = 13;
        peer = &protocol_pack[address];
        can2_own_data[0] = peer->voltage_current_protection_flags;
        can2_own_data[1] = peer->temperature_protection_flags;
        can2_own_data[2] = peer->output_status_flags;
        can2_own_data[3] = peer->current_direction_latch_flags;
        can2_own_data[4] = peer->hardware_fault_flags;
        can2_own_data[5] = peer->protection_inhibit_flags;
        can2_own_data[6] = peer->capacity_latch_flags;
        can2_own_data[7] = 0;
        can2_own_id = id.word;
        can2_own_dlc = 8;
        break;
    }
    if (can2_own_frame++ >= 21)
        can2_own_frame = 0;
    can2_send(can2_own_id, can2_own_data, can2_own_dlc);
}

/* A peer's update reply to the master on CAN2 (kind 0, group 0x1E), at most two frames. A
   start (0x20) or an echo (0x26) also sets the update flags for the USB side. */
void can2_send_update_reply(void) {
    uchar i = 0;
    uchar j;
    uchar len;
    uchar data[8] = {0};
    CanId id;
    uint frame_id;

    id.word = 0;
    id.f.source = pack_address;
    id.f.target = 0;
    id.f.kind = 0;
    id.f.group = 0x1e;
    id.f.command = 0;
    if (can_reply_frames <= 2) {
        for (; i < can_reply_frames; i++) {
            for (j = 0; j < 8; j++)
                data[j] = can_reply[j + i * 8];
            if (can_reply[1] == 0x20)
                update_mode = 1;
            if (can_reply[1] == 0x26) {
                can_update_receiving = 0;
                update_end_received = 1;
            }
            if (can_reply[1] >= 0x20 && can_reply[1] <= 0x25)
                update_timeout_ticks = 0;
            if ((can_reply_length - i * 8) / 8 != 0)
                len = 8;
            else
                len = can_reply_length & 7;
            frame_id = id.word;
            can2_send(frame_id, data, len);
        }
    }
}

/* Collects an update command relayed by the master on CAN2 and passes it on when complete;
   the same checks as on CAN1. */
void can2_receive_update(uchar *frame) {
    uchar i = 0;
    ushort crc;

    if (frame[0] == can2_update_rx[0] && (frame[1] & 0x0f) == (can2_update_rx[1] & 0x0f) &&
        frame[2] == can2_update_rx[2] && frame[3] == can2_update_rx[3] &&
        ((frame[4] == can2_update_rx[4] && frame[5] == can2_update_rx[5]) ||
         frame[4] * 256 + frame[5] - can2_update_sequence == 1)) {
        can2_update_error = 0;
        can2_update_frames = 0;
        can2_update_index = 0;
    } else if (can2_update_error != 0) {
        return;
    }
    if (can2_update_frames == 0) {
        can2_update_length = frame[2] << 8;
        can2_update_length |= frame[3];
        can2_update_frames = (can2_update_length + 5) / 8 + 1;
        can2_update_index = 0;
    }
    if (can2_update_length > 0x102 || can2_update_index > 0x20) {
        can2_update_frames = 0;
    } else {
        do {
            can2_update_rx[i + can2_update_index * 8] = frame[i];
            i++;
        } while (i < 8);
        can2_update_index++;
        if (can2_update_index >= can2_update_frames) {
            if (can2_update_index == can2_update_frames) {
                crc = protocol_crc16(can2_update_rx, can2_update_length + 4);
                if (can2_update_rx[can2_update_length + 5] == (uchar)crc &&
                    can2_update_rx[can2_update_length + 4] == crc >> 8) {
                    can2_update_sequence = can2_update_rx[4] * 256 + can2_update_rx[5];
                    can_handle_update_command(can2_update_rx, pack_address);
                } else {
                    can2_update_rx[1] = (can2_update_rx[1] & 0x0f) | 0xa0;
                    can_handle_update_command(can2_update_rx, pack_address);
                    can2_update_error = 1;
                }
                can2_update_frames = 0;
                can2_update_index = 0;
            } else {
                can2_update_frames = 0;
                can2_update_index = 0;
            }
        }
    }
}

/* Acknowledges a master message on CAN2 with an empty frame of the same kind, group and
   command. */
void can2_send_ack(uchar kind, uchar group, uchar command) {
    uchar data[8] = {0};
    CanId id;

    id.word = 0;
    id.f.source = pack_address;
    id.f.target = 0;
    id.f.kind = kind;
    id.f.group = group;
    id.f.command = command;
    can2_ack_id = id.word;
    can2_send(can2_ack_id, data, 8);
}

/* CAN2 receive at a peer: messages from the master addressed to this pack. Register writes
   (kind 2, group 5) are applied and acknowledged; update frames are collected; the clock is
   taken over; the heartbeat (255 while the master holds the stack) keeps the stack alive. */
void can2_slave_receive(CanRxMsg *msg) {
    uchar i = 0;
    CanId id;
    uchar kind;
    uchar group;
    uchar command;
    uchar target;

    id.word = 0;
    id.word = msg->ExtId;
    kind = id.f.kind;
    group = id.f.group;
    command = id.f.command;
    target = id.f.target;
    if ((kind == 2 || kind == 0) && target <= 6 && target == pack_address) {
        if (kind == 2) {
            if (group == 5 && command == 0) {
                pack_handle_register_write(msg->Data);
                can2_send_ack(kind, group, command);
            }
        } else if (kind == 0 && group == 0x1e && command == 0) {
            can_update_receiving = 1;
            if ((update_block_ready | update_end_received) == 0)
                can2_receive_update(msg->Data);
        } else if (kind == 0 && group == 1 && command == 0x10) {
            memcpy(date_setting, msg->Data, 7);
        } else if (kind == 0 && group == 1 && command == 0x11) {
            master_silence_ticks = 0;
            can2_heartbeat_timeout = 0;
            all_peers_ready = 1;
            if (msg->Data[0] == 0xff) {
                if (can2_hold_count++ >= 3) {
                    can2_hold_count = 3;
                    update_comm_hold = 1;
                }
                can2_release_count = 0;
            } else {
                can2_hold_count = 0;
                if (can2_release_count++ > 10) {
                    if (update_comm_hold != 0)
                        update_comm_hold = 0;
                    can2_release_count = 0;
                }
            }
        }
    }
}

/* Peer side of CAN2, one step per call: send a pending update reply (or give up after 15000
   quiet steps), otherwise publish the own record and a heartbeat in a four-step cycle. With no
   master heartbeat for 12000 steps the pack latches its outputs off and flags the loss. */
void can2_slave_poll(void) {
    if (can_update_receiving == 1) {
        if (can_reply_pending != 0) {
            can2_update_timeout = 0;
            can_reply_pending = 0;
            can2_send_update_reply();
            return;
        }
        if (can2_update_timeout++ >= 15000) {
            can_update_receiving = 0;
            can2_update_timeout = 0;
        }
        return;
    }
    if ((update_mode | update_comm_hold) != 0)
        return;
    switch (can2_slave_phase) {
    case 0:
        break;
    case 1:
        can2_send_own_frame();
        break;
    case 2:
        break;
    case 3:
        if (can2_slave_heartbeat_ticks++ >= 25) {
            can2_slave_heartbeat_ticks = 0;
            can2_send_heartbeat(0);
        }
        break;
    }
    if (can2_slave_phase++ >= 3)
        can2_slave_phase = 0;
    if (master_silence_ticks++ >= 12000) {
        master_silence_ticks = 12000;
        protection_flag_bytes[6] |= 8;
        protection_flag_bytes[6] |= 0x10;
        GPIO_ResetBits(GPIOC, GPIO_Pin_8);
        pc8_output_state = 0;
        GPIO_ResetBits(GPIOA, GPIO_Pin_15);
        pa15_output_state = 0;
        GPIO_ResetBits(GPIOB, GPIO_Pin_3);
        pb3_output_state = 0;
        limit_flag_bytes[2] |= 1;
    } else {
        limit_flag_bytes[2] &= ~1;
    }
}

/* CAN2 step of the CAN task once the stack is up: master or peer side by pack address. The
   stack is dropped after 12000 steps without a heartbeat unless an update runs. */
void can2_stack_task(void) {
    if (all_peers_ready == 0) {
        can2_link_active = 0;
        return;
    }
    can2_link_active = 1;
    if (pack_address == 0)
        can2_task();
    else
        can2_slave_poll();
    if (can2_heartbeat_timeout++ >= 12000) {
        if (update_mode != 1 && update_comm_hold != 1)
            all_peers_ready = 0;
        can2_heartbeat_timeout = 0;
    }
}

/* Relays one frame of a firmware update to a peer on CAN2 (the command byte is in the
   data). */
void can_send_frame(uchar target, uchar command, uchar *msg, uchar len) {
    uchar data[8] = {0};
    CanId id;
    uchar i;

    i = 0;
    id.word = 0;
    id.f.source = 0;
    id.f.target = target;
    id.f.kind = 0;
    id.f.group = 0x1e;
    id.f.command = 0;
    for (; i < len; i++)
        data[i] = msg[i];
    can_relay_id = id.word;
    can2_send(can_relay_id, data, len);
}

/* Applies one setting the inverter sent on CAN1 per call (bit 1: the model code, saved with
   the overcurrent presets of its family; bit 2: the rated capacity; bits 3 and 4: the current
   calibrations, saved with their marker bits; bits 5 to 7: flags only). */
void can_load_inverter_settings(void) {
    uchar i = 0;

    if (can_inverter_flags[0] & 2) {
        can_inverter_flags[0] &= ~2;
        do {
            eeprom_write_word(0x3c + i * 2, model_code[i * 2] * 256 + model_code[i * 2 + 1]);
            i++;
        } while (i < 10);
        if (model_code[0] == 'B') {
            current_adc_options = 0;
            if (model_code[1] == 'G' && measurement_rated_capacity == 16000) {
                model_current_class = 1;
                limit_thresholds.discharge_overcurrent = -70;
                limit_thresholds.charge_overcurrent = 70;
                protection_thresholds.discharge_overcurrent = -75;
                protection_thresholds.charge_overcurrent = 75;
            } else if (model_code[1] == 'Y' && measurement_rated_capacity == 16000) {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -95;
                limit_thresholds.charge_overcurrent = 93;
                protection_thresholds.discharge_overcurrent = -95;
                protection_thresholds.charge_overcurrent = 93;
            } else {
                model_current_class = 2;
                if (measurement_rated_capacity <= 6000) {
                    limit_thresholds.discharge_overcurrent = -31;
                    limit_thresholds.charge_overcurrent = 31;
                    protection_thresholds.discharge_overcurrent = -36;
                    protection_thresholds.charge_overcurrent = 36;
                } else {
                    limit_thresholds.discharge_overcurrent = -70;
                    limit_thresholds.charge_overcurrent = 70;
                    protection_thresholds.discharge_overcurrent = -75;
                    protection_thresholds.charge_overcurrent = 75;
                }
            }
            eeprom_write_word(0xa8, limit_thresholds.discharge_overcurrent);
            eeprom_write_word(0xaa, protection_thresholds.discharge_overcurrent);
            eeprom_write_word(0xa2, limit_thresholds.charge_overcurrent);
            eeprom_write_word(0xa4, protection_thresholds.charge_overcurrent);
        } else if (model_code[0] == 'D') {
            current_adc_options = 1;
            if (model_code[1] == 'G' && measurement_rated_capacity == 16000) {
                model_current_class = 1;
                limit_thresholds.discharge_overcurrent = -90;
                limit_thresholds.charge_overcurrent = 85;
                protection_thresholds.discharge_overcurrent = -95;
                protection_thresholds.charge_overcurrent = 90;
            } else if (model_code[1] == 'Y' && measurement_rated_capacity == 16000) {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -95;
                limit_thresholds.charge_overcurrent = 93;
                protection_thresholds.discharge_overcurrent = -95;
                protection_thresholds.charge_overcurrent = 93;
            } else if ((model_code[1] == 'W' || model_code[1] == 'X' || model_code[1] == 'Z' ||
                        model_code[1] == 'F') &&
                       measurement_rated_capacity == 18600) {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -95;
                limit_thresholds.charge_overcurrent = 93;
                protection_thresholds.discharge_overcurrent = -95;
                protection_thresholds.charge_overcurrent = 93;
            } else {
                model_current_class = 2;
                if (measurement_rated_capacity >= 16000) {
                    limit_thresholds.discharge_overcurrent = -90;
                    limit_thresholds.charge_overcurrent = 85;
                    protection_thresholds.discharge_overcurrent = -95;
                    protection_thresholds.charge_overcurrent = 90;
                } else {
                    limit_thresholds.discharge_overcurrent =
                        -(measurement_rated_capacity / 200 + 5);
                    limit_thresholds.charge_overcurrent = measurement_rated_capacity / 200 + 5;
                    protection_thresholds.discharge_overcurrent =
                        -(measurement_rated_capacity / 200 + 10);
                    protection_thresholds.charge_overcurrent = measurement_rated_capacity / 200 + 10;
                }
            }
            eeprom_write_word(0xa8, limit_thresholds.discharge_overcurrent);
            eeprom_write_word(0xaa, protection_thresholds.discharge_overcurrent);
            eeprom_write_word(0xa2, limit_thresholds.charge_overcurrent);
            eeprom_write_word(0xa4, protection_thresholds.charge_overcurrent);
        } else if (model_code[0] == 'A') {
            current_adc_options = 1;
            if (model_code[1] == 'B') {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -125;
                limit_thresholds.charge_overcurrent = 110;
                protection_thresholds.discharge_overcurrent = -130;
                protection_thresholds.charge_overcurrent = 115;
                peer_current_excess_threshold = 1000;
            } else if (model_code[1] == 'C') {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -110;
                limit_thresholds.charge_overcurrent = 100;
                protection_thresholds.discharge_overcurrent = -120;
                protection_thresholds.charge_overcurrent = 110;
                peer_current_excess_threshold = 500;
            } else if (model_code[1] == 'H') {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -160;
                limit_thresholds.charge_overcurrent = 150;
                protection_thresholds.discharge_overcurrent = -180;
                protection_thresholds.charge_overcurrent = 180;
                peer_current_excess_threshold = 1000;
            }
            eeprom_write_word(0xa8, limit_thresholds.discharge_overcurrent);
            eeprom_write_word(0xaa, protection_thresholds.discharge_overcurrent);
            eeprom_write_word(0xa2, limit_thresholds.charge_overcurrent);
            eeprom_write_word(0xa4, protection_thresholds.charge_overcurrent);
        } else if (model_code[0] == 'P') {
            current_adc_options = 1;
            if (model_code[1] == 'B') {
                model_current_class = 4;
                limit_thresholds.discharge_overcurrent = -125;
                limit_thresholds.charge_overcurrent = 110;
                protection_thresholds.discharge_overcurrent = -130;
                protection_thresholds.charge_overcurrent = 115;
                peer_current_excess_threshold = 1000;
            } else {
                model_current_class = 2;
                limit_thresholds.discharge_overcurrent =
                    -(measurement_rated_capacity / 200 + 10);
                limit_thresholds.charge_overcurrent = measurement_rated_capacity / 200 + 10;
                protection_thresholds.discharge_overcurrent =
                    -(measurement_rated_capacity / 200 + 15);
                protection_thresholds.charge_overcurrent = measurement_rated_capacity / 200 + 15;
                peer_current_excess_threshold = 500;
            }
            eeprom_write_word(0xa8, limit_thresholds.discharge_overcurrent);
            eeprom_write_word(0xaa, protection_thresholds.discharge_overcurrent);
            eeprom_write_word(0xa2, limit_thresholds.charge_overcurrent);
            eeprom_write_word(0xa4, protection_thresholds.charge_overcurrent);
        } else {
            current_adc_options = 0;
            model_current_class = 2;
            if (measurement_rated_capacity <= 6000) {
                limit_thresholds.discharge_overcurrent = -31;
                limit_thresholds.charge_overcurrent = 31;
                protection_thresholds.discharge_overcurrent = -36;
                protection_thresholds.charge_overcurrent = 36;
            } else {
                limit_thresholds.discharge_overcurrent = -70;
                limit_thresholds.charge_overcurrent = 70;
                protection_thresholds.discharge_overcurrent = -75;
                protection_thresholds.charge_overcurrent = 75;
            }
            eeprom_write_word(0xa8, limit_thresholds.discharge_overcurrent);
            eeprom_write_word(0xaa, protection_thresholds.discharge_overcurrent);
            eeprom_write_word(0xa2, limit_thresholds.charge_overcurrent);
            eeprom_write_word(0xa4, protection_thresholds.charge_overcurrent);
        }
    } else if (can_inverter_flags[0] & 4) {
        can_inverter_flags[0] &= ~4;
        eeprom_write_word(0x0c, measurement_rated_capacity);
    } else if (can_inverter_flags[0] & 8) {
        can_inverter_flags[0] &= ~8;
        eeprom_write_value32(0x28, calibration_scale_2);
        eeprom_write_word(0x72, calibration_offset_2);
        eeprom_write_value32(0x2c, calibration_scale_3);
        eeprom_write_word(0x74, calibration_offset_3);
        calibration_marker |= (uchar)eeprom_read_word(0x76);
        eeprom_write_word(0x76, calibration_marker);
    } else if (can_inverter_flags[0] & 0x10) {
        can_inverter_flags[0] &= ~0x10;
        eeprom_write_value32(0x20, calibration_scale_0);
        eeprom_write_word(0x6e, calibration_offset_0);
        eeprom_write_value32(0x24, calibration_scale_1);
        eeprom_write_word(0x70, calibration_offset_1);
        calibration_marker |= eeprom_read_word(0x76) & 0xff00;
        eeprom_write_word(0x76, calibration_marker);
    } else if (can_inverter_flags[0] & 0x20) {
        can_inverter_flags[0] &= ~0x20;
    } else if (can_inverter_flags[0] & 0x40) {
        can_inverter_flags[0] &= ~0x40;
    } else if (can_inverter_flags[0] & 0x80) {
        can_inverter_flags[0] &= ~0x80;
        shutdown_request_flags |= 2;
    }
}

/* CAN task: at address 0, after 1000 start-up steps, the CAN1 side (when enabled) and the
   settings the inverter sent; on every pack, the stack side once the stack is up. */
void can_task(void) {
    while (1) {
        os_flags_pend(0);
        if (pack_address == 0) {
            if (can_startup_ticks < 1000)
                can_startup_ticks++;
            else
                can_startup_done = 1;
            if (settings_initialized == 1 && can_startup_done == 1)
                can1_task();
            if (can_inverter_flags[0] != 0)
                can_load_inverter_settings();
        }
        if (output_enable_delay > 25)
            can2_stack_task();
        task_heartbeat_ticks[3] = 0;
        if (update_mode == 1 || update_comm_hold == 1) {
            control_scheduler_words[0x24] = 0;
            control_scheduler_words[0x23] = 10;
        } else {
            control_scheduler_words[0x24] = 0;
            control_scheduler_words[0x23] = 10;
        }
    }
}
