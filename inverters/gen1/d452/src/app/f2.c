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
unsigned int var_ADC8 = 0;
unsigned int var_ADC9 = 0;
unsigned int var_ADE5 = 0;
int var_ADE4 = 0;
unsigned int var_ADE6 = 0;
unsigned int var_ADE8 = 0;
unsigned int var_ADE7 = 0;
unsigned int var_ADE0 = 0;
unsigned int var_ADDF = 0;
unsigned int var_ADE1 = 0;
unsigned int var_ADE3 = 0;
unsigned int var_ADE2 = 0;
unsigned int var_ADEF = 0;
unsigned int var_ADEE = 0;
unsigned int var_ADF0 = 0;
unsigned int var_ADF2 = 0;
unsigned int var_ADF1 = 0;
unsigned int var_ADEA = 0;
unsigned int var_ADE9 = 0;
unsigned int var_ADEB = 0;
unsigned int var_ADED = 0;
int var_ADEC = 10;
unsigned int var_ADF3;
unsigned int var_ADD0 = 0;
int var_ADCF = 0;
unsigned int var_ADD1 = 0;
unsigned int var_ADD3 = 0;
unsigned int var_ADD2 = 0;
int var_ADCB = 0;
unsigned int var_ADCA = 0;
unsigned int var_ADCC = 0;
unsigned int var_ADCE = 0;
unsigned int var_ADCD = 0;
unsigned int var_ADDA = 0;
unsigned int var_ADD9 = 0;
unsigned int var_ADDB = 0;
unsigned int var_ADDD = 0;
unsigned int var_ADDC = 0;
unsigned int var_ADD5 = 0;
unsigned int var_ADD4 = 0;
unsigned int var_ADD6 = 0;
unsigned int var_ADD8 = 0;
unsigned int var_ADD7 = 0;
unsigned int var_ADDE = 0;
long var_ADF6 = 0;
long var_ADF4 = 0;
long var_ADFC = 0;
long var_ADFA = 0;
long var_ADFE = 0;
long var_ADF8 = 0;
// ebss-end


void task1(void)
{
    unsigned int s3;
    while (var_A838 != 127) {
        os_wait(0);
    }
    for (;;) {
        s3 = os_wait(0);
        if ((s3 & 2) || (s3 & 4)) {
            if ((s3 & 2)) {
                if (var_A6AF < 10) {
                    var_A6AF += 2;
                }
            } else if ((s3 & 4) && var_A6AF != 0) {
                var_A6AF--;
            }
            if (var_A6AC == 1) {
                var_A795 = sub_3F1CF1(var_A848, var_A7DC);
                var_A795 = sub_3F1B9D((long)var_A7FE * 10, var_A795, var_A7FF);
                if (var_A7D4 == 1 && var_A73D == 1 && var_A795 > 1000) {
                    var_A795 -= (unsigned int)(20 * (unsigned long)fabs((float)var_A89A) / 50000);
                }
                var_A81D = sub_3F1D94(var_A86C, var_A7DC);
                var_A7F3 = sub_3F1D30(var_A8D4, var_A7DC);
                var_A798 = sub_3F1D94(var_A882, var_A7E0);
                var_A7EA = sub_3F1DA4(var_A8B6, var_A7DC);
                sub_3ED706();
                sub_3F1C5F();
                sub_3ED5EB();
                var_AC58 = 0;
                if (var_A795 >= 2300) {
                    var_A6A3 = var_A795 - 2300;
                } else {
                    var_A6A3 = 2300 - var_A795;
                }
                if (var_A6A3 <= 0) {
                    var_A6A3 = 0;
                } else if (var_A6A3 >= 500) {
                    var_A6A3 = 500;
                }
                var_A6A2 = var_A6A3 / 10;
                if (var_A6A2 >= 50) {
                    var_A6A2 = 50;
                } else if (var_A6A2 == 0) {
                    var_A6A2 = 0;
                }
                if (var_A795 >= 2300) {
                    var_A6A0 = c_3EAFE8[var_A6A2];
                } else {
                    var_A6A0 = c_3EAFB5[var_A6A2];
                }
            } else {
                var_AFB4 = 0;
                var_A756 = 1;
                var_A795 = 0;
                var_A798 = 0;
                var_A7E6 = 0;
                var_A6AE = 0;
                var_A6AA = 0;
                var_A6A9 = 0;
            }
            var_A793 = sub_3F1CF1(var_A858, var_A7DC);
            var_A792 = sub_3F1CF1(var_A856, var_A7DC);
            var_A782 = sub_3F1D30(var_A8D8, var_A7DC);
            var_A782 = sub_3F1B9D((long)var_A7F8 * 100, var_A782, var_A7F9);
            var_A799 = sub_3F1CF1(var_A852, var_A7DC);
            var_A7A4 = var_A799;
            var_A799 = sub_3F1B9D((long)var_A82E * 100, var_A799, var_A830);
            var_A79E = sub_3F1CF1(var_A84E, var_A7DC);
            var_A7A3 = var_A79E;
            var_A79E = sub_3F1B9D((long)var_A83F * 100, var_A79E, var_A840);
            var_A79B = sub_3F1DA4(var_A850, var_A7DC);
            if (var_A7CF != 0 && var_A7CF <= 4) {
                if (var_A79B > 0) {
                    var_A79B = 0;
                }
            } else if (var_A7CF == 5) {
                if (var_A79B < 0) {
                    var_A79B = 0;
                }
            } else {
                var_A79B = 0;
            }
            var_A88A = (long)var_A79B * var_A7AD / 100;
            if (var_A6AC == 1) {
                var_A8A2 = (long)var_A795 * var_A782 / 100;
            } else {
                var_A8A2 = (long)var_A793 * var_A782 / 100;
            }
            if (var_A7DC != 0) {
                var_A854 = var_A85C / (long)var_A7DC / 100;
                var_A854 = sub_3F1BB0(var_A854, var_A805, (long)var_A804 * 10);
            }
            if ((unsigned long)fabs((float)var_A8A2) > (unsigned long)fabs((float)var_A854)) {
                var_A8A0 = (long)sub_3F1CF1(var_A8A2 * var_A8A2 - var_A854 * var_A854, 1);
            } else {
                var_A8A0 = 0;
            }
            if (var_A7CF != 0 && var_A7CF <= 4) {
                var_A79D = 970 * var_A88A / var_A7B2;
            } else if (var_A7CF == 5) {
                var_A79D = 1140 * var_A88A / var_A7B2;
            } else {
                var_A79D = 1000 * var_A88A / var_A7B2;
            }
            var_A79C = (long)var_A79D * var_A7B2 / 10000;
            if (var_AC56 < 50) {
                var_AC56++;
                var_ACA0 += (long)var_A79C;
            } else {
                var_A79F = var_ACA0 / (long)var_AC56;
                var_ACA0 = 0;
                var_AC56 = 0;
            }
            if (var_A82A < 50) {
                var_A89C += var_A854;
                var_A8AC += var_A8A2;
                var_A82A++;
            } else {
                var_A89A = var_A89C / (long)var_A82A;
                var_A898 = var_A8AC / var_A82A;
                if (var_A898 > (unsigned long)fabs((float)var_A89A)) {
                    var_A89E = (long)sub_3F1CF1(var_A898 * var_A898 - var_A89A * var_A89A, 1);
                } else {
                    var_A89E = 0;
                    var_A898 = (unsigned long)fabs((float)var_A89A) + 5;
                }
                if ((unsigned long)fabs((float)var_A89A) > 1500) {
                    var_A6F0 = 0;
                }
                var_A828 = (100 * (unsigned long)fabs((float)var_A89A) + 15000) / var_A85E;
                if (var_A828 > 100) {
                    var_A828 = 100;
                }
                var_A829 = (100 * (unsigned long)fabs((float)var_A89A) + 15000) / 50000;
                if (var_A829 > 100) {
                    var_A829 = 100;
                }
                var_A89C = 0;
                var_A8AC = 0;
                var_A82A = 0;
            }
        } else if ((s3 & 1)) {
            var_AC58++;
            if (var_AC58 == 1) {
                var_AC58 = 0;
                var_A6AC = 0;
                var_A6AF = 0;
                var_A795 = 0;
                var_A798 = 0;
                var_A792 = 0;
                var_A782 = 0;
                var_A7E6 = 0;
                var_A799 = 0;
                var_A79E = 0;
                var_A6AA = 0;
                var_A6AE = 0;
                var_A6A9 = 0;
                sub_3EDBFE();
            }
        }
        if (var_A7D4 != 1) {
            sub_3EDBFE();
        }
        sub_3F1BC5();
        sub_3F1C12();
        if (var_A7E7 == 4) {
            sub_3ECEA0();
        }
        if (var_AC55 < 5) {
            var_AC55++;
        }
        if (var_AC55 == 5) {
            sub_3ED29D();
            sub_3ED054();
            sub_3EDA01();
            sub_3ECE17();
            sub_3EDB03();
            if ((var_A7D1 & 8)) {
                sub_3F1E1B(0x20000);
            }
        }
        os_tcb[1].count = 0;
        os_tcb[1].period = 25;
    }
}

