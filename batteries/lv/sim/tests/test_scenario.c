/* test_scenario.c: the simulator's fast paths, the pack physics, the scenario runner and its
   trace. Built once per firmware version, linked with the firmware. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "helpers.h"
#include "memory.h"
#include "sim.h"
#include "testmain.h"

/* What the firmware measured, as the measurement code keeps it. The link puts each name at
   its at comment address. */
extern volatile uint16_t compensated_cell_voltages[16];
extern volatile float measurement_current;
extern volatile int16_t temperature_readings[5];
extern volatile int g_2000110C[];
extern volatile uint16_t g_200011B2[], g_20001342[];

static uint64_t fnv(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    for (size_t i = 0; i < n; i++) {
        h ^= b[i];
        h *= 1099511628211ull;
    }
    return h;
}
#define FNV0 1469598103934665603ull

static double wall_now(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return (double)t.tv_sec + (double)t.tv_nsec / 1e9;
}

static void set_cells_all(uint16_t mV) {
    uint16_t c[SIM_PACK_CELLS];
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        c[i] = mV;
    sim_pack_set_cells(c);
}

static void set_temps_all(int16_t dC) {
    int16_t t[SIM_PACK_TEMPS];
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        t[i] = dC;
    sim_pack_set_temps(t);
}

/* ---- ADC batching gives the same readings as exact delivery ---- */

/* The pack's inputs over the identity run: rest while the firmware takes its zero, then
   charge, a cell change, discharge, a temperature change and rest again. */
static void identity_inputs(uint64_t ms) {
    switch (ms) {
    case 0:
        set_cells_all(3300);
        set_temps_all(250);
        sim_pack_set_current(0);
        break;
    case 20000:
        sim_pack_set_current(20000);
        break;
    case 25000: {
        uint16_t c[SIM_PACK_CELLS];
        for (int i = 0; i < SIM_PACK_CELLS; i++)
            c[i] = (uint16_t)(3280 + 3 * i);
        sim_pack_set_cells(c);
        break;
    }
    case 35000:
        sim_pack_set_current(-31500);
        break;
    case 40000:
        set_temps_all(312);
        break;
    case 50000:
        sim_pack_set_current(0);
        break;
    }
}

#define IDENTITY_MS 65000
struct reading {
    uint16_t cell[16];
    float current;
    int16_t temp[5];
    uint64_t sums; /* the cell sums and both current rings */
};
static struct reading exact_run[IDENTITY_MS];
static uint64_t exact_ram[IDENTITY_MS / 1000];

static void take(struct reading *r) {
    for (int i = 0; i < 16; i++)
        r->cell[i] = compensated_cell_voltages[i];
    r->current = measurement_current;
    for (int i = 0; i < 5; i++)
        r->temp[i] = temperature_readings[i];
    uint64_t h = fnv(FNV0, (const void *)g_2000110C, 16 * sizeof(int));
    h = fnv(h, (const void *)g_200011B2, 200 * sizeof(uint16_t));
    r->sums = fnv(h, (const void *)g_20001342, 200 * sizeof(uint16_t));
}

