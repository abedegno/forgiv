// cflags: -Ooff
#include <string.h>
#include "app.h"

/* ebss-begin */
unsigned int var_CFDC = 0;
unsigned int var_CFDA = 0;
unsigned int var_CFDB = 0;
unsigned int var_CFC7;
unsigned int var_CFC6 = 0;
unsigned int var_CFC8 = 0;
unsigned int var_CFCB = 0;
unsigned int var_CFCC = 0;
unsigned int var_CFC9;
unsigned int var_CFC5 = 0;
unsigned int var_CFC1 = 0;
unsigned int var_CFC2 = 0;
unsigned int var_CFC0 = 0;
unsigned int var_CFCA;
unsigned int var_CFC3 = 0;
unsigned int var_CFC4 = 0;
unsigned int var_CFD5 = 0;
unsigned int var_CFD8 = 0;
unsigned int var_CFD3 = 0;
unsigned int var_CFD4 = 0;
unsigned int var_CFD9 = 0;
unsigned int var_CFD6 = 0;
unsigned int var_CFCF = 0;
unsigned int var_CFD2 = 0;
unsigned int var_CFCD = 0;
unsigned int var_CFCE = 0;
unsigned int var_CFD7 = 0;
unsigned int var_CFD0 = 0;
unsigned int var_CFD1 = 0;
float var_CFEA = 0;
float var_CFE4;
float var_CFE2 = 0;
float var_CFE6 = 0;
float var_CFE8 = 0;
float var_CFF6 = 0;
float var_CFE0 = 0;
float var_CFDE = 0;
float var_CFF4 = 0;
float var_CFFA = 0;
float var_CFF8 = 0;
float var_CFEE = 0;
float var_CFEC;
float var_CFF2;
float var_CFF0;
struct mppt_flags_t mppt_flags;
struct dc_acc_t dc_acc_isr;
struct dc_acc_t dc_acc;
struct mppt_t mppt;
/* ebss-end */

/* 3EBADA */
void meas_batt_dcdc(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    dc_meas.batt_v = dc_acc.batt_v * dc_acc.inv_n;
    dc_meas.hv_i = dc_acc.hv_i * dc_acc.inv_n;
    dc_meas.hv_v = dc_acc.hv_v * dc_acc.inv_n;
    dc_meas.batt_power = dc_meas.batt_power * 0.7f + dc_meas.hv_i * dc_meas.hv_v * 0.003f;
    if (cfg.cal_batt_v >= 870 && cfg.cal_batt_v <= 1178) {
        loc2 = (float)cfg.cal_batt_v * 0.0009765625f;
    } else {
        loc2 = 1.0f;
    }
    if (cfg.cal_hv_i >= 870 && cfg.cal_hv_i <= 1178) {
        loc0 = (float)cfg.cal_hv_i * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    if (dc_meas.batt_v < 0.0f) {
        dc_meas.batt_v = 0.0f;
    }
    dc_meas.batt_v = dc_meas.batt_v * loc2;
    dc_meas.hv_i = dc_meas.hv_i * loc0;
    DINT;
    meas_avg.x2E = loc2;
    meas_avg.x30 = loc0;
    EINT;
}

/* 3EBB69 */
void pv_ref_max_update(void)
{
    var_CFF2 = mppt.pv1_voc + 20.0f;
    var_CFF0 = mppt.pv2_voc + 20.0f;
}

/* 3EBB7E */
void pv_iso_check(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    loc2 = 0.0f;
    loc0 = 550.0f;
    if (var_D1C8 == 10 || var_D1C8 == 14 || var_D1C8 == 3) {
        if (dsp_settings.rcmu_step_check_off == 1) {
            loc0 = 100.0f;
        } else {
            loc0 = 110.0f;
        }
    } else if (dsp_settings.rcmu_step_check_off == 1) {
        loc0 = 500.0f;
    } else {
        loc0 = 550.0f;
    }
    var_CFE4 = dc_meas.bus_v * 0.1f;
    var_CFE8 = var_CFEC;
    if (0 == var_D601.bit.b5 && var_CF90 == 1) {
        var_CFD7++;
        if (var_CFD7 == 150) {
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
        } else if (var_CFD7 == 350) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
        }
        if (var_CFD7 >= 450 && var_CFD7 < 575) {
            if (var_CFD7 == 450) {
                var_CFE2 = var_CFEC;
            } else {
                var_CFE2 = var_CFE2 * 0.5f + var_CFE8 * 0.5f;
            }
        } else if (var_CFD7 >= 250 && var_CFD7 < 350) {
            if (var_CFD7 == 250) {
                var_CFDE = var_CFE8;
            } else {
                var_CFDE = var_CFDE * 0.5f + var_CFE8 * 0.5f;
            }
        }
        if (var_CFD7 == 575) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            var_CFE6 = var_CFDE - var_CFE2;
            loc2 = var_CFE2 * 0.25f - var_CFDE * 0.125f;
            if (0.0f != loc2) {
                var_CFF4 = var_CFE6 / loc2;
            } else {
                var_CFF4 = 1.0f;
            }
            var_CFE0 = fabsf(var_CFF4) * 1000.0f;
            if (0 == var_CF8F.bit.b6) {
                loc2 = var_CFE2 * 1000.0f - 1389.0f * var_CFDE + 389.0f * var_CFE4;
                if (0.0f != loc2) {
                    var_CFF8 = 3112.0f * var_CFE6 / loc2;
                } else {
                    var_CFF8 = 1.0f;
                }
            } else {
                loc2 = var_CFE2 * 800.0f - 927.0f * var_CFDE + var_CFE4 * 127.0f;
                if (0.0f != loc2) {
                    var_CFF8 = var_CFE6 * 1016.0f / loc2;
                } else {
                    var_CFF8 = 1.0f;
                }
            }
            var_CFF6 = fabsf(var_CFF8) * 1000.0f;
            var_CFFA = var_CFE0 > var_CFF6 ? var_CFF6 : var_CFE0;
            var_CFD7 = 0;
            if (var_CFFA < loc0) {
                if (var_CFCB < 3) {
                    var_CFCB++;
                    var_CFD7 = 0;
                } else {
                    fault_words.fault_stop1.bit.b1 = 1;
                    var_D601.bit.b5 = 1;
                }
            } else {
                fault_words.fault_stop1.bit.b1 = 0;
                var_D601.bit.b5 = 1;
            }
        }
    } else {
        var_CFD7 = 0;
        var_CFE8 = 0.0f;
    }
}

