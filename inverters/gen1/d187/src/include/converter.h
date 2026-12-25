/* converter.h: the converter: bridge, DC/DC stage and PV boost */
#ifndef CONVERTER_H
#define CONVERTER_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

/* The isolated DC/DC stage (ePWM7 and ePWM8), from device_init.c and iso_dcdc_pwm */
#define ISO_PWM_PERIOD 1666 /* TBPRD */
#define ISO_DUTY_FULL  766 /* the end of the soft start */

/* The mode of the battery current controller (dcdc_cc.mode), from converter_mode */
#define DCDC_OFF  0
#define DCDC_GRID 1 /* conv_mode OP_GRID_PV or OP_GRID_BATT */
#define DCDC_EPS  2 /* conv_mode OP_EPS_PV or OP_EPS_BATT */

/* The relay outputs (relay_ctl), from relay_drive */
#define RELAY_OFF    0
#define RELAY_ON     1 /* relay A only at a set point of the cycle, and for 50 cycles */
#define RELAY_PULSED 2 /* the pin is toggled on every sample; only relay A gets here */

/* What stopped the converter last (fast_trip_code), from fast_fault_check; nothing reads it */
#define FT_NONE         0
#define FT_GRID_PEAK    1 /* grid voltage peak */
#define FT_INV_CURRENT  2 /* inv_i over 35.0 A */
#define FT_BUS_OV       3 /* bus over bus_ov_limit */
#define FT_DCDC_CURRENT 4 /* hv_i over 20.00 A */
#define FT_HV_OV        5 /* hv_v over 400.0 V */
#define FT_BATT_FAULT   6 /* has_batt_fault */

/* one ADC channel's averaged reading less its offset */
typedef struct {
    int v;
    int x1;
    int x2;
} adc_ch_t;

struct leak_fast_acc_t {
    unsigned int count;
    float sum;
}; /* 0xC028, 4 words */
extern struct leak_fast_acc_t leak_fast_acc;

struct relay_ctl_t {
    unsigned int relay_a_count;
    unsigned int x31[3];
    unsigned int relay_a;
    unsigned int relay_b;
    unsigned int relay_c;
}; /* 0xC02C, 7 words */
extern struct relay_ctl_t relay_ctl;

struct pv_bus_pi_t {
    float e;
    float kp;
    float p;
    float ki;
    float i;
    float u;
    float x0C;
}; /* 0xC040, 14 words */
extern struct pv_bus_pi_t pv_bus_pi;

struct grid_v_hist_t {
    float v0;
    unsigned int x02[4];
    float v1;
    unsigned int x08[4];
    float v2;
    unsigned int x0E[4];
    float lead_prev;
    unsigned int x14[4];
    float lead;
    unsigned int x1A[38];
}; /* 0xC080, 64 words */
extern struct grid_v_hist_t grid_v_hist;

struct meas_fast_t {
    float pv1_v;
    float pv2_v;
    float iso_v;
    float bus_v;
    float hv_v;
    float batt_v;
    float pv1_i;
    float pv2_i;
    float hv_i;
    float leak_i_slow;
    float dci_i;
    float x16;
    float leak_i;
    float aux17;
    float aux18;
    float x1E;
    float inv_v;
    float x22;
    float x24;
    float eps_v;
    float grid_v;
    float inv_i;
    unsigned int x2C[20];
}; /* 0xC0C0, 64 words */
extern struct meas_fast_t meas_fast;

struct meas_avg_t {
    float pv1_v_ref;
    float pv2_v_ref;
    float pv1_v_acc;
    float pv2_v_acc;
    float bus_v_acc;
    float hv_v_acc;
    float batt_v_acc;
    float pv1_v;
    float pv2_v;
    float bus_v;
    float bus_v_z1;
    float bus_v_z2;
    float hv_v;
    float batt_v;
    float bus_v_filt;
    float bus_v_filt_z1;
    float bus_v_filt_z2;
    float pv1_i_acc;
    float pv2_i_acc;
    float pv1_i;
    float pv2_i;
    float pv1_v_k;
    float pv2_v_k;
    float batt_v_k;
    float hv_i_k;
    float bus_v_k;
    unsigned int pv_ramp_tick;
    unsigned int x35[11];
}; /* 0xC140, 64 words */
extern struct meas_avg_t meas_avg;

