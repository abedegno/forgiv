/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* at: peer_record_publish_own 0x0801FF08, peer_record_publish_at 0x0802007A, pending_settings_apply_own 0x080201F4, uart4_protocol_task 0x0802048C, eeprom_write_word 0x0802166E, GPIO_ReadInputDataBit 0x08033110 */
/* at: protocol_pack 0x20003DFC, protocol_pending 0x2000421D */
/* at: limit_thresholds 0x2000194C, protection_inhibit_flags 0x200003A8, measurement_current_mode 0x200000A8, pack_count 0x200000A8, pack_address 0x20000191 */
/* at: system_soc 0x200001B0, system_rated_capacity 0x200001AC, measurement_rated_capacity 0x200001B4, full_capacity 0x20000194, remaining_capacity 0x2000019C, measurement_cell_count 0x20000190 */
/* at: model_code 0x20000084, software_version_text 0x2000006F, cycle_count 0x200000AA, auxiliary_voltage_reading 0x20000138, measurement_pack_voltage 0x2000012A, measurement_current 0x2000015C */
/* at: primary_soc 0x200001B6, displayed_soc 0x200001B7, protection_flag_bytes 0x200003A8, limit_flag_bytes 0x20000388, independent_pack_voltage 0x20000130 */
/* at: measurement_maximum_cell_voltage 0x20000126, measurement_minimum_cell_voltage 0x20000128 */
/* at: compensated_cell_voltages 0x20001568, measurement_maximum_temperature 0x2000013E, measurement_minimum_temperature 0x20000140, temperature_readings 0x200015C8, usb_active_class 0x20000055, charge_current_limit 0x20000144 */
/* at: discharge_current_limit 0x20000148, capacity_operating_status 0x200000A9, lower_voltage_current_hold 0x2000014E, upper_voltage_current_hold 0x2000014F, precharge_failed 0x20000069, soc_voltage_hold 0x200000A5 */
/* at: protection_thresholds 0x2000197C, recovery_thresholds 0x20001966, protection_debounce_settings 0x200003AF, capacity_latch_flags 0x200002D2, model_current_class 0x20000106, cycle_integrated_capacity 0x20000198, cycle_count_flags 0x200000B1 */
/* at: cell_adc_reference_scale 0x20000096, pack_voltage_scale 0x20000158, negative_current_scale 0x20000150, positive_current_scale 0x20000154, log_index 0x200001BA */
/* at: event_log_reserved_word 0x200001BA, date_now 0x200001BE, date_start 0x200000C2, date_end 0x200000C8, log_interval 0x200000C0, afe_balance_mask 0x200000D6, os_task_dly_idx 0x2000078A */
/* 4010: the UART4 ASCII command protocol and the Modbus peer-register protocol are gone. What
   is left of this unit publishes this pack's peer record and applies pending settings, from
   the periodic task the scheduler still calls uart4_protocol_task. The text below describes
   the 4009 unit.
   I follow the UART4 link here: an ASCII command protocol and a small register protocol on
   the same port. ASCII frames start with '~' and end with a carriage return; between them
   every field is hex digits: version 25, address, device type 46, command code, a length
   field with its own checksum nibble, the INFO characters and a four-digit checksum. This
   unit answers them for this pack, and for every pack when the address is 0xFF. Frames that
   start with 0xBB carry a Modbus-style read or write of the peer records, with a CRC.
   Entry points: uart4_receive_byte and uart4_transmit_next_byte (UART4 interrupt) and
   uart4_protocol_task (scheduler). The unit owns the UART4 frame buffer, the Modbus reply
   buffers and the receive and transmit state; it reads snapshots, peer records, thresholds
   and readings, and saves settings through the EEPROM routines.
   Neighbours: serial.c (hex digits, frame checks, serial_send), register_protocol.c (peer
   records), calibration.c and settings_core.c (snapshots, limit banks), eeprom_log.c.
   The dispatcher is the old firmware line's source compiled at -O1; the README says how it
   was matched.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/bms_ascii_protocol.h"
#include "../../include/bms_dates.h"
#include "../../include/bms_measurements.h"
#include "../../include/bms_protection.h"
#include "../../include/bms_protocol.h"
#include "../../include/bms_settings_constants.h"
#include "../../include/bms_thresholds.h"
#include "../../include/tasks.h"

/* One 80-byte measurement snapshot per pack, laid out as snapshot_publish fills it. */
typedef struct {
    uchar warning_present; /* 1 while either limit flag byte is non-zero */
    uchar cell_count;
    ushort cell_voltages[16];
    uchar temperature_count;
    uchar reserved23;
    ushort temperatures[10];
    short current; /* from measurement_current divided by ten (snapshot_publish) */
    ushort pack_voltage;
    ushort remaining_capacity;
    uchar user_defined_count; /* always 3 */
    uchar reserved3f;
    ushort full_capacity;
    ushort cycle_count;
    ushort rated_capacity;
    uchar status_flags[9]; /* the nine flag bytes, as in peer records */
    uchar reserved4f;
} PackSnapshot;

