// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int var_D759 = 0;
unsigned int var_D75F = 0;
unsigned int var_D760 = 0;
unsigned int var_D75B = 0;
unsigned int var_D75A = 0;
unsigned int bms_tx_len = 0;
unsigned int var_D75C = 0;
unsigned int var_D75E = 0;
unsigned int bms_tx_pos = 0;
unsigned int var_D748 = 0;
unsigned int var_D74B = 0;
unsigned int bms_tx_state = 0;
unsigned int var_D747 = 0;
unsigned int var_D754 = 0;
unsigned int var_D749 = 0;
unsigned int var_D74A = 0;
unsigned int bms_relay_idle = 0;
unsigned int var_D742 = 1;
unsigned int var_D744 = 0;
unsigned int var_D745 = 0;
union bits16_u var_D743 = {0};
unsigned int bms_relay_active = 0;
unsigned int var_D757 = 0;
unsigned int var_D752 = 0;
union bits16_u var_D753;
unsigned int var_D758 = 0;
unsigned int var_D755 = 0;
unsigned int var_D74E = 0;
unsigned int var_D751 = 0;
unsigned int var_D74C = 0;
unsigned int var_D74D = 0;
unsigned int var_D756 = 0;
unsigned int var_D74F = 0;
unsigned int var_D750 = 0;
unsigned int var_D780[100] = {0};
unsigned int bms_tx_buf[128] = {0};
/* ebss-end */

/* 3F05F8 */
void bms_parse_hr(void * a3, unsigned int a2, unsigned int a1)
{
    unsigned int loc1;
    unsigned int loc0;
    loc1 = 0;
    loc0 = 0;
    if (dsp_settings.bms_full_poll == 0) {
        loc1 = 0;
    } else if (dsp_settings.bms_full_poll == 1) {
        loc1 = 34;
        dsp_settings.bms_hr0 = (var_D780[3] << 8) + var_D780[4];
        for (loc0 = 0; loc0 < 10; loc0++) {
            var_D910[loc0] = var_D780[loc0 + 13];
        }
        dsp_settings.bms_capacity = (var_D780[25] << 8) + var_D780[26];
        if (dsp_settings.bms_capacity > 10000) {
            dsp_settings.bms_capacity = 10000;
        }
        dsp_settings.bms_fw_version = (var_D780[29] << 8) + var_D780[30];
        dsp_settings.bms_hr14 = (var_D780[31] << 8) + var_D780[32];
        var_D753.all = (var_D780[33] << 8) + var_D780[34];
        var_C010 = var_D753.all;
    }
    if (var_D75C < 50) {
        var_D75C++;
        fault_words.fault_batt.bit.b9 = 0;
        if (var_D749 != 0) {
            os_post(0, 4);
        }
    }
    var_D75E = (var_D780[loc1 + 3] << 8) + var_D780[loc1 + 4];
    var_D760 = (var_D780[loc1 + 5] << 8) + var_D780[loc1 + 6];
    bms.hr19_status.all = (var_D780[loc1 + 7] << 8) + var_D780[loc1 + 8];
    var_D75F = (var_D780[loc1 + 9] << 8) + var_D780[loc1 + 10];
    var_D748 = var_D75F;
    var_D75F &= 243;
    if (var_D748 & 0x4) {
        bms.alarm_flags.bit.b1 = 1;
    } else {
        bms.alarm_flags.bit.b1 = 0;
    }
    if (var_D748 & 0x8) {
        bms.alarm_flags.bit.b2 = 1;
    } else {
        bms.alarm_flags.bit.b2 = 0;
    }
    dsp_settings.bms_soc_raw = var_D780[loc1 + 12];
    bms.soc = dsp_settings.bms_soc_raw;
    if (var_D747 != 0) {
        if (dsp_settings.discharge_min_soc + 1 > bms.soc) {
            bms.soc = dsp_settings.discharge_min_soc + 1;
        } else if (bms.soc > 99) {
            bms.soc = 99;
        }
    }
    bms.pack_voltage = (unsigned int)((float)(int)((var_D780[loc1 + 13] << 8) + var_D780[loc1 + 14]) * 0.1f);
    bms.pack_current = (var_D780[loc1 + 15] << 8) + var_D780[loc1 + 16];
    bms.pack_temp_x10 = ((var_D780[loc1 + 17] << 8) + var_D780[loc1 + 18]) * 10;
    if (dsp_settings.bms_fw_version > 3010) {
        bms.bms_charge_limit = (var_D780[loc1 + 21] << 8) + var_D780[loc1 + 22];
        bms.bms_discharge_limit = (var_D780[loc1 + 23] << 8) + var_D780[loc1 + 24];
    } else {
        bms.bms_discharge_limit = (var_D780[loc1 + 19] << 8) + var_D780[loc1 + 20];
        bms.bms_charge_limit = bms.bms_discharge_limit;
    }
    if (var_D747 != 0) {
        if (bms.bms_charge_limit < 800) {
            bms.bms_charge_limit = 800;
        }
        if (bms.bms_discharge_limit < 800) {
            bms.bms_discharge_limit = 800;
        }
    }
}

