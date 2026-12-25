// cflags: -Ooff
/* system_init.c: Clocks, interrupts and peripherals at start, the output pins and the PWM trip setup. */
#include "globals.h"

extern Uint16 RamfuncsRunStart[], RamfuncsLoadStart[], RamfuncsLoadSize[];
#include "os.h"
#include "sci.h"
#include "globals.h"

// ebss-begin
int temp_cal_slope = 0;
unsigned int temp_cal_offset = 0;
// ebss-end

/* Clocks, interrupt vectors, the RAM code, the peripherals and the first loop gains. Called from
   main before the tasks start. match: "dead" is never used. */
void init_system(void)
{
    long dead;
    unsigned int i;
    dead = 0;
    i = 0;
    InitSysCtrl();
    DINT;
    InitPieCtrl();
    IER = 0x0000;
    IFR = 0x0000;
    InitPieVectTable();
    memcpy(RamfuncsRunStart, RamfuncsLoadStart, (Uint32)RamfuncsLoadSize);
    InitFlash();
    gpio_setup();
    sci_setup();
    ecap_setup();
    adc_setup();
    pwm_setup();
    timer2_init();
    ring_reset(0, ARM_FRAME_LEN);
    ring_reset(1, 60);
    modulation_mode = 0;
    grid_ff_gain = 550;
    inv_kp = 34470;
    inv_ki = 32770;
    boost_kp = 100;
    boost_ki = 80;
    p_active_arm = 513;
    for (i = 0; i < 10; i++) {
        bms_serial[i] = 0;
    }
    EALLOW;
    PieVectTable.TINT2 = &timer2_isr;
    PieVectTable.USER12 = &os_ctx_sw_isr;
    PieVectTable.SCIRXINTA = &scia_rx_isr;
    PieVectTable.SCITXINTA = &scia_tx_isr;
    PieVectTable.SCIRXINTB = &scib_rx_isr;
    PieVectTable.SCITXINTB = &scib_tx_isr;
    PieVectTable.EPWM3_INT = &epwm3_isr;
    PieVectTable.EPWM4_INT = &control_isr;
    PieVectTable.ECAP1_INT = &grid_period_isr;
    PieVectTable.ECAP2_INT = &ecap2_isr;
    PieVectTable.EPWM3_TZINT = &tz_trip_isr;
    EDIS;
    IER = 0x210F;
    PieCtrlRegs.PIEIER2.bit.INTx3 = 1;
    PieCtrlRegs.PIEIER3.bit.INTx3 = 1;
    PieCtrlRegs.PIEIER3.bit.INTx4 = 1;
    PieCtrlRegs.PIEIER4.bit.INTx1 = 1;
    PieCtrlRegs.PIEIER4.bit.INTx2 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx1 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx2 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx3 = 1;
    PieCtrlRegs.PIEIER9.bit.INTx4 = 1;
    EINT;
    ERTM;
}

/* The 16 conversions, SOC n on channel n; ADCINT1 at the end of the last. */
void adc_setup(void)
{
    InitAdc();
    EALLOW;
    AdcRegs.ADCCTL2.bit.ADCNONOVERLAP = 1;
    AdcRegs.ADCCTL1.bit.INTPULSEPOS = 1;
    AdcRegs.INTSEL1N2.bit.INT1E = 1;
    AdcRegs.INTSEL1N2.bit.INT1CONT = 0;
    AdcRegs.INTSEL1N2.bit.INT1SEL = 15;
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
    AdcRegs.ADCSOC10CTL.bit.CHSEL = 10;
    AdcRegs.ADCSOC11CTL.bit.CHSEL = 11;
    AdcRegs.ADCSOC12CTL.bit.CHSEL = 12;
    AdcRegs.ADCSOC13CTL.bit.CHSEL = 13;
    AdcRegs.ADCSOC14CTL.bit.CHSEL = 14;
    AdcRegs.ADCSOC15CTL.bit.CHSEL = 15;
    AdcRegs.ADCSOC0CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC1CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC2CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC3CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC4CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC5CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC6CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC7CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC8CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC9CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC10CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC11CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC12CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC13CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC14CTL.bit.ACQPS = 6;
    AdcRegs.ADCSOC15CTL.bit.ACQPS = 6;
    EDIS;
}