/* This unit's view of the 151-byte peer record (BmsPeerRecord in bms_peer_types.h), with
   the same field names. The flag bytes and temperatures are arrays here because this unit
   loops over them, and the identification is split into its two 21-byte texts.
   match: full_capacity and remaining_capacity are int here (uint in the shared record);
   the unsigned view changes the float conversions that fill them. */
typedef __packed struct {
    ushort reply_seen;
    uchar model_code[21];
    uchar software_version_text[21];
    uchar cell_count;
    ushort cycle_count;
    int auxiliary_voltage;
    uint independent_voltage;
    ushort pack_voltage;
    int pack_current;
    int full_capacity;
    uint rated_capacity;
    int remaining_capacity;
    uchar soc_primary;
    uchar status_flags[9];
    uchar extended_limit_flags;
    ushort maximum_cell_voltage;
    ushort minimum_cell_voltage;
    ushort cell_voltages[16];
    ushort maximum_temperature;
    ushort minimum_temperature;
    ushort firmware_version;
    ushort temperatures[5];
    uchar usb_class;
    uchar reserved_132[4];
    uchar soc_secondary;
    ushort charge_current_limit;
    ushort discharge_current_limit;
    uchar participation_state;
    uchar voltage_hold_mode;
    uchar output_phase_toggle;
    uchar pin_state;
    uchar soc_voltage_hold;
} PeerRecordView;

/* Settings written to a pack over Modbus, waiting for that pack to apply them.
   Flag bits 0..3 mark the rated capacity, full capacity, remaining capacity and cell count. */
typedef __packed struct {
    uint flags;
    uchar reserved4[4];
    ushort rated_capacity;
    ushort full_capacity;
    ushort remaining_capacity;
    ushort cell_count;
    uchar reserved16[98];
} PendingSettings;

/* This unit's views of the limit and protection thresholds (bms_thresholds.h).
   match: the charge-current fields are unsigned here; the shared layouts' signed fields
   change the loads and shifts that read them. */
typedef struct {
    ushort cell_overvoltage;
    ushort cell_undervoltage;
    ushort pack_overvoltage;
    ushort pack_undervoltage;
    ushort charge_overcurrent;
    short discharge_overcurrent;
    ushort charge_overtemperature;
    ushort discharge_overtemperature;
    ushort charge_undertemperature;
    ushort discharge_undertemperature;
    ushort mosfet_overtemperature;
    ushort ambient_overtemperature;
    ushort ambient_undertemperature;
} LimitThresholdView;
typedef struct {
    ushort cell_overvoltage;
    ushort cell_undervoltage;
    ushort pack_overvoltage;
    ushort pack_undervoltage;
    ushort charge_overcurrent;
    short discharge_overcurrent;
    ushort short_circuit_current;
    ushort charge_overtemperature;
    ushort discharge_overtemperature;
    ushort charge_undertemperature;
    ushort discharge_undertemperature;
    ushort mosfet_overtemperature;
    ushort ambient_overtemperature;
    ushort ambient_undertemperature;
} ProtectionThresholdView;

/* Peer records and pending settings (register_protocol.c), snapshots and thresholds. */
extern PeerRecordView protocol_pack[];
extern PendingSettings protocol_pending[];
extern PackSnapshot snapshots[];
extern LimitThresholdView limit_thresholds;
extern ProtectionThresholdView protection_thresholds;
extern BmsRecoveryThresholds recovery_thresholds;
extern uchar protection_debounce_settings[];

/* Protection and status flag bytes not in the shared headers (measurement_protection.c and
   control_tasks.c define them). */
extern volatile uchar protection_inhibit_flags;
extern volatile uchar capacity_latch_flags;
extern volatile uchar power_output_status_flags, hardware_fault_flags,
    current_direction_latch_flags;
