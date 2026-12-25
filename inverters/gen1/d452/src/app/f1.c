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

extern void sub_3F1E40(unsigned int bits);
extern void sub_3F1E4F(unsigned int bits);

// ebss-begin
unsigned int var_AC46 = 0;
unsigned int var_AC47 = 0;
unsigned int var_AC4A = 0;
unsigned int var_AC44 = 0;
unsigned int var_AC43 = 1;
unsigned int var_AC49;
unsigned int var_AC41 = 0;
unsigned int var_AC40 = 1;
unsigned int var_AC45 = 0;
unsigned int var_AC42 = 0;
unsigned int var_AC48 = 0;
unsigned int var_AC6E = 0;
unsigned int var_AC6A = 0;
unsigned int var_AC6B = 0;
unsigned int var_AC77 = 0;
unsigned int var_AC6C = 0;
unsigned int var_AC66 = 2011;
unsigned int var_AC69 = 0;
unsigned int var_AC64 = 0;
unsigned int var_AC65 = 0;
unsigned int var_AC6D = 0;
unsigned int var_AC67 = 2011;
unsigned int var_AC68 = 0;
unsigned int var_AC7A = 0;
int var_AC75 = 0;
unsigned int var_AC76 = 0;
unsigned int var_AC7B = 0;
unsigned int var_AC78 = 0;
unsigned int var_AC71 = 0;
unsigned int var_AC74 = 0;
unsigned int var_AC6F = 0;
unsigned int var_AC70 = 0;
unsigned int var_AC79 = 0;
unsigned int var_AC72 = 0;
unsigned int var_AC73 = 0;
int var_AC53 = 0;
unsigned int var_AC56 = 0;
unsigned int var_AC51 = 1;
unsigned int var_AC52 = 0;
unsigned int var_AC5F = 0;
unsigned int var_AC54 = 0;
unsigned int var_AC4D = 0;
unsigned int var_AC50 = 0;
unsigned int var_AC4B;
unsigned int var_AC4C = 0;
unsigned int var_AC55 = 0;
unsigned int var_AC4E = 0;
unsigned int var_AC4F = 0;
unsigned int var_AC62 = 0;
unsigned int var_AC5D = 0;
unsigned int var_AC5E = 0;
unsigned int var_AC63 = 0;
unsigned int var_AC60 = 0;
unsigned int var_AC59 = 0;
unsigned int var_AC5C = 0;
int var_AC57 = 0;
unsigned int var_AC58 = 0;
unsigned int var_AC61 = 0;
unsigned int var_AC5A = 0;
unsigned int var_AC5B = 0;
unsigned long var_AC88 = 0;
unsigned long var_AC8A = 0;
long var_AC7E = 0;
long var_AC7C;
unsigned long var_AC80 = 0;
unsigned long var_AC84 = 0;
long var_AC82;
unsigned long var_AC86 = 0;
unsigned long var_AC9A = 0;
unsigned long var_AC98 = 0;
unsigned long var_AC9C = 0;
long var_ACA0 = 0;
long var_AC9E = 0;
long var_ACA2 = 0;
long var_AC8E;
unsigned long var_AC8C = 0;
unsigned long var_AC90 = 0;
long var_AC94 = 0;
unsigned long var_AC92 = 0;
long var_AC96 = 0;
int var_ACA8[4] = {0};
int var_ACA4[4] = {0};
int var_ACC0[20] = {0};
int var_ACAC[20] = {0};
unsigned int var_AD00[200] = {
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300,
    2300, 2300, 2300, 2300, 2300, 2300, 2300, 2300};
// ebss-end


unsigned int sub_3EC056(int a1, int a2, int a3, int a4, int sa3)
{
    unsigned int s7;
    int s8;
    int s9;
    if (a3 >= 0 && a3 <= 2000) {
        a3 = 10000 - a3;
    }
    if (sa3 >= 0 && sa3 <= 2000) {
        sa3 = 10000 - sa3;
    }
    if ((a3 <= 10000 && sa3 <= 10000) || (a3 >= 18000 && sa3 >= 18000)) {
        s7 = a3 + (int)((long)(sa3 - a3) * (a1 - a2) / (long)(a4 - a2));
    } else {
        if (a3 <= 10000 && sa3 >= 18000) {
            s8 = a4 - (int)((long)(a4 - a2) * (20000 - sa3) / (long)(30000 - a3 - sa3));
        } else if (a3 >= 18000 && sa3 <= 10000) {
            s8 = a4 - (int)((long)(a4 - a2) * (10000 - sa3) / (long)(30000 - a3 - sa3));
        }
        if (a1 >= a2 && a1 <= s8) {
            if (a3 <= 10000 && sa3 >= 18000) {
                s9 = 10000;
            } else if (a3 >= 18000 && sa3 <= 10000) {
                s9 = 20000;
            }
            s7 = a3 + (int)((long)(s9 - a3) * (a1 - a2) / (long)(s8 - a2));
        } else if (a1 > s8 && a1 <= a4) {
            if (a3 <= 10000 && sa3 >= 18000) {
                s9 = 20000;
            } else if (a3 >= 18000 && sa3 <= 10000) {
                s9 = 10000;
            }
            s7 = s9 + (int)((long)(sa3 - s9) * (a1 - s8) / (long)(a4 - s8));
        }
    }
    return s7;
}

void sub_3EC10E(void)
{
    int s3;
    int s4;
    var_AC9C += (long)var_A795;
    var_AC78++;
        if (var_AC78 >= 8) {
        var_AC77 = var_AC9C >> 3;
        var_AC78 = 0;
        var_AC9C = 0;
    }
    s3 = 492;
    if (var_AC77 > var_A7B6) {
        s4 = s3;
        var_A872 = (long)s4 * var_A8CA + 512 >> 10;
        var_A6A6 = var_A6A7;
        var_AC75 = (14 * var_A872 + (var_A795 >> 1)) / (long)var_A795;
        if (var_AC75 - var_A6A6 > 5) {
            var_A6A7 = var_A6A6 + 5;
        } else if (var_AC75 - var_A6A6 < -5) {
            var_A6A7 = var_A6A6 - 5;
        } else {
            var_A6A7 = var_AC75;
        }
        var_A74D = 1;
    } else if (var_AC77 >= var_A7B7 && var_AC77 <= var_A7B6) {
        if (var_A7B6 != (unsigned long)var_A7B7) {
            if (var_AC77 >= 2504 && var_AC77 <= 2510) {
                var_AC77 = 2507;
            }
            s4 = ((long)s3 * ((long)var_AC77 - var_A7B7) + ((var_A7B6 - var_A7B7) >> 1)) / (var_A7B6 - var_A7B7);
            var_A872 = (long)s4 * var_A8CA + 512 >> 10;
            var_A6A6 = var_A6A7;
            var_AC75 = (14 * var_A872 + (var_A795 >> 1)) / (long)var_A795;
            if (var_AC75 - var_A6A6 > 5) {
                var_A6A7 = var_A6A6 + 5;
            } else if (var_AC75 - var_A6A6 < -5) {
                var_A6A7 = var_A6A6 - 5;
            } else {
                var_A6A7 = var_AC75;
            }
            var_A74D = 1;
        }
    } else if (var_AC77 > var_A7B9 && var_AC77 < var_A7B7) {
        var_A74D = 0;
        s4 = 0;
        var_A872 = 0;
        var_A6A7 = 0;
        var_A6A6 = 0;
    } else if (var_AC77 >= var_A7B4 && var_AC77 <= var_A7B9) {
        if (var_A7B4 != (unsigned long)var_A7B9) {
            if (var_AC77 >= 2090 && var_AC77 <= 2096) {
                var_AC77 = 2093;
            }
            s4 = ((long)s3 * ((long)var_AC77 - var_A7B9) - (long)((var_A7B9 - var_A7B4) >> 1)) / (var_A7B9 - var_A7B4);
            var_A872 = (long)s4 * var_A8CA - 512 >> 10;
            var_A6A6 = var_A6A7;
            var_AC75 = (14 * var_A872 - (var_A795 >> 1)) / (long)var_A795;
            if (var_A6A6 - var_AC75 > 5) {
                var_A6A7 = var_A6A6 - 5;
            } else if (var_A6A6 - var_AC75 < -5) {
                var_A6A7 = var_A6A6 + 5;
            } else {
                var_A6A7 = var_AC75;
            }
            var_A74D = 1;
        }
    } else {
        s4 = -s3;
        var_A872 = (long)s4 * var_A8CA - 512 >> 10;
        var_A6A6 = var_A6A7;
        var_AC75 = (14 * var_A872 - (var_A795 >> 1)) / (long)var_A795;
        if (var_A6A6 - var_AC75 > 5) {
            var_A6A7 = var_A6A6 - 5;
        } else if (var_A6A6 - var_AC75 < -5) {
            var_A6A7 = var_A6A6 + 5;
        } else {
            var_A6A7 = var_AC75;
        }
        var_A74D = 1;
    }
}

