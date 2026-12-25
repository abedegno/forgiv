/* grid.h: grid protection, the power limits behind power_limit, reactive power, the Italian auto
   test, DC injection and leakage current (grid/grid_ctrl.c), and the islanding detection */
#ifndef GRID_H
#define GRID_H

/* auto_test_state, auto_test_result and auto_test_item (telemetry page 4), named after what
   auto_test_run does. The items test the inner limits (HR71 to 74) first, then the outer ones
   (HR63 to 66). */
#define AT_OFF       0
#define AT_REQUESTED 1 /* by the ARM */
#define AT_RUNNING   2

#define AT_NO_RESULT  0
#define AT_TESTING    1 /* the limit is moving */
#define AT_PASSED     2 /* the trip came within 27 ms of the set time */
#define AT_NOT_TESTED 3 /* stopped before the limit moved, or the grid did not come back */
#define AT_FAILED     4
#define AT_FINISHED   5 /* after the last item */

#define AT_V_HIGH_IN  1
#define AT_V_LOW_IN   2
#define AT_F_HIGH_IN  3
#define AT_F_LOW_IN   4
#define AT_V_HIGH_OUT 5
#define AT_V_LOW_OUT  6
#define AT_F_HIGH_OUT 7
#define AT_F_LOW_OUT  8

/* f_in_side, f_out_side: where the frequency is with respect to the two limits */
#define SIDE_ABOVE  0
#define SIDE_INSIDE 1
#define SIDE_BELOW  2

/* freq_state: the over-frequency derating (freq_watt_update). 2, 3 and 4 are for GRID_CODE_ITALY. */
#define FREQ_NORMAL  0
#define FREQ_OUTSIDE 2  /* was high, not yet inside the band */
#define FREQ_WAIT    3  /* inside the band, 300 s to wait */
#define FREQ_RECOVER 4  /* the power rises to what it was */
#define FREQ_HIGH    11 /* derating */

/* reconnect_ramp: the slow rise of limit_ramp. run_start counts it up, so a start turns 1 into ON. */
#define RAMP_NONE 0
#define RAMP_ON   2

/* ramp_rate_mode, for grid_code 8; ramp_rate_enable is never set, so it stays OFF */
#define RAMP_RATE_OFF  0
#define RAMP_RATE_FAST 1 /* 6/10000 of the rating per step */
#define RAMP_RATE_SLOW 2 /* 3/10000 */

extern unsigned int anti_island_off;         /* 1 stops the frequency shift */
extern unsigned int freq_shift_on;           /* active frequency shift */
/* freq_check_wait: freq_jump_check: counts 250 passes on grid before the frequency spread is judged;
   restarted when the grid is lost or a shift test ends */
extern unsigned int freq_check_wait;
extern unsigned int grid_present;            /* 1 while ECAP1 sees whole periods */
extern unsigned int grid_v_derate_start;     /* grid voltage at the connection */
extern unsigned int island_found;            /* stops the converters */
extern unsigned int grid_lost;               /* latched until the grid is back */
/* ramp_rate_enable: freq_watt_update: 0 forces ramp_rate_mode to 0; nothing in the image writes it */
extern unsigned int ramp_rate_enable;
extern unsigned int ramp_rate_mode;          /* grid code 8: 1 or 2 choose the ramp, 0 none */
extern unsigned int ramp_freq;               /* freq_watt_update: copy of grid_freq that chooses ramp_rate_mode */
extern unsigned int grid_connected;          /* telemetry page 0: sys_mode */
extern unsigned int reactive_on;             /* reactive current allowed */
extern unsigned int leak_test_ok;            /* leakage self test passed */
extern unsigned int reconnect_ramp;          /* 2 starts limit_ramp */
extern int pf_trim;                          /* taken from the table index */
extern unsigned int limit_low_in;            /* limit in use */
extern unsigned int limit_high_in;           /* limit in use */
extern unsigned int restart_after_fault;     /* starts the ramp */
extern unsigned int limit_low_out;           /* limit in use */
extern unsigned int limit_high_out;          /* limit in use */
extern unsigned int pf_word;                 /* telemetry page 1 */
/* grid_v_hyst: grid_voltage_check: distance inside the limits that clears FAULT_GRID_V, 0.1 V: 20, or
   100 after a 10-minute trip */
