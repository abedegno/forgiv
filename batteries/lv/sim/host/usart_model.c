/* usart_model.c: USART1 to UART5 at their real byte timing, and the inverter port on USART3.

   Time. Each byte is 10 bits (8N1). I keep the times of bytes in cycles of the 72 MHz core,
   which divide both clocks exactly: at 9600 baud a byte is 75000 cycles, 1.0417 ms. Battery
   time stays in whole milliseconds; an event (a byte landing in the receiver, the shift
   register emptying) is handled at the first millisecond tick at or after its time, and each
   event's own time is carried on, so a run keeps the exact rate: 96 bytes take 100 ms.

   Receiving. sim_usart_send puts bytes on the line, each landing one byte time after the one
   before (or after now, for the first on an idle line). A byte lands only while the USART and
   its receiver (UE, RE) are on. It goes into the receive register and sets RXNE; if RXNE is
   still set from the byte before, the chip sets ORE and loses the new byte, and so do I.
   USART_ReceiveData clears RXNE and the error flags, which on the chip is the read of SR the
   firmware's handlers always do first, then the read of DR.

   Sending. The chip has a transmit holding register (TDR) in front of the shift register. A
   write to DR goes to TDR and clears TXE; TDR moves to the shift register at once if that is
   idle, else when it empties, and TXE is set again then. TC is set when the shift register
   empties with TDR empty. A write while TXE is clear replaces the byte waiting in TDR, which is
   lost, as on the chip. The firmware writes DR through USART_SendData or with a plain store
   (pack_coordination.c and ascii_protocol.c do), which I cannot trap, so DR holds 0xFFFF, a
   value no 9-bit frame has, and I look for a store (periph_usart_sync): at every USART
   function, every time interrupts are delivered (which includes every __enable_irq), after
   each interrupt handler and after the tasks have run. Two plain stores with none of those
   between them would count as one; the firmware never does that.

   The time of a write. A write from a task counts at the current millisecond. A write from the
   USART's own interrupt handler counts at the time of the event that raised the interrupt, as
   the chip runs the handler a few microseconds after it. So the transmit interrupt keeps the
   bytes of a frame back to back: USART3's TXE handler refills TDR while a byte shifts, and
   USART1's TC handler starts the next byte at the moment the last one ended.

   Interrupts. A USART's interrupt is raised whenever an enabled source (RXNE or ORE with
   RXNEIE, TC, TXE, IDLE) is set by an event, by a write or by enabling it. After the handler
   returns it is raised again if a source is still set, as the chip's level-sensitive line
   would; more than LIVELOCK_LIMIT times in one millisecond aborts the run.

   Resets. Nothing written after a reset request (SYSRESETREQ, the window watchdog) goes out,
   and a reset stops a byte that is still shifting: sim_usart_recv only gives bytes whose stop
   bit has ended. sim_boot clears the lines, the queues and the logs.

   The RS485 direction pins (PB2 for USART3, PA8 for USART1) are only recorded: a byte goes
   out whatever their level. On the battery a byte sent with the driver off would not reach the
   bus; the firmware raises the pin before it sends.

   Busy waits. serial_send spins while its port is busy (serial.c:361), and only the port's
   interrupt ends the spin. The link wraps it (--wrap=serial_send): while the port is busy,
   __wrap_serial_send moves battery time on 1 ms at a time with clock_spin_ms, which ticks the
   models and takes interrupts but runs no task, as on the chip, and then calls the real
   serial_send. The spin guard (SIM_SPIN_LIMIT_MS) stops a spin that would never end. */
#include <stdio.h>
#include <stdlib.h>
#include "periph.h"
#include "periph_internal.h"
#include "stdperiph_types.h"

