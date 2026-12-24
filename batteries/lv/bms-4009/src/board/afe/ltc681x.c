/* LTC681x battery monitor driver: wake-up, command and register transfers with the PEC15
   check, conversions, register reads and the configuration setters.
   4009: new. The code follows the Analog Devices LTC681x library. The vendor replaced most
   heap buffers with 256-byte stack buffers (rdaux and rdstat keep malloc), extended the
   discharge setter to cells 13 to 16 in configuration B, and reads the chip order as
   unreversed when isospi_reverse is zero.
   name: I use the library's file and function names. */
/* at: wakeup_idle 0x080290D8, wakeup_sleep 0x080290F6, pec15_calc 0x0802911A, cmd_68 0x08029148, write_68 0x0802917A, read_68 0x0802920C, LTC681x_wrcfg 0x08029290, LTC681x_wrcfgb 0x080292E4, LTC681x_check_pec 0x08029338, LTC681x_rdcfg 0x0802946A, LTC681x_rdcfgb 0x08029510, LTC681x_adcv 0x080295A0, LTC681x_adax 0x080295C2, LTC681x_adstat 0x080295E0, LTC681x_adcvsc 0x080295FE, LTC681x_adcvax 0x08029622, parse_cells 0x0802964A, LTC681x_rdcv_reg 0x080296BC, LTC681x_rdcv 0x0802974E, LTC681x_rdaux_reg 0x08029824, LTC681x_rdaux 0x0802989E, LTC681x_rdstat_reg 0x08029978, LTC681x_rdstat 0x080299D2, LTC681x_pladc 0x08029C0C, LTC681x_pollAdc 0x08029C48, LTC681x_adol 0x08029C9A, LTC681x_wrpwm 0x08029CBA, LTC681x_rdpwm 0x08029D28, LTC681x_wrsctrl 0x08029DCC, LTC681x_rdsctrl 0x08029E38, LTC681x_stsctrl 0x08029ED8, LTC681x_clrsctrl 0x08029F0A, LTC681x_wrcomm 0x08029F1A, LTC681x_rdcomm 0x08029F70, LTC681x_stcomm 0x0802A000, LTC681x_reset_crc_count 0x0802A048, LTC681x_init_cfg 0x0802A0AE, LTC681x_set_cfgr_ov 0x0802A0D6, LTC681x_set_cfgr_uv 0x0802A0F8, LTC681x_set_cfgr_dcto 0x0802A11E, LTC681x_set_cfgr_dis 0x0802A156, LTC681x_set_cfgr_gpio 0x0802A1DA, LTC681x_set_cfgr_adcopt 0x0802A216, LTC681x_set_cfgr_refon 0x0802A23A, LTC681x_set_cfgr 0x0802A25E */
/* at: crc15Table 0x08039A18 */
/* at: cs_low 0x0802A66C, cs_high 0x0802A672, delay_u 0x0802A678, spi_write_array 0x0802A68E, spi_write_read 0x0802A6FA, spi_read_byte 0x0802A7C4, malloc 0x08037F8C, free 0x08037FEA */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
#include <stdlib.h>
#include "ltc681x.h"

