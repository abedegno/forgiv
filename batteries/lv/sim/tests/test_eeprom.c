/* test_eeprom.c: the file-backed I2C EEPROM, through the firmware's own bit-banged bus. Built
   once per firmware version, linked with the firmware. EEPROM files go in a temporary directory
   that each test deletes. */
#include <dirent.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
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

/* The bytes of file, or -1 if it cannot be read; up to max into buf. */
static long read_file(const char *path, uint8_t *buf, size_t max) {
    FILE *f = fopen(path, "rb");
    if (!f)
        return -1;
    size_t n = fread(buf, 1, max, f);
    fclose(f);
    return (long)n;
}

/* The names in dir other than . and .., counted. */
static int entries_in_dir(void) {
    DIR *d = opendir(dir);
    int n = 0;
    if (!d)
        return -1;
    for (struct dirent *e; (e = readdir(d));)
        if (strcmp(e->d_name, ".") && strcmp(e->d_name, ".."))
            n++;
    closedir(d);
    return n;
}

TEST(short_file_is_refused_and_left_alone) {
    /* A file that is not exactly 32 KB is not an image: the open fails, the part is blank, the
       path is forgotten, and a flush writes nothing over the file. */
    make_dir();
    uint8_t zeros[100] = {0}, back[200];
    FILE *f = fopen(file, "wb");
    fwrite(zeros, 1, sizeof zeros, f);
    fclose(f);
    CHECK_EQ(sim_eeprom_open(file), -1);
    CHECK_EQ(sim_eeprom_word(0x7800), 0xFFFF);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    check_defaults();
    CHECK_EQ(sim_eeprom_flush(), 0);
    CHECK_EQ(read_file(file, back, sizeof back), 100);
    CHECK(memcmp(back, zeros, sizeof zeros) == 0);
    remove_dir();
}

TEST(unreadable_file_is_refused) {
    make_dir();
    CHECK_EQ(sim_eeprom_open(dir), -1); /* a directory */
    if (geteuid() != 0) {               /* root reads any file */
        FILE *f = fopen(file, "wb");
        static uint8_t blank[EEPROM_SIZE];
        memset(blank, 0xFF, sizeof blank);
        fwrite(blank, 1, sizeof blank, f);
        fclose(f);
        chmod(file, 0);
        CHECK_EQ(sim_eeprom_open(file), -1);
        CHECK_EQ(sim_eeprom_flush(), 0);
        chmod(file, 0600);
        struct stat st;
        CHECK_EQ(stat(file, &st), 0);
        CHECK_EQ(st.st_size, EEPROM_SIZE);
    }
    remove_dir();
}

TEST(full_size_garbage_is_an_image) {
    /* Any 32 KB is an image; the firmware decides what to make of it. Without its settings
       marker it writes its defaults. */
    make_dir();
    static uint8_t garbage[EEPROM_SIZE];
    for (size_t i = 0; i < sizeof garbage; i++)
        garbage[i] = (uint8_t)(i * 7 + 3);
    FILE *f = fopen(file, "wb");
    fwrite(garbage, 1, sizeof garbage, f);
    fclose(f);
    CHECK_EQ(sim_eeprom_open(file), 1);
    CHECK_EQ(sim_eeprom_word(0x7800), (uint16_t)(garbage[0x7800] << 8 | garbage[0x7801]));
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    check_defaults();
    remove_dir();
}