/* 4009 keeps the protection and limit flag bytes in two arrays in the measurement unit. */
extern volatile uchar protection_flag_bytes[], limit_flag_bytes[];
#define voltage_current_protection_flags (protection_flag_bytes[0])
#define temperature_protection_flags (protection_flag_bytes[1])
#define power_output_status_flags (protection_flag_bytes[2])
#define current_direction_latch_flags (protection_flag_bytes[3])
#define hardware_fault_flags (protection_flag_bytes[4])
#define protection_inhibit_flags (protection_flag_bytes[5])
#define capacity_latch_flags (protection_flag_bytes[6])
#define voltage_current_limit_flags (limit_flag_bytes[0])
#define temperature_limit_flags (limit_flag_bytes[1])
extern uint independent_pack_voltage;

/* Identity, link and configuration. */
extern uchar uart4_ascii_mode;
extern uchar usr_record_dump;
extern uchar hex_pair_buffer[2];
extern uchar pack_address;
extern uchar pack_count;
extern uchar model_code[], software_version_text[];
extern ushort current_adc_options, model_current_class;
extern ushort afe_balance_mask;
extern uchar usb_active_class;

/* Capacity, state of charge and limits. */
extern ushort measurement_rated_capacity;
extern float full_capacity, remaining_capacity;
extern float system_rated_capacity;
extern ushort system_soc;
extern uchar primary_soc, displayed_soc;
extern ushort cycle_count;
extern float cycle_integrated_capacity;
extern uchar cycle_count_flags, recovery_soc_reference;
extern uchar measurement_current_mode;
extern uint charge_current_limit, discharge_current_limit;
extern uchar capacity_operating_status, lower_voltage_current_hold, upper_voltage_current_hold,
    precharge_failed, soc_voltage_hold;

/* Readings and calibration scales. */
extern uint auxiliary_voltage_reading;
extern ushort compensated_cell_voltages[], temperature_readings[];
extern ushort cell_adc_reference_scale, adc_reference_scale;
extern float pack_voltage_scale, negative_current_scale, positive_current_scale;

/* Event log. */
extern ushort log_index, event_log_reserved_word;
extern uchar log_interval;

/* Window watchdog control register: the service command writes it to force a reset. */
#define WWDG_CR (*(volatile uint *)0x40002C00)


/* Serial helpers from serial.c, declared as this unit calls them.
   match: serial.c defines them with int parameters and int results. Declaring the hex
   decoder, the hex encoder or the length writer that way changes this unit's code (each
   tested alone), so these caller views stay local. */
uchar ascii_hex_to_byte(uchar hi, uchar lo);
void ascii_byte_to_hex(uchar value, uchar *out);
int ascii_length_checksum_valid(uchar *frame);
int ascii_frame_checksum_valid(uchar *frame);
void ascii_set_length_field(uchar *frame, ushort length);
void ascii_set_rtn_field(uchar *frame, uchar rtn);
void serial_send(int port, uchar *data, ushort length);

/* Date, EEPROM and settings routines, declared as this unit calls them.
   match: byte_to_bcd returns a wide value here although runtime.c returns uchar; a uchar
   result changes the date cases' code. The word writer returns int, because the cell-count
   command tests its result, and takes a halfword value: the definition's uint value
   changes the code, and the shared bms_eeprom.h view returns void. */
uint byte_to_bcd(uchar value);
uchar bcd_to_byte(uchar value);
void runtime_publish_date(void);
uchar eeprom_read_byte(ushort addr);
int eeprom_write_value32(ushort addr, float value);
int eeprom_write_word(ushort addr, ushort value);
void settings_clear_counters(void);
void settings_restore_factory_limits(void);
void settings_save_limit_bank(int mode);

/* StdPeriph USART calls, declared without the library header (this unit has no
   StdPeriph include path). */
int USART_GetITStatus(void *usart, ushort it);
void USART_ITConfig(void *usart, ushort it, int state);
#define UART4 ((void *)0x40004C00)
#define UART4_IT_TXE 0x727 /* StdPeriph USART_IT_TXE */
#define UART4_DR (*(volatile ushort *)0x40004C04)

