/* Complete I2C, EEPROM and event logging source unit. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: i2c_delay 0x08021318, i2c_set_sda 0x08021326, i2c_set_scl 0x0802133C, i2c_read_sda 0x08021352, i2c_read_ack 0x0802136A, i2c_clock_until_released 0x08021396, i2c_start 0x080213C4, i2c_stop 0x080213F0, i2c_read_bit 0x08021418, i2c_read_byte 0x08021448, i2c_write_bit 0x0802148C, i2c_write_byte 0x080214C0, i2c_send_ack 0x08021508, eeprom_write_byte 0x0802150C, eeprom_read_byte 0x0802156C, eeprom_read_record_byte 0x080215DA, eeprom_read_word 0x080215E2, eeprom_write_word 0x08021606, eeprom_read_value32 0x0802162A, eeprom_write_value32 0x0802164C, eeprom_log_write_record 0x08021670, date_is_after 0x08021934, eeprom_log_poll 0x080219CE, eeprom_busy 0x200005D5, measure 0x200018F0, date_now 0x200001BE, date_start 0x200000C2, date_end 0x200000C8, log_pending 0x200000C1, log_interval 0x200000C0, runtime_timers 0x20001130, log_index 0x200001BA, os_task_dly_idx 0x2000077E, log_buffer 0x200019B0, log_initialized 0x200005D6, log_count 0x200005D7, log_position 0x200005D8, log_previous_voltage_current_protection 0x200005D9, log_previous_temperature_protection 0x200005DA, log_previous_fault_flags 0x200005DB, log_previous_voltage_current_limits 0x200005DC, log_previous_temperature_limits 0x200005DD, log_window 0x200005DE, event_log_crc8 0x08021B0E, event_log_build_record 0x08021B46, eeprom_clear_records 0x08021B78, event_log_write_record 0x08021BA4, event_log_flush 0x08021BFE, usr_record_dump 0x200001C9, event_log_record 0x20003C62, protection_flag_bytes 0x200003A8, limit_flag_bytes 0x20000388 */
/* I keep the software I2C bus, EEPROM access and record logging together.
   The logger owns its byte counts, write position and previous alarm snapshots;
   runtime supplies dates and measurement supplies the published record.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/bms_i2c_types.h"
/* 4009 keeps these flag bytes in two arrays in the measurement unit. */
extern volatile uchar protection_flag_bytes[], limit_flag_bytes[];
#define alarm271 (protection_flag_bytes[0])
#define alarm272 (protection_flag_bytes[1])
#define flags273 (protection_flag_bytes[2])
#define alarm274 (protection_flag_bytes[4])
#define alarm277 (limit_flag_bytes[0])
#define alarm278 (limit_flag_bytes[1])

/* Short wait that sets the speed of the software I2C bus. */
void i2c_delay(void) {
    uchar count;
    for (count = 0; count < 80; count++) {
        __nop();
    }
}
/* Drives the data line. */
void i2c_set_sda(int value) {
    if (value)
        GPIO_SetBits(0x40010c00, 0x80);
    else
        GPIO_ResetBits(0x40010c00, 0x80);
}
/* Drives the clock line. */
void i2c_set_scl(int value) {
    if (value)
        GPIO_SetBits(0x40010c00, 0x40);
    else
        GPIO_ResetBits(0x40010c00, 0x40);
}
/* Reads the data line. */
int i2c_read_sda(void) {
    i2c_set_sda(1);
    i2c_delay();
    return GPIO_ReadInputDataBit(0x40010c00, 0x80);
}
/* match: I keep the initialized ACK local and its self-assignment; only low SDA sets ACK to one. */
int i2c_read_ack(void) {
    int level = 0, ack = 0;
    i2c_delay();
    i2c_set_scl(1);
    i2c_delay();
    level = i2c_read_sda();
    if (level == 1) {
        ack = ack;
    } else if (level == 0)
        ack = 1;
    i2c_set_scl(0);
    i2c_delay();
    return ack;
}
/* Frees a stuck bus: sends up to 40 clocks until the data line reads high. */
void i2c_clock_until_released(void) {
    uchar pulse_count = 0;
    int sda_level = 0;
    for (pulse_count = 0; pulse_count < 40; pulse_count++) {
        i2c_set_scl(0);
        i2c_delay();
        i2c_set_scl(1);
        i2c_delay();
        sda_level = i2c_read_sda();
        if (sda_level == 1)
            break;
    }
    i2c_delay();
}
/* Sends an I2C start condition. */
void i2c_start() {

    i2c_set_sda(1);
    i2c_delay();
    i2c_set_scl(1);
    i2c_delay();
    i2c_set_sda(0);
    i2c_delay();
    i2c_set_scl(0);
    i2c_delay();
    return;
}

