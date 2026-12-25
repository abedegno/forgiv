/* settings.h: the settings blocks (holding registers saved to the EEPROM), the grid code globals
   and the calibration gains. The blocks are defined in board.c's data; the Modbus write handlers
   (comm/modbus_slave.c) change them, board.c loads them and sets their defaults, and
   drivers/eeprom.c stores them.
   name: descriptive (readability step 2). */
#ifndef SETTINGS_H
#define SETTINGS_H

#include "firmware_types.h"

/* The one grid code that is named: D187's auto test and 10-minute voltage mean are those of CEI
   0-21. Nothing in either half says which countries the other codes are */
#define GRID_CODE_ITALY 4

/* HR2 low byte: the model, from the power D187 rates it at */
#define MODULE_3K6 0x24
#define MODULE_4K6 0x2e
#define MODULE_5K0 0x32

/* battery_type (HR54). With no BMS the public register list says lead acid */
#define BATT_NO_BMS 0
#define BATT_BMS 1

/* soc_force_adjust (HR29): the battery calibration, from task_dsp_rx and the scheduler. A write is
   ORed in, so 1 starts it; the DSP's warnings set the other two bits */
#define CALIB_OFF 0
#define CALIB_EMPTY 2      /* bit: the BMS reported empty */
#define CALIB_FULL 4       /* bit: the BMS reported full, or the battery was over voltage */
#define CALIB_EMPTY_DONE 3 /* started and been empty: now charge */
#define CALIB_COMPLETE 7   /* all three bits: finished */

/* reactive_power_mode (HR122), from D187's reactive_power_update */
#define QM_OFF 0
#define QM_FIXED_PF 1        /* power_factor (HR52) */
#define QM_COSPHI_P 2        /* power factor falls with the load above 50 % */
#define QM_PF_CURVE 3        /* pf_curve_* */
#define QM_PERCENT_POS 4     /* reactive_power_rate (HR51), positive */
#define QM_PERCENT_NEG 5     /* the same, negative */
#define QM_Q_OF_U 6          /* by the grid voltage, qu_* */
#define QM_ZERO_7 7          /* none */
#define QM_FIXED_CURVE_POS 8 /* a fixed voltage curve, positive */
#define QM_FIXED_CURVE_NEG 9 /* the same, negative */

/* freq_stage_sel (HR121), from D187's grid_freq_protect; a write of 1 is stored as 3 */
#define FREQ_STAGES_OUTER 0 /* only the "out" limits trip, for grid code 4 */
#define FREQ_STAGES_BOTH 3

/* grid_func_bits (HR176), from D187's arm_page4 */
#define GRID_FUNC_FAST_TRIP_V 0x01
#define GRID_FUNC_VOLT_WATT 0x02
#define GRID_FUNC_RATE_SLOPE 0x04

/* import_eps_flags. D187 reads the EPS bit and then ignores it: its own checks alone decide whether
   EPS is allowed */
#define EPS_ENABLE 0x01      /* HR317 */
#define IMPORT_LIMIT_ON 0x40 /* HR102 */

/* sched_window (HR318), from D187's current_limit_tapers and soc_floor */
#define SCHED_NO_CHARGE 1
#define SCHED_NO_DISCHARGE 2
#define SCHED_BATT_OFF 3

/* meter_dir_judged (HR43), from meter_dir_judge_* (comm/modbus_slave.c) */
#define METER1_DIR_JUDGED 1
#define METER2_DIR_JUDGED 2

#define GAIN_UNITY 0x400 /* a calibration gain of 1.0 (cal_gain_validate, and D187's CAL_UNITY) */

/* EEPROM block 1 (0xC9 bytes at 0x200019E6): the holding registers the inverter keeps. Each
   field's comment gives the HR that modbus_fc06_write_reg stores there; the names of HR0-116
   mostly follow the public GivEnergy register list. The rest are named by what D187 does with the
   value (d187/src/app/comm/arm_page_write.c and arm_link.c) or by the ARM code that uses it. A
   field with only a register number or an offset has no visible use in either half */
