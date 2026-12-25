/* init.h: the device set-up (device_init.c) and the data it clears or fills. */
#ifndef INIT_H
#define INIT_H

#include "F2806x_Device.h"

typedef struct {
    int offset;
    int32 sum;
} adc_offset_t;

/* the zero offsets of five ADC results (adc_offset_measure) */
struct adc_offsets_t {
    adc_offset_t res8, res15, res2, res3, res7;
};
extern struct adc_offsets_t adc_offsets;

extern Uint16 adc_dma_buf[32]; /* two sets of the 16 ADC results */

void InitAdc(void);
void InitGpio(void);
void InitECap(void);
void InitEPwm(void);
void InitDmaAdc(void);
void InitFlash(void);
void epwm_trip_force(void);
void epwm_trip_clear(void);
void adc_offset_measure(void);
void timer2_init(void);
void iq_consts_init(void);
interrupt void control_isr(void);
interrupt void tz_trip_isr(void);
interrupt void grid_period_isr(void);

#endif
