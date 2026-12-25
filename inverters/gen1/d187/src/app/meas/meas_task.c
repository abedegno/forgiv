// cflags: -Ooff
#include <string.h>
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_Sci.h"
#include "F2806x_Adc.h"
#include "F2806x_Gpio.h"
#include "F2806x_EPwm.h"
#include "F2806x_ECap.h"
#include "F2806x_Dma.h"
#include "F2806x_GlobalPrototypes.h"
#include "util.h"
#include "os.h"
#include "sci.h"
#include "init.h"
#include "boot.h"
#include "ram.h"

extern void bus_voltage_check(void);
extern void bus_voltage_filter(void);
extern void eps_bus_voltage_check(void);
extern unsigned int has_eps_fault(void);
extern unsigned int has_grid_fault(void);
extern unsigned int has_pv_fault(void);
extern unsigned int has_stop_fault(void);
extern void iso_fault_clear(void);
extern void meas_aux_f16(void);
extern void meas_batt_dcdc(void);
extern void meas_bus_voltage(void);
extern void meas_init(void);
extern void meas_pv(void);
extern void meas_pv_power(void);
extern void ntc_temp_check(void);
extern void pv_boost_select(void);
extern void pv_ctrl_reset(void);
extern void pv_input_detect_run(void);
extern void pv_iso_check(void);
extern void pv_iso_offset(void);
extern void pv_mppt_step(void);
extern void pv_power_limit_flags(void);
extern void pv_power_limit_update(void);
extern void pv_ref_max_update(void);
extern void pv_short_check(void);
extern void pv_voltage_check(void);
extern void set_grid_fault_flag(unsigned int);
extern void set_pv_fault_flag(unsigned int);
extern void temp_check(void);

/* 3EB9DF */
void task3_measure(void)
{
    unsigned long loc0;
    meas_init();
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x2) {
            if (var_D01C != 0) {
                var_D01E = 1.0f / (float)var_D01C;
            }
            meas_pv();
            meas_pv_power();
            meas_bus_voltage();
            meas_aux_f16();
            pv_iso_offset();
            ntc_temp_check();
            pv_input_detect_run();
            pv_ref_max_update();
            pv_voltage_check();
            pv_power_limit_flags();
            pv_short_check();
            bus_voltage_check();
            temp_check();
            meas_batt_dcdc();
            if (var_D645 != 0 && var_D084 < 3000.0f) {
                var_D601.bit.b5 = 1;
            } else if (var_D715 == 1 && var_D72A == 5) {
                pv_iso_check();
            }
            pv_mppt_step();
            bus_voltage_filter();
            pv_boost_select();
            pv_power_limit_update();
            eps_bus_voltage_check();
        }
        if (loc0 & 0x1) {
            iso_fault_clear();
            if (has_stop_fault() == 1) {
                os_post(0, 1);
            }
            if (has_grid_fault() == 1) {
                if (var_CF92.bit.b12 == 1 || var_CF92.bit.b15 == 1) {
                    var_D601.bit.b2 = 1;
                }
                set_grid_fault_flag(1);
                os_post(0, 2);
            } else {
                set_grid_fault_flag(0);
            }
            if (has_pv_fault() == 1) {
                set_pv_fault_flag(1);
                os_post(0, 3);
            } else {
                set_pv_fault_flag(0);
            }
            if (has_eps_fault() == 1) {
                os_post(0, 5);
            }
            if (var_D040 == 1) {
                DINT;
                pv_ctrl_reset();
                EINT;
                DSP28x_usDelay(1798);
                var_CFFE.bit.b6 = 1;
                var_CFFE.bit.b4 = 0;
                var_CFFE.bit.b5 = 0;
                var_D040 = 2;
            } else if (var_D040 == 2) {
                var_CFCD++;
                if (var_CFCD > 50) {
                    var_CFCD = 0;
                    if (var_D090 + 250.0f > var_D08C) {
                        var_D040 = 0;
                        var_CF92.all &= 0xff00;
                        if (var_CF90 == 6) {
                            if (var_D18C == 1 && var_C11C == 1) {
                                var_CF8F.bit.b13 = 1;
                            }
                        } else if (var_CF90 == 8) {
                            var_CF8F.bit.b12 = 1;
                        }
                    }
                }
            }
        }
    }
}