/* match: cid2 is a uchar; an int parameter changes the dispatcher's code. */
extern uchar ascii_setting_byte, ascii_flag_fe;
extern ushort peer_current_excess_threshold;
extern float learned_capacity;
/* at: learned_capacity 0x2000018C */
/* at: peer_current_excess_threshold 0x200000BC */
extern ushort ascii_setting_word;
extern short primary_current_offset, secondary_current_offset;
/* at: ascii_setting_byte 0x2000006A, ascii_setting_word 0x2000006C, ascii_flag_fe 0x2000010C, primary_current_offset 0x20000180, secondary_current_offset 0x20000182 */
void ascii_dispatch_command(uchar cid2);

/* Answers a register read (function 3) of the peer record chosen by the request address.
   The record is laid out as 60 big-endian registers in modbus_register_image: model code and
   version text, cell count, cycle count, auxiliary voltage, pack voltage and current, the
   capacities, SOC, the nine flag bytes, system SOC, cell voltages, system rated capacity and
   the cell voltage extremes. The requested registers follow a two-byte byte count that the
   task fills in. A count of 0 or over 60, or a range that crosses a 60-register boundary,
   gets exception code 0x83. A start register of 60 or more passes those checks and leaves
   reply_index unset before the CRC is placed. *//* Copies this pack's model code, version text, readings, flag bytes, current limits and
   firmware version (0x0FAB for version 4011) into peer record 0. Only the pack at address 0
   calls it. */
uchar GPIO_ReadInputDataBit(void *, ushort);
void peer_record_publish_own(void) {
    uchar i;

    for (i = 0; i < 21; i++)
        protocol_pack[0].model_code[i] = model_code[i];
    for (i = 0; i < 21; i++)
        protocol_pack[0].software_version_text[i] = software_version_text[i];
    protocol_pack[0].reply_seen = 1;
    protocol_pack[0].pin_state = GPIO_ReadInputDataBit((void *)0x40010800, 2);
    protocol_pack[0].cell_count = measurement_cell_count;
    protocol_pack[0].cycle_count = cycle_count;
    protocol_pack[0].auxiliary_voltage = auxiliary_voltage_reading;
    protocol_pack[0].pack_voltage = measurement_pack_voltage;
    protocol_pack[0].independent_voltage = independent_pack_voltage;
    protocol_pack[0].pack_current = measurement_current;
    protocol_pack[0].full_capacity = full_capacity;
    protocol_pack[0].rated_capacity = measurement_rated_capacity;
    protocol_pack[0].remaining_capacity = remaining_capacity;
    protocol_pack[0].soc_primary = primary_soc;
    protocol_pack[0].soc_secondary = system_soc;
    protocol_pack[0].status_flags[0] = voltage_current_protection_flags;
    protocol_pack[0].status_flags[1] = temperature_protection_flags;
    protocol_pack[0].status_flags[2] = power_output_status_flags;
    protocol_pack[0].status_flags[3] = current_direction_latch_flags;
    protocol_pack[0].status_flags[4] = hardware_fault_flags;
    protocol_pack[0].status_flags[5] = protection_inhibit_flags;
    protocol_pack[0].status_flags[6] = capacity_latch_flags;
    protocol_pack[0].status_flags[7] = voltage_current_limit_flags;
    protocol_pack[0].status_flags[8] = temperature_limit_flags;
    protocol_pack[0].extended_limit_flags = limit_flag_bytes[2];
    protocol_pack[0].maximum_cell_voltage = measurement_maximum_cell_voltage;
    protocol_pack[0].minimum_cell_voltage = measurement_minimum_cell_voltage;
    for (i = 0; i < 16; i++)
        protocol_pack[0].cell_voltages[i] = compensated_cell_voltages[i];
    protocol_pack[0].maximum_temperature = measurement_maximum_temperature;
    protocol_pack[0].minimum_temperature = measurement_minimum_temperature;
    protocol_pack[0].firmware_version = 0xfab; /* 4011 */
    for (i = 0; i < 5; i++)
        protocol_pack[0].temperatures[i] = temperature_readings[i];
    protocol_pack[0].usb_class = usb_active_class;
    protocol_pack[0].charge_current_limit = charge_current_limit / 10;
    protocol_pack[0].discharge_current_limit = discharge_current_limit / 10;
    protocol_pack[0].participation_state = capacity_operating_status;
    if (lower_voltage_current_hold == 1)
        protocol_pack[0].voltage_hold_mode = 1;
    else if (upper_voltage_current_hold == 1)
        protocol_pack[0].voltage_hold_mode = 2;
    else
        protocol_pack[0].voltage_hold_mode = 0;
    protocol_pack[0].output_phase_toggle = precharge_failed;
    protocol_pack[0].soc_voltage_hold = soc_voltage_hold;
}

