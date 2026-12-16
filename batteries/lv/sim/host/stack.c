/* stack.c: a stack of packs in one process (stack.h).

   Swapping. Each pack is a whole simulated battery. What one pack owns is:
     - the firmware's RAM, 64 KB at 0x20000000;
     - the peripheral registers, 0x30000 bytes at 0x40000000, and the system control space,
       4 KB at 0xE000E000;
     - the firmware's globals that have no at comment and so live in the host's data (the
       entries of sim_fw_data_table outside RAM: the five measurement_protection.c globals
       and the initial_ram_* arrays the start-up copy reads);
     - the state of every per-pack host model, which host/pack_state.ld gathers into one range
       of whole pages: clock.c (battery time, pending interrupts, reset reason, quiet
       skipping, the stack driver and its host stack), rtos_port.c (the task contexts, the five
       task stacks, the scheduler state, sim_stats), periph_gpio.c, periph_timer.c,
       periph_adc.c (the ADC codes and the batching state), periph_misc.c (RTC, backup
       registers, EXTI, DMA), usart_model.c (all five USARTs, their queues and logs, the
       inverter's side of USART3), afe_model.c, pack_model.c (cells, current, physics),
       eeprom_model.c (the memory and its file name) and stubs.c. Everything in those objects
       is per pack, by construction: a variable added to one of them later is swapped too.
   What stays shared is the rest of the program: this file, the scenario runner, the trace, the
   TCP port, the command line, the tests, and the C library.

   The RAM, peripheral and host ranges are swapped by mapping: each pack has one memory file
   (memfd) holding its copy of the three ranges, and sim_stack_select maps the selected pack's
   file over them with MAP_FIXED. Under qemu in Docker on the Mac that costs about 1.5 to 3 us
   a range, and then a page fault of about 1 us for each page the pack touches (about 13 in a
   millisecond), where copying the 64 KB of RAM would take about 9 us each way. The system
   control space (4 KB) and the globals outside RAM (a few hundred bytes) are copied, which is
   cheaper. The ranges keep their addresses, so pointers into them (the task contexts' stack
   pointers, the firmware's own pointers) stay right for each pack.

   Lockstep. sim_stack_run_ms moves the packs on one millisecond at a time. In each
   millisecond every running pack, in pack order, is selected and runs that millisecond (the
   driver in clock.c: the models, the interrupts, the tasks). A pack whose task spins in
   serial_send stops there and goes on at its next turn. Quiet milliseconds are passed over
   at once only when every running pack would be quiet for all of them (clock.c's rule, asked
   of each pack after its turn) and no byte is still on its way through the bus; then each pack
   passes over the same span.

   The bus. Every pack's USART1 is on one RS485 bus at 9600 baud. A byte a pack starts to send
   (usart_model.c tells the bus of each, with the cycles of its start and the end of its stop
   bit) reaches every other connected, running pack, landing in its receiver at the first
   millisecond tick at or after its stop bit ends, the timing of the inverter port. A sender
   does not hear its own bytes, as with the battery's driver and receiver enables tied
   together. The direction pin (PA8) is not looked at. A byte always ends after the
   millisecond its sender started it in, so it is never due before a receiver has had its
   chance at it, whatever the pack order. A byte is handed to a receiver in the turn in which
   it lands, not before.

   Collisions: two bytes from different packs that are on the line at the same time (one
   starts before the other's stop bit ends) both reach every receiver as the bitwise AND of
   the two, the level of a line any driver can pull low. That is my choice; on RS485 two
   drivers fighting give an undefined level. Both are counted in sim_stack_bus_stats. A
   collision is found when the later byte starts, so a receiver that already took the earlier
   byte keeps it whole: that happens only if the later byte starts, from its sender's
   interrupt handler, inside the very millisecond the earlier one lands in and the receiver
   comes before the sender in pack order.

   Current. With sim_stack_physics on, the inverter's current splits between the packs as on
   a common bus: every pack that carries current sees the same bus voltage V, and pack k
   carries (V - OCV_k) / R, where OCV_k is the sum of its cells' open-circuit voltages and R
   its 16 mOhm (16 cells of 1 mOhm, pack_model.c). So with I in all, pack k carries
   I / n + (mean OCV - OCV_k) / R: the same share, and a little more for an emptier pack when
   charging. A pack whose switch for the direction of its share is open carries nothing; I
   take out the pack whose share is blocked the most and work it out again for the rest,
   until no share is blocked. A charger puts in up to its limit and HR26 of pack 0 (in
   0.01 A), and no more than keeps V at its voltage; a discharger takes out up to its limit
   and HR27. A pack that is switched off or not connected carries nothing. The shares are worked out before
   each millisecond from what each pack showed at the end of the one before, and before quiet
   milliseconds are chosen: a share that changes, like a change of the bus voltage, is passed
   on at the next millisecond, so no span is passed over then. */