#define USARTS 5
#define SR 0x00u
#define DR 0x04u
#define BRR 0x08u
#define CR1 0x0Cu
#define CR2 0x10u
#define CR3 0x14u
#define SR_ERRORS 0x0Fu /* PE, FE, NE, ORE */
#define SR_ORE 0x08u
#define SR_IDLE 0x10u
#define SR_RXNE 0x20u
#define SR_TC 0x40u
#define SR_TXE 0x80u
#define SR_LBD 0x100u
#define SR_CTS 0x200u
/* The status bits software can clear (rc_w0); TXE and the error bits are read-only. */
#define SR_CLEARABLE (SR_CTS | SR_LBD | SR_TC | SR_RXNE)
#define CR1_RE 0x0004u
#define CR1_TE 0x0008u
#define CR1_RXNEIE 0x0020u
#define CR1_UE 0x2000u
#define DR_IDLE 0xFFFFu

#define CYCLES_PER_MS 72000u
#define CORE_HZ 72000000u
#define LINE_BYTE 75000u /* 10 bits at 9600 baud, in cycles: what the inverter sends at */
#define QUEUE 2048       /* bytes on the line to one USART */
#define TX_LOG 4096      /* bytes sent, kept per USART */
#define LIVELOCK_LIMIT 1000
#define NEVER UINT64_MAX

static const uint32_t usart_base[USARTS] = {0x40013800u, 0x40004400u, 0x40004800u, 0x40004C00u,
                                            0x40005000u};
static const int usart_irq[USARTS] = {37, 38, 39, 52, 53};
static const uint32_t usart_pclk[USARTS] = {72000000u, 36000000u, 36000000u, 36000000u,
                                            36000000u};

struct usart {
    /* receiving: the bytes on the line, each with the time its stop bit ends */
    uint8_t rx_byte[QUEUE];
    uint64_t rx_due[QUEUE];
    unsigned rx_head, rx_count;
    uint64_t rx_line_free; /* when the last queued byte ends */
    uint16_t rdr;
    /* sending */
    int tdr_full;
    uint16_t tdr;
    int shifting;
    uint64_t shift_end;
    uint64_t irq_time; /* the time of what last raised the interrupt */
    unsigned livelock;
    /* the bytes sent, oldest first, with the cycle each started and ended */
    uint8_t log_byte[TX_LOG];
    uint64_t log_start[TX_LOG], log_end[TX_LOG];
    unsigned log_head, log_count;
    uint64_t dir_rise_ms; /* last rise of the RS485 direction pin, NEVER if none */
};
static struct usart port[USARTS];

/* No byte event of any USART is due before this cycle. It is lowered whenever an event is
   queued and worked out again after events are handled, so the run loop can pass over the
   USARTs in the many milliseconds with nothing on any line. */
static uint64_t earliest = NEVER;

static void note_due(uint64_t t) {
    if (t < earliest)
        earliest = t;
}

static void find_earliest(void) {
    earliest = NEVER;
    for (int i = 0; i < USARTS; i++) {
        if (port[i].rx_count)
            note_due(port[i].rx_due[port[i].rx_head]);
        if (port[i].shifting)
            note_due(port[i].shift_end);
    }
}

static int usart_index(uint32_t base) {
    for (int i = 0; i < USARTS; i++)
        if (usart_base[i] == base)
            return i;
    fprintf(stderr, "usart: 0x%08X is not USART1 to UART5\n", (unsigned)base);
    abort();
}

static int usart_number(const char *who, int usart) {
    if (usart < 1 || usart > USARTS) {
        fprintf(stderr, "%s: no USART%d\n", who, usart);
        abort();
    }
    return usart - 1;
}

static uint64_t now_cycles(void) { return sim_now_ms() * CYCLES_PER_MS; }

/* When a write from code that runs now counts: the raising event's time inside this USART's
   own handler, else the current millisecond. */
static uint64_t stamp(int i) {
    return clock_current_irq() == usart_irq[i] ? port[i].irq_time : now_cycles();
}

