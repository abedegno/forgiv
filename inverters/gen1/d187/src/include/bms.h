/* bms.h: the battery link */
#ifndef BMS_H
#define BMS_H

#include "F2806x_Device.h"
#include "util.h"

struct bms_data_t {
    unsigned int x00[2];
    unsigned int charge_voltage_copy;
    unsigned int x03;
    int chg_current_cap;
    int dis_current_cap;
    int chg_current_limit;
    int dis_current_limit;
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
    unsigned int count_hi;
    unsigned int count_lo;
    unsigned int x02[14];
    unsigned int pending;
}; /* 0xD44E, 17 words */
extern struct bms_request_t bms_request;

extern unsigned int bms_fc4_buf[];
extern unsigned int bms_req_addr;
extern unsigned int bms_req_function;
extern unsigned int bms_req_reg_hi;
extern unsigned int bms_req_reg_lo;
extern unsigned int bms_fc4_ready;
extern unsigned int bms_present;
extern union bits16_u batt_warning;
extern unsigned int bms_hr2_request;
extern unsigned int bms_hr3_request;
extern unsigned int batt_cal_stage;
extern unsigned int bms_alarm;
extern unsigned int batt_cal_request;
extern unsigned int low_batt_wake;
extern unsigned int bms_wake_on;
extern unsigned int bms_wake_count;
extern unsigned int bms_wake_off;
extern unsigned int bms_hr2_count;
extern unsigned int bms_wake_off_count;
extern unsigned int bms_hr3_count;
extern unsigned int bms_hr4_request;
extern unsigned int batt_cal_request_prev;
extern union bits16_u bms_hr15;
extern unsigned int bms_crc;
extern unsigned int bms_lost_count;
extern unsigned int bms_poll_div;
extern unsigned int bms_poll_count;
extern unsigned int bms_poll_start;
extern unsigned int bms_rx_len;
extern unsigned int bms_fc4_count;
extern unsigned int bms_rx_expect;
extern unsigned int bms_reply_count;
extern unsigned int bms_hr17;
extern unsigned int bms_alarm_masked;
extern unsigned int bms_hr18;
extern unsigned int bms_rx_buf[100];

/* bms_link.c */
void bms_parse_hr(void * a3, unsigned int a2, unsigned int a1);
void bms_fc4_reply(void);
void task6_bms_link(void);
void bms_lost(void);
void batt_warning_update(void);

#endif
