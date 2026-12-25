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
unsigned int var_AF89;
int var_AF8A = 1;
unsigned int var_AF8F;
unsigned int var_AF8D;
unsigned int var_AF8E;
int var_AF8B = 0;
unsigned int var_AF84 = 0;
unsigned int var_AF82 = 0;
unsigned int var_AF83 = 0;
unsigned int var_AF80 = 0;
unsigned int var_AF81 = 0;
unsigned int var_AF8C = 0;
unsigned int var_AF87 = 0;
unsigned int var_AF88 = 0;
unsigned int var_AF85 = 0;
unsigned int var_AF86 = 0;
int var_AFC0 = 0;
int var_AFC1 = 0;
unsigned int var_AFBE = 0;
int var_AFBF = 0;
int var_AFC6 = 0;
unsigned int var_AFC4 = 0;
int var_AFC5 = 0;
unsigned int var_AFC2 = 0;
int var_AFB9 = 0;
int var_AFB7 = 0;
int var_AFB8 = 0;
int var_AFB5 = 0;
int var_AFB6 = 0;
unsigned int var_AFC3 = 0;
unsigned int var_AFBC = 0;
int var_AFBD = 0;
int var_AFBA = 0;
int var_AFBB = 0;
unsigned int var_AFD4 = 0;
int var_AFD2 = 0;
int var_AFD3 = 0;
unsigned int var_AFD0 = 0;
int var_AFD1 = 0;
unsigned int var_AFD9 = 0;
unsigned int var_AFD7 = 0;
unsigned int var_AFD8 = 0;
unsigned int var_AFD5 = 0;
int var_AFCB = 0;
unsigned int var_AFC9 = 0;
int var_AFCA = 0;
unsigned int var_AFC7 = 0;
unsigned int var_AFC8 = 0;
unsigned int var_AFD6 = 0;
int var_AFCE;
int var_AFCF = 0;
int var_AFCC = 0;
unsigned int var_AF9D = 0;
int var_AF9B = 0;
unsigned int var_AF9C = 0;
int var_AF99 = 0;
unsigned int var_AF9A = 0;
unsigned int var_AFA2 = 0;
unsigned int var_AFA0 = 0;
unsigned int var_AFA1 = 0;
unsigned int var_AF9E = 0;
int var_AF94 = 0;
int var_AF92 = 0;
unsigned int var_AF93 = 0;
unsigned int var_AF90;
unsigned int var_AF91;
unsigned int var_AF9F = 0;
int var_AF97 = 96;
int var_AF98 = 0;
unsigned int var_AF95 = 0;
unsigned int var_AF96 = 0;
unsigned int var_AFB0 = 0;
unsigned int var_AFAE = 0;
unsigned int var_AFAF = 0;
unsigned int var_AFAC = 0;
unsigned int var_AFAD = 0;
int var_AFCD = 0;
int var_AFB3 = 0;
int var_AFB4 = 0;
int var_AFB1 = 0;
unsigned int var_AFA7 = 0;
unsigned int var_AFA5 = 0;
unsigned int var_AFA6 = 0;
unsigned int var_AFA3 = 0;
unsigned int var_AFA4 = 0;
int var_AFB2 = 0;
unsigned int var_AFAA = 0;
unsigned int var_AFAB = 0;
unsigned int var_AFA8 = 0;
unsigned int var_AFA9 = 0;
long var_AFF6 = 0;
long var_AFE2 = 0;
long var_AFDE = 0;
long var_AFE0 = 0;
long var_AFDA = 0;
long var_AFDC = 0;
long var_AFF8 = 0;
long var_AFE8;
long var_AFEA;
long var_AFE4;
long var_AFE6 = 0;
long var_B012 = 0;
long var_B014 = 0;
long var_B00E = 0;
long var_B010 = 0;
long var_B020 = 0;
long var_B01C = 0;
long var_B01E = 0;
long var_B018 = 0;
long var_B004 = 0;
long var_B000 = 0;
long var_B002 = 0;
long var_AFFC = 0;
long var_AFFE = 0;
long var_B01A = 0;
unsigned long var_B00A = 0;
long var_B00C = 0;
long var_B006 = 0;
long var_B008 = 0;
unsigned long var_AFFA = 0;
long var_B016 = 0;
long var_AFEE = 0;
long var_AFEC = 0;
unsigned long var_AFF2 = 0;
unsigned long var_AFF0 = 0;
long var_AFF4 = 0;
unsigned long long var_B026 = 0;
unsigned long long var_B022 = 0;
// ebss-end


void sub_3F2E1F(void)
{
    long long s4;
    s4 = 0;
    var_A8DC.x1 = var_AFCC;
    sub_3F3536(&var_A8DC);
    var_A735 = var_A8DC.x0;
    if (var_A73D == 0 && var_A7D4 == 1 && var_A7CE == 0) {
        var_AFA9++;
        if (var_AFA9 > 20) {
            var_AFA9 = 0;
            if ((var_A74A == 1 || var_A749 == 1) && var_AFD4 < var_A6DB - 200) {
                if (var_A7CF != 5) {
                    var_A708 = 1;
                    sub_3EFDAE(5);
                }
            } else if (var_A6C9 == 2 && var_A696 <= -50 && var_A77B == 1 && var_A76A == 0 && var_A79A > var_A6D1 + 200 && var_AFC9 > 2800 && var_A749 == 1 && (var_A7CF == 0 || var_A7CF > 4)) {
                sub_3EFDAE(1);
            }
        }
    } else {
        var_AFA9 = 0;
    }
    if (var_A8DC.x0 == 1 || var_A708 == 1) {
        if ((var_A8DC.x3 == 1 && var_AF8E == 2 && var_A74E != 2 && var_A8DC.x4 == 0 && var_A7AD > 2000) || (var_A708 == 1 && var_A8DC.x4 == 0)) {
            if (var_A708 == 1) {
                var_A708 = 0;
                var_A733 = 1;
            }
            GpioDataRegs.GPBSET.bit.GPIO56 = 1;
            var_A732++;
            var_A8DC.x4 = 1;
            var_A729 = 0;
            var_A728 = 0;
            var_A726 = 0;
            var_A6BA = 0;
            var_A6C5 = 1800;
            var_A77F = 0;
            var_A6C9 = 2;
            var_A6F4 = 0;
            var_A6F3 = 0;
            var_A6F6 = 3;
            var_A6B0 = 0;
            var_A6B3 = 0;
            var_A6B2 = 0;
            var_A6BD = 0;
            var_A6BC = 0;
            var_A6E9 = 0;
            var_A6BE = 0;
            var_A6B9 = 0;
            var_A886 = 0;
            var_A86A = 0;
            var_A868 = 0;
            var_A6B8 = 0;
            var_A6BB = 0;
            var_A6A4 = 0;
            var_A6A7 = 0;
            var_A6A6 = 0;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm3Regs.DBCTL.bit.POLSEL = 0;
            EPwm4Regs.DBCTL.bit.POLSEL = 0;
            EPwm3Regs.AQCSFRC.bit.CSFA = 1;
            EPwm3Regs.AQCSFRC.bit.CSFB = 1;
            EPwm4Regs.AQCSFRC.bit.CSFA = 1;
            EPwm4Regs.AQCSFRC.bit.CSFB = 1;
            if (var_A776 != 2 || var_A7CF != 5) {
                sub_3F0351();
                sub_3F0379();
                EPwm5Regs.AQCSFRC.bit.CSFA = 1;
                EPwm5Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.AQCSFRC.bit.CSFA = 1;
                EPwm7Regs.AQCSFRC.bit.CSFB = 1;
                EPwm8Regs.AQCSFRC.bit.CSFA = 1;
                EPwm8Regs.AQCSFRC.bit.CSFB = 1;
                EPwm7Regs.CMPA.half.CMPA = 1666;
                EPwm7Regs.CMPB = 0;
                EPwm5Regs.CMPA.half.CMPA = var_A7D8;
                EPwm8Regs.CMPA.half.CMPA = 1666;
                EPwm8Regs.CMPB = 0;
                EPwm5Regs.CMPB = var_A7D8;
            }
            if (var_A7CF != 5) {
                sub_3F03D4();
                var_A7CF = 5;
            }
            var_A73D = 0;
            if (var_A733 == 0) {
                sub_3F1140(1);
                sub_3F1158(1);
                var_A754 = 0;
                sub_3F1128(0);
                var_A751 = 0;
                var_A741 = 0;
            }
            var_A7D4 = 1;
            var_A7CE = 0;
            var_A8B2 = var_A85E;
            var_A779 = 0;
            var_A77C = 0;
            var_A74E = 2;
            var_A6DE = 0;
            var_A73E = 0;
            var_A734 = 0;
            var_A7AB = 0;
            var_A7D9 = 0;
        }
        var_AF8E = var_A8DC.x3;
    }
}

