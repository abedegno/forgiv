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
unsigned int var_D90D = 49152;
unsigned int var_D908 = 0;
unsigned int var_D909 = 0;
unsigned int var_D907 = 0;
unsigned int var_D905;
unsigned int var_D906 = 0;
unsigned int var_D90B = 0;
unsigned int var_D90C = 0;
unsigned int var_D90A = 0;
unsigned int var_D902 = 0;
unsigned int var_D904 = 0;
unsigned int var_D903 = 0;
unsigned int var_D901 = 0;
unsigned int var_D900 = 0;
union bits32_u var_D90E = {0};
unsigned int var_D910[10] = {0};
unsigned int var_D940[45];
/* ebss-end */

extern unsigned int arm_charge_status(void);
extern void arm_fault_word_build(void);
extern void arm_frame_parse(void);
extern void arm_link_frame(void *, unsigned int, unsigned int);
extern void arm_page0(unsigned int);
extern void arm_page1(unsigned int);
extern void arm_page2(unsigned int);
extern void arm_page3(unsigned int);
extern void arm_page4(unsigned int);
extern void arm_page5(unsigned int);
extern void arm_page6(unsigned int);
extern void arm_page7(unsigned int);
extern void arm_run_command(unsigned int);
extern unsigned int arm_run_mode(void);
extern void arm_run_mode_set(unsigned int);
extern unsigned int has_grid_fault(void);

/* 3EA0B5 */
void task5_arm_link(void)
{
    unsigned int loc7;
    unsigned int loc6;
    unsigned int loc5;
    unsigned int loc4;
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc5 = 0;
    loc4 = 0;
    loc2 = 0;
    var_D905 = 0;
    for (;;) {
        loc7 = os_wait(0);
        if (bms_relay_active == 0) {
            if (loc7 & 0x100) {
                while (ring_read(0, &loc3) == 0) {
                    if (arm_rx_len == 0) {
                        if (loc3 == 67) {
                            var_CC40[0] = loc3;
                            arm_rx_len++;
                        }
                    } else if (arm_rx_len < 45) {
                        var_CC40[arm_rx_len] = loc3;
                        arm_rx_len++;
                    }
                }
                loc0 = (var_CC40[43] << 8) + var_CC40[44];
                if (loc0 == (unsigned long)CRC16(var_CC40, 43)) {
                    arm_frame_parse();
                    var_D904 = 0;
                    var_D901++;
                    if (var_D901 >= 40) {
                        var_D901 = 40;
                        var_CF98.bit.b2 = 0;
                    }
                } else {
                    var_D903++;
                    if (var_D903 > 5) {
                        ring_reset(0, 150);
                        var_D903 = 0;
                    }
                    var_D904++;
                    if (var_D904 >= 300) {
                        var_D901 = 0;
                        var_D904 = 0;
                        if (bms_relay_active == 0) {
                            var_CF98.bit.b2 = 1;
                        } else {
                            var_CF98.bit.b2 = 0;
                        }
                    }
                }
                var_D902 = 0;
                arm_rx_len = 0;
            } else {
                var_D902++;
                if (var_D902 > 5) {
                    var_D902 = 0;
                    ring_reset(0, 150);
                    arm_rx_len = 0;
                }
                var_D904++;
                if (var_D904 >= 300) {
                    var_D901 = 0;
                    var_D904 = 0;
                    if (bms_relay_active == 0) {
                        var_CF98.bit.b2 = 1;
                    } else {
                        var_CF98.bit.b2 = 0;
                    }
                }
            }
            if (loc7 & 0x1) {
                var_D90B++;
                if (var_D90B > 3) {
                    var_D90B = 0;
                    if (var_D905 == 0 && SciaRegs.SCIHBAUD != 2 && sci_tx_done == 1) {
                        if (var_D900 == 1) {
                            var_D905 = 1;
                            continue;
                        } else {
                            for (loc6 = 0; loc6 < 45; loc6++) {
                                var_D940[loc6] = 0;
                            }
                            loc5 = 0;
                            var_D940[loc5++] = 68;
                            var_D940[loc5++] = arm_run_mode();
                            var_D940[loc5++] = arm_charge_status();
                            var_D940[loc5++] = (unsigned int)(var_D90E.all >> 24) & 255;
                            var_D940[loc5++] = (var_D90E.all & 0xff0000) >> 16;
                            var_D940[loc5++] = (unsigned int)(var_D90E.all >> 8) & 255;
                            var_D940[loc5++] = var_D90E.all & 255;
                            var_D940[loc5++] = var_D748 & 255;
                            var_D940[loc5++] = var_D743.all & 255;
                            var_D940[loc5++] = var_D601.bit.b3;
                            loc4 = *(unsigned int *)var_D90D;
                            var_D940[loc5++] = loc4 >> 8;
                            var_D940[loc5++] = loc4 & 255;
                            arm_link_frame(var_D940, loc5, loc2);
                            loc2++;
                            if (loc2 > 6) {
                                loc2 = 0;
                            }
                            loc1 = CRC16(var_D940, 43);
                            var_D940[43] = loc1 >> 8;
                            var_D940[44] = loc1 & 255;
                            if (sci_send(0, 45, var_CC00, var_D940) == 0) {
                                sci_tx_done = 0;
                                if (var_CF90 == 4) {
                                    var_D900 = 1;
                                }
                            }
                        }
                    }
                }
                arm_fault_word_build();
            }
        }
    }
}

