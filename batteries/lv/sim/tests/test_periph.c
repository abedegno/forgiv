/* test_periph.c: the peripheral models, the interrupt order and the reset paths. Built once per
   firmware version, linked with the firmware. Addresses are from the at comments. */
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "clock.h"
#include "helpers.h"
#include "memory.h"
#include "periph.h"
#include "testmain.h"

#if SIM_FW_VERSION == 3020
#define PACK_ADDRESS 0x20000163u            /* pack_address, ascii_protocol.c */
#define RAW_TEMPERATURE_SAMPLES 0x200011A8u /* raw_temperature_samples, measurement_protection.c */
#define ADC_DMA_BUF 0x20003BBAu             /* adc_dma_buf, board_peripherals.c */
#else
#define PACK_ADDRESS 0x20000167u
#define RAW_TEMPERATURE_SAMPLES 0x200011C0u
#define ADC_DMA_BUF 0x20003BD2u
#endif
#define G_20000052 0x20000052u /* runtime_task's boot-loader request, runtime.c */

#define USART3_SR 0x40004800u
#define USART_SR_RXNE 0x20u
#define SCB_AIRCR 0xE000ED0Cu
#define WWDG_CR 0x40002C00u
#define BKP_DR1 4 /* the firmware's BKP_ReadBackupRegister(4) */

static uint16_t ram16(uint32_t addr) {
    uint16_t v;
    memcpy(&v, sim_ram(addr), 2);
    return v;
}
static uint64_t passes(int task) { return sim_stats()->task_passes[task]; }
uint32_t RTC_GetCounter(void);

TEST(tim4_drives_soft_timers_at_40hz) {
    /* 72 MHz / 100 / 18001: one TIM4 update every 25.0014 ms, plus the one the chip raises at
       once because TIM_TimeBaseInit sets UG. */
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(10000);
    CHECK_RANGE(count_calls("runtime_timers_tick"), 399, 401);
}

TEST(pack_address_from_pb12_to_pb15) {
    sim_gpio_in('B', 13, 0);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(1000);
    CHECK_EQ(*sim_ram(PACK_ADDRESS), 2);
    sim_gpio_in('B', 13, -1);
    sim_gpio_in('B', 15, 0);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(1000);
    CHECK_EQ(*sim_ram(PACK_ADDRESS), 4);
    sim_gpio_in('B', 15, -1);
    sim_boot(SIM_FW_VERSION); /* none low: the pull-ups read high */
    sim_run_ms(1000);
    CHECK_EQ(*sim_ram(PACK_ADDRESS), 0);
}

TEST(adc_buffer_reaches_firmware) {
    sim_adc_set_code(1, 2000);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(2000);
    CHECK_EQ(ram16(ADC_DMA_BUF + 2), 2000);
    CHECK_EQ(ram16(RAW_TEMPERATURE_SAMPLES), 2000); /* ADC1_2_IRQHandler copies index 1 there */
    sim_adc_set_code(1, 0);
}

TEST(adc_conversions_at_tim3_rate) {
    /* 72 MHz / 200 / 73 = 4931.5 conversions a second, 98 or 99 in each 20 ms AFE tick. */
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(1000);
    long long first = count_calls("ADC1_2_IRQHandler");
    sim_run_ms(1000);
    CHECK_RANGE(count_calls("ADC1_2_IRQHandler") - first, 4931, 4932);
    first = count_calls("ADC1_2_IRQHandler");
    sim_run_ms(20);
    CHECK_RANGE(count_calls("ADC1_2_IRQHandler") - first, 98, 99);
}

/* A queued byte lands one frame time (1.04 ms) after it starts, so at the second millisecond
   tick. USART3_IRQHandler reads SR directly before it takes the byte, and 0x7E, which is not
   an address, sends coordination_receive_byte to state 6. */
extern volatile unsigned short rx_state;
TEST(usart_sr_reads_see_the_model) {
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(100);
    CHECK_EQ(*sim_reg(USART3_SR) & USART_SR_RXNE, 0);
    sim_usart_queue_rx(3, 0x7E);
    CHECK_EQ(*sim_reg(USART3_SR) & USART_SR_RXNE, 0);
    sim_run_ms(1);
    CHECK_EQ(rx_state, 0);
    sim_run_ms(1); /* USART3_IRQHandler reads the byte, which clears RXNE */
    CHECK_EQ(*sim_reg(USART3_SR) & USART_SR_RXNE, 0);
    CHECK_EQ(rx_state, 6);
}

static char writes[64];
static int write_count;
static void record_write(char port, uint16_t pins, int level) {
    if (port == 'C' && pins == 0x200 && write_count < 63)
        writes[write_count++] = level ? 'H' : 'L';
}

