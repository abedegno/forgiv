/* periph_adc.c: ADC1, converting by software start.

   The firmware sets ADC1 to scan 11 channels into DMA1 channel 1 (board_initialize_adc_dma),
   and TIM3_IRQHandler starts a scan with ADC_SoftwareStartConvCmd 4931.5 times a second. A
   scan here finishes at once: the model's code for each rank goes to the data register and
   through the DMA to the firmware's buffer, EOC is set and, with EOCIE on, ADC1_2 is raised.
   The run loop takes that interrupt before TIM3's next update, so the firmware's
   ADC1_2_IRQHandler runs once per scan, as on the chip. Calibration finishes at once too.

   The codes are set by buffer index (rank - 1), not by channel; sim_adc_set_code says which
   pin each index is. They stay as set across sim_boot.

   Batching (sim_adc_batching). Exact delivery costs two interrupts per scan, 4931 a second,
   which was a third of the run time. With batching on, the timer model hands TIM3's updates
   to periph_adc_batch_add instead of raising TIM3_IRQHandler, and the scans are owed until
   firmware code that could look at their results runs: clock.c calls periph_adc_flush before
   any task runs, before any interrupt handler other than SysTick's (OSTimeTick and the RS485
   direction counters read nothing the ADC writes), at the end of a busy wait and at the end
   of sim_run_ms, and this file calls it before any code changes. The flush does each owed
   scan in turn: the codes as ADC_SoftwareStartConvCmd picks them (the split patterns move on
   by one scan each time), then what ADC1_2_IRQHandler does with them (stm32f10x_it.c:294-325
   in 3020; 3022 has the same body), written out here in C on the same globals. The handler's
   inputs that are not codes (the calibration zero, the current zeros, the selected cell and
   the cell count) are written only by tasks, so they are the same at the flush as at each
   scan's own time. At the end the registers and the DMA buffer are left as the last scan and
   its two handlers leave them. tests/test_scenario.c runs the same input both ways and
   compares the firmware's readings every millisecond.

   Batching applies only while the firmware's set-up is the one it always uses (TIM3's update
   interrupt and ADC1's end of conversion interrupt both enabled and neither pending, 11 ranks
   scanned into adc_dma_buf by a circular DMA); otherwise the scan is delivered exactly. */
#include <stdio.h>
#include <stdlib.h>
#include "periph.h"
#include "periph_internal.h"
#include "stdperiph_types.h"

#define ADC1_BASE 0x40012400u
#define ADC2_BASE 0x40012800u
#define SR 0x00u
#define CR1 0x04u
#define CR2 0x08u
#define SMPR1 0x0Cu
#define SMPR2 0x10u
#define SQR1 0x2Cu
#define SQR2 0x30u
#define SQR3 0x34u
#define DR 0x4Cu

#define SR_EOC 0x02u
#define SR_STRT 0x10u
#define CR1_EOCIE 0x20u
#define CR1_SCAN 0x100u
#define CR2_ADON 0x01u
#define CR2_CAL 0x04u
#define CR2_RSTCAL 0x08u
#define CR2_DMA 0x100u
#define CR2_SWSTART 0x400000u
#define CR2_EXTTRIG 0x100000u
#define CR2_TSVREFE 0x800000u
#define ADC1_2_IRQ 18
#define RANKS 16

static uint16_t code[RANKS];

/* The split codes (periph_adc_set_split): index, the plain code, the other code for even and
   odd blocks of 200 conversions, the one in use now, and how many of every 200 conversions get
   it. split_phase counts conversions within the block, split_odd says which block it is. */
#define SPLIT_PERIOD 200
#define MAX_SPLITS 4
static struct { int index; uint16_t code, alt, alt_odd, now; int n_alt; } split[MAX_SPLITS];
static int splits, split_phase, split_odd;

/* The split pattern starts again with each boot, so two runs from a boot are the same. */
static int batching;   /* sim_adc_batching */
static uint32_t owed;  /* scans owed by the batch */

