/* power_limits.h: the battery power limits */
#ifndef POWER_LIMITS_H
#define POWER_LIMITS_H

#include "F2806x_Device.h"
#include "util.h"

/* One bit of this word is used. */
union soc_flags_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 3;
        Uint16 low_batt_latch : 1; /* b3: set with force_charge or no_discharge, cleared 30000 passes after both */
        Uint16 rsvd2 : 12;
    } bit;
    struct word_bytes byte;
};

extern unsigned int start_hold_count;
extern unsigned int ov_clear_count;
extern unsigned int floor_latched;
extern unsigned int floor_latched_soc;
extern unsigned int vmis_set_count;
extern unsigned int force_chg_count;
extern unsigned int vmis_clear_count;
extern union soc_flags_u soc_flags;
extern unsigned int uv_clear_count;
extern unsigned int ov_slow_count;
extern unsigned int uv_set_count;
extern unsigned int full_trim_div;
extern unsigned int uv_clear_limit;
extern unsigned int full_dis_count;
extern unsigned int floor_soc;
extern unsigned int floor_latch_clear_count;
extern unsigned int full_clear_count;
extern unsigned int full_set_count;
extern unsigned int ov_fast_count;
extern unsigned int cfg_reset_count;
extern unsigned int led_count;
extern unsigned int upgrade_end_count;
extern unsigned int stop2b2_reset_count;
extern unsigned int battb3_clear_count;
extern unsigned int dcdc_ratio_count;
extern unsigned int start_permit_count;
extern unsigned int dcdc_ratio_clear_count;
extern float full_trim_integ;
extern float full_trim_out;
extern float pack_current_filt;
extern float chg_plim_pv;
extern float chg_plim_pv_prev;
extern float bus_ov_derate;
extern float chg_lowv_taper;
extern float dis_highv_taper;
extern float hr19b5_chg_ramp;
extern float force_chg_cap;
extern float force_dis_cap;
extern float batt_current_cmd;
extern float batt_power_cmd;
extern float meter_import_prev;

/* power_limits.c */
void task2_control(void);
void soft_start_permit(void);
float batt_power_blocks(float a1);
void soc_power_limits(void);
void current_limit_tapers(float a1);
void batt_power_setpoint(void);
void soc_floor(void);
void full_current_trim(void);
void batt_voltage_monitor(void);
void ctl_voltage_limits_set(void);
void hv_current_max_set(void);
void status_led_and_reset(void);

#endif