TEST(gpio_outputs_and_write_callback) {
    write_count = 0;
    sim_on_gpio_write(record_write);
    sim_boot(SIM_FW_VERSION);
    sim_on_gpio_write(NULL);
    CHECK_EQ(sim_gpio_out('C', 9), 1);  /* board_initialize_pc9 drives it high */
    CHECK_EQ(sim_gpio_out('B', 8), 1);  /* board_initialize_pb8 */
    CHECK_EQ(sim_gpio_out('C', 13), 0); /* board_initialize_pc13 drives it low */
    CHECK_EQ(write_count, 1);
    CHECK_EQ(writes[0], 'H');
    CHECK_EQ(*sim_reg(0x4001100Cu) & 0x200, 0x200); /* GPIOC ODR holds the same */
}

TEST(rtc_counts_battery_seconds) {
    sim_bkp_set(BKP_DR1, 0xA5A5); /* a battery whose RTC already runs */
    sim_clock_init(1700000000123ull);
    sim_boot(SIM_FW_VERSION);
    CHECK_EQ(RTC_GetCounter(), 1700000000u);
    sim_run_ms(876);
    CHECK_EQ(RTC_GetCounter(), 1700000000u);
    sim_run_ms(1);
    CHECK_EQ(RTC_GetCounter(), 1700000001u);
    sim_run_ms(10000);
    CHECK_EQ(RTC_GetCounter(), 1700000011u);
}

TEST(rtc_first_boot_sets_2017) {
    /* BKP DR1 starts at 0, so RTC_Init resets the backup domain, sets 2017-03-01 02:03:04
       (1488333784) and writes the mark. */
    sim_clock_init(1700000000000ull);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(10000);
    CHECK_EQ(*sim_reg(0x40006C04u) & 0xFFFF, 0xA5A5);
    CHECK_RANGE(RTC_GetCounter(), 1488333784u, 1488333784u + 10);
}

TEST(rtc_counter_wraps) {
    /* The RTC seconds counter is the firmware's only 32-bit clock. It passes 0xFFFFFFFF 10 s
       in, inside the measured window, and the task rates do not change. */
    sim_bkp_set(BKP_DR1, 0xA5A5);
    sim_clock_init((0xFFFFFFFFull - 9) * 1000);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(5000);
    uint64_t control = passes(0), afe = passes(1);
    sim_run_ms(10000);
    CHECK_EQ(RTC_GetCounter(), 5);
    CHECK_RANGE(passes(0) - control, 1992, 1996); /* 10 s at 5 ms, less the 34 ms of
                                                      EEPROM waits at 14.18 s: 1994 measured
                                                      (see test_boot.c) */
    CHECK_RANGE(passes(1) - afe, 495, 505);       /* 10 s at 20 ms */
}

TEST(aircr_write_ends_the_run) {
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(100);
    CHECK(sim_reset_reason() == NULL);
    *sim_reg(SCB_AIRCR) = 0x05FA0004;
    sim_run_ms(100);
    CHECK_EQ(sim_now_ms(), 100);
    CHECK(sim_reset_reason() && strcmp(sim_reset_reason(), "aircr") == 0);
    sim_boot(SIM_FW_VERSION);
    CHECK(sim_reset_reason() == NULL);
}

TEST(wwdg_write_ends_the_run) {
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(50);
    *sim_reg(WWDG_CR) = 0x80; /* what the 0x50 service command writes */
    sim_run_ms(10);
    CHECK_EQ(sim_now_ms(), 50);
    CHECK(sim_reset_reason() && strcmp(sim_reset_reason(), "wwdg") == 0);
}

/* The reset paths in the firmware write AIRCR inside a task and then execute a DSB. */
static uint64_t reset_at;
static void reset_from_task(char port, uint16_t pins, int level) {
    (void)level;
    if (port == 'C' && pins == 0x20 && sim_now_ms() >= 300 && !reset_at) {
        reset_at = sim_now_ms();
        *sim_reg(SCB_AIRCR) = (*sim_reg(SCB_AIRCR) & 0x700) | 0x05FA0004;
        sim_dsb();
        CHECK(0); /* never reached: the reset leaves the task */
    }
}

TEST(aircr_reset_inside_a_task) {
    reset_at = 0;
    sim_boot(SIM_FW_VERSION);
    sim_on_gpio_write(reset_from_task);
    sim_run_ms(1000);
    sim_on_gpio_write(NULL);
    CHECK(reset_at >= 300);
    CHECK_EQ(sim_now_ms(), reset_at);
    CHECK(sim_reset_reason() && strcmp(sim_reset_reason(), "aircr") == 0);
    uint64_t now = sim_now_ms();
    sim_run_ms(10); /* the run stays ended until the next boot */
    CHECK_EQ(sim_now_ms(), now);
}

