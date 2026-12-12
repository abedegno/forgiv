/* pack_model.h: the battery around the BMS board, as the measuring chip and the ADC see it.

   The pack holds what the scenario sets: 16 cell voltages, the pack current and five
   temperatures. I turn each value into the ADC code, or the measuring chip output, that the
   firmware's own conversions turn back into that value (pack_model.c says how, line by line).
   Cell physics (open-circuit curve, resistance, state of charge) is not modelled here: the
   values stay as set.

   The struct also shows what the firmware drives: the charge and discharge switches (PC8 or
   PD2, and PB3) and the balance mask it writes to the measuring chip (registers 8 and 9).
   The current flows as set, whatever the switches do; what an open switch does to it belongs
   with the cell physics. While both switches are off the firmware estimates its current zero
   (measurement_update_current), so a current set then shifts its zero once they close.

   The pack is the battery's surroundings: it stays as set across sim_boot, as the ADC codes
   do. At program start every cell is 3300 mV, the current 0 and every temperature 25.0 C. */
#ifndef SIM_PACK_MODEL_H
#define SIM_PACK_MODEL_H
#include <stdint.h>

#define SIM_PACK_CELLS 16
#define SIM_PACK_TEMPS 5

struct sim_pack {
    uint16_t cell_mV[SIM_PACK_CELLS]; /* measuring chip input 0 to 15 */
    int32_t current_mA;               /* as set; positive is charge */
    int16_t temp_dC[SIM_PACK_TEMPS];  /* 0.1 C; index i is the firmware's temperature_readings[i] */
    uint8_t charge_on, discharge_on;  /* PC8 or PD2 high; PB3 high */
    uint16_t balance_mask;            /* measuring chip register 8 (high byte) and 9 (low byte) */
};

void sim_pack_set_cells(const uint16_t mV[SIM_PACK_CELLS]);
void sim_pack_set_current(int32_t mA);
void sim_pack_set_temps(const int16_t dC[SIM_PACK_TEMPS]);
const struct sim_pack *sim_pack(void);

#endif