/* The same record for a pack at a nonzero address, into its own slot (addresses 1 to
   6). The pin is read before the reply flag is set, and the SOC voltage hold is not
   copied. */
void peer_record_publish_at(uchar index) {
    uchar i;

    if (index <= 6) {
        for (i = 0; i < 21; i++)
            protocol_pack[index].model_code[i] = model_code[i];
        for (i = 0; i < 21; i++)
            protocol_pack[index].software_version_text[i] = software_version_text[i];
        protocol_pack[index].pin_state = GPIO_ReadInputDataBit((void *)0x40010800, 2);
        protocol_pack[index].reply_seen = 1;
        protocol_pack[index].cell_count = measurement_cell_count;
        protocol_pack[index].cycle_count = cycle_count;
        protocol_pack[index].auxiliary_voltage = auxiliary_voltage_reading;
        protocol_pack[index].independent_voltage = independent_pack_voltage;
        protocol_pack[index].pack_voltage = measurement_pack_voltage;
        protocol_pack[index].pack_current = measurement_current;
        protocol_pack[index].full_capacity = full_capacity;
        protocol_pack[index].rated_capacity = measurement_rated_capacity;
        protocol_pack[index].remaining_capacity = remaining_capacity;
        protocol_pack[index].soc_primary = primary_soc;
        protocol_pack[index].soc_secondary = system_soc;
        protocol_pack[index].status_flags[0] = voltage_current_protection_flags;
        protocol_pack[index].status_flags[1] = temperature_protection_flags;
        protocol_pack[index].status_flags[2] = power_output_status_flags;
        protocol_pack[index].status_flags[3] = current_direction_latch_flags;
        protocol_pack[index].status_flags[4] = hardware_fault_flags;
        protocol_pack[index].status_flags[5] = protection_inhibit_flags;
        protocol_pack[index].status_flags[6] = capacity_latch_flags;
        protocol_pack[index].status_flags[7] = voltage_current_limit_flags;
        protocol_pack[index].status_flags[8] = temperature_limit_flags;
        protocol_pack[index].extended_limit_flags = limit_flag_bytes[2];
        protocol_pack[index].maximum_cell_voltage = measurement_maximum_cell_voltage;
        protocol_pack[index].minimum_cell_voltage = measurement_minimum_cell_voltage;
        for (i = 0; i < 16; i++)
            protocol_pack[index].cell_voltages[i] = compensated_cell_voltages[i];
        protocol_pack[index].maximum_temperature = measurement_maximum_temperature;
        protocol_pack[index].minimum_temperature = measurement_minimum_temperature;
        protocol_pack[index].firmware_version = 0xfab; /* 4011 */
        for (i = 0; i < 5; i++)
            protocol_pack[index].temperatures[i] = temperature_readings[i];
        protocol_pack[index].usb_class = usb_active_class;
        protocol_pack[index].charge_current_limit = charge_current_limit / 10;
        protocol_pack[index].discharge_current_limit = discharge_current_limit / 10;
        protocol_pack[index].participation_state = capacity_operating_status;
        if (lower_voltage_current_hold == 1)
            protocol_pack[index].voltage_hold_mode = 1;
        else if (upper_voltage_current_hold == 1)
            protocol_pack[index].voltage_hold_mode = 2;
        else
            protocol_pack[index].voltage_hold_mode = 0;
        protocol_pack[index].output_phase_toggle = precharge_failed;
    }
}

/* Applies the pending settings written for this pack (rated, full and remaining capacity,
   cell count), saving each to EEPROM, then clears the other 28 flag bits one by one. */