/* One byte on the transmit side, from BRR: 10 bits of BRR APB clocks each. */
static uint64_t byte_cycles(int i) {
    uint32_t brr = REG(usart_base[i] + BRR) & 0xFFFFu;
    if (!brr)
        return LINE_BYTE;
    return 10ull * brr * (CORE_HZ / usart_pclk[i]);
}

static int reset_requested(void) { return sim_reset_reason() || periph_reset_request(); }

static void update_irq(int i, uint64_t t) {
    uint32_t base = usart_base[i];
    uint32_t sr = REG(base + SR), cr1 = REG(base + CR1);
    if (!(cr1 & CR1_UE))
        return;
    /* RXNEIE, TCIE, TXEIE and IDLEIE sit at the same bit as their flag; RXNEIE covers ORE */
    if ((sr & cr1 & (SR_RXNE | SR_TC | SR_TXE | SR_IDLE)) ||
        ((cr1 & CR1_RXNEIE) && (sr & SR_ORE))) {
        port[i].irq_time = t;
        sim_irq_raise(usart_irq[i]);
    }
}

/* The pack-to-pack bus of a stack (stack.c), or NULL: told of every byte USART1 starts to
   send, with the cycles its start bit starts and its stop bit ends. */
void (*periph_usart1_on_send)(uint8_t byte, uint64_t start, uint64_t end);

static void start_shift(int i, uint16_t value, uint64_t t) {
    struct usart *u = &port[i];
    if (reset_requested())
        return;
    unsigned at = (u->log_head + u->log_count) % TX_LOG;
    if (u->log_count == TX_LOG)
        u->log_head = (u->log_head + 1) % TX_LOG; /* the oldest is forgotten */
    else
        u->log_count++;
    u->log_byte[at] = (uint8_t)value;
    u->log_start[at] = t;
    u->shifting = 1;
    u->shift_end = t + byte_cycles(i);
    note_due(u->shift_end);
    u->log_end[at] = u->shift_end;
    if (i == 0 && periph_usart1_on_send)
        periph_usart1_on_send((uint8_t)value, t, u->shift_end);
}

/* A write to DR at time t. */
static void write_tdr(int i, uint16_t value, uint64_t t) {
    struct usart *u = &port[i];
    uint32_t base = usart_base[i];
    if (reset_requested())
        return;
    if ((REG(base + CR1) & (CR1_UE | CR1_TE)) != (CR1_UE | CR1_TE))
        return; /* the transmitter is off */
    REG(base + SR) &= ~SR_TC;
    if (!u->shifting && !u->tdr_full) {
        start_shift(i, value, t);
        REG(base + SR) |= SR_TXE;
    } else {
        u->tdr = value; /* replaces a byte still waiting, as on the chip */
        u->tdr_full = 1;
        REG(base + SR) &= ~SR_TXE;
    }
    update_irq(i, t);
}

/* Picks up a plain store to DR. */
static void sync_dr(int i, uint64_t t) {
    uint32_t base = usart_base[i];
    uint32_t dr = REG(base + DR) & 0xFFFFu;
    if (dr == DR_IDLE)
        return;
    REG(base + DR) = DR_IDLE;
    write_tdr(i, (uint16_t)(dr & 0x1FFu), t);
}

/* Called whenever interrupts are delivered, so it reads the five data registers at their
   constant addresses, which costs a load each. */
#define DR_WORD(i) (*(volatile uint32_t *)(uintptr_t)(USART_BASE_##i + DR))
#define USART_BASE_0 0x40013800u
#define USART_BASE_1 0x40004400u
#define USART_BASE_2 0x40004800u
#define USART_BASE_3 0x40004C00u
#define USART_BASE_4 0x40005000u
void periph_usart_sync(void) {
    if ((DR_WORD(0) & DR_WORD(1) & DR_WORD(2) & DR_WORD(3) & DR_WORD(4) & 0xFFFFu) == DR_IDLE)
        return;
    for (int i = 0; i < USARTS; i++)
        if ((REG(usart_base[i] + DR) & 0xFFFFu) != DR_IDLE)
            sync_dr(i, stamp(i));
}

