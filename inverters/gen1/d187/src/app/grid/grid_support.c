// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int var_CE02 = 0;
unsigned int var_CDFD = 0;
unsigned int var_CE00 = 0;
unsigned int var_CDFB = 0;
unsigned int var_CDFC = 0;
unsigned int var_CE01 = 0;
unsigned int var_CDFE = 0;
unsigned int var_CDFF = 0;
unsigned int var_CDD3 = 0;
unsigned int var_CDD2 = 0;
unsigned int var_CDD5 = 0;
unsigned int var_CDD4 = 0;
unsigned int var_CDCF;
unsigned int var_CDCE;
unsigned int var_CDD1;
unsigned int var_CDD0;
unsigned int var_CDDB = 0;
unsigned int var_CDDA = 0;
unsigned int var_CDF1 = 0;
unsigned int var_CDDC = 0;
unsigned int var_CDD7 = 0;
unsigned int var_CDD6 = 0;
unsigned int var_CDD9 = 0;
unsigned int var_CDD8 = 0;
unsigned int var_CDC0 = 0;
unsigned int var_CDC2 = 0;
unsigned int var_CDC3 = 0;
unsigned int var_CDC5 = 0;
unsigned int var_CDC4 = 0;
unsigned int var_CDC1 = 0;
unsigned int var_CDC6 = 0;
unsigned int var_CDCB;
unsigned int var_CDCA;
unsigned int var_CDCD = 0;
unsigned int var_CDC8 = 0;
unsigned int var_CDC7 = 0;
unsigned int var_CDCC = 0;
unsigned int var_CDC9 = 0;
unsigned int var_CDF0 = 0;
unsigned int var_CDF8 = 0;
unsigned int var_CDF2 = 0;
unsigned int var_CDED = 0;
unsigned int var_CDEC = 0;
unsigned int var_CDF6 = 0;
unsigned int var_CDF5 = 0;
unsigned int var_CDE2 = 0;
unsigned int var_CDE1 = 0;
unsigned int var_CDE9 = 0;
unsigned int var_CDE3 = 0;
unsigned int var_CDDD = 0;
unsigned int var_CDE0 = 0;
unsigned int var_CDDF = 0;
unsigned int var_CDE8 = 0;
unsigned int var_CDEB = 0;
unsigned int var_CDEA = 0;
unsigned int var_CDE5 = 0;
unsigned int var_CDE4 = 0;
unsigned int var_CDE7 = 0;
unsigned int var_CDE6 = 0;
unsigned int var_CDDE = 0;
unsigned int var_CDF3 = 0;
unsigned int var_CDF4 = 0;
unsigned int var_CDF9 = 0;
unsigned int var_CDFA = 0;
unsigned int var_CDF7 = 0;
unsigned int var_CDEE = 0;
unsigned int var_CDEF = 0;
float var_CE5E = 0;
float var_CE60 = 0;
float var_CE66 = 0;
float var_CE68 = 0;
float var_CE62 = 0;
float var_CE64 = 0;
float var_CE04 = 0;
float var_CE28 = 1.0f;
float var_CE1A = 0;
float var_CE22 = 0;
float var_CE2E = 0;
float var_CE20 = 0;
float var_CE1E = 1.0f;
float var_CE1C = 0;
float var_CE2A = 1.0f;
float var_CE2C = 0;
float var_CE24 = 0;
float var_CE26 = 0;
float var_CE0A = 0;
float var_CE08 = 0;
float var_CE06 = 0;
float var_CE14 = 0;
float var_CE12 = 0;
float var_CE18 = 0;
float var_CE0E = 0;
float var_CE0C = 0;
float var_CE16 = 0;
float var_CE10 = 0;
float var_CE50 = 0;
float var_CE4C = 0;
float var_CE4E = 0;
float var_CE4A = 0;
float var_CE46 = 0;
float var_CE48 = 0;
float var_CE5C = 0;
float var_CE58 = 0;
float var_CE5A = 0;
float var_CE56 = 0;
float var_CE52 = 0;
float var_CE3A = 0;
float var_CE36 = 0;
unsigned long var_CE38 = 0;
float var_CE34 = 0;
float var_CE30 = 0;
float var_CE32 = 0;
float var_CE54 = 0;
float var_CE42 = 0;
float var_CE44 = 0;
float var_CE40 = 0;
float var_CE3C = 0;
float var_CE3E = 0;
struct fast_trip_t fast_trip;
struct rocof_det_t rocof_det;
struct autotest_t autotest;
struct freq_resp_t freq_resp;
unsigned int var_CEC0[200] = {2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300};
/* ebss-end */

/* 3E8004 */
void app_entry(void)
{
    start();
}

/* 3E8008 */
void task4(void)
{
    unsigned long loc0;
    var_CDC3 = 0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x1) {
            ctl_timers_tick();
            grid_v_10min_update();
            grid_volt_protect();
            grid_freq_protect();
            rcmu_step();
            dci_control();
            grid_v_fast_trip();
            autotest_run();
            reactive_power_update();
            power_limits_update();
            freq_resp_reset();
        }
    }
}

/* 3E8029 */
void ctl_timers_tick(void)
{
    if (var_CDC3 < 500) {
        var_CDC3++;
    } else {
        var_CDC3 = 500;
    }
    if (autotest.x00 == 2) {
        autotest.x03 += 20;
    }
    if (ofr_it.delay_run == 1) {
        var_CDC0 += 20;
        if (var_CDC0 >= cfg.ofr_delay) {
            ofr_it.delay_done = 1;
        }
    } else {
        ofr_it.delay_done = 0;
        var_CDC0 = 0;
    }
}

/* 3E8053 */
float active_power_rate_limit(void)
{
    if (cfg2.active_power_rate > 100) {
        cfg2.active_power_rate = 100;
    }
    var_CE58 = (float)cfg2.active_power_rate * rating_params.rated_ac_power * 0.01f;
    if ((var_D1C8 == 3 || var_D1C8 == 12 || var_D1C8 == 8) && var_D602.bit.b8 == 1) {
        if (var_CE58 - power_limits.x18 > 500.0f) {
            var_CE58 = power_limits.x18 + 500.0f;
        } else if (power_limits.x18 - var_CE58 > 0.0f && power_limits.x18 - 500.0f > var_CE58) {
            var_CE58 = power_limits.x18 - 500.0f;
        }
    } else if ((var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) && (var_D600.bit.b4 == 1 || cfg.q_mode == 2 || cfg.q_mode == 6) && var_D602.bit.b8 == 1) {
        rate_limit(&var_CE58, power_limits.x18, 400.0f, -400.0f);
    } else if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        if (var_CF90 == 6) {
            rate_limit(&var_CE58, power_limits.x18, 3.0f, -3.0f);
        } else {
            rate_limit(&var_CE58, power_limits.x18, rating_params.rated_ac_power * 0.0001f, -rating_params.rated_ac_power * 0.0001f);
        }
    } else if (var_D1C8 == 7) {
        rate_limit(&var_CE58, power_limits.x18, (float)cfg2.power_ramp_rate_reconnect * rating_params.rated_ac_power * 3.333e-07f, -(float)cfg2.power_ramp_rate_reconnect * rating_params.rated_ac_power * 3.333e-07f);
    } else {
        rate_limit(&var_CE58, power_limits.x18, 500.0f, -500.0f);
    }
    limitf(&var_CE58, rating_params.rated_ac_power, 0.0f);
    power_limits.x18 = var_CE58;
    return var_CE58;
}

/* 3E8170 */
float p_limit_by_q(void)
{
    if (fabsf(q_ref.q_setpoint) < fabsf(rating_params.rated_ac_power)) {
        var_CE64 = sqrt((rating_params.rated_ac_power + 0.0f) * (rating_params.rated_ac_power + 0.0f) - q_ref.q_setpoint * q_ref.q_setpoint);
    } else {
        var_CE64 = rating_params.rated_ac_power;
    }
    return var_CE64;
}

