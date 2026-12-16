/* trace.c: the CSV trace, one row a battery second (scenario.h).

   The columns, whose names stay fixed (more may be added at the end):
     time_s             battery seconds since the start of the scenario
     model_soc          the cells' mean state of charge, %, two decimals
     model_pack_mV      the sum of the model's cell voltages under the current
     model_current_mA   the current that flows, positive to charge
     model_cell_min_mV, model_cell_max_mV
     charge_on, discharge_on
                        the firmware's switches (PB3, PC8 or PD2)
     HR19 to HR27 but HR24
                        the firmware's holding registers, from the bank it answers FC3 from
                        (g_200039A8, pack_coordination.c:588-589 in 3020); HR23, the current
                        in 0.01 A, as a signed value, the others as stored
     block2_remaining, block2_calibrated
                        pack 1's remaining and calibrated capacity in 0.01 Ah, from the record
                        FC4 block 2 is built from (g_20003D52 bytes 65 and 57,
                        pack_coordination.c:819-829 in 3020)
     block2_soc         pack 1's state of charge in that record, % (byte 136, :834)
     balance_mask       the cells the firmware balances (measuring chip registers 8 and 9),
                        bit i for cell i + 1, in hex
   HR5 to HR9 and the block 1 bytes, which hold the serial number, are never written. */
#include <stdlib.h>
#include <string.h>
#include "scenario.h"

extern volatile uint16_t g_200039A8[]; /* the register bank */
extern volatile uint8_t g_20003D52[];  /* the pack records, 145 bytes each, pack 1 first */

static uint32_t le32(const volatile uint8_t *p) {
    return (uint32_t)p[0] | (uint32_t)p[1] << 8 | (uint32_t)p[2] << 16 | (uint32_t)p[3] << 24;
}

void trace_take(struct trace_row *row, uint64_t time_s) {
    const struct sim_pack *pack = sim_pack();
    memset(row, 0, sizeof *row);
    row->time_s = time_s;
    row->model_soc = sim_pack_soc();
    row->model_current_mA = pack->current_mA;
    row->model_cell_min_mV = row->model_cell_max_mV = pack->cell_mV[0];
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        row->model_pack_mV += pack->cell_mV[i];
        if (pack->cell_mV[i] < row->model_cell_min_mV)
            row->model_cell_min_mV = pack->cell_mV[i];
        if (pack->cell_mV[i] > row->model_cell_max_mV)
            row->model_cell_max_mV = pack->cell_mV[i];
    }
    row->charge_on = pack->charge_on;
    row->discharge_on = pack->discharge_on;
    for (int i = 19; i < 28; i++)
        row->hr[i] = g_200039A8[i];
    row->block2_calibrated = le32(g_20003D52 + 57);
    row->block2_remaining = le32(g_20003D52 + 65);
    row->block2_soc = g_20003D52[136];
    row->balance_mask = pack->balance_mask;
}

void trace_header(FILE *f) {
    fputs("time_s,model_soc,model_pack_mV,model_current_mA,model_cell_min_mV,model_cell_max_mV,"
          "charge_on,discharge_on,HR19,HR20,HR21,HR22,HR23,HR25,HR26,HR27,block2_remaining,"
          "block2_calibrated,block2_soc,balance_mask\n",
          f);
}

void trace_write(FILE *f, const struct trace_row *r) {
    int32_t soc = r->model_soc;
    fprintf(f, "%llu,%s%d.%02d,%d,%d,%u,%u,%u,%u,%u,%u,%u,%u,%d,%u,%u,%u,%lu,%lu,%u,%04X\n",
            (unsigned long long)r->time_s, soc < 0 ? "-" : "", abs(soc) / 100, abs(soc) % 100,
            r->model_pack_mV, r->model_current_mA, r->model_cell_min_mV, r->model_cell_max_mV,
            r->charge_on, r->discharge_on, r->hr[19], r->hr[20], r->hr[21], r->hr[22],
            (int16_t)r->hr[23], r->hr[25], r->hr[26], r->hr[27],
            (unsigned long)r->block2_remaining, (unsigned long)r->block2_calibrated,
            r->block2_soc, r->balance_mask);
}
