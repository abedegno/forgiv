// cflags: -Ooff
/* The start-up set-up of the device. main calls init_system first. The functions with TI's names
   are TI's F2806x support code, or that code with this firmware's settings. */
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
#include "F2806x_GlobalPrototypes.h"
#include "util.h"
#include "os.h"
#include "sci.h"
#include "init.h"

#define DELAY_US(A) DSP28x_usDelay(((((long double) A * 1000.0L) / (long double)11.111L) - 9.0L) / 5.0L)
#define Device_cal (void (*)(void))0x3D7C80

/* the linker's symbols */
extern Uint16 RamfuncsRunStart[], RamfuncsLoadStart[], RamfuncsLoadSize[];

/* the ADC sample blocks InitAdc clears */
extern struct { Uint16 w[60]; } adc_ch;
extern struct { Uint16 w[44]; } meas_fast;

/* Sets up the device: system control, the PIE, the ramfuncs copy and InitFlash, GPIO, ADC, DMA,
   SCI, timer 2, eCAP1, the forced trips, ePWM, the ADC offsets. Then the vectors and the PIE
   enables: 2.3, 3.4, 4.1, 4.2 and 9.1..9.4. */
void init_system(void)
{
    DINT;
    IER = 0x0000;
    IFR = 0x0000;
    InitSysCtrl();
    InitPieCtrl();
    InitPieVectTable();
    memcpy(RamfuncsRunStart, RamfuncsLoadStart, (Uint32)RamfuncsLoadSize);
    InitFlash();
    InitGpio();
    InitAdc();
    InitDmaAdc();
    sci_init();
    timer2_init();
    InitECap();
    epwm_trip_force();
    InitEPwm();
    adc_offset_measure();
    EALLOW;
    PieVectTable.TINT2 = &timer2_isr;
    PieVectTable.USER12 = &os_ctx_sw_isr;
    PieVectTable.SCIRXINTA = &scia_rx_isr;
    PieVectTable.SCITXINTA = &scia_tx_isr;
    PieVectTable.EPWM4_INT = &control_isr;
    PieVectTable.EPWM3_TZINT = &tz_trip_isr;
    PieVectTable.ECAP1_INT = &grid_period_isr;
    PieVectTable.SCIRXINTB = &scib_rx_isr;
    PieVectTable.SCITXINTB = &scib_tx_isr;
    EDIS;
    DINT;
    IER = 0x0000;
    IFR = 0x0000;
    IER = 0x210E;
    PieCtrlRegs.PIEIER2.bit.INTx3 = 1;
    PieCtrlRegs.PIEIER3.bit.INTx4 = 1;
    PieCtrlRegs.PIEIER4.bit.INTx1 = 1;
    PieCtrlRegs.PIEIER4.bit.INTx2 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx1 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx2 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx3 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx4 = 1;
}

/* TI's: watchdog off, the ADC calibration from OTP, the crystal, the PLL and the clocks. */
void InitSysCtrl(void)
{
    EALLOW;
    SysCtrlRegs.WDCR = 0x0068;
    EDIS;
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    (*Device_cal)();
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 0;
    EDIS;
    XtalOscSel();
    InitPll(9, 2);
    InitPeripheralClocks();
}

/* TI's: switches the clock source from the internal oscillator to the crystal. */
void XtalOscSel(void)
{
    EALLOW;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 0;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 1;
    EDIS;
}

/* TI's: sets the PLL multiplier val and the divider divsel, waiting for the PLL to lock. */
void InitPll(unsigned int val, unsigned int divsel)
{
    if (SysCtrlRegs.PLLSTS.bit.MCLKSTS != 0) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKCLR = 1;
        EDIS;
    }
    if (SysCtrlRegs.PLLSTS.bit.DIVSEL != 0) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 0;
        EDIS;
    }
    if (SysCtrlRegs.PLLCR.bit.DIV != val) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 1;
        SysCtrlRegs.PLLCR.bit.DIV = val;
        EDIS;
        EALLOW;
        SysCtrlRegs.WDCR = 0x0068;
        EDIS;
        while (SysCtrlRegs.PLLSTS.bit.PLLLOCKS != 1) {
        }
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 0;
        EDIS;
    }
    if ((divsel == 1) || (divsel == 2)) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = divsel;
        EDIS;
    }
    if (divsel == 3) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 2;
        DELAY_US(50L);
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 3;
        EDIS;
    }
}

