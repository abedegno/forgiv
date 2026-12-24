/* test_inverter_port.c: the inverter's RS485 port (USART3, Modbus slave) at 9600 baud byte
   timing, and the USART model under it. Built once per firmware version, linked with the
   firmware. Everything goes through the public API in sim.h, except a few firmware globals
   (the link puts each at its at comment address) and the StdPeriph calls the USART model
   defines, which the model tests drive directly.

   A byte at 9600 8N1 is 10 bits, 1.0417 ms, which is 75000 cycles of the 72 MHz core. */
#include <signal.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "helpers.h"
#include "sim.h"
#include "testmain.h"

#define BYTE_US (10000000.0 / 9600.0) /* 1041.67 us */

/* coordination_receive_byte's state (pack_coordination.c): 0 waits for an address, 6 is the
   sink a byte that is not an address leads to. */
extern volatile unsigned short rx_state;
/* measurement_protection.c: the capacity in 10 mAh, loaded from settings word 6. */
extern float remaining_capacity;
/* The StdPeriph functions of the USART model (usart_model.c), under ST's names. */
void USART_Init(uint32_t base, const void *init);
void USART_Cmd(uint32_t base, uint32_t state);
void USART_SendData(uint32_t base, uint32_t data);
uint32_t USART_GetFlagStatus(uint32_t base, uint32_t flag);
uint32_t USART_ReceiveData(uint32_t base);
/* serial.c: queues length bytes on port 0 (USART1) to 3 (UART4); spins while the port is
   busy (serial.c:361). */
void serial_send(int port, uint8_t *data, unsigned short length);

#define USART1_BASE 0x40013800u
#define USART2_BASE 0x40004400u
#define SR_ORE 0x08u
#define SR_RXNE 0x20u
#define SR_TC 0x40u
#define SR_TXE 0x80u

static uint16_t modbus_crc(const uint8_t *p, size_t n) {
    uint16_t crc = 0xFFFF;
    for (size_t i = 0; i < n; i++) {
        crc ^= p[i];
        for (int b = 0; b < 8; b++)
            crc = (crc & 1) ? (uint16_t)((crc >> 1) ^ 0xA001) : (uint16_t)(crc >> 1);
    }
    return crc;
}

static int crc_ok(const uint8_t *p, size_t n) {
    return n >= 3 && modbus_crc(p, n - 2) == (p[n - 2] | (p[n - 1] << 8));
}

/* A Modbus request: address, function, two 16-bit fields (start and count, or register and
   value), CRC low byte first. */
static void request(uint8_t *out, uint8_t addr, uint8_t fn, uint16_t a, uint16_t b) {
    out[0] = addr;
    out[1] = fn;
    out[2] = (uint8_t)(a >> 8);
    out[3] = (uint8_t)a;
    out[4] = (uint8_t)(b >> 8);
    out[5] = (uint8_t)b;
    uint16_t crc = modbus_crc(out, 6);
    out[6] = (uint8_t)crc;
    out[7] = (uint8_t)(crc >> 8);
}

static uint16_t reg(const uint8_t *reply, int offset, int i) {
    return (uint16_t)(reply[offset + 2 * i] << 8 | reply[offset + 2 * i + 1]);
}

static void set_pack(void) {
    uint16_t cells[SIM_PACK_CELLS];
    int16_t temps[SIM_PACK_TEMPS];
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        cells[i] = 3300;
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        temps[i] = 200;
    sim_pack_set_cells(cells);
    sim_pack_set_current(0);
    sim_pack_set_temps(temps);
}

/* With the blank EEPROM every test starts with, control_task's first pass writes the defaults
   and ends at 4185 ms; coordination_poll runs from pass 2001 on (control_tasks.c:1107-1114,
   one pass each 5 ms), so the first request is served at about 14.2 s. I run 15 s, not the
   12 s of the plan, which leaves no room for those passes after the 4185 ms first one. */
#define READY_MS 15000
static void boot_ready(void) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(READY_MS);
    uint8_t junk[512];
    (void)sim_inverter_recv(junk, sizeof junk, NULL);
}

/* Sends n bytes from now, runs wait_ms and returns the bytes the battery sent in that time.
   *turn_us gets the time from the end of the request's last stop bit to the start of the
   reply's first byte, in microseconds; last_end_to_end_us the time from the end of the
   request's last stop bit to the end of the reply's last stop bit. */
