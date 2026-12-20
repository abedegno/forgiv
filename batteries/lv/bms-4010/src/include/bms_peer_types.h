/* I share the packed peer record used by protocol and measurement code.
   I follow both reply directions and preserve four unassigned slots without a protocol meaning.
   match: the byte-packed stride and signed 32-bit current must remain unchanged. */
#ifndef BMS_PEER_TYPES_H
#define BMS_PEER_TYPES_H
#include "ghidra_types.h"
#include <stddef.h>
typedef __packed struct {
    ushort reply_seen;
    uchar identification[42];
    uchar cell_count;
    ushort cycle_count;
    int auxiliary_voltage;
    uchar reserved_33[4];
    ushort pack_voltage;
    int pack_current;
    uint full_capacity, rated_capacity, remaining_capacity;
    uchar soc_primary, voltage_current_protection_flags, temperature_protection_flags,
        output_status_flags, current_direction_latch_flags, hardware_fault_flags,
        protection_inhibit_flags, capacity_latch_flags, voltage_current_limit_flags,
        temperature_limit_flags, extended_limit_flags;
    ushort maximum_cell_voltage, minimum_cell_voltage, cell_voltages[16], maximum_temperature,
        minimum_temperature, firmware_version, temperature_0, temperature_1, temperature_2,
        mosfet_temperature, ambient_temperature;
    uchar usb_class, reserved_132, reserved_133, reserved_134, reserved_135, soc_secondary;
    ushort charge_current_limit, discharge_current_limit;
    uchar participation_state, voltage_hold_mode, output_phase_toggle, pin_state,
        soc_voltage_hold;
} BmsPeerRecord;
/* 4009: four unassigned bytes follow the auxiliary voltage, a limit flag byte follows the
   temperature limit flags, and one byte ends the record (151 bytes). */
typedef char BmsPeerSizeCheck[(sizeof(BmsPeerRecord) == 151) ? 1 : -1];
typedef char BmsPeerOffset_pack_voltage[(offsetof(BmsPeerRecord, pack_voltage) == 0x37) ? 1 : -1];
typedef char BmsPeerOffset_pack_current[(offsetof(BmsPeerRecord, pack_current) == 0x39) ? 1 : -1];
typedef char BmsPeerOffset_capacity_latch_flags
    [(offsetof(BmsPeerRecord, capacity_latch_flags) == 0x50) ? 1 : -1];
typedef char BmsPeerOffset_maximum_cell_voltage
    [(offsetof(BmsPeerRecord, maximum_cell_voltage) == 0x54) ? 1 : -1];
typedef char BmsPeerOffset_charge_current_limit
    [(offsetof(BmsPeerRecord, charge_current_limit) == 0x8e) ? 1 : -1];
typedef char BmsPeerOffset_participation_state
    [(offsetof(BmsPeerRecord, participation_state) == 0x92) ? 1 : -1];
typedef char BmsPeerOffset_output_phase_toggle
    [(offsetof(BmsPeerRecord, output_phase_toggle) == 0x94) ? 1 : -1];
/* match: protocol uses an unsigned rated capacity; measurement casts its two
   arithmetic reads to int to preserve its original signed view. */
#endif