/* The pins of the serial ports and capture units, and the eight output pins, all low. */
void gpio_setup(void)
{
    InitSciaGpio();
    InitScibGpio();
    InitECap1Gpio();
    InitECap2Gpio();
    InitAdcAio();
    InitTzGpio();
    EALLOW;
    GpioCtrlRegs.GPBPUD.bit.GPIO57 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO57 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO57 = 1;
    GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
    GpioCtrlRegs.GPAPUD.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO31 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO31 = 1;
    GpioDataRegs.GPASET.bit.GPIO31 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO21 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO21 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO21 = 1;
    GpioDataRegs.GPASET.bit.GPIO21 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO53 = 1;
    GpioDataRegs.GPBSET.bit.GPIO53 = 0;
    GpioCtrlRegs.GPBPUD.bit.GPIO52 = 0;
    GpioCtrlRegs.GPBMUX2.bit.GPIO52 = 0;
    GpioCtrlRegs.GPBDIR.bit.GPIO52 = 1;
    GpioDataRegs.GPBSET.bit.GPIO52 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO27 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO27 = 1;
    GpioDataRegs.GPASET.bit.GPIO27 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO22 = 0;
    GpioCtrlRegs.GPAMUX2.bit.GPIO22 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO22 = 1;
    GpioDataRegs.GPASET.bit.GPIO22 = 0;
    GpioCtrlRegs.GPAPUD.bit.GPIO10 = 0;
    GpioCtrlRegs.GPAMUX1.bit.GPIO10 = 0;
    GpioCtrlRegs.GPADIR.bit.GPIO10 = 1;
    GpioDataRegs.GPASET.bit.GPIO10 = 0;
    EDIS;
}

/* GPIO57, RS485 direction: set before a request to the BMS, cleared by task3 after the last byte. */
void rs485_dir_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPBCLEAR.bit.GPIO57 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPBSET.bit.GPIO57 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO57 = 1;
    }
}

/* GPIO31, output relay: pulsed while the output is on (epwm3_isr). */
void relay_drive_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPACLEAR.bit.GPIO31 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPASET.bit.GPIO31 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPATOGGLE.bit.GPIO31 = 1;
    }
}

/* GPIO21: set by the off-grid start and the change-over, cleared on grid. */
void eps_relay_a_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPACLEAR.bit.GPIO21 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPASET.bit.GPIO21 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPATOGGLE.bit.GPIO21 = 1;
    }
}

/* GPIO53: as GPIO21, one step later in the off-grid start. */
void eps_relay_b_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPBCLEAR.bit.GPIO53 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPBSET.bit.GPIO53 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO53 = 1;
    }
}

/* GPIO52: the test current of the leakage self test. */
void leak_test_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPBCLEAR.bit.GPIO52 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPBSET.bit.GPIO52 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPBTOGGLE.bit.GPIO52 = 1;
    }
}

/* GPIO27: set only when the program wants to be restarted (update finished, link to the ARM lost,
   power gone, cfg_changed_flags 3), after 100000 rounds of stopping everything. What the pin drives
   is not visible here. */
void restart_pin_set(unsigned int level)
{
    unsigned long pass;
    pass = 0;
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPACLEAR.bit.GPIO27 = 1;
    } else if (level == PIN_SET) {
        while (pass < 100000) {
            set_run_mode(RUN_WAIT);
            set_batt_mode(BATT_IDLE);
            stop_trace |= STOP_RESTART_PIN;
            pass = 1 + pass;
        }
        GpioDataRegs.GPASET.bit.GPIO27 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPATOGGLE.bit.GPIO27 = 1;
    }
}

/* GPIO22: toggled by task2, every 0.3 s for lithium and every 1 s for lead-acid. */
void led_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPACLEAR.bit.GPIO22 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPASET.bit.GPIO22 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPATOGGLE.bit.GPIO22 = 1;
    }
}

/* GPIO10: toggled by ecap2_isr. */
void eps_zero_set(unsigned int level)
{
    if (level == PIN_CLEAR) {
        GpioDataRegs.GPACLEAR.bit.GPIO10 = 1;
    } else if (level == PIN_SET) {
        GpioDataRegs.GPASET.bit.GPIO10 = 1;
    } else if (level == PIN_TOGGLE) {
        GpioDataRegs.GPATOGGLE.bit.GPIO10 = 1;
    }
}

