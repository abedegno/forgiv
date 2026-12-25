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
unsigned int var_AC34 = 0;
unsigned int var_AC31 = 0;
unsigned int var_AC30 = 0;
unsigned int var_AC33 = 0;
unsigned int var_AC32 = 0;
unsigned int var_AC25 = 0;
unsigned int var_AC24 = 0;
unsigned int var_AC27 = 1;
unsigned int var_AC26 = 1;
int var_AC21 = 1;
unsigned int var_AC20 = 0;
unsigned int var_AC23 = 0;
unsigned int var_AC22 = 0;
unsigned int var_AC2D = 0;
unsigned int var_AC2C = 0;
unsigned int var_AC2F = 0;
unsigned int var_AC2E = 0;
unsigned int var_AC29 = 0;
unsigned int var_AC28 = 0;
unsigned int var_AC2B = 0;
unsigned int var_AC2A;
unsigned int var_AC35;
unsigned long var_AC36 = 0;
unsigned long var_AC38 = 0;
unsigned long var_AC3E = 0;
long var_AC3A = 0;
unsigned long var_AC3C = 0;
// ebss-end


void sub_3EFDA8(void)
{
    var_A776 = 0;
    sub_3F03BB();
}

void sub_3EFDAE(unsigned int a1)
{
    if ((var_A768 & 8) && a1 == 5 && var_A74B != 1) {
        return;
    }
    if ((var_A768 & 4)) {
        if (a1 != 0 && a1 <= 4) {
            return;
        }
        if (var_A74B == 1 && a1 == 5) {
            return;
        } else {
            ;
        }
    }
    if (var_A7D4 != 1 && var_A7CF != (long)a1 && (var_A74A != 1 || var_A743 != 1 || var_A73D != 1 || (var_A706 & 4))) {
        sub_3F1F0B();
    }
    if (var_A749 == 1) {
        var_A7CF = a1;
    } else {
        var_A7CF = 7;
    }
    sub_3EFDA8();
}

void sub_3EFDFE(void)
{
    if (sub_3F1E38() == 0 && sub_3F1E6A() == 0) {
        if (var_A778 == 1) {
            if (var_A7CF == 0 || var_A7CF > 4) {
                sub_3EFDAE(1);
            }
            var_AC31 = 0;
            var_AC33 = 0;
            var_AC32 = 0;
            var_AC34 = 0;
            var_AC25 = 0;
        } else {
            if (var_A73D == 0) {
                if (var_A7CF == 0 || (var_AC31 != (long)var_A74A && var_A7D4 != 1)) {
                    if (var_A7B2 >= var_A748 + var_A747 && ((var_A769 == 1 && var_A713 >= var_A70F + 1) || var_A769 == 0) && var_A745 < 3) {
                        if (var_A7CF != 5) {
                            sub_3EFDAE(5);
                        }
                    } else if (var_A74A == 1 && var_A76A == 0) {
                        if (var_A7CF == 0 || var_A7CF > 4) {
                            sub_3EFDAE(1);
                        }
                    } else if (var_A7CF != 0) {
                        sub_3EFDAE(0);
                    }
                }
            } else if (var_A74B == 1) {
                if (var_A7CF == 0 || var_AC33 != (long)var_A74B || var_AC25 != (long)var_A7D4) {
                    if (var_A76A == 0) {
                        if (var_A7D4 == 1 || var_A74A == 1) {
                            if (var_A7CF == 0 || var_A7CF > 4) {
                                sub_3EFDAE(1);
                            }
                        } else if (var_A7CF != 5) {
                            sub_3EFDAE(5);
                        }
                    } else if (var_A7CF != 0) {
                        sub_3EFDAE(0);
                    }
                }
            } else if (var_A746 == 1) {
                if (var_A7CF == 0 || var_AC32 != (long)var_A746) {
                    if (var_A7B2 >= var_A748 + var_A747 && ((var_A769 == 1 && var_A713 >= var_A70F + 1) || var_A769 == 0) && var_A745 < 3) {
                        if (var_A7CF != 5) {
                            sub_3EFDAE(5);
                        }
                    } else if (var_A7CF != 0) {
                        sub_3EFDAE(0);
                    }
                }
            } else if (var_A74A == 1) {
                if (var_A76A == 0) {
                    if (var_A7CF == 0 || var_A7CF > 4) {
                        sub_3EFDAE(1);
                    }
                } else if (var_A7CF != 0) {
                    sub_3EFDAE(0);
                }
            } else if (var_A709 > 300) {
                if (var_A76A == 0) {
                    if (var_A7D4 == 1) {
                        if (var_A7CF == 0 || var_A7CF > 4) {
                            sub_3EFDAE(1);
                        }
                    } else if (var_A7CF != 5) {
                        sub_3EFDAE(5);
                    }
                } else if (var_A7CF != 0) {
                    sub_3EFDAE(0);
                }
            } else if (var_A7CF == 0 || var_AC31 != (long)var_A74A || var_AC33 != (long)var_A74B || var_AC32 != (long)var_A746 || var_AC34 != (long)var_A76E) {
                if (var_A7B2 >= var_A748 + var_A747 && ((var_A769 == 1 && var_A713 >= var_A70F + 1) || var_A769 == 0) && var_A745 < 3 && var_A76E == 1) {
                    if (var_A7CF != 5) {
                        sub_3EFDAE(5);
                    }
                } else if (var_A7CF != 0) {
                    sub_3EFDAE(0);
                }
            }
            var_AC31 = var_A74A;
            var_AC33 = var_A74B;
            var_AC32 = var_A746;
            var_AC34 = var_A76E;
            var_AC25 = var_A7D4;
        }
    }
}

