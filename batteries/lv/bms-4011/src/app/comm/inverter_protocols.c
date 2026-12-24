/* Inverter-side protocols added in 4010 (one unit, 0x0802E8E4-0x080317B4): frame receivers on
   the coordination port for three alternative inverter protocols (chosen by can1_bus_mode or
   by the probe word), a Pylontech-style ASCII responder (CID2 0x42, 0x4F, 0x51, 0x60-0x64,
   0x92) with its task, Modbus-style master polls and their tasks, and the CAN1 receive paths
   that probe which inverter protocol is on the bus, with two CAN1 transmit routines.
   4010: new; no 4009 counterpart.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: inverter_update_summary 0x0802E8E4, inverter_summary 0x20004D24, can_tx_a_step 0x2000072A, protocol_pack 0x20003DFC, settings_initialized 0x200000DB, measurement_current 0x2000015C, measurement_pack_voltage 0x2000012A, measurement_maximum_temperature 0x2000013E, measurement_minimum_temperature 0x20000140, register_count 0x200005C6, coordination_crc16 0x08020A16, chain_tx 0x2000395C, tx_length 0x200005BE, tx_sent 0x200005BF, coordination_registers 0x20003A5C, system_soc 0x200001B2, combined_charge_current_limit 0x20000152, combined_discharge_current_limit 0x20000154, limit_thresholds 0x2000194C, charge_request 0x20000150, pack_count 0x200000A8, board_set_pb2 0x080235FC, pack_count_peers 0x0801A866, can1_send 0x0802879E, measurement_cell_count 0x20000190, capacity_full_latch 0x200000A3, system_rated_capacity 0x200001AC, inverter_can_send_a 0x0803117C, inverter_can_send_pylon 0x080314C6, USART_ITConfig 0x0803484A, inverter_rx_mode3 0x0802EB8A, inverter_rx_mode1 0x0802EC9A, inverter_rx_mode2 0x0802EE9C, inverter_probe_receive_byte 0x0802EFA2, inverter_receive_byte 0x0802EFD6, can_probe_receive 0x08031072, can1_probe_rx 0x0803108E, can1_mode_rx 0x0803111C, inverter_ascii_task 0x080305F6, inverter_mode2_task 0x08030B20, inverter_mode3_task 0x08030FB0, inverter_ascii_command 0x0802EFF8, inverter_mode2_command 0x080306E8, inverter_mode3_command 0x08030C16, packet_done 0x200005C0, packet_valid 0x200005C1, exception_code 0x200005C2, packet_timeout 0x200005C5, start_register 0x200005C8, chain_rx 0x200038F8, runtime_timers 0x2000113C, limit_flag_bytes 0x20000388, coordination_reply_enable 0x200000E6, os_task_dly_idx 0x2000078A, runtime_timer_start 0x08015422, runtime_timer_stop 0x08015438, os_task_delay 0x08034E36, ascii_hex_to_byte 0x080151B0, ascii_byte_to_hex 0x0801520E, coordination_parse_byte 0x08020A64, can1_receive 0x080294F4, CAN_ClearFlag 0x0803269E, CAN_Receive 0x0803248A, can_mode_probe_count 0x20000604, can1_bus_mode 0x2000010F, pack_address 0x20000191, can_reply_pending 0x20000686, can_hold_ticks 0x200000B6, coordination_hold 0x200000B3 */
#include "../../include/ghidra_types.h"
#include "../../include/bms_peer_types.h"

typedef struct {
    uint StdId;
    uint ExtId;
    uchar IDE;
    uchar RTR;
    uchar DLC;
    uchar Data[8];
    uchar FMI;
} CanRxMsg;
#define CAN1 0x40006400
#define CAN_ID_STD 0
#define CAN_ID_EXT 4

void CAN_ClearFlag(int can, uint flag);
void CAN_Receive(int can, int fifo, CanRxMsg *msg);
void can1_receive(CanRxMsg *msg);
void coordination_parse_byte(uchar received_byte);
void inverter_rx_mode1(uchar received_byte);
void inverter_rx_mode2(uchar received_byte);
void inverter_rx_mode3(uchar received_byte);
void can_probe_receive(CanRxMsg *msg);

extern ushort can_mode_probe_count;
extern uchar can1_bus_mode, pack_address, can_reply_pending, coordination_hold;
extern ushort can_hold_ticks;

#include "../../include/bms_timers.h"
extern volatile uchar packet_done;
extern uchar packet_valid, exception_code, packet_timeout;
extern ushort start_register;
extern uchar chain_rx[100];
extern volatile uchar limit_flag_bytes[];
extern uchar coordination_reply_enable;
extern ushort os_task_dly_idx;
void runtime_timer_start(int, uint);
void runtime_timer_stop(int);
void os_task_delay(int, ushort, ushort);
uchar ascii_hex_to_byte(uchar hi, uchar lo);
void inverter_ascii_command(uchar *frame, uchar cid2);
void ascii_byte_to_hex(int value, uchar *out);
void inverter_mode2_command(uchar *frame, uchar function_code);
void inverter_mode3_command(uchar *frame, uchar function_code);

uchar can_tx_a_step = 0;
uchar can_tx_a_wait = 0;
uchar can_tx_b_step = 0;
uchar can_tx_b_wait = 0;
ushort mode1_phase = 0;
ushort mode1_length = 0;
ushort mode1_state = 0;
ushort mode1_sum = 0;
ushort mode1_errors = 0;
ushort ascii_reply_length = 0;
ushort mode2_phase = 0;
ushort mode2_length = 0;
ushort mode2_state = 0;
ushort mode2_crc = 0;
ushort mode2_errors = 0;
ushort mode3_phase = 0;
ushort mode3_length = 0;
ushort mode3_state = 0;
ushort mode3_crc = 0;
ushort mode3_errors = 0;

/* The system summary the inverter protocols report: from the peer records when packs are
   participating, else from this pack's own measurements. */
typedef struct {
    uchar pack_count;
    uchar pad1;
    ushort voltage;
    int current;
    ushort temperature;
    uchar status;
    uchar alarm;
    uchar protection;
    uchar protection_flags_a;
    uchar protection_flags_b;
    uchar pad15, pad16;
    uchar protection_flags_c;
    uchar pad18, pad19;
    uchar limit_flags_a;
    uchar limit_flags_b;
    uchar limit_flags_c;
    uchar pad23;
} InverterSummary;
InverterSummary inverter_summary;

extern BmsPeerRecord protocol_pack[7];
extern uchar settings_initialized;
extern float measurement_current;
extern ushort measurement_pack_voltage, measurement_maximum_temperature,
    measurement_minimum_temperature;
extern ushort register_count;
uint coordination_crc16(uchar *data, uint length);

extern uchar chain_tx[256], tx_length, tx_sent;
extern ushort coordination_registers[200];
extern ushort system_soc, combined_charge_current_limit,
    combined_discharge_current_limit, limit_thresholds[];
extern uchar charge_request, pack_count;
void board_set_pb2(int);
void USART_ITConfig(void *, ushort, uchar);
ushort pack_count_peers(void);
uchar can1_send(uint id, uchar *msg, uchar len);
void inverter_update_summary();
extern uchar measurement_cell_count, capacity_full_latch;
extern float system_rated_capacity;

/* Builds inverter_summary, the figures that the alternative inverter protocols report.
   Current is added over the packs taking part, voltage is that of the last one, and the
   temperature is the lowest. The flags are combined; alarm is set if any pack has a limit
   flag, but protection only if every pack has a protection flag. Status bits 0 and 1 are
   set if at least one pack is free of the two groups of blocking flags. With no pack taking
   part it reports pack 0. */
