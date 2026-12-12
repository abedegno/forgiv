/* periph_misc.c: RCC, NVIC, EXTI, PWR, BKP, RTC, DMA, SPI, WWDG and the reset request in
   SCB AIRCR.

   RCC: the clock enables and resets are only stored. The LSE is ready as soon as it is
   switched on. SystemInit writes the RCC registers directly and waits for the HSE; the HSE
   never reports ready here, so SystemInit gives up after its count, as before this model, and
   the firmware keeps its SystemCoreClock of 72 MHz.

   NVIC: NVIC_Init works out the priority byte as ST's code does, from the priority group in
   AIRCR, and sets it in IP; the enable bit goes into ISER (and reads back from ICER, as on
   the chip). clock.c reads both when it picks the next interrupt.

   EXTI: an edge on a routed pin (periph_gpio.c) or the RTC alarm (line 17) sets the line's
   pending bit if its trigger matches, and raises its interrupt if the line is unmasked.

   RTC: the counter runs on battery time. sim_boot seeds it from the battery start time
   (start_ms / 1000, truncated to 32 bits); RTC_SetCounter, and the backup domain reset in
   BKP_DeInit, restart it from a new value. It wraps from 0xFFFFFFFF to 0 as on the chip.
   The RTC's own interrupt (vector 3) is never raised: the firmware never enables it.

   BKP: the data registers are 16-bit values in 32-bit slots, at ST's BKP_DRx offsets. They
   start at 0 at each sim_boot, unless sim_bkp_set gave them a value for it.

   PWR: PWR_EnterSTANDBYMode ends the run (sim_reset "standby"): leaving standby is a reset
   on the chip.

   DMA: only the ADC's request is modelled (periph_dma_adc_store); the address the firmware
   gives DMA_Init is where the codes go, so the buffer is the firmware's own.

   SPI: a frame finishes at once and reads back 0. SPI1 frames sent while PC5 is low go to the
   measuring chip model (afe_model.c).

   WWDG and AIRCR: writes to them are plain stores to register memory. periph_reset_request
   looks at them; clock.c asks it before each millisecond, at every __enable_irq and at
   every DSB. FLASH: the firmware calls no FLASH function; its only flash write is the
   boot-loader's (host/stubs.c). */
#include <stdio.h>
#include <stdlib.h>
#include "periph.h"
#include "periph_internal.h"
#include "stdperiph_types.h"

/* RCC */
#define RCC_CR 0x40021000u
#define RCC_CFGR 0x40021004u
#define RCC_APB2RSTR 0x4002100Cu
#define RCC_AHBENR 0x40021014u
#define RCC_APB2ENR 0x40021018u
#define RCC_APB1ENR 0x4002101Cu
#define RCC_BDCR 0x40021020u
#define RCC_CSR 0x40021024u
#define BDCR_LSEON 0x1u
#define BDCR_LSERDY 0x2u
#define BDCR_RTCEN 0x8000u

/* NVIC and SCB */
#define NVIC_ISER 0xE000E100u
#define NVIC_ICER 0xE000E180u
#define NVIC_IP 0xE000E400u
#define SCB_VTOR 0xE000ED08u
#define SCB_AIRCR 0xE000ED0Cu
#define AIRCR_VECTKEY 0x05FA0000u
#define AIRCR_SYSRESETREQ 0x4u

/* EXTI */
#define EXTI_IMR 0x40010400u
#define EXTI_EMR 0x40010404u
#define EXTI_RTSR 0x40010408u
#define EXTI_FTSR 0x4001040Cu
#define EXTI_PR 0x40010414u
#define AFIO_EXTICR1 0x40010008u
#define EXTI_RTC_ALARM_LINE (1u << 17)

/* PWR */
#define PWR_CR 0x40007000u
#define PWR_CSR 0x40007004u
#define PWR_CR_DBP 0x100u
#define PWR_CSR_EWUP 0x100u

/* BKP */
#define BKP_BASE 0x40006C00u
#define BKP_LAST 0xBCu /* BKP_DR42 */

