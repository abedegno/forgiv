/* ups.h: the off-grid change-over: the grid voltage dip detector (grid/ups_detect.c) and the state
   of ups_transfer (control/converter_isr.c) */
#ifndef UPS_H
#define UPS_H

/* ups.state */
#define UPS_V_BAD  1 /* amplitude 1000 or less, or 4000 or more */
#define UPS_V_GOOD 2 /* 2500 to 3500 */

/* the off-grid change-over: state 1 the grid voltage is out of range, 2 it is right; active while
   the output moves to off-grid running */
struct ups_t {
    unsigned int enable; /* HR177 */
    int v;               /* grid voltage sample */
    unsigned int v_avg;  /* averaged amplitude */
    unsigned int state;
    unsigned int active;
    unsigned int unused;
};

extern unsigned int ups_force;               /* change over although the grid voltage looks right */
extern unsigned int ups_run_time2;           /* counted, up to 10 */
extern unsigned int ups_run_time;            /* 25 before the voltage test */
extern unsigned int ups_count;               /* number of change-overs */
extern unsigned int ups_keep_relays;         /* 1 leaves the relays alone */
extern unsigned int ups_pwm_on;              /* 1 after the bridge is back */
extern unsigned int ups_enable_copy;         /* ups_transfer copies ups.enable here; nothing reads it */
extern long ups_pass_total;                  /* passes with the bridge off, all together */
extern struct ups_t ups;                     /* struct ups_t; enable is HR177 */
extern unsigned int ups_state_last;          /* ups.state before */
extern unsigned int ups_pass_cnt;            /* 340 passes with the bridge off */
extern unsigned int ups_check_div;           /* every 20 passes */
extern int ups_v_amp;                        /* amplitude */
extern int ups_v_last;                       /* sample before */
extern unsigned int ups_active_cnt;          /* ups_v_detect: samples with ups.active set, more than 768 clear it */
extern int ups_v_q;                          /* quadrature part */
extern int ups_v_avg;                        /* averaged amplitude */
extern unsigned long ups_settle;             /* 0x17700 passes more */
extern unsigned long ups_warmup;             /* 0x1C200 passes before the detector starts */

unsigned int ups_rms32(unsigned long sum, unsigned int count);
void ups_v_detect(struct ups_t *p);

#endif
