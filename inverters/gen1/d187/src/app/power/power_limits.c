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
unsigned int var_D309 = 0;
unsigned int var_D308 = 0;
unsigned int var_D30A = 0;
unsigned int var_D301 = 0;
unsigned int var_D302 = 0;
unsigned int var_D300 = 0;
union bits16_u var_D307;
unsigned int var_D305 = 0;
unsigned int var_D306 = 0;
unsigned int var_D303 = 0;
unsigned int var_D304 = 0;
unsigned int var_D315 = 0;
unsigned int var_D316 = 0;
unsigned int var_D313 = 0;
unsigned int var_D314 = 0;
unsigned int var_D319 = 0;
unsigned int var_D31A = 0;
unsigned int var_D317 = 0;
unsigned int var_D318 = 0;
unsigned int var_D30D = 0;
unsigned int var_D30E = 0;
unsigned int var_D30B = 0;
unsigned int var_D30C = 150;
unsigned int var_D311 = 0;
unsigned int var_D312 = 0;
unsigned int var_D30F = 0;
unsigned int var_D310 = 0;
float var_D320 = 0;
float var_D322 = 0;
float var_D31C = 0;
float var_D31E = 0;
float var_D32E = 0;
float var_D334 = 0;
float var_D32A = 0;
float var_D32C = 0;
float var_D336 = 0;
float var_D330 = 0;
float var_D332 = 0;
float var_D326 = 0;
float var_D328 = 0;
float var_D324 = 0;
/* ebss-end */

extern float batt_power_blocks(float);
extern void batt_power_setpoint(void);
extern void batt_voltage_monitor(void);
extern void ctl_voltage_limits_set(void);
extern void current_limit_tapers(float);
extern void full_current_trim(void);
extern unsigned int has_batt_fault(void);
extern unsigned int has_grid_fault(void);
extern unsigned int has_pv_fault(void);
extern void hv_current_max_set(void);
extern float pi_step(void *);
extern void soc_floor(void);
extern void soc_power_limits(void);
extern void soft_start_permit(void);
extern void status_led_and_reset(void);

/* 3EC807 */
void task2_control(void)
{
    unsigned long loc0;
    for (;;) {
        loc0 = os_wait(0);
        if (loc0 & 0x1) {
            status_led_and_reset();
            hv_current_max_set();
            ctl_voltage_limits_set();
            soc_floor();
            batt_voltage_monitor();
            full_current_trim();
            batt_power_setpoint();
            soft_start_permit();
        }
    }
}

/* 3EC81F */
void soft_start_permit(void)
{
    if (has_batt_fault() == 0) {
        if (var_D094 < 2200.0f) {
            var_D300++;
            if (var_D300 >= 6000) {
                var_D34C = 1;
                var_D300 = 0;
            }
        } else {
            var_D34C = 1;
            var_D300 = 0;
        }
    } else {
        var_D34C = 0;
        var_D300 = 0;
    }
}

/* 3EC84E */
float batt_power_blocks(float a1)
{
    unsigned int loc1;
    if ((var_CF99.bit.b9 == 1 || var_D721 != 0 && !(var_D34E.all & 0x4) && var_D747 == 0) && a1 <= 3000.0f) {
        a1 = 3000.0f;
    } else if (var_CF99.bit.b11 == 1 && a1 < 0.0f) {
        a1 = 0.0f;
    } else if (var_CF99.bit.b8 == 1 && a1 > 0.0f) {
        a1 = 0.0f;
    }
    if (var_D34E.bit.b5 == 1 && var_D747 == 0 && a1 > -2000.0f) {
        a1 = -2000.0f;
    }
    return a1;
}