static double last_end_to_end_us;
static size_t transact(const uint8_t *req, size_t n, uint8_t *reply, size_t max, uint64_t wait_ms,
                       double *turn_us) {
    uint64_t t0 = sim_now_ms();
    sim_inverter_send(req, n);
    sim_run_ms(wait_ms);
    uint64_t start_us[512];
    size_t got = sim_usart_recv(3, reply, max < 512 ? max : 512, start_us);
    double request_end_us = (double)t0 * 1000.0 + (double)n * BYTE_US;
    if (turn_us)
        *turn_us = got ? (double)start_us[0] - request_end_us : -1;
    last_end_to_end_us = got ? (double)start_us[got - 1] + BYTE_US - request_end_us : -1;
    return got;
}

/* The turnaround, as the inverter captures measure it: from the end of the request's last
   stop bit to the end of the reply's last stop bit, so it grows with the reply's length. The
   captures give 97 to 105 ms (p50 101 ms) for FC3 count 28 and p50 84 to 88 ms for FC4
   blocks; the simulator agrees.

   Where it comes from. control_task calls coordination_poll once a pass, every 5 ms. For a
   packet it waits 5 x os_task_delay(6) and os_task_delay(5), 35 ms, before the first byte
   (pack_coordination.c:591-598, :629-632); os_task_delay(idx, first, period) waits first ticks
   (os_time.c:61-71). With no valid packet the poll waits 6 x os_task_delay(5), 30 ms
   (:1022-1030), but only once: then it sets packet_timeout and returns at once until the next
   valid packet (:1019-1021). So a master that polls every 240 ms finds the poll returning at
   once, and the reply's first byte starts 35 to 40 ms after the request ends; the 61 bytes of
   an FC3 count 28 reply then take 63.5 ms, which gives 99 to 104 ms end to end. Only a request
   that lands inside the poll's one 30 ms wait, which starts a pass after the reply was queued,
   waits for its end, and starts its reply up to about 71 ms after it. */
#define END_TO_END_MIN_US 97000
#define END_TO_END_MAX_US 105000
#define TURN_MIN_US 35000
#define TURN_G3_MAX_US 41000
#define TURN_MAX_US 72000

TEST(fc3_full_poll) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 28);
    double turn;
    uint64_t sent_at = sim_now_ms();
    size_t n = transact(req, 8, reply, sizeof reply, 300, &turn);
    CHECK_EQ(n, 61);
    if (n != 61)
        return;
    CHECK_EQ(reply[0], 1);
    CHECK_EQ(reply[1], 3);
    CHECK_EQ(reply[2], 0x38);
    CHECK_EQ(reg(reply, 3, 0), 0x0065);
    CHECK(crc_ok(reply, n));
    CHECK_RANGE(last_end_to_end_us, END_TO_END_MIN_US, END_TO_END_MAX_US);
    CHECK_RANGE(turn, TURN_MIN_US, TURN_G3_MAX_US);
    CHECK(sim_rs485_dir_high_ms() > sent_at);
}

/* The reply's first byte goes out through the TXE interrupt: PB2 rises 5 ms before it
   (os_task_delay(5) after board_set_pb2(1), pack_coordination.c:629-631), and SysTick drops it
   two ticks after the last byte has moved into the shift register (stm32f10x_it.c:379-385),
   which is 1 to 2 ms after that byte started: just after its stop bit, or, if the byte started
   less than 0.04 ms before a tick, a little before its end. */
static uint64_t pb2_fell_ms;
static void watch_pb2(char gpio_port, uint16_t pins, int level) {
    if (gpio_port == 'B' && (pins & 4) && !level)
        pb2_fell_ms = sim_now_ms();
}

TEST(direction_pin_frames_the_reply) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 1);
    pb2_fell_ms = 0;
    sim_on_gpio_write(watch_pb2);
    sim_inverter_send(req, 8);
    sim_run_ms(300);
    sim_on_gpio_write(NULL);
    uint64_t first_ms;
    size_t n = sim_inverter_recv(reply, sizeof reply, &first_ms);
    CHECK_EQ(n, 7);
    uint64_t rise = sim_rs485_dir_high_ms();
    CHECK(rise < first_ms);
    CHECK_RANGE(first_ms - rise, 5, 7);
    CHECK_EQ(sim_gpio_out('B', 2), 0);
    /* the reply starts on a tick, so its last stop bit ends 7 byte times later */
    double margin_us = (double)pb2_fell_ms * 1000 - ((double)first_ms * 1000 + 7 * BYTE_US);
    printf("     PB2 up %llu ms before the first byte, down %.0f us after the last stop bit\n",
           (unsigned long long)(first_ms - rise), margin_us);
    CHECK_RANGE(margin_us, -1000, 2000);
}