TEST(bootloader_request_ends_the_run) {
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(100);
    *sim_ram(G_20000052) = 1;
    sim_run_ms(1000);
    CHECK(sim_reset_reason() && strcmp(sim_reset_reason(), "bootloader") == 0);
    CHECK(sim_now_ms() < 1100);
}

/* Ruling 17: an interrupt raised while a task runs is taken at the next unmask, before
   OS_Sched picks the next task. The AFE task (priority 1) writes the AFE chip select (PC5).
   At that moment the test makes runtime_task (priority 3) ready and pulls PB4 low, which
   raises EXTI4. EXTI4_IRQHandler's first write (PD2 low) stands for an interrupt handler
   that readies control_task (priority 0). control_task must run before runtime_task. */
void os_flags_post_isr(unsigned short prio, unsigned short flags);
extern unsigned short os_task_dly_idx; /* OSPrioCur: the running task's priority */
static int stage, switches[8], switch_count;
static void inject(char port, uint16_t pins, int level) {
    if (stage == 1 && port == 'C' && pins == 0x20 && level == 0 && sim_now_ms() >= 3000 &&
        os_task_dly_idx == 1) {
        stage = 2;
        os_flags_post_isr(3, 1);
        sim_gpio_in('B', 4, 0);
    } else if (stage == 2 && port == 'D' && pins == 0x4 && level == 0) {
        stage = 3;
        os_flags_post_isr(0, 1);
    }
}
static void record_switch(int from, int to) {
    (void)from;
    if (stage >= 2 && switch_count < 8)
        switches[switch_count++] = to;
}

TEST(interrupt_readies_task_before_the_next_choice) {
    stage = 0;
    switch_count = 0;
    sim_boot(SIM_FW_VERSION);
    sim_on_gpio_write(inject);
    sim_on_task_switch(record_switch);
    stage = 1;
    sim_run_ms(4000);
    sim_on_gpio_write(NULL);
    sim_on_task_switch(NULL);
    sim_gpio_in('B', 4, -1);
    CHECK_EQ(stage, 3);
    CHECK(switch_count >= 2);
    CHECK_EQ(switches[0], 0);
}

/* Ruling 18: a task that never waits for long within one millisecond stops the run. Here every
   AFE chip select write posts the AFE task's own flag, so its wait always returns at once. */
static void flood(char port, uint16_t pins, int level) {
    (void)level;
    if (port == 'C' && pins == 0x20 && sim_now_ms() >= 1000 && os_task_dly_idx == 1)
        os_flags_post_isr(1, 1);
}
static void run_flooded(void) {
    sim_boot(SIM_FW_VERSION);
    sim_on_gpio_write(flood);
    sim_run_ms(2000);
}

TEST(runaway_task_is_stopped) {
    CHECK_EQ(sim_test_dies(run_flooded), SIGABRT);
}

TEST(sixty_seconds_speed) {
    struct timespec t0, t1;
    sim_boot(SIM_FW_VERSION);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    sim_run_ms(60000);
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double wall = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("     60 s of battery time in %.2f s wall (%.0f simulated seconds per second)\n", wall,
           60.0 / wall);
    CHECK(sim_reset_reason() == NULL);
}

/* Sending through the TXE interrupt. USART3_IRQHandler clears TXE's pending bit and then
   coordination_transmit_interrupt checks TXE again before it writes DR, so clearing must leave
   TXE set (it is read-only on the chip). A Modbus read of one register from the inverter side, once
   coordination_poll runs (about 14 s after boot), gets a reply from address 1 with function 3
   and a correct CRC. UART4's ASCII replies take the same path, but they wait for the AFE
   calibration, which needs Task 5's measuring chip. */
static uint16_t modbus_crc(const uint8_t *p, size_t n) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1) ? (uint16_t)((crc >> 1) ^ 0xA001) : (uint16_t)(crc >> 1);
    }
    return crc;
}

TEST(usart3_reply_goes_out_through_txe) {
    uint8_t request[8] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x01};
    uint16_t crc = modbus_crc(request, 6);
    request[6] = (uint8_t)crc;
    request[7] = (uint8_t)(crc >> 8);
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(16000);
    uint8_t out[256];
    (void)sim_usart_take_tx(3, out, sizeof out);
    for (int i = 0; i < 8; i++)
        sim_usart_queue_rx(3, request[i]);
    sim_run_ms(500);
    size_t n = sim_usart_take_tx(3, out, sizeof out);
    CHECK_EQ(n, 7); /* address, function, byte count 2, one register, CRC */
    CHECK_EQ(out[0], 0x01);
    CHECK_EQ(out[1], 0x03);
    CHECK_EQ(out[2], 2);
    if (n >= 2)
        CHECK_EQ(modbus_crc(out, n - 2), out[n - 2] | (out[n - 1] << 8));
}