struct adc_ch_t {
    adc_ch_t pv1_v_raw;
    adc_ch_t pv2_v_raw;
    adc_ch_t pv1_i_raw;
    adc_ch_t pv2_i_raw;
    adc_ch_t iso_raw;
    adc_ch_t bus_v_raw;
    adc_ch_t hv_v_raw;
    adc_ch_t adc13_raw; /* scaled like the voltages, never read */
    adc_ch_t batt_v_raw;
    adc_ch_t hv_i_raw;
    adc_ch_t inv_v_raw;
    adc_ch_t unused1;
    adc_ch_t leak_i_raw;
    adc_ch_t dci_i_raw;
    adc_ch_t grid_v_raw;
    adc_ch_t inv_i_raw;
    adc_ch_t eps_v_raw;
    adc_ch_t aux17_raw;
    adc_ch_t aux18_raw;
    adc_ch_t unused2;
}; /* 0xC1C0, 60 words */
extern struct adc_ch_t adc_ch;

struct dcdc_ref_t {
    unsigned int x00[4];
    float i_limit;
    float i_offset;
    float batt_v_max;
    float batt_v_min;
    unsigned int x0C[2];
    float i_cmd_max;
    float duty_ff;
    float chg_bound;
    float dis_bound;
    float i_cmd;
    PI_BLK wake_batt_pi;
    PI_BLK wake_bus_pi;
    unsigned int soft_duty;
    unsigned int x3D[3];
}; /* 0xC200, 64 words */
extern struct dcdc_ref_t dcdc_ref;

struct pv_phase_t {
    float i_ceiling;
    float i_limit;
    float i_max;
    float v_loop_out;
    float i_ref;
    float duty;
    unsigned int cmp;
    unsigned int cmp_pending;
    PI_BLK pi_bus;
    PI_BLK pi_precharge;
    PI_BLK pi_v;
    PI_BLK pi_i;
}; /* 0xD0C0, 86 words each, 2 of them */
extern struct pv_phase_t pv_phase[2];
extern island_det_t island_det; /* 0xC04E, 22 words */
extern PLL grid_pll; /* 0xC100, 48 words */
extern q_loop_t q_loop; /* 0xC180, 54 words */
extern dcdc_cc_t dcdc_cc; /* 0xC240, 168 words */
extern grid_ictl_t grid_ictl_blk; /* 0xC300, 1084 words */
extern eps_vctl_t eps_vctl_blk; /* 0xC740, 1090 words */

extern unsigned int fast_trip_code;
extern unsigned int conv_mode;
extern unsigned int soft_start_phase;
extern unsigned int dcdc_duty;
extern int inv_cmp_b;
extern int inv_cmp_a;
extern unsigned int leak_current_i;
extern unsigned int leak_mean_i;
extern int pwm_period;
extern unsigned int tz_trip_count;
extern int inv_duty;
extern unsigned int state_trace;
extern unsigned int dcdc_start_ok_i;
extern unsigned int bms_hr15_i;
extern unsigned int hr4000_value;
extern unsigned int pv1_boost_on;
extern unsigned int pv2_boost_on;
extern unsigned int ecap_valid_count;
extern unsigned int relay_sync_a;
extern unsigned int relay_sync_b;
extern unsigned int grid_vpk_count;
extern unsigned int hv_ov_count;
extern unsigned int grid_buf_clear_idx;
extern unsigned int hv_oc_count;
extern unsigned int grid_cycle_samples;
extern unsigned int inv_on;
extern unsigned long ecap_last;
extern unsigned long ecap_period;
extern unsigned long ecap_delta;
extern float pll_sin;
extern float pll_cos;

/* converter_ctrl.c */
void grid_freq_setup(unsigned int a1);
void pv_ctrl_init(void);
void pv_ctrl_reset(void);
void grid_ctrl_init(void);
void inv_off(void);
void pv1_stop(void);
void pv2_stop(void);
void pv_stop_all(void);
void dcdc_ctrl_init(void);
void tz_trip_isr(void);
void eps_vctl_run(void);
void grid_ictl_run(void);
void inv_pwm_update(void);
void grid_pll_run(void);
void q_loop_run(void);
void iso_dcdc_pwm(void);
void converter_mode(void);
void dcdc_ctrl_clear(void);
void adc_scale(void);
void eps_rms_accum(void);
void grid_rms_accum(void);
void dc_acc_step(void);
void eps_vctl_clear(void);
void grid_ictl_clear(void);
void relay_drive(void);
void island_detect_run(void);
void pv_bus_limit(void);
void pv1_ctrl(void);
void pv2_ctrl(void);
void meas_avg8(void);
void fast_fault_check(void);
void grid_angle_update(void);
void grid_period_isr(void);
void control_isr(void);

/* eps_vctl_init.c */
void eps_vctl_init(void);

#endif
