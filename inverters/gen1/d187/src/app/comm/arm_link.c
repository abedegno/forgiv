// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int var_D900 = 0;
unsigned int var_D909 = 0;
unsigned int var_D90C = 0;
unsigned int var_D907 = 0;
unsigned int var_D908 = 0;
unsigned int var_D90D = 49152;
unsigned int var_D90A = 0;
unsigned int var_D903 = 0;
unsigned int var_D906 = 0;
unsigned int var_D901 = 0;
unsigned int var_D902 = 0;
unsigned int var_D90B = 0;
unsigned int var_D904 = 0;
unsigned int var_D905;
union bits32_u var_D90E = {0};
unsigned int var_D910[10] = {0};
unsigned int var_D940[45];
/* ebss-end */

/* 3EA0B5 */
void task5_arm_link(void)
{
    unsigned int loc7;
    unsigned int loc6;
    unsigned int loc5;
    unsigned int loc4;
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc5 = 0;
    loc4 = 0;
    loc2 = 0;
    var_D905 = 0;
    for (;;) {
        loc7 = os_wait(0);
        if (bms_relay_active == 0) {
            if (loc7 & 0x100) {
                while (ring_read(0, &loc3) == 0) {
                    if (arm_rx_len == 0) {
                        if (loc3 == 67) {
                            var_CC40[0] = loc3;
                            arm_rx_len++;
                        }
                    } else if (arm_rx_len < 45) {
                        var_CC40[arm_rx_len] = loc3;
                        arm_rx_len++;
                    }
                }
                loc0 = (var_CC40[43] << 8) + var_CC40[44];
                if (loc0 == (unsigned long)CRC16(var_CC40, 43)) {
                    arm_frame_parse();
                    var_D904 = 0;
                    var_D901++;
                    if (var_D901 >= 40) {
                        var_D901 = 40;
                        fault_words.fault_stop2.bit.b2 = 0;
                    }
                } else {
                    var_D903++;
                    if (var_D903 > 5) {
                        ring_reset(0, 150);
                        var_D903 = 0;
                    }
                    var_D904++;
                    if (var_D904 >= 300) {
                        var_D901 = 0;
                        var_D904 = 0;
                        if (bms_relay_active == 0) {
                            fault_words.fault_stop2.bit.b2 = 1;
                        } else {
                            fault_words.fault_stop2.bit.b2 = 0;
                        }
                    }
                }
                var_D902 = 0;
                arm_rx_len = 0;
            } else {
                var_D902++;
                if (var_D902 > 5) {
                    var_D902 = 0;
                    ring_reset(0, 150);
                    arm_rx_len = 0;
                }
                var_D904++;
                if (var_D904 >= 300) {
                    var_D901 = 0;
                    var_D904 = 0;
                    if (bms_relay_active == 0) {
                        fault_words.fault_stop2.bit.b2 = 1;
                    } else {
                        fault_words.fault_stop2.bit.b2 = 0;
                    }
                }
            }
            if (loc7 & 0x1) {
                var_D90B++;
                if (var_D90B > 3) {
                    var_D90B = 0;
                    if (var_D905 == 0 && SciaRegs.SCIHBAUD != 2 && sci_tx_done == 1) {
                        if (var_D900 == 1) {
                            var_D905 = 1;
                            continue;
                        } else {
                            for (loc6 = 0; loc6 < 45; loc6++) {
                                var_D940[loc6] = 0;
                            }
                            loc5 = 0;
                            var_D940[loc5++] = 68;
                            var_D940[loc5++] = arm_run_mode();
                            var_D940[loc5++] = arm_charge_status();
                            var_D940[loc5++] = (unsigned int)(var_D90E.all >> 24) & 255;
                            var_D940[loc5++] = (var_D90E.all & 0xff0000) >> 16;
                            var_D940[loc5++] = (unsigned int)(var_D90E.all >> 8) & 255;
                            var_D940[loc5++] = var_D90E.all & 255;
                            var_D940[loc5++] = var_D748 & 255;
                            var_D940[loc5++] = var_D743.all & 255;
                            var_D940[loc5++] = var_D601.bit.b3;
                            loc4 = *(unsigned int *)var_D90D;
                            var_D940[loc5++] = loc4 >> 8;
                            var_D940[loc5++] = loc4 & 255;
                            arm_link_frame(var_D940, loc5, loc2);
                            loc2++;
                            if (loc2 > 6) {
                                loc2 = 0;
                            }
                            loc1 = CRC16(var_D940, 43);
                            var_D940[43] = loc1 >> 8;
                            var_D940[44] = loc1 & 255;
                            if (sci_send(0, 45, var_CC00, var_D940) == 0) {
                                sci_tx_done = 0;
                                if (var_CF90 == 4) {
                                    var_D900 = 1;
                                }
                            }
                        }
                    }
                }
                arm_fault_word_build();
            }
        }
    }
}

