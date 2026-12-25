/* battery.h: the battery task: mode, current limits and overload (battery/batt_task.c) */
#ifndef BATTERY_H
#define BATTERY_H

/* batt_mode (telemetry byte 2), named after the batt_modeN function that runs in each */
#define BATT_IDLE         0
#define BATT_CHARGE_START 1 /* converter current at most 190 counts, until 80 % of the charge voltage */
#define BATT_CHARGE_MAIN  2 /* until the charge voltage, or 100 % */
#define BATT_CHARGE_END   3 /* until the current falls, or 10 minutes at 100 % */
#define BATT_FLOAT        4 /* lead-acid only: 96 % of the charge voltage for 10 minutes */
#define BATT_DISCHARGE    5
#define BATT_STOPPED      6 /* by a warning; warning_set enters it */
#define BATT_ABSENT       7 /* batt_ok is 0 */

/* dcdc_mode: which way the battery converter runs */
#define DCDC_OFF       0
#define DCDC_CHARGE    1
#define DCDC_DISCHARGE 2

extern unsigned int batt_state_arm;          /* telemetry page 3 byte 18 */
extern unsigned int batt_low_v_raise;        /* added to the low voltage limit after each stop */
extern unsigned int batt_ok;                 /* battery voltage above 20.00 V */
extern unsigned int overload_cnt;            /* five overloads latch the fault */
extern unsigned int overload_wait;           /* battery task passes until the fault clears */
extern unsigned int batt_full;               /* telemetry page 2 byte 16 */
extern int batt_i_limit;                     /* from capacity, HR111 or HR112 and BMS HR25 */
extern int dcdc_i_max;                       /* 190 or 1900 */
extern unsigned int batt_v_target;           /* charge voltage aimed at */
extern unsigned int dcdc_mode;               /* 0 off, 1 charge, 2 discharge */
extern int charge_i_ref;                     /* negative */
extern int discharge_i_ref;                  /* positive */
extern unsigned int batt_mode;               /* frame byte 2: charge status; the battery converter's mode */
extern long discharge_p_max;                 /* batt_i_limit at 50 V */
extern long charge_p_max;                    /* batt_i_limit at 50 V */
extern unsigned int batt_over_v_cnt;         /* three set the warning */
extern int discharge_step;                   /* 5, 10, 20 or 50 by ct_power */
extern unsigned int charger_temp_cnt;        /* up to 20 */
extern unsigned int batt_v_good_cnt;         /* 250 clear the warning */
extern unsigned int taper_cnt;               /* passes with a low charge current */
extern unsigned int last_run_mode;           /* before */
extern unsigned int charge_step_mode0;       /* 5, 10, 20 or 50 by ct_power */
extern unsigned int charge_step_mode1;       /* 5, 10, 20 or 50 by ct_power */
extern unsigned int overload_cnt2;           /* above 1.5 times the limit */
extern unsigned int overload_cnt3;           /* above 1.1 times the limit */
/* batt_unused1: no reference in the image; the place comes from the order of the declarations */
extern unsigned int batt_unused1;
extern unsigned int var_AC2B;                /* only cleared, with the overload counters */
extern unsigned int last_cal_state;          /* batt_cal_request before */
extern unsigned int batt_temp_cnt;           /* up to 20 */
extern unsigned int batt_ok_cnt;             /* 250 passes make batt_ok */
extern unsigned int led_div;                 /* passes between led_set calls */
extern unsigned int overload_cnt1;           /* above twice the limit */
extern unsigned int last_pv_ok;              /* before */
extern unsigned int last_discharge_active;   /* before */
extern unsigned int last_charge_active;      /* before */
extern unsigned int last_batt_power_mode;    /* before */
/* batt_unused2: no reference in the image; the place comes from the order of the declarations */
extern unsigned int batt_unused2;
extern unsigned long batt_i_calc;            /* batt_i_limit before the clamps */
extern unsigned long full_time;              /* passes since full */
extern long discharge_p_ref;                 /* power that counts as full load */
extern unsigned long no_overload_time;       /* 30000 passes clear overload_cnt */
extern unsigned long charge_hold;            /* passes in charge stages 3 and 4 */

void dcdc_off(void);
void set_batt_mode(unsigned int mode);
void batt_mode_select(void);
void batt_mode0_idle(void);
void batt_mode1_charge(void);
void batt_mode2_charge(void);
void batt_mode3_charge(void);
void batt_mode4_float(void);
void batt_mode5_discharge(void);
void batt_mode6_fault(void);
void charge_i_ref_step(void);
void discharge_i_ref_step(void);
void discharge_ctrl_clear(void);
void charge_ctrl_clear(void);
void dcdc_ctrl_clear(void);
void dcdc_start_charge(void);
void dcdc_start_discharge(void);
void batt_over_v_check(void);
void charger_temp_check(void);
void batt_temp_check(void);
void batt_vars_clear(void);

#endif
