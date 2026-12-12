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

/* The whole updates and the remainder of clocks that one millisecond brings, for the last
   period and clock seen, so the run loop divides only when they change (armv5te has no divide
   instruction, and a 64-bit one is a library call). */
static uint64_t step_period[TIMERS];
static uint32_t step_clocks[TIMERS], step_updates[TIMERS], step_rest[TIMERS];

void periph_timer_tick_ms(void) {
    uint32_t per_ms = SystemCoreClock / 1000u;
    for (int i = 0; i < TIMERS; i++) {
        uint32_t base = base_of(i);
        if (!(REG(base + CR1) & CR1_CEN))
            continue;
        uint64_t period = (uint64_t)((REG(base + PSC) & 0xFFFFu) + 1u) *
                          ((REG(base + ARR) & 0xFFFFu) + 1u);
        if (period != step_period[i] || per_ms != step_clocks[i]) {
            step_period[i] = period;
            step_clocks[i] = per_ms;
            step_updates[i] = (uint32_t)(per_ms / period);
            step_rest[i] = (uint32_t)(per_ms % period);
            clocks[i] %= period;
        }
        clocks[i] += step_rest[i];
        due[i] += step_updates[i];
        if (clocks[i] >= period) {
            clocks[i] -= period;
            due[i]++;
        }
        /* TIM3 starts the ADC scans; with batching on they are owed, not raised */
        if (i == 1 && due[i] && periph_adc_batch_add(due[i]))
            due[i] = 0;
    }
    raise_next();
}

int periph_timer_drain(void) { return raise_next(); }

/* Quiet milliseconds (clock.c's skipping): how many milliseconds from now bring no update of
   any running timer, TIM3's apart if they can go to the ADC batch (UINT64_MAX if none runs);
   0 if an update is still owed this millisecond or a timer's period changed since its last
   tick. periph_timer_skip moves the timers on by that many: the clocks, and TIM3's updates to
   the batch. */
uint64_t periph_timer_quiet_ms(void) {
    uint32_t per_ms = SystemCoreClock / 1000u;
    uint64_t quiet = UINT64_MAX;
    for (int i = 0; i < TIMERS; i++) {
        uint32_t base = base_of(i);
        if (due[i])
            return 0;
        if (!(REG(base + CR1) & CR1_CEN))
            continue;
        uint64_t period = (uint64_t)((REG(base + PSC) & 0xFFFFu) + 1u) *
                          ((REG(base + ARR) & 0xFFFFu) + 1u);
        if (period != step_period[i] || per_ms != step_clocks[i] || clocks[i] >= period)
            return 0;
        if (i == 1) {
            if (!periph_adc_batch_add(0))
                return 0;
            continue;
        }
        uint64_t gap = period - clocks[i] + per_ms - 1;
        uint64_t left = (gap >> 32 ? gap / per_ms : (uint32_t)gap / per_ms) - 1;
        if (left < quiet)
            quiet = left;
    }
    return quiet;
}

void periph_timer_skip(uint64_t ms) {
    uint32_t per_ms = SystemCoreClock / 1000u;
    for (int i = 0; i < TIMERS; i++) {
        if (!(REG(base_of(i) + CR1) & CR1_CEN))
            continue;
        uint64_t total = clocks[i] + ms * per_ms, period = step_period[i], updates;
        if (!(total >> 32) && !(period >> 32)) { /* a 32-bit division is much cheaper here */
            updates = (uint32_t)total / (uint32_t)period;
            clocks[i] = (uint32_t)total - (uint32_t)updates * (uint32_t)period;
        } else {
            updates = total / period;
            clocks[i] = total % period;
        }
        if (i == 1)
            (void)periph_adc_batch_add((uint32_t)updates);
    }
}
