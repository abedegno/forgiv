// cflags: -Ooff
#include "app.h"

/* 3EF5CA */
void pv_mppt_step(void)
{
    if (var_CF90 == 5 || var_CF90 == 7 || mppt_flags.flags.bit.b14 == 1) {
        if (mppt_flags.flags.bit.b6 == 1) {
            mppt_flags.flags.bit.b4 = 0;
            mppt_flags.flags.bit.b5 = 0;
            if (var_CDB5 < 25) {
                var_CDB5++;
            } else {
                var_CDB5 = 0;
                mppt.pv1_ref = dc_meas.pv1_v;
                mppt.pv2_ref = dc_meas.pv2_v;
                mppt.pv1_sweep_min = dc_meas.pv1_v * 0.83f;
                mppt.pv2_sweep_min = dc_meas.pv2_v * 0.83f;
                if (var_CF90 == 5) {
                    DINT;
                    var_CF8F.bit.b13 = 1;
                    EINT;
                }
                if (var_CF90 == 7) {
                    DINT;
                    var_CF8F.bit.b12 = 1;
                    EINT;
                }
                mppt_flags.flags.bit.b6 = 0;
            }
        } else {
            if (dc_meas.pv1_v < 1100.0f) {
                pv_phase[0].i_limit = 0.0f;
            } else {
                if (var_CFC8 != 1) {
                    pv_phase[0].i_limit += 5.0f;
                } else {
                    pv_phase[0].i_limit += 50.0f;
                }
                if (pv_phase[0].i_limit > pv_phase[0].i_max) {
                    pv_phase[0].i_limit = pv_phase[0].i_max;
                } else if (pv_phase[0].i_limit < 0.0f) {
                    pv_phase[0].i_limit = 0.0f;
                }
            }
            if (dc_meas.pv2_v < 1100.0f) {
                pv_phase[1].i_limit = 0.0f;
            } else {
                if (var_CFC8 != 1) {
                    pv_phase[1].i_limit += 5.0f;
                } else {
                    pv_phase[1].i_limit += 50.0f;
                }
                if (pv_phase[1].i_limit > pv_phase[1].i_max) {
                    pv_phase[1].i_limit = pv_phase[1].i_max;
                } else if (pv_phase[1].i_limit < 0.0f) {
                    pv_phase[1].i_limit = 0.0f;
                }
            }
        }
        if (mppt.pv1_voc < dc_meas.pv1_v) {
            mppt.pv1_voc = dc_meas.pv1_v;
        }
        if (mppt.pv2_voc < dc_meas.pv2_v) {
            mppt.pv2_voc = dc_meas.pv2_v;
        }
        if (dsp_settings.pv_input_mode == 1) {
            mppt_pv1();
        } else if (dsp_settings.pv_input_mode == 2) {
            mppt_pv2();
        } else if (dsp_settings.pv_input_mode == 5 || dsp_settings.pv_input_mode == 4) {
            mppt_pv1();
            mppt_pv2();
        }
        if (dc_meas.pv1_v < 1200.0f && dc_meas.pv2_v < 1200.0f) {
            var_CDB6++;
            if (var_CDB6 > 50) {
                mppt.rescan = 1;
                var_CDB6 = 0;
            }
        } else {
            var_CDB6 = 0;
        }
    } else if (var_CF90 == 0 || var_CF90 == 3 || var_CF90 == 8) {
        mppt.pv1_voc = dc_meas.pv1_v;
        mppt.pv2_voc = dc_meas.pv2_v;
        mppt.pv1_ref = mppt.pv1_voc;
        mppt.pv2_ref = mppt.pv2_voc;
        mppt.pv1_sweep_min = mppt.pv1_voc * 0.83f;
        mppt.pv2_sweep_min = mppt.pv2_voc * 0.83f;
    }
}