const uint16_t crc15Table[256] = {
    0x0000, 0xc599, 0xceab, 0x0b32, 0xd8cf, 0x1d56, 0x1664, 0xd3fd,
    0xf407, 0x319e, 0x3aac, 0xff35, 0x2cc8, 0xe951, 0xe263, 0x27fa,
    0xad97, 0x680e, 0x633c, 0xa6a5, 0x7558, 0xb0c1, 0xbbf3, 0x7e6a,
    0x5990, 0x9c09, 0x973b, 0x52a2, 0x815f, 0x44c6, 0x4ff4, 0x8a6d,
    0x5b2e, 0x9eb7, 0x9585, 0x501c, 0x83e1, 0x4678, 0x4d4a, 0x88d3,
    0xaf29, 0x6ab0, 0x6182, 0xa41b, 0x77e6, 0xb27f, 0xb94d, 0x7cd4,
    0xf6b9, 0x3320, 0x3812, 0xfd8b, 0x2e76, 0xebef, 0xe0dd, 0x2544,
    0x02be, 0xc727, 0xcc15, 0x098c, 0xda71, 0x1fe8, 0x14da, 0xd143,
    0xf3c5, 0x365c, 0x3d6e, 0xf8f7, 0x2b0a, 0xee93, 0xe5a1, 0x2038,
    0x07c2, 0xc25b, 0xc969, 0x0cf0, 0xdf0d, 0x1a94, 0x11a6, 0xd43f,
    0x5e52, 0x9bcb, 0x90f9, 0x5560, 0x869d, 0x4304, 0x4836, 0x8daf,
    0xaa55, 0x6fcc, 0x64fe, 0xa167, 0x729a, 0xb703, 0xbc31, 0x79a8,
    0xa8eb, 0x6d72, 0x6640, 0xa3d9, 0x7024, 0xb5bd, 0xbe8f, 0x7b16,
    0x5cec, 0x9975, 0x9247, 0x57de, 0x8423, 0x41ba, 0x4a88, 0x8f11,
    0x057c, 0xc0e5, 0xcbd7, 0x0e4e, 0xddb3, 0x182a, 0x1318, 0xd681,
    0xf17b, 0x34e2, 0x3fd0, 0xfa49, 0x29b4, 0xec2d, 0xe71f, 0x2286,
    0xa213, 0x678a, 0x6cb8, 0xa921, 0x7adc, 0xbf45, 0xb477, 0x71ee,
    0x5614, 0x938d, 0x98bf, 0x5d26, 0x8edb, 0x4b42, 0x4070, 0x85e9,
    0x0f84, 0xca1d, 0xc12f, 0x04b6, 0xd74b, 0x12d2, 0x19e0, 0xdc79,
    0xfb83, 0x3e1a, 0x3528, 0xf0b1, 0x234c, 0xe6d5, 0xede7, 0x287e,
    0xf93d, 0x3ca4, 0x3796, 0xf20f, 0x21f2, 0xe46b, 0xef59, 0x2ac0,
    0x0d3a, 0xc8a3, 0xc391, 0x0608, 0xd5f5, 0x106c, 0x1b5e, 0xdec7,
    0x54aa, 0x9133, 0x9a01, 0x5f98, 0x8c65, 0x49fc, 0x42ce, 0x8757,
    0xa0ad, 0x6534, 0x6e06, 0xab9f, 0x7862, 0xbdfb, 0xb6c9, 0x7350,
    0x51d6, 0x944f, 0x9f7d, 0x5ae4, 0x8919, 0x4c80, 0x47b2, 0x822b,
    0xa5d1, 0x6048, 0x6b7a, 0xaee3, 0x7d1e, 0xb887, 0xb3b5, 0x762c,
    0xfc41, 0x39d8, 0x32ea, 0xf773, 0x248e, 0xe117, 0xea25, 0x2fbc,
    0x0846, 0xcddf, 0xc6ed, 0x0374, 0xd089, 0x1510, 0x1e22, 0xdbbb,
    0x0af8, 0xcf61, 0xc453, 0x01ca, 0xd237, 0x17ae, 0x1c9c, 0xd905,
    0xfeff, 0x3b66, 0x3054, 0xf5cd, 0x2630, 0xe3a9, 0xe89b, 0x2d02,
    0xa76f, 0x62f6, 0x69c4, 0xac5d, 0x7fa0, 0xba39, 0xb10b, 0x7492,
    0x5368, 0x96f1, 0x9dc3, 0x585a, 0x8ba7, 0x4e3e, 0x450c, 0x8095};

/* Wakes the chips' serial link from idle by sending one byte to each. */
void wakeup_idle(uint8_t total_ic) {
    int i;

    for (i = 0; i < total_ic; i++) {
        cs_low();
        spi_read_byte(0xff);
        cs_high();
    }
}

/* Wakes the chips from sleep with a long select pulse for each. */
void wakeup_sleep(uint8_t total_ic) {
    int i;

    for (i = 0; i < total_ic; i++) {
        cs_low();
        delay_u(200);
        cs_high();
        delay_u(10);
    }
}

/* The 15-bit packet error code, from the table. The result is shifted left one bit, as the chip
   expects. */
uint16_t pec15_calc(uint8_t len, uint8_t *data) {
    uint16_t remainder, addr;
    uint8_t i;

    remainder = 16;
    for (i = 0; i < len; i++) {
        addr = ((remainder >> 7) ^ data[i]) & 0xff;
        remainder = (remainder << 8) ^ crc15Table[addr];
    }
    return remainder * 2;
}

/* Sends a 2-byte command with its PEC. */
void cmd_68(uint8_t tx_cmd[2]) {
    uint8_t cmd[4];
    uint16_t cmd_pec;

    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_array(4, cmd);
    cs_high();
}

/* Sends a command and 6 bytes for each chip, each with a PEC. The last chip's data goes first.
   */