/* 3EA216 */
void arm_fault_word_build(void)
{
    union { unsigned long all; struct { unsigned int lo:16; unsigned int h0:1; unsigned int h1:1; unsigned int h2:1; unsigned int h3:1; unsigned int h4:1; unsigned int h5:1; unsigned int h6:1; unsigned int h7:1; unsigned int h8:1; unsigned int h9:1; unsigned int h10:1; unsigned int h11:1; unsigned int h12:1; unsigned int h13:1; unsigned int h14:1; unsigned int h15:1; } bit; } w;
    w.all = 0;
    if (var_CF97.bit.b11 == 1) {
        w.bit.h1 = 1;
    } else {
        w.bit.h1 = 0;
    }
    if (var_CF98.bit.b6 == 1) {
        w.bit.h3 = 1;
    } else {
        w.bit.h3 = 0;
    }
    if (var_CF97.bit.b0 == 1) {
        w.bit.h11 = 1;
    } else {
        w.bit.h11 = 0;
    }
    if (var_CF98.bit.b2 == 1) {
        w.bit.h5 = 1;
    } else {
        w.bit.h5 = 0;
    }
    if (var_CF97.bit.b3 == 1) {
        w.bit.h6 = 1;
    } else {
        w.bit.h6 = 0;
    }
    if (var_CF97.bit.b1 == 1) {
        w.bit.h9 = 1;
    } else {
        w.bit.h9 = 0;
    }
    if (var_CF97.bit.b4 == 1) {
        w.bit.h12 = 1;
    } else {
        w.bit.h12 = 0;
    }
    if (var_CF97.bit.b7 == 1) {
        w.bit.h15 = 1;
    } else {
        w.bit.h15 = 0;
    }
    var_D90E.all = w.all & 0xfffff03fUL;
}

/* 3EA272 */
unsigned int arm_run_mode(void)
{
    unsigned int loc1;
    if (var_CF90 == 0 || var_CF90 == 1) {
        loc1 = 0;
    } else if (var_CF90 == 3) {
        loc1 = 3;
    } else if (var_CF90 == 4) {
        loc1 = 4;
    } else {
        loc1 = 1;
    }
    return loc1;
}

/* 3EA28A */
unsigned int arm_charge_status(void)
{
    unsigned int loc1;
    if (var_CF95.all & 0x2) {
        loc1 = 7;
    } else if (var_D743.all != 0) {
        loc1 = 6;
    } else if (var_C001 == 0) {
        loc1 = 0;
    } else if (var_C264 < 0.0f) {
        loc1 = 5;
    } else if (var_D353 >= 98) {
        loc1 = 4;
    } else if (var_D353 > 90) {
        loc1 = 3;
    } else if (var_D353 > 4) {
        loc1 = 2;
    } else {
        loc1 = 1;
    }
    return loc1;
}

