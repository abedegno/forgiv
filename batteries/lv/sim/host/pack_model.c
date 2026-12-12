/* pack_model.c: the cells, current and temperatures, as ADC codes the firmware converts back.

   Every code here comes from inverting the firmware's own conversion, with the calibration
   values the firmware uses by default (adc_reference_scale and cell_adc_reference_scale 3300,
   positive_current_scale, negative_current_scale and pack_voltage_scale 1.0, current_adc_options
   0). Those values describe a board whose parts are exactly nominal, so that is the board I
   model; if a test recalibrates the firmware, its readings move as a real battery's would. The
   line numbers are those of measurement_protection.c in 3022; 3020 has the same functions.

   Cells (measurement_compensate_cell_voltages, :276-297): the firmware averages 50 conversions
   of the selected cell (ADC1_2_IRQHandler) and takes mV = (uint)(code * (3300 / 4096.0f) * 2).
   I pick the code whose result is nearest the cell voltage, so the reading is within 1 mV.

   Pack voltage on ADC index 7 (measurement_update_voltage_summary, :573): (int)(code * (3300 /
   4096.0f) * 20), the sum of the cells to the nearest 8 mV.

   Current, primary, through the measuring chip on index 4 (measurement_update_current,
   :845-917): each conversion stores ZERO - code - primary_current_zero in a ring of 200; the
   firmware drops the largest and smallest, takes sum / 198 * (3300 / 4096.0f) * 1150 / GAIN
   and multiplies by 0.961 for charge or 0.962 for discharge. With GAIN 10 that is 89.0 mA a
   code. One code would leave up to 45 mA of error, so I give the ring a mix of two adjacent
   codes (periph_adc_set_split): n of every 200 one code higher makes the trimmed sum
   198 S + n - 1, a step of 0.45 mA. ZERO is 1250 from the chip's calibration (afe_model.c),
   and primary_current_zero stays 0 as long as no current is set while the firmware estimates it,
   which it does while both switches are off (:886-895).

   A trimmed sum of exactly 0 makes the firmware skip its update, so measurement_current would
   keep its last value (:904-917). At 0 A I therefore put two samples in 200 one code up in one
   block of 200 conversions and one code down in the next: a ring inside a block trims to +1 or
   -1 (+0.45 or -0.45 mA), and one that straddles two blocks trims to 0, so the firmware keeps
   its last value then. The sign flips about every 40 ms, every 8 or so updates, as noise
   around zero would: a constant small charge current would trip the firmware's sign-sensitive
   logic at rest (protection_track_positive_current's event 10 after 600 passes, :4479-4484, and
   the charge temperature checks), and would bias the 30 mA self-discharge it integrates from
   (int)(measurement_current - 30) (:948, :963): this way that averages -29.5.

   Current, secondary, on index 6 (:872-903): each conversion stores 0x800 - code -
   secondary_current_zero; the reading is sum / 198 * (3300 / 4096.0f) * 970 / 13, 60.1 mA a
   code, with no 0.96 factor. The same split gives it 0.3 mA steps.

   Temperatures on indices 1, 2, 3, 0 and 9 (raw_temperature_samples[0] to [4], the copies in
   ADC1_2_IRQHandler) for temperature_readings[0] to [4] (:712-786). The firmware's reading is
   measurement_convert_primary_thermistor(code) + 2730 in 0.1 K, held at -40.0 C or above. I
   invert the firmware's own curve: I call that function for every code and take the code
   whose result is nearest. It is a pure function of its argument, and I call it only when a
   temperature is set.

   ADC index 8 (auxiliary_voltage_adc, code - 0x800) is only reported over the ASCII protocol; I
   do not know what it measures, so it reads 0 V (0x800). Index 10 is not modelled. */
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "pack_model.h"
#include "periph.h"
#include "periph_internal.h"

int measurement_convert_primary_thermistor(unsigned adc_sample);

#define ADC_REF 3300u
#define ADC_MAX 4095
#define AFE_ZERO_CODE 1250 /* the amplifier's zero, as afe_model.c calibrates it */
#define AFE_GAIN 10.0
#define SECONDARY_ZERO_CODE 0x800
#define AUXILIARY_ZERO_CODE 0x800
#define TRIMMED 198 /* the 200 samples of a ring less the largest and the smallest */
#define TEMP_FLOOR_DC (0x91A - 2730) /* the firmware holds readings at -40.0 C or above */

static const int temp_adc_index[SIM_PACK_TEMPS] = {1, 2, 3, 0, 9};
#define ADC_SECONDARY 6
#define ADC_PACK 7
#define ADC_AUXILIARY 8

static struct sim_pack pack = {
    .cell_mV = {[0 ... SIM_PACK_CELLS - 1] = 3300},
    .temp_dC = {[0 ... SIM_PACK_TEMPS - 1] = 250},
};
static uint16_t cell_code[SIM_PACK_CELLS];

/* The firmware's conversions, written as it writes them (float, in the same order). */
static float volts_per_code(void) { return (float)ADC_REF / 4096.0f; }
static int fw_cell_from_code(int code) {
    return (int)(unsigned)(((float)(unsigned)code * volts_per_code()) * 2.0f);
}
static int fw_pack_from_code(int code) { return (int)((float)code * volts_per_code() * 20.0f); }
static int fw_temp_from_code(int code) {
    int t = (short)measurement_convert_primary_thermistor((unsigned)code);
    return t < TEMP_FLOOR_DC ? TEMP_FLOOR_DC : t;
}

