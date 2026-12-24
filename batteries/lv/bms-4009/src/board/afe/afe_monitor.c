/* LTC6813 monitor on SPI1: chip select, delay and SPI transfers for the driver, the chip's
   start-up and configuration, the ten-step measurement sequence, cell balancing and the
   copy of the readings into the measurement buffers.
   4009: new. The configuration block also holds the four state-of-charge LEDs, which sit on
   monitor GPIO pins; runtime.c switches them and calls afe_apply_config. With the B5
   setting byte at 0xAA, the balancing runs a fixed rotating pattern from the B5 word.
   name: I use descriptive names; the driver's SPI helper names follow the library. */
/* at: cs_low 0x0802A66C, cs_high 0x0802A672, delay_u 0x0802A678, spi_write_array 0x0802A68E, spi_write_read 0x0802A6FA, spi_ready 0x0802A7C0, spi_read_byte 0x0802A7C4, afe_check_pwm_sctrl 0x0802A81C, afe_initialize 0x0802A902, afe_read_cells 0x0802AA10, afe_apply_config 0x0802AB0E, afe_set_discharge 0x0802AB8C, afe_schedule_balancing 0x0802AC0E, afe_store_readings 0x0802ADA4, afe_reference_off 0x0802AE30 */
/* at: afe_schedule 0x20000628, afe_config 0x20004834, bms_ic 0x20004868 */
/* at: board_set_afe_chip_select 0x0802682A, SPI_I2S_SendData 0x08031D1C, SPI_I2S_ReceiveData 0x08031D20, SPI_I2S_GetFlagStatus 0x08031DB4, wakeup_idle 0x080290D8, wakeup_sleep 0x080290F6, LTC6813_init_reg_limits 0x0802A2B4, LTC6813_wrcfg 0x0802A2E8, LTC6813_wrcfgb 0x0802A2EC, LTC6813_rdcfg 0x0802A2F0, LTC6813_rdcfgb 0x0802A2F4, LTC6813_adcv 0x0802A2F8, LTC6813_adax 0x0802A2FC, LTC6813_adstat 0x0802A300, LTC6813_rdcv 0x0802A304, LTC6813_rdaux 0x0802A30E, LTC6813_rdstat 0x0802A31A, LTC6813_pollAdc 0x0802A31E, LTC6813_wrpwm 0x0802A322, LTC6813_rdpwm 0x0802A326, LTC6813_wrsctrl 0x0802A32A, LTC6813_rdsctrl 0x0802A32E, LTC6813_wrpsb 0x0802A338, LTC6813_rdpsb 0x0802A3AA, LTC6813_init_cfg 0x0802A47C, LTC6813_set_cfgr 0x0802A480, LTC6813_init_cfgb 0x0802A4D8, LTC6813_set_cfgrb 0x0802A628 */
/* at: ascii_setting_byte 0x2000006A, ascii_setting_word 0x2000006C, afe_balance_hold 0x200000DA, measurement_minimum_cell_voltage 0x20000126, measurement_current 0x2000015C, measurement_cell_count 0x20000190, protection_flag_bytes 0x20000354, compensated_cell_voltages 0x200014D8, cell_voltage_readings 0x200014F8, raw_temperature_samples 0x20001542 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast -DSTM32F10X_CL -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x */
#include <stdlib.h>
#include <string.h>
#include "stm32f10x_spi.h"
#include "ltc681x.h"

/* Configuration written to the monitor: the CFGR fields, then the CFGRB fields. gpio[2],
   gpio[3], gpio[4] and gpiob[3] drive the state-of-charge LEDs. */
typedef struct {
    bool refon;
    bool adcopt;
    bool gpio[5];
    bool dcc[19];
    bool dcto[4];
    uint16_t uv;
    uint16_t ov;
    bool fdrf;
    bool dtmen;
    bool ps[2];
    bool gpiob[4];
    bool dccb[7];
} AfeConfig;

/* State of the measurement sequence and of the balancing. */
typedef struct {
    uint8_t reinitialize;
    uint8_t read_step;
    uint8_t release_count;
    uint8_t reserved;
    uint16_t mask;
    uint16_t ticks;
} AfeSchedule;