#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/mman.h>
#include <unistd.h>
#include "host_tables.h"
#include "memory.h"
#include "periph_internal.h"
#include "stack.h"

#define CYCLES_PER_MS 72000u
#define PACK_MOHM 16 /* 16 cells of 1 mOhm (pack_model.c, CELL_MOHM) */
#define BUS_MAX 2048
#define PAGE 0x1000u

extern unsigned char sim_pack_state_start[], sim_pack_state_end[];
extern volatile uint16_t g_200039A8[]; /* the master's register bank (HR26, HR27) */

static void die(const char *what) {
    fprintf(stderr, "stack: %s\n", what);
    abort();
}

/* ---- the packs and their memory ---- */

struct range {
    uintptr_t base;
    size_t size;
    off_t offset; /* in each pack's memory file */
};
#define MAPPED 3 /* RAM, peripherals, host state; the system control space is copied */
static struct range ranges[MAPPED];
static size_t pack_file_size, outside_size;

/* The firmware globals outside RAM (sim_fw_data_table's entries there). */
static struct sim_data_entry outside[64];
static unsigned outside_count;

struct pack {
    int fd;
    unsigned char *outside; /* the firmware globals outside RAM */
    unsigned char *scs;     /* the system control space */
    int running, connected;
    int talks; /* on the pack-to-pack link (sim_stack_comms); needs connected too */
    unsigned resets;
    uint64_t quiet; /* milliseconds the pack is quiet for after its last step; 0 if unknown */
    /* what the pack showed at the end of its last step, for the current split */
    int32_t ocv_mV, sum_mV;
    uint8_t charge_on, discharge_on;
    int32_t share_mA, applied_mA; /* the share worked out, and the one the pack has */
    /* the voltage given its terminals: own, or bus_mV */
    int own;
    int32_t bus_mV;
};
static struct pack packs[SIM_STACK_MAX];
static int count, selected = -1, booted_version;
static uint64_t stack_now;

static void copy_outside(unsigned char *buf, int to_buf) {
    size_t at = 0;
    for (unsigned i = 0; i < outside_count; i++) {
        const struct sim_data_entry *e = &outside[i];
        if (to_buf)
            memcpy(buf + at, e->addr, e->size);
        else
            memcpy(e->addr, buf + at, e->size);
        at += e->size;
    }
}

static void map_pack(int p) {
    for (int r = 0; r < MAPPED; r++)
        if (mmap((void *)ranges[r].base, ranges[r].size, PROT_READ | PROT_WRITE,
                 MAP_SHARED | MAP_FIXED, packs[p].fd, ranges[r].offset) == MAP_FAILED) {
            perror("stack: mmap");
            abort();
        }
}

static void select_pack(int p) {
    if (p == selected)
        return;
    void *scs = (void *)sim_reg(SIM_SCS_BASE);
    if (selected >= 0) {
        copy_outside(packs[selected].outside, 1);
        memcpy(packs[selected].scs, scs, SIM_SCS_SIZE);
    }
    map_pack(p);
    copy_outside(packs[p].outside, 0);
    memcpy(scs, packs[p].scs, SIM_SCS_SIZE);
    selected = p;
}

/* Writes the ranges as they are now into fd, leaving pages of zeros as holes. */
static void write_ranges(int fd) {
    static const unsigned char zero[PAGE];
    for (int r = 0; r < MAPPED; r++)
        for (size_t at = 0; at < ranges[r].size; at += PAGE) {
            const void *page = (const void *)(ranges[r].base + at);
            if (memcmp(page, zero, PAGE) == 0)
                continue;
            if (pwrite(fd, page, PAGE, ranges[r].offset + (off_t)at) != (ssize_t)PAGE) {
                perror("stack: pwrite");
                abort();
            }
        }
}