void sub_3EDFC4(void)
{
    if (var_A6CF == 3) {
        var_A6C0 = var_AFB7 << 1;
        var_A6BF = var_AFD2 << 1;
        var_A6FC = var_AFB7 << 1;
        var_A6DF = var_AFD2 << 1;
    } else {
        var_A6C0 = var_AFB7;
        var_A6BF = var_AFD2;
        var_A6FC = var_AFB7;
        var_A6DF = var_AFD2;
    }
    var_A752 = var_A6FC;
    var_A6E1 = var_A6DF;
}

void sub_3EE00B(void)
{
    var_ADFA = var_ADFC;
    if (var_ADFC > (long)var_ADCB + var_ADF8) {
        var_ADEE = 0;
        if (var_ADD4 != 0) {
            var_ADD4--;
        }
        if (var_ADD4 > 1) {
            var_ADD4 = 1;
        }
    } else if (var_ADF8 > (long)var_ADCB + var_ADFC) {
        var_ADEE = 0;
        if (var_ADD4 < 3) {
            var_ADD4++;
        }
        if (var_ADD4 < 2) {
            var_ADD4 = 2;
        }
    } else {
        var_ADEE++;
        if (var_ADEE > 3) {
            var_ADEE = 0;
            var_ADD4 = 3;
        }
    }
    if (var_A6CF != 3) {
        if (var_A799 < var_A7A1 + 30 && var_A7D7 > var_ADE8) {
            var_ADD4 = 0;
            var_A6D5 = var_A6D3 + 5;
            var_ADC8 = 30;
        }
    } else if (var_A799 + var_A79E < var_A7A1 + var_A7A0 + 40 && var_A7D7 > var_ADE8) {
        var_ADD4 = 0;
        var_A6D5 = var_A6D3 + 5;
        var_ADC8 = 30;
    }
    if (var_ADD4 == 0 || var_ADD4 == 3) {
        var_ADF8 = var_ADFC;
    }
    if (var_A74F != (long)var_ADEB) {
        var_ADEB = var_A74F;
        var_ADD4 = 0;
        var_ADF8 = 0;
    }
    if (var_ADD4 == 3) {
        var_ADD4 = 2;
        if (var_ADD1 > 10) {
            var_ADD1 = 580;
        }
        if (var_A6D3 < var_A6D5) {
            if (var_A6D8 == 0) {
                var_A6D5 = var_A7D7;
                var_A6D3 = var_A7D7 + var_ADC8;
                if (var_ADF2 == 2) {
                    var_A6D3 = var_A7D7 + var_ADC8 * 3;
                }
            } else if (var_A6D8 == 1) {
                var_A6D5 = var_A79A;
                var_A6D3 = var_A79A + var_ADC8;
                if (var_ADF2 == 2) {
                    var_A6D3 = var_A79A + var_ADC8 * 3;
                }
            }
            var_ADF2 = 1;
        } else {
            if (var_A6D8 == 0) {
                var_A6D5 = var_A7D7;
                if (var_A6D3 > var_A7DF + var_ADC8) {
                    var_A6D3 = var_A7D7 - var_ADC8;
                    if (var_ADF2 == 1) {
                        var_A6D3 = var_A7D7 - var_ADC8 * 3;
                    }
                } else {
                    var_A6D3 = var_A7DF + (var_ADC8 >> 1);
                }
            } else if (var_A6D8 == 1) {
                var_A6D5 = var_A79A;
                if (var_A6D3 > var_A7DF + var_ADC8) {
                    var_A6D3 = var_A79A - var_ADC8;
                    if (var_ADF2 == 1) {
                        var_A6D3 = var_A79A - var_ADC8 * 3;
                    }
                } else {
                    var_A6D3 = var_A7DF + (var_ADC8 >> 1);
                }
            }
            var_ADF2 = 2;
        }
    } else if (var_ADD4 == 0) {
        var_ADD4 = 1;
        if (var_A6D3 <= var_A6D5) {
            if (var_A6D8 == 0) {
                var_A6D5 = var_A7D7;
                if (var_A6D3 > var_A7DF + var_ADC8) {
                    var_A6D3 = var_A7D7 - var_ADC8;
                } else {
                    var_A6D3 = var_A7DF + (var_ADC8 >> 1);
                }
            } else if (var_A6D8 == 1) {
                var_A6D5 = var_A79A;
                if (var_A6D3 > var_A7DF + var_ADC8) {
                    var_A6D3 = var_A79A - var_ADC8;
                } else {
                    var_A6D3 = var_A7DF + (var_ADC8 >> 1);
                }
            }
            var_ADF2 = 3;
        } else {
            if (var_A6D8 == 0) {
                var_A6D5 = var_A7D7;
                var_A6D3 = var_A7D7 + var_ADC8;
            } else if (var_A6D8 == 1) {
                var_A6D5 = var_A79A;
                var_A6D3 = var_A79A + var_ADC8;
            }
            var_ADF2 = 4;
        }
    }
}

