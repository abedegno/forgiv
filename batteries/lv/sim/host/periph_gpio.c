/* periph_gpio.c: the GPIO ports A to E and the AFIO pin routing.

   Each port's registers (CRL, CRH, IDR, ODR) live at its real address. The input register is
   worked out from the pin configuration, the output register and the levels the outside
   drives (sim_gpio_in): an output pin reads back its output level; an input pin reads the
   outside level if something drives it, else its pull-up or pull-down (the ODR bit, as ST's
   GPIO_Init sets it for those modes), else 0. Every change of the input register goes to the
   EXTI model, which raises an interrupt for a routed edge.

   The firmware passes the port base as an integer or a pointer, and its prototypes disagree
   between files; every argument here is taken as a 32-bit word. */
#include <stdio.h>
#include <stdlib.h>
#include "periph.h"
#include "periph_internal.h"
#include "stdperiph_types.h"

#define GPIO_BASE 0x40010800u /* port A; B to E follow at 0x400 steps */
#define GPIO_PORTS 5
#define CRL 0x00u
#define CRH 0x04u
#define IDR 0x08u
#define ODR 0x0Cu
#define AFIO_MAPR 0x40010004u
#define AFIO_EXTICR1 0x40010008u

#define MODE_IN_PULL_DOWN 0x28u
#define MODE_IN_PULL_UP 0x48u

/* The outside: which pins something drives, and to what level. Kept across sim_boot. */
static uint16_t driven[GPIO_PORTS], driven_level[GPIO_PORTS];
static void (*write_cb)(char port, uint16_t pins, int level);

static int port_index(uint32_t base) {
    uint32_t i = (base - GPIO_BASE) / 0x400u;
    if (base < GPIO_BASE || (base - GPIO_BASE) % 0x400u != 0 || i >= GPIO_PORTS) {
        fprintf(stderr, "gpio: 0x%08X is not a GPIO port\n", (unsigned)base);
        abort();
    }
    return (int)i;
}

static int port_from_letter(char port) {
    if (port < 'A' || port >= 'A' + GPIO_PORTS) {
        fprintf(stderr, "gpio: no port %c\n", port);
        abort();
    }
    return port - 'A';
}

static uint32_t port_base(int i) { return GPIO_BASE + 0x400u * (uint32_t)i; }

/* Recomputes port i's input register and passes any change to the EXTI model. */
static void update_inputs(int i) {
    uint32_t base = port_base(i);
    uint32_t crl = REG(base + CRL), crh = REG(base + CRH);
    uint16_t odr = (uint16_t)REG(base + ODR);
    uint16_t output = 0, pulled = 0;
    for (int pin = 0; pin < 16; pin++) {
        uint32_t nibble = ((pin < 8 ? crl : crh) >> (4 * (pin & 7))) & 0xFu;
        if (nibble & 3u)
            output |= (uint16_t)(1u << pin);
        else if ((nibble >> 2) == 2u)
            pulled |= (uint16_t)(1u << pin);
    }
    uint16_t idr = (uint16_t)((odr & output) | (~output & driven[i] & driven_level[i]) |
                              (~output & ~driven[i] & pulled & odr));
    uint16_t old = (uint16_t)REG(base + IDR);
    REG(base + IDR) = idr;
    if (idr != old)
        periph_exti_pin_change(i, (uint16_t)(idr ^ old), idr);
}

void periph_gpio_boot(void) {
    for (int i = 0; i < GPIO_PORTS; i++) {
        REG(port_base(i) + CRL) = 0x44444444u; /* floating inputs */
        REG(port_base(i) + CRH) = 0x44444444u;
        REG(port_base(i) + IDR) = (uint16_t)(driven[i] & driven_level[i]); /* no edge at reset */
    }
}

static void write_odr(uint32_t base, uint16_t set, uint16_t clear) {
    int i = port_index(base);
    REG(base + ODR) = (REG(base + ODR) & ~(uint32_t)clear) | set;
    update_inputs(i);
    if (i >= 1 && i <= 3) /* B to D: the charge and discharge switches */
        pack_outputs_changed();
}

static void notify(uint32_t base, uint16_t pins, int level) {
    if (write_cb)
        write_cb((char)('A' + port_index(base)), pins, level);
}

void GPIO_Init(uint32_t base, const GPIO_InitTypeDef *init) {
    int i = port_index(base);
    uint32_t mode = init->GPIO_Mode & 0x0Fu;
    if (init->GPIO_Mode & 0x10u)
        mode |= init->GPIO_Speed;
    uint16_t pins = init->GPIO_Pin;
    for (int pin = 0; pin < 16; pin++) {
        if (!(pins & (1u << pin)))
            continue;
        uint32_t reg = base + (pin < 8 ? CRL : CRH);
        int shift = 4 * (pin & 7);
        REG(reg) = (REG(reg) & ~(0xFu << shift)) | (mode << shift);
    }
    if (init->GPIO_Mode == MODE_IN_PULL_DOWN)
        REG(base + ODR) &= ~(uint32_t)pins;
    else if (init->GPIO_Mode == MODE_IN_PULL_UP)
        REG(base + ODR) |= pins;
    update_inputs(i);
}

void GPIO_SetBits(uint32_t base, uint32_t pins) {
    write_odr(base, (uint16_t)pins, 0);
    notify(base, (uint16_t)pins, 1);
}

void GPIO_ResetBits(uint32_t base, uint32_t pins) {
    write_odr(base, 0, (uint16_t)pins);
    notify(base, (uint16_t)pins, 0);
}

uint32_t GPIO_ReadInputDataBit(uint32_t base, uint32_t pin) {
    int i = port_index(base);
    update_inputs(i); /* picks up any direct write to the configuration or output */
    return (REG(base + IDR) & (pin & 0xFFFFu)) != 0;
}

/* Routes pin pin_source of port port_source (0 for A) to its EXTI line. */
void GPIO_EXTILineConfig(uint32_t port_source, uint32_t pin_source) {
    uint32_t reg = AFIO_EXTICR1 + 4u * ((pin_source & 0xFu) >> 2);
    int shift = 4 * (int)(pin_source & 3u);
    REG(reg) = (REG(reg) & ~(0xFu << shift)) | ((port_source & 0xFu) << shift);
}

/* The firmware only uses this for the debug pins (GPIO_Remap_SWJ_JTAGDisable, 0x300200). The
   remap fields do not change what the simulator does, so I only keep the bits in MAPR: the low
   16 bits of the code are the field's value, shifted up 16 when bit 21 is set. */
void GPIO_PinRemapConfig(uint32_t remap, uint32_t state) {
    uint32_t mask = (remap & 0xFFFFu) << (((remap >> 21) & 1u) * 16u);
    if (state & 0xFFu)
        REG(AFIO_MAPR) |= mask;
    else
        REG(AFIO_MAPR) &= ~mask;
}

int sim_gpio_out(char port, int pin) {
    int i = port_from_letter(port);
    return (int)((REG(port_base(i) + ODR) >> (pin & 15)) & 1u);
}

void sim_gpio_in(char port, int pin, int level) {
    int i = port_from_letter(port);
    uint16_t bit = (uint16_t)(1u << (pin & 15));
    if (level < 0) {
        driven[i] &= (uint16_t)~bit;
    } else {
        driven[i] |= bit;
        if (level)
            driven_level[i] |= bit;
        else
            driven_level[i] &= (uint16_t)~bit;
    }
    update_inputs(i);
}

void sim_on_gpio_write(void (*cb)(char port, uint16_t pins, int level)) { write_cb = cb; }
