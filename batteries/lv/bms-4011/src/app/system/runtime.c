/* at: crc_table_initialize 0x08015360, crc_update 0x0801538E, bcd_to_byte 0x080153B4, byte_to_bcd 0x080153C6, hex_digit_to_ascii 0x080153DC, runtime_timers_tick 0x080153EC, runtime_timer_start 0x08015422, runtime_timer_stop 0x08015438, runtime_set_all_indicators 0x08015448, runtime_update_soc_indicators 0x0801546C, runtime_update_status_outputs 0x08015550, runtime_update_buzzer 0x080158B8, runtime_publish_date 0x0801592C, runtime_read_pack_address 0x0801594A, runtime_count_run_hours 0x0801599C, runtime_slow_tick 0x080159D4, shutdown_before_reset 0x08015B84, runtime_check_reset_requests 0x08015C58, runtime_check_reference_voltage 0x08015E66, runtime_task 0x08015F0C, NVIC_SystemReset 0x08015FC6 */
/* at: rtc_initialized 0x20000020, low_soc_blink_count 0x20000021, charge_blink_phase 0x20000022, status_blink_count 0x20000023, alarm_blink_done 0x20000024, alarm_blink_count 0x20000025, alarm_blink_phase 0x20000026, rtc_set_delay 0x20000027, rtc_read_phase 0x20000028, rtc_init_retries 0x20000029, run_led_phase 0x2000002A, rtc_saved_day 0x2000002B, rtc_last_second 0x2000002C, rtc_stall_count 0x2000002D, reference_fault_ticks 0x2000002E, slow_tick_divider 0x2000002F, buzzer_ticks 0x20000030, buzzer_hold_ticks 0x20000032, run_hour_ticks 0x20000034, reset_delay_limit 0x20000036, shutdown_ticks 0x20000038, master_start_ticks 0x2000003A, run_hours 0x2000003C */
/* at: bit_reflect 0x0801533C, afe_apply_config 0x08028192, board_set_control_output 0x0802371C, sub_08026398 0x0802377A, board_set_pb9 0x08023666, GPIO_ReadInputDataBit 0x08033110, GPIO_ResetBits 0x0803313C, eeprom_read_value32 0x08021692, eeprom_write_value32 0x080216B4, eeprom_write_word 0x0802166E, sub_08024BA2 0x08021C66, RTC_Init 0x080185D8, RTC_Get 0x08018442, RTC_Set 0x08018516, board_set_pb2 0x080235FC, board_set_pa8 0x08023618, board_set_pc9 0x08023790, f_close 0x080360DA, os_task_delay 0x08034E36, snapshot_publish 0x08019114, eeprom_log_write_record 0x080216D8, os_flags_pend 0x08034C24, eeprom_log_poll 0x08021A36, pack_update_summary 0x0802594C, firmware_clear_marker_and_reset 0x08016E2A */
/* at: crc_table 0x20000820, can1_bus_mode 0x2000010F, timer_tick_pending 0x20000099, g_20000F9C 0x2000113C, afe_config 0x2000466C, v_20000113 0x20000110, state_of_charge 0x200001B6, system_soc 0x200001B0, status_flags_2000011F 0x2000011F, v_200000A9 0x200000A8, model_code 0x20000084, v_200001C9 0x200001C9, v_20000057 0x20000058, v_200000F3 0x200000EE, protection_flag_bytes 0x200003A8, limit_flag_bytes 0x20000388, v_200000AA 0x200000A9, v_200000A7 0x200000A7, v_200005E3 0x2000062F, date_now 0x200001BE, rtc_time 0x20000117, v_200000FC 0x200000F8, pack_address 0x20000191, v_20000068 0x20000068, v_200000DE 0x200000DA, v_200000DF 0x200000DB, v_200000FF 0x200000FB, v_200000E0 0x200000DC, v_200000DC 0x200000D8, v_2000006E 0x2000006E, rtc_set_request 0x200006F0, v_20000050 0x20000050, v_20000058 0x20000059, v_200000E9 0x200000E4, v_200000EC 0x200000E7, peer_records 0x20003DFC, peer_flags 0x2000421D, v_20000062 0x20000062, v_20000061 0x20000061, v_20000060 0x20000060, log_file_a 0x20002F54, log_file_b 0x20002D2C, os_task_dly_idx 0x2000078A, remaining_capacity 0x2000019C, learned_capacity 0x2000018C, v_200000F8 0x200000F4, v_200000EB 0x200000E6, v_200000FD 0x200000F9, v_200000F6 0x200000F2, v_200000C5 0x200000C1, log_record_index 0x200001B8, v_20000102 0x200000FE, v_20000100 0x200000FC, v_2000012C 0x2000012E, pack_states 0x20003DF0, v_200000FE 0x200000FA, v_20000056 0x20000056, firmware_request_20000057 0x20000057, pb5_output_state 0x20000063, usb_update_check 0x0801693C, task_heartbeat_ticks 0x20000C2C, os_tcb_bytes 0x2000AB5C */
/* Runtime CRC, software timers, indicators and the runtime task. */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I follow software timers, BCD helpers, RTC publication and shutdown checks here. Serial, logging and chain tasks use these services.
   4009 changes from 3022:
   - The four state-of-charge LEDs are bytes in afe_config, sent out by afe_apply_config,
     instead of GPIO pins and an AFE register. While charging, the top lit LED blinks.
   - New: runtime_update_status_outputs (the alarm and fault outputs and LED patterns),
     runtime_count_run_hours (a run-hour counter kept as a float in EEPROM at 0xFC02) and
     shutdown_before_reset.
   - runtime_read_pack_address reads PC4, PC5, PB0 and PB1 instead of PB12 to PB15.
   - runtime_slow_tick checks that the RTC is running and sets it on request.
   - Before every reset the remaining and full capacities are saved and the outputs are
     switched off.
   name: I use this descriptive subsystem filename; I have no original filename evidence. */