/* ---- the bus ---- */

struct bus_byte {
    uint64_t start, end; /* cycles: the start bit begins, the stop bit ends */
    uint8_t value, from, collided;
    uint8_t waiting; /* the packs it has still to reach, bit p for pack p */
};
static struct bus_byte bus[BUS_MAX];
static unsigned bus_head, bus_count;
static struct sim_stack_bus_stats bus_stats;

static struct bus_byte *bus_at(unsigned k) { return &bus[(bus_head + k) % BUS_MAX]; }

/* Forgets the bytes at the front that have reached every pack and can meet no new byte. */
static void bus_trim(void) {
    uint64_t gone = stack_now ? (stack_now - 1) * CYCLES_PER_MS : 0;
    while (bus_count && !bus_at(0)->waiting && bus_at(0)->end <= gone) {
        bus_head = (bus_head + 1) % BUS_MAX;
        bus_count--;
    }
}

static uint8_t receivers(int from) {
    uint8_t m = 0;
    for (int p = 0; p < count; p++)
        if (p != from && packs[p].running && packs[p].connected && packs[p].talks)
            m |= (uint8_t)(1u << p);
    return m;
}

/* usart_model.c's hook: the selected pack starts a byte on USART1. */
static void bus_send(uint8_t byte, uint64_t start, uint64_t end) {
    int from = selected;
    if (from < 0 || !packs[from].running || !packs[from].connected || !packs[from].talks)
        return;
    bus_trim();
    if (bus_count == BUS_MAX)
        die("more than 2048 bytes on the bus");
    struct bus_byte *b = bus_at(bus_count);
    b->start = start;
    b->end = end;
    b->value = byte;
    b->from = (uint8_t)from;
    b->collided = 0;
    b->waiting = receivers(from);
    for (unsigned k = 0; k < bus_count; k++) {
        struct bus_byte *o = bus_at(k);
        if (o->from == from || o->end <= start || o->start >= end)
            continue;
        o->value &= b->value;
        b->value = o->value;
        if (!o->collided) {
            o->collided = 1;
            bus_stats.collided++;
        }
        if (!b->collided) {
            b->collided = 1;
            bus_stats.collided++;
        }
    }
    bus_count++;
    bus_stats.bytes++;
}

/* Hands pack p (selected) the bytes that land by tick. */
static void bus_deliver(int p, uint64_t tick) {
    uint64_t by = tick * CYCLES_PER_MS;
    for (unsigned k = 0; k < bus_count; k++) {
        struct bus_byte *b = bus_at(k);
        if ((b->waiting & (1u << p)) && b->end <= by) {
            b->waiting &= (uint8_t)~(1u << p);
            if (packs[p].running && packs[p].connected && packs[p].talks)
                periph_usart_rx_at(1, b->value, b->end);
        }
    }
}

/* How many milliseconds after now pass before a byte on the bus lands somewhere. */
static uint64_t bus_quiet_ms(void) {
    uint64_t q = UINT64_MAX;
    for (unsigned k = 0; k < bus_count; k++) {
        const struct bus_byte *b = bus_at(k);
        if (!b->waiting)
            continue;
        uint64_t tick = (b->end + CYCLES_PER_MS - 1) / CYCLES_PER_MS;
        uint64_t left = tick > stack_now + 1 ? tick - stack_now - 1 : 0;
        if (left < q)
            q = left;
    }
    return q;
}

const struct sim_stack_bus_stats *sim_stack_bus_stats(void) { return &bus_stats; }

/* ---- the inverter's current ---- */

enum source { SOURCE_FIXED, SOURCE_CHARGER, SOURCE_DISCHARGER };
static struct {
    int on;
    enum source kind;
    int32_t asked_mA, cvl_mV;
    uint16_t hr26, hr27; /* pack 0's, at the end of its last step */
} inverter;

void sim_stack_physics(int on) { inverter.on = on != 0; }

void sim_stack_set_current(int32_t mA) {
    inverter.kind = SOURCE_FIXED;
    inverter.asked_mA = mA;
}

