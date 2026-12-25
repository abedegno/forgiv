/* rcmu.h: the residual current monitor */
#ifndef RCMU_H
#define RCMU_H

#include "F2806x_Device.h"
#include "util.h"

/* the zero offset: the mean of src[1] over eight runs after start-up */
struct rcmu_zero_t {
    unsigned int en;
    unsigned int arm;
    float *src;
    unsigned int cnt;
    unsigned int x05;
    float sum;
    unsigned int done;
    unsigned int x09;
    float out;
};

/* the self test, one step per call: the mean with the test relay (GPIO52) open, then closed */
struct rcmu_selftest_t {
    unsigned int en;
    unsigned int arm;
    float *src;
    unsigned int step;
    unsigned int done;
    unsigned int passed;
    unsigned int failed;
    unsigned int x08;
    unsigned int n;
    unsigned int err;
    int retries;
    float open_avg;
    float avg1;
    float avg0;
    float sum1; /* sum of src[1] */
    float sum0; /* sum of src[0] */
    float fail_value;
};

/* the watch on the readings while the inverter runs */
struct rcmu_watch_t {
    unsigned int en;
    unsigned int arm;
    unsigned int jump_check_on;
    unsigned int x03;
    float base1;
    float base0;
    float limit;
    float *src;
    float filt0;
    float filt1;
    unsigned int settle;
    unsigned int x11;
    float last1;
    float prev1;
    float last0;
    float prev0;
    unsigned int jump30_count;
    unsigned int jump60_count;
    unsigned int over_count;
    unsigned int clear_count;
    union bits16_u fast_trip;
    union bits16_u trip;
    float trip_value;
};

struct rcmu_t {
    struct rcmu_zero_t zero;
    struct rcmu_selftest_t test;
    struct rcmu_watch_t watch;
};
extern struct rcmu_t rcmu; /* 0xD980, 70 words */


/* rcmu.c */
void rcmu_init(void);
void rcmu_step(void);
void rcmu_zero_step(void);
void rcmu_selftest_step(void);
void rcmu_watch_step(void);
void rcmu_zero_cal(struct rcmu_zero_t *a1);

/* rcmu_fast_check.c */
void rcmu_fast_check(void);

/* rcmu_selftest.c */
void rcmu_selftest(struct rcmu_selftest_t *a1);

/* rcmu_watch.c */
void rcmu_watch(struct rcmu_watch_t *a1);

#endif
