// cflags: -Ooff
/* F2806x_SysCtrl.c: TI's system set-up: watchdog, clocks, PLLs, and InitFlash, which runs from RAM. */
#include "F2806x_Device.h"
#include "F2806x_SysCtrl.h"
#include "F2806x_GlobalPrototypes.h"

#define Device_cal (void (*)(void))0x3D7C80

#pragma CODE_SECTION(InitFlash, "ramfuncs");
/* TI's InitFlash with OTPWAIT 5; must run from RAM, as it changes the flash timing. */
void InitFlash(void)
{
    EALLOW;
    FlashRegs.FOPT.bit.ENPIPE = 1;
    FlashRegs.FBANKWAIT.bit.PAGEWAIT = 3;
    FlashRegs.FBANKWAIT.bit.RANDWAIT = 3;
    FlashRegs.FOTPWAIT.bit.OTPWAIT = 5;
    FlashRegs.FSTDBYWAIT.bit.STDBYWAIT = 0x01FF;
    FlashRegs.FACTIVEWAIT.bit.ACTIVEWAIT = 0x01FF;
    EDIS;
    asm(" RPT #7 || NOP");
}

/* TI's: watchdog off, oscillator, PLL and peripheral clocks. */
void InitSysCtrl(void)
{
    DisableDog();
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    (*Device_cal)();
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 0;
    EDIS;
    XtalOscSel();
    InitPll(9, 2);
    InitPeripheralClocks();
}

/* TI's: feeds the watchdog. */
void ServiceDog(void)
{
    EALLOW;
    SysCtrlRegs.WDKEY = 85;
    SysCtrlRegs.WDKEY = 170;
    EDIS;
}

/* TI's: turns the watchdog off. */
void DisableDog(void)
{
    EALLOW;
    SysCtrlRegs.WDCR = 104;
    EDIS;
}

/* TI's: sets the PLL multiplier and divider and waits for the lock. */
void InitPll(unsigned int val, unsigned int divsel)
{
    if (SysCtrlRegs.PLLSTS.bit.MCLKSTS) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKCLR = 1;
        EDIS;
        asm(" ESTOP0");
    }
    if (0 != SysCtrlRegs.PLLSTS.bit.DIVSEL) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 0;
        EDIS;
    }
    if ((SysCtrlRegs.PLLCR.all & 31) != (long)val) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 1;
        SysCtrlRegs.PLLCR.bit.DIV = val;
        EDIS;
        DisableDog();
        while ((SysCtrlRegs.PLLSTS.all & 1) != 1);
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.MCLKOFF = 0;
        EDIS;
    }
    if (divsel == 1 || divsel == 2) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = divsel;
        EDIS;
    }
    if (divsel == 3) {
        EALLOW;
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 2;
        DSP28x_usDelay(17998);
        SysCtrlRegs.PLLSTS.bit.DIVSEL = 3;
        EDIS;
    }
}

/* TI's: the same for the second PLL. */
void InitPll2(unsigned int clksrc, unsigned int pllmult, unsigned int clkdiv)
{
    EALLOW;
    if (DevEmuRegs.DEVICECNF.bit.SYSCLK2DIV2DIS) {
        DevEmuRegs.DEVICECNF.bit.SYSCLK2DIV2DIS = 0;
    }
    SysCtrlRegs.PLL2CTL.bit.PLL2EN = 1;
    SysCtrlRegs.PLL2CTL.bit.PLL2CLKSRCSEL = clksrc;
    SysCtrlRegs.PLL2MULT.bit.PLL2MULT = pllmult;
    DisableDog();
    while (SysCtrlRegs.PLL2STS.bit.PLL2LOCKS != 1);
    DevEmuRegs.DEVICECNF.bit.SYSCLK2DIV2DIS = clkdiv;
    EDIS;
}

/* TI's: turns the peripheral clocks on. */
void InitPeripheralClocks(void)
{
    EALLOW;
    SysCtrlRegs.LOSPCP.all = 2;
    SysCtrlRegs.XCLK.bit.XCLKOUTDIV = 2;
    SysCtrlRegs.PCLKCR1.bit.EPWM1ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM2ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM3ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM4ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM5ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM6ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM7ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EPWM8ENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.HRPWMENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    SysCtrlRegs.PCLKCR1.bit.EQEP1ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.EQEP2ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.ECAP1ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.ECAP2ENCLK = 1;
    SysCtrlRegs.PCLKCR1.bit.ECAP3ENCLK = 1;
    SysCtrlRegs.PCLKCR2 |= 256;
    SysCtrlRegs.PCLKCR2 |= 512;
    SysCtrlRegs.PCLKCR2 |= 1024;
    SysCtrlRegs.PCLKCR2 |= 2048;
    SysCtrlRegs.PCLKCR0.bit.ADCENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.COMP1ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.COMP2ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.COMP3ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER0ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER1ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CPUTIMER2ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.DMAENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.CLA1ENCLK = 1;
    SysCtrlRegs.PCLKCR3.bit.USB0ENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.I2CAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SPIAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SPIBENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SCIAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.SCIBENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.MCBSPAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.ECANAENCLK = 1;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;
}

/* TI's: clock from internal oscillator 1. */
void IntOsc1Sel(void)
{
    EALLOW;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 0;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    EDIS;
}

/* TI's: clock from internal oscillator 2. */
void IntOsc2Sel(void)
{
    EALLOW;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 1;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 1;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 0;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    EDIS;
}

/* TI's: clock from the crystal. */
void XtalOscSel(void)
{
    EALLOW;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 0;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 1;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 0;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    EDIS;
}

/* TI's: clock from an external oscillator. */
void ExtOscSel(void)
{
    EALLOW;
    SysCtrlRegs.XCLK.bit.XCLKINSEL = 1;
    SysCtrlRegs.CLKCTL.bit.XTALOSCOFF = 1;
    SysCtrlRegs.CLKCTL.bit.XCLKINOFF = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRC2SEL = 0;
    SysCtrlRegs.CLKCTL.bit.OSCCLKSRCSEL = 1;
    SysCtrlRegs.CLKCTL.bit.WDCLKSRCSEL = 0;
    SysCtrlRegs.CLKCTL.bit.INTOSC2OFF = 1;
    SysCtrlRegs.CLKCTL.bit.INTOSC1OFF = 0;
    EDIS;
}
