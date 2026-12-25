// cflags: -Ooff
/* bms_link.c: task6: Modbus master to the BMS on SCI-B, 9600 baud, address 1. The registers read depend on
   bms_full_poll (HR109); it also writes HR1 to HR4 and relays the ARM's own requests. */
#include "globals.h"

// ebss-begin
unsigned int bms_lost_cnt = 0;
unsigned int bms_crc = 0;
unsigned int bms_fc4_count = 0;
unsigned int bms_mode_last = 0;
unsigned int unused_AF74;
int bms_poll_count = 0;
unsigned int bms_poll_div = 0;
unsigned int bms_write_next = 0;
unsigned int bms_poll_round = 0;
unsigned int bms_cal_on = 0;
unsigned int bms_cal_off_cnt = 0;
unsigned int bms_cal_on_div = 0;
unsigned int bms_poll_start = 0;
unsigned int bms_cal_off = 0;
unsigned int bms_mode_cnt = 0;
unsigned int bms_cal_off_sent = 0;
unsigned int bms_hr2_div = 0;
unsigned int bms_hr3_div = 0;
unsigned int bms_good_run = 0;
// ebss-end

/* Takes the BMS holding registers out of a good reply. HR17 to HR25 come in every poll; off is the
   place of HR17 less 3. BMS_POLL_FULL also gives HR0, the serial number, the capacity (at most
   10000), the version and the update request; BMS_POLL_SPLIT gives the capacity / 100 (at most 600)
   and HR28 to HR31, or in the round that starts at HR1 the identity registers alone. match: the
   parameters are not used. */
void bms_parse_hr(unsigned int len, unsigned int dev, unsigned int *buf)
{
    unsigned int off;
    unsigned int i;
    off = 0;
    i = 0;
    if (bms_full_poll == BMS_POLL_SHORT) {
        off = 0;
    } else if (bms_full_poll == BMS_POLL_FULL) {
        off = 34;
        bms_hr0 = (bms_rx_buf[3] << 8) + bms_rx_buf[4];
        i = 0;
        while (i < 10) {
            bms_serial[i] = bms_rx_buf[i + 13];
            i++;
        }
        bms_capacity = (bms_rx_buf[25] << 8) + bms_rx_buf[26];
        if (bms_capacity > 10000) {
            bms_capacity = 10000;
        }
        bms_fw_version = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
        bms_update_request = (bms_rx_buf[31] << 8) + bms_rx_buf[32];
    } else if (bms_full_poll == BMS_POLL_SPLIT) {
        off = 0;
        if (bms_poll_start == 1) {
            bms_hr0 = (bms_rx_buf[3] << 8) + bms_rx_buf[4];
            bms_hr2 = (bms_rx_buf[5] << 8) + bms_rx_buf[6];
            bms_hr3 = (bms_rx_buf[7] << 8) + bms_rx_buf[8];
            bms_hr4 = (bms_rx_buf[9] << 8) + bms_rx_buf[10];
            i = 0;
            while (i < 8) {
                bms_serial[i] = bms_rx_buf[i + 19];
                i++;
            }
            bms_hr13 = (bms_rx_buf[27] << 8) + bms_rx_buf[28];
            bms_hr14 = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
            return;
        }
        bms_capacity = ((bms_rx_buf[23] << 8) + bms_rx_buf[24]) / 100;
        if (bms_capacity > 600) {
            bms_capacity = 600;
        }
        bms_hr28 = (bms_rx_buf[25] << 8) + bms_rx_buf[26];
        bms_hr29 = (bms_rx_buf[27] << 8) + bms_rx_buf[28];
        bms_hr30 = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
        bms_hr31 = (bms_rx_buf[31] << 8) + bms_rx_buf[32];
    }
    if (bms_good_cnt < 5) {
        bms_good_cnt++;
    }
    bms_hr17 = (bms_rx_buf[off + 3] << 8) + bms_rx_buf[off + 4];
    bms_hr18 = (bms_rx_buf[off + 5] << 8) + bms_rx_buf[off + 6];
    bms_status = (bms_rx_buf[off + 7] << 8) + bms_rx_buf[off + 8];
    bms_alarm_masked = (bms_rx_buf[off + 9] << 8) + bms_rx_buf[off + 10];
    bms_alarm = bms_alarm_masked;
    bms_alarm_masked &= BMS_ALARM_SHOWN;
    bms_soc = bms_rx_buf[off + 12];
    soc = bms_soc;
    if (soc_force_adjust != 0) {
        if (soc < soc_min + 1) {
            soc = soc_min + 1;
        } else if (soc > 99) {
            soc = 99;
        }
    }
    bms_hr22 = (bms_rx_buf[off + 13] << 8) + bms_rx_buf[off + 14];
    bms_hr23 = (bms_rx_buf[off + 15] << 8) + bms_rx_buf[off + 16];
    bms_temp_x10 = ((bms_rx_buf[off + 17] << 8) + bms_rx_buf[off + 18]) * 10;
    bms_hr25 = (bms_rx_buf[off + 19] << 8) + bms_rx_buf[off + 20];
}

