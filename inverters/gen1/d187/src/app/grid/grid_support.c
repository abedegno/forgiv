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

/* ebss-begin */
unsigned int var_CDFE = 0;
unsigned int var_CDFF = 0;
unsigned int var_CE01 = 0;
unsigned int var_CE02 = 0;
unsigned int var_CE00 = 0;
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
unsigned int var_CDDD = 0;
unsigned int var_CDDC = 0;
unsigned int var_CDD7 = 0;
unsigned int var_CDD6 = 0;
unsigned int var_CDD9 = 0;
unsigned int var_CDD8 = 0;
unsigned int var_CDC3 = 0;
unsigned int var_CDC2 = 0;
unsigned int var_CDC5 = 0;
unsigned int var_CDC4 = 0;
unsigned int var_CDC6 = 0;
unsigned int var_CDC0 = 0;
unsigned int var_CDC1 = 0;
unsigned int var_CDCC = 0;
unsigned int var_CDCB;
unsigned int var_CDDE = 0;
unsigned int var_CDCD = 0;
unsigned int var_CDC8 = 0;
unsigned int var_CDC7 = 0;
unsigned int var_CDCA;
unsigned int var_CDC9 = 0;
unsigned int var_CDF3 = 0;
unsigned int var_CDF2 = 0;
unsigned int var_CDF5 = 0;
unsigned int var_CDF4 = 0;
unsigned int var_CDEF = 0;
unsigned int var_CDEE = 0;
unsigned int var_CDF1 = 0;
unsigned int var_CDF9 = 0;
unsigned int var_CDE4 = 0;
unsigned int var_CDE3 = 0;
unsigned int var_CDE6 = 0;
unsigned int var_CDE5 = 0;
unsigned int var_CDE0 = 0;
unsigned int var_CDE2 = 0;
unsigned int var_CDE1 = 0;
unsigned int var_CDEC = 0;
unsigned int var_CDEB = 0;
unsigned int var_CDF8 = 0;
unsigned int var_CDED = 0;
unsigned int var_CDE8 = 0;
unsigned int var_CDE7 = 0;
unsigned int var_CDEA = 0;
unsigned int var_CDE9 = 0;
unsigned int var_CDDF = 0;
unsigned int var_CDF6 = 0;
unsigned int var_CDF7 = 0;
unsigned int var_CDFC = 0;
unsigned int var_CDFD = 0;
unsigned int var_CDFA = 0;
unsigned int var_CDFB = 0;
unsigned int var_CDF0 = 0;
float var_CE64 = 0;
float var_CE62 = 0;
float var_CE68 = 0;
float var_CE66 = 0;
float var_CE22 = 0;
float var_CE24 = 0;
float var_CE20 = 0;
float var_CE1E = 1.0f;
float var_CE1A = 0;
float var_CE1C = 0;
float var_CE30 = 0;
float var_CE2C = 0;
float var_CE2E = 0;
float var_CE2A = 1.0f;
float var_CE26 = 0;
float var_CE28 = 1.0f;
float var_CE18 = 0;
float var_CE0A = 0;
float var_CE0C = 0;
float var_CE04 = 0;
float var_CE06 = 0;
float var_CE14 = 0;
float var_CE12 = 0;
float var_CE16 = 0;
float var_CE08 = 0;
float var_CE10 = 0;
float var_CE0E = 0;
float var_CE54 = 0;
float var_CE50 = 0;
float var_CE52 = 0;
float var_CE4E = 0;
float var_CE4A = 0;
float var_CE4C = 0;
float var_CE60 = 0;
float var_CE5C = 0;
float var_CE5E = 0;
float var_CE5A = 0;
float var_CE56 = 0;
float var_CE58 = 0;
float var_CE3C = 0;
unsigned long var_CE38 = 0;
float var_CE3A = 0;
float var_CE36 = 0;
float var_CE32 = 0;
float var_CE34 = 0;
float var_CE48 = 0;
float var_CE44 = 0;
float var_CE46 = 0;
float var_CE42 = 0;
float var_CE3E = 0;
float var_CE40 = 0;
struct blk_CE6A_t ram_CE6A;
struct blk_CE70_t ram_CE70;
struct blk_CE80_t ram_CE80;
struct blk_CE8C_t ram_CE8C;
unsigned int var_CEC0[200] = {2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300};
/* ebss-end */

extern float active_power_rate_limit(void);
extern void app_entry(void);
extern void autotest_ramp(void);
extern void autotest_run(void);
extern void ctl_timers_tick(void);
extern float dc_side_power_limit(void);
extern void dci_control(void);
extern float export_power_limit(void);
extern void freq_resp_reset(void);
extern void freq_response_it(float);
extern void grid_freq_protect(void);
extern float grid_import_current_limit(void);
extern void grid_v_10min_update(void);
extern void grid_v_fast_trip(void);
extern void grid_volt_protect(void);
extern void grid_volt_trip_std(void);
extern float ofr_power_limit(void);
extern float p_limit_by_q(void);
extern float pf_curve_interp(float, float, float, float, float);
extern float pi_step(void *);
extern void power_limits_update(void);
extern float q_cosphi_p(void);
extern float q_fixed_percent(void);
extern float q_fixed_pf(void);
extern float q_of_u_curve(float);
extern float q_of_u_fixed(float);
extern float q_of_u_lockin(float);
extern float q_pf_curve(void);
extern void rcmu_step(void);
extern void reactive_power_update(void);
extern float soft_start_ramp(void);
extern float temp_derate_limit(void);
extern float volt_watt_limit(void);
extern float volt_watt_limit_old(void);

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
    if (var_CE80 == 2) {
        var_CE83 += 20;
    }
    if (var_D1C9 == 1) {
        var_CDC0 += 20;
        if (var_CDC0 >= var_D67B) {
            var_D1CB = 1;
        }
    } else {
        var_D1CB = 0;
        var_CDC0 = 0;
    }
}

/* 3E8053 */
float active_power_rate_limit(void)
{
    if (var_D691 > 100) {
        var_D691 = 100;
    }
    var_CE58 = (float)var_D691 * var_D6CA * 0.01f;
    if ((var_D1C8 == 3 || var_D1C8 == 12 || var_D1C8 == 8) && var_D602.bit.b8 == 1) {
        if (var_CE58 - var_CFB2 > 500.0f) {
            var_CE58 = var_CFB2 + 500.0f;
        } else if (var_CFB2 - var_CE58 > 0.0f && var_CFB2 - 500.0f > var_CE58) {
            var_CE58 = var_CFB2 - 500.0f;
        }
    } else if ((var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) && (var_D600.bit.b4 == 1 || var_D647 == 2 || var_D647 == 6) && var_D602.bit.b8 == 1) {
        rate_limit(&var_CE58, var_CFB2, 400.0f, -400.0f);
    } else if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        if (var_CF90 == 6) {
            rate_limit(&var_CE58, var_CFB2, 3.0f, -3.0f);
        } else {
            rate_limit(&var_CE58, var_CFB2, var_D6CA * 0.0001f, -var_D6CA * 0.0001f);
        }
    } else if (var_D1C8 == 7) {
        rate_limit(&var_CE58, var_CFB2, (float)var_D680 * var_D6CA * 3.333e-07f, -(float)var_D680 * var_D6CA * 3.333e-07f);
    } else {
        rate_limit(&var_CE58, var_CFB2, 500.0f, -500.0f);
    }
    limitf(&var_CE58, var_D6CA, 0.0f);
    var_CFB2 = var_CE58;
    return var_CE58;
}