/* TI's, with this firmware's set of clocks. */
void InitPeripheralClocks(void)
{
    EALLOW;
    GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 3;
    SysCtrlRegs.LOSPCP.all = 0x0002;
    SysCtrlRegs.XCLK.bit.XCLKOUTDIV = 2;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.ECAP1ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM1ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM3ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM4ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM5ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM7ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM8ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER0ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER1ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER2ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.DMAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SCIBENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;
}

/* TI's: turns the PIE off, clears every enable and flag, turns it on and acknowledges all. */
void InitPieCtrl(void)
{
    PieCtrlRegs.PIECTRL.bit.ENPIE = 0;
    PieCtrlRegs.PIEIER1.all = 0;
    PieCtrlRegs.PIEIER2.all = 0;
    PieCtrlRegs.PIEIER3.all = 0;
    PieCtrlRegs.PIEIER4.all = 0;
    PieCtrlRegs.PIEIER5.all = 0;
    PieCtrlRegs.PIEIER6.all = 0;
    PieCtrlRegs.PIEIER7.all = 0;
    PieCtrlRegs.PIEIER8.all = 0;
    PieCtrlRegs.PIEIER9.all = 0;
    PieCtrlRegs.PIEIER10.all = 0;
    PieCtrlRegs.PIEIER11.all = 0;
    PieCtrlRegs.PIEIER12.all = 0;
    PieCtrlRegs.PIEIFR1.all = 0;
    PieCtrlRegs.PIEIFR2.all = 0;
    PieCtrlRegs.PIEIFR3.all = 0;
    PieCtrlRegs.PIEIFR4.all = 0;
    PieCtrlRegs.PIEIFR5.all = 0;
    PieCtrlRegs.PIEIFR6.all = 0;
    PieCtrlRegs.PIEIFR7.all = 0;
    PieCtrlRegs.PIEIFR8.all = 0;
    PieCtrlRegs.PIEIFR9.all = 0;
    PieCtrlRegs.PIEIFR10.all = 0;
    PieCtrlRegs.PIEIFR11.all = 0;
    PieCtrlRegs.PIEIFR12.all = 0;
    PieCtrlRegs.PIECTRL.bit.ENPIE = 1;
    PieCtrlRegs.PIEACK.all = 0xFFFF;
}

/* TI's: copies PieVectTableInit to the PIE vector table. */
void InitPieVectTable(void)
{
    int i;
    unsigned long *Source = (void *)&PieVectTableInit;    /* TI's order (F2806x_PieVect.c) */
    unsigned long *Dest = (void *)&PieVectTable;
    Source = Source + 3;
    Dest = Dest + 3;
    EALLOW;
    for (i = 0; i < 125; i++) *Dest++ = *Source++;
    EDIS;
    PieCtrlRegs.PIECTRL.bit.ENPIE = 1;
}

/* TI's: trims the ADC offset (ADCOFFTRIM) by converting VREFLO with the internal reference. */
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

/* TI's: points all 16 SOCs at channel ch_no. */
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

/* TI's: converts 512 samples on all SOCs and returns their mean. */
unsigned int AdcConversion(void)
{
    unsigned int index, SampleSize, Mean, ACQPS_Value;
    unsigned long Sum;
    index = 0;
    SampleSize = 512;
    Sum = 0;
    Mean = 999;
    ACQPS_Value = 40;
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
    DELAY_US(1000L);
    AdcRegs.ADCSOCFRC1.all = 0x00FF;
    while (index < SampleSize) {
        while (AdcRegs.ADCINTFLG.bit.ADCINT1 == 0) {}
        AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
        Sum += AdcResult.ADCRESULT0;
        Sum += AdcResult.ADCRESULT1;
        Sum += AdcResult.ADCRESULT2;
        Sum += AdcResult.ADCRESULT3;
        Sum += AdcResult.ADCRESULT4;
        Sum += AdcResult.ADCRESULT5;
        Sum += AdcResult.ADCRESULT6;
        while (AdcRegs.ADCSOCFLG1.bit.SOC9 == 1) {}
        Sum += AdcResult.ADCRESULT7;
        while (AdcRegs.ADCINTFLG.bit.ADCINT2 == 0) {}
        AdcRegs.ADCINTFLGCLR.bit.ADCINT2 = 1;
        Sum += AdcResult.ADCRESULT8;
        Sum += AdcResult.ADCRESULT9;
        Sum += AdcResult.ADCRESULT10;
        Sum += AdcResult.ADCRESULT11;
        Sum += AdcResult.ADCRESULT12;
        Sum += AdcResult.ADCRESULT13;
        Sum += AdcResult.ADCRESULT14;
        while (AdcRegs.ADCSOCFLG1.bit.SOC1 == 1) {}
        Sum += AdcResult.ADCRESULT15;
        index += 16;
    }
    AdcRegs.INTSEL1N2.bit.INT1E = 0;
    AdcRegs.INTSEL1N2.bit.INT2E = 0;
    while (AdcRegs.ADCSOCFLG1.all != 0) {}
    AdcRegs.ADCINTFLGCLR.bit.ADCINT1 = 1;
    AdcRegs.ADCINTFLGCLR.bit.ADCINT2 = 1;
    AdcRegs.ADCINTOVFCLR.bit.ADCINT1 = 1;
    AdcRegs.ADCINTOVFCLR.bit.ADCINT2 = 1;
    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = 1;
    while (AdcRegs.SOCPRICTL.bit.SOCPRIORITY != 1);
    AdcRegs.SOCPRICTL.bit.SOCPRIORITY = 0;
    while (AdcRegs.SOCPRICTL.bit.SOCPRIORITY != 0);
    Mean = Sum / SampleSize;
    return Mean;
}

