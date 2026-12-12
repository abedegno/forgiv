/* periph_usart_min.c: the least of USART1 to UART5 that the firmware's interrupt handlers need,
   for Task 7 to build its byte timing on.

   Status bits live in SR at the real address, so the handlers' direct SR reads see them.
   Receiving: sim_usart_queue_rx queues bytes; one moves into the receive register when it is
   empty (at once, then at most one each millisecond), setting RXNE. USART_ReceiveData takes it
   and clears RXNE. Sending: the firmware writes DR, through USART_SendData or directly
   (pack_coordination.c and ascii_protocol.c do). I cannot trap a direct store, so DR holds
   0xFFFF, a value no 9-bit frame has, while the transmitter is idle; at the next millisecond a
   different value means a byte went out, which sets TC. So a reply goes out at one byte a
   millisecond, close to the 1.04 ms a byte takes at 9600 baud. sim_usart_take_tx gives the bytes
   back for tests. TXE always reads set: it is read-only, so USART_ClearFlag and
   USART_ClearITPendingBit clear only the bits the chip lets software clear (CTS, LBD, TC,
   RXNE). The pace of one byte a millisecond comes from when the interrupt is raised (at the
   millisecond tick, and when the firmware enables it), not from TXE.

   Each millisecond, and whenever the firmware enables an interrupt, the USART's interrupt is
   raised if an enabled source (RXNE, TXE, TC, IDLE) is set. */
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
#define SR_IDLE 0x10u
#define SR_LBD 0x100u
#define SR_CTS 0x200u
/* The status bits software can clear (rc_w0); TXE and the error bits are read-only. */
#define SR_CLEARABLE (SR_CTS | SR_LBD | SR_TC | SR_RXNE)
#define TX_LOG 256
#define SR_RXNE 0x20u
#define SR_TC 0x40u
#define SR_TXE 0x80u
#define CR1_UE 0x2000u
#define DR_IDLE 0xFFFFu
#define QUEUE 512

static const uint32_t usart_base[USARTS] = {0x40013800u, 0x40004400u, 0x40004800u, 0x40004C00u,
                                            0x40005000u};
static const int usart_irq[USARTS] = {37, 38, 39, 52, 53};
static const uint32_t usart_pclk[USARTS] = {72000000u, 36000000u, 36000000u, 36000000u,
                                            36000000u};

struct rx_queue {
    uint8_t bytes[QUEUE];
    unsigned head, count;
};
static struct rx_queue rx[USARTS];
static uint16_t rx_data[USARTS];

/* The bytes sent since the last sim_usart_take_tx, for tests until Task 7's port. */
struct tx_log {
    uint8_t bytes[TX_LOG];
    unsigned count;
};
static struct tx_log tx[USARTS];

static int usart_index(uint32_t base) {
    for (int i = 0; i < USARTS; i++)
        if (usart_base[i] == base)
            return i;
    fprintf(stderr, "usart: 0x%08X is not USART1 to UART5\n", (unsigned)base);
    abort();
}

static void update_irq(int i) {
    uint32_t base = usart_base[i];
    uint32_t sr = REG(base + SR), cr1 = REG(base + CR1);
    /* RXNEIE, TCIE, TXEIE and IDLEIE sit at the same bit as their flag */
    if (sr & cr1 & (SR_RXNE | SR_TC | SR_TXE | SR_IDLE))
        sim_irq_raise(usart_irq[i]);
}

static void receive_next(int i) {
    uint32_t base = usart_base[i];
    struct rx_queue *q = &rx[i];
    if (!q->count || (REG(base + SR) & SR_RXNE))
        return;
    rx_data[i] = q->bytes[q->head];
    q->head = (q->head + 1) % QUEUE;
    q->count--;
    REG(base + SR) |= SR_RXNE;
}

void periph_usart_boot(void) {
    for (int i = 0; i < USARTS; i++) {
        REG(usart_base[i] + SR) = SR_TXE | SR_TC;
        REG(usart_base[i] + DR) = DR_IDLE;
        rx[i].head = rx[i].count = 0;
        tx[i].count = 0;
        rx_data[i] = 0;
    }
}