void sub_3F2FF0(void)
{
    unsigned int s1 = 0;
    for (s1 = 0; s1 < 3; s1++) {
    }
}

interrupt void grid_period_isr(void)
{
    unsigned long s6;
    long s8;
    s8 = ECap1Regs.CAP1;
    if (ECap1Regs.ECFLG.bit.CTROVF == 1) {
        ECap1Regs.ECCLR.bit.CTROVF;
        if (var_AFAA == 0) {
            var_AFAA++;
        }
    }
    s6 = s8 - var_B006;
    var_AFAA = 0;
    var_B006 = s8;
    if (s6 >= 1285714) {
        if (var_A6AF >= 10) {
            var_A6AC = 1;
            var_A86C = var_AFFC;
            var_A8D4 = var_B026;
            var_AFFC = 0;
            var_B026 = 0;
            var_A852 = var_B010;
            var_A84E = var_B020;
            var_A850 = var_B01E;
            var_B010 = 0;
            var_B020 = 0;
            var_B01E = 0;
            var_B004 = 0;
            var_A856 = var_B00E;
            var_B00E = 0;
            var_A8D8 = var_B022;
            var_B022 = 0;
            var_AF82 = 1;
            var_A85C = var_B008;
            var_B008 = 0;
            var_A7DC = var_AFB0;
            var_AFB0 = 0;
            var_A882 = var_B002;
            var_B002 = 0;
            var_A7E0 = var_AF96;
            var_AF96 = 0;
            var_A848 = var_B000;
            var_B000 = 0;
            var_A858 = var_B00C;
            var_B00C = 0;
            var_A8B6 = 0;
            if (var_A7E6 < 101) {
                var_A7E6++;
            }
            var_A8BC = s6;
            var_A7D8 = (unsigned long long)var_A8BC * 1365 >> 20;
            if (var_A7D8 < 1674) {
                var_A7D8 = 1674;
            }
            if (var_A7D8 > 2930) {
                var_A7D8 = 2930;
            }
            if (var_A7D4 == 1 && var_A73D == 1) {
                if (var_A6A9 == 1) {
                    var_A7E5++;
                    if (var_AFA6 < 150) {
                        var_AFA6++;
                    } else {
                        if (var_A6AB == 0) {
                            var_A6A8 = 1;
                        }
                        var_A6A9 = 0;
                        var_A6AA = 0;
                        var_AFA6 = 0;
                        var_AFA8 = 0;
                        var_A6AE = 0;
                    }
                } else {
                    var_AFA6 = 0;
                    var_AFA8 = 0;
                    var_A7E5 = 16;
                    var_A900[0] = var_A8BC;
                    var_A900[9] = var_A900[0];
                }
                if (var_A7E5 > 15) {
                    if (var_A6A9 == 1) {
                        var_AF93 = 24;
                    } else {
                        var_AF93 = 12;
                    }
                    if (var_A900[9] < var_A8BC) {
                        var_A900[9] = var_A8BC;
                    }
                    if (var_A7E5 == 30) {
                        var_A7E5 = 0;
                        if (var_AFA8 == 0) {
                            if (var_A900[9] > var_A900[0] && var_A900[9] - var_A900[0] > 5000) {
                                if (var_AFA8 < 4) {
                                    var_AFA8++;
                                }
                            } else {
                                var_AFA8 = 0;
                            }
                        } else if (var_A900[9] > var_A900[0] && var_A900[9] - var_A900[0] > 5000) {
                            if (var_AFA8 < 4) {
                                var_AFA8++;
                            }
                        } else {
                            var_AFA8 = 0;
                        }
                        var_A900[0] = var_A900[9];
                    }
                } else if (var_A7E5 != 0) {
                    if (var_A6A9 == 1) {
                        var_AF93 = 65512;
                    } else {
                        var_AF93 = 65524;
                    }
                    if (var_A900[0] > var_A8BC) {
                        var_A900[0] = var_A8BC;
                    }
                    if (var_A7E5 == 15) {
                        if (var_AFA8 == 0) {
                            if (var_A900[9] > var_A900[0] && var_A900[9] - var_A900[0] > 5000) {
                                if (var_AFA8 < 4) {
                                    var_AFA8++;
                                }
                            } else {
                                var_AFA8 = 0;
                            }
                        } else if (var_A900[9] > var_A900[0] && var_A900[9] - var_A900[0] > 5000) {
                            if (var_AFA8 < 4) {
                                var_AFA8++;
                            }
                        } else {
                            var_AFA8 = 0;
                        }
                        var_A900[9] = var_A900[0];
                    }
                }
                if (var_AFA8 >= 4 && var_A6AE == 0) {
                    var_A6DE = 1;
                    var_A73E = 1;
                    var_A6AE = 1;
                }
            } else {
                var_AF93 = 0;
            }
            var_A7D8 += var_AF93;
            EPwm1Regs.TBPRD = var_A7D8;
            EPwm3Regs.TBPRD = var_A7D8;
            EPwm4Regs.TBPRD = var_A7D8;
            EPwm5Regs.TBPRD = var_A7D8;
        }
        os_post_isr(1, 1);
    }
    ECap1Regs.ECCLR.bit.CEVT1 = 1;
    ECap1Regs.ECCLR.bit.INT = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

interrupt void ecap2_isr(void)
{
    unsigned long s2;
    long s4;
    s4 = ECap2Regs.CAP1;
    if (ECap2Regs.ECFLG.bit.CTROVF == 1) {
        ECap2Regs.ECCLR.bit.CTROVF;
        if (var_AFA7 == 0) {
            var_AFA7++;
        }
    }
    sub_3F11D1(2);
    s2 = s4 - var_B01A;
    var_AFA7 = 0;
    var_B01A = s4;
    if (s2 >= 1285714) {
        var_A8BE = s2;
    }
    ECap2Regs.ECCLR.bit.CEVT1 = 1;
    ECap2Regs.ECCLR.bit.INT = 1;
    ECap2Regs.ECCTL2.bit.REARM = 1;
    PieCtrlRegs.PIEACK.all = 8;
}

interrupt void epwm3_isr(void)
{
    if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
        AdcRegs.ADCSOCFRC1.all = 36828;
    }
    if (var_A7AB != 0) {
        var_A6DE = 1;
        var_A73E = 1;
    }
    sub_3F2E1F();
    if (var_A6DE == 1 && var_A759 == 0 && var_A753 == 1) {
        sub_3F21F8();
    }
    if (var_A754 == 0) {
        sub_3F1EE8();
    }
    if (var_A73D == 0) {
        var_A77A = 0;
    }
    if (var_A74E == 0) {
        var_AFA0 = 0;
        var_AF8A = 1;
        EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
        EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
        EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
        EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
        EPwm3Regs.DBCTL.bit.POLSEL = 0;
        EPwm4Regs.DBCTL.bit.POLSEL = 0;
        EPwm3Regs.AQCSFRC.bit.CSFA = 1;
        EPwm3Regs.AQCSFRC.bit.CSFB = 1;
        EPwm4Regs.AQCSFRC.bit.CSFA = 1;
        EPwm4Regs.AQCSFRC.bit.CSFB = 1;
        var_AFAE = 0;
        var_AFAF = 0;
        var_A6BB = 0;
    }
    if (var_A8DC.x4 == 1) {
        if (var_AF9C < 340) {
            var_AF9C++;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
            EPwm3Regs.DBCTL.bit.POLSEL = 0;
            EPwm4Regs.DBCTL.bit.POLSEL = 0;
            EPwm3Regs.AQCSFRC.bit.CSFA = 1;
            EPwm3Regs.AQCSFRC.bit.CSFB = 1;
            EPwm4Regs.AQCSFRC.bit.CSFA = 1;
            EPwm4Regs.AQCSFRC.bit.CSFB = 1;
            var_A6BA = 0;
            var_A6C5 = 1800;
            var_A77F = 0;
            var_A6C9 = 2;
            var_A6F4 = 0;
            var_A6F3 = 0;
            var_A6F6 = 3;
            var_A6B0 = 0;
            var_A6B3 = 0;
            var_A6B2 = 0;
            var_A6BD = 0;
            var_A6BC = 0;
            var_A6E9 = 0;
            var_A6BE = 0;
            var_A6B9 = 0;
            var_A886 = 0;
            var_A86A = 0;
            var_A868 = 0;
            var_A6B8 = 0;
            var_A6BB = 0;
            var_A6A4 = 0;
            var_A6A7 = 0;
            var_A6A6 = 0;
            var_A73D = 0;
            if (var_A733 == 0) {
                sub_3F1140(1);
                sub_3F1158(1);
                var_A754 = 0;
                sub_3F1128(0);
                var_A751 = 0;
                var_A741 = 0;
            }
            var_A7D4 = 1;
            var_A7CE = 0;
            var_A8B2 = var_A85E;
            var_A779 = 0;
            var_A77C = 0;
            var_A734 = 0;
            var_A7AB = 0;
            var_A7AB = 0;
            var_A776 = 2;
            var_A73E = 0;
            var_A73D = 0;
            var_A77C = 1800;
            var_A7CF = 5;
            var_A7D9 = 0;
            var_A860 += 1;
        } else {
            var_A733 = 0;
            var_A8DC.x4 = 0;
            var_A73D = 0;
            var_A74E = 2;
            var_A6DE = 0;
            var_A73E = 0;
            var_A7D4 = 1;
            var_A7AB = 0;
            var_A776 = 2;
            var_A73E = 0;
            var_A77C = 1800;
            var_A7CF = 5;
            var_A7CE = 0;
            var_A6C5 = 1800;
            var_A7D9 = 0;
            if (var_A734 == 0) {
                var_AFA0 = 0;
                var_A734 = 1;
                EPwm3Regs.AQSFRC.bit.RLDCSF = 3;
                EPwm4Regs.AQSFRC.bit.RLDCSF = 3;
            } else {
                EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
                EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
            }
            EPwm3Regs.DBCTL.bit.POLSEL = 2;
            EPwm4Regs.DBCTL.bit.POLSEL = 2;
        }
        sub_3F0379();
        var_A741 = 10;
    } else {
        var_AF9C = 0;
        var_A726 = 1;
    }
    if (var_A741 >= 10) {
        if (var_AF9E < 2) {
            var_AF9E++;
            sub_3F1128(1);
        } else {
            var_AF9E = 0;
            sub_3F1128(0);
        }
    } else {
        var_AF9E = 0;
    }
    if (var_A7D9 == 0 && var_A7CE == 0) {
        if (var_A74A == 1) {
            var_A77B = 1;
        }
        if (var_A749 == 1 && var_A776 == 0) {
            if (var_A7CF != 0 && var_A7CF <= 4) {
                sub_3F03CD();
            } else if (var_A7CF == 5) {
                sub_3F03D4();
            }
        }
    }
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    var_AFB3 = AdcResult.ADCRESULT2;
    var_AFB1 = AdcResult.ADCRESULT3;
    var_AFD0 = AdcResult.ADCRESULT4;
    var_AFBF = AdcResult.ADCRESULT6;
    var_AFCF = AdcResult.ADCRESULT7;
    var_AFC1 = AdcResult.ADCRESULT8;
    var_AF84 = AdcResult.ADCRESULT9;
    var_AFBD = AdcResult.ADCRESULT10;
    var_AFBB = AdcResult.ADCRESULT11;
    var_AFB2 = AdcResult.ADCRESULT15;
    if (var_AFF2 < 0x12C00 && var_A838 == 127) {
        var_AFF2 += 1;
    }
    if (var_A7D4 != 1 && var_AFF2 >= 0x12C00 && var_A84A < 768) {
        var_A84A += 1;
        var_AFDA += (long)var_AFCF;
        var_AFDE += (long)var_AFC1;
        var_AFE6 += (long)var_AFBF;
        var_AFDC += (long)var_AFBD;
        var_AFE2 += (long)var_AFBB;
        var_AFE0 += (long)var_AFB2;
        var_AFEC += (long)var_AFB3;
        var_AFEE += (long)var_AFB1;
    }
    var_AFB3 -= var_A7EE;
    if (var_AFB3 < 0) {
        var_AFB3 = 0;
    }
    var_AFB1 -= var_A7E9;
    if (var_AFB1 < 0) {
        var_AFB1 = 0;
    }
    var_AFBD -= var_A803;
    var_AFBB -= var_A802;
    var_AFBF -= var_A7ED;
    var_AFCF -= var_A800;
    var_AFB2 -= var_A7EF;
    var_AFC1 -= var_A7EC;
    var_AFD1 = (var_AFB6 + var_AFCF) >> 1;
    if (var_A7D4 == 1) {
        if (var_AFFA < 57616) {
            var_AFFA += 1;
        }
        if (var_AFFA == 57616) {
            var_AFFA = 0;
            if (var_A7EA > 150) {
                var_AFB4++;
            } else if (var_A7EA < -150) {
                var_AFB4--;
            }
        }
        if (var_AFB4 < -200) {
            var_AFB4 = 65336;
        }
        if (var_AFB4 > 200) {
            var_AFB4 = 200;
        }
    } else {
        var_AFB4 = 0;
        var_AFFA = 0;
    }
    var_AFCC = (long)var_AFBD * 2104 >> 10;
    var_AFCA = (long)var_AFBB * 2104 >> 10;
    var_AFCB = (long)var_AFBF * 2104 >> 10;
    if ((unsigned long)fabs((float)var_AFCC) > 4000 || (unsigned long)fabs((float)var_AFCB) > 4000) {
        var_AFAB++;
        if (var_AFAB >= 2) {
            var_AFAB = 0;
            if (var_A73D == 1) {
                var_A6DE = 1;
                var_A73E = 1;
            }
        }
    } else {
        var_AFAB = 0;
    }
    if (var_AFC1 > 2400) {
        var_AFC1 = 2400;
    }
    var_AFCE = (long)var_AFD1 * 2146 >> 10;
    var_AFB5 = (long)var_AFC1 * 33500 >> 12;
    if (var_A73D == 1) {
        if (var_AFCE > 4200 || var_AFCE < -4200) {
            if (var_AFAC == 0) {
                var_AFAC++;
            } else {
                var_AFAC = 0;
                var_A6DE = 1;
                var_A73E = 1;
            }
        } else {
            var_AFAC = 0;
        }
    } else {
        var_AFAC = 0;
    }
    var_AF94 = 0;
    var_AF92 = 0;
    if (var_A74E != 0) {
        if (var_A74E == 1) {
            if (var_AF99 == 0 || var_AF99 == 192) {
                if (var_A74F == 0 && var_A75A == 0 && var_A78E > 10) {
                    if (var_A854 < var_A8B2) {
                        if (var_A6B7 < var_A6CB) {
                            var_A6B7 += 2;
                        }
                    } else if (var_A854 > 200 + var_A8B2 && var_A6B7 > 2) {
                        var_A6B7 -= 2;
                    }
                } else {
                    var_A6B1 = var_A6B7;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
                    if (var_AFD4 > var_A825 - 100 || var_A79A > var_AF88 + 200) {
                        var_AFF4 = ((long)var_A6B7 << 12) + (long)var_A6B5 * (-3500) + (long)var_A6B4 * 3000 + var_A6B6;
                    } else {
                        var_AFF4 = ((long)var_A6B7 << 12) + (long)var_A6B5 * (-2200) + (long)var_A6B4 * 2000 + var_A6B6;
                    }
                    if (var_AFF4 >= 0) {
                        var_A6B7 = var_AFF4 >> 12;
                        var_A6B6 = var_AFF4 & 4095;
                    } else {
                        var_AFF4 = -var_AFF4;
                        var_A6B7 = var_AFF4 >> 12;
                        var_A6B6 = var_AFF4 & 4095;
                        var_A6B7 = -var_A6B7;
                        var_A6B6 = -var_A6B6;
                    }
                    if (var_A6B7 > var_A6B1 + 300) {
                        var_A6B7 = var_A6B1 + 300;
                    } else if (var_A6B7 < var_A6B1 - 300) {
                        var_A6B7 = var_A6B1 - 300;
                    }
                }
                if (var_A6B7 >= var_A6C5) {
                    var_A6B7 = var_A6C5;
                } else if (var_A6B7 <= -var_A6C5) {
                    var_A6B7 = -var_A6C5;
                }
                if (var_A6B7 >= 0) {
                    var_AF8A = 1;
                } else {
                    var_AF8A = 0xFFFF;
                }
                if (fabs((float)var_A6B7) < 300 || var_A7B0 == 1) {
                    if ((var_A706 & 2)) {
                        var_A892 = 36180;
                        var_A896 = 32770;
                    } else {
                        var_A892 = 37030;
                        var_A896 = 32770;
                    }
                } else if (fabs((float)var_A6B7) < 800) {
                    if ((var_A706 & 2)) {
                        var_A892 = 28770;
                        var_A896 = 26210;
                    } else {
                        var_A892 = 32900;
                        var_A896 = 29490;
                    }
                } else if ((var_A706 & 2)) {
                    var_A892 = 27920;
                    var_A896 = 26210;
                } else {
                    var_A892 = 32050;
                    var_A896 = 29490;
                }
            }
            var_A6BA = (int)((long)var_A6B7 * c_3EA9EE[var_AF99] >> 14) - var_AFB4;
            if (var_AF99 == 0) {
                var_A6A6 = var_A6A7;
            }
            if (var_A74D == 1 && var_A6B7 > 0) {
                if (var_A7D5 > 0) {
                    var_A7AA = 1000 - var_A7D5 - var_A77E;
                    if (var_A7AA < 0) {
                        var_A7AA = 0;
                    }
                    if (var_A7AA > 250) {
                        var_A7AA = 250;
                    }
                    if (var_A78E == 0 && var_A7AA <= 250) {
                        var_A6A7 = (long)var_A6B7 * c_3EAE6E[var_A7AA] >> 10;
                    }
                } else {
                    var_A7AA = 1000 - (var_A77E - var_A7D5);
                    if (var_A7AA < 0) {
                        var_A7AA = 0;
                    }
                    if (var_A7AA > 250) {
                        var_A7AA = 250;
                    }
                    if (var_A78E == 0 && var_A7AA <= 250) {
                        var_A6A7 = -(int)((long)var_A6B7 * c_3EAE6E[var_A7AA] >> 10);
                    }
                }
            } else {
                var_A6A7 = 0;
            }
            if (var_A6A7 - var_A6A6 > 20) {
                var_A6A7 = var_A6A6 + 20;
            } else if (var_A6A6 - var_A6A7 > 20) {
                var_A6A7 = var_A6A6 - 20;
            }
            var_A6A5 = (long)var_A6A7 * c_3EA9EE[var_AF98] >> 14;
            if (var_A78C == 1 && (var_AF8B == 192 || var_AF8B == 0)) {
                var_A886 = 0;
                var_A86A = 0;
                var_A868 = 0;
                var_A6E9 = 0;
                var_A6BE = 0;
                var_A6B9 = 0;
                var_A6B8 = 0;
            }
            var_A6A4 = var_A6BA + var_A750 * var_A6A5;
        } else if (var_A74E == 2) {
            var_AF8A = 1;
            var_A6B3 = var_A6B0;
            if (var_A7CE == 0) {
                if (var_AFD4 < var_A6DC - 150) {
                    if (var_A742 > 1238) {
                        var_A742 -= 2;
                    }
                } else if (var_A742 < 1514) {
                    var_A742 += 2;
                }
                var_A6B0 = (int)((long)c_3EA9EE[var_AF99] * var_A742 >> 14) - var_AFBB;
            } else {
                var_A6B0 = var_AFBD - var_AFBF;
            }
            var_A6BC = var_A6B2;
            var_AFF4 = ((long)var_A6B2 << 12) + (long)var_A6B0 * 3000 - (long)var_A6B3 * 2500 + (long)var_A6BD;
            if (var_AFF4 >= 0) {
                var_A6B2 = var_AFF4 >> 12;
                var_A6BD = var_AFF4 & 4095;
            } else {
                var_AFF4 = -var_AFF4;
                var_A6B2 = var_AFF4 >> 12;
                var_A6BD = var_AFF4 & 4095;
                var_A6B2 = -var_A6B2;
                var_A6BD = -var_A6BD;
            }
            if (var_A6B2 >= var_A6C5) {
                var_A6B2 = var_A6C5;
            } else if (var_A6B2 <= -var_A6C5) {
                var_A6B2 = -var_A6C5;
            }
            if (var_A6B2 > var_A6BC + 500) {
                var_A6B2 = var_A6BC + 500;
            } else if (var_A6B2 < var_A6BC - 500) {
                var_A6B2 = var_A6BC - 500;
            }
            var_A6A4 = var_A6B2;
        } else {
            var_A6A4 = 0;
        }
        var_A6B9 = var_A6BE;
        var_A6BE = var_A6E9;
        var_A6E9 = var_A6A4 - var_AFD1;
        var_A868 = var_A86A;
        var_A86A = var_A886;
        var_AFF4 = (var_A86A << 14) + (long)var_A6E9 * var_A892 - (long)var_A6BE * var_A896 + (long)var_A6B8;
        if (var_AFF4 >= 2147483645) {
            var_AFF4 = 2147483645;
        }
        if (var_AFF4 <= -2147483645) {
            var_AFF4 = -2147483645;
        }
        if (var_AFF4 >= 0) {
            var_A886 = (long)(int)(var_AFF4 >> 14);
            var_A6B8 = var_AFF4 & 0x3FFF;
        } else {
            var_AFF4 = -var_AFF4;
            var_A886 = (long)(int)(var_AFF4 >> 14);
            var_A6B8 = var_AFF4 & 0x3FFF;
            var_A886 = -var_A886;
            var_A6B8 = -var_A6B8;
        }
        if (var_A886 > 200 + var_A86A) {
            var_A886 = 200 + var_A86A;
        }
        if (var_A886 < var_A86A - 200) {
            var_A886 = var_A86A - 200;
        }
        if (var_A74E == 1) {
            var_A6BB = var_A886 + ((long long)var_AFBD * (unsigned int)var_A6A0 * var_A757 >> 22);
        } else if (var_A74E == 2) {
            var_A6BB = var_A886;
        }
        var_A6BB = (long)var_A6BB * var_A6A1 >> 12;
        if (var_A6BB > var_A7D8 || var_A6BB < -var_A7D8) {
            var_AFAD++;
            if (var_AFAD > 25) {
                var_AFAD = 0;
                if (var_A73D == 1) {
                    var_A6DE = 1;
                    var_A73E = 1;
                }
            }
        } else {
            var_AFAD = 0;
        }
        if (var_A6BB > var_A7D8) {
            var_A6BB = var_A7D8;
        }
        if (var_A6BB < -var_A7D8) {
            var_A6BB = -var_A7D8;
        }
        if (var_A78C == 1) {
            if (var_AF8B >= 0 && var_AF8B < 192) {
                if (var_A6BB < 0) {
                    var_A6B9 = 0;
                    var_A886 = 0;
                    var_A86A = 0;
                    var_A6E9 = 0;
                    var_A6BE = 0;
                    var_A6B8 = 0;
                    var_A868 = 0;
                    var_A6BB = 0;
                }
            } else if (var_A6BB > 0) {
                var_A868 = 0;
                var_A886 = 0;
                var_A86A = 0;
                var_A6BE = 0;
                var_A6B9 = 0;
                var_A6E9 = 0;
                var_A6B8 = 0;
                var_A6BB = 0;
            }
        }
        if (var_A6BB > 0 || (var_A6BB == 0 && var_AF8B >= 0 && var_AF8B < 192)) {
            var_AF94 = var_A6BB;
            var_AF92 = 0;
            if (var_AF9F == 1) {
                var_AF9F = 0;
                if (var_AF94 > var_A7D8 - 450) {
                    var_AF94 = var_A7D8 - 450;
                }
            }
            if (var_A78C == 1) {
                EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 1;
                var_AFAF = 0;
                if (var_AFAE == 0) {
                    sub_3F2FF0();
                    var_AFAE = 1;
                }
                EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 0;
            }
        } else if (var_A6BB < 0 || (var_A6BB == 0 && var_AF8B >= 192)) {
            var_AF94 = 0;
            var_AF92 = (unsigned long)fabs((float)var_A6BB);
            if (var_AF9F == 0) {
                var_AF9F = 1;
                if (var_AF92 > var_A7D8 - 450) {
                    var_AF92 = var_A7D8 - 450;
                }
            }
            if (var_A78C == 1) {
                EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
                EPwm4Regs.AQCSFRC.bit.CSFA = 0;
                EPwm4Regs.AQCSFRC.bit.CSFB = 1;
                var_AFAE = 0;
                if (var_AFAF == 0) {
                    sub_3F2FF0();
                    var_AFAF = 1;
                }
                EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
                EPwm3Regs.AQCSFRC.bit.CSFA = 0;
                EPwm3Regs.AQCSFRC.bit.CSFB = 0;
            }
        }
    }
    EPwm4Regs.CMPA.half.CMPA = var_AF94;
    EPwm3Regs.CMPA.half.CMPA = var_AF92;
    var_AFFC += (long)var_AF84;
    var_B026 += (unsigned long)var_AF84 * var_AF84;
    var_B022 += (unsigned long)((long)var_AFCE * var_AFCE);
    var_B000 += (long)var_AFCC * var_AFCC;
    var_B00C += (long)var_AFCA * var_AFCA;
    var_B00E += (long)var_AFCB * var_AFCB;
    if (var_A6AC == 1) {
        var_B008 += (long)var_AFCC * var_AFCE;
    } else {
        var_B008 += (long)var_AFCA * var_AFCE;
    }
    var_B010 += (long)var_AFC5 * var_AFC5;
    var_B020 += (long)var_AFC6 * var_AFC6;
    var_B01E += (long)var_AFCD;
    var_B004 += (long)var_AFB5;
    var_AFB0++;
    if ((var_AF9B >= 90 && var_AF9B <= 94) || (var_AF9B >= 282 && var_AF9B <= 286)) {
        var_B002 += (unsigned long)fabs((float)var_AFCC);
        var_AF96++;
    }
    if (var_A74E != 0) {
        if (var_AFA0 == 0) {
            var_AFA0 = 1;
            EPwm3Regs.AQSFRC.bit.RLDCSF = 3;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 3;
        } else {
            EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
            EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
        }
        EPwm3Regs.DBCTL.bit.POLSEL = 2;
        EPwm4Regs.DBCTL.bit.POLSEL = 2;
        if (var_A78C == 0) {
            EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
            EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
            EPwm3Regs.AQCSFRC.bit.CSFA = 0;
            EPwm3Regs.AQCSFRC.bit.CSFB = 0;
            EPwm4Regs.AQCSFRC.bit.CSFA = 0;
            EPwm4Regs.AQCSFRC.bit.CSFB = 0;
        }
    }
    EPwm3Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}

