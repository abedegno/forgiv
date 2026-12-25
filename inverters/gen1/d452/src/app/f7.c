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
unsigned int var_AF77;
unsigned int var_AF75;
int var_AF76;
unsigned int var_AF73;
unsigned int var_AF74;
int var_AF7C;
unsigned int var_AF7A;
unsigned int var_AF7B;
unsigned int var_AF78;
unsigned int var_AF6E;
unsigned int var_AF6C;
unsigned int var_AF6D;
unsigned int var_AF6A;
unsigned int var_AF6B;
unsigned int var_AF79;
unsigned int var_AF71;
unsigned int var_AF72;
unsigned int var_AF6F;
unsigned int var_AF70;
// ebss-end


void sub_3F152D(unsigned int a1)
{
    int s2;
    s2 = 0;
    s2 = a1 - var_AF7D;
    if (s2 < 0) {
        s2 = 0;
    }
    s2 = (unsigned long)var_AF7E * (long)s2 >> 14;
    if (s2 > 0x1000) {
    }
}

void sub_3F1546(unsigned int a1, unsigned int a2, unsigned int *a3)
{
    unsigned int s5;
    unsigned int s6;
    s5 = 0;
    s6 = 0;
    if (var_A70A == 0) {
        s5 = 0;
    } else if (var_A70A == 1) {
        s5 = 34;
        var_A70E = var_A9C0[4] + (var_A9C0[3] << 8);
        s6 = 0;
        while (s6 < 10) {
            var_A8E2[s6] = var_A9C0[s6 + 13];
            s6++;
        }
        var_A712 = var_A9C0[26] + (var_A9C0[25] << 8);
        if (var_A712 > 10000) {
            var_A712 = 10000;
        }
        var_A72E = var_A9C0[30] + (var_A9C0[29] << 8);
        var_A739 = var_A9C0[32] + (var_A9C0[31] << 8);
    } else if (var_A70A == 2) {
        s5 = 0;
        if (var_AF6A == 1) {
            var_A70E = var_A9C0[4] + (var_A9C0[3] << 8);
            var_A703 = var_A9C0[6] + (var_A9C0[5] << 8);
            var_A702 = var_A9C0[8] + (var_A9C0[7] << 8);
            var_A705 = var_A9C0[10] + (var_A9C0[9] << 8);
            s6 = 0;
            while (s6 < 8) {
                var_A8E2[s6] = var_A9C0[s6 + 19];
                s6++;
            }
            var_A704 = var_A9C0[28] + (var_A9C0[27] << 8);
            var_A6FF = var_A9C0[30] + (var_A9C0[29] << 8);
            return;
        }
        var_A712 = (var_A9C0[24] + (var_A9C0[23] << 8)) / 100;
        if (var_A712 > 600) {
            var_A712 = 600;
        }
        var_A719 = var_A9C0[26] + (var_A9C0[25] << 8);
        var_A718 = var_A9C0[28] + (var_A9C0[27] << 8);
        var_A717 = var_A9C0[30] + (var_A9C0[29] << 8);
        var_A716 = var_A9C0[32] + (var_A9C0[31] << 8);
    }
    if (var_A71C < 5) {
        var_A71C++;
    }
    var_A76B = var_A9C0[s5 + 4] + (var_A9C0[s5 + 3] << 8);
    var_A766 = var_A9C0[s5 + 6] + (var_A9C0[s5 + 5] << 8);
    var_A70B = var_A9C0[s5 + 8] + (var_A9C0[s5 + 7] << 8);
    var_A765 = var_A9C0[s5 + 10] + (var_A9C0[s5 + 9] << 8);
    var_A768 = var_A765;
    var_A765 &= 243;
    var_A715 = var_A9C0[s5 + 12];
    var_A713 = var_A715;
    if (var_A700 != 0) {
        if (var_A713 < var_A707 + 1) {
            var_A713 = var_A707 + 1;
        } else if (var_A713 > 99) {
            var_A713 = 99;
        }
    }
    var_A711 = var_A9C0[s5 + 14] + (var_A9C0[s5 + 13] << 8);
    var_A710 = var_A9C0[s5 + 16] + (var_A9C0[s5 + 15] << 8);
    var_A71B = (var_A9C0[s5 + 18] + (var_A9C0[s5 + 17] << 8)) * 10;
    var_A71A = var_A9C0[s5 + 20] + (var_A9C0[s5 + 19] << 8);
}

void sub_3F1694(void)
{
    unsigned int s1;
    s1 = 0;
    if (var_AC1F == 0) {
        var_AC1F = 1;
        s1 = 0;
        while (s1 < 100) {
            var_AB42[s1] = var_A9C0[s1];
            s1++;
        }
    }
}

