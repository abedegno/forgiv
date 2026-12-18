/* scenario.c: scenario files and the runner (scenario.h).

   The runner boots the firmware once, with the pack's physics on (pack_model.c), and moves
   battery time on in steps that end at the next scenario line, the next trace second and the
   poll's next request, so the inverter port sees each request at its own millisecond. A step
   is one sim_run_ms; with the fast paths on (sim_adc_batching, sim_quiet_skipping) a step
   costs little more than the firmware's own work in it.

   The G3 poll ("poll gen3"), as my own captures of a G3's bus show it (written up in docs 03
   and 06 of open-giv/bms-analysis; no capture data is in this repository): FC3 to device 1
   for HR0 to HR27 every 240 ms, and one FC4 every 10 s, going through blocks 1, 1, 2 and 3
   (start 0 count 21, start 0 count 21, start 0x15 count 19, start 0x28 count 20) of device 1,
   then of devices 2 to 5, then round again.
   The poll sends a request only when the last one is done: its whole reply is in (61 bytes
   for FC3; this firmware answers FC4 with a 4-byte header, so 4 + 2 x count + 2), or 500 ms
   have passed. A second request while a reply goes out would cut the reply
   (test_inverter_port.c, two_frames_back_to_back), and a G3 waits too. A request that falls
   due while the last is not done waits, looked at again every 5 ms, and FC4 goes first if
   both are due.

   A requests file ("requests FILE", scenario.h) plays an outside master's requests at their own
   times instead, one in flight, and the replies log (scenario_options.replies) writes every
   frame the battery sends with its times.

   A reset of the firmware (sim_reset_reason) is followed at once by a boot at the same battery
   time, as the battery's own restart would be; the pack and the EEPROM stay as they are.

   With scenario_options.packs above 1 the runner plays the scenario against a stack (stack.h):
   each pack starts as the runner's starting pack and opens its own EEPROM file, the lines
   that set the pack (cells, capacity, imbalance, soc, temp, balance, curve) set every pack
   alike, the inverter's current is the stack's (sim_stack_set_current and the rest), the poll and the
   requests go to pack 0, the master, and the trace is pack 0's: its model and its registers.
   The stack boots a pack that resets by itself.

   Nothing here reads the wall clock (main.c times the run), so a scenario gives the same trace
   every time. */
#include <ctype.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "scenario.h"
#include "stack.h"

/* ---- the file ---- */

static int fail(char *err, size_t n, const char *name, int line, const char *what) {
    snprintf(err, n, "%s:%d: %s", name, line, what);
    return -1;
}

/* A plain decimal number: an optional sign (if sign), digits with at most one point, and
   at least one digit. strtod would also take hex, exponents, "inf" and "nan"; I refuse them.
   Returns the length of the number, or 0 if t does not start with one. */
static size_t decimal_length(const char *t, int sign) {
    size_t i = 0, digits = 0;
    int point = 0;
    if (sign && (t[0] == '+' || t[0] == '-'))
        i++;
    for (;; i++) {
        if (isdigit((unsigned char)t[i]))
            digits++;
        else if (t[i] == '.' && !point)
            point = 1;
        else
            break;
    }
    return digits ? i : 0;
}

#define MAX_TIME_MS (3650ull * 86400000ull) /* ten years */

/* "90d", "2h", "15m", "30s", "500ms", or "0"; at most ten years. */
static int parse_time(const char *t, uint64_t *ms) {
    size_t n = decimal_length(t, 0);
    if (!n)
        return -1;
    double v = strtod(t, NULL);
    const char *end = t + n;
    double unit;
    if (strcmp(end, "d") == 0)
        unit = 86400000.0;
    else if (strcmp(end, "h") == 0)
        unit = 3600000.0;
    else if (strcmp(end, "m") == 0)
        unit = 60000.0;
    else if (strcmp(end, "s") == 0)
        unit = 1000.0;
    else if (strcmp(end, "ms") == 0)
        unit = 1.0;
    else if (*end == '\0' && v == 0)
        unit = 0;
    else
        return -1;
    if (v * unit > (double)MAX_TIME_MS)
        return -1;
    *ms = (uint64_t)llround(v * unit);
    return 0;
}

static int parse_number(const char *t, double *v) {
    size_t n = decimal_length(t, 1);
    if (!n || t[n] != '\0')
        return -1;
    *v = strtod(t, NULL);
    return 0;
}

/* The range of each numeric argument, with its name and unit for messages. A current is
   limited to what fits in an int32 count of milliamps (the pack model's unit); currents beyond
   what the firmware can measure are allowed, and the pack model warns of them on stderr. */
struct range {
    const char *what;
    double lo, hi;
    int lo_open; /* the low end is not allowed */
};

#define INT32_A 2147483.0 /* the largest whole amps an int32 count of mA holds */

static const struct range CELL_MV = {"cells: a cell's mV", 100, 6500, 0};
/* 6500 mV is about what the firmware's cell input can show (4095 codes, 1.61 mV a code). */
static const struct range CAPACITY_AH = {"capacity in Ah", 0, 2000, 1};
static const struct range SOC_PERCENT = {"soc in %", 0, 100, 0};
static const struct range CURRENT_A = {"current in A", -INT32_A, INT32_A, 0};
/* The firmware's thermistor curve reads -40.0 C at the lowest and 135.6 C at the highest
   (measurement_convert_primary_thermistor). */
static const struct range TEMP_C = {"temp in C", -40, 135, 0};
static const struct range BALANCE_MA = {"balance in mA", 0, 10000, 0};
static const struct range IMBALANCE_MV = {"imbalance in mV", -1000, 1000, 0};
static const struct range CVL_V = {"inverter cvl in V", 0, 120, 1};
static const struct range CCL_A = {"inverter ccl in A", 0, INT32_A, 0};
static const struct range DISCHARGE_A = {"inverter discharge in A", 0, INT32_A, 0};