void sub_3EE1E4(void)
{
    var_ADFE = var_ADF4;
    if (var_ADF4 > (long)var_ADCF + var_ADF6) {
        var_ADDA = 0;
        if (var_ADE9 != 0) {
            var_ADE9--;
        }
        if (var_ADE9 > 1) {
            var_ADE9 = 1;
        }
    } else if (var_ADF6 > (long)var_ADCF + var_ADF4) {
        var_ADDA = 0;
        if (var_ADE9 < 3) {
            var_ADE9++;
        }
        if (var_ADE9 < 2) {
            var_ADE9 = 2;
        }
    } else {
        var_ADDA++;
        if (var_ADDA > 3) {
            var_ADDA = 0;
            var_ADE9 = 3;
        }
    }
    if (var_A6CF != 3) {
        if (var_A79E < var_A7A0 + 30 && var_A7AE > var_ADF0) {
            var_ADE9 = 0;
            var_A6D0 = var_A6D6 + 5;
            var_ADCE = 30;
        }
    } else if (var_A799 + var_A79E < var_A7A1 + var_A7A0 + 40 && var_A7AE > var_ADF0) {
        var_ADE9 = 0;
        var_A6D0 = var_A6D6 + 5;
        var_ADCE = 30;
    }
    if (var_ADE9 == 0 || var_ADE9 == 3) {
        var_ADF6 = var_ADF4;
    }
    if (var_A75A != (long)var_ADED) {
        var_ADED = var_A75A;
        var_ADE9 = 0;
        var_ADF6 = 0;
    }
    if (var_ADE9 == 3) {
        var_ADE9 = 2;
        if (var_ADCD > 10) {
            var_ADCD = 580;
        }
        if (var_A6D6 < var_A6D0) {
            if (var_A6D7 == 0) {
                var_A6D0 = var_A7AE;
                var_A6D6 = var_A7AE + var_ADCE;
                if (var_ADF1 == 2) {
                    var_A6D6 = var_A7AE + var_ADCE * 3;
                }
            } else if (var_A6D7 == 1) {
                var_A6D0 = var_A79A;
                var_A6D6 = var_A79A + var_ADCE;
                if (var_ADF1 == 2) {
                    var_A6D6 = var_A79A + var_ADCE * 3;
                }
            }
            var_ADF1 = 1;
        } else {
            if (var_A6D7 == 0) {
                var_A6D0 = var_A7AE;
                if (var_A6D6 > var_A7DF + var_ADCE) {
                    var_A6D6 = var_A7AE - var_ADCE;
                    if (var_ADF1 == 1) {
                        var_A6D6 = var_A7AE - var_ADCE * 3;
                    }
                } else {
                    var_A6D6 = var_A7DF + (var_ADCE >> 1);
                }
            } else if (var_A6D7 == 1) {
                var_A6D0 = var_A79A;
                if (var_A6D6 > var_A7DF + var_ADCE) {
                    var_A6D6 = var_A79A - var_ADCE;
                    if (var_ADF1 == 1) {
                        var_A6D6 = var_A79A - var_ADCE * 3;
                    }
                } else {
                    var_A6D6 = var_A7DF + (var_ADCE >> 1);
                }
            }
            var_ADF1 = 2;
        }
    } else if (var_ADE9 == 0) {
        var_ADE9 = 1;
        if (var_A6D6 <= var_A6D0) {
            if (var_A6D7 == 0) {
                var_A6D0 = var_A7AE;
                if (var_A6D6 > var_A7DF + var_ADCE) {
                    var_A6D6 = var_A7AE - var_ADCE;
                } else {
                    var_A6D6 = var_A7DF + (var_ADCE >> 1);
                }
            } else if (var_A6D7 == 1) {
                var_A6D0 = var_A79A;
                if (var_A6D6 > var_A7DF + var_ADCE) {
                    var_A6D6 = var_A79A - var_ADCE;
                } else {
                    var_A6D6 = var_A7DF + (var_ADCE >> 1);
                }
            }
            var_ADF1 = 3;
        } else {
            if (var_A6D7 == 0) {
                var_A6D0 = var_A7AE;
                var_A6D6 = var_A7AE + var_ADCE;
            } else if (var_A6D7 == 1) {
                var_A6D0 = var_A79A;
                var_A6D6 = var_A79A + var_ADCE;
            }
            var_ADF1 = 4;
        }
    }
}