void write_68(uint8_t total_ic, uint8_t tx_cmd[2], uint8_t data[]) {
    const uint8_t BYTES_IN_REG = 6;
    const uint8_t CMD_LEN = 4 + 8 * total_ic;
    uint8_t cmd[256] = {0};
    uint16_t data_pec;
    uint16_t cmd_pec;
    uint8_t cmd_index;
    uint8_t current_ic;
    uint8_t current_byte;

    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cmd_index = 4;
    for (current_ic = total_ic; current_ic > 0; current_ic--) {
        for (current_byte = 0; current_byte < BYTES_IN_REG; current_byte++) {
            cmd[cmd_index] = data[(current_ic - 1) * 6 + current_byte];
            cmd_index = cmd_index + 1;
        }
        data_pec = (uint16_t)pec15_calc(BYTES_IN_REG, &data[(current_ic - 1) * 6]);
        cmd[cmd_index] = (uint8_t)(data_pec >> 8);
        cmd[cmd_index + 1] = (uint8_t)data_pec;
        cmd_index = cmd_index + 2;
    }
    cs_low();
    spi_write_array(CMD_LEN, cmd);
    cs_high();
}

/* Sends a command and reads 8 bytes for each chip. Returns -1 if any PEC is wrong. */
int8_t read_68(uint8_t total_ic, uint8_t tx_cmd[2], uint8_t *rx_data) {
    const uint8_t BYTES_IN_REG = 8;
    uint8_t cmd[4];
    uint8_t data[256];
    int8_t pec_error = 0;
    uint16_t cmd_pec;
    uint16_t data_pec;
    uint16_t received_pec;
    uint8_t current_ic;
    uint8_t current_byte;

    cmd[0] = tx_cmd[0];
    cmd[1] = tx_cmd[1];
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_read(cmd, 4, data, BYTES_IN_REG * total_ic);
    cs_high();
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        for (current_byte = 0; current_byte < BYTES_IN_REG; current_byte++)
            rx_data[current_ic * 8 + current_byte] = data[current_byte + current_ic * BYTES_IN_REG];
        received_pec = (rx_data[current_ic * 8 + 6] << 8) + rx_data[current_ic * 8 + 7];
        data_pec = pec15_calc(6, &rx_data[current_ic * 8]);
        if (received_pec != data_pec)
            pec_error = -1;
    }
    return pec_error;
}

/* Writes configuration register A of every chip. */
void LTC681x_wrcfg(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x00, 0x01};
    uint8_t write_buffer[256];
    uint8_t write_count = 0;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    uint8_t data;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        { uint32_t z; z = (uint32_t)(&write_buffer[write_count + 1] != &write_buffer[write_count]); }
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (data = 0; data < 6; data++) {
            write_buffer[write_count] = ic[c_ic].config.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Writes configuration register B of every chip. */
void LTC681x_wrcfgb(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x00, 0x24};
    uint8_t write_buffer[256];
    uint8_t write_count = 0;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    uint8_t data;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (data = 0; data < 6; data++) {
            write_buffer[write_count] = ic[c_ic].configb.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Adds the PEC errors of the last read to the error counters. */
void LTC681x_check_pec(uint8_t total_ic, uint8_t reg, cell_asic ic[]) {
    int current_ic;
    int i;

    switch (reg) {
    case CFGR:
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            ic[current_ic].crc_count.pec_count =
                ic[current_ic].crc_count.pec_count + ic[current_ic].config.rx_pec_match;
            ic[current_ic].crc_count.cfgr_count =
                ic[current_ic].crc_count.cfgr_count + ic[current_ic].config.rx_pec_match;
        }
        break;
    case CFGRB:
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            ic[current_ic].crc_count.pec_count =
                ic[current_ic].crc_count.pec_count + ic[current_ic].configb.rx_pec_match;
            ic[current_ic].crc_count.cfgr_count =
                ic[current_ic].crc_count.cfgr_count + ic[current_ic].configb.rx_pec_match;
        }
        break;
    case CELL:
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            for (i = 0; i < ic[0].ic_reg.num_cv_reg; i++) {
                ic[current_ic].crc_count.pec_count =
                    ic[current_ic].crc_count.pec_count + ic[current_ic].cells.pec_match[i];
                ic[current_ic].crc_count.cell_count[i] =
                    ic[current_ic].crc_count.cell_count[i] + ic[current_ic].cells.pec_match[i];
            }
        }
        break;
    case AUX:
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            for (i = 0; i < ic[0].ic_reg.num_gpio_reg; i++) {
                ic[current_ic].crc_count.pec_count =
                    ic[current_ic].crc_count.pec_count + ic[current_ic].aux.pec_match[i];
                ic[current_ic].crc_count.aux_count[i] =
                    ic[current_ic].crc_count.aux_count[i] + ic[current_ic].aux.pec_match[i];
            }
        }
        break;
    case STAT:
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            for (i = 0; i < ic[0].ic_reg.num_stat_reg - 1; i++) {
                ic[current_ic].crc_count.pec_count =
                    ic[current_ic].crc_count.pec_count + ic[current_ic].stat.pec_match[i];
                ic[current_ic].crc_count.stat_count[i] =
                    ic[current_ic].crc_count.stat_count[i] + ic[current_ic].stat.pec_match[i];
            }
        }
        break;
    default:
        break;
    }
}

