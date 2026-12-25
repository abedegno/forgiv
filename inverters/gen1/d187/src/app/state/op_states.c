// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
unsigned int var_CF8E = 0;
unsigned int var_CF90 = 0;
union bits16_u var_CF8F;
unsigned int var_CF91;
unsigned int var_CF89 = 0;
unsigned int var_CF88 = 1;
unsigned int var_CF8A = 0;
unsigned int var_CF8C = 0;
unsigned int var_CF8B = 0;
unsigned int var_CF8D = 0;
struct fault_words_t fault_words;
struct power_limits_t power_limits;
/* ebss-end */

/* 3EE742 */
void state0_idle(void)
{
    unsigned long loc0;
    eps_vctl_init();
    pv_ctrl_init();
    grid_ctrl_init();
    dcdc_ctrl_init();
    converters_stop();
    var_D601.bit.b7 = 0;
    ac.xA1 = 0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x2) {
            var_CF90 = 3;
            break;
        } else if (loc0 & 0x1) {
            var_CF8B = GpioDataRegs.GPBDAT.bit.GPIO32 + (GpioDataRegs.GPBDAT.bit.GPIO33 << 1) + (GpioDataRegs.GPBDAT.bit.GPIO33 << 2);
            if (dsp_settings.run_mode_req == 4) {
                var_CF90 = 4;
                break;
            } else if (dsp_settings.run_mode_req != 0) {
                rating_apply();
                if (dsp_settings.run_mode_req == 5 || dsp_settings.run_mode_req == 6) {
                    var_CF8A++;
                    if (var_CF8A > 500) {
                        var_CF8A = 0;
                        if (dsp_settings.rcmu_enable == 1) {
                            if (var_D601.bit.b7 == 1) {
                                var_CF90 = 1;
                                break;
                            }
                        } else {
                            var_CF90 = 1;
                            break;
                        }
                    }
                } else {
                    var_CF8A = 0;
                    if (!(fault_words.fault_batt.all & 0x200) && var_D749 == 1) {
                        var_CF8D++;
                        if (var_CF8D <= 1500) {
                            break;
                        }
                        var_CF8D = 0;
                        var_CF90 = 1;
                        break;
                    } else {
                        var_CF8D = 0;
                        var_CF90 = 1;
                        break;
                    }
                }
            } else {
                var_CF8A = 0;
            }
        }
    }
}

/* 3EE7CB */
void state1_start(void)
{
    unsigned long loc2;
    unsigned int loc1;
    loc1 = 1;
    var_D601.bit.b5 = 0;
    epwm_trip_clear();
    for (;;) {
        loc2 = os_wait(0);
        if (loc2 & 0x40) {
            var_CF90 = 4;
            break;
        } else if (loc2 & 0x2) {
            var_CF90 = 3;
            break;
        } else if (loc2 & 0x10) {
            var_CF90 = 0;
            break;
        } else if (loc2 & 0x1) {
            switch (dsp_settings.run_mode_req) {
            case 0:
                loc1 = 0;
                break;
            case 5:
                loc1 = start_grid_pv();
                break;
            case 6:
                loc1 = start_grid_batt();
                break;
            case 7:
                loc1 = start_eps_pv();
                break;
            case 8:
                loc1 = start_eps_batt();
                break;
            case 3:
                loc1 = 3;
                break;
            default:
                loc1 = 1;
                break;
            }
            if (loc1 != 1) {
                var_CF90 = loc1;
                break;
            }
        }
    }
}

/* 3EE823 */
void state5_grid_pv(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 61;
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x2) {
            var_C00E = 62;
            var_CF90 = 3;
            break;
        } else if (loc0 & 0x10) {
            var_C00E = 63;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x4) {
            var_C00E = 64;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x8) {
            var_C00E = 65;
            DINT;
            pv_ctrl_reset();
            EINT;
            break;
        } else if (loc0 & 0x1) {
            if (bms.soft_start_enable == 1) {
                if (soft_start() == 1) {
                    var_C001 = 5;
                    if (dcdc_cc.start_ok == 0) {
                        dcdc_cc.start_ok = 1;
                    }
                } else {
                    var_C001 = 0;
                }
            }
            if (dsp_settings.run_mode_req != 5) {
                if (dsp_settings.run_mode_req == 6) {
                    var_C00E = 66;
                    DINT;
                    pv_ctrl_reset();
                    EINT;
                    var_CF90 = 6;
                    var_C001 = 6;
                    break;
                } else {
                    var_C00E = 67;
                    var_CF90 = 0;
                    break;
                }
            }
        }
    }
}