/* 3EA216 */
void arm_fault_word_build(void)
{
    union { unsigned long all; struct { unsigned int lo:16; unsigned int h0:1; unsigned int h1:1; unsigned int h2:1; unsigned int h3:1; unsigned int h4:1; unsigned int h5:1; unsigned int h6:1; unsigned int h7:1; unsigned int h8:1; unsigned int h9:1; unsigned int h10:1; unsigned int h11:1; unsigned int h12:1; unsigned int h13:1; unsigned int h14:1; unsigned int h15:1; } bit; } w;
    w.all = 0;
    if (fault_words.fault_stop1.bit.b11 == 1) {
        w.bit.h1 = 1;
    } else {
        w.bit.h1 = 0;
    }
    if (fault_words.fault_stop2.bit.b6 == 1) {
        w.bit.h3 = 1;
    } else {
        w.bit.h3 = 0;
    }
    if (fault_words.fault_stop1.bit.b0 == 1) {
        w.bit.h11 = 1;
    } else {
        w.bit.h11 = 0;
    }
    if (fault_words.fault_stop2.bit.b2 == 1) {
        w.bit.h5 = 1;
    } else {
        w.bit.h5 = 0;
    }
    if (fault_words.fault_stop1.bit.b3 == 1) {
        w.bit.h6 = 1;
    } else {
        w.bit.h6 = 0;
    }
    if (fault_words.fault_stop1.bit.b1 == 1) {
        w.bit.h9 = 1;
    } else {
        w.bit.h9 = 0;
    }
    if (fault_words.fault_stop1.bit.b4 == 1) {
        w.bit.h12 = 1;
    } else {
        w.bit.h12 = 0;
    }
    if (fault_words.fault_stop1.bit.b7 == 1) {
        w.bit.h15 = 1;
    } else {
        w.bit.h15 = 0;
    }
    var_D90E.all = w.all & 0xfffff03fUL;
}

/* 3EA272 */
unsigned int arm_run_mode(void)
{
    unsigned int loc1;
    if (var_CF90 == 0 || var_CF90 == 1) {
        loc1 = 0;
    } else if (var_CF90 == 3) {
        loc1 = 3;
    } else if (var_CF90 == 4) {
        loc1 = 4;
    } else {
        loc1 = 1;
    }
    return loc1;
}

/* 3EA28A */
unsigned int arm_charge_status(void)
{
    unsigned int loc1;
    if (fault_words.fault_batt.all & 0x2) {
        loc1 = 7;
    } else if (var_D743.all != 0) {
        loc1 = 6;
    } else if (var_C001 == 0) {
        loc1 = 0;
    } else if (dcdc_cc.i_ref < 0.0f) {
        loc1 = 5;
    } else if (bms.soc >= 98) {
        loc1 = 4;
    } else if (bms.soc > 90) {
        loc1 = 3;
    } else if (bms.soc > 4) {
        loc1 = 2;
    } else {
        loc1 = 1;
    }
    return loc1;
}