void sub_3EE3BD(void)
{
    var_ADCA = 0;
    var_ADFC = 0;
    var_ADF8 = 0;
    var_ADD4 = 0;
    var_ADF2 = 0;
}

void sub_3EE3C6(void)
{
    var_ADD0 = 0;
    var_ADF4 = 0;
    var_ADF6 = 0;
    var_ADE9 = 0;
    var_ADF1 = 0;
}

void sub_3EE3CF(void)
{
    int s1;
    unsigned int s2;
    s2 = 0;
    if (var_A7E7 == 7 && (var_A85E == 46000 || var_A8CA == 46000)) {
        s1 = 250;
        s2 = 1;
    } else {
        s1 = 0;
        s2 = 0;
    }
    if ((((long)var_A6C8 << 10 >> 10 < var_A799 || var_A79A > var_A6D1 + 200 || (unsigned long)fabs((float)var_A854) > (var_A8B2 << 10) >> 10 || (var_A8CA < (unsigned long)s1 + var_A8A2 && var_A750 != 0 && s2 != 0) || var_A85E < (unsigned long)fabs((float)var_A854) + s1) && ((var_A6C9 == 2 && var_A696 <= 0) || (var_A73D == 0 && var_A776 == 1))) || var_A762 == 1) {
        if ((long)var_A6C8 << 10 >> 10 < var_A799 || var_A79A > var_A6D1 + 200 || var_A762 == 1) {
            var_ADEA = 1;
        }
        if ((unsigned long)fabs((float)var_A854) > (var_A8B2 << 10) >> 10 || (var_A8CA < (unsigned long)s1 + var_A8A2 && var_A750 != 0 && s2 != 0) || var_A85E < (unsigned long)fabs((float)var_A854) + s1) {
            var_A6C7 = 1;
        }
        if (var_A6D8 == 0) {
            var_A6D5 = var_A7D7;
            if (var_ADEA == 1) {
                var_A6D3 = var_A7D7 + (var_ADEC << 1);
            } else if (var_A72A == 1) {
                var_A6D3 += 5;
            } else {
                var_A6D3 = var_A7D7 + var_ADEC;
            }
        } else if (var_A6D8 == 1) {
            var_A6D5 = var_A79A;
            if (var_ADEA == 1) {
                var_A6D3 = var_A79A + (var_ADEC << 1);
            } else {
                var_A6D3 = var_A79A + var_ADEC;
            }
        }
        sub_3EE3BD();
        var_ADD1 = 580;
    } else {
        if (var_ADEA == 1 || var_A6C7 == 1) {
            if (var_A6D8 == 0) {
                var_A6D5 = var_A7D7;
                var_A6D3 = var_A6D5 - var_ADEC;
            } else if (var_A6D8 == 1) {
                var_A6D5 = var_A79A;
                var_A6D3 = var_A6D5 - var_ADEC;
            }
            sub_3EE3BD();
        }
        var_ADEA = 0;
        var_A6C7 = 0;
    }
    if (var_ADCA < 15) {
        var_ADCA++;
        if (var_ADCA + 7 >= 15) {
            if (var_A6CF == 3) {
                var_ADFC = var_ADFC + var_A85A + var_A844;
            } else {
                var_ADFC += var_A85A;
            }
        }
    } else {
        var_ADC8 = var_ADC9 / (var_ADD1 + 20);
        if (var_ADC8 < 15) {
            var_ADC8 = 15;
        }
        if (var_ADC8 > 50) {
            var_ADC8 = 50;
        }
        if (var_ADD1 < 580) {
            var_ADD1 += 2;
        }
        var_ADCB = 10;
        if (var_A6C7 == 0 && var_ADEA == 0) {
            sub_3EE00B();
        } else {
            var_ADD4 = 1;
        }
        var_ADCA = 0;
        var_ADFC = 0;
    }
    if (var_A6D8 == 0) {
        var_A6D3 = sub_3F1B7E(var_A7D7 - 50, var_A6D3, var_ADC9 + 30);
    } else if (var_A6D8 == 1) {
        var_A6D3 = sub_3F1B7E(var_A79A - 50, var_A6D3, var_ADC9 + 100);
        var_A6D3 = sub_3F1B7E(var_A79A - 50, var_A6D3, var_A7D7 + 130);
    }
}