extern unsigned int grid_v_hyst;
extern unsigned int var_A7A9;                /* only cleared; nothing reads it */
extern int pf_index;                         /* 0 to 250 in pf_react_tbl */
/* grid_f_hyst: grid_freq_check: distance inside the limits that clears FAULT_GRID_F, 0.01 Hz: 0, 2
   after a trip */
extern unsigned int grid_f_hyst;
extern int pf_curve_word;                    /* result of pf_curve_point */
extern int pf_x1000;                         /* telemetry page 1 sends 10000 - 10 times this */
extern unsigned int freq_shift_step;         /* 0 to 30 */
extern unsigned int grid_cycle_cnt;          /* up to 101 */
extern unsigned int dci_fault_timer;         /* forgets them after 1200 ticks */
extern unsigned int dci_fault_cnt;           /* three set fault 0x100000 */
/* leak_gain: leak_check: gain over 1024 for both leakage readings, chosen by the size and sign of the
   reading */
extern int leak_gain;
extern unsigned int auto_test_set_limit;     /* telemetry page 4 */
extern unsigned int auto_test_result;        /* telemetry page 4 */
extern unsigned int auto_test_set_time;      /* telemetry page 4 */
extern unsigned int auto_test_item;          /* 1 to 8, telemetry page 4 */
extern unsigned int auto_test_trip_val;      /* telemetry page 4 */
extern unsigned int auto_test_limit;         /* telemetry page 4 */
extern unsigned int auto_test_wait;          /* passes in the test item */
extern unsigned int auto_test_trip_ms;       /* telemetry page 4 */
extern unsigned int auto_test_ms;            /* counted by timer2_isr */
extern unsigned int auto_test_time;          /* telemetry page 4 */
extern long limit_restart;                   /* ramp after a fault */
extern long limit_spare;                     /* always the rating */
extern long q_target;                        /* reactive power wanted */
extern long limit_active_rate;               /* HR50 limit */
extern long limit_phase;                     /* phase_power_limit */
extern long limit_pf;                        /* limit by the power factor */
extern long limit_export;                    /* export limit */
extern long limit_ramp;                      /* ramp after an over-frequency */
extern long limit_current;                   /* current limit */
extern long limit_freq;                      /* over-frequency limit */
extern long limit_temp;                      /* heatsink limit */
extern long limit_grid_v;                    /* grid voltage limit */
extern long limit_bus_v;                     /* bus voltage limit */
/* f_out_side: grid_freq_check, outer limits: 0 above, 1 inside, 2 below; a change of side restarts the count */
extern unsigned int f_out_side;
/* v_in_cnt: grid_voltage_check: passes outside the inner limits (HR71, 72), and inside them while the
   fault clears */
extern unsigned int v_in_cnt;
extern unsigned int f_out_cnt;               /* grid_freq_check: passes outside the outer limits (HR65, 66) */
extern unsigned int f_in_side;               /* grid_freq_check, inner limits: 0 above, 1 inside, 2 below */
extern unsigned int v10min_tripped;          /* grid_voltage_check: 1 from a 10-minute trip until the mean is back */
/* grid_loss_cnt: grid_voltage_check: passes without a grid period, grid codes other than 4, 7 and 10 */
extern unsigned int grid_loss_cnt;
extern unsigned int v_out_cnt;               /* grid_voltage_check: passes outside the outer limits (HR63, 64) */
extern unsigned int grid_loss_cnt2;          /* the same count for grid codes 4, 7 and 10 */
extern unsigned int var_AC48;                /* only cleared */
/* freq_high_cnt: freq_watt_update, grid code 4: passes above 50.30 Hz, 5 start the derating */
extern unsigned int freq_high_cnt;
extern unsigned int auto_test_expect_ms;     /* auto_test_run: trip time wanted, limit time x 20 */
/* f_in_cnt: grid_freq_check: passes outside the inner limits (HR73, 74), and inside them while the
   fault clears */