/* 3EE89B */
void state6_grid_batt(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x2) {
            var_C00E = 71;
            var_CF90 = 3;
            break;
        } else if (loc0 & 0x10) {
            var_C00E = 72;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x4) {
            var_C00E = 73;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x40) {
            var_C00E = 74;
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x1) {
            if (bms.soft_start_enable == 1) {
                if (soft_start() == 1) {
                    var_C001 = 6;
                } else {
                    var_C001 = 0;
                }
            }
            if (dsp_settings.run_mode_req != 6) {
                var_C00E = 75;
                var_CF90 = 0;
                break;
            }
        }
    }
}

/* 3EE8EC */
void state7_eps_pv(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 51;
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x2) {
            var_C00E = 52;
            var_CF90 = 3;
            break;
        } else if (loc0 & 0x10) {
            var_C00E = 53;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x8) {
            var_C00E = 54;
            var_CF90 = 8;
            break;
        } else if (loc0 & 0x20) {
            var_C00E = 55;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x1 && dsp_settings.run_mode_req != 7) {
            if (dsp_settings.run_mode_req == 8) {
                var_C00E = 56;
                var_CF90 = 8;
                break;
            } else {
                var_C00E = 57;
                var_CF90 = 0;
                break;
            }
        }
    }
}

/* 3EE942 */
void state8_eps_batt(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 81;
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x2) {
            var_C00E = 82;
            var_CF90 = 3;
            break;
        } else if (loc0 & 0x10) {
            var_C00E = 83;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x20) {
            var_C00E = 84;
            var_CF90 = 0;
            break;
        } else if (loc0 & 0x1 && dsp_settings.run_mode_req != 8) {
            if (dsp_settings.run_mode_req == 7) {
                var_C00E = 85;
                var_CF90 = 7;
                break;
            } else {
                var_C00E = 86;
                var_CF90 = 0;
                break;
            }
        }
    }
}

void state3_fault(void)
{
    unsigned long loc0;
    DINT;
    inv_off();
    pv_stop_all();
    EINT;
    eps_vctl_init();
    pv_ctrl_init();
    dcdc_ctrl_init();
    grid_ctrl_init();
    converters_stop();
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_CF90 = 4;
            break;
        } else if (loc0 & 0x1) {
            if (dsp_settings.run_mode_req != 3 && has_stop_fault() == 0) {
                var_CF90 = 0;
                break;
            }
        }
    }
}

/* 3EE9BC */
void state4_update(void)
{
    unsigned long loc2;
    unsigned long loc0;
    loc0 = 0;
    DINT;
    inv_off();
    pv_stop_all();
    EINT;
    eps_vctl_init();
    pv_ctrl_init();
    dcdc_ctrl_init();
    grid_ctrl_init();
    converters_stop();
    for (;;) {
        loc2 = os_wait(0);
        if (loc2 & 0x80) {
            DINT;
            boot_update();
            EINT;
        }
        if (loc2 & 0x1) {
            loc0 = 1 + loc0;
            if (loc0 > 100) {
                loc0 = 0;
                os_post(0, 7);
            }
        }
    }
}

/* 3EE9ED */
void converters_stop(void)
{
    DINT;
    inv_off();
    pv_stop_all();
    relay_test_abort();
    relay_ctl.relay_b = 0;
    relay_ctl.relay_c = 0;
    EINT;
    mppt_flags.flags.bit.b4 = 0;
    mppt_flags.flags.bit.b5 = 0;
    ac.pf_x1000 = 1000;
    ac.pf_code = ac.pf_x1000 * 10 + 10000;
    var_D601.bit.b4 = 0;
    var_CF8F.bit.b15 = 0;
    var_CF91 = 0;
    var_C002 = 0;
    var_C001 = 0;
}

