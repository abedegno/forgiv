/* clock.c: battery time, the boot and the run loop (clock.h).

   Each millisecond of battery time: SysTick fires if the firmware has started it, then any
   raised interrupt is delivered, then the tasks run until every one waits. Interrupts raised
   while tasks run are delivered when the tasks next all wait, still in the same millisecond,
   and tasks they make ready run straight after. So a handler never cuts into a task here,
   where on the battery it can; the firmware's tasks do not rely on that, since a handler only
   marks a task ready and the switch waits for the running task to wait anyway. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "host_tables.h"
#include "memory.h"
#include "rtos_port.h"

#define SYSTICK_CTRL 0xE000E010u
#define SYSTICK_LOAD 0xE000E014u
#define SYSTICK_ENABLE_AND_INTERRUPT 3u
#define SYSTICK_COUNTFLAG (1u << 16)

/* The interrupt vectors the firmware has handlers for, by STM32F105 vector number. */
#define IRQ_COUNT 68
void EXTI0_IRQHandler(void), EXTI1_IRQHandler(void), EXTI4_IRQHandler(void),
    ADC1_2_IRQHandler(void), TIM2_IRQHandler(void), TIM3_IRQHandler(void),
    TIM4_IRQHandler(void), USART1_IRQHandler(void), USART2_IRQHandler(void),
    USART3_IRQHandler(void), RTCAlarm_IRQHandler(void), UART4_IRQHandler(void),
    OTG_FS_IRQHandler(void), SysTick_Handler(void);
static void (*const irq_handler[IRQ_COUNT])(void) = {
    [6] = EXTI0_IRQHandler,   [7] = EXTI1_IRQHandler,    [10] = EXTI4_IRQHandler,
    [18] = ADC1_2_IRQHandler, [28] = TIM2_IRQHandler,    [29] = TIM3_IRQHandler,
    [30] = TIM4_IRQHandler,   [37] = USART1_IRQHandler,  [38] = USART2_IRQHandler,
    [39] = USART3_IRQHandler, [41] = RTCAlarm_IRQHandler, [52] = UART4_IRQHandler,
    [67] = OTG_FS_IRQHandler,
};

extern unsigned int SystemCoreClock;

static uint64_t now_ms;
static uint32_t ticks32;
static int clock_set;
static unsigned char irq_pending[IRQ_COUNT];
static int any_irq_pending;

/* RAM as the binary loaded it: zero, plus each C global's initial value. sim_boot puts it
   back, as a power-on and the chip's start-up code would. The firmware globals that have no
   at comment live in the host's data instead; their loaded values are kept too. */
static unsigned char ram_image[SIM_RAM_SIZE];
static unsigned char *outside_image;

__attribute__((constructor(101))) static void keep_loaded_image(void) {
    memcpy(ram_image, sim_ram(SIM_RAM_BASE), SIM_RAM_SIZE);
    size_t total = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++)
        total += sim_fw_data_table[i].size;
    outside_image = malloc(total ? total : 1);
    if (!outside_image)
        abort();
    size_t at = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++) {
        memcpy(outside_image + at, sim_fw_data_table[i].addr, sim_fw_data_table[i].size);
        at += sim_fw_data_table[i].size;
    }
}

static void restore_loaded_image(void) {
    memcpy(sim_ram(SIM_RAM_BASE), ram_image, SIM_RAM_SIZE);
    size_t at = 0;
    for (unsigned i = 0; i < sim_fw_data_table_count; i++) {
        memcpy(sim_fw_data_table[i].addr, outside_image + at, sim_fw_data_table[i].size);
        at += sim_fw_data_table[i].size;
    }
    memset((void *)sim_reg(SIM_PERIPH_BASE), 0, SIM_PERIPH_SIZE);
    memset((void *)sim_reg(SIM_SCS_BASE), 0, SIM_SCS_SIZE);
}

void sim_clock_init(uint64_t start_ms) {
    now_ms = start_ms;
    ticks32 = (uint32_t)start_ms;
    clock_set = 1;
}

uint64_t sim_now_ms(void) { return now_ms; }
uint32_t sim_ticks32(void) { return ticks32; }
const struct sim_stats *sim_stats(void) { return &sim_stats_data; }

void sim_boot(int version) {
    if (version != SIM_FW_VERSION) {
        fprintf(stderr, "sim_boot: this binary runs firmware %d, not %d\n", SIM_FW_VERSION,
                version);
        abort();
    }
    restore_loaded_image();
    if (sim_memory_init() != 0) {
        fprintf(stderr, "sim_boot: the start-up copy table leaves RAM\n");
        abort();
    }
    if (!clock_set)
        sim_clock_init(0);
    clock_set = 0; /* the next boot starts from 0 unless the test sets the clock again */
    memset(&sim_stats_data, 0, sizeof sim_stats_data);
    memset(irq_pending, 0, sizeof irq_pending);
    any_irq_pending = 0;
    port_boot();
}

void sim_irq_raise(int irqn) {
    if (irqn < 0 || irqn >= IRQ_COUNT || !irq_handler[irqn]) {
        fprintf(stderr, "sim_irq_raise: the firmware has no handler for interrupt %d\n", irqn);
        abort();
    }
    irq_pending[irqn] = 1;
    any_irq_pending = 1;
}

/* Lowest vector number first, so the order never depends on anything but the raises. */
static void deliver_irqs(void) {
    if (port_irq_masked()) {
        fprintf(stderr, "sim: interrupts are masked while every task waits\n");
        abort();
    }
    while (any_irq_pending) {
        any_irq_pending = 0;
        for (int i = 0; i < IRQ_COUNT; i++) {
            if (irq_pending[i]) {
                irq_pending[i] = 0;
                irq_handler[i]();
            }
        }
    }
}

static void systick(void) {
    volatile uint32_t *ctrl = sim_reg(SYSTICK_CTRL);
    if ((*ctrl & SYSTICK_ENABLE_AND_INTERRUPT) != SYSTICK_ENABLE_AND_INTERRUPT)
        return;
    uint32_t reload = *sim_reg(SYSTICK_LOAD) + 1;
    if (reload != SystemCoreClock / 1000) {
        fprintf(stderr, "sim: SysTick reload %u is not 1 ms at %u Hz\n", (unsigned)reload,
                SystemCoreClock);
        abort();
    }
    *ctrl |= SYSTICK_COUNTFLAG;
    sim_stats_data.systicks++;
    SysTick_Handler();
}

static void run_until_all_wait(void) {
    for (;;) {
        deliver_irqs();
        if (!port_task_ready())
            return;
        port_run_tasks();
    }
}

void sim_run_ms(uint64_t ms) {
    if (!port_started()) {
        fprintf(stderr, "sim_run_ms: call sim_boot first\n");
        abort();
    }
    run_until_all_wait(); /* the first task OSStart chose, at the boot instant */
    for (uint64_t i = 0; i < ms; i++) {
        now_ms++;
        ticks32++;
        systick();
        run_until_all_wait();
    }
}

void *sim_code_address(uint32_t thumb_addr) {
    uint32_t addr = thumb_addr & ~1u;
    unsigned lo = 0, hi = sim_code_table_count;
    while (lo < hi) {
        unsigned mid = (lo + hi) / 2;
        if (sim_code_table[mid].addr < addr)
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo < sim_code_table_count && sim_code_table[lo].addr == addr)
        return sim_code_table[lo].fn;
    fprintf(stderr, "sim_code_address: no firmware function at 0x%08X\n", (unsigned)thumb_addr);
    abort();
}
