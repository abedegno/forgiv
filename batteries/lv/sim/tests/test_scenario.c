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

/* ---- the scenario runner ---- */

#include "scenario.h"

/* A run's rows, one a battery second from 0, and its trace text if asked for. */
struct run {
    struct trace_row *rows;
    size_t n, cap;
    char *text;
    size_t text_len;
    struct scenario_result result;
    double wall_s;
};

static void keep_row(const struct trace_row *row, void *user) {
    struct run *r = user;
    if (r->n == r->cap) {
        r->cap = r->cap ? 2 * r->cap : 4096;
        r->rows = realloc(r->rows, r->cap * sizeof r->rows[0]);
        if (!r->rows) {
            perror("realloc");
            exit(2);
        }
    }
    r->rows[r->n++] = *row;
}

/* Plays a scenario file (or, with text, the text itself) from a blank EEPROM. */
static void play(const char *path, const char *text, int exact, uint64_t start_ms, int want_text,
                 struct run *out) {
    struct scenario s;
    char err[256];
    memset(out, 0, sizeof *out);
    if (text ? scenario_parse(text, "inline", &s, err, sizeof err)
             : scenario_load(path, &s, err, sizeof err)) {
        fprintf(stderr, "%s\n", err);
        exit(2);
    }
    FILE *f = want_text ? open_memstream(&out->text, &out->text_len) : NULL;
    struct scenario_options o = {SIM_FW_VERSION, start_ms, exact, f, keep_row, out};
    sim_eeprom_open(NULL);
    double t0 = wall_now();
    scenario_run(&s, &o, &out->result);
    out->wall_s = wall_now() - t0;
    if (f)
        fclose(f);
    scenario_free(&s);
}

static void forget(struct run *r) {
    free(r->rows);
    free(r->text);
    memset(r, 0, sizeof *r);
}

/* The row at a battery second; aborts if the rows are not one a second from 0. */
static const struct trace_row *at(const struct run *r, uint64_t s) {
    if (s >= r->n || r->rows[s].time_s != s) {
        fprintf(stderr, "no row for %llu s\n", (unsigned long long)s);
        abort();
    }
    return &r->rows[s];
}

/* SHA-256 (FIPS 180-4), for comparing traces. */
static void sha256(const void *data, size_t len, uint8_t out[32]) {
    static const uint32_t k[64] = {
        0x428a2f98, 0x71374491, 0xb5c0fbcf, 0xe9b5dba5, 0x3956c25b, 0x59f111f1, 0x923f82a4,
        0xab1c5ed5, 0xd807aa98, 0x12835b01, 0x243185be, 0x550c7dc3, 0x72be5d74, 0x80deb1fe,
        0x9bdc06a7, 0xc19bf174, 0xe49b69c1, 0xefbe4786, 0x0fc19dc6, 0x240ca1cc, 0x2de92c6f,
        0x4a7484aa, 0x5cb0a9dc, 0x76f988da, 0x983e5152, 0xa831c66d, 0xb00327c8, 0xbf597fc7,
        0xc6e00bf3, 0xd5a79147, 0x06ca6351, 0x14292967, 0x27b70a85, 0x2e1b2138, 0x4d2c6dfc,
        0x53380d13, 0x650a7354, 0x766a0abb, 0x81c2c92e, 0x92722c85, 0xa2bfe8a1, 0xa81a664b,
        0xc24b8b70, 0xc76c51a3, 0xd192e819, 0xd6990624, 0xf40e3585, 0x106aa070, 0x19a4c116,
        0x1e376c08, 0x2748774c, 0x34b0bcb5, 0x391c0cb3, 0x4ed8aa4a, 0x5b9cca4f, 0x682e6ff3,
        0x748f82ee, 0x78a5636f, 0x84c87814, 0x8cc70208, 0x90befffa, 0xa4506ceb, 0xbef9a3f7,
        0xc67178f2};
    uint32_t h[8] = {0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
                     0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19};
    const uint8_t *p = data;
    uint64_t bits = (uint64_t)len * 8;
    size_t total = (len + 9 + 63) / 64 * 64;
    for (size_t off = 0; off < total; off += 64) {
        uint8_t blk[64];
        for (int i = 0; i < 64; i++) {
            size_t at_ = off + (size_t)i;
            blk[i] = at_ < len ? p[at_] : at_ == len ? 0x80 : 0;
        }
        if (off + 64 == total)
            for (int i = 0; i < 8; i++)
                blk[56 + i] = (uint8_t)(bits >> (56 - 8 * i));
        uint32_t w[64];
        for (int i = 0; i < 16; i++)
            w[i] = (uint32_t)blk[4 * i] << 24 | (uint32_t)blk[4 * i + 1] << 16 |
                   (uint32_t)blk[4 * i + 2] << 8 | blk[4 * i + 3];
#define ROR(x, n) ((x) >> (n) | (x) << (32 - (n)))
        for (int i = 16; i < 64; i++) {
            uint32_t s0 = ROR(w[i - 15], 7) ^ ROR(w[i - 15], 18) ^ (w[i - 15] >> 3);
            uint32_t s1 = ROR(w[i - 2], 17) ^ ROR(w[i - 2], 19) ^ (w[i - 2] >> 10);
            w[i] = w[i - 16] + s0 + w[i - 7] + s1;
        }
        uint32_t a = h[0], b = h[1], c = h[2], d = h[3], e = h[4], f = h[5], g = h[6], hh = h[7];
        for (int i = 0; i < 64; i++) {
            uint32_t t1 = hh + (ROR(e, 6) ^ ROR(e, 11) ^ ROR(e, 25)) + ((e & f) ^ (~e & g)) + k[i] + w[i];
            uint32_t t2 = (ROR(a, 2) ^ ROR(a, 13) ^ ROR(a, 22)) + ((a & b) ^ (a & c) ^ (b & c));
            hh = g;
            g = f;
            f = e;
            e = d + t1;
            d = c;
            c = b;
            b = a;
            a = t1 + t2;
        }
#undef ROR
        h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e; h[5] += f; h[6] += g; h[7] += hh;
    }
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 4; j++)
            out[4 * i + j] = (uint8_t)(h[i] >> (24 - 8 * j));
}