/* 3E81A9 */
float ofr_power_limit(void)
{
    float loc8;
    unsigned int loc7;
    float loc6;
    unsigned int loc5;
    float loc4;
    unsigned int loc3;
    float loc2;
    unsigned int loc1;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc1 = 0;
    ac.grid_freq_f = (float)(unsigned long)(var_D19B - 1);
    loc8 = (float)cfg.ofr_start_freq;
    if (var_CF90 == 5 && var_D602.bit.b3 == 1) {
        if (var_D1C8 == 7 || var_D1C8 == 3 || var_D1C8 == 8 || var_D1C8 == 12 || var_D1C8 == 2 || var_D1C8 == 15 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11 || var_D1C8 == 16 || var_D1C8 == 17) {
            loc1 = cfg.f_ac_high_out;
            if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
                loc6 = (float)cfg.ofr_recover_freq;
                loc2 = (float)cfg.ofr_droop * 0.0001f;
                loc4 = 0.0000305f;
            } else if (var_D1C8 == 7) {
                loc6 = loc8;
                loc2 = (float)cfg.ofr_droop * 0.0001f;
                loc4 = 0.0000305f;
            } else if (var_D1C8 == 3) {
                if (dsp_settings.grid_60hz == 1) {
                    loc6 = 6015.0f;
                    cfg.ofr_recover_delay = 3750;
                } else {
                    loc6 = 5015.0f;
                    cfg.ofr_recover_delay = 15150;
                }
                loc2 = 0.0049f;
                loc4 = 0.000055f;
            } else if (var_D1C8 == 8 || var_D1C8 == 12) {
                if (dsp_settings.grid_60hz == 1) {
                    loc6 = 6020.0f;
                    cfg.ofr_recover_delay = 0;
                } else {
                    loc6 = 5020.0f;
                    cfg.ofr_recover_delay = 0;
                }
                if (var_D1C8 == 12) {
                    loc2 = 0.0055f;
                } else {
                    loc2 = 0.0019f;
                }
                loc4 = 0.00003f;
            } else {
                loc6 = loc8;
                cfg.ofr_recover_delay = 15150;
                loc2 = 0.004f;
                loc4 = 0.00003f;
            }
            if (ac.grid_freq_f >= loc8 && ac.grid_freq_f <= (float)loc1) {
                if (var_CDE3 == 0) {
                    var_CDDF++;
                    if (var_CDDF > cfg.ofr_delay) {
                        var_CDDF = 0;
                        var_CDE3 = 1;
                        var_CDE1 = 1;
                        var_CE5A = ac.active_p_filt;
                        if (var_CE5A > rating_params.rated_ac_power) {
                            var_CE5A = rating_params.rated_ac_power;
                        }
                        var_CE54 = var_CE5A;
                        var_CE52 = var_CE54;
                    } else {
                        var_CE52 = power_limits.out_power_limit;
                        if (var_CE52 > rating_params.rated_ac_power) {
                            var_CE52 = rating_params.rated_ac_power;
                        }
                        var_CE54 = var_CE52;
                    }
                } else if (var_D1C8 == 8 || var_D1C8 == 12) {
                    var_CE52 = var_CE5A - rating_params.rated_ac_power * loc2 * (ac.grid_freq_f - loc8);
                } else {
                    var_CE52 = var_CE5A - var_CE5A * loc2 * (ac.grid_freq_f - loc8);
                }
                if (var_D1C8 == 3 || (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) && var_D602.bit.b2 == 1) {
                    var_CE56 = var_CE52 > var_CE54 ? var_CE54 : var_CE52;
                    if (var_CE54 > var_CE52) {
                        var_CE54 = var_CE52;
                    }
                } else {
                    var_CE56 = var_CE52;
                }
                var_CDE9 = 0;
            } else if (ac.grid_freq_f >= loc6 && ac.grid_freq_f < loc8) {
                var_CDE9 = 0;
                if (var_D1C8 != 2 && var_D1C8 != 13 && var_D1C8 != 9 && var_D1C8 != 11 || var_D602.bit.b2 != 1) {
                    var_CDE3 = 0;
                    var_CDE1 = 0;
                    var_CE56 = rating_params.rated_ac_power;
                }
            } else if (ac.grid_freq_f < loc6 && ac.grid_freq_f > (float)cfg.f_ac_low_out) {
                if (var_CDE3 == 0 || !(var_D602.all & 0x4) && (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11)) {
                    var_CDE3 = 0;
                    var_CDE1 = 0;
                    var_CE56 = rating_params.rated_ac_power;
                } else if ((var_D1C8 == 7 || var_D1C8 == 15 || var_D1C8 == 16 || var_D1C8 == 17) && var_CDE1 == 1) {
                    var_CDE1 = 0;
                    var_CE56 = var_CE54;
                } else {
                    var_CDE9++;
                    if (var_CDE9 > cfg.ofr_recover_delay) {
                        var_CDE9 = cfg.ofr_recover_delay;
                        var_CE56 += rating_params.rated_ac_power * loc4;
                        if (var_CE56 >= var_CE5A) {
                            var_CDE1 = 0;
                        }
                        if (var_CE56 > rating_params.rated_ac_power) {
                            var_CDE3 = 0;
                            var_CE56 = rating_params.rated_ac_power;
                        }
                    }
                }
            } else {
                var_CE56 = rating_params.rated_ac_power;
                var_CE5A = rating_params.rated_ac_power;
                var_CDE9 = 0;
                var_CDE3 = 0;
                var_CDE1 = 0;
                var_CE52 = 0.0f;
            }
        } else if (var_D1C8 == 4) {
            cfg.ofr_recover_delay = 15150;
            if (ac.grid_freq_f >= (float)cfg.ofr_start_freq && ac.grid_freq_f < (float)cfg.f_ac_high_in) {
                var_CDDE = 0;
                var_CDE9 = 0;
                var_CDE0 = var_CDE2;
                var_CDE2 = 1;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    ofr_it.delay_run = 1;
                    if (ofr_it.delay_done == 1) {
                        if (var_CDE3 == 0) {
                            var_CDE3 = 1;
                            var_CE5A = ac.active_p_filt;
                            if (var_CE5A > rating_params.rated_ac_power) {
                                var_CE5A = rating_params.rated_ac_power;
                            }
                        } else if (cfg2.ofr_it_param >= 20 && cfg2.ofr_it_param <= 50) {
                            var_CE54 = var_CE56;
                            var_CE52 = var_CE5A - var_CE5A * (ac.grid_freq_f - loc8) * 0.0077f;
                            if (var_CE52 < var_CE54) {
                                var_CE56 = var_CE52;
                            }
                        } else {
                            var_CE56 = power_limits.out_power_limit;
                        }
                    }
                }
            } else if (ac.grid_freq_f > (float)cfg.f_ac_low_in && ac.grid_freq_f < (float)cfg.ofr_start_freq) {
                var_CDDE = 0;
                var_CDE0 = var_CDE2;
                var_CDE2 = 2;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    ofr_it.delay_run = 0;
                    if (var_CDE3 == 0) {
                        var_CE56 = rating_params.rated_ac_power;
                    } else if (ac.grid_freq_f >= 4990.0f && ac.grid_freq_f <= 5010.0f) {
                        var_CDE9++;
                        if (var_CDE9 > cfg.ofr_recover_delay) {
                            var_CDE9 = cfg.ofr_recover_delay;
                            if (var_CE56 < var_CE5A + 500.0f) {
                                var_CE56 += var_CE5A * 0.000062f;
                            } else {
                                var_CE56 += rating_params.rated_ac_power * (float)cfg2.power_ramp_rate_reconnect * 6.2e-07f;
                            }
                            if (var_CE56 > rating_params.rated_ac_power) {
                                var_CE56 = rating_params.rated_ac_power;
                                var_CDE3 = 0;
                            }
                        }
                    }
                }
            } else {
                var_CE56 = rating_params.rated_ac_power;
                var_CDE0 = var_CDE2;
                var_CDE2 = 3;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    ofr_it.delay_run = 0;
                    if (var_CDDE < 30) {
                        var_CDDE++;
                    } else {
                        var_CDE3 = 0;
                        var_CDDE = 0;
                        var_CE52 = 0.0f;
                        var_CE54 = 0.0f;
                    }
                }
            }
        } else {
            var_CE56 = rating_params.rated_ac_power;
        }
    } else {
        ofr_it.delay_run = 0;
        var_CDE3 = 0;
        var_CDE2 = 0;
        var_CDE9 = 0;
        var_CDE1 = 0;
        var_CE5A = rating_params.rated_ac_power;
        var_CE56 = rating_params.rated_ac_power;
    }
    limitf(&var_CE56, rating_params.rated_ac_power, 0.0f);
    return var_CE56;
}