/* Reads configuration register A of every chip and checks the PEC. */
int8_t LTC681x_rdcfg(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x00, 0x02};
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 8; byte++)
            ic[c_ic].config.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].config.rx_pec_match = 1;
        else
            ic[c_ic].config.rx_pec_match = 0;
    }
    LTC681x_check_pec(total_ic, CFGR, ic);
    return pec_error;
}

/* Reads configuration register B of every chip and checks the PEC. */
int8_t LTC681x_rdcfgb(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x00, 0x26};
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 8; byte++)
            ic[c_ic].configb.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].configb.rx_pec_match = 1;
        else
            ic[c_ic].configb.rx_pec_match = 0;
    }
    LTC681x_check_pec(total_ic, CFGRB, ic);
    return pec_error;
}

/* Starts a cell voltage conversion. */
void LTC681x_adcv(uint8_t MD, uint8_t DCP, uint8_t CH) {
    uint8_t cmd[4];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x60 + (DCP << 4) + CH;
    cmd_68(cmd);
}

/* Starts a GPIO and reference conversion. */
void LTC681x_adax(uint8_t MD, uint8_t CHG) {
    uint8_t cmd[4];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x60 + CHG;
    cmd_68(cmd);
}

/* Starts a status conversion. */
void LTC681x_adstat(uint8_t MD, uint8_t CHST) {
    uint8_t cmd[4];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + 0x68 + CHST;
    cmd_68(cmd);
}

/* Starts a combined cell and sum of cells conversion. */
void LTC681x_adcvsc(uint8_t MD, uint8_t DCP) {
    uint8_t cmd[2];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits | 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits | 0x60 | (DCP << 4) | 0x07;
    cmd_68(cmd);
}

/* Starts a combined cell and GPIO conversion. */
void LTC681x_adcvax(uint8_t MD, uint8_t DCP) {
    uint8_t cmd[2];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits | 0x04;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits | ((DCP & 0x01) << 4) + 0x6f;
    cmd_68(cmd);
}

/* Unpacks one chip's register of three readings and checks its PEC. Returns 1 if the PEC is
   wrong. */
int8_t parse_cells(uint8_t current_ic, uint8_t cell_reg, uint8_t cell_data[],
                   uint16_t *cell_codes, uint8_t *ic_pec) {
    const uint8_t BYT_IN_REG = 6;
    const uint8_t CELL_IN_REG = 3;
    int8_t pec_error = 0;
    uint16_t parsed_cell;
    uint16_t received_pec;
    uint16_t data_pec;
    uint8_t data_counter = current_ic * NUM_RX_BYT;
    uint8_t current_cell;

    for (current_cell = 0; current_cell < CELL_IN_REG; current_cell++) {
        parsed_cell = cell_data[data_counter] + (cell_data[data_counter + 1] << 8);
        cell_codes[current_cell + (cell_reg - 1) * CELL_IN_REG] = parsed_cell;
        data_counter = data_counter + 2;
    }
    received_pec = (cell_data[data_counter] << 8) | cell_data[data_counter + 1];
    data_pec = pec15_calc(BYT_IN_REG, &cell_data[current_ic * NUM_RX_BYT]);
    if (received_pec != data_pec) {
        pec_error = 1;
        ic_pec[cell_reg - 1] = 1;
    } else {
        ic_pec[cell_reg - 1] = 0;
    }
    data_counter = data_counter + 2;
    return pec_error;
}

/* Reads one cell voltage register group (1 to 6) from every chip. */
void LTC681x_rdcv_reg(uint8_t reg, uint8_t total_ic, uint8_t *data) {
    const uint8_t REG_LEN = 8;
    uint8_t cmd[4];
    uint16_t cmd_pec;

    if (reg == 1) {
        cmd[1] = 0x04;
        cmd[0] = 0x00;
    } else if (reg == 2) {
        cmd[1] = 0x06;
        cmd[0] = 0x00;
    } else if (reg == 3) {
        cmd[1] = 0x08;
        cmd[0] = 0x00;
    } else if (reg == 4) {
        cmd[1] = 0x0a;
        cmd[0] = 0x00;
    } else if (reg == 5) {
        cmd[1] = 0x09;
        cmd[0] = 0x00;
    } else if (reg == 6) {
        cmd[1] = 0x0b;
        cmd[0] = 0x00;
    }
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_read(cmd, 4, data, REG_LEN * total_ic);
    cs_high();
}

