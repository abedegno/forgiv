// cflags: -Ooff
#include "app.h"

/* One MPPT pass: start, current limits, open circuit voltages, then the inputs in use. */
void pv_mppt_step(void)
{
    if (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
        if (mppt_flags.flags.bit.restart == 1) {
            mppt_flags.flags.bit.pv1_tracking = 0;
            mppt_flags.flags.bit.pv2_tracking = 0;
            if (mppt_start_delay < 25) {
                mppt_start_delay++;
            } else {
                mppt_start_delay = 0;
                mppt.pv1_ref = dc_meas.pv1_v;
                mppt.pv2_ref = dc_meas.pv2_v;
                mppt.pv1_sweep_min = dc_meas.pv1_v * 0.83f;
                mppt.pv2_sweep_min = dc_meas.pv2_v * 0.83f;
                if (op_state == OP_GRID_PV) {
                    DINT;
                    state_flags.bit.bridge_start_grid = 1;
                    EINT;
                }
                if (op_state == OP_EPS_PV) {
                    DINT;
                    state_flags.bit.bridge_start_eps = 1;
                    EINT;
                }
                mppt_flags.flags.bit.restart = 0;
            }
        } else {
            if (dc_meas.pv1_v < 1100.0f) {
                pv_phase[0].i_limit = 0.0f;
            } else {
                if (pv_detect_state != PV_DETECTED) {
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
                if (pv_detect_state != PV_DETECTED) {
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
        if (dsp_settings.pv_input_mode == PV_IN_ONE) {
            mppt_pv1();
        } else if (dsp_settings.pv_input_mode == PV_IN_TWO) {
            mppt_pv2();
        } else if (dsp_settings.pv_input_mode == PV_IN_SEPARATE || dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
            mppt_pv1();
            mppt_pv2();
        }
        if (dc_meas.pv1_v < 1200.0f && dc_meas.pv2_v < 1200.0f) {
            pv_low_v_count++;
            if (pv_low_v_count > 50) {
                mppt.rescan = RESCAN_REQUEST;
                pv_low_v_count = 0;
            }
        } else {
            pv_low_v_count = 0;
        }
    } else if (op_state == OP_IDLE || op_state == OP_FAULT || op_state == OP_EPS_BATT) {
        mppt.pv1_voc = dc_meas.pv1_v;
        mppt.pv2_voc = dc_meas.pv2_v;
        mppt.pv1_ref = mppt.pv1_voc;
        mppt.pv2_ref = mppt.pv2_voc;
        mppt.pv1_sweep_min = mppt.pv1_voc * 0.83f;
        mppt.pv2_sweep_min = mppt.pv2_voc * 0.83f;
    }
}