/* Reads word as a number in range r. Returns 0, or -1 with a message in what. */
static int parse_in_range(const char *word, const struct range *r, double *v, char *what,
                          size_t what_size) {
    if (parse_number(word, v)) {
        snprintf(what, what_size, "%s: \"%s\" is not a plain decimal number", r->what, word);
        return -1;
    }
    if (*v < r->lo || *v > r->hi || (r->lo_open && *v == r->lo)) {
        snprintf(what, what_size, "%s: %s is outside %s%g to %g", r->what, word,
                 r->lo_open ? "above " : "", r->lo, r->hi);
        return -1;
    }
    return 0;
}

/* ---- requests files ---- */

static void requests_free(struct scenario_requests *q) {
    free(q->at_ms);
    free(q->len);
    free(q->bytes);
    memset(q, 0, sizeof *q);
}

static int hex_digit(int c) {
    if (c >= '0' && c <= '9')
        return c - '0';
    c = tolower(c);
    return c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
}

/* Reads a requests file (scenario.h). Returns 0, or -1 with what went wrong in what. */
static int requests_load(const char *path, struct scenario_requests *q, char *what,
                         size_t what_size) {
    memset(q, 0, sizeof *q);
    FILE *f = fopen(path, "r");
    if (!f) {
        snprintf(what, what_size, "requests: %s: cannot open", path);
        return -1;
    }
    size_t cap = 0;
    int line_no = 0;
    char line[4 * SCENARIO_REQUEST_MAX + 64];
    while (fgets(line, sizeof line, f)) {
        line_no++;
        if (!strchr(line, '\n') && !feof(f)) {
            snprintf(what, what_size, "requests: %s:%d: line too long", path, line_no);
            goto bad;
        }
        char *hash = strchr(line, '#');
        if (hash)
            *hash = '\0';
        char *p = line;
        while (isspace((unsigned char)*p))
            p++;
        if (!*p)
            continue;
        char *end;
        if (!isdigit((unsigned char)*p)) {
            snprintf(what, what_size, "requests: %s:%d: expected <ms> <hex>", path, line_no);
            goto bad;
        }
        unsigned long long at = strtoull(p, &end, 10);
        if (!isspace((unsigned char)*end)) {
            snprintf(what, what_size, "requests: %s:%d: expected <ms> <hex>", path, line_no);
            goto bad;
        }
        if (q->count && at < q->at_ms[q->count - 1]) {
            snprintf(what, what_size, "requests: %s:%d: out of time order", path, line_no);
            goto bad;
        }
        if (q->count == cap) {
            cap = cap ? 2 * cap : 256;
            uint64_t *a = realloc(q->at_ms, cap * sizeof *a);
            if (a)
                q->at_ms = a;
            uint16_t *l = realloc(q->len, cap * sizeof *l);
            if (l)
                q->len = l;
            uint8_t(*b)[SCENARIO_REQUEST_MAX] = realloc(q->bytes, cap * sizeof *b);
            if (b)
                q->bytes = b;
            if (!a || !l || !b) {
                snprintf(what, what_size, "requests: %s: out of memory", path);
                goto bad;
            }
        }
        size_t n = 0;
        int high = -1;
        for (p = end; *p; p++) {
            if (isspace((unsigned char)*p))
                continue;
            int d = hex_digit((unsigned char)*p);
            if (d < 0) {
                snprintf(what, what_size, "requests: %s:%d: not hex", path, line_no);
                goto bad;
            }
            if (high < 0) {
                high = d;
                continue;
            }
            if (n == SCENARIO_REQUEST_MAX) {
                snprintf(what, what_size, "requests: %s:%d: more than %d bytes", path, line_no,
                         SCENARIO_REQUEST_MAX);
                goto bad;
            }
            q->bytes[q->count][n++] = (uint8_t)(high << 4 | d);
            high = -1;
        }
        if (high >= 0 || n == 0) {
            snprintf(what, what_size, "requests: %s:%d: %s", path, line_no,
                     n ? "odd number of hex digits" : "no bytes");
            goto bad;
        }
        q->at_ms[q->count] = at;
        q->len[q->count] = (uint16_t)n;
        q->count++;
    }
    fclose(f);
    if (!q->count) {
        snprintf(what, what_size, "requests: %s: no requests", path);
        requests_free(q);
        return -1;
    }
    return 0;
bad:
    fclose(f);
    requests_free(q);
    return -1;
}

/* ---- curve files ---- */

static const struct range CURVE_MOHM = {"resistance in mOhm", 0, 100, 1};
static const struct range CURVE_SOC = {"soc in %", 0, 100, 0};
static const struct range CURVE_MV = {"mV", 2000, 4500, 0};

