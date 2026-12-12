/* main.c: the bmssim command line.

     bmssim --version 3020|3022 --scenario FILE [--eeprom FILE] [--trace FILE.csv] [--exact]
            [--start-ms N] [--replies FILE] [--packs N]
     bmssim --version 3020|3022 --tcp PORT [--realtime] [--bind ADDR] [--tcp-log]
            [--scenario FILE] [the options above]

   It plays the scenario against the firmware this binary was built with (scenario.h), writes
   the trace if asked, and at the end writes the EEPROM back to its file if one was given, as
   the battery keeps its storage. --exact turns off ADC batching and quiet skipping, which give
   the same result more slowly. --start-ms sets the battery time at the start. --replies writes
   every frame the battery sends on the inverter port, with its times (scenario.h), for a
   scenario that plays a requests file; not with "poll gen3" or --tcp. A summary with
   the wall time goes to stderr; nothing that depends on the wall clock reaches the trace.

   --packs N (1 to 5) runs a stack of N packs, each its own firmware with its own pack and its
   own EEPROM file FILE.0 to FILE.N-1 when --eeprom FILE is given (stack.h, scenario.c). Pack 0
   is the master and the inverter port; the trace is its. Six packs cannot be expressed: the
   firmware reads its address from PB12 to PB15, one pin low for 1 to 4 and none for 0
   (runtime.c:244-270).

   --tcp puts the inverter port on a TCP socket for an outside Modbus master (tcp_port.c), on
   127.0.0.1 unless --bind gives another address (run.sh says when that is needed), port 0
   for one the system chooses. --realtime paces battery time to the wall clock; without it
   the port runs in lockstep with the client. --tcp-log writes the port's battery times to
   stderr. The scenario still sets the pack and the inverter's current, but a scenario with
   "poll gen3" or "requests" is refused, as two masters would drive the bus. Without --scenario the battery
   rests at the runner's starting pack until SIGINT or SIGTERM, which end any run with
   --tcp cleanly (the EEPROM is written back if --eeprom was given). */
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "scenario.h"
#include "tcp_port.h"

static void usage(void) {
    fprintf(stderr, "usage: bmssim --version 3020|3022 --scenario FILE [--eeprom FILE] "
                    "[--trace FILE.csv] [--exact] [--start-ms N] [--replies FILE] [--packs N]\n"
                    "       bmssim --version 3020|3022 --tcp PORT [--realtime] [--bind ADDR] "
                    "[--tcp-log] [--scenario FILE] [those options]\n");
    exit(2);
}

static void on_signal(int sig) {
    (void)sig;
    tcp_port_stop();
}