/* 3EC8A9 */
void soc_power_limits(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (var_D353 > 90) {
        loc2 = (float)(unsigned long)(var_D353 - 90);
    }
    if (var_D753.bit.b0 == 1) {
        limitf(&loc2, 8.0f, 0.0f);
    } else {
        limitf(&loc2, 10.0f, 0.0f);
    }
    if (var_D747 != 0) {
        var_D368 = var_D6D2 * (1.0f - loc2 * 0.075f);
    } else {
        var_D368 = var_D6D2 * (1.0f - loc2 * 0.095f);
    }
    if (0 != var_D34D.bit.b1) {
        if (var_D747 == 0) {
            var_D368 = 0.0f;
        } else {
            var_D368 = var_D6D2 * 0.05f;
        }
    }
    if (0 != var_D34D.bit.b2) {
        var_D36A = var_D6D4 * 0.1f;
    } else {
        if (var_D353 <= 15) {
            loc0 = (float)(unsigned long)(15 - var_D353);
        }
        limitf(&loc0, 5.0f, 0.0f);
        var_D36A = var_D6D4;
    }
}

/* 3EC955 */
#define MIN2F(a, b) ((a) <= (b) ? (a) : (b))
#define MIN4F(a, b, c, d) MIN2F(d, MIN2F(MIN2F(a, b), c))
void current_limit_tapers(float a1)
{
    float loc14;
    float loc12;
    float loc10;
    float loc8;
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc14 = 0.0f;
    loc12 = 0.0f;
    loc10 = 0.0f;
    loc8 = 0.0f;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    if (var_D721 != 0) {
        var_D358 = 0;
        var_D34A = (unsigned int)var_D280;
        var_D282 = 1500.0f + var_D280;
        var_D345 = (var_D706 + 2) * var_D720;
        if ((float)(int)var_D345 > var_D282) {
            var_D345 = (int)var_D282;
        }
        var_D344 = (var_D705 + 2) * var_D720;
        if ((float)(int)var_D344 > var_D280) {
            var_D344 = (int)var_D280;
        }
        var_D359 = 1;
        if (0 != var_D34F.bit.b6 || 0 != var_D34F.bit.b7) {
            loc14 = var_D280 * (float)var_D359 * 20.0f * 0.01f;
            var_D346 = (float)var_D351 <= loc14 ? (float)var_D351 : loc14;
        } else {
            var_D328 = var_D328 * 0.98f + (480.0f - var_D092) * 0.0225f * 0.02f;
            limitf(&var_D328, 0.9f, 0.0f);
            var_D346 = (int)((float)var_D351 * (1.0f - var_D328));
            if (var_D346 > var_D344) {
                var_D346 = var_D344;
            }
        }
        loc2 = (float)var_D352;
        if (0 != var_D34F.bit.b1 || 0 != var_D34F.bit.b3 || 0 != var_D34F.bit.b6 || 0 != var_D34F.bit.b7) {
            loc12 = var_D282 * (float)var_D359 * 20.0f * 0.01f;
            var_D347 = loc2 <= loc12 ? loc2 : loc12;
        } else {
            var_D32A = var_D32A * 0.98f + (var_D092 - 545.0f) * 0.02571428f * 0.02f;
            limitf(&var_D32A, 0.9f, 0.0f);
            var_D347 = (int)(loc2 * (1.0f - var_D32A));
            if (var_D347 > var_D345) {
                var_D347 = var_D345;
            }
        }
    } else {
        var_D346 = 6000;
        var_D347 = 6000;
    }
var_D346 = (var_D346 = var_D346 >= 8000 ? 8000 : var_D346) <= 100 ? 100 : var_D346;
var_D347 = (var_D347 = var_D347 >= 8000 ? 8000 : var_D347) <= 200 ? 200 : var_D347;
    var_D360 = (float)(int)var_D346 * var_D092 * 0.01f;
    if (var_D360 >= var_D6D2) {
        var_D360 = var_D6D2;
    }
    var_D362 = (float)(int)var_D347 * var_D092 * 0.01f;
    if (var_D362 >= var_D6D4) {
        var_D362 = var_D6D4;
    }
    if (var_D0AE > var_D6F0) {
        loc0 = (var_D0AE - var_D6F0) * 0.1f;
loc0 = (loc0 = loc0 >= 100.0f ? 100.0f : loc0) <= 0.0f ? 0.0f : loc0;
        var_D35C = var_D6D2 - loc0 * (var_D6D2 * 0.05f);
        var_D35E = var_D6D4 - loc0 * (var_D6D4 * 0.05f);
    } else {
        var_D35C = var_D6D2;
        var_D35E = var_D6D4;
    }
    if (var_D090 >= 5200.0f) {
        var_D326 = var_D326 * 0.98f + (var_D090 - 5200.0f) * 0.02f;
        limitf(&var_D326, 500.0f, 0.0f);
        var_D364 = var_D6D2 * (1.0f - var_D326 * 0.0018f);
        var_D366 = var_D6D4 * (1.0f - var_D326 * 0.0018f);
    } else {
        var_D326 = 0.0f;
        var_D364 = var_D6D2;
        var_D366 = var_D6D4;
    }
    if (var_D721 == 0) {
        var_D368 = var_D6D2;
        var_D36A = var_D6D4;
    } else if ((var_D34E.all & 3) != 0 && var_D355 != 0) {
        soc_power_limits();
    }
    if (var_D70E == 0 || var_D70E == 2) {
        var_D2CC = (var_D0A6 - var_D6DC) * 0.01f;
        var_D2CE = 0.3125f;
        var_D2D0 = 0.1f;
        var_D2D2 = 0.0f;
        var_D2D4 = 11500.0f;
        var_D2D6 = -11500.0f;
        pi_step(&var_D2CC);
        if (var_D2DC > 11500.0f) {
            var_D2DC = 11500.0f;
        } else if (var_D2DC < -11500.0f) {
            var_D2DC = -11500.0f;
        }
        var_D322 = var_D6D2 - var_D2DC;
    } else {
        var_D2DA = 0.0f;
        var_D2DC = 0.0f;
        var_D322 = var_D6D2;
    }
    rate_limit(&var_D322, var_D324, 100.0f, -100.0f);
    limitf(&var_D322, var_D6D2, 0.0f);
    var_D324 = var_D322;
    loc10 = MIN4F(var_D35C, var_D360, var_D364, var_D368);
    loc8 = -MIN4F(var_D35E, var_D362, var_D366, var_D36A);
    if (loc10 > var_D322) {
        loc10 = var_D322;
    }
    loc6 = loc10 * 10.0f / a1;
    loc4 = loc8 * 10.0f / a1;
    if (var_D69B == 1) {
        loc6 = 1.0f;
    } else if (var_D69B == 2) {
        loc4 = -1.0f;
    }
    if (var_D34E.bit.b5 == 1 && var_D747 == 0) {
        if (loc4 < -10.0f) {
            if (var_D090 >= 5200.0f) {
                var_D32C += 0.5f;
            } else {
                var_D32C += -0.5f;
            }
            limitf(&var_D32C, 1.0f, -5.0f);
            loc6 = var_D32C;
        } else {
            loc6 = 1.0f;
        }
    }
    limitf(&loc6, var_C20E, -5.0f);
    limitf(&loc4, 0.0f, -var_C20E);
    DINT;
    var_C212 = loc6;
    var_C214 = loc4;
    EINT;
}