/* Reads a curve file (scenario.h). Returns 0, or -1 with what went wrong in what. */
static int curve_load(const char *path, struct scenario_curve *c, char *what, size_t what_size) {
    memset(c, 0, sizeof *c);
    FILE *f = fopen(path, "r");
    if (!f) {
        snprintf(what, what_size, "curve: %s: cannot open", path);
        return -1;
    }
    int line_no = 0, resistance_line = 0;
    char line[256], why[256];
    while (fgets(line, sizeof line, f)) {
        line_no++;
        if (!strchr(line, '\n') && !feof(f)) {
            snprintf(what, what_size, "curve: %s:%d: line too long", path, line_no);
            goto bad;
        }
        char *hash = strchr(line, '#');
        if (hash)
            *hash = '\0';
        char *word[3];
        int n = 0;
        for (char *tok = strtok(line, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n")) {
            if (n == 3)
                break;
            word[n++] = tok;
        }
        if (!n)
            continue;
        double a, b;
        if (strcmp(word[0], "resistance") == 0) {
            if (resistance_line) {
                snprintf(what, what_size, "curve: %s:%d: only one resistance line (the first is "
                         "line %d)", path, line_no, resistance_line);
                goto bad;
            }
            if (n != 2) {
                snprintf(what, what_size, "curve: %s:%d: expected resistance <mOhm>", path,
                         line_no);
                goto bad;
            }
            if (parse_in_range(word[1], &CURVE_MOHM, &a, why, sizeof why)) {
                snprintf(what, what_size, "curve: %s:%d: %s", path, line_no, why);
                goto bad;
            }
            c->uohm = (int32_t)llround(a * 1000.0);
            if (c->uohm <= 0) {
                snprintf(what, what_size, "curve: %s:%d: resistance in mOhm: %s rounds to 0",
                         path, line_no, word[1]);
                goto bad;
            }
            resistance_line = line_no;
            continue;
        }
        if (n != 2) {
            snprintf(what, what_size, "curve: %s:%d: expected <soc %%> <mV> or resistance <mOhm>",
                     path, line_no);
            goto bad;
        }
        if (parse_in_range(word[0], &CURVE_SOC, &a, why, sizeof why) ||
            parse_in_range(word[1], &CURVE_MV, &b, why, sizeof why)) {
            snprintf(what, what_size, "curve: %s:%d: %s", path, line_no, why);
            goto bad;
        }
        if (c->points == SIM_CURVE_POINTS_MAX) {
            snprintf(what, what_size, "curve: %s:%d: more than %d rows", path, line_no,
                     SIM_CURVE_POINTS_MAX);
            goto bad;
        }
        int32_t soc = (int32_t)llround(a * 10000.0);
        int16_t mV = (int16_t)llround(b);
        if (c->points && (soc <= c->soc_ppm[c->points - 1] || mV <= c->mV[c->points - 1])) {
            snprintf(what, what_size, "curve: %s:%d: soc and mV must both be strictly "
                     "increasing down the file", path, line_no);
            goto bad;
        }
        c->soc_ppm[c->points] = soc;
        c->mV[c->points] = mV;
        c->points++;
    }
    fclose(f);
    if (!resistance_line) {
        snprintf(what, what_size, "curve: %s:%d: no resistance line", path, line_no);
        return -1;
    }
    if (c->points < 2) {
        snprintf(what, what_size, "curve: %s:%d: a curve needs at least 2 rows", path, line_no);
        return -1;
    }
    return 0;
bad:
    fclose(f);
    return -1;
}

#define MAX_WORDS 24

static int parse_line(char *text, struct scenario_line *l, const char *name, int line_no,
                      char *err, size_t err_size) {
    char *word[MAX_WORDS];
    char what[512];
    int n = 0;
    for (char *tok = strtok(text, " \t\r\n"); tok; tok = strtok(NULL, " \t\r\n")) {
        if (n == MAX_WORDS)
            return fail(err, err_size, name, line_no, "too many words");
        word[n++] = tok;
    }
    if (n < 2)
        return fail(err, err_size, name, line_no, "expected <time> <command> <args>");
    memset(l, 0, sizeof *l);
    l->line = line_no;
    l->pack = -1;
    if (parse_time(word[0], &l->at_ms))
        return fail(err, err_size, name, line_no,
                    "bad time: a plain decimal number and d, h, m, s or ms (90d, 2h, 15m, 30s, "
                    "500ms, or 0), at most 3650d");
    if (strcmp(word[1], "pack") == 0) {
        /* "pack N <line>": the rest is a line for pack N alone (scenario.h) */
        if (n < 4 || strlen(word[2]) != 1 || word[2][0] < '0' || word[2][0] > '4')
            return fail(err, err_size, name, line_no,
                        "pack takes a pack number, 0 to 4, and a line for that pack");
        l->pack = word[2][0] - '0';
        memmove(&word[1], &word[3], (size_t)(n - 3) * sizeof word[0]);
        n -= 2;
        const char *c = word[1];
        if (strcmp(c, "link") == 0) {
            if (n != 3 || (strcmp(word[2], "on") != 0 && strcmp(word[2], "off") != 0))
                return fail(err, err_size, name, line_no, "pack N link takes on or off");
            l->cmd = CMD_PACK_LINK;
            l->args = 1;
            l->arg[0] = strcmp(word[2], "on") == 0;
            return 0;
        }
        if (strcmp(c, "comms") == 0) {
            if (n != 3 || (strcmp(word[2], "on") != 0 && strcmp(word[2], "off") != 0))
                return fail(err, err_size, name, line_no, "pack N comms takes on or off");
            l->cmd = CMD_PACK_COMMS;
            l->args = 1;
            l->arg[0] = strcmp(word[2], "on") == 0;
            return 0;
        }
        if (strcmp(c, "off") == 0) {
            if (n != 2)
                return fail(err, err_size, name, line_no, "pack N off takes no arguments");
            l->cmd = CMD_PACK_OFF;
            return 0;
        }
        if (strcmp(c, "cells") != 0 && strcmp(c, "capacity") != 0 && strcmp(c, "imbalance") != 0 &&
            strcmp(c, "soc") != 0 && strcmp(c, "temp") != 0 && strcmp(c, "balance") != 0 &&
            strcmp(c, "curve") != 0)
            return fail(err, err_size, name, line_no,
                        "pack N takes cells, capacity, imbalance, soc, temp, balance, curve, "
                        "link, comms or off");
    }
    const char *cmd = word[1];
    int args = n - 2;
    const struct range *range = NULL; /* every numeric argument's, for the simple commands */
    if (strcmp(cmd, "cells") == 0) {
        l->cmd = CMD_CELLS;
        if (args != 1 && args != SIM_PACK_CELLS)
            return fail(err, err_size, name, line_no, "cells takes 1 or 16 values in mV");
        range = &CELL_MV;
    } else if (strcmp(cmd, "capacity") == 0) {
        l->cmd = CMD_CAPACITY;
        range = &CAPACITY_AH;
    } else if (strcmp(cmd, "imbalance") == 0) {
        l->cmd = CMD_IMBALANCE;
        range = &IMBALANCE_MV;
    } else if (strcmp(cmd, "soc") == 0) {
        l->cmd = CMD_SOC;
        range = &SOC_PERCENT;
    } else if (strcmp(cmd, "current") == 0) {
        l->cmd = CMD_CURRENT;
        range = &CURRENT_A;
    } else if (strcmp(cmd, "temp") == 0) {
        l->cmd = CMD_TEMP;
        if (args != 1 && args != SIM_PACK_TEMPS)
            return fail(err, err_size, name, line_no, "temp takes 1 or 5 values in C");
        range = &TEMP_C;
    } else if (strcmp(cmd, "balance") == 0) {
        l->cmd = CMD_BALANCE;
        range = &BALANCE_MA;
    } else if (strcmp(cmd, "poll") == 0) {
        if (args == 1 && strcmp(word[2], "gen3") == 0)
            l->cmd = CMD_POLL_GEN3;
        else if (args == 1 && strcmp(word[2], "off") == 0)
            l->cmd = CMD_POLL_OFF;
        else
            return fail(err, err_size, name, line_no, "poll takes one word: gen3 or off");
        return 0;
    } else if (strcmp(cmd, "inverter") == 0) {
        if (args == 4 && strcmp(word[2], "cvl") == 0 && strcmp(word[4], "ccl") == 0) {
            l->cmd = CMD_CHARGER;
            l->args = 2;
            if (parse_in_range(word[3], &CVL_V, &l->arg[0], what, sizeof what) ||
                parse_in_range(word[5], &CCL_A, &l->arg[1], what, sizeof what))
                return fail(err, err_size, name, line_no, what);
        } else if (args == 2 && strcmp(word[2], "discharge") == 0) {
            l->cmd = CMD_DISCHARGER;
            l->args = 1;
            if (parse_in_range(word[3], &DISCHARGE_A, &l->arg[0], what, sizeof what))
                return fail(err, err_size, name, line_no, what);
        } else if (args == 1 && strcmp(word[2], "off") == 0) {
            l->cmd = CMD_INVERTER_OFF;
        } else {
            return fail(err, err_size, name, line_no,
                        "inverter takes \"cvl <V> ccl <A>\", \"discharge <A>\" or \"off\"");
        }
        return 0;
    } else if (strcmp(cmd, "requests") == 0) {
        if (args != 1)
            return fail(err, err_size, name, line_no, "requests takes one file name");
        l->cmd = CMD_REQUESTS;
        if (requests_load(word[2], &l->requests, what, sizeof what))
            return fail(err, err_size, name, line_no, what);
        if (l->requests.at_ms[0] < l->at_ms) {
            requests_free(&l->requests);
            return fail(err, err_size, name, line_no, "a request is due before this line");
        }
        return 0;
    } else if (strcmp(cmd, "curve") == 0) {
        if (args != 1)
            return fail(err, err_size, name, line_no, "curve takes one file name");
        l->cmd = CMD_CURVE;
        l->curve = malloc(sizeof *l->curve);
        if (!l->curve)
            return fail(err, err_size, name, line_no, "out of memory");
        if (curve_load(word[2], l->curve, what, sizeof what)) {
            free(l->curve);
            l->curve = NULL;
            return fail(err, err_size, name, line_no, what);
        }
        return 0;
    } else if (strcmp(cmd, "stop") == 0) {
        if (args != 0)
            return fail(err, err_size, name, line_no, "stop takes no arguments");
        l->cmd = CMD_STOP;
        return 0;
    } else {
        return fail(err, err_size, name, line_no, "unknown command");
    }
    if (l->cmd != CMD_CELLS && l->cmd != CMD_TEMP && args != 1) {
        snprintf(what, sizeof what, "%s takes 1 value, not %d", cmd, args);
        return fail(err, err_size, name, line_no, what);
    }
    l->args = args;
    for (int i = 0; i < args; i++)
        if (parse_in_range(word[2 + i], range, &l->arg[i], what, sizeof what))
            return fail(err, err_size, name, line_no, what);
    return 0;
}

static int by_time(const void *a, const void *b) {
    const struct scenario_line *x = a, *y = b;
    if (x->at_ms != y->at_ms)
        return x->at_ms < y->at_ms ? -1 : 1;
    return x->line - y->line; /* file order for the same time */
}

int scenario_parse(const char *text, const char *name, struct scenario *out, char *err,
                   size_t err_size) {
    memset(out, 0, sizeof *out);
    size_t cap = 0;
    int line_no = 0;
    const char *p = text;
    while (*p) {
        const char *nl = strchr(p, '\n');
        size_t len = nl ? (size_t)(nl - p) : strlen(p);
        line_no++;
        char buf[1024];
        if (len >= sizeof buf) {
            scenario_free(out);
            return fail(err, err_size, name, line_no, "line too long");
        }
        memcpy(buf, p, len);
        buf[len] = '\0';
        char *hash = strchr(buf, '#');
        if (hash)
            *hash = '\0';
        char *q = buf;
        while (isspace((unsigned char)*q))
            q++;
        if (*q) {
            if (out->count == cap) {
                cap = cap ? 2 * cap : 32;
                struct scenario_line *grown = realloc(out->lines, cap * sizeof *grown);
                if (!grown) {
                    scenario_free(out);
                    return fail(err, err_size, name, line_no, "out of memory");
                }
                out->lines = grown;
            }
            if (parse_line(q, &out->lines[out->count], name, line_no, err, err_size)) {
                scenario_free(out);
                return -1;
            }
            out->count++;
        }
        p += len;
        if (*p == '\n')
            p++;
    }
    if (!out->count)
        return fail(err, err_size, name, line_no, "no commands");
    qsort(out->lines, out->count, sizeof out->lines[0], by_time);
    const struct scenario_line *requests = NULL, *poll = NULL;
    for (size_t i = 0; i < out->count; i++) {
        const struct scenario_line *l = &out->lines[i];
        if (l->cmd == CMD_POLL_GEN3 && !poll)
            poll = l;
        if (l->cmd == CMD_REQUESTS) {
            if (requests) {
                int at = l->line;
                scenario_free(out);
                return fail(err, err_size, name, at, "only one requests line");
            }
            requests = l;
        }
    }
    if (requests && poll) {
        int at = requests->line > poll->line ? requests->line : poll->line;
        scenario_free(out);
        return fail(err, err_size, name, at,
                    "requests and poll gen3 would both drive the inverter port");
    }
    out->end_ms = out->lines[out->count - 1].at_ms;
    int stopped = 0;
    for (size_t i = 0; i < out->count; i++)
        if (out->lines[i].cmd == CMD_STOP) {
            out->end_ms = out->lines[i].at_ms;
            stopped = 1;
            break;
        }
    /* A line after the stop never runs; that is allowed, but most likely a mistake. */
    for (size_t i = 0; stopped && i < out->count; i++)
        if (out->lines[i].at_ms > out->end_ms)
            fprintf(stderr, "bmssim: %s:%d: warning: this line is after the stop at %llu ms and "
                            "never runs\n", name, out->lines[i].line,
                    (unsigned long long)out->end_ms);
    if (requests && !stopped) {
        uint64_t last = requests->requests.at_ms[requests->requests.count - 1] + 1000;
        if (last > out->end_ms)
            out->end_ms = last;
    }
    return 0;
}

int scenario_load(const char *path, struct scenario *out, char *err, size_t err_size) {
    FILE *f = fopen(path, "rb");
    if (!f) {
        snprintf(err, err_size, "%s: cannot open", path);
        return -1;
    }
    size_t cap = 4096, len = 0;
    char *text = malloc(cap);
    size_t got;
    while (text && (got = fread(text + len, 1, cap - len - 1, f)) > 0) {
        len += got;
        if (cap - len - 1 == 0) {
            char *grown = realloc(text, 2 * cap);
            if (!grown) {
                free(text);
                text = NULL;
                break;
            }
            text = grown;
            cap *= 2;
        }
    }
    fclose(f);
    if (!text) {
        snprintf(err, err_size, "%s: out of memory", path);
        return -1;
    }
    text[len] = '\0';
    int r = scenario_parse(text, path, out, err, err_size);
    free(text);
    return r;
}

void scenario_free(struct scenario *s) {
    for (size_t i = 0; i < s->count; i++)
        if (s->lines[i].cmd == CMD_REQUESTS)
            requests_free(&s->lines[i].requests);
        else if (s->lines[i].cmd == CMD_CURVE)
            free(s->lines[i].curve);
    free(s->lines);
    s->lines = NULL;
    s->count = 0;
}

/* ---- the G3 poll ---- */

#define FC3_PERIOD_MS 240
#define FC4_PERIOD_MS 10000
#define REPLY_TIMEOUT_MS 500
#define BLOCKED_RETRY_MS 5
#define DEVICES 5
#define NEVER UINT64_MAX

static const struct { uint16_t start, count; } fc4_block[4] = {
    {0x00, 21}, {0x00, 21}, {0x15, 19}, {0x28, 20}};

struct poll {
    int on;
    uint64_t next_fc3, next_fc4;
    unsigned fc4_step; /* 0 to 19: device step / 4 + 1, block fc4_block[step % 4] */
    int busy;
    uint64_t sent_ms;
    size_t expect, got;
};

static uint16_t modbus_crc(const uint8_t *p, size_t n) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1) ? (uint16_t)((crc >> 1) ^ 0xA001) : (uint16_t)(crc >> 1);
    }
    return crc;
}

