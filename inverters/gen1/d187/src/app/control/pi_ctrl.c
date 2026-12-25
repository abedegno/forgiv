// clang-format off
/* The PI controllers on float state blocks (PI_BLK, 18 words), run from RAM: pi_step (positional),
   pi_inc_step (incremental, the PLL's), pi_reset and pi_reset_b (clear e1, i and u; no caller). */
// clang-format on
#include "F2806x_Device.h"

/* match: the PI functions see the output u as volatile (the image stores it and reads it back
 * for the saturation and the return); everywhere else PI_BLK is control.h's */
#define OWN_PI_BLK
typedef struct {
    float e;          /* 0x0: error input */
    float kp;         /* 0x2 */
    float ki;         /* 0x4 */
    float kd;         /* 0x6 */
    float umax;       /* 0x8 */
    float umin;       /* 0xA */
    float e1;         /* 0xC: previous error */
    float i;          /* 0xE: integrator */
    volatile float u; /* 0x10: output */
} PI_BLK;
#include "control.h"
#include "util.h"

/* clamp v to [min, max] through a copy of v */
#define SATURATE(v, max, min)                                                                      \
    {                                                                                              \
        float t_ = (v);                                                                            \
        (v) = (t_ > (max)) ? (max) : __fmax(t_, (min));                                            \
    }

#pragma CODE_SECTION(pi_step, "ramfuncs");
/* Positional PI: i += ki e, clamped to umin..umax; u = kp e + i, clamped to umin..umax; returns u.
 * The integrator uses the output limits, so it cannot wind up beyond them. The caller writes e
 * first; e1 is not used. match: the first clamp is an if/else: the image reads i back before
 * umax there, and umax first in the ternary */
float pi_step(PI_BLK *p) {
    p->i += p->e * p->ki;
    {
        float t_ = p->i;
        if (t_ > p->umax)
            p->i = p->umax;
        else
            p->i = __fmax(t_, p->umin);
    }
    p->u = p->e * p->kp + p->i;
    SATURATE(p->u, p->umax, p->umin);
    return p->u;
}

#pragma CODE_SECTION(pi_reset, "ramfuncs");
/* Clears e1, the integrator and the output. No caller. */
void pi_reset(PI_BLK *p) {
    p->e1 = 0;
    p->i = 0;
    p->u = 0;
}

#pragma CODE_SECTION(pi_inc_step, "ramfuncs");
/* Incremental PI: u += (kp + ki) e - kp e1, clamped to umin..umax; e1 = e; returns u. The PLL's
 * frequency loop (pll.c). */
float pi_inc_step(PI_BLK *p) {
    float e = p->e;
    float d = (p->kp + p->ki) * e - p->kp * p->e1;
    p->e1 = e;
    p->u += d;
    SATURATE(p->u, p->umax, p->umin);
    return p->u;
}

#pragma CODE_SECTION(pi_reset_b, "ramfuncs");
/* The same body as pi_reset, a second copy. No caller. */
void pi_reset_b(PI_BLK *p) {
    p->e1 = 0;
    p->i = 0;
    p->u = 0;
}