/* RTC */
#define RTC_CRH 0x40002800u
#define RTC_CRL 0x40002804u
#define RTC_PRLH 0x40002808u
#define RTC_PRLL 0x4000280Cu
#define RTC_CNTH 0x40002818u
#define RTC_CNTL 0x4000281Cu
#define RTC_ALRH 0x40002820u
#define RTC_ALRL 0x40002824u
#define CRL_ALRF 0x2u
#define CRL_RSF 0x8u
#define CRL_CNF 0x10u
#define CRL_RTOFF 0x20u
#define RTC_ALARM_IRQ 41

/* DMA1 channel 1 */
#define DMA1_ISR 0x40020000u
#define DMA1_CH1 0x40020008u
#define CCR 0x0u
#define CNDTR 0x4u
#define CPAR 0x8u
#define CMAR 0xCu
#define CCR_EN 0x1u
#define CCR_CIRC 0x20u
#define ADC1_DR 0x4001244Cu

/* SPI */
#define SPI_CR1 0x0u
#define SPI_SR 0x8u
#define SPI_DR 0xCu
#define SPI_CRCPR 0x10u
#define SPI_I2SCFGR 0x1Cu
#define SPI_SR_RXNE 0x1u
#define SPI_SR_TXE 0x2u
#define SPI_SR_CRCERR 0x10u

#define WWDG_CR 0x40002C00u
#define WWDG_CR_WDGA 0x80u

static void set_bits(uint32_t addr, uint32_t bits, uint32_t state) {
    if (state & 0xFFu)
        REG(addr) |= bits;
    else
        REG(addr) &= ~bits;
}

/* ---- RCC ---- */

void RCC_AHBPeriphClockCmd(uint32_t p, uint32_t state) { set_bits(RCC_AHBENR, p, state); }
void RCC_APB2PeriphClockCmd(uint32_t p, uint32_t state) { set_bits(RCC_APB2ENR, p, state); }
void RCC_APB1PeriphClockCmd(uint32_t p, uint32_t state) { set_bits(RCC_APB1ENR, p, state); }
void RCC_APB2PeriphResetCmd(uint32_t p, uint32_t state) { set_bits(RCC_APB2RSTR, p, state); }

void RCC_ADCCLKConfig(uint32_t divider) {
    REG(RCC_CFGR) = (REG(RCC_CFGR) & ~0xC000u) | (divider & 0xC000u);
}

/* RCC_LSE_OFF 0, RCC_LSE_ON 1, RCC_LSE_Bypass 4. The crystal is ready at once. */
void RCC_LSEConfig(uint32_t lse) {
    REG(RCC_BDCR) &= ~0x7u;
    if (lse & 0x1u)
        REG(RCC_BDCR) |= BDCR_LSEON | BDCR_LSERDY;
    else if (lse & 0x4u)
        REG(RCC_BDCR) |= 0x4u | BDCR_LSERDY;
}

void RCC_RTCCLKConfig(uint32_t source) { REG(RCC_BDCR) |= source & 0x300u; }
void RCC_RTCCLKCmd(uint32_t state) { set_bits(RCC_BDCR, BDCR_RTCEN, state); }

/* The flag code's bits 5 to 7 pick the register (1 CR, 2 BDCR, 3 CSR); bits 0 to 4 the bit. */
uint32_t RCC_GetFlagStatus(uint32_t flag) {
    uint32_t which = (flag & 0xFFu) >> 5, reg;
    if (which == 1)
        reg = REG(RCC_CR);
    else if (which == 2)
        reg = REG(RCC_BDCR);
    else
        reg = REG(RCC_CSR);
    return (reg >> (flag & 0x1Fu)) & 1u;
}

/* ---- NVIC ---- */

void NVIC_PriorityGroupConfig(uint32_t group) { REG(SCB_AIRCR) = AIRCR_VECTKEY | (group & 0x700u); }