static void send_request(struct poll *p, uint8_t device, uint8_t fn, uint16_t start,
                         uint16_t count, uint64_t now, struct scenario_result *r) {
    uint8_t req[8] = {device, fn, (uint8_t)(start >> 8), (uint8_t)start, (uint8_t)(count >> 8),
                      (uint8_t)count};
    uint16_t crc = modbus_crc(req, 6);
    req[6] = (uint8_t)crc;
    req[7] = (uint8_t)(crc >> 8);
    sim_inverter_send(req, sizeof req);
    p->busy = 1;
    p->sent_ms = now;
    p->got = 0;
    p->expect = fn == 3 ? 3u + 2u * count + 2u : 4u + 2u * count + 2u;
    r->requests++;
}

/* Counts the bytes of the reply that came in (port_take), ends the request if it is done, and
   sends what is due. */
static void poll_service(struct poll *p, uint64_t now, size_t got, struct scenario_result *r) {
    p->got += got;
    if (!p->on)
        return;
    if (p->busy) {
        if (p->got >= p->expect) {
            p->busy = 0;
            r->replies++;
        } else if (now >= p->sent_ms + REPLY_TIMEOUT_MS) {
            p->busy = 0;
            r->timeouts++;
        } else {
            return;
        }
    }
    if (now >= p->next_fc4) {
        unsigned step = p->fc4_step;
        send_request(p, (uint8_t)(step / 4 + 1), 4, fc4_block[step % 4].start,
                     fc4_block[step % 4].count, now, r);
        p->fc4_step = (step + 1) % (4 * DEVICES);
        p->next_fc4 += FC4_PERIOD_MS;
    } else if (now >= p->next_fc3) {
        send_request(p, 1, 3, 0, 28, now, r);
        while (p->next_fc3 <= now)
            p->next_fc3 += FC3_PERIOD_MS;
    }
}

