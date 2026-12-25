/* converter.h: the control loops of the inverter, the PV boosts and the battery converter
   (control/converter_isr.c) and their limits. xxx_rem is the remainder that a loop carries to its
   next step, xxx_last the value of the step before */
#ifndef CONVERTER_H
#define CONVERTER_H

/* inv_state: what the inverter bridge does */
#define INV_OFF  0
#define INV_GRID 1 /* current control into the grid */
#define INV_EPS  2 /* voltage control, off grid */

/* the steps of one grid period: grid_phase, inv_phase and the rest run from 0 to PHASE_STEPS - 1 */
#define PHASE_STEPS    384
#define PHASE_QUARTER  96
#define PHASE_HALF     192
#define PHASE_3QUARTER 288

/* PWM periods in TBPRD counts. pwm_period follows the grid; without it the two fixed values apply.
   EPWM7 and EPWM8 keep their own. */
#define PWM_PERIOD_50HZ 2344
#define PWM_PERIOD_60HZ 1953
#define LV_PWM_PERIOD   1666
#define LV_DUTY_FULL    766 /* the end of the slow rise of their duty; the current loop then starts */

/* grid periods in 90 MHz counts */
#define PERIOD_70HZ 1285714 /* a shorter one is not taken for a period */
#define PERIOD_LOST 2432432 /* put in after each reading; 37.0 Hz, which reads as 0 */

/* bus_ramp_state: the fall of the bus reference to its value after a start */
#define BUS_RAMP_OFF  0
#define BUS_RAMP_ON   1
#define BUS_RAMP_DONE 2

/* pv_bus_mode_now (settings page 0): above 10 the PV current references move by the inverter's power
   instead of by the PV voltage, for input 1, input 2 or both. What the ARM uses them for is not
   visible here. */
#define PV_BUS_NORMAL    0
#define PV_BUS_RAMP_ONE  11
#define PV_BUS_RAMP_TWO  21
#define PV_BUS_RAMP_BOTH 31