/* 3E8170 */
float p_limit_by_q(void)
{
    if (fabsf(var_D1C0) < fabsf(var_D6CA)) {
        var_CE64 = sqrt((var_D6CA + 0.0f) * (var_D6CA + 0.0f) - var_D1C0 * var_D1C0);
    } else {
        var_CE64 = var_D6CA;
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
    var_D286 = (float)(unsigned long)(var_D19B - 1);
    loc8 = (float)var_D677;
    if (var_CF90 == 5 && var_D602.bit.b3 == 1) {
        if (var_D1C8 == 7 || var_D1C8 == 3 || var_D1C8 == 8 || var_D1C8 == 12 || var_D1C8 == 2 || var_D1C8 == 15 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11 || var_D1C8 == 16 || var_D1C8 == 17) {
            loc1 = var_D660;
            if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
                loc6 = (float)var_D67C;
                loc2 = (float)var_D679 * 0.0001f;
                loc4 = 0.0000305f;
            } else if (var_D1C8 == 7) {
                loc6 = loc8;
                loc2 = (float)var_D679 * 0.0001f;
                loc4 = 0.0000305f;
            } else if (var_D1C8 == 3) {
                if (var_D72D == 1) {
                    loc6 = 6015.0f;
                    var_D67A = 3750;
                } else {
                    loc6 = 5015.0f;
                    var_D67A = 15150;
                }
                loc2 = 0.0049f;
                loc4 = 0.000055f;
            } else if (var_D1C8 == 8 || var_D1C8 == 12) {
                if (var_D72D == 1) {
                    loc6 = 6020.0f;
                    var_D67A = 0;
                } else {
                    loc6 = 5020.0f;
                    var_D67A = 0;
                }
                if (var_D1C8 == 12) {
                    loc2 = 0.0055f;
                } else {
                    loc2 = 0.0019f;
                }
                loc4 = 0.00003f;
            } else {
                loc6 = loc8;
                var_D67A = 15150;
                loc2 = 0.004f;
                loc4 = 0.00003f;
            }
            if (var_D286 >= loc8 && var_D286 <= (float)loc1) {
                if (var_CDE3 == 0) {
                    var_CDDF++;
                    if (var_CDDF > var_D67B) {
                        var_CDDF = 0;
                        var_CDE3 = 1;
                        var_CDE1 = 1;
                        var_CE5A = var_D28E;
                        if (var_CE5A > var_D6CA) {
                            var_CE5A = var_D6CA;
                        }
                        var_CE54 = var_CE5A;
                        var_CE52 = var_CE54;
                    } else {
                        var_CE52 = var_CFAC;
                        if (var_CE52 > var_D6CA) {
                            var_CE52 = var_D6CA;
                        }
                        var_CE54 = var_CE52;
                    }
                } else if (var_D1C8 == 8 || var_D1C8 == 12) {
                    var_CE52 = var_CE5A - var_D6CA * loc2 * (var_D286 - loc8);
                } else {
                    var_CE52 = var_CE5A - var_CE5A * loc2 * (var_D286 - loc8);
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
            } else if (var_D286 >= loc6 && var_D286 < loc8) {
                var_CDE9 = 0;
                if (var_D1C8 != 2 && var_D1C8 != 13 && var_D1C8 != 9 && var_D1C8 != 11 || var_D602.bit.b2 != 1) {
                    var_CDE3 = 0;
                    var_CDE1 = 0;
                    var_CE56 = var_D6CA;
                }
            } else if (var_D286 < loc6 && var_D286 > (float)var_D661) {
                if (var_CDE3 == 0 || !(var_D602.all & 0x4) && (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11)) {
                    var_CDE3 = 0;
                    var_CDE1 = 0;
                    var_CE56 = var_D6CA;
                } else if ((var_D1C8 == 7 || var_D1C8 == 15 || var_D1C8 == 16 || var_D1C8 == 17) && var_CDE1 == 1) {
                    var_CDE1 = 0;
                    var_CE56 = var_CE54;
                } else {
                    var_CDE9++;
                    if (var_CDE9 > var_D67A) {
                        var_CDE9 = var_D67A;
                        var_CE56 += var_D6CA * loc4;
                        if (var_CE56 >= var_CE5A) {
                            var_CDE1 = 0;
                        }
                        if (var_CE56 > var_D6CA) {
                            var_CDE3 = 0;
                            var_CE56 = var_D6CA;
                        }
                    }
                }
            } else {
                var_CE56 = var_D6CA;
                var_CE5A = var_D6CA;
                var_CDE9 = 0;
                var_CDE3 = 0;
                var_CDE1 = 0;
                var_CE52 = 0.0f;
            }
        } else if (var_D1C8 == 4) {
            var_D67A = 15150;
            if (var_D286 >= (float)var_D677 && var_D286 < (float)var_D662) {
                var_CDDE = 0;
                var_CDE9 = 0;
                var_CDE0 = var_CDE2;
                var_CDE2 = 1;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    var_D1C9 = 1;
                    if (var_D1CB == 1) {
                        if (var_CDE3 == 0) {
                            var_CDE3 = 1;
                            var_CE5A = var_D28E;
                            if (var_CE5A > var_D6CA) {
                                var_CE5A = var_D6CA;
                            }
                        } else if (var_D693 >= 20 && var_D693 <= 50) {
                            var_CE54 = var_CE56;
                            var_CE52 = var_CE5A - var_CE5A * (var_D286 - loc8) * 0.0077f;
                            if (var_CE52 < var_CE54) {
                                var_CE56 = var_CE52;
                            }
                        } else {
                            var_CE56 = var_CFAC;
                        }
                    }
                }
            } else if (var_D286 > (float)var_D663 && var_D286 < (float)var_D677) {
                var_CDDE = 0;
                var_CDE0 = var_CDE2;
                var_CDE2 = 2;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    var_D1C9 = 0;
                    if (var_CDE3 == 0) {
                        var_CE56 = var_D6CA;
                    } else if (var_D286 >= 4990.0f && var_D286 <= 5010.0f) {
                        var_CDE9++;
                        if (var_CDE9 > var_D67A) {
                            var_CDE9 = var_D67A;
                            if (var_CE56 < var_CE5A + 500.0f) {
                                var_CE56 += var_CE5A * 0.000062f;
                            } else {
                                var_CE56 += var_D6CA * (float)var_D680 * 6.2e-07f;
                            }
                            if (var_CE56 > var_D6CA) {
                                var_CE56 = var_D6CA;
                                var_CDE3 = 0;
                            }
                        }
                    }
                }
            } else {
                var_CE56 = var_D6CA;
                var_CDE0 = var_CDE2;
                var_CDE2 = 3;
                if (var_CDE2 == (unsigned long)var_CDE0) {
                    var_D1C9 = 0;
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
            var_CE56 = var_D6CA;
        }
    } else {
        var_D1C9 = 0;
        var_CDE3 = 0;
        var_CDE2 = 0;
        var_CDE9 = 0;
        var_CDE1 = 0;
        var_CE5A = var_D6CA;
        var_CE56 = var_D6CA;
    }
    limitf(&var_CE56, var_D6CA, 0.0f);
    return var_CE56;
}

/* 3E857E */
void freq_response_it(float a1)
{
    if (var_D70E == 1) {
        var_CE8C = 4980;
    } else {
        var_CE8C = 4960;
    }
    var_CE92 = 4910;
    var_CE96 = var_D677;
    var_CE9C = 5150;
    if (var_CF90 == 6 && var_D602.bit.b12 == 1) {
        if (a1 < (float)var_CE8C) {
            if (var_CE93 == 0) {
                var_CDE4++;
                if (var_CDE4 > var_CE8D) {
                    var_CDE4 = 0;
                    var_CE93 = 1;
                    var_CE62 = var_D28E + 2000.0f;
                    var_CE68 = var_CE62;
                    var_CE94 = (var_D6D2 - var_CE62) / 15500.0f;
                    var_CE5C = (float)var_CE8C;
                    var_CE66 = (float)var_CE92;
                }
            } else {
                var_CE5E = var_CE68;
                var_CE68 = var_CE62 + (var_D6D2 - var_CE62) * ((var_CE5C - a1) / (var_CE5C - var_CE66));
                limitf(&var_CE68, var_D6D2, -var_D6D2);
                if (var_CE68 < var_CE5E) {
                    var_CE68 = var_CE5E;
                }
            }
        } else if (var_CE93 == 0) {
            var_CE94 = 0.0f;
            var_CDE4 = 0;
            var_CDE5 = 0;
            var_CE5E = 0.0f;
        } else if (fabsf(a1 - 5000.0f) < 20.0f) {
            var_CDE5++;
            if (var_CDE5 > 19500) {
                var_CDE5 = 19500;
                var_CE68 = var_CE68 - var_CE94;
                if (var_CE68 <= var_CE62) {
                    var_CE68 = var_CE62;
                    var_CE93 = 0;
                }
            }
        } else if (a1 - 20.0f > 5000.0f) {
            var_CE93 = 0;
            var_CDE5 = 0;
        } else {
            var_CDE5 = 0;
        }
    } else {
        var_CE93 = 0;
        var_CE94 = 0.0f;
        var_CDE4 = 0;
        var_CDE5 = 0;
        var_CE68 = 0.0f;
        var_CE5E = 0.0f;
    }
    if (var_CF90 == 6 && var_D602.bit.b3 == 1) {
        if (a1 > (float)var_CE96) {
            if (var_CE9D == 0) {
                var_CDD4++;
                if (var_CDD4 > var_CE97) {
                    var_CDD4 = 0;
                    var_CE9D = 1;
                    var_CE62 = var_D28E + 2000.0f;
                    var_CE42 = var_CE62;
                    var_CE9E = (var_D6D2 + var_CE62) / 15500.0f;
                    var_CE4E = (float)var_CE96;
                    var_CE3C = (float)var_CE9C;
                }
            } else {
                var_CE40 = var_CE42;
                var_CE42 = var_CE62 - (var_D6D2 + var_CE62) * (a1 - var_CE4E) / (var_CE3C - var_CE4E);
                limitf(&var_CE42, var_D6D2, -var_D6D2);
                if (var_CE42 > var_CE40) {
                    var_CE42 = var_CE40;
                }
            }
        } else if (var_CE9D == 0) {
            var_CE9E = 0.0f;
            var_CDD4 = 0;
            var_CDD2 = 0;
            var_CE40 = 0.0f;
        } else if (fabsf(a1 - 5000.0f) < 20.0f) {
            var_CDD2++;
            if (var_CDD2 > 15000) {
                var_CDD2 = 16000;
                var_CE42 += var_CE9E;
                if (var_CE42 >= var_CE62) {
                    var_CE42 = var_CE62;
                    var_CE9D = 0;
                }
            }
        } else if (a1 + 20.0f < 5000.0f) {
            var_CE9D = 0;
            var_CE42 = 0.0f;
        } else {
            var_CDD2 = 0;
        }
    } else {
        var_CE9D = 0;
        var_CE9E = 0.0f;
        var_CDD4 = 0;
        var_CDD2 = 0;
        var_CE42 = 0.0f;
        var_CE40 = 0.0f;
    }
    if (var_CF90 == 6) {
        if (var_D24C > 2530.0f) {
            if (var_CEA0 == 0) {
                var_CEA0 = 1;
                var_CE62 = var_D28E;
                var_CE3A = var_D28E;
                var_CE44 = var_D6D2 * 0.01f;
                var_CE3E = -var_D6D2 * 0.85f;
                var_CDDD = 70;
                var_CDE7 = var_D70E;
            } else {
                if (var_CDE7 != (unsigned long)var_D70E) {
                    var_CEA0 = 0;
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
                var_CDE7 = var_D70E;
            }
        } else if (var_CEA0 == 0) {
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
                    var_CEA0 = 0;
                }
            }
        }
    } else {
        var_CEA0 = 0;
        var_CE3A = 0.0f;
        var_CE3E = 0.0f;
        var_CE44 = 0.0f;
        var_CDDD = 0;
    }
    if (var_CEA0 == 1) {
        var_CEA2 = var_CE3A;
    } else if (var_CE93 == 1) {
        var_CEA2 = var_CE68;
    } else if (var_CE9D == 1) {
        var_CEA2 = var_CE42;
    } else {
        var_CEA2 = var_D6D2;
    }
    limitf(&var_CEA2, var_D6D2, -var_D6D2);
}