/* 3F0728 */
void bms_fc4_reply(void)
{
    unsigned int loc1;
    loc1 = 0;
    if (var_D45F == 0) {
        var_D45F = 1;
        for (loc1 = 0; loc1 < 100; loc1++) {
            var_D382[loc1] = var_D780[loc1];
        }
    }
}

/* 3F0744 */
void task6_bms_link(void)
{
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    while (fault_words.fault_stop2.bit.b2 == 1) {
        os_wait(0);
    }
    for (;;) {
        loc3 = os_wait(0);
        if (bms_relay_active == 0) {
            while (ring_read(1, &loc2) == 0) {
                switch (var_D759) {
                case 0:
                    if (loc2 == 1 || loc2 < 16) {
                        var_D780[var_D759] = loc2;
                        if (var_D759 < 100) {
                            var_D759++;
                        } else {
                            var_D759 = 0;
                        }
                    } else {
                        var_D759 = 0;
                    }
                    break;
                case 1:
                    if (loc2 == 3 || loc2 == 4) {
                        var_D780[var_D759] = loc2;
                        if (var_D759 < 100) {
                            var_D759++;
                        } else {
                            var_D759 = 0;
                        }
                    } else {
                        var_D759 = 0;
                    }
                    break;
                default:
                    if (var_D780[1] == 3 || var_D780[1] == 4) {
                        if (var_D780[1] == 3) {
                            var_D75B = (var_D757 << 1) + 5;
                        } else if (var_D780[1] == 4) {
                            var_D75B = (var_D75A << 1) + 6;
                        }
                        if (var_D759 < var_D75B) {
                            var_D780[var_D759] = loc2;
                            var_D759++;
                        } else {
                            var_D759 = 0;
                        }
                        if (var_D75B >= 100) {
                            var_D75B = 0;
                        }
                        if (var_D759 == (unsigned long)var_D75B) {
                            var_D754 = CRC16(&var_D780, var_D75B - 2);
                            if (var_D754 >> 8 == (unsigned long)var_D780[var_D75B - 1] && (var_D754 & 255) == (unsigned long)var_D780[var_D75B - 2]) {
                                bms_tx_state = 0;
                                var_D742 = 1;
                                if (var_D780[1] == 4) {
                                    bms_fc4_reply();
                                    var_D759 = 0;
                                } else {
                                    bms_parse_hr(&var_D780, var_D75B, 1);
                                    var_D759 = 0;
                                }
                                var_D755 = 0;
                            } else {
                                var_D759 = 0;
                            }
                        }
                    } else {
                        var_D759 = 0;
                        ring_reset(1, 60);
                    }
                    break;
                }
            }
            if (loc3 & 0x1) {
                if (bms_relay_active == 0) {
                    var_D755++;
                    if (var_D755 >= 750) {
                        var_D755 = 0;
                        ring_reset(1, 60);
                        bms_lost();
                    }
                    if (var_D756 < 5) {
                        var_D756++;
                    } else {
                        var_D756 = 0;
                        var_D759 = 0;
                        ring_reset(1, 60);
                        if (dsp_settings.bms_full_poll == 0) {
                            var_D758 = 17;
                            var_D757 = 9;
                        } else if (dsp_settings.bms_full_poll == 1) {
                            var_D758 = 0;
                            var_D757 = 28;
                        }
                        for (loc1 = 0; loc1 < 100; loc1++) {
                            bms_tx_buf[loc1] = 0;
                        }
                        if (ScibRegs.SCIHBAUD != 2) {
                            if (var_D74B == 1) {
                                var_D74C++;
                                if (var_D74C >= 21) {
                                    var_D74C = 0;
                                }
                            } else {
                                var_D74C = 0;
                            }
                            if (var_D74D == 1) {
                                var_D74F++;
                                if (var_D74F >= 11) {
                                    var_D74D = 0;
                                    var_D74F = 0;
                                }
                            } else {
                                var_D74F = 0;
                            }
                            GpioDataRegs.GPBSET.bit.GPIO57 = 1;
                            if (var_D74C == 20) {
                                bms_tx_len = 8;
                                bms_tx_buf[0] = 1;
                                bms_tx_buf[1] = 6;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = 1;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                            } else if (var_D74F == 2 || var_D74F == 4 || var_D74F == 6 || var_D74F == 8 || var_D74F == 10) {
                                bms_tx_len = 8;
                                bms_tx_buf[0] = 1;
                                bms_tx_buf[1] = 6;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = 1;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 0;
                            } else if (var_D751 == 1) {
                                bms_tx_buf[0] = 1;
                                bms_tx_buf[1] = 6;
                                bms_tx_buf[2] = 0;
                                bms_tx_buf[3] = 4;
                                bms_tx_buf[4] = 0;
                                bms_tx_buf[5] = 1;
                            } else {
                                if (var_D749 == 1 && var_D752 == 0) {
                                    var_D74B = 1;
                                    var_D74D = 0;
                                }
                                if (var_D749 == 0 && var_D752 == 1) {
                                    var_D74D = 1;
                                    var_D74B = 0;
                                    fault_words.fault_batt.bit.b3 = 1;
                                    os_post(0, 4);
                                }
                                var_D752 = var_D749;
                                if (var_D744 != 0 && var_D74E++ >= 10) {
                                    var_D74E = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = 1;
                                    bms_tx_buf[1] = 6;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = 2;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = var_D744;
                                } else if (var_D745 != 0 && var_D750++ > 20) {
                                    var_D750 = 0;
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = 1;
                                    bms_tx_buf[1] = 6;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = 3;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = var_D745;
                                } else if (bms_request.pending == 1) {
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = var_D44A;
                                    bms_tx_buf[1] = var_D44B;
                                    bms_tx_buf[2] = var_D44C;
                                    bms_tx_buf[3] = var_D44D;
                                    bms_tx_buf[4] = bms_request.x00;
                                    bms_tx_buf[5] = bms_request.x01;
                                    bms_request.pending = 0;
                                    var_D75A = (bms_request.x00 << 8) + bms_request.x01;
                                    if (var_D75A >= 26) {
                                    var_D75A = 26;
                                    }
                                } else {
                                    bms_tx_len = 8;
                                    bms_tx_buf[0] = 1;
                                    bms_tx_buf[1] = 3;
                                    bms_tx_buf[2] = 0;
                                    bms_tx_buf[3] = var_D758;
                                    bms_tx_buf[4] = 0;
                                    bms_tx_buf[5] = var_D757;
                                }
                            }
                            var_D754 = CRC16(bms_tx_buf, bms_tx_len - 2);
                            bms_tx_buf[bms_tx_len - 2] = var_D754 & 255;
                            bms_tx_buf[bms_tx_len - 1] = var_D754 >> 8;
                            bms_tx_pos = 0;
                            sci_tx(1);
                        }
                    }
                }
                batt_warning_update();
                if (bms_tx_state == 1) {
                    bms_tx_state = 2;
                    GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
                } else if (bms_tx_state == 2) {
                    bms_tx_state = 0;
                }
            }
        }
    }
}