extern int charge_batt_i;                    /* battery voltage loop */
extern int charge_v_err_last;                /* error before */
extern int charge_batt_i_last;               /* for the step limit */
extern int charge_batt_i_rem;                /* remainder below one unit */
extern int charge_bus_i_rem;                 /* remainder below one unit */
extern int charge_bus_i;                     /* bus voltage loop */
extern int charge_v_err;                     /* error now */
extern int charge_bus_i_last;                /* for the step limit */
extern unsigned int charge_duty;             /* duty given to the PWM */
extern int charge_duty_rem;                  /* remainder below one unit */
extern unsigned int charge_lv_duty;          /* low-voltage bridge, ramped to 766 */
extern int charge_duty_last;                 /* for the step limit */
extern int charge_i_err_last;                /* error before */
extern int charge_i_err;                     /* error now */
extern int charge_duty_out;                  /* output of the current loop */
extern int charge_i_use;                     /* larger of the two */
extern unsigned int discharge_bus_i_last;    /* stored, not read here */
extern int discharge_bus_i_rem;              /* remainder below one unit */
extern int discharge_i_err_last;             /* error before */
extern int discharge_i_err;                  /* error now */
extern int discharge_bus_err;                /* error now */
extern int pv2_share_trim;                   /* equalises the currents in parallel */
extern int discharge_bus_i;                  /* bus voltage loop */
extern int discharge_bus_err_last;           /* error before */
extern unsigned int discharge_lv_duty;       /* low-voltage bridge, ramped to 766 */
extern unsigned int discharge_duty_last;     /* stored, not read here */
extern int charge_bus_err_last;              /* error before */
extern int charge_bus_err;                   /* error now */
extern int discharge_duty_out;               /* output of the current loop */
extern unsigned int discharge_i_use;         /* reference in use */
extern unsigned int discharge_duty;          /* duty given to the PWM */
extern int discharge_duty_rem;               /* remainder below one unit */
extern int grid_ff_scale;                    /* from a table by grid voltage */
extern unsigned int bus_scale;               /* from a table by bus voltage */
extern unsigned int tbl_idx;                 /* table index */
extern int tbl_diff;                         /* voltage difference for the index */
extern unsigned int inv_i_ref;               /* current reference */
extern int inv_i_react;                      /* reactive part of the reference */
extern int react_peak_last;                  /* for the step limit */
extern int react_peak;                       /* reactive peak */
extern int eps_v_err;                        /* error now */
extern int inv_i_peak_last;                  /* for the step limit */
extern int eps_i_ref;                        /* output of the voltage loop */
extern int eps_v_err_last;                   /* error before */
extern int bus_v_err_last;                   /* error before */
extern int bus_v_err;                        /* error now */
extern int inv_i_peak_rem;                   /* remainder below one unit */
extern int inv_i_peak;                       /* output of the bus loop */
extern int inv_duty_rem;                     /* remainder below one unit */
extern unsigned int inv_i_err_last2;         /* stored, not read */
extern int inv_i_active;                     /* active part of the reference */
extern int inv_duty;                         /* duty with sign */
extern int eps_i_ref_last;                   /* for the step limit */
extern int eps_i_ref_rem;                    /* remainder below one unit */
extern int inv_i_err_last;                   /* error before */
extern int pv2_i_cap;                        /* ramped */
extern int pv1_i_cap;                        /* ramped */
extern int pv2_i_max;                        /* by pv_input_mode */
extern int pv1_i_max;                        /* by pv_input_mode */
extern int inv_i_max;                        /* ramped */
extern unsigned int power_backoff;           /* 1 while over a power limit */
extern unsigned int bus_ramp_state;          /* 0 to 2 */
extern unsigned int bus_ramp_from;           /* bus voltage at the start of the ramp */
extern int inv_i_limit;                      /* 1800 */
extern unsigned int pv2_v_last;              /* tracker's last voltage */
extern unsigned int bus_v_ref;               /* bus voltage reference */
extern unsigned int pv1_v_ref;               /* tracker's reference */
extern unsigned int pv1_v_last;              /* tracker's last voltage */
extern unsigned int pv2_v_ref;               /* tracker's reference */
extern unsigned int pv2_bypass;              /* input 2 tracked by the bus voltage */
extern unsigned int pv1_bypass;              /* input 1 tracked by the bus voltage */
extern unsigned int pv2_boost_idle;          /* boost not needed any more */
extern unsigned int pv1_boost_idle;          /* boost not needed any more */
extern unsigned int mppt_state;              /* 1 restart, 2 started, 3 running */
extern int pv2_i_ref;                        /* output of the voltage loop */
extern int pv2_v_err_last;                   /* error before */
extern int pv2_i_ref_last;                   /* for the step limit */
extern int pv2_i_ref_rem;                    /* remainder below one unit */
extern int pv1_duty_last;                    /* for the step limit */
extern unsigned int pv1_duty;                /* duty given to the PWM */
extern int pv2_v_err;                        /* error now */
extern int pv1_share_trim;                   /* equalises the currents in parallel */
extern unsigned int pv2_duty;                /* duty given to the PWM */
extern int pv2_duty_rem;                     /* remainder below one unit */
extern int inv_i_err;                        /* error now */
extern int pv2_duty_last;                    /* for the step limit */
extern int pv2_i_err_last;                   /* PV2 current loop, error of the step before (as pv1_i_err_last) */
extern int pv2_i_err;                        /* PV2 current loop, reference minus current (as pv1_i_err) */
extern int pv2_duty_out;                     /* output of the current loop */
/* pv2_i_ref_use: PV2 current reference the loop uses, halved with parallel inputs (as pv1_i_ref_use) */
extern int pv2_i_ref_use;
extern unsigned int pv_direct;               /* 0, or the input that sets the bus voltage itself */
extern int pv1_v_err_last;                   /* error before */
extern int pv1_v_err;                        /* error now */
extern unsigned int bus_ramp_div;            /* 100 passes a step */
extern unsigned int bus_ramp_drop;           /* grows by 3.0 V */
extern unsigned int bus_ramp_done;           /* 3 when done */
extern int pv1_i_ref_use;                    /* halved when in parallel */
extern int pv1_i_err_last;                   /* error before */
extern int pv1_duty_rem;                     /* remainder below one unit */
extern int pv1_duty_out;                     /* output of the current loop */
extern int pv1_i_ref_rem;                    /* remainder below one unit */
extern int pv1_i_ref;                        /* output of the voltage loop */
extern int pv1_i_err;                        /* error now */
extern int hv_precharge_duty;                /* charges the high side from the bus */
extern unsigned int hv_precharge_done;       /* GPIO41 is then left low */
extern unsigned int dcdc_reset;              /* epwm3 and control interrupts ask for a restart */
extern int eps_v_peak;                       /* off-grid voltage peak, raised and lowered with the bus */
extern unsigned int inv_state;               /* 0 off, 1 grid, 2 off grid */
extern int pv1_i_ref_last;                   /* for the step limit */
extern unsigned int mppt_running;            /* 1 once mppt_run has started */
extern int grid_ff_gain;                     /* grid voltage feed-forward */
extern int phase_offset;                     /* in steps of 1/384 period */
extern unsigned int precharge_on;            /* boost_precharge allowed */
extern unsigned int dcdc_running;            /* telemetry page 3 */
extern unsigned int pv_stage_on;             /* PV converters released */
extern int phase_lead;                       /* in steps of 1/384 period */
extern unsigned int modulation_mode;         /* 0 in this version */
extern unsigned int trip_timer;              /* 1 after a trip, counts to 100 */
extern int pwm_period;                       /* follows the grid period */
extern long inv_i_out_last2;                 /* stored, not read */
extern long inv_i_out_last;                  /* output before */
extern long inv_i_out;                       /* output of the current loop */
extern long inv_kp;                          /* current loop, error now */
extern long inv_ki;                          /* current loop, error before */
extern long boost_kp;                        /* boost current loop, error now */
extern long boost_ki;                        /* boost current loop, error before */
extern long power_limit;                     /* least of the limits */
extern unsigned int bus_v_ref_now;           /* bus_v_ref with the start ramp */
extern int inv_phase_plain;                  /* grid_phase plus phase_offset */
extern unsigned int ctl_div16;               /* control_isr: counts 16 passes; the statement it leads to is disabled (if (0)) */
extern int inv_cmp_neg;                      /* compare value of PWM 3 */
extern int inv_cmp_pos;                      /* compare value of PWM 4 */
extern int grid_phase_q;                     /* grid_phase plus 90 degrees; not read */
extern int inv_phase_q;                      /* inv_phase plus 90 degrees */
extern int inv_phase;                        /* 0 to 383, lead included */
extern int grid_phase;                       /* 0 to 383 */
extern unsigned int pv1_idle_cnt;            /* 1200 passes set pv1_boost_idle */
extern unsigned int relay_pulse_div;         /* passes between edges */
extern unsigned int half_wave;               /* 1 in the positive half */
extern unsigned int inv_pwm_on;              /* 0 loads the PWM force at once */
/* hv_precharge_up_div: control_isr: divider of the rising precharge duty; it is tested for not 0, so
   every pass counts */