/* STOP condition: SDA rises while SCL is high. */
void i2c_stop() {

    i2c_set_scl(0);
    i2c_set_sda(0);
    i2c_delay();
    i2c_set_scl(1);
    i2c_delay();
    i2c_set_sda(1);
    i2c_delay();
    return;
}

/* Reads one bit. */
int i2c_read_bit(void) {
    int sda_level, bit_value;
    bit_value = 0;
    sda_level = 0;
    i2c_set_scl(0);
    i2c_delay();
    i2c_set_scl(1);
    i2c_delay();
    sda_level = i2c_read_sda();
    if (sda_level == 1)
        bit_value = 1;
    else if (sda_level == 0)
        bit_value = 0;
    i2c_set_scl(0);
    i2c_delay();
    return bit_value;
}

/* Reads eight bits, highest first. The caller sends the acknowledge. */
uchar i2c_read_byte() {
    uchar value = 0;

    value = 0;
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    value = i2c_read_bit() + (value << 1);
    return value;
}

/* Clocks out one bit. */
void i2c_write_bit(int bit_value) {

    i2c_set_scl(0);
    i2c_set_sda(bit_value);
    i2c_delay();
    i2c_set_scl(1);
    i2c_delay();
    i2c_set_scl(0);
    i2c_delay();
    i2c_set_sda(1);
    i2c_delay();
    return;
}

/* Clocks out one byte, MSB first; returns 1 when it was acknowledged. */
uint i2c_write_byte(uint value) {
    uint acknowledged = 0;

    i2c_write_bit(value >> 7);
    i2c_write_bit((value & 0x7f) >> 6);
    i2c_write_bit((value & 0x3f) >> 5);
    i2c_write_bit((value & 0x1f) >> 4);
    i2c_write_bit((value & 0xf) >> 3);
    i2c_write_bit((value & 7) >> 2);
    i2c_write_bit((value & 3) >> 1);
    i2c_write_bit(value & 1);
    acknowledged = i2c_read_ack();
    return acknowledged;
}

/* Sends an ACK (a 0 bit). */
void i2c_send_ack() {

    i2c_write_bit(0);
    return;
}

uchar eeprom_busy;

/* Writes one byte at a 16-bit EEPROM address. Returns nonzero if every byte was
   acknowledged. It returns 0 without writing while another EEPROM access is running. */
uint eeprom_write_byte(uint addr, uint value) {
    uint ack = 0;
    if (eeprom_busy != 0) {
        return 0;
    }
    eeprom_busy = 1;
    os_task_delay((uchar)os_task_dly_idx, 5, 10);
    i2c_clock_until_released();
    i2c_start();
    ack = i2c_write_byte(0xa0);
    ack &= i2c_write_byte(addr >> 8);
    ack &= i2c_write_byte(addr & 255);
    ack &= i2c_write_byte(value);
    i2c_stop();
    eeprom_busy = 0;
    return ack;
}
/* Reads one byte. Returns 0 if the EEPROM does not acknowledge, which looks the same as a
   stored 0. */