/* Handles this USART's earliest event due by upto, if any. Returns 1 if it handled one. */
static int next_event(int i, uint64_t upto) {
    struct usart *u = &port[i];
    uint32_t base = usart_base[i];
    uint64_t rx_t = u->rx_count ? u->rx_due[u->rx_head] : NEVER;
    uint64_t tx_t = u->shifting ? u->shift_end : NEVER;
    if (rx_t <= tx_t && rx_t <= upto) {
        uint8_t byte = u->rx_byte[u->rx_head];
        u->rx_head = (u->rx_head + 1) % QUEUE;
        u->rx_count--;
        if ((REG(base + CR1) & (CR1_UE | CR1_RE)) != (CR1_UE | CR1_RE))
            return 1; /* the receiver is off: the byte passes by */
        if (REG(base + SR) & SR_RXNE) {
            REG(base + SR) |= SR_ORE;
        } else {
            u->rdr = byte;
            REG(base + SR) |= SR_RXNE;
        }
        update_irq(i, rx_t);
        return 1;
    }
    if (tx_t <= upto) {
        u->shifting = 0;
        if (u->tdr_full) {
            u->tdr_full = 0;
            start_shift(i, u->tdr, tx_t);
            REG(base + SR) |= SR_TXE;
        } else {
            REG(base + SR) |= SR_TC;
        }
        update_irq(i, tx_t);
        return 1;
    }
    return 0;
}

void periph_usart_boot(void) {
    for (int i = 0; i < USARTS; i++) {
        struct usart *u = &port[i];
        REG(usart_base[i] + SR) = SR_TXE | SR_TC;
        REG(usart_base[i] + DR) = DR_IDLE;
        u->rx_head = u->rx_count = 0;
        u->rx_line_free = 0;
        u->rdr = 0;
        u->tdr_full = u->shifting = 0;
        u->irq_time = 0;
        u->livelock = 0;
        u->log_head = u->log_count = 0;
        u->dir_rise_ms = NEVER;
    }
    earliest = NEVER;
}

void periph_usart_tick_ms(void) {
    periph_usart_sync();
    for (int i = 0; i < USARTS; i++)
        port[i].livelock = 0;
    uint64_t now = now_cycles();
    if (now < earliest)
        return;
    for (int i = 0; i < USARTS; i++)
        next_event(i, now);
    find_earliest();
}

int periph_usart_drain(void) {
    uint64_t now = now_cycles();
    if (now < earliest)
        return 0;
    int any = 0;
    for (int i = 0; i < USARTS; i++)
        any |= next_event(i, now);
    find_earliest();
    return any;
}

/* The number of milliseconds after now_ms that pass with no byte event: an event at cycle T is
   handled at the first tick at or after T. */
uint64_t periph_usart_quiet_ms(uint64_t now_ms) {
    static uint64_t for_earliest = NEVER, first_tick = NEVER; /* the last division's result */
    if (earliest == NEVER)
        return NEVER;
    if (earliest != for_earliest) {
        for_earliest = earliest;
        first_tick = (earliest + CYCLES_PER_MS - 1) / CYCLES_PER_MS;
    }
    return first_tick > now_ms ? first_tick - now_ms - 1 : 0;
}

/* After an interrupt handler: its plain stores, and the level of the line it served. */
void periph_usart_irq_done(int irqn) {
    for (int i = 0; i < USARTS; i++) {
        if (usart_irq[i] != irqn)
            continue;
        struct usart *u = &port[i];
        sync_dr(i, u->irq_time);
        if (++u->livelock > LIVELOCK_LIMIT) {
            fprintf(stderr,
                    "usart: USART%d's interrupt was taken more than %d times at %llu ms; its "
                    "handler leaves an enabled source set\n",
                    i + 1, LIVELOCK_LIMIT, (unsigned long long)sim_now_ms());
            abort();
        }
        update_irq(i, u->irq_time);
    }
    periph_usart_sync();
}