int main(int argc, char **argv) {
    const char *scenario_path = NULL, *eeprom_path = NULL, *trace_path = NULL;
    const char *replies_path = NULL;
    struct scenario_options opt;
    memset(&opt, 0, sizeof opt);
    struct tcp_port_options tcp;
    memset(&tcp, 0, sizeof tcp);
    int use_tcp = 0;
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
        } else if (strcmp(a, "--replies") == 0 && v) {
            replies_path = v;
            i++;
        } else if (strcmp(a, "--start-ms") == 0 && v) {
            opt.start_ms = strtoull(v, NULL, 10);
            i++;
        } else if (strcmp(a, "--packs") == 0 && v) {
            char *end;
            long n = strtol(v, &end, 10);
            if (*end || n < 1 || n > 5) {
                fprintf(stderr, "bmssim: --packs is 1 to 5: the firmware reads addresses 0 to 4 "
                                "from PB12 to PB15 (runtime.c:244-270), so a sixth pack has "
                                "no address\n");
                return 2;
            }
            opt.packs = (int)n;
            i++;
        } else if (strcmp(a, "--exact") == 0) {
            opt.exact = 1;
        } else if (strcmp(a, "--tcp") == 0 && v) {
            char *end;
            long port = strtol(v, &end, 10);
            if (*end || port < 0 || port > 65535)
                usage();
            tcp.port = (int)port;
            use_tcp = 1;
            i++;
        } else if (strcmp(a, "--bind") == 0 && v) {
            tcp.bind = v;
            i++;
        } else if (strcmp(a, "--realtime") == 0) {
            tcp.realtime = 1;
        } else if (strcmp(a, "--tcp-log") == 0) {
            tcp.log = 1;
        } else {
            usage();
        }
    }
    if ((!scenario_path && !use_tcp) || (opt.version != 3020 && opt.version != 3022))
        usage();
    if (!use_tcp && (tcp.realtime || tcp.log || tcp.bind))
        usage();
    if (opt.version != SIM_FW_VERSION) {
        fprintf(stderr, "bmssim: this binary runs firmware %d; use build/%d/bmssim\n",
                SIM_FW_VERSION, opt.version);
        return 2;
    }

    struct scenario s;
    char err[512];
    memset(&s, 0, sizeof s);
    if (!scenario_path) {
        s.end_ms = UINT64_MAX / 4; /* until a signal ends it */
    } else if (scenario_load(scenario_path, &s, err, sizeof err)) {
        fprintf(stderr, "bmssim: %s\n", err);
        return 2;
    }
    if (use_tcp && replies_path) {
        fprintf(stderr, "bmssim: --replies and --tcp: the TCP client takes the battery's "
                        "bytes\n");
        return 2;
    }
    for (size_t i = 0; i < s.count; i++) {
        const char *what = s.lines[i].cmd == CMD_POLL_GEN3 ? "\"poll gen3\""
                           : s.lines[i].cmd == CMD_REQUESTS ? "\"requests\""
                                                            : NULL;
        if (what && use_tcp) {
            fprintf(stderr, "bmssim: %s:%d: %s and --tcp would both drive the inverter port\n",
                    scenario_path, s.lines[i].line, what);
            return 2;
        }
        if (s.lines[i].cmd == CMD_POLL_GEN3 && replies_path) {
            fprintf(stderr, "bmssim: %s:%d: --replies is for a requests file, not \"poll "
                            "gen3\"\n", scenario_path, s.lines[i].line);
            return 2;
        }
    }
    if (use_tcp) {
        if (tcp_port_open(&tcp))
            return 2;
        struct sigaction sa;
        memset(&sa, 0, sizeof sa);
        sa.sa_handler = on_signal; /* no SA_RESTART: the port's wait returns at once */
        sigaction(SIGINT, &sa, NULL);
        sigaction(SIGTERM, &sa, NULL);
        opt.port_step = tcp_port_step;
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
    FILE *replies = NULL;
    if (replies_path) {
        replies = fopen(replies_path, "w");
        if (!replies) {
            perror(replies_path);
            return 2;
        }
    }
    opt.replies = replies;
    if (eeprom_path && opt.packs <= 1)
        sim_eeprom_open(eeprom_path);
    else
        sim_eeprom_open(NULL); /* a stack opens one file for each pack */
    opt.eeprom = eeprom_path;

    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    struct scenario_result r;
    scenario_run(&s, &opt, &r);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    if (trace && fclose(trace) != 0) {
        perror(trace_path);
        return 1;
    }
    if (replies && fclose(replies) != 0) {
        perror(replies_path);
        return 1;
    }
    if (eeprom_path && opt.packs <= 1)
        sim_eeprom_flush();
    if (use_tcp) {
        tcp_port_close();
        fprintf(stderr, "bmssim: tcp: %u clients, %llu bytes in, %llu bytes out\n",
                tcp_port_stats()->clients, (unsigned long long)tcp_port_stats()->bytes_in,
                (unsigned long long)tcp_port_stats()->bytes_out);
    }
    double wall = (double)(t1.tv_sec - t0.tv_sec) + (double)(t1.tv_nsec - t0.tv_nsec) / 1e9;
    double battery = (double)r.battery_ms / 1000.0;
    fprintf(stderr,
            "bmssim: %.0f s of battery time in %.1f s (%.0f times real time); %llu requests, "
            "%llu replies, %llu timeouts, %llu delayed, %u resets; %.0f %% of milliseconds passed "
            "over as quiet\n",
            battery, wall, wall > 0 ? battery / wall : 0, (unsigned long long)r.requests,
            (unsigned long long)r.replies, (unsigned long long)r.timeouts,
            (unsigned long long)r.delayed, r.resets,
            sim_stats()->systicks ? 100.0 * (double)sim_stats()->skipped_ms /
                                        (double)sim_stats()->systicks
                                  : 0.0);
    scenario_free(&s);
    return 0;
}