extern unsigned int f_in_cnt;
extern unsigned int auto_test_idle_cnt;      /* auto_test_run: passes of the test without running on grid */
extern unsigned int auto_test_tol_ms;        /* auto_test_run: accepted distance from auto_test_expect_ms, 27 */
/* freq_ok_cnt: freq_watt_update, grid code 4: passes back inside the band, 3000 start the recovery */
extern unsigned int freq_ok_cnt;
/* phase_lead_first: phase_lead_update: 1 until the first pass on grid sets phase_lead to 30 */
extern unsigned int phase_lead_first;
extern unsigned int ff_gain_div;             /* grid_ff_gain_update: one step in 4 passes */
extern int phase_lead_target;                /* phase_lead_update: what phase_lead moves to, by load */
extern unsigned int phase_lead_div;          /* phase_lead_update: one step in 3 passes */
extern unsigned int grid_check_wait;         /* task1: counts 5 passes before the grid checks and limits start */
extern unsigned int batt_p_cnt;              /* task1: passes in batt_p_sum, 50 for a mean */
extern int ff_gain_target;                   /* grid_ff_gain_update: what grid_ff_gain moves to, by load */
extern unsigned int grid_silent_cnt;         /* task1: ticks without a period event; at 1 the grid counts as absent */
extern unsigned int dci_clear_cnt;           /* dci_check: passes after a DC injection fault, more than 100 clear it */
extern unsigned int sensor_bad_cnt;          /* dci_check: passes with a zero of the current sensors out of range */
extern unsigned int dci_cnt;                 /* dci_check: passes above dci_limit */
extern unsigned int dci_cnt_b;               /* dci_check: passes above dci_limit_b */
/* bus_min_restored: bus_floor_update: 1 when bus_v_min_ref was put back to bus_v_floor after both PV
   inputs settled */
extern unsigned int bus_min_restored;
extern unsigned int bus_v_ref_idle;          /* bus_floor_update: the bus reference while the trackers do not run */
/* leak_idx: leak_check: place in the rings of three; in the self test the count of wrong readings */
extern unsigned int leak_idx;
extern unsigned int bus_floor_cnt;           /* bus_floor_update: passes in the two sums, 50 for a mean */
extern unsigned int dci_settle_cnt;          /* dci_check: 1200 passes above 150 W before the limits apply */
extern unsigned int var_AC62;                /* cleared and tested by leak_check, never raised */
extern unsigned int leak_step500_cnt;        /* leak_check: passes in a row with a step above 500, 6 are a fault */
extern unsigned int leak_zero_cnt;           /* leak_check: readings in the zero sums */
extern unsigned int leak_high_cnt;           /* leak_check: passes in a row above 2500, more than 6 are a fault */
extern unsigned int leak_rms_zero;           /* mean of the self test */
extern unsigned int leak_mean_zero;          /* mean of the self test */
/* leak_step250_cnt: leak_check: passes in a row with a step above 250, 11 are a fault; also moves the
   reference back in the history */
extern unsigned int leak_step250_cnt;
extern unsigned int leak_ok_cnt;             /* leak_check: quiet passes, 250 clear FAULT_LEAK */
extern unsigned int grid_v_hist_idx;         /* grid_voltage_check: place in grid_v_hist */
extern unsigned int leak_test_step;          /* 100 readings, then the test current */
extern unsigned int grid_v_sum_cnt;          /* grid_voltage_check: passes in grid_v_sum */
extern unsigned int heatsink_cnt;            /* heatsink_protect: passes above 80.0 C, 20 are a fault */
extern unsigned int restart_ramp_on;         /* restart_ramp_update: 1 while the ramp after a fault runs */
extern unsigned int grid_v_derate_cnt;       /* grid_v_derate: passes at 80 % and more of the band, at most 50 */
extern unsigned int grid_port_max_last;      /* export_limit_update: grid_port_max_power of the reading before */
extern unsigned int freq_watt_div;           /* freq_watt_update: the derating is worked out in one pass of 5 */
extern unsigned int freq_state;              /* 0, 2 to 4 returning, 11 derating */
extern unsigned int restart_ramp_div;        /* restart_ramp_update: one step in 6 passes */
extern unsigned int reconnect_ramp_div;      /* freq_watt_update: ramp_p moves in one pass of 5 */
extern int react_target;                     /* volt_var_ctrl: what react_peak moves to, 5 a pass */
/* pf_ctrl_on: reactive_mode_update: 1 between the switch-on and switch-off conditions of HR122 = 2 and 3 */
extern unsigned int pf_ctrl_on;
extern unsigned int grid_v_avg;              /* eight readings */
extern unsigned int volt_var_cnt;            /* volt_var_ctrl: passes in volt_var_v_sum, 8 for a mean */
/* volt_var_off_cnt: reactive_mode_update: passes below HR143, more than 25 switch volt_var_on off */
extern unsigned int volt_var_off_cnt;
/* grid_v_derate_pct: grid_v_derate: place of the grid voltage between the start of the derating and
   HR72, per cent */
