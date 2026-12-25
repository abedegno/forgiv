/* bms.h: the battery link */
#ifndef BMS_H
#define BMS_H

#include "F2806x_Device.h"
#include "util.h"

/* Modbus to the BMS, from task6_bms_link; the register names from who asks for the write */
#define BMS_ADDR         1
#define MB_READ_HOLDING  3
#define MB_READ_INPUT    4
#define MB_WRITE_ONE     6
#define BMS_HR_WAKE      1 /* 1 while batt_cal_request (HR175) stands, 0 five times after it */
#define BMS_HR_UPDATE    2 /* the ARM's bms_update_pending (page 4 byte 26) */
#define BMS_HR_200       3 /* the ARM's HR200 */
#define BMS_HR_201       4 /* 1 while the ARM's HR201 request stands */

/* BMS HR20 (bms_alarm), from bms_parse_hr */
#define BMS_ALARM_FULL  0x4
#define BMS_ALARM_EMPTY 0x8
#define BMS_ALARM_SHOWN 243 /* without those two: bms_alarm_masked, which nothing reads */

/* The warning byte of the ARM frame (byte 8), copied from the fault words by
   batt_warning_update. */
union batt_warning_u {
    Uint16 all;
    struct {
        Uint16 rsvd1 : 1;
        Uint16 over_v : 1; /* b1: fault_batt.over_v */
        Uint16 under_v : 1; /* b2: fault_batt.under_v */
        Uint16 start_or_hv_ov : 1; /* b3: fault_batt.start_or_hv_ov */
        Uint16 rsvd2 : 1;
        Uint16 bms_lost : 1; /* b5: fault_batt.bms_lost */
        Uint16 rsvd3 : 1;
        Uint16 charger_ot : 1; /* b7: fault_stop1.charger_ot */
        Uint16 rsvd4 : 8;
    } bit;
    struct word_bytes byte;
};

/* Only full and empty are ever written (from BMS HR20); the others are read by soc_floor. */
union bms_alarm_u {
    Uint16 all;
    struct {
        Uint16 b0 : 1;
        Uint16 full : 1; /* b1: HR20 bit 2 */
        Uint16 empty : 1; /* b2: HR20 bit 3 */
        Uint16 b3 : 1;
        Uint16 rsvd1 : 1;
        Uint16 b5 : 1;
        Uint16 rsvd2 : 2;
        Uint16 b8 : 1;
        Uint16 rsvd3 : 3;
        Uint16 b12 : 1;
        Uint16 rsvd4 : 3;
    } bit;
    struct word_bytes byte;
};

/* BMS HR19, its status word. The names say what this firmware does with a bit. */
union bms_hr19_u {
    Uint16 all;
    struct {
        Uint16 reports_0 : 1; /* b0: bits 0 and 1 both 0: the BMS values are not used */
        Uint16 reports_1 : 1; /* b1 */
        Uint16 charge_ok_2 : 1; /* b2: while 0 the command is at least 300 W of charge */
        Uint16 rsvd1 : 1;
        Uint16 batt_fault : 1; /* b4: sets fault_batt.hr19_or_window */
        Uint16 force_discharge : 1; /* b5: at least 200 W of discharge */
        Uint16 rsvd2 : 6;
        Uint16 hold_soc_12 : 1; /* b12: bit 12 or 13: the SoC at that moment becomes the discharge floor */
        Uint16 hold_soc_13 : 1; /* b13 */
        Uint16 rsvd3 : 2;
    } bit;
    struct word_bytes byte;
};
#define HR19_CHARGE_OK_M 0x4
#define HR19_REPORTS_M 3

/* A second status word that is read but written nowhere, so every bit is 0. */
union bms_status2_u {
    Uint16 all;
    struct {
        Uint16 b0 : 1; /* counts as battery full */
        Uint16 b1 : 1;
        Uint16 rsvd1 : 1;
        Uint16 b3 : 1;
        Uint16 rsvd2 : 2;
        Uint16 b6 : 1;
        Uint16 b7 : 1;
        Uint16 rsvd3 : 3;
        Uint16 b11 : 1; /* counts as a battery fault */
        Uint16 rsvd4 : 4;
    } bit;
    struct word_bytes byte;
};

/* BMS HR15. */
union bms_hr15_u {
    Uint16 all;
    struct {
        Uint16 charge_past_full : 1; /* b0: batt_full is held clear, the SoC taper is gentler and a forced charge
                                   ignores its target SoC */
        Uint16 rsvd1 : 15;
    } bit;
    struct word_bytes byte;
};
#define HR15_CHARGE_PAST_FULL_M 0x1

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
    union bms_alarm_u alarm_flags;
    union bms_hr19_u hr19_status;
    union bms_status2_u status2;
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
extern union batt_warning_u batt_warning;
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
extern union bms_hr15_u bms_hr15;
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
