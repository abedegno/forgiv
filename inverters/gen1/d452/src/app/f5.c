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
unsigned int var_B080 = 0;
unsigned int var_B092 = 0;
unsigned int var_B094 = 0;
unsigned int var_B090 = 0;
unsigned int var_B08F = 0;
unsigned int var_B093 = 0;
unsigned int var_B091 = 0;
unsigned int var_B099 = 1;
unsigned int var_B098 = 0;
unsigned int var_B09B;
unsigned int var_B096 = 0;
unsigned int var_B095 = 0;
unsigned int var_B09A = 1;
unsigned int var_B097 = 0;
unsigned int var_B085 = 0;
unsigned int var_B084 = 0;
unsigned int var_B087 = 0;
unsigned int var_B082 = 0;
unsigned int var_B081 = 0;
unsigned int var_B086 = 0;
unsigned int var_B083 = 0;
unsigned int var_B08C = 0;
unsigned int var_B08B = 0;
unsigned int var_B08E = 0;
unsigned int var_B089 = 0;
unsigned int var_B088 = 0;
unsigned int var_B08D = 0;
unsigned int var_B08A = 0;
// ebss-end


void sub_3F082E(unsigned int a1)
{
}

void sub_3F0832(unsigned int a1)
{
}

unsigned int sub_3F0836(void)
{
    if (var_B090 < 5) {
        if (var_A81F < (unsigned long)var_A7D7 * var_A81E / 1000 || var_A81F > (unsigned long)var_A7D7 * var_A819 / 1000) {
            if (var_B090 < 5) {
                var_B090++;
            }
            if (var_B090 == 5) {
                sub_3F1DF8(0x2000000);
                var_B09A = 0;
                var_A811 = var_A81F;
            }
        } else {
            var_B090 = 0;
        }
    } else if (var_A81F > var_A7D7 * ((unsigned long)var_A81E + 1) / 1000 && var_A81F < var_A7D7 * ((unsigned long)var_A819 - 4) / 1000) {
        if (var_B090 < 10) {
            var_B090++;
        }
        if (var_B090 == 10) {
            sub_3F1E1B(0x2000000);
            var_B09A = 1;
            var_B090 = 0;
        }
    } else {
        var_B090 = 5;
    }
    return var_B09A;
}

unsigned int sub_3F08BC(void)
{
    if (var_B08F < 5) {
        if (var_A81F < (unsigned long)var_A7AE * var_A81E / 1000 || var_A81F > (unsigned long)var_A7AE * var_A819 / 1000) {
            if (var_B08F < 5) {
                var_B08F++;
            }
            if (var_B08F == 5) {
                sub_3F1DF8(0x2000000);
                var_B099 = 0;
                var_A811 = var_A81F;
            }
        } else {
            var_B08F = 0;
        }
    } else if (var_A81F > var_A7AE * ((unsigned long)var_A81E + 1) / 1000 && var_A81F < var_A7AE * ((unsigned long)var_A819 - 4) / 1000) {
        if (var_B08F < 10) {
            var_B08F++;
        }
        if (var_B08F == 10) {
            sub_3F1E1B(0x2000000);
            var_B099 = 1;
            var_B08F = 0;
        }
    } else {
        var_B08F = 5;
    }
    return var_B099;
}