/* PB2 and PA8, the RS485 driver enables of USART3 and USART1. */
void periph_usart_pins(int gpio_port, uint16_t before, uint16_t after) {
    uint16_t rose = (uint16_t)(~before & after);
    if (gpio_port == 1 && (rose & 0x0004u))
        port[2].dir_rise_ms = sim_now_ms();
    if (gpio_port == 0 && (rose & 0x0100u))
        port[0].dir_rise_ms = sim_now_ms();
}

/* ---- the StdPeriph functions ---- */

void USART_Init(uint32_t base, const USART_InitTypeDef *init) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    REG(base + CR2) = (REG(base + CR2) & ~0x3000u) | init->USART_StopBits;
    REG(base + CR1) = (REG(base + CR1) & ~0x160Cu) | init->USART_WordLength |
                      init->USART_Parity | init->USART_Mode;
    REG(base + CR3) = (REG(base + CR3) & ~0x300u) | init->USART_HardwareFlowControl;
    if (init->USART_BaudRate)
        REG(base + BRR) = (usart_pclk[i] + init->USART_BaudRate / 2) / init->USART_BaudRate;
}

void USART_Cmd(uint32_t base, uint32_t state) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    if (state & 0xFFu)
        REG(base + CR1) |= CR1_UE;
    else
        REG(base + CR1) &= ~CR1_UE;
}

/* The interrupt code: bits 5 to 7 pick the control register (1 CR1, 2 CR2, 3 CR3), bits 0 to
   4 the enable bit, bits 8 to 15 the status bit. */
static uint32_t enable_reg(uint32_t base, uint32_t it) {
    uint32_t which = (it >> 5) & 7u;
    return base + (which == 1 ? CR1 : which == 2 ? CR2 : CR3);
}

void USART_ITConfig(uint32_t base, uint32_t it, uint32_t state) {
    int i = usart_index(base);
    uint64_t t = stamp(i);
    sync_dr(i, t);
    uint32_t reg = enable_reg(base, it), bit = 1u << (it & 0x1Fu);
    if (state & 0xFFu) {
        REG(reg) |= bit;
        update_irq(i, t);
    } else {
        REG(reg) &= ~bit;
    }
}

uint32_t USART_GetITStatus(uint32_t base, uint32_t it) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    uint32_t enabled = REG(enable_reg(base, it)) & (1u << (it & 0x1Fu));
    uint32_t flag = REG(base + SR) & (1u << ((it >> 8) & 0x1Fu));
    return enabled && flag;
}

uint32_t USART_GetFlagStatus(uint32_t base, uint32_t flag) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    return (REG(base + SR) & flag & 0xFFFFu) != 0;
}

void USART_ClearFlag(uint32_t base, uint32_t flag) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    REG(base + SR) &= ~(flag & SR_CLEARABLE);
}

void USART_ClearITPendingBit(uint32_t base, uint32_t it) {
    int i = usart_index(base);
    sync_dr(i, stamp(i));
    REG(base + SR) &= ~((1u << ((it >> 8) & 0x1Fu)) & SR_CLEARABLE);
}

uint32_t USART_ReceiveData(uint32_t base) {
    int i = usart_index(base);
    REG(base + SR) &= ~(SR_RXNE | SR_ERRORS);
    return port[i].rdr & 0x1FFu;
}

void USART_SendData(uint32_t base, uint32_t data) {
    int i = usart_index(base);
    uint64_t t = stamp(i);
    sync_dr(i, t);
    write_tdr(i, (uint16_t)(data & 0x1FFu), t);
}

/* ---- the outside (sim.h) ---- */

