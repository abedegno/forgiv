/* eeprom_model.c: the battery's I2C EEPROM, a 32 KB 24-series part at device address 0xA0.

   The firmware drives the bus itself (eeprom_log.c:16-190): PB6 is SCL and PB7 is SDA, both
   open-drain outputs (board_initialize_pb8, GPIO_Mode 0x14), so a pin set high lets the line
   go and the board's pull-ups take it high. periph_gpio.c passes the line levels the chip
   leaves to eeprom_model_bus after every write to those pins, and the level this device pulls
   SDA to comes back as a wired AND: GPIO_ReadInputDataBit on PB7 reads low while the device
   holds it low, even with the firmware's output bit set. That is how the firmware sees each
   ACK and each data bit.

   The device follows the bus as a 24-series part does:
   - START (SDA falls while SCL is high) and STOP (SDA rises while SCL is high) are seen on
     the line itself, so the device holding SDA low hides the firmware's STOP.
   - It samples SDA on each rising SCL edge and changes what it drives only while SCL is low,
     on the falling edge.
   - After a device byte of 0xA0 or 0xA1 (any other address gets no ACK and the device waits
     for the next START), a write takes two address bytes and then data bytes, each
     acknowledged; the data reach the memory at the STOP, wrapping inside a 64-byte page as a
     24C256's page buffer does. A STOP after the address bytes alone only sets the address,
     which is how the firmware's random read starts (eeprom_read_byte).
   - A read sends the byte at the address and moves the address on, wrapping at 32 KB. If the
     firmware acknowledges, the device sends the next byte straight away, as the part does;
     the firmware's ACK after its one byte (i2c_send_ack) leaves the device driving that next
     byte, so its STOP may not be seen, and the next access starts with
     i2c_clock_until_released clocking the device until it lets SDA go. A missing ACK ends the
     read.
   The 16-bit word address loses its top bit, as on a 32 KB part. The 5 ms write cycle is not
   modelled: the firmware waits 5 ms before every byte access (os_task_delay in
   eeprom_write_byte and eeprom_read_byte), so the part would never be busy when it looks.

   The memory is kept here and only reaches a file through sim_eeprom_flush (sim.h), which
   replaces the file in one rename. */
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>
#include "periph.h"
#include "periph_internal.h"

#define EEPROM_SIZE 0x8000u
#define ADDR_MASK (EEPROM_SIZE - 1u)
#define PAGE_SIZE 64u
#define DEVICE_ADDRESS 0xA0u

static uint8_t memory[EEPROM_SIZE];
static char *file_path;

int sim_eeprom_open(const char *path) {
    memset(memory, 0xFF, sizeof memory);
    free(file_path);
    file_path = NULL;
    if (!path)
        return 0;
    FILE *f = fopen(path, "rb");
    if (!f && errno == ENOENT) {
        file_path = strdup(path);
        return 0;
    }
    if (!f) {
        fprintf(stderr, "bmssim: %s: cannot read the EEPROM image: %s\n", path, strerror(errno));
        return -1;
    }
    static uint8_t image[EEPROM_SIZE + 1];
    size_t n = fread(image, 1, sizeof image, f);
    int bad = ferror(f), err = errno;
    fclose(f);
    if (bad) {
        fprintf(stderr, "bmssim: %s: cannot read the EEPROM image: %s\n", path, strerror(err));
        return -1;
    }
    if (n != EEPROM_SIZE) {
        fprintf(stderr, "bmssim: %s: %s%zu bytes, not %u, so it is not an EEPROM image and I "
                        "leave it alone\n", path, n > EEPROM_SIZE ? "at least " : "", n,
                EEPROM_SIZE);
        return -1;
    }
    memcpy(memory, image, EEPROM_SIZE);
    file_path = strdup(path);
    return 1;
}

/* Writes the image to a new file beside the target and renames it over the target, so the
   target is always either the old image or the new one, never part of one. The new file gets
   the old one's permissions, or those a new file would get. */
int sim_eeprom_flush(void) {
    if (!file_path)
        return 0;
    size_t len = strlen(file_path);
    char *temp = malloc(len + sizeof ".XXXXXX");
    if (!temp) {
        fprintf(stderr, "bmssim: %s: out of memory\n", file_path);
        return -1;
    }
    memcpy(temp, file_path, len);
    memcpy(temp + len, ".XXXXXX", sizeof ".XXXXXX");
    int fd = mkstemp(temp);
    if (fd < 0) {
        fprintf(stderr, "bmssim: %s: cannot write the EEPROM image: %s\n", file_path,
                strerror(errno));
        free(temp);
        return -1;
    }
    struct stat st;
    mode_t mode;
    if (stat(file_path, &st) == 0) {
        mode = st.st_mode & 07777;
    } else {
        mode_t mask = umask(0);
        umask(mask);
        mode = 0666 & ~mask;
    }
    FILE *f = fdopen(fd, "wb");
    int ok = f && fchmod(fd, mode) == 0 && fwrite(memory, 1, EEPROM_SIZE, f) == EEPROM_SIZE &&
             fflush(f) == 0 && fsync(fd) == 0;
    int err = errno;
    if (f ? fclose(f) != 0 : close(fd) != 0)
        ok = 0;
    if (ok && rename(temp, file_path) != 0) {
        err = errno;
        ok = 0;
    }
    if (!ok) {
        fprintf(stderr, "bmssim: %s: cannot write the EEPROM image: %s\n", file_path,
                strerror(err));
        unlink(temp);
    }
    free(temp);
    return ok ? 0 : -1;
}