void sub_3EFFD0(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    sub_3EFDA8();
}

void sub_3EFFE2(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    var_A774 = var_A772;
    var_AC3E = 0;
    if (var_A7B2 >= (unsigned int)((unsigned long)var_A772 * 80 / 100)) {
        var_A7CF = 2;
    }
}

void sub_3F0010(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    var_AC3E = 0;
    if (var_A7B2 >= var_A772 || (var_A769 == 1 && var_A713 == 100)) {
        var_A7CF = 3;
        var_A774 = var_A7B2 + 10;
    }
}

void sub_3F0040(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    var_AC3E += 1;
    if (var_A769 == 1 && var_A713 == 100 && var_AC3E > 30000) {
        var_AC3E = 0;
        var_A76A = 1;
        var_A714 = var_A713;
        sub_3EFDAE(0);
    }
    if (var_A680 > -100) {
        if (var_A779 < var_A680 - 50) {
            var_AC24++;
            if (var_AC24 > 15000) {
                var_AC24 = 0;
                var_AC3E = 0;
                if (var_A769 == 1) {
                    var_A76A = 1;
                    var_A714 = var_A713;
                    sub_3EFDAE(0);
                } else {
                    var_A7CF = 4;
                }
            }
        } else {
            var_AC24 = 0;
        }
    } else {
        var_AC24 = 0;
    }
}

void sub_3F00A8(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    var_AC3E += 1;
    if (var_AC3E > 30000) {
        var_AC3E = 0;
        var_A76A = 1;
        sub_3EFDAE(0);
    }
}

void sub_3F00CB(void)
{
    if (sub_3F1E6A() != 0) {
        sub_3EFDAE(6);
    } else if (sub_3F1E38() != 0) {
        sub_3EFDAE(0);
    }
    if (var_A7D4 == 1) {
        if (var_A769 == 1 && var_A713 <= var_A707) {
            var_A70F = var_A707;
            sub_3EFDAE(0);
        } else if (var_A7B2 < var_A748) {
            var_A70F = var_A713;
            if (var_A70F >= var_A707 + 3) {
                var_A70F = var_A707 + 3;
            }
            if (var_A70F <= var_A707) {
                var_A70F = var_A707;
            }
            if (var_A745 < 10) {
                var_A745++;
            }
            sub_3EFDAE(0);
            var_A747 += 100;
            if (var_A747 > 300) {
                var_A747 = 300;
            }
        }
    }
}