void sim_usart_send(int usart, const uint8_t *bytes, size_t n) {
    int i = usart_number("sim_usart_send", usart);
    struct usart *u = &port[i];
    if (u->rx_count + n > QUEUE) {
        fprintf(stderr, "sim_usart_send: USART%d has more than %d bytes on the line\n", usart,
                QUEUE);
        abort();
    }
    uint64_t t = u->rx_line_free > now_cycles() ? u->rx_line_free : now_cycles();
    for (size_t k = 0; k < n; k++) {
        t += LINE_BYTE;
        unsigned at = (u->rx_head + u->rx_count) % QUEUE;
        u->rx_byte[at] = bytes[k];
        u->rx_due[at] = t;
        u->rx_count++;
        note_due(t);
    }
    u->rx_line_free = t;
}

/* A byte from another pack on the stack's bus (stack.c): it lands at the first tick at or
   after due, the cycle its stop bit ends, as a byte from sim_usart_send does. The queue is
   kept in the order bytes come, which is time order but for two packs that collide. */
void periph_usart_rx_at(int usart, uint8_t byte, uint64_t due) {
    struct usart *u = &port[usart_number("periph_usart_rx_at", usart)];
    if (u->rx_count == QUEUE) {
        fprintf(stderr, "periph_usart_rx_at: USART%d has more than %d bytes on the line\n",
                usart, QUEUE);
        abort();
    }
    unsigned at = (u->rx_head + u->rx_count) % QUEUE;
    u->rx_byte[at] = byte;
    u->rx_due[at] = due;
    u->rx_count++;
    note_due(due);
    if (due > u->rx_line_free)
        u->rx_line_free = due;
}

size_t sim_usart_recv(int usart, uint8_t *buf, size_t max, uint64_t *start_us) {
    struct usart *u = &port[usart_number("sim_usart_recv", usart)];
    uint64_t now = now_cycles();
    size_t n = 0;
    while (n < max && u->log_count && u->log_end[u->log_head] <= now) {
        buf[n] = u->log_byte[u->log_head];
        if (start_us)
            start_us[n] = u->log_start[u->log_head] / (CYCLES_PER_MS / 1000u);
        n++;
        u->log_head = (u->log_head + 1) % TX_LOG;
        u->log_count--;
    }
    return n;
}

void sim_usart_queue_rx(int usart, uint8_t byte) { sim_usart_send(usart, &byte, 1); }

size_t sim_usart_take_tx(int usart, uint8_t *buf, size_t max) {
    return sim_usart_recv(usart, buf, max, NULL);
}

void sim_inverter_send(const uint8_t *bytes, size_t n) { sim_usart_send(3, bytes, n); }

size_t sim_inverter_recv(uint8_t *buf, size_t max, uint64_t *first_byte_ms) {
    struct usart *u = &port[2];
    uint64_t first = u->log_count ? u->log_start[u->log_head] / CYCLES_PER_MS : 0;
    size_t n = sim_usart_recv(3, buf, max, NULL);
    if (n && first_byte_ms)
        *first_byte_ms = first;
    return n;
}

uint64_t sim_inverter_line_free_us(void) {
    uint64_t now = now_cycles(), free = port[2].rx_line_free;
    return (free > now ? free : now) / (CYCLES_PER_MS / 1000u);
}

uint64_t sim_rs485_dir_high_ms(void) { return port[2].dir_rise_ms; }

/* ---- serial_send's busy wait ---- */

/* serial_tx_queues (serial.c): four packed nine-byte queues; byte 0 of each is busy. */
extern volatile uint8_t serial_tx_queues[];
void __real_serial_send(int port_index, uint8_t *data, unsigned short length);

void __wrap_serial_send(int port_index, uint8_t *data, unsigned short length) {
    unsigned spun = 0;
    while (port_index >= 0 && port_index < 4 && serial_tx_queues[9 * port_index] == 1)
        if (!clock_spin_ms("serial_send", ++spun))
            return;
    __real_serial_send(port_index, data, length);
}