/* 3EBCFB */
void pv_input_detect(void)
{
    if (dc_meas.pv1_v <= 900.0f) {
        var_CFC9 = 0;
    } else if (dc_meas.pv1_v > 1200.0f) {
        var_CFC9 = 1;
    }
    if (dc_meas.pv2_v <= 900.0f) {
        var_CFCA = 0;
    } else if (dc_meas.pv2_v > 1200.0f) {
        var_CFCA = 1;
    }
    if (var_CFC9 == 1 && var_CFCA == 0) {
        if (dsp_settings.pv_input_mode >= 3) {
            mppt.rescan = 1;
        }
        dsp_settings.pv_input_mode = 1;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else if (var_CFC9 == 0 && var_CFCA == 1) {
        if (dsp_settings.pv_input_mode >= 3) {
            mppt.rescan = 1;
        }
        dsp_settings.pv_input_mode = 2;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else if (var_CFC9 == 0 && var_CFCA == 0) {
        mppt.rescan = 1;
        dsp_settings.pv_input_mode = 0;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else {
        if (dsp_settings.pv_input_mode < 3) {
            if (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1) {
                mppt.rescan = 1;
            }
            var_CFCC++;
            if (var_CFCC < 3) {
                return;
            }
            var_CFCC = 0;
        }
        if (cfg.pv_mode_cfg == 1) {
            dsp_settings.pv_input_mode = 4;
            var_CFC8 = 1;
        } else {
            dsp_settings.pv_input_mode = 5;
            var_CFC8 = 1;
        }
    }
}

/* 3EBD9D */
void pv_input_detect_run(void)
{
    if (dsp_settings.run_mode_req == 5 || dsp_settings.run_mode_req == 7 || mppt_flags.flags.bit.b14 == 1) {
        pv_input_detect();
    }
}

/* 3EBDAE */
void pv_boost_select(void)
{
    float loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0.0f;
    loc1 = 0;
    loc0 = 0;
    loc2 = dc_meas.bus_v_ref;
    if (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1) {
        if (dsp_settings.pv_input_mode == 1) {
            if (var_C012 == 0) {
                if (mppt.pv1_ref >= dc_meas.bus_v_ref - 200.0f) {
                    loc2 = mppt.pv1_ref;
                    loc1 = 0;
                } else {
                    loc1 = 1;
                }
            } else if (mppt.pv1_ref < dc_meas.bus_v_ref) {
                if (loc2 < mppt.pv1_ref + 300.0f) {
                    loc2 = mppt.pv1_ref + 300.0f;
                }
                loc1 = 1;
            } else {
                loc2 = mppt.pv1_ref;
                loc1 = 0;
            }
            loc0 = 0;
        } else if (dsp_settings.pv_input_mode == 2) {
            if (var_C013 == 0) {
                if (mppt.pv2_ref >= dc_meas.bus_v_ref - 200.0f) {
                    loc0 = 0;
                    loc2 = mppt.pv2_ref;
                } else {
                    loc0 = 1;
                }
            } else if (mppt.pv2_ref < dc_meas.bus_v_ref) {
                if (loc2 < mppt.pv2_ref + 300.0f) {
                    loc2 = mppt.pv2_ref + 300.0f;
                }
                loc0 = 1;
            } else {
                loc2 = mppt.pv2_ref;
                loc0 = 0;
            }
            loc1 = 0;
        } else if (dsp_settings.pv_input_mode == 4) {
            if (var_C012 == 0 && var_C013 == 0) {
                if (mppt.pv1_ref >= dc_meas.bus_v_ref - 200.0f) {
                    loc2 = mppt.pv1_ref;
                    loc1 = 0;
                    loc0 = 0;
                } else {
                    loc1 = 1;
                    loc0 = 1;
                }
            } else if (mppt.pv1_ref < dc_meas.bus_v_ref) {
                if (loc2 < mppt.pv1_ref + 300.0f) {
                    loc2 = mppt.pv1_ref + 300.0f;
                }
                loc1 = 1;
                loc0 = 1;
            } else {
                loc2 = mppt.pv1_ref;
                loc1 = 0;
                loc0 = 0;
            }
        } else if (dsp_settings.pv_input_mode == 5 && (var_CFC8 == 1 || var_CFC8 == 2)) {
            if (var_C012 == 0 && var_C013 == 0) {
                if (mppt.pv1_ref >= mppt.pv2_ref) {
                    if (mppt.pv1_ref < dc_meas.bus_v_ref - 200.0f) {
                        loc1 = 1;
                    } else {
                        loc2 = mppt.pv1_ref;
                        loc1 = 0;
                    }
                    loc0 = 1;
                } else {
                    if (mppt.pv2_ref < dc_meas.bus_v_ref - 200.0f) {
                        loc0 = 1;
                    } else {
                        loc2 = mppt.pv2_ref;
                        loc0 = 0;
                    }
                    loc1 = 1;
                }
            } else if (mppt.pv1_ref >= mppt.pv2_ref) {
                if (mppt.pv1_ref < dc_meas.bus_v_ref - 200.0f) {
                    if (loc2 < mppt.pv1_ref + 300.0f) {
                        loc2 = mppt.pv1_ref + 300.0f;
                    }
                    loc1 = 1;
                } else {
                    loc2 = mppt.pv1_ref;
                    loc1 = 0;
                }
                loc0 = 1;
            } else {
                if (mppt.pv2_ref < dc_meas.bus_v_ref) {
                    if (loc2 < mppt.pv2_ref + 300.0f) {
                        loc2 = mppt.pv2_ref + 300.0f;
                    }
                    loc0 = 1;
                } else {
                    loc2 = mppt.pv2_ref;
                    loc0 = 0;
                }
                loc1 = 1;
            }
            if (var_CF90 == 7 && 0.0f == ac.batt_max_charge_current) {
                loc1 = 0;
                loc0 = 0;
            }
        }
        var_C012 = loc1;
        var_C013 = loc0;
    } else if (dsp_settings.pv_input_mode == 1) {
        if (mppt.pv1_ref >= loc2) {
            loc2 = mppt.pv1_ref;
        }
    } else if (dsp_settings.pv_input_mode == 2) {
        if (mppt.pv2_ref >= loc2) {
            loc2 = mppt.pv2_ref;
        }
    } else if (dsp_settings.pv_input_mode == 5) {
        if (mppt.pv1_ref >= loc2) {
            loc2 = mppt.pv1_ref;
        }
        if (mppt.pv2_ref >= loc2) {
            loc2 = mppt.pv2_ref;
        }
    } else if (dsp_settings.pv_input_mode == 4) {
        if (mppt.pv1_ref >= loc2) {
            loc2 = mppt.pv1_ref;
        }
    } else {
        loc2 = max3f(loc2, mppt.pv1_ref, mppt.pv2_ref);
    }
    DINT;
    if (dsp_settings.run_mode_req == 5 || dsp_settings.run_mode_req == 7) {
        grid_ictl_blk.bus_v_ref = loc2;
    } else {
        grid_ictl_blk.bus_v_ref = dc_meas.bus_v_ref;
    }
    EINT;
}

/* 3EBFC0 */
void pv_voltage_check(void)
{
    unsigned int loc1;
    loc1 = 1200;
    loc1 = cfg.pv_start_voltage;
    dc_meas.pv_v_max = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv1_v : dc_meas.pv2_v;
    if (0 == fault_words.fault_stop1.bit.b4) {
        if (dc_meas.pv_v_max > rating_params.pv_ov_limit) {
            var_CFC1++;
            if (var_CFC1 > 5) {
                var_CFC1 = 0;
                fault_words.fault_stop1.bit.b4 = 1;
            }
        } else {
            var_CFC1 = 0;
        }
    } else if (dc_meas.pv1_v + 150.0f < rating_params.pv_ov_limit && dc_meas.pv2_v + 150.0f < rating_params.pv_ov_limit) {
        var_CFC0++;
        if (var_CFC0 >= 500) {
            fault_words.fault_stop1.bit.b4 = 0;
            var_CFC0 = 0;
        }
    } else {
        var_CFC0 = 0;
    }
    if (var_D747 != 0 && dsp_settings.batt_force_mode == 2) {
        fault_words.x04.bit.b5 = 1;
    } else if (0 == fault_words.x04.bit.b5) {
        if (var_CF90 == 5 || var_CF90 == 7) {
            loc1 = 1050;
        }
        if (dc_meas.pv1_v < (float)loc1 && dc_meas.pv2_v < (float)loc1) {
            var_CFC6++;
            if (var_CFC6 > 50) {
                fault_words.x04.bit.b5 = 1;
                var_CFC6 = 0;
            }
        } else {
            var_CFC6 = 0;
        }
    } else if (dc_meas.pv1_v > dc_meas.bus_v_ref - 100.0f || dc_meas.pv2_v > dc_meas.bus_v_ref - 100.0f) {
        var_CFC2++;
        if (var_CFC2 > 50) {
            var_CFC2 = 0;
            mppt_flags.flags.bit.b14 = 0;
            fault_words.x04.bit.b5 = 0;
        }
    } else {
        var_CFC2 = 0;
        if (!(mppt_flags.flags.all & 0x4000)) {
            if (dc_meas.pv1_v >= (float)cfg.pv_start_voltage || dc_meas.pv2_v >= (float)cfg.pv_start_voltage) {
                if (var_CF90 == 6) {
                    var_CFC3++;
                    if (var_CFC3 > 50) {
                        mppt_flags.flags.bit.b6 = 1;
                        mppt_flags.flags.bit.b14 = 1;
                        var_CFC3 = 0;
                    }
                } else {
                    var_CFC6++;
                    if (var_CFC6 > 50) {
                        fault_words.x04.bit.b5 = 0;
                        var_CFC6 = 0;
                    }
                }
            }
        } else if (var_CF90 == 6) {
            if (dc_meas.pv1_v >= 1050.0f || dc_meas.pv2_v >= 1050.0f) {
                var_CFC5++;
                if (var_CFC5 > 3000) {
                    var_CFC5 = 0;
                    if (dc_meas.pv1_p >= 30000.0f || dc_meas.pv2_p >= 30000.0f) {
                        mppt_flags.flags.bit.b14 = 0;
                        fault_words.x04.bit.b5 = 0;
                    } else {
                        mppt_flags.flags.bit.b14 = 0;
                    }
                }
            } else {
                var_CFC5 = 0;
                mppt_flags.flags.bit.b14 = 0;
                DINT;
                pv_stop_all();
                EINT;
            }
        } else {
            var_CFC5 = 0;
            mppt_flags.flags.bit.b14 = 0;
            fault_words.x04.bit.b5 = 1;
        }
    }
}

/* 3EC125 */
void bus_voltage_check(void)
{
    if (var_CF90 >= 5) {
        if (dc_meas.bus_v > dsp_settings.bus_ov_limit + 200.0f) {
            var_CFC4++;
            if (var_CFC4 >= 5) {
                var_CFC4 = 500;
                fault_words.fault_stop1.bit.b3 = 1;
            }
        } else {
            var_CFC4 = 0;
        }
    }
    if (fault_words.fault_stop1.bit.b3 == 1 && dc_meas.bus_v < dsp_settings.bus_ov_limit - 100.0f) {
        if (var_CFC4 != 0) {
            var_CFC4--;
        } else {
            fault_words.fault_stop1.bit.b3 = 0;
        }
    }
    if (fault_words.fault_grid1.bit.b3 == 1) {
        var_CFD8++;
        if (var_CFD8 > 500) {
            var_CFD8 = 0;
            fault_words.fault_grid1.bit.b3 = 0;
        }
    }
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (dc_meas.bus_v + 300.0f < dc_meas.bus_v_ref) {
            if (var_CFD5 < 50) {
                var_CFD5++;
            } else {
                var_CFD5 = 0;
                os_post(0, 4);
            }
        } else {
            var_CFD5 = 0;
        }
    } else {
        var_CFD5 = 0;
    }
}

/* 3EC1A3 */
void ntc_temp_check(void)
{
    unsigned int loc5;
    float loc4;
    unsigned int loc3;
    float loc2;
    float loc0;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc4 = 2437.0f;
    loc2 = 2437.0f;
    loc0 = loc4 > loc2 ? loc4 : loc2;
    if (0 == fault_words.fault_stop1.bit.b2) {
        if (loc0 > 3350.0f) {
            var_CFD6++;
            if (var_CFD6 > 500) {
                var_CFD6 = 500;
                fault_words.fault_stop1.bit.b2 = 1;
            }
        }
    } else if (var_CFD6 != 0) {
        var_CFD6--;
        if (var_CFD6 == 0) {
            fault_words.fault_stop1.bit.b2 = 0;
        }
    }
    loc4 = ntc_to_temp(loc4);
    loc2 = ntc_to_temp(loc2);
}

/* 3EC1F5 */
void temp_check(void)
{
    if (0 == fault_words.fault_stop1.bit.b7) {
        if (dc_meas.heatsink_temp > rating_params.heatsink_temp_limit) {
            var_CFDB++;
            if (var_CFDB >= 50) {
                var_CFDB = 500;
                fault_words.fault_stop1.bit.b7 = 1;
            }
        }
    } else if (dc_meas.heatsink_temp < rating_params.heatsink_temp_limit - 100.0f) {
        var_CFDB--;
        if (var_CFDB == 0) {
            var_CFDB = 0;
            fault_words.fault_stop1.bit.b7 = 0;
        }
    }
    if (0 == fault_words.fault_stop1.bit.b6) {
        if (dc_meas.charger_temp > rating_params.charger_temp_limit) {
            var_CFDC++;
            if (var_CFDC >= 50) {
                var_CFDC = 500;
                fault_words.fault_stop1.bit.b6 = 1;
            }
        }
    } else if (dc_meas.charger_temp < rating_params.charger_temp_limit - 100.0f) {
        var_CFDC--;
        if (var_CFDC == 0) {
            var_CFDC = 0;
            fault_words.fault_stop1.bit.b6 = 0;
        }
    }
    if (dc_meas.batt_temp > rating_params.batt_temp_limit) {
        var_CFD1++;
        if (var_CFD1 >= 50) {
            var_CFD1 = 500;
        }
    } else if (dc_meas.batt_temp < rating_params.batt_temp_limit - 50.0f) {
        var_CFD1--;
        if (var_CFD1 == 0) {
            var_CFD1 = 0;
        }
    }
}

/* 3EC288 */
void pv_power_limit_update(void)
{
    float v[4];
    float loc4;
    float loc2;
    unsigned int loc1;
    loc1 = 0;
    loc4 = 0.0f;
    loc2 = 0.0f;
    v[0] = rating_params.pv_power_rated;
    v[1] = v[0];
    v[2] = v[1];
    if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
        if (dc_meas.pv_v_max > 5700.0f) {
            loc4 = 24.0f;
        } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage + 400.0f) {
            loc4 = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.2f;
        } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
            loc4 = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.06f;
        }
        limitf(&loc4, 70.0f, 0.0f);
        v[3] = rating_params.pv_power_rated - loc4 * rating_params.pv_power_rated * 0.01f;
    } else {
        v[3] = v[2];
    }
    loc2 = rating_params.pv_power_rated;
    for (loc1 = 0; loc1 < 4; loc1++) {
        if (loc2 > v[loc1]) {
            loc2 = v[loc1];
        }
    }
    rating_params.pv_power_limit = rating_params.pv_power_limit * 0.6f + loc2 * 0.4f;
    limitf(&rating_params.pv_power_limit, rating_params.pv_power_rated, rating_params.pv_power_rated * 0.1f);
}