void inverter_update_summary() {
    uchar i;
    ushort voltage = 0;
    ushort temperature = 0xaaa;
    uchar temperature_set = 0;
    uchar limit_count = 0;
    uchar protection_count = 0;
    uchar health = 0;
    int current_sum = 0;
    uchar active = 0;
    uchar flags[6] = {0};

    for (i = 0; i < 6; i++) {
        if (protocol_pack[i].participation_state != 0) {
            active++;
            current_sum += protocol_pack[i].pack_current;
            voltage = protocol_pack[i].pack_voltage;
            if (protocol_pack[i].minimum_temperature < temperature) {
                temperature = protocol_pack[i].minimum_temperature;
                temperature_set = 1;
            } else if (protocol_pack[i].maximum_temperature >= temperature && temperature_set == 0)
                temperature = protocol_pack[i].maximum_temperature;
            if (protocol_pack[i].voltage_current_limit_flags != 0 ||
                protocol_pack[i].temperature_limit_flags != 0 ||
                protocol_pack[i].extended_limit_flags != 0) {
                limit_count++;
                flags[0] |= protocol_pack[i].voltage_current_limit_flags;
                flags[1] |= protocol_pack[i].temperature_limit_flags;
                flags[2] |= protocol_pack[i].extended_limit_flags;
            }
            if (protocol_pack[i].hardware_fault_flags != 0 ||
                protocol_pack[i].voltage_current_protection_flags != 0 ||
                protocol_pack[i].temperature_protection_flags != 0) {
                protection_count++;
                flags[3] |= protocol_pack[i].voltage_current_protection_flags;
                flags[4] |= protocol_pack[i].temperature_protection_flags;
                flags[5] |= protocol_pack[i].hardware_fault_flags;
            }
            if ((protocol_pack[i].temperature_protection_flags & 0x75) == 0 &&
                (protocol_pack[i].voltage_current_protection_flags & 0xd5) == 0 &&
                (protocol_pack[i].voltage_current_limit_flags & 5) == 0)
                health |= 1;
            if ((protocol_pack[i].extended_limit_flags & 0x10) != 0x10 &&
                (protocol_pack[i].extended_limit_flags & 2) != 2 &&
                (protocol_pack[i].voltage_current_protection_flags & 0xea) == 0 &&
                (protocol_pack[i].temperature_protection_flags & 0x7a) == 0 &&
                (protocol_pack[i].voltage_current_limit_flags & 0xa) == 0)
                health |= 2;
        }
    }
    if (active == 0 || settings_initialized == 0) {
        inverter_summary.current = measurement_current / 10.0f;
        inverter_summary.voltage = measurement_pack_voltage;
        if (measurement_minimum_temperature <= 0xaaa)
            inverter_summary.temperature = measurement_minimum_temperature;
        else
            inverter_summary.temperature = measurement_maximum_temperature;
        if (protocol_pack[0].voltage_current_limit_flags != 0 ||
            protocol_pack[0].temperature_limit_flags != 0 ||
            protocol_pack[0].extended_limit_flags != 0)
            inverter_summary.alarm = 1;
        else
            inverter_summary.alarm = 0;
        if (protocol_pack[0].hardware_fault_flags != 0 ||
            protocol_pack[0].voltage_current_protection_flags != 0 ||
            protocol_pack[0].temperature_protection_flags != 0)
            inverter_summary.protection = 1;
        else
            inverter_summary.protection = 0;
        if ((protocol_pack[0].temperature_protection_flags & 0x75) == 0 &&
            (protocol_pack[0].voltage_current_protection_flags & 0xd5) == 0 &&
                (protocol_pack[0].voltage_current_limit_flags & 5) == 0)
            inverter_summary.status |= 1;
        else
            inverter_summary.status &= 0xfe;
        if ((protocol_pack[0].extended_limit_flags & 0x10) != 0x10 &&
            (protocol_pack[0].extended_limit_flags & 2) != 2 &&
            (protocol_pack[0].voltage_current_protection_flags & 0xea) == 0 &&
            (protocol_pack[0].temperature_protection_flags & 0x7a) == 0 &&
                (protocol_pack[0].voltage_current_limit_flags & 0xa) == 0)
            inverter_summary.status |= 2;
        else
            inverter_summary.status &= 0xfd;
        inverter_summary.limit_flags_a = protocol_pack[0].voltage_current_limit_flags;
        inverter_summary.limit_flags_b = protocol_pack[0].temperature_limit_flags;
        inverter_summary.limit_flags_c = protocol_pack[0].extended_limit_flags;
        inverter_summary.protection_flags_a = protocol_pack[0].voltage_current_protection_flags;
        inverter_summary.protection_flags_b = protocol_pack[0].temperature_protection_flags;
        inverter_summary.protection_flags_c = protocol_pack[0].hardware_fault_flags;
    } else {
        inverter_summary.current = current_sum / 10;
        inverter_summary.voltage = voltage;
        inverter_summary.temperature = temperature;
        if (limit_count != 0)
            inverter_summary.alarm = 1;
        else
            inverter_summary.alarm = 0;
        if (protection_count >= active)
            inverter_summary.protection = 1;
        else
            inverter_summary.protection = 0;
        if (health & 1)
            inverter_summary.status |= 1;
        else
            inverter_summary.status &= 0xfe;
        if (health & 2)
            inverter_summary.status |= 2;
        else
            inverter_summary.status &= 0xfd;
        inverter_summary.limit_flags_a = flags[0];
        inverter_summary.limit_flags_b = flags[1];
        inverter_summary.limit_flags_c = flags[2];
        inverter_summary.protection_flags_a = flags[3];
        inverter_summary.protection_flags_b = flags[4];
        inverter_summary.protection_flags_c = flags[5];
    }
    if (active < 6)
        inverter_summary.pack_count = active;
    else
        inverter_summary.pack_count = 5;
}

/* Protocol 3 receiver: Modbus RTU frames, function 4 only. */
void inverter_rx_mode3(uchar received_byte) {
    ushort byte_index;
    ushort position;
    ushort received_length;

    if (runtime_timers[24].elapsed != 0) {
        mode3_state = 0;
        mode3_length = 0;
    }
    runtime_timer_start(0x18, 5);
    switch (mode3_state) {
    case 0:
        if (received_byte == pack_address + 1 || received_byte <= 6) {
            mode3_phase = 0;
            mode3_length = 1;
            chain_rx[0] = received_byte;
            mode3_state = 1;
        } else {
            mode3_state = 6;
            mode3_errors++;
        }
        break;
    case 1:
        chain_rx[mode3_length++] = received_byte;
        mode3_state = 2;
        if (received_byte != 4)
            mode3_errors++;
        break;
    case 2:
        chain_rx[mode3_length++] = received_byte;
        if (++mode3_phase >= 2) {
            mode3_phase = 0;
            mode3_state = 3;
        }
        break;
    case 3:
        chain_rx[mode3_length++] = received_byte;
        if (++mode3_phase >= 2) {
            mode3_phase = 0;
            register_count = chain_rx[4];
            register_count <<= 8;
            register_count += chain_rx[5];
            mode3_state = 4;
        }
        break;
    case 4:
        received_length = mode3_length;
        byte_index = received_length + 1;
        position = byte_index & 0xffff;
        mode3_length = byte_index;
        chain_rx[received_length] = received_byte;
        if (++mode3_phase >= 2) {
            mode3_phase = 0;
            packet_done = 1;
            mode3_state = 0;
            mode3_crc = chain_rx[position - 1];
            mode3_crc <<= 8;
            mode3_crc += chain_rx[position - 2];
            if (coordination_crc16(chain_rx, position - 2 & 0xffff) == mode3_crc) {
                packet_valid = 1;
            } else
                mode3_errors++;
        }
        break;
    }
    if (mode3_errors >= 10)
        mode3_errors = 0;
}

/* Protocol 1 receiver: Pylontech-style ASCII frames: '~', then hex characters (two each for
   VER, ADR, CID1, CID2, four for LENGTH, the info field, four checksum characters) and CR. The
   checksum is the two's complement of the character sum after '~'. */
