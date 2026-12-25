// cflags: -Ooff
#include "app.h"

/* ebss-begin */
unsigned int pv1_start_count = 0;
unsigned int pv2_limited_count = 0;
unsigned int pv1_po_state = 0;
unsigned int pv2_start_count = 0;
unsigned int pv2_po_state = 0;
unsigned int pv1_low_power_count = 0;
unsigned int pv1_po_flat_count = 0;
unsigned int pv2_po_flat_count = 0;
unsigned int pv1_limited_count = 0;
unsigned int pv1_po_state_prev = 0;
unsigned int pv1_ref_high_count = 0;
unsigned int pv1_ref_low_count = 0;
unsigned int pv_low_v_count = 0;
unsigned int pv2_low_power_count = 0;
unsigned int pv2_ref_high_count = 0;
unsigned int pv2_ref_low_count = 0;
unsigned int pv2_po_state_prev = 0;
unsigned int mppt_start_delay = 0;
/* ebss-end */

/* Perturb and observe for PV1. PO_TURN turns round by a whole step. PO_RISING goes on by a whole
   step when it is new; while it lasts it goes back and forth by half a step. PO_DROPPED and
   PO_RECOVERED hold the reference. After 50 passes without a change it turns round. The reference
   stays at 120.0 V or more and under pv1_ref_max. */
