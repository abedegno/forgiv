/* LTC6813 layer of the battery monitor driver: the register limits for this board, thin
   wrappers over the LTC681x layer, the PWM and S control B group transfers and the
   configuration B setters.
   4009: new. The code follows the Analog Devices LTC6813 library file, trimmed to the
   functions the firmware uses. The vendor set the limits to 16 cells and two status
   registers, and two wrappers return 0 whatever the read found.
   name: I use the library's file and function names. */
/* at: LTC6813_init_reg_limits 0x0802A2B4, LTC6813_wrcfg 0x0802A2E8, LTC6813_wrcfgb 0x0802A2EC, LTC6813_rdcfg 0x0802A2F0, LTC6813_rdcfgb 0x0802A2F4, LTC6813_adcv 0x0802A2F8, LTC6813_adax 0x0802A2FC, LTC6813_adstat 0x0802A300, LTC6813_rdcv 0x0802A304, LTC6813_rdaux 0x0802A30E, LTC6813_rdstat 0x0802A31A, LTC6813_pollAdc 0x0802A31E, LTC6813_wrpwm 0x0802A322, LTC6813_rdpwm 0x0802A326, LTC6813_wrsctrl 0x0802A32A, LTC6813_rdsctrl 0x0802A32E, LTC6813_wrpsb 0x0802A338, LTC6813_rdpsb 0x0802A3AA, LTC6813_init_cfg 0x0802A47C, LTC6813_set_cfgr 0x0802A480, LTC6813_init_cfgb 0x0802A4D8, LTC6813_set_cfgrb_dcc_b 0x0802A502, LTC6813_set_cfgrb_gpio_b 0x0802A578, LTC6813_set_cfgrb_ps 0x0802A5AC, LTC6813_set_cfgrb_dtmen 0x0802A5E4, LTC6813_set_cfgrb_fdrf 0x0802A606, LTC6813_set_cfgrb 0x0802A628 */
/* at: LTC681x_wrcfg 0x08029290, LTC681x_wrcfgb 0x080292E4, LTC681x_rdcfg 0x0802946A, LTC681x_rdcfgb 0x08029510, LTC681x_adcv 0x080295A0, LTC681x_adax 0x080295C2, LTC681x_adstat 0x080295E0, LTC681x_rdcv 0x0802974E, LTC681x_rdaux 0x0802989E, LTC681x_rdstat 0x080299D2, LTC681x_pollAdc 0x08029C48, LTC681x_wrpwm 0x08029CBA, LTC681x_rdpwm 0x08029D28, LTC681x_wrsctrl 0x08029DCC, LTC681x_rdsctrl 0x08029E38, write_68 0x0802917A, read_68 0x0802920C, pec15_calc 0x0802911A, LTC681x_init_cfg 0x0802A0AE, LTC681x_set_cfgr_ov 0x0802A0D6, LTC681x_set_cfgr_uv 0x0802A0F8, LTC681x_set_cfgr_dcto 0x0802A11E, LTC681x_set_cfgr_dis 0x0802A156, LTC681x_set_cfgr_gpio 0x0802A1DA, LTC681x_set_cfgr_adcopt 0x0802A216, LTC681x_set_cfgr_refon 0x0802A23A */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
#include "ltc681x.h"

/* Sets the number of channels and registers for this chip. */
void LTC6813_init_reg_limits(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cic;

    for (cic = 0; cic < total_ic; cic++) {
        ic[cic].ic_reg.cell_channels = 16;
        ic[cic].ic_reg.stat_channels = 4;
        ic[cic].ic_reg.aux_channels = 9;
        ic[cic].ic_reg.num_cv_reg = 6;
        ic[cic].ic_reg.num_gpio_reg = 4;
        ic[cic].ic_reg.num_stat_reg = 2;
    }
}

/* Writes configuration register A. */
void LTC6813_wrcfg(uint8_t total_ic, cell_asic ic[]) {
    LTC681x_wrcfg(total_ic, ic);
}

/* Writes configuration register B. */
void LTC6813_wrcfgb(uint8_t total_ic, cell_asic ic[]) {
    LTC681x_wrcfgb(total_ic, ic);
}

/* Reads configuration register A. */
int8_t LTC6813_rdcfg(uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;

    pec_error = LTC681x_rdcfg(total_ic, ic);
    return pec_error;
}

/* Reads configuration register B. */
int8_t LTC6813_rdcfgb(uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;

    pec_error = LTC681x_rdcfgb(total_ic, ic);
    return pec_error;
}

