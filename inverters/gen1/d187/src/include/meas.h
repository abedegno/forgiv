/* meas.h: the measurements: AC and DC values and their sums */
#ifndef MEAS_H
#define MEAS_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

struct dc_acc_t {
    unsigned int n;
    unsigned int x01;
    float inv_n;
    float batt_v;
    float hv_i;
    float hv_v;
    float pv1_v;
    float pv2_v;
    float pv1_i;
    float pv2_i;
    float bus_v;
    float iso;
    float aux;
    float x18;
    float x1A;
}; /* 0xD000, 28 words */
extern struct dc_acc_t dc_acc_isr;
extern struct dc_acc_t dc_acc;

struct mppt_t {
    unsigned int rescan;
    unsigned int x01;
    float pv1_ref;
    float pv2_ref;
    float pv1_voc;
    float pv2_voc;
    float pv1_sweep_min;
    float pv2_sweep_min;
    float pv1_ref_prev;
    float pv2_ref_prev;
    float pv1_p_sum;
    float pv1_p_prev;
    float pv2_p_sum;
    float pv2_p_prev;
    float p_hyst;
    float v_step;
    unsigned int pv1_sweep_steps;
    unsigned int pv2_sweep_steps;
    unsigned int pv1_p_count;
    unsigned int pv2_p_count;
}; /* 0xD040, 34 words */
extern struct mppt_t mppt;

struct dc_meas_t {
    float pv1_v_raw;
    float pv2_v_raw;
    float pv1_v;
    float pv2_v;
    float pv_v_max;
    float pv_v_min;
    float bus_v_ref;
    float bus_v_ref_prev;
    float bus_v;
    float batt_v;
    float hv_v;
    float hv_i;
    float batt_power;
    float pv1_i_raw;
    float pv1_i;
    float pv2_i_raw;
    float pv2_i;
    float pv1_p_filt;
    float pv2_p_filt;
    float pv_p;
    float pv1_p;
    float pv2_p;
    float heatsink_temp;
    float charger_temp;
    float batt_temp;
    float aux_f16;
    float x34;
    float x36;
    float x38;
    float x3A;
    float x3C;
    float x3E;
}; /* 0xD080, 64 words */
extern struct dc_meas_t dc_meas;

struct ac_acc_t {
    float inv_n_grid;
    float inv_n_eps;
    float inv_v_sq;
    float grid_i_sq;
    float leak_i_sq;
    float grid_v_sq;
    float x0C;
    float x0E;
    float eps_v_sq;
    float eps_i_sq;
    float x14;
    float eps_p;
    float x18;
    float grid_p;
    float x1C;
    float dc_sum;
    unsigned int n_eps;
    unsigned int n_grid;
}; /* 0xD1CE, 34 words */
extern struct ac_acc_t ac_sums_isr;
extern struct ac_acc_t ac_sums;

struct ac_meas_t {
    float x00;
    float x02;
    float x04;
    float x06;
    float grid_v_raw;
    float grid_v_cal;
    float grid_v;
    float inv_v;
    float grid_i;
    float i2;
    float x14;
    float x16;
    float x18;
    float x1A;
    float x1C;
    float x1E;
    float x20;
    float x22;
    float x24;
    float x26;
    float eps_v;
    float eps_v_filt;
    float eps_i;
    float eps_s;
    float eps_p;
    float eps_dc;
    float eps_v_ref;
    float grid_pi_out;
    float x38;
    float dc_component;
    float apparent_p;
    float apparent_p_filt;
    float batt_max_charge_current;
    float batt_max_discharge_current;
    float x44;
    float grid_freq_f;
    float grid_freq_filt;
    float active_p_raw;
    float active_p;
    float active_p_filt;
    float reactive_p;
    float x52;
    float arm_power;
    PI_BLK eps_pi;
    PI_BLK grid_pi;
    PI_BLK pvp_pi;
    PI_BLK pvi_pi;
    int pf_x1000;
    int pf_code;
    unsigned int load_percent;
    unsigned int xA1;
    unsigned int xA2;
    unsigned int xA3;
    float i2_k;
    float aux_f16_k;
    float leak_fast_k;
}; /* 0xD240, 170 words */
extern struct ac_meas_t ac;

struct mppt_flags_t {
    unsigned int x00;
    unsigned int x01;
    union bits16_u flags;
}; /* 0xCFFC, 3 words */
extern struct mppt_flags_t mppt_flags;