#include "../../include/ghidra_types.h"
#include "../../include/bms_timers.h"
#include "../../include/bms_dates.h"

uchar rtc_initialized = 0;
uchar low_soc_blink_count = 0;
uchar charge_blink_phase = 0;
uchar status_blink_count = 0;
uchar alarm_blink_done = 0;
uchar alarm_blink_count = 0;
uchar alarm_blink_phase = 0;
uchar rtc_set_delay = 0;
uchar rtc_read_phase = 0;
uchar rtc_init_retries = 0;
uchar run_led_phase = 0;
uchar rtc_saved_day = 0;
uchar rtc_last_second = 0;
uchar rtc_stall_count = 0;
uchar reference_fault_ticks = 0;
uchar slow_tick_divider = 0;
ushort buzzer_ticks = 0;
ushort buzzer_hold_ticks = 0;
ushort run_hour_ticks = 0;
ushort reset_delay_limit = 0;
ushort shutdown_ticks = 0;
ushort master_start_ticks = 0;
uint run_hours = 0;

/* The four state-of-charge LEDs, lowest first. */
typedef struct {
    uchar reserved0[4];
    uchar led3;
    uchar led4;
    uchar led1;
    uchar reserved7[0x22];
    uchar led2;
} IndicatorLeds;
extern IndicatorLeds afe_config;

/* The RTC's last reading, seconds first. */
typedef struct {
    uchar second, minute, hour, day, month, year;
} RtcTime;
extern RtcTime rtc_time;

/* A request to set the RTC: the year less 2000 first, then 0xAA when the request is pending. */
typedef struct {
    uchar year, month, day, hour, minute, second, pending;
} RtcSetRequest;
extern RtcSetRequest rtc_set_request;

/* 4009's peer records (151 bytes) and the per-peer pending-command words (114 bytes). */
typedef __packed struct {
    ushort reply_seen;
    uchar reserved2[0x4a];
    uchar fault_flags;
    uchar reserved4d[0x4a];
} PeerRecord;
typedef __packed struct {
    uint commands;
    uchar reserved4[0x6e];
} PeerCommands;

