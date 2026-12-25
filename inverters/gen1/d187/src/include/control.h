/* The converter controllers' state blocks, taken by pointer (src/app/control). The layouts are
   fixed by the code of current_ctrl.c, ac_ctrl.c, pll.c, island_detect.c and pi_ctrl.c. */
#ifndef CONTROL_H
#define CONTROL_H

#include "F2806x_Device.h"
#include "util.h"

/* A PI controller's state block (18 words), run by pi_step and its kin */
#ifndef OWN_PI_BLK
typedef struct {
    float e;    /* 0x0: error input */
    float kp;   /* 0x2 */
    float ki;   /* 0x4 */
    float kd;   /* 0x6 */
    float umax; /* 0x8 */
    float umin; /* 0xA */
    float e1;   /* 0xC: previous error */
    float i;    /* 0xE: integrator */
    float u;    /* 0x10: output */
} PI_BLK;
#endif


/* the repetitive-control delay line of the grid and EPS controllers (ac_ctrl.c) */
typedef struct rep_filter_t {
    volatile Uint16 w; /* 0x00: write index */
    volatile Uint16 r; /* 0x01: read index */
    float in;          /* 0x02 */
    float max;         /* 0x04 */
    float min;         /* 0x06 */
    float a;           /* 0x08 */
    float b;           /* 0x0A */
    float gain;        /* 0x0C */
    float y;           /* 0x0E */
    float out;         /* 0x10 */
    float buf[500];    /* 0x12 */
} rep_filter_t;

/* the grid-tied current controller (bus voltage PI outer loop), ac_ctrl.c's grid_ictl.
 * v_cmd is the bridge voltage; n and len are the PLL's sample index and cycle length */
typedef struct grid_ictl_t {
    float v_ff, i_meas, i_ref_p, i_ref_q, q_cmd, bus_v, bus_v_ref, mod_gain;
    float amp_ramp, amp_max, amp_min, sin_ref, cos_ref, kp_i;
    Uint16 mode; /* 0x1C */
    Uint16 rep_lead;
    Uint16 n;   /* 0x1E */
    Uint16 len; /* 0x1F */
    float i_ref, i_err, v_cmd, island_inj, q_corr, v_ff2, amp_cmd;
    PI_BLK pi_bus;    /* 0x2E */
    rep_filter_t res; /* 0x40 */
    Uint16 slot;      /* 0x43A */
} grid_ictl_t;

/* the off-grid (EPS) voltage controller (ac_ctrl.c's eps_vctl): a voltage loop with a
 * repetitive filter makes the current reference, a current loop makes the duty */
typedef struct eps_vctl_t {
    float v_amp_ref, v_meas, i_meas, v_ff, i_filt, sin_ref, i_limit;
    Uint16 mode; /* 0x0E */
    Uint16 rep_lead;
    float v_peak, v_ref;
    Uint16 ramp_done; /* 0x14 */
    Uint16 pad;
    rep_filter_t res; /* 0x16 */
    PI_BLK pi_v;      /* 0x410 */
    PI_BLK pi_i;      /* 0x422 */
    float dc_trim, amp_trim, i_ref, mod_gain, duty, theta;
    Uint16 len;        /* 0x440 */
    volatile Uint16 n; /* 0x441 */
} eps_vctl_t;          /* name: was ICTL; it is the off-grid (EPS) voltage controller */

/* the island detector's state (island_detect.c): in is the new sample, hist1..3 the last three cycles' values */
typedef struct island_det_t {
    float in;     /* 0x00 */
    float max;    /* 0x02 */
    float min;    /* 0x04 */
    float thr;    /* 0x06 */
    float gain;   /* 0x08 */
    Uint16 limit; /* 0x0A */
    Uint16 pad;
    float hist1;         /* 0x0C */
    float hist2;         /* 0x0E */
    float hist3;         /* 0x10 */
    float out;           /* 0x12 */
    volatile Uint16 cnt; /* 0x14 */
    Uint16 flag;         /* 0x15 */
} island_det_t;

/* the cycle-averaged reactive current loop (island_detect.c's q_loop_step): the sums run
   every sample, the PI steps once per grid cycle; the fNN words are unused padding */