void sim_stack_set_charger(int32_t cvl_mV, int32_t limit_mA) {
    inverter.kind = SOURCE_CHARGER;
    inverter.cvl_mV = cvl_mV;
    inverter.asked_mA = limit_mA < 0 ? 0 : limit_mA;
}

void sim_stack_set_discharger(int32_t limit_mA) {
    inverter.kind = SOURCE_DISCHARGER;
    inverter.asked_mA = limit_mA < 0 ? -limit_mA : limit_mA;
}

static int blocked(const struct pack *k, int64_t mA) {
    return (mA > 0 && !k->charge_on) || (mA < 0 && !k->discharge_on);
}

/* The shares of the next millisecond (the comment at the top says how). */
static void split_current(void) {
    int in[SIM_STACK_MAX];
    int64_t share[SIM_STACK_MAX];
    for (int p = 0; p < count; p++) {
        in[p] = packs[p].running && packs[p].connected;
        share[p] = 0;
    }
    for (;;) {
        int64_t n = 0, sum = 0;
        for (int p = 0; p < count; p++)
            if (in[p]) {
                n++;
                sum += packs[p].ocv_mV;
            }
        if (!n)
            break;
        int64_t total;
        if (inverter.kind == SOURCE_CHARGER) {
            int64_t limit = inverter.asked_mA, hr26 = (int64_t)inverter.hr26 * 10;
            if (hr26 < limit)
                limit = hr26;
            /* V = sum / n + I R / n stays at or below cvl */
            int64_t cv = ((int64_t)inverter.cvl_mV * n - sum) * 1000 / PACK_MOHM;
            total = cv < limit ? cv : limit;
            if (total < 0)
                total = 0;
        } else if (inverter.kind == SOURCE_DISCHARGER) {
            int64_t limit = inverter.asked_mA, hr27 = (int64_t)inverter.hr27 * 10;
            total = -(hr27 < limit ? hr27 : limit);
        } else {
            total = inverter.asked_mA;
        }
        int worst = -1;
        int64_t worst_mA = 0, given = 0;
        for (int p = 0; p < count; p++) {
            if (!in[p])
                continue;
            share[p] = (total * PACK_MOHM + (sum - n * packs[p].ocv_mV) * 1000) / (n * PACK_MOHM);
            given += share[p];
            int64_t size = share[p] < 0 ? -share[p] : share[p];
            if (blocked(&packs[p], share[p]) && size > worst_mA) {
                worst = p;
                worst_mA = size;
            }
        }
        if (worst < 0) {
            for (int p = 0; p < count; p++) /* the rounding goes to the first pack */
                if (in[p]) {
                    share[p] += total - given;
                    break;
                }
            break;
        }
        in[worst] = 0;
        share[worst] = 0;
    }
    for (int p = 0; p < count; p++)
        packs[p].share_mA = in[p] ? (int32_t)share[p] : 0;
}

void sim_stack_terminal(int32_t *mV, int32_t *mA, int *closed) {
    if (!count)
        die("sim_stack_terminal without a stack");
    int64_t n = 0, sum = 0, current = 0;
    for (int p = 0; p < count; p++) {
        if (!packs[p].running)
            continue;
        current += packs[p].applied_mA;
        if (packs[p].connected && (packs[p].charge_on || packs[p].discharge_on)) {
            n++;
            sum += packs[p].sum_mV;
        }
    }
    *mV = n ? (int32_t)(sum / n) : packs[0].sum_mV;
    *mA = (int32_t)current;
    *closed = (int)n;
}

/* What the selected pack shows after its step, for the next split. */
static void publish(int p) {
    int32_t sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        sum += sim_pack()->cell_mV[i];
    packs[p].sum_mV = sum;
    packs[p].ocv_mV = pack_ocv_mV();
    packs[p].charge_on = sim_pack()->charge_on;
    packs[p].discharge_on = sim_pack()->discharge_on;
    if (p == 0) {
        inverter.hr26 = g_200039A8[26];
        inverter.hr27 = g_200039A8[27];
    }
}