extern uint crc_table[256];
extern uchar timer_tick_pending;
extern uchar v_20000113;
extern uchar can1_bus_mode; /* 4011 */
extern uchar state_of_charge;
extern ushort system_soc;
extern uchar v_200000A9;
extern uchar model_code[];
extern uchar v_200001C9;
extern uchar v_20000057;
extern uchar v_200000F3;
extern volatile uchar protection_flag_bytes[];
extern uchar limit_flag_bytes[];
extern uchar v_200000AA;
extern volatile uchar v_200000A7;
extern uchar v_200005E3;
extern uchar v_200000FC;
extern uchar pack_address;
extern uchar v_20000068;
extern uchar v_200000DE;
extern uchar v_200000DF;
extern uchar v_200000FF;
extern ushort v_200000E0;
extern ushort v_200000DC;
extern uchar v_2000006E;
extern uchar v_20000050;
extern uchar v_20000058;
extern uchar v_200000E9;
extern uchar v_200000EC;
extern PeerRecord peer_records[];
extern PeerCommands peer_flags[];
extern uchar v_20000062;
extern uchar v_20000061;
extern uchar v_20000060;
extern uchar log_file_a[];
extern uchar log_file_b[];
extern uchar os_task_dly_idx;
extern float remaining_capacity;
extern float learned_capacity;
extern ushort v_200000F8;
extern uchar v_200000EB;
extern uchar v_200000FD;
extern ushort v_200000F6;
extern uchar v_200000C5;
extern ushort log_record_index;
extern ushort v_20000102;
extern ushort v_20000100;
extern ushort v_2000012C;
extern uchar pack_states[][2];
extern uchar v_200000FE;
extern uchar v_20000056;
extern ushort task_heartbeat_ticks[7];
extern uchar os_tcb_bytes[];

uint bit_reflect(uint, int);
void afe_apply_config(void);
void board_set_control_output(int, int);
void sub_08026398(int);
void board_set_pb9(int);
uchar GPIO_ReadInputDataBit(int, ushort);
void GPIO_ResetBits(int, ushort);
float eeprom_read_value32(int);
void eeprom_write_value32(int, float);
void eeprom_write_word(int, ushort);
void sub_08024BA2(void);
int RTC_Init(void);
void RTC_Get(void);
void RTC_Set(int, int, int, int, int, int);
void board_set_pb2(int);
void board_set_pa8(int);
void board_set_pc9(int);
int f_close(uchar *);
void os_task_delay(int, ushort, ushort);
void snapshot_publish(void);
void eeprom_log_write_record(ushort *, int, int);
ushort os_flags_pend(int);
void eeprom_log_poll(void);
void pack_update_summary(void);
void firmware_clear_marker_and_reset(void);
void runtime_timer_stop(int timer_index);

/* CMSIS core_cm3.h's reset request. armcc does not inline it here (it has five callers), so
   its out-of-line copy follows the last function of the file. */
static __inline void NVIC_SystemReset(void) {
    *(volatile uint *)0xE000ED0C = (*(volatile uint *)0xE000ED0C & 0x700) | 0x5fa0004;
    __dsb(0xf);
    while (1) {
    }
}

void crc_table_initialize(uint polynomial) {
    int i, j;
    uint value;
    polynomial = bit_reflect(polynomial, 32);
    for (i = 0; i <= 255; i++) {
        value = i;
        for (j = 0; j < 8; j++) {
            if (value & 1)
                value = (value >> 1) ^ polynomial;
            else
                value >>= 1;
        }
        crc_table[i] = value;
    }
}

void crc_update(uint *crc, uchar *data, ushort length) {
    ushort i;
    for (i = 0; i < length; i++)
        *crc = crc_table[*data++ ^ (uchar)*crc] ^ (*crc >> 8);
}

uchar bcd_to_byte(uchar value) {
    uint high = (value >> 4) * 10;
    return high + (value & 15);
}

uchar byte_to_bcd(uchar value) {
    uint high = (value / 10) * 16;
    return high + value % 10;
}

uint hex_digit_to_ascii(uint nibble) {

    if (nibble < 10) {
        return nibble + 0x30 & 0xff;
    }
    return nibble + 0x37 & 0xff;
}

void runtime_timers_tick(void) {
    uchar i;
    timer_tick_pending = 1;
    for (i = 0; i < 31; i++) {
        if (g_20000F9C[i].enabled) {
            if (g_20000F9C[i].left > 1)
                g_20000F9C[i].left--;
            else {
                g_20000F9C[i].enabled = 0;
                g_20000F9C[i].elapsed = 1;
            }
        }
    }
}

void runtime_timer_start(int timer_index, uint duration) {
    g_20000F9C[timer_index].elapsed = 0;
    g_20000F9C[timer_index].left = duration;
    g_20000F9C[timer_index].enabled = 1;
    return;
}