typedef struct q_loop_t {
    float in; /* 0x00 */
    float f02, f04;
    float i_in; /* 0x06 */
    float f08, f0A;
    float cos_in; /* 0x0C */
    float f0E, f10;
    float kp;  /* 0x12 */
    float ki;  /* 0x14 */
    float max; /* 0x16 */
    float min; /* 0x18 */
    Uint16 n;  /* 0x1A */
    Uint16 pad;
    float ref_sum; /* 0x1C */
    float f1E, f20;
    float meas_sum; /* 0x22 */
    float f24, f26;
    float e;  /* 0x28 */
    float e1; /* 0x2A */
    float f2C, f2E, f30, f32;
    float u; /* 0x34 */
} q_loop_t;

/* the grid PLL (pll.c's pll_step): phase detector filters, angle theta and its step w
   (rad per sample), the sin/cos outputs with a lead of shift degrees, the cycle's sample count n
   and length period, and the lock counters */
typedef struct pll_t {
    float in;       /* 0x00: the measured voltage */
    float k;        /* 0x02: filter gain */
    float shift;    /* 0x04: phase shift in degrees */
    float pd_filt1; /* 0x06 */
    float pd_filt2; /* 0x08 */
    float sum;      /* 0x0A */
    float last;     /* 0x0C: the sum over the last cycle */
    float theta;    /* 0x0E */
    float w;        /* 0x10 */
    float s;        /* 0x12 */
    float c;        /* 0x14 */
    Uint16 good;    /* 0x16 */
    Uint16 bad;     /* 0x17 */
    Uint16 n;       /* 0x18 */
    Uint16 period;  /* 0x19 */
    Uint16 pad;
    Uint16 wrap;   /* 0x1B */
    Uint16 locked; /* 0x1C */
    Uint16 pad2;
    PI_BLK pi; /* 0x1E */
} PLL;

/* The current controller's block (current_controller's argument): inputs,
 * mode words, and seven PI blocks. */
typedef struct {
    float batt_v; /* 0x00 */
    float bus_v;
    float hv_i;
    float bus_v_ref;
    float i_cmd;
    float i_limit;
    float i_offset;
    float batt_v_max;
    float batt_v_min;
    float i_cmd_max;
    float duty_ff;
    float chg_bound; /* 0x16 */
    float dis_bound;
    float spare;
    float bus_band;
    Uint16 mode; /* 0x1E */
    Uint16 slot;
    Uint16 bms_mode;
    Uint16 batt_full;
    float i_cmd_prev;
    float i_ref;
    float duty; /* 0x26 */
    Uint16 at_chg_bound;
    Uint16 start_ok;    /* 0x29 */
    PI_BLK pi_bus_sync; /* 0x2A */
    PI_BLK pi_bus;
    PI_BLK pi_bus_hi;
    PI_BLK pi_bus_lo;
    PI_BLK pi_v_max; /* 0x72 */
    PI_BLK pi_v_min;
    PI_BLK pi_i; /* 0x96 */
} dcdc_cc_t;

/* a running average of |in| over a quarter of a grid period (80 samples at 60 Hz, 96 at
 * 50 Hz), with a window check (avg_win_step) */
typedef struct {
    float in;    /* 0x00 */
    float max;   /* 0x02 */
    float min;   /* 0x04 */
    Uint16 mode; /* 0x06: 1 for 80 samples, else 96 */
    Uint16 pad;
    float abs_in;   /* 0x08 */
    float sum;      /* 0x0A */
    float avg;      /* 0x0C */
    float buf[100]; /* 0x0E */
    Uint16 ok;      /* 0xD6 */
} AVG_WIN;


/* current_ctrl.c, pll.c, pi_ctrl.c, pid_*.c, island_detect.c, ac_ctrl.c */
void current_controller(dcdc_cc_t *p);
void pll_step(PLL *p);
float pi_step(PI_BLK *p);
float pi_inc_step(PI_BLK *p);
void island_detect(island_det_t *p);
void q_loop_step(q_loop_t *p);
void rep_filter_step(rep_filter_t *p);
void grid_ictl(grid_ictl_t *p);
void eps_vctl(eps_vctl_t *p);

#endif