void sub_3EE59F(void)
{
    int s1;
    unsigned int s2;
    s2 = 0;
    if (var_A7E7 == 7 && (var_A85E == 46000 || var_A8CA == 46000)) {
        s1 = 250;
        s2 = 1;
    } else {
        s1 = 0;
        s2 = 0;
    }
    if ((((long)var_A6C8 << 10 >> 10 < var_A79E || var_A79A > var_A6D1 + 200 || (unsigned long)fabs((float)var_A854) > (var_A8B2 << 10) >> 10 || (var_A8CA < (unsigned long)s1 + var_A8A2 && var_A750 != 0 && s2 != 0) || var_A85E < (unsigned long)fabs((float)var_A854) + s1) && ((var_A6C9 == 2 && var_A696 <= 0) || (var_A73D == 0 && var_A776 == 1))) || var_A762 == 1) {
        if ((long)var_A6C8 << 10 >> 10 < var_A79E || var_A79A > var_A6D1 + 200 || var_A762 == 1) {
            var_ADE5 = 1;
        }
        if ((unsigned long)fabs((float)var_A854) > (var_A8B2 << 10) >> 10 || (var_A8CA < (unsigned long)s1 + var_A8A2 && var_A750 != 0 && s2 != 0) || var_A85E < (unsigned long)fabs((float)var_A854) + s1) {
            var_A6C7 = 1;
        }
        if (var_A6D7 == 0) {
            var_A6D0 = var_A7AE;
            if (var_ADE5 == 1) {
                var_A6D6 = var_A7AE + (var_ADEC << 1);
            } else if (var_A72A == 1) {
                var_A6D6 += 5;
            } else {
                var_A6D6 = var_A7AE + var_ADEC;
            }
        } else if (var_A6D7 == 1) {
            var_A6D0 = var_A79A;
            if (var_ADE5 == 1) {
                var_A6D6 = var_A79A + (var_ADEC << 1);
            } else {
                var_A6D6 = var_A79A + var_ADEC;
            }
        }
        sub_3EE3C6();
        var_ADCD = 580;
    } else {
        if (var_ADE5 == 1 || var_A6C7 == 1) {
            if (var_A6D7 == 0) {
                var_A6D0 = var_A7AE;
                var_A6D6 = var_A6D0 - var_ADEC;
            } else if (var_A6D7 == 1) {
                var_A6D0 = var_A79A;
                var_A6D6 = var_A6D0 - var_ADEC;
            }
            sub_3EE3C6();
        }
        var_ADE5 = 0;
        var_A6C7 = 0;
    }
    if (var_ADD0 < 15) {
        var_ADD0++;
        if (var_ADD0 + 7 >= 15) {
            if (var_A6CF == 3) {
                var_ADF4 = var_ADF4 + var_A85A + var_A844;
            } else {
                var_ADF4 += var_A844;
            }
        }
    } else {
        var_ADCE = var_ADD3 / (var_ADCD + 20);
        if (var_ADCE < 15) {
            var_ADCE = 15;
        }
        if (var_ADCE > 50) {
            var_ADCE = 50;
        }
        if (var_ADCD < 580) {
            var_ADCD += 2;
        }
        var_ADCF = 10;
        if (var_A6C7 == 0 && var_ADE5 == 0) {
            sub_3EE1E4();
        } else {
            var_ADE9 = 1;
        }
        var_ADD0 = 0;
        var_ADF4 = 0;
    }
    if (var_A6D7 == 0) {
        var_A6D6 = sub_3F1B7E(var_A7AE - 50, var_A6D6, var_ADD3 + 30);
    } else if (var_A6D7 == 1) {
        var_A6D6 = sub_3F1B7E(var_A79A - 50, var_A6D6, var_ADD3 + 100);
        var_A6D6 = sub_3F1B7E(var_A79A - 50, var_A6D6, var_A7AE + 130);
    }
}