/* 3EA2E6 */
void arm_link_frame(void * a3, unsigned int a2, unsigned int a1)
{
    long loc4;
    unsigned int loc1;
    loc1 = 0;
    loc4 = 0;
    if (a2 <= 12) {
        *(unsigned int *)((unsigned long)a2 + a3) = a1;
        a2++;
        if (a1 == 0) {
            a2 = 13;
            var_D940[a2++] = 0;
            loc1 = (unsigned int)dc_meas.pv1_v;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)dc_meas.pv1_i;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)(dc_meas.pv1_p * 0.01f) & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)(dc_meas.pv1_p * 0.01f) & 255;
            loc1 = (unsigned int)dc_meas.pv2_v;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)dc_meas.pv2_i;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = dsp_settings.connect_countdown / 50;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (has_grid_fault() == 0) {
                loc1 = 1;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 & 255;
            loc1 = ac.load_percent;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (int)(ac.eps_s * 0.1f);
            } else {
                loc1 = (int)(ac.active_p_filt * 0.1f);
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = dsp_settings.bms_soc_raw;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)(dc_meas.batt_v * 10.0f);
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8 || var_CF90 == 5 || var_CF90 == 6) {
                if (dc_meas.batt_v != 0.0f) {
                    loc1 = (int)(dc_meas.batt_power * 100.0f / dc_meas.batt_v);
                }
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (dc_meas.batt_power >= 0.0f) {
                loc1 = (int)(dc_meas.batt_power * 0.1f * 1.03f);
            } else {
                loc1 = (int)(dc_meas.batt_power * 0.1f * 0.97f);
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = bms.pack_temp_x10;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 1) {
            a2 = 13;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)ac.eps_i * 10;
            } else {
                loc1 = (unsigned int)ac.grid_i * 10;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (ac.pf_x1000 & 0xff00) >> 8;
            var_D940[a2++] = ac.pf_x1000 & 255;
            loc1 = var_D19B;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)ac.grid_v;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc4 = 0;
            var_D940[a2++] = (unsigned int)((loc4 & 0xff000000) >> 24);
            var_D940[a2++] = (unsigned int)((loc4 & 0xff0000) >> 16);
            var_D940[a2++] = (unsigned int)((loc4 & 0xff00) >> 8);
            var_D940[a2++] = loc4 & 255;
            loc1 = (unsigned int)dc_meas.bus_v;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)ac.apparent_p_filt & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)ac.apparent_p_filt & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)ac.apparent_p_filt & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)ac.apparent_p_filt & 255;
            loc1 = 187;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)dc_meas.hv_v;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)ac.eps_v;
            } else if (!(fault_words.x01.all & 0x8000)) {
                loc1 = (unsigned int)ac.grid_v;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)rating_params.grid_f_nominal;
            } else if (!(fault_words.x01.all & 0x8000)) {
                loc1 = var_D19B;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 2) {
            a2 = 13;
            loc1 = dsp_settings.pv_input_mode;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)(dc_meas.pv2_p * 0.01f) & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)(dc_meas.pv2_p * 0.01f) & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)rating_params.grid_power_max_pv & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)rating_params.grid_power_max_pv & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)rating_params.grid_power_max_pv & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)rating_params.grid_power_max_pv & 255;
            if (dsp_settings.battery_type == 1 && dsp_settings.bms_full_poll != 0) {
                var_D940[a2++] = dsp_settings.bms_capacity >> 8;
                var_D940[a2++] = dsp_settings.bms_capacity & 255;
            } else {
                var_D940[a2++] = 0;
                var_D940[a2++] = 0;
            }
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = fault_words.batt_blocks.bit.b8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((long)ac.reactive_p & 0xff000000) >> 24);
            var_D940[a2++] = (unsigned int)(((long)ac.reactive_p & 0xff0000) >> 16);
            var_D940[a2++] = (unsigned int)(((long)ac.reactive_p & 0xff00) >> 8);
            var_D940[a2++] = (long)ac.reactive_p & 255;
            loc1 = dsp_settings.bms_hr0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = dsp_settings.bms_fw_version;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 3) {
            a2 = 13;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)ac.i2;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)fabsf(ac.dc_component);
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = version;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = var_D910[0] & 255;
            var_D940[a2++] = var_D910[1] & 255;
            var_D940[a2++] = var_D910[2] & 255;
            var_D940[a2++] = var_D910[3] & 255;
            var_D940[a2++] = var_D910[4] & 255;
            var_D940[a2++] = var_D910[5] & 255;
            var_D940[a2++] = var_D910[6] & 255;
            var_D940[a2++] = var_D910[7] & 255;
            var_D940[a2++] = var_D910[8] & 255;
            var_D940[a2++] = var_D910[9] & 255;
        } else if (a1 == 4) {
            a2 = 13;
            if (autotest.x00 != 0) {
                var_D940[a2++] = autotest.x00;
                var_D940[a2++] = var_CDC7;
                var_D940[a2++] = autotest.x01 >> 8;
                var_D940[a2++] = autotest.x01 & 255;
                var_D940[a2++] = autotest.x06 >> 8;
                var_D940[a2++] = autotest.x06 & 255;
                var_D940[a2++] = autotest.x02 >> 8;
                var_D940[a2++] = autotest.x02 & 255;
                var_D940[a2++] = autotest.x0A;
                var_D940[a2++] = autotest.x08 >> 8;
                var_D940[a2++] = autotest.x08 & 255;
                var_D940[a2++] = autotest.x05 >> 8;
                var_D940[a2++] = autotest.x05 & 255;
                var_D940[a2++] = autotest.x07 >> 8;
                var_D940[a2++] = autotest.x07 & 255;
            }
            if (autotest.x0A == 5) {
                var_D90C++;
                if (var_D90C > 2) {
                    var_D90C = 0;
                    autotest.x00 = 0;
                }
            } else if (autotest.x0A == 3 || autotest.x0A == 4) {
                fault_words.fault_stop1.bit.b9 = 1;
                autotest.x00 = 0;
            }
            a2 = 28;
            if (dsp_settings.bms_hr14 == 1) {
                var_D940[a2++] = dsp_settings.bms_hr14;
                bms_relay_active = 1;
            } else {
                bms_relay_active = 0;
                var_D940[a2++] = 0;
            }
            loc1 = var_D742;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = autotest.x09 >> 8;
            var_D940[a2++] = autotest.x09 & 255;
            var_D940[a2++] = fault_words.fault_grid1.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.fault_grid1.byte.hi & 255;
            var_D940[a2++] = fault_words.x01.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.x01.byte.hi & 255;
            var_D940[a2++] = fault_words.x02.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.x02.byte.hi & 255;
            var_D940[a2++] = fault_words.fault_batt.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.fault_batt.byte.hi & 255;
            var_D940[a2++] = fault_words.x04.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.x04.byte.hi & 255;
        } else if (a1 == 5) {
            a2 = 13;
            var_D940[a2++] = var_D45F;
            if (var_D45F == 1) {
                var_D940[a2++] = var_D909;
                if (var_D909 <= 4) {
                    for (var_D90A = 0; var_D90A <= 19; var_D90A++) {
                        var_D940[a2++] = var_D382[var_D909 * 20 + var_D90A];
                    }
                    var_D909++;
                    if (var_D909 > 4) {
                        var_D909 = 0;
                        var_D45F = 0;
                    }
                }
            }
            var_D940[35] = (unsigned int)((float)bms.bms_charge_limit * 0.01f);
            var_D940[36] = (unsigned int)((float)bms.bms_discharge_limit * 0.01f);
        } else if (a1 == 6) {
            a2 = 13;
            var_D940[a2++] = fault_words.fault_stop1.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.fault_stop1.byte.hi & 255;
            var_D940[a2++] = fault_words.fault_stop2.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.fault_stop2.byte.hi & 255;
            var_D940[a2++] = fault_words.batt_blocks.byte.lo & 255 & 255;
            var_D940[a2++] = fault_words.batt_blocks.byte.hi & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = 0;
        }
    }
}