/* When the poll next needs to look. */
static uint64_t poll_next(const struct poll *p, uint64_t now) {
    if (!p->on)
        return NEVER;
    uint64_t due = p->next_fc3 < p->next_fc4 ? p->next_fc3 : p->next_fc4;
    if (!p->busy)
        return due;
    if (due <= now)
        return now + BLOCKED_RETRY_MS;
    uint64_t timeout = p->sent_ms + REPLY_TIMEOUT_MS;
    return due < timeout ? due : timeout;
}

/* ---- the inverter port: the bytes the battery sends, and a requests file ---- */

#define PORT_TAKE_MAX 4096        /* the USART model keeps the last 4096 bytes sent */
#define BATTERY_BYTE_US 1041.6667 /* 10 bits at 9600 baud: USART3 runs at exactly 9600 */
#define FRAME_GAP_US 2000         /* a longer silence ends a frame in the replies log */
#define REPLY_QUIET_US 4000       /* a reply has ended once the line is this quiet */
#define REPLY_LIMIT_MS 2000       /* a request in flight longer than this ends anyway */
#define FRAME_LOG_MAX 1024

struct port {
    FILE *log;          /* the replies log, or NULL */
    uint64_t base_us;   /* the start of the run */
    uint8_t frame[FRAME_LOG_MAX];
    size_t frame_len;
    uint64_t frame_first_us, last_start_us;
    int any;            /* a byte has come since the last request went out */
};