void sub_3EE76F(void)
{
    if (var_A73D == 0 && var_A7D4 == 1) {
        if (var_A6D3 > var_A6D6) {
            var_ADD5 = var_A6D3 + 100;
        } else {
            var_ADD5 = var_A6D6 + 100;
        }
        if (var_ADD5 < var_A6DC) {
            var_ADD5 = var_A6DC;
        }
        var_A6D1 = var_ADD5;
    } else {
        if (var_A6CF != (long)var_ADDB) {
            var_ADD9 = 0;
        }
        if (var_A6DC < var_A825) {
            var_ADD6 = var_A825 - var_A6DC;
            if (var_ADD6 > 200) {
                var_ADD6 = 200;
            }
        } else {
            var_ADD6 = 0;
        }
        if (var_ADD9 == 1) {
            if (var_ADE1 >= 3) {
                var_ADE1 -= 3;
            }
            if (var_ADE1 < 3) {
                var_ADE1 = 0;
            }
        } else {
            var_ADE1 = 0;
        }
        if (var_A6CF == 1) {
            if (var_A74F == 0) {
                if (var_A6D3 >= var_A6DC - 70) {
                    var_A6D1 = var_A6D3;
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    sub_3EE3BD();
                    sub_3EE3C6();
                    var_A6D1 = var_A6DC + var_ADE1;
                    if (var_AFB7 > var_A6C0 - 75) {
                        var_A6C0 = var_AFB7 + 75;
                    }
                }
                var_A6FC = ((unsigned long)var_A7A4 << 10) / 827;
                var_A752 = ((unsigned long)var_A7A4 << 10) / 827;
                var_A6DF = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6E1 = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6FA = 0;
                var_A6ED = 0;
                var_A6F9 = 0;
                var_A6E8 = 0;
            } else if (var_A6D3 < var_A6DC + var_ADE1 && var_A6DA == 0) {
                var_A6D1 = var_A6DC + var_ADE1;
            } else {
                var_A6DA = 0;
                var_A6D1 = var_A6D3;
            }
        } else if (var_A6CF == 2) {
            if (var_A75A == 0) {
                if (var_A6D6 >= var_A6DC - 70) {
                    var_A6D1 = var_A6D6;
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    sub_3EE3BD();
                    sub_3EE3C6();
                    var_A6D1 = var_A6DC + var_ADE1;
                    if (var_AFD2 > var_A6BF - 75) {
                        var_A6BF = var_AFD2 + 75;
                    }
                }
                var_A6FC = ((unsigned long)var_A7A4 << 10) / 827;
                var_A752 = ((unsigned long)var_A7A4 << 10) / 827;
                var_A6DF = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6E1 = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6FA = 0;
                var_A6ED = 0;
                var_A6F9 = 0;
                var_A6E8 = 0;
            } else if (var_A6D6 < var_A6DC + var_ADE1 && var_A6D9 == 0) {
                var_A6D1 = var_A6DC + var_ADE1;
            } else {
                var_A6D9 = 0;
                var_A6D1 = var_A6D6;
            }
        } else if (var_A6CF == 3) {
            if (var_A6D2 == 1) {
                if (var_A74F == 0 && var_A75A == 0) {
                    if (var_A6D3 >= var_A6DC - 70) {
                        var_A6D1 = var_A6D3;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        var_A6D1 = var_A6DC + var_ADE1;
                        if (var_A6C0 - 150 < var_AFB7 << 1) {
                            var_A6C0 = (var_AFB7 << 1) + 150;
                        }
                    }
                    var_A6FC = (long)(unsigned int)(((unsigned long)var_A7A4 << 10) / 827) << 1;
                    var_A752 = (long)(unsigned int)(((unsigned long)var_A7A4 << 10) / 827) << 1;
                    var_A6DF = (long)(unsigned int)(((unsigned long)var_A7A3 << 10) / 827) << 1;
                    var_A6E1 = (long)(unsigned int)(((unsigned long)var_A7A3 << 10) / 827) << 1;
                    var_A6FA = 0;
                    var_A6ED = 0;
                    var_A6F9 = 0;
                    var_A6E8 = 0;
                } else if (var_A6D3 < var_A6DC + var_ADE1 && var_A6DA == 0) {
                    var_A6D1 = var_A6DC + var_ADE1;
                } else {
                    var_A6DA = 0;
                    var_A6D1 = var_A6D3;
                }
            } else if (var_A6D2 == 2) {
                if (var_A74F == 0 && var_A75A == 0) {
                    if (var_A6D6 >= var_A6DC - 70) {
                        var_A6D1 = var_A6D6;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        var_A6D1 = var_A6DC + var_ADE1;
                        if (var_A6BF - 150 < var_AFD2 << 1) {
                            var_A6BF = (var_AFD2 << 1) + 150;
                        }
                    }
                    var_A6FC = (long)(unsigned int)(((unsigned long)var_A7A4 << 10) / 827) << 1;
                    var_A752 = (long)(unsigned int)(((unsigned long)var_A7A4 << 10) / 827) << 1;
                    var_A6DF = (long)(unsigned int)(((unsigned long)var_A7A3 << 10) / 827) << 1;
                    var_A6E1 = (long)(unsigned int)(((unsigned long)var_A7A3 << 10) / 827) << 1;
                    var_A6FA = 0;
                    var_A6ED = 0;
                    var_A6F9 = 0;
                    var_A6E8 = 0;
                } else if (var_A6D6 < var_A6DC + var_ADE1 && var_A6D9 == 0) {
                    var_A6D1 = var_A6DC + var_ADE1;
                } else {
                    var_A6D9 = 0;
                    var_A6D1 = var_A6D6;
                }
            }
        } else if (var_A6CF == 4) {
            if (var_A6D3 >= var_A6D6) {
                if (var_A74F == 0) {
                    if (var_A6D3 >= var_A6DC - 70) {
                        var_A6D1 = var_A6D3;
                        var_ADD9 = 0;
                    } else {
                        var_ADD9 = 1;
                        var_ADE1 = var_ADD6;
                        var_A6D1 = var_A6DC + var_ADE1;
                        var_A6D5 = var_A7D7;
                        if (var_A79A <= var_A7D7 + var_A6D3) {
                            var_A6D3 = var_A7D7 + var_A6D3 - var_A79A;
                        }
                        if (var_AFB7 > var_A6C0 - 75) {
                            var_A6C0 = var_AFB7 + 75;
                        }
                    }
                    var_A6FC = ((unsigned long)var_A7A4 << 10) / 827;
                    var_A752 = ((unsigned long)var_A7A4 << 10) / 827;
                    var_A6FA = 0;
                    var_A6F9 = 0;
                } else if (var_A6D3 < var_A6DC + var_ADE1 && var_A6DA == 0) {
                    var_A6D1 = var_A6DC + var_ADE1;
                } else {
                    var_A6DA = 0;
                    var_A6D5 = var_A79A;
                    if (var_A7D7 <= var_A79A + var_A6D3) {
                        var_A6D3 = var_A79A + var_A6D3 - var_A7D7;
                    }
                    var_A6D1 = var_A6D3;
                }
            } else if (var_A75A == 0) {
                if (var_A6D6 >= var_A6DC - 70) {
                    var_A6D1 = var_A6D6;
                    var_ADD9 = 0;
                } else {
                    var_ADD9 = 1;
                    var_ADE1 = var_ADD6;
                    var_A6D1 = var_A6DC + var_ADE1;
                    var_A6D0 = var_A7AE;
                    if (var_A79A <= var_A7AE + var_A6D6) {
                        var_A6D6 = var_A7AE + var_A6D6 - var_A79A;
                    }
                    if (var_AFD2 > var_A6BF - 75) {
                        var_A6BF = var_AFD2 + 75;
                    }
                }
                var_A6DF = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6E1 = ((unsigned long)var_A7A3 << 10) / 827;
                var_A6ED = 0;
                var_A6E8 = 0;
            } else if (var_A6D6 < var_A6DC + var_ADE1 && var_A6D9 == 0) {
                var_A6D1 = var_A6DC + var_ADE1;
            } else {
                var_A6D9 = 0;
                var_A6D0 = var_A79A;
                if (var_A7AE <= var_A79A + var_A6D6) {
                    var_A6D6 = var_A79A + var_A6D6 - var_A7AE;
                }
                var_A6D1 = var_A6D6;
            }
        }
        var_ADDB = var_A6CF;
    }
    if (var_A6D1 > var_A825) {
        var_A6D1 = var_A825;
    }
}