void periph_adc_boot(void) {
    owed = 0;
    split_phase = split_odd = 0;
    for (int i = 0; i < splits; i++)
        split[i].now = split[i].alt;
}

static void check_base(uint32_t base) {
    if (base != ADC1_BASE && base != ADC2_BASE) {
        fprintf(stderr, "adc: 0x%08X is not ADC1 or ADC2\n", (unsigned)base);
        abort();
    }
}

void ADC_Init(uint32_t base, const ADC_InitTypeDef *init) {
    check_base(base);
    REG(base + CR1) = (REG(base + CR1) & ~0x000F0100u) | init->ADC_Mode |
                      ((uint32_t)init->ADC_ScanConvMode << 8);
    REG(base + CR2) = (REG(base + CR2) & ~0x000E0802u) | init->ADC_DataAlign |
                      init->ADC_ExternalTrigConv | ((uint32_t)init->ADC_ContinuousConvMode << 1);
    REG(base + SQR1) = (REG(base + SQR1) & ~0x00F00000u) |
                       ((uint32_t)(uint8_t)(init->ADC_NbrOfChannel - 1u) << 20);
}

/* Channel channel at rank rank (1 to 16), with its sample time. */
void ADC_RegularChannelConfig(uint32_t base, uint32_t channel, uint32_t rank, uint32_t sample) {
    check_base(base);
    channel &= 0x1Fu;
    rank &= 0xFFu;
    sample &= 7u;
    uint32_t smpr = channel > 9 ? SMPR1 : SMPR2;
    int s = 3 * (int)(channel > 9 ? channel - 10 : channel);
    REG(base + smpr) = (REG(base + smpr) & ~(7u << s)) | (sample << s);
    uint32_t sqr = rank < 7 ? SQR3 : rank < 13 ? SQR2 : SQR1;
    int q = 5 * (int)(rank < 7 ? rank - 1 : rank < 13 ? rank - 7 : rank - 13);
    REG(base + sqr) = (REG(base + sqr) & ~(0x1Fu << q)) | (channel << q);
}

static void set_cr2(uint32_t base, uint32_t bits, uint32_t state) {
    check_base(base);
    if (state & 0xFFu)
        REG(base + CR2) |= bits;
    else
        REG(base + CR2) &= ~bits;
}

void ADC_Cmd(uint32_t base, uint32_t state) { set_cr2(base, CR2_ADON, state); }
void ADC_DMACmd(uint32_t base, uint32_t state) { set_cr2(base, CR2_DMA, state); }
void ADC_TempSensorVrefintCmd(uint32_t state) { set_cr2(ADC1_BASE, CR2_TSVREFE, state); }

void ADC_ITConfig(uint32_t base, uint32_t it, uint32_t state) {
    check_base(base);
    if (state & 0xFFu)
        REG(base + CR1) |= it & 0xFFu;
    else
        REG(base + CR1) &= ~(it & 0xFFu);
}

/* Calibration takes no time here: RSTCAL and CAL read back as done. */
void ADC_ResetCalibration(uint32_t base) { check_base(base); }
void ADC_StartCalibration(uint32_t base) { check_base(base); }
uint32_t ADC_GetResetCalibrationStatus(uint32_t base) {
    check_base(base);
    return (REG(base + CR2) & CR2_RSTCAL) != 0;
}
uint32_t ADC_GetCalibrationStatus(uint32_t base) {
    check_base(base);
    return (REG(base + CR2) & CR2_CAL) != 0;
}

void ADC_ClearITPendingBit(uint32_t base, uint32_t it) {
    check_base(base);
    REG(base + SR) &= ~((it >> 8) & 0xFFu);
}

/* The codes of the next scan: the split indices take their code for this conversion, and
   the split pattern moves on by one. */
