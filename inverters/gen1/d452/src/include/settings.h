/* settings.h: what the ARM's settings pages bring (arm_rx_parse, comm/arm_link.c) and the ratings that
   model_limits_set makes of the model code. HRn is the ARM's holding register n: the A451 source
   (a451/src/app/comm/dsp_link.c) shows which one fills which byte, and docs/reference/registers.md
   lists them. Units: 0.1 V (battery 0.01 V), 0.01 A, 0.1 W, 0.01 Hz, 0.1 C */
#ifndef SETTINGS_H
#define SETTINGS_H

/* battery_type (HR54, registers.md: 1 is a battery with a BMS). The names come from what the DSP
   does: type 1 uses the BMS readings and the state of charge, type 0 the voltage only, with a float
   stage */
#define BATT_TYPE_LEAD    0
#define BATT_TYPE_LITHIUM 1

/* grid_code: only this number is explained, by the CEI 0-21 auto test that runs for it alone
   (registers.md). The code also treats 2, 3, 7, 8, 10 and 11 apart; they stay numbers. */
#define GRID_CODE_ITALY 4

/* pf_mode (HR122), named after the branches of reactive_mode_update */
#define PFM_UNITY    0 /* no reactive power */
#define PFM_FIXED    1 /* pf_setting (HR52) */
#define PFM_LOAD     2 /* a line that falls with the load, above half load */
#define PFM_CURVE    3 /* the four points HR130 to HR137 */
#define PFM_RATE_POS 4 /* reactive_rate (HR51), pf_x1000 positive */
#define PFM_RATE_NEG 5 /* the same, pf_x1000 negative */
#define PFM_VOLT_VAR 6 /* by the grid voltage, HR138 to HR141 */

/* bits of module_h (HR1), named after the check each one switches off */
#define MODH_NO_ISO       1   /* iso_check: insulation test */
#define MODH_NO_LEAK      2   /* leak_check: leakage current and its self test */
#define MODH_NO_DCI       4   /* dci_check: DC injection and the sensor zeros */
#define MODH_NO_RELAY     8   /* relay_weld_check */
#define MODH_NO_BATT_TEMP 16  /* batt_temp_check */
#define MODH_WIDE_GRID    128 /* 10-minute limit 8.0 V higher, 50 Hz band 0.20 Hz wide instead of 0.10 */

/* bits of hr176, named after what the DSP does with them */
#define HR176_KEEP_FAULTS 1 /* fault_clear and warning_clear do nothing */
#define HR176_LOW_GAIN    2 /* lower gains in the inverter's current loop */
#define HR176_NO_WAIT     4 /* set_batt_mode restarts the connection countdown even with PV on grid */

/* bms_full_poll (HR109): which BMS registers task6 reads */
#define BMS_POLL_SHORT 0 /* HR17 to HR25 */
#define BMS_POLL_FULL  1 /* HR0 to HR25 */
#define BMS_POLL_SPLIT 2 /* HR17 to HR31, and HR1 to HR15 in one round of 11 */