static void hex(const uint8_t *d, char *out) {
    for (int i = 0; i < 32; i++)
        sprintf(out + 2 * i, "%02x", d[i]);
}

TEST(sha256_known_answer) {
    uint8_t d[32];
    char s[65];
    sha256("abc", 3, d);
    hex(d, s);
    CHECK(strcmp(s, "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad") == 0);
}

TEST(scenario_lines_are_checked) {
    struct scenario s;
    char err[256];
    CHECK_EQ(scenario_parse("0 soc 20\n5x stop\n", "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "t:2:") != NULL);
    CHECK_EQ(scenario_parse("0 cells 3300 3300\n", "t", &s, err, sizeof err), -1);
    CHECK_EQ(scenario_parse("0 frobnicate\n", "t", &s, err, sizeof err), -1);
    CHECK_EQ(scenario_parse("# only a comment\n", "t", &s, err, sizeof err), -1);
    CHECK_EQ(scenario_parse("2h stop\n0 poll gen3 # polled\n90m current -12.5\n", "t", &s, err,
                            sizeof err), 0);
    CHECK_EQ(s.count, 3);
    CHECK_EQ(s.end_ms, 7200000);
    CHECK_EQ(s.lines[1].at_ms, 5400000);
    CHECK(s.lines[1].arg[0] == -12.5);
    scenario_free(&s);
}

/* Every numeric argument is checked against its range, every number must be plain decimal,
   and each command takes its own number of arguments. Each bad line is refused with the file,
   the line and what is wrong; the expected words are in the second column. */
TEST(scenario_values_are_range_checked) {
    static const struct {
        const char *text, *says;
    } bad[] = {
        {"0 cells 99\n", "cells"},
        {"0 cells 6600\n", "cells"},
        {"0 cells 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 3300 "
         "7000\n", "cells"},
        {"0 capacity 0\n", "capacity"},
        {"0 capacity -5\n", "capacity"},
        {"0 capacity 2001\n", "capacity"},
        {"0 soc -1\n", "soc"},
        {"0 soc 100.5\n", "soc"},
        {"0 current 2147484\n", "current"},
        {"0 current -2147484\n", "current"},
        {"0 temp -41\n", "temp"},
        {"0 temp 136\n", "temp"},
        {"0 balance -1\n", "balance"},
        {"0 balance 10001\n", "balance"},
        {"0 imbalance 1001\n", "imbalance"},
        {"0 imbalance -1001\n", "imbalance"},
        {"0 inverter cvl 0 ccl 50\n", "cvl"},
        {"0 inverter cvl 121 ccl 50\n", "cvl"},
        {"0 inverter cvl 56.8 ccl -1\n", "ccl"},
        {"0 inverter cvl 56.8 ccl 2147484\n", "ccl"},
        {"0 inverter discharge -1\n", "discharge"},
        {"0 inverter discharge 2147484\n", "discharge"},
        /* trailing junk and forms strtod would take */
        {"0 soc 20x\n", "number"},
        {"0 soc 0x10\n", "number"},
        {"0 soc 1e1\n", "number"},
        {"0 soc nan\n", "number"},
        {"0 soc inf\n", "number"},
        {"0 soc .\n", "number"},
        {"0 soc +-1\n", "number"},
        {"0x10s stop\n", "time"},
        {"1e3ms stop\n", "time"},
        {"-1s stop\n", "time"},
        {"5sx stop\n", "time"},
        {"5 stop\n", "time"},
        {"inf stop\n", "time"},
        {"+5s stop\n", "time"},
        {"3651d stop\n", "time"},
        /* argument counts */
        {"0 soc\n", "soc takes 1"},
        {"0 soc 20 30\n", "soc takes 1"},
        {"0 capacity 160 170\n", "capacity takes 1"},
        {"0 cells 3300 3300\n", "cells takes 1 or 16"},
        {"0 stop now\n", "stop takes no"},
        {"0 poll\n", "poll takes"},
        {"0 poll gen4\n", "poll takes"},
        {"0 poll gen3 now\n", "poll takes"},
        {"0 inverter cvl 56.8\n", "inverter"},
        {"0 inverter discharge\n", "inverter"},
        {"0 inverter off now\n", "inverter"},
        {"0 requests\n", "requests takes"},
        {"0 requests a b\n", "requests takes"},
        {"0 temp 20 20\n", "temp takes 1 or 5"},
        {"0 temp 20 20 20 20 20 20\n", "temp takes 1 or 5"},
        {"0 temp 20 20 20 20 136\n", "temp"},
    };
    struct scenario s;
    char err[512];
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) {
        err[0] = '\0';
        int r = scenario_parse(bad[i].text, "t", &s, err, sizeof err);
        if (r != -1 || strncmp(err, "t:1: ", 5) != 0 || !strstr(err, bad[i].says))
            printf("     line \"%.*s\": %s\n", (int)strcspn(bad[i].text, "\n"), bad[i].text,
                   r == -1 ? err : "accepted");
        CHECK_EQ(r, -1);
        CHECK(strncmp(err, "t:1: ", 5) == 0);
        CHECK(strstr(err, bad[i].says) != NULL);
        if (r == 0)
            scenario_free(&s);
    }
    /* the ends of each range are allowed */
    static const char *const good[] = {
        "0 cells 100\n", "0 cells 6500\n", "0 capacity 0.001\n", "0 capacity 2000\n",
        "0 soc 0\n", "0 soc 100\n", "0 current -2147483\n", "0 current 2147483\n",
        "0 temp -40\n", "0 temp 135\n", "0 balance 0\n", "0 balance 10000\n",
        "0 imbalance -1000\n", "0 imbalance 1000\n", "0 inverter cvl 120 ccl 0\n",
        "0 inverter discharge 0\n", "3650d stop\n", "1.5s stop\n", "5s soc 20\n",
        "0 soc +20.5\n", "0 current -.5\n", "0 temp -40 0 20 50 135\n",
    };
    for (size_t i = 0; i < sizeof good / sizeof good[0]; i++) {
        int r = scenario_parse(good[i], "t", &s, err, sizeof err);
        if (r)
            printf("     line \"%.*s\": %s\n", (int)strcspn(good[i], "\n"), good[i], err);
        CHECK_EQ(r, 0);
        if (!r)
            scenario_free(&s);
    }
}

/* 50 A for an hour is 50 Ah, 31.25 % of 160 Ah. The current is asked for from the start but
   flows only once the firmware closes its charge switch (PB3), about 15 s in, as the model
   carries charge current only while that switch is closed. */
TEST(cells_follow_charge) {
    struct run r;
    play(NULL, "0 capacity 160\n0 soc 20\n0 current 50\n1h stop\n", 0, 0, 0, &r);
    uint64_t closed = 0;
    for (uint64_t s = 0; s <= 3600 && !closed; s++)
        if (at(&r, s)->charge_on)
            closed = s;
    for (uint64_t s = 0; s < closed; s++)
        CHECK_EQ(at(&r, s)->model_current_mA, 0);
    CHECK_EQ(at(&r, closed + 1)->model_current_mA, 50000);
    int rise = at(&r, 3600)->model_soc - at(&r, 0)->model_soc;
    printf("     charge switch closed at %llu s; model SoC rose %d.%02d %% in the hour\n",
           (unsigned long long)closed, rise / 100, rise % 100);
    CHECK_RANGE(closed, 10, 30);
    CHECK_RANGE(rise, 3125 - 50, 3125 + 50);
    forget(&r);
}

/* The firmware balances a cell 50 mV or more above the lowest while its current reading is
   small (afe_update_balancing), and the model bleeds the cells it picks. With balance.scn's strong
   bleed only the high cell 16 falls, until it is under 50 mV above the rest, where the
   firmware stops. */
TEST(balancing_closes_the_spread) {
    struct run r;
    play("tests/scenarios/balance.scn", NULL, 0, 0, 0, &r);
    uint16_t seen = 0;
    for (size_t i = 0; i < r.n; i++)
        seen |= r.rows[i].balance_mask;
    const struct trace_row *end = at(&r, 3600);
    printf("     cells balanced 0x%04X; spread %u mV at the start, %u mV after an hour\n", seen,
           at(&r, 0)->model_cell_max_mV - at(&r, 0)->model_cell_min_mV,
           end->model_cell_max_mV - end->model_cell_min_mV);
    CHECK_EQ(seen, 0x8000);
    CHECK_EQ(end->model_cell_min_mV, 3400);
    CHECK_RANGE(end->model_cell_max_mV, 3446, 3450);
    CHECK_EQ(end->balance_mask, 0);
    forget(&r);
}

/* charge_to_full.scn, played once and kept for the tests that read it. */
static struct run full;
static const struct run *charge_to_full(void) {
    if (!full.n)
        play("tests/scenarios/charge_to_full.scn", NULL, 0, 0, 1, &full);
    return &full;
}

/* The firmware's display stretch of its own state of charge into HR21
   (register_protocol.c:1905-1934, the same in 3020 and 3022), by the mode bits g_200000F8
   holds. */
extern volatile uint16_t g_200000F8;
static int display_stretch(int soc) {
    unsigned mode = g_200000F8;
    if (mode & 1)
        return soc > 9 ? (soc >= 96 ? 100 : 4 + ((soc - 9) * 283 >> 8))
                       : soc == 0 ? 0 : 4 - ((9 - soc) * 114 >> 8);
    if (mode & 2)
        return soc > 15 ? (soc >= 95 ? 100 : 4 + ((soc - 15) * 307 >> 8))
                        : soc == 0 ? 0 : 4 - ((15 - soc) * 68 >> 8);
    if (mode & 4)
        return soc > 4 ? (soc >= 97 ? 100 : 4 + ((soc - 4) * 264 >> 8))
                       : soc == 0 ? 0 : 4 - ((4 - soc) * 299 >> 8);
    return soc;
}

/* The firmware counts charge as the model does: its remaining over calibrated capacity (block
   2) stays within a point of the model's state of charge until it latches full, and then reads
   100 %. HR21 is not that count: register_protocol.c:1905-1934 stretches it for display (with
   mode bit 1, which the defaults set, 15 % shows as 4 % and 95 % as 100 %) and :1939-1969 moves
   HR21 towards that one point at a time, at most once every 1200 to 6000 passes. So HR21 lags
   and leads the model by design (it starts at 19 for the 28 % the firmware believes, and shows
   100 % from 95 %); I compare it with the stretch of the model's state of charge. */
TEST(firmware_soc_tracks_model) {
    const struct run *r = charge_to_full();
    printf("     hour  model  block2  HR21  stretch(model)\n");
    for (uint64_t h = 1; h <= 5; h++) {
        const struct trace_row *row = at(r, h * 3600);
        int model = row->model_soc, latched = row->block2_remaining >= row->block2_calibrated;
        int count = (int)((uint64_t)row->block2_remaining * 10000 / row->block2_calibrated);
        int stretched = display_stretch(model / 100);
        printf("     %4llu  %3d.%02d  %3d.%02d  %4u  %3d\n", (unsigned long long)h, model / 100,
               model % 100, count / 100, count % 100, row->hr[21], stretched);
        if (latched)
            CHECK_EQ(row->block2_soc, 100);
        else
            CHECK_RANGE(count - model, -100, 100);
        CHECK_RANGE((int)row->hr[21] - stretched, -3, 3);
    }
}

/* What the firmware does at the top of a charge, as rows of the trace: when it starts to cut
   HR26, when HR26 reaches 0, when its count latches full, and whether HR20 bit 2 sets or a
   switch opens. HR20 bit 2 is also set for the first seconds after a boot, so only what
   happens after that start-up bit has cleared counts. Times of 0 mean never. */
struct top {
    uint64_t closed, taper, hr26_zero, latched, bit2, opened, over_3700;
    uint16_t taper_mV, zero_mV, latched_mV, bit2_mV, opened_mV, max_mV;
};

static struct top top_of(const struct run *r) {
    struct top t;
    memset(&t, 0, sizeof t);
    uint64_t s = 0;
    while (s < r->n && !r->rows[s].charge_on)
        s++;
    t.closed = s;
    uint16_t first_hr26 = s < r->n ? r->rows[s].hr[26] : 0;
    uint64_t startup_bit_gone = s;
    while (startup_bit_gone < r->n && (r->rows[startup_bit_gone].hr[20] & 4))
        startup_bit_gone++;
    for (; s < r->n; s++) {
        const struct trace_row *row = &r->rows[s];
        uint16_t mV = row->model_cell_max_mV;
        if (mV > t.max_mV)
            t.max_mV = mV;
        if (!t.taper && row->hr[26] < first_hr26) {
            t.taper = s;
            t.taper_mV = mV;
        }
        if (!t.hr26_zero && t.taper && row->hr[26] == 0) {
            t.hr26_zero = s;
            t.zero_mV = mV;
        }
        if (!t.latched && row->block2_calibrated &&
            row->block2_remaining >= row->block2_calibrated) {
            t.latched = s;
            t.latched_mV = mV;
        }
        if (!t.bit2 && s > startup_bit_gone && (row->hr[20] & 4)) {
            t.bit2 = s;
            t.bit2_mV = mV;
        }
        if (!t.opened && !row->charge_on) {
            t.opened = s;
            t.opened_mV = mV;
        }
        if (!t.over_3700 && mV > 3700)
            t.over_3700 = s;
    }
    return t;
}

/* Three pinned values, each a time in s or a voltage in mV, to within 3 either way. */
#define PIN(a, a0, b, b0, c, c0) do { CHECK_RANGE(a, (a0) - 3, (a0) + 3); \
    CHECK_RANGE(b, (b0) - 3, (b0) + 3); CHECK_RANGE(c, (c0) - 3, (c0) + 3); } while (0)

