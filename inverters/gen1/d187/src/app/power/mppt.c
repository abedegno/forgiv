// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int var_CDBA = 0;
unsigned int var_CDBC = 0;
unsigned int var_CDBB = 0;
unsigned int var_CDBD = 0;
unsigned int var_CDB0 = 0;
unsigned int var_CDAF = 0;
unsigned int var_CDB2 = 0;
unsigned int var_CDAD = 0;
unsigned int var_CDAC = 0;
unsigned int var_CDB1 = 0;
unsigned int var_CDAE = 0;
unsigned int var_CDB7 = 0;
unsigned int var_CDB6 = 0;
unsigned int var_CDB9 = 0;
unsigned int var_CDB4 = 0;
unsigned int var_CDB3 = 0;
unsigned int var_CDB8 = 0;
unsigned int var_CDB5 = 0;
/* ebss-end */

/* 3EEFF2 */
void mppt_po_pv1(void)
{
    if (mppt.pv1_p_sum > mppt.pv1_p_prev + mppt.p_hyst) {
        if (var_CDBB == 3 || var_CDBB == 2) {
            var_CDB1 = var_CDBB;
            var_CDBB = 1;
        } else {
            var_CDB1 = var_CDBB;
            var_CDBB = 0;
        }
        if (var_CDBB == 0) {
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
        var_CDB2 = 0;
    } else if (mppt.pv1_p_sum + mppt.p_hyst < mppt.pv1_p_prev) {
        if (mppt.pv1_p_sum + 90000.0f < mppt.pv1_p_prev || var_CDBB == 3 || var_CDBB == 2) {
            var_CDB1 = var_CDBB;
            var_CDBB = 3;
        } else if (var_CDBB == 0 || var_CDBB == 1) {
            var_CDB1 = var_CDBB;
            var_CDBB = 2;
        }
        if (var_CDBB == 3) {
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
        var_CDB2 = 0;
    } else {
        var_CDB2++;
        if (var_CDB2 == 5) {
            var_CDB1 = var_CDBB;
            var_CDBB = 0;
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        } else if (var_CDB2 > 50) {
            var_CDB2 = 0;
            var_CDB1 = var_CDBB;
            var_CDBB = 3;
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
    }
    if (var_CDBB == 3) {
        if (mppt.pv1_ref <= mppt.pv1_ref_prev) {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref < var_CFF2 - mppt.v_step) {
                mppt.pv1_ref += mppt.v_step;
            } else {
                mppt.pv1_ref = var_CFF2;
            }
        } else {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref > mppt.v_step + 1200.0f) {
                mppt.pv1_ref = mppt.pv1_ref - mppt.v_step;
            } else {
                mppt.pv1_ref += mppt.v_step * 0.5f;
            }
        }
    } else if (var_CDBB == 0) {
        if (var_CDBB == (unsigned long)var_CDB1) {
            if (mppt.pv1_ref < mppt.pv1_ref_prev) {
                mppt.pv1_ref_prev = mppt.pv1_ref;
                if (mppt.pv1_ref < var_CFF2 - mppt.v_step * 0.5f) {
                    mppt.pv1_ref += mppt.v_step * 0.5f;
                } else {
                    mppt.pv1_ref = var_CFF2;
                }
            } else {
                mppt.pv1_ref_prev = mppt.pv1_ref;
                if (mppt.pv1_ref > mppt.v_step * 0.5f + 1200.0f) {
                    mppt.pv1_ref = mppt.pv1_ref - mppt.v_step * 0.5f;
                } else {
                    mppt.pv1_ref += mppt.v_step * 0.5f;
                }
            }
        } else if (mppt.pv1_ref <= mppt.pv1_ref_prev) {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref > mppt.v_step + 1200.0f) {
                mppt.pv1_ref = mppt.pv1_ref - mppt.v_step;
            } else {
                mppt.pv1_ref += mppt.v_step * 0.5f;
            }
        } else {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref < var_CFF2 - mppt.v_step) {
                mppt.pv1_ref += mppt.v_step;
            } else {
                mppt.pv1_ref = var_CFF2;
            }
        }
    }
}

