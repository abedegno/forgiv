/* Types and functions of the LTC681x battery monitor driver that 4009 added. The register
   layout is the one the Analog Devices LTC681x library uses: 0xEC bytes per chip, with
   twelve auxiliary codes and the register groups up to S control B. */
#ifndef LTC681X_H
#define LTC681X_H

#include <stdint.h>

typedef uint8_t bool;

#define CFGR 0
#define CELL 1
#define AUX 2
#define STAT 3
#define CFGRB 4

#define NUM_RX_BYT 8

typedef struct {
    uint8_t tx_data[6];
    uint8_t rx_data[8];
    uint8_t rx_pec_match;
} ic_register;

typedef struct {
    uint16_t c_codes[18];
    uint8_t pec_match[6];
} cv;

typedef struct {
    uint16_t a_codes[12];
    uint8_t pec_match[4];
} ax;

typedef struct {
    uint16_t stat_codes[4];
    uint8_t flags[3];
    uint8_t mux_fail[1];
    uint8_t thsd[1];
    uint8_t pec_match[2];
} st;

typedef struct {
    uint16_t pec_count;
    uint16_t cfgr_count;
    uint16_t cell_count[6];
    uint16_t aux_count[4];
    uint16_t stat_count[2];
} pec_counter;

typedef struct {
    uint8_t cell_channels;
    uint8_t stat_channels;
    uint8_t aux_channels;
    uint8_t num_cv_reg;
    uint8_t num_gpio_reg;
    uint8_t num_stat_reg;
} register_cfg;

typedef struct {
    ic_register config;
    ic_register configb;
    cv cells;
    ax aux;
    st stat;
    ic_register com;
    ic_register pwm;
    ic_register pwmb;
    ic_register sctrl;
    ic_register sctrlb;
    uint8_t sid[6];
    bool isospi_reverse;
    pec_counter crc_count;
    register_cfg ic_reg;
    long system_open_wire;
} cell_asic;

/* Board SPI helpers. */
void cs_low(void);
void cs_high(void);
void delay_u(uint16_t micro);
uint8_t spi_write_array(uint8_t len, uint8_t data[]);
uint8_t spi_write_read(uint8_t tx_data[], uint8_t tx_len, uint8_t *rx_data, uint8_t rx_len);
uint8_t spi_read_byte(uint8_t tx_dat);

/* LTC681x layer. */
void wakeup_idle(uint8_t total_ic);
void wakeup_sleep(uint8_t total_ic);
uint16_t pec15_calc(uint8_t len, uint8_t *data);
void cmd_68(uint8_t tx_cmd[2]);
void write_68(uint8_t total_ic, uint8_t tx_cmd[2], uint8_t data[]);
int8_t read_68(uint8_t total_ic, uint8_t tx_cmd[2], uint8_t *rx_data);
void LTC681x_wrcfg(uint8_t total_ic, cell_asic ic[]);
void LTC681x_wrcfgb(uint8_t total_ic, cell_asic ic[]);
void LTC681x_check_pec(uint8_t total_ic, uint8_t reg, cell_asic ic[]);
int8_t LTC681x_rdcfg(uint8_t total_ic, cell_asic ic[]);
int8_t LTC681x_rdcfgb(uint8_t total_ic, cell_asic ic[]);
void LTC681x_adcv(uint8_t MD, uint8_t DCP, uint8_t CH);
void LTC681x_adax(uint8_t MD, uint8_t CHG);
void LTC681x_adstat(uint8_t MD, uint8_t CHST);
void LTC681x_adcvsc(uint8_t MD, uint8_t DCP);
void LTC681x_adcvax(uint8_t MD, uint8_t DCP);
int8_t parse_cells(uint8_t current_ic, uint8_t cell_reg, uint8_t cell_data[],
                   uint16_t *cell_codes, uint8_t *ic_pec);