void runtime_timer_stop(int timer_index) {
    g_20000F9C[timer_index].enabled = 0;
    g_20000F9C[timer_index].elapsed = 0;
    return;
}

/* Switches all four state-of-charge LEDs on or off. */
void runtime_set_all_indicators(int on) {
    if (on != 0) {
        afe_config.led1 = 1;
        afe_config.led2 = 1;
        afe_config.led3 = 1;
        afe_config.led4 = 1;
    } else {
        afe_config.led1 = 0;
        afe_config.led2 = 0;
        afe_config.led3 = 0;
        afe_config.led4 = 0;
    }
    afe_apply_config();
}

/* Shows the state of charge on the four LEDs, unless another pattern is shown. While
   charging, the top lit LED blinks; below 5% the lowest LED flashes. */
void runtime_update_soc_indicators(void) {
    if (v_20000113 != 0) {
        return;
    }
    if (system_soc >= 75 && system_soc <= 100) {
        afe_config.led1 = 1;
        afe_config.led2 = 1;
        afe_config.led3 = 1;
        if (v_200000A9 == 1) {
            if (charge_blink_phase != 0) {
                charge_blink_phase = 0;
                afe_config.led4 = 1;
            } else {
                charge_blink_phase = 1;
                afe_config.led4 = 0;
            }
        } else {
            afe_config.led4 = 1;
        }
        return;
    }
    if (system_soc >= 50) {
        afe_config.led1 = 1;
        afe_config.led2 = 1;
        if (v_200000A9 == 1) {
            if (charge_blink_phase != 0) {
                charge_blink_phase = 0;
                afe_config.led3 = 1;
            } else {
                charge_blink_phase = 1;
                afe_config.led3 = 0;
            }
        } else {
            afe_config.led3 = 1;
        }
        afe_config.led4 = 0;
        return;
    }
    if (system_soc >= 25) {
        afe_config.led1 = 1;
        if (v_200000A9 == 1) {
            if (charge_blink_phase != 0) {
                charge_blink_phase = 0;
                afe_config.led2 = 1;
            } else {
                charge_blink_phase = 1;
                afe_config.led2 = 0;
            }
        } else {
            afe_config.led2 = 1;
        }
        afe_config.led3 = 0;
        afe_config.led4 = 0;
        return;
    }
    if (system_soc >= 5) {
        if (v_200000A9 == 1) {
            if (charge_blink_phase != 0) {
                charge_blink_phase = 0;
                afe_config.led1 = 1;
            } else {
                charge_blink_phase = 1;
                afe_config.led1 = 0;
            }
        } else {
            afe_config.led1 = 1;
        }
        afe_config.led2 = 0;
        afe_config.led3 = 0;
        afe_config.led4 = 0;
        return;
    }
    if (v_200000A9 == 1) {
        if (charge_blink_phase != 0) {
            charge_blink_phase = 0;
            afe_config.led1 = 1;
        } else {
            charge_blink_phase = 1;
            afe_config.led1 = 0;
        }
    } else {
        low_soc_blink_count++;
        if (low_soc_blink_count <= 1) {
            afe_config.led1 = 0;
        } else if (low_soc_blink_count <= 3) {
            afe_config.led1 = 1;
        } else {
            low_soc_blink_count = 0;
            afe_config.led1 = 0;
        }
    }
    afe_config.led2 = 0;
    afe_config.led3 = 0;
    afe_config.led4 = 0;
}

/* Drives the alarm and fault outputs (control outputs 1 and 2) and the LED patterns that
   override the state of charge: blinking while v_200000F3 reports a state, all off on a
   protection fault, a blink pattern for 250 ticks after v_200000AA is set, and all on for a
   limit warning. Packs whose model code starts F, A or P have no output 1. */
extern uchar status_flags_2000011F[];