/* Powers the ADC up, runs the offset self-calibration and sets the 16 SOCs: channel n for SOC n,
   trigger 0xB, the same sample window for all. Clears the sample blocks. */
void InitAdc(void)
{
    unsigned int acqps;
    acqps = 6;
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
    DELAY_US(1000);
    EALLOW;
    AdcRegs.ADCCTL2.bit.CLKDIV2EN = 1;
    AdcRegs.ADCCTL2.bit.CLKDIV4EN = 0;
    EDIS;
    DELAY_US(1000);
    AdcOffsetSelfCal();
    EALLOW;
    AdcRegs.ADCCTL1.bit.ADCREFSEL = 1;
    EDIS;
    iq_consts_init();
    EALLOW;
    AdcRegs.ADCCTL2.bit.ADCNONOVERLAP = 1;
    AdcRegs.ADCCTL1.bit.INTPULSEPOS = 1;
    AdcRegs.INTSEL1N2.bit.INT1E = 1;
    AdcRegs.INTSEL1N2.bit.INT1CONT = 0;
    AdcRegs.INTSEL1N2.bit.INT1SEL = 0xF;
    AdcRegs.ADCSOC0CTL.bit.CHSEL = 0;
    AdcRegs.ADCSOC1CTL.bit.CHSEL = 1;
    AdcRegs.ADCSOC2CTL.bit.CHSEL = 2;
    AdcRegs.ADCSOC3CTL.bit.CHSEL = 3;
    AdcRegs.ADCSOC4CTL.bit.CHSEL = 4;
    AdcRegs.ADCSOC5CTL.bit.CHSEL = 5;
    AdcRegs.ADCSOC6CTL.bit.CHSEL = 6;
    AdcRegs.ADCSOC7CTL.bit.CHSEL = 7;
    AdcRegs.ADCSOC8CTL.bit.CHSEL = 8;
    AdcRegs.ADCSOC9CTL.bit.CHSEL = 9;
    AdcRegs.ADCSOC10CTL.bit.CHSEL = 0xA;
    AdcRegs.ADCSOC11CTL.bit.CHSEL = 0xB;
    AdcRegs.ADCSOC12CTL.bit.CHSEL = 0xC;
    AdcRegs.ADCSOC13CTL.bit.CHSEL = 0xD;
    AdcRegs.ADCSOC14CTL.bit.CHSEL = 0xE;
    AdcRegs.ADCSOC15CTL.bit.CHSEL = 0xF;
    AdcRegs.ADCSOC0CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC1CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC2CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC3CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC4CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC5CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC6CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC7CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC8CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC9CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC10CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC11CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC12CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC13CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC14CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC15CTL.bit.TRIGSEL = 0xB;
    AdcRegs.ADCSOC0CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC1CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC2CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC3CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC4CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC5CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC6CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC7CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC8CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC9CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC10CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC11CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC12CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC13CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC14CTL.bit.ACQPS = acqps;
    AdcRegs.ADCSOC15CTL.bit.ACQPS = acqps;
    EDIS;
    memset(&adc_ch, 0, sizeof(adc_ch));
    memset(&meas_fast, 0, sizeof(meas_fast));
}