/* Reads one cell voltage group, or all of them when reg is 0. */
uint8_t LTC681x_rdcv(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;
    uint8_t cell_data[256] = {0};
    uint8_t c_ic = 0;
    uint8_t cell_reg;
    int current_ic;

    if (reg == 0) {
        for (cell_reg = 1; cell_reg < ic[0].ic_reg.num_cv_reg + 1; cell_reg++) {
            LTC681x_rdcv_reg(cell_reg, total_ic, cell_data);
            for (current_ic = 0; current_ic < total_ic; current_ic++) {
                if (ic->isospi_reverse == 0)
                    c_ic = current_ic;
                else
                    c_ic = total_ic - current_ic - 1;
                pec_error = pec_error + parse_cells(current_ic, cell_reg, cell_data,
                                                    &ic[c_ic].cells.c_codes[0],
                                                    &ic[c_ic].cells.pec_match[0]);
            }
        }
    } else {
        LTC681x_rdcv_reg(reg, total_ic, cell_data);
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            if (ic->isospi_reverse == 0)
                c_ic = current_ic;
            else
                c_ic = total_ic - current_ic - 1;
            pec_error = pec_error + parse_cells(current_ic, reg, &cell_data[8 * c_ic],
                                                &ic[c_ic].cells.c_codes[0],
                                                &ic[c_ic].cells.pec_match[0]);
        }
    }
    LTC681x_check_pec(total_ic, CELL, ic);
    return pec_error;
}

/* Reads one GPIO register group from every chip. */
void LTC681x_rdaux_reg(uint8_t reg, uint8_t total_ic, uint8_t *data) {
    const uint8_t REG_LEN = 8;
    uint8_t cmd[4];
    uint16_t cmd_pec;

    if (reg == 1) {
        cmd[1] = 0x0c;
        cmd[0] = 0x00;
    } else if (reg == 2) {
        cmd[1] = 0x0e;
        cmd[0] = 0x00;
    } else if (reg == 3) {
        cmd[1] = 0x0d;
        cmd[0] = 0x00;
    } else if (reg == 4) {
        cmd[1] = 0x0f;
        cmd[0] = 0x00;
    } else {
        cmd[1] = 0x0c;
        cmd[0] = 0x00;
    }
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_read(cmd, 4, data, REG_LEN * total_ic);
    cs_high();
}

/* Reads one GPIO group, or all of them when reg is 0. It returns the PEC result of the last
   register only. */
int8_t LTC681x_rdaux(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    uint8_t *data;
    int8_t pec_error = 0;
    uint8_t c_ic = 0;
    uint8_t gpio_reg;
    int current_ic;

    data = (uint8_t *)malloc(NUM_RX_BYT * total_ic * sizeof(uint8_t));
    if (reg == 0) {
        for (gpio_reg = 1; gpio_reg < ic[0].ic_reg.num_gpio_reg + 1; gpio_reg++) {
            LTC681x_rdaux_reg(gpio_reg, total_ic, data);
            for (current_ic = 0; current_ic < total_ic; current_ic++) {
                if (ic->isospi_reverse == 0)
                    c_ic = current_ic;
                else
                    c_ic = total_ic - current_ic - 1;
                pec_error = parse_cells(current_ic, gpio_reg, data, &ic[c_ic].aux.a_codes[0],
                                        &ic[c_ic].aux.pec_match[0]);
            }
        }
    } else {
        LTC681x_rdaux_reg(reg, total_ic, data);
        for (current_ic = 0; current_ic < total_ic; current_ic++) {
            if (ic->isospi_reverse == 0)
                c_ic = current_ic;
            else
                c_ic = total_ic - current_ic - 1;
            pec_error = parse_cells(current_ic, reg, data, &ic[c_ic].aux.a_codes[0],
                                    &ic[c_ic].aux.pec_match[0]);
        }
    }
    LTC681x_check_pec(total_ic, AUX, ic);
    free(data);
    return pec_error;
}

/* Reads one status register group from every chip. */
void LTC681x_rdstat_reg(uint8_t reg, uint8_t total_ic, uint8_t *data) {
    const uint8_t REG_LEN = 8;
    uint8_t cmd[4];
    uint16_t cmd_pec;

    if (reg == 1) {
        cmd[1] = 0x10;
        cmd[0] = 0x00;
    } else if (reg == 2) {
        cmd[1] = 0x12;
        cmd[0] = 0x00;
    } else {
        cmd[1] = 0x10;
        cmd[0] = 0x00;
    }
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_read(cmd, 4, data, REG_LEN * total_ic);
    cs_high();
}

