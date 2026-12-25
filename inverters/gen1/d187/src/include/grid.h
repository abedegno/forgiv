/* grid.h: the grid code functions */
#ifndef GRID_H
#define GRID_H

#include "F2806x_Device.h"
#include "util.h"

/* The auto test of grid code 4: autotest.state (page 1 byte 42 starts it), the result of the
   running item, and the item (autotest_step), from autotest_run. The limits "in" are HR71 to
   HR78, "out" HR63 to HR70. */
#define AT_OFF       0
#define AT_REQUESTED 1 /* by the ARM */
#define AT_RUNNING   2

#define AT_NO_RESULT  0
#define AT_TESTING    1 /* the test value is moving */
#define AT_PASSED     2 /* the trip came within 27 ms of the set time */
#define AT_NOT_TESTED 3 /* a trip before the value moved, or no return to the grid in time */
#define AT_FAILED     4 /* no trip, or at the wrong time */
#define AT_FINISHED   5 /* after the last item */

#define AT_V_HIGH_OUT 1
#define AT_V_LOW_IN   2
#define AT_F_HIGH_OUT 3
#define AT_F_LOW_OUT  4
#define AT_V_HIGH_IN  5
#define AT_V_LOW_OUT  6
#define AT_F_HIGH_IN  7
#define AT_F_LOW_IN   8

/* Where the frequency is for the over-frequency response of grid code 4 (ofr_it_zone, 0 while it
   is off), from ofr_power_limit */
#define OFR_IT_ABOVE   1 /* over the start frequency, below f_ac_high_out */
#define OFR_IT_BETWEEN 2 /* below the start frequency, over f_ac_low_out */
#define OFR_IT_OUTSIDE 3

struct rocof_det_t {
    float x;
    float n;
    unsigned int en;
    unsigned int thr;
    unsigned int flag;
    unsigned int unused1;
    float sum;
}; /* 0xCE70, 10 words */
extern struct rocof_det_t rocof_det;

struct fast_trip_t {
    float v_low;
    float v_high;
    unsigned int hold;
}; /* 0xCE6A, 5 words */
extern struct fast_trip_t fast_trip;

struct autotest_t {
    unsigned int state;
    unsigned int count;
    unsigned int trip_time;
    unsigned int time_ms;
    unsigned int start_delay;
    unsigned int trip_value;
    unsigned int test_value;
    unsigned int time_limit;
    unsigned int limit_value;
    unsigned int trip_value_kept;
    unsigned int result;
    unsigned int hold_ramp;
}; /* 0xCE80, 12 words */
extern struct autotest_t autotest;

struct freq_resp_t {
    unsigned int uf_start;
    unsigned int uf_delay;
    unsigned int x02[4];
    unsigned int uf_stop;
    unsigned int uf_active;
    float uf_recover_step;
    unsigned int of_start;
    unsigned int of_delay;
    unsigned int x0C[4];
    unsigned int of_stop;
    unsigned int of_active;
    float of_recover_step;
    unsigned int ov_active;
    unsigned int x15;
    float resp_power;
}; /* 0xCE8C, 24 words */
extern struct freq_resp_t freq_resp;

struct q_ref_t {
    float q_setpoint;
    float q_cap_comp;
}; /* 0xD1C0, 4 words */
extern struct q_ref_t q_ref;

struct ofr_it_t {
    unsigned int delay_run;
    unsigned int x01;
    unsigned int delay_done;
}; /* 0xD1C9, 3 words */
extern struct ofr_it_t ofr_it;