/* 3E857E */
void freq_response_it(float a1)
{
    if (dsp_settings.batt_force_mode == 1) {
        freq_resp.x00 = 4980;
    } else {
        freq_resp.x00 = 4960;
    }
    freq_resp.x06 = 4910;
    freq_resp.x0A = cfg.ofr_start_freq;
    freq_resp.x10 = 5150;
    if (var_CF90 == 6 && var_D602.bit.b12 == 1) {
        if (a1 < (float)freq_resp.x00) {
            if (freq_resp.x07 == 0) {
                var_CDE4++;
                if (var_CDE4 > freq_resp.x01) {
                    var_CDE4 = 0;
                    freq_resp.x07 = 1;
                    var_CE62 = ac.active_p_filt + 2000.0f;
                    var_CE68 = var_CE62;
                    freq_resp.x08 = (rating_params.batt_chg_power_max - var_CE62) / 15500.0f;
                    var_CE5C = (float)freq_resp.x00;
                    var_CE66 = (float)freq_resp.x06;
                }
            } else {
                var_CE5E = var_CE68;
                var_CE68 = var_CE62 + (rating_params.batt_chg_power_max - var_CE62) * ((var_CE5C - a1) / (var_CE5C - var_CE66));
                limitf(&var_CE68, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
                if (var_CE68 < var_CE5E) {
                    var_CE68 = var_CE5E;
                }
            }
        } else if (freq_resp.x07 == 0) {
            freq_resp.x08 = 0.0f;
            var_CDE4 = 0;
            var_CDE5 = 0;
            var_CE5E = 0.0f;
        } else if (fabsf(a1 - 5000.0f) < 20.0f) {
            var_CDE5++;
            if (var_CDE5 > 19500) {
                var_CDE5 = 19500;
                var_CE68 = var_CE68 - freq_resp.x08;
                if (var_CE68 <= var_CE62) {
                    var_CE68 = var_CE62;
                    freq_resp.x07 = 0;
                }
            }
        } else if (a1 - 20.0f > 5000.0f) {
            freq_resp.x07 = 0;
            var_CDE5 = 0;
        } else {
            var_CDE5 = 0;
        }
    } else {
        freq_resp.x07 = 0;
        freq_resp.x08 = 0.0f;
        var_CDE4 = 0;
        var_CDE5 = 0;
        var_CE68 = 0.0f;
        var_CE5E = 0.0f;
    }
    if (var_CF90 == 6 && var_D602.bit.b3 == 1) {
        if (a1 > (float)freq_resp.x0A) {
            if (freq_resp.x11 == 0) {
                var_CDD4++;
                if (var_CDD4 > freq_resp.x0B) {
                    var_CDD4 = 0;
                    freq_resp.x11 = 1;
                    var_CE62 = ac.active_p_filt + 2000.0f;
                    var_CE42 = var_CE62;
                    freq_resp.x12 = (rating_params.batt_chg_power_max + var_CE62) / 15500.0f;
                    var_CE4E = (float)freq_resp.x0A;
                    var_CE3C = (float)freq_resp.x10;
                }
            } else {
                var_CE40 = var_CE42;
                var_CE42 = var_CE62 - (rating_params.batt_chg_power_max + var_CE62) * (a1 - var_CE4E) / (var_CE3C - var_CE4E);
                limitf(&var_CE42, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
                if (var_CE42 > var_CE40) {
                    var_CE42 = var_CE40;
                }
            }
        } else if (freq_resp.x11 == 0) {
            freq_resp.x12 = 0.0f;
            var_CDD4 = 0;
            var_CDD2 = 0;
            var_CE40 = 0.0f;
        } else if (fabsf(a1 - 5000.0f) < 20.0f) {
            var_CDD2++;
            if (var_CDD2 > 15000) {
                var_CDD2 = 16000;
                var_CE42 += freq_resp.x12;
                if (var_CE42 >= var_CE62) {
                    var_CE42 = var_CE62;
                    freq_resp.x11 = 0;
                }
            }
        } else if (a1 + 20.0f < 5000.0f) {
            freq_resp.x11 = 0;
            var_CE42 = 0.0f;
        } else {
            var_CDD2 = 0;
        }
    } else {
        freq_resp.x11 = 0;
        freq_resp.x12 = 0.0f;
        var_CDD4 = 0;
        var_CDD2 = 0;
        var_CE42 = 0.0f;
        var_CE40 = 0.0f;
    }
    if (var_CF90 == 6) {
        if (ac.grid_v > 2530.0f) {
            if (freq_resp.x14 == 0) {
                freq_resp.x14 = 1;
                var_CE62 = ac.active_p_filt;
                var_CE3A = ac.active_p_filt;
                var_CE44 = rating_params.batt_chg_power_max * 0.01f;
                var_CE3E = -rating_params.batt_chg_power_max * 0.85f;
                var_CDDD = 70;
                var_CDE7 = dsp_settings.batt_force_mode;
            } else {
                if (var_CDE7 != (unsigned long)dsp_settings.batt_force_mode) {
                    freq_resp.x14 = 0;
                } else {
                    var_CDD3++;
                    if (var_CDD3 >= var_CDDD) {
                        var_CDD3 = 0;
                        var_CE3A = var_CE3A - var_CE44;
                        if (var_CE3A < var_CE3E) {
                            var_CE3A = var_CE3E;
                        }
                    }
                }
                var_CDE7 = dsp_settings.batt_force_mode;
            }
        } else if (freq_resp.x14 == 0) {
            var_CE3A = 0.0f;
            var_CE3E = 0.0f;
            var_CE44 = 0.0f;
            var_CDDD = 0;
        } else {
            var_CDD3++;
            if (var_CDD3 >= var_CDDD) {
                var_CDD3 = 0;
                var_CE3A += var_CE44;
                if (var_CE3A > var_CE62) {
                    var_CE3A = var_CE62;
                    freq_resp.x14 = 0;
                }
            }
        }
    } else {
        freq_resp.x14 = 0;
        var_CE3A = 0.0f;
        var_CE3E = 0.0f;
        var_CE44 = 0.0f;
        var_CDDD = 0;
    }
    if (freq_resp.x14 == 1) {
        freq_resp.x16 = var_CE3A;
    } else if (freq_resp.x07 == 1) {
        freq_resp.x16 = var_CE68;
    } else if (freq_resp.x11 == 1) {
        freq_resp.x16 = var_CE42;
    } else {
        freq_resp.x16 = rating_params.batt_chg_power_max;
    }
    limitf(&freq_resp.x16, rating_params.batt_chg_power_max, -rating_params.batt_chg_power_max);
}

/* 3E888F */
void freq_resp_reset(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 4) {
            freq_response_it(ac.grid_freq_f);
        } else {
            freq_resp.x07 = 0;
            freq_resp.x11 = 0;
            freq_resp.x14 = 0;
            freq_resp.x16 = 0.0f;
        }
    } else {
        freq_resp.x07 = 0;
        freq_resp.x11 = 0;
        freq_resp.x14 = 0;
        freq_resp.x16 = 0.0f;
    }
}

/* 3E88B4 */
float dc_side_power_limit(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc2 = rating_params.rated_ac_power;
    if (dc_meas.pv_v_max > 5700.0f) {
        loc0 = 28.0f;
    } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage + 400.0f) {
        loc0 = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.4f;
    } else if (dc_meas.pv_v_max > rating_params.pv_derate_voltage) {
        loc0 = (dc_meas.pv_v_max - rating_params.pv_derate_voltage) * 0.1f * 0.2f;
    }
    limitf(&loc0, 70.0f, 0.0f);
    loc2 = loc2 - loc0 * loc2 * 0.01f;
    if (dsp_settings.batt_force_mode == 1) {
        ac.pvp_pi.e = (dc_meas.pv_p - rating_params.pv_power_rated) * 0.01f;
        ac.pvp_pi.kp = 0.3125f;
        ac.pvp_pi.ki = 0.1f;
        ac.pvp_pi.kd = 0.0f;
        ac.pvp_pi.umax = 11500.0f;
        ac.pvp_pi.umin = -11500.0f;
        pi_step(&ac.pvp_pi);
        if (ac.pvp_pi.u > 11500.0f) {
            ac.pvp_pi.u = 11500.0f;
        } else if (ac.pvp_pi.u < -11500.0f) {
            ac.pvp_pi.u = -11500.0f;
        }
        var_CE4C = rating_params.rated_ac_power - ac.pvp_pi.u;
    } else {
        ac.pvp_pi.i = 0.0f;
        ac.pvp_pi.u = 0.0f;
        var_CE4C = rating_params.rated_ac_power;
    }
    rate_limit(&var_CE4C, var_CE60, 100.0f, -100.0f);
    limitf(&var_CE4C, rating_params.rated_ac_power, 0.0f);
    var_CE60 = var_CE4C;
    if (loc2 > var_CE4C) {
        loc2 = var_CE60;
    }
    limitf(&loc2, rating_params.rated_ac_power, 0.0f);
    return loc2;
}

/* 3E89CB */
float temp_derate_limit(void)
{
    float loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc2 = rating_params.rated_ac_power;
    if (dc_meas.heatsink_temp > rating_params.heatsink_temp_clear) {
        loc6 = dc_meas.heatsink_temp - rating_params.heatsink_temp_clear;
    }
    if (dc_meas.charger_temp > rating_params.charger_temp_derate) {
        loc4 = dc_meas.charger_temp - rating_params.charger_temp_derate;
    }
    loc8 = max3f(loc6, loc4, 0.0f);
    if (loc8 > 0.0f) {
        loc0 = 100.0f - loc8 * 0.1f * 8.0f;
        limitf(&loc0, 100.0f, 10.0f);
        loc2 = loc2 * (loc0 * 0.01f);
    }
    return loc2;
}

/* 3E8A34 */
float volt_watt_limit_old(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    ac.x04 = ac.grid_v;
    ac.x06 = ac.grid_v;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            loc2 = rating_params.grid_v_ref * 1.1f;
            loc0 = rating_params.rated_ac_power * 0.0004167f;
        } else if (var_D1C8 == 13) {
            loc2 = rating_params.grid_v_ref * 1.08f;
            loc0 = rating_params.rated_ac_power * 0.0004167f;
        } else {
            if (cfg.v_ac_high_out > 50) {
                loc2 = (float)(unsigned long)(cfg.v_ac_high_out - 50);
            } else {
                loc2 = rating_params.grid_v_ref * 1.1f;
            }
            loc0 = 20.0f;
        }
        if (ac.x04 > loc2) {
            if (var_CF90 == 5) {
                var_CDDA++;
                if (var_CDDA >= 5) {
                    var_CDDA = 0;
                    if (var_CDDC == 0) {
                        var_CDDC = 1;
                        var_CE48 = power_limits.out_power_limit;
                    } else {
                        var_CE48 = var_CE48 - loc0;
                    }
                    limitf(&var_CE48, rating_params.rated_ac_power, rating_params.rated_ac_power * 0.22f);
                }
            } else {
                var_CDDA++;
                if (var_CDDA >= 5) {
                    var_CDDA = 0;
                    var_CDDC = 0;
                    var_CE48 += loc0;
                    if (var_CE48 >= rating_params.rated_ac_power) {
                        var_CE48 = rating_params.rated_ac_power;
                    }
                }
            }
        } else if (ac.x04 > 2300.0f) {
            var_CDDA++;
            if (var_CDDA > 5) {
                var_CDDA = 0;
                var_CDDC = 0;
                var_CE48 += loc0;
                if (var_CE48 >= rating_params.rated_ac_power) {
                    var_CE48 = rating_params.rated_ac_power;
                }
            }
        } else if (ac.x04 < rating_params.grid_low_voltage_derate_threshold) {
            if (rating_params.grid_low_voltage_derate_threshold != 0.0f) {
                var_CE48 = ac.x06 * (rating_params.rated_ac_power / rating_params.grid_low_voltage_derate_threshold);
            }
        } else {
            var_CE48 = rating_params.rated_ac_power;
        }
    } else {
        var_CE48 = rating_params.rated_ac_power;
    }
    return var_CE48;
}