static void print_top(const char *name, const struct top *t) {
    printf("     %s: switches closed at %llu s; HR26 cut from %llu s (top cell %u mV), 0 from "
           "%llu s (%u mV); count full from %llu s (%u mV); HR20 bit 2 from %llu s (%u mV); "
           "charge switch open from %llu s (%u mV); top cell at most %u mV, over 3700 mV from "
           "%llu s (0: never)\n",
           name, (unsigned long long)t->closed, (unsigned long long)t->taper, t->taper_mV,
           (unsigned long long)t->hr26_zero, t->zero_mV, (unsigned long long)t->latched,
           t->latched_mV, (unsigned long long)t->bit2, t->bit2_mV, (unsigned long long)t->opened,
           t->opened_mV, t->max_mV, (unsigned long long)t->over_3700);
}

/* The brief's check: before any cell passes 3700 mV, HR20 bit 2 is set or the charge switch
   opens. With an inverter that follows HR26, the battery stops the charge by cutting HR26 in
   steps to 0 (measurement_protection.c's limit steps) as its top cell nears 3.65 V; no cell
   reaches 3700 mV, HR20 bit 2 stays clear and the switches stay closed. */
TEST(battery_stops_charge_at_the_top) {
    struct top t = top_of(charge_to_full());
    print_top("charge_to_full", &t);
    if (t.over_3700)
        CHECK((t.bit2 && t.bit2 < t.over_3700) || (t.opened && t.opened < t.over_3700));
    CHECK(t.taper && t.hr26_zero && t.taper < t.hr26_zero);
    CHECK(t.latched && t.latched <= t.hr26_zero);
    CHECK_EQ(t.over_3700, 0);
    CHECK_RANGE(t.zero_mV, 3600, 3700);
    /* the run is deterministic and the same in 3020 and 3022; the times and voltages as
       measured (balancing at 50 mA on), to within 3 s and 3 mV */
    PIN(t.closed, 15, t.taper, 9310, t.taper_mV, 3534);
    PIN(t.hr26_zero, 11029, t.zero_mV, 3654, t.latched, 10277);
    CHECK_RANGE(t.latched_mV, 3627 - 3, 3627 + 3);
    CHECK_EQ(t.bit2, 0);
    CHECK_EQ(t.opened, 0);
    CHECK_RANGE(t.max_mV, 3657 - 3, 3657 + 3);
}

