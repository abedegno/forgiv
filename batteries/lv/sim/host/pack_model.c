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

   ADC index 8 (auxiliary_voltage_adc, code - 0x800, signed) is the voltage at the pack's own
   terminals, the bus the packs of a stack share: the firmware takes mV = (int)(adc * (3300 /
   4096.0f) * 998 / 27) (measurement_update_voltage_summary, measurement_protection.c:557 in
   3020), about 30 mV a code, and the master lets a slave close its switches only when the
   slave's pack voltage is within 1 V of its own reading (pack_balance_and_control,
   register_protocol.c:2143-2146 in 3020), and opens every slave if one reads below -5 V
   (:2125). On one pack the terminals carry the pack's voltage while either switch is closed
   and 0 V while both are open (no inverter voltage is modelled); in a stack they carry the
   bus (stack.c). The reading follows at the next millisecond boundary.

   On one pack this has one effect a reading of 0 V did not have: the master's peer check
   (register_protocol.c:2196-2209, the same in 3022) then finds the empty records 1 to 5 more
   than 4 V from the reading, counts protocol_fault52 for each, and after 2000 passes sets
   their flag bits, so the master sends FC6 writes to addresses 1 to 5 on USART1
   (:1417-1426) in place of some FC3 polls, with nothing connected there. No route from this
   to the inverter port or the charge control is known; the reading's other users are the
   slave's reply (:570-573), ascii_protocol.c:2123 and uncalled code in stm32f10x_it.c:434-500.
   Index 10 is not modelled. */
#include <math.h>
#include <stdio.h>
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
static int32_t cells_sum_mV = SIM_PACK_CELLS * 3300;

/* The voltage at the terminals (ADC index 8): what it is now on the ADC, and whether it has to
   be worked out again at the next millisecond boundary. In a stack, stack.c may give it. */
static struct {
    int dirty;
    int32_t shown_mV;
    int from_stack;
    int32_t stack_mV;
} terminal;

/* The firmware's conversions, written as it writes them (float, in the same order). */
static float volts_per_code(void) { return (float)ADC_REF / 4096.0f; }
static int fw_cell_from_code(int code) {
    return (int)(unsigned)(((float)(unsigned)code * volts_per_code()) * 2.0f);
}
static int fw_pack_from_code(int code) { return (int)((float)code * volts_per_code() * 20.0f); }
static int fw_terminal_from_code(int code) {
    return (int)(((float)(short)(code - 0x800) * volts_per_code() * 998.0f) / 27.0f);
}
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
    if (sum != cells_sum_mV) {
        cells_sum_mV = sum;
        terminal.dirty = 1;
    }
}

static int32_t terminal_wanted(void) {
    if (terminal.from_stack)
        return terminal.stack_mV;
    return pack.charge_on || pack.discharge_on ? cells_sum_mV : 0;
}

static void terminal_update(void) {
    terminal.dirty = 0;
    int32_t mV = terminal_wanted();
    if (mV == terminal.shown_mV)
        return;
    terminal.shown_mV = mV;
    double guess = 0x800 + mV * 27.0 * 4096.0 / (998.0 * ADC_REF);
    sim_adc_set_code(ADC_AUXILIARY, nearest_code(fw_terminal_from_code, mV, guess));
}

/* In a stack: the bus voltage stack.c works out for this pack's terminals, or (own) the
   pack's own rule above, for a pack alone on the bus. */
