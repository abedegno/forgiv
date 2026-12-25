// cflags: -Ooff
/* F2806x_EPwm.c: TI's PWM file: the pin functions. */
#include "globals.h"

/* TI's: empty. */
void InitEPwm(void)
{
}

/* TI's: the pins of the PWM units. */
void InitEPwmGpio(void)
{
    InitEPwm1Gpio();
    InitEPwm2Gpio();
    InitEPwm3Gpio();
    InitEPwm4Gpio();
    InitEPwm5Gpio();
    InitEPwm6Gpio();
    InitEPwm7Gpio();
    InitEPwm8Gpio();
}

/* TI's: the pins of EPWM1. */
void InitEPwm1Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO0 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO1 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO0 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO1 = 1;
    EDIS;
}

/* TI's: the pins of EPWM2. */
void InitEPwm2Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO3 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO2 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO3 = 1;
    EDIS;
}

/* TI's: the pins of EPWM3. */
void InitEPwm3Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO5 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO4 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO5 = 1;
    EDIS;
}

/* TI's: the pins of EPWM4. */
void InitEPwm4Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO7 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO6 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO7 = 1;
    EDIS;
}

/* TI's: the pins of EPWM5. */
void InitEPwm5Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO9 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO8 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO9 = 1;
    EDIS;
}

/* TI's: the pins of EPWM6. */
void InitEPwm6Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO10 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO11 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 1;
    GpioCtrlRegs.GPAMUX1.bit.GPIO11 = 1;
    EDIS;
}

/* TI's: the pins of EPWM7. */
void InitEPwm7Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPAPUD.bit.GPIO30 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO44 = 1;
    GpioCtrlRegs.GPAMUX2.bit.GPIO30 = 3;
    GpioCtrlRegs.GPBMUX1.bit.GPIO44 = 3;
    EDIS;
}

/* TI's: the pins of EPWM8. */
void InitEPwm8Gpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPBPUD.bit.GPIO42 = 1;
    GpioCtrlRegs.GPBPUD.bit.GPIO43 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO42 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO43 = 1;
    EDIS;
}

/* TI's: the PWM synchronisation pins. */
void InitEPwmSyncGpio(void)
{
    GpioCtrlRegs.GPBPUD.bit.GPIO32 = 0;
    GpioCtrlRegs.GPBQSEL1.bit.GPIO32 = 0;
    GpioCtrlRegs.GPBMUX1.bit.GPIO32 = 2;
    GpioCtrlRegs.GPBPUD.bit.GPIO33 = 1;
    GpioCtrlRegs.GPBMUX1.bit.GPIO33 = 2;
}

/* TI's: the trip input pins. */
void InitTzGpio(void)
{
    EALLOW;
    GpioCtrlRegs.GPBPUD.bit.GPIO50 = 0;
    GpioCtrlRegs.GPBQSEL2.bit.GPIO50 = 3;
    GpioCtrlRegs.GPBMUX2.bit.GPIO50 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO16 = 3;
    GpioCtrlRegs.GPAMUX2.bit.GPIO17 = 3;
    EDIS;
}