void NVIC_Init(const NVIC_InitTypeDef *init) {
    uint32_t irq = init->NVIC_IRQChannel;
    uint32_t word = NVIC_ISER + 4u * (irq >> 5), bit = 1u << (irq & 31u);
    if (init->NVIC_IRQChannelCmd) {
        uint32_t group_bits = (0x700u - (REG(SCB_AIRCR) & 0x700u)) >> 8;
        uint32_t priority = (uint32_t)init->NVIC_IRQChannelPreemptionPriority << (4u - group_bits);
        priority |= init->NVIC_IRQChannelSubPriority & (0x0Fu >> group_bits);
        *(volatile uint8_t *)sim_reg(NVIC_IP + irq) = (uint8_t)(priority << 4);
        REG(word) |= bit;
    } else {
        REG(word) &= ~bit;
    }
    REG(NVIC_ICER + 4u * (irq >> 5)) = REG(word);
}

void NVIC_SetVectorTable(uint32_t base, uint32_t offset) {
    REG(SCB_VTOR) = base | (offset & 0x1FFFFF80u);
}

/* ---- EXTI ---- */

static void exti_trigger(uint32_t line_bits, int irq) {
    REG(EXTI_PR) |= line_bits;
    if (REG(EXTI_IMR) & line_bits)
        sim_irq_raise(irq);
}

static int exti_irq(int line) {
    if (line <= 4)
        return 6 + line;
    return line <= 9 ? 23 : 40;
}

void periph_exti_pin_change(int port, uint16_t changed, uint16_t idr) {
    uint32_t rising = REG(EXTI_RTSR), falling = REG(EXTI_FTSR);
    if (!((rising | falling) & changed))
        return;
    for (int line = 0; line < 16; line++) {
        uint32_t bit = 1u << line;
        if (!(changed & bit))
            continue;
        uint32_t routed = (REG(AFIO_EXTICR1 + 4u * (uint32_t)(line >> 2)) >> (4 * (line & 3))) & 0xFu;
        if ((int)routed != port)
            continue;
        if ((idr & bit) ? (rising & bit) : (falling & bit))
            exti_trigger(bit, exti_irq(line));
    }
}

/* Mode 0 interrupt (IMR) or 4 event (EMR); trigger 8 rising (RTSR), 0xC falling (FTSR) or 0x10
   both, as offsets from the EXTI base, which is how ST's code uses them. */
void EXTI_Init(const EXTI_InitTypeDef *init) {
    uint32_t line = init->EXTI_Line, mode = EXTI_IMR + init->EXTI_Mode;
    if (!init->EXTI_LineCmd) {
        REG(mode) &= ~line;
        return;
    }
    REG(EXTI_IMR) &= ~line;
    REG(EXTI_EMR) &= ~line;
    REG(mode) |= line;
    REG(EXTI_RTSR) &= ~line;
    REG(EXTI_FTSR) &= ~line;
    if (init->EXTI_Trigger == 0x10) {
        REG(EXTI_RTSR) |= line;
        REG(EXTI_FTSR) |= line;
    } else {
        REG(EXTI_IMR + init->EXTI_Trigger) |= line;
    }
}

uint32_t EXTI_GetITStatus(uint32_t line) {
    return (REG(EXTI_PR) & line) != 0 && (REG(EXTI_IMR) & line) != 0;
}

void EXTI_ClearITPendingBit(uint32_t line) { REG(EXTI_PR) &= ~line; }

/* ---- PWR ---- */

void PWR_BackupAccessCmd(uint32_t state) { set_bits(PWR_CR, PWR_CR_DBP, state); }
void PWR_WakeUpPinCmd(uint32_t state) { set_bits(PWR_CSR, PWR_CSR_EWUP, state); }
uint32_t PWR_GetFlagStatus(uint32_t flag) { return (REG(PWR_CSR) & flag) != 0; }
void PWR_ClearFlag(uint32_t flag) { REG(PWR_CSR) &= ~(flag & 0x3u); }
void PWR_EnterSTANDBYMode(void) { sim_reset("standby"); }

/* ---- BKP ---- */

static uint16_t bkp_preset[BKP_LAST / 4 + 1];
static uint8_t bkp_preset_set[BKP_LAST / 4 + 1];