void pack_stack_terminal(int own, int32_t mV) {
    if (own ? !terminal.from_stack : terminal.from_stack && terminal.stack_mV == mV)
        return;
    terminal.from_stack = !own;
    terminal.stack_mV = mV;
    terminal.dirty = 1;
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

static void curve_builtin(void);

__attribute__((constructor)) static void pack_start(void) {
    curve_builtin();
    put_cells();
    put_temps();
    sim_adc_set_code(ADC_AUXILIARY, AUXILIARY_ZERO_CODE);
    put_current();
}

static void physics_cells(const uint16_t mV[SIM_PACK_CELLS]);
static void physics_current(int32_t mA);
static int phys_on(void);

void sim_pack_set_cells(const uint16_t mV[SIM_PACK_CELLS]) {
    memcpy(pack.cell_mV, mV, sizeof pack.cell_mV);
    put_cells();
    afe_model_refresh();
    physics_cells(mV);
}

void sim_pack_set_current(int32_t mA) {
    if (phys_on()) {
        physics_current(mA);
        return;
    }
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
    uint8_t charge = (uint8_t)sim_gpio_out('B', 3);
    uint8_t discharge = (uint8_t)(sim_gpio_out('C', 8) | sim_gpio_out('D', 2));
    if ((charge || discharge) != (pack.charge_on || pack.discharge_on))
        terminal.dirty = 1;
    pack.charge_on = charge;
    pack.discharge_on = discharge;
}

/* ---- the cells' physics (sim_pack_physics) ----

   Off, the values stay as set, as the tests of the measuring path want. On, each cell holds a
   charge, its open-circuit voltage follows an LFP curve, and the current through the pack is
   what the source asks for, if the firmware's switches let it through.

   Charge is counted in mA x ms in 64-bit integers, so a run gives the same result every time
   and a 90-day run loses nothing. All cells carry the pack's current, so I keep one common
   charge and an offset per cell; balancing moves only the offsets, as each cell the
   firmware's balance mask selects bleeds its own current (sim_pack_set_balance_mA, below). A
   cell's state of charge is its charge over the capacity, in millionths.

   The open-circuit curve has 21 points, 0 to 100 % in steps of 5 %, from 2.50 V to 3.65 V with
   the plateau at 3.25 to 3.35 V. Below 0 % and above 100 % it goes on with the slope of its end
   segments, so an overcharged cell keeps rising (50 mV a percent), as a real one does. A cell's
   voltage is its open-circuit voltage plus 1 mOhm times the current (1 mV per amp). A curve
   from sim_pack_set_curve (a scenario's "curve FILE") replaces both: its points need not be
   evenly spaced, and the arithmetic below gives the built-in curve exactly the voltages it
   gave before curves could be changed.

   The switches (sim_pack: charge_on is PB3, discharge_on PC8 or PD2) are taken at each
   millisecond boundary, when every task waits, so the moment inside a control pass where PD2
   is already low and PC8 not yet high is never seen (control_tasks.c:600-607 in 3022,
   enable_charge_phase). Charge flows while PB3 is high (update_discharge_control, :622-638).
   Discharge flows while either of PC8 and PD2 is high: PC8 alone is high for the first 255
   passes after the path is allowed, then both for about 100 passes, then PD2 alone for as long
   as it stays allowed (advance_charge_cycle, :582-598, and its caller :654-682), so either pin
   must carry it. The decompiled names say "charge" for PC8 and PD2 and "discharge" for PB3,
   but the firmware's own uses say the opposite, the same in 3020 and 3022:
   protection_check_current_output_consistency (measurement_protection.c:4432-4452 in 3022)
   counts a fault when more than 5 A charges while PB3's status bit (2) is clear, or more than
   2 A discharges while PD2's (4) is clear; control_update_current_mode (control_tasks.c:773-800)
   enters its charging mode only with bit 2 and its discharging mode only with bit 4; cell and
   pack under-voltage and discharge over- and under-temperature protection open PC8 and PD2 and
   leave PB3 (:654-659, :622-628), while charge over- and under-temperature protection open PB3
   alone; and the ASCII commands that set bit 2 and bit 4 clear the charge and the discharge
   temperature protections respectively (ascii_protocol.c:1002-1063). PC8 alone first, then
   PD2, is a precharge of the inverter's input through the discharge path.
   A blocked direction stops the current; the other direction would still flow.

   Balancing: each cell whose bit is set in the balance mask the firmware writes to the
   measuring chip (registers 8 and 9, bit i for cell i + 1; afe_update_balancing in spi_afe.c
   sets bits only while its current reading is under its threshold of 1000, for cells 50 mV or
   more above the lowest, three cells apart)
   loses bleed_mA through its resistor every millisecond. The bleed is inside the pack, so the
   current sensor does not see it. 50 mA is my assumption; I do not know the board's resistor
   (sim_pack_set_balance_mA changes it). Balancing is why each cell keeps its own offset: a
   bled cell's offset falls, and the others' stay.

   Sources: a fixed current (sim_pack_set_current), or an inverter that charges at up to its
   current limit, never above the battery's own charge limit (HR26, in 0.01 A), until the pack
   reaches its voltage, then holds that voltage, so its current falls as the cells fill; or an
   inverter that discharges at up to its limit, never above HR27. The inverter reads HR26 and
   HR27 from the battery's register bank directly, as if it had just polled them.

   The voltages, the inverter's current and the ADC codes are worked out again every
   PHYS_STEP_MS of battery time, and at once when the switches change what flows. Between
   those, only the charge moves, so the run loop may pass over quiet milliseconds
   (pack_quiet_ms). */
#define PHYS_STEP_MS 100
#define BLEED_MA_DEFAULT 50 /* an assumption: the board's balance resistor value is not known */
#define MILLIONTH 1000000LL
#define OCV_POINTS 21
#define OCV_STEP (MILLIONTH / (OCV_POINTS - 1)) /* 5 % */
#define MAS_PER_MAH 3600000LL                  /* mA x ms in a mAh */
#define CELL_UOHM 1000                         /* the built-in 1 mOhm */
#define CELL_MV_MIN 2000
#define CELL_MV_MAX 4500

static const int16_t builtin_mV[OCV_POINTS] = {
    2500, 3000, 3200, 3250, 3260, 3270, 3280, 3285, 3290, 3295, 3300,
    3305, 3310, 3315, 3320, 3325, 3330, 3335, 3350, 3400, 3650,
};

/* The curve in use: the built-in one until sim_pack_set_curve gives another. */
static struct {
    int points;
    int64_t soc[SIM_CURVE_POINTS_MAX]; /* millionths */
    int32_t mV[SIM_CURVE_POINTS_MAX];
    int32_t uohm;                      /* each cell's series resistance */
} curve;

static void curve_builtin(void) {
    curve.points = OCV_POINTS;
    for (int k = 0; k < OCV_POINTS; k++) {
        curve.soc[k] = (int64_t)k * OCV_STEP;
        curve.mV[k] = builtin_mV[k];
    }
    curve.uohm = CELL_UOHM;
}

enum source { SOURCE_FIXED, SOURCE_CHARGER, SOURCE_DISCHARGER, SOURCE_STACK };

static struct {
    int on;
    int64_t capacity;            /* mA x ms */
    int64_t common;              /* charge every cell holds, mA x ms */
    int64_t offset[SIM_PACK_CELLS];
    enum source source;
    int32_t asked_mA;            /* the fixed current, or the inverter's limit */
    int32_t cvl_mV;              /* the inverter's voltage */
    int32_t wanted_mA;           /* what the source wants now, before the switches */
    int recompute;               /* work the voltages out at the next tick */
    int warned;
    int32_t bleed_mA;            /* what a balanced cell loses through its resistor */
    int32_t ocv_sum_mV;          /* the cells' open-circuit voltages at the last recompute */
} phys = {.capacity = 160000LL * MAS_PER_MAH, .bleed_mA = BLEED_MA_DEFAULT};

/* The battery's register bank: what it answers FC3 from (pack_coordination.c:588-589 in 3020). */
extern volatile uint16_t g_200039A8[];
#define HR(n) (g_200039A8[n])

static int32_t ocv_of(int64_t soc) {
    const int n = curve.points;
    const int64_t *s = curve.soc;
    const int32_t *m = curve.mV;
    int64_t v;
    if (soc < s[0])
        v = m[0] + (soc - s[0]) * (m[1] - m[0]) / (s[1] - s[0]);
    else if (soc >= s[n - 1])
        v = m[n - 1] + (soc - s[n - 1]) * (m[n - 1] - m[n - 2]) / (s[n - 1] - s[n - 2]);
    else {
        int seg = 0;
        while (soc >= s[seg + 1])
            seg++;
        int64_t width = s[seg + 1] - s[seg];
        v = m[seg] + ((m[seg + 1] - m[seg]) * (soc - s[seg]) + width / 2) / width;
    }
    return v < CELL_MV_MIN ? CELL_MV_MIN : v > CELL_MV_MAX ? CELL_MV_MAX : (int32_t)v;
}

/* The state of charge whose open-circuit voltage is mV (the curve rises everywhere). */
static int64_t soc_of(int32_t mV) {
    const int n = curve.points;
    const int64_t *s = curve.soc;
    const int32_t *m = curve.mV;
    if (mV <= m[0])
        return s[0] + (int64_t)(mV - m[0]) * (s[1] - s[0]) / (m[1] - m[0]);
    for (int seg = 0; seg < n - 1; seg++)
        if (mV <= m[seg + 1])
            return s[seg] + (int64_t)(mV - m[seg]) * (s[seg + 1] - s[seg]) / (m[seg + 1] - m[seg]);
    return s[n - 1] + (int64_t)(mV - m[n - 1]) * (s[n - 1] - s[n - 2]) / (m[n - 1] - m[n - 2]);
}

static int64_t charge_of(int64_t soc) { return soc * phys.capacity / MILLIONTH; }
static int64_t soc_of_charge(int64_t q) { return q * MILLIONTH / phys.capacity; }

/* Moves the common charge so the cells' mean state of charge is soc, offsets kept. */
static void set_mean_soc(int64_t soc) {
    int64_t sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        sum += phys.offset[i];
    phys.common = charge_of(soc) - sum / SIM_PACK_CELLS;
}

static int64_t mean_soc(void) {
    int64_t sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        sum += phys.offset[i];
    return soc_of_charge(phys.common + sum / SIM_PACK_CELLS);
}

/* The model can only show currents the firmware's ADC inputs can carry: the measuring chip's
   amplifier saturates past about +111 A and -253 A, the secondary input past about 123 A
   either way (pack_model.c, codes_for). */
static void warn_range(int32_t mA) {
    double per_primary = (double)volts_per_code() * 1150.0 / AFE_GAIN * (mA < 0 ? 0.962 : 0.961);
    double per_secondary = (double)volts_per_code() * 970.0 / 13.0;
    double hi = per_primary * (AFE_ZERO_CODE - 1), lo = -per_primary * (ADC_MAX - AFE_ZERO_CODE);
    double sec = per_secondary * (SECONDARY_ZERO_CODE - 1);
    if (phys.warned || (mA <= hi && mA >= lo && mA <= sec && mA >= -sec))
        return;
    phys.warned = 1;
    fprintf(stderr,
            "bmssim: a current of %.1f A is beyond what the model can show the firmware "
            "(primary %.0f to %.0f A, secondary %.0f to %.0f A); its readings saturate\n",
            mA / 1000.0, lo / 1000.0, hi / 1000.0, -sec / 1000.0, sec / 1000.0);
}

/* What flows now: what the source wants, if the switch for its direction is closed. */
static int32_t flowing(void) {
    int32_t want = phys.wanted_mA;
    if ((want > 0 && !pack.charge_on) || (want < 0 && !pack.discharge_on))
        return 0;
    return want;
}

/* What the source wants, for the open-circuit voltages ocv[]. */
static int32_t source_wants(const int32_t *ocv) {
    switch (phys.source) {
    case SOURCE_FIXED:
        return phys.asked_mA;
    case SOURCE_CHARGER: {
        int64_t limit = phys.asked_mA, hr26 = (int64_t)HR(26) * 10;
        if (hr26 < limit)
            limit = hr26;
        int64_t sum = 0;
        for (int i = 0; i < SIM_PACK_CELLS; i++)
            sum += ocv[i];
        /* the pack is at cvl when the open-circuit sum plus 16 resistances times I reaches it */
        int64_t cv = (phys.cvl_mV - sum) * 1000000 / ((int64_t)SIM_PACK_CELLS * curve.uohm);
        if (cv < limit)
            limit = cv;
        return limit < 0 ? 0 : (int32_t)limit;
    }
    case SOURCE_DISCHARGER: {
        int64_t limit = phys.asked_mA, hr27 = (int64_t)HR(27) * 10;
        return -(int32_t)(hr27 < limit ? hr27 : limit);
    }
    case SOURCE_STACK:
        return phys.asked_mA;
    }
    return 0;
}

/* Works out the open-circuit voltages, what the source wants and what flows, and puts the
   cell voltages and the current on the ADC if they changed. */
static void recompute(void) {
    int32_t ocv[SIM_PACK_CELLS];
    int32_t ocv_sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        ocv[i] = ocv_of(soc_of_charge(phys.common + phys.offset[i]));
        ocv_sum += ocv[i];
    }
    phys.ocv_sum_mV = ocv_sum;
    phys.wanted_mA = source_wants(ocv);
    int32_t flow = flowing();
    if (flow != pack.current_mA) {
        pack.current_mA = flow;
        put_current();
    }
    int changed = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        int32_t mV = ocv[i] + (int32_t)((int64_t)flow * curve.uohm / 1000000);
        mV = mV < CELL_MV_MIN ? CELL_MV_MIN : mV > CELL_MV_MAX ? CELL_MV_MAX : mV;
        if (pack.cell_mV[i] != (uint16_t)mV) {
            pack.cell_mV[i] = (uint16_t)mV;
            changed = 1;
        }
    }
    if (changed) {
        put_cells();
        afe_model_refresh();
    }
    phys.recompute = 0;
}