/* 3EAA81 */
/* The eight pages of the ARM frame, by the page number in the frame. */
void (*const arm_page_tbl[8])(unsigned int) = {
    arm_page0, arm_page1, arm_page2, arm_page3, arm_page4, arm_page5, arm_page6, arm_page7,
};
void arm_frame_parse(void)
{
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc3 = 0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    for (loc3 = 1; loc3 < 43; loc3++) {
        loc2 = loc3;
        loc1 = var_CC40[loc2] & 255;
        switch (loc2) {
        case 1:
            if (loc1 <= 8) {
                arm_run_command(loc1);
            }
            break;
        case 2:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 & 0x4) {
                fault_words.fault_stop2.bit.b8 = 1;
            } else {
                fault_words.fault_stop2.bit.b8 = 0;
            }
            if (loc1 & 0x10) {
                fault_words.fault_stop2.bit.b9 = 1;
            } else {
                fault_words.fault_stop2.bit.b9 = 0;
            }
            break;
        case 3:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 < 105) {
                cfg2.active_power_rate = loc1;
            }
            break;
        case 4:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 <= 2) {
                dsp_settings.batt_force_mode = loc1;
            }
            break;
        case 5:
            loc0 = var_CC40[loc2++] << 8 & 0xff00;
            loc0 |= var_CC40[loc2] & 255;
            rating_params.arm_batt_setpoint = (float)((int)loc0 * 10L);
            break;
        case 7:
            if (loc1 < 8) {
                dsp_settings.arm_page_no = loc1;
            } else {
                dsp_settings.arm_page_no = 7;
            }
            break;
        }
        cfg.qu_q_max = 438;
        if (dsp_settings.arm_page_no < 8) {
            arm_page_tbl[dsp_settings.arm_page_no](loc2);
        }
    }
}

