/* memory.h: the firmware's memory at its real addresses.

   The linked binary already holds RAM (0x20000000, 64 KB), the peripherals (0x40000000,
   0x30000 bytes) and the system control space (0xE000E000, 4 KB); see tools/gen_layout.py.
   RAM is loaded with each C global's initial value. sim_memory_init then does what the chip's
   start-up code does: it copies each initial_ram_* array to the RAM address its at comment
   gives. */
#ifndef SIM_MEMORY_H
#define SIM_MEMORY_H
#include <stdint.h>

#define SIM_RAM_BASE 0x20000000u
#define SIM_RAM_SIZE 0x10000u
#define SIM_PERIPH_BASE 0x40000000u
#define SIM_PERIPH_SIZE 0x30000u
#define SIM_SCS_BASE 0xE000E000u
#define SIM_SCS_SIZE 0x1000u

/* One start-up copy: size bytes from src to the RAM address dest. */
struct sim_copy {
    const unsigned char *src;
    uint32_t dest;
    uint32_t size;
};

/* The table gen_layout.py writes into build/<version>/initial_ram.c. */
extern const struct sim_copy sim_initial_ram[];
extern const unsigned sim_initial_ram_count;

/* Copies every initial_ram_* array to its RAM address. Returns 0, or -1 if a copy would leave
   RAM (gen_layout.py already refuses that, so -1 means a broken table). */
int sim_memory_init(void);

/* A pointer to the RAM byte at addr. Aborts if addr is not in RAM. */
uint8_t *sim_ram(uint32_t addr);

/* A pointer to the peripheral or system control register at addr. Aborts for any address
   outside those two ranges. */
volatile uint32_t *sim_reg(uint32_t addr);

#endif