static uint32_t bkp_addr(uint32_t reg) {
    reg &= 0xFFFFu;
    if (reg < 4 || reg > BKP_LAST || (reg & 3u) || (reg > 0x28 && reg < 0x40)) {
        fprintf(stderr, "bkp: 0x%X is not a BKP data register\n", (unsigned)reg);
        abort();
    }
    return BKP_BASE + reg;
}

uint32_t BKP_ReadBackupRegister(uint32_t reg) { return REG(bkp_addr(reg)) & 0xFFFFu; }
void BKP_WriteBackupRegister(uint32_t reg, uint32_t value) { REG(bkp_addr(reg)) = value & 0xFFFFu; }

void sim_bkp_set(int reg, uint16_t v) {
    uint32_t addr = bkp_addr((uint32_t)reg);
    bkp_preset[reg / 4] = v;
    bkp_preset_set[reg / 4] = 1;
    REG(addr) = v;
}

/* ---- RTC ---- */

static uint32_t rtc_start_count; /* the counter at rtc_start_ms */
static uint64_t rtc_start_ms;
static uint32_t rtc_last;       /* the counter at the last tick, for the alarm */
static uint64_t rtc_next_ms;    /* when the counter next moves on, so the tick need not divide */

static uint32_t rtc_now(void) {
    return rtc_start_count + (uint32_t)((sim_now_ms() - rtc_start_ms) / 1000u);
}

static void rtc_mirror(uint32_t count) {
    REG(RTC_CNTH) = count >> 16;
    REG(RTC_CNTL) = count & 0xFFFFu;
}

static void rtc_restart(uint32_t count) {
    rtc_start_count = count;
    rtc_start_ms = sim_now_ms();
    rtc_next_ms = rtc_start_ms + 1000u;
    rtc_last = count;
    rtc_mirror(count);
}

uint32_t RTC_GetCounter(void) { return rtc_now(); }
void RTC_SetCounter(uint32_t count) { rtc_restart(count); }
void RTC_SetPrescaler(uint32_t prescaler) {
    REG(RTC_PRLH) = (prescaler >> 16) & 0xFu;
    REG(RTC_PRLL) = prescaler & 0xFFFFu;
}
void RTC_SetAlarm(uint32_t alarm) {
    REG(RTC_ALRH) = alarm >> 16;
    REG(RTC_ALRL) = alarm & 0xFFFFu;
}
void RTC_EnterConfigMode(void) { REG(RTC_CRL) |= CRL_CNF; }
void RTC_ExitConfigMode(void) { REG(RTC_CRL) &= ~CRL_CNF; }
void RTC_WaitForLastTask(void) {}                      /* RTOFF is always set */
void RTC_WaitForSynchro(void) { REG(RTC_CRL) |= CRL_RSF; } /* synchronised at once */
void RTC_ITConfig(uint32_t it, uint32_t state) { set_bits(RTC_CRH, it & 0x7u, state); }
uint32_t RTC_GetFlagStatus(uint32_t flag) { return (REG(RTC_CRL) & flag & 0xFFFFu) != 0; }
uint32_t RTC_GetITStatus(uint32_t it) {
    return (REG(RTC_CRH) & it & 0x7u) != 0 && (REG(RTC_CRL) & it & 0x7u) != 0;
}
void RTC_ClearITPendingBit(uint32_t it) { REG(RTC_CRL) &= ~(it & 0x7u); }

/* A backup domain reset: the BKP registers, the RTC and the LSE settings go back to 0. */
void BKP_DeInit(void) {
    for (uint32_t reg = 0; reg <= BKP_LAST; reg += 4)
        REG(BKP_BASE + reg) = 0;
    REG(RCC_BDCR) = 0;
    REG(RTC_CRH) = 0;
    REG(RTC_CRL) = CRL_RTOFF;
    REG(RTC_ALRH) = 0xFFFFu;
    REG(RTC_ALRL) = 0xFFFFu;
    rtc_restart(0);
}

/* ---- DMA ---- */

