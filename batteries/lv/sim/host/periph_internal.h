/* periph_internal.h: what the peripheral models share with each other and with clock.c. Not
   for the tests (they use periph.h). */
#ifndef SIM_PERIPH_INTERNAL_H
#define SIM_PERIPH_INTERNAL_H
#include <stdint.h>
#include "clock.h"
#include "memory.h"

/* A register by address: the same memory sim_reg gives, with its range check inline so that
   it costs nothing for the constant addresses the models mostly use (the ADC path runs about
   5000 times a battery second). An address outside the peripheral and system control ranges
   goes to sim_reg, which aborts. Registers are 32-bit slots; the 16-bit ones use the low
   half, which is where the firmware's 16-bit reads and writes land. */
static inline volatile uint32_t *periph_reg(uint32_t addr) {
    if (addr - SIM_PERIPH_BASE < SIM_PERIPH_SIZE || addr - SIM_SCS_BASE < SIM_SCS_SIZE)
        return (volatile uint32_t *)(uintptr_t)addr;
    return sim_reg(addr);
}
#define REG(addr) (*periph_reg(addr))

/* The firmware's SystemCoreClock (72 MHz). The APB1 timers run at 2 x PCLK1, the same. */
extern unsigned int SystemCoreClock;

/* Register state after a reset, and the RTC seeded from battery time (clock.c calls this from
   sim_boot, after clearing the register memory). */
void periph_boot(uint64_t now_ms);
void periph_gpio_boot(void);
void periph_timer_boot(void);
void periph_misc_boot(uint64_t now_ms);
void periph_usart_boot(void);

/* One millisecond of battery time for the models: the RTC, the USART bytes, and the timer
   updates that fall in it. The first update of each timer is raised here; the rest one at a
   time by periph_timer_drain, so the run loop can take each interrupt before the next is
   raised. */
void periph_tick_ms(uint64_t now_ms);
void periph_timer_tick_ms(void);
void periph_misc_tick_ms(uint64_t now_ms);
void periph_usart_tick_ms(void);

/* Raises the next timer update still due in this millisecond. Returns 0 when none is left. */
int periph_timer_drain(void);

/* "aircr" or "wwdg" if the firmware has asked for a reset through those registers, else
   NULL. */
const char *periph_reset_request(void);

/* An edge on GPIO port (0 for A) pins changed, whose new levels are in idr (periph_misc.c, the
   EXTI model). */
void periph_exti_pin_change(int port, uint16_t changed, uint16_t idr);

/* The ADC's DMA request: stores n conversion results through DMA1 channel 1 if the firmware
   has set it up for the ADC (periph_misc.c, the DMA model). */
void periph_dma_adc_store(const uint16_t *codes, int n);

#endif