extern unsigned int var_CFC0;
extern unsigned int var_CFC1;
extern unsigned int var_CFC2;
extern unsigned int var_CFC3;
extern unsigned int var_CFC4;
extern unsigned int var_CFC5;
extern unsigned int var_CFC6;
extern unsigned int var_CFC8;
extern unsigned int var_CFC9;
extern unsigned int var_CFCA;
extern unsigned int var_CFCB;
extern unsigned int var_CFCC;
extern unsigned int var_CFCD;
extern unsigned int var_CFCE;
extern unsigned int var_CFCF;
extern unsigned int var_CFD0;
extern unsigned int var_CFD1;
extern unsigned int var_CFD2;
extern unsigned int var_CFD3;
extern unsigned int var_CFD4;
extern unsigned int var_CFD5;
extern unsigned int var_CFD6;
extern unsigned int var_CFD7;
extern unsigned int var_CFD8;
extern unsigned int var_CFD9;
extern unsigned int var_CFDA;
extern unsigned int var_CFDB;
extern unsigned int var_CFDC;
extern float var_CFDE;
extern float var_CFE0;
extern float var_CFE2;
extern float var_CFE4;
extern float var_CFE6;
extern float var_CFE8;
extern float var_CFEA;
extern float var_CFEC;
extern float var_CFF0;
extern float var_CFF2;
extern float var_CFF4;
extern float var_CFF6;
extern float var_CFF8;
extern float var_CFFA;
extern unsigned int var_D180;
extern unsigned int var_D181;
extern unsigned int var_D182;
extern unsigned int var_D183;
extern unsigned int var_D184;
extern unsigned int var_D185;
extern unsigned int var_D186;
extern int var_D187;
extern int var_D188;
extern unsigned int var_D189;
extern unsigned int var_D18A;
extern unsigned int var_D18B;
extern unsigned int var_D18C;
extern unsigned int var_D18D;
extern unsigned int var_D18E;
extern unsigned int var_D18F;
extern unsigned int var_D190;
extern unsigned int var_D191;
extern unsigned int var_D192;
extern unsigned int var_D193;
extern unsigned int var_D194;
extern unsigned int var_D195;
extern unsigned int var_D196;
extern unsigned int var_D197;
extern unsigned int var_D198;
extern unsigned int var_D199;
extern unsigned int var_D19A;
extern unsigned int var_D19B;
extern float var_D19C;
extern float var_D19E;
extern float var_D1A0;
extern unsigned long var_D1A2;
extern float var_D1A4;
extern unsigned long var_D1A6;
extern float var_D1A8;
extern float var_D1AA;
extern unsigned long var_D1AC;
extern unsigned long var_D1AE;
extern float var_D1B0;
extern unsigned long var_D1B2[];
extern unsigned int var_D2EE;

/* ac_measure.c */
void task1_ac_measure(void);
void arm_power_check(void);
void select_state(void);
void eps_voltage_rms(void);
void eps_current_rms(void);
void clear_d272(void);
void eps_power_calc(void);
void grid_voltage_rms(void);
void grid_freq_measure(void);
void clear_d266(void);
void clear_d264(void);
void inv_voltage_rms(void);
void grid_current_rms(void);
void dc_component_calc(void);
void current2_rms(void);
void grid_power_filter(void);
void eps_output_check(void);
void eps_dc_offset_trim(void);
void bus_voltage_ref_update(void);
void grid_freq_detect(unsigned int a1);
void relay_test_check(void);
void grid_loss_watchdog(unsigned int a1);
void grid_loss_watchdog_kick(void);
void grid_power_pf_calc(void);
void eps_voltage_control(void);
void grid_power_limit_pi(void);
void init_ac_meas(void);

/* dc_measure.c */
void meas_batt_dcdc(void);
void pv_ref_max_update(void);
void pv_iso_check(void);
void pv_input_detect(void);
void pv_input_detect_run(void);
void pv_boost_select(void);
void pv_voltage_check(void);
void bus_voltage_check(void);
void ntc_temp_check(void);
void temp_check(void);
void pv_power_limit_update(void);
void bus_voltage_filter(void);
void pv_short_check(void);
void pv_power_limit_flags(void);
void pv_iso_offset(void);
void meas_aux_f16(void);
void meas_pv(void);
void meas_pv_power(void);
void meas_bus_voltage(void);
float ntc_to_temp(float a1);
void meas_init(void);
void eps_bus_voltage_check(void);
void iso_fault_clear(void);

/* meas_task.c */
void task3_measure(void);

#endif