/* The pin set-up. */
void InitGpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPADIR.all = 0;
    GpioCtrlRegs.GPAPUD.all = 0xFFFFFFFF;
    GpioCtrlRegs.GPAPUD.bit.GPIO0 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO0 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO5 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO5 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO7 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO10 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO10 = 1;
    GpioDataRegs.GPASET.bit.GPIO10 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO11 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO11 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO11 = 1;
    GpioDataRegs.GPACLEAR.bit.GPIO11 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO15 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO15 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO15 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO16 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO16 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO16 = 3;
    GpioCtrlRegs.GPAPUD.bit.GPIO17 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO17 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO17 = 3;
    GpioCtrlRegs.GPAPUD.bit.GPIO18 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO18 = 2;
    GpioCtrlRegs.GPAPUD.bit.GPIO23 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO23 = 3;
    GpioCtrlRegs.GPAPUD.bit.GPIO20 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO20 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO20 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO21 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO21 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO21 = 1;
    GpioDataRegs.GPASET.bit.GPIO21 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO22 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO22 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO22 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO24 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO24 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO25 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO25 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO25 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO26 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO26 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO26 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO27 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO27 = 1;
    GpioDataRegs.GPASET.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO28 = 0;
    GpioCtrlRegs.GPAQSEL2.bit.GPIO28 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO28 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO29 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO29 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;
    GpioDataRegs.GPASET.bit.GPIO31 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO32 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO32 = 1;
    GpioCtrlRegs.GPBDIR.bit.GPIO32 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO33 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO33 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO33 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO39 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO39 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO39 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO30 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO30 = 3;
    GpioCtrlRegs.GPBPUD.bit.GPIO44 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO44 = 3;
    GpioCtrlRegs.GPBPUD.bit.GPIO41 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO41 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO41 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO42 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO42 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO43 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO43 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO50 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO50 = 3;
    GpioCtrlRegs.GPBQSEL2.bit.GPIO50 = 3;
    GpioCtrlRegs.GPBPUD.bit.GPIO52 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO52 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO52 = 1;
    GpioDataRegs.GPBSET.bit.GPIO52 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO53 = 1;
    GpioDataRegs.GPBSET.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO54 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO54 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO54 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO55 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO55 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO55 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO56 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO56 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO56 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO57 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO57 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO57 = 1;
    GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
    EDIS;
}

/* SCI-A and SCI-B: 8 data bits, no parity, BRR 0x0124, FIFO off, interrupts on. */
void sci_init(void)
{
    SciaRegs.SCICCR.all = 0x0007;
    SciaRegs.SCICTL1.all = 0x0003;
    SciaRegs.SCIHBAUD = 0x0001;
    SciaRegs.SCILBAUD = 0x0024;
    SciaRegs.SCICTL2.bit.TXINTENA = 1;
    SciaRegs.SCICTL2.bit.RXBKINTENA = 1;
    SciaRegs.SCICTL1.bit.RXERRINTENA = 1;
    SciaRegs.SCICTL1.all = 0x0023;
    ScibRegs.SCICCR.all = 0x0007;
    ScibRegs.SCICTL1.all = 0x0003;
    ScibRegs.SCIHBAUD = 0x0001;
    ScibRegs.SCILBAUD = 0x0024;
    ScibRegs.SCICTL2.bit.TXINTENA = 1;
    ScibRegs.SCICTL2.bit.RXBKINTENA = 1;
    ScibRegs.SCICTL1.bit.RXERRINTENA = 1;
    ScibRegs.SCICTL1.all = 0x0023;
}

/* CPU timer 2 as the RTOS tick: 1000 us at 90 MHz, interrupt on, started. */
void timer2_init(void)
{
    CpuTimer2.RegsAddr = &CpuTimer2Regs;
    CpuTimer2Regs.PRD.all = 0xFFFFFFFF;
    CpuTimer2Regs.TPR.all = 0;
    CpuTimer2Regs.TPRH.all = 0;
    CpuTimer2Regs.TCR.bit.TSS = 1;
    CpuTimer2Regs.TCR.bit.TRB = 1;
    CpuTimer2.InterruptCount = 0;
    ConfigCpuTimer(&CpuTimer2, 90, 1000);
    CpuTimer2Regs.TCR.bit.TSS = 0;
}

