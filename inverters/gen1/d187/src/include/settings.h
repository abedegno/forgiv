/* settings.h: the settings and rating words */
#ifndef SETTINGS_H
#define SETTINGS_H

#include "F2806x_Device.h"
#include "util.h"

struct rating_params_t {
    float rated_power;
    float grid_v_nominal;
    float grid_f_nominal;
    float grid_omega_step;
    float rated_current;
    float rated_ac_power;
    float grid_power_max_pv;
    float grid_v_ref;
    float grid_current_max;
    float batt_chg_power_max;
    float batt_dis_power_max;
    float force_charge_pct;
    float force_discharge_pct;
    float force_chg_soc_f;
    float pv_power_rated;
    float pv_power_limit;
    float x20;
    float pv_derate_voltage;
    float grid_voltage_87_percent;
    float x26;
    float pv_ov_limit;
    float batt_temp_limit;
    float batt_temp_clear;
    float charger_temp_limit;
    float charger_temp_derate;
    float heatsink_temp_limit;
    float heatsink_temp_clear;
    float grid_low_voltage_derate_threshold;
    float arm_batt_setpoint;
    float grid_port_max_power;
    float export_target_unfiltered;
    float export_target_filtered;
}; /* 0xD6C0, 64 words */
extern struct rating_params_t rating_params;

struct dsp_settings_t {
    float inv_power_abs;
    float bus_ov_limit;
    unsigned int x04;
    unsigned int batt_charge_limit_pct;
    unsigned int batt_discharge_limit_pct;
    unsigned int charge_target_soc_now;
    unsigned int soc_reserve;
    unsigned int discharge_min_soc;
    unsigned int grid_import_amps;
    unsigned int connect_countdown;
    unsigned int cfg_changed_flags;
    unsigned int inverter_enable;
    unsigned int batt_force_mode;
    unsigned int start_fault_now;
    unsigned int start_fault_entry;
    unsigned int charge_active_setting;
    unsigned int discharge_active_setting;
    unsigned int batt_power_mode;
    unsigned int x14;
    unsigned int iso_check_enable;
    unsigned int rcmu_enable;
    unsigned int x17;
    unsigned int module_bit2;
    unsigned int relay_test_enable;
    unsigned int rcmu_step_check_off;
    unsigned int x1B[3];
    unsigned int batt_max_voltage;
    unsigned int batt_min_voltage;
    unsigned int batt_capacity_ah;
    unsigned int battery_type;
    unsigned int bms_full_poll;
    unsigned int bms_hr0;
    unsigned int bms_fw_version;
    unsigned int bms_hr14;
    unsigned int x26;
    unsigned int bms_capacity;
    unsigned int bms_soc_raw;
    unsigned int pv_input_mode;
    unsigned int run_mode_req;
    unsigned int arm_run_mode;
    unsigned int arm_page_no;
    unsigned int grid_60hz;
    unsigned int relay_test_pass;
    unsigned int aging_test_enable;
    unsigned int aging_test_mode;
    unsigned int preset_index;
    Uint16 x32[14];
}; /* 0xD700, 64 words */
extern struct dsp_settings_t dsp_settings;

struct cfg_t {
    unsigned int x00;
    unsigned int x01;
    unsigned int x02;
    unsigned int pv_start_voltage;
    unsigned int pv_mode_cfg;
    unsigned int pv_bus_mode;
    unsigned int qu_q_max;
    unsigned int q_mode;
    unsigned int cal_batt_v;
    unsigned int cal_hv_i;
    unsigned int cal_pv1_v;
    unsigned int cal_pv1_i;
    unsigned int cal_pv2_v;
    unsigned int cal_pv2_i;
    unsigned int cal_pv1_p;
    unsigned int cal_pv2_p;
    unsigned int cal_grid_v;
    unsigned int x11;
    unsigned int x12;
    unsigned int cal_power;
    unsigned int x14;
    unsigned int x15;
    unsigned int x16;
    unsigned int x17;
    unsigned int cal_bus_v;
    unsigned int cal_d819;
    unsigned int inverter_start_time;
    unsigned int inverter_restart_delay;
    unsigned int v_ac_high_out;
    unsigned int v_ac_low_out;
    unsigned int v_ac_high_in;
    unsigned int v_ac_low_in;
    unsigned int f_ac_high_out;
    unsigned int f_ac_low_out;
    unsigned int f_ac_high_in;
    unsigned int f_ac_low_in;
    unsigned int v_ac_high_c;
    unsigned int v_ac_low_c;
    unsigned int f_ac_high_c;
    unsigned int f_ac_low_c;
    unsigned int v_10_min_protection;
    unsigned int dci_limit;
    unsigned int dci_limit_b;
    unsigned int v_ac_high_out_time;
    unsigned int v_ac_low_out_time;
    unsigned int v_ac_high_in_time;
    unsigned int v_ac_low_in_time;
    unsigned int f_ac_high_out_time;
    unsigned int f_ac_low_out_time;
    unsigned int f_ac_high_in_time;
    unsigned int f_ac_low_in_time;
    unsigned int x33;
    unsigned int x34;
    unsigned int dci_trip_time;
    unsigned int dci_trip_time_it;
    unsigned int ofr_start_freq;
    unsigned int x38;
    unsigned int ofr_droop;
    unsigned int ofr_recover_delay;
    unsigned int ofr_delay;
    unsigned int ofr_recover_freq;
    unsigned int ufr_start_freq;
    unsigned int ufr_droop;
    unsigned int ufr_delay;
}; /* 0xD640, 64 words */
extern struct cfg_t cfg;

struct cfg2_t {
    unsigned int power_ramp_rate_reconnect;
    unsigned int freq_stage_sel;
    unsigned int qu_lock_in_p;
    unsigned int qu_lock_out_p;
    unsigned int q_pt1_tau;
    int pf_curve_p1;
    int pf_curve_p2;
    int pf_curve_p3;
    int pf_curve_p4;
    int pf_curve_pf1;
    int pf_curve_pf2;
    int pf_curve_pf3;
    int pf_curve_pf4;
    unsigned int pfp_lock_in_v;
    unsigned int pfp_lock_out_v;
    unsigned int x0F;
    unsigned int reactive_power_rate;
    unsigned int active_power_rate;
    unsigned int power_factor_set;
    unsigned int ofr_it_param;
    unsigned int power_ramp_rate;
    unsigned int fast_trip_v_low_set;
    unsigned int fast_trip_v_high_set;
    unsigned int qu_v_low1;
    unsigned int qu_v_low2;
    unsigned int qu_v_high1;
    unsigned int qu_v_high2;
    unsigned int sched_window;
    unsigned int enable_charge_target;
    unsigned int charge_target_soc;
}; /* 0xD680, 30 words */
extern struct cfg2_t cfg2;

extern union bits16_u var_D600;
extern union bits16_u var_D601;
extern union bits16_u var_D602;

/* rating_presets.c */
void preset_5kw(void);
void preset_4k6w(void);
void preset_3k6w(void);
void preset_3kw(void);
void preset_2kw(void);
void preset_none(void);
void init_defaults(void);

/* settings.c */
void settings_defaults(void);
void rating_apply(void);

#endif