/* 3ECDB4 */
void batt_power_setpoint(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_D749 != 0) {
        var_D70E = 1;
    } else if (var_D70E == 1 && var_D69C == 1 && has_pv_fault() == 1 && var_D353 > var_D69D) {
        var_D70E = 0;
    }
    if (var_C001 >= 5) {
        if ((var_C001 == 5 && var_CF90 == 5 || var_C001 == 6 && var_CF90 == 6) && has_batt_fault() == 0) {
            if (var_D70E == 0) {
                if (var_D336 != var_D6F8) {
                    var_D334 = -var_D098 - var_D6F8 * 0.5f;
                }
                var_D336 = var_D6F8;
                if (var_D713 == 0 || var_CF99.bit.b2 == 1) {
                    var_D334 = 0.0f;
                }
                if (var_D334 >= var_D6D2) {
                    var_D334 = var_D6D2;
                }
                if (var_D334 <= -var_D6D2) {
                    var_D334 = -var_D6D2;
                }
            } else if (var_D70E == 1) {
                var_D334 = var_D6D2 * var_D6D6 * 0.01f;
                var_D32E = (float)var_D720 * (float)var_D705 * var_D092 * 0.01f;
                if (var_D334 > var_D32E) {
                    var_D334 = var_D32E;
                }
                if (var_D721 != 0 && var_D353 >= var_D707) {
                    if (var_D747 != 0) {
                        var_D334 = 10000.0f;
                    } else if (!(var_D753.all & 0x1)) {
                        var_D334 = 0.0f;
                    }
                }
            } else {
                var_D334 = -(var_D6D4 * var_D6D8 * 0.01f);
                var_D330 = -((float)var_D720 * (float)var_D706 * var_D092 * 0.01f);
                if (var_D334 < var_D330) {
                    var_D334 = var_D330;
                }
                if (var_D721 != 0 && var_D353 <= var_D709) {
                    if (var_D747 != 0) {
                        if (var_D353 < 4) {
                            var_D334 = -10000.0f;
                        }
                    } else {
                        var_D334 = 0.0f;
                    }
                }
            }
        } else {
            var_D334 = 0.0f;
            var_D336 = var_D6F8;
        }
        if ((var_CE93 == 1 || var_CEA0 == 1 || var_CE9D == 1) && var_D601.bit.b4 == 1) {
            var_D334 = -var_CEA2;
        }
        if (!(var_D601.all & 0x10) && var_CF9C < fabsf(var_D334)) {
            if (var_D334 > 0.0f) {
                var_D334 = var_CF9C;
            } else {
                var_D334 = -var_CF9C;
            }
        }
        loc0 = var_D094;
        limitf(&loc0, 5600.0f, 2000.0f);
        var_D334 = batt_power_blocks(var_D334);
        var_D332 = var_D334 * 10.0f / loc0;
        limitf(&var_D332, var_C20E, -var_C20E);
        var_C216 = var_D332;
        current_limit_tapers(loc0);
    } else {
        var_D334 = 0.0f;
        var_D332 = 0.0f;
        var_C216 = 0.0f;
    }
}