/* 3EA2E6 */
void arm_link_frame(void * a3, unsigned int a2, unsigned int a1)
{
    long loc4;
    unsigned int loc1;
    loc1 = 0;
    loc4 = 0;
    if (a2 <= 12) {
        *(unsigned int *)((unsigned long)a2 + a3) = a1;
        a2++;
        if (a1 == 0) {
            a2 = 13;
            var_D940[a2++] = 0;
            loc1 = (unsigned int)var_D084;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)var_D09C;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)(var_D0A8 * 0.01f) & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)(var_D0A8 * 0.01f) & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)(var_D0A8 * 0.01f) & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)(var_D0A8 * 0.01f) & 255;
            loc1 = (unsigned int)var_D086;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)var_D0A0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = var_D70B / 50;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (has_grid_fault() == 0) {
                loc1 = 1;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 & 255;
            loc1 = var_D2E0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (int)(var_D26E * 0.1f);
            } else {
                loc1 = (int)(var_D28E * 0.1f);
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = var_D728;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)(var_D092 * 10.0f);
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8 || var_CF90 == 5 || var_CF90 == 6) {
                if (var_D092 != 0.0f) {
                    loc1 = (int)(var_D098 * 100.0f / var_D092);
                }
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_D098 >= 0.0f) {
                loc1 = (int)(var_D098 * 0.1f * 1.03f);
            } else {
                loc1 = (int)(var_D098 * 0.1f * 0.97f);
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = var_D357;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 1) {
            a2 = 13;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)var_D26C * 10;
            } else {
                loc1 = (unsigned int)var_D250 * 10;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (var_D2DE & 0xff00) >> 8;
            var_D940[a2++] = var_D2DE & 255;
            loc1 = var_D19B;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)var_D24C;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc4 = 0;
            var_D940[a2++] = (unsigned int)((loc4 & 0xff000000) >> 24);
            var_D940[a2++] = (unsigned int)((loc4 & 0xff0000) >> 16);
            var_D940[a2++] = (unsigned int)((loc4 & 0xff00) >> 8);
            var_D940[a2++] = loc4 & 255;
            loc1 = (unsigned int)var_D090;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)var_D27E & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)var_D27E & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)var_D27E & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)var_D27E & 255;
            loc1 = 187;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)var_D094;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)var_D268;
            } else if (!(var_CF93.all & 0x8000)) {
                loc1 = (unsigned int)var_D24C;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            if (var_CF90 == 7 || var_CF90 == 8) {
                loc1 = (unsigned int)var_D6C4;
            } else if (!(var_CF93.all & 0x8000)) {
                loc1 = var_D19B;
            } else {
                loc1 = 0;
            }
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 2) {
            a2 = 13;
            loc1 = var_D729;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)(var_D0AA * 0.01f) & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)(var_D0AA * 0.01f) & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)(var_D0AA * 0.01f) & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)(var_D0AA * 0.01f) & 255;
            var_D940[a2++] = (unsigned int)(((unsigned long)var_D6CC & 0xff000000) >> 24);
            var_D940[a2++] = ((unsigned long)var_D6CC & 0xff0000) >> 16;
            var_D940[a2++] = (unsigned int)(((unsigned long)var_D6CC & 0xff00) >> 8);
            var_D940[a2++] = (unsigned long)var_D6CC & 255;
            if (var_D721 == 1 && var_D722 != 0) {
                var_D940[a2++] = var_D727 >> 8;
                var_D940[a2++] = var_D727 & 255;
            } else {
                var_D940[a2++] = 0;
                var_D940[a2++] = 0;
            }
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = var_CF99.bit.b8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = (unsigned int)(((long)var_D290 & 0xff000000) >> 24);
            var_D940[a2++] = (unsigned int)(((long)var_D290 & 0xff0000) >> 16);
            var_D940[a2++] = (unsigned int)(((long)var_D290 & 0xff00) >> 8);
            var_D940[a2++] = (long)var_D290 & 255;
            loc1 = var_D723;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = var_D724;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
        } else if (a1 == 3) {
            a2 = 13;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)var_D252;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = (unsigned int)fabsf(var_D27A);
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = version;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = var_D910[0] & 255;
            var_D940[a2++] = var_D910[1] & 255;
            var_D940[a2++] = var_D910[2] & 255;
            var_D940[a2++] = var_D910[3] & 255;
            var_D940[a2++] = var_D910[4] & 255;
            var_D940[a2++] = var_D910[5] & 255;
            var_D940[a2++] = var_D910[6] & 255;
            var_D940[a2++] = var_D910[7] & 255;
            var_D940[a2++] = var_D910[8] & 255;
            var_D940[a2++] = var_D910[9] & 255;
        } else if (a1 == 4) {
            a2 = 13;
            if (var_CE80 != 0) {
                var_D940[a2++] = var_CE80;
                var_D940[a2++] = var_CDC7;
                var_D940[a2++] = var_CE81 >> 8;
                var_D940[a2++] = var_CE81 & 255;
                var_D940[a2++] = var_CE86 >> 8;
                var_D940[a2++] = var_CE86 & 255;
                var_D940[a2++] = var_CE82 >> 8;
                var_D940[a2++] = var_CE82 & 255;
                var_D940[a2++] = var_CE8A;
                var_D940[a2++] = var_CE88 >> 8;
                var_D940[a2++] = var_CE88 & 255;
                var_D940[a2++] = var_CE85 >> 8;
                var_D940[a2++] = var_CE85 & 255;
                var_D940[a2++] = var_CE87 >> 8;
                var_D940[a2++] = var_CE87 & 255;
            }
            if (var_CE8A == 5) {
                var_D90C++;
                if (var_D90C > 2) {
                    var_D90C = 0;
                    var_CE80 = 0;
                }
            } else if (var_CE8A == 3 || var_CE8A == 4) {
                var_CF97.bit.b9 = 1;
                var_CE80 = 0;
            }
            a2 = 28;
            if (var_D725 == 1) {
                var_D940[a2++] = var_D725;
                bms_relay_active = 1;
            } else {
                bms_relay_active = 0;
                var_D940[a2++] = 0;
            }
            loc1 = var_D742;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = var_CE89 >> 8;
            var_D940[a2++] = var_CE89 & 255;
            var_D940[a2++] = var_CF92.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF92.byte.hi & 255;
            var_D940[a2++] = var_CF93.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF93.byte.hi & 255;
            var_D940[a2++] = var_CF94.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF94.byte.hi & 255;
            var_D940[a2++] = var_CF95.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF95.byte.hi & 255;
            var_D940[a2++] = var_CF96.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF96.byte.hi & 255;
        } else if (a1 == 5) {
            a2 = 13;
            var_D940[a2++] = var_D45F;
            if (var_D45F == 1) {
                var_D940[a2++] = var_D909;
                if (var_D909 <= 4) {
                    for (var_D90A = 0; var_D90A <= 19; var_D90A++) {
                        var_D940[a2++] = var_D382[var_D909 * 20 + var_D90A];
                    }
                    var_D909++;
                    if (var_D909 > 4) {
                        var_D909 = 0;
                        var_D45F = 0;
                    }
                }
            }
            var_D940[35] = (unsigned int)((float)var_D351 * 0.01f);
            var_D940[36] = (unsigned int)((float)var_D352 * 0.01f);
        } else if (a1 == 6) {
            a2 = 13;
            var_D940[a2++] = var_CF97.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF97.byte.hi & 255;
            var_D940[a2++] = var_CF98.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF98.byte.hi & 255;
            var_D940[a2++] = var_CF99.byte.lo & 255 & 255;
            var_D940[a2++] = var_CF99.byte.hi & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            loc1 = 0;
            var_D940[a2++] = loc1 >> 8;
            var_D940[a2++] = loc1 & 255;
            var_D940[a2++] = 0;
        }
    }
}