static void sort(double *v, int n) {
    for (int i = 1; i < n; i++)
        for (int j = i; j > 0 && v[j] < v[j - 1]; j--) {
            double x = v[j];
            v[j] = v[j - 1];
            v[j - 1] = x;
        }
}

/* The turnaround over 120 G3-like polls. A fixed 240 ms spacing meets control_task at the
   same point of its cycle every time, so I move each poll by 0 to 36 ms (13 ms steps modulo
   37) to sample the whole cycle, as a master's own jitter would. */
TEST(turnaround_over_120_polls) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 28);
    double t[120], e[120];
    int got = 0;
    for (int i = 0; i < 120; i++) {
        double turn;
        size_t n = transact(req, 8, reply, sizeof reply, 240 + (uint64_t)(i * 13 % 37), &turn);
        if (n == 61 && crc_ok(reply, n)) {
            e[got] = last_end_to_end_us;
            t[got++] = turn;
        }
    }
    CHECK_EQ(got, 120);
    if (!got)
        return;
    sort(t, got);
    sort(e, got);
    printf("     end to end over %d FC3 polls: min %.1f ms, median %.1f ms, max %.1f ms\n", got,
           e[0] / 1000, e[got / 2] / 1000, e[got - 1] / 1000);
    printf("     (first byte after: min %.1f ms, median %.1f ms, max %.1f ms)\n", t[0] / 1000,
           t[got / 2] / 1000, t[got - 1] / 1000);
    CHECK_RANGE(e[0], END_TO_END_MIN_US, END_TO_END_MAX_US);
    CHECK_RANGE(e[got - 1], END_TO_END_MIN_US, END_TO_END_MAX_US);
    CHECK_RANGE(t[0], TURN_MIN_US, TURN_G3_MAX_US);
    CHECK_RANGE(t[got - 1], TURN_MIN_US, TURN_G3_MAX_US);
    CHECK(t[got - 1] - t[0] > 3000); /* the phases cover the 5 ms pass */
}

/* A master that sends its next request as soon as a short reply ends lands inside the poll's
   one 30 ms wait, and waits for it. */
TEST(request_right_after_a_reply_waits_for_the_poll) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 1);
    double first, second;
    size_t n = transact(req, 8, reply, sizeof reply, 60, &first);
    CHECK_EQ(n, 7);
    n = transact(req, 8, reply, sizeof reply, 300, &second);
    CHECK_EQ(n, 7);
    printf("     turnaround %.1f ms, then %.1f ms for a request sent as the reply ended\n",
           first / 1000, second / 1000);
    CHECK_RANGE(first, TURN_MIN_US, TURN_G3_MAX_US);
    CHECK_RANGE(second, TURN_G3_MAX_US, TURN_MAX_US);
}

TEST(fc4_block1_header) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 4, 0, 21);
    size_t n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 4 + 42 + 2);
    if (n != 4 + 42 + 2)
        return;
    CHECK_EQ(reply[0], 1);
    CHECK_EQ(reply[1], 4);
    CHECK_EQ(reply[2], 0); /* the start address, not a byte count */
    CHECK_EQ(reply[3], 0);
    CHECK(crc_ok(reply, n));
    /* the captures give FC4 block p50 84 to 88 ms end to end; 48 bytes take 50 ms of it */
    CHECK_RANGE(last_end_to_end_us, 86000, 90000);
}

/* Slot 3 with one pack: the page is cleared, so every register is 0 except the seven
   temperatures, which are the record's 0 less 0xAAA (pack_coordination.c:791-805, :869-874):
   registers 11 to 15 and 56 and 57. */
TEST(fc4_empty_slot) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 3, 4, 0, 60);
    size_t n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 4 + 120 + 2);
    if (n != 4 + 120 + 2)
        return;
    CHECK_EQ(reply[0], 3);
    CHECK(crc_ok(reply, n));
    for (int i = 0; i < 60; i++) {
        int temperature = (i >= 11 && i <= 15) || i == 56 || i == 57;
        if (reg(reply, 4, i) != (temperature ? 0xF556 : 0))
            sim_test_fail(__FILE__, __LINE__, "slot 3 register", i, reg(reply, 4, i));
    }
}