/* 3EC354 */
void bus_voltage_filter(void)
{
    float loc0;
    loc0 = 0.0f;
    var_CFEA = var_CFEA * 0.5f + dc_meas.bus_v * 0.5f;
    limitf(&var_CFEA, 5700.0f, 3000.0f);
    loc0 = (float)(int)var_C00B / var_CFEA;
    DINT;
    eps_vctl_blk.mod_gain = loc0;
    grid_ictl_blk.mod_gain = eps_vctl_blk.mod_gain;
    EINT;
}

/* 3EC38F */
void pv_short_check(void)
{
    if (dc_meas.pv1_v < 300.0f && dc_meas.pv1_i_raw > 300.0f) {
        if (var_CFD3 < 5) {
            var_CFD3++;
        } else {
            fault_words.fault_stop1.bit.b14 = 1;
            var_CFD3 = 0;
        }
    } else if (dc_meas.pv1_v > 1200.0f) {
        fault_words.fault_stop1.bit.b14 = 0;
        var_CFD3 = 0;
    }
    if (dc_meas.pv2_v < 300.0f && dc_meas.pv2_i_raw > 300.0f) {
        if (var_CFD2 < 5) {
            var_CFD2++;
        } else {
            fault_words.fault_stop1.bit.b15 = 1;
            var_CFD2 = 0;
        }
    } else if (dc_meas.pv2_v > 1200.0f) {
        fault_words.fault_stop1.bit.b15 = 0;
        var_CFD2 = 0;
    }
}

