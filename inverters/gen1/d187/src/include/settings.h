/* settings.h: the settings and rating words */
#ifndef SETTINGS_H
#define SETTINGS_H

#include "F2806x_Device.h"
#include "util.h"

/* The one grid code that is named: the auto test and the 10-minute voltage mean are those of
   CEI 0-21. The other codes stay numbers; nothing here says which country they are. */
#define GRID_CODE_ITALY 4

/* How the reactive power is set (cfg.q_mode, HR122), from reactive_power_update */
#define QM_OFF             0 /* none */
#define QM_FIXED_PF        1 /* power_factor_set (HR52) */
#define QM_COSPHI_P        2 /* power factor falls with the load above 50 % */
#define QM_PF_CURVE        3 /* four points, HR130 to HR137 */
#define QM_PERCENT_POS     4 /* reactive_power_rate (HR51), positive */
#define QM_PERCENT_NEG     5 /* the same, negative */
#define QM_Q_OF_U          6 /* by the grid voltage, HR138 to HR141 */
#define QM_ZERO_7          7 /* none; differs from 0 only in grid_power_pf_calc */
#define QM_FIXED_CURVE_POS 8 /* a fixed voltage curve, positive */
#define QM_FIXED_CURVE_NEG 9 /* the same, negative */

/* What the battery does (batt_force_mode, frame byte 4), from batt_power_setpoint */
#define BATT_FOLLOW          0 /* battery power from the meter reading */
#define BATT_FORCE_CHARGE    1
#define BATT_FORCE_DISCHARGE 2

/* cfg2.sched_window (HR318), from current_limit_tapers and soc_floor */
#define SCHED_NO_CHARGE    1
#define SCHED_NO_DISCHARGE 2
#define SCHED_BATT_OFF     3 /* a battery fault stands */

/* Which frequency limits trip (cfg2.freq_stage_sel, HR121), from grid_freq_protect */
#define FREQ_STAGES_OUTER 0 /* only the "out" limits, for grid code 4 */
#define FREQ_STAGES_BOTH  3

/* The PV inputs in use (pv_input_mode), from pv_input_detect; 3 does not occur */
#define PV_IN_NONE     0
#define PV_IN_ONE      1 /* input 1 only */
#define PV_IN_TWO      2 /* input 2 only */
#define PV_IN_PARALLEL 4 /* both on one source: PV2 takes PV1's reference */
#define PV_IN_SEPARATE 5 /* both, each with its tracker */

/* battery_type (HR54): not 0 is a battery with a BMS */
#define BATT_NO_BMS 0

/* bms_full_poll (HR109): which BMS holding registers are read */
#define BMS_POLL_SHORT 0 /* HR17 to HR25 */
#define BMS_POLL_FULL  1 /* HR0 to HR27 */

/* The calibration words from the ARM (cfg.cal_*), from settings_defaults and arm_page5 */
#define CAL_UNITY 1024 /* 1.0 */
#define CAL_MIN   870  /* 0.85 */
#define CAL_MAX   1178 /* 1.15 */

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
    float grid_voltage_90_percent; /* set, never read */
    float pv_ov_limit;
    float batt_temp_limit;
    float batt_temp_clear;
    float charger_temp_limit;
    float charger_temp_derate;
    float heatsink_temp_limit;
    float heatsink_temp_clear;
    float grid_low_voltage_derate_threshold;
    float meter_import_power;
    float grid_port_max_power;
    float export_target_unfiltered;
    float export_target_filtered;
}; /* 0xD6C0, 64 words */
extern struct rating_params_t rating_params;

struct dsp_settings_t {
    float inv_power_abs;
    float bus_ov_limit;
    unsigned int hr312; /* kept, never read */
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
    unsigned int unused1;
    unsigned int unused2;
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
    unsigned int cal_x11; /* set to 1024 (1.0), never read */
    unsigned int cal_x12; /* set to 1024 (1.0), never read */
    unsigned int cal_power;
    unsigned int cal_x14; /* set to 1024 (1.0), never read */
    unsigned int cal_x15; /* set to 1024 (1.0), never read */
    unsigned int cal_x16; /* set to 1024 (1.0), never read */
    unsigned int cal_x17; /* set to 1024 (1.0), never read */
    unsigned int cal_bus_v;
    unsigned int cal_d819;
    unsigned int inverter_start_time;
    unsigned int inverter_restart_delay;
    unsigned int v_ac_high_in; /* HR72 */
    unsigned int v_ac_low_in; /* HR71 */
    unsigned int v_ac_high_out; /* HR64 */
    unsigned int v_ac_low_out; /* HR63 */
    unsigned int f_ac_high_in; /* HR74 */
    unsigned int f_ac_low_in; /* HR73 */
    unsigned int f_ac_high_out; /* HR66 */
    unsigned int f_ac_low_out; /* HR65 */
    unsigned int v_ac_high_c;
    unsigned int v_ac_low_c;
    unsigned int f_ac_high_c;
    unsigned int f_ac_low_c;
    unsigned int v_10_min_protection;
    unsigned int dci_limit;
    unsigned int dci_limit_b;
    unsigned int v_ac_high_in_time; /* HR76 */
    unsigned int v_ac_low_in_time; /* HR75 */
    unsigned int v_ac_high_out_time; /* HR68 */
    unsigned int v_ac_low_out_time; /* HR67 */
    unsigned int f_ac_high_in_time; /* HR78 */
    unsigned int f_ac_low_in_time; /* HR77 */
    unsigned int f_ac_high_out_time; /* HR70 */
    unsigned int f_ac_low_out_time; /* HR69 */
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
    unsigned int unused1;
    unsigned int unused2;
    unsigned int unused3;
}; /* 0xD640, 64 words */
extern struct cfg_t cfg;