/* 3EEA1A */
unsigned int start_grid_pv(void)
{
    unsigned long loc0;
    dsp_settings.relay_test_pass = 0;
    dsp_settings.start_fault_entry = has_batt_fault();
    power_limits.precharge_step = 0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 11;
            return 4;
        } else if (loc0 & 0x2) {
            var_C00E = 12;
            return 3;
        } else if (loc0 & 0x10) {
            var_C00E = 13;
            return 0;
        } else if (loc0 & 0x8) {
            var_C00E = 14;
            return 0;
        } else if (loc0 & 0x4) {
            var_C00E = 15;
            return 0;
        } else if (loc0 & 0x1) {
            dsp_settings.start_fault_now = has_batt_fault();
            if (dsp_settings.run_mode_req != 5 || dsp_settings.start_fault_now != (unsigned long)dsp_settings.start_fault_entry) {
                var_C00E = 16;
                return 0;
            } else if (dsp_settings.connect_countdown != 0) {
                if (grid_in_range() == 1 && (bms.soft_start_enable == 1 || dsp_settings.start_fault_now == 1)) {
                    dsp_settings.connect_countdown--;
                }
                if (dsp_settings.connect_countdown < 1000) {
                    if (dsp_settings.start_fault_now == 1) {
                        pv_boost_precharge();
                    } else if (soft_start() == 1) {
                        var_C001 = 5;
                    } else {
                        var_C001 = 0;
                    }
                }
                if (dsp_settings.connect_countdown < 750 && (dc_meas.bus_v + 150.0f > dc_meas.bus_v_ref && dsp_settings.start_fault_now == 1 || var_C001 == 5 && dsp_settings.start_fault_now == 0) && var_D18C == 1 && grid_pll.locked == 1 && 0 == fault_words.x04.bit.b5) {
                    if ((dsp_settings.iso_check_enable == 1 && var_D601.bit.b5 == 1 || dsp_settings.iso_check_enable == 0) && 0 == var_CF8F.bit.b3) {
                        relay_test_step();
                    }
                    if (var_CF8F.bit.b3 == 1 && dsp_settings.connect_countdown == 1) {
                        power_limits.grid_start_done = 1;
                        mppt_flags.flags.bit.b6 = 1;
                        rating_params.rated_ac_power = rating_params.grid_power_max_pv;
                        return 5;
                    }
                }
            } else {
                var_C00E = 17;
                var_D18C = 0;
                return 0;
            }
        }
    }
}

/* 3EEB0A */
unsigned int start_grid_batt(void)
{
    unsigned long loc0;
    dsp_settings.relay_test_pass = 0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 21;
            return 4;
        } else if (loc0 & 0x2) {
            var_C00E = 22;
            return 3;
        } else if (loc0 & 0x10) {
            var_C00E = 23;
            return 0;
        } else if (loc0 & 0x4) {
            var_C00E = 24;
            return 0;
        } else if (loc0 & 0x1) {
            if (dsp_settings.run_mode_req != 6) {
                var_C00E = 25;
                return 0;
            } else {
                if (bms.soft_start_enable == 1) {
                    if (soft_start() == 1) {
                        var_C001 = 6;
                    } else {
                        var_C001 = 0;
                    }
                }
                if (dsp_settings.connect_countdown != 0) {
                    if (dc_meas.bus_v + 200.0f > dc_meas.bus_v_ref) {
                        if (grid_in_range() == 1 && var_C001 != 0) {
                            dsp_settings.connect_countdown--;
                        }
                        if (dsp_settings.connect_countdown < 750 && var_D18C == 1 && grid_pll.locked == 1) {
                            if (0 == var_CF8F.bit.b3) {
                                relay_test_step();
                            }
                            if (var_CF8F.bit.b3 == 1 && dsp_settings.connect_countdown == 1) {
                                power_limits.grid_start_done = 1;
                                var_CF8F.bit.b13 = 1;
                                rating_params.rated_ac_power = rating_params.batt_chg_power_max;
                                return 6;
                            }
                        }
                    }
                } else {
                    var_C00E = 26;
                    var_D18C = 0;
                    return 0;
                }
            }
        }
    }
}

