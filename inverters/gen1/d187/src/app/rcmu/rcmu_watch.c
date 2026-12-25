// cflags: -Ooff
#include "app.h"

/* 3EF9F4 */
void rcmu_watch(struct rcmu_watch_t *a1)
{
    float *loc14;
    float loc12;
    float loc10;
    float loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc14 = a1->src;
    loc12 = 0.0f;
    loc10 = 0.0f;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (a1->en == 1 && a1->arm == 1) {
        a1->filt0 = loc14[0] * 0.01f + a1->filt0 * 0.99f;
        a1->filt1 = loc14[1] * 0.01f + a1->filt1 * 0.99f;
        a1->settle++;
        if (a1->settle >= 1100) {
            a1->settle = 1100;
            loc0 = fabsf(loc14[1]);
            if (loc14[0] > a1->limit || fabsf(loc14[1]) > a1->limit) {
                a1->over_count++;
                if (a1->over_count > 10) {
                    a1->over_count = 0;
                    a1->jump30_count = 0;
                    a1->jump60_count = 0;
                    a1->clear_count = 0;
                    a1->trip.all = 1;
                    if (loc0 < 0.07f) {
                        a1->trip_value = loc14[0];
                    } else {
                        a1->trip_value = loc0;
                    }
                }
            } else {
                a1->over_count = 0;
            }
            if (a1->jump_check_on == 1) {
                loc8 = fabsf(loc14[2] - a1->filt1);
                loc2 = fabsf(loc14[0] - a1->filt0);
                if (loc8 > 0.135f || loc2 > 0.135f) {
                    a1->over_count = 0;
                    a1->jump30_count = 0;
                    a1->jump60_count = 0;
                    a1->clear_count = 0;
                    a1->trip.all = 1;
                    a1->trip_value = loc0;
                }
                if (fabsf(loc14[1] - a1->base1) > 0.0061f || fabsf(loc14[0] - a1->base1) > 0.0061f) {
                    loc10 = fabsf(loc14[1] - a1->prev1);
                    loc4 = fabsf(loc14[0] - a1->prev0);
                } else {
                    loc10 = 0.0f;
                    loc4 = 0.0f;
                }
                a1->prev1 = a1->last1;
                a1->last1 = loc14[1];
                a1->prev0 = a1->last0;
                a1->last0 = loc14[0];
                loc12 = fabsf(loc14[1] - a1->filt1);
                loc6 = fabsf(loc14[0] - a1->filt0);
                if (a1->jump60_count == 0) {
                    if (loc10 >= 0.03f || loc4 >= 0.03f) {
                        a1->jump60_count++;
                    }
                } else {
                    if (loc12 > 0.054f || loc6 > 0.054f) {
                        a1->jump60_count++;
                    } else {
                        a1->jump60_count = 0;
                    }
                    if (a1->jump60_count >= 3) {
                        a1->over_count = 0;
                        a1->jump30_count = 0;
                        a1->jump60_count = 0;
                        a1->clear_count = 0;
                        a1->trip.all = 1;
                        a1->trip_value = loc0;
                    }
                }
                if (a1->jump30_count == 0) {
                    if (loc10 >= 0.03f || loc4 >= 0.03f) {
                        a1->jump30_count++;
                    }
                } else {
                    if (loc12 > 0.027f || loc6 > 0.027f) {
                        a1->jump30_count++;
                    } else {
                        a1->jump30_count = 0;
                    }
                    if (a1->jump30_count >= 10) {
                        a1->over_count = 0;
                        a1->jump30_count = 0;
                        a1->jump60_count = 0;
                        a1->clear_count = 0;
                        a1->trip.all = 1;
                        a1->trip_value = loc0;
                    }
                }
            }
            if (a1->trip.all == 1 || a1->fast_trip.all == 1) {
                if (a1->over_count == 0 && a1->jump60_count == 0 && a1->jump30_count == 0 && loc14[0] < 0.01677f + a1->base0 && loc14[1] < 0.01677f + a1->base1) {
                    if (a1->clear_count < 250) {
                        a1->clear_count++;
                    } else {
                        a1->clear_count = 0;
                        a1->trip.all = 0;
                        a1->fast_trip.all = 0;
                    }
                } else {
                    a1->clear_count = 0;
                }
            } else {
                a1->clear_count = 0;
            }
        } else {
            a1->over_count = 0;
            a1->jump30_count = 0;
            a1->jump60_count = 0;
            a1->clear_count = 0;
        }
    } else {
        a1->over_count = 0;
        a1->jump30_count = 0;
        a1->jump60_count = 0;
        a1->clear_count = 0;
        a1->settle = 0;
        a1->trip.all = 0;
        a1->fast_trip.all = 0;
    }
}
