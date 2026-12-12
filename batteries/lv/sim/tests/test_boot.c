/* test_boot.c: the firmware boots to OSStart and its tasks run on the 1 ms battery clock.
   Built once per firmware version, linked with the firmware. */
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <time.h>
#include "clock.h"
#include "helpers.h"
#include "memory.h"
#include "periph.h"
#include "testmain.h"

/* main gives control_task a first period of 2000 ms and afe_measurement_task one of 200 ms
   (startup.c). From their first pass on, each task sets its own period at the end of every
   pass: 5 ms and 20 ms (control_tasks.c, spi_afe.c). A pass takes no battery time, except
   where it waits in os_task_delay. control_task does that in its first pass, while
   settings_startup reads and writes the settings one EEPROM byte at a time with a 5 ms wait
   before each (eeprom_log.c). With the blank EEPROM every test starts with, the firmware
   writes its defaults and the factory limit bank there, so that first pass ends at 4185 ms
   (measured; the same for 3020 and 3022). After that the only waits in the first minute at
   rest are 6 EEPROM accesses in coordination_poll, which hold control_task from 14181 to
   14215 ms. Runs are deterministic, so I check the first pass of each task to the
   millisecond and the pass counts once start-up is over to within 2 of what I measured. */
static uint64_t passes(int task) { return sim_stats()->task_passes[task]; }

TEST(boots_and_runs_tasks) {
    struct timespec t0, t1;
    sim_boot(SIM_FW_VERSION);
    CHECK_EQ(sim_now_ms(), 0);
    CHECK_EQ(sim_stats()->systicks, 0);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    sim_run_ms(199);
    CHECK_EQ(passes(1), 0);
    sim_run_ms(1);
    CHECK_EQ(passes(1), 1);
    sim_run_ms(1799);
    CHECK_EQ(passes(0), 0);
    sim_run_ms(1);
    CHECK_EQ(passes(0), 1);
    sim_run_ms(3000);
    uint64_t control = passes(0), afe = passes(1);
    sim_run_ms(5000);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    CHECK_RANGE(passes(0) - control, 998, 1002); /* 5 s at 5 ms, no waits: 1000 */
    CHECK_RANGE(passes(1) - afe, 245, 255);      /* 5 s at 20 ms */
    CHECK_RANGE(passes(1), 495 - 5, 495 + 5);    /* 1 + (10000 - 200) / 20 in all */
    CHECK_EQ(sim_stats()->systicks, 10000);
    CHECK_EQ(sim_now_ms(), 10000);
    double wall = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("     10 s of battery time in %.2f s wall (%.0f simulated seconds per second)\n",
           wall, 10.0 / wall);
}

static uint64_t ram_hash(void) {
    uint64_t h = 1469598103934665603ull; /* FNV-1a */
    const uint8_t *p = sim_ram(SIM_RAM_BASE);
    for (uint32_t i = 0; i < SIM_RAM_SIZE; i++) {
        h ^= p[i];
        h *= 1099511628211ull;
    }
    return h;
}

TEST(two_boots_give_the_same_state) {
    /* The EEPROM keeps what the first run wrote across sim_boot, as the battery's does, so
       each boot starts from a blank one again. */
    sim_eeprom_open(NULL);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(60000);
    uint64_t first = ram_hash();
    uint64_t passes = sim_stats()->task_passes[0];
    sim_eeprom_open(NULL);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(60000);
    CHECK(ram_hash() == first);
    CHECK_EQ(sim_stats()->task_passes[0], passes);
}