typedef __packed struct {
    ushort inverter_module_h;                   /* +0x00 HR1 */
    ushort inverter_module_l;                   /* +0x02 HR2 */
    uchar f04[2];                               /* +0x04 holds the CRC of bytes 0-5 in the EEPROM
                                                   image (eeprom_pack_block) */
    uchar f06;                                  /* +0x06 1 after defaults; another value reloads
                                                   the grid limits at boot */
    ushort inverter_start_time;                 /* +0x07 HR61, s */
    uchar f09;                                  /* +0x09 HR53 high byte; cfg_load_all clears it
                                                   at boot */
    uchar save_reactive_settings;               /* +0x0A HR129: 1 also saves writes of HR51,
                                                   HR52, HR122 and HR130-137 to the EEPROM */
    uchar active_power_rate;                    /* +0x0B HR50, % */
    uchar reactive_power_rate;                  /* +0x0C HR51, %, for modes QM_PERCENT_* */
    ushort power_factor;                        /* +0x0D HR52 */
    uchar inverter_state;                       /* +0x0F HR53 */
    uchar hr128;                                /* +0x10 HR128, 0..1; sent on DSP page 2, where
                                                   D187 skips it */
    uchar ofr_droop;                            /* +0x11 HR123: droop of the over-frequency
                                                   response, 20..100, default 24 */
    uchar hr31;                                 /* +0x12 HR31 in the high four bits, HR32 in the
                                                   low four; nothing acts on it */
    uchar inverter_serial[5][2];                /* +0x13 HR13-17: the 10-character serial number,
                                                   two characters a register */
    ushort qu_v_high1;                          /* +0x1D HR138, 0.1 V: Q(U) curve, over-voltage
                                                   side */
    ushort qu_v_high2;                          /* +0x1F HR139 */
    ushort qu_v_low1;                           /* +0x21 HR140: under-voltage side */
    ushort qu_v_low2;                           /* +0x23 HR141 */
    ushort pf_curve_p1;                         /* +0x25 HR130, 1..300: load of point 1; D187
                                                   does not read the four loads */
    ushort pf_curve_pf1;                        /* +0x27 HR131, 1..50000: power factor of point 1 */
    ushort pf_curve_p2;                         /* +0x29 HR132 */
    ushort pf_curve_pf2;                        /* +0x2B HR133 */
    ushort pf_curve_p3;                         /* +0x2D HR134 */
    ushort pf_curve_pf3;                        /* +0x2F HR135 */
    ushort pf_curve_p4;                         /* +0x31 HR136 */
    ushort pf_curve_pf4;                        /* +0x33 HR137 */
    uchar reactive_power_mode;                  /* +0x35 HR122: QM_* */
    uchar qu_lock_in_p;                         /* +0x36 HR142, % load: Q(U) starts above it */
    ushort pfp_lock_in_v;                       /* +0x37 HR144, 0.1 V: PF by load, start voltage */
    ushort pfp_lock_out_v;                      /* +0x39 HR145, 0.1 V: PF by load, stop voltage */
    ushort v_pv_input_start;                    /* +0x3B HR60, 0.1 V */
    ushort v_ac_high_in;                        /* +0x3D HR72 */
    ushort v_ac_low_in;                         /* +0x3F HR71 */
    ushort f_ac_high_in;                        /* +0x41 HR74 */
    ushort f_ac_low_in;                         /* +0x43 HR73 */
    ushort v_ac_high_out;                       /* +0x45 HR64 */
    ushort v_ac_low_out;                        /* +0x47 HR63 */
    ushort f_ac_high_out;                       /* +0x49 HR66 */
    ushort f_ac_low_out;                        /* +0x4B HR65 */
    ushort v_ac_high_c;                         /* +0x4D HR80 */
    ushort v_ac_low_c;                          /* +0x4F HR79 */
    ushort v_ac_high_in_time;                   /* +0x51 HR76 */
    ushort v_ac_low_in_time;                    /* +0x53 HR75 */
    ushort f_ac_high_in_time;                   /* +0x55 HR78 */
    ushort f_ac_low_in_time;                    /* +0x57 HR77 */
    ushort v_ac_high_out_time;                  /* +0x59 HR68 */
    ushort v_ac_low_out_time;                   /* +0x5B HR67 */
    ushort f_ac_high_out_time;                  /* +0x5D HR70 */
    ushort f_ac_low_out_time;                   /* +0x5F HR69 */
    ushort f_ac_high_c;                         /* +0x61 HR82 */
    ushort f_ac_low_c;                          /* +0x63 HR81 */
    ushort v_10_min_protection;                 /* +0x65 HR83 */
    uchar modbus_address;                       /* +0x67 HR30 */
    uchar grid_import_limit_amps;               /* +0x68 HR101, 40..200 A; in force with
                                                   IMPORT_LIMIT_ON */
    ushort dci_limit;                           /* +0x69 from the grid table: DC injection limit,
                                                   DSP page 4 */
    ushort dci_limit_b;                         /* +0x6B from the grid table: a second one, DSP
                                                   page 4 */
    uchar freq_stage_sel;                       /* +0x6D HR121: FREQ_STAGES_*; for grid code 4 in
                                                   the DSP. A write of HR50 clears it */
    uchar qu_lock_out_p;                        /* +0x6E HR143, % load: Q(U) stops below it */
    uchar freq_response_mode;                   /* +0x6F HR125: 1 over-frequency response; D187
                                                   also knows 2 under and 3 both, but a write
                                                   takes only 0 and 1 */
    ushort inverter_restart_delay;              /* +0x70 HR62 */
    uchar ram_only_writes;                      /* +0x72 HR166, Real Time Control: 1 keeps many
                                                   settings writes in RAM only */
    uchar hr167;                                /* +0x73 HR167 (FC6 only, 0..4); nothing reads it */
    uchar f74;                                  /* +0x74 default 200, no register; sent on DSP
                                                   page 0, where D187 skips it */
    ushort ofr_start_freq;                      /* +0x75 no register, default 5020; 0.01 Hz,
                                                   start of the over-frequency response, DSP page
                                                   3 */
    uchar fault_led_enable;                     /* +0x77 HR113: 1 lets task_monitor show a fault
                                                   on the fault LED */
    uchar battery_type;                         /* +0x78 HR54: BATT_* */
    ushort battery_capacity;                    /* +0x79 HR55, Ah */
    ushort grid_port_max_power;                 /* +0x7B HR26 */
    uchar battery_power_mode;                   /* +0x7D HR27 */
    ushort battery_low_voltage_limit;           /* +0x7E HR97 */
    ushort battery_high_voltage_limit;          /* +0x80 HR98 */
    uchar enable_discharge;                     /* +0x82 HR59 */
    ushort discharge_slot_1_start;              /* +0x83 HR56 */
    ushort discharge_slot_1_end;                /* +0x85 HR57 */
    ushort discharge_slot_2_start;/* +0x87 HR44 */
    ushort discharge_slot_2_end;/* +0x89 HR45 */
    uchar enable_charge;                        /* +0x8B HR96 */
    ushort charge_slot_1_start;                 /* +0x8C HR94 */
    ushort charge_slot_1_end;                   /* +0x8E HR95 */
    uchar enable_60hz_freq_mode;                /* +0x90 HR28 */
    uchar soc_force_adjust;                     /* +0x91 HR29: battery calibration, CALIB_* */
    uchar enable_drm_rj45;                      /* +0x92 HR41 */
    uchar enable_ammeter;                       /* +0x93 HR7: number of energy meters, 0..2 */
    uchar enable_reverse_ct_clamp;              /* +0x94 HR42 */
    uchar user_code;                            /* +0x95 HR33; sent on DSP page 0, where D187
                                                   skips it */
    uchar battery_soc_reserve;                  /* +0x96 HR110, % */
    uchar night_charge_minutes;                 /* +0x97 HR108: length of the night recovery
                                                   charge */
    uchar bms_full_poll;                        /* +0x98 HR109: 0 the DSP polls BMS HR17-25, 1
                                                   HR0-27 */
    uchar battery_charge_limit;                 /* +0x99 HR111, % of the capacity */
    uchar battery_discharge_limit;              /* +0x9A HR112, % of the capacity */
    uchar grid_func_bits;                       /* +0x9B HR176: GRID_FUNC_* */
    uchar battery_discharge_min_power_reserve;  /* +0x9C HR114, %: the DSP's lowest SOC for a
                                                   discharge */
    uchar island_detect_enable;                 /* +0x9D HR115: islanding detection in the DSP */
    uchar hr177;                                /* +0x9E HR177, 0..1; sent on DSP page 4, where
                                                   D187 skips it */
    uchar meter_type;                           /* +0x9F HR47 */
    uchar reverse_115_meter_dir;                /* +0xA0 HR48 */
    uchar reverse_418_meter_dir;                /* +0xA1 HR49 */
    uchar meter_dir_judged;                     /* +0xA2 HR43: METER1_DIR_JUDGED,
                                                   METER2_DIR_JUDGED */
    uchar enable_auto_judge_battery_type;       /* +0xA3 HR58 */
    uchar enable_charge_target;                 /* +0xA4 HR20 */
    uchar charge_target_soc;                    /* +0xA5 HR116, % */
    uchar settings_layout_version;              /* +0xA6 tells settings from another layout (cfg_load_all) */
    uchar fA7;                                  /* +0xA7 default 0, no register; sent on DSP page
                                                   3, where D187 skips it */
    uchar line_res_check_enable;                /* +0xA8 HR179; only the dead
                                                   batt_line_resistance_check reads it, after
                                                   clearing it */
    ushort ofr_delay;                           /* +0xA9 HR300: delay before the over-frequency
                                                   response, DSP passes */
    ushort q_pt1_tau;                           /* +0xAB HR301: time constant of the reactive
                                                   power filter */
    ushort power_ramp_rate_reconnect;           /* +0xAD HR302, 0.1 % of the rating a minute,
                                                   after a grid fault */
    ushort ofr_recover_delay;                   /* +0xAF HR303: delay before the power recovers
                                                   after over-frequency, DSP passes */
    ushort export_limit_on;                     /* +0xB1 HR178: export limit switch, 0..1 */
    uchar pv_mode_cfg;                          /* +0xB3 HR305, 0..4: how the DSP uses the PV
                                                   inputs */
    ushort power_ramp_rate;                     /* +0xB4 HR306, 0.1 % of the rating a minute */
    ushort grid_v_nominal;                      /* +0xB6 HR307, 0.1 V, 200.1..240.0 V */
    ushort batt_charge_power_max;               /* +0xB8 HR308, 501..6000 W; the DSP allows 300 W
                                                   more for a discharge */
    ushort batt_charge_current_max;             /* +0xBA HR309, 10..80 A */
    uchar charge_target_soc_now;                /* +0xBC HR310, 20..100 % */
    uchar hr311;                                /* +0xBD HR311, 0..2; saved and read back, not
                                                   sent to the DSP */
    ushort hr312;                               /* +0xBE HR312; D187 stores it and never reads it */
    uchar force_charge_pct;                     /* +0xC0 HR313, 1..100 % of the charge maximum in
                                                   a forced charge */
    uchar force_discharge_pct;                  /* +0xC1 HR314, 1..100 % of the discharge maximum
                                                   in a forced discharge */
    ushort fast_trip_v_low;                     /* +0xC2 HR315, 0.1 V: fast trip, low side */
    ushort fast_trip_v_high;                    /* +0xC4 HR316, 0.1 V: fast trip, high side */
    ushort import_eps_flags;                    /* +0xC6 HR102 (IMPORT_LIMIT_ON) and HR317
                                                   (EPS_ENABLE) */
    uchar sched_window;                         /* +0xC8 HR318: SCHED_* */
} settings_t;