interrupt void control_isr(void)
{
    int s1;
    unsigned int s2;
    s1 = 0;
    s2 = 0;
    if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
        AdcRegs.ADCSOCFRC1.all = 53423;
    }
    if (var_A74F == 0) {
        EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    } else {
        EPwm1Regs.AQCSFRC.bit.CSFA = 0;
    }
    if (var_A75A == 0) {
        EPwm1Regs.AQCSFRC.bit.CSFB = 1;
    } else {
        EPwm1Regs.AQCSFRC.bit.CSFB = 0;
    }
    var_AF88 = var_A6D1;
    if (var_AF82 == 0 && var_AF9B == 0 && var_A6AC == 1) {
        var_AF9B = 0;
    } else {
        var_AF9B++;
        if (var_AF82 == 1) {
            var_AF9B = 1;
            var_AF82 = 0;
        }
    }
    if (var_AF9B == 384) {
        var_AF9B = 0;
        if (var_A6AC == 0) {
            if (var_A7B0 == 0) {
                var_A7D8 = 2344;
            } else {
                var_A7D8 = 1953;
            }
            EPwm1Regs.TBPRD = var_A7D8;
            EPwm3Regs.TBPRD = var_A7D8;
            EPwm4Regs.TBPRD = var_A7D8;
            EPwm5Regs.TBPRD = var_A7D8;
            var_A852 = var_B010;
            var_A84E = var_B020;
            var_A850 = var_B01E;
            var_B010 = 0;
            var_B020 = 0;
            var_B01E = 0;
            var_A86C = var_AFFC;
            var_A8D4 = var_B026;
            var_AFFC = 0;
            var_B026 = 0;
            var_A848 = var_B000;
            var_B000 = 0;
            var_A858 = var_B00C;
            var_B00C = 0;
            var_A8B6 = var_B004;
            var_B004 = 0;
            var_A856 = var_B00E;
            var_B00E = 0;
            var_A85C = var_B008;
            var_B008 = 0;
            var_A7DC = var_AFB0;
            var_AFB0 = 0;
            var_A882 = var_B002;
            var_B002 = 0;
            var_A7E0 = var_AF96;
            var_AF96 = 0;
            var_A8D8 = var_B022;
            var_B022 = 0;
            os_post_isr(1, 2);
        }
    }
    if (var_AF9B == 2 && var_A6C9 == 2 && var_A74E == 0 && var_A7AB == 0) {
        if (((var_A753 == 1 && var_A74A == 1) || var_A74A == 0) && var_A792 > 1600 && var_A754 == 1 && var_A73D == 1) {
            var_A74E = 1;
            var_A6AD = var_A795;
        } else if (((var_A753 == 1 && var_A74A == 1) || var_A74A == 0) && var_A74E != 2 && var_A73D == 0 && var_A775 == 1) {
            var_A74E = 2;
        }
    }
    var_AF8B = var_AF9B + var_A758;
    if (var_AF8B >= 384) {
        var_AF8B -= 384;
    }
    var_AF99 = var_AF9B + var_A758 * (var_AF8A + 1) + var_A77F * var_AF8A;
    if (var_AF99 < 0) {
        var_AF99 += 384;
    }
    if (var_AF99 >= 384) {
        var_AF99 -= 384;
    }
    if ((var_AF99 == 0 || var_AF99 == 192) && var_A7D4 == 1) {
        if (var_A73D == 1) {
            if (var_A74F == 1 || var_A75A == 1) {
                if (var_A6C9 == 0) {
                    var_A6CA = var_A79A;
                    if (var_A6CA < var_A6DC + 100) {
                        var_A6CA = var_A6DC + 100;
                    }
                    if (var_A6CA > var_A825) {
                        var_A6CA = var_A825;
                    }
                    var_A6C9 = 1;
                }
                if (var_A79A > var_A6CA) {
                    var_A6C9 = 2;
                }
                if (var_A6F6 < 3) {
                    if (var_A6CF == 4 && (var_A74F != 1 || var_A75A != 1)) {
                        var_A6F6 = 3;
                        var_A6C9 = 2;
                    }
                    if (var_A6F3 == 0) {
                        if (var_A6F4 < 3000) {
                            var_A6F4 += 30;
                        } else {
                            var_A6F6 = 3;
                            var_A6C9 = 2;
                        }
                    }
                    if (var_A6F3 < 100) {
                        var_A6F3++;
                    }
                    if (var_A6F3 == 100) {
                        var_A6F3 = 0;
                    }
                    if (var_AF88 < var_A6CA - var_A6F4) {
                        var_AF88 = var_A6CA - var_A6F4;
                    }
                    if (var_AF88 > var_A6D1 + 100) {
                        var_AF88 = var_A6D1 + 100;
                    }
                }
            } else {
                var_A6F6 = 3;
                var_A6C9 = 2;
            }
        } else {
            var_A6F6 = 3;
            var_A6C9 = 2;
        }
    }
    if (var_AF8C < 15) {
        var_AF8C++;
    } else {
        var_AF8C = 0;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
    }
    if (var_AF99 == 0 || var_AF99 == 192) {
        var_A6B4 = var_A6B5;
        if (var_A6EF == 1) {
            var_A6B5 = var_AF88 - var_A7D7;
        } else if (var_A6EF == 2) {
            var_A6B5 = var_AF88 - var_A7AE;
        } else {
            var_A6B5 = var_AF88 - var_A79A;
        }
        s1 = var_AF88 - var_A79A;
        if (s1 < -100 && s1 < var_A6B5) {
            var_A6B5 = s1;
        }
    }
    if (var_A6B5 >= 1000) {
        var_A6B5 = 1000;
    }
    if (var_A6B5 <= -1000) {
        var_A6B5 = 64536;
    }
    var_AF98 = var_AF9B + (var_AF8A + 1) * var_A758 + var_A77F * var_AF8A + 96;
    if (var_AF98 < 0) {
        var_AF98 += 384;
    }
    if (var_AF98 >= 384) {
        var_AF98 -= 384;
    }
    if (var_AF99 == 45 && var_A754 == 1) {
        sub_3F1EEF();
    }
    var_AF97 = var_AF9B + 96;
    if (var_AF97 >= 384) {
        var_AF97 -= 384;
    }
    while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    var_AFC3 = AdcResult.ADCRESULT0;
    var_AFC4 = AdcResult.ADCRESULT1;
    var_AFB9 = AdcResult.ADCRESULT2;
    var_AFBA = AdcResult.ADCRESULT3;
    var_AFBC = AdcResult.ADCRESULT5;
    var_AFB6 = AdcResult.ADCRESULT7;
    var_AFC2 = AdcResult.ADCRESULT12;
    var_AFC0 = AdcResult.ADCRESULT14;
    var_AFB8 = AdcResult.ADCRESULT15;
    var_AFB9 -= var_A7EE;
    if (var_AFB9 < 0) {
        var_AFB9 = 0;
    }
    var_AFBA -= var_A7E9;
    if (var_AFBA < 0) {
        var_AFBA = 0;
    }
    var_AFB6 -= var_A800;
    var_AFC0 -= 2048;
    if (var_AFC0 < 0) {
        var_AFC0 = 0;
    }
    var_AFB8 -= var_A7EF;
    var_AFB7 = (var_AFB9 + var_AFB3) >> 1;
    var_AFD2 = (var_AFBA + var_AFB1) >> 1;
    var_AFD3 = (var_AFB8 + var_AFB2) >> 1;
    var_AFD5 = (unsigned long)var_AFC3 * 1516 >> 10;
    var_AFC8 = (unsigned long)var_AFC4 * 1516 >> 10;
    var_AFC9 = (unsigned long)var_AFC2 * 1516 >> 10;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
    var_AFC7 = (unsigned long)var_AFC0 * 3182 >> 10;
    var_AFC5 = (long)var_AFB7 * 827 >> 10;
    var_AFC6 = (long)var_AFD2 * 827 >> 10;
    var_AFCD = (long)var_AFD3 * 980 >> 10;
    var_AFD4 = (unsigned long)var_AFBC * 1516 >> 10;
    if (var_AFD4 > 1000) {
        if (var_AFD4 > var_A825 + 100 && var_A7AF >= 5) {
            sub_3F1DF8(0x400000);
            var_A731 |= 16;
        }
        if ((var_AFD4 > var_A6D1 + 500 || var_AFD4 > var_A825 + 50) && var_A7AF >= 5) {
            s2 = 1;
            if (var_A7CF != 0 && var_A7CF <= 4 && var_A74B == 1) {
                sub_3F2249(0);
                sub_3EFDAE(0);
                var_A731 |= 8;
            }
        } else {
            s2 = 0;
        }
    }
    if (var_A73D == 1 && var_A74E != 0) {
        if (((var_A77B == 1 && var_A753 == 1) || (var_A77B == 0 && var_A775 == 1)) && (var_A778 == 0 || (var_A778 == 1 && var_A775 == 1))) {
            if (var_A6DB > var_AFD4 + 350) {
                var_A6DE = 1;
                var_A73E = 1;
            }
            if (var_A6DB > var_A79A + 150) {
                var_AFA3++;
                if (var_AFA3 >= 48000) {
                    var_A6DE = 1;
                    var_A73E = 1;
                    var_AFA3 = 0;
                }
            } else {
                var_AFA3 = 0;
            }
        } else {
            var_AFA3 = 0;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
        }
    }
    if (var_AFC7 > 6000) {
        var_A73E = 1;
    }
    if (var_AFC7 > 6200) {
        sub_3F1E40(2);
    }
    if (var_A77B == 1 && var_A753 == 1) {
        if (var_A74F == 1) {
            if (var_AF99 == 0 || var_AF99 == 192) {
                var_A752 = var_A6FC;
                if (var_A78E == 0) {
                    var_A6F1 = var_A6F2;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
                    var_A6F2 = var_A6D3 - var_A7D7;
                    var_AFF4 = ((long)var_A6FC << 12) + (long)var_A6F2 * (-1700) + (long)var_A6F1 * 1500 + var_A6FB;
                    if (var_AFF4 >= 0) {
                        var_A6FC = var_AFF4 >> 12;
                        var_A6FB = var_AFF4 & 4095;
                    } else {
                        var_AFF4 = -var_AFF4;
                        var_A6FC = var_AFF4 >> 12;
                        var_A6FB = var_AFF4 & 4095;
                        var_A6FC = -var_A6FC;
                        var_A6FB = -var_A6FB;
                    }
                } else if (var_A78E == 11) {
                    if (var_A854 < var_A8B2 && var_A799 < var_A6C8) {
                        if (var_A6FC < var_A6C2) {
                            var_A6FC += 2;
                        }
                    } else if ((var_A854 > 200 + var_A8B2 || var_A799 > var_A6C8 + 20) && var_A6FC > -100) {
                        var_A6FC -= 2;
                    }
                } else if (var_A78E == 31) {
                    if (var_A854 < var_A8B2 && var_A799 < var_A6C8) {
                        if (var_A6FC < var_A6C2) {
                            var_A6FC++;
                        }
                    } else if ((var_A854 > 200 + var_A8B2 || var_A799 > var_A6C8 + 20) && var_A6FC > -100) {
                        var_A6FC--;
                    }
                } else {
                    var_A6FC = 0;
                }
                if (var_A6FC >= var_A6C0) {
                    var_A6FC = var_A6C0;
                } else if (var_A6FC <= -100) {
                    var_A6FC = 65436;
                }
                if (var_A6FC > var_A752 + 300) {
                    var_A6FC = var_A752 + 300;
                } else if (var_A6FC < var_A752 - 300) {
                    var_A6FC = var_A752 - 300;
                }
                if (var_A6CF == 3 && var_A78E < 10) {
                    var_A6F7 = var_A6FC >> 1;
                    if (var_A6D2 == 2) {
                        var_AF9D = 0;
                        var_A6F7 = var_A6DF >> 1;
                        var_A6F7 += var_A6E6;
                    }
                } else {
                    var_A6F7 = var_A6FC;
                }
            }
            if (var_A6F7 < 0) {
                var_A6F7 = 0;
            }
            var_A6F8 = var_A6FD;
            var_A6FD = var_A6F7 - var_AFB7;
            var_A6E3 = var_A6FA;
            var_AFF4 = ((long)var_A6FA << 12) + (long)var_A6FD * var_A8AA - (long)var_A6F8 * var_A8B0 + (long)var_A6F9;
            if (var_AFF4 >= 0) {
                var_A6FA = var_AFF4 >> 12;
                var_A6F9 = var_AFF4 & 4095;
            } else {
                var_AFF4 = -var_AFF4;
                var_A6FA = var_AFF4 >> 12;
                var_A6F9 = var_AFF4 & 4095;
                var_A6FA = -var_A6FA;
                var_A6F9 = -var_A6F9;
            }
            if (var_A6FA > var_A6E3 + 30) {
                var_A6FA = var_A6E3 + 30;
            } else if (var_A6FA < var_A6E3 - 30) {
                var_A6FA = var_A6E3 - 30;
            }
            if (var_A6FA >= var_A7D8 - 200) {
                var_A6FA = var_A7D8 - 200;
            } else if (var_A6FA <= 0) {
                var_A6FA = 0;
            }
            if (var_A6FA == 0 && (unsigned long)fabs((float)(int)(var_AF88 - var_A7D7)) < 100 && var_A78E == 0) {
                if (var_AF9D < 1200) {
                    var_AF9D++;
                }
                if (var_AF9D >= 1200) {
                    var_A6DA = 1;
                }
            } else {
                var_AF9D = 0;
            }
            var_A6E4 = var_A6FA;
            if (var_A78E > 10 && var_A78E < 30 && var_A6FC == 0) {
                var_A6E4 = 0;
            }
        } else {
            var_AF9D = 0;
        }
    } else {
        var_AF9D = 0;
    }
    if (var_A74F == 0) {
        sub_3F1E92();
    } else if (var_A74F == 1) {
        if (s2 == 1) {
            var_A6FA = 0;
            var_A6E4 = 0;
        }
        EPwm1Regs.CMPA.half.CMPA = var_A7D8 - var_A6E4;
    }
    if (var_A77B == 1 && var_A753 == 1) {
        if (var_A75A == 1) {
            if (var_AF99 == 0 || var_AF99 == 192) {
                var_A6E1 = var_A6DF;
                if (var_A78E == 0) {
                    var_A6E0 = var_A6E5;
if (0) {
                        /* match: a disabled statement; what it was is not known */
                        var_A6DE = 1;
                    }
                    var_A6E5 = var_A6D6 - var_A7AE;
                    var_AFF4 = ((long)var_A6DF << 12) + (long)var_A6E5 * (-1700) + (long)var_A6E0 * 1500 + var_A6E2;
                    if (var_AFF4 >= 0) {
                        var_A6DF = var_AFF4 >> 12;
                        var_A6E2 = var_AFF4 & 4095;
                    } else {
                        var_AFF4 = -var_AFF4;
                        var_A6DF = var_AFF4 >> 12;
                        var_A6E2 = var_AFF4 & 4095;
                        var_A6DF = -var_A6DF;
                        var_A6E2 = -var_A6E2;
                    }
                } else if (var_A78E == 21) {
                    if (var_A854 < var_A8B2 && var_A79E < var_A6C8) {
                        if (var_A6DF < var_A6C1) {
                            var_A6DF += 2;
                        }
                    } else if ((var_A854 > 200 + var_A8B2 || var_A79E > var_A6C8 + 20) && var_A6DF > -100) {
                        var_A6DF -= 2;
                    }
                } else if (var_A78E == 31) {
                    if (var_A79E < var_A799) {
                        if (var_A6DF < var_A6C1) {
                            var_A6DF++;
                        }
                    } else if (var_A79E > var_A799 && var_A6DF > -100) {
                        var_A6DF--;
                    }
                } else {
                    var_A6DF = 0;
                }
                if (var_A6DF >= var_A6BF) {
                    var_A6DF = var_A6BF;
                } else if (var_A6DF <= -100) {
                    var_A6DF = 65436;
                }
                if (var_A6DF > var_A6E1 + 300) {
                    var_A6DF = var_A6E1 + 300;
                } else if (var_A6DF < var_A6E1 - 300) {
                    var_A6DF = var_A6E1 - 300;
                }
                if (var_A6CF == 3 && var_A78E < 10) {
                    var_A6EE = var_A6DF >> 1;
                    if (var_A6D2 == 1) {
                        var_AFA4 = 0;
                        var_A6EE = var_A6FC >> 1;
                        var_A6EE += var_A695;
                    }
                } else {
                    var_A6EE = var_A6DF;
                }
            }
            if (var_A6EE < 0) {
                var_A6EE = 0;
            }
            var_A6EB = var_A6EC;
            var_A6EC = var_A6EE - var_AFD2;
            var_A6EA = var_A6ED;
            var_AFF4 = ((long)var_A6ED << 12) + (long)var_A6EC * var_A8AA - (long)var_A6EB * var_A8B0 + (long)var_A6E8;
            if (var_AFF4 >= 0) {
                var_A6ED = var_AFF4 >> 12;
                var_A6E8 = var_AFF4 & 4095;
            } else {
                var_AFF4 = -var_AFF4;
                var_A6ED = var_AFF4 >> 12;
                var_A6E8 = var_AFF4 & 4095;
                var_A6ED = -var_A6ED;
                var_A6E8 = -var_A6E8;
            }
            if (var_A6ED > var_A6EA + 30) {
                var_A6ED = var_A6EA + 30;
            } else if (var_A6ED < var_A6EA - 30) {
                var_A6ED = var_A6EA - 30;
            }
            if (var_A6ED >= var_A7D8 - 200) {
                var_A6ED = var_A7D8 - 200;
            } else if (var_A6ED <= 0) {
                var_A6ED = 0;
            }
            if (var_A6ED == 0 && (unsigned long)fabs((float)(int)(var_AF88 - var_A7AE)) < 100 && var_A78E == 0) {
                if (var_AFA4 < 1200) {
                    var_AFA4++;
                }
                if (var_AFA4 >= 1200) {
                    var_A6D9 = 1;
                }
            } else {
                var_AFA4 = 0;
            }
            var_A6E7 = var_A6ED;
            if (var_A78E > 10 && var_A78E < 30 && var_A6DF == 0) {
                var_A6E7 = 0;
            }
        } else {
            var_AFA4 = 0;
        }
    } else {
        var_AFA4 = 0;
    }
    if (var_A75A == 0) {
        sub_3F1EA0();
    } else if (var_A75A == 1) {
        if (s2 == 1) {
            var_A6ED = 0;
            var_A6E7 = 0;
        }
        EPwm1Regs.CMPB = var_A7D8 - var_A6E7;
    }
    if (var_A776 == 1 && var_A73E == 0 && var_AFD4 > var_A6DB - 400 && var_A7AB == 0 && var_A8DC.x4 != 1) {
        var_AFF0 = 0;
        sub_3F0351();
        if (var_B00A < 300) {
            var_B00A += 1;
        } else {
            var_A68A++;
            var_B00A = 0;
        }
        if (var_A68A > 766) {
            var_A68A = 766;
        }
        if (var_A68A == 766 && (var_A775 == 1 || var_AFD4 > var_A6DB - 50)) {
            var_A745 = 0;
            var_A747 = 0;
            var_A775 = 1;
            if (var_AF99 == 0 || var_AF99 == 192) {
                if (var_A73D == 0) {
                    if (var_A685 == -10000) {
                        var_A685 = 0;
                    }
                    var_A687 = var_A685;
                    var_A69A = var_A69B;
                    var_A69B = -var_A6B5;
                    var_AFF4 = ((long)var_A685 << 12) + (long)var_A69B * (-1700) + (long)var_A69A * 1500 + var_A684;
                    if (var_AFF4 >= 0) {
                        var_A685 = var_AFF4 >> 12;
                        var_A684 = var_AFF4 & 4095;
                    } else {
                        var_AFF4 = -var_AFF4;
                        var_A685 = var_AFF4 >> 12;
                        var_A684 = var_AFF4 & 4095;
                        var_A685 = -var_A685;
                        var_A684 = -var_A684;
                    }
                    if (var_A685 < var_A779) {
                        var_A685 = var_A779;
                    } else if (var_A685 > 50) {
                        var_A685 = 50;
                    }
                    if (var_A685 > var_A687 + 200) {
                        var_A685 = var_A687 + 200;
                    } else if (var_A685 < var_A687 - 200) {
                        var_A685 = var_A687 - 200;
                    }
                } else {
                    var_A685 = 55536;
                    if (var_A74E == 0) {
                        var_A685 = 0;
                        var_A779 = 0;
                    }
                }
                var_A682 = var_A680;
                var_A681 = var_A686;
                if (var_A769 == 0) {
                    if (var_A7CF <= 3) {
                        var_A686 = var_A7B2 - var_A772;
                    } else {
                        var_A686 = var_A7B2 - var_A771;
                    }
                } else {
                    var_A686 = var_A7B2 - var_A774;
                }
                var_AFF4 = ((long)var_A680 << 12) + (long)var_A686 * 500 - (long)var_A681 * 400 + (long)var_A683;
                if (var_AFF4 >= 0) {
                    var_A680 = var_AFF4 >> 12;
                    var_A683 = var_AFF4 & 4095;
                } else {
                    var_AFF4 = -var_AFF4;
                    var_A680 = var_AFF4 >> 12;
                    var_A683 = var_AFF4 & 4095;
                    var_A680 = -var_A680;
                    var_A683 = -var_A683;
                }
                if (var_A680 < var_A779) {
                    var_A680 = var_A779;
                } else if (var_A680 > 50) {
                    var_A680 = 50;
                }
                if (var_A680 > var_A682 + 200) {
                    var_A680 = var_A682 + 200;
                } else if (var_A680 < var_A682 - 200) {
                    var_A680 = var_A682 - 200;
                }
                if (var_A680 > var_A685) {
                    var_A68F = var_A680;
                } else {
                    var_A68F = var_A685;
                }
            }
            var_A68C = var_A68D;
            var_A68D = var_AFD3 - var_A68F;
            var_A68B = var_A68E;
            var_AFF4 = ((long)var_A68E << 12) + (long)var_A68D * 200 - (long)var_A68C * 150 + (long)var_A689;
            if (var_AFF4 >= 0) {
                var_A68E = var_AFF4 >> 12;
                var_A689 = var_AFF4 & 4095;
            } else {
                var_AFF4 = -var_AFF4;
                var_A68E = var_AFF4 >> 12;
                var_A689 = var_AFF4 & 4095;
                var_A68E = -var_A68E;
                var_A689 = -var_A689;
            }
            if (var_A68E > var_A68B + 300) {
                var_A68E = var_A68B + 300;
            } else if (var_A68E < var_A68B - 300) {
                var_A68E = var_A68B - 300;
            }
            if (var_A68E >= var_A7D8 - 200) {
                var_A68E = var_A7D8 - 200;
            } else if (var_A68E <= 0) {
                var_A68E = 0;
            }
            var_A688 = var_A68E;
        } else {
            var_A688 = 0;
            var_A779 = 0;
        }
        EPwm5Regs.AQCSFRC.bit.CSFA = 0;
        EPwm5Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.AQCSFRC.bit.CSFA = 0;
        EPwm7Regs.AQCSFRC.bit.CSFB = 0;
        EPwm8Regs.AQCSFRC.bit.CSFA = 1;
        EPwm8Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.CMPA.half.CMPA = 1666 - var_A68A;
        EPwm7Regs.CMPB = var_A68A;
        EPwm5Regs.CMPA.half.CMPA = var_A7D8 - var_A688;
        EPwm8Regs.CMPA.half.CMPA = 1666;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = var_A7D8;
    } else if ((var_A776 == 2 && var_A73E == 0 && var_A7AB == 0) || var_A8DC.x4 == 1 || (var_A7AD <= 2400 && var_A73E == 0 && var_A7AB == 0 && var_A8DC.x4 == 0 && var_A8DC.x0 == 1)) {
        var_B00A = 0;
        sub_3F0379();
        if (var_A73D == 0 && var_A73E == 0 && var_AFD4 > 2900 && var_A7AB == 0 && var_AFC9 < 2800 && var_A72C == 0) {
            sub_3F0351();
            if (var_AFC9 < 2800) {
                var_AFA2 = 0;
                var_AFA1++;
                if (var_AFA1 != 0) {
                    var_AFA1 = 0;
                    var_A727 += 50;
                    GpioDataRegs.GPBTOGGLE.bit.GPIO41 = 1;
                }
            } else if (var_AFC9 > 2900) {
                var_AFA1 = 0;
                var_AFA2++;
                if (var_AFA2 != 0) {
                    var_AFA2 = 0;
                    if (var_A727 >= 10) {
                        var_A727 -= 10;
                    }
                }
                var_A72C = 1;
                GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            } else {
                var_AFA2 = 0;
                var_AFA1 = 0;
                var_A72C = 1;
                GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            }
            if (var_A727 >= var_A7D8 - 200) {
                var_A727 = var_A7D8 - 200;
            } else if (var_A727 <= 0) {
                var_A727 = 0;
            }
            EPwm5Regs.AQCSFRC.bit.CSFA = 0;
            EPwm5Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.AQCSFRC.bit.CSFA = 1;
            EPwm7Regs.AQCSFRC.bit.CSFB = 1;
            EPwm8Regs.AQCSFRC.bit.CSFA = 1;
            EPwm8Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.CMPA.half.CMPA = 1666;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = var_A7D8 - var_A727;
            EPwm8Regs.CMPA.half.CMPA = 1666;
            EPwm8Regs.CMPB = 0;
            EPwm5Regs.CMPB = var_A7D8;
        } else {
            var_A727 = 0;
            var_A72C = 1;
            GpioDataRegs.GPBCLEAR.bit.GPIO41 = 1;
            if (var_AFC9 >= 2500 && var_A73D == 0) {
                var_AFF0 = 100;
                if (var_A698 < 766) {
                    var_A698 += 10;
                } else {
                    var_A698 = 766;
                }
            } else if (var_AFF0 < 100) {
                var_AFF0 += 1;
            } else {
                var_A698++;
                var_AFF0 = 0;
            }
            if (var_AFC9 < 1500 && var_A698 < 766 && var_A8DC.x4 != 1 && var_A698 > 30) {
                var_A698 = 30;
            }
            if (var_A698 > 766) {
                var_A698 = 766;
                var_A726 = 1;
            }
            if (var_A698 == 766 && (var_A7AD < var_A79A + 120 || var_A8DC.x4 == 1)) {
                if (var_A7AD < var_A79A + 120) {
                    var_A8DC.x4 = 0;
                }
                if (var_AFD4 > var_A6DB - 50) {
                    var_A775 = 1;
                }
                var_A76A = 0;
                if (var_AFA5 < 15) {
                    var_AFA5++;
                } else {
                    var_AFA5 = 0;
                }
                if (var_A7D4 == 1 && var_A73D == 1 && var_A8DC.x4 != 1) {
                    var_A69D = var_A77C;
                    if (var_A74E == 0) {
                        var_A69D = 0;
                        var_A77C = 0;
                    }
                } else if (var_AFA5 == 1 || var_A8DC.x4 == 1) {
                    var_A697 = var_A694;
                    var_A694 = var_A6D1 - var_AFD4;
                    var_A690 = var_A696;
                    var_AFF4 = ((long)var_A696 << 12) + (long)var_A694 * 8000 - (long)var_A697 * 6000 + (long)var_A691;
                    if (var_AFF4 >= 0) {
                        var_A696 = var_AFF4 >> 12;
                        var_A691 = var_AFF4 & 4095;
                    } else {
                        var_AFF4 = -var_AFF4;
                        var_A696 = var_AFF4 >> 12;
                        var_A691 = var_AFF4 & 4095;
                        var_A696 = -var_A696;
                        var_A691 = -var_A691;
                    }
                    if (var_A696 >= var_A77C) {
                        var_A696 = var_A77C;
                    } else if (var_A696 <= -50) {
                        var_A696 = 65486;
                    }
                    var_A69D = var_A696;
                }
                var_A692 = var_A693;
                var_A693 = var_A69D - var_AFD3;
                var_A699 = var_A69C;
                var_AFF4 = ((long)var_A69C << 12) + (long)var_A693 * 700 - (long)var_A692 * 500 + (long)var_A69F;
                if (var_AFF4 >= 0) {
                    var_A69C = var_AFF4 >> 12;
                    var_A69F = var_AFF4 & 4095;
                } else {
                    var_AFF4 = -var_AFF4;
                    var_A69C = var_AFF4 >> 12;
                    var_A69F = var_AFF4 & 4095;
                    var_A69C = -var_A69C;
                    var_A69F = -var_A69F;
                }
                if (var_A69C >= var_A7D8 - 200) {
                    var_A69C = var_A7D8 - 200;
                } else if (var_A69C <= 0) {
                    var_A69C = 0;
                }
                var_A69E = var_A69C;
            } else {
                var_A69E = 0;
                var_A77C = 0;
            }
            EPwm5Regs.AQCSFRC.bit.CSFA = 1;
            EPwm5Regs.AQCSFRC.bit.CSFB = 0;
            EPwm8Regs.AQCSFRC.bit.CSFA = 0;
            EPwm8Regs.AQCSFRC.bit.CSFB = 0;
            EPwm7Regs.AQCSFRC.bit.CSFA = 1;
            EPwm7Regs.AQCSFRC.bit.CSFB = 1;
            EPwm7Regs.CMPA.half.CMPA = 1666;
            EPwm7Regs.CMPB = 0;
            EPwm5Regs.CMPA.half.CMPA = var_A7D8;
            EPwm8Regs.CMPA.half.CMPA = 1666 - var_A698;
            EPwm8Regs.CMPB = var_A698;
            if (s2 == 1) {
                var_A69C = 0;
                var_A69E = 0;
            }
            EPwm5Regs.CMPB = var_A7D8 - var_A69E;
        }
    } else {
        var_A775 = 0;
        var_AFA5 = 0;
        if (var_A73E == 1) {
            var_A73E = 0;
            if (var_A776 != 0 && var_A753 == 0) {
                sub_3F1E72();
            }
        }
        var_AFF0 = 0;
        var_B00A = 0;
        sub_3F0351();
        sub_3F0379();
        EPwm5Regs.AQCSFRC.bit.CSFA = 1;
        EPwm5Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.AQCSFRC.bit.CSFA = 1;
        EPwm7Regs.AQCSFRC.bit.CSFB = 1;
        EPwm8Regs.AQCSFRC.bit.CSFA = 1;
        EPwm8Regs.AQCSFRC.bit.CSFB = 1;
        EPwm7Regs.CMPA.half.CMPA = 1666;
        EPwm7Regs.CMPB = 0;
        EPwm5Regs.CMPA.half.CMPA = var_A7D8;
        EPwm8Regs.CMPA.half.CMPA = 1666;
        EPwm8Regs.CMPB = 0;
        EPwm5Regs.CMPB = var_A7D8;
    }
    var_AFF8 += (long)var_AFD5;
    var_B018 += (long)var_AFC8;
    var_AFF6 += (long)var_AFD4;
    var_B014 += (long)var_AFC9;
    var_B016 += (long)var_AFC7;
    var_AFD7++;
    if (var_AF99 == 96 || var_AF99 == 288) {
        var_A880 = var_AFF8;
        var_A87A = var_B018;
        var_A870 = var_AFF6;
        var_A87C = var_B014;
        var_A88C = var_B016;
        var_A7E1 = var_AFD7;
        var_AFF8 = 0;
        var_B018 = 0;
        var_AFF6 = 0;
        var_B014 = 0;
        var_B016 = 0;
        var_AFD7 = 0;
        os_post_isr(3, 1);
    }
    if (var_AFD8 < 1152) {
        var_AFD8++;
        var_AFFE += (long)var_AFD0;
    } else if (var_AFD8 == 1152) {
        var_A7DB = var_AFD8;
        var_AFD8 = 0;
        var_A8BA = var_AFFE;
        var_AFFE = 0;
    }
    EPwm4Regs.ETCLR.bit.INT = 1;
    PieCtrlRegs.PIEACK.all = 4;
}