/* TI's: sets Timer's period to Freq (MHz) x Period (us) clocks, stopped, with its interrupt on. */
void ConfigCpuTimer(struct CPUTIMER_VARS *Timer, float Freq, float Period)
{
    unsigned long PeriodInClocks;
    Timer->CPUFreqInMHz = Freq;
    Timer->PeriodInUSec = Period;
    PeriodInClocks = (long)(Freq * Period);
    Timer->RegsAddr->PRD.all = PeriodInClocks - 1;
    Timer->RegsAddr->TPR.all = 0;
    Timer->RegsAddr->TPRH.all = 0;
    Timer->RegsAddr->TCR.bit.TSS = 1;
    Timer->RegsAddr->TCR.bit.TRB = 1;
    Timer->RegsAddr->TCR.bit.SOFT = 0;
    Timer->RegsAddr->TCR.bit.FREE = 0;
    Timer->RegsAddr->TCR.bit.TIE = 1;
    Timer->InterruptCount = 0;
}

/* eCAP1 in capture mode for the grid period. */
void InitECap(void)
{
    ECap1Regs.ECEINT.all = 0;
    ECap1Regs.ECCTL2.bit.TSCTRSTOP = 0;
    ECap1Regs.ECCLR.all = 0xffff;
    ECap1Regs.ECCTL1.bit.CAPLDEN = 0;
    ECap1Regs.ECCTL2.bit.CAP_APWM = 0;
    ECap1Regs.ECCTL2.bit.CONT_ONESHT = 0;
    ECap1Regs.ECCTL2.bit.STOP_WRAP = 0;
    ECap1Regs.ECCTL1.bit.CAP1POL = 1;
    ECap1Regs.ECCTL1.bit.CAP2POL = 1;
    ECap1Regs.ECCTL1.bit.CAP3POL = 1;
    ECap1Regs.ECCTL1.bit.CAP4POL = 1;
    ECap1Regs.ECCTL1.bit.CTRRST1 = 0;
    ECap1Regs.ECCTL1.bit.CTRRST2 = 0;
    ECap1Regs.ECCTL1.bit.CTRRST3 = 0;
    ECap1Regs.ECCTL1.bit.CTRRST4 = 0;
    ECap1Regs.ECCTL2.bit.SYNCI_EN = 0;
    ECap1Regs.ECCTL2.bit.SYNCO_SEL = 0;
    ECap1Regs.ECCTL1.bit.CAPLDEN = 1;
    ECap1Regs.ECEINT.bit.CEVT1 = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    ECap1Regs.ECCTL1.bit.CAPLDEN = 1;
    ECap1Regs.ECCTL2.bit.TSCTRSTOP = 1;
}