void sub_3F0942(void)
{
    var_B092 = (unsigned long)var_A81F * 1000 / var_A7D7;
    var_B091 = (unsigned long)var_A81F * 1000 / var_A7AE;
    if ((var_A7D1 & 1) || var_B084 != (long)var_A6CF || var_A75B == 1 || var_A7D4 == 1 || (var_A6CF >= 3 && (unsigned int)fabs((float)(int)(var_A7D7 - var_A7AE)) > 1500)) {
        sub_3F082E(0);
        sub_3F0832(0);
        if ((var_A7D1 & 1) || (var_A6CF >= 3 && (unsigned int)fabs((float)(int)(var_A7D7 - var_A7AE)) > 1500)) {
            var_A75B = 1;
        } else if (var_A7D4 == 1 || var_B084 != (long)var_A6CF) {
            var_A75B = 0;
        }
        sub_3F1E1B(0x2000000);
        var_B090 = 0;
        var_B08F = 0;
        var_B094 = 0;
        var_B093 = 0;
        var_B096 = 0;
        var_B085 = 0;
        var_B087 = 0;
        var_B086 = 0;
        var_B084 = var_A6CF;
        var_B081 = 0;
    } else {
        var_B084 = var_A6CF;
        if (var_B096 == 0 || var_B085 == 0) {
            var_A75B = 0;
        }
        if (var_B081 < 200) {
            var_B081++;
        } else {
            if (var_A6CF == 1 || var_A6CF >= 3) {
                var_B094 = 1;
                if (var_A6CF == 1) {
                    var_B093 = 0;
                    var_B085 = 1;
                }
                if (var_A7D7 < 2000) {
                    if (var_A73D == 1) {
                        var_B098 = 2;
                    } else {
                        var_B098 = 12;
                    }
                } else if (var_A7D7 < 3000) {
                    if (var_A73D == 1) {
                        var_B098 = 3;
                    } else {
                        var_B098 = 13;
                    }
                } else if (var_A73D == 1) {
                    var_B098 = 5;
                } else {
                    var_B098 = 15;
                }
            } else {
                var_B094 = 0;
                var_B096 = 1;
                var_B098 = 0;
            }
            if (var_A6CF == 2 || var_A6CF >= 3) {
                var_B093 = 1;
                if (var_A6CF == 2) {
                    var_B094 = 0;
                    var_B096 = 1;
                }
                if (var_A7AE < 2000) {
                    if (var_A73D == 1) {
                        var_B097 = 2;
                    } else {
                        var_B097 = 12;
                    }
                } else if (var_A7AE < 3000) {
                    if (var_A73D == 1) {
                        var_B097 = 3;
                    } else {
                        var_B097 = 13;
                    }
                } else if (var_A73D == 1) {
                    var_B097 = 5;
                } else {
                    var_B097 = 15;
                }
            } else {
                var_B093 = 0;
                var_B085 = 1;
                var_B097 = 0;
            }
            var_A81E = var_B098 + var_B097;
            if (var_A73D == 1) {
                var_A819 = 390;
            } else {
                var_A819 = 480;
            }
            if (var_B094 == 0) {
                sub_3F082E(0);
            }
            if (var_B093 == 0) {
                sub_3F0832(0);
            }
            if (var_B094 == 1 && var_B096 == 0 && var_B087 < 600) {
                var_B087++;
                sub_3F082E(1);
                if (var_B087 + 100 > 600) {
                    if (sub_3F0836() != 0) {
                        if (var_B087 == 600) {
                            var_B096 = 1;
                            sub_3F082E(0);
                            var_B087 = 0;
                        } else {
                            var_B096 = 0;
                        }
                    } else {
                        var_B087 = 500;
                        var_B096 = 0;
                    }
                }
            }
            if (var_B093 == 1 && var_B085 == 0 && var_B096 == 1 && var_B086 < 600) {
                var_B086++;
                sub_3F0832(1);
                if (var_B086 + 100 > 600) {
                    if (sub_3F08BC() != 0) {
                        if (var_B086 == 600) {
                            var_B085 = 1;
                            sub_3F0832(0);
                            var_B086 = 0;
                        } else {
                            var_B085 = 0;
                        }
                    } else {
                        var_B086 = 500;
                        var_B085 = 0;
                    }
                }
            }
            if (var_B096 == 1 && var_B085 == 1) {
                var_A75B = 1;
            } else {
                var_A75B = 0;
            }
        }
    }
}

void sub_3F0B12(void)
{
    if (var_A7D7 > var_A825 || var_A7AE > var_A825) {
        if (var_B080 < 3) {
            var_B080++;
        } else {
            sub_3F1DF8(0x10000000);
            if (var_A7D7 > var_A7AE) {
                var_A816 = var_A7D7;
            } else {
                var_A816 = var_A7AE;
            }
        }
    } else {
        var_B080 = 0;
    }
    if (sub_3F1E2B(0x10000000) != 0) {
        if (var_A825 > var_A7D7 + 20 && var_A825 > var_A7AE + 20) {
            var_B083++;
            if (var_B083 >= 250) {
                sub_3F1E1B(0x10000000);
                var_B083 = 0;
            }
        } else {
            var_B083 = 0;
        }
    } else {
        var_B083 = 0;
    }
}