/* ---- the voltage on the bus ----

   The terminals of the connected packs are joined, so each sees the bus: the mean of the
   voltages of the connected packs with a switch closed, or 0 V with none (no inverter voltage
   is modelled), as each pack showed them at the end of the millisecond before. A pack that is
   the only one closed, or is not connected, keeps its own rule (pack_model.c), which gives the
   same voltage worked out at the millisecond boundary itself; so a pack alone on the bus
   behaves as one battery. Returns 1 if any pack's terminals change. */
static int bus_voltage(void) {
    int64_t n = 0, sum = 0;
    for (int p = 0; p < count; p++)
        if (packs[p].running && packs[p].connected &&
            (packs[p].charge_on || packs[p].discharge_on)) {
            n++;
            sum += packs[p].sum_mV;
        }
    int changed = 0;
    for (int p = 0; p < count; p++) {
        int closed = packs[p].charge_on || packs[p].discharge_on;
        int own = !packs[p].connected || n == 0 || (n == 1 && closed);
        int32_t mV = own ? 0 : (int32_t)(sum / n);
        if (own != packs[p].own || mV != packs[p].bus_mV)
            changed = 1;
        packs[p].own = own;
        packs[p].bus_mV = mV;
    }
    return changed;
}

/* ---- the stack ---- */

void sim_stack_create(int n) {
    if (count)
        die("a stack exists already");
    if (n < 2 || n > SIM_STACK_MAX) {
        fprintf(stderr, "stack: %d packs; a stack has 2 to %d (pack addresses 0 to 4 from PB12 to "
                        "PB15, runtime.c:244-270)\n", n, SIM_STACK_MAX);
        abort();
    }
    ranges[0] = (struct range){SIM_RAM_BASE, SIM_RAM_SIZE, 0};
    ranges[1] = (struct range){SIM_PERIPH_BASE, SIM_PERIPH_SIZE, 0};
    ranges[2] = (struct range){(uintptr_t)sim_pack_state_start,
                               (size_t)(sim_pack_state_end - sim_pack_state_start), 0};
    off_t at = 0;
    for (int r = 0; r < MAPPED; r++) {
        if (ranges[r].base % PAGE || ranges[r].size % PAGE)
            die("a pack's range is not whole pages");
        ranges[r].offset = at;
        at += (off_t)ranges[r].size;
    }
    pack_file_size = (size_t)at;
    outside_size = 0;
    outside_count = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++)
        if ((uintptr_t)sim_fw_data_table[i].addr - SIM_RAM_BASE >= SIM_RAM_SIZE) {
            if (outside_count == sizeof outside / sizeof outside[0])
                die("more firmware globals outside RAM than expected");
            outside[outside_count++] = sim_fw_data_table[i];
            outside_size += sim_fw_data_table[i].size;
        }

    /* What every pack has in common is set before the copies are made. */
    clock_stack_mode(1);
    periph_usart1_on_send = bus_send;
    count = n;
    for (int p = 0; p < n; p++) {
        struct pack *k = &packs[p];
        memset(k, 0, sizeof *k);
        k->fd = memfd_create("bmssim-pack", MFD_CLOEXEC);
        if (k->fd < 0 || ftruncate(k->fd, (off_t)pack_file_size) != 0) {
            perror("stack: memfd");
            abort();
        }
        write_ranges(k->fd);
        k->outside = malloc(outside_size ? outside_size : 1);
        if (!k->outside)
            die("out of memory");
        copy_outside(k->outside, 1);
        k->scs = malloc(SIM_SCS_SIZE);
        if (!k->scs)
            die("out of memory");
        memcpy(k->scs, (const void *)sim_reg(SIM_SCS_BASE), SIM_SCS_SIZE);
        k->running = k->connected = k->talks = k->own = 1;
    }
    selected = -1;
    select_pack(0);
    for (int p = 1; p < n; p++) {
        select_pack(p);
        sim_gpio_in('B', 11 + p, 0); /* PB12 low for pack 1, ..., PB15 low for pack 4 */
    }
    select_pack(0);
    memset(&bus_stats, 0, sizeof bus_stats);
    bus_head = bus_count = 0;
    memset(&inverter, 0, sizeof inverter);
    stack_now = 0;
}

void sim_stack_destroy(void) {
    if (!count)
        return;
    select_pack(0);
    clock_stack_mode(0);
    periph_usart1_on_send = NULL;
    for (int p = 0; p < count; p++) {
        close(packs[p].fd); /* pack 0's pages stay mapped */
        free(packs[p].outside);
        free(packs[p].scs);
    }
    count = 0;
    selected = -1;
}