void mppt_po_pv1(void)
{
    if (mppt.pv1_p_sum > mppt.pv1_p_prev + mppt.p_hyst) {
        if (pv1_po_state == PO_TURN || pv1_po_state == PO_DROPPED) {
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_RECOVERED;
        } else {
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_RISING;
        }
        if (pv1_po_state == PO_RISING) {
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
        pv1_po_flat_count = 0;
    } else if (mppt.pv1_p_sum + mppt.p_hyst < mppt.pv1_p_prev) {
        if (mppt.pv1_p_sum + 90000.0f < mppt.pv1_p_prev || pv1_po_state == PO_TURN || pv1_po_state == PO_DROPPED) {
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_TURN;
        } else if (pv1_po_state == PO_RISING || pv1_po_state == PO_RECOVERED) {
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_DROPPED;
        }
        if (pv1_po_state == PO_TURN) {
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
        pv1_po_flat_count = 0;
    } else {
        pv1_po_flat_count++;
        if (pv1_po_flat_count == 5) {
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_RISING;
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        } else if (pv1_po_flat_count > 50) {
            pv1_po_flat_count = 0;
            pv1_po_state_prev = pv1_po_state;
            pv1_po_state = PO_TURN;
            mppt.pv1_p_prev = mppt.pv1_p_sum;
        }
    }
    if (pv1_po_state == PO_TURN) {
        if (mppt.pv1_ref <= mppt.pv1_ref_prev) {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref < pv1_ref_max - mppt.v_step) {
                mppt.pv1_ref += mppt.v_step;
            } else {
                mppt.pv1_ref = pv1_ref_max;
            }
        } else {
            mppt.pv1_ref_prev = mppt.pv1_ref;
            if (mppt.pv1_ref > mppt.v_step + 1200.0f) {
                mppt.pv1_ref = mppt.pv1_ref - mppt.v_step;
            } else {
                mppt.pv1_ref += mppt.v_step * 0.5f;
            }
        }
    } else if (pv1_po_state == PO_RISING) {
        if (pv1_po_state == (unsigned long)pv1_po_state_prev) {
            if (mppt.pv1_ref < mppt.pv1_ref_prev) {
                mppt.pv1_ref_prev = mppt.pv1_ref;
                if (mppt.pv1_ref < pv1_ref_max - mppt.v_step * 0.5f) {
                    mppt.pv1_ref += mppt.v_step * 0.5f;
                } else {
                    mppt.pv1_ref = pv1_ref_max;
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
            if (mppt.pv1_ref < pv1_ref_max - mppt.v_step) {
                mppt.pv1_ref += mppt.v_step;
            } else {
                mppt.pv1_ref = pv1_ref_max;
            }
        }
    }
}

/* Perturb and observe for PV2, as mppt_po_pv1. */
void mppt_po_pv2(void)
{
    if (mppt.pv2_p_sum > mppt.pv2_p_prev + mppt.p_hyst) {
        if (pv2_po_state == PO_TURN || pv2_po_state == PO_DROPPED) {
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_RECOVERED;
        } else {
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_RISING;
        }
        if (pv2_po_state == PO_RISING) {
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
        pv2_po_flat_count = 0;
    } else if (mppt.pv2_p_sum + mppt.p_hyst < mppt.pv2_p_prev) {
        if (mppt.pv2_p_sum + 90000.0f < mppt.pv2_p_prev || pv2_po_state == PO_TURN || pv2_po_state == PO_DROPPED) {
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_TURN;
        } else if (pv2_po_state == PO_RISING || pv2_po_state == PO_RECOVERED) {
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_DROPPED;
        }
        if (pv2_po_state == PO_TURN) {
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
        pv2_po_flat_count = 0;
    } else {
        pv2_po_flat_count++;
        if (pv2_po_flat_count == 5) {
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_RISING;
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        } else if (pv2_po_flat_count > 50) {
            pv2_po_flat_count = 0;
            pv2_po_state_prev = pv2_po_state;
            pv2_po_state = PO_TURN;
            mppt.pv2_p_prev = mppt.pv2_p_sum;
        }
    }
    if (pv2_po_state == PO_TURN) {
        if (mppt.pv2_ref <= mppt.pv2_ref_prev) {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref < pv2_ref_max - mppt.v_step) {
                mppt.pv2_ref += mppt.v_step;
            } else {
                mppt.pv2_ref = pv2_ref_max;
            }
        } else {
            mppt.pv2_ref_prev = mppt.pv2_ref;
            if (mppt.pv2_ref > mppt.v_step + 1200.0f) {
                mppt.pv2_ref = mppt.pv2_ref - mppt.v_step;
            } else {
                mppt.pv2_ref += mppt.v_step * 0.5f;
            }
        }
    } else if (pv2_po_state == PO_RISING) {
        if (pv2_po_state == (unsigned long)pv2_po_state_prev) {
            if (mppt.pv2_ref < mppt.pv2_ref_prev) {
                mppt.pv2_ref_prev = mppt.pv2_ref;
                if (mppt.pv2_ref < pv2_ref_max - mppt.v_step * 0.5f) {
                    mppt.pv2_ref += mppt.v_step * 0.5f;
                } else {
                    mppt.pv2_ref = pv2_ref_max;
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
            if (mppt.pv2_ref < pv2_ref_max - mppt.v_step) {
                mppt.pv2_ref += mppt.v_step;
            } else {
                mppt.pv2_ref = pv2_ref_max;
            }
        }
    }
}

/* The MPPT of PV1: a sweep down from the open circuit voltage, then perturb and observe on 50
   sample sums; the reference follows when it is more than 20 V off. */
void mppt_pv1(void)
{
    float p_mean;
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
    float p_low;
    p_mean = 0.0f;
    p_low = 0.0f;
    if (pv_detect_state == PV_DETECTED || pv_detect_state == 2) {
        if (!(mppt_flags.flags.all & PV1_TRACKING_M)) {
            if (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
if (pv1_start_count++ > 30) { /* match: counted inside the test */
                    mppt_flags.flags.bit.pv1_tracking = 1;
                    pv1_start_count = 0;
                    mppt.pv1_p_prev = 0.0f;
                    mppt.pv1_p_sum = 0.0f;
                    pv_phase[0].i_ceiling = 0.0f;
                    mppt.pv1_p_count = 0;
                    mppt.pv1_ref_prev = mppt.pv1_ref;
                    mppt.pv1_ref = dc_meas.pv1_v - 20.0f;
                    mppt_flags.flags.bit.pv1_sweep = 1;
                    mppt.pv1_sweep_steps = 50;
                }
            }
        } else {
            if (mppt_flags.flags.bit.pv1_limited == 1) {
                mppt.pv1_ref_prev = mppt.pv1_ref;
                pv1_limited_count++;
                if (pv1_limited_count > 5) {
                    mppt.pv1_ref = mppt.pv1_ref_prev + 1.0f;
                    pv1_limited_count = 0;
                }
            } else {
                pv1_limited_count = 0;
                if (mppt.pv1_p_count < 100) {
                    mppt.pv1_p_count++;
                    if (mppt.pv1_p_count > 50) {
                        if (dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
                            mppt.pv1_p_sum += dc_meas.pv_p;
                        } else {
                            mppt.pv1_p_sum += dc_meas.pv1_p;
                        }
                    }
                } else {
                    p_mean = mppt.pv1_p_sum * 0.02f;
                    if (dsp_settings.pv_input_mode == PV_IN_PARALLEL) {
                        p_low = 60000.0f;
                    } else {
                        p_low = 20000.0f;
                    }
                    if (p_mean < p_low) {
                        pv1_low_power_count++;
                    } else {
                        pv1_low_power_count = 0;
                    }
                    if (pv1_low_power_count > 160) {
                        mppt.rescan = RESCAN_REQUEST;
                        pv1_low_power_count = 0;
                    }
                    if (mppt_flags.flags.bit.pv1_sweep == 1) {
                        mppt.pv1_ref_prev = mppt.pv1_ref;
                        mppt.pv1_ref = mppt.pv1_ref_prev - 20.0f;
                        if (mppt.pv1_sweep_steps != 0) {
                            mppt.pv1_sweep_steps--;
                        }
                        if (mppt.pv1_ref < mppt.pv1_sweep_min || mppt.pv1_ref <= 1200.0f || mppt.pv1_sweep_steps == 0) {
                            mppt_flags.flags.bit.pv1_sweep = 0;
                        }
                    } else {
                        mppt_po_pv1();
                    }
                    mppt.pv1_p_count = 0;
                    mppt.pv1_p_sum = 0.0f;
                }
            }
            if (mppt.pv1_ref > dc_meas.pv1_v + 200.0f) {
                pv1_ref_high_count++;
                if (pv1_ref_high_count > 250) {
                    mppt_flags.flags.bit.pv1_resync = 1;
                    pv1_ref_high_count = 250;
                }
            } else {
                pv1_ref_high_count = 0;
            }
            if (mppt.pv1_ref < dc_meas.pv1_v - 200.0f) {
                pv1_ref_low_count++;
                if (pv1_ref_low_count > 250) {
                    mppt_flags.flags.bit.pv1_resync = 1;
                    pv1_ref_low_count = 250;
                }
            } else {
                pv1_ref_low_count = 0;
            }
            if (mppt_flags.flags.bit.pv1_resync == 1) {
                mppt.pv1_ref = dc_meas.pv1_v - 25.0f;
                rate_limit(&mppt.pv1_ref, mppt.pv1_ref_prev, 25.0f, -25.0f);
                mppt.pv1_ref_prev = mppt.pv1_ref;
                if (fabsf(mppt.pv1_ref - dc_meas.pv1_v) <= 25.0f) {
                    mppt_flags.flags.bit.pv1_resync = 0;
                }
            }
        }
    }
    limitf(&mppt.pv1_ref, pv1_ref_max, 1200.0f);
}

/* The MPPT of PV2; in the parallel input mode it takes PV1's reference. */
void mppt_pv2(void)
{
    float p_mean;
    unsigned int spare1; /* match: never used, the image keeps its place on the stack */
    float p_low;
    if (pv_detect_state == PV_DETECTED || pv_detect_state == 2) {
        if (!(mppt_flags.flags.all & PV2_TRACKING_M)) {
            if (op_state == OP_GRID_PV || op_state == OP_EPS_PV || mppt_flags.flags.bit.pv_trial == 1) {
                pv2_start_count++;
                if (pv2_start_count > 30) {
                    mppt_flags.flags.bit.pv2_tracking = 1;
                    pv2_start_count = 0;
                    mppt.pv2_p_prev = 0.0f;
                    mppt.pv2_p_sum = 0.0f;
                    pv_phase[1].i_ceiling = 0.0f;
                    mppt.pv2_p_count = 0;
                    mppt.pv2_ref_prev = mppt.pv2_ref;
                    mppt.pv2_ref = dc_meas.pv2_v - 20.0f;
                    mppt_flags.flags.bit.pv2_sweep = 1;
                    mppt.pv2_sweep_steps = 50;
                }
            }
        } else {
            if (dsp_settings.pv_input_mode != PV_IN_PARALLEL) {
                if (mppt_flags.flags.bit.pv2_limited == 1) {
                    mppt.pv2_ref_prev = mppt.pv2_ref;
                    pv2_limited_count++;
                    if (pv2_limited_count > 5) {
                        mppt.pv2_ref = mppt.pv2_ref_prev + 1.0f;
                        pv2_limited_count = 0;
                    }
                } else {
                    pv2_limited_count = 0;
                    if (mppt.pv2_p_count < 100) {
                        mppt.pv2_p_count++;
                        if (mppt.pv2_p_count > 50) {
                            mppt.pv2_p_sum += dc_meas.pv2_p;
                        }
                    } else {
                        p_mean = mppt.pv2_p_sum * 0.02f;
                        p_low = 20000.0f;
                        if (p_mean < p_low) {
                            pv2_low_power_count++;
                            if (pv2_low_power_count > 160) {
                                mppt.rescan = RESCAN_REQUEST;
                                pv2_low_power_count = 0;
                            }
                        } else {
                            pv2_low_power_count = 0;
                        }
                        if (mppt_flags.flags.bit.pv2_sweep == 1) {
                            mppt.pv2_ref_prev = mppt.pv2_ref;
                            mppt.pv2_ref = mppt.pv2_ref_prev - 20.0f;
                            if (mppt.pv2_sweep_steps != 0) {
                                mppt.pv2_sweep_steps--;
                            }
                            if (mppt.pv2_ref < mppt.pv2_sweep_min || mppt.pv2_ref <= 1200.0f || mppt.pv2_sweep_steps == 0) {
                                mppt_flags.flags.bit.pv2_sweep = 0;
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
                pv2_ref_high_count++;
                if (pv2_ref_high_count > 250) {
                    pv2_ref_high_count = 250;
                    mppt_flags.flags.bit.pv2_resync = 1;
                }
            } else {
                pv2_ref_high_count = 0;
            }
            if (mppt.pv2_ref < dc_meas.pv2_v - 200.0f) {
                pv2_ref_low_count++;
                if (pv2_ref_low_count > 250) {
                    pv2_ref_low_count = 250;
                    mppt_flags.flags.bit.pv2_resync = 1;
                }
            } else {
                pv2_ref_low_count = 0;
            }
            if (mppt_flags.flags.bit.pv2_resync == 1) {
                mppt.pv2_ref = dc_meas.pv2_v - 25.0f;
                rate_limit(&mppt.pv2_ref, mppt.pv2_ref_prev, 25.0f, -25.0f);
                mppt.pv2_ref_prev = mppt.pv2_ref;
                if (fabsf(mppt.pv2_ref - dc_meas.pv2_v) <= 25.0f) {
                    mppt_flags.flags.bit.pv2_resync = 0;
                }
            }
        }
    }
    limitf(&mppt.pv2_ref, pv2_ref_max, 1200.0f);
}