/* The next millisecond that is a multiple of PHYS_STEP_MS, kept rather than worked out with a
   64-bit division every millisecond. */
static uint64_t next_step_ms = UINT64_MAX;

static void step_after(uint64_t now_ms) {
    if (next_step_ms == UINT64_MAX || next_step_ms > now_ms + PHYS_STEP_MS || next_step_ms <= now_ms)
        next_step_ms = now_ms - now_ms % PHYS_STEP_MS + PHYS_STEP_MS;
}

/* Whether the next step has anything to work out: charge moving, or an inverter whose current
   follows the battery's limits. A fixed source with nothing flowing changes nothing. */
static int steps_matter(void) {
    return pack.current_mA != 0 || phys.source != SOURCE_FIXED || pack.balance_mask != 0;
}

/* The balanced cells' loss over ms milliseconds. */
static void bleed(uint64_t ms) {
    uint16_t mask = pack.balance_mask;
    if (!mask || !phys.bleed_mA)
        return;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        if (mask & (1u << i))
            phys.offset[i] -= (int64_t)phys.bleed_mA * (int64_t)ms;
}

void pack_tick_ms(uint64_t now_ms) {
    if (!phys.on) {
        if (terminal.dirty)
            terminal_update();
        return;
    }
    step_after(now_ms - 1);
    if (phys.recompute || (now_ms == next_step_ms && steps_matter()) ||
        flowing() != pack.current_mA)
        recompute();
    if (now_ms == next_step_ms)
        next_step_ms += PHYS_STEP_MS;
    phys.common += pack.current_mA; /* this millisecond's charge */
    bleed(1);
    if (terminal.dirty)
        terminal_update();
}