void sub_3EEBC4(void)
{
    if (var_ADE2 < 6000) {
        var_ADE2++;
    } else {
        var_ADE2 = 0;
        var_ADD7 = 0;
        var_ADE3 = 0;
    }
    if (var_A6CF == 1) {
        var_A6D8 = 0;
        var_A6D7 = 0;
        if (var_A6D3 < var_A6D1) {
            var_A74F = 1;
            var_A6EF = 0;
        } else if (var_A6D3 >= var_A6D1) {
            var_A74F = 0;
            var_A6EF = 1;
        } else {
            var_A6EF = 0;
            var_A74F = 0;
        }
        var_A75A = 0;
        if (var_A74F != (long)var_ADD8) {
            if (var_ADD7 < 10) {
                var_ADD7++;
            }
            if (var_ADD7 > 7) {
                var_ADD7 = 0;
                if (var_A6C4 == 0) {
                    var_A6C4 = 150;
                } else {
                    var_A6C4 = 0;
                }
            }
        }
        var_ADD8 = var_A74F;
    } else if (var_A6CF == 2) {
        var_A6D8 = 0;
        var_A6D7 = 0;
        if (var_A6D6 < var_A6D1) {
            var_A75A = 1;
            var_A6EF = 0;
        } else if (var_A6D6 >= var_A6D1) {
            var_A75A = 0;
            var_A6EF = 2;
        } else {
            var_A6EF = 0;
            var_A75A = 0;
        }
        var_A74F = 0;
        if (var_A75A != (long)var_ADE0) {
            if (var_ADE3 < 10) {
                var_ADE3++;
            }
            if (var_ADE3 > 7) {
                var_ADE3 = 0;
                if (var_A6C4 == 0) {
                    var_A6C4 = 150;
                } else {
                    var_A6C4 = 0;
                }
            }
        }
        var_ADE0 = var_A75A;
    } else if (var_A6CF == 4) {
        if (var_A6D3 < var_A6D1) {
            var_A74F = 1;
            var_A6D8 = 0;
        } else if (var_A6D3 >= var_A6D1) {
            var_A74F = 0;
            var_A6D8 = 1;
        } else {
            var_A74F = 0;
        }
        if (var_A6D6 < var_A6D1) {
            var_A75A = 1;
            var_A6D7 = 0;
        } else if (var_A6D6 >= var_A6D1) {
            var_A75A = 0;
            var_A6D7 = 1;
        } else {
            var_A75A = 0;
        }
        if (var_A6D3 >= var_A6D6) {
            var_A6D7 = 0;
        } else {
            var_A6D8 = 0;
        }
        var_A6EF = 0;
        if (var_A74F == 1 && var_A75A == 1) {
            var_ADD8 = 1;
        } else {
            var_ADD8 = 0;
        }
        if (var_ADD8 != (long)var_ADE0) {
            if (var_ADE3 < 10) {
                var_ADE3++;
            }
            if (var_ADE3 > 7) {
                var_ADE3 = 0;
                if (var_A6C4 == 0) {
                    var_A6C4 = 150;
                } else {
                    var_A6C4 = 0;
                }
            }
        }
        var_ADE0 = var_ADD8;
    } else if (var_A6CF == 3) {
        var_A6D8 = 0;
        var_A6D7 = 0;
        if (var_A6D2 == 1) {
            if (var_A6D3 < var_A6D1) {
                var_A74F = 1;
                var_A6EF = 0;
            } else if (var_A6D3 >= var_A6D1) {
                var_A74F = 0;
                var_A6EF = 1;
            } else {
                var_A6EF = 0;
                var_A74F = 0;
            }
            if (var_A74F == 1) {
                var_A75A = 1;
            } else {
                var_A75A = 0;
            }
            if (var_A74F != (long)var_ADD8) {
                if (var_ADD7 < 10) {
                    var_ADD7++;
                }
                if (var_ADD7 > 7) {
                    var_ADD7 = 0;
                    if (var_A6C4 == 0) {
                        var_A6C4 = 150;
                    } else {
                        var_A6C4 = 0;
                    }
                }
            }
            var_ADD8 = var_A74F;
        } else if (var_A6D2 == 2) {
            if (var_A6D6 < var_A6D1) {
                var_A75A = 1;
                var_A6EF = 0;
            } else if (var_A6D6 >= var_A6D1) {
                var_A75A = 0;
                var_A6EF = 2;
            } else {
                var_A6EF = 0;
                var_A75A = 0;
            }
            if (var_A75A == 1) {
                var_A74F = 1;
            } else {
                var_A74F = 0;
            }
            if (var_A75A != (long)var_ADE0) {
                if (var_ADE3 < 10) {
                    var_ADE3++;
                }
                if (var_ADE3 > 7) {
                    var_ADE3 = 0;
                    if (var_A6C4 == 0) {
                        var_A6C4 = 150;
                    } else {
                        var_A6C4 = 0;
                    }
                }
            }
            var_ADE0 = var_A75A;
        }
    }
}

void sub_3EED87(void)
{
    if (var_A7D7 > var_A7DF - 100 && var_A7AE > var_A7DF - 100) {
        var_A6C3 = 4;
        if (var_A6C6 < 20) {
            sub_3EDA01();
            var_A6DD = 2;
            var_A6CF = 2;
        } else if (var_A6CF < 3 && var_A73D == 1) {
            var_A6DE = 1;
            var_A6DD = 3;
            var_A6CF = 3;
            var_A6D4 = 0;
        }
    } else if (var_A7D7 > var_A7DF - 100) {
        if (var_A6CF >= 3 && var_A73D == 1) {
            var_A6DE = 1;
        }
        var_A6DD = 3;
        var_A6CF = 1;
        var_A6D4 = 0;
        var_A6C6 = 0;
        var_A6C3 = 0;
    } else if (var_A7AE > var_A7DF - 100) {
        if (var_A6CF >= 3 && var_A73D == 1) {
            var_A6DE = 1;
        }
        var_A6DD = 3;
        var_A6CF = 2;
        var_A6D4 = 0;
        var_A6C6 = 0;
        var_A6C3 = 0;
    } else {
        var_A6DD = 1;
        var_A6CF = 0;
        var_A6D4 = 0;
        var_A6C6 = 0;
        var_A6C3 = 0;
    }
    if (var_A78E == 0 && var_A7C4 != 0) {
        if (var_A73D == 0) {
            return;
        } else if (var_A6DD == 2) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(var_A7D7 - var_A7AE - var_ADE4)) > 90) {
                if (var_A6D4 < 10) {
                    var_A6D4++;
                } else {
                    var_A6CF = 4;
                    var_A6DE = 1;
                    var_A6C6 = 20;
                    var_A6DD = 3;
                    var_A6D4 = 0;
                }
            } else {
                var_A6D4 = 0;
            }
        } else if (var_A6DD == 3 && var_A6CF == 3) {
            if ((unsigned int)(unsigned long)fabs((float)(int)(var_A7D7 - var_A7AE - var_ADE4)) > 150) {
                if (var_A6D4 < 20) {
                    var_A6D4++;
                } else {
                    var_A6CF = 4;
                    var_A6DE = 1;
                    var_A6C6 = 20;
                    var_A6DD = 3;
                }
            } else {
                var_A6D4 = 0;
            }
        } else {
            var_A6D4 = 0;
        }
    }
}

