/* scenario.h: scenario files, the runner that plays them against the firmware, the built-in
   inverter poll and the CSV trace (scenario.c, trace.c). main.c is the bmssim command line
   around them; the tests call them directly.

   A scenario file has one command a line: "<time> <command> <args>", where the time is from
   the start of the run, as a number and a unit (90d, 2h, 15m, 30s, 500ms; 0 needs none), and
   "#" starts a comment. Lines run in time order, and lines with the same time in file order.
   Commands:
     cells <mV>            every cell at that open-circuit voltage
     cells <mV1> ... <mV16>   each cell at its own
     capacity <Ah>         the cells' capacity, keeping their state of charge
     imbalance <mV>        the cells' open-circuit voltages spread by mV, cell 1 lowest
     soc <percent>         the cells' mean state of charge
     current <A>           a fixed current, positive to charge
     temp <C>              all five temperature sensors
     temp <C1> ... <C5>    each sensor at its own, in the firmware's order (temperature_readings
                           0 to 4: 0 to 3 make the maximum and minimum its cell temperature
                           checks use, 3 is also the one its MOSFET check reads, and 4 the
                           ambient one)
     balance <mA>          what a balanced cell bleeds (50 mA until set, an assumption)
     curve <file>          the cells' open-circuit curve and resistance (below)
     poll gen3             the G3 inverter's poll (scenario.c says what it sends)
     poll off              no poll
     requests <file>       a master's requests at their times (below)
     inverter cvl <V> ccl <A>   an inverter that charges at up to ccl to cvl (sim.h)
     inverter discharge <A>     an inverter that discharges at up to that current
     inverter off          no current
     stop                  the end of the run
     pack <N> <line>       in a stack, the line for pack N (0 to 4) alone, where line is one of
                           cells, capacity, imbalance, soc, temp, balance or curve, as above
                           (without "pack" those set every pack alike)
     pack <N> link off     pack N off the stack's bus and terminals (sim_stack_connect, stack.h);
                           "link on" joins it again
     pack <N> comms off    pack N off the pack-to-pack link only, its terminals still joined
                           (sim_stack_comms); "comms on" puts it back
     pack <N> off          pack N switched off for good (sim_stack_stop)
   A pack line for a pack the run does not have, and link, comms or off without a stack, fail the run
   before the boot; "pack 0" with one battery is that battery.
   Without a stop the run ends at the last line's time, or 1 s after the last request.
   Every number is plain decimal (no hex or exponent) and is checked against its range
   (scenario.c, struct range; the README lists them), and each command takes its own number of
   arguments, so a bad line fails with its file and line. A line timed after the stop never
   runs; scenario_parse warns of it on stderr.

   A requests file has one request a line, "<ms> <hex>": the time in milliseconds from the start
   of the run, then the frame's bytes in hex (spaces between bytes allowed, CRC included, at most
   SCENARIO_REQUEST_MAX bytes), in time order; "#" starts a comment. The file is read with the
   scenario, so a bad line fails there. Each request goes on the inverter port at its time, one
   in flight, as "poll gen3" does: a request is in flight from when it goes out until the
   battery's reply has ended (some byte came back, PB2, the battery's driver enable, is low and
   the line has been quiet for 4 ms) or 500 ms passed with no byte (a timeout). A request that
   falls due while one is in flight waits, looked at every millisecond, and the wait is logged.
   A scenario may have one requests line, and not with "poll gen3": two masters would drive the
   port.

   A curve file gives every cell an open-circuit curve and a series resistance in place of the
   built-in ones (sim_pack_set_curve in sim.h): one line "resistance <mOhm>" (above 0 and up to
   100, to 0.001 mOhm), and at least 2 and at most SIM_CURVE_POINTS_MAX rows "<soc %> <mV>"
   (0 to 100 %, to 0.0001 %, and 2000 to 4500 mV, rounded to the mV), each column strictly
   increasing down the file; "#" starts a comment, and numbers are plain decimal. The file is
   read with the scenario, so a bad line fails there with the file's own line. The cells keep
   their state of charge when the curve changes, so a curve line goes before the cells, soc
   and imbalance lines it should shape. Each run starts on the built-in curve. */
#ifndef SIM_SCENARIO_H
#define SIM_SCENARIO_H
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include "sim.h"

enum scenario_cmd {
    CMD_CELLS, CMD_CAPACITY, CMD_IMBALANCE, CMD_SOC, CMD_CURRENT, CMD_TEMP, CMD_POLL_GEN3,
    CMD_POLL_OFF, CMD_CHARGER, CMD_DISCHARGER, CMD_INVERTER_OFF, CMD_STOP, CMD_BALANCE,
    CMD_REQUESTS, CMD_CURVE, CMD_PACK_LINK, CMD_PACK_OFF, CMD_PACK_COMMS,
};

#define SCENARIO_REQUEST_MAX 256