uint64_t pack_quiet_ms(uint64_t now_ms) {
    if (terminal.dirty)
        return 0;
    if (!phys.on)
        return UINT64_MAX;
    if (phys.recompute || flowing() != pack.current_mA)
        return 0;
    if (!steps_matter())
        return UINT64_MAX;
    step_after(now_ms);
    return next_step_ms - now_ms - 1;
}

void pack_skip_ms(uint64_t ms) {
    if (!phys.on)
        return;
    phys.common += (int64_t)pack.current_mA * (int64_t)ms;
    bleed(ms);
}

void sim_pack_set_balance_mA(int32_t mA) { phys.bleed_mA = mA < 0 ? 0 : mA; }

/* A cell's charge does not depend on the curve, so every cell keeps its state of charge and
   only its voltage moves, at the next tick. */
int sim_pack_set_curve(int points, const int32_t soc_ppm[], const int16_t mV[], int32_t uohm) {
    if (points == 0) {
        curve_builtin();
        phys.recompute = 1;
        return 0;
    }
    if (points < 2 || points > SIM_CURVE_POINTS_MAX || uohm <= 0)
        return -1;
    for (int k = 0; k < points; k++) {
        if (soc_ppm[k] < 0 || soc_ppm[k] > MILLIONTH || mV[k] < CELL_MV_MIN || mV[k] > CELL_MV_MAX)
            return -1;
        if (k && (soc_ppm[k] <= soc_ppm[k - 1] || mV[k] <= mV[k - 1]))
            return -1;
    }
    curve.points = points;
    for (int k = 0; k < points; k++) {
        curve.soc[k] = soc_ppm[k];
        curve.mV[k] = mV[k];
    }
    curve.uohm = uohm;
    phys.recompute = 1;
    return 0;
}