uint16_t sim_eeprom_word(uint16_t byte_addr) {
    return (uint16_t)(memory[byte_addr & ADDR_MASK] << 8 | memory[(byte_addr + 1u) & ADDR_MASK]);
}

/* The bus state. */
enum state {
    IDLE,       /* waiting for a START */
    DEVICE,     /* receiving the device byte */
    ADDR_HIGH,  /* receiving the word address, high byte */
    ADDR_LOW,   /* then low byte */
    WRITE_DATA, /* receiving data bytes for the page buffer */
    READ_DATA,  /* sending data bytes */
};

static enum state state;
static int scl_line, sda_line;   /* the line levels after the last call */
static int holding_low;          /* the device pulls SDA low */
static int bits;                 /* bits of the current byte clocked so far (0 to 8) */
static int in_ack;               /* the ninth clock: the ACK of the byte just moved */
static int master_acked;         /* while reading: SDA low at the ninth rising edge */
static uint8_t shift;            /* the byte being received or sent */
static uint16_t address;         /* the device's address counter */
static uint8_t page[PAGE_SIZE];  /* data bytes of the write in progress */
static int page_bytes;
static uint16_t page_address;

void eeprom_model_boot(void) {
    /* Power on: the pins are inputs, so the pull-ups hold both lines high. */
    state = IDLE;
    scl_line = sda_line = 1;
    holding_low = 0;
    bits = in_ack = master_acked = 0;
    page_bytes = 0;
}

static void commit_write(void) {
    /* The bytes go to their page, the address inside it wrapping, as in the part's page
       buffer; only the last PAGE_SIZE bytes sent count. */
    int n = page_bytes < (int)PAGE_SIZE ? page_bytes : (int)PAGE_SIZE;
    int first = page_bytes - n;
    for (int i = 0; i < n; i++) {
        uint16_t a = (uint16_t)((page_address & ~(PAGE_SIZE - 1u)) |
                                ((page_address + (unsigned)(first + i)) & (PAGE_SIZE - 1u)));
        memory[a & ADDR_MASK] = page[(first + i) % PAGE_SIZE];
    }
    if (page_bytes)
        address = (uint16_t)((page_address & ~(PAGE_SIZE - 1u)) |
                             ((page_address + (unsigned)page_bytes) & (PAGE_SIZE - 1u)));
    page_bytes = 0;
}

static void load_read_byte(void) {
    shift = memory[address & ADDR_MASK];
    address = (uint16_t)((address + 1u) & ADDR_MASK);
    bits = 0;
    holding_low = !(shift & 0x80u);
}

static void start_condition(void) {
    page_bytes = 0; /* a START before a STOP abandons the write, as on the part */
    state = DEVICE;
    bits = in_ack = 0;
    holding_low = 0;
}

static void stop_condition(void) {
    if (state == WRITE_DATA)
        commit_write();
    state = IDLE;
    bits = in_ack = 0;
    holding_low = 0;
}

static void rising_edge(int sda) {
    if (state == IDLE)
        return;
    if (state == READ_DATA) {
        if (in_ack)
            master_acked = !sda;
        return;
    }
    if (!in_ack && bits < 8) {
        shift = (uint8_t)(shift << 1 | (sda ? 1 : 0));
        bits++;
    }
}

/* A byte has come in whole and been acknowledged: what it means. */
static void byte_received(void) {
    switch (state) {
    case DEVICE:
        if (shift & 1u) {
            state = READ_DATA;
            load_read_byte();
            return;
        }
        state = ADDR_HIGH;
        break;
    case ADDR_HIGH:
        address = (uint16_t)(shift << 8);
        state = ADDR_LOW;
        break;
    case ADDR_LOW:
        address = (uint16_t)((address | shift) & ADDR_MASK);
        page_address = address;
        page_bytes = 0;
        state = WRITE_DATA;
        break;
    case WRITE_DATA:
        page[page_bytes % PAGE_SIZE] = shift;
        page_bytes++;
        break;
    default:
        break;
    }
    bits = 0;
}

static void falling_edge(void) {
    switch (state) {
    case IDLE:
        return;
    case READ_DATA:
        if (in_ack) {
            /* The ninth clock is over. */
            in_ack = 0;
            if (master_acked)
                load_read_byte();
            else
                state = IDLE;
            return;
        }
        bits++;
        if (bits < 8) {
            holding_low = !((shift << bits) & 0x80u);
        } else {
            holding_low = 0; /* the firmware's ACK slot */
            in_ack = 1;
            master_acked = 0;
        }
        return;
    default:
        if (in_ack) {
            in_ack = 0;
            holding_low = 0;
            byte_received();
            return;
        }
        if (bits == 8) {
            if (state == DEVICE && (shift & 0xFEu) != DEVICE_ADDRESS) {
                state = IDLE; /* not this device: no ACK */
                bits = 0;
                return;
            }
            holding_low = 1; /* ACK */
            in_ack = 1;
        }
        return;
    }
}

int eeprom_model_bus(int scl, int sda_master) {
    int sda = sda_master && !holding_low;
    if (scl != scl_line) {
        if (scl)
            rising_edge(sda);
        else
            falling_edge();
    } else if (scl && sda != sda_line) {
        if (sda)
            stop_condition();
        else
            start_condition();
    }
    scl_line = scl;
    sda_line = sda_master && !holding_low;
    return holding_low;
}
