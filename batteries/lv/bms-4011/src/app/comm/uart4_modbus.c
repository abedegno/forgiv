/* The Modbus RTU slave on UART4 (serial port 3), slave address 0x32: register reads with
   function 3 (settings and identity) and function 4 (live values), and register writes with
   functions 6 and 16 (one register: settings saved to EEPROM). Each reply starts with the
   address, the function, ten bytes of the pack's identification and the four request bytes,
   then the register data and a CRC (coordination_crc16). The interrupt handler queues bytes
   whose frame starts with the address; the task assembles frames from the queue.
   4010: new. 4009 answered a small Modbus-style register protocol inside ascii_protocol.c
   (uart4_modbus_read_peer_registers and uart4_modbus_write_peer_setting); this unit grew out
   of it: the same error checks, the same reply and register-image buffers.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
/* at: uart4_modbus_receive_byte 0x0802D488, modbus_read_holding_registers 0x0802D4C4, modbus_read_input_registers 0x0802DB5C, modbus_write_register 0x0802E032, modbus_process_frame 0x0802E6A8, uart4_modbus_task 0x0802E792 */
/* at: modbus_exception 0x2000071C, modbus_reply_length 0x2000071D, modbus_rx_crc 0x2000071E, modbus_rx_expected 0x20000720, modbus_rx_state 0x20000722, modbus_rx_count 0x20000724, modbus_rx_index 0x20000726, modbus_frame_length 0x20000728 */
/* at: modbus_rx_frame 0x20004A30, modbus_tx_frame 0x20004B5D, modbus_reply 0x20004BF4, modbus_register_image 0x20004C8B */
/* at: serial_rx_queues 0x200010F1, serial_rx_buffers 0x20000E95, protocol_pack 0x20003DFC, pack_address 0x20000191, afe_balance_mask 0x200000D6, settings_200000F8 0x20000102, can1_bus_mode 0x2000010F, rtc_time 0x20000117, heating_state 0x2000011F */
/* at: limit_thresholds 0x2000194C, recovery_thresholds 0x20001966, protection_thresholds 0x2000197C, calibration_scale_0 0x20000160, calibration_scale_1 0x20000164, calibration_scale_2 0x20000168, calibration_scale_3 0x2000016C, calibration_offset_0 0x20000170, calibration_offset_1 0x20000172, calibration_offset_2 0x20000174, calibration_offset_3 0x20000176 */
/* at: pack_count 0x200000A8, peer_auxiliary_state_present 0x2000014D, published_status_word 0x200005BA, published_fault_word 0x200005BC, current_substitution_active 0x200000F0, peer_auxiliary_gate_word 0x200001B2, measurement_rated_capacity 0x200001B4, full_capacity 0x20000194, low_range_current 0x20000188, high_range_current 0x20000184 */
/* at: date_setting 0x200006F0, model_code 0x20000084, calibration_marker 0x20000178, remaining_capacity 0x2000019C, learned_capacity 0x2000018C, cycle_count 0x200000AA, current_adc_options 0x20000108 */
/* at: task_heartbeat_ticks 0x20000C2C, task_delay_tbl 0x2000AB66 */
/* at: coordination_crc16 0x08020A16, pack_count_peers 0x0801A866, eeprom_write_word 0x0802166E, eeprom_write_value32 0x080216B4, eeprom_read_word 0x0802164A, settings_apply_model_presets 0x08018860, settings_restore_factory_limits 0x0801901C, settings_save_limit_bank 0x0801980C, serial_read_byte 0x08015102, serial_send 0x08015160, USART_ITConfig 0x0803484A, os_flags_pend 0x08034C24 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
#include "../../include/ghidra_types.h"
#include "../../include/bms_peer_types.h"

/* A receive queue as serial.c keeps it. */
typedef __packed struct {
    uchar empty, count, write_index, read_index;
    uchar *buffer;
    uchar size;
} SerialRxQueue;
extern uchar serial_rx_queues[], serial_rx_buffers[];
#define serial_rx ((SerialRxQueue *)serial_rx_queues)

/* The scheduler's task records (startup.c). */
typedef struct {
    ushort delay;
    ushort wait;
    uchar rest[16];
} task_record;
extern task_record task_delay_tbl[];
extern ushort task_heartbeat_ticks[];