void sub_3EC32A(void)
{
    unsigned long s4;
    if (var_A78A == 0 || var_A7E7 == 11) {
        var_A74D = 0;
        var_A7D5 = 1000;
        var_AC76 = 0;
    } else if (var_A78A == 1) {
        if ((var_A7E7 == 4 && var_A828 >= 8) || (var_A7E7 == 7 && var_A828 >= 8)) {
            if (var_A7C1 >= 0 && var_A7C1 <= 2500) {
                var_A7D5 = (10000 - var_A7C1) / 10;
                var_A74D = 1;
            } else if (var_A7C1 >= 17500 && var_A7C1 <= 20000) {
                var_A7D5 = (10000 - var_A7C1) / 10;
                var_A74D = 1;
            } else {
                var_A74D = 0;
                var_A7D5 = 1000;
            }
        } else {
            var_A74D = 0;
            var_A7D5 = 1000;
        }
        var_AC76 = 0;
    } else if (var_A78A == 2) {
        if (var_A7E7 == 4) {
            if (var_A795 > var_A7B3 && var_A828 >= 50) {
                var_AC76 = 1;
            } else if (var_A795 < var_A7B8 || var_A828 < 50) {
                var_AC76 = 0;
            }
        } else if (var_A7E7 == 7) {
            if (var_A828 >= 50) {
                var_AC76 = 1;
            } else {
                var_AC76 = 0;
            }
        }
        if (var_AC76 == 1) {
            if (var_A7E7 == 7) {
                var_A7D5 = 1080 - (unsigned int)(((unsigned long)var_A828 << 4) / 10);
                if (var_A7D5 < 920) {
                    var_A7D5 = 920;
                }
            } else if (var_A7E7 == 4) {
                if (var_A7BC == 1) {
                    var_A7D5 = 1100 - (var_A828 << 1);
                    if (var_A7D5 < 900) {
                        var_A7D5 = 900;
                    }
                } else if (var_A7BC == 0) {
                    var_A7D5 = 1050 - var_A828;
                    if (var_A7D5 < 950) {
                        var_A7D5 = 950;
                    }
                }
            }
            var_A74D = 1;
        } else {
            var_A74D = 0;
            var_A7D5 = 1000;
        }
    } else if (var_A78A == 3) {
        if (var_A7E7 == 4) {
            if (var_A795 > var_A7B3) {
                var_AC76 = 1;
            } else if (var_A795 < var_A7B8) {
                var_AC76 = 0;
            }
        }
        if (var_AC76 == 1 || var_A7E7 != 4) {
            if (var_A7C5 > 100 || var_A7C2 > 100 || var_A828 < 8) {
                var_A74D = 0;
                var_A7D5 = 1000;
            } else {
                if (var_A7CD > 2000 && var_A7CD < 10000) {
                    var_A7CD = 2000;
                } else if (var_A7CD > 10000 && var_A7CD < 18000) {
                    var_A7CD = 18000;
                }
                if (var_A7C8 > 2000 && var_A7C8 < 10000) {
                    var_A7C8 = 2000;
                } else if (var_A7C8 > 10000 && var_A7C8 < 18000) {
                    var_A7C8 = 18000;
                }
                if (var_A7C7 > 2000 && var_A7C7 < 10000) {
                    var_A7C7 = 2000;
                } else if (var_A7C7 > 10000 && var_A7C7 < 18000) {
                    var_A7C7 = 18000;
                }
                if (var_A7CC > 2000 && var_A7CC < 10000) {
                    var_A7CC = 2000;
                } else if (var_A7CC > 10000 && var_A7CC < 18000) {
                    var_A7CC = 18000;
                }
                if (var_A828 <= var_A7C2) {
                    var_A7C0 = sub_3EC056(var_A828, var_A7C5, var_A7CD, var_A7C2, var_A7C8);
                } else if (var_A7CB <= 100 && var_A828 > var_A7C2 && var_A828 <= var_A7CB) {
                    var_A7C0 = sub_3EC056(var_A828, var_A7C2, var_A7C8, var_A7CB, var_A7C7);
                } else if (var_A7CA <= 100 && var_A828 > var_A7CB) {
                    var_A7C0 = sub_3EC056(var_A828, var_A7CB, var_A7C7, var_A7CA, var_A7CC);
                }
                if (var_A7C0 < 8000) {
                    var_A7C0 = 8000;
                } else if (var_A7C0 > 10000 && var_A7C0 < 18000) {
                    var_A7C0 = 18000;
                }
                if (var_A7C0 >= 8000 && var_A7C0 <= 10000) {
                    var_A7D5 = var_A7C0 / 10;
                } else if (var_A7C0 >= 18000 && var_A7C0 <= 20000) {
                    var_A7D5 = (10000 - var_A7C0) / 10;
                }
                var_A74D = 1;
            }
        } else {
            var_A74D = 0;
            var_A7D5 = 1000;
        }
    } else if (var_A78A == 4 || var_A78A == 5) {
        if (var_A7C6 != 0 && var_A7C6 <= 50) {
            var_A872 = (unsigned long)fabs((float)var_A854) * var_A7C6 / 100;
            s4 = (long)sub_3F1CF1(100 * ((long)var_A7C6 * var_A7C6) + 1000000, 1);
            var_A7D5 = 1000000 / s4;
            if (var_A78A != 4 && var_A78A == 5) {
                var_A7D5 = -var_A7D5;
            }
            var_A74D = 1;
        } else {
            var_A74D = 0;
            var_A7D5 = 1000;
            var_A872 = 0;
            var_A6A7 = 0;
            var_A6A6 = 0;
        }
        var_AC76 = 0;
    } else if (var_A78A == 6) {
        if (var_A7E7 == 4) {
            if (var_A828 > var_A7B5) {
                var_AC7B = 1;
            } else if (var_A828 < var_A7BE && var_AC7B == 1) {
                var_AC79++;
                if (var_AC79 > 25) {
                    var_AC7B = 0;
                    var_AC79 = 0;
                }
            }
            if (var_AC7B == 1) {
                sub_3EC10E();
            } else {
                var_A74D = 0;
                var_A7D5 = 1000;
                var_A872 = 0;
                var_A6A7 = 0;
                var_A6A6 = 0;
            }
        } else {
            var_A74D = 0;
            var_A7D5 = 1000;
        }
        var_AC76 = 0;
    }
}

