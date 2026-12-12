/* test_eeprom.c: the file-backed I2C EEPROM, through the firmware's own bit-banged bus. Built
   once per firmware version, linked with the firmware. EEPROM files go in a temporary directory
   that each test deletes. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include "clock.h"
#include "helpers.h"
#include "pack_model.h"
#include "periph.h"
#include "testmain.h"

/* Firmware globals the tests look at (the link puts each at its at comment address):
   remaining_capacity and full_capacity (measurement_protection.c, loaded from settings words
   6 and 8 by settings_load), the limit and protection threshold banks, and
   temperature_protection_flags, whose bit 2 is the discharge overtemperature protection. */
extern float remaining_capacity, full_capacity;
extern unsigned short measurement_limit_settings[], measurement_protection_settings[];
extern volatile unsigned char temperature_protection_flags;

/* Halfword indexes of the discharge overtemperature fields (include/bms_thresholds.h). */
#define LIMIT_DISCHARGE_OVERTEMPERATURE 7
#define PROTECTION_DISCHARGE_OVERTEMPERATURE 8
#define PROTECTION_DISCHARGE_OVERTEMPERATURE_FLAG 2

#define EEPROM_SIZE 0x8000

static char dir[64], file[96];

static void make_dir(void) {
    snprintf(dir, sizeof dir, "/tmp/bmssim-eeprom-XXXXXX");
    if (!mkdtemp(dir)) {
        perror("mkdtemp");
        exit(2);
    }
    snprintf(file, sizeof file, "%s/eeprom.bin", dir);
}

static void remove_dir(void) {
    unlink(file);
    rmdir(dir);
}

static void boot_with_cells(uint16_t mV, int16_t dC) {
    uint16_t cells[SIM_PACK_CELLS];
    int16_t temps[SIM_PACK_TEMPS];
    for (int i = 0; i < SIM_PACK_CELLS; i++)
        cells[i] = mV;
    for (int i = 0; i < SIM_PACK_TEMPS; i++)
        temps[i] = dC;
    sim_pack_set_cells(cells);
    sim_pack_set_current(0);
    sim_pack_set_temps(temps);
    sim_boot(SIM_FW_VERSION);
}

/* What settings_initialize_defaults (settings_core.c:75-114) writes to a blank EEPROM, at
   0x7800 plus the word offset, high byte first (eeprom_write_word, eeprom_log.c:198-202). */
static void check_defaults(void) {
    CHECK_EQ(sim_eeprom_word(0x7800), 0x9876); /* BMS_SETTINGS_MARKER */
    CHECK_EQ(sim_eeprom_word(0x7804), 1);      /* full capacity recorded */
    CHECK_EQ(sim_eeprom_word(0x7806), 4550);   /* remaining capacity, 0x11c6 */
    CHECK_EQ(sim_eeprom_word(0x7808), 16000);  /* full capacity */
    CHECK_EQ(sim_eeprom_word(0x780C), 16000);  /* rated capacity */
    CHECK_EQ(sim_eeprom_word(0x781C), 3300);   /* ADC reference, 0xce4 */
    CHECK_EQ(sim_eeprom_word(0x781E), 3300);
    CHECK_EQ(sim_eeprom_word(0x7824), 0x0000); /* 1.0f, written low byte first */
    CHECK_EQ(sim_eeprom_word(0x7826), 0x803F);
    CHECK_EQ(sim_eeprom_word(0x7832), 16);     /* cells */
    CHECK_EQ(sim_eeprom_word(0x7880), 0x346A); /* limit bank 0 saved (settings_core.c:544) */
}

TEST(blank_gets_defaults) {
    CHECK_EQ(sim_eeprom_open("/nonexistent"), 0);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    check_defaults();
}

TEST(short_file_is_blank) {
    make_dir();
    uint8_t zeros[100] = {0};
    FILE *f = fopen(file, "wb");
    fwrite(zeros, 1, sizeof zeros, f);
    fclose(f);
    CHECK_EQ(sim_eeprom_open(file), 0);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    check_defaults();
    remove_dir();
}

TEST(never_opened_is_blank_and_writes_no_file) {
    /* The runner starts each test with a blank EEPROM in memory and no file. */
    CHECK_EQ(sim_eeprom_word(0x7800), 0xFFFF);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    CHECK_EQ(sim_eeprom_word(0x7800), 0x9876);
    sim_eeprom_flush(); /* no file: nothing to write */
}

TEST(saved_image_loads_without_defaults) {
    /* Defaults written to a blank file, flushed, then a word changed in the file: a fresh
       boot from the file loads it as stored, so the marker held and no default was
       written over it. */
    make_dir();
    CHECK_EQ(sim_eeprom_open(file), 0);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    check_defaults();
    sim_eeprom_flush();

    FILE *f = fopen(file, "r+b");
    CHECK(f != NULL);
    fseek(f, 0, SEEK_END);
    CHECK_EQ(ftell(f), EEPROM_SIZE);
    uint8_t word[2] = {8000 >> 8, 8000 & 0xFF}; /* remaining capacity 8000 (10 mAh units) */
    fseek(f, 0x7806, SEEK_SET);
    fwrite(word, 1, 2, f);
    fclose(f);

    CHECK_EQ(sim_eeprom_open(file), 1);
    CHECK_EQ(sim_eeprom_word(0x7806), 8000);
    boot_with_cells(3300, 250);
    sim_run_ms(10000);
    CHECK_EQ(sim_eeprom_word(0x7800), 0x9876);
    CHECK_EQ(sim_eeprom_word(0x7806), 8000);
    CHECK(remaining_capacity == 8000.0f);
    CHECK(full_capacity == 16000.0f);
    remove_dir();
}

TEST(nothing_reaches_the_file_without_a_flush) {
    make_dir();
    CHECK_EQ(sim_eeprom_open(file), 0);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    CHECK(access(file, F_OK) != 0);
    CHECK_EQ(sim_eeprom_open(file), 0); /* still blank: the run never wrote the file */
    remove_dir();
}

TEST(temperature_limits_are_loaded) {
    /* With no EEPROM on the bus every read was 0, so the temperature limits were 0 and the
       discharge overtemperature protection tripped at about 12.9 s at rest. Now the factory
       limits go to bank 0 and come back from it. */
    struct timespec t0, t1;
    sim_eeprom_open(NULL);
    boot_with_cells(3300, 200);
    clock_gettime(CLOCK_MONOTONIC, &t0);
    for (int s = 0; s < 60; s++) {
        sim_run_ms(1000);
        CHECK_EQ(temperature_protection_flags & PROTECTION_DISCHARGE_OVERTEMPERATURE_FLAG, 0);
    }
    clock_gettime(CLOCK_MONOTONIC, &t1);
    double wall = (t1.tv_sec - t0.tv_sec) + (t1.tv_nsec - t0.tv_nsec) / 1e9;
    printf("     60 s of battery time in %.2f s wall (%.0f simulated seconds per second)\n",
           wall, 60.0 / wall);
    printf("     discharge overtemperature limit %u, protection %u (0.1 K)\n",
           measurement_limit_settings[LIMIT_DISCHARGE_OVERTEMPERATURE],
           measurement_protection_settings[PROTECTION_DISCHARGE_OVERTEMPERATURE]);
    CHECK(measurement_limit_settings[LIMIT_DISCHARGE_OVERTEMPERATURE] > 2730 + 200);
    CHECK(measurement_protection_settings[PROTECTION_DISCHARGE_OVERTEMPERATURE] > 2730 + 200);
    CHECK_EQ(sim_eeprom_word(0x7880), 0x346A);
}
