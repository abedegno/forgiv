// cflags: -Ooff
#include "app.h"

/* 3EB673 */
void arm_page6(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_power = loc1;
        limitu(&cfg.cal_power, 1178, 870);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_batt_v = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 1) {
            bms_request.pending = 1;
            var_D44A = var_CC40[21] & 255;
            var_D44B = var_CC40[22] & 255;
            var_D44C = var_CC40[23] & 255;
            var_D44D = var_CC40[24] & 255;
            bms_request.x00 = var_CC40[25] & 255;
            bms_request.x01 = var_CC40[26] & 255;
        }
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.cal_d819 = loc1;
        limitu(&cfg.cal_d819, 1178, 870);
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.ofr_delay = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.q_pt1_tau = loc1;
        break;
    case 34:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.power_ramp_rate = loc1;
        limitu(&cfg2.power_ramp_rate, 30000, 10);
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg.ofr_recover_delay = loc1;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 1) {
            var_D602.bit.b0 = loc1;
        }
        break;
    case 39:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 1) {
            var_D602.bit.b2 = loc1;
        }
        break;
    case 40:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 <= 4) {
            cfg.pv_mode_cfg = loc1;
        }
        break;
    case 41:
        loc0 += var_CC40[loc2++] << 8 & 0xff00;
        loc0 += var_CC40[loc2] & 255;
        break;
    }
}

/* 3EB80F */
void arm_page7(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.power_ramp_rate_reconnect = loc1;
        limitu(&cfg2.power_ramp_rate_reconnect, 30000, 10);
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (loc1 <= 2500 && var_CF90 < 4) {
            rating_params.grid_v_nominal = (float)loc1;
        }
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        rating_params.batt_chg_power_max = (float)(unsigned long)(loc1 * 10);
        limitf(&rating_params.batt_chg_power_max, 60000.0f, 10000.0f);
        rating_params.batt_dis_power_max = 3000.0f + rating_params.batt_chg_power_max;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        ac.batt_max_charge_current = (float)(unsigned long)(loc1 * 100);
        limitf(&ac.batt_max_charge_current, 8000.0f, 1000.0f);
        break;
    case 16:
        loc1 = var_CC40[loc2] & 255;
        dsp_settings.charge_target_soc_now = loc1;
        limitu(&dsp_settings.charge_target_soc_now, 100, 20);
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 > 200) {
            loc1 = 200;
        }
        dsp_settings.grid_import_amps = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        dsp_settings.x04 = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 0);
        rating_params.force_charge_pct = (float)loc1;
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 0);
        rating_params.force_discharge_pct = (float)loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.fast_trip_v_low_set = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        cfg2.fast_trip_v_high_set = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        loc0 = loc1 & 1;
        var_D600.bit.b6 = (loc1 & 64) >> 6;
        if (var_D749 == 1 || var_D307.bit.b3 == 1 || var_D601.bit.b6 == 1) {
            loc0 = 0;
        } else {
            loc0 = 1;
        }
        DINT;
        var_D600.bit.b14 = 1;
        var_D600.bit.b9 = loc0;
        EINT;
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        cfg2.sched_window = loc1;
        break;
    case 29:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_C011 = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2] & 255;
        if (var_D747 != 0) {
            loc1 = 0;
        }
        cfg2.enable_charge_target = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 > 100) {
            loc1 = 100;
        }
        cfg2.charge_target_soc = loc1;
        break;
    }
}