void DMA_DeInit(uint32_t channel) {
    if (channel != DMA1_CH1) {
        fprintf(stderr, "dma: only DMA1 channel 1 is modelled, not 0x%08X\n", (unsigned)channel);
        abort();
    }
    REG(channel + CCR) = 0;
    REG(channel + CNDTR) = 0;
    REG(channel + CPAR) = 0;
    REG(channel + CMAR) = 0;
    REG(DMA1_ISR) &= ~0xFu;
}

void DMA_Init(uint32_t channel, const DMA_InitTypeDef *init) {
    if (channel != DMA1_CH1) {
        fprintf(stderr, "dma: only DMA1 channel 1 is modelled, not 0x%08X\n", (unsigned)channel);
        abort();
    }
    REG(channel + CCR) = (REG(channel + CCR) & 0xFFFF800Fu) | init->DMA_DIR | init->DMA_Mode |
                         init->DMA_PeripheralInc | init->DMA_MemoryInc |
                         init->DMA_PeripheralDataSize | init->DMA_MemoryDataSize |
                         init->DMA_Priority | init->DMA_M2M;
    REG(channel + CNDTR) = init->DMA_BufferSize & 0xFFFFu;
    REG(channel + CPAR) = init->DMA_PeripheralBaseAddr;
    REG(channel + CMAR) = init->DMA_MemoryBaseAddr;
}

void DMA_Cmd(uint32_t channel, uint32_t state) { set_bits(channel + CCR, CCR_EN, state); }

/* Half-word transfers from ADC1's data register to an incrementing memory address. */
void periph_dma_adc_store(const uint16_t *codes, int n) {
    uint32_t ch = DMA1_CH1, ccr = REG(ch + CCR);
    if (!(ccr & CCR_EN) || REG(ch + CPAR) != ADC1_DR)
        return;
    uint32_t left = REG(ch + CNDTR) & 0xFFFFu;
    if ((uint32_t)n > left)
        n = (int)left;
    if (n <= 0)
        return;
    uint32_t mem = REG(ch + CMAR);
    uint8_t *p = sim_ram(mem);
    (void)sim_ram(mem + 2u * (uint32_t)n - 1u); /* the whole run stays in RAM */
    for (int i = 0; i < n; i++) {
        p[2 * i] = (uint8_t)codes[i];
        p[2 * i + 1] = (uint8_t)(codes[i] >> 8);
    }
    if (!(ccr & CCR_CIRC))
        REG(ch + CNDTR) = left - (uint32_t)n;
    REG(DMA1_ISR) |= 0x7u; /* GIF1, TCIF1, HTIF1 */
}

/* ---- SPI ---- */

static void check_spi(uint32_t base) {
    if (base != 0x40013000u && base != 0x40003800u && base != 0x40003C00u) {
        fprintf(stderr, "spi: 0x%08X is not SPI1 to SPI3\n", (unsigned)base);
        abort();
    }
}

/* init is ST's SPI_InitTypeDef: nine half-words, the last the CRC polynomial. */
void SPI_Init(uint32_t base, const uint16_t *init) {
    check_spi(base);
    uint32_t cr1 = REG(base + SPI_CR1) & 0x3040u;
    for (int i = 0; i < 8; i++)
        cr1 |= init[i];
    REG(base + SPI_CR1) = cr1;
    REG(base + SPI_I2SCFGR) &= ~0x800u;
    REG(base + SPI_CRCPR) = init[8];
}

void SPI_Cmd(uint32_t base, uint32_t state) {
    check_spi(base);
    set_bits(base + SPI_CR1, 0x40u, state);
}

uint32_t SPI_I2S_GetFlagStatus(uint32_t base, uint32_t flag) {
    check_spi(base);
    return (REG(base + SPI_SR) & flag & 0xFFFFu) != 0;
}

/* Only CRCERR can be cleared by writing; TXE and RXNE are read-only on the chip. */
void SPI_I2S_ClearFlag(uint32_t base, uint32_t flag) {
    check_spi(base);
    REG(base + SPI_SR) &= ~(flag & SPI_SR_CRCERR);
}