static uint64_t byte_end_us(uint64_t start_us) {
    return start_us + (uint64_t)(BATTERY_BYTE_US + 0.5);
}

static void port_flush(struct port *p) {
    if (!p->frame_len)
        return;
    if (p->log) {
        fprintf(p->log, "%llu %llu ", (unsigned long long)(p->frame_first_us - p->base_us),
                (unsigned long long)(byte_end_us(p->last_start_us) - p->base_us));
        for (size_t i = 0; i < p->frame_len; i++)
            fprintf(p->log, "%02X", p->frame[i]);
        fputc('\n', p->log);
    }
    p->frame_len = 0;
}

/* Takes the bytes the battery has sent on USART3, logs them in frames and returns how many. */
static size_t port_take(struct port *p) {
    static uint8_t buf[PORT_TAKE_MAX];
    static uint64_t start_us[PORT_TAKE_MAX];
    size_t total = 0, n;
    while ((n = sim_usart_recv(3, buf, PORT_TAKE_MAX, start_us)) > 0) {
        for (size_t i = 0; i < n; i++) {
            if (p->frame_len &&
                (start_us[i] > byte_end_us(p->last_start_us) + FRAME_GAP_US ||
                 p->frame_len == FRAME_LOG_MAX))
                port_flush(p);
            if (!p->frame_len)
                p->frame_first_us = start_us[i];
            p->frame[p->frame_len++] = buf[i];
            p->last_start_us = start_us[i];
        }
        p->any = 1;
        total += n;
    }
    return total;
}

struct replay {
    const struct scenario_requests *q; /* NULL until the requests line */
    size_t next;
    int busy;
    uint64_t sent_ms;
};

/* Ends the request in flight if its reply is over, and sends the next one if it is due. */
static void replay_service(struct replay *rp, struct port *p, uint64_t start, uint64_t now,
                           struct scenario_result *r) {
    if (rp->busy) {
        uint64_t now_us = now * 1000;
        if (p->any && !sim_gpio_out('B', 2) &&
            now_us >= byte_end_us(p->last_start_us) + REPLY_QUIET_US) {
            rp->busy = 0;
            r->replies++;
        } else if (!p->any && now >= rp->sent_ms + REPLY_TIMEOUT_MS) {
            rp->busy = 0;
            r->timeouts++;
        } else if (now >= rp->sent_ms + REPLY_LIMIT_MS) {
            rp->busy = 0;
            r->replies++;
        }
    }
    if (rp->busy || !rp->q || rp->next >= rp->q->count)
        return;
    uint64_t due = start + rp->q->at_ms[rp->next];
    if (due > now)
        return;
    if (now > due) {
        r->delayed++;
        FILE *f = p->log ? p->log : stderr;
        fprintf(f, "%srequest delayed: due %llu ms, sent %llu ms\n",
                p->log ? "# " : "bmssim: ", (unsigned long long)(due - start),
                (unsigned long long)(now - start));
    }
    sim_inverter_send(rp->q->bytes[rp->next], rp->q->len[rp->next]);
    rp->next++;
    rp->busy = 1;
    rp->sent_ms = now;
    p->any = 0;
    r->requests++;
}

/* When the requests next need to look. */
static uint64_t replay_next(const struct replay *rp, uint64_t start, uint64_t now) {
    uint64_t due = rp->q && rp->next < rp->q->count ? start + rp->q->at_ms[rp->next] : NEVER;
    if (!rp->busy)
        return due;
    if (due <= now)
        return now + 1;
    uint64_t limit = rp->sent_ms + REPLY_TIMEOUT_MS;
    return due < limit ? due : limit;
}

/* ---- the run ---- */

static int32_t milli(double v) { return (int32_t)llround(v * 1000.0); }

static void apply_to_pack(const struct scenario_line *l, struct poll *poll, struct replay *rp,
                          uint64_t now);

/* A line, for one battery or for a stack: what sets the pack goes to every pack, the
   inverter's current to the stack, the rest to pack 0. */