/* The ePWM modules of the converters. */
void InitEPwm(void)
{
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 0;
    EDIS;
    EPwm1Regs.TBCTR = 0;
    EPwm1Regs.TBPHS.half.TBPHS = 0;
    EPwm1Regs.TBCTL.bit.CLKDIV = 0;
    EPwm1Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm1Regs.TBCTL.bit.CTRMODE = 2;
    EPwm1Regs.TBCTL.bit.PHSEN = 0;
    EPwm1Regs.TBCTL.bit.PRDLD = 0;
    EPwm1Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm1Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm1Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm1Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm1Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm1Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.AQCTLA.bit.CAU = 2;
    EPwm1Regs.AQCTLA.bit.CAD = 1;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
    EPwm1Regs.AQCTLB.bit.CBU = 2;
    EPwm1Regs.AQCTLB.bit.CBD = 1;
    EPwm3Regs.ETCLR.bit.INT = 1;
    EPwm3Regs.ETCLR.bit.SOCA = 1;
    EPwm3Regs.TBCTR = 0;
    EPwm3Regs.TBPHS.half.TBPHS = 0;
    EPwm3Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm3Regs.TBCTL.bit.CTRMODE = 2;
    EPwm3Regs.TBCTL.bit.PHSEN = 0;
    EPwm3Regs.TBCTL.bit.PRDLD = 0;
    EPwm3Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm3Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm3Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm3Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm3Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm3Regs.AQCTLA.all = 0;
    EPwm3Regs.AQCTLB.all = 0;
    EPwm3Regs.AQCTLA.bit.CAU = 1;
    EPwm3Regs.AQCTLA.bit.CAD = 2;
    EPwm3Regs.AQCTLB.bit.CAU = 1;
    EPwm3Regs.AQCTLB.bit.CAD = 2;
    EPwm3Regs.DBCTL.bit.IN_MODE = 2;
    EPwm3Regs.DBCTL.bit.OUT_MODE = 3;
    EPwm3Regs.DBCTL.bit.POLSEL = 2;
    EPwm3Regs.AQSFRC.all = 0;
    EPwm3Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm3Regs.AQCSFRC.bit.CSFA = 1;
    EPwm3Regs.AQCSFRC.bit.CSFB = 2;
    EPwm3Regs.DBRED = 115;
    EPwm3Regs.DBFED = 115;
    EPwm3Regs.ETSEL.all = 0;
    EPwm3Regs.ETSEL.all = 0;
    EPwm4Regs.ETCLR.bit.INT = 1;
    EPwm4Regs.ETCLR.bit.SOCA = 1;
    EPwm4Regs.TBCTR = 0;
    EPwm4Regs.TBPHS.half.TBPHS = 0;
    EPwm4Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm4Regs.TBCTL.bit.CTRMODE = 2;
    EPwm4Regs.TBCTL.bit.PHSEN = 0;
    EPwm4Regs.TBCTL.bit.PRDLD = 0;
    EPwm4Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm4Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm4Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm4Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm4Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm4Regs.AQCTLA.all = 0;
    EPwm4Regs.AQCTLB.all = 0;
    EPwm4Regs.AQCTLA.bit.CAU = 2;
    EPwm4Regs.AQCTLA.bit.CAD = 1;
    EPwm4Regs.AQCTLB.bit.CAU = 2;
    EPwm4Regs.AQCTLB.bit.CAD = 1;
    EPwm4Regs.DBCTL.bit.IN_MODE = 2;
    EPwm4Regs.DBCTL.bit.OUT_MODE = 3;
    EPwm4Regs.DBCTL.bit.POLSEL = 2;
    EPwm4Regs.AQSFRC.all = 0;
    EPwm4Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm4Regs.AQCSFRC.bit.CSFA = 1;
    EPwm4Regs.AQCSFRC.bit.CSFB = 2;
    EPwm4Regs.DBRED = 115;
    EPwm4Regs.DBFED = 115;
    EPwm4Regs.ETSEL.bit.INTEN = 1;
    EPwm4Regs.ETSEL.bit.INTSEL = 1;
    EPwm4Regs.ETSEL.bit.SOCAEN = 1;
    EPwm4Regs.ETSEL.bit.SOCASEL = 3;
    EPwm4Regs.ETPS.bit.INTPRD = 1;
    EPwm4Regs.ETPS.bit.SOCAPRD = 1;
    EPwm5Regs.TBCTR = 0;
    EPwm5Regs.TBPHS.all = 0;
    EPwm5Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm5Regs.TBCTL.bit.CTRMODE = 2;
    EPwm5Regs.TBCTL.bit.PHSEN = 0;
    EPwm5Regs.TBCTL.bit.PRDLD = 0;
    EPwm5Regs.TBCTL.bit.SYNCOSEL = 0;
    EPwm5Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm5Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm5Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm5Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm5Regs.AQCTLA.bit.CAU = 1;
    EPwm5Regs.AQCTLA.bit.CAD = 2;
    EPwm5Regs.AQCTLB.bit.CAU = 1;
    EPwm5Regs.AQCTLB.bit.CAD = 2;
    EPwm5Regs.DBRED = 115;
    EPwm5Regs.DBFED = 115;
    EPwm5Regs.DBCTL.bit.IN_MODE = 2;
    EPwm5Regs.DBCTL.bit.OUT_MODE = 3;
    EPwm5Regs.DBCTL.bit.POLSEL = 2;
    EPwm5Regs.AQSFRC.all = 0;
    EPwm5Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm5Regs.AQCSFRC.bit.CSFA = 1;
    EPwm5Regs.AQCSFRC.bit.CSFB = 2;
    EPwm5Regs.ETSEL.all = 0;
    EPwm5Regs.ETPS.all = 0;
    EPwm7Regs.ETCLR.bit.INT = 1;
    EPwm7Regs.ETCLR.bit.SOCA = 1;
    EPwm7Regs.TBCTR = 0;
    EPwm7Regs.TBPHS.all = 0;
    EPwm7Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm7Regs.TBCTL.bit.CTRMODE = 2;
    EPwm7Regs.TBCTL.bit.PHSEN = 0;
    EPwm7Regs.TBCTL.bit.PRDLD = 0;
    EPwm7Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm7Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm7Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm7Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm7Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm7Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm7Regs.AQCSFRC.bit.CSFB = 1;
    EPwm7Regs.AQCSFRC.bit.CSFA = 1;
    EPwm7Regs.AQCTLA.bit.CAU = 1;
    EPwm7Regs.AQCTLA.bit.CAD = 2;
    EPwm7Regs.AQCTLB.bit.CBU = 2;
    EPwm7Regs.AQCTLB.bit.CBD = 1;
    EPwm7Regs.ETSEL.bit.INTEN = 0;
    EPwm8Regs.ETCLR.bit.INT = 1;
    EPwm8Regs.ETCLR.bit.SOCA = 1;
    EPwm8Regs.TBCTR = 0;
    EPwm8Regs.TBPHS.all = 0;
    EPwm8Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm8Regs.TBCTL.bit.CTRMODE = 2;
    EPwm8Regs.TBCTL.bit.PHSEN = 0;
    EPwm8Regs.TBCTL.bit.PRDLD = 0;
    EPwm8Regs.TBCTL.bit.SYNCOSEL = 0;
    EPwm8Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm8Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm8Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm8Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm8Regs.AQSFRC.bit.RLDCSF = 3;
    EPwm8Regs.AQCSFRC.bit.CSFB = 1;
    EPwm8Regs.AQCSFRC.bit.CSFA = 1;
    EPwm8Regs.AQCTLA.bit.CAU = 2;
    EPwm8Regs.AQCTLA.bit.CAD = 1;
    EPwm8Regs.AQCTLB.bit.CBU = 1;
    EPwm8Regs.AQCTLB.bit.CBD = 2;
    EPwm8Regs.ETSEL.bit.INTEN = 0;
    EPwm1Regs.TBPRD = 2343;
    EPwm3Regs.TBPRD = 2343;
    EPwm4Regs.TBPRD = 2343;
    EPwm5Regs.TBPRD = 2343;
    EPwm7Regs.TBPRD = 1666;
    EPwm8Regs.TBPRD = 1666;
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;
}

