/* pv.h: the PV inputs: insulation test, protection, bus precharge (pv/pv_task.c) and the maximum
   power point tracking (pv/meas_mppt.c) */
#ifndef PV_H
#define PV_H

/* pv_input_mode: how the two inputs are used (pv_input_mode_update) */
#define PV_IN_NONE     0
#define PV_IN_ONE      1 /* input 1 only */
#define PV_IN_TWO      2 /* input 2 only */
#define PV_IN_PARALLEL 3 /* both on one source: one tracker, the current shared */
#define PV_IN_SEPARATE 4 /* both, each with its tracker */

/* pv_mode_state: how far that choice is */
#define PV_MODE_NONE 1 /* no input */
#define PV_MODE_WAIT 2 /* both inputs up, not decided yet */
#define PV_MODE_SET  3

/* pv_both: both inputs are above the lowest voltage */
#define PV_BOTH_NO  0
#define PV_BOTH_YES 4

/* mppt_state: anything that wants the converters to start again sets MPPT_RESTART; mppt_run goes to
   MPPT_STARTED and then to 3 */
#define MPPT_NONE    0
#define MPPT_RESTART 1
#define MPPT_STARTED 2

extern unsigned int pv_both;                 /* 4 when both inputs are up */
extern unsigned int bus_v_extra;             /* 0 or 15.0 V after boost toggles too often */
extern unsigned int pv_both_time;            /* ticks, up to 20 */
/* pv_wait_long: task3: set when the PV voltage falls below the start voltage while a boost is on before
   the start; the next pv_ok then takes 30000 passes, not 300 */
extern unsigned int pv_wait_long;
extern unsigned int pv_input_mode;           /* telemetry page 2 byte 1 */
extern unsigned int pv_lead_input;           /* which input is tracked when both are in parallel */
extern unsigned int pv_diff_cnt;             /* passes with different voltages */
extern unsigned int bus_v_floor;             /* lowest bus voltage from the grid peak */
extern unsigned int bus_v_min_ref;           /* bus_v_floor plus bus_v_extra */
extern unsigned int pv_mode_state;           /* 1, 2 or 3 */
extern unsigned int low_power_starts;        /* three give a 600 s wait */
extern unsigned int pv_ok;                   /* a PV input above the start voltage */
extern unsigned int pv1_boost_on;            /* boost switching, input 1 */
extern unsigned int pv2_boost_on;            /* boost switching, input 2 */
extern unsigned int iso_ok;                  /* insulation test passed */
extern unsigned int pv_curtail;              /* the trackers back off */
extern unsigned int pv_bus_mode_now;         /* pv_bus_mode in use */
extern unsigned int pv2_i_start;             /* current before the start */
extern unsigned int pv1_i_start;             /* current before the start */
extern unsigned int bus_ov_wait;             /* task7 counts it to 5; control_isr checks the bus over-voltage only from 5 */
extern unsigned int iso_high;                /* high limit, per mille of the PV voltage */
extern unsigned int iso_low;                 /* low limit, per mille of the PV voltage */
extern unsigned int pv1_step;                /* 15 to 50 */
extern unsigned int pv1_v_open;              /* highest voltage seen */
extern unsigned int pv1_mppt_div;            /* 15 passes a step */
extern int pv1_p_band;                       /* 10 */
extern unsigned int pv2_step_age;            /* raises the divisor of pv2_step */
extern unsigned int pv2_step;                /* 15 to 50 */
extern int pv2_p_band;                       /* 10 */
extern unsigned int pv2_mppt_div;            /* 15 passes a step */
extern unsigned int pv1_step_age;            /* raises the divisor of pv1_step */
extern unsigned int pv2_v_open;              /* highest voltage seen */
extern unsigned int pv1_score;               /* 0 and 3 move the reference */
extern unsigned int bus_v_ref_eps;           /* bus_v_ref_update: the bus reference off grid */
/* bus_margin_max: bus_v_ref_update: room between bus_v_min_ref and bus_v_limit, at most 200 */
extern unsigned int bus_margin_max;
extern unsigned int boost_sel1_cnt;          /* boost_select: changes of the PV1 boost, more than 7 toggle bus_v_extra */
/* boost_sel1_last: boost_select: pv1_boost_on of the pass before; with separate inputs 1 when both
   boosts are on */
extern unsigned int boost_sel1_last;
/* bus_margin_on: bus_v_ref_update: 1 after the PV reference fell below the lowest bus voltage;
   bus_margin is then in use */
extern unsigned int bus_margin_on;
extern unsigned int pv2_flat_cnt;            /* four flat results move the reference */
extern unsigned int pv_input_mode_last;      /* bus_v_ref_update: pv_input_mode of the pass before */
extern unsigned int pv2_i_cap_div;           /* current_ramp_update: passes since pv2_i_cap was raised */
extern unsigned int pv1_i_cap_div;           /* current_ramp_update: passes since pv1_i_cap was raised */
extern unsigned int pv_v_diff0_set;          /* mppt_run: 1 when pv_v_diff0 has been taken */
extern unsigned int mppt_start_cnt;          /* mppt_run: 10 passes before a start */
/* boost_sel2_last: boost_select: pv2_boost_on of the pass before; with separate inputs the last
   boost_sel1_last */