void LTC681x_rdcv_reg(uint8_t reg, uint8_t total_ic, uint8_t *data);
uint8_t LTC681x_rdcv(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
void LTC681x_rdaux_reg(uint8_t reg, uint8_t total_ic, uint8_t *data);
int8_t LTC681x_rdaux(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
void LTC681x_rdstat_reg(uint8_t reg, uint8_t total_ic, uint8_t *data);
int8_t LTC681x_rdstat(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
uint8_t LTC681x_pladc(void);
uint32_t LTC681x_pollAdc(void);
void LTC681x_adol(uint8_t MD, uint8_t DCP);
void LTC681x_wrpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]);
int8_t LTC681x_rdpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]);
void LTC681x_wrsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic);
int8_t LTC681x_rdsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic);
void LTC681x_stsctrl(void);
void LTC681x_clrsctrl(void);
void LTC681x_wrcomm(uint8_t total_ic, cell_asic ic[]);
int8_t LTC681x_rdcomm(uint8_t total_ic, cell_asic ic[]);
void LTC681x_stcomm(uint8_t len);
void LTC681x_reset_crc_count(uint8_t total_ic, cell_asic ic[]);
void LTC681x_init_cfg(uint8_t total_ic, cell_asic ic[]);
void LTC681x_set_cfgr_ov(uint8_t nIC, cell_asic ic[], uint16_t ov);
void LTC681x_set_cfgr_uv(uint8_t nIC, cell_asic ic[], uint16_t uv);
void LTC681x_set_cfgr_dcto(uint8_t nIC, cell_asic ic[], bool dcto[4]);
void LTC681x_set_cfgr_dis(uint8_t nIC, cell_asic ic[], bool dcc[16]);
void LTC681x_set_cfgr_gpio(uint8_t nIC, cell_asic ic[], bool gpio[5]);
void LTC681x_set_cfgr_adcopt(uint8_t nIC, cell_asic ic[], bool adcopt);
void LTC681x_set_cfgr_refon(uint8_t nIC, cell_asic ic[], bool refon);
void LTC681x_set_cfgr(uint8_t nIC, cell_asic ic[], bool refon, bool adcopt, bool gpio[5],
                      bool dcc[16], bool dcto[4], uint16_t uv, uint16_t ov);

/* LTC6813 layer. */
void LTC6813_init_reg_limits(uint8_t total_ic, cell_asic ic[]);
void LTC6813_wrcfg(uint8_t total_ic, cell_asic ic[]);
void LTC6813_wrcfgb(uint8_t total_ic, cell_asic ic[]);
int8_t LTC6813_rdcfg(uint8_t total_ic, cell_asic ic[]);
int8_t LTC6813_rdcfgb(uint8_t total_ic, cell_asic ic[]);
void LTC6813_adcv(uint8_t MD, uint8_t DCP, uint8_t CH);
void LTC6813_adax(uint8_t MD, uint8_t CHG);
void LTC6813_adstat(uint8_t MD, uint8_t CHST);
uint8_t LTC6813_rdcv(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
int8_t LTC6813_rdaux(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
int8_t LTC6813_rdstat(uint8_t reg, uint8_t total_ic, cell_asic ic[]);
uint32_t LTC6813_pollAdc(void);
void LTC6813_wrpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]);
int8_t LTC6813_rdpwm(uint8_t total_ic, uint8_t pwmReg, cell_asic ic[]);
void LTC6813_wrsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic);
int8_t LTC6813_rdsctrl(uint8_t total_ic, uint8_t sctrl_reg, cell_asic *ic);
void LTC6813_wrpsb(uint8_t total_ic, cell_asic ic[]);
uint8_t LTC6813_rdpsb(uint8_t total_ic, cell_asic ic[]);
void LTC6813_init_cfg(uint8_t total_ic, cell_asic ic[]);
void LTC6813_set_cfgr(uint8_t nIC, cell_asic ic[], bool refon, bool adcopt, bool gpio[5],
                      bool dcc[16], bool dcto[4], uint16_t uv, uint16_t ov);
void LTC6813_init_cfgb(uint8_t total_ic, cell_asic ic[]);
void LTC6813_set_cfgrb_dcc_b(uint8_t nIC, cell_asic ic[], bool dccbits[]);
void LTC6813_set_cfgrb_gpio_b(uint8_t nIC, cell_asic ic[], bool gpiobits[]);
void LTC6813_set_cfgrb_ps(uint8_t nIC, cell_asic ic[], bool ps[]);
void LTC6813_set_cfgrb_dtmen(uint8_t nIC, cell_asic ic[], bool dtmen);
void LTC6813_set_cfgrb_fdrf(uint8_t nIC, cell_asic ic[], bool fdrf);
void LTC6813_set_cfgrb(uint8_t nIC, cell_asic ic[], bool fdrf, bool dtmen, bool ps[2],
                       bool gpiobits[4], bool dccbits[7]);

#endif