/* 3E8B6A */
float volt_watt_limit(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    ac.x04 = ac.grid_v;
    ac.x06 = ac.grid_v;
    var_CE50 = var_CE50 * 0.9f + ac.x04 * 0.1f;
    var_CE4A = var_CE4A * 0.9f + ac.x06 * 0.1f;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            loc2 = rating_params.grid_v_ref * 1.1f;
            loc0 = rating_params.rated_ac_power * 0.0004f;
        } else {
            loc2 = rating_params.grid_v_ref * 1.1f;
            loc0 = rating_params.rated_ac_power * 0.00029f;
        }
        if (var_CE50 > loc2) {
            if (var_D602.bit.b6 == 1) {
                if (var_CF90 == 5) {
                    var_CDD9++;
                    if (var_CDD9 >= 5) {
                        var_CDD9 = 0;
                        if (var_CDD8 == 0) {
                            var_CDD8 = 1;
                            var_CE46 = power_limits.out_power_limit;
                        }
                        var_CE46 = var_CE46 - loc0;
                    }
                } else {
                    var_CDD9++;
                    if (var_CDD9 >= 5) {
                        var_CDD9 = 0;
                        var_CDD8 = 0;
                        var_CE46 += loc0;
                    }
                }
                limitf(&var_CE46, rating_params.rated_ac_power, rating_params.rated_ac_power * 0.1f);
            } else {
                var_CE46 = rating_params.rated_ac_power;
            }
        } else if (var_CE50 > 2300.0f) {
            var_CDD9++;
            if (var_CDD9 > 5) {
                var_CDD9 = 0;
                var_CDD8 = 0;
                var_CE46 += loc0;
                if (var_CE46 >= rating_params.rated_ac_power) {
                    var_CE46 = rating_params.rated_ac_power;
                }
            }
        } else if (var_CE50 < rating_params.grid_low_voltage_derate_threshold) {
            if (rating_params.grid_low_voltage_derate_threshold != 0.0f) {
                var_CE46 = ac.x06 * (rating_params.rated_ac_power / rating_params.grid_low_voltage_derate_threshold);
            }
        } else {
            var_CE46 = rating_params.rated_ac_power;
        }
    } else {
        var_CE46 = rating_params.rated_ac_power;
    }
    return var_CE46;
}

/* 3E8CA1 */
float export_power_limit(void)
{
    var_CE10 = rating_params.rated_ac_power;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D602.bit.b0 == 1 && (dsp_settings.batt_force_mode == 0 || dsp_settings.batt_force_mode == 2)) {
            if (fault_words.batt_blocks.bit.b2 == 1) {
                var_CE14 += rating_params.rated_ac_power * 0.005f;
                if (var_CE14 > fabsf(rating_params.grid_port_max_power)) {
                    var_CE14 = fabsf(rating_params.grid_port_max_power);
                }
            } else {
                dsp_settings.inv_power_abs = fabsf(ac.active_p_filt);
                rating_params.export_target_unfiltered = dsp_settings.inv_power_abs + rating_params.arm_batt_setpoint + rating_params.grid_port_max_power;
                limitf(&rating_params.export_target_unfiltered, rating_params.rated_ac_power, 0.0f);
                rating_params.export_target_filtered += (rating_params.export_target_unfiltered - rating_params.export_target_filtered) * 0.03f;
                limitf(&rating_params.export_target_filtered, rating_params.rated_ac_power, 0.0f);
                var_CE14 = rating_params.export_target_filtered;
            }
        } else {
            var_CE14 = var_CE10;
        }
    } else {
        var_CE14 = var_CE10;
    }
    return var_CE14;
}

/* 3E8D3D */
float grid_import_current_limit(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = (float)dsp_settings.grid_import_amps;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D600.bit.b6 == 1 && 0 == fault_words.batt_blocks.bit.b2 && var_D747 == 0) {
            loc2 = loc0 * ac.grid_v;
            var_CE0C = -(ac.active_p_filt + rating_params.arm_batt_setpoint - loc2);
            limitf(&var_CE0C, rating_params.rated_ac_power * 1.07f, 0.0f);
            var_CE0A += (var_CE0C - var_CE0A) * 0.015f;
            limitf(&var_CE0A, rating_params.rated_ac_power * 1.07f, 0.0f);
            var_CE06 = var_CE0A;
        } else {
            var_CE06 = rating_params.rated_ac_power * 1.07f;
        }
    } else {
        var_CE06 = rating_params.rated_ac_power * 1.07f;
    }
    if (ac.grid_v != 0.0f) {
        var_CE08 = 1.4142135f / ac.grid_v;
    }
    return var_CE06 * var_CE08 * 10.0f;
}

/* 3E8DF2 */
float soft_start_ramp(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (power_limits.grid_start_done == 1) {
            if (var_CFC8 == 1 || var_CF90 == 6) {
                var_CDDB++;
                if (var_CDDB >= 5) {
                    var_CDDB = 0;
                    if (0 == var_D601.bit.b2) {
                        if (var_CF90 == 6) {
                            var_CE12 += (float)cfg2.power_ramp_rate_reconnect * rating_params.batt_chg_power_max * 1.6666667e-06f;
                        } else {
                            var_CE12 += (float)cfg2.power_ramp_rate_reconnect * rating_params.rated_ac_power * 1.6666667e-06f;
                        }
                    } else if (var_CF90 == 6) {
                        var_CE12 += (float)cfg2.power_ramp_rate * rating_params.batt_chg_power_max * 1.6666667e-06f;
                    } else {
                        var_CE12 += (float)cfg2.power_ramp_rate * rating_params.rated_ac_power * 1.6666667e-06f;
                    }
                }
            } else {
                var_CE12 += rating_params.rated_ac_power * 0.00016666666f;
            }
        } else {
            var_CE12 += rating_params.rated_ac_power * 0.00016666666f;
        }
        if (var_CE12 > rating_params.rated_ac_power) {
            var_CE12 = rating_params.rated_ac_power;
            var_D601.bit.b4 = 1;
            if (var_CFC8 == 1) {
                power_limits.grid_start_done = 0;
            }
        }
    } else {
        var_CE12 = 0.0f;
    }
    return var_CE12;
}

/* 3E8EDD */
void power_limits_update(void)
{
    unsigned long loc12;
    unsigned long loc10;
    unsigned long loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    power_limits.lim_soft_start = soft_start_ramp();
    power_limits.x0C = dc_side_power_limit();
    power_limits.x0A = temp_derate_limit();
    power_limits.x06 = volt_watt_limit();
    power_limits.x08 = rating_params.rated_ac_power;
    power_limits.x04 = ofr_power_limit();
    power_limits.x0E = export_power_limit();
    power_limits.out_power_limit = min7f(power_limits.lim_soft_start, power_limits.x04, power_limits.x0A, power_limits.x06, power_limits.x0C, rating_params.rated_ac_power, power_limits.x08);
    power_limits.x14 = p_limit_by_q();
    power_limits.x16 = active_power_rate_limit();
    power_limits.out_power_limit = min3f(power_limits.out_power_limit, power_limits.x14, power_limits.x16);
    if (ac.grid_v != 0.0f) {
        if (power_limits.x0E < power_limits.out_power_limit) {
            loc2 = power_limits.x0E * 1.4142135f * 10.0f;
            loc6 = loc2 / ac.grid_v;
            if (loc6 < 5.0f) {
                loc6 = 5.0f;
            }
            loc2 = (power_limits.out_power_limit + ac.grid_pi_out) * 1.4142135f * 10.0f;
            loc4 = -loc2 / ac.grid_v;
            if (loc4 > -5.0f) {
                loc4 = -5.0f;
            }
        } else {
            loc2 = (power_limits.out_power_limit + ac.grid_pi_out) * 1.4142135f * 10.0f;
            loc6 = loc2 / ac.grid_v;
            if (loc6 < 5.0f) {
                loc6 = 5.0f;
            }
            loc4 = -loc6;
        }
        loc0 = -grid_import_current_limit();
        if (loc4 < loc0) {
            loc4 = loc0;
        }
        if (loc4 > -5.0f) {
            loc4 = -5.0f;
        }
        if (cfg2.enable_charge_target == 1) {
            if (var_D601.bit.b4 == 1 && bms.soc >= cfg2.charge_target_soc) {
                var_D600.bit.b12 = 0;
            } else {
                var_D600.bit.b12 = 1;
            }
        } else {
            var_D600.bit.b12 = 1;
        }
        if (!(var_D600.all & 0x1000)) {
            loc4 = -5.0f;
        }
        DINT;
        grid_ictl_blk.amp_max = loc6;
        grid_ictl_blk.amp_min = loc4;
        EINT;
    }
}

