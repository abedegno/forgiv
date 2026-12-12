/* periph_timer.c: the general-purpose timers TIM2 to TIM5 (update interrupt only).

   A timer counts SystemCoreClock / 1000 timer clocks each millisecond (the APB1 timers run at
   72 MHz) and overflows every (PSC + 1) x (ARR + 1) of them. I keep the remainder from one
   millisecond to the next, so the long-run rate is exact: TIM3 (199, 72) gives 4931.5 updates a
   second and TIM4 (99, 18000) one every 25.0014 ms. Each update sets UIF and, with UIE on,
   raises the timer's interrupt. The updates of one millisecond are raised one at a time, and
   the run loop takes each interrupt before the next is raised, so the firmware's handlers run
   as many times as on the chip and in the same order. Their spread inside the millisecond is
   lost, which no handler can see: none reads a clock.

   ST's TIM_TimeBaseInit ends by writing UG to EGR, which sets UIF at once. So, as on the chip,
   each timer's interrupt is pending as soon as the firmware enables it, and its handler runs
   once when the firmware unmasks interrupts in board_initialize_interrupts. */
#include <stdio.h>
#include <stdlib.h>
#include "periph_internal.h"
#include "stdperiph_types.h"

#define TIMERS 4
#define TIM2_BASE 0x40000000u /* TIM3 to TIM5 follow at 0x400 steps */
#define CR1 0x00u
#define DIER 0x0Cu
#define SR 0x10u
#define EGR 0x14u
#define CNT 0x24u
#define PSC 0x28u
#define ARR 0x2Cu
#define CR1_CEN 1u
#define UIF 1u

static const int timer_irq[TIMERS] = {28, 29, 30, 50};
static uint64_t clocks[TIMERS];   /* timer clocks since the last update */
static uint32_t due[TIMERS];      /* updates of this millisecond not yet raised */

static int timer_index(uint32_t base) {
    uint32_t i = (base - TIM2_BASE) / 0x400u;
    if (base < TIM2_BASE || (base - TIM2_BASE) % 0x400u != 0 || i >= TIMERS) {
        fprintf(stderr, "timer: 0x%08X is not TIM2 to TIM5\n", (unsigned)base);
        abort();
    }
    return (int)i;
}

static uint32_t base_of(int i) { return TIM2_BASE + 0x400u * (uint32_t)i; }

static void raise_if_enabled(int i) {
    uint32_t base = base_of(i);
    if (REG(base + SR) & REG(base + DIER) & UIF)
        sim_irq_raise(timer_irq[i]);
}

void periph_timer_boot(void) {
    for (int i = 0; i < TIMERS; i++) {
        clocks[i] = 0;
        due[i] = 0;
    }
}

void TIM_TimeBaseInit(uint32_t base, const TIM_TimeBaseInitTypeDef *init) {
    int i = timer_index(base);
    /* CR1: counter mode (DIR, CMS) and clock division (CKD) */
    REG(base + CR1) = (REG(base + CR1) & ~0x3F0u) | init->TIM_CounterMode | init->TIM_ClockDivision;
    REG(base + ARR) = init->TIM_Period;
    REG(base + PSC) = init->TIM_Prescaler;
    REG(base + EGR) = 1;   /* UG: reload the prescaler now */
    REG(base + SR) |= UIF; /* which the update event flags */
    REG(base + CNT) = 0;
    clocks[i] = 0;
}

void TIM_Cmd(uint32_t base, uint32_t state) {
    (void)timer_index(base);
    if (state & 0xFFu)
        REG(base + CR1) |= CR1_CEN;
    else
        REG(base + CR1) &= ~CR1_CEN;
}

void TIM_ITConfig(uint32_t base, uint32_t it, uint32_t state) {
    int i = timer_index(base);
    if (state & 0xFFu) {
        REG(base + DIER) |= it & 0xFFFFu;
        raise_if_enabled(i);
    } else {
        REG(base + DIER) &= ~(it & 0xFFFFu);
    }
}

void TIM_ClearFlag(uint32_t base, uint32_t flag) {
    (void)timer_index(base);
    REG(base + SR) &= ~(flag & 0xFFFFu);
}

static int raise_next(void) {
    int raised = 0;
    for (int i = 0; i < TIMERS; i++) {
        if (!due[i])
            continue;
        due[i]--;
        REG(base_of(i) + SR) |= UIF;
        raise_if_enabled(i);
        raised = 1;
    }
    return raised;
}

void periph_timer_tick_ms(void) {
    uint32_t per_ms = SystemCoreClock / 1000u;
    for (int i = 0; i < TIMERS; i++) {
        uint32_t base = base_of(i);
        if (!(REG(base + CR1) & CR1_CEN))
            continue;
        uint64_t period = (uint64_t)((REG(base + PSC) & 0xFFFFu) + 1u) *
                          ((REG(base + ARR) & 0xFFFFu) + 1u);
        clocks[i] += per_ms;
        due[i] += (uint32_t)(clocks[i] / period);
        clocks[i] %= period;
    }
    raise_next();
}

int periph_timer_drain(void) { return raise_next(); }