/* SCI-A (ARM) and SCI-B (BMS): 9600 baud, 8 bits, no parity. */
void sci_setup(void)
{
    SciaRegs.SCICCR.all = 7;
    SciaRegs.SCICTL1.all = 3;
    SciaRegs.SCICTL2.bit.TXINTENA = 1;
    SciaRegs.SCICTL2.bit.RXBKINTENA = 1;
    SciaRegs.SCIHBAUD = 1;
    SciaRegs.SCILBAUD = 36;
    SciaRegs.SCICTL1.all = 35;
    ScibRegs.SCICCR.all = 7;
    ScibRegs.SCICTL1.all = 3;
    ScibRegs.SCICTL2.bit.TXINTENA = 1;
    ScibRegs.SCICTL2.bit.RXBKINTENA = 1;
    ScibRegs.SCIHBAUD = 1;
    ScibRegs.SCILBAUD = 36;
    ScibRegs.SCICTL1.all = 35;
}

/* CPU timer 2 at 1 ms (90 MHz x 1000 us): the RTOS tick. */
void timer2_init(void)
{
    InitCpuTimers();
    ConfigCpuTimer(&CpuTimer2, 90, 1000);
    CpuTimer2Regs.TCR.bit.TSS = 0;
}

/* Capture units 1 (grid) and 2 (off-grid output), free running, an interrupt at each capture. */
void ecap_setup(void)
{
    ECap1Regs.ECEINT.all = 0;
    ECap1Regs.ECCLR.all = 0xFFFF;
    ECap1Regs.ECCTL1.bit.CAPLDEN = 0;
    ECap1Regs.ECCTL2.bit.TSCTRSTOP = 0;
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
    ECap1Regs.ECCTL2.bit.TSCTRSTOP = 1;
    ECap1Regs.ECCTL2.bit.REARM = 1;
    ECap1Regs.ECCTL1.bit.CAPLDEN = 1;
    ECap1Regs.ECEINT.bit.CEVT1 = 1;
    ECap2Regs.ECEINT.all = 0;
    ECap2Regs.ECCLR.all = 0xFFFF;
    ECap2Regs.ECCTL1.bit.CAPLDEN = 0;
    ECap2Regs.ECCTL2.bit.TSCTRSTOP = 0;
    ECap2Regs.ECCTL2.bit.CONT_ONESHT = 0;
    ECap2Regs.ECCTL2.bit.STOP_WRAP = 0;
    ECap2Regs.ECCTL1.bit.CAP1POL = 1;
    ECap2Regs.ECCTL1.bit.CAP2POL = 1;
    ECap2Regs.ECCTL1.bit.CAP3POL = 1;
    ECap2Regs.ECCTL1.bit.CAP4POL = 1;
    ECap2Regs.ECCTL1.bit.CTRRST1 = 0;
    ECap2Regs.ECCTL1.bit.CTRRST2 = 0;
    ECap2Regs.ECCTL1.bit.CTRRST3 = 0;
    ECap2Regs.ECCTL1.bit.CTRRST4 = 0;
    ECap2Regs.ECCTL2.bit.SYNCI_EN = 0;
    ECap2Regs.ECCTL2.bit.SYNCO_SEL = 0;
    ECap2Regs.ECCTL1.bit.CAPLDEN = 1;
    ECap2Regs.ECCTL2.bit.TSCTRSTOP = 1;
    ECap2Regs.ECCTL2.bit.REARM = 1;
    ECap2Regs.ECCTL1.bit.CAPLDEN = 1;
    ECap2Regs.ECEINT.bit.CEVT1 = 1;
}