void runtime_update_status_outputs(void) {
    if (model_code[0] == 'F' || model_code[0] == 'A' || model_code[0] == 'P') {
        if (v_200001C9 != 0) {
            if (v_20000057 == 8) {
                runtime_set_all_indicators(1);
                board_set_control_output(2, 1);
                return;
            }
            v_200001C9 = 0;
            return;
        }
        if (v_200000F3 == 5) {
            status_blink_count++;
            if (status_blink_count < 13) {
                runtime_set_all_indicators(0);
                board_set_control_output(2, 1);
            } else if (status_blink_count < 25) {
                runtime_set_all_indicators(1);
                board_set_control_output(2, 0);
            } else {
                status_blink_count = 0;
            }
            v_20000113 = 1;
        } else if (v_200000F3 == 1 || v_200000F3 == 2 || v_200000F3 == 3 || v_200000F3 == 4) {
            status_blink_count++;
            if (status_blink_count < 13) {
                runtime_set_all_indicators(0);
                board_set_control_output(2, 1);
            } else if (status_blink_count < 25) {
                runtime_set_all_indicators(1);
                board_set_control_output(2, 0);
            } else {
                status_blink_count = 0;
            }
            v_20000113 = 1;
        } else if (status_flags_2000011F[2] != 0 || status_flags_2000011F[1] != 0) {
            status_blink_count++;
            if (status_blink_count < 50) {
                board_set_control_output(1, 1);
                board_set_control_output(2, 1);
            } else if (status_blink_count < 100) {
                board_set_control_output(1, 0);
                board_set_control_output(2, 0);
            } else {
                status_blink_count = 0;
            }
            v_20000113 = 1;
        } else if (protection_flag_bytes[0] != 0 || protection_flag_bytes[1] != 0 ||
            protection_flag_bytes[4] != 0) {
            if (can1_bus_mode != 0) { /* 4011: in a CAN bus mode only some protections light the fault output */
                if ((protection_flag_bytes[0] & 0xfa) || protection_flag_bytes[1] != 0 ||
                    protection_flag_bytes[4] != 0) {
                    board_set_control_output(2, 1);
                    v_20000113 = 1;
                } else {
                    board_set_control_output(2, 0);
                    v_20000113 = 0;
                }
            } else {
                runtime_set_all_indicators(0);
                board_set_control_output(2, 1);
                v_20000113 = 1;
            }
        } else if (alarm_blink_done == 0 && v_200000AA == 1) {
            alarm_blink_count++;
            if (alarm_blink_count <= 250) {
                if (alarm_blink_count % 20 == 0) {
                    alarm_blink_phase++;
                }
                if (alarm_blink_phase & 1) {
                    runtime_set_all_indicators(0);
                } else {
                    runtime_set_all_indicators(1);
                }
                v_20000113 = 1;
            } else {
                alarm_blink_done = 1;
            }
        } else {
            if (v_200000AA == 0) {
                alarm_blink_done = 0;
            }
            alarm_blink_count = 0;
            alarm_blink_phase = 0;
            if (*(volatile uchar *)&limit_flag_bytes[2] & 2) {
                runtime_set_all_indicators(1);
                board_set_control_output(2, 1);
                v_20000113 = 1;
            } else if (limit_flag_bytes[0] != 0 || limit_flag_bytes[1] != 0) {
                board_set_control_output(2, 0);
                v_20000113 = 0;
            } else if (model_code[0] == 'P' && model_code[1] == 'B' &&
                       (model_code[2] == 'J' || model_code[2] == 'K' ||
                        model_code[2] == 'L' || model_code[2] == 'M') &&
                       (*(volatile uchar *)&limit_flag_bytes[2] & 1) && pack_address == 0) {
                board_set_control_output(2, 0);
                v_20000113 = 0;
            } else if (*(volatile uchar *)&limit_flag_bytes[2] & 0xdf) {
                runtime_set_all_indicators(1);
                board_set_control_output(2, 1);
                v_20000113 = 1;
            } else {
                board_set_control_output(2, 0);
                v_20000113 = 0;
            }
        }
    } else if (v_200000F3 == 5) {
        status_blink_count++;
        if (status_blink_count < 13) {
            board_set_control_output(1, 0);
            board_set_control_output(2, 0);
            return;
        }
        if (status_blink_count < 25) {
            board_set_control_output(1, 1);
            board_set_control_output(2, 1);
            return;
        }
        status_blink_count = 0;
    } else if (v_200000F3 == 1 || v_200000F3 == 2 || v_200000F3 == 3 || v_200000F3 == 4) {
        status_blink_count++;
        if (status_blink_count < 13) {
            board_set_control_output(1, 0);
            board_set_control_output(2, 1);
            return;
        }
        if (status_blink_count < 25) {
            board_set_control_output(1, 1);
            board_set_control_output(2, 0);
            return;
        }
        status_blink_count = 0;
    } else if (protection_flag_bytes[0] != 0 || protection_flag_bytes[0] != 0 || protection_flag_bytes[4] != 0) {
        board_set_control_output(1, 0);
        board_set_control_output(2, 1);
    } else if (limit_flag_bytes[0] == 0 && limit_flag_bytes[1] == 0) {
        board_set_control_output(1, 1);
        board_set_control_output(2, 0);
    } else {
        board_set_control_output(1, 1);
        board_set_control_output(2, 1);
    }
}