/* 3ECF97 */
void soc_floor(void)
{
    if (var_D721 != 0) {
        if ((var_D34E.all & 3) != 0 && var_D355 != 0) {
            var_D342 = var_D350;
            var_D349 = var_D351;
            if ((var_D349 == 0 || var_D353 >= 100 || var_D34F.bit.b0 == 1 || var_D34D.bit.b1 == 1) && 0 == var_CF95.bit.b9) {
                var_D310 = 0;
                var_D311++;
                if (var_D311 >= 1500) {
                    var_D311 = 0;
                    var_CF99.bit.b8 = 1;
                }
            } else if (var_D353 < 99) {
                var_D311 = 0;
                var_D310++;
                if (var_D310 > 250) {
                    var_D310 = 0;
                    var_CF99.bit.b8 = 0;
                }
            }
            if (var_D753.bit.b0 == 1 && var_D747 == 0) {
                var_CF99.bit.b8 = 0;
            }
            if (var_D72A == 5 || var_D72A == 6) {
                if (var_D709 > var_D708) {
                    var_D708 = var_D709;
                }
                if (var_D708 > 4) {
                    var_D6DA = (float)(unsigned long)(var_D708 - 3);
                } else {
                    var_D6DA = 1.0f;
                }
            } else {
                var_D6DA = 1.0f;
            }
            if ((var_D34E.bit.b12 == 1 || var_D34E.bit.b13 == 1) && var_D302 == 0) {
                var_D303 = var_D353;
                var_D302 = 1;
            } else if (0 == var_D34E.bit.b12 && 0 == var_D34E.bit.b13) {
                var_D303 = 0;
                var_D302 = 0;
            }
            var_D30E = (unsigned int)var_D6DA;
            if (var_D30E <= var_D303) {
                var_D30E = var_D303;
            }
            if (var_D353 <= var_D30E) {
                var_D305++;
                if (var_D305 >= 250) {
                    var_CF99.bit.b9 = 1;
                    var_D305 = 0;
                }
            } else if (var_D30E + 4 <= var_D353) {
                var_CF99.bit.b9 = 0;
            }
            if (var_D30E + 3 >= var_D353) {
                var_CF99.bit.b11 = 1;
            } else if (var_D30E + 7 <= var_D353) {
                var_CF99.bit.b11 = 0;
            }
            if (0 != var_D34D.bit.b0 || 0 != var_D34D.bit.b8 || 0 != var_D34D.bit.b3 || 0 != var_D34D.bit.b5 || 0 != var_D34D.bit.b12) {
                var_CF95.bit.b8 = 1;
            } else {
                var_CF95.bit.b8 = 0;
            }
            if (0 != var_D34F.bit.b11) {
                var_CF99.bit.b10 = 1;
            } else {
                var_CF99.bit.b10 = 0;
            }
            if (var_D747 != 0) {
                var_CF99.bit.b11 = 0;
                var_CF99.bit.b9 = 0;
                var_CF99.bit.b8 = 0;
            }
        } else {
            var_D342 = 580;
            var_D349 = 100;
            var_CF99.bit.b9 = 0;
            var_CF99.bit.b11 = 0;
            var_CF99.bit.b8 = 0;
            var_CF95.bit.b8 = 0;
            var_CF99.bit.b10 = 0;
        }
    } else {
        var_CF99.bit.b8 = 0;
        var_CF99.bit.b9 = 0;
    }
    if (var_D69B == 3 || var_D34E.bit.b4 == 1) {
        var_CF95.bit.b15 = 1;
    } else {
        var_CF95.bit.b15 = 0;
    }
    if (0 == var_D307.bit.b3) {
        var_D30F = 0;
        if (var_CF99.bit.b9 == 1 || var_CF99.bit.b11 == 1) {
            var_D307.bit.b3 = 1;
        }
    } else {
        if (has_grid_fault() == 1) {
            var_D30F = 30000;
        }
        if (0 == var_CF99.bit.b9 && 0 == var_CF99.bit.b11) {
            var_D30F++;
            if (var_D30F > 30000) {
                var_D30F = 0;
                var_D307.bit.b3 = 0;
            }
        } else {
            var_D30F = 0;
        }
    }
}