TEST(millisecond_wrap) {
    /* Battery time is 64-bit and the firmware never reads it, so running across 2^32 ms must
       not disturb the run: the task rates stay as they are. Time passes 2^32 ms 5001 ms in,
       after start-up and inside the measured 15 s. */
    sim_clock_init(0xFFFFFFFFull - 5000);
    sim_boot(SIM_FW_VERSION);
    CHECK_EQ(sim_now_ms(), 0xFFFFFFFFull - 5000);
    sim_run_ms(5000);
    uint64_t control = passes(0), afe = passes(1);
    sim_run_ms(15000);
    CHECK(sim_now_ms() > 0xFFFFFFFFull);
    CHECK_EQ(sim_now_ms(), 0xFFFFFFFFull - 5000 + 20000);
    /* 15 s at 5 ms, less the 34 ms of coordination_poll's EEPROM waits at 14.18 s: 2994.
       (Before the EEPROM model every read was 0, so the temperature limits were 0 and the
       discharge overtemperature protection tripped at about 12.9 s; test_eeprom.c checks
       that it no longer does.) */
    CHECK_RANGE(passes(0) - control, 2992, 2996);
    CHECK_RANGE(passes(1) - afe, 745, 755);       /* 15 s at 20 ms */
    CHECK_EQ(sim_stats()->systicks, 20000);
}

TEST(boot_starts_from_a_fresh_clock) {
    sim_clock_init(123456);
    sim_boot(SIM_FW_VERSION);
    CHECK_EQ(sim_now_ms(), 123456);
    sim_boot(SIM_FW_VERSION); /* no sim_clock_init this time: battery time starts at 0 */
    CHECK_EQ(sim_now_ms(), 0);
}

TEST(task_entries_map_to_the_firmware_functions) {
    extern void control_task(void), afe_measurement_task(void), pack_protocol_task(void),
        runtime_task(void);
#if SIM_FW_VERSION == 3020
    CHECK(sim_code_address(0x0802380F) == (void *)control_task);
    CHECK(sim_code_address(0x080246D9) == (void *)afe_measurement_task);
    CHECK(sim_code_address(0x08025751) == (void *)pack_protocol_task);
#else
    CHECK(sim_code_address(0x08023C09) == (void *)control_task);
    CHECK(sim_code_address(0x08024B11) == (void *)afe_measurement_task);
    CHECK(sim_code_address(0x08025B95) == (void *)pack_protocol_task);
#endif
    CHECK(sim_code_address(0x08015877) == (void *)runtime_task);
}

static void unknown_code_address(void) { (void)sim_code_address(0x08000001); }
static void wrong_version(void) { sim_boot(SIM_FW_VERSION == 3020 ? 3022 : 3020); }

TEST(unknown_addresses_and_wrong_versions_abort) {
    CHECK_EQ(sim_test_dies(unknown_code_address), SIGABRT);
    CHECK_EQ(sim_test_dies(wrong_version), SIGABRT);
}

/* Ruling 21: a task switch asked for inside an interrupt handler waits until the handler
   returns, as PendSV tail-chains after it on the chip. To get one I raise TIM4 inside OS_Sched,
   where OSCtxSw has just asked for a switch with interrupts masked; the OS_EXIT_CRITICAL that
   follows delivers TIM4, and inside its handler (through runtime_timers_tick) the test masks
   and unmasks interrupts as an OS_EXIT_CRITICAL in a handler would. No task may switch there;
   the switch happens once the handler is done. */
int __disable_irq(void);
int __enable_irq(void);
static int switch_count, armed, tried, switched_in_handler;
static void count_switch(int from, int to) {
    (void)from;
    (void)to;
    switch_count++;
}
static void raise_tim4_in_os_sched(void) {
    if (armed == 1) {
        armed = 2;
        sim_irq_raise(30);
    }
}
static void unmask_in_handler(void) {
    if (armed != 2)
        return;
    armed = 0;
    int before = switch_count;
    __disable_irq();
    __enable_irq();
    tried++;
    switched_in_handler += switch_count != before;
}

TEST(no_task_switch_inside_a_handler) {
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(5000);
    sim_on_task_switch(count_switch);
    sim_test_on_ctxsw = raise_tim4_in_os_sched;
    sim_test_in_timers_tick = unmask_in_handler;
    tried = switched_in_handler = 0;
    for (int i = 0; i < 20; i++) {
        armed = 1;
        sim_run_ms(7);
    }
    sim_on_task_switch(NULL);
    CHECK_EQ(tried, 20);
    CHECK_EQ(switched_in_handler, 0);
    uint64_t control = passes(0);
    sim_run_ms(1000);
    CHECK_RANGE(passes(0) - control, 198, 202); /* the tasks still run at their rate */
}