void inverter_rx_mode1(uchar received_byte) {
    ushort checksum;

    if (runtime_timers[24].elapsed != 0) {
        mode1_state = 0;
        mode1_length = 0;
    }
    runtime_timer_start(0x18, 5);
    switch (mode1_state) {
    case 0:
        if (received_byte == '~') {
            mode1_phase = 0;
            mode1_length = 1;
            chain_rx[0] = received_byte;
            mode1_state = 1;
            mode1_sum = 0;
            mode1_errors = 0;
        } else
            mode1_errors++;
        break;
    case 1:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 2) {
            mode1_phase = 0;
            mode1_state = 2;
        }
        break;
    case 2:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 2) {
            mode1_phase = 0;
            mode1_state = 3;
        }
        break;
    case 3:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 2) {
            mode1_phase = 0;
            mode1_state = 4;
        }
        break;
    case 4:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 2) {
            mode1_phase = 0;
            mode1_state = 5;
        }
        break;
    case 5:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 4) {
            mode1_phase = 0;
            if (chain_rx[mode1_length - 1] != '2')
                mode1_state = 7;
            else
                mode1_state = 6;
        }
        break;
    case 6:
        chain_rx[mode1_length++] = received_byte;
        mode1_sum += received_byte;
        if (++mode1_phase >= 2) {
            mode1_phase = 0;
            mode1_state = 7;
        }
        break;
    case 7:
        chain_rx[mode1_length++] = received_byte;
        if (++mode1_phase >= 4) {
            mode1_phase = 0;
            checksum = ascii_hex_to_byte(chain_rx[mode1_length - 4], chain_rx[mode1_length - 3]);
            checksum <<= 8;
            checksum += ascii_hex_to_byte(chain_rx[mode1_length - 2], chain_rx[mode1_length - 1]);
            mode1_sum = ~mode1_sum + 1;
            if (checksum == mode1_sum) {
                mode1_state = 8;
                packet_valid = 1;
                mode1_errors = 0;
            } else {
                mode1_state = 0;
                exception_code = 2;
                mode1_errors++;
            }
            mode1_sum = 0;
        }
        break;
    case 8:
        if (received_byte == '\r') {
            chain_rx[mode1_length++] = received_byte;
            mode1_phase = 0;
            packet_done = 1;
            mode1_state = 0;
        }
        break;
    }
    if (mode1_errors >= 20)
        mode1_errors = 0;
}

/* Protocol 2 receiver: Modbus RTU frames (functions 3, 6 and 16). */
void inverter_rx_mode2(uchar received_byte) {
    ushort byte_index;
    ushort position;
    ushort received_length;

    if (runtime_timers[24].elapsed != 0) {
        mode2_state = 0;
        mode2_length = 0;
    }
    runtime_timer_start(0x18, 5);
    switch (mode2_state) {
    case 0:
        if (received_byte == pack_address + 1 || received_byte <= 6) {
            mode2_phase = 0;
            mode2_length = 1;
            chain_rx[0] = received_byte;
            mode2_state = 1;
        } else
            mode2_state = 6;
        break;
    case 1:
        chain_rx[mode2_length++] = received_byte;
        mode2_state = 2;
        if (received_byte == 6 || received_byte == 0x10)
            return;
        break;
    case 2:
        chain_rx[mode2_length++] = received_byte;
        if (++mode2_phase >= 2) {
            mode2_phase = 0;
            mode2_state = 3;
        }
        break;
    case 3:
        chain_rx[mode2_length++] = received_byte;
        if (++mode2_phase >= 2) {
            mode2_phase = 0;
            register_count = chain_rx[4];
            register_count <<= 8;
            register_count += chain_rx[5];
            mode2_state = 4;
        }
        break;
    case 4:
        received_length = mode2_length;
        byte_index = received_length + 1;
        position = byte_index & 0xffff;
        mode2_length = byte_index;
        chain_rx[received_length] = received_byte;
        if (++mode2_phase >= 2) {
            mode2_phase = 0;
            packet_done = 1;
            mode2_state = 0;
            mode2_crc = chain_rx[position - 1];
            mode2_crc <<= 8;
            mode2_crc += chain_rx[position - 2];
            if (coordination_crc16(chain_rx, position - 2 & 0xffff) == mode2_crc) {
                packet_valid = 1;
            } else
                mode2_errors++;
        }
        break;
    }
    if (mode2_errors >= 10)
        mode2_errors = 0;
}

/* Coordination-port byte while the protocol is being probed (bus mode 0xFF). The low byte
   of can_mode_probe_count picks the receiver that is tried: 0 protocol 2, 1 protocol 1, 2
   protocol 3, and after that the GivEnergy parser. */
void inverter_probe_receive_byte(uchar received_byte) {
    can_mode_probe_count |= 0x100;
    if (can_mode_probe_count == 0x100)
        inverter_rx_mode2(received_byte);
    else if (can_mode_probe_count == 0x101)
        inverter_rx_mode1(received_byte);
    else if (can_mode_probe_count == 0x102)
        inverter_rx_mode3(received_byte);
    else if (can_mode_probe_count == 0x103)
        coordination_parse_byte(received_byte);
    else
        coordination_parse_byte(received_byte);
}

/* Coordination-port byte with the protocol set by can1_bus_mode: 1 to 3 pick protocols 1 to
   3, every other value the GivEnergy parser. */
void inverter_receive_byte(uchar received_byte) {
    switch (can1_bus_mode) {
    case 0:
        coordination_parse_byte(received_byte);
        break;
    case 1:
        inverter_rx_mode1(received_byte);
        break;
    case 2:
        inverter_rx_mode2(received_byte);
        break;
    case 3:
        inverter_rx_mode3(received_byte);
        break;
    default:
        coordination_parse_byte(received_byte);
        break;
    }
}

#define INVERTER_HEX_T(v)                                                                          \
    {                                                                                              \
        int byte = (v);                                                                            \
        ascii_byte_to_hex(byte, hex);                                                              \
        coordination_registers[ascii_reply_length++] = hex[0];                                                 \
        coordination_registers[ascii_reply_length++] = hex[1];                                                 \
    }

#define INVERTER_HEX(v)                                                                            \
    {                                                                                              \
        ascii_byte_to_hex((v), hex);                                                               \
        coordination_registers[ascii_reply_length++] = hex[0];                                                 \
        coordination_registers[ascii_reply_length++] = hex[1];                                                 \
    }
static __forceinline uchar request_byte_1(void) { return chain_rx[1]; }
static __forceinline uchar get_protection_flags_a(void) { return inverter_summary.protection_flags_a; }
static __forceinline uint with_alarm_bit_3(uint *flags) { return *flags | 8; }

/* Protocol 1 reply (Pylontech-style RS485 ASCII). The reply copies the request's first
   seven characters ('~', VER, ADR, CID1), sets RTN "00", then the LENGTH field, the INFO
   characters from the halfword buffer, the checksum and CR. CID2 0x60 system information,
   0x61 system analog values, 0x62 alarm flags, 0x63 and 0x92 charge and discharge limits,
   0x42 one pack's analog values, 0x4F protocol version; 0x51 and 0x64 send an empty INFO.
   */
