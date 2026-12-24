/* 3021/3022 HR1 recovery enable and stage telemetry. */
extern unsigned char heating_inhibit;
#include "../../include/bms_heating.h"
/* section: .constdata 0x0803B5A8 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: coordination_initialize_registers 0x080204AC, coordination_update_registers 0x080204FC, coordination_record_event 0x0802077C, heating_state 0x2000011F, heating_inhibit 0x200000B8, coordination_registers 0x20003A5C, model_code 0x20000084, system_rated_capacity 0x200001AC, date_now 0x200001BE, measurement_current 0x2000015C, coordination_event_counts 0x200019A2, update_request 0x200000EF, update_acknowledged 0x200000F0, peer_auxiliary_state_present 0x2000014D, published_register_16 0x200005B8, peer_mode_one_summary 0x20000150, afe_balance_mask 0x200000D6, shutdown_request_flags 0x200000A7, peer_mode_two_summary 0x20000151, protection_flag_bytes 0x200003A8, all_packs_overvoltage 0x200000DF, all_packs_undervoltage 0x200000DE, published_status_word 0x200005BA, published_fault_word 0x200005BC, tx_length 0x200005BE, protocol_pack 0x20003DFC, system_soc 0x200001B2, temperature_readings 0x200015C8, limit_thresholds 0x2000194C, combined_charge_current_limit 0x20000152, combined_discharge_current_limit 0x20000154, compensated_cell_voltages 0x20001568, coordination_crc16 0x08020A16, coordination_parse_byte 0x08020A64, coordination_receive_byte 0x08020CE8, inverter_probe_receive_byte 0x0802EFA2, inverter_receive_byte 0x0802EFD6, can1_bus_mode 0x2000010F, coordination_transmit_interrupt 0x08020CF8, coordination_reply_registers 0x08020D3C, coordination_reply_paged_registers 0x08020ED6, coordination_poll 0x080211B6, crc_stored 0x20000044, usart3_tx_done 0x20000051, staged_reconnect_request 0x200000E0, update_comm_hold 0x200000E4, master_update_block_ready 0x200000E5, update_mode 0x200000E7, update_start_request 0x200000FA, restart_request 0x200000FC, pack_address 0x20000191, os_task_dly_idx 0x2000078A, runtime_timers 0x2000113C, chain_rx 0x200038F8, chain_tx 0x2000395C, chain_page 0x20003BEC, firmware_update_payload 0x20001A61, tx_sent 0x200005BF, packet_done 0x200005C0, packet_valid 0x200005C1, exception_code 0x200005C2, cached_overvoltage 0x200005C3, cached_undervoltage 0x200005C4, packet_timeout 0x200005C5, register_count 0x200005C6, start_register 0x200005C8, rx_phase_count 0x200005CA, rx_length 0x200005CC, rx_state 0x200005CE, packet_crc 0x200005D0, update_prefix 0x200005D2, fw_length_ready 0x200000EC, update_idle_ticks 0x200000F4, limit_flag_bytes 0x20000388, coordination_hold 0x200000B3, coordination_reply_enable 0x200000E6, coordination_register_5 0x20000106 */
/* I follow inter-pack framing, register publication and coordination here.
   This unit owns packet progress, CRC state and cached control bytes;
   serial transport, runtime timers and register_protocol.c are its neighbours.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/bms_timers.h"
#include "../../include/bms_dates.h"
extern ushort coordination_registers[];
extern uchar model_code[], protocol_pack[];
extern float system_rated_capacity, measurement_current;
extern uchar update_request, update_acknowledged, peer_auxiliary_state_present, published_register_16, peer_mode_one_summary;
extern uchar shutdown_request_flags, peer_mode_two_summary, all_packs_overvoltage, all_packs_undervoltage;
extern volatile uchar protection_flag_bytes[];
extern ushort published_status_word, published_fault_word;
extern ushort afe_balance_mask, system_soc, combined_charge_current_limit, combined_discharge_current_limit;
extern ushort temperature_readings[], limit_thresholds[], compensated_cell_voltages[], coordination_event_counts[];
extern void runtime_publish_date(void);
extern uint bcd_to_byte(uint value);
extern uint eeprom_write_word(uint offset, uint value);
extern uint __aeabi_f2uiz(float value);
extern int __aeabi_f2iz(float value);

extern uchar cached_overvoltage, cached_undervoltage;

/* Initializes the published register bank and model identification. */
void coordination_initialize_registers(void) {
    uchar i = 0;
    do {
        coordination_registers[i] = 0xffff;
    } while (++i < 200);
    coordination_registers[0] = 0x65;
    i = 0;
    do {
        coordination_registers[i + 5] = (model_code[2 * i] << 8) + model_code[2 * i + 1];
    } while (++i < 5);
    coordination_registers[11] = __aeabi_f2uiz(system_rated_capacity / 100.0f);
    coordination_registers[12] = 0x30;
}

