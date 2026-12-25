// cflags: -Ooff
#include <string.h>
#include "app.h"

/* Clears the RCMU state. The limit of 0.86 A lasts only until rcmu_watch_step writes 0.3 A. */
void rcmu_init(void)
{
    memset(&rcmu, 0, sizeof(rcmu));
    rcmu.watch.limit = 0.86f;
    rcmu.zero.src = &ac.leak_rms_k;
    rcmu.test.src = &ac.leak_rms_k;
    rcmu.watch.src = &ac.leak_rms_k;
}

/* One RCMU pass: zero, self test, watch. */
void rcmu_step(void)
{
    rcmu_zero_step();
    rcmu_selftest_step();
    rcmu_watch_step();
}

/* The zero offset of the residual current sensor (ac.rcmu_zero, in A), after 500 passes (10 s). */
void rcmu_zero_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.test.failed == 1) {
        rcmu.zero.en = 0;
    } else {
        rcmu.zero.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.zero.arm = 0;
    } else {
        rcmu.zero.arm = 1;
    }
    rcmu.zero.src = &ac.leak_rms_k;
    rcmu_zero_cal(&rcmu.zero);
    if (rcmu.zero.done == 1) {
        ac.rcmu_zero = rcmu.zero.out;
    } else {
        ac.rcmu_zero = 0.0f;
    }
}

/* Runs the sensor's self test; not while the ARM link is lost. */
void rcmu_selftest_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.test.failed == 1) {
        rcmu.test.en = 0;
    } else {
        rcmu.test.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.test.arm = 0;
    } else {
        rcmu.test.arm = rcmu.zero.done;
    }
    rcmu.test.src = &ac.leak_rms_k;
    if (!(fault_words.fault_stop2.all & FS2_ARM_LINK_LOST_M)) {
        rcmu_selftest(&rcmu.test);
    }
    run_status.bit.rcmu_ok = rcmu.test.passed;
}

/* Watches the residual current once the self test has passed; the limit is 0.3 A. It starts in the
   grid states; elsewhere the arm flag keeps its last value. */
void rcmu_watch_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.test.failed == 1) {
        rcmu.watch.en = 0;
    } else {
        rcmu.watch.en = 1;
    }
    if (task4_pass_count < 500) {
        rcmu.watch.arm = 0;
    } else if (op_state == OP_GRID_PV || op_state == OP_GRID_BATT) {
        rcmu.watch.arm = rcmu.test.passed;
    }
    rcmu.watch.jump_check_on = dsp_settings.rcmu_step_check_off != 0 == 0;
    rcmu.watch.src = &ac.leak_rms_k;
    rcmu.watch.limit = 0.3f;
    rcmu.watch.base0 = rcmu.test.avg0;
    rcmu.watch.base1 = rcmu.test.avg1;
    rcmu_watch(&rcmu.watch);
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