void sub_3EC603(void)
{
    long s4;
    long s6;
    s4 = 0;
    s6 = 0;
    s4 = var_A8CA;
    var_A7C3 = sub_3F1B7E(0, var_A7C3, 100);
    var_A876 = (long)var_A7C3 * var_A85E / 100;
    var_A6F5 = sub_3F1B7E(0, var_A6F5, 100);
    var_A878 = (long)var_A6F5 * var_A85E / 100;
    var_A878 += 200;
    if (var_A7D4 == 1 && var_A73D == 1 && var_A750 == 1) {
        sub_3EC32A();
    } else {
        var_A74D = 0;
    }
    if (var_A74D == 1) {
        s4 = (unsigned long)fabs((float)var_A7D5) * var_A8CA / 1000;
        if (s4 < var_A8CA) {
            var_A8B4 = s4;
        } else {
            var_A8B4 = var_A8CA;
        }
    } else {
        var_A8B4 = var_A8CA;
    }
}

void sub_3EC67F(void)
{
    unsigned long s2;
    if (var_A79A > var_A6CE) {
        if (var_A825 > var_A6CE && var_A79A < var_A825) {
            s2 = 500 * ((unsigned long)var_A79A - var_A6CE) / ((long)var_A825 - var_A6CE);
        } else {
            s2 = 500;
        }
        if (s2 > 500) {
            s2 = 500;
        }
        var_A8CE = (1000 - s2) * var_A85E / 1000;
    } else {
        var_A8CE = var_A85E;
    }
}

void sub_3EC6C6(void)
{
    if (var_A6AD > var_A824 - 10) {
        var_A6AD = var_A824 - 10;
    }
    if (var_A7D4 == 1 && var_A795 > var_A6AD) {
        var_AC7A = (unsigned long)(var_A795 - var_A6AD) * 100 / (var_A824 - var_A6AD);
        if (var_AC7A > 50) {
            if (var_AC7A < 80) {
                var_AC6F = 0;
                var_AC9E = (long)fabs((float)var_A854);
                var_A8C8 = var_AC9E;
                var_AC9E += 200;
                if (var_AC9E > var_A85E) {
                    var_AC9E = var_A85E;
                }
            } else if (var_AC6F < 50) {
                var_AC6F++;
                if (var_AC9E > 2200) {
                    var_AC9E -= 200;
                } else {
                    var_AC9E = 2000;
                }
                var_A8C8 = var_AC9E;
            } else {
                var_A8C8 = var_A85E;
                var_AC9E = var_A8C8;
            }
        } else {
            var_AC6F = 0;
            var_A8C8 = var_AC9E;
            var_AC9E += 200;
            if (var_AC9E > var_A85E) {
                var_AC9E = var_A85E;
            }
        }
    } else {
        var_AC6F = 0;
        var_A8C8 = var_A85E;
        var_AC9E = var_A8C8;
    }
    if (var_A7E7 == 3 && var_A795 >= 2500) {
        var_AC96 = (1450 - (long)var_A795 * 54 / 100) * var_A85E / 100;
        if (var_AC96 < 0) {
            var_AC96 = 0;
        } else if (var_AC96 > var_A85E) {
            var_AC96 = var_A85E;
        }
    } else {
        var_AC96 = var_A85E;
    }
    if (var_AC96 < var_A8C8) {
        var_A8C8 = var_AC96;
        var_AC9E = var_A8C8;
    }
}

void sub_3EC7A5(void)
{
    int s3;
    s3 = 0;
    if (var_A721 == 1) {
        var_A8B8 = (long)(var_A744 * 10);
    } else if (var_A76F != 0) {
        if (var_A76F == 1) {
            var_A76F = 2;
            if (var_AC70 != (long)var_A744 && var_A854 > 0) {
                var_A8B8 = var_A854;
            }
            if (var_A846 / 10 > (long)var_A744) {
                if (var_A846 / 10 - var_A744 > 1500) {
                    s3 = 4000;
                } else if (var_A846 / 10 - var_A744 > 900) {
                    s3 = 2000;
                } else if (var_A846 / 10 - var_A744 > 300) {
                    s3 = 1000;
                } else if (var_A846 / 10 - var_A744 > 100) {
                    s3 = 500;
                } else {
                    s3 = 150;
                }
                if (var_A8B8 > (long)s3) {
                    var_A8B8 -= (long)s3;
                } else {
                    var_A8B8 = 0;
                }
            } else {
                if (var_A846 / 10 - var_A744 < -1500) {
                    s3 = 4000;
                } else if (var_A846 / 10 - var_A744 < -900) {
                    s3 = 2000;
                } else if (var_A846 / 10 - var_A744 < -300) {
                    s3 = 1000;
                } else if (var_A846 / 10 - var_A744 < -100) {
                    s3 = 500;
                } else {
                    s3 = 150;
                }
                var_A8B8 += (long)(s3 / 2);
                if (var_A8B8 > var_A85E) {
                    var_A8B8 = var_A85E;
                }
            }
            var_AC70 = var_A744;
        }
        if (var_A846 / 10 - var_A744 > 300) {
            if (var_A8B8 < (long)(var_A744 * 10)) {
                var_A8B8 = (long)(var_A744 * 10);
            }
        } else if (var_A846 / 10 - var_A744 < -300 && var_A8B8 < (long)(var_A744 * 10)) {
            var_A8B8 = (long)(var_A744 * 10);
        }
    } else {
        var_A8B8 = var_A85E;
    }
}

void sub_3EC8D2(void)
{
    if (var_A81B > 700) {
        if (var_A743 == 1) {
            if (var_A81B < 800) {
                var_AC94 = (800 - (unsigned long)var_A81B) * var_A85E / 120;
            } else {
                var_AC94 = 0;
            }
        } else {
            var_AC94 = var_A85E;
        }
    } else {
        var_AC94 = var_A85E;
    }
    if (var_A81B > 800) {
        if (var_AC6D >= 20) {
            sub_3F1DF8(0x80000000);
            var_A812 = var_A81B;
        } else if (var_AC6D < 20) {
            var_AC6D++;
        }
    } else if (var_A81B + 50 < 800) {
        if (var_AC6D == 0) {
            sub_3F1E1B(0x80000000);
        } else if (var_AC6D != 0) {
            var_AC6D--;
        }
    }
    var_A8C6 = var_AC94;
}

void sub_3EC93A(void)
{
    long s4;
    s4 = 0;
    if (var_A874 != 0 && var_AC7E == 0) {
        var_A784 = 1;
    }
    var_AC7E = var_A874;
    if (var_A7E7 == 2) {
        if (var_A784 == 1 && var_A7D4 == 0 && var_A73D == 1) {
            var_AC80 = var_A85E / 0x1900;
            var_AC6E = 0;
            var_AC73 = 0;
        } else if ((var_A784 == 1 || var_AC6E == 1) && var_A7D4 == 1 && var_A73D == 1) {
            var_A784 = 0;
            var_AC6E = 1;
            s4 = var_A85E / 6000;
            if (s4 == 0) {
                s4 = 1;
            }
            if (var_AC73++ >= 5) {
                var_AC73 = 0;
                var_AC80 += s4;
            }
            if (var_AC80 >= var_A85E) {
                var_AC80 = var_A85E;
            }
        } else {
            var_AC80 = var_A85E;
        }
    } else {
        var_AC6E = 0;
        var_AC80 = var_A85E;
    }
    var_A862 = var_AC80;
}

void sub_3EC9C7(void)
{
    long s2;
    s2 = 0;
    var_A86E = var_A85E;
}