int eeprom_read_byte(uint addr) {
    uint ack = 0;
    uchar value = 0;
    eeprom_busy = 1;
    os_task_delay((uchar)os_task_dly_idx, 5, 10);
    i2c_clock_until_released();
    i2c_start();
    ack = i2c_write_byte(0xa0);
    ack &= i2c_write_byte(addr >> 8);
    ack &= i2c_write_byte(addr & 255);
    i2c_stop();
    i2c_start();
    ack &= i2c_write_byte(0xa1);
    if (ack) {
        value = i2c_read_byte();
        i2c_send_ack();
        i2c_stop();
        eeprom_busy = 0;
        return value;
    }
    i2c_stop();
    return ack;
}
/* 4009: the event log reads its records a byte at a time. */
int eeprom_read_record_byte(ushort addr) {
    return eeprom_read_byte((ushort)(addr + 0x7800));
}

/* Reads a 16-bit value, high byte first. All settings addresses have 0x7800 added. */
ushort eeprom_read_word(ushort addr) {
    int low, high;
    low = eeprom_read_byte((ushort)(addr + 0x7801));
    high = eeprom_read_byte((ushort)(addr + 0x7800));
    return high * 256 + low;
}
/* Writes a 16-bit value, high byte first, at addr + 0x7800. */
int eeprom_write_word(ushort addr, uint value) {
    eeprom_write_byte((ushort)(addr + 0x7800), value >> 8);
    eeprom_write_byte((ushort)(addr + 0x7801), value & 255);
    return 1;
}
/* Reads four bytes in memory order. Used for the calibration scales. */
uint eeprom_read_value32(uint addr) {
    uchar i = 0;
    uint value;
    for (i = 0; i < 4; i++)
        ((uchar *)&value)[i] = eeprom_read_byte((ushort)(addr + i + 0x7800));
    return value;
}
/* Writes four bytes in memory order. */
int eeprom_write_value32(uint addr, uint value) {
    uchar i = 0;
    uint temp = value;
    for (i = 0; i < 4; i++)
        eeprom_write_byte((ushort)(addr + i + 0x7800), ((uchar *)&temp)[i]);
    return 1;
}
uchar log_initialized, log_count, log_position, log_previous_voltage_current_protection,
    log_previous_temperature_protection, log_previous_fault_flags,
    log_previous_voltage_current_limits, log_previous_temperature_limits, log_window;
/* Serializes measurement and date fields to the selected EEPROM log bank.
   incremental == 0 writes the complete record; other values advance one byte.
   match: I retain direct measurement reads and the original log-count updates. */