extern uchar heating_state[4];

/* Fills the coordination registers for the inverter: clock, capacity, version, status and
   fault words, state of charge, voltage, current, temperature, limits and the 16 cell
   voltages. Register 15 also carries the heater state: 2 while heating_state[2] is set, 4
   while heating_state[1] is. */
void coordination_update_registers(void) {
    /* match: Acquire the date view after publication; volatile reads preserve
       the native load order. The original declaration spelling is unknown. */
    volatile date_t *date;
    uint stamp;
    ushort status = 0;
    float current;
    uchar i;
    ushort found;
    uint maximum;
        { unsigned int z; z = (unsigned int)(current == 0); }
    runtime_publish_date();
    date = &date_now;
    stamp = bcd_to_byte(date->d[0]) * 16;
    stamp = (stamp + bcd_to_byte(date->d[1])) * 32;
    stamp = (stamp + bcd_to_byte(date->d[2])) * 32;
    stamp = (stamp + bcd_to_byte(date->d[3])) * 64;
    stamp = (stamp + bcd_to_byte(date->d[4])) * 64;
    stamp += bcd_to_byte(date->d[5]);
    coordination_registers[11] = __aeabi_f2uiz(system_rated_capacity / 100.0f);
    coordination_registers[13] = 0xfab; /* 4011 */
    if (update_request)
        update_acknowledged = 1;
    else
        update_acknowledged = 0;
    coordination_registers[14] = update_acknowledged;
    if (peer_auxiliary_state_present)
        status = 1;
    else
        status = 0;
    if (heating_state[2])
        status |= 2;
    else if (heating_state[1])
        status |= 4;
    coordination_registers[15] = status;
    coordination_registers[16] = published_register_16;
    coordination_registers[17] = stamp;
    coordination_registers[18] = stamp >> 16;
    current = measurement_current;
    if (current > 0.0f)
        status = 2;
    else if (current < 0.0f)
        status = 3;
    else
        status = 1;
    status |= 4;
    if (peer_mode_one_summary)
        status &= ~4;
    if (afe_balance_mask == 0)
        status |= 8;
    if (shutdown_request_flags)
        status |= 16;
    if (peer_mode_two_summary && !peer_mode_one_summary)
        status |= 32;
    if (protection_flag_bytes[2] & 4)
        status |= 64;
    if (protection_flag_bytes[2] & 2)
        status |= 128;
    coordination_registers[19] = status;
    published_status_word = status;
    if (protection_flag_bytes[0] & 64)
        status = 1;
    else
        status = 0;
    if (protection_flag_bytes[0] & 64)
        status |= 2;
    if (all_packs_overvoltage == 1 || cached_overvoltage == 1) {
        status |= 4;
        cached_overvoltage = all_packs_overvoltage;
        cached_undervoltage = 0;
        i = 0;
        do {
            if (protocol_pack[i * 151 + 0x92]) {
                protocol_pack[i * 151 + 0x8b] = 0;
                protocol_pack[i * 151 + 0x89] = 0;
            }
        } while (++i < 6);
    }
    if (all_packs_undervoltage == 1 || cached_undervoltage == 1) {
        status |= 8;
        cached_undervoltage = all_packs_undervoltage;
        cached_overvoltage = 0;
        i = 0;
        do {
            if (protocol_pack[i * 151 + 0x92]) {
                protocol_pack[i * 151 + 0x8b] = 0;
                protocol_pack[i * 151 + 0x89] = 0;
            }
        } while (++i < 6);
    }
    if (protection_flag_bytes[1] & 2)
        status |= 16;
    if (protection_flag_bytes[1] & 1)
        status |= 32;
    if (protection_flag_bytes[1] & 8)
        status |= 64;
    if (protection_flag_bytes[1] & 4)
        status |= 128;
    coordination_registers[20] = status;
    published_fault_word = status;
    coordination_registers[21] = system_soc;
    found = 0;
    i = 0;
    do {
        if (protocol_pack[i * 151 + 0x92] == 1) {
            stamp = *(uint *)&protocol_pack[i * 151 + 0x2f];
            found++;
            break;
        }
    } while (++i < 6);
    if (found == 0)
        stamp = *(ushort *)&protocol_pack[0x37];
    coordination_registers[22] = stamp / 10;
    coordination_registers[23] = __aeabi_f2iz(current / 10.0f);
    maximum = temperature_readings[0];
    i = 0;
    do {
        if (maximum < temperature_readings[i])
            maximum = temperature_readings[i];
    } while (++i < 3);
    coordination_registers[24] = ((int)maximum - 0xaaa) / 10;
    coordination_registers[25] = limit_thresholds[4] * 100;
    coordination_registers[26] = combined_charge_current_limit;
    coordination_registers[27] = combined_discharge_current_limit;
    i = 0;
    do {
        coordination_registers[i + 0x71] = compensated_cell_voltages[i];
    } while (++i < 16);
}

