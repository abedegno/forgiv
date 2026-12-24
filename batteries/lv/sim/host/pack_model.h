/* pack_model.h: the battery around the BMS board, as the measuring chip and the ADC see it.

   The pack holds what the scenario sets: 16 cell voltages, the pack current and five
   temperatures. I turn each value into the ADC code, or the measuring chip output, that the
   firmware's own conversions turn back into that value (pack_model.c says how, line by line).
   With the cells' physics off the values stay as set; with it on (sim_pack_physics) the cells
   charge and discharge on an LFP curve (pack_model.c says how).

   The struct also shows what the firmware drives: the charge and discharge switches (PB3,
   and PC8 or PD2) and the balance mask it writes to the measuring chip (registers 8 and 9).
   With physics off the current flows as set, whatever the switches do; with it on, an open
   switch stops the current in its direction. While both switches are off the firmware
   estimates its current zero (measurement_update_current), so a current set then, with physics
   off, shifts its zero once they close.

   The pack is the battery's surroundings: it stays as set across sim_boot, as the ADC codes
   do. At program start every cell is 3300 mV, the current 0 and every temperature 25.0 C. */
#ifndef SIM_PACK_MODEL_H
#define SIM_PACK_MODEL_H
/* The pack's interface (struct sim_pack, sim_pack_set_cells and the rest) is in sim.h. */
#include "sim.h"
#endif