/* Sounds the buzzer for a short or long pulse; while v_200000A7 holds a fault, for 50 ticks
   and then switches PB9 off. */
void runtime_update_buzzer(void) {
    if (v_200000A7 == 0) {
        if (v_200005E3 == 1) {
            if (buzzer_ticks < 1500) {
                buzzer_ticks++;
                sub_08026398(1);
            } else
                sub_08026398(0);
        } else {
            if (buzzer_ticks < 15) {
                buzzer_ticks++;
                sub_08026398(1);
            } else
                sub_08026398(0);
        }
        buzzer_hold_ticks = 0;
        return;
    }
    if (buzzer_hold_ticks < 50) {
        buzzer_hold_ticks++;
        sub_08026398(1);
        return;
    }
    sub_08026398(0);
    board_set_pb9(0);
}

void runtime_publish_date(void) {
    date_now.d[0] = rtc_time.year;
    date_now.d[1] = rtc_time.month;
    date_now.d[2] = rtc_time.day;
    date_now.d[3] = rtc_time.hour;
    date_now.d[4] = rtc_time.minute;
    date_now.d[5] = rtc_time.second;
    return;
}

/* Reads the pack address from the DIP switch on PC4, PC5, PB0 and PB1 (active low). */
void runtime_read_pack_address(void) {
    uchar pin_level;
    v_200000FC = 1;
    pin_level = GPIO_ReadInputDataBit(0x40011000, 0x10);
    if (pin_level == '\0') {
        pack_address = 1;
        return;
    }
    pin_level = GPIO_ReadInputDataBit(0x40011000, 0x20);
    if (pin_level == '\0') {
        pack_address = 2;
        return;
    }
    pin_level = GPIO_ReadInputDataBit(0x40010C00, 1);
    if (pin_level == '\0') {
        pack_address = 3;
        return;
    }
    pin_level = GPIO_ReadInputDataBit(0x40010C00, 2);
    if (pin_level != '\0') {
        pack_address = 0;
        return;
    }
    pack_address = 4;
    return;
}

/* Every 7200 calls (an hour of slow ticks) adds one to the run-hour count in EEPROM. */
void runtime_count_run_hours(void) {
    if (run_hour_ticks++ >= 7200) {
        run_hour_ticks = 0;
        run_hours = (uint)eeprom_read_value32(0xfc02) + 1;
        eeprom_write_value32(0xfc02, (float)run_hours);
    }
}

/* Twice a second: the run LED phase, the indicators, the pack address, the run hours, the
   elapsed counters, RTC start-up and the RTC checks. */