/* Increments an EEPROM event count and publishes its timestamp. */
void coordination_record_event(uint channel) {
    uint stamp;
    runtime_publish_date();
    stamp = bcd_to_byte(date_now.d[0]) * 16;
    stamp = (stamp + bcd_to_byte(date_now.d[1])) * 32;
    stamp = (stamp + bcd_to_byte(date_now.d[2])) * 32;
    stamp = (stamp + bcd_to_byte(date_now.d[3])) * 64;
    stamp = (stamp + bcd_to_byte(date_now.d[4])) * 64;
    stamp += bcd_to_byte(date_now.d[5]);
    if (channel == 0) {
        coordination_event_counts[0]++;
        eeprom_write_word(0x500, coordination_event_counts[0]);
        coordination_registers[32] = coordination_event_counts[0];
        coordination_registers[33] = stamp;
        coordination_registers[34] = stamp >> 16;
    } else if (channel == 1) {
        coordination_event_counts[1]++;
        eeprom_write_word(0x502, coordination_event_counts[1]);
        coordination_registers[35] = coordination_event_counts[1];
        coordination_registers[36] = stamp;
        coordination_registers[37] = stamp >> 16;
    } else if (channel == 2) {
        coordination_event_counts[2]++;
        eeprom_write_word(0x504, coordination_event_counts[2]);
        coordination_registers[48] = coordination_event_counts[2];
        coordination_registers[50] = stamp;
        coordination_registers[51] = stamp >> 16;
    } else if (channel == 3) {
        coordination_event_counts[3]++;
        eeprom_write_word(0x506, coordination_event_counts[3]);
        coordination_registers[49] = coordination_event_counts[3];
        coordination_registers[52] = stamp;
        coordination_registers[53] = stamp >> 16;
    } else if (channel == 4) {
        coordination_event_counts[4]++;
        eeprom_write_word(0x508, coordination_event_counts[4]);
        coordination_registers[54] = coordination_event_counts[4];
        coordination_registers[56] = stamp;
        coordination_registers[57] = stamp >> 16;
    } else if (channel == 5) {
        coordination_event_counts[5]++;
        eeprom_write_word(0x50A, coordination_event_counts[5]);
        coordination_registers[55] = coordination_event_counts[5];
        coordination_registers[58] = stamp;
        coordination_registers[59] = stamp >> 16;
    } else if (channel == 6) {
        coordination_event_counts[6]++;
        eeprom_write_word(0x50C, coordination_event_counts[6]);
        coordination_registers[64] = coordination_event_counts[6];
        coordination_registers[66] = stamp;
        coordination_registers[67] = stamp >> 16;
    } else if (channel == 7) {
        coordination_event_counts[7]++;
        eeprom_write_word(0x50E, coordination_event_counts[7]);
        coordination_registers[65] = coordination_event_counts[7];
        coordination_registers[68] = stamp;
        coordination_registers[69] = stamp >> 16;
    } else if (channel == 8) {
        coordination_event_counts[8]++;
        eeprom_write_word(0x510, coordination_event_counts[8]);
        coordination_registers[70] = coordination_event_counts[8];
        coordination_registers[72] = stamp;
        coordination_registers[73] = stamp >> 16;
    } else if (channel == 9) {
        coordination_event_counts[9]++;
        eeprom_write_word(0x512, coordination_event_counts[9]);
        coordination_registers[71] = coordination_event_counts[9];
        coordination_registers[74] = stamp;
        coordination_registers[75] = stamp >> 16;
    }
    if (channel == 10) {
        coordination_event_counts[10]++;
        eeprom_write_word(0x514, coordination_event_counts[10]);
        coordination_registers[80] = coordination_event_counts[10];
        coordination_registers[81] = stamp;
        coordination_registers[82] = stamp >> 16;
    } else if (channel == 11) {
        coordination_event_counts[11]++;
        eeprom_write_word(0x516, coordination_event_counts[11]);
        coordination_registers[83] = coordination_event_counts[11];
        coordination_registers[84] = stamp;
        coordination_registers[85] = stamp >> 16;
    } else if (channel == 12) {
        coordination_event_counts[12]++;
        eeprom_write_word(0x518, coordination_event_counts[12]);
        coordination_registers[96] = coordination_event_counts[12];
        coordination_registers[97] = stamp;
        coordination_registers[98] = stamp >> 16;
    }
}