extern unsigned int grid_v_derate_pct;
extern unsigned int volt_var_on;             /* reactive_mode_update: 1 from a load above HR142 until it stays below HR143 */
extern long fault_word_last;                 /* restart_ramp_update: fault_word of the pass before */
extern unsigned long restart_p;              /* limit_restart being built */
extern unsigned long freq_p_target;          /* freq_watt_update: the over-frequency limit before the ramp */
extern unsigned long freq_p_start;           /* power when the frequency rose */
/* bus_floor_peak: bus_floor_update: sum of grid_v_peak, then the lowest bus voltage from it */
extern unsigned long bus_floor_peak;
extern unsigned long bus_floor_rms;          /* bus_floor_update: sum of grid_v_rms, then the lowest bus voltage from it */
extern unsigned long freq_p_rem;             /* freq_watt_update: remainder of the recovery step, 1/32 */
extern unsigned long freq_p;                 /* limit_freq being built */
extern unsigned long ramp_p;                 /* limit_ramp being built */
extern long temp_p;                          /* limit_temp being built */
extern long grid_v_p;                        /* grid code 3 */
extern unsigned long leak_rms_zero_sum;      /* leak_check: sum of leak_rms_raw for leak_rms_zero */
extern unsigned long leak_mean_zero_sum;     /* leak_check: sum of leak_mean_raw for leak_mean_zero */
extern unsigned long volt_var_v_sum;         /* volt_var_ctrl: sum of grid_v_rms for grid_v_avg */
extern long derate_p;                        /* limit_grid_v being built */
extern long batt_p_sum;                      /* task1: sum of batt_p_now for batt_p */
extern long grid_v_sum;                      /* grid_voltage_check: sum of grid_v_rms for the next entry of grid_v_hist */
extern int leak_mean_ring[];                 /* leak_check: the last three values of leak_mean */
extern int leak_rms_ring[];                  /* leak_check: the last three values of leak_rms */
extern int leak_rms_hist[];                  /* leak_check: means of three of leak_rms, newest first */
extern int leak_mean_hist[];                 /* leak_check: means of three of leak_mean, newest first */
extern unsigned int grid_v_hist[];           /* 200 readings of 230.0 V at start */
extern unsigned int grid_sync;               /* 1 at a zero crossing */
extern unsigned int freq_shift;              /* added to the PWM period */
extern unsigned int freq_shift_time;         /* 150 periods at most */
extern unsigned int freq_shift_hits;         /* four in a row mean an island */
extern unsigned int grid_v_high_cnt;         /* two readings above 400.0 V restart the converters */
extern const unsigned int pf_react_tbl[251]; /* reactive share for power factors 1.000 to 0.750 */

unsigned int pf_curve_point(int x, int x0, int y0, int x1, int y1);
void volt_var_ctrl(void);
void reactive_mode_update(void);
void rated_limits_update(void);
void bus_v_derate(void);
void grid_v_derate(void);
void export_limit_update(void);
void heatsink_protect(void);
void restart_ramp_update(void);
void spare_limit_update(void);
void freq_watt_update(void);
void current_limit_update(void);
void power_limit_update(void);
void auto_test_step(void);
void auto_test_run(void);
void grid_freq_check(void);
void grid_voltage_check(void);
void dci_check(void);
void leak_check(void);
void bus_floor_update(void);
void phase_lead_update(void);
void grid_ff_gain_update(void);
void power_meas_clear(void);

#endif