/* The PWM units: 1 the PV boosts, 3 and 4 the inverter bridge, 5, 7 and 8 the battery converter. */
void pwm_setup(void)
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
    EPwm1Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm1Regs.AQCSFRC.bit.CSFA = 1;
    EPwm1Regs.AQCTLA.bit.CAU = 2;
    EPwm1Regs.AQCTLA.bit.CAD = 1;
    EPwm1Regs.AQCSFRC.bit.CSFB = 1;
    EPwm1Regs.AQCTLB.bit.CBU = 2;
    EPwm1Regs.AQCTLB.bit.CBD = 1;
    EPwm5Regs.TBCTR = 0;
    EPwm5Regs.TBPHS.half.TBPHS = 0;
    EPwm5Regs.TBCTL.bit.CLKDIV = 0;
    EPwm5Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm5Regs.TBCTL.bit.CTRMODE = 2;
    EPwm5Regs.TBCTL.bit.PHSEN = 0;
    EPwm5Regs.TBCTL.bit.PRDLD = 0;
    EPwm5Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm5Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm5Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm5Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm5Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm5Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm5Regs.AQCSFRC.bit.CSFA = 1;
    EPwm5Regs.AQCTLA.bit.CAU = 2;
    EPwm5Regs.AQCTLA.bit.CAD = 1;
    EPwm5Regs.AQCSFRC.bit.CSFB = 1;
    EPwm5Regs.AQCTLB.bit.CBU = 2;
    EPwm5Regs.AQCTLB.bit.CBD = 1;
    EPwm3Regs.DBCTL.bit.POLSEL = 0;
    EPwm4Regs.DBCTL.bit.POLSEL = 0;
    EPwm3Regs.AQCSFRC.bit.CSFA = 1;
    EPwm3Regs.AQCSFRC.bit.CSFB = 1;
    EPwm4Regs.AQCSFRC.bit.CSFA = 1;
    EPwm4Regs.AQCSFRC.bit.CSFB = 1;
    EPwm3Regs.DBCTL.bit.OUT_MODE = 0;
    EPwm4Regs.DBCTL.bit.OUT_MODE = 0;
    EPwm3Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm3Regs.TBCTR = 0;
    EPwm3Regs.TBPHS.half.TBPHS = 0;
    EPwm3Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm3Regs.TBCTL.bit.CLKDIV = 0;
    EPwm3Regs.TBCTL.bit.CTRMODE = 2;
    EPwm3Regs.TBCTL.bit.PHSEN = 0;
    EPwm3Regs.TBCTL.bit.PRDLD = 0;
    EPwm3Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm3Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm3Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm3Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm3Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm3Regs.AQCTLA.bit.CAU = 2;
    EPwm3Regs.AQCTLA.bit.CAD = 1;
    EPwm3Regs.DBCTL.bit.IN_MODE = 0;
    EPwm3Regs.DBRED = 120;
    EPwm3Regs.DBFED = 120;
    EPwm3Regs.ETSEL.bit.INTEN = 1;
    EPwm3Regs.ETSEL.bit.INTSEL = 2;
    EPwm3Regs.ETPS.bit.INTPRD = 1;
    EPwm3Regs.ETCLR.bit.INT = 1;
    EPwm3Regs.ETSEL.bit.SOCAEN = 1;
    EPwm3Regs.ETSEL.bit.SOCASEL = 2;
    EPwm3Regs.ETPS.bit.SOCAPRD = 1;
    EPwm3Regs.ETCLR.bit.SOCA = 1;
    EPwm4Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm4Regs.TBCTR = 0;
    EPwm4Regs.TBPHS.half.TBPHS = 0;
    EPwm4Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm4Regs.TBCTL.bit.CLKDIV = 0;
    EPwm4Regs.TBCTL.bit.CTRMODE = 2;
    EPwm4Regs.TBCTL.bit.PHSEN = 0;
    EPwm4Regs.TBCTL.bit.PRDLD = 0;
    EPwm4Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm4Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm4Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm4Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm4Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm4Regs.AQCTLA.bit.CAU = 2;
    EPwm4Regs.AQCTLA.bit.CAD = 1;
    EPwm4Regs.DBCTL.bit.IN_MODE = 0;
    EPwm4Regs.DBRED = 120;
    EPwm4Regs.DBFED = 120;
    EPwm4Regs.ETSEL.bit.INTEN = 1;
    EPwm4Regs.ETSEL.bit.INTSEL = 1;
    EPwm4Regs.ETPS.bit.INTPRD = 1;
    EPwm4Regs.ETCLR.bit.INT = 1;
    EPwm7Regs.TBCTR = 0;
    EPwm7Regs.TBPHS.half.TBPHS = 0;
    EPwm7Regs.TBCTL.bit.CLKDIV = 0;
    EPwm7Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm7Regs.TBCTL.bit.CTRMODE = 2;
    EPwm7Regs.TBCTL.bit.PHSEN = 0;
    EPwm7Regs.TBCTL.bit.PRDLD = 0;
    EPwm7Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm7Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm7Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm7Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm7Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm7Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm7Regs.AQCSFRC.bit.CSFA = 1;
    EPwm7Regs.AQCTLA.bit.CAU = 2;
    EPwm7Regs.AQCTLA.bit.CAD = 1;
    EPwm7Regs.AQCSFRC.bit.CSFB = 1;
    EPwm7Regs.AQCTLB.bit.CBU = 1;
    EPwm7Regs.AQCTLB.bit.CBD = 2;
    EPwm8Regs.TBCTR = 0;
    EPwm8Regs.TBPHS.half.TBPHS = 0;
    EPwm8Regs.TBCTL.bit.CLKDIV = 0;
    EPwm8Regs.TBCTL.bit.HSPCLKDIV = 0;
    EPwm8Regs.TBCTL.bit.CTRMODE = 2;
    EPwm8Regs.TBCTL.bit.PHSEN = 0;
    EPwm8Regs.TBCTL.bit.PRDLD = 0;
    EPwm8Regs.TBCTL.bit.SYNCOSEL = 1;
    EPwm8Regs.CMPCTL.bit.LOADAMODE = 0;
    EPwm8Regs.CMPCTL.bit.SHDWAMODE = 0;
    EPwm8Regs.CMPCTL.bit.LOADBMODE = 0;
    EPwm8Regs.CMPCTL.bit.SHDWBMODE = 0;
    EPwm8Regs.AQSFRC.bit.RLDCSF = 2;
    EPwm8Regs.AQCSFRC.bit.CSFA = 1;
    EPwm8Regs.AQCTLA.bit.CAU = 2;
    EPwm8Regs.AQCTLA.bit.CAD = 1;
    EPwm8Regs.AQCSFRC.bit.CSFB = 1;
    EPwm8Regs.AQCTLB.bit.CBU = 1;
    EPwm8Regs.AQCTLB.bit.CBD = 2;
    EPwm1Regs.TBPRD = PWM_PERIOD_50HZ;
    EPwm3Regs.TBPRD = PWM_PERIOD_50HZ;
    EPwm4Regs.TBPRD = PWM_PERIOD_50HZ;
    EPwm5Regs.TBPRD = PWM_PERIOD_50HZ;
    EPwm7Regs.TBPRD = LV_PWM_PERIOD;
    EPwm8Regs.TBPRD = LV_PWM_PERIOD;
    trip_setup_eps();
    EALLOW;
    SysCtrlRegs.PCLKCR0.bit.TBCLKSYNC = 1;
    EDIS;
    InitEPwm1Gpio();
    InitEPwm3Gpio();
    InitEPwm4Gpio();
    InitEPwm5Gpio();
    InitEPwm7Gpio();
    InitEPwm8Gpio();
}

