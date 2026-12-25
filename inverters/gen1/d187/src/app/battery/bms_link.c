// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int bms_rx_len = 0;
unsigned int bms_alarm_masked = 0;
unsigned int bms_hr18 = 0;
unsigned int bms_rx_expect = 0;
unsigned int bms_fc4_count = 0;
unsigned int bms_tx_len = 0;
unsigned int bms_reply_count = 0;
unsigned int bms_hr17 = 0;
unsigned int bms_tx_pos = 0;
unsigned int bms_alarm = 0;
unsigned int bms_wake_on = 0;
unsigned int bms_tx_state = 0;
unsigned int batt_cal_stage = 0;
unsigned int bms_crc = 0;
unsigned int batt_cal_request = 0;
unsigned int low_batt_wake = 0;
unsigned int bms_relay_idle = 0;
unsigned int bms_present = 1;
unsigned int bms_hr2_request = 0;
unsigned int bms_hr3_request = 0;
union batt_warning_u batt_warning = {0};
unsigned int bms_relay_active = 0;
unsigned int bms_poll_count = 0;
unsigned int batt_cal_request_prev = 0;
union bms_hr15_u bms_hr15;
unsigned int bms_poll_start = 0;
unsigned int bms_lost_count = 0;
unsigned int bms_hr2_count = 0;
unsigned int bms_hr4_request = 0;
unsigned int bms_wake_count = 0;
unsigned int bms_wake_off = 0;
unsigned int bms_poll_div = 0;
unsigned int bms_wake_off_count = 0;
unsigned int bms_hr3_count = 0;
unsigned int bms_rx_buf[100] = {0};
unsigned int bms_tx_buf[128] = {0};
/* ebss-end */

/* A holding register reply from the BMS: HR17 to HR25 (short poll) or HR0 to HR27 (full poll)
   into bms and dsp_settings. Above BMS version 3010 the current limits come from HR26 and HR27;
   the short poll does not ask for them, so there the two words are the frame's CRC and the byte
   after it. */
void bms_parse_hr(void * buf, unsigned int len, unsigned int port)
{
    unsigned int base;
    unsigned int i;
    base = 0;
    i = 0;
    if (dsp_settings.bms_full_poll == BMS_POLL_SHORT) {
        base = 0;
    } else if (dsp_settings.bms_full_poll == BMS_POLL_FULL) {
        base = 34;
        dsp_settings.bms_hr0 = (bms_rx_buf[3] << 8) + bms_rx_buf[4];
        for (i = 0; i < 10; i++) {
            bms_serial[i] = bms_rx_buf[i + 13];
        }
        dsp_settings.bms_capacity = (bms_rx_buf[25] << 8) + bms_rx_buf[26];
        if (dsp_settings.bms_capacity > 10000) {
            dsp_settings.bms_capacity = 10000;
        }
        dsp_settings.bms_fw_version = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
        dsp_settings.bms_hr14 = (bms_rx_buf[31] << 8) + bms_rx_buf[32];
        bms_hr15.all = (bms_rx_buf[33] << 8) + bms_rx_buf[34];
        bms_hr15_i = bms_hr15.all;
    }
    if (bms_reply_count < 50) {
        bms_reply_count++;
        fault_words.fault_batt.bit.bms_lost = 0;
        if (batt_cal_request != 0) {
            os_post(TASK_STATE, EV0_STOP);
        }
    }
    bms_hr17 = (bms_rx_buf[base + 3] << 8) + bms_rx_buf[base + 4];
    bms_hr18 = (bms_rx_buf[base + 5] << 8) + bms_rx_buf[base + 6];
    bms.hr19_status.all = (bms_rx_buf[base + 7] << 8) + bms_rx_buf[base + 8];
    bms_alarm_masked = (bms_rx_buf[base + 9] << 8) + bms_rx_buf[base + 10];
    bms_alarm = bms_alarm_masked;
    bms_alarm_masked &= BMS_ALARM_SHOWN;
    if (bms_alarm & BMS_ALARM_FULL) {
        bms.alarm_flags.bit.full = 1;
    } else {
        bms.alarm_flags.bit.full = 0;
    }
    if (bms_alarm & BMS_ALARM_EMPTY) {
        bms.alarm_flags.bit.empty = 1;
    } else {
        bms.alarm_flags.bit.empty = 0;
    }
    dsp_settings.bms_soc_raw = bms_rx_buf[base + 12];
    bms.soc = dsp_settings.bms_soc_raw;
    if (batt_cal_stage != 0) {
        if (dsp_settings.discharge_min_soc + 1 > bms.soc) {
            bms.soc = dsp_settings.discharge_min_soc + 1;
        } else if (bms.soc > 99) {
            bms.soc = 99;
        }
    }
    bms.pack_voltage = (unsigned int)((float)(int)((bms_rx_buf[base + 13] << 8) + bms_rx_buf[base + 14]) * 0.1f);
    bms.pack_current = (bms_rx_buf[base + 15] << 8) + bms_rx_buf[base + 16];
    bms.pack_temp_x10 = ((bms_rx_buf[base + 17] << 8) + bms_rx_buf[base + 18]) * 10;
    if (dsp_settings.bms_fw_version > 3010) {
        bms.bms_charge_limit = (bms_rx_buf[base + 21] << 8) + bms_rx_buf[base + 22];
        bms.bms_discharge_limit = (bms_rx_buf[base + 23] << 8) + bms_rx_buf[base + 24];
    } else {
        bms.bms_discharge_limit = (bms_rx_buf[base + 19] << 8) + bms_rx_buf[base + 20];
        bms.bms_charge_limit = bms.bms_discharge_limit;
    }
    if (batt_cal_stage != 0) {
        if (bms.bms_charge_limit < 800) {
            bms.bms_charge_limit = 800;
        }
        if (bms.bms_discharge_limit < 800) {
            bms.bms_discharge_limit = 800;
        }
    }
}

