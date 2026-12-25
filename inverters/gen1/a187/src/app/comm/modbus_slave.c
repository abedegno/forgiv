// clang-format off
/* at: crc16_modbus 0x08017D0C, systick_int_disable 0x08017D3E, systick_disable 0x08017D50, modbus_fc16_write_regs 0x0801825E, modbus_fc06_write_reg 0x08019EDE, modbus_fill_battery_regs 0x0801BADE, modbus_fill_bcu_regs 0x0801C11C, modbus_fill_slave30_regs 0x0801C43C, modbus_fc04_read_input 0x0801C744, modbus_fc03_read_holding 0x0801D252, modbus_slave_process 0x0801DE6E, task_modbus_rs485 0x0801ED6C */
/* at: modbus_no_reply 0x20000066, modbus_rx_byte 0x20000080, modbus_rx_idle 0x20000088, modbus_crc 0x20000094, modbus_ir_slave 0x20000096, modbus_batt_index 0x20000098, adc_rms_ch0 0x20000174, modbus_ir243_value 0x20000176, save_req_pending 0x200001CA, inv_run_mode 0x200001D0, i_rms_ch5 0x200001DE, bus_p_voltage 0x200001FC, autotest_step 0x20000268, autotest_count 0x2000026A, autotest_trip_time 0x2000026C, autotest_time_limit 0x20000270, autotest_trip_value 0x20000272, autotest_test_value 0x20000274, autotest_limit_value 0x20000276, autotest_result 0x2000027A, fault_ac_readback 0x2000027C, sys_mode 0x200002EE, charge_status 0x200002F1, dsp_warning_word 0x200002F2, batt_voltage 0x200002F8, batt_soc 0x200002FE, batt_capacity_bms 0x20000300, bus_hv_voltage 0x20000304, modbus_src 0x20000327, usb_cdc_timer 0x2000032C, p_inverter_out 0x2000033C, p_battery 0x20000340, p_load_demand 0x20000378, modbus_usb_wait 0x200003F0, meter_link_state 0x200003F2, bms_packs_online 0x20000406, modbus_rx_buf 0x20000FEA, modbus_tx_buf 0x20001117, modbus_unused_records 0x2000191C, dsp_fault_words 0x20001E6E, modbus_err_reply 0x2000006A, cfg_changed_flags 0x200001C0, grid_country 0x200001CD, hr31_value 0x200001CE, pv1_power 0x2000020C, pv2_power 0x20000210, modbus_rx_idx 0x2000023E, modbus_req_len 0x20000240, modbus_reply_len 0x20000242, auto_test_state 0x20000267, eeprom_dirty 0x20000280, rtc_time 0x200002AF, peek_chip 0x2000030B, peek_addr 0x2000030E, rtc_set_pending 0x20000328, batt_cal_request 0x200003F3, bms_hr3_request 0x20000405, force_state_hr329 0x2000041C, bms_charge_limit_a 0x2000041D, bms_discharge_limit_a 0x2000041E, bms_restart_request 0x20000410, os_task_dly_idx 0x200004F0, modbus_reg_buf 0x200005AC, bms_modules 0x200006D8, event_log 0x20000EF0, modbus_reply 0x200011AE, fault_log 0x200018EF, cfg_settings 0x200019E6, cfg_serial_and_settings 0x200019F9, cal_gains 0x20001AAF, energy_totals 0x20001AE7, task_tbl 0x2000649C */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* modbus_slave.c: the Modbus RTU slave that the app, the cloud and GivTCP talk to, on two
   transports: RS485 on USART3 (task_modbus_rs485) and USB CDC to the WiFi/LAN dongle (received
   in usbh_cdc_core.c, which calls modbus_slave_process through UserCb).

   Entry points: task_modbus_rs485 (task 3); modbus_slave_process (both transports); crc16_modbus
   (used by the whole application: EEPROM blocks, DSP frames, meters).
   Data: the CRC tables crc16_tbl_hi/lo (flash); modbus_rx_buf, modbus_reply, modbus_tx_buf,
   modbus_reg_buf (one 60-register window, built for each read) and the meter readings (meter1_*,
   meter2_* in meter.h).
   Neighbours: everything whose settings it writes: board.c (defaults, grid limits),
   control/monitor.c (calib_table_defaults), drivers/rtc.c (RTC_Set), the settings blocks in
   settings.h; control/measure.c (bms_modules, the pack records it serves).

   The energy meters are on the same RS485 port, and this file is their Modbus master too
   (task_modbus_rs485 asks, meter_rx_frame takes the answers).

   Frames, as the code reads and writes them:

     request FC3/4/6:     [slave][fc][start or register, 2][count or value, 2][CRC, 2]
     request FC16:        [slave][fc][start, 2][count, 2][count x 2 data][CRC, 2]  (no byte count)
     reply:               [slave][fc][10-byte inverter serial][start, 2][count, 2][data][CRC]
     error reply:         the same 16-byte header with fc | 0x80, then the CRC

   Slaves answered: the inverter's own address (HR30), 0, 0x30-0x37; on RS485 the task only takes
   first bytes HR30, 0 and 0x31-0x37 as requests, and 1 and 2 as meter answers. A read may not
   cross a multiple of 60 registers. Register map (reads):

     HR0-59      identity, versions, clock, main settings
     HR60-119    grid limits, slots and battery settings
     HR120-179   power-quality settings; HR180-299 zeros
     HR300-359   more settings (HR300-318) and HR329
     IR0-59      the main measurements and energy counters
     IR60-119    per slave: 0x30 system, 0x31 battery unit, 0x32-0x36 packs 1-5
     IR120-179   13 records from modbus_unused_records (never written: always zero)
     IR180-239   DSP fault words (IR217-224) and DSP page 4 values
     IR240-299   RMS values and calibration offsets

   name: likely (map/filenames.tsv). The file is above MDK-Lite's 32 KB link limit, so the
   gate proves it by placing armcc's own object (tools/objplace.py). */
#define OWN_fault_flags /* match: declared below as int, not the header's ushort */
#include "../../include/firmware_types.h"
#include "../../include/stdperiph_types.h"
#include "../../include/a187_types.h"
#include "../../include/battery.h"
#include "../../include/board.h"
#include "../../include/clib.h"
#include "../../include/dsp_link.h"
#include "../../include/eeprom.h"
#include "../../include/energy.h"
#include "../../include/faults.h"
#include "../../include/measure.h"
#include "../../include/meter.h"
#include "../../include/modbus.h"
#include "../../include/rtc.h"
#include "../../include/schedule.h"
#include "../../include/settings.h"
#include "../../include/stdperiph.h"
#include "../../include/sys.h"
#include "../../include/tasks.h"
#include "../../include/uart.h"
#include "../../include/usb.h"

extern int fault_flags;

/* auchCRCHi */
const uchar crc16_tbl_hi[256] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40};
/* auchCRCLo */
const uchar crc16_tbl_lo[256] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7, 0x05, 0xC5, 0xC4, 0x04,
    0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E, 0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8,
    0xD8, 0x18, 0x19, 0xD9, 0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3, 0x11, 0xD1, 0xD0, 0x10,
    0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32, 0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4,
    0x3C, 0xFC, 0xFD, 0x3D, 0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF, 0x2D, 0xED, 0xEC, 0x2C,
    0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26, 0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0,
    0xA0, 0x60, 0x61, 0xA1, 0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB, 0x69, 0xA9, 0xA8, 0x68,
    0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA, 0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C,
    0xB4, 0x74, 0x75, 0xB5, 0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97, 0x55, 0x95, 0x94, 0x54,
    0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E, 0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98,
    0x88, 0x48, 0x49, 0x89, 0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83, 0x41, 0x81, 0x80, 0x40};

/* CRC16/MODBUS (polynomial 0xA001 reflected, start 0xFFFF) by the two classic tables. The result
   has the first byte to send in its low byte: callers that store "crc, crc >> 8" send the
   standard order, callers that store "crc >> 8, crc" (the DSP link) send it
   high byte first. */
ushort crc16_modbus(byte *data, ushort len) {
    uint table_idx;
    uint crc_hi;
    uchar crc_lo;

    crc_hi = 0xff;
    crc_lo = 0xff;
    while (len--) {
        table_idx = *data++ ^ crc_lo;
        crc_lo = crc16_tbl_hi[table_idx] ^ crc_hi;
        crc_hi = (uint)crc16_tbl_lo[table_idx];
    }
    return crc_lo | crc_hi << 8;
}

/* Clears TICKINT in SysTick CTRL (before the jump to the bootloader, HR164). */
void systick_int_disable() {

    *(volatile uint *)SYSTICK_CTRL_ADDR = *(volatile uint *)SYSTICK_CTRL_ADDR & 0xfffffffd;
    return;
}

/* Clears ENABLE in SysTick CTRL (before the jump to the bootloader, HR164). */
void systick_disable() {

    *(volatile uint *)SYSTICK_CTRL_ADDR = *(volatile uint *)SYSTICK_CTRL_ADDR & 0xfffffffe;
    return;
}

/* Judges the direction of the one meter of HR7 = 1 (task_measure calls it while HR43 bit 0 is
   clear, read from source). Not in run mode 1: 100 passes in a row with the meter below -2000
   (meter1_p_active) turn the reverse bit of meter 1 (HR48 or HR49, by HR47) round; a reading above
   1000 is meant to accept the direction, but that arm counts one counter and tests the other, which
   it has just set to 0, so it never ends the check. HR43 bit 1 (meter 2 judged) is set on every
   call. */
void meter_dir_judge_single() {

    cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER2_DIR_JUDGED;
    if (inv_run_mode != RUN_NORMAL) {
        if (meter1_p_active < -2000) {
            meter_dir1_minus_ticks = meter_dir1_minus_ticks + 1;
            if (meter_dir1_minus_ticks >= 100) {
                meter_dir1_minus_ticks = 0;
                if (cfg_settings.meter_type == 1) {
                    if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                        cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir & 0xf0;
                    } else if ((cfg_settings.reverse_115_meter_dir & 1) == 0) {
                        cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir | 1;
                    }
                } else if (cfg_settings.meter_type == 0) {
                    if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                        cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir & 0xf0;
                    } else if ((cfg_settings.reverse_418_meter_dir & 1) == 0) {
                        cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir | 1;
                    }
                }
                cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER1_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else if (meter1_p_active > 1000) {
            meter_dir1_minus_ticks = 0;
            meter_dir1_plus_ticks = meter_dir1_plus_ticks + 1;
            if (meter_dir1_minus_ticks >= 100) {
                meter_dir1_minus_ticks = 0;
                cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER1_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        }
    }
}

/* The same for two meters (HR7 = 2). Meter 1 is judged outside run mode 1, by its own sign.
   Meter 2 is judged in run mode 1, against the DSP's inverter power less the EPS power: 100
   passes with the two of opposite sign (meter 2 beyond 2000, the difference beyond 1500) turn
   its reverse bit (0x10) round, 100 passes with the same sign accept it (HR43 bit 1). */
void meter_dir_judge_dual() {

    if ((cfg_settings.meter_dir_judged & METER1_DIR_JUDGED) == 0 && inv_run_mode != RUN_NORMAL) {
        if (meter1_p_active < -2000) {
            meter_dir2_m1_minus_ticks = meter_dir2_m1_minus_ticks + 1;
            if (meter_dir2_m1_minus_ticks >= 100) {
                meter_dir2_m1_minus_ticks = 0;
                if (cfg_settings.meter_type == 1) {
                    if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                        cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir & 0xf0;
                    } else if ((cfg_settings.reverse_115_meter_dir & 1) == 0) {
                        cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir | 1;
                    }
                } else if (cfg_settings.meter_type == 0) {
                    if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                        cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir & 0xf0;
                    } else if ((cfg_settings.reverse_418_meter_dir & 1) == 0) {
                        cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir | 1;
                    }
                }
                cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER1_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else if (meter1_p_active > 1000) {
            meter_dir2_m1_minus_ticks = 0;
            if (meter_dir2_m1_plus_ticks++ >= 100) {
                meter_dir2_m1_plus_ticks = 0;
                cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER1_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        }
    }
    if ((cfg_settings.meter_dir_judged & METER2_DIR_JUDGED) != METER2_DIR_JUDGED && inv_run_mode == RUN_NORMAL) {
        if (meter2_p_active < -2000) {
            if (p_inverter_dsp - p_eps_backup > 1500) {
                meter_dir2_m2_flip_ticks = meter_dir2_m2_flip_ticks + 1;
                if (meter_dir2_m2_flip_ticks >= 100) {
                    meter_dir2_m2_flip_ticks = 0;
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir & 0xf;
                        } else if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0) {
                            cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir | 0x10;
                        }
                    } else if (cfg_settings.meter_type == 0) {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir & 0xf;
                        } else if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0) {
                            cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir | 0x10;
                        }
                    }
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                    cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER2_DIR_JUDGED;
                }
            } else if (p_inverter_dsp - p_eps_backup < -1500) {
                if (meter_dir2_m2_ok_ticks++ >= 100) {
                    meter_dir2_m2_ok_ticks = 0;
                    cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER2_DIR_JUDGED;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                meter_dir2_m2_flip_ticks = 0;
                meter_dir2_m2_ok_ticks = 0;
            }
        } else if (meter2_p_active > 2000) {
            if (p_inverter_dsp - p_eps_backup < -1500) {
                meter_dir2_m2_flip_ticks = meter_dir2_m2_flip_ticks + 1;
                if (meter_dir2_m2_flip_ticks >= 100) {
                    meter_dir2_m2_flip_ticks = 0;
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir & 0xf;
                        } else if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0) {
                            cfg_settings.reverse_115_meter_dir = cfg_settings.reverse_115_meter_dir | 0x10;
                        }
                    } else if (cfg_settings.meter_type == 0) {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir & 0xf;
                        } else if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0) {
                            cfg_settings.reverse_418_meter_dir = cfg_settings.reverse_418_meter_dir | 0x10;
                        }
                    }
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                    cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER2_DIR_JUDGED;
                }
            } else if (p_inverter_dsp - p_eps_backup > 1500) {
                if (meter_dir2_m2_ok_ticks++ >= 100) {
                    meter_dir2_m2_ok_ticks = 0;
                    cfg_settings.meter_dir_judged = cfg_settings.meter_dir_judged | METER2_DIR_JUDGED;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                meter_dir2_m2_flip_ticks = 0;
                meter_dir2_m2_ok_ticks = 0;
            }
        }
    }
}

/* match: SETTINGS_SERIAL.t[i][j] is cfg_settings.inverter_serial[i][j]; written as that field the
   bytes differ */
#define SETTINGS_SERIAL (*(struct settings_serial_view *)&cfg_settings)
#define NVIC ((nvic_t *)NVIC_ISER_ADDR)
/* Function 16: writes count registers from start, each through the same checks as
   modbus_fc06_write_reg (see there for the register rules). Three registers differ: HR51 takes up
   to 50 here and up to 60 by FC6; HR317 takes any value below 0x8000 and uses bit 0; HR167 can only
   be written by FC6 (here it is accepted and nothing is stored). The values are taken from bytes
   6 + 2i (there is no byte count); the index stops at byte 150, so a write of more
   than 73 registers repeats byte 150 for the rest. The first refused register stops the write
   (the ones before it stay written) and the reply becomes the 0x90 error. The count is the
   request's own, not the one modbus_slave_process capped at 100. */