/* 3EF16B */
void mppt_po_pv2(void)
{
    if (mppt.pv2_p_sum > mppt.pv2_p_prev + mppt.p_hyst) {
        if (var_CDB0 == 3 || var_CDB0 == 2) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 1;
        } else {
            var_CDB8 = var_CDB0;
            var_CDB0 = 0;
        }
        if (var_CDB0 == 0) {
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
        var_CDAD = 0;
    } else if (mppt.pv2_p_sum + mppt.p_hyst < mppt.pv2_p_prev) {
        if (mppt.pv2_p_sum + 90000.0f < mppt.pv2_p_prev || var_CDB0 == 3 || var_CDB0 == 2) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 3;
        } else if (var_CDB0 == 0 || var_CDB0 == 1) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 2;
        }
        if (var_CDB0 == 3) {
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
        var_CDAD = 0;
    } else {
        var_CDAD++;
        if (var_CDAD == 5) {
            var_CDB8 = var_CDB0;
            var_CDB0 = 0;
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        } else if (var_CDAD > 50) {
            var_CDAD = 0;
            var_CDB8 = var_CDB0;
            var_CDB0 = 3;
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
    }
    if (var_CDB0 == 3) {
        if (mppt.pv2_ref <= mppt.pv2_ref_prev) {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref < var_CFF0 - mppt.v_step) {
                mppt.pv2_ref += mppt.v_step;
            } else {
                mppt.pv2_ref = var_CFF0;
            }
        } else {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref > mppt.v_step + 1200.0f) {
                mppt.pv2_ref = mppt.pv2_ref - mppt.v_step;
            } else {
                mppt.pv2_ref += mppt.v_step * 0.5f;
            }
        }
    } else if (var_CDB0 == 0) {
        if (var_CDB0 == (unsigned long)var_CDB8) {
            if (mppt.pv2_ref < mppt.pv2_ref_prev) {
                mppt.pv2_ref_prev = mppt.pv2_ref;
                if (mppt.pv2_ref < var_CFF0 - mppt.v_step * 0.5f) {
                    mppt.pv2_ref += mppt.v_step * 0.5f;
                } else {
                    mppt.pv2_ref = var_CFF0;
                }
            } else {
                mppt.pv2_ref_prev = mppt.pv2_ref;
                if (mppt.pv2_ref > mppt.v_step * 0.5f + 1200.0f) {
                    mppt.pv2_ref = mppt.pv2_ref - mppt.v_step * 0.5f;
                } else {
                    mppt.pv2_ref += mppt.v_step * 0.5f;
                }
            }
        } else if (mppt.pv2_ref <= mppt.pv2_ref_prev) {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref > mppt.v_step + 1200.0f) {
                mppt.pv2_ref = mppt.pv2_ref - mppt.v_step;
            } else {
                mppt.pv2_ref += mppt.v_step * 0.5f;
            }
        } else {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref < var_CFF0 - mppt.v_step) {
                mppt.pv2_ref += mppt.v_step;
            } else {
                mppt.pv2_ref = var_CFF0;
            }
        }
    }
}

/* 3EF2E4 */
void mppt_pv1(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (var_CFC8 == 1 || var_CFC8 == 2) {
        if (!(mppt_flags.flags.all & 0x10)) {
            if (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1) {
if (var_CDBA++ > 30) {
                    mppt_flags.flags.bit.b4 = 1;
                    var_CDBA = 0;
                    mppt.pv1_p_prev = 0.0f;
                    mppt.pv1_p_sum = 0.0f;
                    pv_phase[0].i_ceiling = 0.0f;
                    mppt.pv1_p_count = 0;
                    mppt.pv1_ref_prev = mppt.pv1_ref;
                    mppt.pv1_ref = dc_meas.pv1_v - 20.0f;
                    mppt_flags.flags.bit.b8 = 1;
                    mppt.pv1_sweep_steps = 50;
                }
            }
        } else {
            if (mppt_flags.flags.bit.b0 == 1) {
                mppt.pv1_ref_prev = mppt.pv1_ref;
                var_CDAC++;
                if (var_CDAC > 5) {
                    mppt.pv1_ref = mppt.pv1_ref_prev + 1.0f;
                    var_CDAC = 0;
                }
            } else {
                var_CDAC = 0;
                if (mppt.pv1_p_count < 100) {
                    mppt.pv1_p_count++;
                    if (mppt.pv1_p_count > 50) {
                        if (dsp_settings.pv_input_mode == 4) {
                            mppt.pv1_p_sum += dc_meas.pv_p;
                        } else {
                            mppt.pv1_p_sum += dc_meas.pv1_p;
                        }
                    }
                } else {
                    loc2 = mppt.pv1_p_sum * 0.02f;
                    if (dsp_settings.pv_input_mode == 4) {
                        loc0 = 60000.0f;
                    } else {
                        loc0 = 20000.0f;
                    }
                    if (loc2 < loc0) {
                        var_CDAF++;
                    } else {
                        var_CDAF = 0;
                    }
                    if (var_CDAF > 160) {
                        mppt.rescan = 1;
                        var_CDAF = 0;
                    }
                    if (mppt_flags.flags.bit.b8 == 1) {
                        mppt.pv1_ref_prev = mppt.pv1_ref;
                        mppt.pv1_ref = mppt.pv1_ref_prev - 20.0f;
                        if (mppt.pv1_sweep_steps != 0) {
                            mppt.pv1_sweep_steps--;
                        }
                        if (mppt.pv1_ref < mppt.pv1_sweep_min || mppt.pv1_ref <= 1200.0f || mppt.pv1_sweep_steps == 0) {
                            mppt_flags.flags.bit.b8 = 0;
                        }
                    } else {
                        mppt_po_pv1();
                    }
                    mppt.pv1_p_count = 0;
                    mppt.pv1_p_sum = 0.0f;
                }
            }
            if (mppt.pv1_ref > dc_meas.pv1_v + 200.0f) {
                var_CDAE++;
                if (var_CDAE > 250) {
                    mppt_flags.flags.bit.b3 = 1;
                    var_CDAE = 250;
                }
            } else {
                var_CDAE = 0;
            }
            if (mppt.pv1_ref < dc_meas.pv1_v - 200.0f) {
                var_CDB7++;
                if (var_CDB7 > 250) {
                    mppt_flags.flags.bit.b3 = 1;
                    var_CDB7 = 250;
                }
            } else {
                var_CDB7 = 0;
            }
            if (mppt_flags.flags.bit.b3 == 1) {
                mppt.pv1_ref = dc_meas.pv1_v - 25.0f;
                rate_limit(&mppt.pv1_ref, mppt.pv1_ref_prev, 25.0f, -25.0f);
                mppt.pv1_ref_prev = mppt.pv1_ref;
                if (fabsf(mppt.pv1_ref - dc_meas.pv1_v) <= 25.0f) {
                    mppt_flags.flags.bit.b3 = 0;
                }
            }
        }
    }
    limitf(&mppt.pv1_ref, var_CFF2, 1200.0f);
}

