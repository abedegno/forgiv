// cflags: -Ooff
#include "app.h"

/* The off-grid voltage controller's gains and limits, and its buffer cleared. */
void eps_vctl_init(void)
{
    unsigned int i;
    eps_vctl_blk.pi_v.e = 0.0f;
    eps_vctl_blk.pi_v.u = 0.0f;
    eps_vctl_blk.pi_v.i = 0.0f;
    eps_vctl_blk.pi_v.e1 = 0.0f;
    eps_vctl_blk.pi_i.u = 0.0f;
    eps_vctl_blk.pi_i.i = 0.0f;
    eps_vctl_blk.pi_i.e1 = 0.0f;
    eps_vctl_blk.duty = 0.0f;
    eps_vctl_blk.v_peak = 0.0f;
    eps_vctl_blk.i_ref = 0.0f;
    eps_vctl_blk.mod_gain = 0.0f;
    eps_vctl_blk.theta = 0.0f;
    eps_vctl_blk.res.b = 0.78f;
    eps_vctl_blk.res.gain = 0.16f;
    eps_vctl_blk.res.a = 0.5f;
    eps_vctl_blk.res.max = 30.0f;
    eps_vctl_blk.res.min = -30.0f;
    eps_vctl_blk.pi_v.kp = 0.4f;
    eps_vctl_blk.pi_v.ki = 0.0f;
    eps_vctl_blk.pi_v.kd = 0.0f;
    eps_vctl_blk.pi_i.kp = 1.9f;
    eps_vctl_blk.pi_i.ki = 0.0f;
    eps_vctl_blk.pi_i.kd = 0.0f;
    eps_vctl_blk.pi_v.umax = 370.0f;
    eps_vctl_blk.pi_v.umin = -370.0f;
    eps_vctl_blk.i_limit = 370.0f;
    eps_vctl_blk.pi_i.umax = 700.0f;
    eps_vctl_blk.pi_i.umin = -700.0f;
    eps_vctl_blk.ramp_done = 0;
    if (6000.0f == rating_params.grid_f_nominal) {
        eps_vctl_blk.len = 320;
    } else {
        eps_vctl_blk.len = 384;
    }
    eps_vctl_blk.n = 0;
    for (i = 0; i < 500; i++) {
        eps_vctl_blk.res.buf[i] = 0.0f;
    }
}