void modbus_fc16_write_regs(int unused_start, int unused_count, uchar *reply, uchar *req) {
    int reg_addr = 0;
    int reg_count = 0;
    ushort reg_value = 0;
    ushort reg_idx = 0;
    int value_hi = 0;
    int value_lo = 0;
    ushort crc = 0;
    int write_error = 0;
    uchar i = 0;
    int byte_hi_idx = 0;
    int byte_lo_idx = 0;
    int clear_len;
    uchar *clear_data;

    for (i = 0; i < 0xa; i++) {
        reply[2 + i] = cfg_settings.inverter_serial[0][i];
    }
    for (i = 0; i < 4; i++) {
        reply[0xc + i] = (req + 2)[i];
    }
    reg_count = req[4];
    reg_count = req[5] | reg_count << 8;
    reg_addr = req[2];
    reg_addr = req[3] | reg_addr << 8;
    value_hi = req[6];
    value_lo = req[7];
    reg_value = req[6];
    reg_value = req[7] | reg_value << 8;
    for (reg_idx = 1; reg_idx <= reg_count && write_error == 0; reg_idx++) {
        switch (reg_addr) {
        case 0:
            break;
        case HR_INVERTER_MODULE_H:
            cfg_settings.inverter_module_h = reg_value;
            eeprom_dirty = EE_SETTINGS + EE_HEADER;
            break;
        case HR_INVERTER_MODULE_L:
            if (0x10 > (int)((uint)reg_value >> 8) && (uchar)reg_value <= MODULE_5K0) {
                cfg_settings.inverter_module_l = reg_value;
                cfg_load_defaults(1);
                eeprom_dirty = eeprom_dirty | (EE_SETTINGS + EE_HEADER);
                cfg_changed_flags = cfg_changed_flags | 1;
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_AMMETER:
            if (reg_value <= 2) {
                cfg_settings.enable_ammeter = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case 13:
            SETTINGS_SERIAL.t[0][0] = (uint)reg_value >> 8;
            SETTINGS_SERIAL.t[0][1] = reg_value;
            break;
        case 14:
            SETTINGS_SERIAL.t[1][0] = (uint)reg_value >> 8;
            SETTINGS_SERIAL.t[1][1] = reg_value;
            break;
        case 15:
            SETTINGS_SERIAL.t[2][0] = (uint)reg_value >> 8;
            SETTINGS_SERIAL.t[2][1] = reg_value;
            break;
        case 16:
            SETTINGS_SERIAL.t[3][0] = (uint)reg_value >> 8;
            SETTINGS_SERIAL.t[3][1] = reg_value;
            break;
        case 17:
            SETTINGS_SERIAL.t[4][0] = (uint)reg_value >> 8;
            SETTINGS_SERIAL.t[4][1] = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            break;
        case HR_ENABLE_CHARGE_TARGET:
            if (reg_value <= 1) {
                cfg_settings.enable_charge_target = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PEEK_CHIP:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 1) {
                peek_chip[0] = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_PEEK_ADDR:
            if (reg_value >= 0xc000 && reg_value <= 0xe000 && peek_chip[0] == 0) {
                peek_addr = reg_value;
            } else {
                if (reg_value >= 0 && reg_value < 0x10000 && peek_chip[0] == 1) {
                    peek_addr = reg_value;
                } else {
                    write_error = 1;
                }
            }
            break;
        case HR_GRID_PORT_MAX_POWER:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0xea60) {
                cfg_settings.grid_port_max_power = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_POWER_MODE:
            if (reg_value <= 1) {
                cfg_settings.battery_power_mode = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_60HZ_FREQ_MODE:
            if (reg_value <= 1) {
                cfg_settings.enable_60hz_freq_mode = reg_value;
                grid_load_country_limits();
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_SOC_FORCE_ADJUST:
            if (reg_value <= 7 && cfg_settings.battery_type == BATT_BMS) {
                if (reg_value > 0) {
                    cfg_settings.soc_force_adjust =
                        cfg_settings.soc_force_adjust | (uchar)reg_value;
                } else {
                    cfg_settings.soc_force_adjust = reg_value;
                }
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_MODBUS_ADDRESS:
            if (reg_value > 0 && reg_value <= 0xff) {
                cfg_settings.modbus_address = reg_value;
                eeprom_dirty = eeprom_dirty | (EE_SETTINGS + EE_HEADER);
            } else {
                write_error = 1;
            }
            break;
        case 31:
            if (reg_value < 5) {
                hr31_value = reg_value;
                cfg_settings.hr31 = cfg_settings.hr31 & 0xf;
                cfg_settings.hr31 = cfg_settings.hr31 | 0xf0 & hr31_value << 4;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_USER_CODE:
            if (reg_value <= 0x80) {
                cfg_settings.user_code = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_YEAR:
            rtc_set_pending = 1;
            if (reg_value > 0 && reg_value <= 0x2710) {
                if (reg_value <= 0x63) {
                    rtc_time.year = reg_value;
                } else {
                    rtc_time.year = reg_value - 0x7d0;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_MONTH:
            if (reg_value > 0 && reg_value <= 0xc) {
                rtc_time.month = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_DAY:
            if (rtc_time.month == 1 || rtc_time.month == 3 || rtc_time.month == 5 ||
                rtc_time.month == 7 || rtc_time.month == 8 || rtc_time.month == 0xa ||
                rtc_time.month == 0xc) {
                if (reg_value > 0 && reg_value <= 0x1f) {
                    rtc_time.date = reg_value;
                } else {
                    write_error = 1;
                }
            } else {
                if (rtc_time.month == 4 || rtc_time.month == 6 || rtc_time.month == 9 ||
                    rtc_time.month == 0xb) {
                    if (reg_value > 0 && reg_value <= 0x1e) {
                        rtc_time.date = reg_value;
                    } else {
                        write_error = 1;
                    }
                } else {
                    if ((rtc_time.year + 0x7d0) % 0x190 == 0 ||
                        ((rtc_time.year + 0x7d0) % 4 == 0 && (rtc_time.year + 0x7d0) % 0x64 != 0)) {
                        if (reg_value > 0 && reg_value <= 0x1d) {
                            rtc_time.date = reg_value;
                        } else {
                            write_error = 1;
                        }
                    } else {
                        if (reg_value > 0 && reg_value <= 0x1c) {
                            rtc_time.date = reg_value;
                        } else {
                            write_error = 1;
                        }
                    }
                }
            }
            break;
        case HR_HOUR:
            if (reg_value <= 0x17) {
                rtc_time.hour = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_MINUTE:
            if (reg_value <= 0x3b) {
                rtc_time.min = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_SECOND:
            if (reg_value <= 0x3b) {
                rtc_time.sec = reg_value;
            } else {
                write_error = 1;
            }
            RTC_EnterConfigMode();
            RTC_WaitForLastTask();
            RTC_Set(rtc_time.year + 0x7d0, rtc_time.month, rtc_time.date, rtc_time.hour,
                    rtc_time.min, rtc_time.sec);
            RTC_ExitConfigMode();
            BKP_WriteBackupRegister(4, 0xa5a5);
            rtc_set_pending = 0;
            break;
        case HR_ENABLE_DRM_RJ45:
            if (reg_value <= 1) {
                cfg_settings.enable_drm_rj45 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_REVERSE_CT_CLAMP:
            if (reg_value <= 3) {
                cfg_settings.enable_reverse_ct_clamp = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_DISCHARGE_SLOT_2_START:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.discharge_slot_2_start = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_DISCHARGE_SLOT_2_END:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.discharge_slot_2_end = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case 46:
            break;
        case HR_METER_TYPE:
            if (reg_value < 2) {
                cfg_settings.meter_type = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_REVERSE_115_METER_DIR:
            if (reg_value <= 0x11) {
                cfg_settings.reverse_115_meter_dir = reg_value;
                cfg_settings.meter_dir_judged = METER1_DIR_JUDGED + METER2_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                if (reg_value == 0xaa) {
                    cfg_settings.meter_dir_judged = 0;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                } else {
                    write_error = 1;
                }
            }
            break;
        case HR_REVERSE_418_METER_DIR:
            if (reg_value <= 0x11) {
                cfg_settings.reverse_418_meter_dir = reg_value;
                cfg_settings.meter_dir_judged = METER1_DIR_JUDGED + METER2_DIR_JUDGED;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                if (reg_value == 0xaa) {
                    cfg_settings.meter_dir_judged = 0;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                } else {
                    write_error = 1;
                }
            }
            break;
        case HR_ACTIVE_POWER_RATE:
            if (reg_value <= 0x64) {
                cfg_settings.active_power_rate = reg_value;
                cfg_settings.freq_stage_sel = FREQ_STAGES_OUTER;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_REACTIVE_POWER_RATE:
            if (reg_value <= 0x32) {
                cfg_settings.reactive_power_rate = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_POWER_FACTOR:
            if (reg_value <= 0x4e20) {
                cfg_settings.power_factor = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_INVERTER_STATE:
            if ((uchar)reg_value == 0) {
                cfg_settings.inverter_state = 0;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                if ((uchar)reg_value == 1) {
                    cfg_settings.inverter_state = 1;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                } else {
                    write_error = 1;
                }
            }
            if ((reg_value & 0xff00) == 0x100) {
                cfg_settings.f09 = 1;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                if ((reg_value & 0xff00) == 0) {
                    cfg_settings.f09 = 0;
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                } else {
                    write_error = 1;
                }
            }
            break;
        case HR_BATTERY_TYPE:
            if (reg_value <= 1) {
                cfg_settings.battery_type = reg_value;
                if (cfg_settings.battery_type == BATT_NO_BMS) {
                    cfg_settings.soc_force_adjust = CALIB_OFF;
                    cfg_settings.battery_charge_limit = 0x14;
                    cfg_settings.enable_auto_judge_battery_type = 0;
                } else {
                    if (cfg_settings.battery_type == BATT_BMS) {
                        cfg_settings.battery_charge_limit = 0x32;
                    }
                }
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_CAPACITY:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x2710) {
                cfg_settings.battery_capacity = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_DISCHARGE_SLOT_1_START:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.discharge_slot_1_start = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_DISCHARGE_SLOT_1_END:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.discharge_slot_1_end = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_AUTO_JUDGE_BATTERY_TYPE:
            if (reg_value <= 1) {
                cfg_settings.enable_auto_judge_battery_type = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_DISCHARGE:
            if (reg_value <= 1) {
                cfg_settings.enable_discharge = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_V_PV_INPUT_START:
            if (reg_value >= 0x320 && reg_value <= 0x2710) {
                cfg_settings.v_pv_input_start = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_INVERTER_START_TIME:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x258) {
                cfg_settings.inverter_start_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_INVERTER_RESTART_DELAY:
            if (reg_value <= 0x384) {
                cfg_settings.inverter_restart_delay = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_LOW_OUT:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_low_out = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_HIGH_OUT:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_high_out = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_LOW_OUT:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_low_out = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_HIGH_OUT:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_high_out = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_LOW_OUT_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.v_ac_low_out_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_HIGH_OUT_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.v_ac_high_out_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_LOW_OUT_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.f_ac_low_out_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_HIGH_OUT_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.f_ac_high_out_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_LOW_IN:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_low_in = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_HIGH_IN:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_high_in = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_LOW_IN:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_low_in = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_HIGH_IN:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_high_in = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_LOW_IN_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.v_ac_low_in_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_HIGH_IN_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.v_ac_high_in_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_LOW_IN_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.f_ac_low_in_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_HIGH_IN_TIME:
            if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
                cfg_settings.f_ac_high_in_time = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_LOW_C:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_low_c = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_AC_HIGH_C:
            if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
                cfg_settings.v_ac_high_c = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_LOW_C:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_low_c = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_F_AC_HIGH_C:
            if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
                cfg_settings.f_ac_high_c = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_V_10_MIN_PROTECTION:
            if (reg_value <= 0xbb8) {
                cfg_settings.v_10_min_protection = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_CHARGE_SLOT_1_START:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.charge_slot_1_start = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_CHARGE_SLOT_1_END:
            if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
                cfg_settings.charge_slot_1_end = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_ENABLE_CHARGE:
            if (reg_value <= 1) {
                cfg_settings.enable_charge = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_LOW_VOLTAGE_LIMIT:
            if (reg_value <= 0xffdc) {
                cfg_settings.battery_low_voltage_limit = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_HIGH_VOLTAGE_LIMIT:
            if (reg_value <= 0xffdc) {
                cfg_settings.battery_high_voltage_limit = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_GRID_IMPORT_LIMIT_AMPS:
            if (reg_value <= 0xc8 && reg_value >= 0x28) {
                cfg_settings.grid_import_limit_amps = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_IMPORT_LIMIT_ON:
            if (reg_value <= 1) {
                cfg_settings.import_eps_flags = cfg_settings.import_eps_flags & ~IMPORT_LIMIT_ON | (reg_value & 1) << 6;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_NIGHT_CHARGE_MINUTES:
            if (reg_value <= 0x64) {
                cfg_settings.night_charge_minutes = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BMS_FULL_POLL:
            if (reg_value <= 0x64) {
                cfg_settings.bms_full_poll = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_SOC_RESERVE:
            if (reg_value <= 0xc8) {
                cfg_settings.battery_soc_reserve = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_CHARGE_LIMIT:
            if (reg_value <= 0xfa) {
                cfg_settings.battery_charge_limit = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_DISCHARGE_LIMIT:
            if (reg_value <= 0xfa) {
                cfg_settings.battery_discharge_limit = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_FAULT_LED_ENABLE:
            if (reg_value <= 1) {
                cfg_settings.fault_led_enable = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATTERY_DISCHARGE_MIN_POWER_RESERVE:
            if (reg_value <= 0x64) {
                cfg_settings.battery_discharge_min_power_reserve = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_ISLAND_DETECT_ENABLE:
            if (reg_value <= 1) {
                cfg_settings.island_detect_enable = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_CHARGE_TARGET_SOC:
            if (reg_value <= 0x64) {
                cfg_settings.charge_target_soc = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_FREQ_STAGE_SEL:
            if (reg_value <= 0xff) {
                cfg_settings.freq_stage_sel = reg_value;
                if (reg_value == 1) {
                    cfg_settings.freq_stage_sel = FREQ_STAGES_BOTH;
                }
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 2;
            }
            break;
        case HR_REACTIVE_POWER_MODE:
            if (reg_value <= 0xa) {
                cfg_settings.reactive_power_mode = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_OFR_DROOP:
            if (reg_value >= 0x14 && reg_value <= 0x64) {
                cfg_settings.ofr_droop = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_FAST_TRIP_ON:
            if (reg_value <= 1) {
                fast_trip_on = reg_value;
                write_error = 0;
            } else {
                write_error = 2;
            }
            break;
        case HR_FREQ_RESPONSE_MODE:
            if (reg_value <= 1) {
                cfg_settings.freq_response_mode = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case 126:
            if (reg_value > 1) {
                write_error = 1;
            }
            break;
        case HR_START_AUTO_TEST:
            if (reg_value == 1 && grid_country == GRID_CODE_ITALY) {
                auto_test_state = 1;
                write_error = 0;
            } else {
                write_error = 2;
            }
            break;
        case 128:
            if (reg_value <= 1) {
                cfg_settings.hr128 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_SAVE_REACTIVE_SETTINGS:
            if (reg_value == 1) {
                cfg_settings.save_reactive_settings = 1;
            } else {
                if (reg_value == 0) {
                    cfg_settings.save_reactive_settings = 0;
                } else {
                    write_error = 1;
                }
            }
            break;
        case HR_PF_CURVE_P1:
            if (reg_value > 0 && reg_value <= 0x12c) {
                cfg_settings.pf_curve_p1 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_PF1:
            if (reg_value > 0 && reg_value <= 0xc350) {
                cfg_settings.pf_curve_pf1 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_P2:
            if (reg_value > 0 && reg_value <= 0x12c) {
                cfg_settings.pf_curve_p2 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_PF2:
            if (reg_value > 0 && reg_value <= 0xc350) {
                cfg_settings.pf_curve_pf2 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_P3:
            if (reg_value > 0 && reg_value <= 0x12c) {
                cfg_settings.pf_curve_p3 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_PF3:
            if (reg_value > 0 && reg_value <= 0xc350) {
                cfg_settings.pf_curve_pf3 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_P4:
            if (reg_value > 0 && reg_value <= 0x12c) {
                cfg_settings.pf_curve_p4 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_PF_CURVE_PF4:
            if (reg_value > 0 && reg_value <= 0xc350) {
                cfg_settings.pf_curve_pf4 = reg_value;
                if (cfg_settings.save_reactive_settings == 1) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_V_HIGH1:
            if (reg_value <= 0xbb8) {
                cfg_settings.qu_v_high1 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_V_HIGH2:
            if (reg_value <= 0xbb8) {
                cfg_settings.qu_v_high2 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_V_LOW1:
            if (reg_value <= 0xbb8) {
                cfg_settings.qu_v_low1 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_V_LOW2:
            if (reg_value <= 0xbb8) {
                cfg_settings.qu_v_low2 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_LOCK_IN_P:
            if (reg_value <= 0x64) {
                cfg_settings.qu_lock_in_p = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_QU_LOCK_OUT_P:
            if (reg_value <= 0x64) {
                cfg_settings.qu_lock_out_p = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_PFP_LOCK_IN_V:
            if (reg_value <= 0xbb8) {
                cfg_settings.pfp_lock_in_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_PFP_LOCK_OUT_V:
            if (reg_value <= 0xbb8) {
                cfg_settings.pfp_lock_out_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_CLEAR_COUNTERS:
            if (reg_value == 1) {
                clear_len = 0x7d;
                clear_data = (uchar *)&energy_totals;
                for (i = 0; i < clear_len; i++) {
                    clear_data[i] = 0;
                }
                clear_len = 0x2d;
                clear_data = &fault_log[0];
                for (i = 0; i < clear_len; i++) {
                    clear_data[i] = 0;
                }
                for (i = 0; i < 0xfa; i++) {
                    event_log[i] = 0;
                }
                eeprom_dirty = eeprom_dirty | (EE_GAINS + EE_EVENTS + EE_ENERGY);
            } else {
                write_error = 1;
            }
            break;
        case HR_FACTORY_RESET:
            if (reg_value == 1 || reg_value == 2) {
                clear_len = 0x7d;
                clear_data = (uchar *)&energy_totals;
                for (i = 0; i < clear_len; i++) {
                    clear_data[i] = 0;
                }
                clear_len = 0x2d;
                clear_data = &fault_log[0];
                for (i = 0; i < clear_len; i++) {
                    clear_data[i] = 0;
                }
                for (i = 0; i < 0xfa; i++) {
                    event_log[i] = 0;
                }
                cfg_load_defaults(1);
                if (reg_value == 2) {
                    calib_table_defaults();
                }
                eeprom_dirty = eeprom_dirty | EE_ALL;
                cfg_changed_flags = cfg_changed_flags | 1;
            } else {
                if (reg_value == 3) {
                    calib_table_defaults();
                    eeprom_dirty = eeprom_dirty | EE_GAINS;
                } else {
                    if (reg_value == 0x64) {
                        cfg_changed_flags = cfg_changed_flags | 1;
                    } else {
                        if (reg_value != 0x65) {
                            write_error = 1;
                        }
                    }
                }
            }
            break;
        case 164:
            if (*req != 0) {
                if (reg_value == 1) {
                    led_set(1, 0);
                    led_set(2, 0);
                    systick_int_disable();
                    systick_disable();
                    NVIC->ICER[0] = 0xffffffff;
                    NVIC->ICER[1] = 0xffffffff;
                    NVIC_SetVectorTable(0x8000000, 0);
                    ((code *)*(volatile uint *)0x2c)();
                } else {
                    if (reg_value == 0x100) {
                        os_task_delay((uchar)os_task_dly_idx, 0x12c, 5);
                        task_tbl[TASK_DSP_RX].period = 0;
                        task_tbl[TASK_DSP_TX].period = 0;
                        while (1) {
                        }
                    }
                    write_error = 1;
                }
            }
            break;
        case HR_RAM_ONLY_WRITES:
            if (reg_value <= 1 && cfg_settings.ram_only_writes != reg_value) {
                cfg_settings.ram_only_writes = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case 167:
            break;
        case 168:
            break;
        case 169:
            break;
        case 170:
            break;
        case 171:
            break;
        case HR_BATT_CAL_REQUEST:
            if (reg_value <= 1) {
                batt_cal_request = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GRID_FUNC_BITS:
            if (reg_value <= 0xff) {
                cfg_settings.grid_func_bits = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case 177:
            if (reg_value <= 1) {
                cfg_settings.hr177 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_EXPORT_LIMIT_ON:
            if (reg_value <= 1) {
                cfg_settings.export_limit_on = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_LINE_RES_CHECK_ENABLE:
            if (reg_value <= 1) {
                cfg_settings.line_res_check_enable = reg_value;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
            break;
        case HR_BMS_HR3_REQUEST:
            if (reg_value <= 1) {
                bms_hr3_request = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_BMS_RESTART_REQUEST:
            if (reg_value <= 1) {
                bms_restart_request = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFR_DELAY:
            if (reg_value <= 0x7530) {
                cfg_settings.ofr_delay = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_Q_PT1_TAU:
            if (reg_value <= 0x7530) {
                cfg_settings.q_pt1_tau = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_POWER_RAMP_RATE_RECONNECT:
            if (reg_value >= 0xa && reg_value <= 0x7530) {
                cfg_settings.power_ramp_rate_reconnect = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFR_RECOVER_DELAY:
            if (reg_value <= 0x7530) {
                cfg_settings.ofr_recover_delay = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case 304:
            break;
        case HR_PV_MODE_CFG:
            if (reg_value <= 4) {
                cfg_settings.pv_mode_cfg = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_POWER_RAMP_RATE:
            if (reg_value >= 0xa && reg_value <= 0x7530) {
                cfg_settings.power_ramp_rate = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GRID_V_NOMINAL:
            if (reg_value > 0x7d0 && reg_value <= 0x960) {
                cfg_settings.grid_v_nominal = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATT_CHARGE_POWER_MAX:
            if (reg_value > 0x1f4 && reg_value <= 0x1770) {
                cfg_settings.batt_charge_power_max = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_BATT_CHARGE_CURRENT_MAX:
            if (reg_value >= 0xa && reg_value <= 0x50) {
                cfg_settings.batt_charge_current_max = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_CHARGE_TARGET_SOC_NOW:
            if (reg_value >= 0x14 && reg_value <= 0x64) {
                cfg_settings.charge_target_soc_now = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case 311:
            if (reg_value <= 2) {
                cfg_settings.hr311 = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case 312:
            if (reg_value <= 0x7530) {
                cfg_settings.hr312 = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_FORCE_CHARGE_PCT:
            if (reg_value >= 1 && reg_value <= 0x64) {
                cfg_settings.force_charge_pct = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_FORCE_DISCHARGE_PCT:
            if (reg_value >= 1 && reg_value <= 0x64) {
                cfg_settings.force_discharge_pct = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_FAST_TRIP_V_LOW:
            if (reg_value <= 0xc80) {
                cfg_settings.fast_trip_v_low = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_FAST_TRIP_V_HIGH:
            if (reg_value <= 0xc80) {
                cfg_settings.fast_trip_v_high = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_EPS_ENABLE:
            if (reg_value < 0x8000) {
                cfg_settings.import_eps_flags = cfg_settings.import_eps_flags & ~EPS_ENABLE | (reg_value & 1) << 0;
            } else {
                write_error = 1;
            }
            break;
        case HR_SCHED_WINDOW:
            if (reg_value <= 3) {
                cfg_settings.sched_window = reg_value;
                if (cfg_settings.ram_only_writes == 0) {
                    eeprom_dirty = eeprom_dirty | EE_SETTINGS;
                }
            } else {
                write_error = 1;
            }
            break;
        case HR_FORCE_STATE:
            if (reg_value <= 1) {
                force_state_hr329 = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_PV1_V:
            if (reg_value == GAIN_UNITY || cal_gains.gain_pv1_v == GAIN_UNITY) {
                cal_gains.gain_pv1_v = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_PV2_V:
            if (reg_value == GAIN_UNITY || cal_gains.gain_pv2_v == GAIN_UNITY) {
                cal_gains.gain_pv2_v = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_BUS_V:
            if (reg_value == GAIN_UNITY || cal_gains.gain_bus_v == GAIN_UNITY) {
                cal_gains.gain_bus_v = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_GRID_V:
            if (reg_value == GAIN_UNITY || cal_gains.gain_grid_v == GAIN_UNITY) {
                cal_gains.gain_grid_v = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_PV1_I:
            if (reg_value == GAIN_UNITY || cal_gains.gain_pv1_i == GAIN_UNITY) {
                cal_gains.gain_pv1_i = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_GAIN_PV2_I:
            if (reg_value == GAIN_UNITY || cal_gains.gain_pv2_i == GAIN_UNITY) {
                cal_gains.gain_pv2_i = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case 4106:
            if (reg_value == GAIN_UNITY || cal_gains.gain_hr4106 == GAIN_UNITY) {
                cal_gains.gain_hr4106 = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_PV_TOTAL_H:
            energy_totals.pv_total = reg_value << 0x10;
            break;
        case HR_PV_TOTAL_L:
            energy_totals.pv_total = energy_totals.pv_total & 0xffff0000 | (reg_value & 0xffff)
                                                                               << 0;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_BATT_DISCHARGE_TOTAL_H:
            energy_totals.batt_discharge_total = reg_value << 0x10;
            break;
        case HR_BATT_DISCHARGE_TOTAL_L:
            energy_totals.batt_discharge_total =
                energy_totals.batt_discharge_total & 0xffff0000 | (reg_value & 0xffff) << 0;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_BATT_CHARGE_TOTAL_H:
            energy_totals.batt_charge_total = reg_value << 0x10;
            break;
        case HR_BATT_CHARGE_TOTAL_L:
            energy_totals.batt_charge_total =
                energy_totals.batt_charge_total & 0xffff0000 | (reg_value & 0xffff) << 0;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_BATT_DISCHARGE_DAY:
            energy_totals.batt_discharge_day = energy_totals.batt_discharge_day & 0xff00 | (uchar)reg_value;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_BATT_CHARGE_DAY:
            energy_totals.batt_charge_day = energy_totals.batt_charge_day & 0xff00 | (uchar)reg_value;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_GAIN_POWER:
            if (reg_value == GAIN_UNITY || cal_gains.gain_power == GAIN_UNITY) {
                cal_gains.gain_power = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_INV_OUT_DAY:
            energy_totals.inv_out_day = reg_value;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_INV_OUT_TOTAL_H:
            energy_totals.inv_out_total = reg_value << 0x10;
            break;
        case HR_INV_OUT_TOTAL_L:
            energy_totals.inv_out_total =
                energy_totals.inv_out_total & 0xffff0000 | (reg_value & 0xffff) << 0;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_WORK_TIME_H:
            energy_totals.work_time = reg_value << 0x10;
            break;
        case HR_WORK_TIME_L:
            energy_totals.work_time = energy_totals.work_time & 0xffff0000 | (reg_value & 0xffff)
                                                                                 << 0;
            eeprom_dirty = eeprom_dirty | EE_ENERGY;
            break;
        case HR_GAIN_BATT_V:
            if (reg_value == GAIN_UNITY || cal_gains.gain_batt_v == GAIN_UNITY) {
                cal_gains.gain_batt_v = reg_value;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_PV1_V:
            if (reg_value == 0 || cal_gains.offset_pv1_v == 0) {
                cal_gains.offset_pv1_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_PV2_V:
            if (reg_value == 0 || cal_gains.offset_pv2_v == 0) {
                cal_gains.offset_pv2_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_BUS_V:
            if (reg_value == 0 || cal_gains.offset_bus_v == 0) {
                cal_gains.offset_bus_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_GRID_V:
            if (reg_value == 0 || cal_gains.offset_grid_v == 0) {
                cal_gains.offset_grid_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_PV1_I:
            if (reg_value == 0 || cal_gains.offset_pv1_i == 0) {
                cal_gains.offset_pv1_i = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_PV2_I:
            if (reg_value == 0 || cal_gains.offset_pv2_i == 0) {
                cal_gains.offset_pv2_i = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case 4363:
            if (reg_value == 0 || cal_gains.offset_hr4363 == 0) {
                cal_gains.offset_hr4363 = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_POWER:
            if (reg_value == 0 || cal_gains.offset_power == 0) {
                cal_gains.offset_power = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        case HR_OFFSET_BATT_V:
            if (reg_value == 0 || cal_gains.offset_batt_v == 0) {
                cal_gains.offset_batt_v = reg_value;
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                write_error = 1;
            }
            break;
        default:
            write_error = 1;
        }
        reg_addr = (ushort)(reg_addr + 1);
        byte_hi_idx = (ushort)((reg_idx + reg_idx) + 6);
        byte_lo_idx = (ushort)((reg_idx + reg_idx) + 7);
        if (byte_hi_idx > 0x96) {
            byte_hi_idx = 0x96;
        }
        if (byte_lo_idx > 0x96) {
            byte_lo_idx = 0x96;
        }
        value_hi = req[byte_hi_idx];
        value_lo = req[byte_lo_idx];
        reg_value = value_lo | value_hi << 8;
    }
    if (write_error == 0) {
        crc = crc16_modbus(reply, 0x10);
        reply[0x10] = crc;
        reply[0x11] = crc >> 8;
    } else {
        reply[1] = 0x90;
        crc = crc16_modbus(reply, 0x10);
        reply[0x10] = crc;
        reply[0x11] = crc >> 8;
        modbus_err_reply = 1;
    }
}
#undef SETTINGS_SERIAL
#undef NVIC

/* match: SETTINGS_SERIAL.t[i][j] is cfg_settings.inverter_serial[i][j]; written as that field the
   bytes differ */
#define SETTINGS_SERIAL (*(struct settings_serial_view *)&cfg_settings)
#define NVIC ((nvic_t *)NVIC_ISER_ADDR)
/* Function 6: writes one holding register. A value outside the register's range is refused with
   the 0x86 error reply (a few return code 2 instead, which also answers with the error). Writes
   set bits in eeprom_dirty; modbus_slave_process then asks task_monitor to save after 100
   passes. Groups, by register:

     1, 2       model and grid code; a valid HR2 reloads the defaults of block 1
     7          number of meters, 0 to 2
     13-17      the serial number, two characters each; only HR17 marks it for saving
     20, 26-33, 41-62, 94-116, 121-145   block 1 settings, each with its range. HR50 also sets
                HR121 to 0; HR51, 52, 122 and 130-137 are saved only while HR129 is 1
     23, 24     the peek: chip (0 DSP, 1 ARM) and address; HR25 then reads it
     35-40      the clock: HR35 starts a set (year 1-99 or 2000+), HR40 writes the RTC
     63-83      grid limits: the voltage and frequency ones go through cfg_limit_check, which
                accepts everything; the times must be 1..50000
     162        1: clear the energy counters, fault log and event log
     163        1/2: factory reset of block 1 (2 also the gains), 3: gains only, 100: only marks
                the energy block for saving (cfg_changed_flags), 101: accepted, does nothing
     164        1: jump to the bootloader (not for slave 0); 0x100: stop the DSP link and hang
     166        1 keeps most battery and schedule writes in RAM only (no EEPROM save)
     124, 175, 200, 201, 329   RAM only, not saved
     300-318    more block 1 settings. HR300-317 do not mark the block for saving, so they last
                only when something else saves block 1 before the next restart
     4097-4146  calibration gains (not marked for saving either) and energy counters (saved)
     4354-4378  calibration offsets (saved)
     46, 126, 168-171, 304   accepted, nothing stored

   The gain and offset rule: a gain may only change when it is 1.0 (0x400) now or is being set to
   1.0; an offset only when it is 0 now or is being set to 0. So a calibration must be reset
   before it can be changed. */
void modbus_fc06_write_reg(uchar *req) {
    ushort reg_value;
    uchar i;
    ushort crc;
    int clear_len;
    uchar *clear_data;
    int reg_addr;
    int write_error;

    write_error = 0;
    reg_addr = req[2];
    reg_addr = req[3] | reg_addr << 8;
    reg_value = req[4];
    reg_value = req[5] | reg_value << 8;
    for (i = 0; i < 0xa; i++) {
        modbus_reply[2 + i] = cfg_settings.inverter_serial[0][i];
    }
    for (i = 0; i < 4; i++) {
        modbus_reply[0xc + i] = *(req + 2 + i);
    }
    switch (reg_addr) {
    case 0:
        break;
    case HR_INVERTER_MODULE_H:
        cfg_settings.inverter_module_h = reg_value;
        eeprom_dirty = EE_SETTINGS + EE_HEADER;
        break;
    case HR_INVERTER_MODULE_L:
        if (0x10 > (int)((uint)reg_value >> 8) && (uchar)reg_value <= MODULE_5K0) {
            cfg_settings.inverter_module_l = reg_value;
            cfg_load_defaults(1);
            eeprom_dirty = eeprom_dirty | (EE_SETTINGS + EE_HEADER);
            cfg_changed_flags = cfg_changed_flags | 1;
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_AMMETER:
        if (reg_value <= 2) {
            cfg_settings.enable_ammeter = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 13:
        SETTINGS_SERIAL.t[0][0] = (uint)reg_value >> 8;
        SETTINGS_SERIAL.t[0][1] = reg_value;
        break;
    case 14:
        SETTINGS_SERIAL.t[1][0] = (uint)reg_value >> 8;
        SETTINGS_SERIAL.t[1][1] = reg_value;
        break;
    case 15:
        SETTINGS_SERIAL.t[2][0] = (uint)reg_value >> 8;
        SETTINGS_SERIAL.t[2][1] = reg_value;
        break;
    case 16:
        SETTINGS_SERIAL.t[3][0] = (uint)reg_value >> 8;
        SETTINGS_SERIAL.t[3][1] = reg_value;
        break;
    case 17:
        SETTINGS_SERIAL.t[4][0] = (uint)reg_value >> 8;
        SETTINGS_SERIAL.t[4][1] = reg_value;
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        break;
    case HR_ENABLE_CHARGE_TARGET:
        if (reg_value <= 1) {
            cfg_settings.enable_charge_target = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    /* HR23/HR24: the peek. HR23 chooses the chip (0 DSP, 1 ARM); HR24 is the address, 0xC000-0xE000
     for the DSP; for the ARM any value, read by modbus_fc03_read_holding at 0x20000000 + HR24. */
    case HR_PEEK_CHIP:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 1) {
            peek_chip[0] = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_PEEK_ADDR:
        if (reg_value >= 0xc000 && reg_value <= 0xe000 && peek_chip[0] == 0) {
            peek_addr = reg_value;
        } else {
            if (reg_value >= 0 && reg_value < 0x10000 && peek_chip[0] == 1) {
                peek_addr = reg_value;
            } else {
                write_error = 1;
            }
        }
        break;
    case HR_GRID_PORT_MAX_POWER:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0xea60) {
            cfg_settings.grid_port_max_power = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_POWER_MODE:
        if (reg_value <= 1) {
            cfg_settings.battery_power_mode = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_60HZ_FREQ_MODE:
        if (reg_value <= 1) {
            cfg_settings.enable_60hz_freq_mode = reg_value;
            grid_load_country_limits();
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    /* HR29 calibration stage: only with lithium (HR54 = 1); a non-zero value is ORed into the
       stored
     bits, 0 clears them. task_dsp_rx advances it from the DSP's warning bits. */
    case HR_SOC_FORCE_ADJUST:
        if (reg_value <= 7 && cfg_settings.battery_type == BATT_BMS) {
            if (reg_value > 0) {
                cfg_settings.soc_force_adjust = cfg_settings.soc_force_adjust | (uchar)reg_value;
            } else {
                cfg_settings.soc_force_adjust = reg_value;
            }
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_MODBUS_ADDRESS:
        if (reg_value > 0 && reg_value <= 0xff) {
            cfg_settings.modbus_address = reg_value;
            eeprom_dirty = eeprom_dirty | (EE_SETTINGS + EE_HEADER);
        } else {
            write_error = 1;
        }
        break;
    case 31:
        if (reg_value < 5) {
            hr31_value = reg_value;
            cfg_settings.hr31 = cfg_settings.hr31 & 0xf;
            cfg_settings.hr31 = cfg_settings.hr31 | 0xf0 & hr31_value << 4;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_USER_CODE:
        if (reg_value <= 0x80) {
            cfg_settings.user_code = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    /* HR35-40: setting the clock. HR35 holds RTC_Get off (rtc_set_pending), HR40 writes the RTC
     and the "set" mark. */
    case HR_YEAR:
        rtc_set_pending = 1;
        if (reg_value > 0 && reg_value <= 0x2710) {
            if (reg_value <= 0x63) {
                rtc_time.year = reg_value;
            } else {
                rtc_time.year = reg_value - 0x7d0;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_MONTH:
        if (reg_value > 0 && reg_value <= 0xc) {
            rtc_time.month = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_DAY:
        if (rtc_time.month == 1 || rtc_time.month == 3 || rtc_time.month == 5 ||
            rtc_time.month == 7 || rtc_time.month == 8 || rtc_time.month == 0xa ||
            rtc_time.month == 0xc) {
            if (reg_value > 0 && reg_value <= 0x1f) {
                rtc_time.date = reg_value;
            } else {
                write_error = 1;
            }
        } else {
            if (rtc_time.month == 4 || rtc_time.month == 6 || rtc_time.month == 9 ||
                rtc_time.month == 0xb) {
                if (reg_value > 0 && reg_value <= 0x1e) {
                    rtc_time.date = reg_value;
                } else {
                    write_error = 1;
                }
            } else {
                if ((rtc_time.year + 0x7d0) % 0x190 == 0 ||
                    ((rtc_time.year + 0x7d0) % 4 == 0 && (rtc_time.year + 0x7d0) % 0x64 != 0)) {
                    if (reg_value > 0 && reg_value <= 0x1d) {
                        rtc_time.date = reg_value;
                    } else {
                        write_error = 1;
                    }
                } else {
                    if (reg_value > 0 && reg_value <= 0x1c) {
                        rtc_time.date = reg_value;
                    } else {
                        write_error = 1;
                    }
                }
            }
        }
        break;
    case HR_HOUR:
        if (reg_value <= 0x17) {
            rtc_time.hour = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_MINUTE:
        if (reg_value <= 0x3b) {
            rtc_time.min = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_SECOND:
        if (reg_value <= 0x3b) {
            rtc_time.sec = reg_value;
        } else {
            write_error = 1;
        }
        RTC_EnterConfigMode();
        RTC_WaitForLastTask();
        RTC_Set(rtc_time.year + 0x7d0, rtc_time.month, rtc_time.date, rtc_time.hour, rtc_time.min,
                rtc_time.sec);
        RTC_ExitConfigMode();
        BKP_WriteBackupRegister(4, 0xa5a5);
        rtc_set_pending = 0;
        break;
    case HR_ENABLE_DRM_RJ45:
        if (reg_value <= 1) {
            cfg_settings.enable_drm_rj45 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_REVERSE_CT_CLAMP:
        if (reg_value <= 3) {
            cfg_settings.enable_reverse_ct_clamp = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_DISCHARGE_SLOT_2_START:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.discharge_slot_2_start = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_DISCHARGE_SLOT_2_END:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.discharge_slot_2_end = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 46:
        break;
    case HR_METER_TYPE:
        if (reg_value < 2) {
            cfg_settings.meter_type = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    /* HR48/HR49: reverse the direction of meters (0x01 meter 1, 0x10 meter 2). A write also marks
     both directions as judged (HR43 = 3); 0xAA clears HR43, so the automatic check runs again. */
    case HR_REVERSE_115_METER_DIR:
        if (reg_value <= 0x11) {
            cfg_settings.reverse_115_meter_dir = reg_value;
            cfg_settings.meter_dir_judged = METER1_DIR_JUDGED + METER2_DIR_JUDGED;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            if (reg_value == 0xaa) {
                cfg_settings.meter_dir_judged = 0;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
        }
        break;
    case HR_REVERSE_418_METER_DIR:
        if (reg_value <= 0x11) {
            cfg_settings.reverse_418_meter_dir = reg_value;
            cfg_settings.meter_dir_judged = METER1_DIR_JUDGED + METER2_DIR_JUDGED;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            if (reg_value == 0xaa) {
                cfg_settings.meter_dir_judged = 0;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
        }
        break;
    case HR_ACTIVE_POWER_RATE:
        if (reg_value <= 0x64) {
            cfg_settings.active_power_rate = reg_value;
            cfg_settings.freq_stage_sel = FREQ_STAGES_OUTER;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_REACTIVE_POWER_RATE:
        if (reg_value <= 0x3c) {
            cfg_settings.reactive_power_rate = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_POWER_FACTOR:
        if (reg_value <= 0x4e20) {
            cfg_settings.power_factor = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_INVERTER_STATE:
        if ((uchar)reg_value == 0) {
            cfg_settings.inverter_state = 0;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            if ((uchar)reg_value == 1) {
                cfg_settings.inverter_state = 1;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
        }
        if ((reg_value & 0xff00) == 0x100) {
            cfg_settings.f09 = 1;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            if ((reg_value & 0xff00) == 0) {
                cfg_settings.f09 = 0;
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            } else {
                write_error = 1;
            }
        }
        break;
    /* HR54 battery type: 0 (lead acid) also clears HR29 and HR58 and sets HR111 to 20; 1 (lithium)
     sets HR111 to 50. */
    case HR_BATTERY_TYPE:
        if (reg_value <= 1) {
            cfg_settings.battery_type = reg_value;
            if (cfg_settings.battery_type == BATT_NO_BMS) {
                cfg_settings.soc_force_adjust = CALIB_OFF;
                cfg_settings.battery_charge_limit = 0x14;
                cfg_settings.enable_auto_judge_battery_type = 0;
            } else {
                if (cfg_settings.battery_type == BATT_BMS) {
                    cfg_settings.battery_charge_limit = 0x32;
                }
            }
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_CAPACITY:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x2710) {
            cfg_settings.battery_capacity = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_DISCHARGE_SLOT_1_START:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.discharge_slot_1_start = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_DISCHARGE_SLOT_1_END:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.discharge_slot_1_end = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_AUTO_JUDGE_BATTERY_TYPE:
        if (reg_value <= 1) {
            cfg_settings.enable_auto_judge_battery_type = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_DISCHARGE:
        if (reg_value <= 1) {
            cfg_settings.enable_discharge = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_V_PV_INPUT_START:
        if (reg_value >= 0x320 && reg_value <= 0x2710) {
            cfg_settings.v_pv_input_start = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_INVERTER_START_TIME:
        if (reg_value >= 0 && reg_value <= 0x258) {
            cfg_settings.inverter_start_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_INVERTER_RESTART_DELAY:
        if (reg_value <= 0x384) {
            cfg_settings.inverter_restart_delay = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    /* cfg_limit_check returns 1 for every value, so the grid voltage and frequency limits accept
     anything. */
    case HR_V_AC_LOW_OUT:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_low_out = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_HIGH_OUT:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_high_out = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_LOW_OUT:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_low_out = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_HIGH_OUT:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_high_out = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_LOW_OUT_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.v_ac_low_out_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_HIGH_OUT_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.v_ac_high_out_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_LOW_OUT_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.f_ac_low_out_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_HIGH_OUT_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.f_ac_high_out_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_LOW_IN:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_low_in = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_HIGH_IN:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_high_in = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_LOW_IN:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_low_in = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_HIGH_IN:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_high_in = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_LOW_IN_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.v_ac_low_in_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_HIGH_IN_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.v_ac_high_in_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_LOW_IN_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.f_ac_low_in_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_HIGH_IN_TIME:
        if (reg_value >= 1 && reg_value <= 0xc350 && 1) {
            cfg_settings.f_ac_high_in_time = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_LOW_C:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_low_c = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_AC_HIGH_C:
        if (cfg_limit_check(grid_country, 0, reg_value) == 1) {
            cfg_settings.v_ac_high_c = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_LOW_C:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_low_c = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_F_AC_HIGH_C:
        if (cfg_limit_check(grid_country, 1, reg_value) == 1) {
            cfg_settings.f_ac_high_c = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_V_10_MIN_PROTECTION:
        if (reg_value <= 0xbb8) {
            cfg_settings.v_10_min_protection = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_CHARGE_SLOT_1_START:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.charge_slot_1_start = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_CHARGE_SLOT_1_END:
        if ((reg_value > 0 || reg_value == 0) && reg_value <= 0x960) {
            cfg_settings.charge_slot_1_end = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_ENABLE_CHARGE:
        if (reg_value <= 1) {
            cfg_settings.enable_charge = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    /* HR97/HR98 battery voltage limits: any value up to 0xFFDC, no check against each other.
     cfg_load_all overwrites both at every boot (43.20 V and 58.50 V; a316/docs/findings.md). */
    case HR_BATTERY_LOW_VOLTAGE_LIMIT:
        if (reg_value <= 0xffdc) {
            cfg_settings.battery_low_voltage_limit = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_HIGH_VOLTAGE_LIMIT:
        if (reg_value <= 0xffdc) {
            cfg_settings.battery_high_voltage_limit = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_GRID_IMPORT_LIMIT_AMPS:
        if (reg_value <= 0xc8 && reg_value >= 0x28) {
            cfg_settings.grid_import_limit_amps = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_IMPORT_LIMIT_ON:
        if (reg_value <= 1) {
            cfg_settings.import_eps_flags = cfg_settings.import_eps_flags & ~IMPORT_LIMIT_ON | (reg_value & 1) << 6;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_NIGHT_CHARGE_MINUTES:
        if (reg_value <= 0x64) {
            cfg_settings.night_charge_minutes = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BMS_FULL_POLL:
        if (reg_value <= 0x64) {
            cfg_settings.bms_full_poll = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_SOC_RESERVE:
        if (reg_value <= 0xc8) {
            cfg_settings.battery_soc_reserve = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_CHARGE_LIMIT:
        if (reg_value <= 0xfa) {
            cfg_settings.battery_charge_limit = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_DISCHARGE_LIMIT:
        if (reg_value <= 0xfa) {
            cfg_settings.battery_discharge_limit = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_FAULT_LED_ENABLE:
        if (reg_value <= 1) {
            cfg_settings.fault_led_enable = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATTERY_DISCHARGE_MIN_POWER_RESERVE:
        if (reg_value <= 0x64) {
            cfg_settings.battery_discharge_min_power_reserve = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_ISLAND_DETECT_ENABLE:
        if (reg_value <= 1) {
            cfg_settings.island_detect_enable = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_CHARGE_TARGET_SOC:
        if (reg_value <= 0x64) {
            cfg_settings.charge_target_soc = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_FREQ_STAGE_SEL:
        if (reg_value <= 0xff) {
            cfg_settings.freq_stage_sel = reg_value;
            if (reg_value == 1) {
                cfg_settings.freq_stage_sel = FREQ_STAGES_BOTH;
            }
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 2;
        }
        break;
    case HR_REACTIVE_POWER_MODE:
        if (reg_value <= 0xa) {
            cfg_settings.reactive_power_mode = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_OFR_DROOP:
        if (reg_value >= 0x14 && reg_value <= 0x64) {
            cfg_settings.ofr_droop = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_FAST_TRIP_ON:
        if (reg_value <= 1) {
            fast_trip_on = reg_value;
            write_error = 0;
        } else {
            write_error = 2;
        }
        break;
    case HR_FREQ_RESPONSE_MODE:
        if (reg_value <= 1) {
            cfg_settings.freq_response_mode = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 126:
        if (reg_value > 1) {
            write_error = 1;
        }
        break;
    case HR_START_AUTO_TEST:
        if (reg_value == 1 && grid_country == GRID_CODE_ITALY) {
            auto_test_state = 1;
            write_error = 0;
        } else {
            write_error = 2;
        }
        break;
    case 128:
        if (reg_value <= 1) {
            cfg_settings.hr128 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_SAVE_REACTIVE_SETTINGS:
        if (reg_value == 1) {
            cfg_settings.save_reactive_settings = 1;
        } else {
            if (reg_value == 0) {
                cfg_settings.save_reactive_settings = 0;
            } else {
                write_error = 1;
            }
        }
        break;
    case HR_PF_CURVE_P1:
        if (reg_value > 0 && reg_value <= 0x12c) {
            cfg_settings.pf_curve_p1 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_PF1:
        if (reg_value > 0 && reg_value <= 0xc350) {
            cfg_settings.pf_curve_pf1 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_P2:
        if (reg_value > 0 && reg_value <= 0x12c) {
            cfg_settings.pf_curve_p2 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_PF2:
        if (reg_value > 0 && reg_value <= 0xc350) {
            cfg_settings.pf_curve_pf2 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_P3:
        if (reg_value > 0 && reg_value <= 0x12c) {
            cfg_settings.pf_curve_p3 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_PF3:
        if (reg_value > 0 && reg_value <= 0xc350) {
            cfg_settings.pf_curve_pf3 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_P4:
        if (reg_value > 0 && reg_value <= 0x12c) {
            cfg_settings.pf_curve_p4 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_PF_CURVE_PF4:
        if (reg_value > 0 && reg_value <= 0xc350) {
            cfg_settings.pf_curve_pf4 = reg_value;
            if (cfg_settings.save_reactive_settings == 1) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_V_HIGH1:
        if (reg_value <= 0xbb8) {
            cfg_settings.qu_v_high1 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_V_HIGH2:
        if (reg_value <= 0xbb8) {
            cfg_settings.qu_v_high2 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_V_LOW1:
        if (reg_value <= 0xbb8) {
            cfg_settings.qu_v_low1 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_V_LOW2:
        if (reg_value <= 0xbb8) {
            cfg_settings.qu_v_low2 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_LOCK_IN_P:
        if (reg_value <= 0x64) {
            cfg_settings.qu_lock_in_p = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_QU_LOCK_OUT_P:
        if (reg_value <= 0x64) {
            cfg_settings.qu_lock_out_p = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_PFP_LOCK_IN_V:
        if (reg_value <= 0xbb8) {
            cfg_settings.pfp_lock_in_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_PFP_LOCK_OUT_V:
        if (reg_value <= 0xbb8) {
            cfg_settings.pfp_lock_out_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    /* HR162 = 1: clear the energy counters, the fault log and the event log. */
    case HR_CLEAR_COUNTERS:
        if (reg_value == 1) {
            clear_len = 0x7d;
            clear_data = (uchar *)&energy_totals;
            for (i = 0; i < clear_len; i++) {
                clear_data[i] = 0;
            }
            clear_len = 0x2d;
            clear_data = &fault_log[0];
            for (i = 0; i < clear_len; i++) {
                clear_data[i] = 0;
            }
            for (i = 0; i < 0xfa; i++) {
                event_log[i] = 0;
            }
            eeprom_dirty = eeprom_dirty | (EE_GAINS + EE_EVENTS + EE_ENERGY);
        } else {
            write_error = 1;
        }
        break;
    /* HR163: 1 or 2 clears the counters and logs and reloads the defaults of block 1 (2 also
     resets the calibration); 3 resets the calibration only; 100 sets cfg_changed_flags bit 0; 101
     does nothing. */
    case HR_FACTORY_RESET:
        if (reg_value == 1 || reg_value == 2) {
            clear_len = 0x7d;
            clear_data = (uchar *)&energy_totals;
            for (i = 0; i < clear_len; i++) {
                clear_data[i] = 0;
            }
            clear_len = 0x2d;
            clear_data = &fault_log[0];
            for (i = 0; i < clear_len; i++) {
                clear_data[i] = 0;
            }
            for (i = 0; i < 0xfa; i++) {
                event_log[i] = 0;
            }
            cfg_load_defaults(1);
            if (reg_value == 2) {
                calib_table_defaults();
            }
            eeprom_dirty = eeprom_dirty | EE_ALL;
            cfg_changed_flags = cfg_changed_flags | 1;
        } else {
            if (reg_value == 3) {
                calib_table_defaults();
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            } else {
                if (reg_value == 0x64) {
                    cfg_changed_flags = cfg_changed_flags | 1;
                } else {
                    if (reg_value != 0x65) {
                        write_error = 1;
                    }
                }
            }
        }
        break;
    /* HR164 (not as a broadcast): 1 turns the LEDs and SysTick off, masks every IRQ, points VTOR at
     0x08000000 and calls the address in the word at 0x0000002C (the boot area's vector 11), that
     is, enters the bootloader (inference). 0x100 stops the DSP tasks and hangs this task. */
    case 164:
        if (*req != 0) {
            if (reg_value == 1) {
                led_set(1, 0);
                led_set(2, 0);
                systick_int_disable();
                systick_disable();
                NVIC->ICER[0] = 0xffffffff;
                NVIC->ICER[1] = 0xffffffff;
                NVIC_SetVectorTable(0x8000000, 0);
                ((code *)*(volatile uint *)0x2c)();
            } else {
                if (reg_value == 0x100) {
                    os_task_delay((uchar)os_task_dly_idx, 0x12c, 5);
                    task_tbl[TASK_DSP_RX].period = 0;
                    task_tbl[TASK_DSP_TX].period = 0;
                    while (1) {
                    }
                }
                write_error = 1;
            }
        }
        break;
    /* HR166: while 1, writes of HR20, 27, 50, 56, 57, 59, 94, 95, 96, 110-112, 116 and 318
     change RAM but are not saved. */
    case HR_RAM_ONLY_WRITES:
        if (reg_value <= 1 && cfg_settings.ram_only_writes != reg_value) {
            cfg_settings.ram_only_writes = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 167:
        if (reg_value <= 4) {
            cfg_settings.hr167 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 168:
        break;
    case 169:
        break;
    case 170:
        break;
    case 171:
        break;
    case HR_BATT_CAL_REQUEST:
        if (reg_value <= 1) {
            batt_cal_request = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GRID_FUNC_BITS:
        if (reg_value <= 0xff) {
            cfg_settings.grid_func_bits = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case 177:
        if (reg_value <= 1) {
            cfg_settings.hr177 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_EXPORT_LIMIT_ON:
        if (reg_value <= 1) {
            cfg_settings.export_limit_on = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_LINE_RES_CHECK_ENABLE:
        if (reg_value <= 1) {
            cfg_settings.line_res_check_enable = reg_value;
            eeprom_dirty = eeprom_dirty | EE_SETTINGS;
        } else {
            write_error = 1;
        }
        break;
    case HR_BMS_HR3_REQUEST:
        if (reg_value <= 1) {
            bms_hr3_request = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_BMS_RESTART_REQUEST:
        if (reg_value <= 1) {
            bms_restart_request = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFR_DELAY:
        if (reg_value <= 0x7530) {
            cfg_settings.ofr_delay = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_Q_PT1_TAU:
        if (reg_value <= 0x7530) {
            cfg_settings.q_pt1_tau = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_POWER_RAMP_RATE_RECONNECT:
        if (reg_value >= 0xa && reg_value <= 0x7530) {
            cfg_settings.power_ramp_rate_reconnect = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFR_RECOVER_DELAY:
        if (reg_value <= 0x7530) {
            cfg_settings.ofr_recover_delay = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case 304:
        break;
    case HR_PV_MODE_CFG:
        if (reg_value <= 4) {
            cfg_settings.pv_mode_cfg = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_POWER_RAMP_RATE:
        if (reg_value >= 0xa && reg_value <= 0x7530) {
            cfg_settings.power_ramp_rate = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GRID_V_NOMINAL:
        if (reg_value > 0x7d0 && reg_value <= 0x960) {
            cfg_settings.grid_v_nominal = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATT_CHARGE_POWER_MAX:
        if (reg_value > 0x1f4 && reg_value <= 0x1770) {
            cfg_settings.batt_charge_power_max = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_BATT_CHARGE_CURRENT_MAX:
        if (reg_value >= 0xa && reg_value <= 0x50) {
            cfg_settings.batt_charge_current_max = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_CHARGE_TARGET_SOC_NOW:
        if (reg_value >= 0x14 && reg_value <= 0x64) {
            cfg_settings.charge_target_soc_now = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case 311:
        if (reg_value <= 2) {
            cfg_settings.hr311 = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case 312:
        if (reg_value <= 0x7530) {
            cfg_settings.hr312 = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_FORCE_CHARGE_PCT:
        if (reg_value >= 1 && reg_value <= 0x64) {
            cfg_settings.force_charge_pct = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_FORCE_DISCHARGE_PCT:
        if (reg_value >= 1 && reg_value <= 0x64) {
            cfg_settings.force_discharge_pct = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_FAST_TRIP_V_LOW:
        if (reg_value <= 0xc80) {
            cfg_settings.fast_trip_v_low = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_FAST_TRIP_V_HIGH:
        if (reg_value <= 0xc80) {
            cfg_settings.fast_trip_v_high = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_EPS_ENABLE:
        if (reg_value <= 1) {
            cfg_settings.import_eps_flags = cfg_settings.import_eps_flags & ~EPS_ENABLE | (reg_value & 1) << 0;
        } else {
            write_error = 1;
        }
        break;
    case HR_SCHED_WINDOW:
        if (reg_value <= 3) {
            cfg_settings.sched_window = reg_value;
            if (cfg_settings.ram_only_writes == 0) {
                eeprom_dirty = eeprom_dirty | EE_SETTINGS;
            }
        } else {
            write_error = 1;
        }
        break;
    case HR_FORCE_STATE:
        if (reg_value <= 1) {
            force_state_hr329 = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_PV1_V:
        if (reg_value == GAIN_UNITY || cal_gains.gain_pv1_v == GAIN_UNITY) {
            cal_gains.gain_pv1_v = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_PV2_V:
        if (reg_value == GAIN_UNITY || cal_gains.gain_pv2_v == GAIN_UNITY) {
            cal_gains.gain_pv2_v = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_BUS_V:
        if (reg_value == GAIN_UNITY || cal_gains.gain_bus_v == GAIN_UNITY) {
            cal_gains.gain_bus_v = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_GRID_V:
        if (reg_value == GAIN_UNITY || cal_gains.gain_grid_v == GAIN_UNITY) {
            cal_gains.gain_grid_v = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_PV1_I:
        if (reg_value == GAIN_UNITY || cal_gains.gain_pv1_i == GAIN_UNITY) {
            cal_gains.gain_pv1_i = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_GAIN_PV2_I:
        if (reg_value == GAIN_UNITY || cal_gains.gain_pv2_i == GAIN_UNITY) {
            cal_gains.gain_pv2_i = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case 4106:
        if (reg_value == GAIN_UNITY || cal_gains.gain_hr4106 == GAIN_UNITY) {
            cal_gains.gain_hr4106 = reg_value;
        } else {
            write_error = 1;
        }
        break;
    /* HR4107-4114, 4140-4144: set energy counters. A 32-bit one takes its high word first, and only
     the low word marks the block for saving. The battery day counters keep their high byte and take
     the low byte only. */
    case HR_PV_TOTAL_H:
        energy_totals.pv_total = reg_value << 0x10;
        break;
    case HR_PV_TOTAL_L:
        energy_totals.pv_total = energy_totals.pv_total & 0xffff0000 | (reg_value & 0xffff) << 0;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_BATT_DISCHARGE_TOTAL_H:
        energy_totals.batt_discharge_total = reg_value << 0x10;
        break;
    case HR_BATT_DISCHARGE_TOTAL_L:
        energy_totals.batt_discharge_total =
            energy_totals.batt_discharge_total & 0xffff0000 | (reg_value & 0xffff) << 0;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_BATT_CHARGE_TOTAL_H:
        energy_totals.batt_charge_total = reg_value << 0x10;
        break;
    case HR_BATT_CHARGE_TOTAL_L:
        energy_totals.batt_charge_total =
            energy_totals.batt_charge_total & 0xffff0000 | (reg_value & 0xffff) << 0;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_BATT_DISCHARGE_DAY:
        energy_totals.batt_discharge_day = energy_totals.batt_discharge_day & 0xff00 | (uchar)reg_value;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_BATT_CHARGE_DAY:
        energy_totals.batt_charge_day = energy_totals.batt_charge_day & 0xff00 | (uchar)reg_value;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_GAIN_POWER:
        if (reg_value == GAIN_UNITY || cal_gains.gain_power == GAIN_UNITY) {
            cal_gains.gain_power = reg_value;
        } else {
            write_error = 1;
        }
        break;
    case HR_INV_OUT_DAY:
        energy_totals.inv_out_day = reg_value;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_INV_OUT_TOTAL_H:
        energy_totals.inv_out_total = reg_value << 0x10;
        break;
    case HR_INV_OUT_TOTAL_L:
        energy_totals.inv_out_total =
            energy_totals.inv_out_total & 0xffff0000 | (reg_value & 0xffff) << 0;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_WORK_TIME_H:
        energy_totals.work_time = reg_value << 0x10;
        break;
    case HR_WORK_TIME_L:
        energy_totals.work_time = energy_totals.work_time & 0xffff0000 | (reg_value & 0xffff) << 0;
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
        break;
    case HR_GAIN_BATT_V:
        if (reg_value == GAIN_UNITY || cal_gains.gain_batt_v == GAIN_UNITY) {
            cal_gains.gain_batt_v = reg_value;
        } else {
            write_error = 1;
        }
        break;
    /* HR4354-4378 offsets: an offset can only be changed when it is 0 now or is being set
     to 0. */
    case HR_OFFSET_PV1_V:
        if (reg_value == 0 || cal_gains.offset_pv1_v == 0) {
            cal_gains.offset_pv1_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_PV2_V:
        if (reg_value == 0 || cal_gains.offset_pv2_v == 0) {
            cal_gains.offset_pv2_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_BUS_V:
        if (reg_value == 0 || cal_gains.offset_bus_v == 0) {
            cal_gains.offset_bus_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_GRID_V:
        if (reg_value == 0 || cal_gains.offset_grid_v == 0) {
            cal_gains.offset_grid_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_PV1_I:
        if (reg_value == 0 || cal_gains.offset_pv1_i == 0) {
            cal_gains.offset_pv1_i = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_PV2_I:
        if (reg_value == 0 || cal_gains.offset_pv2_i == 0) {
            cal_gains.offset_pv2_i = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case 4363:
        if (reg_value == 0 || cal_gains.offset_hr4363 == 0) {
            cal_gains.offset_hr4363 = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_POWER:
        if (reg_value == 0 || cal_gains.offset_power == 0) {
            cal_gains.offset_power = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    case HR_OFFSET_BATT_V:
        if (reg_value == 0 || cal_gains.offset_batt_v == 0) {
            cal_gains.offset_batt_v = reg_value;
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            write_error = 1;
        }
        break;
    default:
        write_error = 1;
    }
    if (write_error == 0) {
        crc = crc16_modbus(&modbus_reply[0], 0x10);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
    } else {
        modbus_reply[1] = 0x86;
        crc = crc16_modbus(&modbus_reply[0], 0x10);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_err_reply = 1;
        return;
    }
}
#undef SETTINGS_SERIAL
#undef NVIC

typedef __packed struct {
    uchar b0[2];
    uchar serial[10];
    uchar pad0[0x20];
    uchar num_cells;
    ushort num_cycles;
    int v_out;
    ushort v_cells_sum;
    int pack_current_raw;
    uint cap_calibrated;
    uint cap_design;
    uint cap_remaining;
    uchar soc;
    uchar status[9];
    uchar pad1[4];
    ushort v_cell[16];
    ushort temp_max;
    ushort temp_min;
    ushort fw_version;
    ushort temp[5];
    uchar f83;
} dev_t;

/* Fills IR60-119 of slaves 0x32-0x36 from pack record n (bms_modules[n], filled by bms_poll):

     60-75 cells (mV)  76-79 temperatures 1-4  80 pack voltage  81 temperature 5
     82/83 block 2 u32 voltage  84/85 calibrated capacity  86/87 design capacity
     88/89 remaining capacity  90-94 status bytes  95 zero  96 cycles
     97 cell count  98 BMS firmware  100 SOC  101/102 design capacity again
     103/104 highest/lowest temperature  105/106 an energy_totals word pair
     110-114 the first 10 characters of the serial

   a316/docs/battery.md, section 2, has the source of each field. */
/* match: in this function three kinds of cast stay: the low halves of bms_modules[n].v_out and of
   energy_totals.batt_discharge_total and batt_charge_total are halfword loads at the field's
   address, which (ushort)field would load as a word; and the low bytes of the status pairs go
   through the module seen as a dev_t; as bms_modules[n].status[k] the bytes differ */
void modbus_fill_battery_regs(uchar n) {
    uint v;

    v = bms_modules[n].v_cell[0];
    modbus_reg_buf[0] = v >> 8;
    modbus_reg_buf[1] = v;
    v = bms_modules[n].v_cell[1];
    modbus_reg_buf[2] = v >> 8;
    modbus_reg_buf[3] = v;
    v = bms_modules[n].v_cell[2];
    modbus_reg_buf[4] = v >> 8;
    modbus_reg_buf[5] = v;
    v = bms_modules[n].v_cell[3];
    modbus_reg_buf[6] = v >> 8;
    modbus_reg_buf[7] = v;
    v = bms_modules[n].v_cell[4];
    modbus_reg_buf[8] = v >> 8;
    modbus_reg_buf[9] = v;
    v = bms_modules[n].v_cell[5];
    modbus_reg_buf[10] = v >> 8;
    modbus_reg_buf[11] = v;
    v = bms_modules[n].v_cell[6];
    modbus_reg_buf[12] = v >> 8;
    modbus_reg_buf[13] = v;
    v = bms_modules[n].v_cell[7];
    modbus_reg_buf[14] = v >> 8;
    modbus_reg_buf[15] = v;
    v = bms_modules[n].v_cell[8];
    modbus_reg_buf[16] = v >> 8;
    modbus_reg_buf[17] = v;
    v = bms_modules[n].v_cell[9];
    modbus_reg_buf[18] = v >> 8;
    modbus_reg_buf[19] = v;
    v = bms_modules[n].v_cell[10];
    modbus_reg_buf[20] = v >> 8;
    modbus_reg_buf[21] = v;
    v = bms_modules[n].v_cell[11];
    modbus_reg_buf[22] = v >> 8;
    modbus_reg_buf[23] = v;
    v = bms_modules[n].v_cell[12];
    modbus_reg_buf[24] = v >> 8;
    modbus_reg_buf[25] = v;
    v = bms_modules[n].v_cell[13];
    modbus_reg_buf[26] = v >> 8;
    modbus_reg_buf[27] = v;
    v = bms_modules[n].v_cell[14];
    modbus_reg_buf[28] = v >> 8;
    modbus_reg_buf[29] = v;
    v = bms_modules[n].v_cell[15];
    modbus_reg_buf[30] = v >> 8;
    modbus_reg_buf[31] = v;
    v = bms_modules[n].temp[0];
    modbus_reg_buf[32] = v >> 8;
    modbus_reg_buf[33] = v;
    v = bms_modules[n].temp[1];
    modbus_reg_buf[34] = v >> 8;
    modbus_reg_buf[35] = v;
    v = bms_modules[n].temp[2];
    modbus_reg_buf[36] = v >> 8;
    modbus_reg_buf[37] = v;
    v = bms_modules[n].temp[3];
    modbus_reg_buf[38] = v >> 8;
    modbus_reg_buf[39] = v;
    v = bms_modules[n].v_cells_sum;
    modbus_reg_buf[40] = v >> 8;
    modbus_reg_buf[41] = v;
    v = bms_modules[n].temp[4];
    modbus_reg_buf[42] = v >> 8;
    modbus_reg_buf[43] = v;
    v = bms_modules[n].v_out >> 16;
    modbus_reg_buf[44] = v >> 8;
    modbus_reg_buf[45] = v;
    v = (short)bms_modules[n].v_out;
    modbus_reg_buf[46] = v >> 8;
    modbus_reg_buf[47] = v;
    v = bms_modules[n].cap_calibrated >> 16;
    modbus_reg_buf[48] = v >> 8;
    modbus_reg_buf[49] = v;
    v = (ushort)bms_modules[n].cap_calibrated;
    modbus_reg_buf[50] = v >> 8;
    modbus_reg_buf[51] = v;
    v = bms_modules[n].cap_design >> 16;
    modbus_reg_buf[52] = v >> 8;
    modbus_reg_buf[53] = v;
    v = (ushort)bms_modules[n].cap_design;
    modbus_reg_buf[54] = v >> 8;
    modbus_reg_buf[55] = v;
    v = bms_modules[n].cap_remaining >> 16;
    modbus_reg_buf[56] = v >> 8;
    modbus_reg_buf[57] = v;
    v = (ushort)bms_modules[n].cap_remaining;
    modbus_reg_buf[58] = v >> 8;
    modbus_reg_buf[59] = v;
    v = (0xffff & (bms_modules[n].status[0] << 8)) +
        ((uchar *)&((dev_t *)((uchar *)bms_modules))[n])[0x47];
    modbus_reg_buf[60] = v >> 8;
    modbus_reg_buf[61] = v;
    v = (0xffff & (bms_modules[n].status[2] << 8)) +
        ((uchar *)&((dev_t *)((uchar *)bms_modules))[n])[0x49];
    modbus_reg_buf[62] = v >> 8;
    modbus_reg_buf[63] = v;
    v = (0xffff & (bms_modules[n].status[4] << 8)) +
        ((uchar *)&((dev_t *)((uchar *)bms_modules))[n])[0x4b];
    modbus_reg_buf[64] = v >> 8;
    modbus_reg_buf[65] = v;
    v = bms_modules[n].status[6];
    modbus_reg_buf[66] = v >> 8;
    modbus_reg_buf[67] = v;
    v = (0xffff & (bms_modules[n].status[7] << 8)) +
        ((uchar *)&((dev_t *)((uchar *)bms_modules))[n])[0x4e];
    modbus_reg_buf[68] = v >> 8;
    modbus_reg_buf[69] = v;
    v = 0;
    modbus_reg_buf[70] = v >> 8;
    modbus_reg_buf[71] = v;
    v = bms_modules[n].num_cycles;
    modbus_reg_buf[72] = v >> 8;
    modbus_reg_buf[73] = v;
    v = bms_modules[n].num_cells;
    modbus_reg_buf[74] = v >> 8;
    modbus_reg_buf[75] = v;
    v = bms_modules[n].fw_version;
    modbus_reg_buf[76] = v >> 8;
    modbus_reg_buf[77] = v;
    v = 0;
    modbus_reg_buf[78] = v >> 8;
    modbus_reg_buf[79] = v;
    v = bms_modules[n].soc;
    modbus_reg_buf[80] = v >> 8;
    modbus_reg_buf[81] = v;
    v = bms_modules[n].cap_design >> 16;
    modbus_reg_buf[82] = v >> 8;
    modbus_reg_buf[83] = v;
    v = (ushort)bms_modules[n].cap_design;
    modbus_reg_buf[84] = v >> 8;
    modbus_reg_buf[85] = v;
    v = bms_modules[n].temp_max;
    modbus_reg_buf[86] = v >> 8;
    modbus_reg_buf[87] = v;
    v = bms_modules[n].temp_min;
    modbus_reg_buf[88] = v >> 8;
    modbus_reg_buf[89] = v;
    v = energy_totals.batt_discharge_total;
    modbus_reg_buf[90] = v >> 8;
    modbus_reg_buf[91] = v;
    v = energy_totals.batt_charge_total;
    modbus_reg_buf[92] = v >> 8;
    modbus_reg_buf[93] = v;
    v = 0;
    modbus_reg_buf[94] = v >> 8;
    modbus_reg_buf[95] = v;
    v = 0;
    modbus_reg_buf[96] = v >> 8;
    modbus_reg_buf[97] = v;
    v = 0;
    modbus_reg_buf[98] = v >> 8;
    modbus_reg_buf[99] = v;
    v = 0;
    modbus_reg_buf[100] = bms_modules[n].serial[0];
    modbus_reg_buf[101] = bms_modules[n].serial[1];
    v = 0;
    modbus_reg_buf[102] = bms_modules[n].serial[2];
    modbus_reg_buf[103] = bms_modules[n].serial[3];
    v = 0;
    modbus_reg_buf[104] = bms_modules[n].serial[4];
    modbus_reg_buf[105] = bms_modules[n].serial[5];
    v = 0;
    modbus_reg_buf[106] = bms_modules[n].serial[6];
    modbus_reg_buf[107] = bms_modules[n].serial[7];
    v = 0;
    modbus_reg_buf[108] = bms_modules[n].serial[8];
    modbus_reg_buf[109] = bms_modules[n].serial[9];
    v = bms_modules[n].f83;
    modbus_reg_buf[110] = v >> 8;
    modbus_reg_buf[111] = v;
    v = 0;
    modbus_reg_buf[112] = v >> 8;
    modbus_reg_buf[113] = v;
    v = 0;
    modbus_reg_buf[114] = v >> 8;
    modbus_reg_buf[115] = v;
    v = 0;
    modbus_reg_buf[116] = v >> 8;
    modbus_reg_buf[117] = v;
    v = 0;
    modbus_reg_buf[118] = v >> 8;
    modbus_reg_buf[119] = v;
}

/* Fills IR60-119 of slave 0x31: IR62 the BMS charge limit and IR63 the BMS discharge limit, in A,
   from DSP page 5; the rest 0. */
void modbus_fill_bcu_regs() {
    uint v;

    v = 0;
    modbus_reg_buf[0] = v >> 8;
    modbus_reg_buf[1] = v;
    v = 0;
    modbus_reg_buf[2] = v >> 8;
    modbus_reg_buf[3] = v;
    v = bms_charge_limit_a;
    modbus_reg_buf[4] = v >> 8;
    modbus_reg_buf[5] = v;
    v = bms_discharge_limit_a;
    modbus_reg_buf[6] = v >> 8;
    modbus_reg_buf[7] = v;
    v = 0;
    modbus_reg_buf[8] = v >> 8;
    modbus_reg_buf[9] = v;
    v = 0;
    modbus_reg_buf[10] = v >> 8;
    modbus_reg_buf[11] = v;
    v = 0;
    modbus_reg_buf[12] = v >> 8;
    modbus_reg_buf[13] = v;
    v = 0;
    modbus_reg_buf[14] = v >> 8;
    modbus_reg_buf[15] = v;
    v = 0;
    modbus_reg_buf[16] = v >> 8;
    modbus_reg_buf[17] = v;
    v = 0;
    modbus_reg_buf[18] = v >> 8;
    modbus_reg_buf[19] = v;
    v = 0;
    modbus_reg_buf[20] = v >> 8;
    modbus_reg_buf[21] = v;
    v = 0;
    modbus_reg_buf[22] = v >> 8;
    modbus_reg_buf[23] = v;
    v = 0;
    modbus_reg_buf[24] = v >> 8;
    modbus_reg_buf[25] = v;
    v = 0;
    modbus_reg_buf[26] = v >> 8;
    modbus_reg_buf[27] = v;
    v = 0;
    modbus_reg_buf[28] = v >> 8;
    modbus_reg_buf[29] = v;
    v = 0;
    modbus_reg_buf[30] = v >> 8;
    modbus_reg_buf[31] = v;
    v = 0;
    modbus_reg_buf[32] = v >> 8;
    modbus_reg_buf[33] = v;
    v = 0;
    modbus_reg_buf[34] = v >> 8;
    modbus_reg_buf[35] = v;
    v = 0;
    modbus_reg_buf[36] = v >> 8;
    modbus_reg_buf[37] = v;
    v = 0;
    modbus_reg_buf[38] = v >> 8;
    modbus_reg_buf[39] = v;
    v = 0;
    modbus_reg_buf[40] = v >> 8;
    modbus_reg_buf[41] = v;
    v = 0;
    modbus_reg_buf[42] = v >> 8;
    modbus_reg_buf[43] = v;
    v = 0;
    modbus_reg_buf[44] = v >> 8;
    modbus_reg_buf[45] = v;
    v = 0;
    modbus_reg_buf[46] = v >> 8;
    modbus_reg_buf[47] = v;
    v = 0;
    modbus_reg_buf[48] = v >> 8;
    modbus_reg_buf[49] = v;
    v = 0;
    modbus_reg_buf[50] = v >> 8;
    modbus_reg_buf[51] = v;
    v = 0;
    modbus_reg_buf[52] = v >> 8;
    modbus_reg_buf[53] = v;
    v = 0;
    modbus_reg_buf[54] = v >> 8;
    modbus_reg_buf[55] = v;
    v = 0;
    modbus_reg_buf[56] = v >> 8;
    modbus_reg_buf[57] = v;
    v = 0;
    modbus_reg_buf[58] = v >> 8;
    modbus_reg_buf[59] = v;
    v = 0;
    modbus_reg_buf[60] = v >> 8;
    modbus_reg_buf[61] = v;
    v = 0;
    modbus_reg_buf[62] = v >> 8;
    modbus_reg_buf[63] = v;
    v = 0;
    modbus_reg_buf[64] = v >> 8;
    modbus_reg_buf[65] = v;
    v = 0;
    modbus_reg_buf[66] = v >> 8;
    modbus_reg_buf[67] = v;
    v = 0;
    modbus_reg_buf[68] = v >> 8;
    modbus_reg_buf[69] = v;
    v = 0;
    modbus_reg_buf[70] = v >> 8;
    modbus_reg_buf[71] = v;
    v = 0;
    modbus_reg_buf[72] = v >> 8;
    modbus_reg_buf[73] = v;
    v = 0;
    modbus_reg_buf[74] = v >> 8;
    modbus_reg_buf[75] = v;
    v = 0;
    modbus_reg_buf[76] = v >> 8;
    modbus_reg_buf[77] = v;
    v = 0;
    modbus_reg_buf[78] = 0;
    modbus_reg_buf[79] = 0;
    v = 0;
    modbus_reg_buf[80] = v >> 8;
    modbus_reg_buf[81] = v;
    v = 0;
    modbus_reg_buf[82] = v >> 8;
    modbus_reg_buf[83] = v;
    v = 0;
    modbus_reg_buf[84] = v >> 8;
    modbus_reg_buf[85] = v;
    v = 0;
    modbus_reg_buf[86] = v >> 8;
    modbus_reg_buf[87] = v;
    v = 0;
    modbus_reg_buf[88] = v >> 8;
    modbus_reg_buf[89] = v;
    v = 0;
    modbus_reg_buf[90] = v >> 8;
    modbus_reg_buf[91] = v;
    v = 0;
    modbus_reg_buf[92] = v >> 8;
    modbus_reg_buf[93] = v;
    v = 0;
    modbus_reg_buf[94] = v >> 8;
    modbus_reg_buf[95] = v;
    v = 0;
    modbus_reg_buf[96] = v >> 8;
    modbus_reg_buf[97] = v;
    v = 0;
    modbus_reg_buf[98] = v >> 8;
    modbus_reg_buf[99] = v;
    v = 0;
    modbus_reg_buf[100] = v >> 8;
    modbus_reg_buf[101] = v;
    v = 0;
    modbus_reg_buf[102] = v >> 8;
    modbus_reg_buf[103] = v;
    v = 0;
    modbus_reg_buf[104] = v >> 8;
    modbus_reg_buf[105] = v;
    v = 0;
    modbus_reg_buf[106] = v >> 8;
    modbus_reg_buf[107] = v;
    v = 0;
    modbus_reg_buf[108] = v >> 8;
    modbus_reg_buf[109] = v;
    v = 0;
    modbus_reg_buf[110] = v >> 8;
    modbus_reg_buf[111] = v;
    v = 0;
    modbus_reg_buf[112] = v >> 8;
    modbus_reg_buf[113] = v;
    v = 0;
    modbus_reg_buf[114] = v >> 8;
    modbus_reg_buf[115] = v;
    v = 0;
    modbus_reg_buf[116] = v >> 8;
    modbus_reg_buf[117] = v;
    v = 0;
    modbus_reg_buf[118] = v >> 8;
    modbus_reg_buf[119] = v;
}

/* Fills IR60-119 of slave 0x30: IR99 = packs online (high byte) and 16 (low byte); the rest 0. */
void modbus_fill_slave30_regs() {
    int v;

    v = 0;
    modbus_reg_buf[0] = v >> 8;
    modbus_reg_buf[1] = v;
    v = 0;
    modbus_reg_buf[2] = v >> 8;
    modbus_reg_buf[3] = v;
    v = 0;
    modbus_reg_buf[4] = v >> 8;
    modbus_reg_buf[5] = v;
    modbus_reg_buf[6] = 0;
    modbus_reg_buf[7] = 0;
    v = 0;
    modbus_reg_buf[8] = v >> 8;
    modbus_reg_buf[9] = v;
    v = 0;
    modbus_reg_buf[10] = v >> 8;
    modbus_reg_buf[11] = v;
    v = 0;
    modbus_reg_buf[12] = v >> 8;
    modbus_reg_buf[13] = v;
    v = 0;
    modbus_reg_buf[14] = v >> 8;
    modbus_reg_buf[15] = v;
    v = 0;
    modbus_reg_buf[16] = v >> 8;
    modbus_reg_buf[17] = v;
    v = 0;
    modbus_reg_buf[18] = v >> 8;
    modbus_reg_buf[19] = v;
    v = 0;
    modbus_reg_buf[20] = v >> 8;
    modbus_reg_buf[21] = v;
    v = 0;
    modbus_reg_buf[22] = v >> 8;
    modbus_reg_buf[23] = v;
    v = 0;
    modbus_reg_buf[24] = v >> 8;
    modbus_reg_buf[25] = v;
    v = 0;
    modbus_reg_buf[26] = v >> 8;
    modbus_reg_buf[27] = v;
    v = 0;
    modbus_reg_buf[28] = v >> 8;
    modbus_reg_buf[29] = v;
    v = 0;
    modbus_reg_buf[30] = v >> 8;
    modbus_reg_buf[31] = v;
    v = 0;
    modbus_reg_buf[32] = v >> 8;
    modbus_reg_buf[33] = v;
    v = 0;
    modbus_reg_buf[34] = v >> 8;
    modbus_reg_buf[35] = v;
    v = 0;
    modbus_reg_buf[36] = v >> 8;
    modbus_reg_buf[37] = v;
    v = 0;
    modbus_reg_buf[38] = v >> 8;
    modbus_reg_buf[39] = v;
    v = 0;
    modbus_reg_buf[40] = v >> 8;
    modbus_reg_buf[41] = v;
    v = 0;
    modbus_reg_buf[42] = v >> 8;
    modbus_reg_buf[43] = v;
    v = 0;
    modbus_reg_buf[44] = v >> 8;
    modbus_reg_buf[45] = v;
    v = 0;
    modbus_reg_buf[46] = v >> 8;
    modbus_reg_buf[47] = v;
    v = 0;
    modbus_reg_buf[48] = v >> 8;
    modbus_reg_buf[49] = v;
    v = 0;
    modbus_reg_buf[50] = v >> 8;
    modbus_reg_buf[51] = v;
    v = 0;
    modbus_reg_buf[52] = v >> 8;
    modbus_reg_buf[53] = v;
    v = 0;
    modbus_reg_buf[54] = v >> 8;
    modbus_reg_buf[55] = v;
    v = 0;
    modbus_reg_buf[56] = v >> 8;
    modbus_reg_buf[57] = v;
    v = 0;
    modbus_reg_buf[58] = v >> 8;
    modbus_reg_buf[59] = v;
    v = 0;
    modbus_reg_buf[60] = v >> 8;
    modbus_reg_buf[61] = v;
    v = 0;
    modbus_reg_buf[62] = v >> 8;
    modbus_reg_buf[63] = v;
    v = 0;
    modbus_reg_buf[64] = v >> 8;
    modbus_reg_buf[65] = v;
    v = 0;
    modbus_reg_buf[66] = v >> 8;
    modbus_reg_buf[67] = v;
    v = 0;
    modbus_reg_buf[68] = v >> 8;
    modbus_reg_buf[69] = v;
    v = 0;
    modbus_reg_buf[70] = v >> 8;
    modbus_reg_buf[71] = v;
    v = 0;
    modbus_reg_buf[72] = v >> 8;
    modbus_reg_buf[73] = v;
    v = 0;
    modbus_reg_buf[74] = v >> 8;
    modbus_reg_buf[75] = v;
    v = 0;
    modbus_reg_buf[76] = v >> 8;
    modbus_reg_buf[77] = v;
    v = 0;
    modbus_reg_buf[78] = bms_packs_online[0];
    modbus_reg_buf[79] = 0x10;
    v = 0;
    modbus_reg_buf[80] = v >> 8;
    modbus_reg_buf[81] = v;
    v = 0;
    modbus_reg_buf[82] = v >> 8;
    modbus_reg_buf[83] = v;
    v = 0;
    modbus_reg_buf[84] = v >> 8;
    modbus_reg_buf[85] = v;
    v = 0;
    modbus_reg_buf[86] = v >> 8;
    modbus_reg_buf[87] = v;
    v = 0;
    modbus_reg_buf[88] = v >> 8;
    modbus_reg_buf[89] = v;
    v = 0;
    modbus_reg_buf[90] = v >> 8;
    modbus_reg_buf[91] = v;
    v = 0;
    modbus_reg_buf[92] = v >> 8;
    modbus_reg_buf[93] = v;
    v = 0;
    modbus_reg_buf[94] = v >> 8;
    modbus_reg_buf[95] = v;
    v = 0;
    modbus_reg_buf[96] = v >> 8;
    modbus_reg_buf[97] = v;
    v = 0;
    modbus_reg_buf[98] = v >> 8;
    modbus_reg_buf[99] = v;
    v = 0;
    modbus_reg_buf[100] = v >> 8;
    modbus_reg_buf[101] = v;
    v = 0;
    modbus_reg_buf[102] = v >> 8;
    modbus_reg_buf[103] = v;
    v = 0;
    modbus_reg_buf[104] = v >> 8;
    modbus_reg_buf[105] = v;
    v = 0;
    modbus_reg_buf[106] = v >> 8;
    modbus_reg_buf[107] = v;
    v = 0;
    modbus_reg_buf[108] = v >> 8;
    modbus_reg_buf[109] = v;
    v = 0;
    modbus_reg_buf[110] = v >> 8;
    modbus_reg_buf[111] = v;
    v = 0;
    modbus_reg_buf[112] = v >> 8;
    modbus_reg_buf[113] = v;
    v = 0;
    modbus_reg_buf[114] = v >> 8;
    modbus_reg_buf[115] = v;
    v = 0;
    modbus_reg_buf[116] = v >> 8;
    modbus_reg_buf[117] = v;
    v = 0;
    modbus_reg_buf[118] = v >> 8;
    modbus_reg_buf[119] = v;
}

// clang-format off
  /* at: __aeabi_fmul 0x0802E6D8, __aeabi_f2uiz 0x0802E698, __aeabi_f2iz 0x0802E660 */
// clang-format on
typedef __packed struct {
    ushort f0;
    ushort f2;
    ushort f4;
    ushort f6;
    ushort f8;
} modbus_unused_record_t;

/* modbus_unused_records is a byte array nothing writes (a316/docs/findings.md);
   UNUSED_IR_RECORDS reads it as 5-word records */
#define UNUSED_IR_RECORDS ((modbus_unused_record_t *)modbus_unused_records)

/* Function 4: reads input registers. Count 1..60, no crossing of a 60-register boundary (else
   error 0x84). The block is built in modbus_reg_buf and the asked part copied after the 16-byte
   header:

     0-59     the measurements and counters; IR0 is the run mode, or RUN_WARNING at charge status 6
              or while the meters are lost
     60-119   by slave (header comment); slave 0x37 and others get zeros
     120-179  13 records of modbus_unused_records, 4 words each (nothing writes them)
     180-239  IR217-224 DSP fault words bytes 0-15, IR225 auto test state, then DSP page 4 values,
              IR227 = 0x012C
     240-299  IR240 RMS of ADC ch0, IR243 modbus_ir243_value, IR246 ch5 current,
              IR258-260 and 265-267 offsets

   For a start of 300 or above no branch sets j, and the uninitialised j is then used as the CRC
   length and position (a316/docs/findings.md). */
void modbus_fc04_read_input(uchar *req) {
    int v;
    ushort i;
    int start;
    ushort j;
    int count;
    ushort crc;
    uchar err = 0;

    start = req[2];
    start = start << 8 | req[3];
    count = req[4];
    count = count << 8 | req[5];
    if (count > 60 || count == 0) {
        err = 1;
    }
    if (start + count > (start / 60 + 1) * 60) {
        err = 1;
    }
    for (i = 0; i < 10; i++) {
        modbus_reply[2 + i] = cfg_settings.inverter_serial[0][i];
    }
    for (i = 0; i < 4; i++) {
        modbus_reply[12 + i] = (req + 2)[i];
    }
    if (err == 1) {
        modbus_reply[1] = 0x84;
        crc = crc16_modbus((int)modbus_reply, 16);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_err_reply = 1;
        return;
    } else {
        for (i = 0; i < 0x78; i++) {
            modbus_reg_buf[i] = 0;
        }
        if (start < 60) {
            if (charge_status == CHG_WARNING || meter_link_state >= METER_LINK_LOST || batt_line_res_high >= 1) {
                v = RUN_WARNING;
            } else {
                v = inv_run_mode;
            }
            modbus_reg_buf[0] = 0;
            modbus_reg_buf[1] = v;
            modbus_reg_buf[2] = pv1_voltage >> 8;
            modbus_reg_buf[3] = (uchar)pv1_voltage;
            modbus_reg_buf[4] = pv2_voltage >> 8;
            modbus_reg_buf[5] = (uchar)pv2_voltage;
            modbus_reg_buf[6] = bus_p_voltage >> 8;
            modbus_reg_buf[7] = (uchar)bus_p_voltage;
            modbus_reg_buf[8] = v_n_bus >> 8;
            modbus_reg_buf[9] = (uchar)v_n_bus;
            modbus_reg_buf[10] = v_ac1 >> 8;
            modbus_reg_buf[11] = (uchar)v_ac1;
            v = energy_totals.batt_discharge_total + energy_totals.batt_charge_total;
            modbus_reg_buf[12] = (uint)v >> 0x18;
            modbus_reg_buf[13] = (uint)v >> 0x10;
            modbus_reg_buf[14] = v >> 8;
            modbus_reg_buf[15] = v;
            v = pv1_current / 10;
            modbus_reg_buf[16] = v >> 8;
            modbus_reg_buf[17] = v;
            v = pv2_current / 10;
            modbus_reg_buf[18] = v >> 8;
            modbus_reg_buf[19] = v;
            modbus_reg_buf[20] = (uint)(grid_current / 10) >> 8;
            modbus_reg_buf[21] = grid_current / 10;
            v = energy_totals.pv_total;
            modbus_reg_buf[22] = (uint)v >> 0x18;
            modbus_reg_buf[23] = (uint)v >> 0x10;
            modbus_reg_buf[24] = v >> 8;
            modbus_reg_buf[25] = v;
            modbus_reg_buf[26] = f_ac1 >> 8;
            modbus_reg_buf[27] = (uchar)f_ac1;
            v = charge_status;
            modbus_reg_buf[28] = v >> 8;
            modbus_reg_buf[29] = v;
            v = bus_hv_voltage;
            modbus_reg_buf[30] = v >> 8;
            modbus_reg_buf[31] = v;
            v = pf_inverter_output;
            modbus_reg_buf[32] = v >> 8;
            modbus_reg_buf[33] = v;
            v = energy_totals.pv1_day;
            modbus_reg_buf[34] = v >> 8;
            modbus_reg_buf[35] = v;
            v = (uint)p_pv1 / 10;
            modbus_reg_buf[36] = v >> 8;
            modbus_reg_buf[37] = v;
            v = energy_totals.pv2_day;
            modbus_reg_buf[38] = v >> 8;
            modbus_reg_buf[39] = v;
            v = (uint)p_pv2 / 10;
            modbus_reg_buf[40] = v >> 8;
            modbus_reg_buf[41] = v;
            v = e_grid_out_total;
            modbus_reg_buf[42] = (uint)v >> 0x18;
            modbus_reg_buf[43] = (uint)v >> 0x10;
            modbus_reg_buf[44] = v >> 8;
            modbus_reg_buf[45] = v;
            modbus_reg_buf[46] = 0;
            modbus_reg_buf[47] = 0;
            v = p_inverter_out / 10;
            modbus_reg_buf[48] = v >> 8;
            modbus_reg_buf[49] = v;
            v = e_grid_out_day;
            modbus_reg_buf[50] = v >> 8;
            modbus_reg_buf[51] = v;
            v = e_grid_in_day;
            modbus_reg_buf[52] = v >> 8;
            modbus_reg_buf[53] = v;
            v = e_inverter_in_total;
            modbus_reg_buf[54] = (uint)v >> 0x18;
            modbus_reg_buf[55] = (uint)v >> 0x10;
            modbus_reg_buf[56] = v >> 8;
            modbus_reg_buf[57] = v;
            modbus_reg_buf[58] = 0;
            modbus_reg_buf[59] = 0;
            v = p_grid_out / 10;
            modbus_reg_buf[60] = v >> 8;
            modbus_reg_buf[61] = v;
            v = (ushort)(p_eps_backup / 10);
            modbus_reg_buf[62] = v >> 8;
            modbus_reg_buf[63] = v;
            v = e_grid_in_total;
            modbus_reg_buf[64] = (uint)v >> 0x18;
            modbus_reg_buf[65] = (uint)v >> 0x10;
            modbus_reg_buf[66] = v >> 8;
            modbus_reg_buf[67] = v;
            v = 0;
            modbus_reg_buf[68] = v >> 8;
            modbus_reg_buf[69] = v;
            v = e_inverter_in_day;
            modbus_reg_buf[70] = v >> 8;
            modbus_reg_buf[71] = v;
            v = energy_totals.batt_charge_day;
            modbus_reg_buf[72] = v >> 8;
            modbus_reg_buf[73] = v;
            v = energy_totals.batt_discharge_day;
            modbus_reg_buf[74] = v >> 8;
            modbus_reg_buf[75] = v;
            v = inv_countdown;
            modbus_reg_buf[76] = v >> 8;
            modbus_reg_buf[77] = v;
            modbus_reg_buf[78] = (uint)fault_flags >> 0x18;
            modbus_reg_buf[79] = (uint)fault_flags >> 0x10;
            modbus_reg_buf[80] = (uint)(ushort)fault_flags >> 8;
            modbus_reg_buf[81] = (uchar)fault_flags;
            modbus_reg_buf[82] = (uint)heatsink_temp >> 8;
            modbus_reg_buf[83] = (uchar)heatsink_temp;
            v = (ushort)(p_load_demand / 10);
            modbus_reg_buf[84] = v >> 8;
            modbus_reg_buf[85] = v;
            v = (ushort)((uint)p_grid_apparent / 10);
            modbus_reg_buf[86] = v >> 8;
            modbus_reg_buf[87] = v;
            modbus_reg_buf[88] = (uint)e_inverter_out_day >> 8;
            modbus_reg_buf[89] = (uchar)e_inverter_out_day;
            modbus_reg_buf[90] = (uint)e_inverter_out_total >> 0x18;
            modbus_reg_buf[91] = (uint)e_inverter_out_total >> 0x10;
            modbus_reg_buf[92] = (uint)(ushort)e_inverter_out_total >> 8;
            modbus_reg_buf[93] = (uchar)e_inverter_out_total;
            v = (uint)energy_totals.work_time / 0x1c20;
            modbus_reg_buf[94] = (uint)v >> 0x18;
            modbus_reg_buf[95] = (uint)v >> 0x10;
            modbus_reg_buf[96] = v >> 8;
            modbus_reg_buf[97] = v;
            modbus_reg_buf[98] = sys_mode >> 8;
            modbus_reg_buf[99] = (uchar)sys_mode;
            modbus_reg_buf[100] = batt_voltage >> 8;
            modbus_reg_buf[101] = (uchar)batt_voltage;
            modbus_reg_buf[102] = (uint)batt_current >> 8;
            modbus_reg_buf[103] = (uchar)batt_current;
            modbus_reg_buf[104] = (uint)p_battery >> 8;
            modbus_reg_buf[105] = (uchar)p_battery;
            modbus_reg_buf[106] = eps_voltage >> 8;
            modbus_reg_buf[107] = (uchar)eps_voltage;
            modbus_reg_buf[108] = eps_frequency >> 8;
            modbus_reg_buf[109] = (uchar)eps_frequency;
            modbus_reg_buf[110] = (uint)charger_temp >> 8;
            modbus_reg_buf[111] = (uchar)charger_temp;
            modbus_reg_buf[112] = (uint)batt_temp >> 8;
            modbus_reg_buf[113] = (uchar)batt_temp;
            v = dsp_warning_word;
            if (meter_link_state >= METER_LINK_LOST) {
                v = v | 1;
            }
            if (batt_line_res_high >= 1) {
                v = v | 0x10;
            }
            modbus_reg_buf[114] = v >> 8;
            modbus_reg_buf[115] = v;
            modbus_reg_buf[116] = (uint)i_grid_port >> 8;
            modbus_reg_buf[117] = (uchar)i_grid_port;
            modbus_reg_buf[118] = batt_soc >> 8;
            modbus_reg_buf[119] = batt_soc;
            i = start * 2;
            j = 16;
            while (i < start * 2 + count * 2) {
                modbus_reply[j] = modbus_reg_buf[i];
                i++;
                j++;
            }
        } else if (start < 120) {
            modbus_ir_slave = req[0];
            if (modbus_ir_slave == 0x30) {
                modbus_fill_slave30_regs();
            } else if (modbus_ir_slave == 0x31) {
                modbus_fill_bcu_regs();
            } else if (modbus_ir_slave < 0x37 && modbus_ir_slave >= 0x32) {
                modbus_batt_index = modbus_ir_slave - 0x32;
                if (modbus_batt_index >= 0 && modbus_batt_index < 5) {
                    modbus_fill_battery_regs(modbus_batt_index);
                }
            }
            i = start * 2 - 120;
            j = 16;
            while (i < start * 2 + count * 2 - 120) {
                modbus_reply[j] = modbus_reg_buf[i];
                i++;
                j++;
            }
        } else if (start < 180) {
            for (i = 0; i < 13; i++) {
                modbus_reg_buf[0 + i * 8] = UNUSED_IR_RECORDS[i].f2 >> 8;
                modbus_reg_buf[1 + i * 8] = UNUSED_IR_RECORDS[i].f2;
                modbus_reg_buf[2 + i * 8] = UNUSED_IR_RECORDS[i].f4 >> 8;
                modbus_reg_buf[3 + i * 8] = UNUSED_IR_RECORDS[i].f4;
                modbus_reg_buf[4 + i * 8] = UNUSED_IR_RECORDS[i].f6 >> 8;
                modbus_reg_buf[5 + i * 8] = UNUSED_IR_RECORDS[i].f6;
                modbus_reg_buf[6 + i * 8] = UNUSED_IR_RECORDS[i].f8 >> 8;
                modbus_reg_buf[7 + i * 8] = UNUSED_IR_RECORDS[i].f8;
            }
            i = start * 2 - 240;
            j = 16;
            while (i < start * 2 + count * 2 - 240) {
                modbus_reply[j] = modbus_reg_buf[i];
                i++;
                j++;
            }
        } else if (start < 240) {
            modbus_reg_buf[74] = dsp_fault_words[0];
            modbus_reg_buf[75] = dsp_fault_words[1];
            modbus_reg_buf[76] = dsp_fault_words[2];
            modbus_reg_buf[77] = dsp_fault_words[3];
            modbus_reg_buf[78] = dsp_fault_words[4];
            modbus_reg_buf[79] = dsp_fault_words[5];
            modbus_reg_buf[80] = dsp_fault_words[6];
            modbus_reg_buf[81] = dsp_fault_words[7];
            modbus_reg_buf[82] = dsp_fault_words[8];
            modbus_reg_buf[83] = dsp_fault_words[9];
            modbus_reg_buf[84] = dsp_fault_words[10];
            modbus_reg_buf[85] = dsp_fault_words[11];
            modbus_reg_buf[86] = dsp_fault_words[12];
            modbus_reg_buf[87] = dsp_fault_words[13];
            modbus_reg_buf[88] = dsp_fault_words[14];
            modbus_reg_buf[89] = dsp_fault_words[15];
            modbus_reg_buf[90] = auto_test_state;
            modbus_reg_buf[91] = autotest_step[0];
            modbus_reg_buf[92] = autotest_count >> 8;
            modbus_reg_buf[93] = autotest_count;
            modbus_reg_buf[94] = 1;
            modbus_reg_buf[95] = 0x2c;
            modbus_reg_buf[96] = 0;
            modbus_reg_buf[97] = autotest_result[0];
            modbus_reg_buf[98] = autotest_limit_value / 256;
            modbus_reg_buf[99] = autotest_limit_value % 256;
            modbus_reg_buf[100] = autotest_time_limit / 256;
            modbus_reg_buf[101] = autotest_time_limit % 256;
            modbus_reg_buf[102] = fault_ac_readback / 256;
            modbus_reg_buf[103] = fault_ac_readback % 256;
            modbus_reg_buf[104] = autotest_test_value / 256;
            modbus_reg_buf[105] = autotest_test_value % 256;
            modbus_reg_buf[106] = autotest_trip_value / 256;
            modbus_reg_buf[107] = autotest_trip_value % 256;
            modbus_reg_buf[108] = autotest_trip_time / 256;
            modbus_reg_buf[109] = autotest_trip_time % 256;
            i = start * 2 - 360;
            j = 16;
            while (i < start * 2 + count * 2 - 360) {
                modbus_reply[j] = modbus_reg_buf[i];
                i++;
                j++;
            }
        } else if (start < 300) {
            v = adc_rms_ch0;
            modbus_reg_buf[0] = v >> 8;
            modbus_reg_buf[1] = v;
            v = 0;
            modbus_reg_buf[2] = v >> 8;
            modbus_reg_buf[3] = v;
            v = 0;
            modbus_reg_buf[4] = v >> 8;
            modbus_reg_buf[5] = v;
            v = modbus_ir243_value;
            modbus_reg_buf[6] = v >> 8;
            modbus_reg_buf[7] = v;
            v = 0;
            modbus_reg_buf[8] = v >> 8;
            modbus_reg_buf[9] = v;
            v = 0;
            modbus_reg_buf[10] = v >> 8;
            modbus_reg_buf[11] = v;
            v = i_rms_ch5;
            modbus_reg_buf[12] = v >> 8;
            modbus_reg_buf[13] = v;
            v = cal_gains.offset_pv1_v;
            modbus_reg_buf[36] = v >> 8;
            modbus_reg_buf[37] = v;
            v = cal_gains.offset_pv2_v;
            modbus_reg_buf[38] = v >> 8;
            modbus_reg_buf[39] = v;
            v = cal_gains.offset_bus_v;
            modbus_reg_buf[40] = v >> 8;
            modbus_reg_buf[41] = v;
            v = 0;
            modbus_reg_buf[42] = v >> 8;
            modbus_reg_buf[43] = v;
            v = 0;
            modbus_reg_buf[44] = v >> 8;
            modbus_reg_buf[45] = v;
            v = 0;
            modbus_reg_buf[46] = v >> 8;
            modbus_reg_buf[47] = v;
            v = 0;
            modbus_reg_buf[48] = v >> 8;
            modbus_reg_buf[49] = v;
            v = cal_gains.offset_pv1_i;
            modbus_reg_buf[50] = v >> 8;
            modbus_reg_buf[51] = v;
            v = cal_gains.offset_pv2_i;
            modbus_reg_buf[52] = v >> 8;
            modbus_reg_buf[53] = v;
            v = cal_gains.offset_hr4363;
            modbus_reg_buf[54] = v >> 8;
            modbus_reg_buf[55] = v;
            v = 0;
            modbus_reg_buf[56] = v >> 8;
            modbus_reg_buf[57] = v;
            v = 0;
            modbus_reg_buf[58] = v >> 8;
            modbus_reg_buf[59] = v;
            v = 0;
            modbus_reg_buf[60] = v >> 8;
            modbus_reg_buf[61] = v;
            v = 0;
            modbus_reg_buf[62] = v >> 8;
            modbus_reg_buf[63] = v;
            v = 0;
            modbus_reg_buf[64] = v >> 8;
            modbus_reg_buf[65] = v;
            v = 0;
            modbus_reg_buf[66] = v >> 8;
            modbus_reg_buf[67] = v;
            v = 0;
            modbus_reg_buf[68] = v >> 8;
            modbus_reg_buf[69] = v;
            v = 0;
            modbus_reg_buf[70] = v >> 8;
            modbus_reg_buf[71] = v;
            v = 0;
            modbus_reg_buf[72] = v >> 8;
            modbus_reg_buf[73] = v;
            v = 0;
            modbus_reg_buf[74] = v >> 8;
            modbus_reg_buf[75] = v;
            i = start * 2 - 480;
            j = 16;
            while (i < start * 2 + count * 2 - 480) {
                modbus_reply[j] = modbus_reg_buf[i];
                i++;
                j++;
            }
        }
        crc = crc16_modbus((int)modbus_reply, j);
        modbus_reply[j] = crc;
        modbus_reply[j + 1] = crc >> 8;
    }
}

/* match: the cal_gains offset reads here load a word at the field and keep its low
   half, (ushort)(*(int *)&x.f); as (ushort)x.f the load is a halfword and the bytes differ */
/* Function 3: reads holding registers. Count 1..60, no crossing of a 60-register boundary (else
   error 0x83). Ranges:

     0-59      identity, versions, clock, main settings
     60-119    block 1 grid limits and battery settings (HR84-93, 99, 100, 103-107, 117-119 zero)
     120-179   block 1 power-quality settings, HR127 auto test, HR175 calibration request
     180-299   zeros
     300-359   block 1 (HR300-318) and HR329 forcing; the rest zero

   For any start of 360 or above no branch sets reply_idx, and the uninitialised reply_idx is then
   used as the CRC length and position (a316/docs/findings.md). So the calibration registers can be
   written but not read back.

   match: the register numbers are doubled with * 2; with << 1 the instructions are the same but
   start_reg and i swap registers. */
void modbus_fc03_read_holding(uchar *req) {
    int reg_value;
    int start_reg;
    int i;
    ushort reply_idx;
    int reg_count;
    ushort crc;
    int read_error;

    read_error = 0;
    start_reg = req[2];
    start_reg = req[3] | start_reg << 8;
    reg_count = req[4];
    reg_count = req[5] | reg_count << 8;
    if (reg_count > 0x3c || reg_count == 0) {
        read_error = 1;
    }
    if (start_reg + reg_count > (start_reg / 0x3c + 1 << 4) - (start_reg / 0x3c + 1) << 2) {
        read_error = 1;
    }
    for (i = 0; i < 0xa; i = (ushort)(i + 1)) {
        modbus_reply[2 + i] = cfg_settings.inverter_serial[0][i];
    }
    for (i = 0; i < 4; i = (ushort)(i + 1)) {
        modbus_reply[0xc + i] = *(req + 2 + i);
    }
    if (read_error == 1) {
        modbus_reply[1] = 0x83;
        crc = crc16_modbus(&modbus_reply[0], 0x10);
        modbus_reply[16] = crc;
        modbus_reply[17] = crc >> 8;
        modbus_err_reply = 1;
        return;
    }
    for (i = 0; i < 0x78; i = (ushort)(i + 1)) {
        modbus_reg_buf[i] = 0;
    }
    if (start_reg < 0x3c) {
        if ((uchar)cfg_settings.inverter_module_l == 0x32) {
            reg_value = 0x2001;
        } else {
            if ((uchar)cfg_settings.inverter_module_l == 0x2e) {
                reg_value = 0x2002;
            } else {
                if ((uchar)cfg_settings.inverter_module_l == 0x24) {
                    reg_value = 0x2003;
                }
            }
        }
        modbus_reg_buf[0] = (uint)reg_value >> 8;
        modbus_reg_buf[1] = reg_value;
        modbus_reg_buf[2] = cfg_settings.inverter_module_h >> 8;
        modbus_reg_buf[3] = (uchar)cfg_settings.inverter_module_h;
        modbus_reg_buf[4] = cfg_settings.inverter_module_l >> 8;
        modbus_reg_buf[5] = (uchar)cfg_settings.inverter_module_l;
        modbus_reg_buf[6] = num_mppt_phases >> 8;
        modbus_reg_buf[7] = (uchar)num_mppt_phases;
        modbus_reg_buf[8] = (uint)grid_power_max_pv >> 0x18;
        modbus_reg_buf[9] = (uint)grid_power_max_pv >> 0x10;
        modbus_reg_buf[10] = (uint)(ushort)grid_power_max_pv >> 8;
        modbus_reg_buf[11] = (uchar)grid_power_max_pv;
        reg_value = 0xe10;
        modbus_reg_buf[12] = (uint)reg_value >> 8;
        modbus_reg_buf[13] = reg_value;
        reg_value = cfg_settings.enable_ammeter;
        modbus_reg_buf[14] = (uint)reg_value >> 8;
        modbus_reg_buf[15] = reg_value;
        for (i = 0; i < 0xa; i = (ushort)(i + 1)) {
            modbus_reg_buf[16 + i] = bms_serial_bytes[i];
        }
        for (i = 0; i < 0xa; i = (ushort)(i + 1)) {
            modbus_reg_buf[26 + i] = cfg_settings.inverter_serial[0][i];
        }
        modbus_reg_buf[36] = bms_fw_version >> 8;
        modbus_reg_buf[37] = (uchar)bms_fw_version;
        modbus_reg_buf[38] = dsp_version_hr19 >> 8;
        modbus_reg_buf[39] = (uchar)dsp_version_hr19;
        modbus_reg_buf[40] = 0;
        modbus_reg_buf[41] = cfg_settings.enable_charge_target;
        modbus_reg_buf[42] = 0;
        modbus_reg_buf[43] = 0xbb;
        modbus_reg_buf[44] = 0;
        modbus_reg_buf[45] = usb_device_inserted;
        modbus_reg_buf[46] = 0;
        modbus_reg_buf[47] = peek_chip[0];
        reg_value = peek_addr;
        modbus_reg_buf[48] = (uint)reg_value >> 8;
        modbus_reg_buf[49] = reg_value;
        if (peek_chip[0] == 0) {
            reg_value = peek_value;
        } else {
            if (peek_addr >= 0 && peek_addr < 0x10000) {
                reg_value = *(ushort *)(peek_addr + 0x20000000);
            } else {
                reg_value = 0;
            }
        }
        modbus_reg_buf[50] = (uint)reg_value >> 8;
        modbus_reg_buf[51] = reg_value;
        reg_value = cfg_settings.grid_port_max_power;
        modbus_reg_buf[52] = (uint)reg_value >> 8;
        modbus_reg_buf[53] = reg_value;
        modbus_reg_buf[54] = 0;
        modbus_reg_buf[55] = cfg_settings.battery_power_mode;
        modbus_reg_buf[56] = 0;
        modbus_reg_buf[57] = cfg_settings.enable_60hz_freq_mode;
        modbus_reg_buf[58] = 0;
        modbus_reg_buf[59] = cfg_settings.soc_force_adjust;
        modbus_reg_buf[60] = 0;
        modbus_reg_buf[61] = cfg_settings.modbus_address;
        modbus_reg_buf[62] = 0;
        modbus_reg_buf[63] = hr31_value;
        modbus_reg_buf[64] = 0;
        modbus_reg_buf[65] = hr32_value;
        modbus_reg_buf[66] = 0;
        modbus_reg_buf[67] = cfg_settings.user_code;
        reg_value = 0x8c;
        modbus_reg_buf[68] = (uint)reg_value >> 8;
        modbus_reg_buf[69] = reg_value;
        reg_value = rtc_time.year;
        modbus_reg_buf[70] = (uint)reg_value >> 8;
        modbus_reg_buf[71] = reg_value;
        reg_value = rtc_time.month;
        modbus_reg_buf[72] = (uint)reg_value >> 8;
        modbus_reg_buf[73] = reg_value;
        reg_value = rtc_time.date;
        modbus_reg_buf[74] = (uint)reg_value >> 8;
        modbus_reg_buf[75] = reg_value;
        reg_value = rtc_time.hour;
        modbus_reg_buf[76] = (uint)reg_value >> 8;
        modbus_reg_buf[77] = reg_value;
        reg_value = rtc_time.min;
        modbus_reg_buf[78] = (uint)reg_value >> 8;
        modbus_reg_buf[79] = reg_value;
        reg_value = rtc_time.sec;
        modbus_reg_buf[80] = (uint)reg_value >> 8;
        modbus_reg_buf[81] = reg_value;
        reg_value = cfg_settings.enable_drm_rj45;
        modbus_reg_buf[82] = (uint)reg_value >> 8;
        modbus_reg_buf[83] = reg_value;
        reg_value = cfg_settings.enable_reverse_ct_clamp;
        modbus_reg_buf[84] = (uint)reg_value >> 8;
        modbus_reg_buf[85] = reg_value;
        modbus_reg_buf[86] = 0;
        modbus_reg_buf[87] = cfg_settings.meter_dir_judged;
        reg_value = cfg_settings.discharge_slot_2_start;
        modbus_reg_buf[88] = (uint)reg_value >> 8;
        modbus_reg_buf[89] = reg_value;
        reg_value = cfg_settings.discharge_slot_2_end;
        modbus_reg_buf[90] = (uint)reg_value >> 8;
        modbus_reg_buf[91] = reg_value;
        reg_value = bms_chip_version;
        modbus_reg_buf[92] = (uint)reg_value >> 8;
        modbus_reg_buf[93] = reg_value;
        reg_value = cfg_settings.meter_type;
        modbus_reg_buf[94] = (uint)reg_value >> 8;
        modbus_reg_buf[95] = reg_value;
        reg_value = cfg_settings.reverse_115_meter_dir;
        modbus_reg_buf[96] = (uint)reg_value >> 8;
        modbus_reg_buf[97] = reg_value;
        reg_value = cfg_settings.reverse_418_meter_dir;
        modbus_reg_buf[98] = (uint)reg_value >> 8;
        modbus_reg_buf[99] = reg_value;
        modbus_reg_buf[100] = cfg_settings.active_power_rate >> 8;
        modbus_reg_buf[101] = cfg_settings.active_power_rate;
        modbus_reg_buf[102] = cfg_settings.reactive_power_rate >> 8;
        modbus_reg_buf[103] = cfg_settings.reactive_power_rate;
        modbus_reg_buf[104] = cfg_settings.power_factor >> 8;
        modbus_reg_buf[105] = (uchar)cfg_settings.power_factor;
        reg_value = cfg_settings.f09;
        reg_value = cfg_settings.inverter_state | reg_value << 8;
        modbus_reg_buf[106] = (uint)reg_value >> 8;
        modbus_reg_buf[107] = reg_value;
        modbus_reg_buf[108] = 0;
        modbus_reg_buf[109] = cfg_settings.battery_type;
        if (batt_capacity_bms > 0) {
            reg_value = batt_capacity_bms;
        } else {
            reg_value = cfg_settings.battery_capacity;
        }
        modbus_reg_buf[110] = (uint)reg_value >> 8;
        modbus_reg_buf[111] = reg_value;
        reg_value = cfg_settings.discharge_slot_1_start;
        modbus_reg_buf[112] = (uint)reg_value >> 8;
        modbus_reg_buf[113] = reg_value;
        reg_value = cfg_settings.discharge_slot_1_end;
        modbus_reg_buf[114] = (uint)reg_value >> 8;
        modbus_reg_buf[115] = reg_value;
        reg_value = cfg_settings.enable_auto_judge_battery_type;
        modbus_reg_buf[116] = (uint)reg_value >> 8;
        modbus_reg_buf[117] = reg_value;
        reg_value = cfg_settings.enable_discharge;
        modbus_reg_buf[118] = (uint)reg_value >> 8;
        modbus_reg_buf[119] = reg_value;
        i = 0xffff & start_reg * 2;
        reply_idx = 0x10;
        while ((start_reg * 2) + (reg_count * 2) > i) {
            modbus_reply[reply_idx] = modbus_reg_buf[i];
            i = (ushort)(i + 1);
            reply_idx++;
        }
    L_23:;
    } else {
        if (start_reg < 0x78) {
            modbus_reg_buf[0] = cfg_settings.v_pv_input_start >> 8;
            modbus_reg_buf[1] = (uchar)cfg_settings.v_pv_input_start;
            modbus_reg_buf[2] = cfg_settings.inverter_start_time >> 8;
            modbus_reg_buf[3] = (uchar)cfg_settings.inverter_start_time;
            reg_value = cfg_settings.inverter_restart_delay;
            modbus_reg_buf[4] = (uint)reg_value >> 8;
            modbus_reg_buf[5] = reg_value;
            modbus_reg_buf[6] = cfg_settings.v_ac_low_out >> 8;
            modbus_reg_buf[7] = (uchar)cfg_settings.v_ac_low_out;
            modbus_reg_buf[8] = cfg_settings.v_ac_high_out >> 8;
            modbus_reg_buf[9] = (uchar)cfg_settings.v_ac_high_out;
            modbus_reg_buf[10] = cfg_settings.f_ac_low_out >> 8;
            modbus_reg_buf[11] = (uchar)cfg_settings.f_ac_low_out;
            modbus_reg_buf[12] = cfg_settings.f_ac_high_out >> 8;
            modbus_reg_buf[13] = (uchar)cfg_settings.f_ac_high_out;
            reg_value = cfg_settings.v_ac_low_out_time;
            modbus_reg_buf[14] = (uint)reg_value >> 8;
            modbus_reg_buf[15] = reg_value;
            reg_value = cfg_settings.v_ac_high_out_time;
            modbus_reg_buf[16] = (uint)reg_value >> 8;
            modbus_reg_buf[17] = reg_value;
            reg_value = cfg_settings.f_ac_low_out_time;
            modbus_reg_buf[18] = (uint)reg_value >> 8;
            modbus_reg_buf[19] = reg_value;
            reg_value = cfg_settings.f_ac_high_out_time;
            modbus_reg_buf[20] = (uint)reg_value >> 8;
            modbus_reg_buf[21] = reg_value;
            reg_value = cfg_settings.v_ac_low_in;
            modbus_reg_buf[22] = (uint)reg_value >> 8;
            modbus_reg_buf[23] = reg_value;
            reg_value = cfg_settings.v_ac_high_in;
            modbus_reg_buf[24] = (uint)reg_value >> 8;
            modbus_reg_buf[25] = reg_value;
            reg_value = cfg_settings.f_ac_low_in;
            modbus_reg_buf[26] = (uint)reg_value >> 8;
            modbus_reg_buf[27] = reg_value;
            reg_value = cfg_settings.f_ac_high_in;
            modbus_reg_buf[28] = (uint)reg_value >> 8;
            modbus_reg_buf[29] = reg_value;
            reg_value = cfg_settings.v_ac_low_in_time;
            modbus_reg_buf[30] = (uint)reg_value >> 8;
            modbus_reg_buf[31] = reg_value;
            reg_value = cfg_settings.v_ac_high_in_time;
            modbus_reg_buf[32] = (uint)reg_value >> 8;
            modbus_reg_buf[33] = reg_value;
            reg_value = cfg_settings.f_ac_low_in_time;
            modbus_reg_buf[34] = (uint)reg_value >> 8;
            modbus_reg_buf[35] = reg_value;
            reg_value = cfg_settings.f_ac_high_in_time;
            modbus_reg_buf[36] = (uint)reg_value >> 8;
            modbus_reg_buf[37] = reg_value;
            reg_value = cfg_settings.v_ac_low_c;
            modbus_reg_buf[38] = (uint)reg_value >> 8;
            modbus_reg_buf[39] = reg_value;
            reg_value = cfg_settings.v_ac_high_c;
            modbus_reg_buf[40] = (uint)reg_value >> 8;
            modbus_reg_buf[41] = reg_value;
            reg_value = cfg_settings.f_ac_low_c;
            modbus_reg_buf[42] = (uint)reg_value >> 8;
            modbus_reg_buf[43] = reg_value;
            reg_value = cfg_settings.f_ac_high_c;
            modbus_reg_buf[44] = (uint)reg_value >> 8;
            modbus_reg_buf[45] = reg_value;
            reg_value = cfg_settings.v_10_min_protection;
            modbus_reg_buf[46] = (uint)reg_value >> 8;
            modbus_reg_buf[47] = reg_value;
            reg_value = cfg_settings.charge_slot_1_start;
            modbus_reg_buf[68] = (uint)reg_value >> 8;
            modbus_reg_buf[69] = reg_value;
            reg_value = cfg_settings.charge_slot_1_end;
            modbus_reg_buf[70] = (uint)reg_value >> 8;
            modbus_reg_buf[71] = reg_value;
            reg_value = cfg_settings.enable_charge;
            modbus_reg_buf[72] = 0;
            modbus_reg_buf[73] = reg_value;
            reg_value = cfg_settings.battery_low_voltage_limit;
            modbus_reg_buf[74] = (uint)reg_value >> 8;
            modbus_reg_buf[75] = reg_value;
            reg_value = cfg_settings.battery_high_voltage_limit;
            modbus_reg_buf[76] = (uint)reg_value >> 8;
            modbus_reg_buf[77] = reg_value;
            reg_value = cfg_settings.grid_import_limit_amps;
            modbus_reg_buf[82] = (uint)reg_value >> 8;
            modbus_reg_buf[83] = reg_value;
            reg_value = (uint)cfg_settings.import_eps_flags >> 6 & 1;
            modbus_reg_buf[84] = (uint)reg_value >> 8;
            modbus_reg_buf[85] = reg_value;
            reg_value = cfg_settings.night_charge_minutes;
            modbus_reg_buf[96] = (uint)reg_value >> 8;
            modbus_reg_buf[97] = reg_value;
            reg_value = cfg_settings.bms_full_poll;
            modbus_reg_buf[98] = (uint)reg_value >> 8;
            modbus_reg_buf[99] = reg_value;
            reg_value = cfg_settings.battery_soc_reserve;
            modbus_reg_buf[100] = (uint)reg_value >> 8;
            modbus_reg_buf[101] = reg_value;
            reg_value = cfg_settings.battery_charge_limit;
            modbus_reg_buf[102] = (uint)reg_value >> 8;
            modbus_reg_buf[103] = reg_value;
            reg_value = cfg_settings.battery_discharge_limit;
            modbus_reg_buf[104] = (uint)reg_value >> 8;
            modbus_reg_buf[105] = reg_value;
            reg_value = cfg_settings.fault_led_enable;
            modbus_reg_buf[106] = (uint)reg_value >> 8;
            modbus_reg_buf[107] = reg_value;
            reg_value = cfg_settings.battery_discharge_min_power_reserve;
            modbus_reg_buf[108] = (uint)reg_value >> 8;
            modbus_reg_buf[109] = reg_value;
            reg_value = cfg_settings.island_detect_enable;
            modbus_reg_buf[110] = (uint)reg_value >> 8;
            modbus_reg_buf[111] = reg_value;
            reg_value = cfg_settings.charge_target_soc;
            modbus_reg_buf[112] = (uint)reg_value >> 8;
            modbus_reg_buf[113] = reg_value;
            i = (ushort)((start_reg * 2) - 0x78);
            reply_idx = 0x10;
            while ((start_reg * 2) + (reg_count * 2) - 0x78 > i) {
                modbus_reply[reply_idx] = modbus_reg_buf[i];
                i = (ushort)(i + 1);
                reply_idx++;
            }
            goto L_23;
        }
        if (start_reg < 0xb4) {
            reg_value = cfg_settings.freq_stage_sel;
            modbus_reg_buf[2] = (uint)reg_value >> 8;
            modbus_reg_buf[3] = reg_value;
            reg_value = cfg_settings.reactive_power_mode;
            modbus_reg_buf[4] = (uint)reg_value >> 8;
            modbus_reg_buf[5] = reg_value;
            reg_value = cfg_settings.ofr_droop;
            modbus_reg_buf[6] = (uint)reg_value >> 8;
            modbus_reg_buf[7] = reg_value;
            reg_value = fast_trip_on;
            modbus_reg_buf[8] = (uint)reg_value >> 8;
            modbus_reg_buf[9] = reg_value;
            reg_value = cfg_settings.freq_response_mode;
            modbus_reg_buf[10] = (uint)reg_value >> 8;
            modbus_reg_buf[11] = reg_value;
            reg_value = 0;
            modbus_reg_buf[12] = (uint)reg_value >> 8;
            modbus_reg_buf[13] = reg_value;
            reg_value = auto_test_state;
            modbus_reg_buf[14] = (uint)reg_value >> 8;
            modbus_reg_buf[15] = reg_value;
            reg_value = cfg_settings.hr128;
            modbus_reg_buf[16] = (uint)reg_value >> 8;
            modbus_reg_buf[17] = reg_value;
            modbus_reg_buf[18] = cfg_settings.save_reactive_settings >> 8;
            modbus_reg_buf[19] = cfg_settings.save_reactive_settings;
            reg_value = cfg_settings.pf_curve_p1;
            modbus_reg_buf[20] = (uint)reg_value >> 8;
            modbus_reg_buf[21] = reg_value;
            reg_value = cfg_settings.pf_curve_pf1;
            modbus_reg_buf[22] = (uint)reg_value >> 8;
            modbus_reg_buf[23] = reg_value;
            reg_value = cfg_settings.pf_curve_p2;
            modbus_reg_buf[24] = (uint)reg_value >> 8;
            modbus_reg_buf[25] = reg_value;
            reg_value = cfg_settings.pf_curve_pf2;
            modbus_reg_buf[26] = (uint)reg_value >> 8;
            modbus_reg_buf[27] = reg_value;
            reg_value = cfg_settings.pf_curve_p3;
            modbus_reg_buf[28] = (uint)reg_value >> 8;
            modbus_reg_buf[29] = reg_value;
            reg_value = cfg_settings.pf_curve_pf3;
            modbus_reg_buf[30] = (uint)reg_value >> 8;
            modbus_reg_buf[31] = reg_value;
            reg_value = cfg_settings.pf_curve_p4;
            modbus_reg_buf[32] = (uint)reg_value >> 8;
            modbus_reg_buf[33] = reg_value;
            reg_value = cfg_settings.pf_curve_pf4;
            modbus_reg_buf[34] = (uint)reg_value >> 8;
            modbus_reg_buf[35] = reg_value;
            reg_value = cfg_settings.qu_v_high1;
            modbus_reg_buf[36] = (uint)reg_value >> 8;
            modbus_reg_buf[37] = reg_value;
            reg_value = cfg_settings.qu_v_high2;
            modbus_reg_buf[38] = (uint)reg_value >> 8;
            modbus_reg_buf[39] = reg_value;
            reg_value = cfg_settings.qu_v_low1;
            modbus_reg_buf[40] = (uint)reg_value >> 8;
            modbus_reg_buf[41] = reg_value;
            reg_value = cfg_settings.qu_v_low2;
            modbus_reg_buf[42] = (uint)reg_value >> 8;
            modbus_reg_buf[43] = reg_value;
            reg_value = cfg_settings.qu_lock_in_p;
            modbus_reg_buf[44] = (uint)reg_value >> 8;
            modbus_reg_buf[45] = reg_value;
            reg_value = cfg_settings.qu_lock_out_p;
            modbus_reg_buf[46] = (uint)reg_value >> 8;
            modbus_reg_buf[47] = reg_value;
            reg_value = cfg_settings.pfp_lock_in_v;
            modbus_reg_buf[48] = (uint)reg_value >> 8;
            modbus_reg_buf[49] = reg_value;
            reg_value = cfg_settings.pfp_lock_out_v;
            modbus_reg_buf[50] = (uint)reg_value >> 8;
            modbus_reg_buf[51] = reg_value;
            reg_value = cfg_settings.ram_only_writes;
            modbus_reg_buf[92] = (uint)reg_value >> 8;
            modbus_reg_buf[93] = reg_value;
            reg_value = batt_cal_request;
            modbus_reg_buf[110] = (uint)reg_value >> 8;
            modbus_reg_buf[111] = reg_value;
            reg_value = cfg_settings.grid_func_bits;
            modbus_reg_buf[112] = (uint)reg_value >> 8;
            modbus_reg_buf[113] = reg_value;
            reg_value = cfg_settings.hr177;
            modbus_reg_buf[114] = (uint)reg_value >> 8;
            modbus_reg_buf[115] = reg_value;
            reg_value = cfg_settings.export_limit_on;
            modbus_reg_buf[116] = (uint)reg_value >> 8;
            modbus_reg_buf[117] = reg_value;
            reg_value = cfg_settings.line_res_check_enable;
            modbus_reg_buf[118] = (uint)reg_value >> 8;
            modbus_reg_buf[119] = reg_value;
            i = (ushort)((start_reg * 2) - 0xf0);
            reply_idx = 0x10;
            while ((start_reg * 2) + (reg_count * 2) - 0xf0 > i) {
                modbus_reply[reply_idx] = modbus_reg_buf[i];
                i = (ushort)(i + 1);
                reply_idx++;
            }
            goto L_23;
        }
        if (start_reg < 0xf0) {
            reg_value = 0;
            modbus_reg_buf[0] = (uint)reg_value >> 8;
            modbus_reg_buf[1] = reg_value;
            reg_value = 0;
            modbus_reg_buf[2] = (uint)reg_value >> 8;
            modbus_reg_buf[3] = reg_value;
            reg_value = 0;
            modbus_reg_buf[4] = (uint)reg_value >> 8;
            modbus_reg_buf[5] = reg_value;
            reg_value = 0;
            modbus_reg_buf[6] = (uint)reg_value >> 8;
            modbus_reg_buf[7] = reg_value;
            reg_value = 0;
            modbus_reg_buf[8] = (uint)reg_value >> 8;
            modbus_reg_buf[9] = reg_value;
            reg_value = 0;
            modbus_reg_buf[10] = (uint)reg_value >> 8;
            modbus_reg_buf[11] = reg_value;
            i = (ushort)((start_reg * 2) - 0x168);
            reply_idx = 0x10;
            while ((start_reg * 2) + (reg_count * 2) - 0x168 > i) {
                modbus_reply[reply_idx] = modbus_reg_buf[i];
                i = (ushort)(i + 1);
                reply_idx++;
            }
            goto L_23;
        }
        if (start_reg < 0x12c) {
            reg_value = 0;
            modbus_reg_buf[0] = (uint)reg_value >> 8;
            modbus_reg_buf[1] = reg_value;
            reg_value = 0;
            modbus_reg_buf[2] = (uint)reg_value >> 8;
            modbus_reg_buf[3] = reg_value;
            reg_value = 0;
            modbus_reg_buf[4] = (uint)reg_value >> 8;
            modbus_reg_buf[5] = reg_value;
            reg_value = 0;
            modbus_reg_buf[6] = (uint)reg_value >> 8;
            modbus_reg_buf[7] = reg_value;
            reg_value = 0;
            modbus_reg_buf[8] = (uint)reg_value >> 8;
            modbus_reg_buf[9] = reg_value;
            reg_value = 0;
            modbus_reg_buf[10] = (uint)reg_value >> 8;
            modbus_reg_buf[11] = reg_value;
            i = (ushort)((start_reg * 2) - 0x1e0);
            reply_idx = 0x10;
            while ((start_reg * 2) + (reg_count * 2) - 0x1e0 > i) {
                modbus_reply[reply_idx] = modbus_reg_buf[i];
                i = (ushort)(i + 1);
                reply_idx++;
            }
            goto L_23;
        }
        if (start_reg < 0x168) {
            reg_value = cfg_settings.ofr_delay;
            modbus_reg_buf[0] = (uint)reg_value >> 8;
            modbus_reg_buf[1] = reg_value;
            reg_value = cfg_settings.q_pt1_tau;
            modbus_reg_buf[2] = (uint)reg_value >> 8;
            modbus_reg_buf[3] = reg_value;
            reg_value = cfg_settings.power_ramp_rate_reconnect;
            modbus_reg_buf[4] = (uint)reg_value >> 8;
            modbus_reg_buf[5] = reg_value;
            reg_value = cfg_settings.ofr_recover_delay;
            modbus_reg_buf[6] = (uint)reg_value >> 8;
            modbus_reg_buf[7] = reg_value;
            reg_value = 0;
            modbus_reg_buf[8] = (uint)reg_value >> 8;
            modbus_reg_buf[9] = reg_value;
            reg_value = cfg_settings.pv_mode_cfg;
            modbus_reg_buf[10] = 0;
            modbus_reg_buf[11] = reg_value;
            reg_value = cfg_settings.power_ramp_rate;
            modbus_reg_buf[12] = (uint)reg_value >> 8;
            modbus_reg_buf[13] = reg_value;
            reg_value = cfg_settings.grid_v_nominal;
            modbus_reg_buf[14] = (uint)reg_value >> 8;
            modbus_reg_buf[15] = reg_value;
            reg_value = cfg_settings.batt_charge_power_max;
            modbus_reg_buf[16] = (uint)reg_value >> 8;
            modbus_reg_buf[17] = reg_value;
            reg_value = cfg_settings.batt_charge_current_max;
            modbus_reg_buf[18] = (uint)reg_value >> 8;
            modbus_reg_buf[19] = reg_value;
            reg_value = cfg_settings.charge_target_soc_now;
            modbus_reg_buf[20] = 0;
            modbus_reg_buf[21] = reg_value;
            reg_value = cfg_settings.hr311;
            modbus_reg_buf[22] = 0;
            modbus_reg_buf[23] = reg_value;
            reg_value = cfg_settings.hr312;
            modbus_reg_buf[24] = (uint)reg_value >> 8;
            modbus_reg_buf[25] = reg_value;
            reg_value = cfg_settings.force_charge_pct;
            modbus_reg_buf[26] = 0;
            modbus_reg_buf[27] = reg_value;
            reg_value = cfg_settings.force_discharge_pct;
            modbus_reg_buf[28] = 0;
            modbus_reg_buf[29] = reg_value;
            reg_value = cfg_settings.fast_trip_v_low;
            modbus_reg_buf[30] = (uint)reg_value >> 8;
            modbus_reg_buf[31] = reg_value;
            reg_value = cfg_settings.fast_trip_v_high;
            modbus_reg_buf[32] = (uint)reg_value >> 8;
            modbus_reg_buf[33] = reg_value;
            reg_value = cfg_settings.import_eps_flags & EPS_ENABLE;
            modbus_reg_buf[34] = (uint)reg_value >> 8;
            modbus_reg_buf[35] = reg_value;
            reg_value = cfg_settings.sched_window;
            modbus_reg_buf[36] = 0;
            modbus_reg_buf[37] = reg_value;
            reg_value = force_state_hr329;
            modbus_reg_buf[58] = 0;
            modbus_reg_buf[59] = reg_value;
            i = (ushort)((start_reg * 2) - 0x258);
            reply_idx = 0x10;
            while ((start_reg * 2) + (reg_count * 2) - 0x258 > i) {
                modbus_reply[reply_idx] = modbus_reg_buf[i];
                i = (ushort)(i + 1);
                reply_idx++;
            }
        }
    }
    crc = crc16_modbus(&modbus_reply[0], reply_idx);
    modbus_reply[reply_idx] = crc;
    modbus_reply[reply_idx + 1] = crc >> 8;
    return;
}

/* Handles one request from either transport (modbus_src).

   The CRC check differs by transport. USB: an 8-byte request must carry its CRC low byte first
   at 6-7; an FC16 request (CRC over 6 + 2 x count bytes, count capped at 100) is checked at its
   end high byte first. RS485: the CRC must be high byte first (at 6-7, or at the end of an FC16
   request). The replies always send the CRC low byte first. So a standard Modbus master on
   RS485, which sends low byte first, is refused (a316/docs/findings.md).

   A good request for an accepted slave is dispatched (3, 4, 6, 16); other function codes get no
   answer. After a write with anything dirty the EEPROM save is requested. Writes to slave 0 that
   came over RS485 get no reply. The reply length is 18 bytes for writes and errors and
   18 + 2 x count (at most 150) for reads; it goes out on CDC after waiting for modbus_usb_wait
   (SysTick clears it at the next tick) or on USART3 with the driver enable and a 3-tick pause. */
void modbus_slave_process(uchar *req) {
    int reg_count;
    uchar i;
    int address_match;
    int start_reg;
    int request_valid;

    address_match = 0;
    request_valid = address_match;
    start_reg = address_match;
    reg_count = 0;
    start_reg = req[2];
    start_reg = req[3] | start_reg << 8;
    reg_count = req[4];
    reg_count = req[5] | reg_count << 8;
    if (reg_count > 0x64) {
        reg_count = 0x64;
    }
    if (modbus_src == MODBUS_SRC_USB) {
        if (req[1] == MB_WRITE_MULTIPLE) {
            modbus_crc = crc16_modbus(req, (ushort)((reg_count << 1) + 6));
        } else {
            modbus_crc = crc16_modbus(req, 6);
        }
    } else {
        modbus_crc = crc16_modbus(req, (ushort)(modbus_req_len - 2));
    }
    if (modbus_src == MODBUS_SRC_USB) {
        if ((uchar)modbus_crc == req[6] && req[7] == modbus_crc >> 8) {
            request_valid = 1;
        } else {
            if ((uchar)modbus_crc == req[(reg_count << 1) + 8 - 1] &&
                req[(reg_count << 1) + 8 - 2] == modbus_crc >> 8) {
                request_valid = 1;
            } else {
                request_valid = 0;
            }
        }
        usb_cdc_timer = 0;
    } else {
        if (modbus_src == MODBUS_SRC_RS485) {
            if ((uchar)modbus_crc == req[7] && req[6] == modbus_crc >> 8) {
                request_valid = 1;
            } else {
                if ((uchar)modbus_crc == req[modbus_req_len - 1] &&
                    req[modbus_req_len - 2] == modbus_crc >> 8) {
                    request_valid = 1;
                } else {
                    request_valid = 0;
                }
            }
        } else {
            request_valid = 0;
        }
    }
    if (request_valid == 1) {
        if (*req == cfg_settings.modbus_address || *req == 0 || *req == 0x30 || *req == 0x31 || *req >= 0x32 && *req <= 0x37) {
            address_match = 1;
        }
        if (address_match != 1) {
            modbus_src = MODBUS_SRC_NONE;
            return;
        }
        modbus_reply[0] = *req;
        modbus_reply[1] = req[1];
        if (address_match == 1 && req[1] >= 3 && req[1] <= 0x10) {
            switch (req[1]) {
            case MB_READ_HOLDING:
                modbus_fc03_read_holding(req);
                break;
            case MB_READ_INPUT:
                modbus_fc04_read_input(req);
                break;
            case MB_WRITE_SINGLE:
                modbus_fc06_write_reg(req);
                if (eeprom_dirty > 0) {
                    save_req_pending = 1;
                }
                if (*req == 0 && modbus_src == MODBUS_SRC_RS485) {
                    modbus_no_reply = 1;
                }
                break;
            case MB_WRITE_MULTIPLE:
                modbus_fc16_write_regs(start_reg, reg_count, &modbus_reply[0], req);
                if (eeprom_dirty > 0) {
                    save_req_pending = 1;
                }
                if (*req == 0 && modbus_src == MODBUS_SRC_RS485) {
                    modbus_no_reply = 1;
                }
                break;
            default:
                modbus_no_reply = 1;
            }
        } else {
            modbus_no_reply = 1;
        }
        if (modbus_no_reply == 1) {
            modbus_no_reply = 0;
            modbus_src = MODBUS_SRC_NONE;
            return;
        } else {
            if (modbus_reply[1] == MB_WRITE_SINGLE || modbus_reply[1] == MB_WRITE_MULTIPLE) {
                modbus_reply_len = 0x12;
            } else {
                modbus_reply_len = modbus_reply[15] * 2 + 0x12;
                if (modbus_reply_len > 0x96) {
                    modbus_reply_len = 0x96;
                }
            }
            if (modbus_err_reply == 1) {
                modbus_reply_len = 0x12;
                modbus_err_reply = 0;
            }
            for (i = 0; i < modbus_reply_len; i++) {
                modbus_tx_buf[i] = modbus_reply[i];
            }
            if (modbus_src == MODBUS_SRC_USB) {
                modbus_usb_wait = 0x14;
                do {
                } while (modbus_usb_wait != 0);
                CDC_SendData(&modbus_tx_buf[0], modbus_reply_len);
            } else {
                if (modbus_src == MODBUS_SRC_RS485) {
                    rs485_modbus_de_set(1);
                    os_task_delay((uchar)os_task_dly_idx, 3, 5);
                    uart_tx_start(2, &modbus_tx_buf[0], modbus_reply_len);
                }
            }
        }
    }
    modbus_src = MODBUS_SRC_NONE;
    return;
}

/* Starts the meter poll again at its first item: meter 2, item 3 (active power) with two meters
   (HR7 = 2), else meter 1, item 0. */
void meter_poll_restart() {

    if (cfg_settings.enable_ammeter == 2) {
        meter_record_index = 0;
        meter_next_addr = 2;
        meter_next_item = 3;
        meter_silence = 0;
        meter_power_first = 0;
        meter_poll_addr = meter_next_addr;
        meter_poll_item = meter_next_item;
    } else {
        meter_record_index = 0;
        meter_next_addr = 1;
        meter_next_item = 0;
        meter_silence = 0;
        meter_power_first = 0;
        meter_poll_addr = meter_next_addr;
        meter_poll_item = meter_next_item;
    }
}

/* Reads len bytes at data as a big-endian value into a float (used for the meters' IEEE 754
   registers). */
float be_bytes_to_float(uchar *data, int len) {
    int i;
    float r;
    union {
        uchar b[4];
        float f;
    } u;
    for (i = 0; i < len; i++) {
        u.b[i] = data[len - i - 1];
    }
    r = u.f;
    return r;
}

/* A reply of meter 1 or 2 (task_modbus_rs485 calls it for frames that start with 1 or 2). The CRC
   may be in either byte order. A function 4 reply holds the item that was asked for
   (meter_poll_item), a float: 0 voltage, 1 frequency, 2 current, 3 active power, 4 (register 0xD2)
   kept as apparent power, 5 (0x112) kept as reactive power, 6 power factor, 7 and 8 the two
   energies. HR47 = 1 means the "115" meter (values x 10), 0 the "418" (power x 10000, so the meter
   reports kW); the reverse bits of HR48/HR49 are 0x01 for meter 1 and 0x10 for meter 2. Each value
   sets its bit in meter1_valid or meter2_valid and chooses the next item: meter 1 goes through all
   nine, meter 2 only 3, 7 and 8. Every other request is an active power request to meter 1
   (meter_power_first), so that ct_power follows the grid. The last item of meter 1 starts the round
   again.

   Item 9 would fill modbus_unused_records (IR120-171) from the registers at 0x702; no item
   chooses 9 as the next one, so that part never runs (read from source). */
void meter_rx_frame(uchar *frame) {
    float v = 0;
    int frame_valid = 0;
    float unused = 0;

    meter_rx_crc = crc16_modbus(frame, (ushort)(modbus_req_len - 2));
    if ((uchar)meter_rx_crc == *(modbus_req_len + frame - 2) &&
        *(modbus_req_len + frame - 1) == meter_rx_crc >> 8) {
        frame_valid = 1;
    } else {
        if ((uchar)meter_rx_crc == *(modbus_req_len + frame - 1) &&
            *(modbus_req_len + frame - 2) == meter_rx_crc >> 8) {
            frame_valid = 1;
        } else {
            frame_valid = 0;
        }
    }
    if (frame_valid == 1) {
        if (meter_link_state == METER_LINK_LOST) {
            meter_link_state = METER_LINK_RESUMED;
        }
        meter1_no_reply = 0;
        meter1_unanswered = 0;
        if (frame[1] == 4) {
            v = v; /* match: a statement that leaves only a nop */
            if (meter_poll_item != 9) {
                v = be_bytes_to_float(frame + 3, 4);
                meter_value_index = meter_poll_item + (2 - meter_poll_addr) * 20;
                switch (meter_value_index) {
                case 0:
                    meter2_voltage = v * 10.0f;
                    meter2_valid = meter2_valid | 1;
                    meter_next_item = 3;
                    break;
                case 1:
                    meter2_frequency = v * 100.0f;
                    meter2_valid = meter2_valid | 2;
                    meter_next_item = 3;
                    break;
                case 2:
                    meter2_current = v * 100.0f;
                    meter2_valid = meter2_valid | 4;
                    meter_next_item = 3;
                    break;
                case 3:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            meter2_p_active = v * 10.0f * -1.0f;
                        } else {
                            meter2_p_active = v * 10.0f;
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            meter2_p_active = v * 10000.0f * -1.0f;
                        } else {
                            meter2_p_active = v * 10000.0f;
                        }
                    }
                    meter2_valid = meter2_valid | 8;
                    meter_next_item = 7;
                    break;
                case 4:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            meter2_s_apparent = (uint)(v * 10.0f);
                        } else {
                            meter2_s_apparent = (uint)(v * 10.0f);
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            meter2_s_apparent = (uint)(v * 10000.0f);
                        } else {
                            meter2_s_apparent = (uint)(v * 10000.0f);
                        }
                    }
                    meter2_valid = meter2_valid | 0x10;
                    meter_next_item = 7;
                    break;
                case 5:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            meter2_q_reactive = (uint)(v * 10.0f * 4294967296.0f);
                        } else {
                            meter2_q_reactive = (uint)(v * 10.0f);
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            meter2_q_reactive = (uint)(v * 10000.0f * 4294967296.0f);
                        } else {
                            meter2_q_reactive = (uint)(v * 10000.0f);
                        }
                    }
                    meter2_valid = meter2_valid | 0x20;
                    meter_next_item = 7;
                    break;
                case 6:
                    meter2_pf = 10000 - (int)(v * 10000.0f);
                    meter2_valid = meter2_valid | 0x40;
                    meter_next_item = 7;
                    break;
                case 7:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            meter2_e_import = v * 10.0f;
                            if (energy_totals.meter2_import_start == 0) {
                                energy_totals.meter2_import_start = meter2_e_import;
                            }
                        } else {
                            meter2_e_export = v * 10.0f;
                            if (energy_totals.meter2_export_start == 0) {
                                energy_totals.meter2_export_start = meter2_e_export;
                            }
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            meter2_e_import = v * 10.0f;
                            if (energy_totals.meter2_import_start == 0) {
                                energy_totals.meter2_import_start = meter2_e_import;
                            }
                        } else {
                            meter2_e_export = v * 10.0f;
                            if (energy_totals.meter2_export_start == 0) {
                                energy_totals.meter2_export_start = meter2_e_export;
                            }
                        }
                    }
                    meter2_valid = meter2_valid | 0x80;
                    meter_next_item = 8;
                    break;
                case 8:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 0x10) == 0x10) {
                            meter2_e_export = v * 10.0f;
                            if (energy_totals.meter2_export_start == 0) {
                                energy_totals.meter2_export_start = meter2_e_export;
                            }
                        } else {
                            meter2_e_import = v * 10.0f;
                            if (energy_totals.meter2_import_start == 0) {
                                energy_totals.meter2_import_start = meter2_e_import;
                            }
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 0x10) == 0x10) {
                            meter2_e_export = v * 10.0f;
                            if (energy_totals.meter2_export_start == 0) {
                                energy_totals.meter2_export_start = meter2_e_export;
                            }
                        } else {
                            meter2_e_import = v * 10.0f;
                            if (energy_totals.meter2_import_start == 0) {
                                energy_totals.meter2_import_start = meter2_e_import;
                            }
                        }
                    }
                    meter2_valid = meter2_valid | 0x100;
                    meter_next_addr = 1;
                    meter_next_item = 0;
                    break;
                case 20:
                    meter1_voltage = v * 10.0f;
                    meter1_valid = meter1_valid | 1;
                    meter_next_item = 1;
                    break;
                case 21:
                    meter1_frequency = v * 100.0f;
                    meter1_valid = meter1_valid | 2;
                    meter_next_item = 2;
                    break;
                case 22:
                    meter1_current = v * 100.0f;
                    meter1_valid = meter1_valid | 4;
                    meter_next_item = 3;
                    break;
                case 23:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                            meter1_p_active = v * 10.0f * -1.0f;
                        } else {
                            meter1_p_active = v * 10.0f;
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                            meter1_p_active = v * 10000.0f * -1.0f;
                        } else {
                            meter1_p_active = v * 10000.0f;
                        }
                    }
                    meter1_valid = meter1_valid | 8;
                    if (meter_power_first == 0) {
                        meter_next_item = 4;
                    }
                    ct_power = -meter1_p_active;
                    if (meter_ct_age < 250) {
                        meter_ct_age = meter_ct_age + 1;
                    } else {
                        meter_ct_age = 0;
                    }
                    if (meter_led_phase == 1) {
                        meter_led_phase = 0;
                        led_meter_set(1);
                    } else {
                        meter_led_phase = 1;
                        led_meter_set(0);
                    }
                    break;
                case 24:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                            meter1_s_apparent = (uint)(v * 10.0f);
                        } else {
                            meter1_s_apparent = (uint)(v * 10.0f);
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                            meter1_s_apparent = (uint)(v * 10000.0f);
                        } else {
                            meter1_s_apparent = (uint)(v * 10000.0f);
                        }
                    }
                    meter1_valid = meter1_valid | 0x10;
                    meter_next_item = 5;
                    break;
                case 25:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                            meter1_q_reactive = (uint)(v * 10.0f * 4294967296.0f);
                        } else {
                            meter1_q_reactive = (uint)(v * 10.0f);
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                            meter1_q_reactive = (uint)(v * 10000.0f);
                        } else {
                            meter1_q_reactive = (uint)(v * 10000.0f);
                        }
                    }
                    meter1_valid = meter1_valid | 0x20;
                    meter_next_item = 6;
                    break;
                case 26:
                    meter1_pf = 10000 - (int)(v * 10000.0f);
                    meter1_valid = meter1_valid | 0x40;
                    meter_next_item = 7;
                    break;
                case 27:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                            meter1_e_export = v * 10.0f;
                            if (energy_totals.meter1_export_start == 0) {
                                energy_totals.meter1_export_start = meter1_e_export;
                            }
                        } else {
                            meter1_e_import = v * 10.0f;
                            if (energy_totals.meter1_import_start == 0) {
                                energy_totals.meter1_import_start = meter1_e_import;
                            }
                        }
                        meter1_valid = meter1_valid | 0x80;
                        meter_next_item = 8;
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                            meter1_e_export = v * 10.0f;
                            if (energy_totals.meter1_export_start == 0) {
                                energy_totals.meter1_export_start = meter1_e_export;
                            }
                        } else {
                            meter1_e_import = v * 10.0f;
                            if (energy_totals.meter1_import_start == 0) {
                                energy_totals.meter1_import_start = meter1_e_import;
                            }
                        }
                        meter1_valid = meter1_valid | 0x80;
                        meter_next_item = 8;
                    }
                    break;
                case 28:
                    if (cfg_settings.meter_type == 1) {
                        if ((cfg_settings.reverse_115_meter_dir & 1) != 0) {
                            meter1_e_import = v * 10.0f;
                            if (energy_totals.meter1_import_start == 0) {
                                energy_totals.meter1_import_start = meter1_e_import;
                            }
                        } else {
                            meter1_e_export = v * 10.0f;
                            if (energy_totals.meter1_export_start == 0) {
                                energy_totals.meter1_export_start = meter1_e_export;
                            }
                        }
                    } else {
                        if ((cfg_settings.reverse_418_meter_dir & 1) != 0) {
                            meter1_e_import = v * 10.0f;
                            if (energy_totals.meter1_import_start == 0) {
                                energy_totals.meter1_import_start = meter1_e_import;
                            }
                        } else {
                            meter1_e_export = v * 10.0f;
                            if (energy_totals.meter1_export_start == 0) {
                                energy_totals.meter1_export_start = meter1_e_export;
                            }
                        }
                    }
                    meter1_valid = meter1_valid | 0x100;
                    if (rtc_time.hour != meter_cycle_hour) {
                        meter_poll_restart();
                        meter_record_index = 0;
                    } else {
                        meter_poll_restart();
                    }
                    meter_cycle_hour = rtc_time.hour;
                    break;
                default:
                    break;
                }
                if (meter_power_first == 0 && meter_value_index != 28) {
                    meter_power_first = 1;
                    meter_poll_addr = 1;
                    meter_poll_item = 3;
                } else {
                    meter_power_first = 0;
                    meter_poll_addr = meter_next_addr;
                    meter_poll_item = meter_next_item;
                }
            } else if (meter_poll_item == 9) {
                if (meter_record_index <= 12) {
                    UNUSED_IR_RECORDS[meter_record_index].f2 = be_bytes_to_float(frame + 3, 4) * 10.0f;
                    UNUSED_IR_RECORDS[meter_record_index].f4 = be_bytes_to_float(frame + 7, 4) * 10.0f;
                    UNUSED_IR_RECORDS[meter_record_index].f6 = be_bytes_to_float(frame + 11, 4) * 10.0f;
                    UNUSED_IR_RECORDS[meter_record_index].f8 = be_bytes_to_float(frame + 15, 4) * 10.0f;
                }
                meter_record_index = meter_record_index + 1;
                if (meter_record_index >= 13) {
                    meter_poll_restart();
                }
            }
        } else {
            if (frame[1] == 4) {
                (void)0;
            }
            if (frame[1] == 0x10) {
                meter_write_pending = 0;
            }
        }
    }
}

/* Task 3 (priority 3), every 5 ticks: both ends of the one RS485 port (USART3).

   Meter master, while HR7 is not 0 and sys_mode is not 0: after a start delay of 1000 passes,
   one function 4 request every 40 passes for the item meter_rx_frame chose, from meter 1 or 2.
   2000 passes without an answer set meter_link_state = 1 (IR0 then reads 2) and start again.
   The readings become the published grid, inverter and load values when a full set is in:
   with HR7 = 1 from meter 1 alone (meter1_valid 0x1FF), with both meters from meter 2 (the
   inverter, 0x188) and meter 1 (the grid); otherwise the DSP's and the CT's values are used.
   While the link is lost, or HR7 = 0, the readings are cleared.

   Modbus slave: assembles requests. Byte 0 must be HR30, 0, 1, 2 or 0x31-0x37; byte 1 a function
   3, 4, 6, 16 or 17. A frame that starts with 1 or 2 is taken as a meter's reply and never as a
   request, so the inverter does not answer addresses 1 and 2 here. The request length is 8, or
   8 + 2 x count for FC16 (at most 300). A complete request is handled at once when the slave is
   idle. 30 passes without a byte reset the receiver. */
void task_modbus_rs485() {
    ushort crc = 0;
    uchar len = 0;
    ushort reg = 0;
    ushort regs[10];
    ushort unused_regs[5];

    regs[0] = 0x10;
    regs[1] = 0x4e;
    regs[2] = 0x52;
    regs[3] = 0x92;
    regs[4] = 0xd2;
    regs[5] = 0x112;
    regs[6] = 0x152;
    regs[7] = 0x160;
    regs[8] = 0x166;
    regs[9] = 0x702;
    unused_regs[0] = 0;
    unused_regs[1] = 0x565;
    unused_regs[2] = 0xfc00;
    unused_regs[3] = 0xfc01;
    unused_regs[4] = 0xfc02;
    rs485_modbus_de_set(0);
    uart_rx_reset(2, 0x96);
    while (1) {
        if (cfg_settings.enable_ammeter == 0 || sys_mode == 0) {
            meter_silence = 0;
            meter_link_state = METER_LINK_OK;
            meter_poll_addr = 1;
            meter_poll_item = 0;
            meter_next_addr = 1;
            meter_next_item = 0;
            meter_power_first = 0;
            meter_start_delay = 0;
            pv_power_override = 0;
        } else {
            if (meter_silence < 2000) {
                meter_silence = meter_silence + 1;
            } else {
                if (cfg_settings.enable_ammeter == 2) {
                    meter_silence = 0;
                    meter_link_state = METER_LINK_LOST;
                    meter_poll_addr = 2;
                    meter_poll_item = 3;
                    meter_next_addr = 2;
                    meter_next_item = 3;
                    meter_power_first = 0;
                    pv_power_override = 0;
                } else if (cfg_settings.enable_ammeter == 1) {
                    meter_silence = 0;
                    meter_link_state = METER_LINK_LOST;
                    meter_poll_addr = 1;
                    meter_poll_item = 0;
                    meter_next_addr = 1;
                    meter_next_item = 0;
                    meter_power_first = 0;
                    pv_power_override = 0;
                }
            }
            if (meter_start_delay < 1000) {
                meter_start_delay = meter_start_delay + 1;
            } else {
                if (meter_start_delay < 3000) {
                    meter_start_delay = meter_start_delay + 1;
                }
                rs485_unused_b = 0;
                rs485_unused_a = 0;
                if (meter_poll_timer < 40) {
                    meter_poll_timer = meter_poll_timer + 1;
                } else {
                    meter_poll_timer = 0;
                    len = 0;
                    if (meter_poll_addr == 1) {
                        if (meter1_unanswered++ >= 20) {
                            meter1_unanswered = 0;
                            meter1_no_reply = 1;
                        }
                    }
                    if (regs[meter_poll_item] == 0x702) {
                        meter_poll_words = 8;
                        reg = regs[meter_poll_item] + meter_record_index * 10;
                    } else {
                        meter_poll_words = 2;
                        reg = regs[meter_poll_item];
                    }
                    modbus_tx_buf[len++] = meter_poll_addr;
                    modbus_tx_buf[len++] = 4;
                    modbus_tx_buf[len++] = reg >> 8;
                    modbus_tx_buf[len++] = reg;
                    modbus_tx_buf[len++] = 0;
                    modbus_tx_buf[len++] = meter_poll_words;
                    crc = crc16_modbus(modbus_tx_buf, len);
                    modbus_tx_buf[len++] = crc;
                    modbus_tx_buf[len++] = crc >> 8;
                    rs485_modbus_de_set(1);
                    os_task_delay((uchar)os_task_dly_idx, 3, 5);
                    uart_tx_start(2, modbus_tx_buf, len);
                }
            }
        }
        if (meter_link_state == METER_LINK_LOST || cfg_settings.enable_ammeter == 0) {
            meter2_voltage = 0;
            meter2_frequency = 0;
            meter2_current = 0;
            meter2_p_active = 0;
            meter2_s_apparent = 0;
            meter2_q_reactive = 0;
            meter2_pf = 0;
            meter2_e_import = 0;
            meter2_e_export = 0;
            meter2_valid = 0;
            meter1_voltage = 0;
            meter1_frequency = 0;
            meter1_current = 0;
            meter1_p_active = 0;
            meter1_s_apparent = 0;
            meter1_q_reactive = 0;
            meter1_pf = 0;
            meter1_e_import = 0;
            meter1_e_export = 0;
            meter1_valid = 0;
        }
        if (meter1_valid == METER1_VALID_ALL && cfg_settings.enable_ammeter == 1) {
            meter_link_state = METER_LINK_OK;
            e_inverter_in_day = energy_totals.inv_in_day;
            energy_totals.meter2_import_start = 0;
            e_inverter_out_day = energy_totals.inv_out_day;
            energy_totals.meter2_export_start = 0;
            e_inverter_in_total = energy_totals.inv_in_total;
            e_inverter_out_total = energy_totals.inv_out_total;
            e_grid_in_day = meter1_e_import - energy_totals.meter1_import_start;
            if (e_grid_in_day < 0) {
                e_grid_in_day = 0;
                energy_totals.meter1_import_start = 0;
            }
            e_grid_out_day = meter1_e_export - energy_totals.meter1_export_start;
            if (e_grid_out_day < 0) {
                e_grid_out_day = 0;
                energy_totals.meter1_export_start = 0;
            }
            e_grid_in_total = meter1_e_import;
            e_grid_out_total = meter1_e_export;
            v_ac1 = meter1_voltage;
            f_ac1 = meter1_frequency;
            i_grid_port = meter1_current;
            pf_inverter_output = meter1_pf;
            p_grid_apparent = meter1_s_apparent;
            p_load_demand = p_inverter_dsp + meter1_p_active;
            if (p_load_demand < 0) {
                p_load_demand = 0;
            }
        } else if (meter2_valid == METER2_VALID_ALL && meter1_valid == METER1_VALID_ALL) {
            meter_link_state = METER_LINK_OK;
            e_inverter_in_day = meter2_e_import - energy_totals.meter2_import_start;
            if (e_inverter_in_day < 0) {
                e_inverter_in_day = 0;
                energy_totals.meter2_import_start = 0;
            }
            e_inverter_out_day = meter2_e_export - energy_totals.meter2_export_start;
            if (e_inverter_out_day < 0) {
                e_inverter_out_day = 0;
                energy_totals.meter2_export_start = 0;
            }
            e_inverter_in_total = meter2_e_import;
            e_inverter_out_total = meter2_e_export;
            e_grid_in_day = meter1_e_import - energy_totals.meter1_import_start;
            if (e_grid_in_day < 0) {
                e_grid_in_day = 0;
                energy_totals.meter1_import_start = 0;
            }
            e_grid_out_day = meter1_e_export - energy_totals.meter1_export_start;
            if (e_grid_out_day < 0) {
                e_grid_out_day = 0;
                energy_totals.meter1_export_start = 0;
            }
            e_grid_in_total = meter1_e_import;
            e_grid_out_total = meter1_e_export;
            v_ac1 = meter1_voltage;
            f_ac1 = meter1_frequency;
            i_grid_port = meter1_current;
            pf_inverter_output = meter1_pf;
            p_grid_apparent = meter1_s_apparent;
            p_load_demand = meter2_p_active + meter1_p_active;
            if (p_load_demand < 0) {
                p_load_demand = 0;
            }
        } else {
            e_inverter_in_day = energy_totals.inv_in_day;
            e_inverter_out_day = energy_totals.inv_out_day;
            e_inverter_in_total = energy_totals.inv_in_total;
            e_inverter_out_total = energy_totals.inv_out_total;
            e_grid_in_day = energy_totals.grid_in_day;
            e_grid_out_day = energy_totals.grid_out_day;
            e_grid_in_total = energy_totals.grid_in_total;
            e_grid_out_total = energy_totals.grid_out_total;
            v_ac1 = v_ac_dsp;
            f_ac1 = f_ac_dsp;
            i_grid_port = ct_i_rms;
            pf_inverter_output = pf_dsp;
            p_grid_apparent = p_apparent_dsp;
            p_load_demand = p_load_calc;
        }
        while (uart_rx_getc(2, &modbus_rx_byte) == 0) {
            switch (modbus_rx_idx) {
            case 0:
                if (cfg_settings.modbus_address == modbus_rx_byte || modbus_rx_byte == 0 ||
                    modbus_rx_byte == 1 || modbus_rx_byte == 2 ||
                    modbus_rx_byte >= 0x31 && modbus_rx_byte <= 0x37) {
                    modbus_rx_buf[modbus_rx_idx] = modbus_rx_byte;
                    modbus_rx_idx = modbus_rx_idx + 1;
                } else {
                    modbus_rx_idx = 0;
                }
                break;
            case 1:
                if (modbus_rx_byte == 3 || modbus_rx_byte == 4 || modbus_rx_byte == 6 ||
                    modbus_rx_byte == 0x10 || modbus_rx_byte == 0x11) {
                    modbus_rx_buf[modbus_rx_idx] = modbus_rx_byte;
                    modbus_rx_idx = modbus_rx_idx + 1;
                } else {
                    modbus_rx_idx = 0;
                }
                break;
            default:
                if (modbus_rx_buf[0] == 1 || modbus_rx_buf[0] == 2) {
                    if (modbus_rx_buf[1] == 0x10) {
                        modbus_req_len = 8;
                    } else {
                        modbus_req_len = modbus_rx_buf[2] + 5;
                    }
                } else if (modbus_rx_buf[1] == 0x10) {
                    modbus_req_len = modbus_rx_buf[5] * 2 + 8;
                    if (modbus_req_len > 0x12c) {
                        modbus_req_len = 0x12c;
                    }
                } else {
                    modbus_req_len = 8;
                }
                modbus_rx_buf[modbus_rx_idx] = modbus_rx_byte;
                modbus_rx_idx = modbus_rx_idx + 1;
                if (modbus_rx_idx >= modbus_req_len) {
                    if (modbus_rx_buf[0] == 1 || modbus_rx_buf[0] == 2) {
                        meter_rx_frame(modbus_rx_buf);
                    } else if (modbus_src == MODBUS_SRC_NONE) {
                        modbus_src = MODBUS_SRC_RS485;
                        modbus_slave_process(modbus_rx_buf);
                    }
                    modbus_rx_idx = 0;
                }
            }
            modbus_rx_idle = 0;
        }
        if (modbus_rx_idle >= 0x1e) {
            modbus_rx_idx = 0;
            uart_rx_reset(2, 0x96);
            modbus_rx_idle = 0;
        } else {
            modbus_rx_idle = modbus_rx_idle + 1;
        }
        task_tbl[TASK_MODBUS].count = 0;
        task_tbl[TASK_MODBUS].period = 5;
        os_flags_pend(0);
    }
}

/* Dead. Meant to turn a number into packed BCD; returns only the last pair of digits it
   converted. */
uchar bin_to_bcd(int value, int digits) {
    uchar bcd_byte;
    int remainder;
    int digit_idx;

    digit_idx = digits - 1;
    while (digit_idx >= 0) {
        remainder = value % 0x64;
        bcd_byte = remainder % 0xa & 0xf | remainder / 0xa << 4;
        value = value / 0x64;
        digit_idx--;
    }
    return bcd_byte;
}