/* Trips ePWM1..6 at once by software, outputs low on a trip. */
void epwm_trip_force(void)
{
    EALLOW;
    EPwm3Regs.TZEINT.bit.OST = 0;
    EPwm1Regs.TZSEL.bit.OSHT1 = 1;
    EPwm1Regs.TZSEL.bit.OSHT2 = 1;
    EPwm1Regs.TZSEL.bit.OSHT3 = 1;
    EPwm1Regs.TZCTL.bit.TZA = 2;
    EPwm1Regs.TZCTL.bit.TZB = 2;
    EPwm1Regs.TZFRC.bit.OST = 1;
    EPwm2Regs.TZSEL.bit.OSHT1 = 1;
    EPwm2Regs.TZSEL.bit.OSHT2 = 1;
    EPwm2Regs.TZSEL.bit.OSHT3 = 1;
    EPwm2Regs.TZCTL.bit.TZA = 2;
    EPwm2Regs.TZCTL.bit.TZB = 2;
    EPwm2Regs.TZFRC.bit.OST = 1;
    EPwm3Regs.TZSEL.bit.OSHT1 = 1;
    EPwm3Regs.TZSEL.bit.OSHT2 = 1;
    EPwm3Regs.TZSEL.bit.OSHT3 = 1;
    EPwm3Regs.TZCTL.bit.TZA = 2;
    EPwm3Regs.TZCTL.bit.TZB = 2;
    EPwm3Regs.TZFRC.bit.OST = 1;
    EPwm4Regs.TZSEL.bit.OSHT1 = 1;
    EPwm4Regs.TZSEL.bit.OSHT2 = 1;
    EPwm4Regs.TZSEL.bit.OSHT3 = 1;
    EPwm4Regs.TZCTL.bit.TZA = 2;
    EPwm4Regs.TZCTL.bit.TZB = 2;
    EPwm4Regs.TZFRC.bit.OST = 1;
    EPwm5Regs.TZSEL.bit.OSHT1 = 1;
    EPwm5Regs.TZSEL.bit.OSHT2 = 1;
    EPwm5Regs.TZSEL.bit.OSHT3 = 1;
    EPwm5Regs.TZCTL.bit.TZA = 2;
    EPwm5Regs.TZCTL.bit.TZB = 2;
    EPwm5Regs.TZFRC.bit.OST = 1;
    EPwm6Regs.TZSEL.bit.OSHT1 = 1;
    EPwm6Regs.TZSEL.bit.OSHT2 = 1;
    EPwm6Regs.TZSEL.bit.OSHT3 = 1;
    EPwm6Regs.TZCTL.bit.TZA = 2;
    EPwm6Regs.TZCTL.bit.TZB = 2;
    EPwm6Regs.TZFRC.bit.OST = 1;
    EDIS;
}