TEST(fc6_reply_is_five_bytes) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 6, 1, 0); /* HR1 = 0: no heating bits, nothing switches */
    size_t n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 5);
    if (n != 5)
        return;
    CHECK_EQ(reply[0], 1);
    CHECK_EQ(reply[1], 6);
    CHECK_EQ(reply[2], 0);
    CHECK(crc_ok(reply, n));
}

/* FC4 with start 60 passes the page check, (60 / 60 + 1) * 60 >= 60 + 1, but only the first
   page fills the reply, so reply_length is never set (pack_coordination.c:759-764, :782,
   :882, and the "match:" note there). What it holds is whatever GCC's code for the firmware
   leaves in that register or stack slot; the memory image and the run are deterministic, so
   the result is the same every run, but it is the simulator's answer, not the battery's.
   This test pins what I observe: GCC's code leaves a value above 0xFD there, which the clip
   to 0xFD (pack_coordination.c:889-890) turns into 253, so 255 bytes go out: the header, 249
   bytes of chain_tx as earlier replies left it, and a CRC over all of it. That takes 266 ms,
   longer than a G3 waits. The battery's armcc code may leave something else. */
#define FC4_START_60_LENGTH 255
TEST(fc4_start_60_is_the_known_bug) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 4, 60, 1);
    size_t n = transact(req, 8, reply, sizeof reply, 400, NULL);
    printf("     FC4 start 60: %zu bytes back, header", n);
    for (size_t i = 0; i < n && i < 4; i++)
        printf(" %02X", reply[i]);
    printf("\n");
    CHECK_EQ(n, FC4_START_60_LENGTH);
    if (n < 4)
        return;
    CHECK_EQ(reply[0], 1);
    CHECK_EQ(reply[1], 4);
    CHECK_EQ(reg(reply, 2, 0), 60); /* the start address, as for a good page */
    CHECK(crc_ok(reply, n));        /* the CRC covers whatever length came out */
}

/* A master that stops after half a frame: the parser waits in the middle of it, and only
   125 ms of silence (soft timer 24, restarted by each byte, pack_coordination.c:354, :382)
   lets the next frame start clean. */
TEST(silence_resets_parser) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 1);
    sim_inverter_send(req, 4);
    sim_run_ms(200);
    size_t n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 7);
    CHECK(crc_ok(reply, n));
    CHECK_EQ(reply[1], 3);
}

/* The same half frame with no silence after it: the parser takes the next frame's first
   bytes as the rest of the old one, so the inverter gets no good reply to it. */
TEST(half_frame_without_silence_spoils_the_next) {
    boot_ready();
    uint8_t req[8], both[12], reply[256];
    request(req, 1, 3, 0, 1);
    memcpy(both, req, 4);
    memcpy(both + 4, req, 8);
    size_t n = transact(both, 12, reply, sizeof reply, 300, NULL);
    CHECK(!(n == 7 && crc_ok(reply, n) && reply[1] == 3));
}

/* Ten bytes of noise, then a good request at once and again after the master's timeout.
   A noise byte that is not an address (more than 6 and not pack_address + 1) sends the
   parser to state 6, where it stays until 125 ms of silence, so the request right after the
   noise is lost; the retry gets the one good reply. */
TEST(garbage_then_frame) {
    boot_ready();
    static const uint8_t noise[10] = {0xA7, 0x3C, 0xF0, 0x55, 0x9E, 0x12, 0xC4, 0x7B, 0xE8, 0x29};
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 1);
    sim_inverter_send(noise, sizeof noise);
    size_t n = transact(req, 8, reply, sizeof reply, 500, NULL);
    CHECK_EQ(n, 0);
    n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 7);
    CHECK(crc_ok(reply, n));
}

/* Two requests back to back with no gap (count 1, then count 2). Both parse into the same
   buffer, so by the time the first is answered, 35 ms on, register_count is the second's: the
   first reply is built for two registers. The second packet is dispatched at the next pass,
   while that reply is going out, and coordination_reply_registers sets tx_length to 0 and
   writes the address and function before its own 30 ms of delays (pack_coordination.c:
   591-598), so the transmit interrupt stops the first reply after 6 bytes, with no CRC
   (:552-560). The second reply then comes whole. A master must wait for each reply. */