/* On grid: the trip input stops EPWM1, 3, 4 and 5 until task0 clears it (one-shot). */
void trip_setup_grid(void)
{
    EALLOW;
    EPwm3Regs.TZSEL.bit.OSHT1 = 1;
    EPwm3Regs.TZSEL.bit.CBC1 = 0;
    EPwm3Regs.TZCTL.bit.TZA = 2;
    EPwm3Regs.TZCTL.bit.TZB = 2;
    EPwm3Regs.TZEINT.bit.OST = 1;
    EPwm3Regs.TZCLR.bit.OST = 1;
    EPwm3Regs.TZCLR.bit.INT = 1;
    EPwm4Regs.TZSEL.bit.OSHT1 = 1;
    EPwm4Regs.TZSEL.bit.CBC1 = 0;
    EPwm4Regs.TZCTL.bit.TZA = 2;
    EPwm4Regs.TZCTL.bit.TZB = 2;
    EPwm4Regs.TZEINT.bit.OST = 0;
    EPwm4Regs.TZCLR.bit.OST = 1;
    EPwm1Regs.TZSEL.bit.OSHT1 = 1;
    EPwm1Regs.TZSEL.bit.CBC1 = 0;
    EPwm1Regs.TZCTL.bit.TZA = 2;
    EPwm1Regs.TZCTL.bit.TZB = 2;
    EPwm1Regs.TZEINT.bit.OST = 0;
    EPwm1Regs.TZCLR.bit.OST = 1;
    EPwm5Regs.TZSEL.bit.OSHT1 = 1;
    EPwm5Regs.TZSEL.bit.CBC1 = 0;
    EPwm5Regs.TZCTL.bit.TZA = 2;
    EPwm5Regs.TZCTL.bit.TZB = 2;
    EPwm5Regs.TZEINT.bit.OST = 0;
    EPwm5Regs.TZCLR.bit.OST = 1;
    EPwm7Regs.TZSEL.bit.OSHT1 = 0;
    EPwm7Regs.TZSEL.bit.CBC1 = 0;
    EPwm7Regs.TZEINT.bit.OST = 0;
    EPwm7Regs.TZCLR.bit.OST = 1;
    EPwm8Regs.TZSEL.bit.OSHT1 = 0;
    EPwm8Regs.TZSEL.bit.CBC1 = 0;
    EPwm8Regs.TZEINT.bit.OST = 0;
    EPwm8Regs.TZCLR.bit.OST = 1;
    EDIS;
    trip_timer = 0;
}

