// clang-format off
/* The battery (DC/DC) converter's current controller, run from RAM by the control interrupt.
   Entry point: current_controller, called by converter_mode (converter_ctrl.c).
   Data: cc_i_work, the working current, a variable of this file.
   match: the compiler reaches cc_i_work as its own: one data page load per run. */
// clang-format on
#include "F2806x_Device.h"
#include "control.h"
#include "util.h"

float cc_i_work = 0;
#define CC_I_WORK cc_i_work
/* clamp v to [min, max] through a copy of v */
#define SAT_TERNARY(v, max, min)                                                                   \
    {                                                                                              \
        float t_ = (v);                                                                            \
        (v) = (t_ > (max)) ? (max) : __fmax(t_, (min));                                            \
    }
#define SAT_IFELSE(v, max, min)                                                                    \
    if ((v) > (max))                                                                               \
        (v) = (max);                                                                               \
    else                                                                                           \
        (v) = __fmax((v), (min));

#pragma CODE_SECTION(current_controller, "ramfuncs");
/* One step of the battery converter's current control. The outer loops run on control slot 4 only:
   - until start_ok, pi_bus_sync works on the bus voltage error;
   - mode 1: the command i_cmd is slewed and limited; two band PIs act only when the bus leaves
     bus_v_ref +- bus_band; mode 2: i_cmd is 0 and pi_bus regulates the bus voltage;
   - without a BMS (battery_type 0) pi_v_max and pi_v_min hold the battery voltage inside
     batt_v_min..batt_v_max;
   - then the charge and discharge bounds and the trim i_offset.
   Every call: pi_i on i_ref + hv_i plus the feed-forward duty_ff gives the duty. */
void current_controller(dcdc_cc_t *s) {
    if (s->slot == 4) {
        if (s->start_ok == 1) {
            s->pi_bus_sync.e1 = 0;
            s->pi_bus_sync.i = 0;
            s->pi_bus_sync.u = 0;
            if (s->mode == 1) {
                SAT_IFELSE(s->i_cmd, s->i_cmd_prev + 1.0f, s->i_cmd_prev - 1.0f);
                SAT_IFELSE(s->i_cmd, s->i_cmd_max, -s->i_cmd_max);
                s->i_cmd_prev = s->i_cmd;
                s->pi_bus_hi.e = s->bus_v_ref + s->bus_band - s->bus_v;
                pi_step(&s->pi_bus_hi);
                s->pi_bus_lo.e = s->bus_v_ref - s->bus_band - s->bus_v;
                pi_step(&s->pi_bus_lo);
            } else {
                s->i_cmd = 0;
                s->i_cmd_prev = 0;
                s->pi_bus_hi.e1 = 0;
                s->pi_bus_hi.i = 0;
                s->pi_bus_hi.u = 0;
                s->pi_bus_lo.e1 = 0;
                s->pi_bus_lo.i = 0;
                s->pi_bus_lo.u = 0;
            }
            if (s->mode == 2) {
                s->i_cmd = 0;
                s->pi_bus.e = s->bus_v_ref - s->bus_v;
                SAT_TERNARY(s->pi_bus.e, 500.0f, -500.0f);
                pi_step(&s->pi_bus);
                if (s->bms_mode != 0 && s->batt_full == 1 && s->pi_bus.u < 0.0f) {
                    s->pi_bus.e1 = 0;
                    s->pi_bus.i = 0;
                    s->pi_bus.u = 0;
                }
            } else {
                s->pi_bus.e1 = 0;
                s->pi_bus.i = 0;
                s->pi_bus.u = 0;
            }
        } else {
            s->pi_bus_sync.e = s->bus_v_ref - s->bus_v;
            if (s->start_ok == 0) {
                if (s->pi_bus_sync.e > -80.0f && s->pi_bus_sync.e < 80.0f) {
                    s->start_ok = 1;
                } else {
                    SAT_TERNARY(s->pi_bus_sync.e, 5.0f, -5.0f);
                }
            }
            pi_step(&s->pi_bus_sync);
        }
        {
            float t = s->i_cmd - s->pi_bus.u - s->pi_bus_sync.u;
            CC_I_WORK = t;
            CC_I_WORK = t > s->i_cmd_max ? s->i_cmd_max : __fmax(t, -s->i_cmd_max);
        }
        CC_I_WORK += -s->pi_bus_hi.u - s->pi_bus_lo.u;
        CC_I_WORK = CC_I_WORK > s->i_limit ? s->i_limit : __fmax(CC_I_WORK, -s->i_limit);
        if (s->bms_mode == 0) {
            if (CC_I_WORK > 0.0f) {
                s->pi_v_max.e = s->batt_v_max - s->batt_v;
                pi_step(&s->pi_v_max);
            } else {
                s->pi_v_min.e = s->batt_v_min - s->batt_v;
                pi_step(&s->pi_v_min);
            }
            CC_I_WORK =
                CC_I_WORK > s->pi_v_max.u ? s->pi_v_max.u : __fmax(CC_I_WORK, s->pi_v_min.u);
        }
        CC_I_WORK = CC_I_WORK > s->chg_bound ? s->chg_bound : __fmax(CC_I_WORK, s->dis_bound);
        if (CC_I_WORK >= s->chg_bound) {
            s->at_chg_bound = 1;
        } else if (CC_I_WORK <= s->chg_bound - 10.0f) {
            s->at_chg_bound = 0;
        }
        CC_I_WORK = -s->i_offset + CC_I_WORK;
        s->i_ref = CC_I_WORK;
    }
    s->pi_i.e = s->i_ref + s->hv_i;
    s->duty = pi_step(&s->pi_i) + s->duty_ff;
}
