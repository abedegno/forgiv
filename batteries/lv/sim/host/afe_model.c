/* afe_model.c: the measuring chip (AFE) on SPI1.

   The firmware only ever writes the chip (spi_afe.c; afe_read_register is never called), in
   16-bit frames addr << 9 | rw << 8 | data, with PC5 low as the chip select. The chip has no
   digital readings: it switches its analogue outputs onto two ADC inputs, and the firmware
   reads those through the ADC (stm32f10x_it.c, ADC1_2_IRQHandler).

   Registers I act on:
     1  the cell input on the cell output: ((INDEX - CELLS + 16) & 0xFF) | 0x10 (spi_afe.c:283),
        so the low four bits are the input, 0 to 15;
     2  the mode of the current amplifier output: 0x10 normal, 0x12 its low reference, 0x14 its
        high reference, 0x1C the gain reference (spi_afe.c:255-284);
     8, 9  the balance mask, high and low byte (afe_update_balancing).
   Registers 3 (the SoC LEDs) and 6 (0 at start, 0x10 around the shutdown save) are kept and do
   nothing else.

   The outputs go on ADC buffer index 4 (PB0, the current amplifier) and 5 (PB1, the selected
   cell). I put them there when a register changes, not per conversion, so the chip costs the
   ADC path nothing.

   The calibration codes: the firmware takes GAIN = (high - low) / ref and ZERO = low
   (spi_afe.c:271-272), then uses ZERO - code as the current sample. My amplifier has gain 10
   and zero 1250, so the low reference reads 1250, the gain reference 150 and the high
   reference 1250 + 10 * 150 = 2750: GAIN is exactly 10.0f and ZERO 1250. */
#include <string.h>
#include "pack_model.h"
#include "periph.h"
#include "periph_internal.h"

#define AFE_ZERO_CODE 1250
#define AFE_GAIN_REF_CODE 150
#define AFE_GAIN 10
#define ADC_CURRENT 4
#define ADC_CELL 5

#define REG_CELL 1
#define REG_MODE 2
#define REG_BALANCE_HIGH 8
#define REG_BALANCE_LOW 9
#define MODE_LOW_REF 0x12
#define MODE_HIGH_REF 0x14
#define MODE_GAIN_REF 0x1C

static uint8_t reg[128];

static void put_current_output(void) {
    switch (reg[REG_MODE]) {
    case MODE_LOW_REF:
        sim_adc_set_code(ADC_CURRENT, AFE_ZERO_CODE);
        break;
    case MODE_HIGH_REF:
        sim_adc_set_code(ADC_CURRENT, AFE_ZERO_CODE + AFE_GAIN * AFE_GAIN_REF_CODE);
        break;
    case MODE_GAIN_REF:
        sim_adc_set_code(ADC_CURRENT, AFE_GAIN_REF_CODE);
        break;
    default: { /* 0x10, and before the firmware sets a mode */
        uint16_t code, alt, alt_odd;
        int n_alt;
        pack_amplifier_output(&code, &alt, &alt_odd, &n_alt);
        periph_adc_set_split(ADC_CURRENT, code, alt, alt_odd, n_alt);
    }
    }
}

static void put_cell_output(void) { sim_adc_set_code(ADC_CELL, pack_cell_code(reg[REG_CELL] & 0x0F)); }

void afe_model_refresh(void) {
    put_current_output();
    put_cell_output();
}

/* A reset of the chip comes with the board's: registers 0, balancing off. */
void afe_model_boot(void) {
    memset(reg, 0, sizeof reg);
    pack_set_balance_mask(0);
    afe_model_refresh();
}

void afe_model_frame(uint16_t frame) {
    unsigned addr = frame >> 9;
    if (frame & 0x100u)
        return; /* a read: the reply is the 0 SPI_I2S_SendData leaves in DR */
    uint8_t data = (uint8_t)frame, old = reg[addr];
    reg[addr] = data;
    switch (addr) {
    case REG_CELL:
        if (data != old)
            put_cell_output();
        break;
    case REG_MODE:
        if (data != old)
            put_current_output();
        break;
    case REG_BALANCE_HIGH:
    case REG_BALANCE_LOW:
        pack_set_balance_mask((uint16_t)(reg[REG_BALANCE_HIGH] << 8 | reg[REG_BALANCE_LOW]));
        break;
    }
}
