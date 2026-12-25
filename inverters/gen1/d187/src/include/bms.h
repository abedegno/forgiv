/* bms.h: the battery link */
#ifndef BMS_H
#define BMS_H

#include "F2806x_Device.h"
#include "util.h"

struct bms_data_t {
    unsigned int x00[2];
    unsigned int x02;
    unsigned int x03;
    int x04;
    int x05;
    int x06;
    int x07;
    unsigned int x08;
    unsigned int bms_charge_limit_copy;
    unsigned int max_charge_current_copy;
    unsigned int start_permit;
    unsigned int soft_start_enable;
    union bits16_u alarm_flags;
    union bits16_u hr19_status;
    union bits16_u status2;
    unsigned int charge_voltage;
    unsigned int bms_charge_limit;
    unsigned int bms_discharge_limit;
    unsigned int soc;
    unsigned int x14;
    unsigned int pack_voltage;
    int pack_current;
    unsigned int pack_temp_x10;
    unsigned int x18;
    unsigned int limit_scale;
    unsigned int x1A[2];
    float chg_plim_temp;
    float dis_plim_temp;
    float chg_plim_current;
    float dis_plim_current;
    float chg_plim_bus;
    float dis_plim_bus;
    float chg_plim_soc;
    float dis_plim_soc;
}; /* 0xD340, 44 words */
extern struct bms_data_t bms;

struct bms_request_t {
    unsigned int x00;
    unsigned int x01;
    unsigned int x02[14];
    unsigned int pending;
}; /* 0xD44E, 17 words */
extern struct bms_request_t bms_request;

extern unsigned int var_D382[];
extern unsigned int var_D44A;
extern unsigned int var_D44B;
extern unsigned int var_D44C;
extern unsigned int var_D44D;
extern unsigned int var_D45F;
extern unsigned int var_D742;
extern union bits16_u var_D743;
extern unsigned int var_D744;
extern unsigned int var_D745;
extern unsigned int var_D747;
extern unsigned int var_D748;
extern unsigned int var_D749;
extern unsigned int var_D74A;
extern unsigned int var_D74B;
extern unsigned int var_D74C;
extern unsigned int var_D74D;
extern unsigned int var_D74E;
extern unsigned int var_D74F;
extern unsigned int var_D750;
extern unsigned int var_D751;
extern unsigned int var_D752;
extern union bits16_u var_D753;
extern unsigned int var_D754;
extern unsigned int var_D755;
extern unsigned int var_D756;
extern unsigned int var_D757;
extern unsigned int var_D758;
extern unsigned int var_D759;
extern unsigned int var_D75A;
extern unsigned int var_D75B;
extern unsigned int var_D75C;
extern unsigned int var_D75E;
extern unsigned int var_D75F;
extern unsigned int var_D760;
extern unsigned int var_D780[100];

/* bms_link.c */
void bms_parse_hr(void * a3, unsigned int a2, unsigned int a1);
void bms_fc4_reply(void);
void task6_bms_link(void);
void bms_lost(void);
void batt_warning_update(void);

#endif