TEST(two_frames_back_to_back) {
    boot_ready();
    uint8_t both[16], reply[512];
    request(both, 1, 3, 0, 1);
    request(both + 8, 1, 3, 0, 2);
    size_t n = transact(both, 16, reply, sizeof reply, 600, NULL);
    printf("     two requests back to back: %zu bytes back:", n);
    for (size_t i = 0; i < n; i++)
        printf(" %02X", reply[i]);
    printf("\n");
    CHECK_EQ(n, 6 + 9);
    if (n != 6 + 9)
        return;
    static const uint8_t cut[6] = {0x01, 0x03, 0x04, 0x00, 0x65, 0xFF};
    CHECK(memcmp(reply, cut, 6) == 0);
    CHECK_EQ(reply[6 + 2], 4);
    CHECK_EQ(reg(reply, 9, 0), 0x0065);
    CHECK(crc_ok(reply + 6, 9));
}

/* After 30 s with no valid request (soft timer 6, 1200 x 25 ms, pack_coordination.c:1027-1030),
   extended_limit_flags bit 0 caps the current limits at the rated capacity's 0.1 C
   (measurement_protection.c:1988, :2222 in 3022). 3022 caps both; 3020 compares the charge
   limit with 100 times the rated capacity (3020 measurement_protection.c:2174), so only the
   discharge limit, HR27, is capped. The default rated capacity is 16000 (10 mAh), 160 Ah, so
   the cap is 1600 (10 mA), 16 A. */
static void read_limits(uint16_t *hr26, uint16_t *hr27) {
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 28);
    size_t n = transact(req, 8, reply, sizeof reply, 240, NULL);
    *hr26 = *hr27 = 0xFFFF;
    if (n == 61 && crc_ok(reply, n)) {
        *hr26 = reg(reply, 3, 26);
        *hr27 = reg(reply, 3, 27);
    }
}

TEST(comms_loss_caps_limits) {
    boot_ready();
    uint16_t hr26 = 0, hr27 = 0;
    for (int i = 0; i < 250; i++)
        read_limits(&hr26, &hr27);
    printf("     limits while polled: HR26 %u, HR27 %u\n", hr26, hr27);
    CHECK(hr26 > 1600 && hr26 != 0xFFFF);
    CHECK(hr27 > 1600 && hr27 != 0xFFFF);
    sim_run_ms(35000);
    read_limits(&hr26, &hr27);
    printf("     limits after 35 s of silence: HR26 %u, HR27 %u\n", hr26, hr27);
    CHECK(hr27 <= 1600);
#if SIM_FW_VERSION == 3022
    CHECK(hr26 <= 1600);
#else
    CHECK(hr26 > 1600 && hr26 != 0xFFFF);
#endif
}

/* coordination_poll runs from control pass 2001 (control_tasks.c:1107-1114). With a blank
   EEPROM the first pass ends at 4185 ms and a pass takes 5 ms, so the battery is silent
   until about 14.2 s; it answers from then on. The plan's 9 s and 11 s did not count the
   long first pass; I pin the firmware's own numbers. */
TEST(replies_start_after_2000_control_passes) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 1);
    uint64_t first = 0;
    while (sim_now_ms() < 20000 && !first) {
        size_t n = transact(req, 8, reply, sizeof reply, 240, NULL);
        if (n)
            first = sim_now_ms();
    }
    printf("     first reply in the poll ending at %llu ms\n", (unsigned long long)first);
    CHECK_RANGE(first, 14000, 14700);
}

/* Ruling 3: a capacity saved through FC6 HR4 = 1 is what a fresh boot loads. HR4 = 1 makes
   pack 0 save remaining_capacity to settings word 6 and reset 1000 runtime passes later
   (runtime.c:519-555). */
