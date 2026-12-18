/* test_stack.c: stacks of packs (stack.c). Built once per firmware version, linked with the
   firmware. Each test makes its own stack and ends it. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include "helpers.h"
#include "host_tables.h"
#include "memory.h"
#include "scenario.h"
#include "sim.h"
#include "stack.h"
#include "testmain.h"

/* The register bank the master answers FC3 from (pack_coordination.c:38-154 in 3020). */
extern volatile uint16_t g_200039A8[];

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

/* One battery or a stack, whichever there is. */
static void run(uint64_t ms) {
    if (sim_stack_packs())
        sim_stack_run_ms(ms);
    else
        sim_run_ms(ms);
}

static void select_master(void) {
    if (sim_stack_packs())
        sim_stack_select(0);
}

/* Polls pack 0 as an inverter would, FC3 HR0 count 28 every 240 ms, for ms, so the master
   sees valid requests (after 30 s without one it caps HR26 and HR27, README). The replies are
   read and dropped. each, if given, runs after every 240 ms. */
static void polled(uint64_t ms, void (*each)(uint64_t at)) {
    uint8_t fc3[8], buf[512];
    request(fc3, 1, 3, 0, 28);
    for (uint64_t t = 0; t < ms; t += 240) {
        select_master();
        sim_inverter_send(fc3, sizeof fc3);
        run(240);
        select_master();
        while (sim_inverter_recv(buf, sizeof buf, NULL))
            ;
        if (each)
            each(t + 240);
    }
}

/* Sends one request to the master and returns the reply's length, after 400 ms. */
static size_t transact(const uint8_t *req, uint8_t *reply, size_t max) {
    uint8_t drop[512];
    select_master();
    while (sim_inverter_recv(drop, sizeof drop, NULL))
        ;
    sim_inverter_send(req, 8);
    run(400);
    select_master();
    return sim_inverter_recv(reply, max, NULL);
}

/* ---- an idle pack on its own leaves pack 0 as it would be alone ---- */

#define EQ_STEPS 250 /* of 240 ms: 60 s */

struct pack0_record {
    uint64_t ram[EQ_STEPS], periph[EQ_STEPS], outside[EQ_STEPS], bytes[EQ_STEPS], now[EQ_STEPS];
    uint64_t systicks, passes[5];
};

static uint64_t fnv(uint64_t h, const void *p, size_t n) {
    const uint8_t *b = p;
    for (size_t i = 0; i < n; i++) {
        h ^= b[i];
        h *= 1099511628211ull;
    }
    return h;
}
#define FNV0 1469598103934665603ull

/* The firmware globals that live outside RAM (those with no at comment). */
static uint64_t outside_hash(void) {
    uint64_t h = FNV0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++) {
        uintptr_t a = (uintptr_t)sim_fw_data_table[i].addr;
        if (a - SIM_RAM_BASE >= SIM_RAM_SIZE)
            h = fnv(h, sim_fw_data_table[i].addr, sim_fw_data_table[i].size);
    }
    return h;
}

/* A polled minute of pack 0, alone or as the master of a stack whose pack 1 is busy with its
   own life but not on the bus, and every 240 ms the hashes of all of pack 0's RAM, its
   register ranges, its globals outside RAM and the bytes it sent the inverter, with times. */