void sub_3EC9D2(void)
{
    unsigned long s4;
    unsigned long s6;
    unsigned int s7;
    unsigned int s8;
    s4 = 0;
    if ((var_A7E7 == 4 || var_A7E7 == 7 || var_A7E7 == 8) && var_A797 == 1) {
        s7 = 4990;
        s8 = 5010;
        if ((var_A7D1 & 128)) {
            s7 = 4980;
            s8 = 5020;
        } else {
            s7 = 4990;
            s8 = 5010;
        }
        if (var_A7D4 == 0) {
            if (var_A75C != 0) {
                if (var_A7E7 == 4) {
                    var_AC92 = var_A85E / 3200;
                } else if (var_A7E7 == 7) {
                    var_AC92 = var_A85E / 0x1900;
                } else {
                    var_AC92 = var_A85E;
                    var_A75C = 0;
                }
            } else {
                var_AC92 = var_A85E;
            }
            var_AC90 = var_A85E;
            var_AC86 = 0;
            var_AC72 = 0;
            var_AC74 = 0;
        } else if (var_A7D4 == 1 && var_A73D == 1 && var_AC71 == 0) {
            if (var_A7E7 == 4) {
                if (var_A794 > 5030 && var_A7C9 != 0) {
                    if (var_AC4A < 5) {
                        var_AC4A++;
                    }
                    if (var_AC4A >= 5) {
                        if (var_AC72 < 11) {
                            var_AC86 = (unsigned long)fabs((float)var_A89A);
                            if (var_AC86 > var_A85E) {
                                var_AC86 = var_A85E;
                            }
                        }
                        var_AC72 = 11;
                        s6 = (long)((var_A794 * 20 + 30472) / var_A7C9);
                        if (s6 > 100) {
                            s6 = 100;
                        }
                        s6 = (100 - s6) * var_AC86 / 100;
                        if (s6 < var_AC90) {
                            var_AC90 = s6;
                        }
                    }
                    var_AC50 = 0;
                } else if (var_AC72 != 0) {
                    if (var_AC72 == 4) {
                        s4 = (var_AC86 << 5) / 3200;
                        if (s4 == 0) {
                            s4 = 1;
                        }
                        s4 = var_AC8C + s4;
                        var_AC90 += s4 >> 5;
                        var_AC8C = s4 & 31;
                        if (var_AC90 >= var_AC86) {
                            var_AC72 = 0;
                            var_AC92 = var_AC90;
                            var_AC90 = var_A85E;
                            var_A75C = 2;
                            var_AC74 = 0;
                            var_AC4A = 0;
                        }
                        var_AC50 = 0;
                    } else if (var_A794 > s7 && var_A794 < s8) {
                        var_AC72 = 3;
                        var_AC50++;
        if (var_AC50 >= 3000) {
                            var_AC72 = 4;
                            var_AC50 = 0;
                            var_AC4A = 0;
                        }
                    } else {
                        var_AC72 = 2;
                        var_AC50 = 0;
                    }
                }
            } else if (var_A7E7 == 7) {
                if (var_A794 > 5020 && var_A794 <= 5150) {
                    if (var_AC72 < 11) {
                        var_AC86 = (unsigned long)fabs((float)var_A89A);
                        if (var_AC86 > var_A85E) {
                            var_AC86 = var_A85E;
                        }
                    }
                    var_AC72 = 11;
                    s6 = (long)((var_A794 * 20 + 30672) / 50);
                    if (s6 > 100) {
                        s6 = 100;
                    }
                    var_AC90 = (100 - s6) * var_AC86 / 100;
                    var_AC74 = 0;
                } else if (var_AC72 == 11) {
                    var_AC90 = var_A85E;
                    var_AC92 = (unsigned long)fabs((float)var_A89A) + var_A85E / 0x1900;
                    if (var_AC92 > var_A85E) {
                        var_AC92 = var_A85E;
                    }
                    var_A75C = 2;
                    var_AC74 = 0;
                    var_AC72 = 0;
                }
            } else if (var_A7E7 == 8) {
                if (var_A7D2 <= 46) {
                    if (var_A794 > 5040) {
                        if (var_AC72 < 11) {
                            var_AC86 = (unsigned long)fabs((float)var_A89A);
                            if (var_AC86 > var_A85E) {
                                var_AC86 = var_A85E;
                            }
                            var_AC90 = var_AC86;
                        }
                        var_AC72 = 11;
                        s6 = ((unsigned long)var_A794 * 200 - 1008000) / 100;
                        if (s6 > 1000) {
                            s6 = 1000;
                        }
                        var_AC90 = (1000 - s6) * var_AC86 / 1000;
                        var_AC74 = 0;
                    } else if (var_AC72 == 11) {
                        var_AC90 = var_A85E;
                        var_AC48 = 0;
                        var_AC92 = (unsigned long)fabs((float)var_A89A) + (5 * var_A85E) / 10000;
                        if (var_AC92 > var_A85E) {
                            var_AC92 = var_A85E;
                        }
                        var_A75C = 2;
                        var_AC74 = 0;
                        if (var_A794 < 5020) {
                            var_AC72 = 0;
                        }
                    }
                } else if (var_A794 > 5040) {
                    if (var_AC72 < 11) {
                        var_AC86 = (unsigned long)fabs((float)var_A89A);
                        if (var_AC86 > var_A85E) {
                            var_AC86 = var_A85E;
                        }
                        var_AC90 = var_AC86;
                    }
                    var_AC72 = 11;
                    s6 = ((unsigned long)var_A794 * 10000 - 0x3010B00) / var_A7C9;
                    if (s6 >= var_AC86) {
                        s6 = var_AC86;
                    }
                    var_AC84 = var_AC86 - s6;
                    var_A73B = var_A794;
                    if (var_A730 == 1) {
                        if (var_A73B >= 0x1400) {
                            var_A73A = 1;
                        } else if (var_A73B <= 5090) {
                            var_A73A = 2;
                        }
                    } else {
                        var_A73A = 0;
                    }
                    if (var_A73A == 1) {
                        if (var_AC90 > var_AC84) {
                            var_AC90 -= (6 * var_A85E) / 10000;
                        } else {
                            var_AC90 += (6 * var_A85E) / 10000;
                        }
                    } else if (var_A73A == 2) {
                        if (var_AC90 > var_AC84) {
                            var_AC90 -= 3 * var_A85E / 10000;
                        } else {
                            var_AC90 += 3 * var_A85E / 10000;
                        }
                    } else {
                        var_AC90 = var_AC84;
                    }
                    if (var_AC90 > var_A85E) {
                        var_AC90 = var_A85E;
                    }
                    var_AC74 = 0;
                } else if (var_AC72 == 11) {
                    var_AC90 = var_A85E;
                    var_AC48 = 0;
                    var_AC92 = (unsigned long)fabs((float)var_A89A);
                    if (var_AC92 > var_AC90) {
                        var_AC92 = var_AC90;
                    }
                    var_A75C = 2;
                    var_AC74 = 0;
                    if (var_A794 < 5020) {
                        var_AC72 = 0;
                    }
                }
            }
        }
        if (var_A7D4 == 1 && var_A73D == 1) {
            var_AC71++;
        if (var_AC71 >= 5) {
                var_AC71 = 0;
            }
        }
        if (var_A730 == 0) {
            var_A73A = 0;
        }
        if (var_A75C == 2) {
            var_AC74++;
        if (var_AC74 >= 5) {
                if (var_A7E7 == 4) {
                    s4 = var_A85E / 3200;
                    if (s4 == 0) {
                        s4 = 1;
                    }
                    var_AC92 += s4;
                } else if (var_A7E7 == 7) {
                    s4 = var_A85E / 0x1900;
                    if (s4 == 0) {
                        s4 = 1;
                    }
                    var_AC92 += s4;
                } else if (var_A7E7 == 8) {
                    if (var_A73A == 1) {
                        var_AC92 += (6 * var_A85E) / 10000;
                    } else if (var_A73A == 2) {
                        var_AC92 += 3 * var_A85E / 10000;
                    } else {
                        var_AC92 = var_A85E;
                    }
                    if (var_AC92 > var_A85E) {
                        var_AC92 = var_A85E;
                    }
                } else {
                    var_AC92 = var_A85E;
                }
                if (var_AC92 > var_A85E) {
                    var_AC92 = var_A85E;
                    var_A75C = 0;
                }
                var_AC74 = 0;
            }
        } else {
            var_AC92 = var_A85E;
            var_AC74 = 0;
        }
        var_A8C4 = var_AC90;
        var_A8C0 = var_AC92;
    } else {
        var_A8C4 = var_A85E;
        var_A8C0 = var_A8C4;
    }
}