/* 3E9006 */
void reactive_power_update(void)
{
    float loc0;
    loc0 = 0.0f;
    var_D1C4 = rating_params.rated_ac_power;
    if (var_CF90 == 5 || var_CF90 == 6) {
        q_ref.q_cap_comp = 6.2831855f * (float)var_D19B * ac.grid_v * ac.grid_v * 0.0000084f * 0.001f;
        switch (cfg.q_mode) {
        case 0:
            var_CE18 = 0.0f;
            break;
        case 1:
            var_CE18 = q_fixed_pf();
            break;
        case 2:
            var_CE18 = q_cosphi_p();
            break;
        case 3:
            var_CE18 = q_pf_curve();
            break;
        case 5:
        case 4:
            var_CE18 = q_fixed_percent();
            break;
        case 6:
            var_CE18 = q_of_u_lockin(ac.grid_v);
            break;
        case 7:
            var_CE18 = 0.0f;
            break;
        case 8:
        case 9:
            var_CE18 = q_of_u_fixed(ac.grid_v);
            break;
        default:
            var_CE18 = 0.0f;
            break;
        }
        q_ref.q_setpoint = q_ref.q_cap_comp + var_CE18;
    } else {
        q_ref.q_setpoint = 0.0f;
        q_ref.q_cap_comp = 0.0f;
        var_CE18 = 0.0f;
    }
    if (0.0f != ac.grid_v) {
        loc0 = 1.4142135f * q_ref.q_setpoint * 10.0f / ac.grid_v;
    }
    limitf(&loc0, rating_params.grid_current_max * 0.8f, -rating_params.grid_current_max * 0.8f);
    var_CE2C = grid_ictl_blk.q_cmd;
    rate_limit(&loc0, var_CE2C, 1.0f, -1.0f);
    DINT;
    grid_ictl_blk.q_cmd = loc0;
    EINT;
}

/* 3E9104 */
float q_fixed_pf(void)
{
    float loc0;
    loc0 = 0.0f;
    var_CDD6 = 20000;
    var_CDD5 = 17500;
    var_CDD7 = 2500;
    var_CDE6 = 0;
    if (ac.load_percent >= 4) {
        if (cfg2.power_factor_set > var_CDE6 && cfg2.power_factor_set <= var_CDD7 || cfg2.power_factor_set >= var_CDD5 && cfg2.power_factor_set <= var_CDD6) {
            var_CE28 = (10000.0f - (float)cfg2.power_factor_set) * 0.0001f;
        } else {
            var_CE28 = 1.0f;
        }
        if (0.0f != var_CE28) {
            if (cfg2.power_factor_set > 10000) {
                if (ac.active_p_filt > 3000.0f) {
                    loc0 = 1000.0f;
                }
            } else if (ac.active_p_filt < -3000.0f) {
                loc0 = 1000.0f;
            } else loc0 = loc0;
            var_CE2E = ac.active_p_filt * (sqrt(1.0f - var_CE28 * var_CE28) / var_CE28) + loc0;
        } else {
            var_CE2E = 0.0f;
        }
    } else {
        var_CE28 = 1.0f;
        var_CE2E = 0.0f;
    }
    return var_CE2E;
}

/* 3E91A9 */
float q_cosphi_p(void)
{
    float loc0;
    loc0 = 0.0f;
    var_CE36 = (float)ac.load_percent;
    if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        if (ac.grid_v > (float)cfg2.pfp_lock_in_v && var_CE36 >= 50.0f) {
            var_CDE8 = 1;
        } else if (ac.grid_v < (float)cfg2.pfp_lock_out_v || var_CE36 < 50.0f) {
            var_CDE8 = 0;
        }
    } else if (var_D1C8 == 3 || var_D1C8 == 1 || var_D1C8 == 7) {
        if (var_CE36 >= 50.0f) {
            var_CDE8 = 1;
        } else {
            var_CDE8 = 0;
        }
    }
    if (var_CDE8 == 1) {
        loc0 = ac.active_p_filt;
        if (var_CE36 >= 90.0f) {
            var_CE36 = 90.0f;
            if (loc0 >= 0.0f) {
                loc0 = var_D1C4 * 0.9f;
            } else {
                loc0 = -var_D1C4 * 0.9f;
            }
        }
        if (var_D1C8 == 3 || var_D1C8 == 7) {
            var_CE2A = (1050.0f - var_CE36) * 0.001f;
            limitf(&var_CE2A, 1.0f, 0.95f);
        } else if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            var_CE2A = (1100.0f - (var_CE36 + 1.0f) * 2.0f) * 0.001f;
            limitf(&var_CE2A, 1.0f, 0.9f);
        }
        if (0.0f != var_CE2A) {
            var_CE34 = loc0 * (sqrt(1.0f - var_CE2A * var_CE2A) / var_CE2A);
        }
    } else {
        var_CE2A = 1.0f;
        var_CE34 = 0.0f;
    }
    if (ac.apparent_p_filt > var_D1C4 * 0.95f && cfg2.active_power_rate > 95) {
        if (ac.active_p_filt >= 0.0f) {
            var_CE34 = 5000.0f + var_CE34;
        } else {
            var_CE34 += -4000.0f;
        }
    }
    return var_CE34;
}

/* 3E92EF */
float pf_curve_interp(float a4, float a3, float a2, float a1, float sa10)
{
    float loc4;
    float loc2;
    unsigned int loc1;
    float loc0;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (a2 >= 0.0f && a2 <= 2000.0f) {
        a2 = 10000.0f - a2;
    }
    if (sa10 >= 0.0f && sa10 <= 2000.0f) {
        sa10 = 10000.0f - sa10;
    }
    if (a2 <= 10000.0f && sa10 <= 10000.0f || a2 >= 18000.0f && sa10 >= 18000.0f) {
        loc4 = (sa10 - a2) * (a4 - a3) / (a1 - a3) + a2;
    } else {
        if (a2 <= 10000.0f && sa10 >= 18000.0f) {
            loc2 = a1 - (a1 - a3) * (20000.0f - sa10) / (30000.0f - a2 - sa10);
        } else if (a2 >= 18000.0f && sa10 <= 10000.0f) {
            loc2 = a1 - (a1 - a3) * (10000.0f - sa10) / (30000.0f - a2 - sa10);
        }
        if (a4 >= a3 && a4 <= loc2) {
            if (a2 <= 10000.0f && sa10 >= 18000.0f) {
                loc0 = 10000.0f;
            } else if (a2 >= 18000.0f && sa10 <= 10000.0f) {
                loc0 = 20000.0f;
            }
            loc4 = (loc0 - a2) * (a4 - a3) / (loc2 - a3) + a2;
        } else if (a4 > loc2 && a4 <= a1) {
            if (a2 <= 10000.0f && sa10 >= 18000.0f) {
                loc0 = 20000.0f;
            } else if (a2 >= 18000.0f && sa10 <= 10000.0f) {
                loc0 = 10000.0f;
            }
            loc4 = (sa10 - loc0) * (a4 - loc2) / (a1 - loc2) + loc0;
        }
    }
    return loc4;
}

/* 3E948C */
float q_pf_curve(void)
{
    float loc0;
    if (var_D1C8 == 4) {
        if (ac.grid_v > (float)cfg2.pfp_lock_in_v) {
            var_CDC2 = 1;
        } else if (ac.grid_v < (float)cfg2.pfp_lock_out_v) {
            var_CDC2 = 0;
        }
    }
    if (var_CDC2 == 1 || var_D1C8 != 4) {
        if (cfg2.pf_curve_p1 > 100 || cfg2.pf_curve_p2 > 100 || ac.load_percent < 5) {
            var_CE1E = 1.0f;
            var_CE30 = 0.0f;
        } else {
            if (cfg2.pf_curve_pf1 > 2000 && cfg2.pf_curve_pf1 < 10000) {
                cfg2.pf_curve_pf1 = 2000;
            } else if (cfg2.pf_curve_pf1 > 10000 && cfg2.pf_curve_pf1 < 18000) {
                cfg2.pf_curve_pf1 = 18000;
            }
            if (cfg2.pf_curve_pf2 > 2000 && cfg2.pf_curve_pf2 < 10000) {
                cfg2.pf_curve_pf2 = 2000;
            } else if (cfg2.pf_curve_pf2 > 10000 && cfg2.pf_curve_pf2 < 18000) {
                cfg2.pf_curve_pf2 = 18000;
            }
            if (cfg2.pf_curve_pf3 > 2000 && cfg2.pf_curve_pf3 < 10000) {
                cfg2.pf_curve_pf3 = 2000;
            } else if (cfg2.pf_curve_pf3 > 10000 && cfg2.pf_curve_pf3 < 18000) {
                cfg2.pf_curve_pf3 = 18000;
            }
            if (cfg2.pf_curve_pf4 > 2000 && cfg2.pf_curve_pf4 < 10000) {
                cfg2.pf_curve_pf4 = 2000;
            } else if (cfg2.pf_curve_pf4 > 10000 && cfg2.pf_curve_pf4 < 18000) {
                cfg2.pf_curve_pf4 = 18000;
            }
            if (ac.load_percent <= cfg2.pf_curve_p2) {
                                var_D1C6 = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p1, (float)(int)cfg2.pf_curve_pf1, (float)(int)cfg2.pf_curve_p2, (float)(int)cfg2.pf_curve_pf2);
            } else if (cfg2.pf_curve_p3 <= 100 && ac.load_percent > cfg2.pf_curve_p2 && ac.load_percent <= cfg2.pf_curve_p3) {
                                var_D1C6 = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p2, (float)(int)cfg2.pf_curve_pf2, (float)(int)cfg2.pf_curve_p3, (float)(int)cfg2.pf_curve_pf3);
            } else if (cfg2.pf_curve_p4 <= 100 && ac.load_percent > cfg2.pf_curve_p3) {
                                var_D1C6 = pf_curve_interp((float)ac.load_percent, (float)(int)cfg2.pf_curve_p3, (float)(int)cfg2.pf_curve_pf3, (float)(int)cfg2.pf_curve_p4, (float)(int)cfg2.pf_curve_pf4);
            }
            if (var_D1C6 < 8000.0f) {
                var_D1C6 = 8000.0f;
            } else if (var_D1C6 > 10000.0f && var_D1C6 < 18000.0f) {
                var_D1C6 = 18000.0f;
            }
            if (var_D1C6 >= 8000.0f && var_D1C6 <= 10000.0f) {
                var_CE1E = var_D1C6 * 0.0001f;
            } else if (var_D1C6 >= 18000.0f && var_D1C6 <= 20000.0f) {
                var_CE1E = (10000.0f - var_D1C6) * 0.0001f;
            }
            var_CE30 = ac.active_p_filt * (sqrt(1.0f - var_CE1E * var_CE1E) / var_CE1E);
        }
    } else {
        var_CE1E = 1.0f;
        var_CE30 = 0.0f;
    }
    return var_CE30;
}