extern BmsPeerRecord protocol_pack[];
extern uchar pack_address, can1_bus_mode, rtc_time[], date_setting[], model_code[];
extern uchar heating_state[4];
extern uchar pack_count, peer_auxiliary_state_present, current_substitution_active;
extern uchar current_adc_options;
extern ushort afe_balance_mask, settings_200000F8, published_status_word, published_fault_word;
extern ushort peer_auxiliary_gate_word, measurement_rated_capacity, calibration_marker;
extern ushort cycle_count;
/* Declared with their sizes (the map's .bss rows): with recovery_thresholds sized, armcc hoists
   the shared loads and byte splits of registers 41/42 out of the 120-179 and 240-299 blocks of
   the holding handler as the image has them. */
extern ushort limit_thresholds[13], recovery_thresholds[11], protection_thresholds[14];
extern float calibration_scale_0, calibration_scale_1, calibration_scale_2, calibration_scale_3;
extern short calibration_offset_0, calibration_offset_1, calibration_offset_2, calibration_offset_3;
extern float full_capacity, remaining_capacity, learned_capacity;
extern float low_range_current, high_range_current;

ushort coordination_crc16(uchar *data, ushort length);
ushort pack_count_peers(void);
int eeprom_write_word(ushort addr, ushort value);
int eeprom_write_value32(ushort addr, float value);
ushort eeprom_read_word(ushort addr);
void settings_apply_model_presets(void);
void settings_restore_factory_limits(void);
void settings_save_limit_bank(int mode);
int serial_read_byte(int port, uchar *data);
void serial_send(int port, uchar *data, ushort length);
void USART_ITConfig(void *usart, ushort it, int state);
uint os_flags_pend(ushort);
#define UART4 ((void *)0x40004C00)
#define UART4_IT_TXE 0x727 /* StdPeriph USART_IT_TXE */

/* Receive state, defined in this order. */
uchar modbus_exception = 0;
uchar modbus_reply_length = 0;
ushort modbus_rx_crc = 0;
ushort modbus_rx_expected = 0;
ushort modbus_rx_state = 0;
ushort modbus_rx_count = 0;
ushort modbus_rx_index = 0;
ushort modbus_frame_length = 0;
uchar modbus_rx_frame[301];
uchar modbus_tx_frame[151];
uchar modbus_reply[151];
uchar modbus_register_image[150];

/* One register of the image: high byte first. */
#define SET_REGISTER(n, v)                                                                     \
    value = (v);                                                                               \
    modbus_register_image[(n) * 2] = value >> 8;                                               \
    modbus_register_image[(n) * 2 + 1] = value

/* UART4 receive interrupt: queues the byte on port 3 while the frame in the buffer starts
   with the slave address. */
void uart4_modbus_receive_byte(uchar data) {
    SerialRxQueue *queue = &serial_rx[3];

    queue->buffer[queue->write_index] = data;
    if ((serial_rx_buffers + 3 * 151)[0] == 0x32) {
        if (queue->write_index < queue->size) {
            queue->write_index++;
            queue->count++;
        }
        queue->empty = 0;
        if (queue->write_index >= 150) {
            queue->empty = 0;
            queue->write_index = 0;
        }
    } else {
        queue->write_index = 0;
        (serial_rx_buffers + 3 * 151)[0] = 0;
    }
}

/* Function 3: settings, identity and calibration registers 0 to 359, at most 60 at once and
   never across a 60-register block. */