void sim_pack_physics(int on) {
    phys.on = on != 0;
    if (!phys.on)
        return;
    /* the cells start where their voltages say, at rest */
    int64_t q[SIM_PACK_CELLS], sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        q[i] = charge_of(soc_of(pack.cell_mV[i]));
        sum += q[i];
    }
    phys.common = sum / SIM_PACK_CELLS;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        phys.offset[i] = q[i] - phys.common;
    phys.source = SOURCE_FIXED;
    phys.asked_mA = pack.current_mA;
    phys.warned = 0;
    recompute();
}

void sim_pack_set_capacity_mAh(uint32_t mAh) {
    int64_t soc = mean_soc(), cell_soc[SIM_PACK_CELLS];
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        cell_soc[i] = soc_of_charge(phys.common + phys.offset[i]) - soc;
    phys.capacity = (int64_t)(mAh ? mAh : 1) * MAS_PER_MAH;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        phys.offset[i] = charge_of(cell_soc[i]);
    set_mean_soc(soc);
    phys.recompute = 1;
}

void sim_pack_set_soc(int32_t hundredths) {
    set_mean_soc((int64_t)hundredths * (MILLIONTH / 10000));
    phys.recompute = 1;
}

/* Spreads the cells so their open-circuit voltages at the present mean state of charge run
   from mV / 2 below to mV / 2 above it, cell 1 lowest and cell 16 highest, and keeps the
   mean. On the plateau a few millivolts are many percent. */