void board_set_afe_chip_select(int level);
extern uint8_t ascii_setting_byte;
extern uint16_t ascii_setting_word;
extern uint16_t afe_balance_hold;
extern uint16_t measurement_minimum_cell_voltage;
extern float measurement_current;
extern uint8_t measurement_cell_count;
extern uint8_t protection_flag_bytes[];
extern uint16_t compensated_cell_voltages[];
extern uint16_t cell_voltage_readings[];
extern uint16_t raw_temperature_samples[];

AfeSchedule afe_schedule;
AfeConfig afe_config;
cell_asic bms_ic[1];

/* Selects the battery monitor chip. */
void cs_low(void) {
    board_set_afe_chip_select(0);
}

/* Deselects the battery monitor chip. */
void cs_high(void) {
    board_set_afe_chip_select(1);
}

/* Busy wait. The argument is meant as microseconds; the real time depends on the clock. */
void delay_u(uint16_t micro) {
    uint16_t i;
    uint32_t j;

    for (i = 0; i < micro; i++)
        for (j = 0; j < 8; j++)
            ;
}

/* Sends len bytes. Returns 0 if the SPI flags do not change within 2000 tries. */
uint8_t spi_write_array(uint8_t len, uint8_t data[]) {
    uint8_t i;
    uint8_t tx;
    uint16_t retry;

    for (i = 0; i < len; i++) {
        tx = data[i];
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        SPI_I2S_SendData(SPI1, tx);
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        SPI_I2S_ReceiveData(SPI1);
    }
    return 1;
}

/* Sends tx_len bytes, then reads rx_len bytes. Returns 0 on a timeout. */
uint8_t spi_write_read(uint8_t tx_data[], uint8_t tx_len, uint8_t *rx_data, uint8_t rx_len) {
    uint8_t i;
    uint8_t tx;
    uint16_t retry;

    for (i = 0; i < tx_len; i++) {
        tx = tx_data[i];
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        SPI_I2S_SendData(SPI1, tx);
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        SPI_I2S_ReceiveData(SPI1);
    }
    for (i = 0; i < rx_len; i++) {
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        SPI_I2S_SendData(SPI1, 0xff);
        retry = 0;
        while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
            retry++;
            if (retry > 2000)
                return 0;
        }
        rx_data[i] = SPI_I2S_ReceiveData(SPI1);
    }
    return 1;
}

/* Always returns 1. */
uint8_t spi_ready(void) {
    return 1;
}

/* Sends one byte and returns the byte received. A timeout also returns 0. */
uint8_t spi_read_byte(uint8_t tx_dat) {
    uint16_t retry = 0;

    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_TXE) == RESET) {
        retry++;
        if (retry > 2000)
            return 0;
    }
    SPI_I2S_SendData(SPI1, tx_dat);
    retry = 0;
    while (SPI_I2S_GetFlagStatus(SPI1, SPI_I2S_FLAG_RXNE) == RESET) {
        retry++;
        if (retry > 2000)
            return 0;
    }
    return SPI_I2S_ReceiveData(SPI1);
}

/* Writes a test pattern to the PWM and S control registers (both groups), reads them back
   and returns 1 if any byte differs. */