/* With a charger that ignores HR26, only the switches can stop the charge. The firmware sets
   HR20 bit 2 first, then opens both switches; the top cell passes 3700 mV under the 20 A
   (20 mV of it the cells' resistance) a few seconds before they open. */
TEST(battery_protects_itself_from_a_charger_that_ignores_its_limits) {
    struct run r;
    play("tests/scenarios/overcharge.scn", NULL, 0, 0, 0, &r);
    struct top t = top_of(&r);
    print_top("overcharge", &t);
    CHECK(t.bit2 && (!t.over_3700 || t.bit2 < t.over_3700));
    CHECK(t.opened && t.opened > t.bit2);
    CHECK_RANGE(t.opened_mV, 3650, 3720);
    CHECK(t.max_mV <= 3720);
    /* as measured, the same in 3020 and 3022, to within 3 s and 3 mV */
    PIN(t.closed, 15, t.taper, 1297, t.taper_mV, 3469);
    PIN(t.hr26_zero, 2346, t.zero_mV, 3651, t.latched, 2344);
    PIN(t.bit2, 2401, t.bit2_mV, 3661, t.opened, 2657);
    CHECK_RANGE(t.opened_mV, 3685 - 3, 3685 + 3);
    CHECK_RANGE(t.over_3700, 2633 - 3, 2633 + 3);
    CHECK_RANGE(t.max_mV, 3705 - 3, 3705 + 3);
    for (uint64_t s = t.opened + 1; s < r.n; s++)
        if (r.rows[s].model_current_mA != 0) {
            CHECK_EQ(r.rows[s].model_current_mA, 0);
            break;
        }
    forget(&r);
}

/* "temp" with five values sets each sensor to its own, in the firmware's order. */
TEST(temp_sets_each_sensor) {
    struct run r;
    play(NULL, "0 temp 10 20 30 40 50\n10s stop\n", 0, 0, 0, &r);
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        CHECK_RANGE(fw_temp_dC(i), 100 * (i + 1) - 2, 100 * (i + 1) + 2);
    forget(&r);
}

