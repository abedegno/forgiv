/* ti_support.h: the functions of TI's support files (src/ti/) */
#ifndef TI_SUPPORT_H
#define TI_SUPPORT_H

void InitFlash(void);
void InitAdc(void);
void InitAdcAio(void);
void AdcOffsetSelfCal(void);
void AdcChanSelect(unsigned int ch_no);
unsigned int AdcConversion(void);
void InitSysCtrl(void);
void ServiceDog(void);
void DisableDog(void);
void InitPll(unsigned int val, unsigned int divsel);
void InitPll2(unsigned int clksrc, unsigned int pllmult, unsigned int clkdiv);
void InitPeripheralClocks(void);
void IntOsc1Sel(void);
void IntOsc2Sel(void);
void XtalOscSel(void);
void ExtOscSel(void);
void InitEPwm(void);
void InitEPwmGpio(void);
void InitEPwm1Gpio(void);
void InitEPwm2Gpio(void);
void InitEPwm3Gpio(void);
void InitEPwm4Gpio(void);
void InitEPwm5Gpio(void);
void InitEPwm6Gpio(void);
void InitEPwm7Gpio(void);
void InitEPwm8Gpio(void);
void InitEPwmSyncGpio(void);
void InitTzGpio(void);
void InitECap(void);
void InitECapGpio(void);
void InitECap1Gpio(void);
void InitECap2Gpio(void);
void InitECap3Gpio(void);
void InitSci(void);
void InitSciGpio(void);
void InitSciaGpio(void);
void InitScibGpio(void);

#endif