/* 3EAB13 */
void arm_run_command(unsigned int a1)
{
    unsigned int loc0;
    loc0 = 0;
    loc0 = a1;
    if (a1 == 3) {
        if (var_CF90!= 3) {
        }
    } else if (a1 == 4) {
        var_D908++;
        if (var_D908 > 5) {
            var_D908 = 0;
            if (var_CF90 != 4) {
                os_post(0, 6);
            }
        }
    }
    arm_run_mode_set(loc0);
    loc0 = 0;
}

/* 3EAB37 */
void arm_page0(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc1 = var_CC40[loc2] & 255;
        var_D1C8 = loc1;
        limitu(&var_D1C8, 17, 0);
        break;
    case 9:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 50) {
            dsp_settings.preset_index = 5;
            fault_words.fault_stop1.bit.b10 = 0;
        } else if (loc1 == 46) {
            dsp_settings.preset_index = 4;
            fault_words.fault_stop1.bit.b10 = 0;
        } else if (loc1 == 36) {
            dsp_settings.preset_index = 3;
            fault_words.fault_stop1.bit.b10 = 0;
        } else {
            fault_words.fault_stop1.bit.b10 = 1;
        }
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.inverter_start_time = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.pv_start_voltage = loc1;
        limitu(&cfg.pv_start_voltage, 1500, 1200);
        break;
    case 14:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 1) {
            var_D602.bit.b3 = 1;
            var_D602.bit.b12 = 0;
        } else if (loc1 == 2) {
            var_D602.bit.b12 = 1;
            var_D602.bit.b3 = 0;
        } else if (loc1 == 3) {
            var_D602.bit.b12 = 1;
            var_D602.bit.b3 = 1;
        } else {
            var_D602.bit.b12 = 0;
            var_D602.bit.b3 = 0;
        }
        break;
    case 15:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dsp_settings.iso_check_enable = !(loc1 & 0x1);
        dsp_settings.rcmu_enable = !(loc1 & 0x2);
        dsp_settings.module_bit2 = !(loc1 & 0x4);
        dsp_settings.relay_test_enable = !(loc1 & 0x8);
        dsp_settings.rcmu_step_check_off = !(loc1 & 0x10);
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 105) {
        }
        break;
    case 18:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 61) {
            cfg2.reactive_power_rate = loc1;
        }
        break;
    case 19:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.power_factor_set = loc1;
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.soc_reserve = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.charge_active_setting = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.discharge_active_setting = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.batt_power_mode = loc1;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.inverter_enable = loc1;
        if (loc1 != 0) {
        }
        break;
    case 26:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 27:
        loc1 = var_CC40[loc2] & 255;
        cfg.q_mode = loc1;
        break;
    case 28:
        cfg.pv_bus_mode = 0;
        break;
    case 29:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.inverter_restart_delay = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 33:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 34:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.battery_type = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dsp_settings.batt_capacity_ah = loc1;
        if (dsp_settings.battery_type == 1 && dsp_settings.bms_full_poll != 0 && var_D75C >= 50) {
            dsp_settings.batt_capacity_ah = dsp_settings.bms_capacity;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dc_meas.charger_temp = (float)(int)loc1;
        break;
    case 39:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dc_meas.heatsink_temp = (float)(int)loc1;
        break;
    case 41:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dc_meas.batt_temp = (float)(int)loc1;
        break;
    }
}

