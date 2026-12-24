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
void periph_adc_boot(void);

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

/* The USART model (usart_model.c). periph_usart_tick_ms handles each USART's first byte event
   due by now; periph_usart_drain handles the next ones, one per USART a call, so the run loop
   can take each interrupt in between, and returns 0 when none is left. periph_usart_sync picks
   up the firmware's plain stores to DR; clock.c calls it whenever it delivers interrupts and
   after the tasks run. periph_usart_irq_done follows each interrupt handler.
   periph_usart_pins records rises of the RS485 direction pins (periph_gpio.c calls it on every
   output write, with the port, 0 for A, and its ODR before and after). */
int periph_usart_drain(void);
void periph_usart_sync(void);
/* The pack-to-pack bus of a stack (stack.c; usart_model.c says what each does). */
extern void (*periph_usart1_on_send)(uint8_t byte, uint64_t start, uint64_t end);
void periph_usart_rx_at(int usart, uint8_t byte, uint64_t due);
void periph_usart_irq_done(int irqn);
void periph_usart_pins(int gpio_port, uint16_t before, uint16_t after);

/* "aircr" or "wwdg" if the firmware has asked for a reset through those registers, else
   NULL. */
const char *periph_reset_request(void);

/* An edge on GPIO port (0 for A) pins changed, whose new levels are in idr (periph_misc.c, the
   EXTI model). */
void periph_exti_pin_change(int port, uint16_t changed, uint16_t idr);

/* The ADC's DMA request: stores n conversion results through DMA1 channel 1 if the firmware
   has set it up for the ADC (periph_misc.c, the DMA model). */
void periph_dma_adc_store(const uint16_t *codes, int n);

/* Makes ADC buffer index give code alt in n_alt of every 200 conversions and code in the rest
   (periph_adc.c). The firmware keeps its current samples in rings of 200 conversions, so every
   ring holds exactly n_alt of them, whatever the phase; that gives the current a finer step
   than one code. n_alt 0 is a plain code. In alternate blocks of 200 conversions alt_odd takes
   the place of alt (the same code for a plain split). sim_adc_set_code on the index ends it. */
void periph_adc_set_split(int index, uint16_t code, uint16_t alt, uint16_t alt_odd, int n_alt);

/* Quiet milliseconds (clock.c's skipping): how many milliseconds after now_ms each model
   would pass without an event (UINT64_MAX for none due), and moving the timers on by that
   many at once. */
uint64_t periph_timer_quiet_ms(void);
void periph_timer_skip(uint64_t ms);
uint64_t periph_usart_quiet_ms(uint64_t now_ms);
uint64_t periph_misc_quiet_ms(uint64_t now_ms);

/* ADC batching (periph_adc.c, sim_adc_batching). periph_adc_batch_add owes scans TIM3's
   updates would start, and returns 1, if batching is on and the firmware's ADC set-up is the
   usual one; else it returns 0 and the updates are raised as interrupts. With scans 0 it
   only says whether batching applies. periph_adc_flush does
   the owed scans: clock.c calls it before any firmware code that could read their results. */
int periph_adc_batch_add(uint32_t scans);
void periph_adc_flush(void);

/* The measuring chip and the pack (afe_model.c, pack_model.c). */
void afe_model_boot(void);
/* A 16-bit SPI1 frame clocked in with the chip selected: addr << 9 | rw << 8 | data. */
void afe_model_frame(uint16_t frame);
/* The pack changed: puts the chip's outputs for the current mode back on the ADC. */
void afe_model_refresh(void);
/* What the pack gives the measuring chip: the ADC code of its cell output for input ch (0 to
   15), and its current amplifier output in normal mode, as a split (periph_adc_set_split). */
uint16_t pack_cell_code(int ch);
void pack_amplifier_output(uint16_t *code, uint16_t *alt, uint16_t *alt_odd, int *n_alt);
/* The balance mask the firmware wrote to the chip (registers 8 and 9). */
void pack_set_balance_mask(uint16_t mask);
/* The output pins changed (periph_gpio.c, ports B to D): PB3 charge, PC8 or PD2 discharge. */
void pack_outputs_changed(void);
/* The pack's physics, a millisecond at a time (clock.c calls pack_tick_ms at the start of each
   millisecond, before the other models), and for a stretch of quiet milliseconds: how many
   after now_ms leave the ADC codes as they are, and the effect of that many. */
void pack_tick_ms(uint64_t now_ms);
uint64_t pack_quiet_ms(uint64_t now_ms);
void pack_skip_ms(uint64_t ms);
/* A stack's share of the current for this pack (stack.c), and the sum of its cells'
   open-circuit voltages as the physics last worked them out, mV (0 with physics off). */
void pack_stack_current(int32_t mA);
int32_t pack_ocv_mV(void);
/* The voltage stack.c gives this pack's terminals (ADC index 8), or own 1 for the pack's own
   rule (pack_model.c). */
void pack_stack_terminal(int own, int32_t mV);

/* The I2C EEPROM (eeprom_model.c). eeprom_model_boot puts the bus state back to power-on (the
   memory stays). eeprom_model_bus takes the levels the chip leaves on SCL (PB6) and SDA (PB7),
   1 for a line let go, after each change of them, and returns 1 while the device pulls SDA
   low. */
void eeprom_model_boot(void);
int eeprom_model_bus(int scl, int sda_master);

#endif
