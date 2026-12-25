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


void sub_3F29AC(void)
{
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    (*Device_cal)();
    EDIS;
    EALLOW;
    AdcRegs.ADCCTL1.bit.ADCBGPWD = 1;
    AdcRegs.ADCCTL1.bit.ADCREFPWD = 1;
    AdcRegs.ADCCTL1.bit.ADCPWDN = 1;
    AdcRegs.ADCCTL1.bit.ADCENABLE = 1;
    AdcRegs.ADCCTL1.bit.ADCREFSEL = 1;
    EDIS;
    DSP28x_usDelay(17998);
    EALLOW;
    AdcRegs.ADCCTL2.bit.CLKDIV2EN = 1;
    EDIS;
    DSP28x_usDelay(17998);
}

void sub_3F29D7(void)
{
    EALLOW;
    GpioCtrlRegs.AIOMUX1.bit.AIO2 = 2;
    GpioCtrlRegs.AIOMUX1.bit.AIO4 = 2;
    GpioCtrlRegs.AIOMUX1.bit.AIO6 = 2;
    GpioCtrlRegs.AIOMUX1.bit.AIO10 = 2;
    GpioCtrlRegs.AIOMUX1.bit.AIO12 = 2;
    GpioCtrlRegs.AIOMUX1.bit.AIO14 = 2;
    EDIS;
}

void sub_3F29F9(void)
{
    unsigned int s1;
    EALLOW;
    AdcRegs.ADCCTL1.bit.ADCREFSEL = 0;
    AdcRegs.ADCCTL1.bit.VREFLOCONV = 1;
    sub_3F2A20(13);
    AdcRegs.ADCOFFTRIM.bit.OFFTRIM = 80;
    s1 = sub_3F2A95();
    AdcRegs.ADCOFFTRIM.bit.OFFTRIM = 80 - s1;
    AdcRegs.ADCCTL1.bit.VREFLOCONV = 0;
    EDIS;
}

void sub_3F2A20(unsigned int a1)
{
    AdcRegs.ADCSOC0CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC1CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC2CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC3CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC4CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC5CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC6CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC7CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC8CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC9CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC10CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC11CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC12CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC13CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC14CTL.bit.CHSEL = a1;
    AdcRegs.ADCSOC15CTL.bit.CHSEL = a1;
}

unsigned int sub_3F2A95(void)
{
    unsigned long s2;
    unsigned int s3;
    unsigned int s4;
    unsigned int s5;
    unsigned int s6;
    s3 = 0;
    s4 = 256;
    s2 = 0;
    s5 = 999;
    s6 = 6;
    AdcRegs.ADCSOC0CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC1CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC2CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC3CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC4CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC5CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC6CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC7CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC8CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC9CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC10CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC11CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC12CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC13CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC14CTL.bit.ACQPS = s6;
    AdcRegs.ADCSOC15CTL.bit.ACQPS = s6;
    AdcRegs.INTSEL1N2.bit.INT1E = 1;
    AdcRegs.INTSEL1N2.bit.INT2E = 1;
    AdcRegs.INTSEL1N2.bit.INT1CONT = 0;
    AdcRegs.INTSEL1N2.bit.INT2CONT = 0;
    AdcRegs.ADCCTL1.bit.INTPULSEPOS = 1;
    AdcRegs.INTSEL1N2.bit.INT1SEL = 6;
    AdcRegs.INTSEL1N2.bit.INT2SEL = 14;
    AdcRegs.ADCINTSOCSEL1.bit.SOC0 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC1 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC2 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC3 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC4 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC5 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC6 = 2;
    AdcRegs.ADCINTSOCSEL1.bit.SOC7 = 2;
    AdcRegs.ADCINTSOCSEL2.bit.SOC8 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC9 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC10 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC11 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC12 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC13 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC14 = 1;
    AdcRegs.ADCINTSOCSEL2.bit.SOC15 = 1;
    DSP28x_usDelay(17998);
    AdcRegs.ADCSOCFRC1.all = 255;
    while (s3 < s4) {
        L_3F2B68:;
        if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
            goto L_3F2B68;
        }
        AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
        s2 = (long)AdcResult.ADCRESULT0 + s2;
        s2 = (long)AdcResult.ADCRESULT1 + s2;
        s2 = (long)AdcResult.ADCRESULT2 + s2;
        s2 = (long)AdcResult.ADCRESULT3 + s2;
        s2 = (long)AdcResult.ADCRESULT4 + s2;
        s2 = (long)AdcResult.ADCRESULT5 + s2;
        s2 = (long)AdcResult.ADCRESULT6 + s2;
        while (AdcRegs.ADCSOCFLG1.bit.SOC9 == 1);
        s2 = (long)AdcResult.ADCRESULT7 + s2;
        while (AdcRegs.ADCINTFLG.bit.ADCINT2 == 0);
        AdcRegs.ADCINTFLGCLR.bit.ADCINT2 = 1;
        s2 = (long)AdcResult.ADCRESULT8 + s2;
        s2 = (long)AdcResult.ADCRESULT9 + s2;
        s2 = (long)AdcResult.ADCRESULT10 + s2;
        s2 = (long)AdcResult.ADCRESULT11 + s2;
        s2 = (long)AdcResult.ADCRESULT12 + s2;
        s2 = (long)AdcResult.ADCRESULT13 + s2;
        s2 = (long)AdcResult.ADCRESULT14 + s2;
        while (AdcRegs.ADCSOCFLG1.bit.SOC1 == 1);
        s2 = (long)AdcResult.ADCRESULT15 + s2;
        s3 += 16;
    }
    AdcRegs.INTSEL1N2.bit.INT1E = 0;
    AdcRegs.INTSEL1N2.bit.INT2E = 0;
    while (AdcRegs.ADCSOCFLG1.all != 0);
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    AdcRegs.ADCINTFLGCLR.bit.ADCINT2 = 1;
    AdcRegs.ADCINTOVFCLR.bit.ADCINT1 = 1;
    AdcRegs.ADCINTOVFCLR.bit.ADCINT2 = 1;
    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = 1;
    while ((AdcRegs.SOCPRICTL.all & 31) != 1);
    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = 0;
    while ((AdcRegs.SOCPRICTL.all & 31) != 0);
    s5 = s2 / s4;
    return s5;
}
