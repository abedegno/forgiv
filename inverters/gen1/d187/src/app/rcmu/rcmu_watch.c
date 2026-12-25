// cflags: -Ooff
#include "app.h"

/* The residual current limit (eleven readings over it) and the sudden rise checks of 135, 54 and
   27 mA (1, 3 and 10 readings); the trip clears after 250 quiet readings. The change of src[0] is
   compared with base1, not base0; D187 has it so. */
void rcmu_watch(struct rcmu_watch_t *w)
{
    float *src;
    float d1_filt;
    float d1_prev;
    float d2_filt;
    float d0_filt;
    float d0_prev;
    float d0_abs;
    float i_abs;
    src = w->src;
    d1_filt = 0.0f;
    d1_prev = 0.0f;
    d2_filt = 0.0f;
    d0_filt = 0.0f;
    d0_prev = 0.0f;
    d0_abs = 0.0f;
    i_abs = 0.0f;
    if (w->en == 1 && w->arm == 1) {
        w->filt0 = src[0] * 0.01f + w->filt0 * 0.99f;
        w->filt1 = src[1] * 0.01f + w->filt1 * 0.99f;
        w->settle++;
        if (w->settle >= 1100) {
            w->settle = 1100;
            i_abs = fabsf(src[1]);
            if (src[0] > w->limit || fabsf(src[1]) > w->limit) {
                w->over_count++;
                if (w->over_count > 10) {
                    w->over_count = 0;
                    w->jump30_count = 0;
                    w->jump60_count = 0;
                    w->clear_count = 0;
                    w->trip.all = 1;
                    if (i_abs < 0.07f) {
                        w->trip_value = src[0];
                    } else {
                        w->trip_value = i_abs;
                    }
                }
            } else {
                w->over_count = 0;
            }
            if (w->jump_check_on == 1) {
                d2_filt = fabsf(src[2] - w->filt1);
                d0_abs = fabsf(src[0] - w->filt0);
                if (d2_filt > 0.135f || d0_abs > 0.135f) {
                    w->over_count = 0;
                    w->jump30_count = 0;
                    w->jump60_count = 0;
                    w->clear_count = 0;
                    w->trip.all = 1;
                    w->trip_value = i_abs;
                }
                if (fabsf(src[1] - w->base1) > 0.0061f || fabsf(src[0] - w->base1) > 0.0061f) {
                    d1_prev = fabsf(src[1] - w->prev1);
                    d0_prev = fabsf(src[0] - w->prev0);
                } else {
                    d1_prev = 0.0f;
                    d0_prev = 0.0f;
                }
                w->prev1 = w->last1;
                w->last1 = src[1];
                w->prev0 = w->last0;
                w->last0 = src[0];
                d1_filt = fabsf(src[1] - w->filt1);
                d0_filt = fabsf(src[0] - w->filt0);
                if (w->jump60_count == 0) {
                    if (d1_prev >= 0.03f || d0_prev >= 0.03f) {
                        w->jump60_count++;
                    }
                } else {
                    if (d1_filt > 0.054f || d0_filt > 0.054f) {
                        w->jump60_count++;
                    } else {
                        w->jump60_count = 0;
                    }
                    if (w->jump60_count >= 3) {
                        w->over_count = 0;
                        w->jump30_count = 0;
                        w->jump60_count = 0;
                        w->clear_count = 0;
                        w->trip.all = 1;
                        w->trip_value = i_abs;
                    }
                }
                if (w->jump30_count == 0) {
                    if (d1_prev >= 0.03f || d0_prev >= 0.03f) {
                        w->jump30_count++;
                    }
                } else {
                    if (d1_filt > 0.027f || d0_filt > 0.027f) {
                        w->jump30_count++;
                    } else {
                        w->jump30_count = 0;
                    }
                    if (w->jump30_count >= 10) {
                        w->over_count = 0;
                        w->jump30_count = 0;
                        w->jump60_count = 0;
                        w->clear_count = 0;
                        w->trip.all = 1;
                        w->trip_value = i_abs;
                    }
                }
            }
            if (w->trip.all == 1 || w->fast_trip.all == 1) {
                if (w->over_count == 0 && w->jump60_count == 0 && w->jump30_count == 0 && src[0] < 0.01677f + w->base0 && src[1] < 0.01677f + w->base1) {
                    if (w->clear_count < 250) {
                        w->clear_count++;
                    } else {
                        w->clear_count = 0;
                        w->trip.all = 0;
                        w->fast_trip.all = 0;
                    }
                } else {
                    w->clear_count = 0;
                }
            } else {
                w->clear_count = 0;
            }
        } else {
            w->over_count = 0;
            w->jump30_count = 0;
            w->jump60_count = 0;
            w->clear_count = 0;
        }
    } else {
        w->over_count = 0;
        w->jump30_count = 0;
        w->jump60_count = 0;
        w->clear_count = 0;
        w->settle = 0;
        w->trip.all = 0;
        w->fast_trip.all = 0;
    }
}
