// cflags: -Ooff
/* bms_link.c: task6: Modbus master to the BMS on SCI-B, 9600 baud, address 1. The registers read depend on
   bms_full_poll (HR109); it also writes HR1 to HR4 and relays the ARM's own requests. */
#include "globals.h"

// ebss-begin
unsigned int bms_lost_cnt = 0;
unsigned int bms_crc = 0;
unsigned int bms_fc4_count = 0;
unsigned int var_AF73 = 0;
unsigned int var_AF74;
int bms_poll_count = 0;
unsigned int var_AF7A = 0;
unsigned int var_AF7B = 0;
unsigned int var_AF78 = 0;
unsigned int var_AF6E = 0;
unsigned int var_AF6C = 0;
unsigned int var_AF6D = 0;
unsigned int bms_poll_start = 0;
unsigned int var_AF6B = 0;
unsigned int var_AF79 = 0;
unsigned int var_AF71 = 0;
unsigned int var_AF72 = 0;
unsigned int var_AF6F = 0;
unsigned int var_AF70 = 0;
// ebss-end

/* reads the BMS holding registers out of the reply */
void bms_parse_hr(unsigned int len, unsigned int dev, unsigned int *buf)
{
    unsigned int off;
    unsigned int i;
    off = 0;
    i = 0;
    if (bms_full_poll == 0) {
        off = 0;
    } else if (bms_full_poll == 1) {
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
    } else if (bms_full_poll == 2) {
        off = 0;
        if (bms_poll_start == 1) {
            bms_hr0 = (bms_rx_buf[3] << 8) + bms_rx_buf[4];
            bms_hr1 = (bms_rx_buf[5] << 8) + bms_rx_buf[6];
            bms_hr2 = (bms_rx_buf[7] << 8) + bms_rx_buf[8];
            bms_hr3 = (bms_rx_buf[9] << 8) + bms_rx_buf[10];
            i = 0;
            while (i < 8) {
                bms_serial[i] = bms_rx_buf[i + 19];
                i++;
            }
            bms_hr12 = (bms_rx_buf[27] << 8) + bms_rx_buf[28];
            bms_hr13 = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
            return;
        }
        bms_capacity = ((bms_rx_buf[23] << 8) + bms_rx_buf[24]) / 100;
        if (bms_capacity > 600) {
            bms_capacity = 600;
        }
        var_A719 = (bms_rx_buf[25] << 8) + bms_rx_buf[26];
        var_A718 = (bms_rx_buf[27] << 8) + bms_rx_buf[28];
        var_A717 = (bms_rx_buf[29] << 8) + bms_rx_buf[30];
        var_A716 = (bms_rx_buf[31] << 8) + bms_rx_buf[32];
    }
    if (bms_good_cnt < 5) {
        bms_good_cnt++;
    }
    bms_hr17 = (bms_rx_buf[off + 3] << 8) + bms_rx_buf[off + 4];
    bms_hr18 = (bms_rx_buf[off + 5] << 8) + bms_rx_buf[off + 6];
    bms_status = (bms_rx_buf[off + 7] << 8) + bms_rx_buf[off + 8];
    bms_alarm_masked = (bms_rx_buf[off + 9] << 8) + bms_rx_buf[off + 10];
    bms_alarm = bms_alarm_masked;
    bms_alarm_masked &= 243;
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

/* keeps the reply for telemetry page 5 */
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

/* every 40 ticks: BMS requests and replies */
void task6(void)
{
    unsigned int events;
    unsigned int empty;
    unsigned int c;
    unsigned int i;
    while (arm_pages_seen != 127) {
        os_wait(0);
    }
    for (;;) {
        events = os_wait(0);
        if (bms_update_active != 1 && batt_ok == 1) {
            if (battery_type == 1) {
                var_AF70 = 0;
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
                    if (c == 3 || c == 4) {
                        if (c == 4) {
                            var_A71F++;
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
                    if (bms_rx_buf[1] == 3 || bms_rx_buf[1] == 4) {
                        bms_lost_cnt = 0;
                        if (bms_rx_buf[1] == 3) {
                            bms_rx_expect = (bms_poll_count << 1) + 5;
                        } else if (bms_rx_buf[1] == 4) {
                            var_A884 |= 1;
                            bms_rx_expect = (bms_fc4_count << 1) + 6;
                            var_A725 = bms_fc4_count;
                        }
                        if (bms_rx_idx < bms_rx_expect) {
                            bms_rx_buf[bms_rx_idx] = c;
                            bms_rx_idx++;
                            var_A884 |= 2;
                        } else {
                            bms_rx_idx = 0;
                        }
                        if (bms_rx_expect >= 100) {
                            bms_rx_expect = 0;
                        }
                        if (bms_rx_idx == (unsigned long)bms_rx_expect) {
                            bms_lost_cnt = 0;
                            bms_crc = crc16(bms_rx_buf, bms_rx_expect - 2);
                            if (bms_rx_buf[1] == 4) {
                                var_A722 = bms_crc;
                            }
                            if (bms_crc >> 8 == (unsigned long)bms_rx_buf[bms_rx_expect - 1] && (bms_crc & 255) == (unsigned long)bms_rx_buf[bms_rx_expect - 2]) {
                                bms_present = 1;
                                var_A724++;
                                if (bms_rx_buf[1] == 4) {
                                    bms_relay_reply();
                                    bms_rx_idx = 0;
                                    var_A884 |= 4;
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
                if (bms_lost_cnt >= 1500) {
                    bms_lost_cnt = 0;
                    ring_reset(1, 60);
                    if (soc_force_adjust == 0) {
                        bms_present = 0;
                    }
                } else {
                    bms_lost_cnt++;
                }
                if (var_AF7A < 5) {
                    var_AF7A++;
                } else {
                    var_AF7A = 0;
                    bms_rx_idx = 0;
                    ring_reset(1, 60);
                    if (bms_full_poll == 0) {
                        bms_poll_start = 17;
                        bms_poll_count = 9;
                    } else if (bms_full_poll == 1) {
                        bms_poll_start = 0;
                        bms_poll_count = 26;
                    } else if (bms_full_poll == 2) {
                        if (var_AF78 < 10) {
                            var_AF78++;
                            bms_poll_start = 17;
                            bms_poll_count = 15;
                        } else {
                            var_AF78 = 0;
                            bms_poll_start = 1;
                            bms_poll_count = 15;
                        }
                    }
                    for (i = 0; i < 100; i++) {
                        bms_tx_buf[i] = 0;
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        if (var_AF6E == 1) {
                            var_AF6D++;
                            if (var_AF6D >= 21) {
                                var_AF6D = 0;
                            }
                        } else {
                            var_AF6D = 0;
                        }
                        if (var_AF6B == 1) {
                            var_AF6C++;
                            if (var_AF6C >= 11) {
                                var_AF6B = 0;
                                var_AF6C = 0;
                            }
                        } else {
                            var_AF6C = 0;
                        }
                        rs485_dir_set(1);
                        if (var_AF6D == 20) {
                            bms_tx_len = 8;
                            bms_tx_buf[0] = 1;
                            bms_tx_buf[1] = 6;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = 1;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 1;
                        } else if (var_AF6C == 2 || var_AF6C == 4 || var_AF6C == 6 || var_AF6C == 8 || var_AF6C == 10) {
                            bms_tx_len = 8;
                            bms_tx_buf[0] = 1;
                            bms_tx_buf[1] = 6;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = 1;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 0;
                        } else if (hr201_request == 1) {
                            bms_tx_buf[0] = 1;
                            bms_tx_buf[1] = 6;
                            bms_tx_buf[2] = 0;
                            bms_tx_buf[3] = 4;
                            bms_tx_buf[4] = 0;
                            bms_tx_buf[5] = 1;
                        } else {
                            if (batt_cal_request == 1 && last_cal_request == 0) {
                                var_AF6E = 1;
                                var_AF6B = 0;
                            }
                            if ((batt_cal_request == 0 && last_cal_request == 1) || var_AF71 == 0) {
                                var_AF71 = 1;
                                var_AF6B = 1;
                                var_AF6E = 0;
                            }
                            if (bms_update_pending != 0 && var_AF72++ >= 10) {
                                    var_AF72 = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = 1;
                                    bms_tx_buf[1] = 6;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = 2;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = bms_update_pending;
                            } else if (hr200_request != 0 && var_AF6F++ > 20) {
                                    var_AF6F = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = 1;
                                    bms_tx_buf[1] = 6;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = 3;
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
                                var_A884 |= 16;
                            } else if (var_AF7B == 0) {
                                if (((unsigned int)bms_status & 768) >> 8 == 2 && bms_full_poll == 2 && var_AF78 < 8) {
                                    var_AF7B = 1;
                                }
                                bms_tx_len = 8;
                                bms_tx_buf[0] = 1;
                                bms_tx_buf[1] = 3;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = bms_poll_start;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = bms_poll_count;
                            } else if (bms_full_poll == 2) {
                                var_AF7B = 0;
                                if (var_AF73 != (long)batt_mode) {
                                    var_AF79 = 0;
                                }
                                if (var_AF79 < 6) {
                                    var_AF79++;
                                }
                                bms_tx_len = 11;
                                bms_tx_buf[0] = 1;
                                bms_tx_buf[1] = 16;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = 19;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                                bms_tx_buf[6] = 2;
                                if (batt_mode == 5 && var_AF79 >= 6) {
                                    bms_tx_buf[7] = 12;
                                } else if (batt_mode != 0 && batt_mode <= 4 && var_AF79 >= 6) {
                                    bms_tx_buf[7] = 8;
                                } else {
                                    bms_tx_buf[7] = 4;
                                }
                                bms_tx_buf[8] = 0;
                                var_AF73 = batt_mode;
                            }
                            last_cal_request = batt_cal_request;
                        }
                        bms_crc = crc16(bms_tx_buf, bms_tx_len - 2);
                        bms_tx_buf[bms_tx_len - 2] = bms_crc & 255;
                        bms_tx_buf[bms_tx_len - 1] = bms_crc >> 8;
                        bms_tx_idx = 0;
                        bms_tx_state = 1;
                        ScibRegs.SCICTL2.bit.TXINTENA = 1;
                        ScibRegs.SCITXBUF = bms_tx_buf[bms_tx_idx];
                        bms_tx_idx++;
                    }
                }
            } else if (battery_type == 0) {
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
                    if (c == 3 || c == 4) {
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
                    if (bms_rx_buf[1] == 3 || bms_rx_buf[1] == 4) {
                        bms_lost_cnt = 0;
                        if (bms_rx_buf[1] == 3) {
                            bms_rx_expect = 57;
                        } else if (bms_rx_buf[1] == 4) {
                            bms_rx_expect = (bms_fc4_count << 1) + 6;
                            var_A725 = bms_fc4_count;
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
                                if (var_AF70++ > 5) {
                                    var_AF70 = 5;
                                    bms_present = 1;
                                }
                                bms_rx_idx = 0;
                                bms_lost_cnt = 0;
                            } else {
                                var_AF70 = 0;
                                bms_rx_idx = 0;
                            }
                        }
                    } else {
                        var_AF70 = 0;
                        bms_rx_idx = 0;
                        ring_reset(1, 60);
                    }
                    break;
                    }
                }
                if (bms_lost_cnt >= 1500) {
                    bms_lost_cnt = 0;
                    ring_reset(1, 60);
                    if (soc_force_adjust == 0) {
                        bms_present = 0;
                    }
                    var_AF70 = 0;
                } else {
                    bms_lost_cnt++;
                }
                if (var_AF7A < 5) {
                    var_AF7A++;
                } else {
                    var_AF7A = 0;
                    bms_rx_idx = 0;
                    ring_reset(1, 60);
                    for (i = 0; i < 100; i++) {
                        bms_tx_buf[i] = 0;
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        rs485_dir_set(1);
                        bms_tx_len = 8;
                        bms_tx_buf[0] = 1;
                        bms_tx_buf[1] = 3;
                        bms_tx_buf[2] = 0;
                        bms_tx_buf[3] = 0;
                        bms_tx_buf[4] = 0;
                        bms_tx_buf[5] = 26;
                        bms_crc = crc16(bms_tx_buf, bms_tx_len - 2);
                        bms_tx_buf[bms_tx_len - 2] = bms_crc & 255;
                        bms_tx_buf[bms_tx_len - 1] = bms_crc >> 8;
                        bms_tx_idx = 0;
                        bms_tx_state = 1;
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
