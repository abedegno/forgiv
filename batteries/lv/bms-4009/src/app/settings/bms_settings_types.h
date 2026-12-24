#ifndef BMS_SETTINGS_TYPES_H
#define BMS_SETTINGS_TYPES_H
typedef unsigned int uint;
typedef unsigned short ushort, undefined2;
typedef unsigned char uchar, byte, undefined1;
typedef struct {
    uchar active, cell_count;
    ushort cells[16];
    uchar temp_count, pad23;
    ushort temperatures[10];
    ushort voltage, current, soc;
    uchar config, pad3F;
    ushort capacity, cycles, rated;
    uchar flags[9], pad4F;
} BmsSnapshot;
extern uchar protection_debounce_settings[];
extern ushort limit_thresholds[];
extern ushort protection_thresholds[];
extern ushort recovery_thresholds[];
extern uchar model_code[];
extern ushort current_adc_options;
extern ushort model_current_class;
extern ushort measurement_rated_capacity;
extern const uchar factory_limit_thresholds[];
extern const uchar factory_protection_thresholds[];
extern const uchar factory_recovery_thresholds[];
extern uchar measurement_cell_count;
extern BmsSnapshot snapshots[];
extern ushort compensated_cell_voltages[];
extern ushort temperature_readings[];
extern float measurement_current;
extern ushort measurement_pack_voltage;
extern float remaining_capacity;
extern float full_capacity;
extern ushort cycle_count;
extern ushort afe_balance_mask;
extern ushort protection_event_counts[];
extern ushort coordination_event_counts[];
#include "../../include/bms_eeprom.h"
void __aeabi_memcpy(void *, const void *, uint);
void coordination_initialize_registers(void);
void coordination_update_registers(void);
int __aeabi_f2iz(float);
uint __aeabi_f2uiz(float);
#endif