void sub_3F0129(void)
{
    if (sub_3F1E6A() == 0) {
        sub_3EFDAE(0);
    }
    sub_3EFDA8();
}

void sub_3F0133(void)
{
    var_A77C = 0;
    if ((unsigned long)fabs((float)var_A854) > (var_A8B2 << 10) >> 10 && var_A854 < 0 && var_A73D == 1) {
        if (var_A779 < -5) {
            var_A779 += 5;
        } else {
            var_A779 = 0;
        }
    } else if (var_A888 > -var_A88A && var_A76D > -var_A79D) {
        if (var_A74B == 1 || (var_A778 == 1 && var_A73D == 1)) {
            if (var_A770 > -var_A779) {
                var_A779--;
            }
        } else if (var_A77A != 0) {
            if (var_A77A == 1) {
                var_A77A = 2;
                if (var_A846 < 0 || (var_A854 < 0 && var_A709 <= 300)) {
                    if (var_A846 < -5000) {
                        var_AC27 = 50;
                    } else if (var_A846 < -2000) {
                        var_AC27 = 20;
                    } else if (var_A846 < -1000) {
                        var_AC27 = 10;
                    } else {
                        var_AC27 = 5;
                    }
                    var_A779 += var_AC27;
                    if (var_A779 > 0) {
                        var_A779 = 0;
                    }
                } else {
                    if (var_A846 > 5000) {
                        var_AC27 = 50;
                    } else if (var_A846 > 2000) {
                        var_AC27 = 20;
                    } else if (var_A846 > 1000) {
                        var_AC27 = 10;
                    } else {
                        var_AC27 = 5;
                    }
                    var_A779 -= var_AC27;
                    if (var_A770 < -var_A779) {
                        var_A779 = -var_A770;
                    }
                }
            }
        } else if (var_A76E == 0) {
            if (var_A71E == 1) {
                var_A71E = 2;
                if (var_A846 <= 0) {
                    if (var_A846 < -5000) {
                        var_AC26 = 50;
                    } else if (var_A846 < -2000) {
                        var_AC26 = 20;
                    } else if (var_A846 < -1000) {
                        var_AC26 = 10;
                    } else {
                        var_AC26 = 5;
                    }
                    var_A779 += var_AC26;
                    if (var_A779 > 0) {
                        var_A779 = 0;
                    }
                } else {
                    if (var_A846 > 5000) {
                        var_AC26 = 50;
                    } else if (var_A846 > 2000) {
                        var_AC26 = 20;
                    } else if (var_A846 > 1000) {
                        var_AC26 = 10;
                    } else {
                        var_AC26 = 5;
                    }
                    var_A779 -= var_AC26;
                    if (var_A770 < -var_A779) {
                        var_A779 = -var_A770;
                    }
                }
            }
        } else if (var_A854 < 0 && var_A709 <= 300) {
            if (var_A779 < 0) {
                var_A779++;
            }
        } else if (var_A770 > -var_A779) {
            var_A779--;
        }
    } else {
        if (var_A779 < 0) {
            var_A779++;
        }
        if (var_A73D == 0 && var_A77B == 1) {
            var_A762 = 1;
        }
    }
}

void sub_3F029B(void)
{
    var_A779 = 0;
    if ((unsigned long)fabs((float)var_A854) + 1500 > (var_A8B2 << 10) >> 10) {
        if (var_A77C > 5) {
            var_A77C -= 5;
        } else {
            var_A77C = 0;
        }
    } else if (var_A88A < var_A87E && var_A79D < var_A76D && var_A79A < var_A6D1 + 200) {
        if (var_A77A != 0) {
            if (var_A77A == 1) {
                var_A77A = 2;
                if (var_A846 > 0) {
                    if (var_A846 > 5000) {
                        var_AC21 = 50;
                    } else if (var_A846 > 2000) {
                        var_AC21 = 20;
                    } else if (var_A846 > 1000) {
                        var_AC21 = 10;
                    } else {
                        var_AC21 = 5;
                    }
                    if (var_A77C > var_AC21) {
                        var_A77C -= var_AC21;
                    } else {
                        var_A77C = 0;
                    }
                } else {
                    if (var_A846 < -5000) {
                        var_AC21 = 50;
                    } else if (var_A846 < -2000) {
                        var_AC21 = 20;
                    } else if (var_A846 < -1000) {
                        var_AC21 = 10;
                    } else {
                        var_AC21 = 5;
                    }
                    var_A77C += var_AC21;
                    if (var_A77C > var_A770) {
                        var_A77C = var_A770;
                    }
                }
            }
        } else if (var_A77C < var_A770) {
            var_A77C++;
        }
    } else if (var_A77C > 0) {
        var_A77C--;
    }
    if (var_A73D == 0) {
        var_A77C = var_A770;
    }
}