void runtime_slow_tick(void) {
    uchar i;

    if (!run_led_phase && !v_200000A7 && !v_20000068) {
        run_led_phase = 1;
    } else {
        run_led_phase = 0;
    }
    if (v_200000DE == 1 && v_200000DF == 1) {
        runtime_update_soc_indicators();
    }
    runtime_read_pack_address();
    runtime_count_run_hours();
    sub_08024BA2();
    if (v_200000E0 < 30 && v_200000DE == 1 && v_200000DF == 1 && v_200000FF == 1) {
        v_200000E0++;
    }
    if (v_200000DC < 320)
        v_200000DC++;
    else
        v_200000DC = 0;
    if (v_2000006E < 10)
        v_2000006E++;
    if (!rtc_initialized) {
        if (RTC_Init()) {
            rtc_saved_day = rtc_time.day;
            rtc_initialized = 1;
        } else {
            rtc_init_retries++;
            if (rtc_init_retries > 1) {
                rtc_saved_day = rtc_time.day;
                rtc_initialized = 1;
                rtc_init_retries = 0;
            }
        }
    }
    if (rtc_set_request.pending == 0xaa && v_20000050 == 1 &&
        (rtc_set_request.year != rtc_time.year || rtc_set_request.month != rtc_time.month ||
         rtc_set_request.day != rtc_time.day || rtc_set_request.hour != rtc_time.hour ||
         rtc_time.day != rtc_saved_day)) {
        v_20000058 = 1;
    }
    rtc_saved_day = rtc_set_request.day;
    if (v_200000E9 == 1 || v_200000EC == 1) {
        v_20000058 = 0;
        rtc_set_delay = 0;
    }
    if (v_20000058 != 0) {
        if (rtc_set_delay < 120) {
            rtc_set_delay++;
        } else {
            rtc_set_delay = 0;
            { unsigned int z; z = (unsigned int)((void *)&rtc_init_retries != (void *)&v_20000050); }
            v_20000058 = 0;
            RTC_Set(rtc_set_request.year + 2000, rtc_set_request.month, rtc_set_request.day,
                    rtc_set_request.hour, rtc_set_request.minute, rtc_set_request.second);
            RTC_Get();
            rtc_set_request.pending = 0;
            for (i = 1; i < 6; i++) {
                if (peer_records[i].reply_seen != 0) {
                    peer_flags[i].commands |= 0xf0000000;
                }
            }
        }
    } else {
        rtc_set_delay = 0;
        if (rtc_read_phase == 0) {
            rtc_read_phase = 1;
        } else {
            rtc_read_phase = 0;
            RTC_Get();
            if (rtc_time.second != rtc_last_second) {
                if (rtc_stall_count++ >= 10) {
                    rtc_stall_count = 10;
                    v_20000050 = 1;
                }
            } else {
                if (rtc_stall_count == 0) {
                    v_20000050 = 0;
                }
                rtc_stall_count = 0;
            }
            rtc_last_second = rtc_time.second;
        }
    }
}

/* Before a reset: marks the shutdown, switches the outputs off, closes both log files and
   waits for them to be written. */
void shutdown_before_reset(void) {
    v_200000A7 |= 0x10;
    GPIO_ResetBits(0x40010800, 0x8000);
    v_20000062 = 0;
    GPIO_ResetBits(0x40010C00, 8);
    v_20000061 = 0;
    GPIO_ResetBits(0x40011000, 0x100);
    v_20000060 = 0;
    board_set_pb2(0);
    board_set_pa8(0);
    board_set_pc9(0);
    f_close(log_file_a);
    f_close(log_file_b);
    os_task_delay(os_task_dly_idx, 100, 10);
}

/* Saves the capacities and resets: on the master after an idle timeout, after an update
   timeout, or after a shutdown request (with the outputs off and every peer told to stop). */