/* 3ED116 */
void full_current_trim(void)
{
    if (var_D721 != 0) {
        if (var_CF99.bit.b8 == 1) {
            var_D30B++;
            if (var_D30B > 10) {
                var_D30B = 0;
                if (var_D356 > -500) {
                    var_D320 = var_D320 * 0.6f + (float)(int)var_D356 * 0.4f;
                    var_D31C += var_D320 * 0.002f;
                    if (var_D31C > 20.0f) {
                        var_D31C = 20.0f;
                    } else if (var_D31C < -20.0f) {
                        var_D31C = -20.0f;
                    }
                    var_D31E = var_D320 * 0.001f + var_D31C;
                } else {
                    var_D30D++;
                    if (var_D30D > 250) {
                        var_D30D = 0;
                        var_D31E = 0.0f;
                        var_D31C = 0.0f;
                    }
                }
            }
        } else {
            var_D30D = 0;
            var_D31E = 0.0f;
            var_D31C = 0.0f;
        }
    } else {
        var_D30D = 0;
        var_D31E = 0.0f;
        var_D31C = 0.0f;
    }
    limitf(&var_D31E, 20.0f, 0.0f);
    DINT;
    var_C206 = var_D31E;
    EINT;
}

/* 3ED1A9 */
void batt_voltage_monitor(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_D721 != 0) {
        if ((var_D34E.all & 3) != 0 && var_D71F - 20 < var_D355) {
            var_D319++;
            if (var_D319 >= 500) {
                var_D34B = 1;
            }
        } else {
            var_D34B = 0;
            var_D319 = 0;
        }
        if (fabsf(var_D092 - (float)var_D355) > 50.0f && (var_D34E.all & 3) != 0 && var_D355 != 0 && fabsf((float)(int)var_D356) < 200.0f) {
            var_D306 = 0;
            var_D304++;
            if (var_D304 >= 5) {
                var_CF95.bit.b1 = 1;
                var_D304 = 0;
            }
        } else if (fabsf(var_D092 - (float)var_D355) < 30.0f) {
            var_D304 = 0;
            var_D306++;
            if (var_D306 >= 500) {
                var_CF95.bit.b1 = 0;
                var_D306 = 0;
            }
        }
    } else {
        if (var_D092 < 200.0f) {
            var_D306 = 0;
            var_D304++;
            if (var_D304 >= 5) {
                var_CF95.bit.b1 = 1;
                var_D304 = 0;
            }
        } else if (var_D092 > 300.0f) {
            var_D304 = 0;
            var_D306++;
            if (var_D306 >= 5) {
                var_CF95.bit.b1 = 0;
                var_D306 = 0;
            }
        }
        var_D34B = 1;
    }
    if (var_D092 < (float)var_D71F) {
        if (var_D721 == 0 || var_D721 != 0 && (var_D34E.all & 3) != 0) {
            var_D30A++;
            if (var_D30A >= 5) {
                var_CF95.bit.b2 = 1;
                var_D30A = 0;
            }
        } else {
            var_D30A = 0;
        }
    } else if (var_D092 > (float)(unsigned long)(var_D71F + 20)) {
        if (var_D74A == 1) {
            var_D30C = 500;
        } else {
            var_D30C = 150;
        }
        var_D308++;
        if (var_D308 >= var_D30C) {
            var_CF95.bit.b2 = 0;
            var_D308 = 0;
        }
    }
    if (var_D75C < 50 && var_D74A == 1) {
        var_D308 = 0;
        var_CF95.bit.b2 = 1;
    }
    if (var_D721 != 0) {
        loc0 = (float)var_D71E;
    } else {
        loc0 = 560.0f;
    }
    if (var_D092 > loc0 + 20.0f) {
        var_D312++;
        if (var_D312 >= 2) {
            var_CF95.bit.b6 = 1;
            var_D312 = 0;
        }
    } else if (var_D092 > loc0 + 10.0f) {
        var_D309++;
        if (var_D309 >= 50) {
            var_CF95.bit.b6 = 1;
            var_D309 = 0;
        }
    } else if (var_D092 < loc0) {
        var_D301++;
        if (var_D301 >= 500) {
            var_CF95.bit.b6 = 0;
            var_D301 = 0;
        }
    }
    if (var_CF95.bit.b4 == 1) {
        var_D31A++;
        if (var_D31A >= 500) {
            var_CF95.bit.b4 = 0;
            var_D31A = 0;
        }
    } else if (var_C001 == 5) {
        if (var_D094 <= var_D092 * 5.5f - 500.0f || var_D094 >= var_D092 * 5.5f + 500.0f) {
            var_D318++;
            if (var_D318 >= 50) {
                var_CF95.bit.b4 = 1;
                var_D318 = 0;
            }
        } else {
            var_D318 = 0;
        }
    }
    if (var_CF95.bit.b3 == 1) {
        var_D317++;
        if (var_D317 > 500) {
            var_D317 = 0;
            var_CF95.bit.b3 = 0;
        }
    } else {
        var_D317 = 0;
    }
}