/* Complete chain protocol unit. The first three functions also have an independent prefix proof. */

#include "../../include/ghidra_types.h"

#include "../../include/stdperiph_types.h"

/* Initialized UART state; all 23 decoded bytes are zero (4010 drops the packet counter). */
uchar tx_length = 0;
uchar tx_sent = 0;
volatile uchar packet_done = 0;
uchar packet_valid = 0;
uchar exception_code = 0;
uchar cached_overvoltage = 0;
uchar cached_undervoltage = 0;
uchar packet_timeout = 0;
ushort register_count = 0;
ushort start_register = 0;
volatile ushort rx_phase_count = 0;
ushort rx_length = 0;
volatile ushort rx_state = 0;
ushort packet_crc = 0;
uchar update_prefix[3] = {0};
/* Buffers owned by this source unit, verified with the complete linked object. */
uchar chain_rx[100];
uchar chain_tx[256];
ushort coordination_registers[200];
uchar chain_page[130];
void __aeabi_memcpy8(void *, const void *, uint);
void runtime_timer_start(int, undefined4);
uchar USART_GetITStatus(void *, ushort);
void USART_ITConfig(void *, ushort, uchar);
void os_task_delay(int, ushort, ushort);
void board_set_pb2(int);
void runtime_timer_stop(int);
void coordination_reply_paged_registers(uchar *request, uint function_code);
void coordination_transmit_interrupt();
uint coordination_crc16(byte *data, uint length);
void coordination_poll();
void coordination_parse_byte(uchar received_byte);
void coordination_receive_byte(uchar received_byte);
void inverter_probe_receive_byte(uchar received_byte);
void inverter_receive_byte(uchar received_byte);
extern uchar can1_bus_mode;
void coordination_reply_registers(int function_code);

/* Computes nibble-table CRC16 over a byte buffer.
   match: The sixteen-entry nibble table remains a local initializer. */
uint coordination_crc16(byte *data, uint length) {
    ushort byte_index = 0;
    uint crc = 0xffff;
    ushort nibble_table[16] = {0x0,    0xcc01, 0xd801, 0x1400, 0xf001, 0x3c00, 0x2800, 0xe401,
                               0xa001, 0x6c00, 0x7800, 0xb401, 0x5000, 0x9c01, 0x8801, 0x4400};
    uchar received;
    uint half_crc;

    for (; byte_index < length; byte_index = byte_index + 1 & 0xffff) {
        received = *data++;
        half_crc = (uint)nibble_table[(received ^ crc) & 0xf] ^ crc >> 4;
        crc = (uint)nibble_table[(half_crc ^ received >> 4) & 0xf] ^ half_crc >> 4;
    }
    return crc;
}

extern uchar crc_stored[];
extern uchar update_comm_hold[];
extern uchar master_update_block_ready[];
extern uchar fw_length_ready;
extern uchar pack_address[];
extern ushort update_idle_ticks;
extern uchar chain_rx[];

extern uchar firmware_update_payload[];
/* Parses firmware-prefix and register frames one received byte at a time.
   match: I retain the selected-prefix pointer assignment inside the state test. */