/* 3F0973 */
void bms_lost(void)
{
    var_D75E = 0;
    var_D760 = 0;
    var_D75F = 0;
    var_D748 = 0;
    bms.pack_voltage = 0;
    bms.pack_current = 0;
    bms.pack_temp_x10 = 0;
    bms.bms_discharge_limit = 0;
    bms.bms_charge_limit = 0;
    var_D742 = 0;
    var_D75C = 0;
    dsp_settings.bms_soc_raw = 0;
    bms.soc = 0;
    if (dsp_settings.battery_type != 0) {
        fault_words.fault_batt.bit.b9 = 1;
    } else {
        fault_words.fault_batt.bit.b9 = 0;
    }
}

/* 3F0998 */
void batt_warning_update(void)
{
    if (fault_words.fault_batt.bit.b6 == 1) {
        var_D743.bit.b1 = 1;
    } else {
        var_D743.bit.b1 = 0;
    }
    if (fault_words.fault_batt.bit.b2 == 1) {
        var_D743.bit.b2 = 1;
    } else {
        var_D743.bit.b2 = 0;
    }
    if (fault_words.fault_batt.bit.b5 == 1) {
        var_D743.bit.b3 = 1;
    } else {
        var_D743.bit.b3 = 0;
    }
    if (fault_words.fault_batt.bit.b9 == 1) {
        var_D743.bit.b5 = 1;
    } else {
        var_D743.bit.b5 = 0;
    }
    if (fault_words.fault_stop1.bit.b6 == 1) {
        var_D743.bit.b7 = 1;
    } else {
        var_D743.bit.b7 = 0;
    }
}
