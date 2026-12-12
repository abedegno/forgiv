/* periph.h: the outside of the peripheral models, for tests and for the models of later tasks.

   The ST StdPeriph functions the firmware calls are defined in periph_gpio.c, periph_timer.c,
   periph_adc.c, periph_misc.c and periph_usart_min.c, under ST's names. They work on the
   register memory at the real addresses (sim_reg), so the firmware's few direct register
   reads and writes see the same state.

   Inputs set here (pin levels, ADC codes) are the battery's surroundings: they stay as set
   across sim_boot. Register state is reset by each sim_boot. */
#ifndef SIM_PERIPH_H
#define SIM_PERIPH_H
#include <stddef.h>
#include <stdint.h>

/* The level the chip drives on an output pin (its ODR bit): 0 or 1. port is 'A' to 'E'. */
int sim_gpio_out(char port, int pin);

/* Drives an input pin from outside: level 0 or 1, or -1 to let go of it, so that its pull-up
   or pull-down (or 0 for a floating pin) decides. An edge on a pin routed to an EXTI line
   raises that line's interrupt as the chip would. */
void sim_gpio_in(char port, int pin, int level);

/* Called on every GPIO_SetBits and GPIO_ResetBits (the only writes the firmware makes), with
   the pins written and the level. NULL turns it off. One callback at a time. */
void sim_on_gpio_write(void (*cb)(char port, uint16_t pins, int level));

/* The code the ADC converts for DMA buffer index 0 to 10 (the rank order of
   board_initialize_adc_dma: 0 PA1, 1 PA2, 2 PA3, 3 PA4, 4 PB0, 5 PB1, 6 PC0, 7 PC1, 8 PC2,
   9 PC3, 10 PA0). The buffer address comes from DMA_Init, so it is the firmware's own. The
   pack model (pack_model.h) sets indices 0 to 3 and 6 to 9 when its values change, and the
   measuring chip model sets 4 and 5 whenever the firmware changes its cell or mode register;
   a code set here lasts until then. */
void sim_adc_set_code(int index, uint16_t code);

/* Sets a backup register, now and for the next sim_boot (after that boot the registers
   start at 0 again). reg is the value the firmware passes to BKP_ReadBackupRegister: ST's
   BKP_DRx constant, the register's offset from the BKP base. The firmware's RTC mark uses
   4, which is BKP_DR1. */
void sim_bkp_set(int reg, uint16_t v);

/* Queues a byte for USART1 to UART5 (usart 1 to 5) to receive. The byte moves into the data
   register at once if it is empty, else one byte each millisecond, setting RXNE and raising
   the interrupt if RXNEIE is on. Task 7's byte timing builds on this. */
void sim_usart_queue_rx(int usart, uint8_t byte);

/* Copies out up to max of the bytes USART1 to UART5 (usart 1 to 5) has sent since the last call
   or boot, oldest first, and forgets them. Keeps the first 256. A stand-in for tests until the
   port of Task 7. */
size_t sim_usart_take_tx(int usart, uint8_t *buf, size_t max);

#endif
