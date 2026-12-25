// cflags: -Ooff
/* Software forcing of the PWM outputs through the action qualifier's continuous software force
   register (AQCSFRC: 0 no force, 1 force low, 2 force high). All run from RAM. */
#include "F2806x_Device.h"
#include "F2806x_EPwm.h"
#include "control.h"
#include "util.h"

#pragma CODE_SECTION(pwm34_release, "ramfuncs");
/* Hands ePWM3 and ePWM4 back to their compare logic. */
void pwm34_release(void)
{
    EPwm4Regs.AQCSFRC.bit.CSFA = 0;
    EPwm4Regs.AQCSFRC.bit.CSFB = 0;
    EPwm3Regs.AQCSFRC.bit.CSFA = 0;
    EPwm3Regs.AQCSFRC.bit.CSFB = 0;
}

#pragma CODE_SECTION(pwm34_force_off, "ramfuncs");
/* ePWM3 and ePWM4: A forced low, B forced high. */
void pwm34_force_off(void)
{
    EPwm4Regs.AQCSFRC.bit.CSFA = 1;
    EPwm4Regs.AQCSFRC.bit.CSFB = 2;
    EPwm3Regs.AQCSFRC.bit.CSFA = 1;
    EPwm3Regs.AQCSFRC.bit.CSFB = 2;
}

#pragma CODE_SECTION(pwm78_force_low, "ramfuncs");
/* ePWM7 and ePWM8: both outputs forced low. */
void pwm78_force_low(void)
{
    EPwm8Regs.AQCSFRC.bit.CSFA = 1;
    EPwm8Regs.AQCSFRC.bit.CSFB = 1;
    EPwm7Regs.AQCSFRC.bit.CSFA = 1;
    EPwm7Regs.AQCSFRC.bit.CSFB = 1;
}

#pragma CODE_SECTION(pwm78_release, "ramfuncs");
/* Hands ePWM7 and ePWM8 back to their compare logic. */
void pwm78_release(void)
{
    EPwm8Regs.AQCSFRC.bit.CSFA = 0;
    EPwm8Regs.AQCSFRC.bit.CSFB = 0;
    EPwm7Regs.AQCSFRC.bit.CSFA = 0;
    EPwm7Regs.AQCSFRC.bit.CSFB = 0;
}

#pragma CODE_SECTION(pwm5_force_off, "ramfuncs");
/* ePWM5: A forced low, B forced high. */
void pwm5_force_off(void)
{
    EPwm5Regs.AQCSFRC.bit.CSFA = 1;
    EPwm5Regs.AQCSFRC.bit.CSFB = 2;
}

#pragma CODE_SECTION(pwm5_release, "ramfuncs");
/* Hands ePWM5 back to its compare logic. */
void pwm5_release(void)
{
    EPwm5Regs.AQCSFRC.bit.CSFA = 0;
    EPwm5Regs.AQCSFRC.bit.CSFB = 0;
}