/* The requests of a requests file, in time order. */
struct scenario_requests {
    size_t count;
    uint64_t *at_ms;                         /* from the start of the run */
    uint16_t *len;
    uint8_t (*bytes)[SCENARIO_REQUEST_MAX];
};

/* The curve of a curve file (sim_pack_set_curve's arguments). */
struct scenario_curve {
    int points;
    int32_t soc_ppm[SIM_CURVE_POINTS_MAX];
    int16_t mV[SIM_CURVE_POINTS_MAX];
    int32_t uohm;
};

struct scenario_line {
    uint64_t at_ms;
    enum scenario_cmd cmd;
    int args;
    double arg[SIM_PACK_CELLS];
    struct scenario_requests requests; /* CMD_REQUESTS only */
    struct scenario_curve *curve;      /* CMD_CURVE only */
    int line; /* in the file, for messages */
    int pack; /* "pack N" lines: N; -1 for the others */
};

struct scenario {
    struct scenario_line *lines;
    size_t count;
    uint64_t end_ms;
};

/* Reads a scenario file. Returns 0, or -1 with a message (file and line) in err. */
int scenario_load(const char *path, struct scenario *out, char *err, size_t err_size);
/* The same from text in memory; name stands for the file in messages. */
int scenario_parse(const char *text, const char *name, struct scenario *out, char *err,
                   size_t err_size);
void scenario_free(struct scenario *s);

/* One trace row: the model and what the firmware publishes, once a battery second. The
   firmware's values come from its RAM (the register bank it answers FC3 from, and pack 1's
   record it answers FC4 block 2 from), never from the bus, so a trace changes nothing. */
struct trace_row {
    uint64_t time_s;
    int32_t model_soc;          /* 0.01 % */
    int32_t model_pack_mV;
    int32_t model_current_mA;   /* what flows */
    uint16_t model_cell_min_mV, model_cell_max_mV;
    uint8_t charge_on, discharge_on;
    uint16_t hr[28];            /* HR0 to HR27 as the bank holds them; the trace writes 19 to 27 */
    uint32_t block2_remaining;  /* 0.01 Ah */
    uint32_t block2_calibrated; /* 0.01 Ah */
    uint8_t block2_soc;         /* % */
    uint16_t balance_mask;      /* the cells the firmware balances, bit i for cell i + 1 */
};

void trace_take(struct trace_row *row, uint64_t time_s);
void trace_header(FILE *f);
void trace_write(FILE *f, const struct trace_row *row);

struct scenario_options {
    int version;        /* 3020 or 3022: the firmware this binary was built with */
    uint64_t start_ms;  /* battery time at the start (sim_clock_init) */
    int exact;          /* 1: no ADC batching and no quiet skipping */
    FILE *trace;        /* NULL for none */
    void (*on_row)(const struct trace_row *row, void *user); /* each row, as written */
    void *user;
    /* An outside owner of the inverter port (tcp_port.c), or NULL. Called at every step of
       the run with the battery time; returns the latest battery time the run may move on to
       before calling it again (later than now), or 0 to end the run there. With it the
       runner leaves the bytes the battery sends on USART3 to it, so it cannot be combined
       with "poll gen3". */
    uint64_t (*port_step)(uint64_t now, void *port_user);
    void *port_user;
    /* The replies log, or NULL: every frame the battery sends on the inverter port, one a line,
       "<first us> <end us> <hex>", the start of its first byte and the end of the stop bit of
       its last in microseconds of battery time from the start of the run, then its bytes. A
       frame ends where the line is quiet for more than 2 ms. Lines starting "#" are comments,
       among them one for each request that had to wait ("# request delayed: ..."). Not with
       port_step. */
    FILE *replies;
    /* A stack of this many packs (2 to 5), or one battery for 0 or 1 (scenario.c says what a
       stack changes). With a stack, eeprom names the EEPROM files: pack n opens "<eeprom>.<n>"
       before the boot and writes it back at the end; NULL leaves every pack blank. For one
       battery the caller opens and flushes the EEPROM, and eeprom is not used. */
    int packs;
    const char *eeprom;
    /* Set (by a signal handler, say) to end the run at the next step, which is at most a
       battery second away; NULL if nothing can. The run then ends as at its stop: the trace
       has every row up to there, and a stack writes its EEPROM files. */
    const volatile sig_atomic_t *stop;
};

struct scenario_result {
    uint64_t battery_ms;  /* how long the run went on */
    unsigned resets;      /* firmware resets, each followed by a boot */
    uint64_t requests, replies, timeouts;
    uint64_t delayed; /* requests from a requests file that waited for a reply to end */
};

/* Plays a scenario from a fresh boot (the EEPROM as sim_eeprom_open left it). Returns 0, or
   -1 with a message on stderr if a stack's EEPROM file is refused (sim_eeprom_open) before the
   boot or cannot be written at the end. */
int scenario_run(const struct scenario *s, const struct scenario_options *opt,
                 struct scenario_result *result);

#endif