static void apply(const struct scenario_line *l, struct poll *poll, struct replay *rp,
                  uint64_t now) {
    int packs = sim_stack_packs();
    if (l->cmd == CMD_PACK_LINK) { /* checked before the boot: there is a stack */
        sim_stack_connect(l->pack, l->arg[0] != 0);
        return;
    }
    if (l->cmd == CMD_PACK_OFF) {
        sim_stack_stop(l->pack);
        return;
    }
    if (l->cmd == CMD_PACK_COMMS) {
        sim_stack_comms(l->pack, l->arg[0] != 0);
        return;
    }
    if (!packs) {
        apply_to_pack(l, poll, rp, now); /* pack 0 or every pack: the one battery */
        return;
    }
    if (l->pack >= 0) {
        sim_stack_select(l->pack);
        apply_to_pack(l, poll, rp, now);
        sim_stack_select(0);
        return;
    }
    switch (l->cmd) {
    case CMD_CELLS:
    case CMD_CAPACITY:
    case CMD_IMBALANCE:
    case CMD_SOC:
    case CMD_TEMP:
    case CMD_BALANCE:
    case CMD_CURVE:
        for (int p = 0; p < packs; p++) {
            sim_stack_select(p);
            apply_to_pack(l, poll, rp, now);
        }
        sim_stack_select(0);
        break;
    case CMD_CURRENT:
        sim_stack_set_current(milli(l->arg[0]));
        break;
    case CMD_CHARGER:
        sim_stack_set_charger(milli(l->arg[0]), milli(l->arg[1]));
        break;
    case CMD_DISCHARGER:
        sim_stack_set_discharger(milli(l->arg[0]));
        break;
    case CMD_INVERTER_OFF:
        sim_stack_set_current(0);
        break;
    default:
        apply_to_pack(l, poll, rp, now);
        break;
    }
}

static void apply_to_pack(const struct scenario_line *l, struct poll *poll, struct replay *rp,
                          uint64_t now) {
    switch (l->cmd) {
    case CMD_CELLS: {
        uint16_t mV[SIM_PACK_CELLS];
        for (int i = 0; i < SIM_PACK_CELLS; i++)
            mV[i] = (uint16_t)llround(l->arg[l->args == 1 ? 0 : i]);
        sim_pack_set_cells(mV);
        break;
    }
    case CMD_CAPACITY:
        sim_pack_set_capacity_mAh((uint32_t)llround(l->arg[0] * 1000.0));
        break;
    case CMD_IMBALANCE:
        sim_pack_set_imbalance((int32_t)llround(l->arg[0]));
        break;
    case CMD_SOC:
        sim_pack_set_soc((int32_t)llround(l->arg[0] * 100.0));
        break;
    case CMD_CURRENT:
        sim_pack_set_current(milli(l->arg[0]));
        break;
    case CMD_TEMP: {
        int16_t dC[SIM_PACK_TEMPS];
        for (int i = 0; i < SIM_PACK_TEMPS; i++)
            dC[i] = (int16_t)llround(l->arg[l->args == 1 ? 0 : i] * 10.0);
        sim_pack_set_temps(dC);
        break;
    }
    case CMD_BALANCE:
        sim_pack_set_balance_mA((int32_t)llround(l->arg[0]));
        break;
    case CMD_POLL_GEN3:
        if (!poll->on) {
            poll->on = 1;
            poll->next_fc3 = now;
            poll->next_fc4 = now + FC4_PERIOD_MS;
            poll->fc4_step = 0;
        }
        break;
    case CMD_POLL_OFF:
        poll->on = 0;
        break;
    case CMD_CHARGER:
        sim_pack_set_charger(milli(l->arg[0]), milli(l->arg[1]));
        break;
    case CMD_DISCHARGER:
        sim_pack_set_discharger(milli(l->arg[0]));
        break;
    case CMD_INVERTER_OFF:
        sim_pack_set_current(0);
        break;
    case CMD_REQUESTS:
        rp->q = &l->requests;
        rp->next = 0;
        break;
    case CMD_CURVE:
        /* checked when the file was read, so it is taken */
        sim_pack_set_curve(l->curve->points, l->curve->soc_ppm, l->curve->mV, l->curve->uohm);
        break;
    case CMD_STOP:
    case CMD_PACK_LINK: /* apply's */
    case CMD_PACK_OFF:
    case CMD_PACK_COMMS:
        break;
    }
}