void runtime_check_reset_requests(void) {
    uchar i;

    i = 0;
    if (pack_address == 0 && (v_200000E9 == 1 || v_200000EB == 0)) {
        v_200000F8++;
        if (v_200000F8 > 12000) {
            v_200000F8 = 0;
            eeprom_write_word(6, (uint)remaining_capacity);
            eeprom_write_word(0x12, (uint)learned_capacity);
            shutdown_before_reset();
            __disable_fiq();
            NVIC_SystemReset();
        }
    } else {
        v_200000F8 = 0;
    }
    if (pack_address == 0) {
        reset_delay_limit = 9000;
    } else {
        reset_delay_limit = 6000;
    }
    if (v_200000FD == 1 && v_200000EC == 1) {
        reset_delay_limit = 500;
    }
    if (v_200000EC == 1) {
        if (++v_200000F6 > reset_delay_limit) {
            v_200000F6 = 0;
            eeprom_write_word(6, (uint)remaining_capacity);
            eeprom_write_word(0x12, (uint)learned_capacity);
            os_task_delay((uchar)*(ushort *)&os_task_dly_idx, 100, 10);
            shutdown_before_reset();
            __disable_fiq();
            NVIC_SystemReset();
        }
    } else {
        v_200000F6 = 0;
    }
    if (pack_address == 0) {
        if (v_20000100 != 1 && g_20000F9C[12].elapsed != 1) {
            shutdown_ticks = 0;
            return;
        }
        if (++shutdown_ticks == 1) {
            runtime_timer_stop(0x1a);
            v_200000C5 = 1;
            protection_flag_bytes[2] |= 0x40;
            os_task_delay((uchar)*(ushort *)&os_task_dly_idx, 100, 10);
            eeprom_write_word(6, (uint)remaining_capacity);
            eeprom_write_word(0x12, (uint)learned_capacity);
            os_task_delay((uchar)*(ushort *)&os_task_dly_idx, 100, 10);
            do {
                peer_flags[i].commands |= 0x10;
                i++;
            } while (i < 7);
        }
        if (shutdown_ticks >= 1000) {
            v_20000100 = 0;
            shutdown_ticks = 0;
            shutdown_before_reset();
            __disable_fiq();
            NVIC_SystemReset();
        }
    } else {
        if (v_20000102 != 1 && g_20000F9C[12].elapsed != 1) {
            shutdown_ticks = 0;
            return;
        }
        if (++shutdown_ticks == 1) {
            runtime_timer_stop(0x1a);
            v_200000C5 = 1;
            protection_flag_bytes[2] |= 0x40;
            os_task_delay((uchar)*(ushort *)&os_task_dly_idx, 100, 10);
            eeprom_write_word(6, (uint)remaining_capacity);
            eeprom_write_word(0x12, (uint)learned_capacity);
            os_task_delay((uchar)*(ushort *)&os_task_dly_idx, 100, 10);
        }
        if (shutdown_ticks >= 1000) { /* 4011: was 200 */
            v_20000102 = 0;
            shutdown_ticks = 0;
            shutdown_before_reset();
            __disable_fiq();
            NVIC_SystemReset();
        }
    }
}

/* Flags a reference voltage fault after 100 ticks out of range, or a peer's fault, and
   then marks every present peer as stopped. */
void runtime_check_reference_voltage(void) {
    uchar i;

    i = 0;
    if ((uint)(v_2000012C - 0xf08) <= 0xf8) {
        if (reference_fault_ticks >= 100) {
            reference_fault_ticks = 0;
            v_200000A7 |= 2;
        } else
            reference_fault_ticks++;
    } else {
        reference_fault_ticks = 0;
    }
    if (v_200000A7 == 0) {
        do {
            if ((peer_records[i].fault_flags & 0x80) && peer_records[i].reply_seen == 1) {
                v_200000A7 |= 8;
                break;
            }
            i++;
        } while (i < 6);
    }
    if (pack_states[pack_address][0] & 4) {
        v_200000A7 |= 8;
    }
    if (v_200000A7 != 0) {
        i = 0;
        do {
            if (peer_records[i].reply_seen == 1) {
                pack_states[i][0] |= 4;
                pack_states[i][0] |= 8;
                pack_states[i][0] &= ~0x40;
            }
            i++;
        } while (i < 5); /* 4011: was 6 */
    }
}

/* The runtime task: logging, the buzzer, the status outputs, the reference check, the slow
   tick every 25 passes, the pack summary and the reset checks. */
extern uchar firmware_request_20000057, pb5_output_state;
void usb_update_check(void);

void runtime_task(void) {
    while (1) {
        os_flags_pend(0);
        eeprom_log_poll();
        runtime_update_buzzer();
        if (v_200000DE == 1 && v_200000DF == 1) {
            runtime_update_status_outputs();
        }
        runtime_check_reference_voltage();
        if (slow_tick_divider < 0x18) {
            slow_tick_divider++;
        } else {
            slow_tick_divider = 0;
            runtime_slow_tick();
            if (v_200000FE == 1 && pack_address == 0 && master_start_ticks++ > 20) {
                master_start_ticks = 0;
                v_200000EC = 1;
                v_200000E9 = 1;
                v_200000FE = 0;
            }
        }
        if (v_200000DF != 0) /* 4011 */
            pack_update_summary();
        if (v_20000056 != 0 || firmware_request_20000057 != 0) {
            firmware_clear_marker_and_reset();
        }
        runtime_check_reset_requests();
        if (pb5_output_state != 0 && (v_200000EC == 1 || v_200000E9 == 1)) {
            usb_update_check();
        }
        task_heartbeat_ticks[4] = 0;
        *(ushort *)(os_tcb_bytes + 0x5c) = 0;
        *(ushort *)(os_tcb_bytes + 0x5a) = 20;
    }
}
