/* test_measurement.c: the measuring chip and pack models, read back through the firmware's own
   conversions. Built once per firmware version, linked with the firmware. */
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <time.h>
#include "clock.h"
#include "fw_readers.h"
#include "helpers.h"
#include "pack_model.h"
#include "periph.h"
#include "testmain.h"

/* Firmware globals some tests look at beyond fw_readers.h: the substitution threshold
   (measurement_protection_settings[4] A) and result, and the calibration the model assumes. The
   link puts each name at its at comment address. */
extern unsigned short measurement_protection_settings[];
extern unsigned short adc_reference_scale, cell_adc_reference_scale, current_adc_options;
extern float positive_current_scale, negative_current_scale, pack_voltage_scale;
extern unsigned short primary_current_zero, secondary_current_zero;
extern float measurement_current;
extern float secondary_current_reading;
#if SIM_FW_VERSION >= 3022
extern unsigned char current_substitution_active;
#endif

static uint16_t cells[SIM_PACK_CELLS];

static void set_temps_all(int16_t dC) {
    int16_t t[SIM_PACK_TEMPS];
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        t[i] = dC;
    sim_pack_set_temps(t);
}

static void boot_with_cells(uint16_t mV) {
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        cells[i] = mV;
    sim_pack_set_cells(cells);
    sim_pack_set_current(0);
    set_temps_all(250);
    sim_boot(SIM_FW_VERSION);
}

static void set_cell(int i, uint16_t mV) {
    cells[i] = mV;
    sim_pack_set_cells(cells);
}

TEST(calibration_completes) {
    boot_with_cells(3300);
    sim_run_ms(5000);
    CHECK(fw_afe_ready());
    CHECK_RANGE(fw_afe_gain(), 9, 11);
    CHECK_RANGE(fw_afe_zero(), 1100, 1400);
    /* The model's amplifier: gain 10 and zero 1250, after the firmware's own arithmetic. */
    CHECK(fw_afe_gain() == 10.0f);
    CHECK_EQ(fw_afe_zero(), 1250);
}

TEST(cells_read_back) {
    boot_with_cells(3300);
    set_cell(4, 3350);
    set_cell(9, 3212);
    sim_run_ms(30000);
    CHECK_EQ(fw_cell_count(), 16);
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        CHECK_RANGE(fw_cell_mV(i), cells[i] - 2, cells[i] + 2);
    /* The ADC's own pack voltage input (index 7) carries the sum of the cells. */
    int32_t sum = 0;
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        sum += cells[i];
    CHECK_RANGE(fw_pack_mV(), sum - 20, sum + 20);
}

TEST(current_reads_back) {
    boot_with_cells(3300);
    sim_pack_set_current(20000);
    sim_run_ms(10000);
    CHECK_RANGE(fw_current_mA(), 19900, 20100);
    sim_pack_set_current(-50000);
    sim_run_ms(2000);
    CHECK_RANGE(fw_current_mA(), -50100, -49900);
    sim_pack_set_current(-3000);
    sim_run_ms(2000);
    CHECK_RANGE(fw_current_mA(), -3100, -2900);
}

static int output_writes, output_mismatches;
static void check_outputs(char port, uint16_t pins, int level) {
    (void)level;
    if (!((port == 'B' && (pins & 0x8)) || (port == 'C' && (pins & 0x100)) ||
          (port == 'D' && (pins & 0x4))))
        return;
    output_writes++;
    int discharge = sim_gpio_out('C', 8) | sim_gpio_out('D', 2);
    if (sim_pack()->discharge_on != discharge || sim_pack()->charge_on != sim_gpio_out('B', 3))
        output_mismatches++;
}

TEST(outputs_follow_the_switch_pins) {
    /* PB3 is the charge switch, PC8 or PD2 the discharge switch (control_update_power_outputs;
       host/pack_model.c says why).
       The struct must agree with the pins at every write. Since the EEPROM model the firmware
       loads real limits and closes both switches itself once start-up is over; I also pull
       PB4 low, so the writes of EXTI4_IRQHandler (it sets PC8 and clears PD2 and PB3) are
       checked too. */
    boot_with_cells(3300);
    output_writes = output_mismatches = 0;
    sim_on_gpio_write(check_outputs);
    sim_run_ms(12000);
    sim_gpio_in('B', 4, 0);
    sim_run_ms(1);
    int discharge_seen = sim_pack()->discharge_on;
    sim_gpio_in('B', 4, -1);
    sim_run_ms(2000);
    sim_on_gpio_write(NULL);
    CHECK(discharge_seen);
    CHECK(output_writes > 100);
    CHECK_EQ(output_mismatches, 0);
}