/* PB3 is the charge switch and PC8 or PD2 the discharge switch (host/pack_model.c says why).
   At 56 C the firmware's charge over-temperature protection (above 55.0 C in the table it loads
   with no EEPROM limit bank) trips at rest, on the noise of its current reading about 0, and
   holds PB3 open; it sets HR20 bit 5. The discharge path closes as usual. So a 20 A charge never
   flows, and a 20 A discharge does; its current clears the protection (control_tasks.c:375-387,
   below -3 A), and PB3 closes too. With the two switches the other way round the charge would
   have flowed. */
TEST(charge_over_temperature_opens_only_the_charge_switch) {
    struct run r;
    play(NULL, "0 temp 56\n0 soc 50\n0 current 20\n2m current -20\n3m stop\n", 0, 0, 0, &r);
    uint64_t closed = 0;
    for (uint64_t s = 0; s < 120 && !closed; s++)
        if (at(&r, s)->discharge_on)
            closed = s;
    printf("     discharge switch closed at %llu s, HR20 %u at 60 s\n", (unsigned long long)closed,
           at(&r, 60)->hr[20]);
    CHECK_RANGE(closed, 10, 30);
    for (uint64_t s = 0; s < 120; s++) {
        CHECK_EQ(at(&r, s)->charge_on, 0);
        CHECK_EQ(at(&r, s)->model_current_mA, 0);
    }
    for (uint64_t s = closed; s < 120; s++)
        CHECK_EQ(at(&r, s)->discharge_on, 1);
    CHECK(at(&r, 60)->hr[20] & 0x20);
    CHECK_EQ(at(&r, 125)->model_current_mA, -20000);
    CHECK_EQ(at(&r, 179)->model_current_mA, -20000);
    CHECK_EQ(at(&r, 179)->charge_on, 1);
    CHECK_EQ(at(&r, 179)->hr[20] & 0x20, 0);
    forget(&r);
}

/* Same scenario, same result: the trace of a second run is the same to the byte. */
TEST(same_scenario_same_trace) {
    const struct run *first = charge_to_full();
    struct run second;
    play("tests/scenarios/charge_to_full.scn", NULL, 0, 0, 1, &second);
    uint8_t a[32], b[32];
    char ha[65], hb[65];
    sha256(first->text, first->text_len, a);
    sha256(second.text, second.text_len, b);
    hex(a, ha);
    hex(b, hb);
    printf("     %zu bytes of trace, SHA-256 %s and %s\n", first->text_len, ha, hb);
    CHECK_EQ(first->text_len, second.text_len);
    CHECK(strcmp(ha, hb) == 0);
    printf("     5 h of battery time in %.1f s (%.0f times real time)\n", second.wall_s,
           18000.0 / second.wall_s);
    forget(&second);
}

/* The fast paths change nothing in the trace: a scenario with a charge, an inverter's
   discharge (at its 40 A, under HR27's 70 A) and an inverter's charge, played exactly and
   fast. */
TEST(fast_paths_give_the_same_trace) {
    static const char *text = "0 soc 50\n0 poll gen3\n20s current 30\n90s inverter discharge 40\n"
                              "150s inverter cvl 54 ccl 60\n200s stop\n";
    struct run exact, fast;
    play(NULL, text, 1, 0, 0, &exact);
    play(NULL, text, 0, 0, 0, &fast);
    CHECK_EQ(exact.n, fast.n);
    int first = -1;
    for (size_t i = 0; i < exact.n && i < fast.n && first < 0; i++)
        if (memcmp(&exact.rows[i], &fast.rows[i], sizeof exact.rows[i]) != 0)
            first = (int)i;
    printf("     200 s exactly in %.2f s, fast in %.2f s; first different row %d (-1: none)\n",
           exact.wall_s, fast.wall_s, first);
    CHECK_EQ(first, -1);
    CHECK_EQ(at(&fast, 60)->model_current_mA, 30000);
    CHECK_EQ(at(&fast, 120)->model_current_mA, -40000);
    CHECK(at(&fast, 180)->model_current_mA > 0);
    CHECK_EQ(fast.result.resets, 0);
    forget(&exact);
    forget(&fast);
}

/* The same while the firmware balances: balance.scn's pack for 240 s, played exactly and
   fast. The firmware turns cell 16's balancing on at 47 s and then on and off about every 25 s,
   so the run holds four on and off cycles with the bleed draining in skipped stretches. */
TEST(fast_paths_give_the_same_trace_while_balancing) {
    static const char *text =
        "0 capacity 10\n"
        "0 cells 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3400 3500\n"
        "0 balance 2000\n0 poll gen3\n240s stop\n";
    struct run exact, fast;
    play(NULL, text, 1, 0, 0, &exact);
    play(NULL, text, 0, 0, 0, &fast);
    CHECK_EQ(exact.n, fast.n);
    int first = -1, switches = 0;
    for (size_t i = 0; i < exact.n && i < fast.n; i++) {
        if (first < 0 && memcmp(&exact.rows[i], &fast.rows[i], sizeof exact.rows[i]) != 0)
            first = (int)i;
        if (i && (exact.rows[i].balance_mask != 0) != (exact.rows[i - 1].balance_mask != 0))
            switches++;
    }
    printf("     240 s balancing exactly in %.2f s, fast in %.2f s; balancing switched on or off "
           "%d times; first different row %d (-1: none)\n",
           exact.wall_s, fast.wall_s, switches, first);
    CHECK_EQ(first, -1);
    CHECK(switches >= 4);
    CHECK(at(&exact, 240)->model_cell_max_mV < 3500);
    forget(&exact);
    forget(&fast);
}

/* Battery time is 64-bit; nothing in the simulator counts milliseconds in 32 bits. A run that
   starts 90 s before 2^32 ms and goes on 3 minutes past it keeps one row a second and its
   replies. */
