// clang-format off
/* Two small loops of the grid-tied inverter, run from RAM: the frequency-drift islanding detector
   (island_detect) and the cycle-averaged reactive current loop (q_loop_step). No data here. */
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

#pragma CODE_SECTION(island_detect, "ramfuncs");
/* Anti-islanding by frequency drift, once per grid cycle. d = 3 x the sample three cycles ago less
   the three newest samples, so d is minus the summed drift. out = gain x d (clamped) goes into the
   reactive current reference, a positive feedback that pushes the frequency further once the grid
   is gone. cnt counts cycles with |d| > thr and counts down below thr / 2; above limit flag is set. */
void island_detect(island_det_t *p) {
    float frequency_drift;

    p->hist3 = p->hist2;
    p->hist2 = p->hist1;
    p->hist1 = p->in;
    frequency_drift = p->hist3 * 3.0f - p->hist2 - p->hist1 - p->in;
    p->out = p->gain * frequency_drift;
    SATURATE(p->out, p->max, p->min);
    if (fabs(frequency_drift) > p->thr)
        p->cnt++;
    else if (fabs(frequency_drift) < p->thr * 0.5f) {
        if (p->cnt > 1)
            p->cnt--;
        else
            p->cnt = 0;
    }
    if (p->cnt > p->limit) {
        p->flag = 1;
        p->cnt = p->limit;
    } else
        p->flag = 0;
}

#pragma CODE_SECTION(q_loop_step, "ramfuncs");
/* The reactive current loop: every sample it sums half the reference and the measured current times
   the PLL cosine; once a cycle it takes the difference of the two sums as the error and steps the
   output u += kp e - ki e1, clamped. */
void q_loop_step(q_loop_t *p) {
    p->ref_sum += p->in * 0.5f;
    p->meas_sum += p->cos_in * p->i_in;
    if (p->n == 20) {
        p->e1 = p->e;
        p->e = p->ref_sum - p->meas_sum;
        p->ref_sum = 0;
        p->meas_sum = 0;
        p->u += p->e * p->kp - p->e1 * p->ki;
        SATURATE(p->u, p->max, p->min);
    }
}
