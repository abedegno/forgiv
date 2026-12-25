// cflags: -Ooff
#include <string.h>
#include "app.h"

/* 3EF735 */
void rcmu_init(void)
{
    memset(&rcmu, 0, sizeof(rcmu));
    rcmu.c.limit = 0.86f;
    rcmu.a.src = &ac.i2_k;
    rcmu.b.src = &ac.i2_k;
    rcmu.c.src = &ac.i2_k;
}

/* 3EF747 */
void rcmu_step(void)
{
    rcmu_zero_step();
    rcmu_selftest_step();
    rcmu_watch_step();
}

/* 3EF74E */
void rcmu_zero_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.a.en = 0;
    } else {
        rcmu.a.en = 1;
    }
    if (var_CDC3 < 500) {
        rcmu.a.arm = 0;
    } else {
        rcmu.a.arm = 1;
    }
    rcmu.a.src = &ac.i2_k;
    rcmu_zero_cal(&rcmu.a);
    if (rcmu.a.done == 1) {
        ac.x52 = rcmu.a.out;
    } else {
        ac.x52 = 0.0f;
    }
}

/* 3EF781 */
void rcmu_selftest_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.b.en = 0;
    } else {
        rcmu.b.en = 1;
    }
    if (var_CDC3 < 500) {
        rcmu.b.arm = 0;
    } else {
        rcmu.b.arm = rcmu.a.done;
    }
    rcmu.b.src = &ac.i2_k;
    if (!(fault_words.fault_stop2.all & 0x4)) {
        rcmu_selftest(&rcmu.b);
    }
    var_D601.bit.b7 = rcmu.b.passed;
}

/* 3EF7B6 */
void rcmu_watch_step(void)
{
    if (dsp_settings.rcmu_enable == 0 || rcmu.b.failed == 1) {
        rcmu.c.en = 0;
    } else {
        rcmu.c.en = 1;
    }
    if (var_CDC3 < 500) {
        rcmu.c.arm = 0;
    } else if (var_CF90 == 5 || var_CF90 == 6) {
        rcmu.c.arm = rcmu.b.passed;
    }
    rcmu.c.jump_check_on = dsp_settings.rcmu_step_check_off != 0 == 0;
    rcmu.c.src = &ac.i2_k;
    rcmu.c.limit = 0.3f;
    rcmu.c.base0 = rcmu.b.avg0;
    rcmu.c.base1 = rcmu.b.avg1;
    rcmu_watch(&rcmu.c);
}

/* 3EF7F9 */
void rcmu_zero_cal(struct rcmu_zero_t *a1)
{
    float *loc0;
    loc0 = a1->src;
    if (a1->en == 1) {
        if (a1->arm == 1 && a1->done == 0) {
            a1->cnt++;
            if (a1->cnt > 5) {
                a1->sum += loc0[1];
                if (a1->cnt >= 13) {
                    a1->out = a1->sum * 0.125f;
                    if (fabsf(a1->out) > 0.06f) {
                        a1->out = 0.0f;
                    }
                    a1->cnt = 0;
                    a1->done = 1;
                    a1->sum = 0.0f;
                }
            }
        } else {
            a1->cnt = 0;
            a1->sum = 0.0f;
        }
    } else {
        a1->cnt = 0;
        a1->sum = 0.0f;
        a1->done = 0;
        a1->out = 0.0f;
    }
}