/* Reads one status group, or both when reg is 0. The buffer holds 12 bytes for each chip. */
int8_t LTC681x_rdstat(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    const uint8_t BYT_IN_REG = 6;
    const uint8_t GPIO_IN_REG = 3;
    uint8_t *data;
    uint8_t data_counter = 0;
    int8_t pec_error = 0;
    uint16_t parsed_stat;
    uint16_t received_pec;
    uint16_t data_pec;
    uint8_t c_ic = 0;
    uint8_t stat_reg;
    uint8_t current_ic;
    uint8_t current_stat;
    int current_ic_2;

    data = (uint8_t *)malloc(12 * total_ic * sizeof(uint8_t));
    if (reg == 0) {
        for (stat_reg = 1; stat_reg < 3; stat_reg++) {
            data_counter = 0;
            LTC681x_rdstat_reg(stat_reg, total_ic, data);
            for (current_ic = 0; current_ic < total_ic; current_ic++) {
                if (ic->isospi_reverse == 0)
                    c_ic = current_ic;
                else
                    c_ic = total_ic - current_ic - 1;
                if (stat_reg == 1) {
                    for (current_stat = 0; current_stat < GPIO_IN_REG; current_stat++) {
                        parsed_stat = data[data_counter] + (data[data_counter + 1] << 8);
                        ic[c_ic].stat.stat_codes[current_stat] = parsed_stat;
                        data_counter = data_counter + 2;
                    }
                } else if (stat_reg == 2) {
                    parsed_stat = data[data_counter] + (data[data_counter + 1] << 8);
                    data_counter = data_counter + 2;
                    ic[c_ic].stat.stat_codes[3] = parsed_stat;
                    ic[c_ic].stat.flags[0] = data[data_counter++];
                    ic[c_ic].stat.flags[1] = data[data_counter++];
                    ic[c_ic].stat.flags[2] = data[data_counter++];
                    ic[c_ic].stat.mux_fail[0] = (data[data_counter] & 0x02) >> 1;
                    ic[c_ic].stat.thsd[0] = data[data_counter++] & 0x01;
                }
                received_pec = (data[data_counter] << 8) + data[data_counter + 1];
                data_pec = pec15_calc(BYT_IN_REG, &data[current_ic * NUM_RX_BYT]);
                if (received_pec != data_pec) {
                    pec_error = -1;
                    ic[c_ic].stat.pec_match[stat_reg - 1] = 1;
                } else {
                    ic[c_ic].stat.pec_match[stat_reg - 1] = 0;
                }
                data_counter = data_counter + 2;
            }
        }
    } else {
        LTC681x_rdstat_reg(reg, total_ic, data);
        for (current_ic_2 = 0; current_ic_2 < total_ic; current_ic_2++) {
            if (ic->isospi_reverse == 0)
                c_ic = current_ic_2;
            else
                c_ic = total_ic - current_ic_2 - 1;
            if (reg == 1) {
                for (current_stat = 0; current_stat < GPIO_IN_REG; current_stat++) {
                    parsed_stat = data[data_counter] + (data[data_counter + 1] << 8);
                    ic[c_ic].stat.stat_codes[current_stat] = parsed_stat;
                    data_counter = data_counter + 2;
                }
            } else if (reg == 2) {
                parsed_stat = data[data_counter++] + (data[data_counter++] << 8);
                ic[c_ic].stat.stat_codes[3] = parsed_stat;
                ic[c_ic].stat.flags[0] = data[data_counter++];
                ic[c_ic].stat.flags[1] = data[data_counter++];
                ic[c_ic].stat.flags[2] = data[data_counter++];
                ic[c_ic].stat.mux_fail[0] = (data[data_counter] & 0x02) >> 1;
                ic[c_ic].stat.thsd[0] = data[data_counter++] & 0x01;
            }
            received_pec = (data[data_counter] << 8) + data[data_counter + 1];
            data_pec = pec15_calc(BYT_IN_REG, &data[current_ic_2 * NUM_RX_BYT]);
            if (received_pec != data_pec) {
                pec_error = -1;
                ic[c_ic].stat.pec_match[reg - 1] = 1;
            }
            data_counter = data_counter + 2;
        }
    }
    LTC681x_check_pec(total_ic, STAT, ic);
    free(data);
    return pec_error;
}

/* Asks once whether a conversion is running. */
uint8_t LTC681x_pladc(void) {
    uint8_t cmd[4];
    uint8_t adc_state = 0xff;
    uint16_t cmd_pec;

    cmd[0] = 0x07;
    cmd[1] = 0x14;
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_array(4, cmd);
    adc_state = spi_read_byte(0xff);
    cs_high();
    return adc_state;
}

/* Waits until the conversion finishes, or gives up after 20000 reads. */
uint32_t LTC681x_pollAdc(void) {
    uint32_t counter = 0;
    uint8_t finished = 0;
    uint8_t current_time = 0;
    uint8_t cmd[4];
    uint16_t cmd_pec;

    cmd[0] = 0x07;
    cmd[1] = 0x14;
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_array(4, cmd);
    while (counter < 200000 && finished == 0) {
        current_time = spi_read_byte(0xff);
        if (current_time > 0)
            finished = 1;
        else
            counter = counter + 10;
    }
    cs_high();
    return counter;
}