void pending_settings_apply_own(void) {
    if (protocol_pending[pack_address].flags & 1) {
        protocol_pending[pack_address].flags &= ~1;
        measurement_rated_capacity = protocol_pending[pack_address].rated_capacity;
        eeprom_write_word(0x0c, measurement_rated_capacity);
    }
    if (protocol_pending[pack_address].flags & 2) {
        protocol_pending[pack_address].flags &= ~2;
        full_capacity = protocol_pending[pack_address].full_capacity;
        eeprom_write_word(0x08, full_capacity);
    }
    if (protocol_pending[pack_address].flags & 4) {
        protocol_pending[pack_address].flags &= ~4;
        remaining_capacity = protocol_pending[pack_address].remaining_capacity;
        eeprom_write_word(0x06, remaining_capacity);
    }
    if (protocol_pending[pack_address].flags & 8) {
        protocol_pending[pack_address].flags &= ~8;
        measurement_cell_count = protocol_pending[pack_address].cell_count;
        eeprom_write_word(0x32, measurement_cell_count);
    }
    if (protocol_pending[pack_address].flags & 0x10)
        protocol_pending[pack_address].flags &= ~0x10;
    if (protocol_pending[pack_address].flags & 0x20)
        protocol_pending[pack_address].flags &= ~0x20;
    if (protocol_pending[pack_address].flags & 0x40)
        protocol_pending[pack_address].flags &= ~0x40;
    if (protocol_pending[pack_address].flags & 0x80)
        protocol_pending[pack_address].flags &= ~0x80;
    if (protocol_pending[pack_address].flags & 0x100)
        protocol_pending[pack_address].flags &= ~0x100;
    if (protocol_pending[pack_address].flags & 0x200)
        protocol_pending[pack_address].flags &= ~0x200;
    if (protocol_pending[pack_address].flags & 0x400)
        protocol_pending[pack_address].flags &= ~0x400;
    if (protocol_pending[pack_address].flags & 0x800)
        protocol_pending[pack_address].flags &= ~0x800;
    if (protocol_pending[pack_address].flags & 0x1000)
        protocol_pending[pack_address].flags &= ~0x1000;
    if (protocol_pending[pack_address].flags & 0x2000)
        protocol_pending[pack_address].flags &= ~0x2000;
    if (protocol_pending[pack_address].flags & 0x4000)
        protocol_pending[pack_address].flags &= ~0x4000;
    if (protocol_pending[pack_address].flags & 0x8000)
        protocol_pending[pack_address].flags &= ~0x8000;
    if (protocol_pending[pack_address].flags & 0x10000)
        protocol_pending[pack_address].flags &= ~0x10000;
    if (protocol_pending[pack_address].flags & 0x20000)
        protocol_pending[pack_address].flags &= ~0x20000;
    if (protocol_pending[pack_address].flags & 0x40000)
        protocol_pending[pack_address].flags &= ~0x40000;
    if (protocol_pending[pack_address].flags & 0x80000)
        protocol_pending[pack_address].flags &= ~0x80000;
    if (protocol_pending[pack_address].flags & 0x100000)
        protocol_pending[pack_address].flags &= ~0x100000;
    if (protocol_pending[pack_address].flags & 0x200000)
        protocol_pending[pack_address].flags &= ~0x200000;
    if (protocol_pending[pack_address].flags & 0x400000)
        protocol_pending[pack_address].flags &= ~0x400000;
    if (protocol_pending[pack_address].flags & 0x800000)
        protocol_pending[pack_address].flags &= ~0x800000;
    if (protocol_pending[pack_address].flags & 0x1000000)
        protocol_pending[pack_address].flags &= ~0x1000000;
    if (protocol_pending[pack_address].flags & 0x2000000)
        protocol_pending[pack_address].flags &= ~0x2000000;
    if (protocol_pending[pack_address].flags & 0x4000000)
        protocol_pending[pack_address].flags &= ~0x4000000;
    if (protocol_pending[pack_address].flags & 0x8000000)
        protocol_pending[pack_address].flags &= ~0x8000000;
    if (protocol_pending[pack_address].flags & 0x10000000)
        protocol_pending[pack_address].flags &= ~0x10000000;
    if (protocol_pending[pack_address].flags & 0x20000000)
        protocol_pending[pack_address].flags &= ~0x20000000;
    if (protocol_pending[pack_address].flags & 0x40000000)
        protocol_pending[pack_address].flags &= ~0x40000000;
    if (protocol_pending[pack_address].flags & 0x80000000)
        protocol_pending[pack_address].flags &= ~0x80000000;
}

/* Periodic UART4 task. 4010 drops the UART4 ASCII and Modbus protocols: each pack only
   publishes its own peer record (into slot 0 at address 0) and applies its pending
   settings. */
void uart4_protocol_task(void) {
    if (pack_address == 0)
        peer_record_publish_own();
    else
        peer_record_publish_at(pack_address);
    pending_settings_apply_own();
}