/* 3EEBA8 */
unsigned int start_eps_pv(void)
{
    unsigned long loc0;
    if (var_D74A == 1) {
        dsp_settings.connect_countdown = 15000;
        power_limits.precharge_step = 0;
    } else {
        dsp_settings.connect_countdown = 1500;
    }
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 31;
            return 4;
        } else if (loc0 & 0x2) {
            var_C00E = 32;
            return 3;
        } else if (loc0 & 0x10) {
            var_C00E = 33;
            return 0;
        } else if (loc0 & 0x8) {
            var_C00E = 34;
            return 0;
        } else if (loc0 & 0x1) {
            if (dsp_settings.run_mode_req != 7) {
                var_C00E = 35;
                return 0;
            } else {
                if (bms.soft_start_enable == 1 || var_D74A == 1) {
                    if (soft_start() == 1) {
                        var_C001 = 7;
                    } else {
                        var_C001 = 0;
                    }
                }
                if (var_D74A == 1) {
                    pv_boost_precharge();
                }
                relay_test_abort();
                if (dsp_settings.connect_countdown != 0) {
                    if (dc_meas.hv_v >= 2200.0f) {
                        dsp_settings.connect_countdown--;
                    }
                    if (dsp_settings.connect_countdown == 0) {
                        var_C00E = 36;
                        return 0;
                    } else if (var_CF8F.bit.b0 == 1 || var_D74A == 1) {
                        if (has_eps_fault() == 0 && has_batt_fault() == 0 && dc_meas.bus_v > 3200.0f && var_C001 == 7 && dcdc_cc.start_ok == 1) {
                            relay_ctl.relay_b = 1;
                            relay_ctl.relay_c = 1;
                            DSP28x_usDelay(89999);
                            DSP28x_usDelay(&var_D2EE);
                            var_CF8F.bit.b12 = 1;
                            mppt_flags.flags.bit.b6 = 1;
                            return 7;
                        }
                    } else {
                        var_C00E = 37;
                        return 0;
                    }
                } else {
                    var_C00E = 38;
                    return 0;
                }
            }
        }
    }
}

/* 3EEC7D */
unsigned int start_eps_batt(void)
{
    unsigned long loc0;
    dsp_settings.connect_countdown = 1500;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x40) {
            var_C00E = 41;
            return 4;
        } else if (loc0 & 0x2) {
            var_C00E = 42;
            return 3;
        } else if (loc0 & 0x10) {
            var_C00E = 43;
            return 0;
        } else if (loc0 & 0x1) {
            if (dsp_settings.run_mode_req != 8) {
                var_C00E = 44;
                return 0;
            } else {
                if (bms.soft_start_enable == 1) {
                    if (soft_start() == 1) {
                        var_C001 = 8;
                    } else {
                        var_C001 = 0;
                    }
                }
                relay_test_abort();
                if (var_CF8F.bit.b0 == 1 && var_CF8F.bit.b1 == 1) {
                    if (dsp_settings.connect_countdown != 0 && bms.soft_start_enable == 1) {
                        dsp_settings.connect_countdown--;
                    }
                    if (dsp_settings.connect_countdown == 0) {
                        var_C00E = 45;
                        return 0;
                    } else if (has_eps_fault() == 0 && has_batt_fault() == 0 && dc_meas.bus_v + 200.0f > dc_meas.bus_v_ref && var_C001 == 8 && dcdc_cc.start_ok == 1) {
                        relay_ctl.relay_b = 1;
                        relay_ctl.relay_c = 1;
                        DSP28x_usDelay(89999);
                        DSP28x_usDelay(89999);
                        var_CF8F.bit.b12 = 1;
                        return 8;
                    }
                } else {
                    var_C00E = 46;
                    return 0;
                }
            }
        }
    }
}

/* 3EED1D */
void state_init(void)
{
    memset(&relay_ctl, 0, sizeof(relay_ctl));
    memset(&var_CF8F, 0, sizeof(var_CF8F));
    memset(&fault_words, 0, sizeof(fault_words));
    memset(&var_D600, 0, sizeof(var_D600));
    memset(&var_D602, 0, sizeof(var_D602));
    memset(&var_D601, 0, sizeof(var_D601));
    memset(&power_limits, 0, sizeof(power_limits));
    fault_words.fault_stop2.bit.b2 = 1;
    fault_words.x04.bit.b5 = 1;
    fault_words.x01.bit.b15 = 1;
    fault_words.fault_batt.bit.b2 = 1;
    var_D600.bit.b9 = 1;
    var_D600.bit.b12 = 1;
    var_CF90 = 0;
    dsp_settings.run_mode_req = 0;
    dsp_settings.run_mode_req = 0;
    cfg.x01 = 0;
    cfg.x02 = 0;
    cfg.pv_bus_mode = 0;
}