/* Clears the one-shot trips and turns the ePWM3 trip interrupt back on. */
void epwm_trip_clear(void)
{
    EALLOW;
    EPwm1Regs.TZCLR.bit.INT = 1;
    EPwm1Regs.TZCLR.bit.OST = 1;
    EPwm1Regs.TZCTL.bit.TZA = 2;
    EPwm1Regs.TZCTL.bit.TZB = 2;
    EPwm2Regs.TZCLR.bit.INT = 1;
    EPwm2Regs.TZCLR.bit.OST = 1;
    EPwm2Regs.TZCTL.bit.TZA = 2;
    EPwm2Regs.TZCTL.bit.TZB = 2;
    EPwm3Regs.TZCLR.bit.INT = 1;
    EPwm3Regs.TZCLR.bit.OST = 1;
    EPwm3Regs.TZCTL.bit.TZA = 2;
    EPwm3Regs.TZCTL.bit.TZB = 2;
    EPwm4Regs.TZCLR.bit.INT = 1;
    EPwm4Regs.TZCLR.bit.OST = 1;
    EPwm4Regs.TZCTL.bit.TZA = 2;
    EPwm4Regs.TZCTL.bit.TZB = 2;
    EPwm5Regs.TZCLR.bit.INT = 1;
    EPwm5Regs.TZCLR.bit.OST = 1;
    EPwm5Regs.TZCTL.bit.TZA = 2;
    EPwm5Regs.TZCTL.bit.TZB = 2;
    EPwm6Regs.TZCLR.bit.INT = 1;
    EPwm6Regs.TZCLR.bit.OST = 1;
    EPwm6Regs.TZCTL.bit.TZA = 2;
    EPwm6Regs.TZCTL.bit.TZB = 2;
    EPwm3Regs.TZEINT.bit.OST = 1;
    EDIS;
}

/* DMA channel 1 copies the ADC results to adc_dma_buf. */
void InitDmaAdc(void)
{
    volatile Uint16 *dest;
    volatile Uint16 *src;
    dest = adc_dma_buf;
    src = &AdcResult.ADCRESULT0;
    DMACH1AddrConfig(dest, src);
    DMACH1BurstConfig(15, 1, 1);
    DMACH1TransferConfig(1, 1, 1);
    DMACH1WrapConfig(0, 0, 1, 0);
    DMACH1ModeConfig();
    StartDMACH1();
}

/* Waits, then takes the mean of 128 conversions of ADC results 2, 3, 7, 8 and 15 as their zero
   offsets, each held inside 1843..2252. */
void adc_offset_measure(void)
{
    unsigned int n;
    unsigned int i;
    for (i = 0; i < 500; i++) {
        DELAY_US(1000);
    }
    for (n = 0; n < 128; n++) {
        AdcRegs.ADCSOCFRC1.all = 0x818C;
        while (AdcRegs.ADCCTL1.bit.ADCBSY == 0) {}
        adc_offsets.res8.sum += AdcResult.ADCRESULT8;
        adc_offsets.res3.sum += AdcResult.ADCRESULT3;
        adc_offsets.res2.sum += AdcResult.ADCRESULT2;
        adc_offsets.res7.sum += AdcResult.ADCRESULT7;
        adc_offsets.res15.sum += AdcResult.ADCRESULT15;
    }
    adc_offsets.res15.offset = adc_offsets.res15.sum >> 7;
    adc_offsets.res15.sum = 0;
    adc_offsets.res8.offset = adc_offsets.res8.sum >> 7;
    adc_offsets.res8.sum = 0;
    adc_offsets.res2.offset = adc_offsets.res2.sum >> 7;
    adc_offsets.res2.sum = 0;
    adc_offsets.res3.offset = adc_offsets.res3.sum >> 7;
    adc_offsets.res3.sum = 0;
    adc_offsets.res7.offset = adc_offsets.res7.sum >> 7;
    adc_offsets.res7.sum = 0;
    limiti(&adc_offsets.res2.offset, 2252, 1843);
    limiti(&adc_offsets.res3.offset, 2252, 1843);
    limiti(&adc_offsets.res8.offset, 2252, 1843);
    limiti(&adc_offsets.res7.offset, 2252, 1843);
    limiti(&adc_offsets.res15.offset, 2252, 1843);
}