/* 3EAA81 */
/* The eight pages of the ARM frame, by the page number in the frame. */
void (*const arm_page_tbl[8])(unsigned int) = {
    arm_page0, arm_page1, arm_page2, arm_page3, arm_page4, arm_page5, arm_page6, arm_page7,
};
void arm_frame_parse(void)
{
    unsigned int loc3;
    unsigned int loc2;
    unsigned int loc1;
    unsigned int loc0;
    loc3 = 0;
    loc2 = 0;
    loc1 = 0;
    loc0 = 0;
    for (loc3 = 1; loc3 < 43; loc3++) {
        loc2 = loc3;
        loc1 = var_CC40[loc2] & 255;
        switch (loc2) {
        case 1:
            if (loc1 <= 8) {
                arm_run_command(loc1);
            }
            break;
        case 2:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 & 0x4) {
                var_CF98.bit.b8 = 1;
            } else {
                var_CF98.bit.b8 = 0;
            }
            if (loc1 & 0x10) {
                var_CF98.bit.b9 = 1;
            } else {
                var_CF98.bit.b9 = 0;
            }
            break;
        case 3:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 < 105) {
                var_D691 = loc1;
            }
            break;
        case 4:
            loc1 = var_CC40[loc2] & 255;
            if (loc1 <= 2) {
                var_D70E = loc1;
            }
            break;
        case 5:
            loc0 = var_CC40[loc2++] << 8 & 0xff00;
            loc0 |= var_CC40[loc2] & 255;
            var_D6F8 = (float)((int)loc0 * 10L);
            break;
        case 7:
            if (loc1 < 8) {
                var_D72C = loc1;
            } else {
                var_D72C = 7;
            }
            break;
        }
        var_D646 = 438;
        if (var_D72C < 8) {
            arm_page_tbl[var_D72C](loc2);
        }
    }
}