TEST(state_survives_restart) {
    char dir[64], file[96];
    snprintf(dir, sizeof dir, "/tmp/bmssim-port-XXXXXX");
    if (!mkdtemp(dir)) {
        perror("mkdtemp");
        exit(2);
    }
    snprintf(file, sizeof file, "%s/eeprom.bin", dir);
    CHECK_EQ(sim_eeprom_open(file), 0);
    boot_ready();
    sim_pack_set_current(-50000); /* 50 A out for 20 s moves the capacity off its default */
    sim_run_ms(20000);
    sim_pack_set_current(0);
    sim_run_ms(2000);
    uint8_t req[8], reply[256];
    request(req, 1, 6, 4, 1);
    size_t n = transact(req, 8, reply, sizeof reply, 300, NULL);
    CHECK_EQ(n, 5);
    uint64_t asked = sim_now_ms();
    sim_run_ms(60000);
    CHECK(sim_reset_reason() != NULL);
    printf("     reset %s %llu ms after the request\n",
           sim_reset_reason() ? sim_reset_reason() : "(none)",
           (unsigned long long)(sim_now_ms() - asked));
    uint16_t saved = sim_eeprom_word(0x7806);
    printf("     saved capacity word %u\n", saved);
    CHECK(saved != 0xFFFF && saved != 4550);
    sim_eeprom_flush();

    CHECK_EQ(sim_eeprom_open(file), 1);
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(5000);
    CHECK_EQ((unsigned)remaining_capacity, saved);
    unlink(file);
    rmdir(dir);
}

/* A byte written after a reset request (here SYSRESETREQ in AIRCR) never reaches a port. */
TEST(no_bytes_after_a_reset_request) {
    boot_ready();
    uint8_t old[4096];
    (void)sim_usart_recv(1, old, sizeof old, NULL); /* the firmware's own USART1 frames */
    *sim_reg(0xE000ED0Cu) = 0x05FA0004u;
    USART_SendData(USART1_BASE, 0x5A);
    USART_SendData(USART1_BASE, 0xA5);
    sim_run_ms(10);
    uint8_t out[16];
    CHECK_EQ(sim_usart_recv(1, out, sizeof out, NULL), 0);
    CHECK(sim_reset_reason() != NULL);
}

/* The transmitter: a holding register in front of a shift register. On an idle USART the
   first byte goes straight to the shift register, so TXE is set again at once; the second
   waits in the holding register (TXE clear); a third written before TXE replaces it, and the
   second is lost, as on the chip. The bytes that go out follow each other with no gap. */
struct usart_init {
    uint32_t baud;
    uint16_t word_length, stop_bits, parity, mode, flow;
};
TEST(holding_register_and_shift_register) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(10);
    struct usart_init init = {9600, 0, 0, 0, 0xC, 0};
    USART_Init(USART2_BASE, &init);
    USART_Cmd(USART2_BASE, 1);
    uint64_t t0 = sim_now_ms();
    USART_SendData(USART2_BASE, 0x11);
    CHECK(USART_GetFlagStatus(USART2_BASE, SR_TXE));
    CHECK(!USART_GetFlagStatus(USART2_BASE, SR_TC));
    USART_SendData(USART2_BASE, 0x22);
    CHECK(!USART_GetFlagStatus(USART2_BASE, SR_TXE));
    USART_SendData(USART2_BASE, 0x33);
    sim_run_ms(5);
    CHECK(USART_GetFlagStatus(USART2_BASE, SR_TC));
    uint8_t out[8];
    uint64_t start_us[8];
    size_t n = sim_usart_recv(2, out, sizeof out, start_us);
    CHECK_EQ(n, 2);
    if (n != 2)
        return;
    CHECK_EQ(out[0], 0x11);
    CHECK_EQ(out[1], 0x33);
    CHECK_EQ(start_us[0], t0 * 1000);
    CHECK_EQ(start_us[1], t0 * 1000 + 1041);
}

/* The receiver: a byte lands one frame time after it starts, and one that lands while the
   last is unread sets ORE and is lost. */
TEST(receiver_overrun) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(10);
    struct usart_init init = {9600, 0, 0, 0, 0xC, 0};
    USART_Init(USART2_BASE, &init);
    USART_Cmd(USART2_BASE, 1);
    static const uint8_t two[2] = {0x41, 0x42};
    sim_usart_send(2, two, 2);
    CHECK(!USART_GetFlagStatus(USART2_BASE, SR_RXNE)); /* still on the wire */
    sim_run_ms(1);
    CHECK(!USART_GetFlagStatus(USART2_BASE, SR_RXNE)); /* lands at 1.04 ms */
    sim_run_ms(1);
    CHECK(USART_GetFlagStatus(USART2_BASE, SR_RXNE));
    CHECK(!USART_GetFlagStatus(USART2_BASE, SR_ORE));
    sim_run_ms(1);
    CHECK(USART_GetFlagStatus(USART2_BASE, SR_ORE));
    CHECK_EQ(USART_ReceiveData(USART2_BASE), 0x41);
}