void sub_3EEEBC(void)
{
    unsigned int s1;
    unsigned int s2;
    if (var_A74E == 1) {
        var_A6C5 += 5;
        if (var_A6C5 > var_A6CB) {
            var_A6C5 = var_A6CB;
        }
    } else if (var_A74E == 2) {
        var_A6C5 = var_A6CB;
    } else {
        var_A6C5 = 200;
        var_A77F = 0;
    }
    if (var_A753 == 1) {
        var_ADDD++;
        var_ADDC++;
        if (var_A7D7 > (unsigned long)var_A825 * 85 / 100) {
            s1 = 4;
        } else {
            s1 = 2;
        }
        if (var_A7AE > (unsigned long)var_A825 * 85 / 100) {
            s2 = 4;
        } else {
            s2 = 2;
        }
        if (var_A6CF == 3) {
            if (var_A6D2 == 1) {
                s2 = s1;
            } else {
                s1 = s2;
            }
        }
        if (var_ADDD >= s1) {
            var_ADDD = 0;
            if (var_A6CF == 4) {
                var_A6C0++;
            } else {
                var_A6C0 += 2;
            }
        }
        if (var_ADDC >= s2) {
            var_ADDC = 0;
            if (var_A6CF == 4) {
                var_A6BF++;
            } else {
                var_A6BF += 2;
            }
        }
        if (var_A6C0 >= var_A6C2) {
            var_A6C0 = var_A6C2;
        }
        if (var_A6BF >= var_A6C1) {
            var_A6BF = var_A6C1;
        }
    } else {
        var_A6C0 = 0;
        var_A6BF = 0;
    }
}

void sub_3EEF5E(void)
{
    if (var_A77B == 0) {
        var_A6DE = 1;
        var_ADDF = 0;
        var_ADE7 = 0;
        var_A753 = 0;
        var_ADC9 = 0;
        var_ADD3 = 0;
        var_A6D3 = 0;
        var_A6D6 = 0;
    } else {
        if (var_A6DE == 1) {
            sub_3F21F8();
            if (var_ADDF < 10) {
                var_ADDF++;
                return;
            }
            if (var_A7AB != 0) {
                return;
            }
            var_ADDF = 0;
            var_A6D8 = 0;
            var_A6D7 = 0;
            var_ADE6 = 0;
            var_ADEF = 0;
            var_ADE7 = 0;
            var_A6DE = 2;
            var_ADD1 = 1;
            var_ADCD = 1;
            var_ADF2 = 0;
            var_ADF1 = 0;
            var_ADC9 = var_A7D7;
            var_ADD3 = var_A7AE;
            var_A6D5 = var_ADC9;
            if (var_A6D5 > 50) {
                var_A6D3 = var_A6D5 - 50;
            } else {
                var_A6D3 = 0;
            }
            var_A6D0 = var_ADD3;
            if (var_A6D0 > 50) {
                var_A6D6 = var_A6D0 - 50;
            } else {
                var_A6D6 = 0;
            }
            sub_3EDFC4();
            var_ADEC = 10;
            if (var_ADDE == 0) {
                var_ADDE = 1;
                var_ADE4 = var_A7D7 - var_A7AE;
                if (var_ADE4 > 200) {
                    var_ADE4 = 200;
                }
                if (var_ADE4 < -200) {
                    var_ADE4 = 65336;
                }
            }
            if (var_A6CF >= 3 && var_A6CF == 3) {
                if (var_A7D7 >= var_A7AE && var_A7AE > var_A7DF + 100) {
                    var_A6D2 = 2;
                } else {
                    var_A6D2 = 1;
                }
                var_A6D2 = 2;
            }
        } else {
            if (var_A6D8 == 0) {
                if (var_ADC9 < var_A7D7) {
                    var_ADC9 = var_A7D7;
                }
            } else if (var_A6D8 == 1 && var_ADC9 < var_A7D7 + 30) {
                var_ADC9 = var_A7D7 + 30;
            }
            if (var_A6D7 == 0) {
                if (var_ADD3 < var_A7AE) {
                    var_ADD3 = var_A7AE;
                }
            } else if (var_A6D7 == 1 && var_ADD3 < var_A7AE + 30) {
                var_ADD3 = var_A7AE + 30;
            }
            var_ADE8 = ((unsigned long)var_ADC9 << 3) / 10;
            var_ADF0 = ((unsigned long)var_ADD3 << 3) / 10;
            if (var_ADC9 < var_A7DF + 50) {
                var_ADC9 = var_A7DF + 50;
            }
            if (var_ADD3 < var_A7DF + 50) {
                var_ADD3 = var_A7DF + 50;
            }
            if (var_ADE8 < var_A7DF + 50) {
                var_ADE8 = var_A7DF + 50;
            }
            if (var_ADF0 < var_A7DF + 50) {
                var_ADF0 = var_A7DF + 50;
            }
            if (var_A6DE == 2) {
                var_A6DE++;
            }
            if (var_A8B2 < 7000) {
                var_ADEC = 5;
            } else {
                var_ADEC = 10;
            }
            if (var_A6CF == 1) {
                sub_3EE3CF();
            } else if (var_A6CF == 2) {
                sub_3EE59F();
            } else if (var_A6CF == 3) {
                if (var_A6D2 == 1) {
                    sub_3EE3CF();
                } else if (var_A6D2 == 2) {
                    sub_3EE59F();
                }
            } else if (var_A6CF == 4) {
                if (var_A6D8 == 1) {
                    sub_3EE59F();
                    sub_3EE3CF();
                } else if (var_A6D7 == 1) {
                    sub_3EE3CF();
                    sub_3EE59F();
                } else {
                    sub_3EE3CF();
                    sub_3EE59F();
                }
            }
        }
        sub_3EE76F();
        sub_3EEBC4();
        var_A753 = 1;
    }
}