void sub_3F0B67(void)
{
    if (var_A79A > var_A825 + 200) {
        var_B082++;
        if (var_B082 == 3) {
            sub_3F1DF8(0x400000);
            var_B082 = 0;
        }
    } else {
        var_B082 = 0;
    }
    if (var_A825 > var_A79A + 100) {
        var_B08D++;
        if (var_B08D >= 250) {
            sub_3F1E1B(0x400000);
            var_B08D = 0;
        }
    } else {
        var_B08D = 0;
    }
    if (var_A6DB > var_A79A + 600 && (var_A6C9 == 2 || var_A776 == 1) && (var_A778 == 0 || (var_A778 == 1 && var_A775 == 1))) {
        var_B08C++;
        if (var_B08C >= 5) {
            var_B08C = 0;
            if (var_A73D == 0 && var_A7CF == 5) {
                if (var_A8DC.x4 != 1) {
                    var_A764 = 1000;
                    if (sub_3F1E2B(8) == 0 && var_A761 < 5) {
                        var_A761++;
                    }
                    sub_3F1DF8(8);
                    var_A720 |= 1;
                }
            } else {
                sub_3F2249(0);
                sub_3EFDAE(0);
                var_A731 |= 2048;
            }
        }
    } else {
        var_B08C = 0;
    }
}

void sub_3F0BF2(void)
{
    if (var_A759 == 0) {
        var_B095 = 0;
    } else {
        if (var_B089 != (long)var_A6CF || var_A7AB != 0) {
            var_B095 = 0;
        }
        var_B089 = var_A6CF;
        if (var_A7D7 >= var_A7AE) {
            var_B08E = var_A7D7;
        } else {
            var_B08E = var_A7AE;
        }
        if (var_A79A < var_A6D1 && var_B08E < var_A79A + 120) {
            if (var_B095 < 700) {
                if (var_A7D7 > var_A7DF || var_A7AE > var_A7DF) {
                    if (var_B095 < 500) {
                        var_B095 += 5;
                    } else {
                        var_B095 += 2;
                    }
                } else {
                    var_B095 = 0;
                }
            } else {
                var_B095 = 700;
            }
            if (var_A6CF >= 3) {
                if (var_A7D7 > var_A7AE) {
                    var_A6E4 = var_B095;
                    var_A6E7 = 0;
                    var_A74F = 1;
                    var_A75A = 0;
                } else {
                    var_A6E4 = 0;
                    var_A6E7 = var_B095;
                    var_A74F = 0;
                    var_A75A = 1;
                }
            } else if (var_A6CF == 2) {
                var_A6E4 = 0;
                var_A6E7 = var_B095;
                var_A74F = 0;
                var_A75A = 1;
            } else if (var_A6CF == 1) {
                var_A6E4 = var_B095;
                var_A6E7 = 0;
                var_A74F = 1;
                var_A75A = 0;
            } else {
                var_A6E4 = 0;
                var_A6E7 = 0;
                var_B095 = 0;
                var_A74F = 0;
                var_A75A = 0;
            }
        } else {
            var_A6E4 = 0;
            var_A6E7 = 0;
            var_B095 = 0;
            var_A74F = 0;
            var_A75A = 0;
        }
    }
}