int afe_check_pwm_sctrl(void) {
    uint8_t result = 0;
    uint8_t i;

    for (i = 0; i < 6; i++)
        bms_ic[0].pwm.tx_data[i] = 0xff;
    for (i = 0; i < 2; i++) {
        bms_ic[0].pwmb.tx_data[i] = 0xff;
        bms_ic[0].sctrlb.tx_data[i] = 0xff;
    }
    for (i = 0; i < 6; i++)
        bms_ic[0].sctrl.tx_data[i] = 0x88;
    for (i = 3; i < 5; i++)
        bms_ic[0].sctrlb.tx_data[i] = 0x88;
    LTC6813_wrpwm(1, 0, bms_ic);
    LTC6813_wrsctrl(1, 0, bms_ic);
    LTC6813_wrpsb(1, bms_ic);
    LTC6813_rdpwm(1, 0, bms_ic);
    LTC6813_rdsctrl(1, 0, bms_ic);
    LTC6813_rdpsb(1, bms_ic);
    for (i = 0; i < 6; i++) {
        if (bms_ic[0].pwm.tx_data[i] != bms_ic[0].pwm.rx_data[i])
            return 1;
        if (bms_ic[0].sctrl.tx_data[i] != bms_ic[0].sctrl.rx_data[i])
            return 1;
    }
    for (i = 0; i < 3; i++) {
        if (bms_ic[0].pwmb.tx_data[i] != bms_ic[0].pwmb.rx_data[i])
            return 1;
    }
    for (i = 3; i < 5; i++) {
        if (bms_ic[0].sctrlb.tx_data[i] != bms_ic[0].sctrlb.rx_data[i])
            return 1;
    }
    return result;
}

/* Clears the chip image and the configuration, sets the default configuration (reference
   on, LEDs off, undervoltage 2.6 V and overvoltage 3.65 V), writes both configuration
   groups and checks them and the PWM and S control registers. Returns 1 on a failure. */
int afe_initialize(void) {
    uint8_t i = 0;
    uint8_t pec_error;

    memset(bms_ic, 0, sizeof bms_ic);
    memset(&afe_config, 0, sizeof afe_config);
    do {
        afe_config.gpio[i] = 1;
        i++;
    } while (i < 2);
    for (i = 2; i < 5; i++)
        afe_config.gpio[i] = 0;
    for (i = 0; i < 3; i++)
        afe_config.gpiob[i] = 1;
    afe_config.gpiob[3] = 0;
    afe_config.uv = 26000;
    afe_config.ov = 36500;
    afe_config.refon = 1;
    afe_config.ps[0] = 0;
    afe_config.ps[1] = 0;
    afe_config.adcopt = 1;
    afe_config.dcto[0] = 1;
    wakeup_sleep(1);
    wakeup_idle(1);
    LTC6813_init_reg_limits(1, bms_ic);
    LTC6813_init_cfg(1, bms_ic);
    LTC6813_set_cfgr(0, bms_ic, afe_config.refon, afe_config.adcopt, afe_config.gpio,
                     afe_config.dcc, afe_config.dcto, afe_config.uv, afe_config.ov);
    LTC6813_wrcfg(1, bms_ic);
    LTC6813_init_cfgb(1, bms_ic);
    LTC6813_set_cfgrb(0, bms_ic, afe_config.fdrf, afe_config.dtmen, afe_config.ps,
                      afe_config.gpiob, afe_config.dccb);
    LTC6813_wrcfgb(1, bms_ic);
    pec_error = LTC6813_rdcfg(1, bms_ic);
    if (pec_error != 0)
        return 1;
    pec_error = LTC6813_rdcfgb(1, bms_ic);
    if (pec_error != 0)
        return 1;
    if (afe_check_pwm_sctrl() != 0)
        return 1;
    return 0;
}

/* One step of the measurement sequence per call: check (or redo) the configuration, start
   and read the cell conversion, then the GPIO conversion, then the three status
   conversions. Returns 1 if the configuration check fails. */