/* 3E9613 */
float q_fixed_percent(void)
{
    if (cfg2.reactive_power_rate != 0 && cfg2.reactive_power_rate <= 60) {
        if (cfg.q_mode == 4) {
            var_CE20 = var_D1C4 * (float)cfg2.reactive_power_rate * 0.01f;
        } else {
            var_CE20 = -var_D1C4 * (float)cfg2.reactive_power_rate * 0.01f;
        }
    } else {
        var_CE20 = 0.0f;
    }
    return var_CE20;
}

/* 3E9650 */
float q_of_u_fixed(float a1)
{
    float loc0;
    loc0 = 0.0f;
    var_CE1C = var_CE1C * 0.9f + a1 * 0.1f;
    if (var_D1C8 == 2 || var_D1C8 == 9 || var_D1C8 == 11 || var_D1C8 == 13) {
        if (cfg.q_mode == 9) {
            if (var_CE1C >= 2415.0f && var_CE1C < 2530.0f) {
                loc0 = -(var_D1C4 * 0.436f) * (2530.0f - var_CE1C) / 115.0f;
                return loc0;
            } else if (var_CE1C >= 1955.0f && var_CE1C < 2415.0f) {
                loc0 = -var_D1C4 * 0.436f;
                return loc0;
            } else {
                return 0.0f;
            }
        } else if (cfg.q_mode == 8) {
            if (var_CE1C >= 2185.0f && var_CE1C <= 2530.0f) {
                loc0 = var_D1C4 * 0.436f;
                return loc0;
            } else if (var_CE1C >= 2070.0f && var_CE1C < 2185.0f) {
                loc0 = var_D1C4 * 0.436f * (var_CE1C - 2070.0f) / 115.0f;
                return loc0;
            } else {
                return 0.0f;
            }
        } else {
            return 0.0f;
        }
    } else {
        return 0.0f;
    }
}

/* 3E9727 */
void autotest_ramp(void)
{
    switch (var_CDC7) {
    case 5:
    case 1:
        if (autotest.x0B == 0) {
            autotest.x06 += 20;
        }
        break;
    case 2:
        if (autotest.x0B == 0 && autotest.x06 >= 20) {
            autotest.x06 -= 20;
        }
        break;
    case 6:
        if (autotest.x06 >= 25) {
            autotest.x06 -= 25;
        }
        break;
    case 7:
    case 3:
        autotest.x06 += 2;
        break;
    case 8:
    case 4:
        if (autotest.x06 >= 2) {
            autotest.x06 -= 2;
        }
        break;
    }
}

/* 3E9766 */
void autotest_run(void)
{
    if (var_D1C8 == 4) {
        if (autotest.x00 == 0) {
            autotest.x06 = 0;
            var_CDC7 = 0;
            autotest.x0A = 0;
        } else if (autotest.x00 == 1) {
            autotest.x00 = 2;
            var_CDC7 = 0;
            autotest.x0A = 0;
            autotest.x01 = 0;
            autotest.x03 = 0;
            autotest.x02 = 0;
            autotest.x05 = 0;
            autotest.x06 = 0;
            autotest.x04 = 0;
            var_CDC1 = 0;
        } else if (autotest.x00 == 2) {
            if (var_CF90 == 5 || var_CF90 == 6) {
                var_CDC1 = 0;
                if (autotest.x04 < 250) {
                    if (autotest.x04 == 0) {
                        if (var_CDC7 <= 8) {
                            var_CDC7++;
                        }
                        autotest.x0A = 0;
                        autotest.x03 = 0;
                        var_CDC6 = 27;
                        autotest.x0B = 0;
                        switch (var_CDC7) {
                        case 5:
                            autotest.x06 = (unsigned int)ac.grid_v;
                            var_CDC4 = cfg.v_ac_high_out_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.v_ac_high_out;
                            break;
                        case 2:
                            autotest.x06 = (unsigned int)ac.grid_v;
                            var_CDC4 = cfg.v_ac_low_out_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.v_ac_low_out;
                            break;
                        case 7:
                            autotest.x06 = var_D19B;
                            var_CDC4 = cfg.f_ac_high_out_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.f_ac_high_out;
                            break;
                        case 8:
                            autotest.x06 = var_D19B;
                            var_CDC4 = cfg.f_ac_low_out_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.f_ac_low_out;
                            break;
                        case 1:
                            autotest.x06 = (unsigned int)ac.grid_v;
                            var_CDC4 = cfg.v_ac_high_in_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.v_ac_high_in;
                            break;
                        case 6:
                            autotest.x06 = (unsigned int)ac.grid_v;
                            var_CDC4 = cfg.v_ac_low_in_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.v_ac_low_in;
                            break;
                        case 3:
                            autotest.x06 = var_D19B;
                            var_CDC4 = cfg.f_ac_high_in_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.f_ac_high_in;
                            break;
                        case 4:
                            autotest.x06 = var_D19B;
                            var_CDC4 = cfg.f_ac_low_in_time * 20 + 20;
                            autotest.x07 = var_CDC4;
                            autotest.x08 = cfg.f_ac_low_in;
                            break;
                        default:
                            autotest.x0A = 5;
                            autotest.x0B = 0;
                            break;
                        }
                    } else if (autotest.x04 == 249) {
                        autotest.x0A = 1;
                    }
                    autotest.x04++;
                    autotest.x01 = 0;
                } else if (autotest.x04 == 250) {
                    autotest.x04++;
                    autotest_ramp();
                    autotest.x01++;
                    if (autotest.x01 > 300) {
                        autotest.x0A = 4;
                        autotest.x05 = autotest.x06;
                        autotest.x02 = autotest.x03;
                    }
                } else if (autotest.x04 < 300) {
                    autotest.x04++;
                } else {
                    autotest.x04 = 250;
                }
            } else {
                autotest.x04 = 0;
                if (fault_words.fault_grid1.bit.b12 == 1 || fault_words.fault_grid1.bit.b15 == 1) {
                    if (autotest.x01 != 0) {
                        if (autotest.x02 + var_CDC6 < var_CDC4 || var_CDC4 + var_CDC6 < autotest.x02) {
                            autotest.x0A = 4;
                        } else {
                            autotest.x0A = 2;
                        }
                    } else {
                        autotest.x0A = 3;
                    }
                    var_CDC1++;
                    if (var_CDC1 > 500) {
                        autotest.x0A = 3;
                    }
                } else if (var_CF90 != 1) {
                    var_CDC1++;
                    if (var_CDC1 > 9000) {
                        autotest.x0A = 3;
                    }
                }
            }
        }
    }
}

/* 3E991E */
void grid_v_10min_update(void)
{
    unsigned long loc2;
    unsigned int loc1;
    loc2 = 0;
    if (var_D1C8 == 1 || var_D1C8 == 4 || var_D1C8 == 7 || var_D1C8 == 2 || var_D1C8 == 11 || var_D1C8 == 3 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        var_CDC5 = 200;
        var_CE38 += (unsigned long)(unsigned int)ac.grid_v;
        var_CDCD++;
        if (var_CDCD >= 150) {
            var_CDCC++;
            if (var_CDCC >= var_CDC5) {
                var_CDCC = 0;
            }
            var_CEC0[var_CDCC] = udiv32_16(var_CE38, var_CDCD);
            var_CE38 = 0;
            var_CDCD = 0;
            loc2 = 0;
            for (loc1 = 0; loc1 < var_CDC5; loc1++) {
                loc2 = (unsigned long)var_CEC0[loc1] + loc2;
            }
            var_CDCA = ((unsigned long)(var_CDC5 >> 1) + loc2) / var_CDC5;
        }
    }
}