void periph_usart_tick_ms(void) {
    for (int i = 0; i < USARTS; i++) {
        uint32_t base = usart_base[i];
        if ((REG(base + DR) & 0xFFFFu) != DR_IDLE) {
            if (tx[i].count < TX_LOG)
                tx[i].bytes[tx[i].count++] = (uint8_t)REG(base + DR);
            REG(base + DR) = DR_IDLE; /* the byte has gone out */
            REG(base + SR) |= SR_TC | SR_TXE;
        }
        receive_next(i);
        if (REG(base + CR1) & CR1_UE)
            update_irq(i);
    }
}

void USART_Init(uint32_t base, const USART_InitTypeDef *init) {
    int i = usart_index(base);
    REG(base + CR2) = (REG(base + CR2) & ~0x3000u) | init->USART_StopBits;
    REG(base + CR1) = (REG(base + CR1) & ~0x160Cu) | init->USART_WordLength |
                      init->USART_Parity | init->USART_Mode;
    REG(base + CR3) = (REG(base + CR3) & ~0x300u) | init->USART_HardwareFlowControl;
    if (init->USART_BaudRate)
        REG(base + BRR) = (usart_pclk[i] + init->USART_BaudRate / 2) / init->USART_BaudRate;
}

void USART_Cmd(uint32_t base, uint32_t state) {
    (void)usart_index(base);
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
    uint32_t reg = enable_reg(base, it), bit = 1u << (it & 0x1Fu);
    if (state & 0xFFu) {
        REG(reg) |= bit;
        update_irq(i);
    } else {
        REG(reg) &= ~bit;
    }
}

uint32_t USART_GetITStatus(uint32_t base, uint32_t it) {
    (void)usart_index(base);
    uint32_t enabled = REG(enable_reg(base, it)) & (1u << (it & 0x1Fu));
    uint32_t flag = REG(base + SR) & (1u << ((it >> 8) & 0x1Fu));
    return enabled && flag;
}

uint32_t USART_GetFlagStatus(uint32_t base, uint32_t flag) {
    (void)usart_index(base);
    return (REG(base + SR) & flag & 0xFFFFu) != 0;
}

void USART_ClearFlag(uint32_t base, uint32_t flag) {
    (void)usart_index(base);
    REG(base + SR) &= ~(flag & SR_CLEARABLE);
}

void USART_ClearITPendingBit(uint32_t base, uint32_t it) {
    (void)usart_index(base);
    REG(base + SR) &= ~((1u << ((it >> 8) & 0x1Fu)) & SR_CLEARABLE);
}

uint32_t USART_ReceiveData(uint32_t base) {
    int i = usart_index(base);
    REG(base + SR) &= ~SR_RXNE;
    return rx_data[i] & 0x1FFu;
}

void USART_SendData(uint32_t base, uint32_t data) {
    (void)usart_index(base);
    REG(base + DR) = data & 0x1FFu;
    REG(base + SR) &= ~SR_TC;
}

void sim_usart_queue_rx(int usart, uint8_t byte) {
    if (usart < 1 || usart > USARTS) {
        fprintf(stderr, "sim_usart_queue_rx: no USART%d\n", usart);
        abort();
    }
    int i = usart - 1;
    struct rx_queue *q = &rx[i];
    if (q->count == QUEUE) {
        fprintf(stderr, "sim_usart_queue_rx: USART%d queue full\n", usart);
        abort();
    }
    q->bytes[(q->head + q->count) % QUEUE] = byte;
    q->count++;
    receive_next(i);
    if (REG(usart_base[i] + CR1) & CR1_UE)
        update_irq(i);
}

size_t sim_usart_take_tx(int usart, uint8_t *buf, size_t max) {
    if (usart < 1 || usart > USARTS) {
        fprintf(stderr, "sim_usart_take_tx: no USART%d\n", usart);
        abort();
    }
    struct tx_log *t = &tx[usart - 1];
    size_t n = t->count < max ? t->count : max;
    for (size_t k = 0; k < n; k++)
        buf[k] = t->bytes[k];
    t->count = 0;
    return n;
}