int afe_read_cells(void) {
    uint8_t pec_error;

    if (afe_schedule.read_step == 0) {
        if (afe_schedule.reinitialize == 1) {
            afe_initialize();
        } else {
            pec_error = LTC6813_rdcfg(1, bms_ic);
            if (pec_error != 0)
                return 1;
            pec_error = LTC6813_rdcfgb(1, bms_ic);
            if (pec_error != 0)
                return 1;
        }
        afe_schedule.read_step++;
    } else if (afe_schedule.read_step == 1) {
        LTC6813_adcv(3, 0, 0);
        afe_schedule.read_step++;
    } else if (afe_schedule.read_step == 2) {
        LTC6813_pollAdc();
        afe_schedule.read_step++;
    } else if (afe_schedule.read_step == 3) {
        afe_schedule.read_step = 4;
        LTC6813_rdcv(0, 1, bms_ic);
    } else if (afe_schedule.read_step == 4) {
        afe_schedule.read_step = 5;
        LTC6813_adax(2, 0);
    } else if (afe_schedule.read_step == 5) {
        afe_schedule.read_step = 6;
        LTC6813_pollAdc();
    } else if (afe_schedule.read_step == 6) {
        afe_schedule.read_step = 7;
        LTC6813_rdaux(0, 1, bms_ic);
    } else if (afe_schedule.read_step == 7) {
        afe_schedule.read_step = 8;
        LTC6813_adstat(2, 1);
        LTC6813_adstat(2, 2);
        LTC6813_adstat(2, 3);
    } else if (afe_schedule.read_step == 8) {
        afe_schedule.read_step = 9;
        LTC6813_pollAdc();
    } else if (afe_schedule.read_step == 9) {
        afe_schedule.read_step = 0;
        LTC6813_rdstat(0, 1, bms_ic);
    }
    return 0;
}

/* Writes the configuration (LEDs, discharge and thresholds) and reads it back. Returns 1
   if the read-back fails. */
int afe_apply_config(void) {
    uint8_t pec_error;

    LTC6813_set_cfgrb(0, bms_ic, afe_config.fdrf, afe_config.dtmen, afe_config.ps,
                      afe_config.gpiob, afe_config.dccb);
    LTC6813_set_cfgr(0, bms_ic, afe_config.refon, afe_config.adcopt, afe_config.gpio,
                     afe_config.dcc, afe_config.dcto, afe_config.uv, afe_config.ov);
    LTC6813_wrcfg(1, bms_ic);
    LTC6813_wrcfgb(1, bms_ic);
    pec_error = LTC6813_rdcfg(1, bms_ic);
    if (pec_error != 0)
        return 1;
    pec_error = LTC6813_rdcfgb(1, bms_ic);
    if (pec_error != 0)
        return 1;
    return 0;
}

/* Sets the discharge switches of cells 1 to 16 from a bit mask and writes the
   configuration. Returns 1 if the read-back fails. */
int afe_set_discharge(uint16_t mask) {
    uint8_t i;
    uint8_t pec_error;

    for (i = 0; i < 16; i++) {
        if ((1 << i) & mask)
            afe_config.dcc[i] = 1;
        else
            afe_config.dcc[i] = 0;
    }
    LTC6813_set_cfgr(0, bms_ic, afe_config.refon, afe_config.adcopt, afe_config.gpio,
                     afe_config.dcc, afe_config.dcto, afe_config.uv, afe_config.ov);
    LTC6813_wrcfg(1, bms_ic);
    LTC6813_wrcfgb(1, bms_ic);
    pec_error = LTC6813_rdcfg(1, bms_ic);
    if (pec_error != 0)
        return 1;
    pec_error = LTC6813_rdcfgb(1, bms_ic);
    if (pec_error != 0)
        return 1;
    return 0;
}

/* Balancing cycle, one tick per call. Normally: up to tick 25 the cells at least 2.6 V and
   50 mV (200 mV at 1 A or more) above the lowest cell discharge, while the lowest cell is
   above 2.0 V and hardware fault bit 4 is clear; up to tick 50 the switches are released
   (a measurement window); then the cycle restarts. With the B5 byte at 0xAA the B5 word is
   the mask for ticks 1 to 50, ticks 51 to 150 release, and the word then rotates through
   0x1111, 0x2222, 0x4444 and 0x8888. */
