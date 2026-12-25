// cflags: -Ooff
/* F2806x_Adc.c: TI's ADC file: power-up, analogue pins and the offset self calibration. */
#include "globals.h"

#define Device_cal (void (*)(void))0x3D7C80

/* TI's: powers the ADC up and loads the factory calibration. */
void InitAdc(void)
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

/* TI's: makes the analogue pins inputs of the ADC. */
void InitAdcAio(void)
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

/* TI's: measures the ADC's offset on its own ground and sets the offset trim. */
void AdcOffsetSelfCal(void)
{
    unsigned int AdcConvMean;
    EALLOW;
    AdcRegs.ADCCTL1.bit.ADCREFSEL = 0;
    AdcRegs.ADCCTL1.bit.VREFLOCONV = 1;
    AdcChanSelect(13);
    AdcRegs.ADCOFFTRIM.bit.OFFTRIM = 80;
    AdcConvMean = AdcConversion();
    AdcRegs.ADCOFFTRIM.bit.OFFTRIM = 80 - AdcConvMean;
    AdcRegs.ADCCTL1.bit.VREFLOCONV = 0;
    EDIS;
}

/* TI's: puts all 16 conversions on one channel. */
void AdcChanSelect(unsigned int ch_no)
{
    AdcRegs.ADCSOC0CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC1CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC2CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC3CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC4CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC5CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC6CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC7CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC8CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC9CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC10CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC11CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC12CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC13CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC14CTL.bit.CHSEL = ch_no;
    AdcRegs.ADCSOC15CTL.bit.CHSEL = ch_no;
}

/* TI's: the mean of 256 conversions, two sets of 8 in turn. */
unsigned int AdcConversion(void)
{
    unsigned long Sum;
    unsigned int index;
    unsigned int SampleSize;
    unsigned int Mean;
    unsigned int ACQPS_Value;
    index = 0;
    SampleSize = 256;
    Sum = 0;
    Mean = 999;
    ACQPS_Value = 6;
    AdcRegs.ADCSOC0CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC1CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC2CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC3CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC4CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC5CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC6CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC7CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC8CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC9CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC10CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC11CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC12CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC13CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC14CTL.bit.ACQPS = ACQPS_Value;
    AdcRegs.ADCSOC15CTL.bit.ACQPS = ACQPS_Value;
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
    while (index < SampleSize) {
        L_3F2B68:;
        if (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {
            goto L_3F2B68;
        }
        AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
        Sum = (long)AdcResult.ADCRESULT0 + Sum;
        Sum = (long)AdcResult.ADCRESULT1 + Sum;
        Sum = (long)AdcResult.ADCRESULT2 + Sum;
        Sum = (long)AdcResult.ADCRESULT3 + Sum;
        Sum = (long)AdcResult.ADCRESULT4 + Sum;
        Sum = (long)AdcResult.ADCRESULT5 + Sum;
        Sum = (long)AdcResult.ADCRESULT6 + Sum;
        while (AdcRegs.ADCSOCFLG1.bit.SOC9 == 1);
        Sum = (long)AdcResult.ADCRESULT7 + Sum;
        while (AdcRegs.ADCINTFLG.bit.ADCINT2 == 0);
        AdcRegs.ADCINTFLGCLR.bit.ADCINT2 = 1;
        Sum = (long)AdcResult.ADCRESULT8 + Sum;
        Sum = (long)AdcResult.ADCRESULT9 + Sum;
        Sum = (long)AdcResult.ADCRESULT10 + Sum;
        Sum = (long)AdcResult.ADCRESULT11 + Sum;
        Sum = (long)AdcResult.ADCRESULT12 + Sum;
        Sum = (long)AdcResult.ADCRESULT13 + Sum;
        Sum = (long)AdcResult.ADCRESULT14 + Sum;
        while (AdcRegs.ADCSOCFLG1.bit.SOC1 == 1);
        Sum = (long)AdcResult.ADCRESULT15 + Sum;
        index += 16;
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
    Mean = Sum / SampleSize;
    return Mean;
}
