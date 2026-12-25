/* modbus.h: the Modbus RTU slave (comm/modbus_slave.c, on USART3 and USB CDC): function codes,
   holding register numbers, the request and reply buffers. The register map is in the header of
   comm/modbus_slave.c.
   name: descriptive (readability step 1). */
#ifndef MODBUS_H
#define MODBUS_H

#include "firmware_types.h"

/* Modbus function codes modbus_slave_process answers */
#define MB_READ_HOLDING 3
#define MB_READ_INPUT 4
#define MB_WRITE_SINGLE 6
#define MB_WRITE_MULTIPLE 16

/* holding register numbers with a public name (the GivEnergy register list); the fields of
   settings_t say where each is kept */
#define HR_INVERTER_MODULE_H 1
#define HR_INVERTER_MODULE_L 2
#define HR_ENABLE_AMMETER 7
#define HR_ENABLE_CHARGE_TARGET 20
#define HR_GRID_PORT_MAX_POWER 26
#define HR_BATTERY_POWER_MODE 27
#define HR_ENABLE_60HZ_FREQ_MODE 28
#define HR_SOC_FORCE_ADJUST 29 /* the calibration stage bits */
#define HR_MODBUS_ADDRESS 30
#define HR_USER_CODE 33
#define HR_ENABLE_DRM_RJ45 41
#define HR_ENABLE_REVERSE_CT_CLAMP 42
#define HR_METER_DIR_JUDGED 43 /* METER1_DIR_JUDGED, METER2_DIR_JUDGED; read only */
#define HR_DISCHARGE_SLOT_2_START 44
#define HR_DISCHARGE_SLOT_2_END 45
#define HR_METER_TYPE 47
#define HR_REVERSE_115_METER_DIR 48
#define HR_REVERSE_418_METER_DIR 49
#define HR_ACTIVE_POWER_RATE 50
#define HR_REACTIVE_POWER_RATE 51
#define HR_POWER_FACTOR 52
#define HR_INVERTER_STATE 53
#define HR_BATTERY_TYPE 54
#define HR_BATTERY_CAPACITY 55
#define HR_DISCHARGE_SLOT_1_START 56
#define HR_DISCHARGE_SLOT_1_END 57
#define HR_ENABLE_AUTO_JUDGE_BATTERY_TYPE 58
#define HR_ENABLE_DISCHARGE 59
#define HR_V_PV_INPUT_START 60
#define HR_INVERTER_START_TIME 61
#define HR_INVERTER_RESTART_DELAY 62
#define HR_V_AC_LOW_OUT 63
#define HR_V_AC_HIGH_OUT 64
#define HR_F_AC_LOW_OUT 65
#define HR_F_AC_HIGH_OUT 66
#define HR_V_AC_LOW_OUT_TIME 67
#define HR_V_AC_HIGH_OUT_TIME 68
#define HR_F_AC_LOW_OUT_TIME 69
#define HR_F_AC_HIGH_OUT_TIME 70
#define HR_V_AC_LOW_IN 71
#define HR_V_AC_HIGH_IN 72
#define HR_F_AC_LOW_IN 73
#define HR_F_AC_HIGH_IN 74
#define HR_V_AC_LOW_IN_TIME 75
#define HR_V_AC_HIGH_IN_TIME 76
#define HR_F_AC_LOW_IN_TIME 77
#define HR_F_AC_HIGH_IN_TIME 78
#define HR_V_AC_LOW_C 79
#define HR_V_AC_HIGH_C 80
#define HR_F_AC_LOW_C 81
#define HR_F_AC_HIGH_C 82
#define HR_V_10_MIN_PROTECTION 83
#define HR_CHARGE_SLOT_1_START 94
#define HR_CHARGE_SLOT_1_END 95
#define HR_ENABLE_CHARGE 96
#define HR_BATTERY_LOW_VOLTAGE_LIMIT 97
#define HR_BATTERY_HIGH_VOLTAGE_LIMIT 98
#define HR_BATTERY_SOC_RESERVE 110
#define HR_BATTERY_CHARGE_LIMIT 111
#define HR_BATTERY_DISCHARGE_LIMIT 112
#define HR_BATTERY_DISCHARGE_MIN_POWER_RESERVE 114 /* also the reserve SOC of the lithium night
                                                      recovery and the LED */
#define HR_CHARGE_TARGET_SOC 116