void eeprom_log_write_record(ushort *record_index, int bank, int incremental) {
    uchar element_index;
    ushort record_address;
    if (log_pending) {
        if (bank == 0)
            record_address = (*record_index & 0x7fff) * 65;
        else
            record_address = ((*record_index & 0x7fff) + 400) * 65;
        if (log_initialized == 0 || incremental == 0) {
            log_initialized = 1;
            log_count = 0;
            log_buffer[log_count++] = bcd_to_byte(date_now.d[0]);
            log_buffer[log_count++] = bcd_to_byte(date_now.d[1]);
            log_buffer[log_count++] = bcd_to_byte(date_now.d[2]);
            log_buffer[log_count++] = bcd_to_byte(date_now.d[3]);
            log_buffer[log_count++] = bcd_to_byte(date_now.d[4]);
            log_buffer[log_count++] = bcd_to_byte(date_now.d[5]);
            log_buffer[log_count++] = measure.cells;
            for (element_index = 0; measure.cells > element_index; element_index++) {
                log_buffer[log_count++] = measure.cell[element_index] >> 8;
                log_buffer[log_count++] = measure.cell[element_index];
            }
            log_buffer[log_count++] = measure.temps;
            for (element_index = 0; measure.temps > element_index; element_index++) {
                log_buffer[log_count++] = measure.temp[element_index] >> 8;
                log_buffer[log_count++] = measure.temp[element_index];
            }
            log_buffer[log_count++] = measure.voltage >> 8;
            log_buffer[log_count++] = measure.voltage;
            log_buffer[log_count++] = measure.current >> 8;
            log_buffer[log_count++] = measure.current;
            log_buffer[log_count++] = measure.soc >> 8;
            log_buffer[log_count++] = measure.soc;
            log_buffer[log_count++] = measure.soh >> 8;
            log_buffer[log_count++] = measure.soh;
            log_buffer[log_count++] = measure.alarm70;
            log_buffer[log_count++] = measure.alarm71;
            log_buffer[log_count++] = measure.alarm74;
            if (flags273 & 64)
                log_buffer[log_count++] = measure.alarm77 | 128;
            else
                log_buffer[log_count++] = measure.alarm77;
            log_buffer[log_count++] = measure.alarm78;
            { uint z; z = (uint)(record_address == 0); }
        }
        if (incremental == 0) {
            for (element_index = 0; element_index < log_count; element_index++) {
                os_task_delay((uchar)os_task_dly_idx, 5, 10);
                if (eeprom_write_byte((ushort)(record_address + element_index),
                                      log_buffer[element_index]) == 0) {
                    log_pending = 0;
                    log_position = 0;
                    log_initialized = 0;
                    return;
                }
                log_position++;
            }
        } else {
            os_task_delay((uchar)os_task_dly_idx, 5, 10);
            if (eeprom_write_byte((ushort)(record_address + log_position),
                                  log_buffer[log_position]) == 0) {
                log_pending = 0;
                log_position = 0;
                log_initialized = 0;
                return;
            }
            log_position++;
        }
        if (log_position >= log_count) {
            log_pending = 0;
            log_position = 0;
            log_initialized = 0;
            (*record_index)++;
            if (bank == 0) {
                if ((*record_index & 0x7fff) > 399)
                    *record_index = 0x8000;
                eeprom_write_word(0x14, *record_index);
                return;
            }
            if ((*record_index & 0x7fff) != 0)
                *record_index = 0x8000;
        }
    }
}
/* Lexicographic strict comparison of six date bytes.
   Equal dates return zero; this is a strict ordering test. */
int date_is_after(date_t candidate, date_t reference) {
    if ((uint)candidate.d[0] > reference.d[0])
        return 1;
    if ((uint)candidate.d[0] < reference.d[0])
        return 0;
    if ((uint)candidate.d[1] > reference.d[1])
        return 1;
    if ((uint)candidate.d[1] < reference.d[1])
        return 0;
    if ((uint)candidate.d[2] > reference.d[2])
        return 1;
    if ((uint)candidate.d[2] < reference.d[2])
        return 0;
    if ((uint)candidate.d[3] > reference.d[3])
        return 1;
    if ((uint)candidate.d[3] < reference.d[3])
        return 0;
    if ((uint)candidate.d[4] > reference.d[4])
        return 1;
    if ((uint)candidate.d[4] < reference.d[4])
        return 0;
    if ((uint)candidate.d[5] > reference.d[5])
        return 1;
    return 0;
}
/* Detects time-window and alarm changes then advances record writing. */
void eeprom_log_poll(void) {
    if (!log_pending) {
        if (runtime_timers[0xa9]) {
            runtime_publish_date();
            if (log_window == 0) {
                runtime_timer_start(0x15, 400);
                if (date_is_after(date_now, date_start))
                    log_window = 1;
            } else {
                if (date_is_after(date_now, date_end) || date_is_after(date_start, date_end)) {
                    runtime_timer_start(0x15, 400);
                    log_window = 0;
                } else {
                    runtime_timer_start(0x15, (uint)log_interval * 2400);
                    log_pending = 1;
                }
            }
        }
        if (log_previous_voltage_current_protection != alarm271 ||
            log_previous_temperature_protection != (alarm272 & 0x7f)) {
            log_previous_voltage_current_protection = alarm271;
            log_previous_temperature_protection = alarm272 & 0x7f;
            log_pending = 1;
        } else if (log_previous_fault_flags != (alarm274 & 0x3f)) {
            log_previous_fault_flags = alarm274 & 0x3f;
            log_pending = 1;
        } else if (log_previous_voltage_current_limits != (alarm277 & 0x7f) ||
                   log_previous_temperature_limits != (alarm278 & 0x7f)) {
            log_previous_voltage_current_limits = alarm277 & 0x7f;
            log_previous_temperature_limits = alarm278 & 0x7f;
            log_pending = 1;
        }
    }
    eeprom_log_write_record(&log_index, 0, 1);
}