void coordination_parse_byte(uchar received_byte) {
    uint expected_address;

    uchar received_char;
    ushort position;
    ushort received_length;
    ushort byte_index;
    ushort checksum;

    uchar *header;
    ushort state;
    checksum = 0;
    byte_index = 0;
    if (runtime_timers[24].elapsed != '\0') {
        rx_state = 0;
        rx_length = 0;
    }
    runtime_timer_start(0x18, 5);
    received_char = (char)received_byte;
    if ((update_comm_hold[0] == '\x01') && (master_update_block_ready[0] == '\0')) {
        if ((header = update_prefix, (position = (uint)rx_phase_count) == 0)) {
            if ((received_byte == 0x48) || (received_byte == 0x45)) {
                header[0] = received_char;
                rx_phase_count = 1;
            } else {
                rx_phase_count = 0; /* 4011: as 4009 */
            }
        } else if (position == 1) {
            if ((received_byte == 0x45) || (received_byte == 0x4e)) {
                update_prefix[1] = received_char;
                rx_phase_count = 2;
            } else {
                rx_phase_count = 0;
            }
        } else if (position == 2) {
            if (received_byte == 0x44) {
                update_prefix[2] = received_byte;
                rx_phase_count = 3;
            } else {
                rx_phase_count = 0;
            }
            update_idle_ticks = 0;
        } else {
            firmware_update_payload[position - 3] = received_char;
            if (((update_prefix[0] == 'E') && (update_prefix[1] == 'N')) &&
                (update_prefix[2] == 'D')) {
                rx_phase_count = ++position;
                if (position >= 7) {
                    (*(int *)(crc_stored)) = (uint)firmware_update_payload[0] * 0x1000000 +
                                   (uint)firmware_update_payload[1] * 0x10000 +
                                   (uint)firmware_update_payload[2] * 0x100 +
                                   (uint)firmware_update_payload[3];
                    fw_length_ready = 1;
                    rx_phase_count = 0;
                }
            } else {
                received_length = ++position;
                {
                    uint frame_limit = 0x405;
                    rx_phase_count = received_length;
                    if (received_length >= frame_limit) {
                        do {
                            checksum = checksum + firmware_update_payload[byte_index];
                            byte_index = byte_index + 1 & 0xffff;
                        } while (byte_index < 0x400);
                        if (received_length > 0x40d) {
                            rx_phase_count = 0x40d;
                        }
                        received_length = rx_phase_count;
                        packet_crc = firmware_update_payload[received_length - 5];
                        packet_crc <<= 8;
                        packet_crc += firmware_update_payload[received_length - 4];
                        if (packet_crc == checksum) {
                            master_update_block_ready[0] = '\x01';
                        }
                        rx_phase_count = 0;
                    }
                }
            }
        }
    } else {
        state = rx_state;
        switch (state) {
        case 0:
            expected_address = pack_address[0] + 1;

            if (received_byte == expected_address || (received_byte <= 6)) {
                rx_phase_count = 0;
                rx_length = 1;
                chain_rx[0] = received_char;
                rx_state = state + 1;
            } else {
                rx_state = 6;
            }
            break;
        case 1:
            byte_index = rx_length++;
            chain_rx[byte_index] = received_char;
            rx_state = state + 1;
            break;
        case 2:
            byte_index = rx_length++;
            chain_rx[byte_index] = received_char;
            if (++rx_phase_count >= 2) {
                rx_phase_count = 0;
                rx_state = state + 1;
            }
            break;
        case 3:
            byte_index = rx_length++;
            chain_rx[byte_index] = received_char;
            if (++rx_phase_count >= 2) {
                rx_phase_count = 0;
                register_count = chain_rx[4];
                register_count <<= 8;
                register_count += chain_rx[5];
                if (chain_rx[1] == '\x10') {
                    rx_state = 5;
                } else {
                    rx_state = 4;
                }
            }
            break;
        case 5:
            byte_index = rx_length++;
            chain_rx[byte_index] = received_char;
            if ((uint)++rx_phase_count >= (uint)register_count * 2 + 1) {
                rx_phase_count = 0;
                rx_state = 4;
            }
            break;
        case 4:
            received_length = (uint)rx_length;
            byte_index = received_length + 1;
            position = byte_index & 0xffff;
            rx_length = (ushort)byte_index;
            chain_rx[received_length] = received_char;
            if (++rx_phase_count >= 2) {
                rx_phase_count = 0;
                packet_done = 1;
                rx_state = 0;
                packet_crc = chain_rx[position - 1];
                packet_crc <<= 8;
                packet_crc += chain_rx[position - 2];
                if ((coordination_crc16((byte *)&chain_rx[0], position - 2 & 0xffff)) ==
                    packet_crc) {
                    packet_valid = 1; /* 4011: a valid packet no longer sets bus mode 0 */
                }
            }
            break;
        }
    }
    return;
}

/* Coordination-port (USART3) byte: to the protocol probe while the bus mode is 0xFF,
   otherwise to the receiver of the bus mode. */
void coordination_receive_byte(uchar received_byte) {
    if (can1_bus_mode != 0xff) {
        inverter_receive_byte(received_byte);
        return;
    }
    inverter_probe_receive_byte(received_byte);
}

extern uchar usart3_tx_done[];
extern uchar chain_rx[];

/* Feeds UART4 transmit data until the queued frame is complete. */
void coordination_transmit_interrupt() {
    if (USART_GetITStatus((void *)0x40004800, 0x727)) {
        if (tx_sent < tx_length) {
            (*(volatile ushort *)0x40004804) = chain_tx[tx_sent++];
        } else {
            USART_ITConfig((void *)0x40004800, 0x727, 0);
            tx_sent = 0;
            usart3_tx_done[0] = 1;
        }
    }
}

extern uchar update_comm_hold[];
extern uchar update_request;
extern uchar update_acknowledged;
extern uchar pack_address[];
extern ushort os_task_dly_idx;
extern uchar chain_rx[];
extern ushort coordination_registers[];