static void identity_run(int batched, struct reading *out, uint64_t *ram, int *mismatch_ms) {
    sim_eeprom_open(NULL);
    identity_inputs(0);
    sim_adc_batching(batched);
    sim_boot(SIM_FW_VERSION);
    *mismatch_ms = -1;
    for (uint64_t ms = 0; ms < IDENTITY_MS; ms++) {
        identity_inputs(ms);
        sim_run_ms(1);
        struct reading r;
        memset(&r, 0, sizeof r);
        take(&r);
        if (out)
            out[ms] = r;
        else if (*mismatch_ms < 0 && memcmp(&r, &exact_run[ms], sizeof r) != 0)
            *mismatch_ms = (int)ms;
        if (ms % 1000 == 999) {
            uint64_t h = fnv(FNV0, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
            if (ram)
                ram[ms / 1000] = h;
            else if (*mismatch_ms < 0 && h != exact_ram[ms / 1000])
                *mismatch_ms = (int)ms;
        }
    }
    sim_adc_batching(0);
}

TEST(adc_batching_matches_exact_delivery) {
    int mismatch;
    double t0 = wall_now();
    identity_run(0, exact_run, exact_ram, &mismatch);
    double t1 = wall_now();
    identity_run(1, NULL, NULL, &mismatch);
    double t2 = wall_now();
    printf("     %d s exact in %.2f s, batched in %.2f s; first difference at %d ms (-1: none)\n",
           IDENTITY_MS / 1000, t1 - t0, t2 - t1, mismatch);
    CHECK_EQ(mismatch, -1);
    /* the run did measure something: the charge and discharge readings */
    CHECK(exact_run[30000].current > 19000 && exact_run[30000].current < 21000);
    CHECK(exact_run[45000].current < -30000 && exact_run[45000].current > -33000);
    CHECK_EQ(exact_run[60000].cell[15], 3280 + 45);
}

/* ---- quiet millisecond skipping changes nothing the firmware can see ---- */

static uint16_t modbus_crc(const uint8_t *p, size_t n) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1) ? (uint16_t)((crc >> 1) ^ 0xA001) : (uint16_t)(crc >> 1);
    }
    return crc;
}

static void request(uint8_t *out, uint8_t addr, uint8_t fn, uint16_t a, uint16_t b) {
    out[0] = addr;
    out[1] = fn;
    out[2] = (uint8_t)(a >> 8);
    out[3] = (uint8_t)a;
    out[4] = (uint8_t)(b >> 8);
    out[5] = (uint8_t)b;
    uint16_t crc = modbus_crc(out, 6);
    out[6] = (uint8_t)crc;
    out[7] = (uint8_t)(crc >> 8);
}

#define SKIP_CHUNKS 400 /* of 240 ms: 96 s */
struct skip_record {
    uint64_t ram[SKIP_CHUNKS], bytes, systicks, passes[5];
};

/* A polled run in 240 ms steps: FC3 every step, an FC4 every 41st, a charge from 30 s. */
static void skip_run(int skip, struct skip_record *r) {
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_adc_batching(1);
    sim_quiet_skipping(skip);
    sim_boot(SIM_FW_VERSION);
    uint8_t fc3[8], fc4[8], reply[512];
    uint64_t start_us[512];
    request(fc3, 1, 3, 0, 28);
    request(fc4, 1, 4, 21, 19);
    r->bytes = FNV0;
    for (int i = 0; i < SKIP_CHUNKS; i++) {
        if (i == 125)
            sim_pack_set_current(25000);
        if (i > 60)
            sim_inverter_send(i % 41 ? fc3 : fc4, 8);
        sim_run_ms(240);
        size_t n = sim_usart_recv(3, reply, sizeof reply, start_us);
        r->bytes = fnv(r->bytes, reply, n);
        r->bytes = fnv(r->bytes, start_us, n * sizeof start_us[0]);
        r->ram[i] = fnv(FNV0, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
    }
    r->systicks = sim_stats()->systicks;
    for (int t = 0; t < 5; t++)
        r->passes[t] = sim_stats()->task_passes[t];
    sim_quiet_skipping(0);
    sim_adc_batching(0);
}

static struct skip_record plain, skipped;

TEST(quiet_skipping_matches_one_ms_at_a_time) {
    double t0 = wall_now();
    skip_run(0, &plain);
    double t1 = wall_now();
    skip_run(1, &skipped);
    double t2 = wall_now();
    int first = -1;
    for (int i = 0; i < SKIP_CHUNKS && first < 0; i++)
        if (plain.ram[i] != skipped.ram[i])
            first = i;
    printf("     %d s polled: %.2f s one ms at a time, %.2f s skipping; first RAM difference at "
           "step %d (-1: none)\n",
           SKIP_CHUNKS * 240 / 1000, t1 - t0, t2 - t1, first);
    CHECK_EQ(first, -1);
    CHECK(plain.bytes == skipped.bytes);
    CHECK_EQ(plain.systicks, skipped.systicks);
    for (int t = 0; t < 5; t++)
        CHECK_EQ(plain.passes[t], skipped.passes[t]);
}