/* 3EAB13 */
void arm_run_command(unsigned int a1)
{
    unsigned int loc0;
    loc0 = 0;
    loc0 = a1;
    if (a1 == 3) {
        if (var_CF90!= 3) {
        }
    } else if (a1 == 4) {
        var_D908++;
        if (var_D908 > 5) {
            var_D908 = 0;
            if (var_CF90 != 4) {
                os_post(0, 6);
            }
        }
    }
    arm_run_mode_set(loc0);
    loc0 = 0;
}

/* 3EAB37 */
void arm_page0(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc1 = var_CC40[loc2] & 255;
        var_D1C8 = loc1;
        limitu(&var_D1C8, 17, 0);
        break;
    case 9:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 50) {
            var_D731 = 5;
            var_CF97.bit.b10 = 0;
        } else if (loc1 == 46) {
            var_D731 = 4;
            var_CF97.bit.b10 = 0;
        } else if (loc1 == 36) {
            var_D731 = 3;
            var_CF97.bit.b10 = 0;
        } else {
            var_CF97.bit.b10 = 1;
        }
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65A = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D643 = loc1;
        limitu(&var_D643, 1500, 1200);
        break;
    case 14:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 == 1) {
            var_D602.bit.b3 = 1;
            var_D602.bit.b12 = 0;
        } else if (loc1 == 2) {
            var_D602.bit.b12 = 1;
            var_D602.bit.b3 = 0;
        } else if (loc1 == 3) {
            var_D602.bit.b12 = 1;
            var_D602.bit.b3 = 1;
        } else {
            var_D602.bit.b12 = 0;
            var_D602.bit.b3 = 0;
        }
        break;
    case 15:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D715 = !(loc1 & 0x1);
        var_D716 = !(loc1 & 0x2);
        var_D718 = !(loc1 & 0x4);
        var_D719 = !(loc1 & 0x8);
        var_D71A = !(loc1 & 0x10);
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 105) {
        }
        break;
    case 18:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 61) {
            var_D690 = loc1;
        }
        break;
    case 19:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D692 = loc1;
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        var_D708 = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        var_D711 = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2] & 255;
        var_D712 = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2] & 255;
        var_D713 = loc1;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        var_D70D = loc1;
        if (loc1 != 0) {
        }
        break;
    case 26:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 27:
        loc1 = var_CC40[loc2] & 255;
        var_D647 = loc1;
        break;
    case 28:
        var_D645 = 0;
        break;
    case 29:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65B = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 33:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 34:
        loc1 = var_CC40[loc2] & 255;
        var_D721 = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D720 = loc1;
        if (var_D721 == 1 && var_D722 != 0 && var_D75C >= 50) {
            var_D720 = var_D727;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D0AE = (float)(int)loc1;
        break;
    case 39:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D0AC = (float)(int)loc1;
        break;
    case 41:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D0B0 = (float)(int)loc1;
        break;
    }
}