/* Builds normal or exception register responses and queues transmission. */
void coordination_reply_registers(int function_code) {

    uint enabled;
    uint i;
    uchar next;
    ushort start, count, value;
    uint crc;

    tx_length = 0;
    chain_tx[tx_length++] = pack_address[0] + 1;
    chain_tx[tx_length++] = function_code;
    i = 0;
    do {
        os_task_delay((uchar)os_task_dly_idx, 6, 10);
        i = (i + 1) & 0xff;
    } while (i < 5);
    if (function_code == 3) {
        chain_tx[tx_length++] = register_count * 2;
        if (register_count > 199)
            register_count = 199;
        for (i = (uchar)start_register; i < start_register + register_count; i = (i + 1) & 0xff) {
            chain_tx[tx_length++] = coordination_registers[i] >> 8;
            chain_tx[tx_length++] = coordination_registers[i];
        }
        enabled = 1;
        if (update_acknowledged) {
            update_comm_hold[0] = enabled;
            update_request = 0;
            update_acknowledged = 0;
        }
    } else if (function_code == 6) {
        chain_tx[tx_length++] = start_register >> 8;
        chain_tx[tx_length++] = start_register;
        if (start_register == 5) {
            if ((model_code[0] == 'A' || model_code[0] == 'P') && model_code[1] == 'B') {
                chain_tx[tx_length++] = 0;
                chain_tx[tx_length++] = 1;
            } else {
                chain_tx[tx_length++] = 0;
                chain_tx[tx_length++] = 0;
            }
        } else {
            chain_tx[tx_length++] = 0;
            chain_tx[tx_length++] = 0;
        }
    } else {
        if (tx_length > 254)
            tx_length = 254;
        chain_tx[tx_length++] = exception_code;
    }
    if (tx_length > 253)
        tx_length = 253;
    crc = coordination_crc16(chain_tx, tx_length);
    chain_tx[tx_length++] = crc;
    chain_tx[tx_length++] = crc >> 8;
    board_set_pb2(1);
    os_task_delay((uchar)os_task_dly_idx, 5, 10);
    tx_sent = 0;
    USART_ITConfig((void *)0x40004800, 0x727, 1);
}

extern ushort os_task_dly_idx;
extern uchar chain_rx[];
extern uchar chain_page[];
extern uchar protocol_pack[];

static __inline void chain_word(ushort value, uchar *dst) {
    dst[0] = value >> 8;
    dst[1] = value;
}
/* Checks a maximum sixty-register page and serializes the selected data.
   match: reply_length is assigned in the supported first-page branch.
   The out-of-page C path leaves it unset; I retain this as an open reconstruction question. */