/* Starts an overlap conversion. */
void LTC681x_adol(uint8_t MD, uint8_t DCP) {
    uint8_t cmd[2];
    uint8_t md_bits;

    md_bits = (MD & 0x02) >> 1;
    cmd[0] = md_bits + 0x02;
    md_bits = (MD & 0x01) << 7;
    cmd[1] = md_bits + (DCP << 4) + 0x01;
    cmd_68(cmd);
}

/* Writes a PWM register of every chip. */
void LTC681x_wrpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]) {
    uint8_t cmd[2];
    uint8_t write_buffer[256];
    uint8_t write_count = 0;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    uint8_t data;

    if (pwmReg == 0) {
        cmd[0] = 0x00;
        cmd[1] = 0x20;
    } else {
        cmd[0] = 0x00;
        cmd[1] = 0x1c;
    }
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (data = 0; data < 6; data++) {
            write_buffer[write_count] = ic[c_ic].pwm.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Reads a PWM register of every chip and checks the PEC. */
int8_t LTC681x_rdpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]) {
    uint8_t cmd[4];
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    if (pwmReg == 0) {
        cmd[0] = 0x00;
        cmd[1] = 0x22;
    } else {
        cmd[0] = 0x00;
        cmd[1] = 0x1e;
    }
    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 8; byte++)
            ic[c_ic].pwm.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].pwm.rx_pec_match = 1;
        else
            ic[c_ic].pwm.rx_pec_match = 0;
    }
    return pec_error;
}

/* Writes an S pin control register of every chip. */
void LTC681x_wrsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic) {
    uint8_t cmd[2];
    uint8_t write_buffer[256];
    uint8_t write_count = 0;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    uint8_t data;

    if (sctrl_reg == 0) {
        cmd[0] = 0x00;
        cmd[1] = 0x14;
    } else {
        cmd[0] = 0x00;
        cmd[1] = 0x1c;
    }
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (data = 0; data < 6; data++) {
            write_buffer[write_count] = ic[c_ic].sctrl.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Reads an S pin control register of every chip and checks the PEC. */
int8_t LTC681x_rdsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic) {
    uint8_t cmd[4];
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    if (sctrl_reg == 0) {
        cmd[0] = 0x00;
        cmd[1] = 0x16;
    } else {
        cmd[0] = 0x00;
        cmd[1] = 0x1e;
    }
    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 8; byte++)
            ic[c_ic].sctrl.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].sctrl.rx_pec_match = 1;
        else
            ic[c_ic].sctrl.rx_pec_match = 0;
    }
    return pec_error;
}

/* Starts the S pin pulses. */
void LTC681x_stsctrl(void) {
    uint8_t cmd[4];
    uint16_t cmd_pec;

    cmd[0] = 0x00;
    cmd[1] = 0x19;
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_array(4, cmd);
    cs_high();
}

/* Clears the S pin control registers. */
void LTC681x_clrsctrl(void) {
    uint8_t cmd[2] = {0x00, 0x18};

    cmd_68(cmd);
}

/* Writes the COMM register, which holds data for the chip's own I2C or SPI port. */
void LTC681x_wrcomm(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x07, 0x21};
    uint8_t write_buffer[256];
    uint8_t write_count = 0;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    uint8_t data;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (data = 0; data < 6; data++) {
            write_buffer[write_count] = ic[c_ic].com.tx_data[data];
            write_count++;
        }
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Reads the COMM register and checks the PEC. */
int8_t LTC681x_rdcomm(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2] = {0x07, 0x22};
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 8; byte++)
            ic[c_ic].com.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec)
            ic[c_ic].com.rx_pec_match = 1;
        else
            ic[c_ic].com.rx_pec_match = 0;
    }
    return pec_error;
}

/* Sends the COMM data out, with three clock bytes for each data byte. */
void LTC681x_stcomm(uint8_t len) {
    uint8_t cmd[4];
    uint16_t cmd_pec;
    int i;

    cmd[0] = 0x07;
    cmd[1] = 0x23;
    cmd_pec = pec15_calc(2, cmd);
    cmd[2] = (uint8_t)(cmd_pec >> 8);
    cmd[3] = (uint8_t)cmd_pec;
    cs_low();
    spi_write_array(4, cmd);
    for (i = 0; i < len * 3; i++)
        spi_read_byte(0xff);
    cs_high();
}