TEST(runs_across_the_32_bit_millisecond_wrap) {
    struct run r;
    play(NULL, "0 poll gen3\n20s current 10\n270s stop\n", 0, (1ull << 32) - 90000, 0, &r);
    CHECK_EQ(r.n, 271);
    for (size_t i = 0; i < r.n; i++)
        if (r.rows[i].time_s != i) {
            CHECK_EQ(r.rows[i].time_s, i);
            break;
        }
    printf("     %llu requests, %llu replies, %llu timeouts (the battery answers from about 14 "
           "s)\n",
           (unsigned long long)r.result.requests, (unsigned long long)r.result.replies,
           (unsigned long long)r.result.timeouts);
    CHECK(r.result.timeouts <= 30);
    CHECK(r.result.replies > 1000);
    CHECK_EQ(at(&r, 269)->model_current_mA, 10000);
    CHECK_EQ(r.result.resets, 0);
    forget(&r);
}

/* ---- requests from a file, and the replies log ---- */

#include <unistd.h>

#define BYTE_US_SCN (10000000.0 / 9600.0) /* 1041.67 us */

static char req_dir[64];

static void req_dir_make(void) {
    snprintf(req_dir, sizeof req_dir, "/tmp/bmssim-requests-XXXXXX");
    if (!mkdtemp(req_dir)) {
        perror("mkdtemp");
        exit(2);
    }
}

/* Writes text to name in req_dir and returns the path (a static buffer per slot). */
static const char *req_file(int slot, const char *name, const char *text) {
    static char path[8][128];
    snprintf(path[slot], sizeof path[slot], "%s/%s", req_dir, name);
    FILE *f = fopen(path[slot], "w");
    if (!f) {
        perror(path[slot]);
        exit(2);
    }
    fputs(text, f);
    fclose(f);
    return path[slot];
}

static void req_dir_remove(void) {
    static const char *names[] = {"ok.req", "hex.req", "back.req", "odd.req", "replay.req"};
    char path[160];
    for (size_t i = 0; i < sizeof names / sizeof names[0]; i++) {
        snprintf(path, sizeof path, "%s/%s", req_dir, names[i]);
        unlink(path);
    }
    rmdir(req_dir);
}

/* A requests file has one request a line, "<ms> <hex>", the time from the start of the run and
   in order; the scenario line that names it is checked when the file is read. */
TEST(requests_lines_are_checked) {
    req_dir_make();
    const char *ok = req_file(0, "ok.req", "# FC3 HR0 to HR27\n20000 01030000001C4403\n"
                                           "\n20240 01 03 00 00 00 1C 44 03\n");
    const char *bad_hex = req_file(1, "hex.req", "20000 0103zz00001C4403\n");
    const char *back = req_file(2, "back.req", "20240 01030000001C4403\n20000 01030000001C4403\n");
    const char *odd = req_file(3, "odd.req", "20000 01030000001C440\n");
    struct scenario s;
    char err[512], text[512];

    snprintf(text, sizeof text, "0 requests %s\n", ok);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), 0);
    CHECK_EQ(s.count, 1);
    CHECK_EQ(s.lines[0].cmd, CMD_REQUESTS);
    CHECK_EQ(s.lines[0].requests.count, 2);
    CHECK_EQ(s.lines[0].requests.at_ms[1], 20240);
    CHECK_EQ(s.lines[0].requests.len[1], 8);
    CHECK_EQ(s.lines[0].requests.bytes[1][5], 0x1C);
    /* without a stop the run goes on 1 s past the last request, for its reply */
    CHECK_EQ(s.end_ms, 21240);
    scenario_free(&s);

    snprintf(text, sizeof text, "0 requests %s/none.req\n", req_dir);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "t:1:") != NULL);
    snprintf(text, sizeof text, "0 requests %s\n", bad_hex);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    snprintf(text, sizeof text, "0 requests %s\n", back);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    snprintf(text, sizeof text, "0 requests %s\n", odd);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    /* a request due before its line */
    snprintf(text, sizeof text, "30s requests %s\n", ok);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    /* two masters on one port */
    snprintf(text, sizeof text, "0 requests %s\n10s poll gen3\n", ok);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "poll gen3") != NULL);
    snprintf(text, sizeof text, "0 poll gen3\n0 requests %s\n", ok);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    req_dir_remove();
}

/* One frame of the replies log: "<first byte start us> <last byte end us> <hex>". */
struct logged {
    uint64_t first_us, end_us;
    uint8_t bytes[300];
    size_t len;
};

static size_t read_replies(const char *text, struct logged *out, size_t max, int *comments,
                           int *delays) {
    size_t n = 0;
    *comments = *delays = 0;
    for (const char *p = text; p && *p;) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        char line[1024];
        if (len >= sizeof line)
            len = sizeof line - 1;
        memcpy(line, p, len);
        line[len] = '\0';
        if (line[0] == '#') {
            (*comments)++;
            if (strstr(line, "delayed"))
                (*delays)++;
        } else if (line[0] && n < max) {
            unsigned long long a, b;
            char hexs[700];
            if (sscanf(line, "%llu %llu %699s", &a, &b, hexs) == 3) {
                out[n].first_us = a;
                out[n].end_us = b;
                out[n].len = strlen(hexs) / 2;
                for (size_t i = 0; i < out[n].len && i < sizeof out[n].bytes; i++) {
                    unsigned v;
                    sscanf(hexs + 2 * i, "%2x", &v);
                    out[n].bytes[i] = (uint8_t)v;
                }
                n++;
            }
        }
        p = nl ? nl + 1 : NULL;
    }
    return n;
}

/* Requests go out at their times, one in flight: one due while the last reply is still going
   out waits for its end, and says so in the log. A request the battery does not answer (it
   answers from about 14.2 s) ends after 500 ms, as in poll gen3. Every frame the battery sends
   is in the log with the times of its first and last bytes. */
