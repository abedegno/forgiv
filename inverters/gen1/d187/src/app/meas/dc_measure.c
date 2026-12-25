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
unsigned int var_CFC9;
unsigned int var_CFCA;
unsigned int var_CFC7;
unsigned int var_CFC8 = 0;
unsigned int var_CFCD = 0;
unsigned int var_CFD7 = 0;
unsigned int var_CFCB = 0;
unsigned int var_CFC3 = 0;
unsigned int var_CFC1 = 0;
unsigned int var_CFC2 = 0;
unsigned int var_CFC0 = 0;
unsigned int var_CFC6 = 0;
unsigned int var_CFCC = 0;
unsigned int var_CFC4 = 0;
unsigned int var_CFC5 = 0;
unsigned int var_CFD8 = 0;
unsigned int var_CFD5 = 0;
unsigned int var_CFD6 = 0;
unsigned int var_CFDB = 0;
unsigned int var_CFDC = 0;
unsigned int var_CFD9 = 0;
unsigned int var_CFD0 = 0;
unsigned int var_CFD1 = 0;
unsigned int var_CFCE = 0;
unsigned int var_CFCF = 0;
unsigned int var_CFD2 = 0;
unsigned int var_CFD3 = 0;
unsigned int var_CFDA = 0;
unsigned int var_CFD4 = 0;
float var_CFE2 = 0;
float var_CFE0 = 0;
float var_CFEC;
float var_CFEA = 0;
float var_CFE4;
float var_CFEE = 0;
float var_CFE8 = 0;
float var_CFE6 = 0;
float var_CFF0;
float var_CFDE = 0;
float var_CFF6 = 0;
float var_CFF4 = 0;
float var_CFF8 = 0;
float var_CFFA = 0;
float var_CFF2;
struct blk_CFFC_t ram_CFFC;
struct blk_D000_t ram_D000;
struct blk_D01C_t ram_D01C;
struct blk_D040_t ram_D040;
/* ebss-end */

extern void bus_voltage_check(void);
extern void bus_voltage_filter(void);
extern void eps_bus_voltage_check(void);
extern void iso_fault_clear(void);
extern void meas_aux_f16(void);
extern void meas_batt_dcdc(void);
extern void meas_bus_voltage(void);
extern void meas_init(void);
extern void meas_pv(void);
extern void meas_pv_power(void);
extern void ntc_temp_check(void);
extern float ntc_to_temp(float);
extern void pv_boost_select(void);
extern void pv_input_detect(void);
extern void pv_input_detect_run(void);
extern void pv_iso_check(void);
extern void pv_iso_offset(void);
extern void pv_power_limit_flags(void);
extern void pv_power_limit_update(void);
extern void pv_ref_max_update(void);
extern void pv_short_check(void);
extern void pv_stop_all(void);
extern void pv_voltage_check(void);
extern void temp_check(void);