/* Starts a cell voltage conversion. */
void LTC6813_adcv(uint8_t MD, uint8_t DCP, uint8_t CH) {
    LTC681x_adcv(MD, DCP, CH);
}

/* Starts a GPIO conversion. */
void LTC6813_adax(uint8_t MD, uint8_t CHG) {
    LTC681x_adax(MD, CHG);
}

/* Starts a status conversion. */
void LTC6813_adstat(uint8_t MD, uint8_t CHST) {
    LTC681x_adstat(MD, CHST);
}

/* Reads the cell voltages. */
uint8_t LTC6813_rdcv(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;

    pec_error = LTC681x_rdcv(reg, total_ic, ic);
    return pec_error;
}

/* Reads the GPIO voltages. */
int8_t LTC6813_rdaux(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;

    LTC681x_rdaux(reg, total_ic, ic);
    return pec_error;
}

/* Reads the status registers. */
int8_t LTC6813_rdstat(uint8_t reg, uint8_t total_ic, cell_asic ic[]) {
    int8_t pec_error = 0;

    pec_error = LTC681x_rdstat(reg, total_ic, ic);
    return pec_error;
}

/* Waits for a conversion to finish. */
uint32_t LTC6813_pollAdc(void) {
    return LTC681x_pollAdc();
}

/* Writes the PWM registers. */
void LTC6813_wrpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]) {
    LTC681x_wrpwm(total_ic, pwmReg, ic);
}

/* Reads the PWM registers. */
int8_t LTC6813_rdpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]) {
    int8_t pec_error = 0;

    pec_error = LTC681x_rdpwm(total_ic, pwmReg, ic);
    return pec_error;
}

/* Writes the S pin control registers. */
void LTC6813_wrsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic) {
    LTC681x_wrsctrl(total_ic, sctrl_reg, ic);
}

/* Reads the S pin control registers. The PEC result is dropped: it always returns 0. */
int8_t LTC6813_rdsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic) {
    LTC681x_rdsctrl(total_ic, sctrl_reg, ic);
    return 0;
}

/* Writes the shared PWM and S control register B. Every chip's data goes to the first 6 bytes
   of the buffer, so with more than one chip only the last one's data is set. */
void LTC6813_wrpsb(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[2];
    uint8_t write_buffer[256];
    uint8_t c_ic = 0;
    uint8_t current_ic;

    cmd[0] = 0x00;
    cmd[1] = 0x1c;
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 1)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        write_buffer[0] = ic[c_ic].pwmb.tx_data[0];
        write_buffer[1] = ic[c_ic].pwmb.tx_data[1];
        write_buffer[2] = ic[c_ic].pwmb.tx_data[2];
        write_buffer[3] = ic[c_ic].sctrlb.tx_data[3];
        write_buffer[4] = ic[c_ic].sctrlb.tx_data[4];
        write_buffer[5] = ic[c_ic].sctrlb.tx_data[5];
    }
    write_68(total_ic, cmd, write_buffer);
}

/* Reads the shared PWM and S control register B: three bytes of each, then the PEC. */
uint8_t LTC6813_rdpsb(uint8_t total_ic, cell_asic ic[]) {
    uint8_t cmd[4];
    uint8_t read_buffer[256];
    int8_t pec_error = 0;
    uint16_t data_pec;
    uint16_t calc_pec;
    uint8_t c_ic = 0;
    uint8_t current_ic;
    int byte;

    cmd[0] = 0x00;
    cmd[1] = 0x1e;
    pec_error = read_68(total_ic, cmd, read_buffer);
    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        if (ic->isospi_reverse == 0)
            c_ic = current_ic;
        else
            c_ic = total_ic - current_ic - 1;
        for (byte = 0; byte < 3; byte++)
            ic[c_ic].pwmb.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        for (byte = 3; byte < 6; byte++)
            ic[c_ic].sctrlb.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        for (byte = 6; byte < 8; byte++) {
            ic[c_ic].pwmb.rx_data[byte] = read_buffer[byte + 8 * current_ic];
            ic[c_ic].sctrlb.rx_data[byte] = read_buffer[byte + 8 * current_ic];
        }
        calc_pec = pec15_calc(6, &read_buffer[8 * current_ic]);
        data_pec = read_buffer[7 + 8 * current_ic] | (read_buffer[6 + 8 * current_ic] << 8);
        if (calc_pec != data_pec) {
            ic[c_ic].pwmb.rx_pec_match = 1;
            ic[c_ic].sctrlb.rx_pec_match = 1;
        } else {
            ic[c_ic].pwmb.rx_pec_match = 0;
            ic[c_ic].sctrlb.rx_pec_match = 0;
        }
    }
    return pec_error;
}