static void next_scan_codes(void) {
    for (int i = 0; i < splits; i++)
        code[split[i].index] = split_phase < split[i].n_alt ? split[i].now : split[i].code;
    if (++split_phase == SPLIT_PERIOD) {
        split_phase = 0;
        split_odd ^= 1;
        for (int i = 0; i < splits; i++)
            split[i].now = split_odd ? split[i].alt_odd : split[i].alt;
    }
}

void ADC_SoftwareStartConvCmd(uint32_t base, uint32_t state) {
    check_base(base);
    periph_adc_flush();
    if (!(state & 0xFFu)) {
        REG(base + CR2) &= ~(CR2_SWSTART | CR2_EXTTRIG);
        return;
    }
    REG(base + CR2) |= CR2_SWSTART | CR2_EXTTRIG;
    if (!(REG(base + CR2) & CR2_ADON))
        return;
    REG(base + CR2) &= ~CR2_SWSTART; /* the hardware clears it as the scan starts */
    next_scan_codes();
    int n = REG(base + CR1) & CR1_SCAN ? (int)((REG(base + SQR1) >> 20) & 0xFu) + 1 : 1;
    REG(base + DR) = code[n - 1];
    if (base == ADC1_BASE && (REG(base + CR2) & CR2_DMA))
        periph_dma_adc_store(code, n);
    REG(base + SR) |= SR_STRT | SR_EOC;
    if (REG(base + CR1) & CR1_EOCIE)
        sim_irq_raise(ADC1_2_IRQ);
}

static void check_index(const char *what, int index) {
    if (index < 0 || index > 10) {
        fprintf(stderr, "%s: index %d is not 0 to 10\n", what, index);
        abort();
    }
}

static void end_split(int index) {
    for (int i = 0; i < splits; i++)
        if (split[i].index == index) {
            split[i] = split[--splits];
            return;
        }
}

void sim_adc_set_code(int index, uint16_t value) {
    check_index("sim_adc_set_code", index);
    periph_adc_flush();
    end_split(index);
    code[index] = value & 0xFFFu;
}

void periph_adc_set_split(int index, uint16_t value, uint16_t alt, uint16_t alt_odd, int n_alt) {
    check_index("periph_adc_set_split", index);
    periph_adc_flush();
    end_split(index);
    code[index] = value & 0xFFFu;
    if (n_alt <= 0)
        return;
    if (n_alt > SPLIT_PERIOD || splits == MAX_SPLITS) {
        fprintf(stderr, "periph_adc_set_split: bad split for index %d\n", index);
        abort();
    }
    split[splits].index = index;
    split[splits].code = value & 0xFFFu;
    split[splits].alt = alt & 0xFFFu;
    split[splits].alt_odd = alt_odd & 0xFFFu;
    split[splits].now = split_odd ? split[splits].alt_odd : split[splits].alt;
    split[splits].n_alt = n_alt;
    splits++;
}

/* ---- batching ---- */

/* What ADC1_2_IRQHandler reads and writes (stm32f10x_it.c:261-325 gives the names it uses).
   The link puts each name at its at comment address. */
extern volatile uint8_t adc_avg_count;
extern volatile uint16_t adc_ring_index;
extern volatile int adc_avg_sum;
extern volatile uint8_t g_2000008D, g_2000008E, g_20000162;
extern volatile uint16_t g_200000CC, g_200000D0, g_20000120, g_20000128, g_20000158, g_2000015A,
    g_20000160;
extern volatile int g_2000110C[];
extern volatile uint16_t g_200011A8[], g_200011B2[], g_20001342[];
extern volatile uint16_t g_20003BBA[];

#define TIM3_BASE 0x40000400u
#define TIM_SR 0x10u
#define TIM_DIER 0x0Cu
#define TIM_UIF 1u
#define TIM3_IRQ 29
#define NVIC_ISER0 0xE000E100u
#define DMA1_CH1_CCR 0x40020008u
#define DMA1_CH1_CNDTR 0x4002000Cu
#define DMA1_CH1_CPAR 0x40020010u
#define DMA1_CH1_CMAR 0x40020014u
#define SCAN_RANKS 11