/* The code in 0 to 4095 whose firmware value is nearest target, searched near guess (the
   conversions are linear in the code). */
static uint16_t nearest_code(int (*value)(int), int target, double guess) {
    int best = guess < 0 ? 0 : guess > ADC_MAX ? ADC_MAX : (int)lround(guess);
    int start = best;
    for (int c = start - 3; c <= start + 3; c++)
        if (c >= 0 && c <= ADC_MAX && abs(value(c) - target) < abs(value(best) - target))
            best = c;
    return (uint16_t)best;
}

/* The thermistor curve is piecewise, so its inverse is a search over every code. */
static uint16_t temp_code(int dC) {
    int best = 0;
    for (int c = 1; c <= ADC_MAX; c++)
        if (abs(fw_temp_from_code(c) - dC) < abs(fw_temp_from_code(best) - dC))
            best = c;
    return (uint16_t)best;
}

static void put_cells(void) {
    int sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        int mV = pack.cell_mV[i];
        cell_code[i] = nearest_code(fw_cell_from_code, mV, mV * 4096.0 / (2.0 * ADC_REF));
        sum += mV;
    }
    sim_adc_set_code(ADC_PACK, nearest_code(fw_pack_from_code, sum, sum * 4096.0 / (20.0 * ADC_REF)));
}

static void put_temps(void) {
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        sim_adc_set_code(temp_adc_index[i], temp_code(pack.temp_dC[i]));
}

/* The ring split for a current: samples S (200 - n of them) and S + 1 (n of them). For
   0 < n < 200 the firmware's trimmed sum is 198 S + n - 1. per_sample is the firmware's mA for
   a trimmed mean of one. */
static void split_for(double mA, double per_sample, int *S, int *n) {
    long T = lround(mA / per_sample * TRIMMED);
    long s = T >= 0 ? T / TRIMMED : -((-T + TRIMMED - 1) / TRIMMED);
    int k = (int)(T - s * TRIMMED);
    *S = (int)s;
    *n = k ? k + 1 : 0;
}

/* The ADC codes for samples S and S + 1, where the firmware takes zero - code as the sample.
   Past the ends of the ADC's range the output saturates. */
static void codes_for(int zero, int S, int n, uint16_t *code, uint16_t *alt, int *n_alt) {
    int c = zero - S;
    if (c > ADC_MAX || c < 1) {
        *code = *alt = (uint16_t)(c > ADC_MAX ? ADC_MAX : 0);
        *n_alt = 0;
        return;
    }
    *code = (uint16_t)c;
    *alt = (uint16_t)(c - 1);
    *n_alt = n;
}

void pack_amplifier_output(uint16_t *code, uint16_t *alt, uint16_t *alt_odd, int *n_alt) {
    double per_sample = (double)volts_per_code() * 1150.0 / AFE_GAIN *
                        (pack.current_mA < 0 ? 0.962 : 0.961);
    int S, n;
    split_for(pack.current_mA, per_sample, &S, &n);
    codes_for(AFE_ZERO_CODE, S, n, code, alt, n_alt);
    *alt_odd = *alt;
    if (S == 0 && n == 0) { /* 0 A: two samples one code up, then two one code down */
        *code = AFE_ZERO_CODE;
        *alt = AFE_ZERO_CODE - 1;
        *alt_odd = AFE_ZERO_CODE + 1;
        *n_alt = 2;
    }
}

static void put_current(void) {
    double per_sample = (double)volts_per_code() * 970.0 / 13.0;
    int S, n, n_alt;
    uint16_t code, alt;
    split_for(pack.current_mA, per_sample, &S, &n);
    codes_for(SECONDARY_ZERO_CODE, S, n, &code, &alt, &n_alt);
    periph_adc_set_split(ADC_SECONDARY, code, alt, alt, n_alt);
    afe_model_refresh();
}

__attribute__((constructor)) static void pack_start(void) {
    put_cells();
    put_temps();
    sim_adc_set_code(ADC_AUXILIARY, AUXILIARY_ZERO_CODE);
    put_current();
}

void sim_pack_set_cells(const uint16_t mV[SIM_PACK_CELLS]) {
    memcpy(pack.cell_mV, mV, sizeof pack.cell_mV);
    put_cells();
    afe_model_refresh();
}

void sim_pack_set_current(int32_t mA) {
    pack.current_mA = mA;
    put_current();
}

void sim_pack_set_temps(const int16_t dC[SIM_PACK_TEMPS]) {
    memcpy(pack.temp_dC, dC, sizeof pack.temp_dC);
    put_temps();
}

const struct sim_pack *sim_pack(void) { return &pack; }

uint16_t pack_cell_code(int ch) { return cell_code[ch & 0x0F]; }
void pack_set_balance_mask(uint16_t mask) { pack.balance_mask = mask; }

void pack_outputs_changed(void) {
    pack.charge_on = (uint8_t)(sim_gpio_out('C', 8) | sim_gpio_out('D', 2));
    pack.discharge_on = (uint8_t)sim_gpio_out('B', 3);
}

/* For now the pack's values stay as set. */
void pack_tick_ms(uint64_t now_ms) { (void)now_ms; }
uint64_t pack_quiet_ms(uint64_t now_ms) {
    (void)now_ms;
    return UINT64_MAX;
}
void pack_skip_ms(uint64_t ms) { (void)ms; }