TEST(high_current_uses_secondary_on_3022) {
    /* 3022 (measurement_update_current, measurement_protection.c:918-947) puts the secondary
       reading in place of the primary only when the primary is above
       measurement_protection_settings[4] A while the secondary reads under 10 A: a guard
       against a primary that reads high, not a range switch. The model's two inputs measure the
       same current, so above the threshold the secondary agrees, there is no substitution, and
       the reading still matches within 1 %. 3020 has no substitution. */
    boot_with_cells(3300);
    sim_run_ms(10000);
    int32_t threshold = measurement_protection_settings[4] * 1000;
    int32_t amps = threshold + 5000;
    printf("     substitution threshold %d mA, test current %d mA\n", (int)threshold, (int)amps);
    sim_pack_set_current(amps);
    sim_run_ms(200);
    CHECK_RANGE(fw_current_mA(), amps - amps / 100, amps + amps / 100);
    CHECK_RANGE(secondary_current_reading, amps - amps / 100, amps + amps / 100);
#if SIM_FW_VERSION >= 3022
    CHECK_EQ(current_substitution_active, 0);
#endif
    sim_pack_set_current(0);
}

TEST(temperatures_read_back) {
    /* protection_cycle converts the temperatures every 400 ms once control's 1000 start-up
       passes are over, about 9.2 s after boot. */
    boot_with_cells(3300);
    sim_run_ms(10000);
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        CHECK_RANGE(fw_temp_dC(i), 248, 252);
    int16_t t[SIM_PACK_TEMPS] = {-100, 0, 451, 600, 333};
    sim_pack_set_temps(t);
    sim_run_ms(2000);
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        CHECK_RANGE(fw_temp_dC(i), t[i] - 2, t[i] + 2);
    set_temps_all(250);
}

TEST(balancing_mask_is_seen) {
    boot_with_cells(3400);
    set_cell(4, 3500);
    /* afe_update_balancing switches the mask on for 25 AFE ticks and off for up to 25, so I
       watch it every 20 ms rather than look once. */
    uint16_t seen = 0;
    int first_ms = -1, agreed = 1;
    for (int ms = 0; ms < 60000; ms += 20) {
        sim_run_ms(20);
        uint16_t m = sim_pack()->balance_mask;
        if (m && first_ms < 0)
            first_ms = ms + 20;
        seen |= m;
        agreed &= m == fw_balance_mask();
    }
    printf("     balancing first seen at %d ms\n", first_ms);
    CHECK(seen & (1u << 4));
    CHECK_EQ(seen, 1u << 4);
    CHECK(agreed);
}

TEST(sixty_seconds_speed) {
    boot_with_cells(3300);
    sim_pack_set_current(5000);
    struct timespec a, b;
    clock_gettime(CLOCK_MONOTONIC, &a);
    sim_run_ms(60000);
    clock_gettime(CLOCK_MONOTONIC, &b);
    double wall = (double)(b.tv_sec - a.tv_sec) + (double)(b.tv_nsec - a.tv_nsec) / 1e9;
    printf("     60 s of battery time with the pack model in %.2f s wall (%.0f simulated seconds "
           "per second)\n", wall, 60.0 / wall);
    CHECK(sim_reset_reason() == NULL);
    sim_pack_set_current(0);
}
TEST(firmware_calibration_is_the_models) {
    /* pack_model.c inverts the conversions with the firmware's default calibration, and the
       firmware's current zeros come out 0 because no current flows while it estimates them. */
    boot_with_cells(3300);
    sim_run_ms(15000);
    CHECK_EQ(adc_reference_scale, 3300);
    CHECK_EQ(cell_adc_reference_scale, 3300);
    CHECK_EQ(current_adc_options, 0);
    CHECK(positive_current_scale == 1.0f);
    CHECK(negative_current_scale == 1.0f);
    CHECK(pack_voltage_scale == 1.0f);
    CHECK_EQ(primary_current_zero, 0);
    CHECK_EQ(secondary_current_zero, 0);
}