void modbus_read_holding_registers(uchar *frame) {
    uchar error = 0;
    ushort first_register, register_count, i, reply_index;
    ushort crc;
    uchar index;
    uint value;

    first_register = frame[2];
    first_register = first_register << 8 | frame[3];
    register_count = frame[4];
    register_count = register_count << 8 | frame[5];
    if (register_count > 60 || register_count == 0)
        error = 1;
    if (first_register + register_count > (first_register / 60 + 1) * 60)
        error = 1;
    i = 0;
    for (i = 0; i < 10; i++)
        modbus_reply[2 + i] = protocol_pack[pack_address].identification[i];
    index = pack_address;
    for (i = 0; i < 4; i++)
        modbus_reply[12 + i] = frame[2 + i];
    if (error == 1) {
        modbus_reply[1] = 0x83;
        crc = coordination_crc16(modbus_reply, 16);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_exception = 1;
        return;
    }
    for (i = 0; i < 120; i++)
        modbus_register_image[i] = 0;
    if (first_register < 60) {
        for (i = 0; i < 20; i++)
            modbus_register_image[i] = protocol_pack[pack_address].identification[i];
        SET_REGISTER(10, ((uchar *)&protocol_pack[pack_address])[0x7c]);
        for (i = 0; i < 10; i++)
            modbus_register_image[22 + i] = protocol_pack[pack_address].identification[21 + i];
        SET_REGISTER(16, 0);
        SET_REGISTER(17, 0);
        SET_REGISTER(18, 0);
        SET_REGISTER(19, 0);
        SET_REGISTER(20, 0);
        SET_REGISTER(21, 0);
        SET_REGISTER(22, index);
        SET_REGISTER(23, afe_balance_mask);
        SET_REGISTER(24, protocol_pack[pack_address].cell_count);
        SET_REGISTER(25, 4);
        value = (int)protocol_pack[pack_address].rated_capacity / 10;
        SET_REGISTER(26, value);
        value = (int)protocol_pack[pack_address].full_capacity / 10;
        SET_REGISTER(27, value);
        value = (int)protocol_pack[pack_address].remaining_capacity / 10;
        SET_REGISTER(28, value);
        SET_REGISTER(29, protocol_pack[pack_address].cycle_count);
        value = settings_200000F8;
        if (value == 4)
            value = 0x5d;
        SET_REGISTER(30, value);
        SET_REGISTER(31, 0);
        SET_REGISTER(36, 0);
        SET_REGISTER(37, 0);
        SET_REGISTER(38, can1_bus_mode);
        value = pack_count_peers();
        SET_REGISTER(47, value);
        SET_REGISTER(54, rtc_time[5]);
        SET_REGISTER(55, rtc_time[4]);
        SET_REGISTER(56, rtc_time[3]);
        SET_REGISTER(57, rtc_time[2]);
        SET_REGISTER(58, rtc_time[1]);
        SET_REGISTER(59, rtc_time[0]);
        for (i = first_register * 2, reply_index = 16; i < first_register * 2 + register_count * 2;
             i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 120) {
        SET_REGISTER(0, limit_thresholds[0]);
        SET_REGISTER(1, limit_thresholds[1]);
        SET_REGISTER(2, limit_thresholds[2]);
        SET_REGISTER(3, limit_thresholds[3]);
        SET_REGISTER(4, limit_thresholds[4]);
        SET_REGISTER(5, limit_thresholds[5]);
        SET_REGISTER(6, limit_thresholds[6]);
        SET_REGISTER(7, limit_thresholds[7]);
        SET_REGISTER(8, limit_thresholds[8]);
        SET_REGISTER(9, limit_thresholds[9]);
        SET_REGISTER(11, limit_thresholds[11]);
        SET_REGISTER(12, limit_thresholds[12]);
        for (i = first_register * 2 - 120, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 120; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 180) {
        SET_REGISTER(0, protection_thresholds[0]);
        SET_REGISTER(1, protection_thresholds[1]);
        SET_REGISTER(2, protection_thresholds[2]);
        SET_REGISTER(3, protection_thresholds[3]);
        SET_REGISTER(4, protection_thresholds[4]);
        SET_REGISTER(5, protection_thresholds[5]);
        SET_REGISTER(6, protection_thresholds[7]);
        SET_REGISTER(7, protection_thresholds[8]);
        SET_REGISTER(8, protection_thresholds[9]);
        SET_REGISTER(9, protection_thresholds[10]);
        SET_REGISTER(11, protection_thresholds[12]);
        SET_REGISTER(12, protection_thresholds[13]);
        SET_REGISTER(30, recovery_thresholds[0]);
        SET_REGISTER(31, recovery_thresholds[1]);
        SET_REGISTER(32, recovery_thresholds[2]);
        SET_REGISTER(33, recovery_thresholds[3]);
        SET_REGISTER(34, 0);
        SET_REGISTER(35, 0);
        SET_REGISTER(36, recovery_thresholds[4]);
        SET_REGISTER(37, recovery_thresholds[5]);
        SET_REGISTER(38, recovery_thresholds[6]);
        SET_REGISTER(39, recovery_thresholds[7]);
        SET_REGISTER(41, recovery_thresholds[9]);
        SET_REGISTER(42, recovery_thresholds[10]);
        for (i = first_register * 2 - 240, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 240; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 240) {
        value = (int)(calibration_scale_2 * 10000.0f);
        SET_REGISTER(40, value);

        SET_REGISTER(41, calibration_offset_2);
        value = (int)(calibration_scale_3 * 10000.0f);
        SET_REGISTER(42, value);
        SET_REGISTER(43, calibration_offset_3);
        value = (int)(calibration_scale_0 * 10000.0f);
        SET_REGISTER(44, value);
        SET_REGISTER(45, calibration_offset_0);
        value = (int)(calibration_scale_1 * 10000.0f);
        SET_REGISTER(46, value);
        SET_REGISTER(47, calibration_offset_1);
        for (i = first_register * 2 - 360, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 360; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 300) {
        SET_REGISTER(0, 0);
        SET_REGISTER(1, 0);
        SET_REGISTER(2, 0);
        SET_REGISTER(3, 0);
        SET_REGISTER(4, 0);
        SET_REGISTER(5, 0);
        SET_REGISTER(6, 0);
        SET_REGISTER(7, 0);
        SET_REGISTER(8, 0);
        SET_REGISTER(9, 0);
        SET_REGISTER(10, 0);
        SET_REGISTER(11, 0);
        SET_REGISTER(12, 0);
        SET_REGISTER(21, 0);
        SET_REGISTER(22, 0);
        SET_REGISTER(40, 0);
        SET_REGISTER(41, recovery_thresholds[9]);
        SET_REGISTER(42, recovery_thresholds[10]);
        for (i = first_register * 2 - 480, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 480; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 360) {
        SET_REGISTER(10, 0);
        SET_REGISTER(11, 0);
        SET_REGISTER(12, 0);
        for (i = first_register * 2 - 600, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 600; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    }
    crc = coordination_crc16(modbus_reply, reply_index);
    modbus_reply[reply_index] = crc;
    modbus_reply[reply_index + 1] = crc >> 8;
}

/* Function 4: live values of this pack (registers 0 to 59), cell voltages and temperatures
   (60 to 119); the blocks up to 359 read as zero. */
void modbus_read_input_registers(uchar *frame) {
    uchar error = 0;
    ushort first_register, register_count, i, reply_index;
    ushort crc;
    ushort reply_crc;
    uint value;
    int soh;
    uint word;

    first_register = frame[2];
    first_register = first_register << 8 | frame[3];
    register_count = frame[4];
    register_count = register_count << 8 | frame[5];
    if (register_count > 60 || register_count == 0)
        error = 1;
    if (first_register + register_count > (first_register / 60 + 1) * 60)
        error = 1;
    for (i = 0; i < 10; i++)
        modbus_reply[2 + i] = protocol_pack[pack_address].identification[i];
    for (i = 0; i < 4; i++)
        modbus_reply[12 + i] = frame[2 + i];
    if (error == 1) {
        modbus_reply[1] = 0x83;
        crc = coordination_crc16(modbus_reply, 16);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_exception = 1;
        return;
    }
    for (i = 0; i < 120; i++)
        modbus_register_image[i] = 0;
    if (first_register < 60) {
        value = pack_count;
        SET_REGISTER(0, value);
        /* 4011: register 1 is a status word of its own (4010 set bit 0 in the pack count):
           bit 0 auxiliary state present, bits 1 to 4 from the heating state bytes. */
        value = 0;
        if (peer_auxiliary_state_present == 1)
            value |= 1;
        if (heating_state[0] != 0)
            value |= 2;
        if (heating_state[2] != 0)
            value |= 4;
        else if (heating_state[1] != 0)
            value |= 8;
        if (heating_state[3] != 0)
            value |= 0x10;
        SET_REGISTER(1, value);
        SET_REGISTER(2, protocol_pack[pack_address].charge_current_limit);
        SET_REGISTER(3, protocol_pack[pack_address].discharge_current_limit);
        SET_REGISTER(4, value);
        SET_REGISTER(5, published_status_word);
        SET_REGISTER(6, published_fault_word);
        SET_REGISTER(7, current_substitution_active);
        SET_REGISTER(8, peer_auxiliary_gate_word);
        SET_REGISTER(9, protocol_pack[pack_address].pack_voltage);
        value = protocol_pack[pack_address].pack_current / 10;
        SET_REGISTER(10, value);
        SET_REGISTER(11, protocol_pack[pack_address].soc_primary);
        SET_REGISTER(12, protocol_pack[pack_address].soc_secondary);
        soh = (int)(full_capacity / measurement_rated_capacity * 100.0f);
        if (soh >= 100)
            soh = 100;
        SET_REGISTER(13, soh);
        SET_REGISTER(14, protocol_pack[pack_address].voltage_current_protection_flags);
        SET_REGISTER(15, protocol_pack[pack_address].temperature_protection_flags);
        SET_REGISTER(16, protocol_pack[pack_address].output_status_flags);
        SET_REGISTER(17, protocol_pack[pack_address].current_direction_latch_flags);
        SET_REGISTER(18, protocol_pack[pack_address].hardware_fault_flags);
        SET_REGISTER(19, protocol_pack[pack_address].protection_inhibit_flags);
        SET_REGISTER(20, protocol_pack[pack_address].capacity_latch_flags);
        SET_REGISTER(21, protocol_pack[pack_address].voltage_current_limit_flags);
        SET_REGISTER(22, protocol_pack[pack_address].temperature_limit_flags);
        SET_REGISTER(23, protocol_pack[pack_address].extended_limit_flags);
        SET_REGISTER(24, protocol_pack[pack_address].maximum_temperature);
        SET_REGISTER(25, protocol_pack[pack_address].minimum_temperature);
        SET_REGISTER(26, protocol_pack[pack_address].maximum_cell_voltage);
        SET_REGISTER(27, protocol_pack[pack_address].minimum_cell_voltage);
        SET_REGISTER(28, *(ushort *)protocol_pack[pack_address].reserved_33);
        SET_REGISTER(29, protocol_pack[pack_address].usb_class);
        value = (int)low_range_current;
        word = value >> 16;
        modbus_register_image[80] = word >> 8;
        modbus_register_image[81] = word;
        modbus_register_image[82] = value >> 8;
        modbus_register_image[83] = value;
        value = (int)high_range_current;
        word = value >> 16;
        modbus_register_image[84] = word >> 8;
        modbus_register_image[85] = word;
        modbus_register_image[86] = value >> 8;
        modbus_register_image[87] = value;
        SET_REGISTER(50, protocol_pack[pack_address].ambient_temperature);
        SET_REGISTER(51, protocol_pack[pack_address].voltage_hold_mode);
        SET_REGISTER(54, rtc_time[5]);
        SET_REGISTER(55, rtc_time[4]);
        SET_REGISTER(56, rtc_time[3]);
        SET_REGISTER(57, rtc_time[2]);
        SET_REGISTER(58, rtc_time[1]);
        SET_REGISTER(59, rtc_time[0]);
        for (i = first_register * 2, reply_index = 16; i < first_register * 2 + register_count * 2;
             i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 120) {
        SET_REGISTER(0, protocol_pack[pack_address].cell_voltages[0]);
        SET_REGISTER(1, protocol_pack[pack_address].cell_voltages[1]);
        SET_REGISTER(2, protocol_pack[pack_address].cell_voltages[2]);
        SET_REGISTER(3, protocol_pack[pack_address].cell_voltages[3]);
        SET_REGISTER(4, protocol_pack[pack_address].cell_voltages[4]);
        SET_REGISTER(5, protocol_pack[pack_address].cell_voltages[5]);
        SET_REGISTER(6, protocol_pack[pack_address].cell_voltages[6]);
        SET_REGISTER(7, protocol_pack[pack_address].cell_voltages[7]);
        SET_REGISTER(8, protocol_pack[pack_address].cell_voltages[8]);
        SET_REGISTER(9, protocol_pack[pack_address].cell_voltages[9]);
        SET_REGISTER(10, protocol_pack[pack_address].cell_voltages[10]);
        SET_REGISTER(11, protocol_pack[pack_address].cell_voltages[11]);
        SET_REGISTER(12, protocol_pack[pack_address].cell_voltages[12]);
        SET_REGISTER(13, protocol_pack[pack_address].cell_voltages[13]);
        SET_REGISTER(14, protocol_pack[pack_address].cell_voltages[14]);
        SET_REGISTER(15, protocol_pack[pack_address].cell_voltages[15]);
        SET_REGISTER(20, protocol_pack[pack_address].temperature_0);
        SET_REGISTER(21, protocol_pack[pack_address].temperature_1);
        SET_REGISTER(22, protocol_pack[pack_address].temperature_2);
        SET_REGISTER(23, protocol_pack[pack_address].mosfet_temperature);
        SET_REGISTER(24, protocol_pack[pack_address].ambient_temperature);
        SET_REGISTER(30, 0);
        for (i = first_register * 2 - 120, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 120; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 180) {
        for (i = first_register * 2 - 240, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 240; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 240) {
        for (i = first_register * 2 - 360, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 360; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    } else if (first_register < 300) {
        for (i = first_register * 2 - 480, reply_index = 16;
             i < first_register * 2 + register_count * 2 - 480; i++, reply_index++)
            modbus_reply[reply_index] = modbus_register_image[i];
    }
    reply_crc = coordination_crc16(modbus_reply, reply_index);
    modbus_reply[reply_index] = reply_crc;
    modbus_reply[reply_index + 1] = reply_crc >> 8;
}

/* Functions 6 and 16: one register; settings go to RAM and to their EEPROM words. */
void modbus_write_register(uchar *frame) {
    ushort i = 0;
    uchar error = 0;
    ushort register_address, value;
    ushort crc;
    BmsPeerRecord *peer;

    register_address = frame[2];
    register_address = register_address << 8 | frame[3];
    value = frame[4];
    value = value << 8 | frame[5];
    for (i = 0; i < 10; i++)
        modbus_reply[2 + i] = protocol_pack[pack_address].identification[i];
    for (i = 0; i < 4; i++)
        modbus_reply[12 + i] = frame[2 + i];
    if (error == 1) {
        modbus_reply[1] = 0x83;
        crc = coordination_crc16(modbus_reply, 16);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_exception = 1;
        return;
    }
    crc = coordination_crc16(modbus_reply, 16);
    modbus_reply[16] = crc;
    modbus_reply[17] = crc >> 8;
    switch (register_address) {
    case 0:
        eeprom_write_word(0x3c, value);
        model_code[0] = value >> 8;
        model_code[1] = value;
        break;
    case 1:
        eeprom_write_word(0x3e, value);
        model_code[2] = value >> 8;
        model_code[3] = value;
        break;
    case 2:
        eeprom_write_word(0x40, value);
        model_code[4] = value >> 8;
        model_code[5] = value;
        break;
    case 3:
        eeprom_write_word(0x42, value);
        model_code[6] = value >> 8;
        model_code[7] = value;
        break;
    case 4:
        eeprom_write_word(0x44, value);
        model_code[8] = value >> 8;
        model_code[9] = value;
        settings_apply_model_presets();
        break;
    case 5:
        eeprom_write_word(0x46, value);
        model_code[10] = value >> 8;
        model_code[11] = value;
        break;
    case 6:
        eeprom_write_word(0x48, value);
        model_code[12] = value >> 8;
        model_code[13] = value;
        break;
    case 7:
        eeprom_write_word(0x4a, value);
        model_code[14] = value >> 8;
        model_code[15] = value;
        break;
    case 8:
        eeprom_write_word(0x4c, value);
        model_code[16] = value >> 8;
        model_code[17] = value;
        break;
    case 9:
        eeprom_write_word(0x4e, value);
        model_code[18] = value >> 8;
        model_code[19] = value;
        break;
    case 0x0a:
    case 0x0b:
    case 0x0c:
    case 0x0d:
    case 0x0e:
    case 0x0f:
    case 0x10:
        break;
    case 0x13:
        eeprom_write_word(0x80, 0);
        settings_restore_factory_limits();
        settings_save_limit_bank(0);
        break;
    case 0x1a:
    {
        int capacity = value * 10;
        measurement_rated_capacity = capacity;
        eeprom_write_word(0x0c, capacity);
    }
        break;
    case 0x1b:
        full_capacity = value * 10;
        if (full_capacity < measurement_rated_capacity * 8 / 10)
            full_capacity = measurement_rated_capacity * 8 / 10;
        eeprom_write_word(0x08, full_capacity);
        break;
    case 0x1c:
        remaining_capacity = value * 10;
        learned_capacity = remaining_capacity;
        eeprom_write_word(0x06, learned_capacity);
        break;
    case 0x1d:
        if (eeprom_read_word(0x0a) <= 3) {
            cycle_count = value;
            eeprom_write_word(0x0a, value);
        }
        break;
    case 0x24:
        if (value == 1)
            current_adc_options = 1;
        else
            current_adc_options = 0;
        break;
    case 0x26:
        if ((model_code[0] == 'P' && model_code[1] == 'B') ||
            (model_code[0] == 'A' && model_code[1] == 'B'))
            can1_bus_mode = value;
        else if (can1_bus_mode != 0)
            can1_bus_mode = 0;
        eeprom_write_word(0x1c, can1_bus_mode);
        break;
    case 0x36:
        date_setting[0] = value;
        break;
    case 0x37:
        date_setting[1] = value;
        break;
    case 0x38:
        date_setting[2] = value;
        break;
    case 0x39:
        date_setting[3] = value;
        break;
    case 0x3a:
        date_setting[4] = value;
        break;
    case 0x3b:
        date_setting[5] = value;
        date_setting[6] = 0xaa;
        break;
    case 0x3c:
        limit_thresholds[0] = value;
        eeprom_write_word(0x82, value);
        break;
    case 0x3d:
        limit_thresholds[1] = value;
        eeprom_write_word(0x8a, value);
        break;
    case 0x3e:
        limit_thresholds[2] = value;
        eeprom_write_word(0x92, value);
        break;
    case 0x3f:
        limit_thresholds[3] = value;
        eeprom_write_word(0x9a, value);
        break;
    case 0x40:
        limit_thresholds[4] = value;
        eeprom_write_word(0xa2, value);
        break;
    case 0x41:
        limit_thresholds[5] = value;
        eeprom_write_word(0xa8, *(volatile ushort *)&limit_thresholds[5]);
        break;
    case 0x42:
        limit_thresholds[6] = value;
        eeprom_write_word(0xae, value);
        break;
    case 0x43:
        limit_thresholds[7] = value;
        eeprom_write_word(0xb4, value);
        break;
    case 0x44:
        limit_thresholds[8] = value;
        eeprom_write_word(0xba, value);
        break;
    case 0x45:
        limit_thresholds[9] = value;
        eeprom_write_word(0xc0, value);
        break;
    case 0x47:
        limit_thresholds[11] = value;
        eeprom_write_word(0xcc, value);
        break;
    case 0x48:
        limit_thresholds[12] = value;
        eeprom_write_word(0xce, value);
        break;
    case 0x75:
    case 0x76:
    case 0x77:
        break;
    case 0x78:
        protection_thresholds[0] = value;
        eeprom_write_word(0x84, value);
        break;
    case 0x79:
        protection_thresholds[1] = value;
        eeprom_write_word(0x8c, value);
        break;
    case 0x7a:
        protection_thresholds[2] = value;
        eeprom_write_word(0x94, value);
        break;
    case 0x7b:
        protection_thresholds[3] = value;
        eeprom_write_word(0x9c, value);
        break;
    case 0x7c:
        protection_thresholds[4] = value;
        eeprom_write_word(0xa4, value);
        break;
    case 0x7d:
        *(volatile ushort *)&protection_thresholds[5] = value;
        eeprom_write_word(0xaa, protection_thresholds[5]);
        break;
    case 0x7e:
        protection_thresholds[7] = value;
        eeprom_write_word(0xb0, value);
        break;
    case 0x7f:
        protection_thresholds[8] = value;
        eeprom_write_word(0xb6, value);
        break;
    case 0x80:
        protection_thresholds[9] = value;
        eeprom_write_word(0xbc, value);
        break;
    case 0x81:
        protection_thresholds[10] = value;
        eeprom_write_word(0xc2, value);
        break;
    case 0x82:
        break;
    case 0x83:
        protection_thresholds[12] = value;
        break;
    case 0x84:
        protection_thresholds[13] = value;
        break;
    case 0x96:
        eeprom_write_word(0x86, recovery_thresholds[0] = value);
        break;
    case 0x97:
        recovery_thresholds[1] = value;
        eeprom_write_word(0x8e, value);
        break;
    case 0x98:
        recovery_thresholds[2] = value;
        eeprom_write_word(0x96, value);
        break;
    case 0x99:
        recovery_thresholds[3] = value;
        eeprom_write_word(0x9e, value);
        break;
    case 0x9c:
        recovery_thresholds[4] = value;
        eeprom_write_word(0xb2, value);
        break;
    case 0x9d:
        recovery_thresholds[5] = value;
        eeprom_write_word(0xb8, value);
        break;
    case 0x9e:
        recovery_thresholds[6] = value;
        eeprom_write_word(0xbe, value);
        break;
    case 0x9f:
        recovery_thresholds[7] = value;
        eeprom_write_word(0xc4, value);
        break;
    case 0xa0:
        break;
    case 0xa1:
        recovery_thresholds[9] = value;
        break;
    case 0xa2:
        recovery_thresholds[10] = value;
        break;
    case 0xb4:
        break;
    case 0xc7:
        break;
    case 0xc8:
        break;
    case 0xdb:
        calibration_marker = value;
        eeprom_write_word(0x78, value);
        break;
    case 0xdc:
        calibration_scale_2 = (short)value / 10000.0f;
        eeprom_write_value32(0x28, calibration_scale_2);
        break;
    case 0xdd:
        calibration_offset_2 = value;
        eeprom_write_word(0x72, calibration_offset_2);
        break;
    case 0xde:
        calibration_scale_3 = (short)value / 10000.0f;
        eeprom_write_value32(0x2c, calibration_scale_3);
        break;
    case 0xdf:
        calibration_offset_3 = value;
        eeprom_write_word(0x74, calibration_offset_3);
        break;
    case 0xe0:
        calibration_scale_0 = (short)value / 10000.0f;
        eeprom_write_value32(0x20, calibration_scale_0);
        break;
    case 0xe1:
        calibration_offset_0 = value;
        eeprom_write_word(0x6e, calibration_offset_0);
        break;
    case 0xe2:
        calibration_scale_1 = (short)value / 10000.0f;
        eeprom_write_value32(0x24, calibration_scale_1);
        break;
    case 0xe3:
        calibration_offset_1 = value;
        eeprom_write_word(0x70, calibration_offset_1);
        break;
    case 0xf0:
    case 0xf1:
        break;
    }
}

/* Checks the CRC and the address of a complete frame, answers it and starts the reply. */
void modbus_process_frame(uchar *frame) {
    uchar address_ok = 0;
    uchar crc_ok = 0;
    uchar unsupported = 0;
    uchar i;

    modbus_rx_crc = coordination_crc16(frame, modbus_frame_length - 2);
    if ((uchar)modbus_rx_crc == frame[modbus_frame_length - 1] &&
        frame[modbus_frame_length - 2] == modbus_rx_crc >> 8)
        crc_ok = 1;
    if (crc_ok == 1) {
        if (frame[0] == 0x32)
            address_ok = 1;
        if (address_ok == 1) {
            modbus_reply[0] = frame[0];
            modbus_reply[1] = frame[1];
            if (frame[1] >= 3 && frame[1] <= 16) {
                switch (frame[1]) {
                case 3:
                    modbus_read_holding_registers(frame);
                    break;
                case 4:
                    modbus_read_input_registers(frame);
                    break;
                case 6:
                    modbus_write_register(frame);
                    break;
                case 16:
                    modbus_write_register(frame);
                    break;
                default:
                    unsupported = 1;
                    break;
                }
            } else
                unsupported = 1;
            if (unsupported == 1)
                return;
            if (modbus_reply[1] == 6)
                modbus_reply_length = 18;
            else
                modbus_reply_length = modbus_reply[15] * 2 + 18;
            if (modbus_exception == 1) {
                modbus_reply_length = 18;
                modbus_exception = 0;
            }
            for (i = 0; i < modbus_reply_length; i++)
                modbus_tx_frame[i] = modbus_reply[i];
            serial_send(3, modbus_tx_frame, modbus_reply_length);
            USART_ITConfig(UART4, UART4_IT_TXE, 1);
        }
    }
}

/* Task: assembles frames from the port 3 queue (address, function, the first four data
   bytes, the byte count of a function 16 write, the data, the CRC). */
void uart4_modbus_task(void) {
    uchar data = 0;

    while (1) {
        os_flags_pend(0);
        while (serial_read_byte(3, &data) == 0) {
            switch (modbus_rx_state) {
            case 0:
                if (data == 0x32) {
                    modbus_rx_frame[modbus_rx_index++] = data;
                    modbus_rx_state = 1;
                    modbus_rx_count = 0;
                } else {
                    modbus_rx_index = 0;
                    modbus_rx_state = 0;
                    modbus_rx_count = 0;
                }
                break;
            case 1:
                if (data == 3 || data == 4 || data == 6 || data == 16) {
                    modbus_rx_frame[modbus_rx_index++] = data;
                    modbus_rx_state = 2;
                    modbus_rx_count = 0;
                } else {
                    modbus_rx_index = 0;
                    modbus_rx_state = 0;
                    modbus_rx_count = 0;
                }
                break;
            case 2:
                modbus_rx_frame[modbus_rx_index++] = data;
                if (++modbus_rx_count >= 2) {
                    modbus_rx_state = 3;
                    modbus_rx_count = 0;
                    modbus_rx_expected = 2;
                }
                break;
            case 3:
                modbus_rx_frame[modbus_rx_index++] = data;
                if (++modbus_rx_count >= modbus_rx_expected) {
                    if (modbus_rx_frame[1] == 16) {
                        modbus_frame_length = modbus_rx_expected + 6;
                        modbus_rx_state = 3;
                        modbus_rx_expected = (modbus_rx_frame[4] * 256 + modbus_rx_frame[5]) * 2 + 2;
                    } else {
                        modbus_frame_length = 8;
                        modbus_rx_state = 4;
                        modbus_rx_count = 0;
                    }
                }
                break;
            case 4:
                modbus_rx_frame[modbus_rx_index++] = data;
                if (++modbus_rx_count >= 2) {
                    modbus_process_frame(modbus_rx_frame);
                    modbus_rx_index = 0;
                    modbus_rx_state = 0;
                    modbus_rx_count = 0;
                }
                break;
            default:
                modbus_rx_index = 0;
                modbus_rx_state = 0;
                modbus_rx_count = 0;
                break;
            }
        }
        task_heartbeat_ticks[5] = 0;
        task_delay_tbl[5].wait = 0;
        task_delay_tbl[5].delay = 100;
    }
}
