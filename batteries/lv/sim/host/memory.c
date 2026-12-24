/* memory.c: the firmware's memory at its real addresses.

   I map nothing here. The binary's own segments hold RAM, the peripherals and the system
   control space (layout.ld from tools/gen_layout.py), and RAM is loaded with every C global's
   initial value. Mapping fresh pages over RAM would lose those values, and under qemu-user the
   peripheral range is only free because the binary holds it. So start-up is only the chip's
   scatter-load copy: each initial_ram_* array goes to the RAM address its at comment gives.
   The chip's zero fill is already done, since the rest of the loaded RAM image is zero. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "memory.h"

static int in_span(uint32_t addr, uint32_t base, uint32_t size) {
    return addr >= base && addr - base < size;
}

int sim_memory_init(void) {
    for (unsigned i = 0; i < sim_initial_ram_count; i++) {
        const struct sim_copy *c = &sim_initial_ram[i];
        if (!in_span(c->dest, SIM_RAM_BASE, SIM_RAM_SIZE) ||
            c->size > SIM_RAM_BASE + SIM_RAM_SIZE - c->dest)
            return -1;
        memcpy((void *)(uintptr_t)c->dest, c->src, c->size);
    }
    return 0;
}

uint8_t *sim_ram(uint32_t addr) {
    if (!in_span(addr, SIM_RAM_BASE, SIM_RAM_SIZE)) {
        fprintf(stderr, "sim_ram: 0x%08X is not RAM\n", (unsigned)addr);
        abort();
    }
    return (uint8_t *)(uintptr_t)addr;
}

volatile uint32_t *sim_reg(uint32_t addr) {
    if (!in_span(addr, SIM_PERIPH_BASE, SIM_PERIPH_SIZE) &&
        !in_span(addr, SIM_SCS_BASE, SIM_SCS_SIZE)) {
        fprintf(stderr, "sim_reg: 0x%08X is not a peripheral or system control register\n",
                (unsigned)addr);
        abort();
    }
    return (volatile uint32_t *)(uintptr_t)addr;
}