/* 3EED56 */
void relay_test_step(void)
{
    if (dsp_settings.relay_test_pass < 650) {
        dsp_settings.relay_test_pass++;
    }
    switch (dsp_settings.relay_test_pass) {
    case 5:
        relay_ctl.relay_b = 0;
        relay_ctl.relay_c = 0;
        relay_test_abort();
        break;
    case 25:
        relay_ctl.relay_a = 1;
        break;
    case 75:
        if (dsp_settings.relay_test_enable == 1) {
            var_CF8F.bit.b5 = 1;
        }
        break;
    case 100:
        relay_ctl.relay_a = 0;
        var_CF8F.bit.b5 = 0;
        break;
    case 150:
        var_D601.bit.b3 = 1;
        break;
    case 200:
        if (dsp_settings.relay_test_enable == 1) {
            var_CF8F.bit.b5 = 1;
        }
        break;
    case 250:
        var_CF8F.bit.b15 = 0;
        var_CF8F.bit.b5 = 0;
        break;
    case 300:
        relay_ctl.relay_a = 1;
        break;
    case 301:
        var_CF8F.bit.b15 = 0;
        break;
    case 400:
        if (dsp_settings.relay_test_enable == 1) {
            var_CF8F.bit.b4 = 1;
        }
        break;
    case 450:
        var_CF8F.bit.b5 = 0;
        var_CF8F.bit.b4 = 0;
        var_CF8F.bit.b3 = 1;
        dsp_settings.relay_test_pass = 0;
        break;
    }
}

/* 3EEDDC */
void pv_boost_precharge(void)
{
    if (dc_meas.bus_v < dc_meas.bus_v_ref) {
        if (dsp_settings.pv_input_mode == 4 || dsp_settings.pv_input_mode == 5) {
            var_C012 = 1;
            var_C013 = 1;
        } else if (dsp_settings.pv_input_mode == 2) {
            var_C013 = 1;
        } else if (dsp_settings.pv_input_mode == 1) {
            var_C012 = 1;
        } else {
            var_C012 = 0;
            var_C013 = 0;
        }
    } else {
        var_C012 = 0;
        var_C013 = 0;
    }
    switch (power_limits.precharge_step) {
    case 0:
        var_CF8C = 0;
        if (dc_meas.bus_v < dc_meas.bus_v_ref - 150.0f) {
            power_limits.precharge_step = 1;
        } else {
            power_limits.precharge_step = 2;
        }
        break;
    case 1:
        if (dc_meas.pv1_v > 1200.0f || dc_meas.pv2_v > 1200.0f) {
            if (var_CF8C < 600) {
                var_CF8C += 2;
            } else {
                var_CF8C = 600;
            }
            if (var_C012 == 1) {
                pv_phase[0].cmp = var_CF8C;
                pv_phase[0].cmp_pending = 1;
            } else {
                pv_phase[0].cmp = 0;
                pv_phase[0].cmp_pending = 0;
            }
            if (var_C013 == 1) {
                pv_phase[1].cmp = var_CF8C;
                pv_phase[1].cmp_pending = 1;
            } else {
                pv_phase[1].cmp = 0;
                pv_phase[1].cmp_pending = 0;
            }
        }
        if (dc_meas.bus_v >= dc_meas.bus_v_ref - 100.0f) {
            var_CF8C = 0;
            power_limits.precharge_step = 2;
        }
        break;
    case 2:
        var_CF8C = 0;
        break;
    }
}

