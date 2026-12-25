// clang-format off
/* The AC-side controllers of the bridge, run from RAM by the control interrupt: the grid current
   controller (grid_ictl), the off-grid voltage controller (eps_vctl) and the repetitive filter both
   share (rep_filter_step). The callers (converter_ctrl.c) fill the blocks first; no data here. */
// clang-format on
#include "F2806x_Device.h"
#include "control.h"
#include "util.h"

/* clamp v to [min, max] through a copy of v */
#define SATURATE(v, max, min)                                                                      \
    {                                                                                              \
        float t_ = (v);                                                                            \
        (v) = (t_ > (max)) ? (max) : __fmax(t_, (min));                                            \
    }
#pragma CODE_SECTION(rep_filter_step, "ramfuncs");
/* The repetitive (resonant) filter step: y follows in with weight a, the delay ring buf holds
   b * old + y at the write index, out is the gain times the sample at the read index, limited to
   max/min. The indices are volatile (the callers set them just before the call). */
void rep_filter_step(rep_filter_t *p) {
    float *pw, *pr, *buf;
    Uint16 w, r;

    buf = p->buf;
    p->b = __fmin(p->b, 1.0f);
    p->a = __fmin(p->a, 1.0f);
    w = p->w;
    pw = &buf[w];
    r = p->r;
    pr = &buf[r];
    p->y = p->y * p->a + p->in * (1.0f - p->a);
    *pw = *pw * p->b + p->y;
    p->out = *pr * p->gain;
    SATURATE(p->out, p->max, p->min);
}

#pragma CODE_SECTION(grid_ictl, "ramfuncs");
/* The grid-tied current controller, one step.
   - Outer loop (mode 0, control slot 0): a bus voltage PI gives the active current amplitude
     amp_cmd, inside amp_min..amp_max. Mode 1 ramps the amplitude instead.
   - Active reference amp x sin, reactive reference (q_cmd + island_inj + q_corr) x cos, from the PLL.
   - Inner loop: the current error times kp_i plus the repetitive filter on the same error plus the
     voltage feed-forwards is the bridge voltage v_cmd. */
void grid_ictl(grid_ictl_t *p) {
    if (p->mode == 0) {
        if (p->slot == 0) {
            p->pi_bus.e = p->bus_v_ref - p->bus_v;
            {
                float t_ = p->pi_bus.e;
                p->pi_bus.e = (t_ >= 200.0f) ? 200.0f : __fmax(t_, -200.0f);
            }
            p->amp_cmd = -pi_step(&p->pi_bus);
            {
                float t_ = p->amp_cmd;
                p->amp_cmd = (t_ >= p->amp_max) ? p->amp_max : __fmax(t_, p->amp_min);
            }
        }
        p->i_ref_p = p->amp_cmd * p->sin_ref;
    } else {
        if (p->n == 0) {
            if (p->amp_ramp < p->amp_max)
                p->amp_ramp += 3.0f;
            else
                p->amp_ramp = p->amp_max;
        }
        p->i_ref_p = p->amp_ramp * p->sin_ref;
    }
    p->i_ref_q = (p->q_cmd + p->island_inj + p->q_corr) * p->cos_ref;
    p->i_ref = p->i_ref_p + p->i_ref_q;
    p->i_err = p->i_ref - p->i_meas;
    p->res.in = p->i_err;
    if (p->n > 499)
        p->n = 0;
    p->res.r = p->n;
    p->res.w = p->n + p->len - p->rep_lead;
    if (p->res.w >= p->len)
        p->res.w -= p->len;
    rep_filter_step(&p->res);
    p->v_cmd = p->i_err * p->kp_i + p->v_ff + p->v_ff2 + p->res.out;
}

#pragma CODE_SECTION(eps_vctl, "ramfuncs");
/* The off-grid (EPS) voltage controller, one step; with mode 0 the duty is 0. The amplitude v_peak
   rises to v_amp_ref (ramp_done), v_ref = v_peak sin(theta) + dc_trim. Voltage loop: pi_v plus,
   once the ramp is done, the repetitive filter, plus i_filt, limited to +-i_limit, is the current
   reference. Current loop: pi_i plus v_ff is the duty.
   match: res.r is stored through a pointer. */
void eps_vctl(eps_vctl_t *p) {
    if (p->mode == 1) {
        p->v_ref = p->v_amp_ref;
        p->v_peak += 2.5f;
        if (p->v_peak >= p->v_amp_ref) {
            p->ramp_done = 1;
            p->v_peak = p->v_amp_ref;
        }
        p->v_peak += p->amp_trim;
        p->v_ref = p->v_peak * p->sin_ref + p->dc_trim;
        p->pi_v.e = p->v_ref - p->v_meas;
        pi_step(&p->pi_v);
        if (p->ramp_done == 1) {
            p->res.in = p->pi_v.e;
            {
                Uint16 *pr = (Uint16 *)&p->res.r;
                *pr = p->n;
            }
            p->res.w = p->n + p->len - p->rep_lead;
            if (p->res.w >= p->len)
                p->res.w -= p->len;
            rep_filter_step(&p->res);
        } else {
            p->res.out = 0;
        }
        p->i_ref = p->pi_v.u + p->res.out + p->i_filt;
        if (p->i_ref > p->i_limit)
            p->i_ref = p->i_limit;
        else
            p->i_ref = __fmax(p->i_ref, -p->i_limit);
        p->pi_i.e = p->i_ref - p->i_meas;
        pi_step(&p->pi_i);
        p->duty = p->pi_i.u + p->v_ff;
    } else {
        p->duty = 0;
    }
}