extern unsigned char positive_current_activity_latch;
extern unsigned short positive_current_activity_ticks;

TEST(current_back_to_zero) {
    /* A trimmed sum of exactly 0 makes measurement_update_current skip its update; at 0 A the
       model's sum alternates +1 and -1 (pack_model.c), so the reading stays within 1 mA and
       changes sign, with no bias for the firmware's sign-sensitive logic. */
    boot_with_cells(3300);
    sim_pack_set_current(5000);
    sim_run_ms(10000);
    CHECK_RANGE(fw_current_mA(), 4950, 5050);
    sim_pack_set_current(0);
    sim_run_ms(1000);
    int positive = 0, negative = 0, outside = 0;
    for (int ms = 0; ms < 3000; ms += 5) {
        sim_run_ms(5);
        positive += measurement_current > 0.0f;
        negative += measurement_current < 0.0f;
        outside += measurement_current > 1.0f || measurement_current < -1.0f;
    }
    CHECK_EQ(outside, 0);
    CHECK(positive > 100);
    CHECK(negative > 100);
}

TEST(no_positive_current_latch_at_rest) {
    /* protection_track_positive_current (protection_cycle, every 100 ms) records event 10 after
       600 passes in a row with measurement_current above 0. At rest its count must keep falling
       back to 0 and the latch must stay clear, here over 70 s. */
    boot_with_cells(3300);
    int max_ticks = 0;
    for (int ms = 0; ms < 70000; ms += 100) {
        sim_run_ms(100);
        if (positive_current_activity_ticks > max_ticks)
            max_ticks = positive_current_activity_ticks;
    }
    CHECK_EQ(positive_current_activity_latch, 0);
    CHECK_RANGE(max_ticks, 0, 5);
}

static int hex_value(const uint8_t *p, int digits) {
    int v = 0;
    for (int i = 0; i < digits; i++) {
        int c = p[i];
        v = v * 16 + (c >= 'A' ? c - 'A' + 10 : c - '0');
    }
    return v;
}

TEST(uart4_ascii_analog_values) {
    /* control_task serves UART4 only once the measuring chip is calibrated
       (control_tasks.c:1089). Command 42 for pack 1: the reply carries this pack's cell
       voltages (ascii_append_analog_values). The frame checksum is the negated 16-bit sum of
       the characters after '~' (serial.c, ascii_frame_checksum_valid); E002 is an INFO of two
       characters with its length checksum. */
    boot_with_cells(3300);
    set_cell(3, 3456);
    sim_run_ms(12000);
    const char *body = "25014642E00201";
    uint16_t sum = 0;
    for (const char *p = body; *p; p++)
        sum = (uint16_t)(sum + (uint8_t)*p);
    char frame[32];
    snprintf(frame, sizeof frame, "~%s%04X\r", body, (unsigned)(uint16_t)(~sum + 1));
    uint8_t out[256];
    (void)sim_usart_take_tx(4, out, sizeof out);
    for (const char *p = frame; *p; p++)
        sim_usart_queue_rx(4, (uint8_t)*p);
    sim_run_ms(1000);
    size_t n = sim_usart_take_tx(4, out, sizeof out);
    CHECK(n > 19 + 4 * SIM_PACK_CELLS);
    if (n <= 19 + 4 * SIM_PACK_CELLS)
        return;
    CHECK_EQ(out[0], '~');
    CHECK_EQ(out[n - 1], '\r');
    CHECK_EQ(hex_value(out + 7, 2), 0);  /* RTN: normal */
    CHECK_EQ(hex_value(out + 15, 2), 1); /* the pack address asked for */
    CHECK_EQ(hex_value(out + 17, 2), SIM_PACK_CELLS);
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        CHECK_RANGE(hex_value(out + 19 + 4 * i, 4), cells[i] - 2, cells[i] + 2);
    uint16_t reply_sum = 0;
    for (size_t i = 1; i + 5 < n; i++)
        reply_sum = (uint16_t)(reply_sum + out[i]);
    CHECK_EQ(hex_value(out + n - 5, 4), (uint16_t)(~reply_sum + 1));
}