void task6(void)
{
    unsigned int s1;
    unsigned int s2;
    unsigned int s3;
    unsigned int s4;
    while (var_A838 != 127) {
        os_wait(0);
    }
    for (;;) {
        s1 = os_wait(0);
        if (var_A73C != 1 && var_A749 == 1) {
            if (var_A769 == 1) {
                var_AF70 = 0;
                goto L_3F17B8;
                do {
                    if (s3 == 1 || s3 < 16) {
                        var_A9C0[var_A763] = s3;
                        if (var_A763 < 200) {
                            var_A763++;
                            goto L_3F17B8;
                        }
                        var_A763 = 0;
                        goto L_3F17B8;
                    }
                    var_A763 = 0;
                    goto L_3F17B8;
                    L_3F16EE:;
                    if (s3 == 3 || s3 == 4) {
                        if (s3 == 4) {
                            var_A71F++;
                        }
                        var_A9C0[var_A763] = s3;
                        if (var_A763 < 200) {
                            var_A763++;
                            goto L_3F17B8;
                        }
                        var_A763 = 0;
                        goto L_3F17B8;
                    }
                    var_A763 = 0;
                    goto L_3F17B8;
                    L_3F170A:;
                    if (var_A9C0[1] == 3 || var_A9C0[1] == 4) {
                        var_AF77 = 0;
                        if (var_A9C0[1] == 3) {
                            var_A75E = (var_AF7C << 1) + 5;
                        } else if (var_A9C0[1] == 4) {
                            var_A884 |= 1;
                            var_A75E = (var_AF76 << 1) + 6;
                            var_A725 = var_AF76;
                        }
                        if (var_A763 < var_A75E) {
                            var_A9C0[var_A763] = s3;
                            var_A763++;
                            var_A884 |= 2;
                        } else {
                            var_A763 = 0;
                        }
                        if (var_A75E >= 100) {
                            var_A75E = 0;
                        }
                        if (var_A763 == (long)var_A75E) {
                            var_AF77 = 0;
                            var_AF75 = sub_3EF0F4(var_A75E - 2, 43456);
                            if (var_A9C0[1] == 4) {
                                var_A722 = var_AF75;
                            }
                            if (var_AF75 >> 8 != (long)var_A9C0[var_A75E - 1] || (var_AF75 & 255) != (long)var_A9C0[var_A75E - 2]) {
                                goto L_3F17A4;
                            }
                            var_A767 = 1;
                            var_A724++;
                            if (var_A9C0[1] == 4) {
                                sub_3F1694();
                                var_A763 = 0;
                                var_A884 |= 4;
                            } else {
                                sub_3F1546(var_A75E, 1, 43456);
                                var_A763 = 0;
                            }
                            var_AF77 = 0;
                        }
                        goto L_3F17B8;
                        L_3F17A4:;
                        var_A763 = 0;
                        goto L_3F17B8;
                    }
                    var_A763 = 0;
                    ring_reset(1, 60);
                    goto L_3F17B8;
                    L_3F17AE:;
                } while (var_A763 == 0);
                if (var_A763 == 1) {
                    goto L_3F16EE;
                }
                goto L_3F170A;
                L_3F17B8:;
                s2 = ring_read(1, &s3);
                if (s2 == 0) {
                    goto L_3F17AE;
                }
                if (var_AF77 >= 1500) {
                    var_AF77 = 0;
                    ring_reset(1, 60);
                    if (var_A700 == 0) {
                        var_A767 = 0;
                    }
                } else {
                    var_AF77++;
                }
                if (var_AF7A < 5) {
                    var_AF7A++;
                } else {
                    var_AF7A = 0;
                    var_A763 = 0;
                    ring_reset(1, 60);
                    if (var_A70A == 0) {
                        var_AF6A = 17;
                        var_AF7C = 9;
                    } else if (var_A70A == 1) {
                        var_AF6A = 0;
                        var_AF7C = 26;
                    } else if (var_A70A == 2) {
                        if (var_AF78 < 10) {
                            var_AF78++;
                            var_AF6A = 17;
                            var_AF7C = 15;
                        } else {
                            var_AF78 = 0;
                            var_AF6A = 1;
                            var_AF7C = 15;
                        }
                    }
                    s4 = 0;
                    if (s4 < 100) {
                        do {
                            var_AA40[s4] = 0;
                            s4++;
                        } while (s4 < 100);
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        if (var_AF6E == 1) {
                            var_AF6D++;
                            if (var_AF6D >= 21) {
                                var_AF6D = 0;
                            }
                        } else {
                            var_AF6D = 0;
                        }
                        if (var_AF6B == 1) {
                            var_AF6C++;
                            if (var_AF6C >= 11) {
                                var_AF6B = 0;
                                var_AF6C = 0;
                            }
                        } else {
                            var_AF6C = 0;
                        }
                        sub_3F1110(1);
                        if (var_AF6D == 20) {
                            var_A760 = 8;
                            var_AA40[0] = 1;
                            var_AA40[1] = 6;
                            var_AA40[2] = 0;
                            var_AA40[3] = 1;
                            var_AA40[4] = 0;
                            var_AA40[5] = 1;
                        } else if (var_AF6C == 2 || var_AF6C == 4 || var_AF6C == 6 || var_AF6C == 8 || var_AF6C == 10) {
                            var_A760 = 8;
                            var_AA40[0] = 1;
                            var_AA40[1] = 6;
                            var_AA40[2] = 0;
                            var_AA40[3] = 1;
                            var_AA40[4] = 0;
                            var_AA40[5] = 0;
                        } else if (var_A72B == 1) {
                            var_AA40[0] = 1;
                            var_AA40[1] = 6;
                            var_AA40[2] = 0;
                            var_AA40[3] = 4;
                            var_AA40[4] = 0;
                            var_AA40[5] = 1;
                        } else {
                            if (var_A778 == 1 && var_A777 == 0) {
                                var_AF6E = 1;
                                var_AF6B = 0;
                            }
                            if ((var_A778 == 0 && var_A777 == 1) || var_AF71 == 0) {
                                var_AF71 = 1;
                                var_AF6B = 1;
                                var_AF6E = 0;
                            }
                            if (var_A736 != 0) {
                                var_AF72++;
                                if (var_AF72 >= 10) {
                                    var_AF72 = 0;
                                    var_A760 = 8;
                                    var_AA40[0] = 1;
                                    var_AA40[1] = 6;
                                    var_AA40[2] = 0;
                                    var_AA40[3] = 2;
                                    var_AA40[4] = 0;
                                    var_AA40[5] = var_A736;
                                }
                            } else if (var_A723 != 0) {
                                var_AF6F++;
                                if (var_AF6F > 20) {
                                    var_AF6F = 0;
                                    var_A760 = 8;
                                    var_AA40[0] = 1;
                                    var_AA40[1] = 6;
                                    var_AA40[2] = 0;
                                    var_AA40[3] = 3;
                                    var_AA40[4] = 0;
                                    var_AA40[5] = var_A723;
                                }
                            } else if (var_AC0A.x20 == 1) {
                                var_A760 = 8;
                                var_AA40[0] = var_AC0A.x0;
                                var_AA40[1] = var_AC0A.x1;
                                var_AA40[2] = var_AC0A.x2;
                                var_AA40[3] = var_AC0A.x3;
                                var_AA40[4] = var_AC0A.x4;
                                var_AA40[5] = var_AC0A.x5;
                                var_AC0A.x20 = 0;
                                var_AF76 = var_AC0A.x5 + (var_AC0A.x4 << 8);
                                if (var_AF76 >= 26) {
                                    var_AF76 = 26;
                                }
                                var_A884 |= 16;
                            } else if (var_AF7B == 0) {
                                if ((var_A70B & 768) >> 8 == 2 && var_A70A == 2 && var_AF78 < 8) {
                                    var_AF7B = 1;
                                }
                                var_A760 = 8;
                                var_AA40[0] = 1;
                                var_AA40[1] = 3;
                                var_AA40[2] = 0;
                                var_AA40[3] = var_AF6A;
                                var_AA40[4] = 0;
                                var_AA40[5] = var_AF7C;
                            } else if (var_A70A == 2) {
                                var_AF7B = 0;
                                if (var_AF73 != (long)var_A7CF) {
                                    var_AF79 = 0;
                                }
                                if (var_AF79 < 6) {
                                    var_AF79++;
                                }
                                var_A760 = 11;
                                var_AA40[0] = 1;
                                var_AA40[1] = 16;
                                var_AA40[2] = 0;
                                var_AA40[3] = 19;
                                var_AA40[4] = 0;
                                var_AA40[5] = 1;
                                var_AA40[6] = 2;
                                if (var_A7CF == 5 && var_AF79 >= 6) {
                                    var_AA40[7] = 12;
                                } else if (var_A7CF != 0 && var_A7CF <= 4 && var_AF79 >= 6) {
                                    var_AA40[7] = 8;
                                } else {
                                    var_AA40[7] = 4;
                                }
                                var_AA40[8] = 0;
                                var_AF73 = var_A7CF;
                            }
                            var_A777 = var_A778;
                        }
                        var_AF75 = sub_3EF0F4(var_A760 - 2, 43584);
                        var_AA40[var_A760 - 2] = var_AF75 & 255;
                        var_AA40[var_A760 - 1] = var_AF75 >> 8;
                        var_A75D = 0;
                        var_A75F = 1;
                        ScibRegs.SCICTL2.bit.TXINTENA = 1;
                        ScibRegs.SCITXBUF = var_AA40[var_A75D];
                        var_A75D++;
                    }
                }
            } else if (var_A769 == 0) {
                var_A71C = 0;
                var_A72B = 0;
                goto L_3F1A87;
                do {
                    if (s3 == 1 || s3 < 16) {
                        var_A9C0[var_A763] = s3;
                        if (var_A763 < 200) {
                            var_A763++;
                            goto L_3F1A87;
                        }
                        var_A763 = 0;
                        goto L_3F1A87;
                    }
                    var_A763 = 0;
                    goto L_3F1A87;
                    L_3F19E5:;
                    if (s3 == 3 || s3 == 4) {
                        var_A9C0[var_A763] = s3;
                        if (var_A763 < 200) {
                            var_A763++;
                            goto L_3F1A87;
                        }
                        var_A763 = 0;
                        goto L_3F1A87;
                    }
                    var_A763 = 0;
                    goto L_3F1A87;
                    L_3F19FA:;
                    if (var_A9C0[1] == 3 || var_A9C0[1] == 4) {
                        var_AF77 = 0;
                        if (var_A9C0[1] == 3) {
                            var_A75E = 57;
                        } else if (var_A9C0[1] == 4) {
                            var_A75E = (var_AF76 << 1) + 6;
                            var_A725 = var_AF76;
                        }
                        if (var_A763 < var_A75E) {
                            var_A9C0[var_A763] = s3;
                            var_A763++;
                        } else {
                            var_A763 = 0;
                        }
                        if (var_A75E >= 100) {
                            var_A75E = 0;
                        }
                        if (var_A763 == (long)var_A75E) {
                            var_AF75 = sub_3EF0F4(var_A75E - 2, 43456);
                            if (var_AF75 >> 8 != (long)var_A9C0[var_A75E - 1] || (var_AF75 & 255) != (long)var_A9C0[var_A75E - 2]) {
                                goto L_3F1A6D;
                            }
                            var_AF70++;
                            if (var_AF70 > 5) {
                                var_AF70 = 5;
                                var_A767 = 1;
                            }
                            var_A763 = 0;
                            var_AF77 = 0;
                        }
                        goto L_3F1A87;
                        L_3F1A6D:;
                        var_AF70 = 0;
                        var_A763 = 0;
                        goto L_3F1A87;
                    }
                    var_AF70 = 0;
                    var_A763 = 0;
                    ring_reset(1, 60);
                    goto L_3F1A87;
                    L_3F1A7D:;
                } while (var_A763 == 0);
                if (var_A763 == 1) {
                    goto L_3F19E5;
                }
                goto L_3F19FA;
                L_3F1A87:;
                s2 = ring_read(1, &s3);
                if (s2 == 0) {
                    goto L_3F1A7D;
                }
                if (var_AF77 >= 1500) {
                    var_AF77 = 0;
                    ring_reset(1, 60);
                    if (var_A700 == 0) {
                        var_A767 = 0;
                    }
                    var_AF70 = 0;
                } else {
                    var_AF77++;
                }
                if (var_AF7A < 5) {
                    var_AF7A++;
                } else {
                    var_AF7A = 0;
                    var_A763 = 0;
                    ring_reset(1, 60);
                    s4 = 0;
                    if (s4 < 100) {
                        do {
                            var_AA40[s4] = 0;
                            s4++;
                        } while (s4 < 100);
                    }
                    if (ScibRegs.SCIHBAUD != 2) {
                        sub_3F1110(1);
                        var_A760 = 8;
                        var_AA40[0] = 1;
                        var_AA40[1] = 3;
                        var_AA40[2] = 0;
                        var_AA40[3] = 0;
                        var_AA40[4] = 0;
                        var_AA40[5] = 26;
                        var_AF75 = sub_3EF0F4(var_A760 - 2, 43584);
                        var_AA40[var_A760 - 2] = var_AF75 & 255;
                        var_AA40[var_A760 - 1] = var_AF75 >> 8;
                        var_A75D = 0;
                        var_A75F = 1;
                        ScibRegs.SCICTL2.bit.TXINTENA = 1;
                        ScibRegs.SCITXBUF = var_AA40[var_A75D];
                        var_A75D++;
                    }
                }
            }
        }
        os_tcb[6].count = 0;
        os_tcb[6].period = 40;
    }
}