/* 3E888F */
void freq_resp_reset(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 4) {
            freq_response_it(var_D286);
        } else {
            var_CE93 = 0;
            var_CE9D = 0;
            var_CEA0 = 0;
            var_CEA2 = 0.0f;
        }
    } else {
        var_CE93 = 0;
        var_CE9D = 0;
        var_CEA0 = 0;
        var_CEA2 = 0.0f;
    }
}

/* 3E88B4 */
float dc_side_power_limit(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc2 = var_D6CA;
    if (var_D088 > 5700.0f) {
        loc0 = 28.0f;
    } else if (var_D088 > var_D6E2 + 400.0f) {
        loc0 = (var_D088 - var_D6E2) * 0.1f * 0.4f;
    } else if (var_D088 > var_D6E2) {
        loc0 = (var_D088 - var_D6E2) * 0.1f * 0.2f;
    }
    limitf(&loc0, 70.0f, 0.0f);
    loc2 = loc2 - loc0 * loc2 * 0.01f;
    if (var_D70E == 1) {
        var_D2BA = (var_D0A6 - var_D6DC) * 0.01f;
        var_D2BC = 0.3125f;
        var_D2BE = 0.1f;
        var_D2C0 = 0.0f;
        var_D2C2 = 11500.0f;
        var_D2C4 = -11500.0f;
        pi_step(&var_D2BA);
        if (var_D2CA > 11500.0f) {
            var_D2CA = 11500.0f;
        } else if (var_D2CA < -11500.0f) {
            var_D2CA = -11500.0f;
        }
        var_CE4C = var_D6CA - var_D2CA;
    } else {
        var_D2C8 = 0.0f;
        var_D2CA = 0.0f;
        var_CE4C = var_D6CA;
    }
    rate_limit(&var_CE4C, var_CE60, 100.0f, -100.0f);
    limitf(&var_CE4C, var_D6CA, 0.0f);
    var_CE60 = var_CE4C;
    if (loc2 > var_CE4C) {
        loc2 = var_CE60;
    }
    limitf(&loc2, var_D6CA, 0.0f);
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
    loc2 = var_D6CA;
    if (var_D0AC > var_D6F4) {
        loc6 = var_D0AC - var_D6F4;
    }
    if (var_D0AE > var_D6F0) {
        loc4 = var_D0AE - var_D6F0;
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
    var_D244 = var_D24C;
    var_D246 = var_D24C;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            loc2 = var_D6CE * 1.1f;
            loc0 = var_D6CA * 0.0004167f;
        } else if (var_D1C8 == 13) {
            loc2 = var_D6CE * 1.08f;
            loc0 = var_D6CA * 0.0004167f;
        } else {
            if (var_D65C > 50) {
                loc2 = (float)(unsigned long)(var_D65C - 50);
            } else {
                loc2 = var_D6CE * 1.1f;
            }
            loc0 = 20.0f;
        }
        if (var_D244 > loc2) {
            if (var_CF90 == 5) {
                var_CDDA++;
                if (var_CDDA >= 5) {
                    var_CDDA = 0;
                    if (var_CDDC == 0) {
                        var_CDDC = 1;
                        var_CE48 = var_CFAC;
                    } else {
                        var_CE48 = var_CE48 - loc0;
                    }
                    limitf(&var_CE48, var_D6CA, var_D6CA * 0.22f);
                }
            } else {
                var_CDDA++;
                if (var_CDDA >= 5) {
                    var_CDDA = 0;
                    var_CDDC = 0;
                    var_CE48 += loc0;
                    if (var_CE48 >= var_D6CA) {
                        var_CE48 = var_D6CA;
                    }
                }
            }
        } else if (var_D244 > 2300.0f) {
            var_CDDA++;
            if (var_CDDA > 5) {
                var_CDDA = 0;
                var_CDDC = 0;
                var_CE48 += loc0;
                if (var_CE48 >= var_D6CA) {
                    var_CE48 = var_D6CA;
                }
            }
        } else if (var_D244 < var_D6F6) {
            if (var_D6F6 != 0.0f) {
                var_CE48 = var_D246 * (var_D6CA / var_D6F6);
            }
        } else {
            var_CE48 = var_D6CA;
        }
    } else {
        var_CE48 = var_D6CA;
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
    var_D244 = var_D24C;
    var_D246 = var_D24C;
    var_CE50 = var_CE50 * 0.9f + var_D244 * 0.1f;
    var_CE4A = var_CE4A * 0.9f + var_D246 * 0.1f;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            loc2 = var_D6CE * 1.1f;
            loc0 = var_D6CA * 0.0004f;
        } else {
            loc2 = var_D6CE * 1.1f;
            loc0 = var_D6CA * 0.00029f;
        }
        if (var_CE50 > loc2) {
            if (var_D602.bit.b6 == 1) {
                if (var_CF90 == 5) {
                    var_CDD9++;
                    if (var_CDD9 >= 5) {
                        var_CDD9 = 0;
                        if (var_CDD8 == 0) {
                            var_CDD8 = 1;
                            var_CE46 = var_CFAC;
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
                limitf(&var_CE46, var_D6CA, var_D6CA * 0.1f);
            } else {
                var_CE46 = var_D6CA;
            }
        } else if (var_CE50 > 2300.0f) {
            var_CDD9++;
            if (var_CDD9 > 5) {
                var_CDD9 = 0;
                var_CDD8 = 0;
                var_CE46 += loc0;
                if (var_CE46 >= var_D6CA) {
                    var_CE46 = var_D6CA;
                }
            }
        } else if (var_CE50 < var_D6F6) {
            if (var_D6F6 != 0.0f) {
                var_CE46 = var_D246 * (var_D6CA / var_D6F6);
            }
        } else {
            var_CE46 = var_D6CA;
        }
    } else {
        var_CE46 = var_D6CA;
    }
    return var_CE46;
}

/* 3E8CA1 */
float export_power_limit(void)
{
    var_CE10 = var_D6CA;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D602.bit.b0 == 1 && (var_D70E == 0 || var_D70E == 2)) {
            if (var_CF99.bit.b2 == 1) {
                var_CE14 += var_D6CA * 0.005f;
                if (var_CE14 > fabsf(var_D6FA)) {
                    var_CE14 = fabsf(var_D6FA);
                }
            } else {
                var_D700 = fabsf(var_D28E);
                var_D6FC = var_D700 + var_D6F8 + var_D6FA;
                limitf(&var_D6FC, var_D6CA, 0.0f);
                var_D6FE += (var_D6FC - var_D6FE) * 0.03f;
                limitf(&var_D6FE, var_D6CA, 0.0f);
                var_CE14 = var_D6FE;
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
    loc0 = (float)var_D70A;
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D600.bit.b6 == 1 && 0 == var_CF99.bit.b2 && var_D747 == 0) {
            loc2 = loc0 * var_D24C;
            var_CE0C = -(var_D28E + var_D6F8 - loc2);
            limitf(&var_CE0C, var_D6CA * 1.07f, 0.0f);
            var_CE0A += (var_CE0C - var_CE0A) * 0.015f;
            limitf(&var_CE0A, var_D6CA * 1.07f, 0.0f);
            var_CE06 = var_CE0A;
        } else {
            var_CE06 = var_D6CA * 1.07f;
        }
    } else {
        var_CE06 = var_D6CA * 1.07f;
    }
    if (var_D24C != 0.0f) {
        var_CE08 = 1.4142135f / var_D24C;
    }
    return var_CE06 * var_CE08 * 10.0f;
}