TEST(requests_go_out_at_their_times_and_replies_are_logged) {
    req_dir_make();
    /* 1 s: no answer yet; 20 s to 20.48 s: FC3 every 240 ms; 20.72 s: FC4 block 2 of device
       1; 20.75 s: FC3, due while that reply goes out; 21.5 s: FC4 block 1 of device 2 */
    const char *path = req_file(4, "replay.req",
                                "1000 01030000001C4403\n"
                                "20000 01030000001C4403\n"
                                "20240 01030000001C4403\n"
                                "20480 01030000001C4403\n"
                                "20720 010400150013A003\n"
                                "20750 01030000001C4403\n"
                                "21500 02040000001531F6\n");
    char text[256];
    snprintf(text, sizeof text, "0 requests %s\n23s stop\n", path);
    struct scenario s;
    char err[512];
    if (scenario_parse(text, "inline", &s, err, sizeof err)) {
        fprintf(stderr, "%s\n", err);
        CHECK(0);
        req_dir_remove();
        return;
    }
    char *log = NULL;
    size_t log_len = 0;
    FILE *f = open_memstream(&log, &log_len);
    struct scenario_options o;
    memset(&o, 0, sizeof o);
    o.version = SIM_FW_VERSION;
    o.replies = f;
    struct scenario_result r;
    sim_eeprom_open(NULL);
    scenario_run(&s, &o, &r);
    fclose(f);
    scenario_free(&s);
    req_dir_remove();

    struct logged all[16];
    int comments, delays;
    size_t n = read_replies(log, all, 16, &comments, &delays);
    free(log);
    printf("     %llu requests, %llu replies, %llu timeouts, %llu delayed; %zu frames logged\n",
           (unsigned long long)r.requests, (unsigned long long)r.replies,
           (unsigned long long)r.timeouts, (unsigned long long)r.delayed, n);
    CHECK_EQ(r.requests, 7);
    CHECK_EQ(r.replies, 6);
    CHECK_EQ(r.timeouts, 1);
    CHECK_EQ(r.delayed, 1);
    CHECK_EQ(delays, 1);
    /* The firmware keeps the request it got at 1 s and answers it once it answers at all,
       at about 14.2 s, long after the request timed out: that frame is in the log too. */
    CHECK_EQ(n, 7);
    if (n != 7) {
        for (size_t i = 0; i < n; i++)
            printf("     frame %zu: %zu bytes from %llu us to %llu us\n", i, all[i].len,
                   (unsigned long long)all[i].first_us, (unsigned long long)all[i].end_us);
        return;
    }
    CHECK_EQ(all[0].len, 61);
    CHECK_RANGE(all[0].first_us, 14000000, 15000000);
    const struct logged *fr = all + 1;
    static const size_t want_len[6] = {61, 61, 61, 44, 61, 48};
    static const uint64_t due_ms[6] = {20000, 20240, 20480, 20720, 20750, 21500};
    for (int i = 0; i < 6; i++) {
        CHECK_EQ(fr[i].len, want_len[i]);
        CHECK(fr[i].first_us < fr[i].end_us);
        /* the frame's span is its bytes back to back: len byte times, to the microsecond */
        CHECK_RANGE(fr[i].end_us - fr[i].first_us, (uint64_t)(fr[i].len * BYTE_US_SCN) - 2,
                    (uint64_t)(fr[i].len * BYTE_US_SCN) + 2);
        if (i)
            CHECK(fr[i].first_us >= fr[i - 1].end_us);
    }
    CHECK_EQ(fr[3].bytes[1], 4);
    CHECK_EQ(fr[3].bytes[3], 0x15);
    CHECK_EQ(fr[5].bytes[0], 2);
    /* request end (8 bytes after it went out) to reply end, for those sent when due: FC3 as
       in tests/test_inverter_port.c, FC4 block 2 shorter */
    for (int i = 0; i < 6; i++) {
        if (i == 4)
            continue;
        double end_to_end = (double)fr[i].end_us - ((double)due_ms[i] * 1000.0 + 8 * BYTE_US_SCN);
        printf("     request due %llu ms: reply ends %.1f ms after the request\n",
               (unsigned long long)due_ms[i], end_to_end / 1000.0);
        if (want_len[i] == 61)
            CHECK_RANGE(end_to_end, 99000, 104000);
        else
            CHECK_RANGE(end_to_end, 75000, 95000);
    }
    /* the delayed one went after the FC4 reply ended */
    CHECK(fr[4].first_us > fr[3].end_us + 30000);
}

/* ---- a cell curve from a file ---- */

static char curve_dir[64];

/* Writes text to name in curve_dir and returns the path (a static buffer per slot). */
static const char *curve_file(int slot, const char *text) {
    static char path[24][128];
    snprintf(path[slot], sizeof path[slot], "%s/c%d.curve", curve_dir, slot);
    FILE *f = fopen(path[slot], "w");
    if (!f) {
        perror(path[slot]);
        exit(2);
    }
    fputs(text, f);
    fclose(f);
    return path[slot];
}

static void curve_dir_remove(int slots) {
    char path[160];
    for (int i = 0; i < slots; i++) {
        snprintf(path, sizeof path, "%s/c%d.curve", curve_dir, i);
        unlink(path);
    }
    rmdir(curve_dir);
}

/* A curve file has a resistance line and at least two "<soc %> <mV>" rows, both columns
   strictly increasing; the scenario line that names it is checked when the file is read, and
   a bad file is refused with the scenario's line and the file's own line. */