void afe_schedule_balancing(void) {
    uint8_t i = 0;
    uint16_t mask = 0;
    uint16_t previous;
    int current;

    afe_schedule.ticks++;
    if (ascii_setting_byte == 0xaa) {
        if (afe_schedule.ticks <= 50) {
            { unsigned int z; z = (unsigned int)(ascii_setting_word == 0); }
            afe_balance_hold = ascii_setting_word;
            previous = afe_schedule.mask;
            if (afe_balance_hold != 0 || previous != 0)
                afe_set_discharge(ascii_setting_word);
            afe_schedule.mask = afe_balance_hold;
        } else if (afe_schedule.ticks <= 100) {
            afe_balance_hold = 0;
        } else if (afe_schedule.ticks <= 150) {
            afe_balance_hold = 0;
            if (afe_schedule.release_count++ < 3) {
                afe_schedule.release_count = 3;
                afe_set_discharge(afe_balance_hold);
            }
            afe_schedule.mask = 0;
        } else {
            afe_schedule.ticks = 0;
            if (ascii_setting_word == 0x1111)
                ascii_setting_word = 0x2222;
            else if (ascii_setting_word == 0x2222)
                ascii_setting_word = 0x4444;
            else if (ascii_setting_word == 0x4444)
                ascii_setting_word = 0x8888;
            else if (ascii_setting_word == 0x8888)
                ascii_setting_word = 0x1111;
        }
    } else if (afe_schedule.ticks <= 25) {
        afe_schedule.release_count = 0;
        current = abs((int)measurement_current);
        if (current < 1000) {
            for (i = 0; i < measurement_cell_count; i++) {
                if (compensated_cell_voltages[i] >= 2600 &&
                    compensated_cell_voltages[i] >= measurement_minimum_cell_voltage + 50 &&
                    measurement_minimum_cell_voltage > 2000 &&
                    !(protection_flag_bytes[4] & 0x10))
                    mask |= 1 << i;
            }
            afe_balance_hold = mask;
            previous = afe_schedule.mask;
            if (mask != 0 || previous != 0)
                afe_set_discharge(mask);
            afe_schedule.mask = afe_balance_hold;
        } else {
            for (i = 0; i < measurement_cell_count; i++) {
                if (compensated_cell_voltages[i] >= 2600 &&
                    compensated_cell_voltages[i] >= measurement_minimum_cell_voltage + 200 &&
                    measurement_minimum_cell_voltage > 2000 &&
                    !(protection_flag_bytes[4] & 0x10))
                    mask |= 1 << i;
            }
            afe_balance_hold = mask;
            previous = afe_schedule.mask;
            if (mask != 0 || previous != 0)
                afe_set_discharge(mask);
            afe_schedule.mask = afe_balance_hold;
        }
    } else if (afe_schedule.ticks <= 50) {
        afe_balance_hold = 0;
        if (afe_schedule.release_count++ < 3) {
            afe_schedule.release_count = 3;
            afe_set_discharge(afe_balance_hold);
        }
        afe_schedule.mask = 0;
    } else {
        afe_schedule.ticks = 0;
    }
}

/* Copies the cell codes (in mV) and five GPIO codes into the measurement buffers; the GPIO
   readings become 12-bit ADC counts of a 3.3 V reference. */
int afe_store_readings(void) {
    uint8_t i = 0;
    uint16_t cells[18] = {0};
    uint32_t gpio[5] = {0};

    for (i = 0; i < 16; i++)
        cells[i] = bms_ic[0].cells.c_codes[i] / 10;
    gpio[0] = bms_ic[0].aux.a_codes[0] / 10;
    gpio[2] = bms_ic[0].aux.a_codes[1] / 10;
    gpio[1] = bms_ic[0].aux.a_codes[6] / 10;
    gpio[3] = bms_ic[0].aux.a_codes[7] / 10;
    gpio[4] = bms_ic[0].aux.a_codes[8] / 10;
    for (i = 0; i < 5; i++)
        raw_temperature_samples[i] = (gpio[i] << 12) / 3300;
    memcpy(cell_voltage_readings, cells, 32);
    return 0;
}

/* Switches the monitor's reference off and writes the configuration. Unused. */
int8_t afe_reference_off(void) {
    afe_config.refon = 0;
    LTC6813_set_cfgr(0, bms_ic, afe_config.refon, afe_config.adcopt, afe_config.gpio,
                     afe_config.dcc, afe_config.dcto, afe_config.uv, afe_config.ov);
    LTC6813_wrcfg(1, bms_ic);
    return LTC6813_rdcfgb(1, bms_ic);
}