extern unsigned int meter_ct_age;            /* A451 pages 2 to 5 */
extern unsigned int hr115;                   /* HR115 */
extern int pv_i_max;                         /* 11.00 A */
extern unsigned int rated_i;                 /* rated current */
extern unsigned int bus_v_derate_start;      /* 5500 */
extern unsigned int phase_power_limit;       /* A451 page 0 byte 14 */
extern unsigned int peek_addr;               /* HR24 */
extern unsigned int soc_force_adjust;        /* HR29 */
extern unsigned int hr176;                   /* HR176 */
extern unsigned int soc_min;                 /* HR114 */
extern unsigned int pv_power_override;       /* A451 page 4 byte 16 */
extern unsigned int bms_full_poll;           /* HR109 */
extern unsigned int discharge_limit;         /* HR112 */
extern unsigned int charge_limit;            /* HR111 */
extern unsigned int meter_link_state;        /* A451 page 4 byte 21 */
extern unsigned int hr200_request;           /* HR200 */
extern unsigned int hr178;                   /* HR178 */
extern unsigned int hr201_request;           /* HR201 */
extern unsigned int page4_byte22;            /* D452 reads a 22nd byte that A451 does not write */
extern unsigned int bms_update_pending;      /* A451 page 4 byte 19 */
extern unsigned int grid_port_max_power;     /* HR26 */
extern unsigned int discharge_active;        /* A451 page 0 byte 16 */
extern unsigned int batt_low_v_limit;        /* HR97 */
extern unsigned int charge_active;           /* A451 page 0 byte 15 */
extern int battery_type;                     /* HR54: 1 lithium */
extern unsigned int batt_capacity;           /* HR55, or the BMS's */
extern unsigned int batt_power_mode;         /* HR27 (0 during a calibration) */
extern unsigned int batt_high_v_96pct;       /* 96 percent of batt_high_v_limit as received */
extern unsigned int batt_high_v_limit;       /* HR98 */
extern unsigned int batt_high_v_set;         /* batt_high_v_limit as received */
extern unsigned int batt_cal_request;        /* HR175, 0 unless a PV input is at 155 V */
extern unsigned int hr122;                   /* HR122 */
extern unsigned int pf_mode;                 /* HR122 in use */
extern unsigned int v_high_c;                /* HR80 */
extern unsigned int f_high_c;                /* HR82 */
extern unsigned int pv_bus_mode;             /* A451 page 0 byte 21 */
extern unsigned int v_low_c;                 /* HR79 */
extern unsigned int f_low_c;                 /* HR81 */
extern unsigned int hr125;                   /* HR125 */
extern unsigned int hr124;                   /* HR124 */
extern unsigned int enable_60hz;             /* HR28 */
extern unsigned int hr144;                   /* HR144 */
extern unsigned int hr141;                   /* HR141 */
extern unsigned int hr142;                   /* HR142 */
extern unsigned int hr139;                   /* HR139 */
extern unsigned int hr138;                   /* HR138 */
extern unsigned int hr145;                   /* HR145 */
extern unsigned int hr140;                   /* HR140 */
extern unsigned int v10min_limit;            /* HR83 */
extern unsigned int hr126;                   /* HR126 */
extern unsigned int hr128;                   /* HR128 */
extern unsigned int hr143;                   /* HR143 */
extern unsigned int hr121;                   /* HR121 */
extern int pf_setting;                       /* HR52 */
extern int hr132;                            /* HR132 */
extern unsigned int active_rate;             /* HR50, percent */
extern unsigned int inverter_on;             /* HR53 */
extern int hr130;                            /* HR130 */
extern unsigned int reactive_rate;           /* HR51, percent */
extern int hr135;                            /* HR135 */
extern int hr133;                            /* HR133 */
extern unsigned int hr123;                   /* HR123 */
extern int hr136;                            /* HR136 */
extern int hr134;                            /* HR134 */
extern int hr137;                            /* HR137 */
extern int hr131;                            /* HR131 */
extern unsigned int module_h;                /* HR1 */
extern unsigned int model_code;              /* low byte of HR2: 36, 46 or 50 select the rating */
extern unsigned int unused_mode_byte;        /* A451 page 0 byte 19; set to 1 whatever arrives */
extern unsigned int cfg_changed_flags;       /* A451 page 2 byte 15 */
extern unsigned int user_code;               /* HR33 */
extern unsigned int pv_v_off;                /* 100.0 V */
extern unsigned int pv_v_min;                /* 120.0 V */
extern unsigned int restart_delay;           /* HR62 doubled */
extern unsigned int start_delay;             /* HR61 doubled */
extern unsigned int grid_code;               /* A451 sends the high byte of HR2 (grid country) */
extern unsigned int reserved_page4_word;     /* A451 page 4 bytes 3 and 4, always 0 */
extern unsigned int dci_limit_b;             /* A451 page 4 bytes 7 and 8 */
extern unsigned int dci_limit;               /* A451 page 4 bytes 5 and 6 */
extern unsigned int grid_code_byte_b;        /* A451 page 3 byte 25 */
extern unsigned int grid_code_byte_a;        /* A451 page 2 byte 16 */
extern int cal_offset6;                      /* HR4363 */
extern unsigned int cal_gain6;               /* HR4106 */
extern int cal_offset4;                      /* HR4356 */
extern unsigned int cal_gain4;               /* HR4099 */
extern int cal_offset5;                      /* HR4358 */
extern unsigned int cal_gain5;               /* HR4101 */
extern int cal_offset7;                      /* HR4366 */
extern unsigned int cal_gain7;               /* HR4120 */
extern int cal_offset8;                      /* HR4378 */
extern unsigned int cal_gain8;               /* HR4146 */
extern int v_high_out_time;                  /* HR68 */
extern int f_low_in_time;                    /* HR77 */
extern int f_high_out_time;                  /* HR70 */
extern int v_low_out_time;                   /* HR67 */
extern int v_high_in_time;                   /* HR76 */
extern unsigned int f_low_out;               /* HR65 */
extern int f_high_in_time;                   /* HR78 */
extern int v_low_in_time;                    /* HR75 */
extern int f_low_out_time;                   /* HR69 */
extern int charger_temp;                     /* A451 page 0 byte 30 */
extern int batt_temp;                        /* A451 page 0 byte 34 */
extern int heatsink_temp;                    /* A451 page 0 byte 32 */
extern unsigned int v_high_out;              /* HR64 */
extern unsigned int f_low_in;                /* HR73 */
extern unsigned int f_high_out;              /* HR66 */
extern unsigned int v_low_out;               /* HR63 */
extern unsigned int v_high_in;               /* HR72 */
extern unsigned int bus_v_limit;             /* 5800 or 5000 by model */
extern unsigned int f_high_in;               /* HR74 */
extern unsigned int v_low_in;                /* HR71 */
extern int cal_offset1;                      /* HR4361 */
extern unsigned int cal_gain2;               /* HR4098 */
extern unsigned int cal_gain1;               /* HR4104 */
extern unsigned int cal_gain0;               /* HR4097 */
extern int cal_offset0;                      /* HR4354 */
extern unsigned int auto_test_state;         /* A451 page 1 byte 35, answered in page 4 */
extern unsigned int pv_start_v;              /* HR60 */
extern int cal_offset3;                      /* HR4362 */
extern unsigned int cal_gain3;               /* HR4105 */
extern int cal_offset2;                      /* HR4355 */
extern long rated_power;                     /* telemetry page 2: HR4 and HR5; 36000, 46000 or 50000 */
extern long eps_p_arm;                       /* A451 page 1: p_eps_sample */
extern long rated_power_b;                   /* the same three ratings */

#endif