/* Copies the first 100 bytes of the reply for telemetry page 5, unless the last one is still
   waiting. */
void bms_relay_reply(void)
{
    unsigned int i;
    i = 0;
    if (bms_relay.reply_ready == 0) {
        bms_relay.reply_ready = 1;
        i = 0;
        while (i < 100) {
            bms_relay.buf[i] = bms_rx_buf[i];
            i++;
        }
    }
}

/* Every 40 ms: the Modbus link to the BMS. Takes the bytes received since the last pass; a request
   goes out every sixth pass (240 ms). For lithium the first of these that applies is sent:
   calibration on (every 21st request) or off (5 times), HR201, the update request, HR200, the ARM's
   own request, and otherwise the poll. With BMS_POLL_SPLIT the poll takes turns with a write of the
   mode to HR19 when bits 8 and 9 of bms_status read 2. Lead-acid polls HR0 to HR25 and only sets
   bms_present. After BMS_LOST_PASSES without a reply bms_present is 0; the values read before stay
   as they are. match: "empty" is only set. */
void task6(void)
{
    unsigned int events;
    unsigned int empty;
    unsigned int c;
    unsigned int i;
    while (arm_pages_seen != ARM_PAGES_ALL) {
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if (bms_update_active != 1 && batt_ok == 1) {
            if (battery_type == BATT_TYPE_LITHIUM) {
                bms_good_run = 0;
                while ((empty = ring_read(1, &c)) == 0) {
                    switch (bms_rx_idx) {
                    case 0:
                    if (c == 1 || c < 16) {
                        bms_rx_buf[bms_rx_idx] = c;
                        if (bms_rx_idx < 200) {
                            bms_rx_idx++;
                        } else {
                            bms_rx_idx = 0;
                        }
                    } else {
                        bms_rx_idx = 0;
                    }
                    break;
                    case 1:
                    if (c == MB_READ_HOLDING || c == MB_READ_INPUT) {
                        if (c == MB_READ_INPUT) {
                            bms_fc4_seen++;
                        }
                        bms_rx_buf[bms_rx_idx] = c;
                        if (bms_rx_idx < 200) {
                            bms_rx_idx++;
                        } else {
                            bms_rx_idx = 0;
                        }
                    } else {
                        bms_rx_idx = 0;
                    }
                    break;
                    default:
                    if (bms_rx_buf[1] == MB_READ_HOLDING || bms_rx_buf[1] == MB_READ_INPUT) {
                        bms_lost_cnt = 0;
                        if (bms_rx_buf[1] == MB_READ_HOLDING) {
                            bms_rx_expect = (bms_poll_count << 1) + 5;
                        } else if (bms_rx_buf[1] == MB_READ_INPUT) {
                            bms_relay_trace |= 1;
                            bms_rx_expect = (bms_fc4_count << 1) + 6;
                            bms_fc4_words = bms_fc4_count;
                        }
                        if (bms_rx_idx < bms_rx_expect) {
                            bms_rx_buf[bms_rx_idx] = c;
                            bms_rx_idx++;
                            bms_relay_trace |= 2;
                        } else {
                            bms_rx_idx = 0;
                        }
                        if (bms_rx_expect >= 100) {
                            bms_rx_expect = 0;
                        }
                        if (bms_rx_idx == (unsigned long)bms_rx_expect) {
                            bms_lost_cnt = 0;
                            bms_crc = crc16(bms_rx_buf, bms_rx_expect - 2);
                            if (bms_rx_buf[1] == MB_READ_INPUT) {
                                bms_fc4_crc = bms_crc;
                            }
                            if (bms_crc >> 8 == (unsigned long)bms_rx_buf[bms_rx_expect - 1] && (bms_crc & 255) == (unsigned long)bms_rx_buf[bms_rx_expect - 2]) {
                                bms_present = 1;
                                bms_reply_cnt++;
                                if (bms_rx_buf[1] == MB_READ_INPUT) {
                                    bms_relay_reply();
                                    bms_rx_idx = 0;
                                    bms_relay_trace |= 4;
                                } else {
                                    bms_parse_hr(bms_rx_expect, 1, bms_rx_buf);
                                    bms_rx_idx = 0;
                                }
                                bms_lost_cnt = 0;
                            } else {
                                bms_rx_idx = 0;
                            }
                        }
                    } else {
                        bms_rx_idx = 0;
                        ring_reset(1, 60);
                    }
                    break;
                    }
                }
                if (bms_lost_cnt >= BMS_LOST_PASSES) {
                    bms_lost_cnt = 0;
                    ring_reset(1, 60);
                    if (soc_force_adjust == 0) {
                        bms_present = 0;
                    }
                } else {
                    bms_lost_cnt++;
                }
                if (bms_poll_div < 5) {
                    bms_poll_div++;
                } else {
                    bms_poll_div = 0;
                    bms_rx_idx = 0;
                    ring_reset(1, 60);
                    if (bms_full_poll == BMS_POLL_SHORT) {
                        bms_poll_start = 17;
                        bms_poll_count = 9;
                    } else if (bms_full_poll == BMS_POLL_FULL) {
                        bms_poll_start = 0;
                        bms_poll_count = 26;
                    } else if (bms_full_poll == BMS_POLL_SPLIT) {
                        if (bms_poll_round < 10) {
                            bms_poll_round++;
                            bms_poll_start = 17;
                            bms_poll_count = 15;
                        } else {
                            bms_poll_round = 0;
                            bms_poll_start = 1;
                            bms_poll_count = 15;
                        }
                    }
                    for (i = 0; i < 100; i++) {
                        bms_tx_buf[i] = 0;
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        if (bms_cal_on == 1) {
                            bms_cal_on_div++;
                            if (bms_cal_on_div >= 21) {
                                bms_cal_on_div = 0;
                            }
                        } else {
                            bms_cal_on_div = 0;
                        }
                        if (bms_cal_off == 1) {
                            bms_cal_off_cnt++;
                            if (bms_cal_off_cnt >= 11) {
                                bms_cal_off = 0;
                                bms_cal_off_cnt = 0;
                            }
                        } else {
                            bms_cal_off_cnt = 0;
                        }
                        rs485_dir_set(1);
                        if (bms_cal_on_div == 20) {
                            bms_tx_len = 8;
                            bms_tx_buf[0] = BMS_ADDR;
                            bms_tx_buf[1] = MB_WRITE_ONE;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = BMS_HR_CAL;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 1;
                        } else if (bms_cal_off_cnt == 2 || bms_cal_off_cnt == 4 || bms_cal_off_cnt == 6 || bms_cal_off_cnt == 8 || bms_cal_off_cnt == 10) {
                            bms_tx_len = 8;
                            bms_tx_buf[0] = BMS_ADDR;
                            bms_tx_buf[1] = MB_WRITE_ONE;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = BMS_HR_CAL;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 0;
                        } else if (hr201_request == 1) {
                            bms_tx_buf[0] = BMS_ADDR;
                            bms_tx_buf[1] = MB_WRITE_ONE;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = BMS_HR_201;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 1;
                        } else {
                            if (batt_cal_request == 1 && last_cal_request == 0) {
                                bms_cal_on = 1;
                                bms_cal_off = 0;
                            }
                            if ((batt_cal_request == 0 && last_cal_request == 1) || bms_cal_off_sent == 0) {
                                bms_cal_off_sent = 1;
                                bms_cal_off = 1;
                                bms_cal_on = 0;
                            }
                            if (bms_update_pending != 0 && bms_hr2_div++ >= 10) {
                                    bms_hr2_div = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = BMS_ADDR;
                                    bms_tx_buf[1] = MB_WRITE_ONE;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = BMS_HR_UPDATE;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = bms_update_pending;
                            } else if (hr200_request != 0 && bms_hr3_div++ > 20) {
                                    bms_hr3_div = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = BMS_ADDR;
                                    bms_tx_buf[1] = MB_WRITE_ONE;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = BMS_HR_200;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = hr200_request;
                            } else if (bms_relay.request == 1) {
                                bms_tx_len = 8;
                                bms_tx_buf[0] = bms_relay.dev;
                                bms_tx_buf[1] = bms_relay.func;
                                bms_tx_buf[2] = bms_relay.start_h;
                                bms_tx_buf[3] = bms_relay.start_l;
                                bms_tx_buf[4] = bms_relay.count_h;
                                bms_tx_buf[5] = bms_relay.count_l;
                                bms_relay.request = 0;
                                bms_fc4_count = (bms_relay.count_h << 8) + bms_relay.count_l;
                                if (bms_fc4_count >= 26) {
                                    bms_fc4_count = 26;
                                }
                                bms_relay_trace |= 16;
                            } else if (bms_write_next == 0) {
                                if (((unsigned int)bms_status & 768) >> 8 == 2 && bms_full_poll == BMS_POLL_SPLIT && bms_poll_round < 8) {
                                    bms_write_next = 1;
                                }
                                bms_tx_len = 8;
                                bms_tx_buf[0] = BMS_ADDR;
                                bms_tx_buf[1] = MB_READ_HOLDING;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = bms_poll_start;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = bms_poll_count;
                            } else if (bms_full_poll == BMS_POLL_SPLIT) {
                                bms_write_next = 0;
                                if (bms_mode_last != (long)batt_mode) {
                                    bms_mode_cnt = 0;
                                }
                                if (bms_mode_cnt < 6) {
                                    bms_mode_cnt++;
                                }
                                bms_tx_len = 11;
                                bms_tx_buf[0] = BMS_ADDR;
                                bms_tx_buf[1] = MB_WRITE_MANY;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = BMS_HR_MODE;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                                bms_tx_buf[6] = 2;
                                if (batt_mode == BATT_DISCHARGE && bms_mode_cnt >= 6) {
                                    bms_tx_buf[7] = BMS_MODE_DISCHARGE;
                                } else if (batt_mode != BATT_IDLE && batt_mode <= BATT_FLOAT && bms_mode_cnt >= 6) {
                                    bms_tx_buf[7] = BMS_MODE_CHARGE;
                                } else {
                                    bms_tx_buf[7] = BMS_MODE_IDLE;
                                }
                                bms_tx_buf[8] = 0;
                                bms_mode_last = batt_mode;
                            }
                            last_cal_request = batt_cal_request;
                        }
                        bms_crc = crc16(bms_tx_buf, bms_tx_len - 2);
                        bms_tx_buf[bms_tx_len - 2] = bms_crc & 255;
                        bms_tx_buf[bms_tx_len - 1] = bms_crc >> 8;
                        bms_tx_idx = 0;
                        bms_tx_state = BMS_TX_SENDING;
                        ScibRegs.SCICTL2.bit.TXINTENA = 1;
                        ScibRegs.SCITXBUF = bms_tx_buf[bms_tx_idx];
                        bms_tx_idx++;
                    }
                }
            } else if (battery_type == BATT_TYPE_LEAD) {
                bms_good_cnt = 0;
                hr201_request = 0;
                while ((empty = ring_read(1, &c)) == 0) {
                    switch (bms_rx_idx) {
                    case 0:
                    if (c == 1 || c < 16) {
                        bms_rx_buf[bms_rx_idx] = c;
                        if (bms_rx_idx < 200) {
                            bms_rx_idx++;
                        } else {
                            bms_rx_idx = 0;
                        }
                    } else {
                        bms_rx_idx = 0;
                    }
                    break;
                    case 1:
                    if (c == MB_READ_HOLDING || c == MB_READ_INPUT) {
                        bms_rx_buf[bms_rx_idx] = c;
                        if (bms_rx_idx < 200) {
                            bms_rx_idx++;
                        } else {
                            bms_rx_idx = 0;
                        }
                    } else {
                        bms_rx_idx = 0;
                    }
                    break;
                    default:
                    if (bms_rx_buf[1] == MB_READ_HOLDING || bms_rx_buf[1] == MB_READ_INPUT) {
                        bms_lost_cnt = 0;
                        if (bms_rx_buf[1] == MB_READ_HOLDING) {
                            bms_rx_expect = 57;
                        } else if (bms_rx_buf[1] == MB_READ_INPUT) {
                            bms_rx_expect = (bms_fc4_count << 1) + 6;
                            bms_fc4_words = bms_fc4_count;
                        }
                        if (bms_rx_idx < bms_rx_expect) {
                            bms_rx_buf[bms_rx_idx] = c;
                            bms_rx_idx++;
                        } else {
                            bms_rx_idx = 0;
                        }
                        if (bms_rx_expect >= 100) {
                            bms_rx_expect = 0;
                        }
                        if (bms_rx_idx == (unsigned long)bms_rx_expect) {
                            bms_crc = crc16(bms_rx_buf, bms_rx_expect - 2);
                            if (bms_crc >> 8 == (unsigned long)bms_rx_buf[bms_rx_expect - 1] && (bms_crc & 255) == (unsigned long)bms_rx_buf[bms_rx_expect - 2]) {
                                if (bms_good_run++ > 5) {
                                    bms_good_run = 5;
                                    bms_present = 1;
                                }
                                bms_rx_idx = 0;
                                bms_lost_cnt = 0;
                            } else {
                                bms_good_run = 0;
                                bms_rx_idx = 0;
                            }
                        }
                    } else {
                        bms_good_run = 0;
                        bms_rx_idx = 0;
                        ring_reset(1, 60);
                    }
                    break;
                    }
                }
                if (bms_lost_cnt >= BMS_LOST_PASSES) {
                    bms_lost_cnt = 0;
                    ring_reset(1, 60);
                    if (soc_force_adjust == 0) {
                        bms_present = 0;
                    }
                    bms_good_run = 0;
                } else {
                    bms_lost_cnt++;
                }
                if (bms_poll_div < 5) {
                    bms_poll_div++;
                } else {
                    bms_poll_div = 0;
                    bms_rx_idx = 0;
                    ring_reset(1, 60);
                    for (i = 0; i < 100; i++) {
                        bms_tx_buf[i] = 0;
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        rs485_dir_set(1);
                        bms_tx_len = 8;
                        bms_tx_buf[0] = BMS_ADDR;
                        bms_tx_buf[1] = MB_READ_HOLDING;
                        bms_tx_buf[2] = 0;
                        bms_tx_buf[3] = 0;
                        bms_tx_buf[4] = 0;
                        bms_tx_buf[5] = 26;
                        bms_crc = crc16(bms_tx_buf, bms_tx_len - 2);
                        bms_tx_buf[bms_tx_len - 2] = bms_crc & 255;
                        bms_tx_buf[bms_tx_len - 1] = bms_crc >> 8;
                        bms_tx_idx = 0;
                        bms_tx_state = BMS_TX_SENDING;
                        ScibRegs.SCICTL2.bit.TXINTENA = 1;
                        ScibRegs.SCITXBUF = bms_tx_buf[bms_tx_idx];
                        bms_tx_idx++;
                    }
                }
            }
        }
        os_tcb[6].count = 0;
        os_tcb[6].period = 40;
    }
}