TEST(curve_files_are_checked) {
    snprintf(curve_dir, sizeof curve_dir, "/tmp/bmssim-curve-XXXXXX");
    if (!mkdtemp(curve_dir)) {
        perror("mkdtemp");
        exit(2);
    }
    const char *ok = curve_file(0, "# a test curve\nresistance 1.25\n\n0 2900 # empty\n"
                                   "50 3290.5\n100 3600\n");
    struct scenario s;
    char err[512], text[512];
    snprintf(text, sizeof text, "0 curve %s\n", ok);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), 0);
    CHECK_EQ(s.count, 1);
    CHECK_EQ(s.lines[0].cmd, CMD_CURVE);
    CHECK(s.lines[0].curve != NULL);
    if (s.lines[0].curve) {
        CHECK_EQ(s.lines[0].curve->points, 3);
        CHECK_EQ(s.lines[0].curve->uohm, 1250);
        CHECK_EQ(s.lines[0].curve->soc_ppm[1], 500000);
        CHECK_EQ(s.lines[0].curve->mV[1], 3291);
        CHECK_EQ(s.lines[0].curve->mV[2], 3600);
    }
    scenario_free(&s);

    char many[4096] = "resistance 1\n";
    for (int i = 0; i <= SIM_CURVE_POINTS_MAX; i++) /* one row too many */
        snprintf(many + strlen(many), sizeof many - strlen(many), "%d.5 %d\n", i, 3000 + i);
    static const struct {
        const char *text, *says;
        int line;
    } bad[] = {
        {"resistance 1\n0 3000\n", "at least 2", 2},
        {"resistance 1\n0 3000\n0 3100\n", "increasing", 3},
        {"resistance 1\n0 3000\n50 2900\n", "increasing", 3},
        {"0 3000\n100 3400\n", "no resistance", 2},
        {"resistance 1\nresistance 2\n0 3000\n100 3400\n", "one resistance", 2},
        {"resistance 1\n0 3000 5\n100 3400\n", "<soc %> <mV>", 2},
        {"resistance 1\n0 30x0\n100 3400\n", "number", 2},
        {"resistance 1\n-1 3000\n100 3400\n", "soc", 2},
        {"resistance 1\n0 3000\n100.5 3400\n", "soc", 3},
        {"resistance 0\n0 3000\n100 3400\n", "resistance", 1},
        {"resistance 101\n0 3000\n100 3400\n", "resistance", 1},
        {"resistance\n0 3000\n100 3400\n", "resistance", 1},
        {"resistance 1\n0 1999\n100 3400\n", "mV", 2},
        {"resistance 1\n0 3000\n100 4501\n", "mV", 3},
        {"", "no resistance", 0},
    };
    int slot = 1;
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++, slot++) {
        const char *path = curve_file(slot, bad[i].text);
        char where[160];
        snprintf(where, sizeof where, "%s:%d: ", path, bad[i].line);
        snprintf(text, sizeof text, "0 curve %s\n", path);
        err[0] = '\0';
        int r = scenario_parse(text, "t", &s, err, sizeof err);
        if (r != -1 || !strstr(err, where) || !strstr(err, bad[i].says))
            printf("     curve file %zu: %s\n", i, r == -1 ? err : "accepted");
        CHECK_EQ(r, -1);
        CHECK(strncmp(err, "t:1: ", 5) == 0);
        CHECK(strstr(err, where) != NULL);
        CHECK(strstr(err, bad[i].says) != NULL);
        if (r == 0)
            scenario_free(&s);
    }
    const char *too_many = curve_file(slot++, many);
    snprintf(text, sizeof text, "0 curve %s\n", too_many);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "more than") != NULL);
    snprintf(text, sizeof text, "0 curve %s/none.curve\n", curve_dir);
    CHECK_EQ(scenario_parse(text, "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "cannot open") != NULL);
    CHECK_EQ(scenario_parse("0 curve\n", "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "curve takes one file name") != NULL);
    CHECK_EQ(scenario_parse("0 curve a b\n", "t", &s, err, sizeof err), -1);
    CHECK(strstr(err, "curve takes one file name") != NULL);
    curve_dir_remove(slot);
}

/* What the firmware reads for its cells at the end of a run (its averaged, compensated
   readings), as the mean of the 16. */
static int firmware_cell_mean(void) {
    int sum = 0;
    for (int i = 0; i < 16; i++)
        sum += compensated_cell_voltages[i];
    return sum / 16;
}

/* A curve file changes the cell voltages the firmware reads at a given state of charge, and
   its resistance the drop under current; it keeps the cells' state of charge when it comes
   after them; and the next run starts on the built-in curve again. The test curve is a
   straight line from 3000 mV at 0 % to 3400 mV at 100 %, with 2 mOhm, where the built-in
   curve is 3300 mV at 50 % with 1 mOhm. */
TEST(a_curve_changes_what_the_firmware_reads) {
    snprintf(curve_dir, sizeof curve_dir, "/tmp/bmssim-curve-XXXXXX");
    if (!mkdtemp(curve_dir)) {
        perror("mkdtemp");
        exit(2);
    }
    const char *line = curve_file(0, "resistance 2\n0 3000\n100 3400\n");
    char text[512];
    struct run r;

    snprintf(text, sizeof text, "0 curve %s\n0 capacity 100\n0 soc 50\n60s stop\n", line);
    play(NULL, text, 0, 0, 0, &r);
    int on_curve = firmware_cell_mean();
    CHECK_EQ(at(&r, 60)->model_cell_max_mV, 3200);
    forget(&r);

    /* after the cells: they keep their 50 % */
    snprintf(text, sizeof text, "0 capacity 100\n0 soc 50\n0 curve %s\n60s stop\n", line);
    play(NULL, text, 0, 0, 0, &r);
    int after = firmware_cell_mean();
    CHECK_EQ(at(&r, 60)->model_cell_max_mV, 3200);
    forget(&r);

    /* 50 A from when the charge switch closes (about 15 s in): 0.625 % more by 60 s, 2.5 mV
       on this curve, and 100 mV across 2 mOhm */
    snprintf(text, sizeof text, "0 curve %s\n0 capacity 100\n0 soc 50\n0 current 50\n60s stop\n",
             line);
    play(NULL, text, 0, 0, 0, &r);
    int charging = firmware_cell_mean();
    CHECK_RANGE(at(&r, 60)->model_cell_max_mV, 3300, 3305);
    forget(&r);

    /* the next run is on the built-in curve */
    play(NULL, "0 capacity 100\n0 soc 50\n60s stop\n", 0, 0, 0, &r);
    int built_in = firmware_cell_mean();
    CHECK_EQ(at(&r, 60)->model_cell_max_mV, 3300);
    forget(&r);

    printf("     firmware's cell mean: %d mV on the file's curve, %d with the curve after the "
           "cells, %d at 50 A, %d on the built-in curve\n", on_curve, after, charging, built_in);
    CHECK_RANGE(on_curve, 3197, 3203);
    CHECK_RANGE(after, 3197, 3203);
    CHECK_RANGE(charging, 3297, 3308);
    CHECK_RANGE(built_in, 3297, 3303);
    curve_dir_remove(1);
}