/* Clears configuration A for every chip. */
void LTC6813_init_cfg(uint8_t total_ic, cell_asic ic[]) {
    LTC681x_init_cfg(total_ic, ic);
}

/* Sets all the fields of configuration A. */
void LTC6813_set_cfgr(uint8_t nIC, cell_asic ic[], bool refon, bool adcopt, bool gpio[5],
                      bool dcc[16], bool dcto[4], uint16_t uv, uint16_t ov) {
    LTC681x_set_cfgr_refon(nIC, ic, refon);
    LTC681x_set_cfgr_adcopt(nIC, ic, adcopt);
    LTC681x_set_cfgr_gpio(nIC, ic, gpio);
    LTC681x_set_cfgr_dis(nIC, ic, dcc);
    LTC681x_set_cfgr_dcto(nIC, ic, dcto);
    LTC681x_set_cfgr_uv(nIC, ic, uv);
    LTC681x_set_cfgr_ov(nIC, ic, ov);
}

/* Clears configuration B for every chip. */
void LTC6813_init_cfgb(uint8_t total_ic, cell_asic ic[]) {
    uint8_t current_ic;
    int j;

    for (current_ic = 0; current_ic < total_ic; current_ic++) {
        for (j = 0; j < 6; j++)
            ic[current_ic].configb.tx_data[j] = 0;
    }
}

/* Sets the discharge bits held in configuration B. Entry 0 is bit 2 of byte 1. */
void LTC6813_set_cfgrb_dcc_b(uint8_t nIC, cell_asic ic[], bool dccbits[]) {
    int i;

    for (i = 0; i < 7; i++) {
        if (i == 0) {
            if (dccbits[i])
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x04;
            else
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xfb;
        }
        if (i > 0 && i < 5) {
            if (dccbits[i])
                ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] | (0x01 << (i + 3));
            else
                ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] & ~(0x01 << (i + 3));
        }
        if (i > 4 && i < 7) {
            if (dccbits[i])
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | (0x01 << (i - 5));
            else
                ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & ~(0x01 << (i - 5));
        }
    }
}

/* Sets the bits for GPIO 6 to 9. */
void LTC6813_set_cfgrb_gpio_b(uint8_t nIC, cell_asic ic[], bool gpiobits[]) {
    int i;

    for (i = 0; i < 4; i++) {
        if (gpiobits[i])
            ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] | (0x01 << i);
        else
            ic[nIC].configb.tx_data[0] = ic[nIC].configb.tx_data[0] & ~(0x01 << i);
    }
}

/* Sets the two path selection bits. */
void LTC6813_set_cfgrb_ps(uint8_t nIC, cell_asic ic[], bool ps[]) {
    int i;

    for (i = 0; i < 2; i++) {
        if (ps[i])
            ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | (0x01 << (i + 4));
        else
            ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & ~(0x01 << (i + 4));
    }
}

/* Sets the discharge timer monitor bit. */
void LTC6813_set_cfgrb_dtmen(uint8_t nIC, cell_asic ic[], bool dtmen) {
    if (dtmen)
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x08;
    else
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xf7;
}

/* Sets the FDRF bit. */
void LTC6813_set_cfgrb_fdrf(uint8_t nIC, cell_asic ic[], bool fdrf) {
    if (fdrf)
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] | 0x40;
    else
        ic[nIC].configb.tx_data[1] = ic[nIC].configb.tx_data[1] & 0xbf;
}

/* Sets all the fields of configuration B. */
void LTC6813_set_cfgrb(uint8_t nIC, cell_asic ic[], bool fdrf, bool dtmen, bool ps[2],
                       bool gpiobits[4], bool dccbits[7]) {
    LTC6813_set_cfgrb_fdrf(nIC, ic, fdrf);
    LTC6813_set_cfgrb_dtmen(nIC, ic, dtmen);
    LTC6813_set_cfgrb_ps(nIC, ic, ps);
    LTC6813_set_cfgrb_gpio_b(nIC, ic, gpiobits);
    LTC6813_set_cfgrb_dcc_b(nIC, ic, dccbits);
}