void sub_3ECDD0(void)
{
    long s4;
    long s6;
    if (var_A73D == 1) {
        s4 = (unsigned long)var_A795 * var_A6CD / 100;
        if (var_A798 > (unsigned long)var_A795 * 142 / 100 + 500) {
            s6 = var_A85E / 2;
        } else {
            s6 = var_A85E;
        }
        if (s4 <= s6) {
            var_A8C2 = s4;
        } else {
            var_A8C2 = s6;
        }
    } else {
        var_A8C2 = var_A85E;
    }
}

void sub_3ECE17(void)
{
    sub_3EC67F();
    sub_3EC6C6();
    sub_3EC7A5();
    sub_3EC8D2();
    sub_3EC9D2();
    sub_3EC93A();
    sub_3EC9C7();
    sub_3ECDD0();
    sub_3EC603();
    var_A8B2 = sub_3F1B0E(var_A85E, var_A8C4, var_A8C0, var_A8B8, var_A8C6, var_A8C2, var_A8CE, var_A876, var_A8B4, var_A878, var_A8C8, var_A862, var_A86E);
    if (var_A8B2 < 200) {
        var_A8B2 = 200;
    }
}

void sub_3ECE68(void)
{
    switch (var_A835) {
    case 1:
    case 5:
        if (var_A83B < 20) {
            return;
        }
        var_A83B -= 20;
        return;
    case 2:
        var_A83B += 20;
        return;
    case 6:
        var_A83B += 50;
        return;
    case 3:
    case 7:
        if (var_A83B < 99) {
            return;
        }
        var_A83B -= 5;
        return;
    case 4:
    case 8:
        var_A83B += 5;
        return;
    }
}

void sub_3ECEA0(void)
{
    if (var_A834 == 0) {
        var_A83B = 0;
        var_A835 = 0;
        var_A82C = 0;
    } else if (var_A834 == 1) {
        var_A834 = 2;
        var_A835 = 0;
        var_A82C = 0;
        var_A842 = 0;
        var_A83E = 0;
        var_A83D = 0;
        var_A83A = 0;
        var_A83B = 0;
        var_A83C = 0;
        var_AC4E = 0;
    } else if (var_A834 == 2) {
        if (var_A7D4 == 1 && var_A73D == 1) {
            var_AC4E = 0;
            if (var_A83C < 250) {
                if (var_A83C == 0) {
                    if (var_A835 <= 8) {
                        var_A835++;
                    }
                    var_A82C = 0;
                    var_A83E = 0;
                    var_AC4F = 27;
                    switch (var_A835) {
                    case 1:
                        var_A83B = var_A824;
                        var_AC4C = var_A80C * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A824;
                        goto L_3ECFDF;
                    case 2:
                        var_A83B = var_A827;
                        var_AC4C = var_A80F * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A827;
                        goto L_3ECFDF;
                    case 3:
                        var_A83B = var_A826;
                        var_AC4C = var_A80E * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A826;
                        goto L_3ECFDF;
                    case 4:
                        var_A83B = var_A821;
                        var_AC4C = var_A809 * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A821;
                        goto L_3ECFDF;
                    case 5:
                        var_A83B = var_A820;
                        var_AC4C = var_A808 * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A820;
                        goto L_3ECFDF;
                    case 6:
                        var_A83B = var_A823;
                        var_AC4C = var_A80B * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A823;
                        goto L_3ECFDF;
                    case 7:
                        var_A83B = var_A822;
                        var_AC4C = var_A80A * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A822;
                        goto L_3ECFDF;
                    case 8:
                        var_A83B = var_A80D;
                        var_AC4C = var_A815 * 20;
                        var_A82D = var_AC4C;
                        var_A82B = var_A80D;
                        goto L_3ECFDF;
                    default:
                        var_A82C = 5;
                        goto L_3ECFDF;
                    }
                }
                if (var_A83C == 249) {
                    var_A82C = 1;
                }
                L_3ECFDF:;
                var_A83C++;
                var_A842 = 0;
            } else if (var_A83C == 250) {
                var_A83C++;
                sub_3ECE68();
                var_A842++;
                if (var_A842 > 300) {
                    var_A82C = 4;
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                }
            } else if (var_A83C < 300) {
                var_A83C++;
            } else {
                var_A83C = 250;
            }
        } else {
            var_A83C = 0;
            if ((var_A874 & 0x20000000) || (var_A874 & 0x40000000)) {
                if (var_A842 != 0) {
                    if (var_AC4C > var_A83D + var_AC4F || var_A83D > var_AC4C + var_AC4F) {
                        var_A82C = 4;
                    } else {
                        var_A82C = 2;
                    }
                } else {
                    var_A82C = 3;
                }
                var_AC4E++;
                if (var_AC4E > 500) {
                    var_A82C = 3;
                }
            } else if (var_A7D4 == 0) {
                var_AC4E++;
                if (var_AC4E > 5000) {
                    var_A82C = 3;
                }
            } else {
                var_A82C = 3;
            }
        }
    }
}