/* ADC1_2_IRQHandler on the codes of one scan, line by line (the DMA has just put c[0] to
   c[10] in adc_dma_buf, which is what the handler reads). */
static void handler_on(const uint16_t *c) {
    g_200011B2[adc_ring_index] = (uint16_t)(g_200000CC - c[4] - g_2000015A);
    g_20001342[adc_ring_index] = (uint16_t)(0x800 - c[6] - g_20000158);
    adc_ring_index++;
    if (adc_ring_index >= 200)
        adc_ring_index = 0;
    g_20000120 = c[7];
    g_20000128 = (uint16_t)(c[8] - 0x800);
    g_200011A8[3] = c[0];
    g_200011A8[0] = c[1];
    g_200011A8[1] = c[2];
    g_200011A8[2] = c[3];
    g_200011A8[4] = c[9];
    if (g_2000008D == g_2000008E && g_2000008D < 16 && g_2000008D < g_20000162) {
        if (g_200000D0 == 0) {
            if (adc_avg_count < 50)
                adc_avg_sum += c[5];
            adc_avg_count++;
            if (adc_avg_count >= 50) {
                adc_avg_count = 50;
                g_2000110C[g_2000008D] = adc_avg_sum;
            }
        }
    } else if (g_2000008E != g_2000008D) {
        adc_avg_sum = 0;
        adc_avg_count = 0;
    }
    g_20000160 = c[10];
    g_2000008E = g_2000008D;
}

void sim_adc_batching(int on) {
    periph_adc_flush();
    batching = on != 0;
}

int periph_adc_batch_add(uint32_t scans) {
    uint32_t iser = REG(NVIC_ISER0);
    if (!batching || !(iser & (1u << TIM3_IRQ)) || !(iser & (1u << ADC1_2_IRQ)) ||
        !(REG(TIM3_BASE + TIM_DIER) & TIM_UIF) || (REG(TIM3_BASE + TIM_SR) & TIM_UIF) ||
        clock_irq_pending(TIM3_IRQ) || clock_irq_pending(ADC1_2_IRQ))
        return 0;
    uint32_t cr1 = REG(ADC1_BASE + CR1), cr2 = REG(ADC1_BASE + CR2);
    uint32_t ccr = REG(DMA1_CH1_CCR);
    if (!(cr1 & CR1_EOCIE) || !(cr1 & CR1_SCAN) || (cr2 & (CR2_ADON | CR2_DMA)) != (CR2_ADON | CR2_DMA) ||
        ((REG(ADC1_BASE + SQR1) >> 20) & 0xFu) + 1 != SCAN_RANKS || (ccr & 0x21u) != 0x21u ||
        REG(DMA1_CH1_CPAR) != ADC1_BASE + DR ||
        REG(DMA1_CH1_CMAR) != (uint32_t)(uintptr_t)g_20003BBA ||
        (REG(DMA1_CH1_CNDTR) & 0xFFFFu) < SCAN_RANKS)
        return 0;
    owed += scans;
    return 1;
}

