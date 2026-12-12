/* fw_readers.h: what the firmware itself has measured, read from its named globals.

   The names resolve through the link, so the addresses are the ones the at comments give
   (build/<version>/layout.ld); nothing here works an address out from a name. For tests and
   for the later scenario code. */
#ifndef SIM_FW_READERS_H
#define SIM_FW_READERS_H
#include <stdint.h>

/* compensated_cell_voltages[i], the cell voltages the firmware publishes and balances on, mV. */
uint16_t fw_cell_mV(int i);
/* measurement_current, mA, positive is charge (truncated toward 0). */
int32_t fw_current_mA(void);
/* temperature_readings[i] less 2730 (the firmware keeps 0.1 K), so 0.1 C. */
int16_t fw_temp_dC(int i);
/* independent_pack_voltage, mV (the ADC's own pack voltage input). */
int32_t fw_pack_mV(void);
/* afe_calibration_ready, current_adc_gain and the zero at 0x200000CC (g_200000CC, which no
   at comment names otherwise): the measuring chip calibration of spi_afe.c. */
int fw_afe_ready(void);
float fw_afe_gain(void);
uint16_t fw_afe_zero(void);
/* afe_balance_mask, the cells the firmware balances. */
uint16_t fw_balance_mask(void);
/* measurement_cell_count. */
int fw_cell_count(void);

#endif