/* New in 4009: an event log of 18-byte records in the EEPROM at 0xC000 (a count word, then up
   to 400 records). A record holds the date, the event and its two values, and a CRC-8
   (polynomial 0x2F) of the first 17 bytes. */
extern uchar usr_record_dump;
uchar event_log_record[0x12];

/* CRC-8 with polynomial 0x2F over length bytes. */
uchar event_log_crc8(uchar *data, uchar length, uchar crc) {
    uchar bit;

    for (; length != 0; length--) {
        bit = 0x80;
        do {
            if (crc & 0x80) {
                crc = (uchar)(crc << 1) ^ 0x2f;
            } else {
                crc = (uchar)(crc << 1);
            }
            if (*data & bit) {
                crc ^= 0x2f;
            }
            bit >>= 1;
        } while (bit != 0);
        data++;
    }
    return crc;
}

/* Fills the 18-byte log record: date, event (1 limit, 2 protection), kind, value and CRC. Byte
   6 marks it as waiting to be written. */
void event_log_build_record(uchar event, uchar kind, uchar flag, ushort value, ushort extra) {
    *(uint *)&event_log_record[0] = *(uint *)&date_now;
    *(ushort *)&event_log_record[4] = *(ushort *)((uchar *)&date_now + 4);
    event_log_record[6] = 1;
    event_log_record[7] = event;
    event_log_record[8] = kind;
    event_log_record[9] = 1;
    event_log_record[10] = flag;
    *(ushort *)&event_log_record[12] = value;
    *(ushort *)&event_log_record[14] = extra;
    event_log_record[16] = 0;
    event_log_record[17] = event_log_crc8(event_log_record, 0x11, 0);
}

/* Fills the log area with 0xFFFF. */
void eeprom_clear_records(void) {
    ushort word_index = 0;
    uchar delay;

    do {
        eeprom_write_word(word_index + 0xc000, 0xffff);
        delay = 0;
        do {
            delay++;
        } while (delay < 10);
        word_index++;
    } while (word_index < 0x2000);
}

/* Writes the waiting record after the ones already stored, then stores the new count. The CRC
   still covers byte 6 as 1, although the byte is stored as 0. */
void event_log_write_record(int record_count) {
    uchar word_index = 0;
    uchar delay;
    uchar *record = event_log_record;

    event_log_record[6] = 0;
    record_count++;
    do {
        eeprom_write_word(record_count * 0x12 + word_index * 2 + 0xc000,
                          (record[word_index * 2] << 8) |
                              record[word_index * 2 + 1]);
        delay = 0;
        do {
            delay++;
        } while (delay < 10);
        word_index++;
    } while (word_index < 9);
    eeprom_write_word(0xc000, (ushort)record_count);
    delay = 0;
    do {
        delay++;
    } while (delay < 20);
}

/* Writes the waiting record, unless a log dump is running. After 400 records it starts again
   from the beginning. */
void event_log_flush(void) {
    ushort record_count;

    if (usr_record_dump == 0 && event_log_record[6] == 1) {
        record_count = eeprom_read_word(0xc000);
        if (record_count >= 400) {
            record_count = 0;
        }
        event_log_write_record(record_count);
    }
}