void coordination_reply_paged_registers(uchar *request, uint function_code) {
    uint word_value;
    uchar invalid_request;
    uint buffer_index;
    int temperature_word;
    uint dword_value;
    uint frame_word;
    uint reply_length;
    ushort delay_count;
    uint index;
    uint register_count;

    ushort copy_index;
    uchar *record;
    invalid_request = false;
    chain_tx[0] = chain_rx[0];
    chain_tx[1] = function_code;
    chain_tx[2] = chain_rx[2];
    chain_tx[3] = chain_rx[3];
    delay_count = 0;
    do {
        os_task_delay((uint)(byte)os_task_dly_idx, 6, 10);
        delay_count = delay_count + 1;
    } while (delay_count < 5);
    frame_word = request[2];
    frame_word = (frame_word << 8) | request[3];
    register_count = request[4];
    register_count = (register_count << 8) | request[5];
    if ((register_count > 0x3c) || (register_count == 0)) {
        invalid_request = true;
    }
    if ((frame_word / 0x3c + 1) * 0x3c < frame_word + register_count) {
        invalid_request = true;
    }
    if (invalid_request == true) {
        frame_word = coordination_crc16(&chain_tx[0], 1);
        chain_tx[2] = (char)frame_word;
        chain_tx[3] = (char)(frame_word >> 8);
        tx_sent = 0;
        tx_length = 4;
        return;
    }
    index = chain_rx[0] - 1 & 0xff;
    if (index >= 6) {
        index = 6;
    }
    buffer_index = 0;
    do {
        chain_page[buffer_index] = 0;
        buffer_index = buffer_index + 1 & 0xffff;
    } while (buffer_index < 0x78);
    if (frame_word < 0x3c) {
        buffer_index = 0;
        record = protocol_pack;
        record += index * 151;
        do {
            chain_page[buffer_index] = record[2 + buffer_index];
            buffer_index = buffer_index + 1 & 0xffff;
        } while (buffer_index < 0x15);
        chain_page[21] = 0;
        temperature_word = *(ushort *)(record + 126) - 0xaaa;
        chain_page[22] = (undefined1)((uint)temperature_word >> 8);
        chain_page[23] = (undefined1)temperature_word;
        temperature_word = *(ushort *)(record + 128) - 0xaaa;
        chain_page[24] = (undefined1)((uint)temperature_word >> 8);
        chain_page[25] = (undefined1)temperature_word;
        temperature_word = *(ushort *)(record + 130) - 0xaaa;
        chain_page[26] = (undefined1)((uint)temperature_word >> 8);
        chain_page[27] = (undefined1)temperature_word;
        temperature_word = *(ushort *)(record + 132) - 0xaaa;
        chain_page[28] = (undefined1)((uint)temperature_word >> 8);
        chain_page[29] = (undefined1)temperature_word;
        temperature_word = *(ushort *)(record + 134) - 0xaaa;
        chain_page[30] = (undefined1)((uint)temperature_word >> 8);
        chain_page[31] = (undefined1)temperature_word;
        word_value = *(ushort *)(record + 0);
        chain_page[32] = (uchar)(word_value >> 8);
        chain_page[33] = (uchar)word_value;
        word_value = record[136];
        chain_page[34] = (uchar)(word_value >> 8);
        chain_page[35] = (uchar)word_value;
        chain_page[36] = 0;
        chain_page[37] = 0;
        chain_page[38] = 0;
        chain_page[39] = 0;
        chain_page[40] = 0;
        chain_page[41] = 0;
        chain_page[42] = record[44];
        word_value = *(ushort *)(record + 45);
        chain_page[43] = (uchar)(word_value >> 8);
        chain_page[44] = (uchar)word_value;
        dword_value = *(undefined4 *)(record + 47);
        chain_page[45] = (undefined1)((uint)dword_value >> 0x18);
        chain_page[46] = (undefined1)((uint)dword_value >> 0x10);
        chain_page[47] = (undefined1)((uint)dword_value >> 8);
        chain_page[48] = (undefined1)dword_value;
        /* match: the load inside the high-byte store gives the image's base-updating loads */
        chain_page[49] = (uchar)((word_value = *(ushort *)(record + 55)) >> 8);
        chain_page[50] = (uchar)word_value;
        dword_value = *(undefined4 *)(record + 57);
        chain_page[51] = (undefined1)((uint)dword_value >> 0x18);
        chain_page[52] = (undefined1)((uint)dword_value >> 0x10);
        chain_page[53] = (undefined1)((uint)dword_value >> 8);
        chain_page[54] = (undefined1)dword_value;
        dword_value = *(undefined4 *)(record + 61);
        chain_page[55] = (undefined1)((uint)dword_value >> 0x18);
        chain_page[56] = (undefined1)((uint)dword_value >> 0x10);
        chain_page[57] = (undefined1)((uint)dword_value >> 8);
        chain_page[58] = (undefined1)dword_value;
        dword_value = *(undefined4 *)(record + 65);
        chain_page[59] = (undefined1)((uint)dword_value >> 0x18);
        chain_page[60] = (undefined1)((uint)dword_value >> 0x10);
        chain_page[61] = (undefined1)((uint)dword_value >> 8);
        chain_page[62] = (undefined1)dword_value;
        dword_value = *(undefined4 *)(record + 69);
        chain_page[63] = (undefined1)((uint)dword_value >> 0x18);
        chain_page[64] = (undefined1)((uint)dword_value >> 0x10);
        chain_page[65] = (undefined1)((uint)dword_value >> 8);
        chain_page[66] = (undefined1)dword_value;
        chain_page[67] = record[141];
        chain_page[68] = record[74];
        chain_page[69] = record[75];
        chain_page[70] = record[76];
        chain_page[71] = record[77];
        chain_page[72] = record[78];
        chain_page[73] = record[79];
        chain_page[74] = record[80];
        chain_page[75] = record[81];
        chain_page[76] = record[82];
        word_value = *(ushort *)(record + 124);
        chain_page[77] = (uchar)(word_value >> 8);
        chain_page[78] = (uchar)word_value;
        chain_page[79] = record[83];
        index = 0;
        do {
            chain_word(*(ushort *)(record + 88 + index * 2), (&chain_page[80]) + index * 2);
            index = index + 1 & 0xffff;
        } while (index < 0x10);
        temperature_word = *(ushort *)(record + 120) - 0xaaa;
        chain_page[112] = (undefined1)((uint)temperature_word >> 8);
        chain_page[113] = (undefined1)temperature_word;
        temperature_word = *(ushort *)(record + 122) - 0xaaa;
        chain_page[114] = (undefined1)((uint)temperature_word >> 8);
        chain_page[115] = (undefined1)temperature_word;
        word_value = *(ushort *)(record + 84);
        chain_page[116] = (uchar)(word_value >> 8);
        chain_page[117] = (uchar)word_value;
        word_value = *(ushort *)(record + 86);
        chain_page[118] = (uchar)(word_value >> 8);
        chain_page[119] = (uchar)word_value;
        copy_index = frame_word * 2;
        reply_length = 4;
        while (copy_index < frame_word * 2 + register_count * 2) {
            chain_tx[reply_length] = chain_page[copy_index];
            copy_index++;
            reply_length = reply_length + 1 & 0xffff;
        }
    }
    if (reply_length > 0xfd) {
        reply_length = 0xfd;
    }
    frame_word = coordination_crc16(&chain_tx[0], reply_length);
    chain_tx[reply_length] = (char)frame_word;
    (&chain_tx[1])[reply_length] = (char)(frame_word >> 8);
    tx_length = (char)reply_length + '\x02';
    board_set_pb2(1);
    os_task_delay((uint)(byte)os_task_dly_idx, 5, 10);
    tx_sent = 0;
    USART_ITConfig(&(*(volatile ushort *)0x40004800), 0x727, '\x01');
    return;
}