/* 96 bytes take 100 ms on the wire: the byte times carry their fraction of a millisecond.
   On USART2 with only its receiver's flags, I take each byte as it lands, once a millisecond:
   byte k lands (k + 1) x 1.0417 ms after the start, so 95 have landed at the 99 ms tick and
   the 96th lands at exactly 100 ms. A 1 ms byte would put all 96 in by 96 ms. */
TEST(throughput_is_exact) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(10);
    struct usart_init init = {9600, 0, 0, 0, 0xC, 0};
    USART_Init(USART2_BASE, &init);
    USART_Cmd(USART2_BASE, 1);
    uint8_t bytes[96];
    for (int i = 0; i < 96; i++)
        bytes[i] = (uint8_t)i;
    uint64_t t0 = sim_now_ms();
    sim_usart_send(2, bytes, sizeof bytes);
    int landed = 0, in_order = 1;
    uint64_t last_ms = 0;
    while (sim_now_ms() < t0 + 110) {
        sim_run_ms(1);
        CHECK(!USART_GetFlagStatus(USART2_BASE, SR_ORE));
        if (USART_GetFlagStatus(USART2_BASE, SR_RXNE)) {
            in_order &= USART_ReceiveData(USART2_BASE) == (uint32_t)landed;
            landed++;
            last_ms = sim_now_ms() - t0;
        }
        if (sim_now_ms() == t0 + 99)
            CHECK_EQ(landed, 95);
    }
    CHECK_EQ(landed, 96);
    CHECK(in_order);
    CHECK_EQ(last_ms, 100);
}

/* Ruling 22: serial_send spins while its port is busy (serial.c:361), and only the port's
   interrupt ends the spin. Two sends back to back on USART1, from outside any task: the
   first frame's bytes follow each other with no gap, driven by TC; the second send waits
   until the TC after the last byte, at the first millisecond tick after it, and then goes. */
TEST(back_to_back_serial_send_on_usart1) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(3000);
    uint8_t out[64];
    (void)sim_usart_recv(1, out, sizeof out, NULL);
    static uint8_t a[4] = {0x10, 0x11, 0x12, 0x13}, b[4] = {0x20, 0x21, 0x22, 0x23};
    uint64_t t0 = sim_now_ms();
    serial_send(0, a, 4);
    serial_send(0, b, 4);
    uint64_t t1 = sim_now_ms();
    CHECK_EQ(t1 - t0, 5); /* four bytes end at 4.17 ms; the spin sees it at the 5 ms tick */
    sim_run_ms(10);
    uint64_t start_us[64];
    size_t n = sim_usart_recv(1, out, sizeof out, start_us);
    CHECK_EQ(n, 8);
    if (n != 8)
        return;
    for (int i = 0; i < 4; i++) {
        CHECK_EQ(out[i], a[i]);
        CHECK_EQ(out[4 + i], b[i]);
        CHECK_EQ(start_us[i], t0 * 1000 + (uint64_t)(i * BYTE_US));
        CHECK_EQ(start_us[4 + i], t1 * 1000 + (uint64_t)(i * BYTE_US));
    }
}

/* The spin guard: a busy wait that nothing will end stops the run. Here the test marks
   USART1's queue busy with no byte on the way, so no TC interrupt will ever clear it. */
extern volatile uint8_t serial_tx_queues[];
static void spin_for_ever(void) {
    set_pack();
    sim_boot(SIM_FW_VERSION);
    sim_run_ms(100);
    static uint8_t a[1] = {0x55};
    serial_tx_queues[0] = 1;
    serial_send(0, a, 1);
}

TEST(spin_that_cannot_end_is_stopped) {
    CHECK_EQ(sim_test_dies(spin_for_ever), SIGABRT);
}

/* Speed with a G3-like master: FC3 HR0 count 28 every 240 ms for 60 s. */
TEST(sixty_seconds_polled_speed) {
    boot_ready();
    uint8_t req[8], reply[256];
    request(req, 1, 3, 0, 28);
    struct timespec t0, t1;
    clock_gettime(CLOCK_MONOTONIC, &t0);
    int good = 0;
    for (int i = 0; i < 250; i++) {
        size_t n = transact(req, 8, reply, sizeof reply, 240, NULL);
        good += n == 61 && crc_ok(reply, n);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double wall = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("     60 s polled every 240 ms in %.2f s wall (%.0f simulated seconds per second)\n",
           wall, 60.0 / wall);
    CHECK_EQ(good, 250);
}
