/* util.h: limits, calibration, square roots and frequency (util/util.c) */
#ifndef UTIL_H
#define UTIL_H

extern unsigned int grid_period_idx;         /* grid_freq_update: place in grid_period_hist */
extern unsigned int eps_period_idx;          /* eps_freq_update: place in eps_period_hist */
extern unsigned long grid_period_hist[];     /* three periods */
extern unsigned long eps_period_hist[];      /* three periods */
extern unsigned int freq_hist[];             /* ten readings */
extern const unsigned int auchCRCHi[256];    /* Modbus CRC16 table */
extern const unsigned int auchCRCLo[256];    /* Modbus CRC16 table */

long min13(long first, long v2, long v3, long v4, long v5, long v6, long v7, long v8, long v9, long v10, long v11, long v12, long v13);
int max3(int a, int b, int c);
unsigned long median3(unsigned long a, unsigned long b, unsigned long c);
unsigned int clamp(int low, unsigned int value, int high);
unsigned int cal_gain_check(unsigned int gain);
unsigned int cal_apply(long offset, int value, unsigned int gain);
long cal_apply_l(long value, unsigned int gain, long offset);
void grid_freq_update(void);
void eps_freq_update(void);
void freq_jump_check(void);
unsigned int rms32(unsigned long sum, unsigned int count);
unsigned int rms64(unsigned long long sum, unsigned int count);
unsigned int mean_u(unsigned long sum, unsigned int count);
unsigned int mean_i(long sum, unsigned int count);
unsigned int scale_adc(unsigned int adc, unsigned int gain, unsigned int ref);
long scale_adc_mean(long sum, unsigned int n, unsigned int gain, unsigned int ref);
void inv_ctrl_clear(void);
void pv1_boost_off(void);
void pv2_boost_off(void);
void pv_ctrl_clear(void);
void output_relay_off(void);
void output_relay_on(void);
void connect_restart(void);
unsigned int num_to_ascii(unsigned int value, int exponent, unsigned int *out);
void relay_weld_check(unsigned int closed);
void ups_clear(void);

#endif
