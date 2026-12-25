// cflags: -Ooff
#include <string.h>
#include "app.h"

/* Clears the RCMU state. */
void rcmu_init(void)
{
    memset(&rcmu, 0, sizeof(rcmu));
    rcmu.c.limit = 0.86f;
    rcmu.a.src = &ac.i2_k;
    rcmu.b.src = &ac.i2_k;
    rcmu.c.src = &ac.i2_k;
}

/* One RCMU pass: zero, self test, watch. */
void rcmu_step(void)
{
    rcmu_zero_step();
    rcmu_selftest_step();
    rcmu_watch_step();
}

/* The zero offset of the residual current sensor (ac.x52), after 500 passes. */
void rcmu_zero_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.a.en = 0;
    } else {
        rcmu.a.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.a.arm = 0;
    } else {
        rcmu.a.arm = 1;
    }
    rcmu.a.src = &ac.i2_k;
    rcmu_zero_cal(&rcmu.a);
    if (rcmu.a.done == 1) {
        ac.rcmu_zero = rcmu.a.out;
    } else {
        ac.rcmu_zero = 0.0f;
    }
}

/* Runs the sensor's self test; not while the ARM link is lost. */
void rcmu_selftest_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.b.en = 0;
    } else {
        rcmu.b.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.b.arm = 0;
    } else {
        rcmu.b.arm = rcmu.a.done;
    }
    rcmu.b.src = &ac.i2_k;
    if (!(fault_words.fault_stop2.all & FS2_ARM_LINK_LOST_M)) {
        rcmu_selftest(&rcmu.b);
    }
    run_status.bit.rcmu_ok = rcmu.b.passed;
}

/* Watches the residual current on grid, once the self test has passed; the limit is 0.3 A. */
void rcmu_watch_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.c.en = 0;
    } else {
        rcmu.c.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.c.arm = 0;
    } else if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        rcmu.c.arm = rcmu.b.passed;
    }
    rcmu.c.jump_check_on = dsp_settings.rcmu_step_check_off != 0 == 0;
    rcmu.c.src = &ac.i2_k;
    rcmu.c.limit = 0.3f;
    rcmu.c.base0 = rcmu.b.avg0;
    rcmu.c.base1 = rcmu.b.avg1;
    rcmu_watch(&rcmu.c);
}

/* The mean of eight readings as the zero offset; over 60 mA it is thrown away. */
void rcmu_zero_cal(struct rcmu_zero_t *z)
{
    float *src;
    src = z->src;
    if (z->en == 1) {
        if (z->arm == 1 && z->done == 0) {
            z->cnt++;
            if (z->cnt > 5) {
                z->sum += src[1];
                if (z->cnt >= 13) {
                    z->out = z->sum * 0.125f;
                    if (fabsf(z->out) > 0.06f) {
                        z->out = 0.0f;
                    }
                    z->cnt = 0;
                    z->done = 1;
                    z->sum = 0.0f;
                }
            }
        } else {
            z->cnt = 0;
            z->sum = 0.0f;
        }
    } else {
        z->cnt = 0;
        z->sum = 0.0f;
        z->done = 0;
        z->out = 0.0f;
    }
}