/* 3EAD48 */
void arm_page1(unsigned int a1)
{
    unsigned long loc4;
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc4 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc4 = ((unsigned long)var_CC40[loc2++] << 24 & 0xff000000) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2++] << 16 & 0xff0000) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2++] << 8 & 0xff00) + loc4;
        loc4 = ((unsigned long)var_CC40[loc2] & 255) + loc4;
        var_D294 = (float)loc4;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D749 != 0) {
            var_D71F = (unsigned int)((float)loc1 * 0.1f * 0.5f);
        } else if (var_D747 != 0) {
            var_D71F = (unsigned int)((float)loc1 * 0.1f * 0.86f);
        } else {
            var_D71F = (unsigned int)((float)loc1 * 0.1f);
        }
        limitu(&var_D71F, 480, 200);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D747 != 0) {
            var_D71E = (unsigned int)((float)loc1 * 0.1f * 1.05f);
        } else {
            var_D71E = (unsigned int)((float)loc1 * 0.1f);
        }
        limitu(&var_D71E, 630, 540);
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65C = loc1;
        limitu(&var_D65C, 3150, 2300);
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65D = loc1;
        limitu(&var_D65D, 2300, 0);
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D660 = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D661 = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65E = loc1;
        limitu(&var_D65E, 3150, 2300);
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D65F = loc1;
        limitu(&var_D65F, 2300, 0);
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D662 = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D663 = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D664 = loc1;
        break;
    case 34:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D665 = loc1;
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66B = loc1;
        break;
    case 38:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66C = loc1;
        break;
    case 40:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66F = loc1;
        break;
    case 42:
        loc1 = var_CC40[loc2] & 255;
        if (var_CE80 == 0) {
            var_CE80 = loc1;
        }
        break;
    }
}

/* 3EAF9B */
void arm_page2(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D670 = loc1;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66D = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66E = loc1;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D671 = loc1;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D672 = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D666 = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D667 = loc1;
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        var_D70C = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2] & 255;
        var_D675 = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        limitu(&loc1, 100, 1);
        var_D679 = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D668 = loc1;
        limitu(&var_D668, 2900, 2300);
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        var_D681 = loc1;
        break;
    case 29:
        loc1 = var_CC40[loc2] & 255;
        var_D683 = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2] & 255;
        var_D682 = loc1;
        break;
    case 31:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D68D = loc1;
        break;
    case 33:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D68E = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D6FA = (float)(10UL * loc1);
        if (var_D6FA < 900.0f) {
            var_D6FA = 900.0f;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 < 2 && var_CF90 < 4) {
            if (loc1 == 0) {
                var_D6C4 = 5000.0f;
            } else {
                var_D6C4 = 6000.0f;
            }
            var_D6C6 = 6.2831855f * var_D6C4 / 19200.0f * 0.01f;
            DINT;
            if (5000.0f == var_D6C4) {
                var_CB80 = 384;
            } else {
                var_CB80 = 320;
            }
            EINT;
        }
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        var_D747 = loc1;
        break;
    case 39:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 40:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 41:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D72D == 1) {
            limitu(&loc1, 6400, 6000);
        } else {
            limitu(&loc1, 5400, 5000);
        }
        var_D67C = loc1;
        break;
    }
}

/* 3EB1A1 */
void arm_page3(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D689 = loc1;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D68A = loc1;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D68B = loc1;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D68C = loc1;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D699 = loc1;
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D69A = loc1;
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D697 = loc1;
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D698 = loc1;
        break;
    case 32:
        loc1 = var_CC40[loc2] & 255;
        var_D676 = loc1;
        break;
    case 33:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        if (var_D72D == 1) {
            limitu(&loc1, 6400, 6000);
        } else {
            limitu(&loc1, 5400, 5000);
        }
        var_D677 = loc1;
        break;
    case 35:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D90D = loc1;
        if (var_D90D < -16384) {
            var_D90D = 0xc000;
        } else if (var_D90D > -8192) {
            var_D90D = 0xe000;
        }
        break;
    case 37:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        break;
    }
}