/* Keeps an input register reply for the ARM, until the ARM link has sent the last one. */
void bms_fc4_reply(void)
{
    unsigned int i;
    i = 0;
    if (bms_fc4_ready == 0) {
        bms_fc4_ready = 1;
        for (i = 0; i < 100; i++) {
            bms_fc4_buf[i] = bms_rx_buf[i];
        }
    }
}

/* The battery link task: receives Modbus replies byte by byte, polls the BMS, writes HR1 (wake,
   1 on and 0 off), HR2, HR3 and HR4 on request, and passes the ARM's own requests on. */
void task6_bms_link(void)
{
    unsigned int ev;
    unsigned int c;
    unsigned int i;
    while (fault_words.fault_stop2.bit.arm_link_lost == 1) {
        os_wait(0);
    }
    for (;;) {
        ev = os_wait(0);
        if (bms_relay_active == 0) {
            while (ring_read(1, &c) == 0) {
                switch (bms_rx_len) {
                case 0:
                    if (c == BMS_ADDR || c < 16) {
                        bms_rx_buf[bms_rx_len] = c;
                        if (bms_rx_len < 100) {
                            bms_rx_len++;
                        } else {
                            bms_rx_len = 0;
                        }
                    } else {
                        bms_rx_len = 0;
                    }
                    break;
                case 1:
                    if (c == MB_READ_HOLDING || c == MB_READ_INPUT) {
                        bms_rx_buf[bms_rx_len] = c;
                        if (bms_rx_len < 100) {
                            bms_rx_len++;
                        } else {
                            bms_rx_len = 0;
                        }
                    } else {
                        bms_rx_len = 0;
                    }
                    break;
                default:
                    if (bms_rx_buf[1] == MB_READ_HOLDING || bms_rx_buf[1] == MB_READ_INPUT) {
                        if (bms_rx_buf[1] == MB_READ_HOLDING) {
                            bms_rx_expect = (bms_poll_count << 1) + 5;
                        } else if (bms_rx_buf[1] == MB_READ_INPUT) {
                            bms_rx_expect = (bms_fc4_count << 1) + 6;
                        }
                        if (bms_rx_len < bms_rx_expect) {
                            bms_rx_buf[bms_rx_len] = c;
                            bms_rx_len++;
                        } else {
                            bms_rx_len = 0;
                        }
                        if (bms_rx_expect >= 100) {
                            bms_rx_expect = 0;
                        }
                        if (bms_rx_len == (unsigned long)bms_rx_expect) {
                            bms_crc = CRC16(&bms_rx_buf, bms_rx_expect - 2);
                            if (bms_crc >> 8 == (unsigned long)bms_rx_buf[bms_rx_expect - 1] && (bms_crc & 255) == (unsigned long)bms_rx_buf[bms_rx_expect - 2]) {
                                bms_tx_state = BMS_TX_IDLE;
                                bms_present = 1;
                                if (bms_rx_buf[1] == MB_READ_INPUT) {
                                    bms_fc4_reply();
                                    bms_rx_len = 0;
                                } else {
                                    bms_parse_hr(&bms_rx_buf, bms_rx_expect, 1);
                                    bms_rx_len = 0;
                                }
                                bms_lost_count = 0;
                            } else {
                                bms_rx_len = 0;
                            }
                        }
                    } else {
                        bms_rx_len = 0;
                        ring_reset(1, 60);
                    }
                    break;
                }
            }
            if (ev & EVM_TICK) {
                if (bms_relay_active == 0) {
                    bms_lost_count++;
                    if (bms_lost_count >= 750) {
                        bms_lost_count = 0;
                        ring_reset(1, 60);
                        bms_lost();
                    }
                    if (bms_poll_div < 5) {
                        bms_poll_div++;
                    } else {
                        bms_poll_div = 0;
                        bms_rx_len = 0;
                        ring_reset(1, 60);
                        if (dsp_settings.bms_full_poll == BMS_POLL_SHORT) {
                            bms_poll_start = 17;
                            bms_poll_count = 9;
                        } else if (dsp_settings.bms_full_poll == BMS_POLL_FULL) {
                            bms_poll_start = 0;
                            bms_poll_count = 28;
                        }
                        for (i = 0; i < 100; i++) {
                            bms_tx_buf[i] = 0;
                        }
                        if (ScibRegs.SCIHBAUD != 2) {
                            if (bms_wake_on == 1) {
                                bms_wake_count++;
                                if (bms_wake_count >= 21) {
                                    bms_wake_count = 0;
                                }
                            } else {
                                bms_wake_count = 0;
                            }
                            if (bms_wake_off == 1) {
                                bms_wake_off_count++;
                                if (bms_wake_off_count >= 11) {
                                    bms_wake_off = 0;
                                    bms_wake_off_count = 0;
                                }
                            } else {
                                bms_wake_off_count = 0;
                            }
                            GpioDataRegs.GPBSET.bit.GPIO57 = 1;
                            if (bms_wake_count == 20) {
                                bms_tx_len = 8;
                                bms_tx_buf[0] = BMS_ADDR;
                                bms_tx_buf[1] = MB_WRITE_ONE;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = BMS_HR_WAKE;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                            } else if (bms_wake_off_count == 2 || bms_wake_off_count == 4 || bms_wake_off_count == 6 || bms_wake_off_count == 8 || bms_wake_off_count == 10) {
                                bms_tx_len = 8;
                                bms_tx_buf[0] = BMS_ADDR;
                                bms_tx_buf[1] = MB_WRITE_ONE;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = BMS_HR_WAKE;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 0;
                            } else if (bms_hr4_request == 1) {
                                bms_tx_buf[0] = BMS_ADDR;
                                bms_tx_buf[1] = MB_WRITE_ONE;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = BMS_HR_201;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                            } else {
                                if (batt_cal_request == 1 && batt_cal_request_prev == 0) {
                                    bms_wake_on = 1;
                                    bms_wake_off = 0;
                                }
                                if (batt_cal_request == 0 && batt_cal_request_prev == 1) {
                                    bms_wake_off = 1;
                                    bms_wake_on = 0;
                                    fault_words.fault_batt.bit.cal_end = 1;
                                    os_post(TASK_STATE, EV0_STOP);
                                }
                                batt_cal_request_prev = batt_cal_request;
                                if (bms_hr2_request != 0 && bms_hr2_count++ >= 10) {
                                    bms_hr2_count = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = BMS_ADDR;
                                    bms_tx_buf[1] = MB_WRITE_ONE;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = BMS_HR_UPDATE;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = bms_hr2_request;
                                } else if (bms_hr3_request != 0 && bms_hr3_count++ > 20) {
                                    bms_hr3_count = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = BMS_ADDR;
                                    bms_tx_buf[1] = MB_WRITE_ONE;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = BMS_HR_200;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = bms_hr3_request;
                                } else if (bms_request.pending == 1) {
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = bms_req_addr;
                                    bms_tx_buf[1] = bms_req_function;
                                    bms_tx_buf[2] = bms_req_reg_hi;
                                    bms_tx_buf[3] = bms_req_reg_lo;
                                    bms_tx_buf[4] = bms_request.count_hi;
                                    bms_tx_buf[5] = bms_request.count_lo;
                                    bms_request.pending = 0;
                                    bms_fc4_count = (bms_request.count_hi << 8) + bms_request.count_lo;
                                    if (bms_fc4_count >= 26) {
                                    bms_fc4_count = 26;
                                    }
                                } else {
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = BMS_ADDR;
                                    bms_tx_buf[1] = MB_READ_HOLDING;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = bms_poll_start;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = bms_poll_count;
                                }
                            }
                            bms_crc = CRC16(bms_tx_buf, bms_tx_len - 2);
                            bms_tx_buf[bms_tx_len - 2] = bms_crc & 255;
                            bms_tx_buf[bms_tx_len - 1] = bms_crc >> 8;
                            bms_tx_pos = 0;
                            sci_tx(1);
                        }
                    }
                }
                batt_warning_update();
                if (bms_tx_state == BMS_TX_SENT) {
                    bms_tx_state = BMS_TX_GAP;
                    GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
                } else if (bms_tx_state == BMS_TX_GAP) {
                    bms_tx_state = BMS_TX_IDLE;
                }
            }
        }
    }
}