/* 3EEE7B */
unsigned int grid_in_range(void)
{
    if (autotest.x00 == 0 && (var_D1C8 == 4 || var_D1C8 == 7 || var_D1C8 == 1 || var_D1C8 == 3 || var_D1C8 == 12 || var_D1C8 == 8 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11)) {
        if (ac.grid_v > (float)cfg.v_ac_high_c || ac.grid_v < (float)cfg.v_ac_low_c || var_D19B > cfg.f_ac_high_c || var_D19B < cfg.f_ac_low_c) {
            return 0;
        } else {
            return 1;
        }
    } else {
        return 1;
    }
}

/* 3EEEBF */
unsigned int has_pv_fault(void)
{
    if (fault_words.x04.byte.lo != 0 || 0 != fault_words.x04.byte.hi) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEECC */
unsigned int has_grid_fault(void)
{
    if (0 != fault_words.fault_grid1.byte.hi || fault_words.x01.byte.lo != 0 || 0 != fault_words.x01.byte.hi || fault_words.x02.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEEE0 */
unsigned int has_stop_fault(void)
{
    if (fault_words.fault_stop1.byte.lo != 0 || 0 != fault_words.fault_stop1.byte.hi || fault_words.fault_stop2.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEEF0 */
unsigned int has_fault_cf12_low(void)
{
    if (fault_words.fault_grid1.byte.lo != 0) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEEF9 */
unsigned int has_eps_fault(void)
{
    if (0 != fault_words.x02.byte.hi) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEF03 */
unsigned int has_batt_fault(void)
{
    if (fault_words.fault_batt.byte.lo != 0 || 0 != fault_words.fault_batt.byte.hi || 0 != bms.status2.bit.b11) {
        return 1;
    } else {
        return 0;
    }
}

/* 3EEF16 */
void set_grid_fault_flag(unsigned int a1)
{
    var_CF8F.bit.b0 = a1;
}

/* 3EEF21 */
void set_pv_fault_flag(unsigned int a1)
{
    var_CF8F.bit.b1 = a1;
}

/* 3EEF2D */
unsigned int soft_start(void)
{
    unsigned int loc1;
    loc1 = 0;
    if (bms.start_permit == 1 && has_batt_fault() == 0 || var_D74A == 1) {
        if (var_CF91 == 0) {
            var_CF91 = 1;
            var_C002 = 0;
            var_CF8E = 0;
            var_CF89 = 0;
            loc1 = 0;
            var_CF88 = 1;
        } else if (var_CF91 == 1) {
            var_C002 = 2;
            var_CF91 = 2;
        } else if (var_CF91 == 2) {
            var_C002 = 4;
            if (var_C002 == 4) {
                var_CF89 += var_CF88;
                if (var_CF89 >= 766) {
                    var_CF89 = 766;
                } else if (var_CF89 == 0) {
                    var_CF89 = 1;
                }
                DINT;
                dcdc_ref.soft_duty = var_CF89;
                EINT;
            }
            if (dc_meas.hv_v >= dc_meas.batt_v * 5.5f - 100.0f && dc_meas.hv_v <= dc_meas.batt_v * 5.5f + 100.0f && var_D74A == 0) {
                var_CF88 = 50;
                if (dcdc_ref.soft_duty >= 766) {
                    DINT;
                    dcdc_ref.soft_duty = 766;
                    var_C002 = 50;
                    var_CF91 = 3;
                    EINT;
                }
            } else {
                var_CF88 = 1;
            }
        } else if (var_CF91 == 3) {
            loc1 = 1;
            var_CF89 = 0;
        }
        if (var_CF91 != 3) {
            if (var_D74A == 1) {
                var_CF8E = 0;
            } else {
                var_CF8E++;
            }
            if (var_CF8E > 8000) {
                var_CF8E = 0;
                loc1 = 0;
                fault_words.fault_batt.bit.b5 = 1;
            }
        } else {
            var_CF8E = 0;
        }
    } else {
        var_C002 = 0;
        var_CF8E = 0;
        var_CF89 = 0;
        loc1 = 0;
        var_CF91 = 0;
    }
    return loc1;
}

/* 3EEFDE */
void relay_test_abort(void)
{
    relay_ctl.relay_a = 0;
    var_D601.bit.b3 = 0;
    var_CF8F.bit.b3 = 0;
    var_CF8F.bit.b4 = 0;
    var_CF8F.bit.b5 = 0;
    GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
}