struct cfg2_t {
    unsigned int power_ramp_rate;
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
    unsigned int power_ramp_rate_reconnect;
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

/* What has happened since the last start. */
union run_status_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 2;
        Uint16 grid_tripped : 1; /* b2: task 3 saw a grid voltage or frequency fault: rating_apply takes the restart delay */
        Uint16 output_permitted : 1; /* b3: relay test step 150; sent in frame byte 9 (dsp_output_permitted in A187) */
        Uint16 ramp_done : 1; /* b4: the start-up power ramp has ended */
        Uint16 iso_test_done : 1; /* b5: the insulation test passed, or was skipped */
        Uint16 eps_locked_out : 1; /* b6: eps_output_check: repeated EPS under-voltage */
        Uint16 rcmu_ok : 1; /* b7: the residual current monitor passed its self test */
        Uint16 rsvd2 : 8;
    } bit;
    struct word_bytes byte;
};
#define RUN_RAMP_DONE_M 0x10

/* EPS, import and charge permissions, most from ARM page 7. */
union eps_cfg_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 4;
        Uint16 b4 : 1; /* read by active_power_rate_limit, set nowhere */
        Uint16 rsvd2 : 1;
        Uint16 import_limit_on : 1; /* b6: page 7 bytes 26 and 27, bit 6: HR102 (A187) */
        Uint16 rsvd3 : 2;
        Uint16 eps_allowed : 1; /* b9: page 7 byte 17: HR101 (A187), off during a calibration or a lock-out */
        Uint16 rsvd4 : 2;
        Uint16 grid_charge_allowed : 1; /* b12: cleared when the charge target is reached */
        Uint16 rsvd5 : 1;
        Uint16 b14 : 1; /* set when page 7 arrives; no reader */
        Uint16 rsvd6 : 1;
    } bit;
    struct word_bytes byte;
};
#define EPS_GRID_CHARGE_ALLOWED_M 0x1000

/* Grid support functions switched by the ARM (HR numbers from A187 dsp_build_page). */
union grid_func_u {
    Uint16 all;
    struct {
        Uint16 export_limit_on : 1; /* b0: page 6 byte 38: HR178 */
        Uint16 rsvd1 : 1;
        Uint16 ofr_hold_lowest : 1; /* b2: page 6 byte 39 (A187 sends 0): the over-frequency limit only falls until it recovers */
        Uint16 ofr_on : 1; /* b3: page 0 byte 14 (HR125) 1 or 3: over-frequency response */
        Uint16 fast_trip_on : 1; /* b4: page 4 byte 9: HR124 */
        Uint16 rsvd2 : 1;
        Uint16 volt_watt_on : 1; /* b6: page 4 byte 18 (HR176) bit 1 */
        Uint16 rsvd3 : 1;
        Uint16 rate_slope_on : 1; /* b8: HR176 bit 2: active_power_rate_limit takes its slope for this code */
        Uint16 rsvd4 : 2;
        Uint16 island_detect_on : 1; /* b11: page 4 byte 22: HR115 */
        Uint16 ufr_on : 1; /* b12: page 0 byte 14 (HR125) 2 or 3: under-frequency response */
        Uint16 rsvd5 : 2;
        Uint16 fast_trip_v_on : 1; /* b15: HR176 bit 0: grid_v_fast_trip needs it as well as fast_trip_on */
    } bit;
    struct word_bytes byte;
};
#define GF_OFR_HOLD_LOWEST_M 0x4

extern union eps_cfg_u eps_cfg;
extern union run_status_u run_status;
extern union grid_func_u grid_func;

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