/* Clears the PEC error counters. */
void LTC681x_reset_crc_count(uint8_t total_ic, cell_asic ic[]) {
    int current_ic;
    int i;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        ic[current_ic].crc_count.pec_count = 0;
        ic[current_ic].crc_count.cfgr_count = 0;
        for (i = 0; i < 6; i++)
            ic[current_ic].crc_count.cell_count[i] = 0;
        for (i = 0; i < 4; i++)
            ic[current_ic].crc_count.aux_count[i] = 0;
        for (i = 0; i < 2; i++)
            ic[current_ic].crc_count.stat_count[i] = 0;
    }
}

/* Clears configuration A for every chip. */
void LTC681x_init_cfg(uint8_t total_ic, cell_asic ic[]) {
    uint8_t current_ic;
    int j;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        for (j = 0; j < 6; j++)
            ic[current_ic].config.tx_data[j] = 0;
    }
}

/* Sets the overvoltage threshold, in steps of 16 counts. */
void LTC681x_set_cfgr_ov(uint8_t nIC, cell_asic ic[], uint16_t ov) {
    uint16_t tmp = ov / 16;

    ic[nIC].config.tx_data[3] = 0x00ff & (tmp >> 4);
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] & 0x0f;
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] | ((0x000f & tmp) << 4);
}

/* Sets the undervoltage threshold, in steps of 16 counts. */
void LTC681x_set_cfgr_uv(uint8_t nIC, cell_asic ic[], uint16_t uv) {
    uint16_t tmp = uv / 16 - 1;

    ic[nIC].config.tx_data[1] = 0x00ff & tmp;
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] & 0xf0;
    ic[nIC].config.tx_data[2] = ic[nIC].config.tx_data[2] | ((0x0f00 & tmp) >> 8);
}

/* Sets the discharge timer bits. */
void LTC681x_set_cfgr_dcto(uint8_t nIC, cell_asic ic[], bool dcto[4]) {
    int i;

    for (i = 0; i < 4; i++) {
        if (dcto[i])
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] | (0x01 << (i + 4));
        else
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] & ~(0x01 << (i + 4));
    }
}

/* Sets the discharge bits: cells 1 to 12 in configuration A, and 13 to 16 in configuration B.
   */
void LTC681x_set_cfgr_dis(uint8_t nIC, cell_asic ic[], bool dcc[16]) {
    int i;

    for (i = 0; i < 8; i++) {
        if (dcc[i])
            ic[nIC].config.tx_data[4] = ic[nIC].config.tx_data[4] | (0x01 << i);
        else
            ic[nIC].config.tx_data[4] = ic[nIC].config.tx_data[4] & ~(0x01 << i);
    }
    for (i = 0; i < 4; i++) {
        if (dcc[i + 8])
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] | (0x01 << i);
        else
            ic[nIC].config.tx_data[5] = ic[nIC].config.tx_data[5] & ~(0x01 << i);
    }
    for (i = 0; i < 4; i++) {
        if (dcc[i + 12])
            ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] | (0x01 << (i + 4));
        else
            ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] & ~(0x01 << (i + 4));
    }
}

/* Sets the pull-down bits of GPIO 1 to 5. */
void LTC681x_set_cfgr_gpio(uint8_t nIC, cell_asic ic[], bool gpio[5]) {
    int i;

    for (i = 0; i < 5; i++) {
        if (gpio[i])
            ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | (0x01 << (i + 3));
        else
            ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] & ~(0x01 << (i + 3));
    }
}

/* Sets the ADC mode option bit. */
void LTC681x_set_cfgr_adcopt(uint8_t nIC, cell_asic ic[], bool adcopt) {
    if (adcopt)
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | 0x01;
    else
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] & 0xfe;
}

/* Sets the bit that keeps the reference on. */
void LTC681x_set_cfgr_refon(uint8_t nIC, cell_asic ic[], bool refon) {
    if (refon)
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] | 0x04;
    else
        ic[nIC].config.tx_data[0] = ic[nIC].config.tx_data[0] & 0xfb;
}

/* Sets all the fields of configuration A. */
void LTC681x_set_cfgr(uint8_t nIC, cell_asic ic[], bool refon, bool adcopt, bool gpio[5],
                      bool dcc[16], bool dcto[4], uint16_t uv, uint16_t ov) {
    LTC681x_set_cfgr_refon(nIC, ic, refon);
    LTC681x_set_cfgr_adcopt(nIC, ic, adcopt);
    LTC681x_set_cfgr_gpio(nIC, ic, gpio);
    LTC681x_set_cfgr_dis(nIC, ic, dcc);
    LTC681x_set_cfgr_dcto(nIC, ic, dcto);
    LTC681x_set_cfgr_uv(nIC, ic, uv);
    LTC681x_set_cfgr_ov(nIC, ic, ov);
}