int scenario_run(const struct scenario *s, const struct scenario_options *opt,
                 struct scenario_result *result) {
    struct scenario_result r;
    memset(&r, 0, sizeof r);
    struct poll poll;
    memset(&poll, 0, sizeof poll);
    struct replay replay;
    memset(&replay, 0, sizeof replay);
    static struct port port;
    memset(&port, 0, sizeof port);
    port.log = opt->port_step ? NULL : opt->replies;
    port.base_us = opt->start_ms * 1000;
    if (port.log)
        fprintf(port.log, "# bmssim replies: first byte start and last byte end, in us of "
                          "battery time from the start of the run, then the bytes in hex\n");

    /* the pack before the first lines: 3300 mV cells (half charged on the curve), 25 C, 0 A,
       160 Ah */
    uint16_t cells[SIM_PACK_CELLS];
    int16_t temps[SIM_PACK_TEMPS];
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        cells[i] = 3300;
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        temps[i] = 250;
    sim_pack_physics(0);
    sim_pack_set_curve(0, NULL, NULL, 0);
    sim_pack_set_cells(cells);
    sim_pack_set_temps(temps);
    sim_pack_set_current(0);
    sim_pack_physics(1);
    sim_pack_set_capacity_mAh(160000);
    sim_pack_set_balance_mA(50);
    sim_adc_batching(!opt->exact);
    sim_quiet_skipping(!opt->exact);
    int stacked = opt->packs > 1, failed = 0;
    for (size_t i = 0; i < s->count; i++) {
        const struct scenario_line *l = &s->lines[i];
        int have = stacked ? opt->packs : 1;
        if (l->pack >= have || (!stacked && (l->cmd == CMD_PACK_LINK || l->cmd == CMD_PACK_OFF ||
                                          l->cmd == CMD_PACK_COMMS))) {
            if (l->pack >= have)
                fprintf(stderr, "bmssim: line %d is for pack %d, but the run has %d\n", l->line,
                        l->pack, have);
            else
                fprintf(stderr, "bmssim: line %d: pack N link, comms and off need a stack\n",
                        l->line);
            sim_adc_batching(0);
            sim_quiet_skipping(0);
            sim_pack_physics(0);
            return -1;
        }
    }
    if (stacked) {
        sim_stack_create(opt->packs);
        sim_stack_physics(1);
        sim_stack_set_current(0);
        for (int p = 0; p < opt->packs && !failed; p++) {
            sim_stack_select(p);
            if (opt->eeprom) {
                char path[4096];
                snprintf(path, sizeof path, "%s.%d", opt->eeprom, p);
                int got = sim_eeprom_open(path);
                if (got < 0)
                    failed = 1;
                else if (got == 0)
                    fprintf(stderr, "bmssim: %s does not exist, so pack %d's EEPROM starts blank "
                                    "and is written there at the end\n", path, p);
            }
        }
        sim_stack_select(0);
        if (failed) {
            for (int p = 0; p < opt->packs; p++) {
                sim_stack_select(p);
                sim_eeprom_open(NULL); /* forget the files: nothing is written */
                sim_adc_batching(0);
                sim_quiet_skipping(0);
                sim_pack_physics(0);
            }
            sim_stack_destroy();
            sim_adc_batching(0);
            sim_quiet_skipping(0);
            sim_pack_physics(0);
            return -1;
        }
    }

    const uint64_t start = opt->start_ms, end = start + s->end_ms;
    size_t next_line = 0;
    /* the lines at time 0 set the pack the firmware boots with */
    while (next_line < s->count && s->lines[next_line].at_ms == 0)
        apply(&s->lines[next_line++], &poll, &replay, start);
    if (stacked) {
        sim_stack_boot(opt->version, start);
    } else {
        sim_clock_init(start);
        sim_boot(opt->version);
        sim_pack_update(); /* with the switches and registers of the boot */
    }
    unsigned stack_resets = 0;

    uint64_t next_row = start;
    if (opt->trace)
        trace_header(opt->trace);
    for (;;) {
        /* a stack's time, which goes on when pack 0 is switched off */
        uint64_t now = stacked ? sim_stack_now_ms() : sim_now_ms();
        while (next_line < s->count && start + s->lines[next_line].at_ms <= now)
            apply(&s->lines[next_line++], &poll, &replay, now);
        if (!opt->port_step) { /* else the port's owner takes the battery's bytes */
            size_t got = port_take(&port);
            poll_service(&poll, now, got, &r);
            replay_service(&replay, &port, start, now, &r);
        }
        if (now >= next_row) {
            struct trace_row row;
            trace_take(&row, (now - start) / 1000);
            if (opt->trace)
                trace_write(opt->trace, &row);
            if (opt->on_row)
                opt->on_row(&row, opt->user);
            while (next_row <= now)
                next_row += 1000;
        }
        if (now >= end || (opt->stop && *opt->stop))
            break;
        uint64_t wake = end;
        if (opt->port_step) {
            uint64_t w = opt->port_step(now, opt->port_user);
            if (!w)
                break;
            if (w < wake)
                wake = w;
        }
        if (next_line < s->count && start + s->lines[next_line].at_ms < wake)
            wake = start + s->lines[next_line].at_ms;
        if (next_row < wake)
            wake = next_row;
        uint64_t p = poll_next(&poll, now);
        if (p < wake)
            wake = p;
        p = replay_next(&replay, start, now);
        if (p < wake)
            wake = p;
        if (stacked) {
            sim_stack_run_ms(wake > now ? wake - now : 1);
            unsigned resets = 0;
            for (int k = 0; k < opt->packs; k++)
                resets += sim_stack_resets(k);
            if (sim_stack_resets(0) != stack_resets) { /* the master booted again */
                poll.busy = 0;
                replay.busy = 0;
            }
            stack_resets = sim_stack_resets(0);
            r.resets = resets;
            continue;
        }
        sim_run_ms(wake > now ? wake - now : 1);
        if (sim_reset_reason()) {
            fprintf(stderr, "bmssim: the firmware reset (%s) at %llu s; booting again\n",
                    sim_reset_reason(), (unsigned long long)((sim_now_ms() - start) / 1000));
            r.resets++;
            poll.busy = 0;
            replay.busy = 0;
            sim_clock_init(sim_now_ms());
            sim_boot(opt->version);
            sim_pack_update();
        }
    }
    if (!opt->port_step) {
        port_take(&port);
        port_flush(&port);
    }
    r.battery_ms = (stacked ? sim_stack_now_ms() : sim_now_ms()) - start;
    if (stacked) {
        for (int p = 0; p < opt->packs; p++) {
            sim_stack_select(p);
            if (opt->eeprom && sim_eeprom_flush())
                failed = 1;
            sim_adc_batching(0);
            sim_quiet_skipping(0);
            sim_pack_physics(0);
        }
        sim_stack_destroy();
    }
    sim_adc_batching(0);
    sim_quiet_skipping(0);
    sim_pack_physics(0);
    if (result)
        *result = r;
    return failed ? -1 : 0;
}