void sub_3F0351(void)
{
    var_A694 = 0;
    var_A697 = 0;
    var_A696 = 0;
    var_A691 = 0;
    var_A690 = 0;
    var_A693 = 0;
    var_A692 = 0;
    var_A69D = 0;
    var_A69C = 0;
    var_A69F = 0;
    var_A69E = 0;
    var_A699 = 0;
    var_A698 = 0;
}

void sub_3F0379(void)
{
    var_A686 = 0;
    var_A681 = 0;
    var_A680 = 0;
    var_A683 = 0;
    var_A682 = 0;
    var_A68D = 0;
    var_A68C = 0;
    var_A68F = 0;
    var_A68E = 0;
    var_A689 = 0;
    var_A688 = 0;
    var_A68B = 0;
    var_A68A = 0;
    var_A69B = 0;
    var_A69A = 0;
    var_A685 = 0;
    var_A684 = 0;
    var_A687 = 0;
    if (var_A776 != 2) {
        var_A727 = 0;
        var_A72C = 0;
    }
}

void sub_3F03BB(void)
{
    var_A779 = 0;
    var_A77C = 0;
    var_A73E = 1;
    var_A775 = 0;
    sub_3F0351();
    sub_3F0379();
}

void sub_3F03CD(void)
{
    sub_3F03BB();
    var_A776 = 1;
}

void sub_3F03D4(void)
{
    sub_3F03BB();
    var_A776 = 2;
}

void sub_3F03DB(void)
{
    if (var_A7B2 > var_A773) {
        var_AC20++;
        if (var_AC20 == 3) {
            sub_3F1E40(2);
            var_AC20 = 0;
        }
    } else {
        var_AC20 = 0;
    }
    if (var_A773 > var_A7B2 + 100) {
        var_AC23++;
        if (var_AC23 == 250) {
            sub_3F1E4F(2);
            var_AC23 = 0;
        }
    } else {
        var_AC23 = 0;
    }
}

void sub_3F040B(void)
{
    if (var_A818 > 800) {
        if (var_AC22 >= 20) {
            sub_3F1E40(128);
        } else if (var_AC22 < 20) {
            var_AC22++;
        }
    } else if (var_A818 + 50 < 800) {
        if (var_AC22 == 0) {
            sub_3F1E4F(128);
        } else if (var_AC22 != 0) {
            var_AC22--;
        }
    }
}

void sub_3F042E(void)
{
    if ((var_A7D1 & 16)) {
        sub_3F1E4F(64);
    } else if (var_A81A > var_A769 * 50 + 500) {
        if (var_AC2D >= 20) {
            sub_3F1E40(64);
        } else if (var_AC2D < 20) {
            var_AC2D++;
        }
    } else if (var_A81A + 30 < (int)((unsigned int)var_A769 * 50 + 500)) {
        if (var_AC2D == 0) {
            sub_3F1E4F(64);
        } else if (var_AC2D != 0) {
            var_AC2D--;
        }
    }
}

void sub_3F0465(void)
{
    var_A76B = 0;
    var_A766 = 0;
    var_A70B = 0;
    var_A765 = 0;
    var_A768 = 0;
    var_A713 = 0;
    var_A711 = 0;
    var_A710 = 0;
    var_A71B = 0;
    var_A71A = 0;
    var_A71D = 0;
    var_A71C = 0;
    var_A747 = 0;
    var_A70F = var_A707;
    var_A76A = 0;
    var_A714 = 100;
    var_A745 = 0;
    var_A762 = 0;
}