/* EEPROM block 2 (0x38 bytes at 0x20001AAF): calibration, a gain (GAIN_UNITY is 1.0) and an offset
   per channel, written by HR4097-4378; +0x34 is the stored "BMS update failed" flag. The channels
   are named by what D187 scales with each gain. D187 ignores gain_hr4106 and every offset */
typedef __packed struct {
    ushort gain_pv1_v;     /* +0x00 HR4097 */
    short offset_pv1_v;    /* +0x02 HR4354 */
    ushort gain_pv1_i;     /* +0x04 HR4104 */
    short offset_pv1_i;    /* +0x06 HR4361 */
    ushort gain_pv2_v;     /* +0x08 HR4098 */
    short offset_pv2_v;    /* +0x0A HR4355 */
    ushort gain_pv2_i;     /* +0x0C HR4105 */
    short offset_pv2_i;    /* +0x0E HR4362 */
    ushort gain_bus_v;     /* +0x10 HR4099 */
    short offset_bus_v;    /* +0x12 HR4356 */
    ushort gain_grid_v;    /* +0x14 HR4101 */
    short offset_grid_v;   /* +0x16 HR4358 */
    ushort gain_hr4106;    /* +0x18 HR4106 */
    short offset_hr4363;   /* +0x1A HR4363 */
    ushort gain_power;     /* +0x1C HR4120 */
    short offset_power;    /* +0x1E HR4366 */
    ushort gain_batt_v;    /* +0x20 HR4146 */
    short offset_batt_v;   /* +0x22 HR4378 */
    /* +0x24-0x33: four more gain and offset pairs with no holding register;
       cal_gains_validate_all checks the gains, calib_table_defaults clears the offsets */
    ushort gain_24;
    short offset_26;
    ushort gain_28;
    short offset_2A;
    ushort gain_2C;
    short offset_2E;
    ushort gain_30;
    short offset_32;
    ushort bms_update_failed; /* +0x34 loaded by bms_update_fail_flag_load */
    short offset_36;          /* +0x36 the offset slot of the pair bms_update_failed takes */
} cal_gains_t;

/* data */
extern cal_gains_t cal_gains;
extern uchar cfg_changed_flags;
extern settings_t cfg_settings;
extern uchar fast_trip_on;     /* HR124, 0 or 1: fast trip in the DSP; not saved */
extern uchar grid_country; /* HR2 high byte, 0-15; only 4 is named: GRID_CODE_ITALY */
extern uchar dci_trip_time;    /* from the grid table: DC injection trip time, DSP page 2 */
extern uchar dci_trip_time_it; /* from the grid table: a second one, DSP page 3 */
extern ushort grid_current;
extern uchar grid_table_set; /* row set of grid_limits_tbl, always 0 */

/* functions */
uint cal_gain_validate(ushort *gain);
void cal_gains_validate_all();
uint calib_apply_q10(int sample, int gain, int offset);
void calib_table_defaults();
void cfg_defaults_grid();
uint cfg_limit_check(uint value, int lower_limit, int upper_limit);
void cfg_load_all();
void cfg_load_defaults(int block);
int grid_country_from_setting();
void grid_load_country_bytes();
void grid_load_country_limits();

#endif