/* 3EBADA */
void meas_batt_dcdc(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    var_D092 = var_D020 * var_D01E;
    var_D096 = var_D022 * var_D01E;
    var_D094 = var_D024 * var_D01E;
    var_D098 = var_D098 * 0.7f + var_D096 * var_D094 * 0.003f;
    if (var_D648 >= 870 && var_D648 <= 1178) {
        loc2 = (float)var_D648 * 0.0009765625f;
    } else {
        loc2 = 1.0f;
    }
    if (var_D649 >= 870 && var_D649 <= 1178) {
        loc0 = (float)var_D649 * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    if (var_D092 < 0.0f) {
        var_D092 = 0.0f;
    }
    var_D092 = var_D092 * loc2;
    var_D096 = var_D096 * loc0;
    DINT;
    var_C16E = loc2;
    var_C170 = loc0;
    EINT;
}

/* 3EBB69 */
void pv_ref_max_update(void)
{
    var_CFF2 = var_D046 + 20.0f;
    var_CFF0 = var_D048 + 20.0f;
}

/* 3EBB7E */
void pv_iso_check(void)
{
    float loc2;
    unsigned int loc1;
    float loc0;
    loc2 = 0.0f;
    loc0 = 550.0f;
    if (var_D1C8 == 10 || var_D1C8 == 14 || var_D1C8 == 3) {
        if (var_D71A == 1) {
            loc0 = 100.0f;
        } else {
            loc0 = 110.0f;
        }
    } else if (var_D71A == 1) {
        loc0 = 500.0f;
    } else {
        loc0 = 550.0f;
    }
    var_CFE4 = var_D090 * 0.1f;
    var_CFE8 = var_CFEC;
    if (0 == var_D601.bit.b5 && var_CF90 == 1) {
        var_CFD7++;
        if (var_CFD7 == 150) {
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
        } else if (var_CFD7 == 350) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPASET.bit.GPIO20 = 1;
        }
        if (var_CFD7 >= 450 && var_CFD7 < 575) {
            if (var_CFD7 == 450) {
                var_CFE2 = var_CFEC;
            } else {
                var_CFE2 = var_CFE2 * 0.5f + var_CFE8 * 0.5f;
            }
        } else if (var_CFD7 >= 250 && var_CFD7 < 350) {
            if (var_CFD7 == 250) {
                var_CFDE = var_CFE8;
            } else {
                var_CFDE = var_CFDE * 0.5f + var_CFE8 * 0.5f;
            }
        }
        if (var_CFD7 == 575) {
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            GpioDataRegs.GPACLEAR.bit.GPIO20 = 1;
            var_CFE6 = var_CFDE - var_CFE2;
            loc2 = var_CFE2 * 0.25f - var_CFDE * 0.125f;
            if (0.0f != loc2) {
                var_CFF4 = var_CFE6 / loc2;
            } else {
                var_CFF4 = 1.0f;
            }
            var_CFE0 = fabsf(var_CFF4) * 1000.0f;
            if (0 == var_CF8F.bit.b6) {
                loc2 = var_CFE2 * 1000.0f - 1389.0f * var_CFDE + 389.0f * var_CFE4;
                if (0.0f != loc2) {
                    var_CFF8 = 3112.0f * var_CFE6 / loc2;
                } else {
                    var_CFF8 = 1.0f;
                }
            } else {
                loc2 = var_CFE2 * 800.0f - 927.0f * var_CFDE + var_CFE4 * 127.0f;
                if (0.0f != loc2) {
                    var_CFF8 = var_CFE6 * 1016.0f / loc2;
                } else {
                    var_CFF8 = 1.0f;
                }
            }
            var_CFF6 = fabsf(var_CFF8) * 1000.0f;
            var_CFFA = var_CFE0 > var_CFF6 ? var_CFF6 : var_CFE0;
            var_CFD7 = 0;
            if (var_CFFA < loc0) {
                if (var_CFCB < 3) {
                    var_CFCB++;
                    var_CFD7 = 0;
                } else {
                    var_CF97.bit.b1 = 1;
                    var_D601.bit.b5 = 1;
                }
            } else {
                var_CF97.bit.b1 = 0;
                var_D601.bit.b5 = 1;
            }
        }
    } else {
        var_CFD7 = 0;
        var_CFE8 = 0.0f;
    }
}