void sub_3ED054(void)
{
    if (var_A72F == 1) {
        sub_3F1E1B(0x20000000);
        sub_3F1E1B(0x40000000);
    } else if (var_A73D == 1 && var_A7E6 >= 10 && (var_A7BD != 0 || var_A834 != 0)) {
        if ((var_A835 == 3 || var_A835 == 4 || var_A835 == 7 || var_A835 == 8) && var_A7D4 == 1 && var_A73D == 1) {
            if (var_A835 == 3) {
                var_A783 = var_A83B;
                var_A780 = var_A821;
                var_A789 = var_A822;
                var_A788 = var_A80D;
            } else if (var_A835 == 4) {
                var_A783 = var_A826;
                var_A780 = var_A83B;
                var_A789 = var_A822;
                var_A788 = var_A80D;
            } else if (var_A835 == 7) {
                var_A783 = var_A826;
                var_A780 = var_A821;
                var_A789 = var_A83B;
                var_A788 = var_A80D;
                var_A7BF = 3;
            } else if (var_A835 == 8) {
                var_A783 = var_A826;
                var_A780 = var_A821;
                var_A789 = var_A822;
                var_A788 = var_A83B;
                var_A7BF = 3;
            }
        } else {
            var_A783 = var_A826;
            var_A780 = var_A821;
            var_A789 = var_A822;
            var_A788 = var_A80D;
            if (var_A835 == 8) {
                var_A7BF = 0;
            }
        }
        if (var_A7E7 != 4) {
            var_A7BF = 0;
        }
        if (sub_3F1E2B(0x40000000) != 0) {
            if (var_A783 > var_A794 + var_A7B1 && var_A780 < var_A794 - var_A7B1 && var_A789 > var_A794 + var_A7B1 && var_A788 < var_A794 - var_A7B1) {
                var_AC4D++;
        if (var_AC4D >= 250) {
                    sub_3F1E1B(0x40000000);
                    var_AC4D = 0;
                    var_AC42 = 0;
                }
            } else {
                var_AC4D = 0;
                var_AC42 = 0;
            }
            var_AC43 = 1;
            var_AC40 = 1;
            if (var_A835 == 3 || var_A835 == 4 || var_A835 == 7 || var_A835 == 8) {
                var_A83E = 0;
            }
        } else {
            if (var_A794 >= var_A783 && var_A6AC != 0) {
                if (var_AC4D < 65530) {
                    var_AC4D++;
                }
                if (var_AC43 == 2) {
                    var_AC4D = 0;
                }
                var_AC43 = 0;
                if (var_AC4D >= var_A80E) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    sub_3F1DF8(0x40000000);
                    var_A7B1 = 2;
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A817 = var_A794;
                }
            } else if (var_A794 <= var_A780 && var_A6AC != 0) {
                if (var_AC4D < 65530) {
                    var_AC4D++;
                }
                if (var_AC43 == 0) {
                    var_AC4D = 0;
                }
                var_AC43 = 2;
                if (var_AC4D >= var_A809) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    sub_3F1DF8(0x40000000);
                    var_A7B1 = 2;
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A817 = var_A794;
                }
            } else {
                var_AC4D = 0;
                var_AC43 = 1;
                if (var_A835 == 3 || var_A835 == 4) {
                    var_A83E = 0;
                }
            }
            if (var_A794 >= var_A789 && var_A6AC != 0) {
                if (var_AC42 < 65530) {
                    var_AC42++;
                }
                if (var_AC40 == 2) {
                    var_AC42 = 0;
                }
                var_AC40 = 0;
                if (var_AC42 >= var_A80A) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    sub_3F1DF8(0x40000000);
                    var_A7B1 = 2;
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A817 = var_A794;
                }
            } else if (var_A794 <= var_A788 && var_A6AC != 0) {
                if (var_AC42 < 65530) {
                    var_AC42++;
                }
                if (var_AC40 == 0) {
                    var_AC42 = 0;
                }
                var_AC40 = 2;
                if (var_AC42 >= var_A815) {
                    var_AC4D = 0;
                    var_AC42 = 0;
                    sub_3F1DF8(0x40000000);
                    var_A7B1 = 2;
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A817 = var_A794;
                }
            } else {
                var_AC42 = 0;
                var_AC40 = 1;
                if (var_A835 == 7 || var_A835 == 8) {
                    var_A83E = 0;
                }
            }
        }
    }
}