int sim_stack_packs(void) { return count; }

static void check_pack(const char *who, int p) {
    if (!count || p < 0 || p >= count) {
        fprintf(stderr, "%s: no pack %d in the stack\n", who, p);
        abort();
    }
}

void sim_stack_select(int p) {
    check_pack("sim_stack_select", p);
    select_pack(p);
}

int sim_stack_selected(void) { return selected; }

void sim_stack_boot(int version, uint64_t start_ms) {
    if (!count)
        die("sim_stack_boot without a stack");
    booted_version = version;
    for (int p = 0; p < count; p++) {
        if (!packs[p].running)
            continue;
        select_pack(p);
        sim_clock_init(start_ms);
        sim_boot(version);
        sim_pack_update();
        packs[p].resets = 0;
        packs[p].quiet = 0;
        publish(p);
    }
    stack_now = start_ms;
    bus_head = bus_count = 0;
    select_pack(0);
}

uint64_t sim_stack_now_ms(void) { return stack_now; }

void sim_stack_connect(int p, int on) {
    check_pack("sim_stack_connect", p);
    packs[p].connected = on != 0;
}

void sim_stack_comms(int p, int on) {
    check_pack("sim_stack_comms", p);
    packs[p].talks = on != 0;
}

int sim_stack_talking(int p) {
    check_pack("sim_stack_talking", p);
    return packs[p].talks;
}

int sim_stack_connected(int p) {
    check_pack("sim_stack_connected", p);
    return packs[p].connected;
}

void sim_stack_stop(int p) {
    check_pack("sim_stack_stop", p);
    packs[p].running = 0;
    packs[p].share_mA = 0;
    for (unsigned k = 0; k < bus_count; k++)
        bus_at(k)->waiting &= (uint8_t)~(1u << p);
}

int sim_stack_running(int p) {
    check_pack("sim_stack_running", p);
    return packs[p].running;
}

unsigned sim_stack_resets(int p) {
    check_pack("sim_stack_resets", p);
    return packs[p].resets;
}

void sim_stack_run_ms(uint64_t ms) {
    if (!count)
        die("sim_stack_run_ms without a stack");
    int was = selected;
    uint64_t end = stack_now + ms;
    for (int p = 0; p < count; p++)
        packs[p].quiet = 0; /* a pack may have been changed from outside since */
    while (stack_now < end) {
        uint64_t skip = end - stack_now, q = bus_quiet_ms();
        int any = 0;
        if (q < skip)
            skip = q;
        for (int p = 0; p < count; p++)
            if (packs[p].running) {
                any = 1;
                if (packs[p].quiet < skip)
                    skip = packs[p].quiet;
            }
        if (!any) {
            stack_now = end;
            break;
        }
        if (bus_voltage())
            skip = 0; /* the new voltage reaches the packs at the next millisecond */
        if (inverter.on) {
            split_current();
            for (int p = 0; p < count; p++)
                if (packs[p].running && packs[p].share_mA != packs[p].applied_mA)
                    skip = 0; /* so does a new share of the current */
        }
        int one = stack_now + skip < end;
        uint64_t to = stack_now + skip + (uint64_t)one;
        for (int p = 0; p < count; p++) {
            if (!packs[p].running)
                continue;
            select_pack(p);
            if (sim_reset_reason()) {
                fprintf(stderr, "bmssim: pack %d reset (%s) at %llu ms; booting again\n", p,
                        sim_reset_reason(), (unsigned long long)sim_now_ms());
                packs[p].resets++;
                sim_clock_init(sim_now_ms());
                sim_boot(booted_version);
                sim_pack_update();
            }
            bus_deliver(p, to);
            pack_stack_terminal(packs[p].own, packs[p].bus_mV);
            if (inverter.on) {
                pack_stack_current(packs[p].share_mA);
                packs[p].applied_mA = packs[p].share_mA;
            }
            packs[p].quiet = clock_stack_step(skip, one, to == end);
            publish(p);
        }
        stack_now = to;
        bus_trim();
    }
    if (was >= 0)
        select_pack(was);
}