TEST(flush_replaces_the_file_whole_or_not_at_all) {
    /* The flush writes a temporary file beside the target and renames it over the target, so
       the target is either the old image or the new one. A flush that cannot write leaves the
       old file as it was and no temporary file behind. */
    make_dir();
    static uint8_t old_image[EEPROM_SIZE], back[EEPROM_SIZE + 1];
    memset(old_image, 0xA5, sizeof old_image);
    FILE *f = fopen(file, "wb");
    fwrite(old_image, 1, sizeof old_image, f);
    fclose(f);
    CHECK_EQ(sim_eeprom_open(file), 1);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    if (geteuid() != 0) { /* root writes in any directory */
        chmod(dir, 0500);
        CHECK_EQ(sim_eeprom_flush(), -1);
        chmod(dir, 0700);
        CHECK_EQ(read_file(file, back, sizeof back), EEPROM_SIZE);
        CHECK(memcmp(back, old_image, EEPROM_SIZE) == 0);
        CHECK_EQ(entries_in_dir(), 1);
    }
    CHECK_EQ(sim_eeprom_flush(), 0);
    CHECK_EQ(read_file(file, back, sizeof back), EEPROM_SIZE);
    CHECK_EQ(back[0x7800] << 8 | back[0x7801], 0x9876);
    CHECK_EQ(entries_in_dir(), 1);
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

/* ---- tools/make_eeprom.py ---- */

static uint8_t image[EEPROM_SIZE];

/* Runs tools/make_eeprom.py with args into file (the tests run from the sim folder, in the
   container, which has python3) and reads the image back. */
static int make_image(const char *args) {
    char cmd[512];
    snprintf(cmd, sizeof cmd, "python3 tools/make_eeprom.py %s %s", file, args);
    if (system(cmd) != 0)
        return -1;
    FILE *f = fopen(file, "rb");
    if (!f)
        return -1;
    size_t n = fread(image, 1, sizeof image, f);
    int extra = fgetc(f) != EOF;
    fclose(f);
    return n == sizeof image && !extra ? 0 : -1;
}

static uint16_t image_word(uint16_t addr) { return (uint16_t)(image[addr] << 8 | image[addr + 1]); }

/* The tool's image with its default values holds what settings_initialize_defaults
   (settings_core.c:75-114, with settings_clear_counters, calibration.c:701-734) writes to a
   blank part: every settings word the image sets is the word the firmware wrote. One word
   moves on before I look: the firmware counts event 12 at 0x518 (pack_coordination.c:239-243)
   once in its first seconds, after it wrote the counters' zeros. */
TEST(make_eeprom_defaults_are_the_firmware_defaults) {
    make_dir();
    CHECK_EQ(make_image(""), 0);
    sim_eeprom_open(NULL);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    int compared = 0, different = 0;
    for (uint32_t a = 0x7800; a < EEPROM_SIZE; a += 2) {
        if (image_word((uint16_t)a) == 0xFFFF || a == 0x7800 + 0x518)
            continue;
        compared++;
        if (image_word((uint16_t)a) != sim_eeprom_word((uint16_t)a)) {
            if (!different)
                printf("     first difference at 0x%04X: image 0x%04X, firmware 0x%04X\n", a,
                       image_word((uint16_t)a), sim_eeprom_word((uint16_t)a));
            different++;
        }
    }
    printf("     %d settings words in the image, %d different from the firmware's defaults\n",
           compared, different);
    CHECK_EQ(different, 0);
    CHECK(compared >= 50);
    CHECK_EQ(sim_eeprom_word(0x7800 + 0x518), 1);
    for (uint32_t a = 0; a < 0x7800; a++)
        if (image[a] != 0xFF) {
            CHECK_EQ(image[a], 0xFF);
            break;
        }
    remove_dir();
}

/* An image with a battery's own capacity state: the firmware keeps the marker, so it writes no
   default over the values (settings_core.c:80), and settings_load (settings_core.c:174-384)
   takes them as given; FC4 block 2 then reports them. */
TEST(make_eeprom_image_is_loaded_as_given) {
    make_dir();
    CHECK_EQ(make_image("--remaining 12345 --full 14766 --rated 16000 --cycles 740 --cells 16"), 0);
    CHECK_EQ(sim_eeprom_open(file), 1);
    boot_with_cells(3300, 250);
    sim_run_ms(20000);
    CHECK_EQ(sim_eeprom_word(0x7800), 0x9876);
    CHECK_EQ(sim_eeprom_word(0x7804), 1);
    CHECK_EQ(sim_eeprom_word(0x7806), 12345);
    CHECK_EQ(sim_eeprom_word(0x7808), 14766);
    CHECK_EQ(sim_eeprom_word(0x780A), 740);
    CHECK_EQ(sim_eeprom_word(0x780C), 16000);
    CHECK_EQ(sim_eeprom_word(0x7832), 16);
    CHECK(remaining_capacity == 12345.0f);
    CHECK(full_capacity == 14766.0f);

    /* FC4 block 2 of device 1: start 0x15, count 19 */
    static const uint8_t req[8] = {0x01, 0x04, 0x00, 0x15, 0x00, 0x13, 0xA0, 0x03};
    uint8_t reply[128];
    sim_inverter_send(req, sizeof req);
    sim_run_ms(300);
    size_t n = sim_inverter_recv(reply, sizeof reply, NULL);
    CHECK_EQ(n, 44);
    if (n != 44) {
        remove_dir();
        return;
    }
    const uint8_t *d = reply + 4; /* after device, FC and the echoed start */
#define U32(o) ((uint32_t)d[o] << 24 | (uint32_t)d[(o) + 1] << 16 | (uint32_t)d[(o) + 2] << 8 | d[(o) + 3])
    CHECK_EQ(d[0], 16);                     /* cells */
    CHECK_EQ(d[1] << 8 | d[2], 740);        /* cycles */
    CHECK_EQ(U32(13), 14766);               /* calibrated capacity, 0.01 Ah */
    CHECK_EQ(U32(17), 16000);               /* design capacity */
    CHECK_RANGE(U32(21), 12340, 12345);     /* remaining, counted down a little at rest */
    CHECK_RANGE(d[25], 83, 84);             /* 12345 / 14766 */
#undef U32
    remove_dir();
}

/* ---- the model words ---- */

extern volatile uint16_t g_200039A8[]; /* the register bank the firmware answers FC3 from */

/* Boots from file, polls FC3 HR0 count 28 every 240 ms for 40 s of battery time (so the
   firmware never caps its limits for want of an inverter) and reads HR25 to HR27 from the
   bank. The replies are dropped unseen: HR5 to HR9 hold the serial number. */
static void limits_after_start_up(uint16_t hr[3]) {
    static const uint8_t req[8] = {0x01, 0x03, 0x00, 0x00, 0x00, 0x1C, 0x44, 0x03};
    uint8_t reply[256];
    CHECK_EQ(sim_eeprom_open(file), 1);
    boot_with_cells(3300, 250);
    for (int i = 0; i < 40000 / 240; i++) {
        sim_inverter_send(req, sizeof req);
        sim_run_ms(240);
        while (sim_inverter_recv(reply, sizeof reply, NULL) > 0)
            ;
    }
    for (int i = 0; i < 3; i++)
        hr[i] = g_200039A8[25 + i];
}

/* settings_load (settings_core.c:235-330) picks the current limits from the model words at
   0x783C: the first character is the family, the second the variant, and the rated capacity
   counts too. The firmware's own model string starts with a digit, which is no family, so it
   gets the generic profile: 70 A with 160 Ah, and HR25, HR26 and HR27 all read 70 A. Family B,
   variant Y at 160 Ah gets the 90 A profile: HR25 reads 90 A, and HR26 and HR27 read 80 A
   after start-up. */
TEST(model_words_choose_the_limit_profile) {
    uint16_t generic[3], b_family[3];
    make_dir();
    CHECK_EQ(make_image(""), 0);
    limits_after_start_up(generic);
    CHECK_EQ(make_image("--model BY-generic-model"), 0);
    CHECK_EQ(image_word(0x783C), 'B' << 8 | 'Y');
    limits_after_start_up(b_family);
    printf("     default model: HR25 %u, HR26 %u, HR27 %u\n", generic[0], generic[1], generic[2]);
    printf("     family B, variant Y: HR25 %u, HR26 %u, HR27 %u\n", b_family[0], b_family[1],
           b_family[2]);
    CHECK_EQ(generic[0], 7000);
    CHECK_EQ(generic[1], 7000);
    CHECK_EQ(generic[2], 7000);
    CHECK_EQ(b_family[0], 9000);
    CHECK_EQ(b_family[1], 8000);
    CHECK_EQ(b_family[2], 8000);
    remove_dir();
}