/* 3EC3E6 */
void pv_power_limit_flags(void)
{
    if (var_CF90 >= 5) {
        if (0 == mppt_flags.flags.bit.b0) {
            if (dc_meas.pv_p > rating_params.pv_power_limit) {
                var_CFDA++;
                if (var_CFDA > 25) {
                    var_CFDA = 0;
                    mppt_flags.flags.bit.b0 = 1;
                }
            }
        } else if (dc_meas.pv_p < rating_params.pv_power_limit) {
            mppt_flags.flags.bit.b0 = 0;
        }
        if (0 == mppt_flags.flags.bit.b1) {
            if (dc_meas.pv_p > rating_params.pv_power_limit) {
                var_CFD4++;
                if (var_CFD4 > 25) {
                    var_CFD4 = 0;
                    mppt_flags.flags.bit.b1 = 1;
                }
            }
        } else if (dc_meas.pv_p < rating_params.pv_power_limit) {
            mppt_flags.flags.bit.b1 = 0;
        }
    } else {
        var_CFDA = 0;
        var_CFD4 = 0;
    }
}

/* 3EC436 */
void pv_iso_offset(void)
{
    float loc0;
    loc0 = dc_acc.iso * dc_acc.inv_n;
    if (ac.grid_v_cal > 1200.0f) {
        var_CFEC = loc0 - 6.6226454f;
        if (var_CFEC < 0.0f) {
            var_CFEC = 0.0f;
        }
        var_CF8F.bit.b6 = 1;
    } else {
        var_CFEC = loc0;
        var_CF8F.bit.b6 = 0;
    }
}