/* The frame goes out and the answer is in at once. DR then holds what a read returns: always
   0, since the firmware never reads the measuring chip. A frame on SPI1 with PC5 (the chip
   select) low goes to the measuring chip model. */
void SPI_I2S_SendData(uint32_t base, uint32_t data) {
    check_spi(base);
    if (base == 0x40013000u && !sim_gpio_out('C', 5))
        afe_model_frame((uint16_t)data);
    REG(base + SPI_DR) = 0;
    REG(base + SPI_SR) |= SPI_SR_RXNE | SPI_SR_TXE;
}

uint32_t SPI_I2S_ReceiveData(uint32_t base) {
    check_spi(base);
    REG(base + SPI_SR) &= ~SPI_SR_RXNE;
    return REG(base + SPI_DR) & 0xFFFFu;
}

/* ---- reset requests, boot and tick ---- */

const char *periph_reset_request(void) {
    if ((REG(SCB_AIRCR) & 0xFFFF0000u) == AIRCR_VECTKEY && (REG(SCB_AIRCR) & AIRCR_SYSRESETREQ))
        return "aircr";
    if (REG(WWDG_CR) & WWDG_CR_WDGA)
        return "wwdg";
    return NULL;
}

void periph_misc_boot(uint64_t now_ms) {
    REG(RCC_CR) = 0x83u; /* HSI on and ready */
    for (unsigned i = 0; i < sizeof bkp_preset / sizeof bkp_preset[0]; i++) {
        if (bkp_preset_set[i])
            REG(BKP_BASE + 4u * i) = bkp_preset[i];
        bkp_preset_set[i] = 0;
    }
    REG(RTC_CRL) = CRL_RTOFF;
    REG(RTC_ALRH) = 0xFFFFu;
    REG(RTC_ALRL) = 0xFFFFu;
    rtc_start_count = (uint32_t)(now_ms / 1000u);
    rtc_start_ms = now_ms - now_ms % 1000u;
    rtc_next_ms = rtc_start_ms + 1000u;
    rtc_last = rtc_start_count;
    rtc_mirror(rtc_start_count);
    REG(0x40013000u + SPI_SR) = SPI_SR_TXE;
    REG(0x40003800u + SPI_SR) = SPI_SR_TXE;
    REG(0x40003C00u + SPI_SR) = SPI_SR_TXE;
}

/* The RTC: on each new second the counter registers follow, and the alarm fires when the
   counter reaches it (EXTI line 17, rising, which the firmware routes to RTCAlarm). */
void periph_misc_tick_ms(uint64_t now_ms) {
    if (now_ms < rtc_next_ms)
        return;
    uint32_t count = rtc_now();
    rtc_next_ms = rtc_start_ms + 1000u * ((uint64_t)(count - rtc_start_count) + 1u);
    if (count == rtc_last)
        return;
    rtc_last = count;
    rtc_mirror(count);
    uint32_t alarm = (REG(RTC_ALRH) << 16) | (REG(RTC_ALRL) & 0xFFFFu);
    if (count == alarm) {
        REG(RTC_CRL) |= CRL_ALRF;
        if (REG(EXTI_RTSR) & EXTI_RTC_ALARM_LINE)
            exti_trigger(EXTI_RTC_ALARM_LINE, RTC_ALARM_IRQ);
    }
}

/* Quiet milliseconds (clock.c's skipping): the RTC counter moves on, and its alarm may fire,
   only at the next second. */
uint64_t periph_misc_quiet_ms(uint64_t now_ms) {
    return rtc_next_ms > now_ms ? rtc_next_ms - now_ms - 1 : 0;
}

void periph_boot(uint64_t now_ms) {
    periph_gpio_boot();
    periph_timer_boot();
    periph_misc_boot(now_ms);
    periph_usart_boot();
    periph_adc_boot();
    afe_model_boot();
    eeprom_model_boot();
    pack_outputs_changed();
}

void periph_tick_ms(uint64_t now_ms) {
    periph_misc_tick_ms(now_ms);
    periph_usart_tick_ms();
    periph_timer_tick_ms();
}
