/* meas.h: the measurements: AC and DC values and their sums */
#ifndef MEAS_H
#define MEAS_H

#include "F2806x_Device.h"
#include "util.h"
#include "control.h"

/* mppt.rescan: PV control starts again. Task 3 acts on a request and clears it when the bus is
   back, from meas_task.c */
#define RESCAN_NO      0
#define RESCAN_REQUEST 1
#define RESCAN_WAIT    2

/* pv_detect_state: 0 until pv_input_detect has settled on an input mode. The code also tests for
   2, which nothing sets. */
#define PV_DETECTED 1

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
    float leak_i;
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
    float leak_mean; /* mA, like leak_rms */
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
    float volt_watt_v;
    float volt_watt_v2;
    float grid_v_raw;
    float grid_v_cal;
    float grid_v;
    float inv_v;
    float grid_i;
    float leak_rms;
    float x14;
    float x16;
    float x18;
    float x1A;
    float x1C;
    float x1E;
    float x20;
    float x22;
    float zeroed_24;
    float zeroed_26;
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
    float unused1;
    float active_p_raw;
    float active_p;
    float active_p_filt;
    float reactive_p;
    float rcmu_zero;
    float arm_eps_power; /* ARM page 1, bytes 8 to 11: p_eps_sample in A187, 0.1 W */
    PI_BLK eps_pi;
    PI_BLK grid_pi;
    PI_BLK pvp_pi;
    PI_BLK pvi_pi;
    int pf_x1000;
    int pf_code;
    unsigned int load_percent;
    unsigned int xA1;
    unsigned int grid_loss_count;
    unsigned int xA3;
    float leak_rms_k; /* A; these three follow each other: the RCMU reads them as src[0..2] */
    float leak_mean_k;
    float leak_fast_k;
}; /* 0xD240, 170 words */
extern struct ac_meas_t ac;

/* The MPPT state of the two PV inputs. */
union mppt_bits_u {
    Uint16 all;
    struct {
        Uint16 pv1_limited : 1; /* b0: PV1 power over its limit: the reference moves up */
        Uint16 pv2_limited : 1; /* b1: PV2 the same */
        Uint16 rsvd1 : 1;
        Uint16 pv1_resync : 1; /* b3: PV1 reference over 20 V from the input voltage: step back to it */
        Uint16 pv1_tracking : 1; /* b4: mppt_pv1 has started */
        Uint16 pv2_tracking : 1; /* b5: mppt_pv2 has started */
        Uint16 restart : 1; /* b6: pv_mppt_step starts again from the present voltages */
        Uint16 pv2_resync : 1; /* b7: PV2 the same as b3 */
        Uint16 pv1_sweep : 1; /* b8: the sweep down from the open circuit voltage is running */
        Uint16 pv2_sweep : 1; /* b9: the same for PV2 */
        Uint16 rsvd2 : 4;
        Uint16 pv_trial : 1; /* b14: PV runs on trial in OP_GRID_BATT before the no_pv fault clears */
        Uint16 rsvd3 : 1;
    } bit;
    struct word_bytes byte;
};
#define PV1_TRACKING_M 0x10
#define PV2_TRACKING_M 0x20
#define PV_TRIAL_M 0x4000

struct mppt_flags_t {
    unsigned int x00;
    unsigned int x01;
    union mppt_bits_u flags;
}; /* 0xCFFC, 3 words */
extern struct mppt_flags_t mppt_flags;

extern unsigned int pv_ov_clear_count;
extern unsigned int pv_ov_count;
extern unsigned int pv_restart_count;
extern unsigned int pv_back_count;
extern unsigned int bus_ov_count;
extern unsigned int pv_low_wait_count;
extern unsigned int pv_low_count;
extern unsigned int pv_detect_state;
extern unsigned int pv1_present;
extern unsigned int pv2_present;
extern unsigned int iso_fail_count;
extern unsigned int pv_detect_retry;
extern unsigned int rescan_settle_count;
extern unsigned int eps_bus_uv_slow_count;
extern unsigned int eps_bus_vs_hv_count;
extern unsigned int eps_bus_uv_fast_count;
extern unsigned int batt_temp_count;
extern unsigned int pv2_short_count;
extern unsigned int pv1_short_count;
extern unsigned int pv2_plim_count;
extern unsigned int bus_low_count;
extern unsigned int ntc_count;
extern unsigned int iso_step;
extern unsigned int grid1b3_clear_count;
extern unsigned int iso_fault_timer;
extern unsigned int pv1_plim_count;
extern unsigned int heatsink_temp_count;
extern unsigned int charger_temp_count;
extern float iso_avg_a;
extern float iso_r_a;
extern float iso_avg_b;
extern float iso_bus_v;
extern float iso_delta;
extern float iso_sample;
extern float bus_v_filt;
extern float iso_level;
extern float pv2_ref_max;
extern float pv1_ref_max;
extern float iso_ratio_a;
extern float iso_r_b;
extern float iso_ratio_b;
extern float iso_resistance;
extern unsigned int eps_ov_fast_count;
extern unsigned int eps_uv_count;
extern unsigned int epsb12_clear_count;
extern unsigned int eps_overload_count;
extern unsigned int eps_uv2_count;
extern unsigned int battb7_clear_count;
extern unsigned int eps_ov_count;
extern int arm_power_slow_count;
extern int arm_power_fast_count;
extern unsigned int freq_hist_idx;
extern unsigned int eps_fault_clear_count;
extern unsigned int eps_ov_clear_count;
extern unsigned int grid_freq_detected;
extern unsigned int watchdog_kick_count;
extern unsigned int relay_fail_count;
extern unsigned int grid_pi_delay;
extern unsigned int relay_b5_count;
extern unsigned int relay_b4_count;
extern unsigned int eps_vctl_delay;
extern unsigned int relay_lockouts;
extern unsigned int eps_short_count;
extern unsigned int eps_trip_count;
extern unsigned int arm_power_trips;
extern unsigned int freq50_count;
extern unsigned int freq60_count;
extern unsigned int eps_overload_fast_count;
extern unsigned int eps_dc_trim_delay;
extern unsigned int grid_freq;
extern float active_power;
extern float pf_denom;
extern float eps_dc_filt;
extern unsigned long eps_lockout_timer;
extern float relay_v_diff;
extern unsigned long relay_lockout_timer;
extern float apparent_power_est;
extern float eps_dc_trim;
extern unsigned long ecap_period_med;
extern unsigned long arm_power_trip_timer;
extern float eps_v_ramp;
extern unsigned long ecap_period_hist[];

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
void leak_rms_calc(void);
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
void meas_leak_mean(void);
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
