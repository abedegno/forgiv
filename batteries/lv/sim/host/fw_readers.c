/* fw_readers.c: the firmware's own readings, from its named globals (fw_readers.h).

   The declarations here only give each name a type; the link places it where the at comments
   say (build/<version>/layout.ld), the same address in the firmware's objects. */
#include <stdio.h>
#include <stdlib.h>
#include "fw_readers.h"

extern volatile uint16_t compensated_cell_voltages[16];
extern volatile float measurement_current;
extern volatile int16_t temperature_readings[5];
extern volatile int32_t independent_pack_voltage;
extern volatile uint8_t afe_calibration_ready;
extern volatile float current_adc_gain;
extern volatile uint8_t g_200000CC[2];
extern volatile uint16_t afe_balance_mask;
extern volatile uint8_t measurement_cell_count;

static void check_index(const char *what, int i, int n) {
    if (i < 0 || i >= n) {
        fprintf(stderr, "%s: index %d is not 0 to %d\n", what, i, n - 1);
        abort();
    }
}

uint16_t fw_cell_mV(int i) {
    check_index("fw_cell_mV", i, 16);
    return compensated_cell_voltages[i];
}

int32_t fw_current_mA(void) { return (int32_t)measurement_current; }

int16_t fw_temp_dC(int i) {
    check_index("fw_temp_dC", i, 5);
    return (int16_t)(temperature_readings[i] - 2730);
}

int32_t fw_pack_mV(void) { return independent_pack_voltage; }
int fw_afe_ready(void) { return afe_calibration_ready; }
float fw_afe_gain(void) { return current_adc_gain; }
uint16_t fw_afe_zero(void) { return (uint16_t)(g_200000CC[0] | g_200000CC[1] << 8); }
uint16_t fw_balance_mask(void) { return afe_balance_mask; }
int fw_cell_count(void) { return measurement_cell_count; }