/* Off grid: the trip input stops them for the rest of the PWM period only (cycle by cycle). */
void trip_setup_eps(void)
{
    trip_timer = 0;
    EALLOW;
    EPwm3Regs.TZSEL.bit.CBC1 = 1;
    EPwm3Regs.TZSEL.bit.OSHT1 = 0;
    EPwm3Regs.TZCTL.bit.TZA = 2;
    EPwm3Regs.TZCTL.bit.TZB = 2;
    EPwm3Regs.TZEINT.bit.CBC = 0;
    EPwm3Regs.TZCLR.bit.INT = 1;
    EPwm4Regs.TZSEL.bit.CBC1 = 1;
    EPwm4Regs.TZSEL.bit.OSHT1 = 0;
    EPwm4Regs.TZCTL.bit.TZA = 2;
    EPwm4Regs.TZCTL.bit.TZB = 2;
    EPwm4Regs.TZEINT.bit.CBC = 0;
    EPwm1Regs.TZSEL.bit.CBC1 = 1;
    EPwm1Regs.TZSEL.bit.OSHT1 = 0;
    EPwm1Regs.TZCTL.bit.TZA = 2;
    EPwm1Regs.TZCTL.bit.TZB = 2;
    EPwm1Regs.TZEINT.bit.CBC = 0;
    EPwm5Regs.TZSEL.bit.CBC1 = 1;
    EPwm5Regs.TZSEL.bit.OSHT1 = 0;
    EPwm5Regs.TZCTL.bit.TZA = 2;
    EPwm5Regs.TZEINT.bit.CBC = 0;
    EPwm7Regs.TZSEL.bit.CBC1 = 0;
    EPwm7Regs.TZSEL.bit.OSHT1 = 0;
    EPwm7Regs.TZEINT.bit.CBC = 0;
    EPwm8Regs.TZSEL.bit.CBC1 = 0;
    EPwm8Regs.TZSEL.bit.OSHT1 = 0;
    EPwm8Regs.TZEINT.bit.CBC = 0;
    EDIS;
}

/* Slope and offset for temp_sensor_read from ADC channels 14 and 15. No caller in the image. */
void temp_sensor_cal(void)
{
    long span;
    unsigned int i;
    int low;
    int high;
    span = 26067768;
    low = 0;
    high = 0;
    DSP28x_usDelay(898);
    i = 0;
    while (i < 8) {
        AdcRegs.ADCSOCFRC1.bit.SOC14 = 1;
        while (AdcRegs.ADCCTL1.bit.ADCBSY == 0);
        high += AdcResult.ADCRESULT14;
        AdcRegs.ADCSOCFRC1.bit.SOC15 = 1;
        while (AdcRegs.ADCCTL1.bit.ADCBSY == 0);
        low += AdcResult.ADCRESULT15;
        i++;
    }
    high = high >> 3;
    low = low >> 3;
    temp_cal_slope = span / (long)(high - low);
    temp_cal_offset = (low << 1) - high;
}

/* A raw reading corrected by them, 0 to 4096. No caller in the image. */
int temp_sensor_read(unsigned int raw)
{
    int v;
    v = 0;
    v = raw - temp_cal_offset;
    if (v < 0) {
        v = 0;
    }
    v = (unsigned long)temp_cal_slope * v >> 14;
    return v > 4096 ? 4096 : v;
}
