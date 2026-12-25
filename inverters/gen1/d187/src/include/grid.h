/* grid.h: the grid code functions */
#ifndef GRID_H
#define GRID_H

#include "F2806x_Device.h"
#include "util.h"

struct rocof_det_t {
    float x;
    float n;
    unsigned int en;
    unsigned int thr;
    unsigned int flag;
    unsigned int pad;
    float sum;
}; /* 0xCE70, 10 words */
extern struct rocof_det_t rocof_det;

struct fast_trip_t {
    float v_low;
    float v_high;
    unsigned int hold;
}; /* 0xCE6A, 5 words */
extern struct fast_trip_t fast_trip;

struct autotest_t {
    unsigned int x00;
    unsigned int x01;
    unsigned int x02;
    unsigned int x03;
    unsigned int x04;
    unsigned int x05;
    unsigned int x06;
    unsigned int x07;
    unsigned int x08;
    unsigned int x09;
    unsigned int x0A;
    unsigned int x0B;
}; /* 0xCE80, 12 words */
extern struct autotest_t autotest;

struct freq_resp_t {
    unsigned int x00;
    unsigned int x01;
    unsigned int x02[4];
    unsigned int x06;
    unsigned int x07;
    float x08;
    unsigned int x0A;
    unsigned int x0B;
    unsigned int x0C[4];
    unsigned int x10;
    unsigned int x11;
    float x12;
    unsigned int x14;
    unsigned int x15;
    float x16;
}; /* 0xCE8C, 24 words */
extern struct freq_resp_t freq_resp;

struct q_ref_t {
    float q_setpoint;
    float q_cap_comp;
}; /* 0xD1C0, 4 words */
extern struct q_ref_t q_ref;

struct ofr_it_t {
    unsigned int delay_run;
    unsigned int x01;
    unsigned int delay_done;
}; /* 0xD1C9, 3 words */
extern struct ofr_it_t ofr_it;

extern unsigned int var_CDC0;
extern unsigned int var_CDC1;
extern unsigned int var_CDC2;
extern unsigned int var_CDC3;
extern unsigned int var_CDC4;
extern unsigned int var_CDC5;
extern unsigned int var_CDC6;
extern unsigned int var_CDC7;
extern unsigned int var_CDC8;
extern unsigned int var_CDC9;
extern unsigned int var_CDCA;
extern unsigned int var_CDCB;
extern unsigned int var_CDCC;
extern unsigned int var_CDCD;
extern unsigned int var_CDCE;
extern unsigned int var_CDD0;
extern unsigned int var_CDD1;
extern unsigned int var_CDD2;
extern unsigned int var_CDD3;
extern unsigned int var_CDD4;
extern unsigned int var_CDD5;
extern unsigned int var_CDD6;
extern unsigned int var_CDD7;
extern unsigned int var_CDD8;
extern unsigned int var_CDD9;
extern unsigned int var_CDDA;
extern unsigned int var_CDDB;
extern unsigned int var_CDDC;
extern unsigned int var_CDDD;
extern unsigned int var_CDDE;
extern unsigned int var_CDDF;
extern unsigned int var_CDE0;
extern unsigned int var_CDE1;
extern unsigned int var_CDE2;
extern unsigned int var_CDE3;
extern unsigned int var_CDE4;
extern unsigned int var_CDE5;
extern unsigned int var_CDE6;
extern unsigned int var_CDE7;
extern unsigned int var_CDE8;
extern unsigned int var_CDE9;
extern unsigned int var_CDEA;
extern unsigned int var_CDEB;
extern unsigned int var_CDEC;
extern unsigned int var_CDED;
extern unsigned int var_CDEE;
extern unsigned int var_CDEF;
extern unsigned int var_CDF0;
extern unsigned int var_CDF1;
extern unsigned int var_CDF2;
extern unsigned int var_CDF3;
extern unsigned int var_CDF4;
extern unsigned int var_CDF5;
extern unsigned int var_CDF6;
extern unsigned int var_CDF7;
extern unsigned int var_CDF8;
extern unsigned int var_CDF9;
extern unsigned int var_CDFA;
extern unsigned int var_CDFB;
extern unsigned int var_CDFC;
extern unsigned int var_CDFD;
extern unsigned int var_CDFE;
extern unsigned int var_CDFF;
extern unsigned int var_CE00;
extern unsigned int var_CE01;
extern unsigned int var_CE02;
extern float var_CE04;
extern float var_CE06;
extern float var_CE08;
extern float var_CE0A;
extern float var_CE0C;
extern float var_CE0E;
extern float var_CE10;
extern float var_CE12;
extern float var_CE14;
extern float var_CE16;
extern float var_CE18;
extern float var_CE1A;
extern float var_CE1C;
extern float var_CE1E;
extern float var_CE20;
extern float var_CE22;
extern float var_CE24;
extern float var_CE26;
extern float var_CE28;
extern float var_CE2A;
extern float var_CE2C;
extern float var_CE2E;
extern float var_CE30;
extern float var_CE32;
extern float var_CE34;
extern float var_CE36;
extern unsigned long var_CE38;
extern float var_CE3A;
extern float var_CE3C;
extern float var_CE3E;
extern float var_CE40;
extern float var_CE42;
extern float var_CE44;
extern float var_CE46;
extern float var_CE48;
extern float var_CE4A;
extern float var_CE4C;
extern float var_CE4E;
extern float var_CE50;
extern float var_CE52;
extern float var_CE54;
extern float var_CE56;
extern float var_CE58;
extern float var_CE5A;
extern float var_CE5C;
extern float var_CE5E;
extern float var_CE60;
extern float var_CE62;
extern float var_CE64;
extern float var_CE66;
extern float var_CE68;
extern unsigned int var_CEC0[];
extern float var_D1C4;
extern float var_D1C6;
extern unsigned int var_D1C8;

/* grid_support.c */
void app_entry(void);
void task4(void);
void ctl_timers_tick(void);
float active_power_rate_limit(void);
float p_limit_by_q(void);
float ofr_power_limit(void);
void freq_response_it(float a1);
void freq_resp_reset(void);
float dc_side_power_limit(void);
float temp_derate_limit(void);
float volt_watt_limit_old(void);
float volt_watt_limit(void);
float export_power_limit(void);
float grid_import_current_limit(void);
float soft_start_ramp(void);
void power_limits_update(void);
void reactive_power_update(void);
float q_fixed_pf(void);
float q_cosphi_p(void);
float pf_curve_interp(float a4, float a3, float a2, float a1, float sa10);
float q_pf_curve(void);
float q_fixed_percent(void);
float q_of_u_fixed(float a1);
void autotest_ramp(void);
void autotest_run(void);
void grid_v_10min_update(void);
void dci_control(void);
void rocof_detect(struct rocof_det_t *p);
void grid_freq_protect(void);
void grid_volt_trip_std(void);
void grid_volt_protect(void);
void grid_v_fast_trip(void);
float q_of_u_lockin(float a1);
float q_of_u_curve(float a1);

#endif