void task3(void)
{
    unsigned int s3;
    unsigned int s4;
    s4 = 0;
    while (var_A838 != 127) {
        os_wait(0);
    }
    for (;;) {
        s3 = os_wait(0);
        if ((s3 & 2)) {
            if (var_A6CC == 1) {
                s4 = 30000;
            } else {
                s4 = 300;
            }
            if (var_A77B == 0) {
                if (var_A7D7 > var_A839 || var_A7AE > var_A839) {
                    if (var_A74A == 0) {
                        if (var_B08B < s4) {
                            var_B08B++;
                        } else {
                            var_B08B = 0;
                            var_A74A = 1;
                            var_A6CC = 0;
                        }
                    } else {
                        var_B08B = 0;
                    }
                } else {
                    if (var_B08A == 0 && (var_A74F == 1 || var_A75A == 1)) {
                        var_A6CC = 1;
                    }
                    var_B08B = 0;
                    var_A74A = 0;
                }
            } else {
                var_B08B = 0;
            }
            if ((var_A778 == 1 && var_A73D == 1) || var_A700 == 1) {
                var_A74A = 0;
            }
            if (var_A700 == 3) {
                var_A74A = 1;
            }
            var_B08A = var_A7D4;
            if (var_A791 == 1) {
                sub_3F22BE();
            }
            if (var_A6CF == 3) {
                var_A6C2 = var_A6C8 << 2;
                var_A6C1 = var_A6C8 << 2;
            } else {
                var_A6C2 = var_A6C8 << 1;
                var_A6C1 = var_A6C8 << 1;
            }
            var_A6CB = 1800;
            if (var_A84A == 768) {
                var_A84A += 1;
                var_A800 = var_AFDA / 768;
                var_A7EC = var_AFDE / 768;
                var_A803 = var_AFDC / 768;
                var_A802 = var_AFE2 / 768;
                var_A7ED = var_AFE6 / 768;
                var_A7EF = var_AFE0 / 768;
                var_A7EE = var_AFEC / 768;
                var_A7E9 = var_AFEE / 768;
                var_AFDA = 0;
                var_AFDE = 0;
                var_AFDC = 0;
                var_AFE2 = 0;
                var_AFE6 = 0;
                var_AFE0 = 0;
                var_AFEC = 0;
                var_AFEE = 0;
                var_A755 = 1;
            }
            var_A7D7 = sub_3F1D94(var_A880, var_A7E1);
            var_A7D7 = sub_3F1B9D((long)var_A832 * 10, var_A7D7, var_A831);
            var_A7AE = sub_3F1D94(var_A87A, (int)var_A7E1);
            var_A7AE = sub_3F1B9D((long)var_A841 * 10, var_A7AE, var_A82F);
            var_A7AD = sub_3F1D94(var_A87C, (int)var_A7E1);
            var_A7B2 = sub_3F1D94(var_A88C, (int)var_A7E1);
            var_A7B2 = sub_3F1B9D((long)var_A806 * 100, var_A7B2, var_A807);
            var_A79A = sub_3F1D94(var_A870, (int)var_A7E1);
            var_A79A = sub_3F1B9D((long)var_A7FC * 10, var_A79A, var_A7FD);
            var_A81F = sub_3F1D94(var_A8BA, var_A7DB);
            var_A85A = (unsigned long)var_A7D7 * var_A799 / 100;
            var_A844 = (unsigned long)var_A7AE * var_A79E / 100;
            if (var_A77B == 0) {
                var_A85A = 0;
                var_A844 = 0;
            }
            if (var_A6CF == 3 && var_A77B == 1) {
                if (var_A6D2 == 1) {
                    if (var_A799 > var_A79E) {
                        var_A695++;
                    } else if (var_A799 < var_A79E) {
                        var_A695--;
                    }
                    if (var_A75A == 0) {
                        var_A695 = 0;
                    }
                } else if (var_A6D2 == 2) {
                    if (var_A79E > var_A799) {
                        var_A6E6++;
                    } else if (var_A79E < var_A799) {
                        var_A6E6--;
                    }
                    if (var_A74F == 0) {
                        var_A6E6 = 0;
                    }
                }
                if (var_A6E6 > 1000) {
                    var_A6E6 = 1000;
                } else if (var_A6E6 < -1000) {
                    var_A6E6 = 64536;
                }
                if (var_A695 > 1000) {
                    var_A695 = 1000;
                } else if (var_A695 < -1000) {
                    var_A695 = 64536;
                }
            } else {
                var_A6E6 = 0;
                var_A695 = 0;
            }
            if (var_A833 < 100U) {
                var_A8AE += var_A85A;
                var_A8CC += var_A844;
                var_A833++;
            }
            var_A6A3 = var_A79A - 3600;
            if (var_A6A3 <= 0) {
                var_A6A3 = 0;
            } else if (var_A6A3 >= 2400) {
                var_A6A3 = 2400;
            }
            var_A6A2 = var_A6A3 >> 5;
            if (var_A6A2 >= 75) {
                var_A6A2 = 75;
            } else if (var_A6A2 == 0) {
                var_A6A2 = 0;
            }
            var_A6A1 = c_3EAF69[var_A6A2];
            if (var_B088 < 5) {
                var_B088++;
            }
            if (var_B088 == 5) {
                sub_3EEEBC();
                sub_3F0B67();
                sub_3EED87();
                sub_3F0B12();
                if (var_A6CF != 0 && var_A74A == 1) {
                    sub_3F0942();
                    sub_3F0BF2();
                    sub_3EEF5E();
                } else {
                    sub_3F1E1B(0x2000000);
                    sub_3F1E1B(0x10000000);
                    var_A74A = 0;
                    var_A75B = 1;
                    var_A6EF = 0;
                    sub_3F21D0();
                }
            }
        }
        if (var_A75F >= 2) {
            var_A75F++;
            if (var_A75F >= 4) {
                var_A75F = 0;
                sub_3F1110(0);
            }
        }
    }
}
