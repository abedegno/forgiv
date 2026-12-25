// cflags: -Ooff
#include "app.h"

/* 3EF85D */
void rcmu_selftest(struct rcmu_selftest_t *a1)
{
    float *loc0;
    loc0 = a1->src;
    if (a1->en == 1) {
        if (a1->arm == 1) {
            if (a1->done == 0) {
                a1->passed = 0;
                if (a1->step > 250) {
                    a1->step = 0;
                } else {
                    a1->step++;
                }
                if (a1->step < 251) {
                    if (a1->step < 15) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        a1->n = 0;
                        a1->sum1 = 0.0f;
                        a1->sum0 = 0.0f;
                        a1->open_avg = 0.0f;
                        a1->avg0 = 0.0f;
                        a1->avg1 = 0.0f;
                    } else if (a1->step > 15 && a1->step < 35) {
                        a1->sum1 += loc0[1];
                        a1->n++;
                    } else if (a1->step == 36) {
                        if (a1->n != 0) {
                            a1->open_avg = a1->sum1 / (float)a1->n;
                            a1->sum1 = 0.0f;
                            a1->n = 0;
                        }
                    } else if (a1->step == 40) {
                        GpioDataRegs.GPBSET.bit.GPIO52 = 1;
                        a1->n = 0;
                        a1->sum1 = 0.0f;
                        a1->sum0 = 0.0f;
                        a1->err = 0;
                    } else if (a1->step > 45 && a1->step < 90) {
                        if (fabsf(loc0[1] - a1->open_avg) > 0.15f || fabsf(loc0[1] - a1->open_avg) < 0.02f) {
                            if (a1->err < 5) {
                                a1->err++;
                            } else {
                                a1->step = 0;
                                a1->retries++;
                                if (a1->retries >= 2) {
                                    a1->fail_value = loc0[1];
                                    a1->failed = 1;
                                }
                            }
                        } else {
                            a1->err = 0;
                        }
                    } else if (a1->step == 115) {
                        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                        a1->n = 0;
                        a1->sum0 = 0.0f;
                        a1->sum1 = 0.0f;
                    } else if (a1->step > 150 && a1->step < 250) {
                        a1->sum0 += loc0[0];
                        a1->sum1 += loc0[1];
                        a1->n++;
                    } else if (a1->step == 250) {
                        if (a1->n != 0) {
                            a1->avg0 = a1->sum0 / (float)a1->n;
                            a1->avg1 = a1->sum1 / (float)a1->n;
                        }
                        a1->n = 0;
                        a1->sum0 = 0.0f;
                        a1->sum1 = 0.0f;
                        a1->err = 0;
                        a1->done = 1;
                    }
                }
            } else {
                GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
                a1->err = 0;
                if (a1->step < 250) {
                    a1->step = 0;
                } else {
                    a1->passed = 1;
                }
            }
        } else {
            GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
            a1->passed = 0;
            a1->step = 0;
        }
    } else {
        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
        a1->passed = 0;
        a1->step = 0;
        a1->done = 0;
    }
}