/* 3EB333 */
void arm_page4(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (loc2) {
    case 8:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 9:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b4 = loc1;
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D669 = loc1;
        if (var_D71A == 1) {
            var_D669 = 1000;
        }
        limitu(&var_D669, 1100, 30);
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D66A = loc1;
        if (var_D71A == 1) {
            var_D66A = 1000;
        }
        limitu(&var_D66A, 1100, 30);
        break;
    case 16:
        loc1 = var_CC40[loc2] & 255;
        if (var_D088 < 1600.0f && loc1 == 1 || loc1 == 0) {
            var_D749 = 0;
            var_D74A = 0;
        } else {
            if (!(var_CF95.all & 0x200) && var_D092 > 460.0f && var_D74A == 1) {
                var_D907 = 0;
                var_D906++;
                if (var_D906 > 200) {
                    var_D906 = 0;
                    var_D74A = 0;
                }
            } else if (!(var_CF95.all & 0x200) && var_D092 > 400.0f && var_D74A == 0) {
                if (var_D092 > 460.0f) {
                    var_D907 = 0;
                } else {
                    var_D907++;
                    if (var_D907 > 200) {
                        var_D907 = 0;
                        var_D74A = 1;
                    }
                }
            } else {
                var_D906 = 0;
                var_D74A = loc1;
            }
            var_D749 = loc1;
        }
        break;
    case 17:
        loc1 = var_CC40[loc2] & 255;
        var_D722 = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b15 = loc1 & 1;
        var_D602.bit.b6 = (loc1 & 2) >> 1;
        var_D602.bit.b8 = (loc1 & 4) >> 2;
        break;
    case 19:
        loc1 = var_CC40[loc2] & 255;
        var_D705 = loc1;
        limitu(&var_D705, 100, 1);
        break;
    case 20:
        loc1 = var_CC40[loc2] & 255;
        var_D706 = loc1;
        limitu(&var_D706, 100, 1);
        break;
    case 21:
        loc1 = var_CC40[loc2] & 255;
        var_D709 = loc1;
        limitu(&var_D709, 100, 1);
        break;
    case 22:
        loc1 = var_CC40[loc2] & 255;
        var_D602.bit.b11 = loc1;
        break;
    case 23:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 25:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 26:
        loc1 = var_CC40[loc2] & 255;
        var_D744 = loc1;
        break;
    case 27:
        loc1 = var_CC40[loc2] & 255;
        var_D745 = loc1;
        break;
    case 28:
        loc1 = var_CC40[loc2] & 255;
        if (loc1 != 0) {
            var_CF99.bit.b2 = 1;
        } else {
            var_CF99.bit.b2 = 0;
        }
        break;
    }
}

/* 3EB4CF */
void arm_page5(unsigned int a1)
{
    unsigned int loc2;
    unsigned int loc1;
    loc2 = 0;
    loc1 = 0;
    loc2 = a1;
    switch (a1) {
    case 8:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D64A = loc1;
        limitu(&var_D64A, 1178, 870);
        break;
    case 10:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 12:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        var_D64B = loc1;
        var_D64E = var_D64B;
        break;
    case 14:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 16:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        var_D64C = loc1;
        break;
    case 18:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 20:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        limitu(&loc1, 1178, 870);
        var_D64D = loc1;
        var_D64F = var_D64D;
        break;
    case 22:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 24:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D658 = loc1;
        limitu(&var_D658, 1178, 870);
        break;
    case 26:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 28:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        var_D650 = loc1;
        limitu(&var_D650, 1178, 870);
        break;
    case 30:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 32:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 36:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 38:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 39:
        loc1 = var_CC40[loc2++] << 8 & 0xff00;
        loc1 |= var_CC40[loc2] & 255;
        break;
    case 41:
        loc1 = var_CC40[loc2] & 255;
        break;
    case 42:
        loc1 = var_CC40[loc2] & 255;
        var_D751 = loc1;
        break;
    }
}