/* 3E9981 */
void dci_control(void)
{
    if ((var_CF90 == 5 || var_CF90 == 6) && dsp_settings.module_bit2 == 1) {
        var_CDC9++;
        if (var_CDC9 > 1000) {
            var_CE24 = var_CE24 * 0.9f + ac.dc_component * 0.1f;
        }
        if (var_CDC9 > 1500) {
            var_CDC9 = 1450;
            if (var_CE24 > 25.0f) {
                var_CE22 += -1.0f;
            } else if (var_CE24 < -25.0f) {
                var_CE22 += 1.0f;
            }
            if (var_CE22 > 200.0f) {
                var_CE22 = 200.0f;
            } else if (var_CE22 < -200.0f) {
                var_CE22 = -200.0f;
            }
        }
        var_CDC8++;
        if (var_CDC8 >= 3000) {
            var_CDC8 = 3000;
            if (fabsf(var_CE24) > 1000.0f && var_D1C8 == 4) {
                var_CDFF++;
                if (var_CDFF >= cfg.dci_trip_time_it) {
                    var_CDFF = 0;
                    fault_words.fault_stop1.bit.b0 = 1;
                }
            } else if (fabsf(var_CE24) > (float)cfg.dci_limit) {
                var_CDFE++;
                if (var_CDFE >= cfg.dci_trip_time) {
                    var_CDFE = 0;
                    fault_words.fault_stop1.bit.b0 = 1;
                }
            } else {
                if (var_CDFE != 0) {
                    var_CDFE--;
                }
                if (var_CDFF != 0) {
                    var_CDFF--;
                }
            }
        }
    } else {
        var_CE22 = 0.0f;
        var_CDC9 = 0;
        var_CDC8 = 0;
        if (fault_words.fault_stop1.bit.b0 == 1) {
            var_CDFE++;
            if (var_CDFE > 1500) {
                var_CDFE = 0;
                fault_words.fault_stop1.bit.b0 = 0;
            }
        }
    }
    DINT;
    grid_ictl_blk.v_ff2 = var_CE22;
    EINT;
}

void rocof_detect(struct rocof_det_t *p)
{
    float x;
    x = p->x;
    if (p->en == 1) {
        var_CE32 = x;
        var_CE1A += var_CE26 - var_CE32;
        var_CE26 = x;
        var_CDFD++;
        if ((float)var_CDFD > p->n) {
            if (fabsf(var_CE1A) > (float)p->thr) {
                p->flag = 1;
            } else {
                p->flag = 0;
            }
            p->sum = var_CE1A;
            var_CDFD = 0;
            var_CE1A = 0.0f;
        }
    } else {
        var_CE32 = x;
        var_CE26 = x;
        var_CDFD = 0;
        var_CE32 = 0.0f;
        var_CE26 = 0.0f;
        var_CE1A = 0.0f;
        p->flag = 0;
    }
}

/* 3E9AAD */
void grid_freq_protect(void)
{
if (var_C014 < 10 || var_D18C == 0) return; {
        if ((var_CDC7 == 3 || var_CDC7 == 4 || var_CDC7 == 7 || var_CDC7 == 8) && (var_CF90 == 5 || var_CF90 == 6)) {
            var_CDF1 = autotest.x06;
            if (var_CDC7 == 3 || var_CDC7 == 4) {
                cfg2.freq_stage_sel = 0;
            } else if (var_CDC7 == 7 || var_CDC7 == 8) {
                cfg2.freq_stage_sel = 3;
            }
        } else {
            var_CDF1 = var_D19B;
            if (var_CDC7 == 8) {
                cfg2.freq_stage_sel = 0;
            }
        }
        var_CDCE = cfg.f_ac_high_out;
        var_CDD1 = cfg.f_ac_low_out;
        var_CDD0 = cfg.f_ac_high_in;
        var_CDCB = cfg.f_ac_low_in;
        if (var_D1C8 != 4) {
            cfg2.freq_stage_sel = 0;
        }
        if (fault_words.fault_grid1.bit.b15 == 1) {
            if (cfg2.freq_stage_sel != 3 && var_CDF1 < var_CDCE && var_CDF1 > var_CDD1 || cfg2.freq_stage_sel == 3 && var_CDF1 < var_CDD0 && var_CDF1 > var_CDCB) {
                var_CDF2++;
                if (var_CDF2 >= 250) {
                    var_CDF2 = 0;
                    fault_words.fault_grid1.bit.b15 = 0;
                }
            } else {
                var_CDF2 = 0;
            }
            if (var_CDC7 == 3 || var_CDC7 == 4 || var_CDC7 == 7 || var_CDC7 == 8) {
                autotest.x03 = 0;
            }
        } else {
            if (var_CDF1 >= var_CDD0 && ac.grid_v != 0.0f) {
                var_CDF0++;
                if (var_CDF0 >= cfg.f_ac_high_in_time) {
                    var_CDF0 = 0;
                    fault_words.fault_grid1.bit.b15 = 1;
                    if (var_D1C8 == 7 || var_D1C8 == 4) {
                        autotest.x05 = autotest.x06;
                        autotest.x09 = autotest.x05;
                        autotest.x02 = autotest.x03 + 20;
                    }
                }
            } else if (var_CDF1 <= var_CDCB && ac.grid_v != 0.0f) {
                if (var_CDC7 != 8) {
                    var_CDEF++;
                    if (var_CDEF >= cfg.f_ac_low_in_time) {
                        var_CDEF = 0;
                        fault_words.fault_grid1.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            autotest.x05 = autotest.x06;
                            autotest.x09 = autotest.x05;
                            autotest.x02 = autotest.x03 + 20;
                        }
                    }
                }
            } else {
                var_CDEF = 0;
                var_CDF0 = 0;
                if (var_CDC7 == 3 || var_CDC7 == 4) {
                    autotest.x03 = 0;
                }
            }
            if (cfg2.freq_stage_sel == 3 && var_D1C8 == 4 || var_D1C8 == 8 || var_D1C8 == 12 || var_D1C8 == 2 || var_D1C8 == 15 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11 || var_D1C8 == 16 || var_D1C8 == 17) {
                if (var_CDF1 >= var_CDCE && ac.grid_v != 0.0f) {
                    var_CDEE++;
                    if (var_CDEE >= cfg.f_ac_high_out_time) {
                        var_CDEE = 0;
                        fault_words.fault_grid1.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            autotest.x05 = autotest.x06;
                            autotest.x09 = autotest.x05;
                            autotest.x02 = autotest.x03 + 20;
                        }
                    }
                } else if (var_CDF1 <= var_CDD1 && ac.grid_v != 0.0f) {
                    var_CE01++;
                    if (var_CE01 >= cfg.f_ac_low_out_time) {
                        var_CE01 = 0;
                        fault_words.fault_grid1.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            autotest.x05 = autotest.x06;
                            autotest.x09 = autotest.x05;
                            autotest.x02 = autotest.x03 + 20;
                        }
                    }
                } else {
                    var_CE01 = 0;
                    var_CDEE = 0;
                    if (var_CDC7 == 7 || var_CDC7 == 8) {
                        autotest.x03 = 0;
                    }
                }
            }
        }
        if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            rocof_det.en = 1;
            rocof_det.x = (float)var_D19B;
            rocof_det.n = 25.0f;
            rocof_det.thr = 110;
            rocof_detect(&rocof_det);
        } else {
            rocof_det.flag = 0;
        }
        if (rocof_det.flag == 1 || fault_words.fault_grid1.bit.b15 == 1) {
            fault_words.fault_grid1.bit.b15 = 1;
        } else {
            fault_words.fault_grid1.bit.b15 = 0;
        }
    }
}

/* 3E9C6B */
void grid_volt_trip_std(void)
{
    if (ac.grid_v_cal < (float)cfg.v_ac_low_in) {
        var_CDEC = 0;
        var_CDF9 = 0;
        var_CDEA++;
        var_CDEB++;
        if (var_CDEA > cfg.v_ac_low_in_time) {
            fault_words.fault_grid1.bit.b12 = 1;
            var_CDEA = 0;
            var_CDEB = 0;
        }
    } else if (ac.grid_v_cal < (float)cfg.v_ac_low_out) {
        var_CDEC = 0;
        var_CDF9 = 0;
        var_CDEB++;
        if (var_CDEB > cfg.v_ac_low_out_time) {
            fault_words.fault_grid1.bit.b12 = 1;
            var_CDEA = 0;
            var_CDEB = 0;
        }
    } else if (ac.grid_v_cal > (float)cfg.v_ac_high_in) {
        var_CDEA = 0;
        var_CDEB = 0;
        var_CDF9++;
        var_CDEC++;
        if (var_CDF9 >= cfg.v_ac_high_in_time) {
            fault_words.fault_grid1.bit.b12 = 1;
            var_CDEC = 0;
            var_CDF9 = 0;
        }
    } else if (ac.grid_v_cal > (float)cfg.v_ac_high_out) {
        var_CDEA = 0;
        var_CDEB = 0;
        var_CDEC++;
        if (var_CDEC > cfg.v_ac_high_out_time) {
            fault_words.fault_grid1.bit.b12 = 1;
            var_CDEC = 0;
            var_CDF9 = 0;
        }
    } else {
        var_CDEA = 0;
        var_CDEB = 0;
        var_CDEC = 0;
        var_CDF9 = 0;
    }
    if (var_D1C8 == 3 || var_D1C8 == 2 || var_D1C8 == 1 || var_D1C8 == 7 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        if (var_CDCA > cfg.v_10_min_protection) {
            var_CDF8++;
            if (var_CDF8 >= 50) {
                fault_words.fault_grid1.bit.b12 = 1;
                var_CDF8 = 0;
            }
        } else {
            var_CDF8 = 0;
        }
    }
}