/* 3EF464 */
void mppt_pv2(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    if (var_CFC8 == 1 || var_CFC8 == 2) {
        if (!(mppt_flags.flags.all & 0x20)) {
            if (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1) {
                var_CDBD++;
                if (var_CDBD > 30) {
                    mppt_flags.flags.bit.b5 = 1;
                    var_CDBD = 0;
                    mppt.pv2_p_prev = 0.0f;
                    mppt.pv2_p_sum = 0.0f;
                    pv_phase[1].i_ceiling = 0.0f;
                    mppt.pv2_p_count = 0;
                    mppt.pv2_ref_prev = mppt.pv2_ref;
                    mppt.pv2_ref = dc_meas.pv2_v - 20.0f;
                    mppt_flags.flags.bit.b9 = 1;
                    mppt.pv2_sweep_steps = 50;
                }
            }
        } else {
            if (dsp_settings.pv_input_mode != 4) {
                if (mppt_flags.flags.bit.b1 == 1) {
                    mppt.pv2_ref_prev = mppt.pv2_ref;
                    var_CDBC++;
                    if (var_CDBC > 5) {
                        mppt.pv2_ref = mppt.pv2_ref_prev + 1.0f;
                        var_CDBC = 0;
                    }
                } else {
                    var_CDBC = 0;
                    if (mppt.pv2_p_count < 100) {
                        mppt.pv2_p_count++;
                        if (mppt.pv2_p_count > 50) {
                            mppt.pv2_p_sum += dc_meas.pv2_p;
                        }
                    } else {
                        loc2 = mppt.pv2_p_sum * 0.02f;
                        loc0 = 20000.0f;
                        if (loc2 < loc0) {
                            var_CDB9++;
                            if (var_CDB9 > 160) {
                                mppt.rescan = 1;
                                var_CDB9 = 0;
                            }
                        } else {
                            var_CDB9 = 0;
                        }
                        if (mppt_flags.flags.bit.b9 == 1) {
                            mppt.pv2_ref_prev = mppt.pv2_ref;
                            mppt.pv2_ref = mppt.pv2_ref_prev - 20.0f;
                            if (mppt.pv2_sweep_steps != 0) {
                                mppt.pv2_sweep_steps--;
                            }
                            if (mppt.pv2_ref < mppt.pv2_sweep_min || mppt.pv2_ref <= 1200.0f || mppt.pv2_sweep_steps == 0) {
                                mppt_flags.flags.bit.b9 = 0;
                            }
                        } else {
                            mppt_po_pv2();
                        }
                        mppt.pv2_p_count = 0;
                        mppt.pv2_p_sum = 0.0f;
                    }
                }
            } else {
                mppt.pv2_ref_prev = mppt.pv2_ref;
                mppt.pv2_ref = mppt.pv1_ref;
            }
            if (mppt.pv2_ref > dc_meas.pv2_v + 200.0f) {
                var_CDB4++;
                if (var_CDB4 > 250) {
                    var_CDB4 = 250;
                    mppt_flags.flags.bit.b7 = 1;
                }
            } else {
                var_CDB4 = 0;
            }
            if (mppt.pv2_ref < dc_meas.pv2_v - 200.0f) {
                var_CDB3++;
                if (var_CDB3 > 250) {
                    var_CDB3 = 250;
                    mppt_flags.flags.bit.b7 = 1;
                }
            } else {
                var_CDB3 = 0;
            }
            if (mppt_flags.flags.bit.b7 == 1) {
                mppt.pv2_ref = dc_meas.pv2_v - 25.0f;
                rate_limit(&mppt.pv2_ref, mppt.pv2_ref_prev, 25.0f, -25.0f);
                mppt.pv2_ref_prev = mppt.pv2_ref;
                if (fabsf(mppt.pv2_ref - dc_meas.pv2_v) <= 25.0f) {
                    mppt_flags.flags.bit.b7 = 0;
                }
            }
        }
    }
    limitf(&mppt.pv2_ref, var_CFF0, 1200.0f);
}