/* 3EAD48 */
void arm_page1(unsigned int a1)
{
    unsigned long loc4;
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc4 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc4 = ((unsigned long)var_CC40[loc2++] << 24 & 0xff000000) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2++] << 16 & 0xff0000) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2++] << 8 & 0xff00) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2] & 255) + loc4;
        ac.arm_power = (float)loc4;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D749 != 0) {
            dsp_settings.batt_min_voltage = (unsigned int)((float)loc1 * 0.1f * 0.5f);
        } else if (var_D747 != 0) {
            dsp_settings.batt_min_voltage = (unsigned int)((float)loc1 * 0.1f * 0.86f);
        } else {
            dsp_settings.batt_min_voltage = (unsigned int)((float)loc1 * 0.1f);
        }
        limitu(&dsp_settings.batt_min_voltage, 480, 200);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D747 != 0) {
            dsp_settings.batt_max_voltage = (unsigned int)((float)loc1 * 0.1f * 1.05f);
        } else {
            dsp_settings.batt_max_voltage = (unsigned int)((float)loc1 * 0.1f);
        }
        limitu(&dsp_settings.batt_max_voltage, 630, 540);
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_high_out = loc1;
        limitu(&cfg.v_ac_high_out, 3150, 2300);
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_low_out = loc1;
        limitu(&cfg.v_ac_low_out, 2300, 0);
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_high_out = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_low_out = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_high_in = loc1;
        limitu(&cfg.v_ac_high_in, 3150, 2300);
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_low_in = loc1;
        limitu(&cfg.v_ac_low_in, 2300, 0);
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_high_in = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_low_in = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_high_c = loc1;
        break;
    case 34:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_low_c = loc1;
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_high_out_time = loc1;
        break;
    case 38:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_low_out_time = loc1;
        break;
    case 40:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_high_out_time = loc1;
        break;
    case 42:
        loc1 = var_CC40[loc2] & 255;
        if (autotest.x00 == 0) {
            autotest.x00 = loc1;
        }
        break;
    }
}

/* 3EAF9B */
void arm_page2(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_low_out_time = loc1;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_high_in_time = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_ac_low_in_time = loc1;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_high_in_time = loc1;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_low_in_time = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_high_c = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.f_ac_low_c = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.cfg_changed_flags = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2] & 255;
        cfg.dci_trip_time = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 1);
        cfg.ofr_droop = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.v_10_min_protection = loc1;
        limitu(&cfg.v_10_min_protection, 2900, 2300);
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        cfg2.freq_stage_sel = loc1;
        break;
    case 29:
        loc1 = var_CC40[loc2] & 255;
        cfg2.qu_lock_out_p = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2] & 255;
        cfg2.qu_lock_in_p = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pfp_lock_in_v = loc1;
        break;
    case 33:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pfp_lock_out_v = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        rating_params.grid_port_max_power = (float)(10UL * loc1);
        if (rating_params.grid_port_max_power < 900.0f) {
            rating_params.grid_port_max_power = 900.0f;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 2 && var_CF90 < 4) {
            if (loc1 == 0) {
                rating_params.grid_f_nominal = 5000.0f;
            } else {
                rating_params.grid_f_nominal = 6000.0f;
            }
            rating_params.grid_omega_step = 6.2831855f * rating_params.grid_f_nominal / 19200.0f * 0.01f;
            DINT;
            if (5000.0f == rating_params.grid_f_nominal) {
                eps_vctl_blk.len = 384;
            } else {
                eps_vctl_blk.len = 320;
            }
            EINT;
        }
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        var_D747 = loc1;
        break;
    case 39:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 40:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 41:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (dsp_settings.grid_60hz == 1) {
            limitu(&loc1, 6400, 6000);
        } else {
            limitu(&loc1, 5400, 5000);
        }
        cfg.ofr_recover_freq = loc1;
        break;
    }
}