extern unsigned int boost_sel2_last;
extern unsigned int bus_margin;              /* bus_v_ref_update: voltage above bus_v_min_ref, falls by 3 a pass */
extern unsigned int boost_sel_time;          /* boost_select: 6000 passes, then both change counts restart */
extern unsigned int boost_sel2_cnt;          /* boost_select: changes of the PV2 boost, more than 7 toggle bus_v_extra */
extern int pv_v_diff0;                       /* voltage difference at the first start, within 20.0 V */
extern unsigned int pv2_backoff;             /* 1 while curtailed */
extern unsigned int var_ADE6;                /* only cleared */
extern unsigned int var_ADE7;                /* only cleared */
extern unsigned int pv1_v_80pct;             /* 80 percent of pv1_v_open */
extern unsigned int pv2_score;               /* 0 and 3 move the reference */
extern unsigned int pv1_backoff;             /* 1 while curtailed */
extern unsigned int pv1_boost_last;          /* pv1_boost_on before */
extern int backoff_step;                     /* 5 or 10 */
extern unsigned int pv2_boost_last;          /* pv2_boost_on before */
extern unsigned int pv1_flat_cnt;            /* four flat results move the reference */
extern unsigned int var_ADEF;                /* only cleared */
extern unsigned int pv2_v_80pct;             /* 80 percent of pv2_v_open */
extern unsigned int pv2_move;                /* last move, 1 to 4 */
extern unsigned int pv1_move;                /* last move, 1 to 4 */
extern long pv2_p_sum;                       /* eight readings */
extern long pv2_p_last;                      /* sum before */
extern long pv1_p_last;                      /* sum before */
extern long pv1_p_copy;                      /* stored, not read */
extern long pv1_p_sum;                       /* eight readings */
extern long pv2_p_copy;                      /* stored, not read */
extern unsigned int pv_ov_cnt;               /* pv_over_v_check: passes above bus_v_limit */
extern unsigned int iso_settle_cnt;          /* iso_check: 200 passes before the test */
extern unsigned int bus_ov_cnt;              /* bus_v_check: passes above bus_v_limit + 200 */
extern unsigned int pv_ov_clear_cnt;         /* pv_over_v_check: good passes, 250 clear the fault */
extern unsigned int iso_mode_last;           /* iso_check: pv_input_mode of the pass before; a change restarts the test */
extern unsigned int iso_pv2_done;            /* iso_check: PV2 passed or is not in use */
extern unsigned int iso_pv2_time;            /* iso_check: passes of the PV2 test, 600 */
extern unsigned int iso_pv1_time;            /* iso_check: passes of the PV1 test, 600 */
extern unsigned int pv_check_wait;           /* task3: counts 5 passes before the checks and trackers start */
extern unsigned int precharge_mode_last;     /* boost_precharge: pv_input_mode of the pass before */
extern unsigned int pv_run_mode_last;        /* task3: run_mode of the pass before */
extern unsigned int pv_ok_cnt;               /* passes above the start voltage */
extern unsigned int bus_sag_cnt;             /* bus_v_check: passes more than 60.0 V below bus_v_floor */
extern unsigned int bus_ov_clear_cnt;        /* bus_v_check: good passes, 250 clear the fault */
extern unsigned int pv_v_high;               /* higher PV voltage */
extern unsigned int iso_pv2_cnt;             /* iso_test_pv2: 0 to 5 bad readings, 5 to 10 good ones while the fault clears */
extern unsigned int iso_pv1_cnt;             /* iso_test_pv1: 0 to 5 bad readings, 5 to 10 good ones while the fault clears */
extern unsigned int iso_pv2_ratio;           /* iso_check: iso_adc over pv2_v in thousandths; nothing reads it */
extern unsigned int iso_pv1_ratio;           /* iso_check: iso_adc over pv1_v in thousandths; nothing reads it */
extern unsigned int iso_pv2_used;            /* iso_check: PV2 is to be tested */
extern unsigned int iso_pv1_used;            /* iso_check: PV1 is to be tested */
extern unsigned int precharge_duty;          /* up to 700 */
extern unsigned int iso_pv1_done;            /* iso_check: PV1 passed or is not in use */
extern unsigned int iso_pv2_low;             /* iso_check: PV2's part of iso_low, by its voltage */
extern unsigned int iso_pv1_low;             /* iso_check: PV1's part of iso_low, by its voltage */
extern unsigned int iso_pv2_ok;              /* iso_test_pv2's result */
extern unsigned int iso_pv1_ok;              /* iso_test_pv1's result */

void pv_i_ref_preload(void);
void pv1_mppt_step(void);
void pv2_mppt_step(void);
void pv1_mppt_clear(void);
void pv2_mppt_clear(void);
void pv1_mppt(void);
void pv2_mppt(void);
void bus_v_ref_update(void);
void boost_select(void);
void pv_input_mode_update(void);
void current_ramp_update(void);
void mppt_run(void);
void iso_relay1_set(unsigned int level);
void iso_relay2_set(unsigned int level);
unsigned int iso_test_pv1(void);
unsigned int iso_test_pv2(void);
void iso_check(void);
void pv_over_v_check(void);
void bus_v_check(void);
void boost_precharge(void);

#endif