void sub_3ED29D(void)
{
    long s2;
    unsigned int s3;
    if (var_A73D == 1 || (var_A73D == 0 && var_A6AC == 1)) {
        if (var_A6AC == 0 && var_A7E7 != 4 && var_A7E7 != 7 && var_A7E7 != 10) {
            if (var_AC45 > 22) {
                var_A814 = var_A795;
                var_AC41 = 0;
                var_AC46 = 0;
                var_A72F = 1;
                var_A731 |= 0x8000;
            } else {
                var_AC45++;
            }
        } else if (var_A6AC == 0 && (var_A7E7 == 4 || var_A7E7 == 7 || var_A7E7 == 10)) {
            if (var_AC47 >= 22) {
                var_AC41 = 0;
                var_AC46 = 0;
                var_A814 = var_A795;
                var_A72F = 1;
            } else {
                var_AC47++;
            }
        } else if (var_A72F == 1) {
            sub_3F1E1B(0x1000000);
            sub_3F1E1B(0x20000000);
            sub_3F1E1B(0x40000000);
            var_AC41 = 0;
            var_AC46 = 0;
            var_AC47 = 0;
            var_AC45 = 0;
            var_A72F = 0;
        } else {
            var_AC47 = 0;
            var_AC45 = 0;
        }
        if (var_A72F == 1) {
            sub_3F1E1B(0x20000000);
            sub_3F1E1B(0x40000000);
            var_A73D = 0;
            return;
        }
        var_A73D = 1;
    } else {
        sub_3F1E1B(0x1000000);
        sub_3F1E1B(0x20000000);
        sub_3F1E1B(0x40000000);
        var_AC41 = 0;
        var_AC46 = 0;
        var_AC47 = 0;
        var_AC45 = 0;
        return;
    }
    if ((var_A835 == 1 || var_A835 == 2 || var_A835 == 5 || var_A835 == 6) && var_A7D4 == 1 && var_A73D == 1) {
        if (var_A835 == 1) {
            var_A783 = var_A83B;
            var_A780 = var_A827;
            var_A789 = var_A820;
            var_A788 = var_A823;
        } else if (var_A835 == 2) {
            var_A783 = var_A824;
            var_A780 = var_A83B;
            var_A789 = var_A820;
            var_A788 = var_A823;
        } else if (var_A835 == 5) {
            var_A783 = var_A824;
            var_A780 = var_A827;
            var_A789 = var_A83B;
            var_A788 = var_A823;
        } else if (var_A835 == 6) {
            var_A783 = var_A824;
            var_A780 = var_A827;
            var_A789 = var_A820;
            var_A788 = var_A83B;
        }
    } else {
        var_A783 = var_A824;
        var_A780 = var_A827;
        var_A788 = var_A823;
        var_A789 = var_A820;
    }
    var_ACA2 += (long)var_A795;
    var_AC6C++;
    if (var_A7E7 == 4) {
        if (var_AC6C >= 125) {
            var_AC6A++;
        if (var_AC6A >= 200) {
                var_AC6A = 0;
            }
            var_AD00[var_AC6A] = sub_3F1D94(var_ACA2, var_AC6C);
            var_ACA2 = 0;
            var_AC6C = 0;
            s2 = 0;
            s3 = 0;
            while (s3 < 200) {
                s2 = (long)var_AD00[s3] + s2;
                s3++;
            }
            var_A7BA = (unsigned long)(100 + s2) / 200;
        }
    } else if (var_AC6C >= 150) {
        var_AC6A++;
        if (var_AC6A >= 200) {
            var_AC6A = 0;
        }
        var_AD00[var_AC6A] = sub_3F1D94(var_ACA2, var_AC6C);
        var_ACA2 = 0;
        var_AC6C = 0;
        s2 = 0;
        s3 = 0;
        while (s3 < 200) {
            s2 = (long)var_AD00[s3] + s2;
            s3++;
        }
        var_A7BA = (unsigned long)(100 + s2) / 200;
    }
    if ((var_A7BA > var_A7BB && (var_A7D1 & 128) == 0) || (var_A7BA > var_A7BB + 80 && (var_A7D1 & 128))) {
        sub_3F1DF8(0x20000000);
        var_AC44 = 1;
        var_A814 = var_A795;
        var_A83A = var_A83B;
        var_A83D = var_A83E;
        var_A7A8 = 100;
    } else if (var_AC44 == 1 && var_A7BB > var_A7BA + var_A7A8) {
        var_AC44 = 0;
        sub_3F1E1B(0x20000000);
    }
    if (var_AC44 != 1) {
        if (sub_3F1E2B(0x20000000) != 0) {
            if (var_A783 > var_A795 + var_A7A8 && var_A795 > var_A780 + var_A7A8 && var_A789 > var_A795 + var_A7A8 && var_A795 > var_A788 + var_A7A8) {
                var_AC41++;
        if (var_AC41 >= 4) {
                    sub_3F1E1B(0x20000000);
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC41 = 0;
            }
            if (var_A835 == 1 || var_A835 == 2 || var_A835 == 5 || var_A835 == 6) {
                var_A83E = 0;
            }
        } else {
            if (var_A795 >= var_A783) {
                var_AC41++;
        if (var_AC41 >= var_A80C) {
                    if (var_A7BD == 1) {
                        sub_3F1DF8(0x20000000);
                    }
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A814 = var_A795;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else if (var_A795 <= var_A780) {
                var_AC41++;
        if (var_AC41 >= var_A80F) {
                    if (var_A7BD == 1) {
                        sub_3F1DF8(0x20000000);
                    }
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A814 = var_A795;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC41 = 0;
                if (var_A835 == 1 || var_A835 == 2) {
                    var_A83E = 0;
                }
            }
            if (var_A795 > var_A789) {
                var_AC46++;
        if (var_AC46 >= var_A808) {
                    if (var_A7BD == 1) {
                        sub_3F1DF8(0x20000000);
                    }
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A814 = var_A795;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else if (var_A795 <= var_A788) {
                var_AC46++;
        if (var_AC46 >= var_A80B) {
                    if (var_A7BD == 1) {
                        sub_3F1DF8(0x20000000);
                    }
                    var_A83A = var_A83B;
                    var_A83D = var_A83E;
                    var_A814 = var_A795;
                    var_A7A8 = 20;
                    var_AC41 = 0;
                    var_AC46 = 0;
                }
            } else {
                var_AC46 = 0;
                if (var_A835 == 5 || var_A835 == 6) {
                    var_A83E = 0;
                }
            }
        }
    }
}

void sub_3ED5EB(void)
{
    if ((var_A7D1 & 4)) {
        sub_3F1E1B(0x8000000);
        sub_3F1E1B(0x100000);
    } else if (var_A7D4 == 1) {
        var_AC59 = 0;
        var_AC5A = 0;
        if ((unsigned long)fabs((float)var_A854) > 1500) {
            if (var_AC61 < 1200) {
                var_AC61++;
                var_AC5B = 0;
                var_AC5C = 0;
            } else {
                if ((unsigned long)fabs((float)var_A7EA) > (long)var_A7F5) {
                    var_AC5B++;
        if (var_AC5B >= var_A7F7) {
                        var_AC5B = 0;
                        var_AC5C = 0;
                        sub_3F1DF8(0x8000000);
                        var_A813 = (unsigned long)fabs((float)var_A7EA);
                        if (var_A7EB < 3) {
                            var_A7EB++;
                        }
                        if (var_A7EB == 1) {
                            var_A7E8 = 1;
                        } else if (var_A7EB == 3) {
                            sub_3F1DF8(0x100000);
                        }
                    }
                } else {
                    var_AC5B = 0;
                }
                if ((unsigned long)fabs((float)var_A7EA) > (long)var_A7F4) {
                    var_AC5C++;
        if (var_AC5C >= var_A7F6) {
                        var_AC5C = 0;
                        var_AC5B = 0;
                        sub_3F1DF8(0x8000000);
                        var_A813 = (unsigned long)fabs((float)var_A7EA);
                    }
                } else {
                    var_AC5C = 0;
                }
            }
        }
    } else {
        var_AC61 = 0;
        if ((unsigned long)fabs((float)(int)(var_A800 - 2048)) > 600 || (unsigned long)fabs((float)(int)(var_A7EC - 2048)) > 800) {
            if (var_AC5A < 100) {
                var_AC5A++;
            } else {
                sub_3F1DF8(0x100000);
                var_AC5A = 0;
            }
        } else {
            var_AC5A = 0;
        }
        if (sub_3F1E2B(0x8000000) != 0) {
            var_AC59++;
            if (var_AC59 > 100) {
                var_AC59 = 0;
                sub_3F1E1B(0x8000000);
            }
        } else {
            var_AC59 = 0;
        }
    }
}

void sub_3ED706(void)
{
    unsigned int s1;
    int s2;
    unsigned int s3;
    unsigned int s4;
    s1 = 0;
    s3 = 0;
    s4 = 0;
    s2 = var_A7F3 - var_AC66;
    var_A7F0 = (unsigned long)fabs((float)s2);
    if (var_A7F0 < 27 && s2 < 0) {
        var_A81C = 3847;
    } else if (var_A7F0 < 54 && s2 < 0) {
        var_A81C = 3803;
    } else if (var_A7F0 < 82 && s2 < 0) {
        var_A81C = 3770;
    } else if (var_A7F0 < 109 && s2 < 0) {
        var_A81C = 3760;
    } else if (var_A7F0 < 130 && s2 < 0) {
        var_A81C = 3750;
    } else if (s2 < 0) {
        var_A81C = 3748;
    } else if (s2 > 0) {
        var_A81C = 3738;
    } else {
        var_A81C = 3744;
    }
    if (s2 >= 0) {
        var_A7F0 = sub_3F1B9D(0, (unsigned int)var_A7F0, var_A81C);
    } else {
        var_A7F0 = -sub_3F1B9D(0, (unsigned int)var_A7F0, var_A81C);
    }
    s2 = var_A81D - var_AC67;
    var_A7F2 = (unsigned long)fabs((float)s2);
    if (s2 >= 0) {
        var_A7F2 = sub_3F1B9D(0, (unsigned int)var_A7F2, var_A81C);
    } else {
        var_A7F2 = -sub_3F1B9D(0, (unsigned int)var_A7F2, var_A81C);
    }
    if ((var_A7D1 & 2)) {
        sub_3F1E1B(0x4000000);
        sub_3F1E1B(0x80000);
        var_AC6B = 0;
        var_A756 = 1;
    } else if (var_A7D4 != 1 && var_A73D == 1) {
        if (var_AC6B == 0) {
            var_A756 = 0;
        }
        if (var_AC6B > 501) {
            var_AC6B = 501;
        }
        if (var_AC6B < 500) {
            var_AC6B++;
            if (var_AC6B == 500) {
                var_A756 = 1;
            }
        }
        if (var_AC6B == 300) {
            var_AC64 = 0;
            var_AC98 = 0;
            var_AC9A = 0;
        } else if (var_AC6B < 501) {
            if (var_AC6B > 300 && var_AC6B <= 400) {
                var_AC98 += (long)var_A7F3;
                var_AC9A += (long)var_A81D;
                var_AC64++;
            } else if (var_AC6B == 401) {
                if (var_AC64 != 0) {
                    var_AC66 = var_AC98 / var_AC64;
                    var_AC67 = var_AC9A / var_AC64;
                }
                var_AC64 = 0;
                var_AC98 = 0;
                var_AC9A = 0;
                var_AC5F = 0;
                if (var_AC66 > 2200 || var_AC66 < 1800) {
                    sub_3F1DF8(0x80000);
                    var_A810 = var_A7F3;
                }
                sub_3F1170(1);
            } else if (var_AC6B == 480) {
                sub_3F1170(0);
            } else if (var_AC6B > 420 && var_AC6B < 480 && ((unsigned long)fabs((float)var_A7F0) < 100 || (unsigned long)fabs((float)var_A7F0) > 700)) {
                if (var_AC5F > 20) {
                    sub_3F1DF8(0x80000);
                    var_A810 = (unsigned long)fabs((float)var_A7F0);
                } else {
                    var_AC5F++;
                }
            }
        }
    } else if (var_A7D4 == 1 && var_A73D == 1) {
        sub_3F1170(0);
        var_AC5F++;
        if (var_AC5F > 2) {
            var_AC5F = 0;
        }
        var_ACA8[var_AC5F] = var_A7F0;
        s1 = 19;
        if (s1 != 0) {
            do {
                var_ACAC[s1] = var_ACAC[s1 - 1];
                s1--;
            } while (s1 != 0);
        }
        var_ACAC[s1] = (var_ACA8[0] + var_ACA8[1] + var_ACA8[2]) / 3;
        var_ACA4[var_AC5F] = var_A7F2;
        s1 = 19;
        if (s1 != 0) {
            do {
                var_ACC0[s1] = var_ACC0[s1 - 1];
                s1--;
            } while (s1 != 0);
        }
        var_ACC0[s1] = (var_ACA4[0] + var_ACA4[1] + var_ACA4[2]) / 3;
        if (var_AC6B < 501) {
            var_AC6B = 501;
        }
        if (var_AC6B < 850) {
            var_AC6B++;
        } else {
            if ((unsigned long)fabs((float)var_A7F0) > 2500 || (unsigned long)fabs((float)var_A7F2) > 2500) {
                var_AC65++;
                if (var_AC65 > 6) {
                    var_AC65 = 0;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                    var_AC69 = 0;
                    sub_3F1DF8(0x4000000);
                    var_A810 = var_A7F0;
                }
            } else {
                var_AC65 = 0;
            }
            if (var_A7F0 >= var_ACAC[var_AC68 + 2]) {
                s3 = var_A7F0 - var_ACAC[var_AC68 + 2];
            } else if (var_A7F0 < var_ACAC[var_AC68 + 2]) {
                s3 = var_ACAC[var_AC68 + 2] - var_A7F0;
            }
            if (var_A7F2 >= var_ACC0[var_AC68 + 2]) {
                s4 = var_A7F2 - var_ACC0[var_AC68 + 2];
            } else if (var_A7F2 < var_ACC0[var_AC68 + 2]) {
                s4 = var_ACC0[var_AC68 + 2] - var_A7F2;
            }
            if (s3 > 1300 || s4 > 1300) {
                sub_3F1DF8(0x4000000);
                var_AC69 = 0;
                var_A810 = s3;
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68 = 0;
            } else if (s3 > 500 || s4 > 500) {
                var_AC62 = 0;
                var_AC63++;
                var_AC68++;
                if (var_AC63 >= 6) {
                    sub_3F1DF8(0x4000000);
                    var_AC69 = 0;
                    var_A810 = s3;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                }
            } else if (s3 > 250 || s4 > 250) {
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68++;
        if (var_AC68 >= 11) {
                    sub_3F1DF8(0x4000000);
                    var_AC69 = 0;
                    var_A810 = s3;
                    var_AC62 = 0;
                    var_AC63 = 0;
                    var_AC68 = 0;
                }
            } else {
                var_AC62 = 0;
                var_AC63 = 0;
                var_AC68 = 0;
            }
            if (var_AC65 == 0 && var_AC62 == 0 && var_AC63 == 0 && var_AC68 == 0 && s3 < 100 && s4 < 100) {
                if (var_AC69 < 250) {
                    var_AC69++;
                } else {
                    sub_3F1E1B(0x4000000);
                }
            } else {
                var_AC69 = 0;
            }
        }
    }
}

void sub_3EDA01(void)
{
    unsigned int s1;
    s1 = 0;
    if (var_A73D == 1) {
        var_AC60++;
        var_AC8A += (long)var_A795;
        var_AC88 += (long)var_A798;
        if (var_AC60 >= 50) {
            var_AC8A = var_AC8A / var_AC60;
            var_AC8A = 142 * var_AC8A / 100 + 300;
            if (var_AC8A < 3600) {
                var_AC8A = 3600;
            } else if (var_AC8A > (long)var_A825) {
                var_AC8A = var_A825;
            }
            var_AC88 = var_AC88 / var_AC60;
            var_AC88 += 300;
            if (var_AC88 < 3600) {
                var_AC88 = 3600;
            } else if (var_AC88 > (long)var_A825) {
                var_AC88 = var_A825;
            }
            if (var_AC88 < var_AC8A) {
                var_A6DC = var_AC8A;
            } else {
                var_A6DC = var_AC88;
            }
            var_A6DB = var_A6DC;
            var_A6DC += var_A6C4;
            var_AC8A = 0;
            var_AC88 = 0;
            var_AC60 = 0;
        }
    } else {
        var_A6DB = 3600;
        var_A6DC = 3600;
    }
    if (var_A6C3 == 4) {
        if (var_A6C6 < 20) {
            var_AC5D = 0;
            if (var_A7D7 >= var_A7AE) {
                s1 = var_A7D7;
            } else {
                s1 = var_A7AE;
            }
            if (var_A6DC < s1 + 100) {
                var_A6DC = s1 + 100;
            }
            if (var_A6DC > var_A825) {
                var_A6DC = var_A825;
            }
        } else if (var_AC5D == 0) {
            var_AC5D = 1;
            var_A6DC = var_A6DB;
        }
    }
    if (var_A753 == 0) {
        if (var_A6DC < 4000 && var_A7D4 != 1) {
            var_AC5E = var_A6DC + 200;
        } else {
            var_AC5E = var_A6DC;
        }
        if (var_A7D7 > var_AC5E) {
            var_AC5E = var_A7D7;
        }
        if (var_A7AE > var_AC5E) {
            var_AC5E = var_A7AE;
        }
        if (var_AC5E < var_A6DC) {
            var_AC5E = var_A6DC;
        }
        var_A6D1 = var_AC5E;
    }
}

void sub_3EDB03(void)
{
    if (var_A7D4 == 1 && var_A73D == 1) {
        if (var_AC51 == 1) {
            var_A77F = 30;
            var_AC51 = 0;
        }
        if (var_A829 < 3) {
            var_AC53 = 60;
        } else if (var_A829 >= 3 && var_A829 < 10) {
            var_AC53 = 60 - ((var_A829 - 3) << 1);
        } else if (var_A829 >= 10 && var_A829 < 15) {
            var_AC53 = 44 - ((var_A829 - 10) << 1);
        } else if (var_A829 >= 15 && var_A829 < 20) {
            var_AC53 = 32 - ((var_A829 - 15) << 1);
        } else if (var_A829 >= 20 && var_A829 < 30) {
            var_AC53 = 22 - var_A829 + 20;
        } else if (var_A829 >= 30 && var_A829 < 40) {
            var_AC53 = 14 - ((var_A829 - 30) >> 1);
        } else if (var_A829 >= 40 && var_A829 < 50) {
            var_AC53 = 10 - (var_A829 - 40) / 5;
        } else if (var_A829 >= 50 && var_A829 < 60) {
            var_AC53 = 8 - (var_A829 - 50) / 5;
        } else if (var_A829 >= 60 && var_A829 < 70) {
            var_AC53 = 7 - (var_A829 - 60) / 5;
        } else if (var_A829 >= 70 && var_A829 < 80) {
            var_AC53 = 6 - (var_A829 - 70) / 5;
        } else if (var_A829 >= 80 && var_A829 < 90) {
            var_AC53 = 5;
        } else if (var_A829 >= 90 && var_A829 < 95) {
            var_AC53 = 4;
        } else if (var_A829 >= 95) {
            var_AC53 = 3;
        }
        var_AC53 = var_AC53 * 120 / 100;
        if (var_AC53 > 65) {
            var_AC53 = 65;
        }
        if (var_AC53 < 0) {
            var_AC53 = 0;
        }
        if (var_AC54++ > 1) {
            var_AC54 = 0;
            if (var_A77F > var_AC53) {
                var_A77F--;
            } else if (var_A77F < var_AC53) {
                var_A77F++;
            }
        }
    } else {
        var_AC51 = 1;
        var_A77F = 0;
    }
}

void sub_3EDBE0(void)
{
    if (var_A829 > 73) {
        var_AC57 = 200;
    } else {
        var_AC57 = 400;
    }
    if (var_AC52++ > 2) {
        var_AC52 = 0;
        if (var_A757 > var_AC57) {
            var_A757--;
        } else if (var_A757 < var_AC57) {
            var_A757++;
        }
    }
}

void sub_3EDBFE(void)
{
    var_A8A2 = 0;
    var_A854 = 0;
    var_A8A0 = 0;
    var_A89C = 0;
    var_A8AC = 0;
    var_A82A = 0;
    var_A898 = 0;
    var_A89A = 0;
    var_A89E = 0;
    var_A828 = 0;
    var_A829 = 0;
    var_A77E = 0;
}
