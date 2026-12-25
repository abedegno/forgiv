// cflags: -Ooff
#include "app.h"

/* The self test: a test current through GPIO52 must change the reading by 20 to 150 mA; the second
   failure sets failed, and nothing clears that. */
void rcmu_selftest(struct rcmu_selftest_t *t)
{
    float *src;
    src = t->src;
    if (t->en == 1) {
        if (t->arm == 1) {
            if (t->done == 0) {
                t->passed = 0;
                if (t->step > 250) {
                    t->step = 0;
                } else {
                    t->step++;
                }
                if (t->step < 251) {
                    if (t->step < 15) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        t->n = 0;
                        t->sum1 = 0.0f;
                        t->sum0 = 0.0f;
                        t->open_avg = 0.0f;
                        t->avg0 = 0.0f;
                        t->avg1 = 0.0f;
                    } else if (t->step > 15 && t->step < 35) {
                        t->sum1 += src[1];
                        t->n++;
                    } else if (t->step == 36) {
                        if (t->n != 0) {
                            t->open_avg = t->sum1 / (float)t->n;
                            t->sum1 = 0.0f;
                            t->n = 0;
                        }
                    } else if (t->step == 40) {
                        GpioDataRegs.GPBSET.bit.GPIO52 = 1;
                        t->n = 0;
                        t->sum1 = 0.0f;
                        t->sum0 = 0.0f;
                        t->err = 0;
                    } else if (t->step > 45 && t->step < 90) {
                        if (fabsf(src[1] - t->open_avg) > 0.15f || fabsf(src[1] - t->open_avg) < 0.02f) {
                            if (t->err < 5) {
                                t->err++;
                            } else {
                                t->step = 0;
                                t->retries++;
                                if (t->retries >= 2) {
                                    t->fail_value = src[1];
                                    t->failed = 1;
                                }
                            }
                        } else {
                            t->err = 0;
                        }
                    } else if (t->step == 115) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        t->n = 0;
                        t->sum0 = 0.0f;
                        t->sum1 = 0.0f;
                    } else if (t->step > 150 && t->step < 250) {
                        t->sum0 += src[0];
                        t->sum1 += src[1];
                        t->n++;
                    } else if (t->step == 250) {
                        if (t->n != 0) {
                            t->avg0 = t->sum0 / (float)t->n;
                            t->avg1 = t->sum1 / (float)t->n;
                        }
                        t->n = 0;
                        t->sum0 = 0.0f;
                        t->sum1 = 0.0f;
                        t->err = 0;
                        t->done = 1;
                    }
                }
            } else {
                GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                t->err = 0;
                if (t->step < 250) {
                    t->step = 0;
                } else {
                    t->passed = 1;
                }
            }
        } else {
            GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
            t->passed = 0;
            t->step = 0;
        }
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
        t->passed = 0;
        t->step = 0;
        t->done = 0;
    }
}