/* 3E8DF2 */
float soft_start_ramp(void)
{
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_CF9B == 1) {
            if (var_CFC8 == 1 || var_CF90 == 6) {
                var_CDDB++;
                if (var_CDDB >= 5) {
                    var_CDDB = 0;
                    if (0 == var_D601.bit.b2) {
                        if (var_CF90 == 6) {
                            var_CE12 += (float)var_D680 * var_D6D2 * 1.6666667e-06f;
                        } else {
                            var_CE12 += (float)var_D680 * var_D6CA * 1.6666667e-06f;
                        }
                    } else if (var_CF90 == 6) {
                        var_CE12 += (float)var_D694 * var_D6D2 * 1.6666667e-06f;
                    } else {
                        var_CE12 += (float)var_D694 * var_D6CA * 1.6666667e-06f;
                    }
                }
            } else {
                var_CE12 += var_D6CA * 0.00016666666f;
            }
        } else {
            var_CE12 += var_D6CA * 0.00016666666f;
        }
        if (var_CE12 > var_D6CA) {
            var_CE12 = var_D6CA;
            var_D601.bit.b4 = 1;
            if (var_CFC8 == 1) {
                var_CF9B = 0;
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
    var_CF9C = soft_start_ramp();
    var_CFA6 = dc_side_power_limit();
    var_CFA4 = temp_derate_limit();
    var_CFA0 = volt_watt_limit();
    var_CFA2 = var_D6CA;
    var_CF9E = ofr_power_limit();
    var_CFA8 = export_power_limit();
    var_CFAC = min7f(var_CF9C, var_CF9E, var_CFA4, var_CFA0, var_CFA6, var_D6CA, var_CFA2);
    var_CFAE = p_limit_by_q();
    var_CFB0 = active_power_rate_limit();
    var_CFAC = min3f(var_CFAC, var_CFAE, var_CFB0);
    if (var_D24C != 0.0f) {
        if (var_CFA8 < var_CFAC) {
            loc2 = var_CFA8 * 1.4142135f * 10.0f;
            loc6 = loc2 / var_D24C;
            if (loc6 < 5.0f) {
                loc6 = 5.0f;
            }
            loc2 = (var_CFAC + var_D276) * 1.4142135f * 10.0f;
            loc4 = -loc2 / var_D24C;
            if (loc4 > -5.0f) {
                loc4 = -5.0f;
            }
        } else {
            loc2 = (var_CFAC + var_D276) * 1.4142135f * 10.0f;
            loc6 = loc2 / var_D24C;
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
        if (var_D69C == 1) {
            if (var_D601.bit.b4 == 1 && var_D353 >= var_D69D) {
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
        var_C312 = loc6;
        var_C314 = loc4;
        EINT;
    }
}

/* 3E9006 */
void reactive_power_update(void)
{
    float loc0;
    loc0 = 0.0f;
    var_D1C4 = var_D6CA;
    if (var_CF90 == 5 || var_CF90 == 6) {
        var_D1C2 = 6.2831855f * (float)var_D19B * var_D24C * var_D24C * 0.0000084f * 0.001f;
        switch (var_D647) {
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
            var_CE18 = q_of_u_lockin(var_D24C);
            break;
        case 7:
            var_CE18 = 0.0f;
            break;
        case 8:
        case 9:
            var_CE18 = q_of_u_fixed(var_D24C);
            break;
        default:
            var_CE18 = 0.0f;
            break;
        }
        var_D1C0 = var_D1C2 + var_CE18;
    } else {
        var_D1C0 = 0.0f;
        var_D1C2 = 0.0f;
        var_CE18 = 0.0f;
    }
    if (0.0f != var_D24C) {
        loc0 = 1.4142135f * var_D1C0 * 10.0f / var_D24C;
    }
    limitf(&loc0, var_D6D0 * 0.8f, -var_D6D0 * 0.8f);
    var_CE2C = var_C308;
    rate_limit(&loc0, var_CE2C, 1.0f, -1.0f);
    DINT;
    var_C308 = loc0;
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
    if (var_D2E0 >= 4) {
        if (var_D692 > var_CDE6 && var_D692 <= var_CDD7 || var_D692 >= var_CDD5 && var_D692 <= var_CDD6) {
            var_CE28 = (10000.0f - (float)var_D692) * 0.0001f;
        } else {
            var_CE28 = 1.0f;
        }
        if (0.0f != var_CE28) {
            if (var_D692 > 10000) {
                if (var_D28E > 3000.0f) {
                    loc0 = 1000.0f;
                }
            } else if (var_D28E < -3000.0f) {
                loc0 = 1000.0f;
            } else loc0 = loc0;
            var_CE2E = var_D28E * (sqrt(1.0f - var_CE28 * var_CE28) / var_CE28) + loc0;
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
    var_CE36 = (float)var_D2E0;
    if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
        if (var_D24C > (float)var_D68D && var_CE36 >= 50.0f) {
            var_CDE8 = 1;
        } else if (var_D24C < (float)var_D68E || var_CE36 < 50.0f) {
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
        loc0 = var_D28E;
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
    if (var_D27E > var_D1C4 * 0.95f && var_D691 > 95) {
        if (var_D28E >= 0.0f) {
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
        if (var_D24C > (float)var_D68D) {
            var_CDC2 = 1;
        } else if (var_D24C < (float)var_D68E) {
            var_CDC2 = 0;
        }
    }
    if (var_CDC2 == 1 || var_D1C8 != 4) {
        if (var_D685 > 100 || var_D686 > 100 || var_D2E0 < 5) {
            var_CE1E = 1.0f;
            var_CE30 = 0.0f;
        } else {
            if (var_D689 > 2000 && var_D689 < 10000) {
                var_D689 = 2000;
            } else if (var_D689 > 10000 && var_D689 < 18000) {
                var_D689 = 18000;
            }
            if (var_D68A > 2000 && var_D68A < 10000) {
                var_D68A = 2000;
            } else if (var_D68A > 10000 && var_D68A < 18000) {
                var_D68A = 18000;
            }
            if (var_D68B > 2000 && var_D68B < 10000) {
                var_D68B = 2000;
            } else if (var_D68B > 10000 && var_D68B < 18000) {
                var_D68B = 18000;
            }
            if (var_D68C > 2000 && var_D68C < 10000) {
                var_D68C = 2000;
            } else if (var_D68C > 10000 && var_D68C < 18000) {
                var_D68C = 18000;
            }
            if (var_D2E0 <= var_D686) {
                                var_D1C6 = pf_curve_interp((float)var_D2E0, (float)(int)var_D685, (float)(int)var_D689, (float)(int)var_D686, (float)(int)var_D68A);
            } else if (var_D687 <= 100 && var_D2E0 > var_D686 && var_D2E0 <= var_D687) {
                                var_D1C6 = pf_curve_interp((float)var_D2E0, (float)(int)var_D686, (float)(int)var_D68A, (float)(int)var_D687, (float)(int)var_D68B);
            } else if (var_D688 <= 100 && var_D2E0 > var_D687) {
                                var_D1C6 = pf_curve_interp((float)var_D2E0, (float)(int)var_D687, (float)(int)var_D68B, (float)(int)var_D688, (float)(int)var_D68C);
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
            var_CE30 = var_D28E * (sqrt(1.0f - var_CE1E * var_CE1E) / var_CE1E);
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
    if (var_D690 != 0 && var_D690 <= 60) {
        if (var_D647 == 4) {
            var_CE20 = var_D1C4 * (float)var_D690 * 0.01f;
        } else {
            var_CE20 = -var_D1C4 * (float)var_D690 * 0.01f;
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
        if (var_D647 == 9) {
            if (var_CE1C >= 2415.0f && var_CE1C < 2530.0f) {
                loc0 = -(var_D1C4 * 0.436f) * (2530.0f - var_CE1C) / 115.0f;
                return loc0;
            } else if (var_CE1C >= 1955.0f && var_CE1C < 2415.0f) {
                loc0 = -var_D1C4 * 0.436f;
                return loc0;
            } else {
                return 0.0f;
            }
        } else if (var_D647 == 8) {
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
        if (var_CE8B == 0) {
            var_CE86 += 20;
        }
        break;
    case 2:
        if (var_CE8B == 0 && var_CE86 >= 20) {
            var_CE86 -= 20;
        }
        break;
    case 6:
        if (var_CE86 >= 25) {
            var_CE86 -= 25;
        }
        break;
    case 7:
    case 3:
        var_CE86 += 2;
        break;
    case 8:
    case 4:
        if (var_CE86 >= 2) {
            var_CE86 -= 2;
        }
        break;
    }
}

/* 3E9766 */
void autotest_run(void)
{
    if (var_D1C8 == 4) {
        if (var_CE80 == 0) {
            var_CE86 = 0;
            var_CDC7 = 0;
            var_CE8A = 0;
        } else if (var_CE80 == 1) {
            var_CE80 = 2;
            var_CDC7 = 0;
            var_CE8A = 0;
            var_CE81 = 0;
            var_CE83 = 0;
            var_CE82 = 0;
            var_CE85 = 0;
            var_CE86 = 0;
            var_CE84 = 0;
            var_CDC1 = 0;
        } else if (var_CE80 == 2) {
            if (var_CF90 == 5 || var_CF90 == 6) {
                var_CDC1 = 0;
                if (var_CE84 < 250) {
                    if (var_CE84 == 0) {
                        if (var_CDC7 <= 8) {
                            var_CDC7++;
                        }
                        var_CE8A = 0;
                        var_CE83 = 0;
                        var_CDC6 = 27;
                        var_CE8B = 0;
                        switch (var_CDC7) {
                        case 5:
                            var_CE86 = (unsigned int)var_D24C;
                            var_CDC4 = var_D66B * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D65C;
                            break;
                        case 2:
                            var_CE86 = (unsigned int)var_D24C;
                            var_CDC4 = var_D66C * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D65D;
                            break;
                        case 7:
                            var_CE86 = var_D19B;
                            var_CDC4 = var_D66F * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D660;
                            break;
                        case 8:
                            var_CE86 = var_D19B;
                            var_CDC4 = var_D670 * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D661;
                            break;
                        case 1:
                            var_CE86 = (unsigned int)var_D24C;
                            var_CDC4 = var_D66D * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D65E;
                            break;
                        case 6:
                            var_CE86 = (unsigned int)var_D24C;
                            var_CDC4 = var_D66E * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D65F;
                            break;
                        case 3:
                            var_CE86 = var_D19B;
                            var_CDC4 = var_D671 * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D662;
                            break;
                        case 4:
                            var_CE86 = var_D19B;
                            var_CDC4 = var_D672 * 20 + 20;
                            var_CE87 = var_CDC4;
                            var_CE88 = var_D663;
                            break;
                        default:
                            var_CE8A = 5;
                            var_CE8B = 0;
                            break;
                        }
                    } else if (var_CE84 == 249) {
                        var_CE8A = 1;
                    }
                    var_CE84++;
                    var_CE81 = 0;
                } else if (var_CE84 == 250) {
                    var_CE84++;
                    autotest_ramp();
                    var_CE81++;
                    if (var_CE81 > 300) {
                        var_CE8A = 4;
                        var_CE85 = var_CE86;
                        var_CE82 = var_CE83;
                    }
                } else if (var_CE84 < 300) {
                    var_CE84++;
                } else {
                    var_CE84 = 250;
                }
            } else {
                var_CE84 = 0;
                if (var_CF92.bit.b12 == 1 || var_CF92.bit.b15 == 1) {
                    if (var_CE81 != 0) {
                        if (var_CE82 + var_CDC6 < var_CDC4 || var_CDC4 + var_CDC6 < var_CE82) {
                            var_CE8A = 4;
                        } else {
                            var_CE8A = 2;
                        }
                    } else {
                        var_CE8A = 3;
                    }
                    var_CDC1++;
                    if (var_CDC1 > 500) {
                        var_CE8A = 3;
                    }
                } else if (var_CF90 != 1) {
                    var_CDC1++;
                    if (var_CDC1 > 9000) {
                        var_CE8A = 3;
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
        var_CE38 += (unsigned long)(unsigned int)var_D24C;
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
    if ((var_CF90 == 5 || var_CF90 == 6) && var_D718 == 1) {
        var_CDC9++;
        if (var_CDC9 > 1000) {
            var_CE24 = var_CE24 * 0.9f + var_D27A * 0.1f;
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
                if (var_CDFF >= var_D676) {
                    var_CDFF = 0;
                    var_CF97.bit.b0 = 1;
                }
            } else if (fabsf(var_CE24) > (float)var_D669) {
                var_CDFE++;
                if (var_CDFE >= var_D675) {
                    var_CDFE = 0;
                    var_CF97.bit.b0 = 1;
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
        if (var_CF97.bit.b0 == 1) {
            var_CDFE++;
            if (var_CDFE > 1500) {
                var_CDFE = 0;
                var_CF97.bit.b0 = 0;
            }
        }
    }
    DINT;
    var_C32A = var_CE22;
    EINT;
}

struct rocof_s { float hz; float n; unsigned int on; unsigned int lim; unsigned int trip; unsigned int r; float rate; };
void rocof_detect(struct rocof_s *p)
{
    float x;
    x = p->hz;
    if (p->on == 1) {
        var_CE32 = x;
        var_CE1A += var_CE26 - var_CE32;
        var_CE26 = x;
        var_CDFD++;
        if ((float)var_CDFD > p->n) {
            if (fabsf(var_CE1A) > (float)p->lim) {
                p->trip = 1;
            } else {
                p->trip = 0;
            }
            p->rate = var_CE1A;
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
        p->trip = 0;
    }
}

/* 3E9AAD */
void grid_freq_protect(void)
{
if (var_C014 < 10 || var_D18C == 0) return; {
        if ((var_CDC7 == 3 || var_CDC7 == 4 || var_CDC7 == 7 || var_CDC7 == 8) && (var_CF90 == 5 || var_CF90 == 6)) {
            var_CDF1 = var_CE86;
            if (var_CDC7 == 3 || var_CDC7 == 4) {
                var_D681 = 0;
            } else if (var_CDC7 == 7 || var_CDC7 == 8) {
                var_D681 = 3;
            }
        } else {
            var_CDF1 = var_D19B;
            if (var_CDC7 == 8) {
                var_D681 = 0;
            }
        }
        var_CDCE = var_D660;
        var_CDD1 = var_D661;
        var_CDD0 = var_D662;
        var_CDCB = var_D663;
        if (var_D1C8 != 4) {
            var_D681 = 0;
        }
        if (var_CF92.bit.b15 == 1) {
            if (var_D681 != 3 && var_CDF1 < var_CDCE && var_CDF1 > var_CDD1 || var_D681 == 3 && var_CDF1 < var_CDD0 && var_CDF1 > var_CDCB) {
                var_CDF2++;
                if (var_CDF2 >= 250) {
                    var_CDF2 = 0;
                    var_CF92.bit.b15 = 0;
                }
            } else {
                var_CDF2 = 0;
            }
            if (var_CDC7 == 3 || var_CDC7 == 4 || var_CDC7 == 7 || var_CDC7 == 8) {
                var_CE83 = 0;
            }
        } else {
            if (var_CDF1 >= var_CDD0 && var_D24C != 0.0f) {
                var_CDF0++;
                if (var_CDF0 >= var_D671) {
                    var_CDF0 = 0;
                    var_CF92.bit.b15 = 1;
                    if (var_D1C8 == 7 || var_D1C8 == 4) {
                        var_CE85 = var_CE86;
                        var_CE89 = var_CE85;
                        var_CE82 = var_CE83 + 20;
                    }
                }
            } else if (var_CDF1 <= var_CDCB && var_D24C != 0.0f) {
                if (var_CDC7 != 8) {
                    var_CDEF++;
                    if (var_CDEF >= var_D672) {
                        var_CDEF = 0;
                        var_CF92.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            var_CE85 = var_CE86;
                            var_CE89 = var_CE85;
                            var_CE82 = var_CE83 + 20;
                        }
                    }
                }
            } else {
                var_CDEF = 0;
                var_CDF0 = 0;
                if (var_CDC7 == 3 || var_CDC7 == 4) {
                    var_CE83 = 0;
                }
            }
            if (var_D681 == 3 && var_D1C8 == 4 || var_D1C8 == 8 || var_D1C8 == 12 || var_D1C8 == 2 || var_D1C8 == 15 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11 || var_D1C8 == 16 || var_D1C8 == 17) {
                if (var_CDF1 >= var_CDCE && var_D24C != 0.0f) {
                    var_CDEE++;
                    if (var_CDEE >= var_D66F) {
                        var_CDEE = 0;
                        var_CF92.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            var_CE85 = var_CE86;
                            var_CE89 = var_CE85;
                            var_CE82 = var_CE83 + 20;
                        }
                    }
                } else if (var_CDF1 <= var_CDD1 && var_D24C != 0.0f) {
                    var_CE01++;
                    if (var_CE01 >= var_D670) {
                        var_CE01 = 0;
                        var_CF92.bit.b15 = 1;
                        if (var_D1C8 == 4) {
                            var_CE85 = var_CE86;
                            var_CE89 = var_CE85;
                            var_CE82 = var_CE83 + 20;
                        }
                    }
                } else {
                    var_CE01 = 0;
                    var_CDEE = 0;
                    if (var_CDC7 == 7 || var_CDC7 == 8) {
                        var_CE83 = 0;
                    }
                }
            }
        }
        if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 9 || var_D1C8 == 11) {
            var_CE74 = 1;
            var_CE70 = (float)var_D19B;
            var_CE72 = 25.0f;
            var_CE75 = 110;
            rocof_detect(&var_CE70);
        } else {
            var_CE76 = 0;
        }
        if (var_CE76 == 1 || var_CF92.bit.b15 == 1) {
            var_CF92.bit.b15 = 1;
        } else {
            var_CF92.bit.b15 = 0;
        }
    }
}

/* 3E9C6B */
void grid_volt_trip_std(void)
{
    if (var_D24A < (float)var_D65F) {
        var_CDEC = 0;
        var_CDF9 = 0;
        var_CDEA++;
        var_CDEB++;
        if (var_CDEA > var_D66E) {
            var_CF92.bit.b12 = 1;
            var_CDEA = 0;
            var_CDEB = 0;
        }
    } else if (var_D24A < (float)var_D65D) {
        var_CDEC = 0;
        var_CDF9 = 0;
        var_CDEB++;
        if (var_CDEB > var_D66C) {
            var_CF92.bit.b12 = 1;
            var_CDEA = 0;
            var_CDEB = 0;
        }
    } else if (var_D24A > (float)var_D65E) {
        var_CDEA = 0;
        var_CDEB = 0;
        var_CDF9++;
        var_CDEC++;
        if (var_CDF9 >= var_D66D) {
            var_CF92.bit.b12 = 1;
            var_CDEC = 0;
            var_CDF9 = 0;
        }
    } else if (var_D24A > (float)var_D65C) {
        var_CDEA = 0;
        var_CDEB = 0;
        var_CDEC++;
        if (var_CDEC > var_D66B) {
            var_CF92.bit.b12 = 1;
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
        if (var_CDCA > var_D668) {
            var_CDF8++;
            if (var_CDF8 >= 50) {
                var_CF92.bit.b12 = 1;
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
        var_CF93.bit.b15 = 1;
    } else {
        var_CDF3++;
        if (var_CDF3 > 100) {
            var_CDF3 = 0;
            var_CF93.bit.b15 = 0;
        }
        if ((var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) && (var_CF90 == 5 || var_CF90 == 6)) {
            var_CDF5 = var_CE86;
        } else {
            var_CDF5 = (unsigned int)var_D24A;
        }
        var_CDCE = var_D65C;
        var_CDD1 = var_D65D;
        var_CDCB = var_D65F;
        var_CDD0 = var_D65E;
        if (var_CF92.bit.b12 == 1) {
            if (var_CDF5 >= var_CDD1 && var_CDF5 <= var_CDCE && var_CDCA <= var_D668) {
                var_CDFC++;
                if (var_CDFC > 100) {
                    var_CF92.bit.b12 = 0;
                    var_CDFC = 0;
                }
            } else {
                var_CDFC = 0;
            }
            if (var_D1C8 == 4 && (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6)) {
                var_CE83 = 0;
            }
        } else {
            if (var_D1C8 == 4) {
                if (var_CDF5 > var_CDD0) {
                    var_CDFB++;
                    var_CDFA = 0;
                    if (var_CDC7 == 1) {
                        if (var_CDFB > 2) {
                            var_CE8B = 1;
                        }
                        if (var_CDFB >= var_D66D) {
                            var_CF92.bit.b12 = 1;
                            if (var_D1C8 == 4) {
                                var_CE85 = var_CE86;
                                var_CE89 = var_CE85;
                                var_CE82 = var_CE83 + 20;
                            }
                            var_CDFB = 0;
                        }
                    } else if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                        var_CE83 = 0;
                    } else if (var_CDFB >= var_D66D) {
                        var_CF92.bit.b12 = 1;
                        var_CDFB = 0;
                    }
                } else if (var_CDF5 > var_CDCE) {
                    var_CDFA++;
                    var_CDFB = 0;
                    if (var_CDC7 != 5) {
                        var_CDFA = 0;
                    } else if (var_CDFA > 1) {
                        var_CE8B = 1;
                    }
                    if (var_CDC7 == 1) {
                        if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                            var_CE83 = 0;
                        }
                    } else if (var_CDFA >= var_D66B) {
                        var_CF92.bit.b12 = 1;
                        if (var_D1C8 == 4) {
                            var_CE85 = var_CE86;
                            var_CE89 = var_CE85;
                            var_CE82 = var_CE83 + 20;
                        }
                        var_CDFA = 0;
                    }
                } else if (var_CDF5 < var_CDCB) {
                    var_CDFB++;
                    var_CDFA = 0;
                    if (var_CDFB >= var_D66E) {
                        var_CF92.bit.b12 = 1;
                        if (var_D1C8 == 4) {
                            var_CE85 = var_CE86;
                            var_CE89 = var_CE85;
                            var_CE82 = var_CE83 + 20;
                        }
                        var_CDFB = 0;
                    }
                } else if (var_CDF5 < var_CDD1) {
                    var_CDFA++;
                    var_CDFB = 0;
                    if (var_CDFA > 1) {
                        var_CE8B = 1;
                    }
                    if (var_CDC7 != 6) {
                        if (var_CDFA >= var_D66C) {
                            var_CF92.bit.b12 = 1;
                            if (var_D1C8 == 4) {
                                var_CE85 = var_CE86;
                                var_CE89 = var_CE85;
                                var_CE82 = var_CE83 + 20;
                            }
                            var_CDFA = 0;
                        }
                    } else {
                        var_CDFA = 0;
                        if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                            var_CE83 = 0;
                        }
                    }
                } else {
                    var_CDFB = 0;
                    var_CDFA = 0;
                    var_CE8B = 0;
                    if (var_CDC7 == 1 || var_CDC7 == 2 || var_CDC7 == 5 || var_CDC7 == 6) {
                        var_CE83 = 0;
                    }
                }
                if (var_CDCA > var_D668) {
                    var_CDF4++;
                    if (var_CDF4 >= var_D66D) {
                        var_CF92.bit.b12 = 1;
                        var_CDF4 = 0;
                    }
                } else {
                    var_CDF4 = 0;
                }
            } else {
                grid_volt_trip_std();
            }
            if (var_D24A > 2900.0f) {
                var_CDF7++;
                if (var_CDF7 >= 2) {
                    var_CF92.bit.b12 = 1;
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
    var_CE6A = var_D24A;
    var_CE6C = var_D24A;
    loc1 = var_D695;
    loc0 = var_D696;
    if (var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 7 || var_D1C8 == 9 || var_D1C8 == 11) {
        if ((var_CF90 == 5 || var_CF90 == 6) && var_D602.bit.b4 == 1) {
            if (var_CE6A <= (float)loc1 && var_D602.bit.b15 == 1) {
                var_CDF6 = 1;
                DINT;
                inv_off();
                EINT;
            } else if (var_CE6C >= (float)loc0 && var_D602.bit.b15 == 1) {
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
            var_CE6E = 250;
        }
    }
}

/* 3E9F5B */
float q_of_u_lockin(float a1)
{
    if (var_D1C8 == 4 || var_D1C8 == 2 || var_D1C8 == 13 || var_D1C8 == 11 || var_D1C8 == 9) {
        if (var_D2E0 > var_D682) {
            var_CE00 = 1;
            var_CDED = 0;
        } else if (var_D2E0 < var_D683) {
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
    if (var_CE0E >= (float)var_D699 || var_CE0E <= (float)var_D697) {
        if (var_CE0E >= (float)var_D69A) {
            loc0 = (float)var_D646;
        } else if (var_CE0E >= (float)var_D699 && var_CE0E < (float)var_D69A) {
            if (var_D69A != (unsigned long)var_D699) {
                loc0 = (float)var_D646 * (var_CE0E - (float)var_D699) / (float)(unsigned long)(var_D69A - var_D699);
            }
        } else if (var_CE0E >= (float)var_D698 && var_CE0E <= (float)var_D697) {
            if (var_D698 != (unsigned long)var_D697) {
                if (var_CE0E >= 3620.0f && var_CE0E <= 3630.0f) {
                    var_CE0E = 3625.0f;
                }
                loc0 = (float)var_D646 * (var_CE0E - (float)var_D697) / (float)(unsigned long)(var_D697 - var_D698);
            }
        } else {
            loc0 = (float)(unsigned long)-var_D646;
        }
        limitf(&loc0, (float)var_D646, (float)(unsigned long)-var_D646);
        var_CE16 = var_D6CA * loc0 * 0.001f;
    } else {
        var_CE16 = 0.0f;
    }
    return var_CE16;
}
