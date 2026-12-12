/* test_speed.c: the plan's speed check, kept out of make check (make speed runs it) because a
   wall-clock bound fails on a busy machine: one battery day polled as a G3 polls, with the
   fast paths on, in under 173 s (500 times real time) in the container on the Mac. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "helpers.h"
#include "scenario.h"
#include "testmain.h"

static void count_row(const struct trace_row *row, void *user) {
    (void)row;
    (*(uint64_t *)user)++;
}

TEST(one_day_polled_in_under_173_s) {
    struct scenario s;
    char err[256];
    if (scenario_parse("0 poll gen3\n24h stop\n", "inline", &s, err, sizeof err)) {
        fprintf(stderr, "%s\n", err);
        exit(2);
    }
    uint64_t rows = 0;
    struct scenario_options o = {SIM_FW_VERSION, 0, 0, NULL, count_row, &rows};
    struct scenario_result r;
    struct timespec t0, t1;
    sim_eeprom_open(NULL);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    scenario_run(&s, &o, &r);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double wall = (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("     one day polled in %.1f s (%.0f times real time); %llu replies; %.0f %% of "
           "milliseconds passed over as quiet\n",
           wall, 86400.0 / wall, (unsigned long long)r.replies,
           100.0 * (double)sim_stats()->skipped_ms / (double)sim_stats()->systicks);
    CHECK(wall < 173.0);
    CHECK_EQ(rows, 86401);
    scenario_free(&s);
}