extern unsigned int hv_precharge_up_div;
/* hv_precharge_down_div: control_isr: divider of the falling precharge duty, as hv_precharge_up_div */
extern unsigned int hv_precharge_down_div;
extern unsigned int bus_low_cnt;             /* 48000 passes restart the converters */
extern unsigned int pv2_idle_cnt;            /* 1200 passes set pv2_boost_idle */
extern unsigned int discharge_v_div;         /* voltage loop every 15 passes */
extern unsigned int inv_i_high_cnt;          /* two readings above 42 A restart the converters */
extern unsigned int duty_sat_cnt;            /* 25 saturated passes restart the converters */
extern unsigned int pwm4_low_on;             /* low switch released */
extern unsigned int pwm3_low_on;             /* low switch released */
extern unsigned long discharge_ramp_div;     /* 100 passes a step */
extern long pi_acc;                          /* work value of the control loops */
extern unsigned long charge_ramp_div;        /* 300 passes a step */
extern const int sine_tbl[384];              /* 384 steps, 16384 is 1 */
extern const unsigned int bus_scale_tbl[76]; /* for 360.0 to 600.0 V */
extern const unsigned int grid_ff_low_tbl[51]; /* below 230.0 V */
extern const unsigned int grid_ff_high_tbl[51]; /* above 230.0 V */

interrupt void grid_period_isr(void);
interrupt void ecap2_isr(void);
interrupt void epwm3_isr(void);
interrupt void control_isr(void);
void ups_transfer(void);
void short_delay(void);
interrupt void tz_trip_isr(void);
interrupt void timer2_isr(void);
interrupt void scia_rx_isr(void);
interrupt void scia_tx_isr(void);
interrupt void scib_rx_isr(void);
interrupt void scib_tx_isr(void);

#endif
