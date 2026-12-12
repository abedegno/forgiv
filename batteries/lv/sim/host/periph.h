/* periph.h: the peripheral models. Their outside, for tests and scenarios (pins, ADC codes,
   backup registers, the USARTs and the EEPROM), is declared in sim.h; periph_internal.h has
   what the models share with each other and with clock.c.

   The ST StdPeriph functions the firmware calls are defined in periph_gpio.c, periph_timer.c,
   periph_adc.c, periph_misc.c and usart_model.c, under ST's names. They work on the register
   memory at the real addresses (sim_reg), so the firmware's few direct register reads and
   writes see the same state. */
#ifndef SIM_PERIPH_H
#define SIM_PERIPH_H
#include "sim.h"
#endif