void task2(void)
{
    unsigned int s3;
    while (var_A838 != 127) {
        os_wait(0);
    }
    sub_3EFDAE(0);
    for (;;) {
        s3 = os_wait(0);
        var_AC2F++;
        if ((var_AC2F >= 15 && var_A769 == 1) || (var_AC2F >= 50 && var_A769 == 0)) {
            var_AC2F = 0;
            sub_3F11B9(2);
        }
        if (var_A778 != (long)var_AC2C) {
            sub_3F2249(0);
            sub_3EFDAE(0);
            var_A731 |= 1;
        }
        if (var_A778 == 1) {
            var_A71C = 5;
        }
        var_AC2C = var_A778;
        if (var_A7B2 > 2000 || var_AC2C == 1) {
            if (var_AC2E < 250) {
                var_AC2E++;
            } else {
                var_A749 = 1;
                if (var_A76A == 1 && var_A700 == 0) {
                    if (var_AC38 < 900000) {
                        var_AC38 += 1;
                    }
                    if ((var_A769 == 1 && var_A714 > var_A713 + 2) || (var_A769 == 0 && var_A7B2 < (unsigned int)((unsigned long)var_A772 * 93 / 100)) || var_AC38 >= 900000) {
                        var_A76A = 0;
                    }
                } else {
                    var_AC38 = 0;
                }
                if ((var_A769 == 1 && var_A71C >= 5 && (var_A70B & 3) > 0) || var_A769 == 0 || var_A778 == 1) {
                    sub_3EFDFE();
                }
                var_A762 = 0;
                if (var_A776 == 1 && var_A68A == 766) {
                    sub_3F0133();
                } else if (var_A776 == 2 && var_A698 == 766) {
                    sub_3F029B();
                } else {
                    var_A779 = 0;
                    var_A77C = 0;
                }
                if (var_A769 == 1 && var_A71C >= 5 && (var_A70B & 3) == 0 && var_A778 == 0) {
                    sub_3F1E40(8);
                } else {
                    sub_3F1E4F(8);
                }
                if (var_A769 == 1) {
                    if ((var_A7CF != 0 && var_A7CF <= 4) || var_A74B == 1) {
                        if ((var_A768 & 4)) {
                            var_A76A = 1;
                            var_A714 = var_A713;
                            sub_3EFDAE(0);
                        }
                    } else if (var_A7CF == 5 && var_A74B == 0 && (var_A768 & 8)) {
                        var_A70F = var_A713;
                        if (var_A70F >= var_A707 + 3) {
                            var_A70F = var_A707 + 3;
                        }
                        if (var_A70F <= var_A707) {
                            var_A70F = var_A707;
                        }
                        sub_3EFDAE(0);
                    }
                }
                switch (var_A7CF) {
                case 0:
                    sub_3EFFD0();
                    break;
                case 1:
                    sub_3EFFE2();
                    break;
                case 2:
                    sub_3F0010();
                    break;
                case 3:
                    sub_3F0040();
                    break;
                case 4:
                    sub_3F00A8();
                    break;
                case 5:
                    sub_3F00CB();
                    break;
                case 6:
                    sub_3F0129();
                    break;
                default:
                    sub_3F0129();
                    break;
                }
                var_A74C = (var_A74C & 255) | (var_A765 << 8);
                sub_3F03DB();
                sub_3F040B();
                sub_3F042E();
            }
        } else {
            var_AC2E = 0;
            var_A74C = 0;
            var_A749 = 0;
            sub_3F0465();
            if (var_A7CF != 7) {
                sub_3EFDAE(7);
            }
        }
        if (var_A7CF == 5) {
            var_AC36 = (long)var_A76C * var_A70C;
        } else {
            if (var_A7B2 <= 4800) {
                var_AC36 = 1000;
            } else if (var_A7B2 > 4800 && var_A7B2 < 5650) {
                var_AC36 = (long)var_A76C * var_A70D;
            }
            if (var_A7B2 >= 5650) {
                var_AC36 = 1000;
            }
        }
        if (var_AC36 > 30000) {
            var_AC36 = 30000;
        }
        var_A76D = var_AC36;
        var_A76D = sub_3F1B7E(0, var_A76D, 5000);
        if (var_A778 == 0 && var_A769 == 1 && ((var_A70A == 1 && var_A7CF != 0 && var_A7CF <= 4) || var_A70A == 2) && var_A76D > var_A71A) {
            var_A76D = var_A71A;
        }
        if (var_A7CF == 5) {
            var_A87E = (long)var_A76D * 50 / 10;
            var_A888 = 25000;
        } else if (var_A7CF != 0 && var_A7CF <= 4) {
            var_A87E = 25000;
            var_A888 = (long)var_A76D * 50 / 10;
        } else {
            var_A87E = 25000;
            var_A888 = 25000;
        }
        if (var_A87E > 25000) {
            var_A87E = 25000;
        }
        if (var_A888 > 25000) {
            var_A888 = 25000;
        }
        if (var_A7CF == 1 || (var_A7CF == 5 && var_A7D4 != 1)) {
            var_A770 = 190;
        } else {
            var_A770 = 1900;
        }
        if (var_A73D == 0) {
            var_AC3A = var_A87E;
        } else {
            var_AC3A = 25000;
        }
        if (var_A74E == 2 && var_A73D == 0 && var_A7D4 == 1) {
            if (var_A8DC.x4 == 1) {
                var_A729 = 0;
                var_A728 = 0;
            } else {
                if (var_A729 < 25) {
                    var_A729++;
                }
                if (var_A728 < 10) {
                    var_A728++;
                }
            }
        } else if (var_A7D4 != 1) {
            var_A729 = 0;
            var_A728 = 0;
        }
        if (var_A88A > (20 * var_AC3A) / 10 || (var_A792 < 1700 && var_A729 >= 25 && var_A8DC.x0 != 1)) {
            if (var_A8DC.x4 != 1) {
                if (var_AC30 < 4) {
                    var_AC30++;
                } else {
                    var_AC30 = 0;
                    if (sub_3F1E2B(8) == 0 && var_A761 < 5) {
                        var_A761++;
                    }
                    sub_3F1DF8(8);
                    var_A764 = 2000;
                    var_A720 |= 2;
                }
            }
        } else if (var_A88A > (15 * var_AC3A) / 10 || var_A8A4 > (15 * var_AC3A) / 10) {
            if (var_A8DC.x4 != 1) {
                if (var_AC28 < 250) {
                    var_AC28++;
                } else {
                    var_AC28 = 0;
                    var_A764 = 1000;
                    if (sub_3F1E2B(8) == 0 && var_A761 < 5) {
                        var_A761++;
                    }
                    sub_3F1DF8(8);
                    var_A720 |= 4;
                }
            }
        } else if (var_A88A > 11 * var_AC3A / 10 || var_A8A4 > 11 * var_AC3A / 10) {
            if (var_A8DC.x4 != 1) {
                if (var_AC29 < 500) {
                    var_AC29++;
                } else {
                    var_AC29 = 0;
                    var_A764 = 500;
                    if (sub_3F1E2B(8) == 0 && var_A761 < 5) {
                        var_A761++;
                    }
                    sub_3F1DF8(8);
                    var_A720 |= 8;
                }
            }
        } else {
            var_AC29 = 0;
            var_AC28 = 0;
            var_AC2B = 0;
            if (var_A7D4 == 1) {
                if (var_AC3C < 30000) {
                    var_AC3C += 1;
                } else {
                    var_A761 = 0;
                }
            } else {
                var_AC3C = 0;
            }
            if (var_A764 != 0) {
                var_A764--;
            } else if (var_A761 < 5) {
                sub_3F1E1B(8);
            }
        }
        os_tcb[2].count = 0;
        os_tcb[2].period = 20;
    }
}