void periph_adc_flush(void) {
    if (!owed)
        return;
    uint32_t n = owed;
    owed = 0;
    /* While no split moves the cell output (index 5), every scan of the batch after the first
       does the same to the cell sum, so I do the first with the handler as written and keep
       the rest in locals: the current rings get each scan's samples, and what the handler
       copies or sums from the other indices comes out the same (tests/test_scenario.c checks
       it all against exact delivery). */
    int cell_split = 0;
    for (int i = 0; i < splits; i++)
        cell_split |= split[i].index == 5;
    next_scan_codes();
    handler_on(code);
    if (n > 1 && (cell_split || adc_ring_index >= 200 || adc_avg_count > 50)) {
        for (uint32_t k = 1; k < n; k++) {
            next_scan_codes();
            handler_on(code);
        }
    } else if (n > 1) {
        /* only the two current inputs change from scan to scan, so the codes of indices 4 and
           6 are worked out here as next_scan_codes would, and the split state is put back
           after the last scan */
        struct pick { uint16_t code, alt, alt_odd; unsigned n_alt; } in[2];
        static const int in_index[2] = {4, 6};
        for (int j = 0; j < 2; j++) {
            in[j].code = in[j].alt = in[j].alt_odd = code[in_index[j]];
            in[j].n_alt = 0;
            for (int i = 0; i < splits; i++)
                if (split[i].index == in_index[j]) {
                    in[j].code = split[i].code;
                    in[j].alt = split[i].alt;
                    in[j].alt_odd = split[i].alt_odd;
                    in[j].n_alt = (unsigned)split[i].n_alt;
                }
        }
        unsigned idx = adc_ring_index, phase = (unsigned)split_phase, odd = (unsigned)split_odd;
        unsigned last_phase = phase, last_odd = odd;
        uint16_t zero = g_200000CC, primary_zero = g_2000015A, secondary_zero = g_20000158;
        for (uint32_t k = 1; k < n; k++) {
            uint16_t c4 = phase < in[0].n_alt ? (odd ? in[0].alt_odd : in[0].alt) : in[0].code;
            uint16_t c6 = phase < in[1].n_alt ? (odd ? in[1].alt_odd : in[1].alt) : in[1].code;
            g_200011B2[idx] = (uint16_t)(zero - c4 - primary_zero);
            g_20001342[idx] = (uint16_t)(0x800 - c6 - secondary_zero);
            if (++idx >= 200)
                idx = 0;
            last_phase = phase;
            last_odd = odd;
            if (++phase == SPLIT_PERIOD) {
                phase = 0;
                odd ^= 1;
            }
        }
        adc_ring_index = (uint16_t)idx;
        split_phase = (int)phase;
        split_odd = (int)odd;
        for (int i = 0; i < splits; i++) {
            split[i].now = odd ? split[i].alt_odd : split[i].alt;
            code[split[i].index] = last_phase < (unsigned)split[i].n_alt
                                       ? (last_odd ? split[i].alt_odd : split[i].alt)
                                       : split[i].code;
        }
        /* the copies take the last scan's codes */
        g_20000120 = code[7];
        g_20000128 = (uint16_t)(code[8] - 0x800);
        g_200011A8[3] = code[0];
        g_200011A8[0] = code[1];
        g_200011A8[1] = code[2];
        g_200011A8[2] = code[3];
        g_200011A8[4] = code[9];
        g_20000160 = code[10];
        /* after the first scan the selected cell is the last one, so each scan sums until 50
           and then stores the sum */
        uint8_t cell = g_2000008D;
        if (cell < 16 && cell < g_20000162 && g_200000D0 == 0) {
            uint32_t more = n - 1, count = adc_avg_count;
            uint32_t add = count < 50 ? (50 - count < more ? 50 - count : more) : 0;
            adc_avg_sum = (int)((uint32_t)adc_avg_sum + add * code[5]);
            count += more > add ? 50 - count : add;
            if (count > 50)
                count = 50;
            adc_avg_count = (uint8_t)count;
            if (count >= 50)
                g_2000110C[cell] = adc_avg_sum;
        }
    }
    /* what the last scan and its two handlers leave: TIM3's flag cleared by its handler, the
       start and data registers of the scan, EOC cleared by the ADC handler, the buffer */
    REG(TIM3_BASE + TIM_SR) &= ~TIM_UIF;
    REG(ADC1_BASE + CR2) |= CR2_EXTTRIG;
    REG(ADC1_BASE + DR) = code[SCAN_RANKS - 1];
    periph_dma_adc_store(code, SCAN_RANKS);
    REG(ADC1_BASE + SR) = (REG(ADC1_BASE + SR) | SR_STRT) & ~SR_EOC;
}