/* 3EB1A1 */
void arm_page3(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pf_curve_pf1 = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pf_curve_pf2 = loc1;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pf_curve_pf3 = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.pf_curve_pf4 = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.qu_v_high1 = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.qu_v_high2 = loc1;
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.qu_v_low1 = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.qu_v_low2 = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        cfg.dci_trip_time_it = loc1;
        break;
    case 33:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (dsp_settings.grid_60hz == 1) {
            limitu(&loc1, 6400, 6000);
        } else {
            limitu(&loc1, 5400, 5000);
        }
        cfg.ofr_start_freq = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D90D = loc1;
        if (var_D90D < -16384) {
            var_D90D = 0xc000;
        } else if (var_D90D > -8192) {
            var_D90D = 0xe000;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        break;
    }
}

/* 3EB333 */
void arm_page4(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 9:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b4 = loc1;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.dci_limit = loc1;
        if (dsp_settings.rcmu_step_check_off == 1) {
            cfg.dci_limit = 1000;
        }
        limitu(&cfg.dci_limit, 1100, 30);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.dci_limit_b = loc1;
        if (dsp_settings.rcmu_step_check_off == 1) {
            cfg.dci_limit_b = 1000;
        }
        limitu(&cfg.dci_limit_b, 1100, 30);
        break;
    case 16:
        loc1 = var_CC40[loc2] & 255;
        if (dc_meas.pv_v_max < 1600.0f && loc1 == 1 || loc1 == 0) {
            var_D749 = 0;
            var_D74A = 0;
        } else {
            if (!(fault_words.fault_batt.all & 0x200) && dc_meas.batt_v > 460.0f && var_D74A == 1) {
                var_D907 = 0;
                var_D906++;
                if (var_D906 > 200) {
                    var_D906 = 0;
                    var_D74A = 0;
                }
            } else if (!(fault_words.fault_batt.all & 0x200) && dc_meas.batt_v > 400.0f && var_D74A == 0) {
                if (dc_meas.batt_v > 460.0f) {
                    var_D907 = 0;
                } else {
                    var_D907++;
                    if (var_D907 > 200) {
                        var_D907 = 0;
                        var_D74A = 1;
                    }
                }
            } else {
                var_D906 = 0;
                var_D74A = loc1;
            }
            var_D749 = loc1;
        }
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.bms_full_poll = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b15 = loc1 & 1;
        var_D602.bit.b6 = (loc1 & 2) >> 1;
        var_D602.bit.b8 = (loc1 & 4) >> 2;
        break;
    case 19:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.batt_charge_limit_pct = loc1;
        limitu(&dsp_settings.batt_charge_limit_pct, 100, 1);
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.batt_discharge_limit_pct = loc1;
        limitu(&dsp_settings.batt_discharge_limit_pct, 100, 1);
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.discharge_min_soc = loc1;
        limitu(&dsp_settings.discharge_min_soc, 100, 1);
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b11 = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 26:
        loc1 = var_CC40[loc2] & 255;
        var_D744 = loc1;
        break;
    case 27:
        loc1 = var_CC40[loc2] & 255;
        var_D745 = loc1;
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 != 0) {
            fault_words.batt_blocks.bit.b2 = 1;
        } else {
            fault_words.batt_blocks.bit.b2 = 0;
        }
        break;
    }
}

/* 3EB4CF */
void arm_page5(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_pv1_v = loc1;
        limitu(&cfg.cal_pv1_v, 1178, 870);
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        cfg.cal_pv1_i = loc1;
        cfg.cal_pv1_p = cfg.cal_pv1_i;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        cfg.cal_pv2_v = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        cfg.cal_pv2_i = loc1;
        cfg.cal_pv2_p = cfg.cal_pv2_i;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_bus_v = loc1;
        limitu(&cfg.cal_bus_v, 1178, 870);
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_grid_v = loc1;
        limitu(&cfg.cal_grid_v, 1178, 870);
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 39:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 41:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 42:
        loc1 = var_CC40[loc2] & 255;
        var_D751 = loc1;
        break;
    }
}