extern unsigned int ofr_it_delay_ms;
extern unsigned int autotest_wait_count;
extern unsigned int pf_curve_locked_in;
extern unsigned int task4_pass_count;
extern unsigned int autotest_time_limit;
extern unsigned int v10min_slots;
extern unsigned int autotest_time_margin;
extern unsigned int autotest_step;
extern unsigned int dci_start_count;
extern unsigned int dci_trim_count;
extern unsigned int grid_v_10min;
extern unsigned int prot_out_low;
extern unsigned int v10min_slot;
extern unsigned int v10min_samples;
extern unsigned int prot_in_high;
extern unsigned int prot_out_high;
extern unsigned int prot_in_low;
extern unsigned int of_recover_count;
extern unsigned int ov_step_count;
extern unsigned int of_start_count;
extern unsigned int pf_code_lag_min;
extern unsigned int pf_code_lag_max;
extern unsigned int pf_code_lead_max;
extern unsigned int volt_watt_active;
extern unsigned int volt_watt_count;
extern unsigned int volt_watt_old_count;
extern unsigned int start_ramp_count;
extern unsigned int volt_watt_old_active;
extern unsigned int ov_step_period;
extern unsigned int ofr_it_reset_count;
extern unsigned int ofr_start_count;
extern unsigned int ofr_it_zone_prev;
extern unsigned int ofr_reduced;
extern unsigned int ofr_it_zone;
extern unsigned int ofr_active;
extern unsigned int uf_start_count;
extern unsigned int uf_recover_count;
extern unsigned int pf_code_lead_min;
extern unsigned int ov_force_mode_prev;
extern unsigned int cosphi_p_locked_in;
extern unsigned int ofr_recover_count;
extern unsigned int uv_out_count;
extern unsigned int uv_in_count;
extern unsigned int ov_in_count;
extern unsigned int qu_lock_out_count;
extern unsigned int of_in_count;
extern unsigned int uf_out_count;
extern unsigned int of_out_count;
extern unsigned int prot_freq;
extern unsigned int freq_ok_count;
extern unsigned int grid_present_count;
extern unsigned int v10min_it_count;
extern unsigned int prot_volt;
extern unsigned int fast_trip_active;
extern unsigned int ov_290v_count;
extern unsigned int v10min_ov_count;
extern unsigned int ov_out_count;
extern unsigned int it_volt_in_count;
extern unsigned int it_volt_out_count;
extern unsigned int volt_ok_count;
extern unsigned int rocof_samples;
extern unsigned int dci_over_count;
extern unsigned int dci_over_it_count;
extern unsigned int qu_locked_in;
extern unsigned int uf_in_count;
extern unsigned int fast_trip_release_count;
extern float qu_lockin_out;
extern float import_power_limit;
extern float amps_per_watt;
extern float import_power_filt;
extern float import_power_room;
extern float qu_v_filt;
extern float export_limit_off;
extern float start_ramp_power;
extern float export_limit_out;
extern float qu_curve_out;
extern float q_mode_out;
extern float rocof_sum;
extern float qu_fixed_v_filt;
extern float pf_curve_pf;
extern float q_percent_out;
extern float dci_trim;
extern float dci_filt;
extern float rocof_x_prev;
extern float fixed_pf;
extern float cosphi_p_pf;
extern float q_cmd_prev;
extern float q_fixed_pf_out;
extern float q_pf_curve_out;
extern float rocof_x;
extern float cosphi_p_q;
extern float cosphi_p_load;
extern unsigned long v10min_sum;
extern float ov_power;
extern float of_f_stop;
extern float ov_power_min;
extern float of_power_prev;
extern float of_power;
extern float ov_power_step;
extern float volt_watt_out;
extern float volt_watt_old_out;
extern float volt_watt_v2_filt;
extern float pv_over_limit;
extern float of_f_start;
extern float volt_watt_v_filt;
extern float ofr_target;
extern float ofr_lowest;
extern float ofr_limit;
extern float rate_limit_out;
extern float ofr_power_at_start;
extern float uf_f_start;
extern float uf_power_prev;
extern float pv_over_limit_prev;
extern float resp_power_at_start;
extern float p_by_q_out;
extern float uf_f_stop;
extern float uf_power;
extern unsigned int v10min_buf[];
extern float q_rated_power;
extern float pf_curve_code;
extern unsigned int grid_code;

/* grid_support.c */
void app_entry(void);
void task4(void);
void ctl_timers_tick(void);
float active_power_rate_limit(void);
float p_limit_by_q(void);
float ofr_power_limit(void);
void freq_response_it(float a1);
void freq_resp_run(void);
float dc_side_power_limit(void);
float temp_derate_limit(void);
float volt_watt_limit_old(void);
float volt_watt_limit(void);
float export_power_limit(void);
float grid_import_current_limit(void);
float soft_start_ramp(void);
void power_limits_update(void);
void reactive_power_update(void);
float q_fixed_pf(void);
float q_cosphi_p(void);
float pf_curve_interp(float a4, float a3, float a2, float a1, float sa10);
float q_pf_curve(void);
float q_fixed_percent(void);
float q_of_u_fixed(float a1);
void autotest_ramp(void);
void autotest_run(void);
void grid_v_10min_update(void);
void dci_control(void);
void rocof_detect(struct rocof_det_t *p);
void grid_freq_protect(void);
void grid_volt_trip_std(void);
void grid_volt_protect(void);
void grid_v_fast_trip(void);
float q_of_u_lockin(float a1);
float q_of_u_curve(float a1);

#endif