void sim_pack_set_imbalance(int32_t mV) {
    int64_t soc = mean_soc(), sum = 0;
    int32_t mid = ocv_of(soc);
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        int32_t target = mid + (int32_t)((2 * i - (SIM_PACK_CELLS - 1)) * mV /
                                         (2 * (SIM_PACK_CELLS - 1)));
        phys.offset[i] = charge_of(soc_of(target));
        sum += phys.offset[i];
    }
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        phys.offset[i] -= sum / SIM_PACK_CELLS;
    set_mean_soc(soc);
    phys.recompute = 1;
}

void sim_pack_set_charger(int32_t cvl_mV, int32_t limit_mA) {
    phys.source = SOURCE_CHARGER;
    phys.cvl_mV = cvl_mV;
    phys.asked_mA = limit_mA < 0 ? 0 : limit_mA;
    warn_range(phys.asked_mA);
    phys.recompute = 1;
}

void sim_pack_set_discharger(int32_t limit_mA) {
    phys.source = SOURCE_DISCHARGER;
    phys.asked_mA = limit_mA < 0 ? -limit_mA : limit_mA;
    warn_range(-phys.asked_mA);
    phys.recompute = 1;
}

void sim_pack_update(void) {
    if (phys.on)
        recompute();
}

int32_t sim_pack_soc(void) { return (int32_t)(mean_soc() / (MILLIONTH / 10000)); }
uint32_t sim_pack_capacity_mAh(void) { return (uint32_t)(phys.capacity / MAS_PER_MAH); }
int32_t sim_pack_wanted_mA(void) { return phys.on ? phys.wanted_mA : pack.current_mA; }

static int phys_on(void) { return phys.on; }

/* In a stack (stack.c) the current through each pack is the stack's to say: it splits what
   the inverter puts in or takes out between the packs, and passes each pack its share here
   before the pack's millisecond. The pack takes it as from any source, at the millisecond
   boundary and only through a closed switch. */
void pack_stack_current(int32_t mA) {
    if (!phys.on || (phys.source == SOURCE_STACK && phys.asked_mA == mA))
        return;
    phys.source = SOURCE_STACK;
    phys.asked_mA = mA;
    phys.recompute = 1;
}

int32_t pack_ocv_mV(void) { return phys.on ? phys.ocv_sum_mV : 0; }

/* With physics on, set cell voltages are open-circuit voltages at rest: they set each cell's
   charge. */
static void physics_cells(const uint16_t mV[SIM_PACK_CELLS]) {
    if (!phys.on)
        return;
    int64_t q[SIM_PACK_CELLS], sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++) {
        q[i] = charge_of(soc_of(mV[i]));
        sum += q[i];
    }
    phys.common = sum / SIM_PACK_CELLS;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        phys.offset[i] = q[i] - phys.common;
    phys.recompute = 1;
}

/* With physics on, a set current is what a fixed source asks for. */
static void physics_current(int32_t mA) {
    if (!phys.on)
        return;
    phys.source = SOURCE_FIXED;
    phys.asked_mA = mA;
    warn_range(mA);
    phys.recompute = 1;
}