/* the other numbers, named as the setting they write (settings.h) or by what the write does */
#define HR_PEEK_CHIP 23
#define HR_PEEK_ADDR 24
#define HR_YEAR 35
#define HR_MONTH 36
#define HR_DAY 37
#define HR_HOUR 38
#define HR_MINUTE 39
#define HR_SECOND 40
#define HR_GRID_IMPORT_LIMIT_AMPS 101
#define HR_IMPORT_LIMIT_ON 102
#define HR_NIGHT_CHARGE_MINUTES 108
#define HR_BMS_FULL_POLL 109
#define HR_FAULT_LED_ENABLE 113
#define HR_ISLAND_DETECT_ENABLE 115
#define HR_FREQ_STAGE_SEL 121
#define HR_REACTIVE_POWER_MODE 122
#define HR_OFR_DROOP 123
#define HR_FAST_TRIP_ON 124
#define HR_FREQ_RESPONSE_MODE 125
#define HR_START_AUTO_TEST 127
#define HR_SAVE_REACTIVE_SETTINGS 129
#define HR_PF_CURVE_P1 130
#define HR_PF_CURVE_PF1 131
#define HR_PF_CURVE_P2 132
#define HR_PF_CURVE_PF2 133
#define HR_PF_CURVE_P3 134
#define HR_PF_CURVE_PF3 135
#define HR_PF_CURVE_P4 136
#define HR_PF_CURVE_PF4 137
#define HR_QU_V_HIGH1 138
#define HR_QU_V_HIGH2 139
#define HR_QU_V_LOW1 140
#define HR_QU_V_LOW2 141
#define HR_QU_LOCK_IN_P 142
#define HR_QU_LOCK_OUT_P 143
#define HR_PFP_LOCK_IN_V 144
#define HR_PFP_LOCK_OUT_V 145
#define HR_CLEAR_COUNTERS 162
#define HR_FACTORY_RESET 163
#define HR_RAM_ONLY_WRITES 166
#define HR_BATT_CAL_REQUEST 175
#define HR_GRID_FUNC_BITS 176
#define HR_EXPORT_LIMIT_ON 178
#define HR_LINE_RES_CHECK_ENABLE 179
#define HR_BMS_HR3_REQUEST 200
#define HR_BMS_RESTART_REQUEST 201
#define HR_OFR_DELAY 300
#define HR_Q_PT1_TAU 301
#define HR_POWER_RAMP_RATE_RECONNECT 302
#define HR_OFR_RECOVER_DELAY 303
#define HR_PV_MODE_CFG 305
#define HR_POWER_RAMP_RATE 306
#define HR_GRID_V_NOMINAL 307
#define HR_BATT_CHARGE_POWER_MAX 308
#define HR_BATT_CHARGE_CURRENT_MAX 309
#define HR_CHARGE_TARGET_SOC_NOW 310
#define HR_FORCE_CHARGE_PCT 313
#define HR_FORCE_DISCHARGE_PCT 314
#define HR_FAST_TRIP_V_LOW 315
#define HR_FAST_TRIP_V_HIGH 316
#define HR_EPS_ENABLE 317
#define HR_SCHED_WINDOW 318
#define HR_FORCE_STATE 329
#define HR_GAIN_PV1_V 4097
#define HR_GAIN_PV2_V 4098
#define HR_GAIN_BUS_V 4099
#define HR_GAIN_GRID_V 4101
#define HR_GAIN_PV1_I 4104
#define HR_GAIN_PV2_I 4105
#define HR_PV_TOTAL_H 4107
#define HR_PV_TOTAL_L 4108
#define HR_BATT_DISCHARGE_TOTAL_H 4109
#define HR_BATT_DISCHARGE_TOTAL_L 4110
#define HR_BATT_CHARGE_TOTAL_H 4111
#define HR_BATT_CHARGE_TOTAL_L 4112
#define HR_BATT_DISCHARGE_DAY 4113
#define HR_BATT_CHARGE_DAY 4114
#define HR_GAIN_POWER 4120
#define HR_INV_OUT_DAY 4140
#define HR_INV_OUT_TOTAL_H 4141
#define HR_INV_OUT_TOTAL_L 4142
#define HR_WORK_TIME_H 4143
#define HR_WORK_TIME_L 4144
#define HR_GAIN_BATT_V 4146
#define HR_OFFSET_PV1_V 4354
#define HR_OFFSET_PV2_V 4355
#define HR_OFFSET_BUS_V 4356
#define HR_OFFSET_GRID_V 4358
#define HR_OFFSET_PV1_I 4361
#define HR_OFFSET_PV2_I 4362
#define HR_OFFSET_POWER 4366
#define HR_OFFSET_BATT_V 4378

/* modbus_src: which port the request came from */
#define MODBUS_SRC_NONE 0
#define MODBUS_SRC_USB 1
#define MODBUS_SRC_RS485 2

/* data */
extern ushort adc_rms_ch0;
extern ushort modbus_ir243_value;
extern uchar hr31_value;
extern ushort i_rms_ch5;
extern ushort fault_ac_readback;
extern uchar rtc_set_pending;
extern uchar modbus_unused_records[];
extern ushort modbus_batt_index;
extern ushort modbus_crc;
extern uchar modbus_err_reply;
extern ushort modbus_ir_slave;
extern uchar modbus_no_reply;
extern uchar modbus_reg_buf[]; /* one 60-register window, big-endian */
extern uchar modbus_reply[];   /* 16-byte header (slave, fc, serial, start, count), data, CRC */
extern uchar modbus_reply_len;
extern ushort modbus_req_len;
extern uchar modbus_rx_buf[];
extern uchar modbus_rx_byte;
extern uchar modbus_rx_idle;
extern ushort modbus_rx_idx;
extern uchar modbus_src; /* 0 idle, 1 USB CDC, 2 RS485 */
extern uchar modbus_tx_buf[];
extern ushort modbus_usb_wait; /* SysTick clears it at the next tick */
extern ushort peek_addr;       /* HR24 */
extern uchar peek_chip[];      /* HR23: 0 DSP, 1 ARM */

/* functions */
ushort crc16_modbus(byte *data, ushort len);
void modbus_fc03_read_holding(uchar *req);
void modbus_fc04_read_input(uchar *req);
void modbus_fc06_write_reg(uchar *req);
void modbus_fc16_write_regs(int unused_start, int unused_count, uchar *reply, uchar *req);
void modbus_fill_battery_regs(uchar n);
void modbus_fill_bcu_regs();
void modbus_fill_slave30_regs();
void modbus_slave_process(uchar *req);
void systick_disable();
void systick_int_disable();
void task_modbus_rs485();

#endif
