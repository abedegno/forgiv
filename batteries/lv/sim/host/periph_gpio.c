/* periph_gpio.c: the GPIO ports A to E and the AFIO pin routing.

   Each port's registers (CRL, CRH, IDR, ODR) live at its real address. The input register is
   worked out from the pin configuration, the output register and the levels the outside
   drives (sim_gpio_in): an output pin reads back its output level; an input pin reads the
   outside level if something drives it, else its pull-up or pull-down (the ODR bit, as ST's
   GPIO_Init sets it for those modes), else 0. Every change of the input register goes to the
   EXTI model, which raises an interrupt for a routed edge.

   PB6 and PB7 are the I2C bus to the EEPROM, open drain with pull-ups on the board. After
   every write that touches them the line levels go to the EEPROM model (eeprom_model.c),
   and the line the device pulls low reads low (a wired AND): on an open-drain output or an
   input pin, a line pulled low by a device on the board reads 0 whatever the output bit.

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
/* Lines a device on the board pulls low (port B bit 7 while the EEPROM holds SDA). Reset by
   each sim_boot with the bus. */
static uint16_t board_low[GPIO_PORTS];

#define I2C_PORT 1 /* B */
#define I2C_SCL 0x40u
#define I2C_SDA 0x80u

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

/* The pin modes change rarely and pin writes are many, so update_inputs keeps the masks it
   works out per port, with the configuration they came from. */
static uint32_t seen_crl[GPIO_PORTS], seen_crh[GPIO_PORTS];
static uint16_t seen_output[GPIO_PORTS], seen_push_pull[GPIO_PORTS], seen_pulled[GPIO_PORTS];
static uint8_t seen[GPIO_PORTS];

/* Recomputes port i's input register and passes any change to the EXTI model. */
static void update_inputs(int i) {
    uint32_t base = port_base(i);
    uint32_t crl = REG(base + CRL), crh = REG(base + CRH);
    uint16_t odr = (uint16_t)REG(base + ODR);
    if (!seen[i] || crl != seen_crl[i] || crh != seen_crh[i]) {
        uint16_t output = 0, push_pull = 0, pulled = 0;
        for (int pin = 0; pin < 16; pin++) {
            uint32_t nibble = ((pin < 8 ? crl : crh) >> (4 * (pin & 7))) & 0xFu;
            if (nibble & 3u) {
                output |= (uint16_t)(1u << pin);
                if (!(nibble & 4u))
                    push_pull |= (uint16_t)(1u << pin);
            } else if ((nibble >> 2) == 2u) {
                pulled |= (uint16_t)(1u << pin);
            }
        }
        seen[i] = 1;
        seen_crl[i] = crl;
        seen_crh[i] = crh;
        seen_output[i] = output;
        seen_push_pull[i] = push_pull;
        seen_pulled[i] = pulled;
    }
    uint16_t output = seen_output[i], push_pull = seen_push_pull[i], pulled = seen_pulled[i];
    uint16_t idr = (uint16_t)((odr & output) | (~output & driven[i] & driven_level[i]) |
                              (~output & ~driven[i] & pulled & odr));
    idr &= (uint16_t)~(board_low[i] & ~push_pull);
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
        board_low[i] = 0;
    }
}

/* The level the chip leaves on an I2C line: its output bit on an output pin (open drain lets
   the line go for a 1), else the pull-up's 1. */
static int i2c_line(uint32_t base, int pin) {
    uint32_t nibble = (REG(base + CRL) >> (4 * pin)) & 0xFu;
    return (nibble & 3u) ? (int)((REG(base + ODR) >> pin) & 1u) : 1;
}

/* Passes the bus to the EEPROM model and takes back what it does to SDA. */
static void i2c_bus_changed(void) {
    uint32_t base = port_base(I2C_PORT);
    int low = eeprom_model_bus(i2c_line(base, 6), i2c_line(base, 7));
    if (low)
        board_low[I2C_PORT] |= I2C_SDA;
    else
        board_low[I2C_PORT] &= (uint16_t)~I2C_SDA;
}

static void write_odr(uint32_t base, uint16_t set, uint16_t clear) {
    int i = port_index(base);
    uint16_t before = (uint16_t)REG(base + ODR);
    REG(base + ODR) = (REG(base + ODR) & ~(uint32_t)clear) | set;
    uint16_t after = (uint16_t)REG(base + ODR);
    if (i == I2C_PORT && ((set | clear) & (I2C_SCL | I2C_SDA)))
        i2c_bus_changed();
    else if (after == before && seen[i] && REG(base + CRL) == seen_crl[i] &&
             REG(base + CRH) == seen_crh[i])
        return; /* the firmware drives most of its outputs to the level they have */
    periph_usart_pins(i, before, after);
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
    if (i == I2C_PORT && (pins & (I2C_SCL | I2C_SDA)))
        i2c_bus_changed();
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