/* 750 passes (30 s, the task runs every 40 ms) without a good reply: clears the BMS values, and
   sets fault_batt.bms_lost when a battery type is set. */
void bms_lost(void)
{
    bms_hr17 = 0;
    bms_hr18 = 0;
    bms_alarm_masked = 0;
    bms_alarm = 0;
    bms.pack_voltage = 0;
    bms.pack_current = 0;
    bms.pack_temp_x10 = 0;
    bms.bms_discharge_limit = 0;
    bms.bms_charge_limit = 0;
    bms_present = 0;
    bms_reply_count = 0;
    dsp_settings.bms_soc_raw = 0;
    bms.soc = 0;
    if (dsp_settings.battery_type != BATT_NO_BMS) {
        fault_words.fault_batt.bit.bms_lost = 1;
    } else {
        fault_words.fault_batt.bit.bms_lost = 0;
    }
}

/* The battery warning bits for the ARM from the battery fault bits. */
void batt_warning_update(void)
{
    if (fault_words.fault_batt.bit.over_v == 1) {
        batt_warning.bit.over_v = 1;
    } else {
        batt_warning.bit.over_v = 0;
    }
    if (fault_words.fault_batt.bit.under_v == 1) {
        batt_warning.bit.under_v = 1;
    } else {
        batt_warning.bit.under_v = 0;
    }
    if (fault_words.fault_batt.bit.start_or_hv_ov == 1) {
        batt_warning.bit.start_or_hv_ov = 1;
    } else {
        batt_warning.bit.start_or_hv_ov = 0;
    }
    if (fault_words.fault_batt.bit.bms_lost == 1) {
        batt_warning.bit.bms_lost = 1;
    } else {
        batt_warning.bit.bms_lost = 0;
    }
    if (fault_words.fault_stop1.bit.charger_ot == 1) {
        batt_warning.bit.charger_ot = 1;
    } else {
        batt_warning.bit.charger_ot = 0;
    }
}
