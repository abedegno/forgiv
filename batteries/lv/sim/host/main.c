/* main.c: the bmssim command line.

     bmssim --version 3020|3022 --scenario FILE [--eeprom FILE] [--trace FILE.csv] [--exact]
            [--start-ms N]

   It plays the scenario against the firmware this binary was built with (scenario.h), writes
   the trace if asked, and at the end writes the EEPROM back to its file if one was given, as
   the battery keeps its storage. --exact turns off ADC batching and quiet skipping, which give
   the same result more slowly. --start-ms sets the battery time at the start. A summary with
   the wall time goes to stderr; nothing that depends on the wall clock reaches the trace.
   --tcp and --realtime are not built yet. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "scenario.h"

static void usage(void) {
    fprintf(stderr, "usage: bmssim --version 3020|3022 --scenario FILE [--eeprom FILE] "
                    "[--trace FILE.csv] [--exact] [--start-ms N]\n");
    exit(2);
}

int main(int argc, char **argv) {
    const char *scenario_path = NULL, *eeprom_path = NULL, *trace_path = NULL;
    struct scenario_options opt;
    memset(&opt, 0, sizeof opt);
    for (int i = 1; i < argc; i++) {
        const char *a = argv[i];
        const char *v = i + 1 < argc ? argv[i + 1] : NULL;
        if (strcmp(a, "--version") == 0 && v) {
            opt.version = atoi(v);
            i++;
        } else if (strcmp(a, "--scenario") == 0 && v) {
            scenario_path = v;
            i++;
        } else if (strcmp(a, "--eeprom") == 0 && v) {
            eeprom_path = v;
            i++;
        } else if (strcmp(a, "--trace") == 0 && v) {
            trace_path = v;
            i++;
        } else if (strcmp(a, "--start-ms") == 0 && v) {
            opt.start_ms = strtoull(v, NULL, 10);
            i++;
        } else if (strcmp(a, "--exact") == 0) {
            opt.exact = 1;
        } else if (strcmp(a, "--tcp") == 0 || strcmp(a, "--realtime") == 0) {
            fprintf(stderr, "bmssim: %s is not built yet\n", a);
            return 2;
        } else {
            usage();
        }
    }
    if (!scenario_path || (opt.version != 3020 && opt.version != 3022))
        usage();
    if (opt.version != SIM_FW_VERSION) {
        fprintf(stderr, "bmssim: this binary runs firmware %d; use build/%d/bmssim\n",
                SIM_FW_VERSION, opt.version);
        return 2;
    }

    struct scenario s;
    char err[512];
    if (scenario_load(scenario_path, &s, err, sizeof err)) {
        fprintf(stderr, "bmssim: %s\n", err);
        return 2;
    }
    FILE *trace = NULL;
    static char trace_buffer[1 << 20];
    if (trace_path) {
        trace = fopen(trace_path, "w");
        if (!trace) {
            perror(trace_path);
            return 2;
        }
        setvbuf(trace, trace_buffer, _IOFBF, sizeof trace_buffer);
    }
    opt.trace = trace;
    if (eeprom_path)
        sim_eeprom_open(eeprom_path);
    else
        sim_eeprom_open(NULL);

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    struct scenario_result r;
    scenario_run(&s, &opt, &r);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    if (trace && fclose(trace) != 0) {
        perror(trace_path);
        return 1;
    }
    if (eeprom_path)
        sim_eeprom_flush();
    double wall = (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;
    double battery = (double)r.battery_ms / 1000.0;
    fprintf(stderr,
            "bmssim: %.0f s of battery time in %.1f s (%.0f times real time); %llu requests, "
            "%llu replies, %llu timeouts, %u resets; %.0f %% of milliseconds passed over as quiet\n",
            battery, wall, wall > 0 ? battery / wall : 0, (unsigned long long)r.requests,
            (unsigned long long)r.replies, (unsigned long long)r.timeouts, r.resets,
            sim_stats()->systicks ? 100.0 * (double)sim_stats()->skipped_ms /
                                        (double)sim_stats()->systicks
                                  : 0.0);
    scenario_free(&s);
    return 0;
}