extern uchar staged_reconnect_request[];
extern uchar update_mode[];
extern uchar update_request;
extern uchar update_start_request[];
extern uchar restart_request[];
extern uchar pack_address[];
extern volatile uchar limit_flag_bytes[];
extern uchar coordination_hold, coordination_reply_enable;
extern ushort coordination_register_5;
extern ushort os_task_dly_idx;
extern uchar chain_rx[];

/* Task step for the GivEnergy protocol: watches for silence (which sets limit flag 0 of
   byte 2 at address 0), then answers one request. Function 3 and 4 read registers. Function
   6 writes one: 1 reconnect and heating inhibit, 2 update request, 3 update start, 4
   restart, 5 parallel type. */
void coordination_poll() {
    uint function_code;
    ushort register_value;
    uchar delay_count;

    if (packet_valid == '\0' && coordination_hold == '\0') {
        if (((runtime_timers[6].elapsed != '\0') && ((limit_flag_bytes[2] & 1) == 0)) && (pack_address[0] == '\0')) {
            limit_flag_bytes[2] = limit_flag_bytes[2] | 1;
        }
        if (packet_timeout == '\x01') {
            return;
        }
        delay_count = 0;
        do {
            os_task_delay((uint)(byte)os_task_dly_idx, 5, 10);
            delay_count = delay_count + 1;
        } while (delay_count < 6);
        if (packet_valid == '\0' && packet_timeout == '\0') {
            packet_timeout = '\x01';
            runtime_timer_start(6, 0x4b0);
        }
    } else {
        packet_timeout = '\0';
        limit_flag_bytes[2] &= ~1;
        runtime_timer_stop(6);
    }
    if (packet_done != '\0') {
        packet_done = 0;
        if (coordination_reply_enable == 0) {
            packet_valid = 0;
            packet_done = 0; /* 4011 */
            return;
        }
        exception_code = 0;
        function_code = (uint)chain_rx[1];
        switch (packet_valid) {
        default: {
            packet_valid = '\0';
            start_register = chain_rx[2];
            start_register <<= 8;
            start_register += chain_rx[3];
            switch (function_code) {
            default: {

                function_code = function_code + 0x80 & 0xff;
                exception_code = 1;

            } break;
            case 3: {

                if (start_register > 0x80) {
                    function_code = 0x83;
                    exception_code = 2;
                }

            } break;
            case 4: {

                if (start_register > 0x80) {
                    function_code = 0x84;
                    exception_code = 4;
                }

            } break;
            case 6: {

                register_value = ((uint)chain_rx[4] << 8) + chain_rx[5];
                switch (start_register) {
                case 0:
                    break;
                case 1:
                    if (register_value <= 1) {
                        staged_reconnect_request[0] = register_value;
                        heating_inhibit = 0;
                    } else if (register_value & 2) {
                        heating_inhibit = 1;
                    } else {
                        heating_inhibit = 0;
                    }
                    break;
                case 2:
                    if (update_mode[0] == '\0') {
                        if (register_value < 10) {
                            update_request = register_value;
                        } else {
                            update_request = 0;
                        }
                    } else {
                        update_request = 0;
                    }
                    break;
                case 3:
                    if (register_value <= 1) {
                        update_start_request[0] = register_value;
                    }
                    break;
                case 4:
                    if (register_value <= 1) {
                        (*(ushort *)(restart_request)) = register_value;
                    }
                    break;
                case 5:
                    coordination_register_5 = register_value;
                }

            } break;
            }

        } break;
        case 0: {
            function_code = function_code + 0x80 & 0xff;
            exception_code = 3;
        } break;
        }

        if (function_code == 4 || function_code == 0x84) {
            coordination_reply_paged_registers(chain_rx, function_code);
        } else {
            coordination_reply_registers(function_code);
        }
    }
    return;
}