static void pack0_minute(int packs, int fast, struct pack0_record *r) {
    memset(r, 0, sizeof *r);
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_adc_batching(fast);
    sim_quiet_skipping(fast);
    if (packs > 1) {
        sim_stack_create(packs);
        sim_stack_select(1);
        uint16_t c[SIM_PACK_CELLS];
        for (int i = 0; i < SIM_PACK_CELLS; i++)
            c[i] = (uint16_t)(3200 + 5 * i);
        sim_pack_set_cells(c);
        set_temps_all(310);
        sim_pack_set_current(7000);
        sim_stack_connect(1, 0);
        sim_stack_boot(SIM_FW_VERSION, 0);
    } else {
        sim_clock_init(0);
        sim_boot(SIM_FW_VERSION);
    }
    uint8_t fc3[8], fc4[8], buf[512];
    uint64_t start_us[512];
    request(fc3, 1, 3, 0, 28);
    request(fc4, 2, 4, 0x15, 19);
    for (int k = 0; k < EQ_STEPS; k++) {
        select_master();
        sim_inverter_send(k % 41 == 40 ? fc4 : fc3, 8);
        run(240);
        select_master();
        r->now[k] = sim_now_ms();
        uint64_t h = k ? r->bytes[k - 1] : FNV0;
        size_t n;
        while ((n = sim_usart_recv(3, buf, sizeof buf, start_us)) > 0) {
            h = fnv(h, buf, n);
            h = fnv(h, start_us, n * sizeof start_us[0]);
        }
        r->bytes[k] = h;
        r->ram[k] = fnv(FNV0, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
        r->periph[k] = fnv(fnv(FNV0, (const void *)sim_reg(SIM_PERIPH_BASE), SIM_PERIPH_SIZE),
                           (const void *)sim_reg(SIM_SCS_BASE), SIM_SCS_SIZE);
        r->outside[k] = outside_hash();
    }
    r->systicks = sim_stats()->systicks;
    for (int i = 0; i < 5; i++)
        r->passes[i] = sim_stats()->task_passes[i];
    if (packs > 1) {
        sim_stack_select(1);
        printf("     pack 1 meanwhile: %llu systicks, discharge %d, %u resets\n",
               (unsigned long long)sim_stats()->systicks, sim_pack()->discharge_on,
               sim_stack_resets(1));
        sim_stack_destroy();
    }
    sim_adc_batching(0);
    sim_quiet_skipping(0);
}

static void compare_minute(int fast) {
    static struct pack0_record alone, stacked;
    pack0_minute(1, fast, &alone);
    pack0_minute(2, fast, &stacked);
    int first = -1;
    for (int k = 0; k < EQ_STEPS && first < 0; k++)
        if (alone.ram[k] != stacked.ram[k] || alone.periph[k] != stacked.periph[k] ||
            alone.outside[k] != stacked.outside[k] || alone.bytes[k] != stacked.bytes[k] ||
            alone.now[k] != stacked.now[k])
            first = k;
    if (first >= 0)
        printf("     first difference after %d ms: ram %d periph %d outside %d bytes %d now "
               "%llu %llu\n",
               (first + 1) * 240, alone.ram[first] != stacked.ram[first],
               alone.periph[first] != stacked.periph[first],
               alone.outside[first] != stacked.outside[first],
               alone.bytes[first] != stacked.bytes[first],
               (unsigned long long)alone.now[first], (unsigned long long)stacked.now[first]);
    CHECK_EQ(first, -1);
    for (int k = 0; k < EQ_STEPS; k++)
        if (alone.now[k] != (uint64_t)(k + 1) * 240) {
            CHECK_EQ(alone.now[k], (uint64_t)(k + 1) * 240);
            break;
        }
    CHECK_EQ(alone.systicks, stacked.systicks);
    for (int i = 0; i < 5; i++)
        CHECK_EQ(alone.passes[i], stacked.passes[i]);
}

TEST(isolated_idle_pack_leaves_pack0_as_alone_exact) { compare_minute(0); }
TEST(isolated_idle_pack_leaves_pack0_as_alone_fast) { compare_minute(1); }

/* ---- the master answers for the stack ---- */

static char dir[64], file1[96];

static void make_dir(void) {
    snprintf(dir, sizeof dir, "/tmp/bmssim-stack-XXXXXX");
    if (!mkdtemp(dir)) {
        perror("mkdtemp");
        exit(2);
    }
    snprintf(file1, sizeof file1, "%s/eeprom.bin.1", dir);
}

static void remove_dir(void) {
    unlink(file1);
    rmdir(dir);
}

#define U32(d, o) \
    ((uint32_t)(d)[o] << 24 | (uint32_t)(d)[(o) + 1] << 16 | (uint32_t)(d)[(o) + 2] << 8 | (d)[(o) + 3])

/* Pack 1 starts from an EEPROM with its own capacities (tools/make_eeprom.py), pack 0 from a
   blank one (4550 of 16000). The master's FC4 block 2 for device 2 is pack 1's record
   (coordination_reply_paged_registers takes record device - 1, pack_coordination.c:757-769 in
   3020, which pack_store_register_reply fills from pack 1's reply, register_protocol.c:1195),
   and HR11 is the sum of the design capacities of the packs that take part, in Ah
   (pack_update_summary, register_protocol.c:1842-1899, and pack_coordination.c:66). */
TEST(two_packs_answer_through_the_master) {
    make_dir();
    char cmd[256];
    snprintf(cmd, sizeof cmd,
             "python3 tools/make_eeprom.py %s --remaining 9000 --full 10000 --rated 10000", file1);
    CHECK_EQ(system(cmd), 0);
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_adc_batching(1);
    sim_quiet_skipping(1);
    sim_stack_create(2);
    sim_stack_select(1);
    CHECK_EQ(sim_eeprom_open(file1), 1);
    sim_stack_boot(SIM_FW_VERSION, 0);
    polled(40000, NULL);

    uint8_t req[8], reply[256];
    request(req, 2, 4, 0x15, 19);
    size_t n = transact(req, reply, sizeof reply);
    CHECK_EQ(n, 44);
    if (n == 44) {
        const uint8_t *d = reply + 4;
        printf("     device 2 block 2: calibrated %u, design %u, remaining %u (0.01 Ah)\n",
               U32(d, 13), U32(d, 17), U32(d, 21));
        CHECK_EQ(U32(d, 13), 10000);
        CHECK_EQ(U32(d, 17), 10000);
        CHECK_RANGE(U32(d, 21), 8980, 9000);
    }
    request(req, 1, 4, 0x15, 19);
    n = transact(req, reply, sizeof reply);
    CHECK_EQ(n, 44);
    if (n == 44) {
        const uint8_t *d = reply + 4;
        printf("     device 1 block 2: calibrated %u, design %u, remaining %u (0.01 Ah)\n",
               U32(d, 13), U32(d, 17), U32(d, 21));
        CHECK_EQ(U32(d, 13), 16000);
        CHECK_EQ(U32(d, 17), 16000);
        CHECK_RANGE(U32(d, 21), 4530, 4550);
    }
    request(req, 1, 3, 11, 1);
    n = transact(req, reply, sizeof reply);
    CHECK_EQ(n, 7);
    if (n == 7) {
        printf("     HR11 %u\n", reply[3] << 8 | reply[4]);
        CHECK_EQ(reply[3] << 8 | reply[4], 260); /* (16000 + 10000) / 100 */
    }
    printf("     bus: %llu bytes, %llu collided\n",
           (unsigned long long)sim_stack_bus_stats()->bytes,
           (unsigned long long)sim_stack_bus_stats()->collided);
    CHECK_EQ(sim_stack_bus_stats()->collided, 0);
    sim_stack_destroy();
    sim_adc_batching(0);
    sim_quiet_skipping(0);
    remove_dir();
}

/* ---- a slave without its master ---- */

/* A slave counts the passes of pack_protocol_task (every 50 ms) since a frame for its address
   last came, and at 1200 of them, 60 s, it opens all three switches, PC8, PD2 and PB3
   (register_protocol.c:1514-1523). The master asks each address in turn, so pack 1 heard its
   last frame up to about 1.25 s before the master stopped. */
TEST(peer_without_master_switches_off) {
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_adc_batching(1);
    sim_quiet_skipping(1);
    sim_stack_create(2);
    sim_stack_boot(SIM_FW_VERSION, 0);
    polled(40000, NULL);
    sim_stack_select(1);
    printf("     pack 1 before: charge %d, discharge %d\n", sim_pack()->charge_on,
           sim_pack()->discharge_on);
    CHECK(sim_pack()->charge_on || sim_pack()->discharge_on);
    sim_stack_select(0);
    sim_stack_stop(0);
    CHECK(!sim_stack_running(0));
    uint64_t opened_at = 0;
    for (uint64_t t = 0; t < 65000 && !opened_at; t += 50) {
        sim_stack_run_ms(50);
        sim_stack_select(1);
        if (!sim_pack()->charge_on && !sim_pack()->discharge_on)
            opened_at = t + 50;
    }
    printf("     pack 1 opened both paths %llu ms after the master stopped\n",
           (unsigned long long)opened_at);
    CHECK_RANGE(opened_at, 58000, 60000);
    sim_stack_destroy();
    sim_adc_batching(0);
    sim_quiet_skipping(0);
}

/* ---- the stack's charge limit ---- */

/* Each pack's own charge limit in mA (charge_update_current_limit, measurement_protection.c).
   Its record carries a tenth of it, 0.01 A: the master's own (ascii_protocol.c:2150) and a
   slave's in its reply (register_protocol.c:561). */
extern volatile uint32_t charge_current_limit;

static uint16_t hr26_log[1000];
static int hr26_count;

static void log_hr26(uint64_t at) {
    (void)at;
    select_master();
    if (hr26_count < 1000)
        hr26_log[hr26_count++] = g_200039A8[26];
}

/* HR26 is combined_charge_current_limit (pack_coordination.c:148), which
   pack_aggregate_current_limits sets from the records of the packs that take part: the lowest
   pack's own limit times their number (measurement_protection.c:2309 in 3020, :2359 in 3022),
   unless that is below the highest pack's limit while the lowest is above the capacity limit
   (rated * 40 / 10 in 3020, :2308, rated * 40 / 100 in 3022, :2358): then it is the highest
   (:2310-2312 in 3020, :2360-2362 in 3022). Here 2 x 50 A is above 70 A, so the product holds.
   It gets there from the limit before in steps of 1000, 10 A: once the ramp count reaches 300
   it adds 1000 and sets the count back to 290 (:2330-2340 in 3020, :2381-2387 in 3022), so a
   step comes every 11 calls (from soc_reconcile_capacity, about 11 s apart here). A pack's
   own limit depends on its rated capacity
   (charge_update_current_limit), so pack 1 at 100 Ah has the lower one. */
TEST(stack_charge_limit_is_lowest_times_packs) {
    make_dir();
    char cmd[256];
    snprintf(cmd, sizeof cmd,
             "python3 tools/make_eeprom.py %s --remaining 9000 --full 10000 --rated 10000", file1);
    CHECK_EQ(system(cmd), 0);
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_adc_batching(1);
    sim_quiet_skipping(1);
    sim_clock_init(0);
    sim_boot(SIM_FW_VERSION);
    polled(60000, NULL);
    uint16_t one = g_200039A8[26];
    printf("     one pack: HR26 %u, its own limit %u\n", one, (unsigned)charge_current_limit);
    CHECK_EQ(one, charge_current_limit / 10);

    sim_eeprom_open(NULL);
    sim_stack_create(2);
    sim_stack_select(1);
    CHECK_EQ(sim_eeprom_open(file1), 1);
    sim_stack_boot(SIM_FW_VERSION, 0);
    hr26_count = 0;
    polled(60000, log_hr26);
    sim_stack_select(1);
    uint32_t own1 = charge_current_limit;
    sim_stack_select(0);
    uint32_t own0 = charge_current_limit, lowest = own0 < own1 ? own0 : own1;
    uint16_t two = g_200039A8[26];
    printf("     two packs: own limits %u and %u, HR26 %u; the rises:", (unsigned)own0,
           (unsigned)own1, two);
    int steps = 0, odd_step = 0;
    for (int i = 1; i < hr26_count; i++)
        if (hr26_log[i] != hr26_log[i - 1]) {
            printf(" %u->%u at %d ms", hr26_log[i - 1], hr26_log[i], (i + 1) * 240);
            if (hr26_log[i - 1] != 0 && hr26_log[i] != two) {
                steps++;
                if (hr26_log[i] != hr26_log[i - 1] + 1000)
                    odd_step = 1;
            }
        }
    printf("\n");
    CHECK(own1 < own0);
    CHECK_EQ(two, 2 * (lowest / 10));
    CHECK(steps > 0);
    CHECK_EQ(odd_step, 0);
    sim_stack_destroy();
    sim_adc_batching(0);
    sim_quiet_skipping(0);
    remove_dir();
}

/* ---- the fast paths with the stack's current ---- */

#define PHYS_STEPS 250 /* of 240 ms: 60 s */

struct phys_record {
    uint64_t ram[2][PHYS_STEPS];
    int32_t soc[2][PHYS_STEPS], mA[2][PHYS_STEPS];
};

static int32_t open_pack_mA = -1, closed_pack_mA;
static int open_at_ms;

/* Two packs of different charge on a 30 A charger, polled, for a minute. Pack 1 waits for the
   master to let it close (README, "Stacks"), so for its first seconds its switches are open
   and the charger's current goes through pack 0 alone; then the packs share it. */
static void stack_charge_minute(int fast, struct phys_record *r) {
    memset(r, 0, sizeof *r);
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    set_temps_all(250);
    sim_pack_set_current(0);
    sim_pack_physics(1);
    sim_pack_set_soc(4000);
    sim_adc_batching(fast);
    sim_quiet_skipping(fast);
    sim_stack_create(2);
    sim_stack_select(1);
    sim_pack_set_soc(4400);
    sim_stack_physics(1);
    sim_stack_set_charger(56800, 30000);
    sim_stack_boot(SIM_FW_VERSION, 0);
    uint8_t fc3[8], buf[512];
    request(fc3, 1, 3, 0, 28);
    for (int k = 0; k < PHYS_STEPS; k++) {
        sim_stack_select(0);
        sim_inverter_send(fc3, sizeof fc3);
        sim_stack_run_ms(240);
        sim_stack_select(0);
        while (sim_inverter_recv(buf, sizeof buf, NULL))
            ;
        for (int p = 0; p < 2; p++) {
            sim_stack_select(p);
            r->ram[p][k] = fnv(FNV0, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
            r->soc[p][k] = sim_pack_soc();
            r->mA[p][k] = sim_pack()->current_mA;
        }
        sim_stack_select(1);
        int open1 = !sim_pack()->charge_on && !sim_pack()->discharge_on;
        sim_stack_select(0);
        if (open1 && sim_pack()->current_mA > closed_pack_mA) {
            /* pack 1 still held open while pack 0 already charges */
            closed_pack_mA = sim_pack()->current_mA;
            sim_stack_select(1);
            open_pack_mA = sim_pack()->current_mA;
            open_at_ms = (k + 1) * 240;
        }
    }
    for (int p = 0; p < 2; p++) {
        sim_stack_select(p);
        sim_adc_batching(0);
        sim_quiet_skipping(0);
        sim_pack_physics(0);
    }
    sim_stack_destroy();
}

/* With physics on and the packs unequal, the shares change at every physics step and whenever
   a switch or HR26 changes; the fast paths must pass them on at the same millisecond as exact
   delivery does. */
TEST(stack_current_fast_matches_exact) {
    static struct phys_record exact, fast;
    open_pack_mA = -1;
    closed_pack_mA = 0;
    stack_charge_minute(0, &exact);
    printf("     at %d ms: pack 1 (switches open) %d mA, pack 0 %d mA\n", open_at_ms,
           open_pack_mA, closed_pack_mA);
    CHECK_EQ(open_pack_mA, 0);
    CHECK(closed_pack_mA > 20000);
    stack_charge_minute(1, &fast);
    int first = -1;
    for (int k = 0; k < PHYS_STEPS && first < 0; k++)
        for (int p = 0; p < 2; p++)
            if (exact.ram[p][k] != fast.ram[p][k] || exact.soc[p][k] != fast.soc[p][k] ||
                exact.mA[p][k] != fast.mA[p][k])
                first = k;
    if (first >= 0)
        printf("     first difference after %d ms: soc %d/%d %d/%d, mA %d/%d %d/%d\n",
               (first + 1) * 240, exact.soc[0][first], fast.soc[0][first], exact.soc[1][first],
               fast.soc[1][first], exact.mA[0][first], fast.mA[0][first], exact.mA[1][first],
               fast.mA[1][first]);
    printf("     at 60 s: pack 0 %d mA at %d, pack 1 %d mA at %d (0.01 %%)\n",
           exact.mA[0][PHYS_STEPS - 1], exact.soc[0][PHYS_STEPS - 1],
           exact.mA[1][PHYS_STEPS - 1], exact.soc[1][PHYS_STEPS - 1]);
    CHECK_EQ(first, -1);
    CHECK(exact.mA[1][PHYS_STEPS - 1] > 0);
}

/* The curve belongs to the pack (sim_pack_set_curve, sim.h): in a stack each pack keeps its
   own, as each keeps its own charge. Pack 1 gets a straight test line from 3000 mV at 0 % to
   3400 mV at 100 %; pack 0 stays on the built-in curve. At 50 % pack 1's cells sit at 3200 mV
   and pack 0's at 3300 mV, and each keeps its curve across a switch between packs. */
TEST(each_pack_keeps_its_own_curve) {
    static const int32_t soc[2] = {0, 1000000};
    static const int16_t mV[2] = {3000, 3400};
    sim_eeprom_open(NULL);
    set_cells_all(3300);
    sim_pack_set_current(0);
    sim_stack_create(2);
    for (int p = 0; p < 2; p++) {
        sim_stack_select(p);
        sim_pack_physics(1);
        if (p == 1)
            CHECK_EQ(sim_pack_set_curve(2, soc, mV, 2000), 0);
        sim_pack_set_soc(5000);
        sim_pack_update();
    }
    for (int round = 0; round < 2; round++)
        for (int p = 0; p < 2; p++) {
            sim_stack_select(p);
            sim_pack_set_soc(5000);
            sim_pack_update();
            CHECK_EQ(sim_pack()->cell_mV[0], p == 1 ? 3200 : 3300);
        }
    for (int p = 0; p < 2; p++) {
        sim_stack_select(p);
        sim_pack_set_curve(0, NULL, NULL, 0);
        sim_pack_physics(0);
    }
    sim_stack_select(0);
    sim_stack_destroy();
    sim_pack_set_curve(0, NULL, NULL, 0);
    sim_pack_physics(0);
}

/* "pack N <line>" (scenario.h): a line that sets the pack, for pack N alone; "pack N link
   off|on" and "pack N off" for sim_stack_connect and sim_stack_stop. Checked when parsed (N 0 to
   4, only those commands) and when run (N below the packs; link and off need a stack). */
TEST(scenario_pack_lines_are_checked) {
    struct scenario s;
    char err[256];
    static const char *const bad[] = {
        "0 pack 5 soc 20\n", "0 pack -1 soc 20\n", "0 pack x soc 20\n", "0 pack 1\n",
        "0 pack 1 poll gen3\n", "0 pack 1 current 5\n", "0 pack 1 stop\n", "0 pack 1 link\n",
        "0 pack 1 link maybe\n", "0 pack 1 off now\n", "0 pack 1 pack 0 soc 20\n",
        "0 pack 1 soc 101\n", "0 pack 1 comms\n", "0 pack 1 comms maybe\n",
    };
    for (size_t i = 0; i < sizeof bad / sizeof bad[0]; i++) {
        int r = scenario_parse(bad[i], "t", &s, err, sizeof err);
        if (r != -1)
            printf("     accepted: %s", bad[i]);
        CHECK_EQ(r, -1);
        CHECK(strncmp(err, "t:1: ", 5) == 0);
        if (r == 0)
            scenario_free(&s);
    }
    CHECK_EQ(scenario_parse("0 soc 20\n0 pack 1 soc 80\n0 pack 0 cells 3300\n1s pack 1 link off\n"
                            "2s pack 1 link on\n3s pack 1 off\n3s pack 1 comms off\n4s stop\n",
                            "t", &s, err, sizeof err),
             0);
    CHECK_EQ(s.lines[0].pack, -1);
    CHECK_EQ(s.lines[1].pack, 1);
    CHECK_EQ(s.lines[1].cmd, CMD_SOC);
    CHECK(s.lines[1].arg[0] == 80);
    CHECK_EQ(s.lines[2].pack, 0);
    CHECK_EQ(s.lines[2].cmd, CMD_CELLS);
    CHECK_EQ(s.lines[3].cmd, CMD_PACK_LINK);
    CHECK(s.lines[3].arg[0] == 0);
    CHECK(s.lines[4].arg[0] == 1);
    CHECK_EQ(s.lines[5].cmd, CMD_PACK_OFF);
    CHECK_EQ(s.lines[6].cmd, CMD_PACK_COMMS);
    CHECK(s.lines[6].arg[0] == 0);
    scenario_free(&s);
}

struct pack_probe {
    int32_t soc[2];   /* each pack's model charge at the last row, 0.01 % */
    int connected, running, talking;
    int32_t mV[2], mA[2], bus_mV, bus_mA; /* each pack's, and sim_stack_terminal's */
    int closed;
};

static void probe_packs(const struct trace_row *row, void *user) {
    struct pack_probe *p = user;
    (void)row;
    for (int k = 0; k < 2; k++) {
        sim_stack_select(k);
        p->soc[k] = sim_pack_soc();
        p->mV[k] = 0;
        for (int i = 0; i < SIM_PACK_CELLS; i++)
            p->mV[k] += sim_pack()->cell_mV[i];
        p->mA[k] = sim_pack()->current_mA;
    }
    sim_stack_terminal(&p->bus_mV, &p->bus_mA, &p->closed);
    sim_stack_select(0);
    p->connected = sim_stack_connected(1);
    p->running = sim_stack_running(1);
    p->talking = sim_stack_talking(1);
}

static int play_packs(const char *text, int packs, struct pack_probe *p) {
    struct scenario s;
    char err[256];
    if (scenario_parse(text, "inline", &s, err, sizeof err)) {
        fprintf(stderr, "%s\n", err);
        exit(2);
    }
    memset(p, 0, sizeof *p);
    struct scenario_options o = {SIM_FW_VERSION, 0, 0, NULL, packs > 1 ? probe_packs : NULL, p};
    o.packs = packs;
    sim_eeprom_open(NULL);
    struct scenario_result r;
    int rc = scenario_run(&s, &o, &r);
    scenario_free(&s);
    return rc;
}

TEST(scenario_pack_lines_set_one_pack) {
    struct pack_probe p;
    CHECK_EQ(play_packs("0 soc 40\n0 pack 1 soc 80\n2s stop\n", 2, &p), 0);
    printf("     pack 0 at %d, pack 1 at %d (0.01 %%)\n", p.soc[0], p.soc[1]);
    CHECK_RANGE(p.soc[0], 3990, 4010);
    CHECK_RANGE(p.soc[1], 7990, 8010);
    CHECK_EQ(p.connected, 1);
    CHECK_EQ(play_packs("0 pack 1 link off\n2s stop\n", 2, &p), 0);
    CHECK_EQ(p.connected, 0);
    CHECK_EQ(p.running, 1);
    CHECK_EQ(play_packs("0 pack 1 link off\n1s pack 1 link on\n2s stop\n", 2, &p), 0);
    CHECK_EQ(p.connected, 1);
    CHECK_EQ(play_packs("1s pack 1 off\n2s stop\n", 2, &p), 0);
    CHECK_EQ(p.running, 0);
    /* the stack's time goes on with the master switched off */
    CHECK_EQ(play_packs("1s pack 0 off\n3s stop\n", 2, &p), 0);
    /* a pack the run does not have, and link or off without a stack, are refused before the
       boot */
    CHECK_EQ(play_packs("0 pack 2 soc 50\n2s stop\n", 2, &p), -1);
    CHECK_EQ(play_packs("0 pack 1 soc 50\n2s stop\n", 1, &p), -1);
    CHECK_EQ(play_packs("1s pack 0 off\n2s stop\n", 1, &p), -1);
    CHECK_EQ(play_packs("0 pack 0 soc 50\n2s stop\n", 1, &p), 0);
}

/* sim_stack_terminal: what an inverter on the stack's terminals sees, without selecting a pack.
   Two packs of different charge on a fixed 30 A once their switches have closed: the bus voltage
   both show, the 30 A in all, and two packs closed. */
TEST(stack_terminal_is_what_the_inverter_sees) {
    struct pack_probe p;
    CHECK_EQ(play_packs("0 soc 60\n0 pack 1 soc 50\n0 current 30\n40s stop\n", 2, &p), 0);
    printf("     packs %d and %d mV at %d and %d mA; terminal %d mV, %d mA, %d closed\n", p.mV[0],
           p.mV[1], p.mA[0], p.mA[1], p.bus_mV, p.bus_mA, p.closed);
    CHECK_EQ(p.closed, 2);
    CHECK_EQ(p.bus_mA, p.mA[0] + p.mA[1]);
    CHECK_EQ(p.bus_mA, 30000);
    CHECK_EQ(p.bus_mV, p.mV[0]);
    CHECK_EQ(p.bus_mV, p.mV[1]);
}

/* "pack N comms off": pack N off the pack-to-pack link only, as a pulled RS485 cable, while its
   terminals stay joined. A slave closes its switches only at the master's word, so the link goes
   at 25 s, once both have closed; pack 1 then still carries its share until its own 60 s
   timeout. */
TEST(scenario_pack_comms_off_keeps_the_terminals) {
    struct pack_probe p;
    const struct sim_stack_bus_stats *bus = sim_stack_bus_stats();
    CHECK_EQ(play_packs("0 soc 50\n0 current 30\n25s pack 1 comms off\n40s stop\n", 2, &p), 0);
    printf("     comms off: pack 1 %d mA, talking %d, connected %d, %llu bytes on the bus\n", p.mA[1],
           p.talking, p.connected, (unsigned long long)bus->bytes);
    CHECK_EQ(p.talking, 0);
    CHECK_EQ(p.connected, 1);
    CHECK(p.mA[1] > 10000);
    CHECK_EQ(play_packs("0 soc 50\n0 pack 1 comms off\n1s pack 1 comms on\n2s stop\n", 2, &p), 0);
    CHECK_EQ(p.talking, 1);
}