/* 3EBCFB */
void pv_input_detect(void)
{
    if (var_D084 <= 900.0f) {
        var_CFC9 = 0;
    } else if (var_D084 > 1200.0f) {
        var_CFC9 = 1;
    }
    if (var_D086 <= 900.0f) {
        var_CFCA = 0;
    } else if (var_D086 > 1200.0f) {
        var_CFCA = 1;
    }
    if (var_CFC9 == 1 && var_CFCA == 0) {
        if (var_D729 >= 3) {
            var_D040 = 1;
        }
        var_D729 = 1;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else if (var_CFC9 == 0 && var_CFCA == 1) {
        if (var_D729 >= 3) {
            var_D040 = 1;
        }
        var_D729 = 2;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else if (var_CFC9 == 0 && var_CFCA == 0) {
        var_D040 = 1;
        var_D729 = 0;
        var_CFC8 = 1;
        var_CFCC = 0;
    } else {
        if (var_D729 < 3) {
            if (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1) {
                var_D040 = 1;
            }
            var_CFCC++;
            if (var_CFCC < 3) {
                return;
            }
            var_CFCC = 0;
        }
        if (var_D644 == 1) {
            var_D729 = 4;
            var_CFC8 = 1;
        } else {
            var_D729 = 5;
            var_CFC8 = 1;
        }
    }
}

/* 3EBD9D */
void pv_input_detect_run(void)
{
    if (var_D72A == 5 || var_D72A == 7 || var_CFFE.bit.b14 == 1) {
        pv_input_detect();
    }
}

/* 3EBDAE */
void pv_boost_select(void)
{
    float loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc2 = 0.0f;
    loc1 = 0;
    loc0 = 0;
    loc2 = var_D08C;
    if (var_CF90 == 5 || var_CF90 == 7 || var_CFFE.bit.b14 == 1) {
        if (var_D729 == 1) {
            if (var_C012 == 0) {
                if (var_D042 >= var_D08C - 200.0f) {
                    loc2 = var_D042;
                    loc1 = 0;
                } else {
                    loc1 = 1;
                }
            } else if (var_D042 < var_D08C) {
                if (loc2 < var_D042 + 300.0f) {
                    loc2 = var_D042 + 300.0f;
                }
                loc1 = 1;
            } else {
                loc2 = var_D042;
                loc1 = 0;
            }
            loc0 = 0;
        } else if (var_D729 == 2) {
            if (var_C013 == 0) {
                if (var_D044 >= var_D08C - 200.0f) {
                    loc0 = 0;
                    loc2 = var_D044;
                } else {
                    loc0 = 1;
                }
            } else if (var_D044 < var_D08C) {
                if (loc2 < var_D044 + 300.0f) {
                    loc2 = var_D044 + 300.0f;
                }
                loc0 = 1;
            } else {
                loc2 = var_D044;
                loc0 = 0;
            }
            loc1 = 0;
        } else if (var_D729 == 4) {
            if (var_C012 == 0 && var_C013 == 0) {
                if (var_D042 >= var_D08C - 200.0f) {
                    loc2 = var_D042;
                    loc1 = 0;
                    loc0 = 0;
                } else {
                    loc1 = 1;
                    loc0 = 1;
                }
            } else if (var_D042 < var_D08C) {
                if (loc2 < var_D042 + 300.0f) {
                    loc2 = var_D042 + 300.0f;
                }
                loc1 = 1;
                loc0 = 1;
            } else {
                loc2 = var_D042;
                loc1 = 0;
                loc0 = 0;
            }
        } else if (var_D729 == 5 && (var_CFC8 == 1 || var_CFC8 == 2)) {
            if (var_C012 == 0 && var_C013 == 0) {
                if (var_D042 >= var_D044) {
                    if (var_D042 < var_D08C - 200.0f) {
                        loc1 = 1;
                    } else {
                        loc2 = var_D042;
                        loc1 = 0;
                    }
                    loc0 = 1;
                } else {
                    if (var_D044 < var_D08C - 200.0f) {
                        loc0 = 1;
                    } else {
                        loc2 = var_D044;
                        loc0 = 0;
                    }
                    loc1 = 1;
                }
            } else if (var_D042 >= var_D044) {
                if (var_D042 < var_D08C - 200.0f) {
                    if (loc2 < var_D042 + 300.0f) {
                        loc2 = var_D042 + 300.0f;
                    }
                    loc1 = 1;
                } else {
                    loc2 = var_D042;
                    loc1 = 0;
                }
                loc0 = 1;
            } else {
                if (var_D044 < var_D08C) {
                    if (loc2 < var_D044 + 300.0f) {
                        loc2 = var_D044 + 300.0f;
                    }
                    loc0 = 1;
                } else {
                    loc2 = var_D044;
                    loc0 = 0;
                }
                loc1 = 1;
            }
            if (var_CF90 == 7 && 0.0f == var_D280) {
                loc1 = 0;
                loc0 = 0;
            }
        }
        var_C012 = loc1;
        var_C013 = loc0;
    } else if (var_D729 == 1) {
        if (var_D042 >= loc2) {
            loc2 = var_D042;
        }
    } else if (var_D729 == 2) {
        if (var_D044 >= loc2) {
            loc2 = var_D044;
        }
    } else if (var_D729 == 5) {
        if (var_D042 >= loc2) {
            loc2 = var_D042;
        }
        if (var_D044 >= loc2) {
            loc2 = var_D044;
        }
    } else if (var_D729 == 4) {
        if (var_D042 >= loc2) {
            loc2 = var_D042;
        }
    } else {
        loc2 = max3f(loc2, var_D042, var_D044);
    }
    DINT;
    if (var_D72A == 5 || var_D72A == 7) {
        var_C30C = loc2;
    } else {
        var_C30C = var_D08C;
    }
    EINT;
}

/* 3EBFC0 */
void pv_voltage_check(void)
{
    unsigned int loc1;
    loc1 = 1200;
    loc1 = var_D643;
    var_D088 = var_D084 > var_D086 ? var_D084 : var_D086;
    if (0 == var_CF97.bit.b4) {
        if (var_D088 > var_D6E8) {
            var_CFC1++;
            if (var_CFC1 > 5) {
                var_CFC1 = 0;
                var_CF97.bit.b4 = 1;
            }
        } else {
            var_CFC1 = 0;
        }
    } else if (var_D084 + 150.0f < var_D6E8 && var_D086 + 150.0f < var_D6E8) {
        var_CFC0++;
        if (var_CFC0 >= 500) {
            var_CF97.bit.b4 = 0;
            var_CFC0 = 0;
        }
    } else {
        var_CFC0 = 0;
    }
    if (var_D747 != 0 && var_D70E == 2) {
        var_CF96.bit.b5 = 1;
    } else if (0 == var_CF96.bit.b5) {
        if (var_CF90 == 5 || var_CF90 == 7) {
            loc1 = 1050;
        }
        if (var_D084 < (float)loc1 && var_D086 < (float)loc1) {
            var_CFC6++;
            if (var_CFC6 > 50) {
                var_CF96.bit.b5 = 1;
                var_CFC6 = 0;
            }
        } else {
            var_CFC6 = 0;
        }
    } else if (var_D084 > var_D08C - 100.0f || var_D086 > var_D08C - 100.0f) {
        var_CFC2++;
        if (var_CFC2 > 50) {
            var_CFC2 = 0;
            var_CFFE.bit.b14 = 0;
            var_CF96.bit.b5 = 0;
        }
    } else {
        var_CFC2 = 0;
        if (!(var_CFFE.all & 0x4000)) {
            if (var_D084 >= (float)var_D643 || var_D086 >= (float)var_D643) {
                if (var_CF90 == 6) {
                    var_CFC3++;
                    if (var_CFC3 > 50) {
                        var_CFFE.bit.b6 = 1;
                        var_CFFE.bit.b14 = 1;
                        var_CFC3 = 0;
                    }
                } else {
                    var_CFC6++;
                    if (var_CFC6 > 50) {
                        var_CF96.bit.b5 = 0;
                        var_CFC6 = 0;
                    }
                }
            }
        } else if (var_CF90 == 6) {
            if (var_D084 >= 1050.0f || var_D086 >= 1050.0f) {
                var_CFC5++;
                if (var_CFC5 > 3000) {
                    var_CFC5 = 0;
                    if (var_D0A8 >= 30000.0f || var_D0AA >= 30000.0f) {
                        var_CFFE.bit.b14 = 0;
                        var_CF96.bit.b5 = 0;
                    } else {
                        var_CFFE.bit.b14 = 0;
                    }
                }
            } else {
                var_CFC5 = 0;
                var_CFFE.bit.b14 = 0;
                DINT;
                pv_stop_all();
                EINT;
            }
        } else {
            var_CFC5 = 0;
            var_CFFE.bit.b14 = 0;
            var_CF96.bit.b5 = 1;
        }
    }
}

/* 3EC125 */
void bus_voltage_check(void)
{
    if (var_CF90 >= 5) {
        if (var_D090 > var_D702 + 200.0f) {
            var_CFC4++;
            if (var_CFC4 >= 5) {
                var_CFC4 = 500;
                var_CF97.bit.b3 = 1;
            }
        } else {
            var_CFC4 = 0;
        }
    }
    if (var_CF97.bit.b3 == 1 && var_D090 < var_D702 - 100.0f) {
        if (var_CFC4 != 0) {
            var_CFC4--;
        } else {
            var_CF97.bit.b3 = 0;
        }
    }
    if (var_CF92.bit.b3 == 1) {
        var_CFD8++;
        if (var_CFD8 > 500) {
            var_CFD8 = 0;
            var_CF92.bit.b3 = 0;
        }
    }
    if (var_CF90 == 5 || var_CF90 == 6) {
        if (var_D090 + 300.0f < var_D08C) {
            if (var_CFD5 < 50) {
                var_CFD5++;
            } else {
                var_CFD5 = 0;
                os_post(0, 4);
            }
        } else {
            var_CFD5 = 0;
        }
    } else {
        var_CFD5 = 0;
    }
}

/* 3EC1A3 */
void ntc_temp_check(void)
{
    unsigned int loc5;
    float loc4;
    unsigned int loc3;
    float loc2;
    float loc0;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc4 = 2437.0f;
    loc2 = 2437.0f;
    loc0 = loc4 > loc2 ? loc4 : loc2;
    if (0 == var_CF97.bit.b2) {
        if (loc0 > 3350.0f) {
            var_CFD6++;
            if (var_CFD6 > 500) {
                var_CFD6 = 500;
                var_CF97.bit.b2 = 1;
            }
        }
    } else if (var_CFD6 != 0) {
        var_CFD6--;
        if (var_CFD6 == 0) {
            var_CF97.bit.b2 = 0;
        }
    }
    loc4 = ntc_to_temp(loc4);
    loc2 = ntc_to_temp(loc2);
}

/* 3EC1F5 */
void temp_check(void)
{
    if (0 == var_CF97.bit.b7) {
        if (var_D0AC > var_D6F2) {
            var_CFDB++;
            if (var_CFDB >= 50) {
                var_CFDB = 500;
                var_CF97.bit.b7 = 1;
            }
        }
    } else if (var_D0AC < var_D6F2 - 100.0f) {
        var_CFDB--;
        if (var_CFDB == 0) {
            var_CFDB = 0;
            var_CF97.bit.b7 = 0;
        }
    }
    if (0 == var_CF97.bit.b6) {
        if (var_D0AE > var_D6EE) {
            var_CFDC++;
            if (var_CFDC >= 50) {
                var_CFDC = 500;
                var_CF97.bit.b6 = 1;
            }
        }
    } else if (var_D0AE < var_D6EE - 100.0f) {
        var_CFDC--;
        if (var_CFDC == 0) {
            var_CFDC = 0;
            var_CF97.bit.b6 = 0;
        }
    }
    if (var_D0B0 > var_D6EA) {
        var_CFD1++;
        if (var_CFD1 >= 50) {
            var_CFD1 = 500;
        }
    } else if (var_D0B0 < var_D6EA - 50.0f) {
        var_CFD1--;
        if (var_CFD1 == 0) {
            var_CFD1 = 0;
        }
    }
}

/* 3EC288 */
void pv_power_limit_update(void)
{
    float v[4];
    float loc4;
    float loc2;
    unsigned int loc1;
    loc1 = 0;
    loc4 = 0.0f;
    loc2 = 0.0f;
    v[0] = var_D6DC;
    v[1] = v[0];
    v[2] = v[1];
    if (var_D088 > var_D6E2) {
        if (var_D088 > 5700.0f) {
            loc4 = 24.0f;
        } else if (var_D088 > var_D6E2 + 400.0f) {
            loc4 = (var_D088 - var_D6E2) * 0.1f * 0.2f;
        } else if (var_D088 > var_D6E2) {
            loc4 = (var_D088 - var_D6E2) * 0.1f * 0.06f;
        }
        limitf(&loc4, 70.0f, 0.0f);
        v[3] = var_D6DC - loc4 * var_D6DC * 0.01f;
    } else {
        v[3] = v[2];
    }
    loc2 = var_D6DC;
    for (loc1 = 0; loc1 < 4; loc1++) {
        if (loc2 > v[loc1]) {
            loc2 = v[loc1];
        }
    }
    var_D6DE = var_D6DE * 0.6f + loc2 * 0.4f;
    limitf(&var_D6DE, var_D6DC, var_D6DC * 0.1f);
}

/* 3EC354 */
void bus_voltage_filter(void)
{
    float loc0;
    loc0 = 0.0f;
    var_CFEA = var_CFEA * 0.5f + var_D090 * 0.5f;
    limitf(&var_CFEA, 5700.0f, 3000.0f);
    loc0 = (float)(int)var_C00B / var_CFEA;
    DINT;
    var_CB7A = loc0;
    var_C30E = var_CB7A;
    EINT;
}

/* 3EC38F */
void pv_short_check(void)
{
    if (var_D084 < 300.0f && var_D09A > 300.0f) {
        if (var_CFD3 < 5) {
            var_CFD3++;
        } else {
            var_CF97.bit.b14 = 1;
            var_CFD3 = 0;
        }
    } else if (var_D084 > 1200.0f) {
        var_CF97.bit.b14 = 0;
        var_CFD3 = 0;
    }
    if (var_D086 < 300.0f && var_D09E > 300.0f) {
        if (var_CFD2 < 5) {
            var_CFD2++;
        } else {
            var_CF97.bit.b15 = 1;
            var_CFD2 = 0;
        }
    } else if (var_D086 > 1200.0f) {
        var_CF97.bit.b15 = 0;
        var_CFD2 = 0;
    }
}

/* 3EC3E6 */
void pv_power_limit_flags(void)
{
    if (var_CF90 >= 5) {
        if (0 == var_CFFE.bit.b0) {
            if (var_D0A6 > var_D6DE) {
                var_CFDA++;
                if (var_CFDA > 25) {
                    var_CFDA = 0;
                    var_CFFE.bit.b0 = 1;
                }
            }
        } else if (var_D0A6 < var_D6DE) {
            var_CFFE.bit.b0 = 0;
        }
        if (0 == var_CFFE.bit.b1) {
            if (var_D0A6 > var_D6DE) {
                var_CFD4++;
                if (var_CFD4 > 25) {
                    var_CFD4 = 0;
                    var_CFFE.bit.b1 = 1;
                }
            }
        } else if (var_D0A6 < var_D6DE) {
            var_CFFE.bit.b1 = 0;
        }
    } else {
        var_CFDA = 0;
        var_CFD4 = 0;
    }
}

/* 3EC436 */
void pv_iso_offset(void)
{
    float loc0;
    loc0 = var_D030 * var_D01E;
    if (var_D24A > 1200.0f) {
        var_CFEC = loc0 - 6.6226454f;
        if (var_CFEC < 0.0f) {
            var_CFEC = 0.0f;
        }
        var_CF8F.bit.b6 = 1;
    } else {
        var_CFEC = loc0;
        var_CF8F.bit.b6 = 0;
    }
}

/* 3EC46B */
void meas_aux_f16(void)
{
    var_D0B2 = var_D032 * var_D01E;
    var_C00A = (int)var_D0B2;
    var_D2E6 = var_D0B2 * 0.001f;
}

/* 3EC48E */
void meas_pv(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    var_D080 = var_D026 * var_D01E;
    var_D082 = var_D028 * var_D01E;
    if (var_D64A >= 870 && var_D64A <= 1178) {
        loc2 = (float)var_D64A * 0.0009765625f;
    } else {
        loc2 = 1.0f;
    }
    if (var_D64C >= 870 && var_D64C <= 1178) {
        loc0 = (float)var_D64C * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    var_D084 = var_D080 * loc2;
    var_D086 = var_D082 * loc0;
    DINT;
    var_C16A = loc2;
    var_C16C = loc0;
    EINT;
    var_D088 = var_D084 > var_D086 ? var_D084 : var_D086;
    var_D08A = var_D084 > var_D086 ? var_D086 : var_D084;
    var_D09A = var_D02A * var_D01E;
    var_D09E = var_D02C * var_D01E;
    limitu(&var_D64B, 1178, 870);
    var_D09C = (float)var_D64B * var_D09A * 0.0009765625f;
    limitu(&var_D64D, 1178, 870);
    var_D0A0 = (float)var_D64D * var_D09E * 0.0009765625f;
    if (var_D09A < 0.0f) {
        var_D09A = 0.0f;
    }
    if (var_D09E < 0.0f) {
        var_D09E = 0.0f;
    }
    if (var_D09C < 0.0f) {
        var_D09C = 0.0f;
    }
    if (var_D0A0 < 0.0f) {
        var_D0A0 = 0.0f;
    }
    if (var_D084 < 100.0f && var_D09A < 30.0f) {
        var_D080 = 0.0f;
        var_D09A = 0.0f;
        var_D084 = 0.0f;
        var_D09C = 0.0f;
    }
    if (var_D086 < 100.0f && var_D09E < 30.0f) {
        var_D082 = 0.0f;
        var_D09E = 0.0f;
        var_D086 = 0.0f;
        var_D0A0 = 0.0f;
    }
}

/* 3EC599 */
void meas_pv_power(void)
{
    float loc6;
    float loc4;
    float loc2;
    float loc0;
    loc6 = 0.0f;
    loc4 = 0.0f;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc6 = var_D084 * var_D09A;
    loc4 = var_D086 * var_D09E;
    var_D0A2 = var_D0A2 * 0.6f + loc6 * 0.4f;
    var_D0A4 = var_D0A4 * 0.6f + loc4 * 0.4f;
    loc2 = var_D0A2 * 0.0009765625f;
    loc0 = var_D0A4 * 0.0009765625f;
    limitu(&var_D64E, 1178, 870);
    loc2 = (float)var_D64E * loc2;
    limitu(&var_D64F, 1178, 870);
    loc0 = (float)var_D64F * loc0;
    var_D0A8 = loc2;
    var_D0AA = loc0;
    var_D0A6 = loc0 + var_D0A8;
}

/* 3EC622 */
void meas_bus_voltage(void)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = 0.0f;
    loc2 = var_D02E * var_D01E;
    if (var_D658 >= 870 && var_D658 <= 1178) {
        loc0 = (float)var_D658 * 0.0009765625f;
    } else {
        loc0 = 1.0f;
    }
    var_D090 = loc2 * loc0;
    DINT;
    var_C172 = loc0;
    EINT;
}

/* 3EC65B */
float ntc_to_temp(float a1)
{
    float loc2;
    float loc0;
    loc2 = 0.0f;
    loc0 = a1;
    if (loc0 < 408.0f) {
        loc2 = 1451.0f - loc0 * 1.1098633f;
        return loc2;
    } else if (loc0 < 528.0f) {
        loc2 = 1344.0f - loc0 * 0.84375f;
        return loc2;
    } else if (loc0 < 685.0f) {
        loc2 = 1242.0f - loc0 * 0.6464844f;
        return loc2;
    } else if (loc0 < 885.0f) {
        loc2 = 1146.0f - loc0 * 0.5053711f;
        return loc2;
    } else if (loc0 < 1134.0f) {
        loc2 = 1059.0f - loc0 * 0.40600586f;
        return loc2;
    } else if (loc0 < 1429.0f) {
        loc2 = 987.0f - loc0 * 0.3413086f;
        return loc2;
    } else if (loc0 < 1760.0f) {
        loc2 = 933.0f - loc0 * 0.30273438f;
        return loc2;
    } else if (loc0 < 2106.0f) {
        loc2 = 909.0f - loc0 * 0.2890625f;
        return loc2;
    } else if (loc0 < 2437.0f) {
        loc2 = 933.0f - loc0 * 0.3005371f;
        return loc2;
    } else if (loc0 < 2959.0f) {
        loc2 = 1133.0f - loc0 * 0.3828125f;
        return loc2;
    } else {
        return 0.0f;
    }
}

/* 3EC74D */
void meas_init(void)
{
    memset(&var_D000, 0, 28);
    memset(&var_D01C, 0, 28);
    memset(&var_D040, 0, 34);
    memset(&var_CFFC, 0, 3);
    var_D05C = 30.0f;
    var_D05A = 30000.0f;
    var_D05E = 50;
    var_D05F = 50;
    var_CFFE.bit.b8 = 1;
    var_CFFE.bit.b9 = 1;
    var_CFFE.bit.b6 = 1;
    var_D01C = 384;
    var_D000 = 384;
}

/* 3EC77C */
void eps_bus_voltage_check(void)
{
    float loc0;
    loc0 = 0.0f;
    if (var_CF90 == 7 || var_CF90 == 8) {
        loc0 = 1.4142135f * var_D6C2;
        if (var_D090 < loc0 * 0.79f) {
            var_CFCE++;
            if (var_CFCE >= 150) {
                var_CFCE = 0;
                var_CF94.bit.b11 = 1;
            }
        } else {
            var_CFCE = 0;
        }
        if (var_D090 < loc0 * 0.75f) {
            var_CFD0++;
            if (var_CFD0 >= 5) {
                var_CFD0 = 0;
                var_CF94.bit.b11 = 1;
            }
        } else {
            var_CFD0 = 0;
        }
        if (var_D090 < var_D094 + 200.0f) {
            var_CFCF++;
            if (var_CFCF >= 50) {
                var_CFCF = 0;
                var_CF94.bit.b11 = 1;
            }
        } else {
            var_CFCF = 0;
        }
    } else {
        var_CFD0 = 0;
        var_CFCE = 0;
        var_CFCF = 0;
    }
}

/* 3EC7F0 */
void iso_fault_clear(void)
{
    if (var_CF97.bit.b1 == 1) {
        var_CFD9++;
        if (var_CFD9 > 3000) {
            var_CFD9 = 0;
            var_D601.bit.b5 = 0;
            var_CF97.bit.b1 = 0;
        }
    }
}