/* 3ED357 */
void ctl_voltage_limits_set(void)
{
    var_C208 = 560.0f;
    var_C20A = 460.0f;
}

/* 3ED362 */
void hv_current_max_set(void)
{
    var_C20E = 150.0f;
}

/* 3ED369 */
void status_led_and_reset(void)
{
    if (var_D721 != 0) {
        var_D314++;
        if (var_D314 >= 15) {
            var_D314 = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    } else {
        var_D314++;
        if (var_D314 >= 50) {
            var_D314 = 0;
            GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
        }
    }
    if (var_D70C != 0) {
        var_D313++;
        if (var_D313 > 750) {
            var_D313 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D313 = 0;
    }
    if (sci_end_tag[0] == 69 && sci_end_tag[1] == 78 && sci_end_tag[2] == 68) {
        if (var_D315 < 250) {
            var_D315++;
        } else {
            var_D315 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D315 = 0;
    }
    if (var_CF98.bit.b2 == 1) {
        if (var_D316 < 30000) {
            var_D316++;
        } else {
            var_D316 = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        var_D316 = 0;
    }
    if (bms_relay_active == 1) {
        bms_relay_idle++;
        if (bms_relay_idle > 15000) {
            bms_relay_idle = 0;
            GpioDataRegs.GPASET.bit.GPIO27 = 1;
        }
    } else {
        bms_relay_idle = 0;
    }
}