/* 3E9D12 */
void grid_volt_protect(void)
{
    if (var_CF8F.bit.b8 == 1) {
        fault_words.x01.bit.b15 = 1;
    } else {
        var_CDF3++;
        if (var_CDF3 > 100) {
            var_CDF3 = 0;
            fault_words.x01.bit.b15 = 0;
        }
        if ((var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) && (var_CF90 == 5 || var_CF90 == 6)) {
            var_CDF5 = autotest.x06;
        } else {
            var_CDF5 = (unsigned int)ac.grid_v_cal;
        }
        var_CDCE = cfg.v_ac_high_out;
        var_CDD1 = cfg.v_ac_low_out;
        var_CDCB = cfg.v_ac_low_in;
        var_CDD0 = cfg.v_ac_high_in;
        if (fault_words.fault_grid1.bit.b12 == 1) {
            if (var_CDF5 >= var_CDD1 && var_CDF5 <= var_CDCE && var_CDCA <= cfg.v_10_min_protection) {
                var_CDFC++;
                if (var_CDFC > 100) {
                    fault_words.fault_grid1.bit.b12 = 0;
                    var_CDFC = 0;
                }
            } else {
                var_CDFC = 0;
            }
            if (var_D1C8 == 4 && (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6)) {
                autotest.x03 = 0;
            }
        } else {
            if (var_D1C8 == 4) {
                if (var_CDF5 > var_CDD0) {
                    var_CDFB++;
                    var_CDFA = 0;
                    if (var_CDC7 == 1) {
                        if (var_CDFB > 2) {
                            autotest.x0B = 1;
                        }
                        if (var_CDFB >= cfg.v_ac_high_in_time) {
                            fault_words.fault_grid1.bit.b12 = 1;
                            if (var_D1C8 == 4) {
                                autotest.x05 = autotest.x06;
                                autotest.x09 = autotest.x05;
                                autotest.x02 = autotest.x03 + 20;
                            }
                            var_CDFB = 0;
                        }
                    } else if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                        autotest.x03 = 0;
                    } else if (var_CDFB >= cfg.v_ac_high_in_time) {
                        fault_words.fault_grid1.bit.b12 = 1;
                        var_CDFB = 0;
                    }
                } else if (var_CDF5 > var_CDCE) {
                    var_CDFA++;
                    var_CDFB = 0;
                    if (var_CDC7 != 5) {
                        var_CDFA = 0;
                    } else if (var_CDFA > 1) {
                        autotest.x0B = 1;
                    }
                    if (var_CDC7 == 1) {
                        if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                            autotest.x03 = 0;
                        }
                    } else if (var_CDFA >= cfg.v_ac_high_out_time) {
                        fault_words.fault_grid1.bit.b12 = 1;
                        if (var_D1C8 == 4) {
                            autotest.x05 = autotest.x06;
                            autotest.x09 = autotest.x05;
                            autotest.x02 = autotest.x03 + 20;
                        }
                        var_CDFA = 0;
                    }
                } else if (var_CDF5 < var_CDCB) {
                    var_CDFB++;
                    var_CDFA = 0;
                    if (var_CDFB >= cfg.v_ac_low_in_time) {
                        fault_words.fault_grid1.bit.b12 = 1;
                        if (var_D1C8 == 4) {
                            autotest.x05 = autotest.x06;
                            autotest.x09 = autotest.x05;
                            autotest.x02 = autotest.x03 + 20;
                        }
                        var_CDFB = 0;
                    }
                } else if (var_CDF5 < var_CDD1) {
                    var_CDFA++;
                    var_CDFB = 0;
                    if (var_CDFA > 1) {
                        autotest.x0B = 1;
                    }
                    if (var_CDC7 != 6) {
                        if (var_CDFA >= cfg.v_ac_low_out_time) {
                            fault_words.fault_grid1.bit.b12 = 1;
                            if (var_D1C8 == 4) {
                                autotest.x05 = autotest.x06;
                                autotest.x09 = autotest.x05;
                                autotest.x02 = autotest.x03 + 20;
                            }
                            var_CDFA = 0;
                        }
                    } else {
                        var_CDFA = 0;
                        if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                            autotest.x03 = 0;
                        }
                    }
                } else {
                    var_CDFB = 0;
                    var_CDFA = 0;
                    autotest.x0B = 0;
                    if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                        autotest.x03 = 0;
                    }
                }
                if (var_CDCA > cfg.v_10_min_protection) {
                    var_CDF4++;
                    if (var_CDF4 >= cfg.v_ac_high_in_time) {
                        fault_words.fault_grid1.bit.b12 = 1;
                        var_CDF4 = 0;
                    }
                } else {
                    var_CDF4 = 0;
                }
            } else {
                grid_volt_trip_std();
            }
            if (ac.grid_v_cal > 2900.0f) {
                var_CDF7++;
                if (var_CDF7 >= 2) {
                    fault_words.fault_grid1.bit.b12 = 1;
                    var_CDF7 = 0;
                }
            }
        }
    }
}

/* 3E9EDA */
void grid_v_fast_trip(void)
{
    unsigned int loc1;
    unsigned int loc0;
    loc1 = 1150;
    loc0 = 2760;
    fast_trip.v_low = ac.grid_v_cal;
    fast_trip.v_high = ac.grid_v_cal;
    loc1 = cfg2.fast_trip_v_low_set;
    loc0 = cfg2.fast_trip_v_high_set;
    if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 7 || var_D1C8 == 9 || var_D1C8 == 11) {
        if ((var_CF90 == 5 || var_CF90 == 6) && var_D602.bit.b4 == 1) {
            if (fast_trip.v_low <= (float)loc1 && var_D602.bit.b15 == 1) {
                var_CDF6 = 1;
                DINT;
                inv_off();
                EINT;
            } else if (fast_trip.v_high >= (float)loc0 && var_D602.bit.b15 == 1) {
                var_CDF6 = 1;
                DINT;
                inv_off();
                EINT;
            } else if (var_CDF6 == 1) {
                var_CE02++;
                if (var_CE02 > 5) {
                    var_CE02 = 0;
                    var_CDF6 = 0;
                    var_CF8F.bit.b13 = 1;
                }
            }
        } else {
            var_CDF6 = 0;
            fast_trip.hold = 250;
        }
    }
}

/* 3E9F5B */
float q_of_u_lockin(float a1)
{
    if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 11 || var_D1C8 == 9) {
        if (ac.load_percent > cfg2.qu_lock_in_p) {
            var_CE00 = 1;
            var_CDED = 0;
        } else if (ac.load_percent < cfg2.qu_lock_out_p) {
            if (var_CE00 == 1) {
                var_CDED++;
                if (var_CDED > 10) {
                    var_CE00 = 0;
                    var_CDED = 0;
                }
            }
        } else {
            var_CDED = 0;
        }
    } else if (var_D1C8 == 3 || var_D1C8 == 7 || var_D1C8 == 1 || var_D1C8 == 6) {
        var_CE00 = 1;
    } else {
        var_CE00 = 0;
    }
    if (var_CE00 == 1) {
        var_CE04 = q_of_u_curve(a1);
    } else {
        var_CE04 = 0.0f;
    }
    return var_CE04;
}

/* 3E9FB8 */
float q_of_u_curve(float a1)
{
    float loc0;
    loc0 = 0.0f;
    var_CE0E = var_CE0E * 0.6f + a1 * 0.4f;
    if (var_CE0E >= (float)cfg2.qu_v_high1 || var_CE0E <= (float)cfg2.qu_v_low1) {
        if (var_CE0E >= (float)cfg2.qu_v_high2) {
            loc0 = (float)cfg.qu_q_max;
        } else if (var_CE0E >= (float)cfg2.qu_v_high1 && var_CE0E < (float)cfg2.qu_v_high2) {
            if (cfg2.qu_v_high2 != (unsigned long)cfg2.qu_v_high1) {
                loc0 = (float)cfg.qu_q_max * (var_CE0E - (float)cfg2.qu_v_high1) / (float)(unsigned long)(cfg2.qu_v_high2 - cfg2.qu_v_high1);
            }
        } else if (var_CE0E >= (float)cfg2.qu_v_low2 && var_CE0E <= (float)cfg2.qu_v_low1) {
            if (cfg2.qu_v_low2 != (unsigned long)cfg2.qu_v_low1) {
                if (var_CE0E >= 3620.0f && var_CE0E <= 3630.0f) {
                    var_CE0E = 3625.0f;
                }
                loc0 = (float)cfg.qu_q_max * (var_CE0E - (float)cfg2.qu_v_low1) / (float)(unsigned long)(cfg2.qu_v_low1 - cfg2.qu_v_low2);
            }
        } else {
            loc0 = (float)(unsigned long)-cfg.qu_q_max;
        }
        limitf(&loc0, (float)cfg.qu_q_max, (float)(unsigned long)-cfg.qu_q_max);
        var_CE16 = rating_params.rated_ac_power * loc0 * 0.001f;
    } else {
        var_CE16 = 0.0f;
    }
    return var_CE16;
}