/* 3EC46B */
void meas_aux_f16(void)
{
    dc_meas.aux_f16 = dc_acc.aux * dc_acc.inv_n;
    var_C00A = (int)dc_meas.aux_f16;
    ac.aux_f16_k = dc_meas.aux_f16 * 0.001f;
}

/* 3EC48E */
void meas_pv(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    dc_meas.pv1_v_raw = dc_acc.pv1_v * dc_acc.inv_n;
    dc_meas.pv2_v_raw = dc_acc.pv2_v * dc_acc.inv_n;
    if (cfg.cal_pv1_v >= 870 && cfg.cal_pv1_v <= 1178) {
        loc2 = (float)cfg.cal_pv1_v * 0.0009765625f;
    } else {
        loc2 = 1.0f;
    }
    if (cfg.cal_pv2_v >= 870 && cfg.cal_pv2_v <= 1178) {
        loc0 = (float)cfg.cal_pv2_v * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    dc_meas.pv1_v = dc_meas.pv1_v_raw * loc2;
    dc_meas.pv2_v = dc_meas.pv2_v_raw * loc0;
    DINT;
    meas_avg.pv1_v_k = loc2;
    meas_avg.pv2_v_k = loc0;
    EINT;
    dc_meas.pv_v_max = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv1_v : dc_meas.pv2_v;
    dc_meas.pv_v_min = dc_meas.pv1_v > dc_meas.pv2_v ? dc_meas.pv2_v : dc_meas.pv1_v;
    dc_meas.pv1_i_raw = dc_acc.pv1_i * dc_acc.inv_n;
    dc_meas.pv2_i_raw = dc_acc.pv2_i * dc_acc.inv_n;
    limitu(&cfg.cal_pv1_i, 1178, 870);
    dc_meas.pv1_i = (float)cfg.cal_pv1_i * dc_meas.pv1_i_raw * 0.0009765625f;
    limitu(&cfg.cal_pv2_i, 1178, 870);
    dc_meas.pv2_i = (float)cfg.cal_pv2_i * dc_meas.pv2_i_raw * 0.0009765625f;
    if (dc_meas.pv1_i_raw < 0.0f) {
        dc_meas.pv1_i_raw = 0.0f;
    }
    if (dc_meas.pv2_i_raw < 0.0f) {
        dc_meas.pv2_i_raw = 0.0f;
    }
    if (dc_meas.pv1_i < 0.0f) {
        dc_meas.pv1_i = 0.0f;
    }
    if (dc_meas.pv2_i < 0.0f) {
        dc_meas.pv2_i = 0.0f;
    }
    if (dc_meas.pv1_v < 100.0f && dc_meas.pv1_i_raw < 30.0f) {
        dc_meas.pv1_v_raw = 0.0f;
        dc_meas.pv1_i_raw = 0.0f;
        dc_meas.pv1_v = 0.0f;
        dc_meas.pv1_i = 0.0f;
    }
    if (dc_meas.pv2_v < 100.0f && dc_meas.pv2_i_raw < 30.0f) {
        dc_meas.pv2_v_raw = 0.0f;
        dc_meas.pv2_i_raw = 0.0f;
        dc_meas.pv2_v = 0.0f;
        dc_meas.pv2_i = 0.0f;
    }
}

/* 3EC599 */
void meas_pv_power(void)
{
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc6 = dc_meas.pv1_v * dc_meas.pv1_i_raw;
    loc4 = dc_meas.pv2_v * dc_meas.pv2_i_raw;
    dc_meas.pv1_p_filt = dc_meas.pv1_p_filt * 0.6f + loc6 * 0.4f;
    dc_meas.pv2_p_filt = dc_meas.pv2_p_filt * 0.6f + loc4 * 0.4f;
    loc2 = dc_meas.pv1_p_filt * 0.0009765625f;
    loc0 = dc_meas.pv2_p_filt * 0.0009765625f;
    limitu(&cfg.cal_pv1_p, 1178, 870);
    loc2 = (float)cfg.cal_pv1_p * loc2;
    limitu(&cfg.cal_pv2_p, 1178, 870);
    loc0 = (float)cfg.cal_pv2_p * loc0;
    dc_meas.pv1_p = loc2;
    dc_meas.pv2_p = loc0;
    dc_meas.pv_p = loc0 + dc_meas.pv1_p;
}

/* 3EC622 */
void meas_bus_voltage(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc2 = dc_acc.bus_v * dc_acc.inv_n;
    if (cfg.cal_bus_v >= 870 && cfg.cal_bus_v <= 1178) {
        loc0 = (float)cfg.cal_bus_v * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    dc_meas.bus_v = loc2 * loc0;
    DINT;
    meas_avg.bus_v_k = loc0;
    EINT;
}

/* 3EC65B */
float ntc_to_temp(float a1)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = a1;
    if (loc0 < 408.0f) {
        loc2 = 1451.0f - loc0 * 1.1098633f;
        return loc2;
    } else if (loc0 < 528.0f) {
        loc2 = 1344.0f - loc0 * 0.84375f;
        return loc2;
    } else if (loc0 < 685.0f) {
        loc2 = 1242.0f - loc0 * 0.6464844f;
        return loc2;
    } else if (loc0 < 885.0f) {
        loc2 = 1146.0f - loc0 * 0.5053711f;
        return loc2;
    } else if (loc0 < 1134.0f) {
        loc2 = 1059.0f - loc0 * 0.40600586f;
        return loc2;
    } else if (loc0 < 1429.0f) {
        loc2 = 987.0f - loc0 * 0.3413086f;
        return loc2;
    } else if (loc0 < 1760.0f) {
        loc2 = 933.0f - loc0 * 0.30273438f;
        return loc2;
    } else if (loc0 < 2106.0f) {
        loc2 = 909.0f - loc0 * 0.2890625f;
        return loc2;
    } else if (loc0 < 2437.0f) {
        loc2 = 933.0f - loc0 * 0.3005371f;
        return loc2;
    } else if (loc0 < 2959.0f) {
        loc2 = 1133.0f - loc0 * 0.3828125f;
        return loc2;
    } else {
        return 0.0f;
    }
}

/* 3EC74D */
void meas_init(void)
{
    memset(&dc_acc_isr, 0, sizeof(dc_acc_isr));
    memset(&dc_acc, 0, sizeof(dc_acc));
    memset(&mppt, 0, sizeof(mppt));
    memset(&mppt_flags, 0, sizeof(mppt_flags));
    mppt.v_step = 30.0f;
    mppt.p_hyst = 30000.0f;
    mppt.pv1_sweep_steps = 50;
    mppt.pv2_sweep_steps = 50;
    mppt_flags.flags.bit.b8 = 1;
    mppt_flags.flags.bit.b9 = 1;
    mppt_flags.flags.bit.b6 = 1;
    dc_acc.n = 384;
    dc_acc_isr.n = 384;
}

/* 3EC77C */
void eps_bus_voltage_check(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_CF90 == 7 || var_CF90 == 8) {
        loc0 = 1.4142135f * rating_params.grid_v_nominal;
        if (dc_meas.bus_v < loc0 * 0.79f) {
            var_CFCE++;
            if (var_CFCE >= 150) {
                var_CFCE = 0;
                fault_words.x02.bit.b11 = 1;
            }
        } else {
            var_CFCE = 0;
        }
        if (dc_meas.bus_v < loc0 * 0.75f) {
            var_CFD0++;
            if (var_CFD0 >= 5) {
                var_CFD0 = 0;
                fault_words.x02.bit.b11 = 1;
            }
        } else {
            var_CFD0 = 0;
        }
        if (dc_meas.bus_v < dc_meas.hv_v + 200.0f) {
            var_CFCF++;
            if (var_CFCF >= 50) {
                var_CFCF = 0;
                fault_words.x02.bit.b11 = 1;
            }
        } else {
            var_CFCF = 0;
        }
    } else {
        var_CFD0 = 0;
        var_CFCE = 0;
        var_CFCF = 0;
    }
}

/* 3EC7F0 */
void iso_fault_clear(void)
{
    if (fault_words.fault_stop1.bit.b1 == 1) {
        var_CFD9++;
        if (var_CFD9 > 3000) {
            var_CFD9 = 0;
            var_D601.bit.b5 = 0;
            fault_words.fault_stop1.bit.b1 = 0;
        }
    }
}