void inverter_ascii_command(uchar *frame, uchar cid2) {
    ushort i = 0;
    uint unused_low = 0;
    short cell = 0;
    uchar hex[4] = {0};
    uchar address;
    uchar count;
    ushort k, j;
    uint value;
    ushort sum;
    ushort field;
    ushort position;
    ushort checksum;
    ushort word;
    int byte;

    chain_tx[0] = chain_rx[0];
    chain_tx[1] = request_byte_1();
    chain_tx[2] = chain_rx[2];
    chain_tx[3] = chain_rx[3];
    chain_tx[4] = chain_rx[4];
    chain_tx[5] = chain_rx[5];
    chain_tx[6] = chain_rx[6];
    chain_tx[7] = '0';
    chain_tx[8] = '0';
    do {
        os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
        i++;
    } while (i < 5);
    address = ascii_hex_to_byte(chain_rx[3], chain_rx[4]) - 2;
    for (k = 0; k < 200; k++)
        coordination_registers[k] = 0;
    inverter_update_summary();
    count = inverter_summary.pack_count;
    if (count == 0)
        count = 1;
    switch (cid2) {
    case 0x42:
        ascii_reply_length = 0;
        k = address & 0xf;
        if (k < 6 && k < count) {
            INVERTER_HEX_T(protocol_pack[k].cell_count);
            for (i = 0; i < 16; i++) {
                INVERTER_HEX_T(cell >> 8 & 0xff);
                INVERTER_HEX_T(0);
            }
            INVERTER_HEX(5);
            for (j = 0; j < 5; j++) {
                cell = (&protocol_pack[k].temperature_0)[j];
                INVERTER_HEX_T(cell >> 8 & 0xff);
                INVERTER_HEX_T(cell & 0xff);
            }
            i = 100;
            value = protocol_pack[k].pack_current / 100;
            if (i == 0)
                unused_low = 0;
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
            word = protocol_pack[k].pack_voltage;
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            word = 0xff;
            INVERTER_HEX(word);
            INVERTER_HEX(word);
            INVERTER_HEX(4);
            INVERTER_HEX(word);
            INVERTER_HEX(word);
            word = protocol_pack[k].cycle_count;
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            {
                uint capacity = protocol_pack[k].remaining_capacity * 10;
                value = capacity;
                INVERTER_HEX_T(capacity >> 16 & 0xff);
            }
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
            value = protocol_pack[k].full_capacity * 10;
            INVERTER_HEX_T(value >> 16 & 0xff);
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
        }
        break;
    case 0x44:
        break;
    case 0x47:
        break;
    case 0x4f:
        ascii_reply_length = 0;
        break;
    case 0x92:
        ascii_reply_length = 0;
        if ((address & 0xf) == 0) {
            coordination_registers[ascii_reply_length++] = chain_rx[7];
            coordination_registers[ascii_reply_length++] = chain_rx[8];
            word = limit_thresholds[2];
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            word = limit_thresholds[3];
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            word = combined_charge_current_limit / 10;
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            value = -(combined_discharge_current_limit / 10);
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
            value = 0;
            if (charge_request != 0)
                value = 0x20;
            if (inverter_summary.status & 1)
                value |= 0x80;
            else
                value &= 0x7f;
            if (inverter_summary.status & 1)
                value |= 0x40;
            else
                value &= 0xbf;
            INVERTER_HEX(value);
        }
        break;
    case 0x51:
        break;
    case 0x60:
        ascii_reply_length = 0;
        if ((address & 0xf) == 0) {
            INVERTER_HEX('F');
            INVERTER_HEX('o');
            INVERTER_HEX('r');
            INVERTER_HEX('c');
            INVERTER_HEX('e');
            INVERTER_HEX('_');
            INVERTER_HEX('L');
            INVERTER_HEX('P');
            INVERTER_HEX('y');
            INVERTER_HEX('l');
            INVERTER_HEX('o');
            {
                ascii_byte_to_hex('n', hex);
                coordination_registers[ascii_reply_length++] = hex[0];
                word = hex[1];
                coordination_registers[ascii_reply_length++] = word;
            }
            INVERTER_HEX_T(0xf);
            INVERTER_HEX_T(0xab);
            INVERTER_HEX(inverter_summary.pack_count);
            for (k = 0; k < inverter_summary.pack_count; k++) {
                for (j = 0; j < 16; j++) {
                    byte = protocol_pack[k].identification[j];
                    ascii_byte_to_hex(byte, hex);
                    if (ascii_reply_length > 180)
                        ascii_reply_length = 180;
                    coordination_registers[ascii_reply_length++] = hex[0];
                    coordination_registers[ascii_reply_length++] = hex[1];
                    if (k == 1) continue;
                }
            }
        }
        break;
    case 0x61:
        ascii_reply_length = 0;
        if ((address & 0xf) == 0) {
            INVERTER_HEX_T(inverter_summary.voltage >> 8);
            INVERTER_HEX_T(unused_low & 0xff);
            value = inverter_summary.current;
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
            { unused_low = (uint)(count == 0); }
            INVERTER_HEX_T(system_soc & 0xff);
            sum = 0;
            for (k = 0; k < count; k++)
                sum += protocol_pack[k].cycle_count;
            word = sum / count;
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            sum = 0;
            for (k = 0; k < count; k++)
                if (sum < protocol_pack[k].cycle_count)
                    sum = protocol_pack[k].cycle_count;
            INVERTER_HEX_T(sum >> 8);
            INVERTER_HEX_T(sum & 0xff);
            sum = 100;
            INVERTER_HEX(sum);
            INVERTER_HEX(sum);
            sum = 0;
            cell = sum;
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            for (k = 0; k < count; k++) {
                sum += protocol_pack[k].temperature_0;
                sum += protocol_pack[k].temperature_1;
                sum += protocol_pack[k].temperature_2;
                sum += protocol_pack[k].mosfet_temperature;
            }
            sum = sum / (count * 4); INVERTER_HEX_T(sum >> 8);
            {
                int byte = sum & 0xff;
                ascii_byte_to_hex(byte, hex);
                coordination_registers[ascii_reply_length++] = hex[0];
                j = hex[1];
                coordination_registers[ascii_reply_length++] = j;
            }
            sum = 0;
            for (k = 0; k < count; k++)
                if (sum < protocol_pack[k].maximum_temperature)
                    sum = protocol_pack[k].maximum_temperature;
            INVERTER_HEX_T(sum >> 8);
            {
                int byte = sum & 0xff;
                ascii_byte_to_hex(byte, hex);
                coordination_registers[ascii_reply_length++] = hex[0];
                j = hex[1];
                coordination_registers[ascii_reply_length++] = j;
            }
            sum = 0;
            INVERTER_HEX(sum);
            {
                ascii_byte_to_hex(sum, hex);
                coordination_registers[ascii_reply_length++] = hex[0];
                j = hex[1];
                coordination_registers[ascii_reply_length++] = j;
            }
            sum = 0xffff;
            for (k = 0; k < count; k++)
                if (protocol_pack[k].minimum_temperature < sum)
                    sum = protocol_pack[k].minimum_temperature;
            INVERTER_HEX_T(sum >> 8);
            INVERTER_HEX_T(sum & 0xff);
            sum = 0;
            cell = sum;
            INVERTER_HEX(cell);
            INVERTER_HEX(cell);
            for (k = 0; k < count; k++)
                sum += protocol_pack[k].ambient_temperature;
            word = sum / count;
            INVERTER_HEX(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            sum = 0;
            for (k = 0; k < count; k++)
                if (sum < (short)protocol_pack[k].ambient_temperature)
                    sum = protocol_pack[k].ambient_temperature;
            INVERTER_HEX_T(sum >> 8);
            INVERTER_HEX_T(sum & 0xff);
            sum = 0;
            INVERTER_HEX(sum);
            INVERTER_HEX(sum);
            { uint z; z = ((signed char)ascii_reply_length == (hex[1] & 0xf)); }
            sum = 0xffff;
            for (k = 0; k < count; k++)
                if ((short)protocol_pack[k].ambient_temperature < sum)
                    sum = protocol_pack[k].ambient_temperature;
            INVERTER_HEX(sum >> 8);
            INVERTER_HEX_T(sum & 0xff);
            count = 0;
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
            INVERTER_HEX(count);
        }
        break;
    case 0x62:
        ascii_reply_length = 0;
        if ((address & 0xf) == 0) {
            value = 0;
            if (inverter_summary.protection_flags_c & 0x10)
                value = 1;
            if (inverter_summary.limit_flags_b & 0x40)
                value |= 2;
            if ((inverter_summary.limit_flags_b & 4) == 4)
                goto set_bit_2;
            if ((inverter_summary.limit_flags_b & 8) == 8) {
            set_bit_2:
                value |= 4;
            }
            if ((inverter_summary.limit_flags_b & 1) == 1 || (inverter_summary.limit_flags_b & 2) == 2)
                value = with_alarm_bit_3(&value);
            if (inverter_summary.limit_flags_a & 2)
                value |= 0x10;
            if (inverter_summary.limit_flags_a & 1)
                value |= 0x20;
            if (inverter_summary.limit_flags_a & 8)
                value |= 0x40;
            if (inverter_summary.limit_flags_a & 4)
                value |= 0x80;
            INVERTER_HEX(value);
            value = 0;
            if (inverter_summary.limit_flags_c & 1)
                value = 0x10;
            if (inverter_summary.limit_flags_a & 0x20)
                value |= 0x20;
            if (inverter_summary.limit_flags_a & 0x10)
                value |= 0x40;
            if (inverter_summary.protection_flags_c & 4)
                value |= 0x80;
            INVERTER_HEX(value);
            value = 0;
            if (inverter_summary.protection_flags_b & 0x10)
                value = 2;
            if ((inverter_summary.protection_flags_b & 4) == 4 || (inverter_summary.protection_flags_b & 8) == 8)
                value |= 4;
            if ((inverter_summary.protection_flags_b & 1) == 1 || (inverter_summary.protection_flags_b & 2) == 2)
                value |= 8;
            if (inverter_summary.protection_flags_a & 2)
                value |= 0x10;
            if (inverter_summary.protection_flags_a & 1)
                value |= 0x20;
            if (get_protection_flags_a() & 8)
                value |= 0x40;
            if (inverter_summary.protection_flags_a & 4)
                value |= 0x80;
            INVERTER_HEX(value);
            value = 0;
            if ((inverter_summary.protection_flags_c & 1) == 1 || (inverter_summary.protection_flags_c & 2) == 2)
                value = 8;
            if (inverter_summary.protection_flags_a & 0x20)
                value |= 0x20;
            if (inverter_summary.protection_flags_a & 0x10)
                value |= 0x40;
            INVERTER_HEX(value);
        }
        break;
    case 0x63:
        ascii_reply_length = 0;
        if ((address & 0xf) == 0) {
            word = limit_thresholds[2];
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            word = limit_thresholds[3];
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            word = combined_charge_current_limit / 10;
            INVERTER_HEX_T(word >> 8);
            INVERTER_HEX_T(word & 0xff);
            value = -(combined_discharge_current_limit / 10);
            INVERTER_HEX_T(value >> 8 & 0xff);
            INVERTER_HEX_T(value & 0xff);
            value = 0;
            if (charge_request != 0)
                value = 0x20;
            if (inverter_summary.status & 1)
                value |= 0x80;
            else
                value &= 0x7f;
            if (inverter_summary.status & 1)
                value |= 0x40;
            else
                value &= 0xbf;
            INVERTER_HEX(value);
        }
        break;
    case 0x64:
        break;
    case 0x93:
        break;
    case 0x94:
        break;
    case 0x95:
        break;
    case 0x96:
        break;
    default:
        break;
    }
    field = ascii_reply_length & 0xfff |
            (uchar)(~(ascii_reply_length + ((uint)ascii_reply_length >> 4) +
                      ((uint)ascii_reply_length >> 8) & 0xf) + 1) << 0xc;
    ascii_byte_to_hex((uint)field >> 8, hex);
    chain_tx[9] = hex[0];
    chain_tx[10] = hex[1];
    ascii_byte_to_hex((uchar)field, hex);
    chain_tx[11] = hex[0];
    chain_tx[12] = hex[1];
    if (ascii_reply_length > 180)
        ascii_reply_length = 180;
    for (k = 0, position = 13; k < ascii_reply_length; k++, position++)
        chain_tx[position] = coordination_registers[k];
    sum = 0;
    for (k = 1; k < position; k++)
        sum += chain_tx[k];
    checksum = ~sum + 1;
    ascii_byte_to_hex(checksum >> 8, hex);
    chain_tx[position++] = hex[0];
    chain_tx[position++] = hex[1];
    ascii_byte_to_hex((uchar)checksum, hex);
    chain_tx[position++] = hex[0];
    chain_tx[position++] = hex[1];
    chain_tx[position++] = '\r';
    tx_length = position;
    board_set_pb2((unsigned char)1);
    os_task_delay((int)((uint)(uchar)os_task_dly_idx), 5, 10);
    tx_sent = 0;
    USART_ITConfig((void *)0x40004800, 0x727, 1);
}

/* Pylontech-style ASCII inverter (CID2 in the frame's seventh and eighth characters). */
void inverter_ascii_task(void) {
    uchar delay_count;
    uchar cid2;

    if (packet_valid == 0 && coordination_hold == 0) {
        if (runtime_timers[6].elapsed != 0 && (limit_flag_bytes[2] & 1) == 0 && pack_address == 0)
            limit_flag_bytes[2] |= 1;
        if (packet_timeout == 1)
            return;
        delay_count = 0;
        do {
            os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
            delay_count++;
        } while (delay_count < 6);
        if (packet_valid == 0 && packet_timeout == 0) {
            packet_timeout = 1;
            runtime_timer_start(6, 0x4b0);
        }
    } else {
        packet_timeout = 0;
        limit_flag_bytes[2] &= ~1;
        runtime_timer_stop(6);
    }
    if (packet_done != 0) {
        packet_done = 0;
        if (coordination_reply_enable == 0) {
            packet_valid = 0;
            packet_done = 0;
            return;
        }
        exception_code = 0;
        cid2 = ascii_hex_to_byte(chain_rx[7], chain_rx[8]);
        if (packet_valid != 0) {
            packet_valid = 0;
            if (!((cid2 - 0x60U <= 4) || (cid2 - 0x92U <= 4) || cid2 == 0x42 ||
                  cid2 == 0x44 || cid2 == 0x47 || cid2 == 0x4f || cid2 == 0x51))
                exception_code = 4;
        } else
            exception_code = 2;
        if (exception_code == 0)
            inverter_ascii_command(chain_rx, cid2);
    }
}

/* Protocol 2 reply (function 3): registers 0-116 for one pack (address - 1). */
void inverter_mode2_command(uchar *frame, uchar function_code) {
    ushort i = 0;
    uchar bad = 0;
    ushort start;
    uint end;
    uint count;
    uint pack;
    int current;
    uint capacity;
    ushort k;
    ushort length;
    ushort value;
    uint crc;

    chain_tx[0] = chain_rx[0];
    chain_tx[1] = function_code;
    chain_tx[2] = chain_rx[4];
    chain_tx[3] = chain_rx[5];
    do {
        os_task_delay((uint)(uchar)os_task_dly_idx, 6, 10);
        i++;
    } while (i < 5);
    start = frame[2];
    start = start << 8 | frame[3];
    count = frame[4];
    count = count << 8 | frame[5];
    if (start > 116)
        bad = 1;
    end = start + count;
    if (start + count > 117)
        bad = 1;
    if (exception_code != 0) {
        chain_tx[2] = exception_code;
        crc = coordination_crc16(chain_tx, 3);
        chain_tx[3] = crc;
        chain_tx[4] = crc >> 8;
        tx_sent = 0;
        tx_length = 5;
        board_set_pb2(1);
        os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
        tx_sent = 0;
        USART_ITConfig((void *)0x40004800, 0x727, 1);
        return;
    }
    if (bad) {
        board_set_pb2(1);
        os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
        tx_sent = 0;
        USART_ITConfig((void *)0x40004800, 0x727, 1);
        return;
    }
    pack = (uchar)(chain_rx[0] - 1);
    if (pack >= 6)
        pack = 6;
    count = pack_count_peers() >> 8;
    if (pack < count) {
        for (k = 0; k < 120; k++)
            coordination_registers[k] = 0;
        coordination_registers[3] = 0;
        coordination_registers[4] = protocol_pack[pack].firmware_version;
        current = protocol_pack[pack].pack_current;
        if (current > 250) {
            coordination_registers[48] = current / 100;
            coordination_registers[49] = 0;
        } else if (current < -250) {
            coordination_registers[48] = 0;
            coordination_registers[49] = -current / 100;
        } else {
            coordination_registers[48] = 0;
            coordination_registers[49] = 0;
        }
        coordination_registers[50] = protocol_pack[pack].pack_voltage / 100;
        coordination_registers[51] = protocol_pack[pack].soc_secondary;
        capacity = protocol_pack[pack].full_capacity * 10;
        coordination_registers[52] = capacity >> 16;
        coordination_registers[53] = capacity;
        if ((protocol_pack[pack].voltage_current_limit_flags & 4) && !(protocol_pack[pack].voltage_current_protection_flags & 4))
            value = 2;
        else if (protocol_pack[pack].voltage_current_protection_flags & 4)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[96] = value;
        if ((protocol_pack[pack].voltage_current_limit_flags & 8) && !(protocol_pack[pack].voltage_current_protection_flags & 8))
            value = 1;
        else if (protocol_pack[pack].voltage_current_protection_flags & 8)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[97] = value;
        if ((protocol_pack[pack].voltage_current_limit_flags & 1) && !(protocol_pack[pack].voltage_current_protection_flags & 1))
            value = 2;
        else if (protocol_pack[pack].voltage_current_protection_flags & 1)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[98] = value;
        if ((protocol_pack[pack].voltage_current_limit_flags & 2) && !(protocol_pack[pack].voltage_current_protection_flags & 2))
            value = 1;
        else if (protocol_pack[pack].voltage_current_protection_flags & 2)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[99] = value;
        if ((protocol_pack[pack].voltage_current_limit_flags & 16) && !(protocol_pack[pack].voltage_current_protection_flags & 16))
            value = 2;
        else if (protocol_pack[pack].voltage_current_protection_flags & 16)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[100] = value;
        if ((protocol_pack[pack].voltage_current_limit_flags & 32) && !(protocol_pack[pack].voltage_current_protection_flags & 32))
            value = 2;
        else if (protocol_pack[pack].voltage_current_protection_flags & 32)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[101] = value;

        if ((protocol_pack[pack].temperature_limit_flags & 0x10) && !(protocol_pack[pack].temperature_protection_flags & 0x20))
            value = 2;
        else if ((protocol_pack[pack].temperature_limit_flags & 0x20) && !(protocol_pack[pack].temperature_protection_flags & 0x40))
            value = 1;
        else if ((protocol_pack[pack].temperature_protection_flags & 0x20) == 0x20 || (protocol_pack[pack].temperature_protection_flags & 0x40) == 0x40)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[102] = value;
        value = 0;
        coordination_registers[103] = 0;
        if ((protocol_pack[pack].temperature_limit_flags & 1) && !(protocol_pack[pack].temperature_protection_flags & 1))
            value = 2;
        else if ((protocol_pack[pack].temperature_limit_flags & 4) && !(protocol_pack[pack].temperature_protection_flags & 4))
            value = 1;
        else if ((protocol_pack[pack].temperature_protection_flags & 1) == 1 || (protocol_pack[pack].temperature_protection_flags & 4) == 4)
            value = 0xf0;
        coordination_registers[104] = value;
        if ((protocol_pack[pack].temperature_limit_flags & 2) && !(protocol_pack[pack].temperature_protection_flags & 2))
            value = 2;
        else if ((protocol_pack[pack].temperature_limit_flags & 8) && !(protocol_pack[pack].temperature_protection_flags & 8))
            value = 1;
        else if ((protocol_pack[pack].temperature_protection_flags & 2) == 2 || (protocol_pack[pack].temperature_protection_flags & 8) == 8)
            value = 0xf0;
        else
            value = 0;
        coordination_registers[105] = value;
        value = limit_thresholds[2] / 100;
        coordination_registers[112] = limit_thresholds[2] / 100;
        coordination_registers[113] = limit_thresholds[3] / 100;
        value = protocol_pack[pack].charge_current_limit / 10;
        coordination_registers[114] = value;
        coordination_registers[115] = protocol_pack[pack].discharge_current_limit / 10;
        value = 0xc0;
        if ((protocol_pack[pack].temperature_protection_flags & 0x75) || (protocol_pack[pack].voltage_current_protection_flags & 0xd5) ||
            (protocol_pack[pack].voltage_current_limit_flags & 5))
            value = 0x40;
        if ((protocol_pack[pack].extended_limit_flags & 0x10) == 0x10 || (protocol_pack[pack].extended_limit_flags & 2) == 2 ||
            (protocol_pack[pack].voltage_current_protection_flags & 0xea) ||
            (protocol_pack[pack].temperature_protection_flags & 0x7a) || (protocol_pack[pack].voltage_current_limit_flags & 0xa))
            value &= 0xbf;
        if (protocol_pack[pack].voltage_hold_mode == 1)
            value |= 0x20;
        coordination_registers[116] = value;
        length = 4;
        for (; end > start;) {
            value = coordination_registers[start];
            chain_tx[length] = value >> 8;
            length++;
            chain_tx[length] = value;
            { unsigned int z; z = (unsigned int)(value == 0); }
            start++;
            length++;
        }
        if (length > 253)
            length = 253;
        crc = coordination_crc16(chain_tx, length);
        chain_tx[length] = crc;
        chain_tx[length + 1] = crc >> 8;
        tx_length = length + 2;
        board_set_pb2(1);
        os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
        tx_sent = 0;
        USART_ITConfig((void *)0x40004800, 0x727, 1);
    }
}

/* Modbus RTU inverter, protocol 2: function 3 reads (6 and 16 accepted by the receiver), slave addresses 1 to 16. */
void inverter_mode2_task(void) {
    uchar delay_count = 0;
    uchar address, function_code;

    if (packet_valid == 0 && coordination_hold == 0) {
        if (runtime_timers[6].elapsed != 0 && (limit_flag_bytes[2] & 1) == 0 && pack_address == 0)
            limit_flag_bytes[2] |= 1;
        if (packet_timeout == 1)
            return;
        do {
            os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
            delay_count++;
        } while (delay_count < 6);
        if (packet_valid == 0 && packet_timeout == 0) {
            packet_timeout = 1;
            runtime_timer_start(6, 0x4b0);
        }
    } else {
        packet_timeout = 0;
        limit_flag_bytes[2] &= ~1;
        runtime_timer_stop(6);
    }
    if (packet_done != 0) {
        packet_done = 0;
        if (coordination_reply_enable == 0) {
            packet_valid = 0;
            packet_done = 0;
            return;
        }
        exception_code = 0;
        address = chain_rx[0];
        function_code = chain_rx[1];
        if (packet_valid != 0) {
            packet_valid = 0;
            start_register = chain_rx[2];
            start_register <<= 8;
            start_register += chain_rx[3];
            if (address - 1U > 15) {
                function_code += 0x80;
                exception_code = 1;
            }
            if (function_code != 3 && function_code != 0x10) {
                function_code += 0x80;
                exception_code = 2;
            }
        } else {
            function_code += 0x80;
            exception_code = 3;
        }
        if (function_code == 3 || function_code == 0x83)
            inverter_mode2_command(chain_rx, function_code);
    }
}

/* Protocol 3 reply (function 4): registers 0-39 from the system summary. */
void inverter_mode3_command(uchar *frame, uchar function_code) {
    ushort i = 0;
    uint end;
    ushort k;
    ushort word;
    uint crc;

    tx_length = 0;
    chain_tx[tx_length++] = chain_rx[0];
    chain_tx[tx_length++] = chain_rx[1];
    chain_tx[tx_length++] = register_count;
    do {
        os_task_delay((uint)(uchar)os_task_dly_idx, 6, 10);
        i++;
    } while (i < 5);
    i = frame[2];
    i = i << 8 | frame[3];
    k = frame[4];
    k = k << 8 | frame[5];
    if (i >= 40)
        exception_code = 3;
    end = i + k;
    if (end >= 41)
        exception_code = 3;
    if (exception_code != 0) {
        chain_tx[1] = chain_rx[1] + 0x80;
        chain_tx[3] = exception_code;
        crc = coordination_crc16(chain_tx, 3);
        chain_tx[4] = crc;
        chain_tx[5] = crc >> 8;
        tx_sent = 0;
        tx_length = 6;
        board_set_pb2(1);
        os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
        tx_sent = 0;
        USART_ITConfig((void *)0x40004800, 0x727, 1);
        return;
    }
    inverter_update_summary((uchar)(chain_rx[0] - 1));
    for (k = 0; k < 100; k++)
        coordination_registers[k] = 0;
    coordination_registers[0] = inverter_summary.voltage / 100;
    coordination_registers[1] = inverter_summary.current / 10 + 5000;
    coordination_registers[2] = system_soc;
    coordination_registers[3] = 100;
    coordination_registers[4] = inverter_summary.temperature - 0x6c2;
    coordination_registers[5] = combined_charge_current_limit / 10;
    coordination_registers[6] = combined_discharge_current_limit / 10;
    coordination_registers[7] = limit_thresholds[2] / 100;
    coordination_registers[8] = limit_thresholds[3] / 100;
    coordination_registers[9] = 100;
    coordination_registers[10] = 4;
    word = inverter_summary.status;
    if (charge_request == 1)
        word |= 4;
    if (inverter_summary.protection != 0)
        word |= 0x80;
    else if (inverter_summary.alarm != 0) {
        word |= 0x20;
        word |= 0x40;
    } else if (pack_count == 1 || pack_count == 2)
        word |= 0x20;
    else if (pack_count == 0)
        word |= 0x40;
    coordination_registers[11] = word;
    word = 0;
    if (inverter_summary.protection_flags_a & 0x80)
        word = 1;
    if (inverter_summary.protection_flags_c & 1)
        word |= 2;
    if (inverter_summary.protection_flags_c & 2)
        word |= 4;
    coordination_registers[12] = word;
    word = 0;
    if (inverter_summary.protection_flags_a & 4)
        word = 2;
    if (inverter_summary.protection_flags_a & 8)
        word |= 4;
    if (inverter_summary.protection_flags_a & 1)
        word |= 8;
    if (inverter_summary.protection_flags_a & 2)
        word |= 0x10;
    if (inverter_summary.protection_flags_c & 0x10)
        word |= 0x20;
    if (inverter_summary.protection_flags_a & 0x10)
        word |= 0x40;
    if (inverter_summary.protection_flags_a & 0x20)
        word |= 0x80;
    if ((inverter_summary.protection_flags_b & 0x20) == 0x20 || (inverter_summary.protection_flags_b & 0x10) == 0x10)
        word |= 0x100;
    if (inverter_summary.protection_flags_b & 0x40)
        word |= 0x200;
    if ((inverter_summary.protection_flags_b & 1) == 1 || (inverter_summary.protection_flags_b & 2) == 2)
        word |= 0x400;
    if (inverter_summary.protection_flags_b & 8)
        word |= 0x800;
    coordination_registers[13] = word;
    word = 0;
    coordination_registers[14] = word;
    coordination_registers[18] = protocol_pack[0].maximum_temperature - 0x6c2;
    coordination_registers[19] = protocol_pack[0].minimum_temperature - 0x6c2;
    coordination_registers[22] = limit_thresholds[0];
    coordination_registers[23] = limit_thresholds[1];
    if (inverter_summary.limit_flags_a & 1)
        word = 1;
    if (inverter_summary.limit_flags_a & 2)
        word |= 2;
    if (inverter_summary.limit_flags_a & 4)
        word |= 4;
    if (inverter_summary.limit_flags_a & 8)
        word |= 8;
    if ((inverter_summary.limit_flags_b & 1) == 1 || (inverter_summary.limit_flags_b & 2) == 2)
        word |= 0x10;
    if ((inverter_summary.limit_flags_b & 4) == 4 || (inverter_summary.limit_flags_b & 8) == 8)
        word |= 0x20;
    if (inverter_summary.limit_flags_b & 0x10)
        word |= 0x40;
    if (inverter_summary.limit_flags_b & 0x20)
        word |= 0x80;
    if (inverter_summary.limit_flags_a & 0x10)
        word |= 0x100;
    if (inverter_summary.limit_flags_a & 0x20)
        word |= 0x200;
    coordination_registers[24] = word;
    for (; end > i; i++) {
        chain_tx[tx_length++] = coordination_registers[i] >> 8;
        chain_tx[tx_length++] = coordination_registers[i];
    }
    if (tx_length > 253)
        tx_length = 253;
    crc = coordination_crc16(chain_tx, tx_length);
    chain_tx[tx_length++] = crc;
    chain_tx[tx_length++] = crc >> 8;
    board_set_pb2(1);
    os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
    tx_sent = 0;
    USART_ITConfig((void *)0x40004800, 0x727, 1);
}

/* Protocol 3: function 4 frames. */
void inverter_mode3_task(void) {
    uchar delay_count;
    uchar function_code;

    if (packet_valid == 0 && coordination_hold == 0) {
        if (runtime_timers[6].elapsed != 0 && (limit_flag_bytes[2] & 1) == 0 && pack_address == 0)
            limit_flag_bytes[2] |= 1;
        if (packet_timeout == 1)
            return;
        delay_count = 0;
        do {
            os_task_delay((uint)(uchar)os_task_dly_idx, 5, 10);
            delay_count++;
        } while (delay_count < 6);
        if (packet_valid == 0 && packet_timeout == 0) {
            packet_timeout = 1;
            runtime_timer_start(6, 0x4b0);
        }
    } else {
        packet_timeout = 0;
        limit_flag_bytes[2] &= ~1;
        runtime_timer_stop(6);
    }
    if (packet_done != 0) {
        packet_done = 0;
        if (coordination_reply_enable == 0) {
            packet_valid = 0;
            packet_done = 0;
            return;
        }
        exception_code = 0;
        function_code = chain_rx[1];
        if (function_code != 4)
            exception_code = 2;
        if (packet_valid != 0)
            packet_valid = 0;
        else
            exception_code = 4;
        inverter_mode3_command(chain_rx, function_code);
    }
}

/* A CAN1 frame seen in bus modes 4 and 5 or while probing: 0x305 is an inverter that uses
   standard identifiers, and holds the coordination port. */
void can_probe_receive(CanRxMsg *msg) {
    if (msg->StdId == 0x305) {
        can_reply_pending = 0;
        can_hold_ticks = 0;
        coordination_hold = 1;
    }
}

/* CAN1 receive while the protocol is being probed (can1_bus_mode 0xFF, pack 0). */
void can1_probe_rx(void) {
    CanRxMsg msg;

    CAN_ClearFlag(CAN1, 0x38000001);
    if (msg.StdId == 0x305 || msg.ExtId == 0x3140a0)
        can_mode_probe_count |= 0x100;
    if (can_mode_probe_count == 0x105) {
        msg.IDE = CAN_ID_EXT;
        CAN_Receive(CAN1, 0, &msg);
        can1_receive(&msg);
    } else if (can_mode_probe_count == 0x104) {
        msg.IDE = CAN_ID_STD;
        CAN_Receive(CAN1, 0, &msg);
        can_probe_receive(&msg);
    } else {
        msg.IDE = CAN_ID_EXT;
        CAN_Receive(CAN1, 0, &msg);
        can1_receive(&msg);
    }
    CAN_Receive(CAN1, 0, &msg);
}

/* CAN1 receive with the protocol set by can1_bus_mode. */
void can1_mode_rx(void) {
    CanRxMsg msg;

    CAN_ClearFlag(CAN1, 0x38000001);
    if (can1_bus_mode == 0)
        msg.IDE = CAN_ID_EXT;
    else if (can1_bus_mode == 4 || can1_bus_mode == 5)
        msg.IDE = CAN_ID_STD;
    CAN_Receive(CAN1, 0, &msg);
    if (pack_address == 0 && can1_bus_mode == 0)
        can1_receive(&msg);
    else if (pack_address == 0 && (can1_bus_mode == 4 || can1_bus_mode == 5))
        can_probe_receive(&msg);
}

/* CAN1 transmit for bus mode 4: frames 0x350 to 0x357, one per call, then a pause of 100
   calls. */
void inverter_can_send_a(void) {
    uchar data[8] = {0};
    uchar length = 0;
    uint id = 0;
    ushort word = 0;
    ushort value;

    if (can_tx_a_step >= 8) {
        if (can_tx_a_wait++ < 100)
            return;
        can_tx_a_wait = 0;
        can_tx_a_step = 0;
    }
    inverter_update_summary();
    switch (can_tx_a_step) {
    case 0:
        value = inverter_summary.voltage / 100;
        data[0] = value;
        data[1] = value >> 8;
        value = inverter_summary.current / 10 + 5000;
        data[2] = value;
        data[3] = value >> 8;
        { uint z; z = (uint)((5000 << length) == 0); }
        value = inverter_summary.temperature - 0x6c2;
        data[4] = value;
        data[5] = value >> 8;
        id = 0x350;
        length = 8;
        break;
    case 1:
        data[0] = system_soc;
        data[1] = 100;
        data[2] = 100;
        data[3] = 4;
        value = inverter_summary.status;
        if (charge_request == 1)
            value |= 4;
        if (inverter_summary.protection != 0)
            value |= 0x80;
        else if (inverter_summary.alarm != 0) {
            value |= 0x20;
            value |= 0x40;
        } else if (pack_count == 1 || pack_count == 2)
            value |= 0x20;
        else if (pack_count == 0)
            value |= 0x40;
        data[4] = value;
        value = measurement_cell_count;
        data[6] = value;
        data[7] = value >> 8;
        id = 0x351;
        length = 8;
        break;
    case 2:
        value = combined_charge_current_limit / 10;
        data[0] = value;
        data[1] = value >> 8;
        value = combined_discharge_current_limit / 10;
        data[2] = value;
        data[3] = value >> 8;
        value = limit_thresholds[2] / 100;
        data[4] = value;
        data[5] = value >> 8;
        value = limit_thresholds[3] / 100;
        data[6] = value;
        data[7] = value >> 8;
        id = 0x352;
        length = 8;
        break;
    case 3:
        if (inverter_summary.protection_flags_a & 1)
            word = 1;
        if (inverter_summary.protection_flags_a & 2)
            word |= 2;
        if (inverter_summary.protection_flags_a & 4)
            word |= 4;
        if (inverter_summary.protection_flags_a & 8)
            word |= 8;
        if ((inverter_summary.protection_flags_b & 1) == 1 || (inverter_summary.protection_flags_b & 2) == 2)
            word |= 0x10;
        if (inverter_summary.protection_flags_b & 8)
            word |= 0x20;
        if (inverter_summary.protection_flags_a & 0x10)
            word |= 0x80;
        if (inverter_summary.protection_flags_a & 0x20)
            word |= 0x100;
        if (inverter_summary.protection_flags_a & 0x80)
            word |= 0x4000;
        data[0] = word;
        data[1] = word >> 8;
        value = 0;
        if (inverter_summary.protection_flags_c & 1)
            value = 0x800;
        if (inverter_summary.protection_flags_c & 2)
            value |= 0x1000;
        if (inverter_summary.protection_flags_c & 0x10)
            value |= 0x8000;
        value = value;
        data[2] = value;
        data[3] = value >> 8;
        id = 0x353;
        length = 8;
        break;
    case 4:
        data[0] = 0;
        data[1] = 0;
        data[2] = 0;
        data[3] = 0;
        data[4] = 0;
        data[5] = 0;
        data[6] = 0;
        data[7] = 0;
        id = 0x354;
        length = 8;
        break;
    case 5:
        value = measurement_maximum_temperature - 0x6c2;
        data[0] = value;
        data[1] = value >> 8;
        value = measurement_minimum_temperature - 0x6c2;
        data[2] = value;
        data[3] = value >> 8;
        data[4] = 0;
        data[5] = 0;
        data[6] = 0;
        data[7] = 0;
        id = 0x355;
        length = 8;
        break;
    case 6:
        value = limit_thresholds[0];
        data[0] = value;
        data[1] = value >> 8;
        value = limit_thresholds[1];
        data[2] = value;
        data[3] = value >> 8;
        id = 0x356;
        length = 8;
        break;
    case 7:
        if (inverter_summary.limit_flags_a & 1)
            word = 1;
        if (inverter_summary.limit_flags_a & 2)
            word |= 2;
        if (inverter_summary.limit_flags_a & 4)
            word |= 4;
        if (inverter_summary.limit_flags_a & 8)
            word |= 8;
        if ((inverter_summary.limit_flags_b & 1) == 1 || (inverter_summary.limit_flags_b & 2) == 2)
            word |= 0x10;
        if ((inverter_summary.limit_flags_b & 4) == 4 || (inverter_summary.limit_flags_b & 8) == 8)
            word |= 0x20;
        if ((inverter_summary.limit_flags_b & 0x40) == 0x40 || (inverter_summary.limit_flags_b & 0x10) == 0x10)
            word |= 0x40;
        if (inverter_summary.limit_flags_b & 0x20)
            word |= 0x80;
        if (inverter_summary.limit_flags_a & 0x10)
            word |= 0x100;
        if (inverter_summary.limit_flags_a & 0x20)
            word |= 0x200;
        if ((inverter_summary.limit_flags_c & 0x10) == 0x10 || (inverter_summary.limit_flags_c & 2) == 2)
            word |= 0x400;
        data[0] = word;
        data[1] = word >> 8;
        id = 0x357;
        length = 8;
        break;
    }
    can_tx_a_step++;
    can1_send(id, data, length);
}

/* CAN1 transmit for bus mode 5: the frames of the Pylontech LV protocol (0x359, 0x351,
   0x355, 0x356, 0x35C, 0x35E "PYLON ", 0x71C) and 0x379 with the rated capacity, one per
   call, then a pause of 100 calls. */
void inverter_can_send_pylon(void) {
    uchar data[8] = {0};
    uchar length = 0;
    uint id = 0;
    ushort word = 0;
    ushort value;
    uint capacity;

    if (can_tx_b_step >= 8) {
        if (can_tx_b_wait++ < 100)
            return;
        can_tx_b_wait = 0;
        can_tx_b_step = 0;
    }
    inverter_update_summary();
    switch (can_tx_b_step) {
    case 0:
        if (inverter_summary.protection_flags_c & 0x10)
            word = 0x1000;
        if (inverter_summary.protection_flags_c & 4)
            word |= 0x800;
        if (inverter_summary.protection_flags_a & 0x10)
            word |= 0x100;
        if (inverter_summary.protection_flags_a & 0x20)
            word |= 0x80;
        if ((inverter_summary.protection_flags_b & 4) == 4 || (inverter_summary.protection_flags_b & 8) == 8)
            word |= 0x10;
        if ((inverter_summary.protection_flags_b & 1) == 1 || (inverter_summary.protection_flags_b & 2) == 2)
            word |= 8;
        if ((inverter_summary.protection_flags_a & 2) == 2 || (inverter_summary.protection_flags_a & 8) == 8)
            word |= 4;
        if (inverter_summary.protection_flags_a & 1)
            word |= 2;
        data[0] = word;
        data[1] = word >> 8;
        value = 0;
        if (inverter_summary.limit_flags_c & 1)
            value = 0x800;
        if (inverter_summary.limit_flags_a & 0x10)
            value |= 0x100;
        if (inverter_summary.limit_flags_a & 0x20)
            value |= 0x80;
        if ((inverter_summary.limit_flags_b & 4) == 4 || (inverter_summary.limit_flags_b & 8) == 8)
            value |= 0x10;
        if ((inverter_summary.limit_flags_b & 1) == 1 || (inverter_summary.limit_flags_b & 2) == 2)
            value |= 8;
        if ((inverter_summary.limit_flags_a & 2) == 2 || (inverter_summary.limit_flags_a & 8) == 8)
            value |= 4;
        if ((inverter_summary.limit_flags_a & 1) == 1 || (inverter_summary.limit_flags_a & 4) == 4)
            value |= 2;
        value = value;
        data[2] = value;
        data[3] = value >> 8;
        data[4] = inverter_summary.pack_count;
        data[5] = 'P';
        data[6] = 'N';
        id = 0x359;
        length = 8;
        break;
    case 1:
        value = limit_thresholds[2] / 100;
        data[0] = value;
        data[1] = value >> 8;
        value = combined_charge_current_limit / 10;
        data[2] = value;
        data[3] = value >> 8;
        value = combined_discharge_current_limit / 10;
        data[4] = value;
        data[5] = value >> 8;
        value = limit_thresholds[3] / 100;
        data[6] = value;
        data[7] = value >> 8;
        id = 0x351;
        length = 8;
        break;
    case 2:
        value = system_soc;
        data[0] = value;
        data[1] = value >> 8;
        data[2] = 100;
        data[3] = 0;
        id = 0x355;
        length = 8;
        break;
    case 3:
        value = inverter_summary.voltage / 10;
        data[0] = value;
        data[1] = value >> 8;
        value = inverter_summary.current / 10;
        data[2] = value;
        data[3] = value >> 8;
        value = measurement_minimum_temperature - 0xaaa;
        data[4] = value;
        data[5] = value >> 8;
        id = 0x356;
        length = 8;
        break;
    case 4:
        if (capacity_full_latch != 0)
            word = 8;
        if (charge_request != 0) {
            word |= 0x10;
            word |= 0x20;
        }
        if (inverter_summary.status & 2)
            word |= 0x40;
        if (inverter_summary.status & 1)
            word |= 0x80;
        data[0] = word;
        id = 0x35c;
        length = 8;
        break;
    case 5:
        data[0] = 'P';
        data[1] = 'Y';
        data[2] = 'L';
        data[3] = 'O';
        data[4] = 'N';
        data[5] = ' ';
        data[6] = (ushort)(system_rated_capacity / 100.0f);
        data[7] = (ushort)(system_rated_capacity / 100.0f) >> 8;
        id = 0x35e;
        length = 8;
        break;
    case 6:
        data[0] = 0x69;
        data[1] = 0x44;
        data[2] = 0x40;
        data[3] = 0x95;
        data[4] = 0x23;
        data[5] = 0x10;
        data[6] = 1;
        data[7] = 0;
        id = 0x71c;
        length = 8;
        break;
    case 7:
        /* 4011: an eighth frame, 0x379, with the rated capacity in Ah as a 32-bit word. */
        capacity = (uint)system_rated_capacity / 100;
        data[0] = capacity;
        data[1] = capacity >> 8;
        data[2] = capacity >> 16;
        data[3] = capacity >> 24;
        *(uint *)&data[4] = 0;
        id = 0x379;
        length = 8;
        break;
    }
    can_tx_b_step++;
    can1_send(id, data, length);
}
