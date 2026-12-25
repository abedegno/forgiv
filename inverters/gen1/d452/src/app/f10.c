// cflags: -Ooff
#define Device_cal (void (*)(void))0x3D7C80
#include "F2806x_Device.h"
#include "F2806x_Adc.h"
#include "F2806x_CpuTimers.h"
#include "F2806x_ECap.h"
#include "F2806x_EPwm.h"
#include "F2806x_GlobalPrototypes.h"
#include "F2806x_Gpio.h"
#include "F2806x_PieCtrl.h"
#include "F2806x_PieVect.h"
#include "F2806x_Sci.h"
#include "F2806x_SysCtrl.h"
#include <string.h>
#include <math.h>
#include "util.h"
#include "os.h"
#include "sci.h"
#include "globals.h"

// ebss-begin
unsigned int var_B07E = 0;
unsigned int var_B07A = 0;
unsigned int var_B07B = 0;
unsigned int var_B07F;
unsigned int var_B07C = 0;
unsigned int var_B07D = 0;
// ebss-end


void sub_3F2749(void)
{
    if (var_A7AB != 0 && var_A7AB < 100) {
        var_A7AB++;
    }
    if (var_A6C3 == 4) {
        if (var_A77B == 1) {
            if (var_A6C6 < 20) {
                var_A6C6++;
            }
        } else if (var_A6C6 < 20) {
            var_A6C6 = 0;
        }
    }
    if (var_A743 == 1) {
        if (var_A834 == 0 && var_A73D == 1 && var_A78E == 0) {
            if (var_A795 > var_A78B || var_A795 < var_A790 || var_A794 > var_A78D || var_A794 < var_A796) {
                if (var_B07B < 4) {
                    var_B07B = 0;
                }
                if (var_B07A < 4) {
                    var_B07A++;
                }
                if (var_B07A >= 4) {
                    sub_3F1F0B();
                    var_B07B = 0;
                }
            } else {
                if (var_B07A < 4) {
                    var_B07A = 0;
                }
                if (var_B07B < 4) {
                    var_B07B++;
                }
                if (var_B07B >= 4) {
                    var_B07A = 0;
                }
            }
        }
        if (var_A7D9 != 0 || var_A7CE != 0) {
            if (var_A74A == 1 && (var_A73D == 1 || (var_A73D == 0 && var_A7CF != 0 && var_A7CF <= 4))) {
                if (var_A7D9 == 2) {
                    if (var_A75B == 1) {
                        var_A759 = 1;
                        var_A7A1 = var_A799;
                        var_A7A0 = var_A79E;
                    } else {
                        sub_3F21D0();
                        var_A7D9 = 3;
                    }
                }
            } else if (var_A749 == 1 && var_A776 == 0 && var_A7D9 == 2 && var_A7CF == 5) {
                sub_3F03D4();
            }
            if (var_A7D9 >= 2) {
                var_A7D9--;
            }
            if ((var_A778 != 1 || var_A73D != 1) && var_A759 != 1 && var_A776 != 2 && var_A7D9 < 2) {
                var_A7D9 = 2;
            }
            if (var_A778 == 1 && var_A7D9 <= 2 && var_A73D == 1) {
                if (var_A7CE == 0) {
                    var_A7CE = 1;
                }
                sub_3F22E5(var_A7CE);
                if (var_A7D9 < 2) {
                    var_A7D9 = 0;
                }
            } else if (var_A6D1 < var_A79A + 100 && var_A7D9 < 2 && var_A75B == 1 && var_A756 == 1 && (var_A775 == 1 || var_A759 == 1)) {
                if (var_A73D == 1) {
                    if (var_A7CE == 0) {
                        var_A7CE = 1;
                    }
                    if (var_A8DC.x4 != 1) {
                        sub_3F22E5(var_A7CE);
                        var_A731 |= 32;
                    }
                } else if (var_A73D == 0) {
                    if (var_A74A == 1) {
                        if (var_A749 == 1) {
                            if (var_A7CF != 0 && var_A7CF <= 4) {
                                var_A7CE = 0;
                                sub_3F21D0();
                                if (var_A74A == 1) {
                                    var_A77B = 1;
                                }
                                sub_3F03CD();
                            } else if (var_A7CF == 5) {
                                if (var_A7CE == 0) {
                                    var_A7CE = 1;
                                }
                                sub_3F2372(var_A7CE);
                            }
                        }
                    } else {
                        if (var_A7CE == 0) {
                            var_A7CE = 1;
                        }
                        sub_3F2372(var_A7CE);
                    }
                }
                if (var_A7D9 < 2) {
                    var_A7D9 = 0;
                }
            }
        }
    }
    if (var_A7E8 != 0) {
        var_A7E8++;
        if (var_A7E8 > 1200) {
            var_A7EB = 0;
            var_A7E8 = 0;
        }
    }
}

unsigned int sub_3F28D1(long a1)
{
    long s4;
    unsigned int s5;
    if (a1 == 0) {
        return 0;
    } else {
        s5 = 1;
        s4 = 1;
        while (s5 <= 32) {
            if ((a1 & s4) != 0) {
                return s5;
            }
            s5++;
            s4 = s4 << 1;
        }
        return 0;
    }
}

void sub_3F28EF(void)
{
    if (var_A8D0[0] == 69 && var_A8D0[1] == 78 && var_A8D0[2] == 68) {
        if (var_B07E < 10) {
            var_B07E++;
        } else {
            var_B07E = 0;
            sub_3F1188(1);
        }
    } else {
        var_B07E = 0;
    }
    if (var_A73C == 1) {
        var_A738++;
        if (var_A738 > 600) {
            var_A738 = 0;
            sub_3F1188(1);
        }
    } else {
        var_A738 = 0;
    }
}

void sub_3F291F(void)
{
    if (sub_3F1E2B(0x200000) != 0) {
        if (var_B07C < 120) {
            var_B07C++;
        } else {
            var_B07C = 0;
            sub_3F1188(1);
        }
    } else {
        var_B07C = 0;
    }
}

void task7(void)
{
    unsigned int s1;
    while (var_A838 != 127) {
        sub_3F291F();
        os_wait(0);
    }
    for (;;) {
        s1 = os_wait(0);
        if ((s1 & 1)) {
            if (var_B07D < 8) {
                var_B07D++;
            } else {
                var_A791 = 1;
            }
        }
        if (var_A7AF < 5) {
            var_A7AF++;
        }
        if (var_A7D6 == 3) {
            sub_3F1188(1);
        }
        sub_3F291F();
        sub_3F28EF();
        if (var_A77B == 1) {
            var_A88E = (long)sub_3F1D94(var_A8AE, var_A833);
            var_A894 = (long)sub_3F1D94(var_A8CC, var_A833);
            var_A8AE = 0;
            var_A8CC = 0;
            var_A833 = 0;
        } else {
            var_A88E = 0;
            var_A8AE = 0;
            var_A894 = 0;
            var_A8CC = 0;
            var_A833 = 0;
            var_A77D = sub_3F28D1(var_A874);
        }
        sub_3F2749();
    }
}
