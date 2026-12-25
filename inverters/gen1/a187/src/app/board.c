// clang-format off
/* at: sys_runtime_vars_init 0x0801F988, uart_init_all 0x0801F9FC, gpio_pc9_set 0x0801FC3A, gpio_pc9_init 0x0801FC58, adc_dma_init 0x0801FC86, tim3_init 0x0801FE86, cal_gain_validate 0x0801FEC8, cal_gains_validate_all 0x0801FEEA, grid_load_country_bytes 0x0801FF54, grid_load_country_limits 0x0801FF8A, grid_country_from_setting 0x080202B6, cfg_defaults_grid 0x0802032A, cfg_load_defaults 0x080203E0, cfg_load_all 0x0802057A, output_drive_pin_set 0x08020814, output_drive_gpio_init 0x0802082E, i2c_gpio_init 0x0802085A, gpio_pd2_init 0x08020882, led_fault_gpio_init 0x080208A8, led_set 0x080208D0, led_gpio_init 0x08020912, panel_gpio_init 0x08020936, board_init 0x08020980, hex_nibble_to_ascii 0x080209C8, cfg_limit_check 0x080209DE, rs485_modbus_de_set 0x080209E4, tim4_init 0x08020A74 */
/* at: settings_commit_flags 0x200001B0, dci_trip_time 0x200001BE, dci_trip_time_it 0x200001BF, g_200001C1 0x200001C1, grid_table_set 0x200001C5, dsp_reserved_page4_word 0x200001C6, eeprom_load_failed 0x200001C8, eeprom_load_ok 0x200001C9, hr31_value 0x200001CE, hr32_value 0x200001CF, inv_run_mode 0x200001D0, g_200001D1 0x200001D1, dsp_ignored_mode_byte 0x200001D2, g_200001D4 0x200001D4, dsp_output_permitted 0x200001F2, g_200001F6 0x200001F6, output_enabled 0x200001F8, pv1_voltage 0x20000200, dsp_rx_pages_seen 0x20000246, rs485_modbus_de_hold 0x20000263, eeprom_dirty 0x20000280, g_20000281 0x20000281, g_20000282 0x20000282, g_20000283 0x20000283, g_20000284 0x20000284, g_20000285 0x20000285, g_20000287 0x20000287, fault_recover_window 0x200002A8, g_200002AA 0x200002AA, g_200002AB 0x200002AB, g_200002B7 0x200002B7, usb_start_delay 0x20000322, meter_link_state 0x200003F2, adc_dma_buf 0x2000062E, fault_log 0x200018EF, cfg_settings 0x200019E6, cal_gains 0x20001AAF, energy_totals 0x20001AE7 */
/* at: nvic_init 0x08020AB6 */
/* at: stub_noop_1 0x08020B64, stub_noop_2 0x08020B66 */
/* at: stub_noop_3 0x08020B68, stub_noop_4 0x08020B6A */
/* at: gpio_pe2_init 0x08020B6C, gpio_pe2_set 0x08020B92, panel_led_pc7_set 0x08020BAC, panel_led_pc6_set 0x08020BC6, panel_led_pv_set 0x08020BE0, panel_led_import_set 0x08020C1C, panel_led_export_set 0x08020C3A */
/* opts: --cpu Cortex-M3 -O0 --loose_implicit_cast */
// clang-format on
/* board.c: board bring-up and the settings defaults. It sets up the GPIO, the three UARTs, the ADC
   with DMA, TIM3 (the ADC trigger), the LEDs and the output drive pin PB5; it loads every EEPROM
   block at boot, falling back to defaults block by block; and it holds the per-country grid limit
   tables.

   Entry points: board_init (from main); cfg_load_defaults (also from the Modbus write handlers for
   HR2 and HR163); grid_load_country_limits (also from HR2, HR28 and HR163 writes);
   calib_table_defaults lives in monitor.c. The NVIC set-up, the panel LED driver and the empty
   stubs are in this file too: they share its literal pools. Small drivers used from everywhere:
   led_set, led_fault_set, led_meter_set, output_drive_pin_set, gpio_pc9_set, rs485_modbus_de_set.
   Dead: hex_nibble_to_ascii, tim4_init.
   Data: the four grid tables grid_limits_tbl..tbl4 (const, flash); it defines most of the RAM
   blocks the settings live in (cfg_settings, cal_gains, energy_totals, fault_log; see settings.h,
   energy.h) and a set of run-time bytes zeroed by sys_runtime_vars_init.
   Neighbours: drivers/eeprom.c and drivers/i2c.c (the EEPROM it loads), monitor.c
   (calib_table_defaults, output_drive_off), the Modbus slave (the HR handlers that call back in
   here).

   Pins, as the code drives them (what each pin does on the board is inference from the names):
     PA9/PA10  USART1 aux MCU link          PC10/PC11 UART4 DSP link
     PB10/PB11 USART3 RS485: the Modbus slave and the energy meters, DE on PB2
     PB0, PB1  status LEDs (led_set 2, 1)   PB9       fault LED
     PA4       meter LED                    PB5       output drive
     PB6/PB7   I2C SCL/SDA (EEPROM), PB8 EEPROM WP
     PB12-PB15, PC6, PC7  panel indicators: load, PV, grid export, grid import, charge status
     PC9       output set by gpio_pc9_set (purpose not known)
     PD2       input, sampled in the ADC interrupt (a mains-cycle sync, inference)
     ADC: PA0-PA3, PC0, PC1, PC4, PC5: 8 conversions a scan by DMA

   name: descriptive (map/filenames.tsv). The original file is not known. */
#include "../include/firmware_types.h"
#include "../include/stdperiph_types.h"
#include "../include/board.h"
#include "../include/dsp_link.h"
#include "../include/eeprom.h"
#include "../include/energy.h"
#include "../include/faults.h"
#include "../include/measure.h"
#include "../include/meter.h"
#include "../include/modbus.h"
#include "../include/settings.h"
#include "../include/stdperiph.h"
#include "../include/sys.h"
#include "../include/uart.h"
#include "../include/usb.h"

/* The grid settings tables, one row per country code (0 to 15): voltage and frequency trip
   limits and times. The first table has a second set of 16 rows, all zero. */
const ushort grid_limits_tbl[2][16][12] = {
    {{1860, 2630, 4753, 5147, 8, 8, 6, 6, 30, 30, 2000, 50},
     {1860, 2630, 4753, 5147, 8, 8, 6, 6, 30, 30, 9000, 50},
     {2070, 2530, 4800, 5050, 24, 24, 24, 24, 30, 60, 2000, 50},
     {1810, 2580, 4703, 5197, 60, 60, 60, 7, 80, 80, 9000, 50},
     {1955, 2530, 4980, 5020, 75, 70, 3, 3, 30, 300, 1000, 30},
     {2160, 2440, 4703, 5097, 70, 70, 18, 18, 30, 200, 2000, 50},
     {1900, 2600, 4953, 5047, 20, 20, 20, 20, 30, 200, 2000, 50},
     {1860, 2630, 4749, 5151, 3, 3, 3, 3, 30, 180, 9000, 50},
     {1955, 2530, 4800, 5200, 148, 24, 29, 54, 30, 30, 2000, 50},
     {1950, 2640, 4700, 5100, 70, 8, 22, 22, 30, 200, 2000, 50},
     {1960, 2520, 4953, 5018, 98, 98, 50, 50, 30, 60, 2000, 50},
     {2070, 2530, 4750, 5200, 200, 200, 10, 10, 30, 60, 2000, 60},
     {2008, 2602, 4752, 5147, 130, 56, 957, 4670, 30, 30, 2000, 60},
     {1970, 2510, 4753, 5047, 4, 4, 3, 3, 30, 60, 2000, 50},
     {1940, 2420, 4950, 5050, 100, 50, 8, 8, 30, 120, 2000, 50},
     {1980, 2420, 4800, 5100, 86, 40, 3, 3, 30, 401, 2000, 50}}};
/* Second grid table, one row of 10 per country: limits copied to the "_out" set of settings
   (HR63-70), then dci_limit_b and dci_trip_time_it. */
const ushort grid_limits_tbl2[16][10] = {
    {1860, 2630, 4753, 5147, 8, 8, 6, 6, 2000, 50},
    {1860, 2630, 4753, 5147, 8, 8, 6, 6, 9000, 50},
    {1860, 2630, 4703, 5097, 20, 20, 20, 20, 2000, 50},
    {1810, 2630, 4703, 5197, 60, 7, 60, 7, 2000, 50},
    {345, 2645, 4750, 5150, 8, 8, 3, 3, 1000, 7},
    {2160, 2530, 4703, 5097, 70, 8, 18, 18, 2000, 50},
    {1900, 2600, 4953, 5047, 20, 20, 20, 20, 2000, 50},
    {1860, 2630, 4749, 5151, 3, 3, 3, 3, 2000, 50},
    {1380, 2740, 4780, 5220, 71, 10, 30, 57, 2000, 50},
    {1950, 2640, 4700, 5100, 70, 8, 22, 22, 2000, 50},
    {1160, 3090, 4803, 5047, 3, 1, 8, 8, 2000, 50},
    {2070, 2530, 4750, 5200, 200, 200, 10, 10, 2000, 50},
    {1857, 2707, 4702, 5198, 27, 27, 24, 25, 2000, 50},
    {1970, 2510, 4753, 5047, 4, 4, 3, 3, 2000, 50},
    {1100, 2640, 4950, 5050, 8, 8, 8, 8, 2000, 50},
    {1980, 2420, 4800, 5100, 86, 40, 3, 3, 2000, 50}};
/* Third grid table: four limits per country copied to HR79-82 (the "_c" set; HR81/82 get HR28 x
   1000 added like the others). */
const ushort grid_limits_tbl3[16][4] = {
    {1860, 2630, 4753, 5147}, {1860, 2630, 4753, 5147}, {1860, 2630, 4750, 5050},
    {1810, 2580, 4703, 5197}, {1978, 2507, 4990, 5010}, {2160, 2440, 4703, 5097},
    {1900, 2600, 4953, 5047}, {1960, 2525, 4750, 5016}, {1965, 2520, 4805, 5195},
    {1950, 2640, 4700, 5100}, {1960, 2520, 4953, 5018}, {2070, 2530, 4750, 5200},
    {2008, 2610, 4750, 5150}, {1970, 2510, 4753, 5047}, {1940, 2420, 4950, 5050},
    {1980, 2420, 4800, 5100}};
/* HR83 (10-minute average voltage limit) per country. */
const ushort grid_limits_tbl4[16] = {2530, 2530, 2530, 2530, 2530, 2530, 2530, 2530, 2530,
                                     2530, 2530, 2530, 2530, 2530, 2530, 2530};

/* Puts the run-time state in its start values: PB5 low, run mode 0, counters and flags
   cleared. The globals that still have a g_ address for a name are only ever cleared: nothing
   in the image reads them for a purpose, so they have no meaning to name. */
void sys_runtime_vars_init() {

    output_drive_off();
    g_200001D1 = 0;
    pv1_voltage = 0;
    pv1_voltage = 0;
    dsp_output_permitted = 0;
    fast_trip_on = 0;
    inv_run_mode = RUN_WAITING;
    g_20000285 = 0;
    g_20000284 = 0;
    fault_recover_window = 0;
    g_20000281 = 0;
    g_20000287[0] = 0;
    g_20000282 = 0;
    g_20000283 = 0;
    g_200001C1 = 0;
    g_200001F6 = 0;
    dsp_ignored_mode_byte = 0xff;
    g_200001D4 = 0;
    dsp_rx_pages_seen = 0;
    settings_commit_flags = 0;
    output_enabled = 0;
    g_200002B7 = 0;
    g_200002AA = 0;
    g_200002AB = 0;
    dsp_reserved_page4_word = 0;
    usb_start_delay = 0;
    meter_poll_restart();
}

/* Sets up the three ports at 9600 baud with receive and transmit-complete interrupts, and resets
   their receive queues to 150 bytes. USART1 (aux MCU) and UART4 (DSP) are 8N1. USART3 (the RS485
   port the Modbus slave and the meters share) is 8N1 when HR47 meter_type is 1 and 9 bits with
   even parity (8E1) otherwise. The RS485 driver-enable pin PB2 is a push-pull output. */
void uart_init_all() {
    GPIO_InitTypeDef gpio_config;
    USART_InitTypeDef uart_config;

    RCC_APB2PeriphClockCmd(0x4000, 1);
    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x200;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOA_BASE, &gpio_config);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 4;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOA_BASE, &gpio_config);
    uart_config.USART_BaudRate = 0x2580;
    uart_config.USART_WordLength = 0;
    uart_config.USART_StopBits = 0;
    uart_config.USART_Parity = 0;
    uart_config.USART_HardwareFlowControl = 0;
    uart_config.USART_Mode = 0xc;
    USART_Init(USART1_BASE, &uart_config);
    USART_ITConfig(USART1_BASE, 0x525, 1);
    USART_ITConfig(USART1_BASE, 0x626, 1);
    USART_Cmd(USART1_BASE, 1);
    USART_ClearITPendingBit(USART1_BASE, 0x626);
    uart_rx_reset(0, 0x96);
    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 4;
    gpio_config.GPIO_Speed = 3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init(GPIOB_BASE, &gpio_config);
    RCC_APB1PeriphClockCmd(0x40000, 1);
    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOB_BASE, &gpio_config);
    gpio_config.GPIO_Pin = 0x800;
    gpio_config.GPIO_Mode = 4;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOB_BASE, &gpio_config);
    if (cfg_settings.meter_type == 1) {
        uart_config.USART_BaudRate = 0x2580;
        uart_config.USART_WordLength = 0;
        uart_config.USART_StopBits = 0;
        uart_config.USART_Parity = 0;
        uart_config.USART_HardwareFlowControl = 0;
        uart_config.USART_Mode = 0xc;
    } else {
        uart_config.USART_BaudRate = 0x2580;
        uart_config.USART_WordLength = 0x1000;
        uart_config.USART_StopBits = 0;
        uart_config.USART_Parity = 0x400;
        uart_config.USART_HardwareFlowControl = 0;
        uart_config.USART_Mode = 0xc;
    }
    USART_Init(USART3_BASE, &uart_config);
    USART_ITConfig(USART3_BASE, 0x525, 1);
    USART_ITConfig(USART3_BASE, 0x626, 1);
    USART_Cmd(USART3_BASE, 1);
    USART_ClearITPendingBit(USART3_BASE, 0x626);
    uart_rx_reset(2, 0x96);
    RCC_APB1PeriphClockCmd(0x80000, 1);
    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOC_BASE, &gpio_config);
    gpio_config.GPIO_Pin = 0x800;
    gpio_config.GPIO_Mode = 4;
    gpio_config.GPIO_Speed = 3;
    GPIO_Init(GPIOC_BASE, &gpio_config);
    uart_config.USART_BaudRate = 0x2580;
    uart_config.USART_WordLength = 0;
    uart_config.USART_StopBits = 0;
    uart_config.USART_Parity = 0;
    uart_config.USART_HardwareFlowControl = 0;
    uart_config.USART_Mode = 0xc;
    USART_Init(UART4_BASE, &uart_config);
    USART_ITConfig(UART4_BASE, 0x525, 1);
    USART_ITConfig(UART4_BASE, 0x626, 1);
    USART_Cmd(UART4_BASE, 1);
    USART_ClearITPendingBit(UART4_BASE, 0x626);
    uart_rx_reset(3, 0x96);
}

/* Drives PC9: scheduler_periodic_update sets it to 1 on every pass after the first 3 s, and nothing
   sets it back. */
void gpio_pc9_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOC_BASE, 0x200);
    } else {
        GPIO_SetBits(GPIOC_BASE, 0x200);
    }
    return;
}

/* PC9 as a push-pull output, low. */
void gpio_pc9_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x200;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOC_BASE, &gpio_config);
    gpio_pc9_set(0);
    return;
}

/* ADC1 scans 8 channels into adc_dma_buf by DMA1 channel 1 (circular, 16-bit), started by
   software (TIM3_IRQHandler), with the end-of-conversion interrupt on, then calibrates. ADC
   clock PCLK2/6. Scan order: ch0, ch1, ch2, ch3, ch10, ch11, ch14, ch15; the
   temperature sensor is enabled but is not in the scan. ADC1_2_IRQHandler reads the buffer. */
void adc_dma_init() {
    ADC_InitTypeDef ADC_InitStructure;
    GPIO_InitTypeDef GPIO_InitStructure;
    DMA_InitTypeDef DMA_InitStructure;

    RCC_APB2PeriphClockCmd(0x201, 1);
    RCC_ADCCLKConfig(0x8000);
    RCC_AHBPeriphClockCmd(1, 1);
    RCC_APB2PeriphClockCmd(0x10, 1);
    GPIO_InitStructure.GPIO_Pin = 0x33;
    GPIO_InitStructure.GPIO_Mode = 0;
    GPIO_Init(GPIOC_BASE, &GPIO_InitStructure);
    RCC_APB2PeriphClockCmd(4, 1);
    GPIO_InitStructure.GPIO_Pin = 0xf;
    GPIO_InitStructure.GPIO_Mode = 0;
    GPIO_Init(GPIOA_BASE, &GPIO_InitStructure);
    DMA_DeInit(DMA1_Channel1_BASE);
    DMA_InitStructure.DMA_PeripheralBaseAddr = 0x4001244C;
    DMA_InitStructure.DMA_MemoryBaseAddr = (uint)adc_dma_buf;
    DMA_InitStructure.DMA_DIR = 0;
    DMA_InitStructure.DMA_BufferSize = 8;
    DMA_InitStructure.DMA_PeripheralInc = 0;
    DMA_InitStructure.DMA_MemoryInc = 0x80;
    DMA_InitStructure.DMA_PeripheralDataSize = 0x100;
    DMA_InitStructure.DMA_MemoryDataSize = 0x400;
    DMA_InitStructure.DMA_Mode = 0x20;
    DMA_InitStructure.DMA_Priority = 0x2000;
    DMA_InitStructure.DMA_M2M = 0;
    DMA_Init(DMA1_Channel1_BASE, &DMA_InitStructure);
    DMA_Cmd(DMA1_Channel1_BASE, 1);
    ADC_InitStructure.ADC_Mode = 0;
    ADC_InitStructure.ADC_ScanConvMode = 1;
    ADC_InitStructure.ADC_ContinuousConvMode = 0;
    ADC_InitStructure.ADC_ExternalTrigConv = 0xe0000;
    ADC_InitStructure.ADC_DataAlign = 0;
    ADC_InitStructure.ADC_NbrOfChannel = 8;
    ADC_Init(ADC1_BASE, &ADC_InitStructure);
    ADC_RegularChannelConfig(ADC1_BASE, 0, 1, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 1, 2, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 2, 3, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 3, 4, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 10, 5, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 11, 6, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 14, 7, 2);
    ADC_RegularChannelConfig(ADC1_BASE, 15, 8, 2);
    ADC_TempSensorVrefintCmd(1);
    ADC_DMACmd(ADC1_BASE, 1);
    ADC_ITConfig(ADC1_BASE, 0x220, 1);
    ADC_Cmd(ADC1_BASE, 1);
    ADC_ResetCalibration(ADC1_BASE);
    while (ADC_GetResetCalibrationStatus(ADC1_BASE))
        ;
    ADC_StartCalibration(ADC1_BASE);
    while (ADC_GetCalibrationStatus(ADC1_BASE))
        ;
}

/* TIM3 update interrupt at 72 MHz / 15 / 251, about 19.1 kHz. TIM3_IRQHandler starts an ADC scan
   on every second interrupt, so the ADC runs at about 9.6 kHz, 191 samples per 50 Hz cycle
   (inference from the clock tree; SystemInit sets 72 MHz). */
void tim3_init() {
    TIM_TimeBaseInitTypeDef timer_config;

    RCC_APB1PeriphClockCmd(2, 1);
    timer_config.TIM_Prescaler = 0xe;
    timer_config.TIM_CounterMode = 0;
    timer_config.TIM_Period = 0xfa;
    timer_config.TIM_ClockDivision = 0;
    timer_config.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM3_BASE, &timer_config);
    TIM_ITConfig(TIM3_BASE, 1, 1);
    TIM_Cmd(TIM3_BASE, 1);
}

/* Checks one calibration gain: 0x2D0..0x533 (0.70 to 1.30 in Q10) passes and returns 1; anything
   else is replaced by 0x400 (1.0) and returns 0. */
uint cal_gain_validate(ushort *gain) {
    uint unused_gain;

    if (!((*gain < 0x2d0) || (0x533 < *gain))) {
        return 1;
    } else {
        *gain = GAIN_UNITY;
        return 0;
    }
}

/* Runs cal_gain_validate over the 9 gains of block 2 and the four unnamed words at +0x24,
   +0x28, +0x2C and +0x30. Called once from cfg_load_all. */
void cal_gains_validate_all() {

    cal_gain_validate(&cal_gains.gain_pv1_v);
    cal_gain_validate(&cal_gains.gain_pv1_i);
    cal_gain_validate(&cal_gains.gain_pv2_v);
    cal_gain_validate(&cal_gains.gain_pv2_i);
    cal_gain_validate(&cal_gains.gain_bus_v);
    cal_gain_validate(&cal_gains.gain_grid_v);
    cal_gain_validate(&cal_gains.gain_hr4106);
    cal_gain_validate(&cal_gains.gain_power);
    cal_gain_validate(&cal_gains.gain_batt_v);
    cal_gain_validate(&cal_gains.gain_24);
    cal_gain_validate(&cal_gains.gain_28);
    cal_gain_validate(&cal_gains.gain_2C);
    cal_gain_validate(&cal_gains.gain_30);
    return;
}

/* Loads dci_trip_time and dci_trip_time_it, which the DSP gets on pages 2 and 3: the low byte of
   word 11 of the country's row in grid_limits_tbl[grid_table_set] and of word 9 of its row in
   grid_limits_tbl2. */
void grid_load_country_bytes() {

    dci_trip_time = (uchar)grid_limits_tbl[grid_table_set][grid_country][11];
    dci_trip_time_it = (uchar)grid_limits_tbl2[grid_country][9];
}

/* Copies the grid code's trip limits into the settings: HR71-78 and HR62/HR61 from
   grid_limits_tbl, HR63-70 from tbl2, HR79-82 from tbl3, HR83 from tbl4, and dci_limit and
   dci_limit_b. The frequency limits get HR28 enable_60hz_freq_mode x 1000 added, so a 60 Hz grid
   uses the 50 Hz rows shifted by 10.00 Hz (inference from the units, 0.01 Hz). */
void grid_load_country_limits() {
    cfg_settings.inverter_start_time = grid_limits_tbl[grid_table_set][grid_country][8];
    cfg_settings.inverter_restart_delay = grid_limits_tbl[grid_table_set][grid_country][9];
    cfg_settings.v_ac_low_in = grid_limits_tbl[grid_table_set][grid_country][0];
    cfg_settings.v_ac_high_in = grid_limits_tbl[grid_table_set][grid_country][1];
    cfg_settings.f_ac_low_in = grid_limits_tbl[grid_table_set][grid_country][2] +
                                cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.f_ac_high_in = grid_limits_tbl[grid_table_set][grid_country][3] +
                                 cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.v_ac_low_in_time = grid_limits_tbl[grid_table_set][grid_country][4];
    cfg_settings.v_ac_high_in_time = grid_limits_tbl[grid_table_set][grid_country][5];
    cfg_settings.f_ac_low_in_time = grid_limits_tbl[grid_table_set][grid_country][6];
    cfg_settings.f_ac_high_in_time = grid_limits_tbl[grid_table_set][grid_country][7];
    cfg_settings.v_ac_low_out = grid_limits_tbl2[grid_country][0];
    cfg_settings.v_ac_high_out = grid_limits_tbl2[grid_country][1];
    cfg_settings.f_ac_low_out =
        grid_limits_tbl2[grid_country][2] + cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.f_ac_high_out =
        grid_limits_tbl2[grid_country][3] + cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.v_ac_low_out_time = grid_limits_tbl2[grid_country][4];
    cfg_settings.v_ac_high_out_time = grid_limits_tbl2[grid_country][5];
    cfg_settings.f_ac_low_out_time = grid_limits_tbl2[grid_country][6];
    cfg_settings.f_ac_high_out_time = grid_limits_tbl2[grid_country][7];
    cfg_settings.v_ac_low_c = grid_limits_tbl3[grid_country][0];
    cfg_settings.v_ac_high_c = grid_limits_tbl3[grid_country][1];
    cfg_settings.f_ac_low_c =
        grid_limits_tbl3[grid_country][2] + cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.f_ac_high_c =
        grid_limits_tbl3[grid_country][3] + cfg_settings.enable_60hz_freq_mode * 1000;
    cfg_settings.v_10_min_protection = grid_limits_tbl4[grid_country];
    cfg_settings.dci_limit = grid_limits_tbl[grid_table_set][grid_country][10];
    cfg_settings.dci_limit_b = grid_limits_tbl2[grid_country][8];
}

/* Takes the grid code from HR2: grid_country is the high byte when it is below 16 and the low
   byte (the model) is at most 0x32. Otherwise grid_country becomes 0 and it returns 1. It also
   sets HR308 = 2500 and HR309 = 60 whatever the model byte is (the three branches are the same). */
int grid_country_from_setting() {
    uchar module_code = 0;

    grid_table_set = 0;
    module_code = (uchar)cfg_settings.inverter_module_l;
    if (module_code == MODULE_3K6) {
        cfg_settings.batt_charge_power_max = 0x9c4;
        cfg_settings.batt_charge_current_max = 0x3c;
    } else {
        if (module_code == MODULE_4K6) {
            cfg_settings.batt_charge_power_max = 0x9c4;
            cfg_settings.batt_charge_current_max = 0x3c;
        } else {
            cfg_settings.batt_charge_power_max = 0x9c4;
            cfg_settings.batt_charge_current_max = 0x3c;
        }
    }
    if (0x10 > (int)((uint)cfg_settings.inverter_module_l >> 8) &&
        (uchar)cfg_settings.inverter_module_l <= MODULE_5K0) {
        grid_country = (uint)cfg_settings.inverter_module_l >> 8;
        return 0;
    }
    grid_country = 0;
    return 1;
}

/* Defaults of the grid-code and power-quality settings, the same for every country: the
   over-frequency droop 24 and start 50.20 Hz, the power rates (active 100 %, reactive 0, PF 0), no
   reactive power mode, the reactive curves (HR130-145) and others. */
void cfg_defaults_grid() {

    cfg_settings.hr128 = 1;
    cfg_settings.ofr_droop = 0x18;
    cfg_settings.save_reactive_settings = 1;
    cfg_settings.active_power_rate = 100;
    cfg_settings.reactive_power_rate = 0;
    cfg_settings.power_factor = 0;
    cfg_settings.f09 = 0;
    cfg_settings.inverter_state = 1;
    cfg_settings.pf_curve_p1 = 0xff;
    cfg_settings.pf_curve_pf1 = 20000;
    cfg_settings.pf_curve_p2 = 0xff;
    cfg_settings.pf_curve_pf2 = 20000;
    cfg_settings.pf_curve_p3 = 0xff;
    cfg_settings.pf_curve_pf3 = 20000;
    cfg_settings.pf_curve_p4 = 0xff;
    cfg_settings.pf_curve_pf4 = 20000;
    cfg_settings.reactive_power_mode = QM_OFF;
    cfg_settings.pfp_lock_out_v = 0x8fc;
    cfg_settings.pfp_lock_in_v = 0x96f;
    cfg_settings.qu_lock_in_p = 0x14;
    cfg_settings.qu_lock_out_p = 5;
    cfg_settings.qu_v_high1 = 0x9b4;
    cfg_settings.qu_v_high2 = 0x9e2;
    cfg_settings.qu_v_low1 = 0x844;
    cfg_settings.qu_v_low2 = 0x816;
    cfg_settings.freq_response_mode = 1;
    cfg_settings.freq_stage_sel = FREQ_STAGES_OUTER;
    cfg_settings.ofr_start_freq = 0x139c;
    cfg_settings.f74 = 200;
    return;
}

typedef __packed struct {
    volatile ushort f : 16;
} import_eps_word_t;

/* Writes the factory defaults of block 1 (cfg_settings) into RAM when the argument is 1; any other
   value does nothing. It starts from the grid code (HR2):
   grid_country_from_setting, grid_load_country_limits and cfg_defaults_grid, then the battery
   and schedule defaults:

     HR54 battery type 1 (lithium)   HR55 capacity 100 Ah    HR27 battery power mode 1
     HR26 6000 W                     HR97 43.20 V            HR98 58.50 V
     HR110 4 %   HR111/112 50 %      HR114 4 %               HR108 6, HR109 1, HR176 0
     HR58 auto judge 1               HR47 meter type 1       HR42 CT reverse mode 2 (auto)
     slots and their enables 0       HR310 100 %             HR116 4 %
     HR302/306: 100/100 for grid code 4, else 5000/6000

   It does not mark anything dirty; the callers do. */
void cfg_load_defaults(int block) {
    int unused_value;

    if (block == 1) {
        grid_country_from_setting();
        grid_load_country_limits();
        cfg_defaults_grid();
        cfg_settings.v_pv_input_start = 0x5dc;
        cfg_settings.hr31 = 0x14;
        cfg_settings.f06 = 1;
        cfg_settings.ram_only_writes = 0;
        cfg_settings.hr167 = 1;
        cfg_settings.battery_type = BATT_BMS;
        cfg_settings.battery_capacity = 0x64;
        cfg_settings.battery_power_mode = 1;
        cfg_settings.meter_type = 1;
        cfg_settings.grid_port_max_power = 0x1770;
        cfg_settings.battery_low_voltage_limit = 0x10e0;
        cfg_settings.battery_high_voltage_limit = 0x16da;
        cfg_settings.enable_60hz_freq_mode = 0;
        cfg_settings.enable_drm_rj45 = 1;
        cfg_settings.enable_ammeter = 0;
        cfg_settings.enable_reverse_ct_clamp = 2;
        cfg_settings.battery_soc_reserve = 4;
        cfg_settings.night_charge_minutes = 6;
        cfg_settings.bms_full_poll = 1;
        cfg_settings.battery_charge_limit = 0x32;
        cfg_settings.battery_discharge_limit = 0x32;
        cfg_settings.battery_discharge_min_power_reserve = 4;
        cfg_settings.grid_func_bits = 0;
        cfg_settings.fault_led_enable = 0;
        cfg_settings.island_detect_enable = 1;
        cfg_settings.enable_discharge = 0;
        cfg_settings.discharge_slot_1_start = 0;
        cfg_settings.discharge_slot_1_end = 0;
        cfg_settings.discharge_slot_2_start = 0;
        cfg_settings.discharge_slot_2_end = 0;
        cfg_settings.enable_charge = 0;
        cfg_settings.charge_slot_1_start = 0;
        cfg_settings.charge_slot_1_end = 0;
        cfg_settings.soc_force_adjust = CALIB_OFF;
        cfg_settings.hr177 = 0;
        cfg_settings.reverse_115_meter_dir = 0;
        cfg_settings.reverse_418_meter_dir = 0;
        cfg_settings.meter_dir_judged = 0;
        cfg_settings.enable_auto_judge_battery_type = 1;
        cfg_settings.enable_charge_target = 0;
        cfg_settings.charge_target_soc = 4;
        cfg_settings.fA7 = 0;
        cfg_settings.line_res_check_enable = 0;
        cfg_settings.ofr_delay = 0xa;
        cfg_settings.q_pt1_tau = 0x96;
        cfg_settings.ofr_recover_delay = 0x3a98;
        cfg_settings.export_limit_on = 0;
        cfg_settings.pv_mode_cfg = 0;
        cfg_settings.grid_v_nominal = 0x8fc;
        cfg_settings.charge_target_soc_now = 0x64;
        cfg_settings.hr311 = 0;
        cfg_settings.hr312 = 0x3a98;
        cfg_settings.force_charge_pct = 0x64;
        cfg_settings.force_discharge_pct = 0x64;
        cfg_settings.fast_trip_v_low = 0x47e;
        cfg_settings.fast_trip_v_high = 0xac8;
        ((import_eps_word_t *)&cfg_settings.import_eps_flags)->f = 0xffbf;
        cfg_settings.sched_window = 0;
        cfg_settings.grid_import_limit_amps = 0x64;
        if (grid_country == GRID_CODE_ITALY) {
            cfg_settings.power_ramp_rate_reconnect = 0x64;
            cfg_settings.power_ramp_rate = 0x64;
        } else {
            cfg_settings.power_ramp_rate_reconnect = 0x1388;
            cfg_settings.power_ramp_rate = 0x1770;
        }
    }
}

/* Boot-time load of every EEPROM block (eeprom_load, five tries each), with defaults where a
   block fails, and the dirty bit set so the defaults get written back:

     block 1 settings: on failure zero it, serial "XXXXXXXXXX", defaults; then try the 32-byte
             header copy (module HR1/HR2, Modbus address), else model 3/0x32, address 0x11
     block 2 gains and fault log: gains to 0x400/0 and the log cleared as needed
     block 3 event log, block 4 energy counters (zeroed)

   eeprom_load_failed is set when anything was dirty after this, eeprom_load_ok otherwise;
   task_monitor uses them to retry the reads before writing defaults over the chip.

   Then the fix-ups, every boot:
   - a bad grid code or byte +0x06 != 1 reloads the country limits;
   - the gains are range checked (cal_gains_validate_all);
   - HR53 inverter_state is forced to 1: f09 is cleared just before it is tested, so the "0"
     branch is dead;
   - version byte +0xA6 (settings_layout_version): below 0x13 sets HR47 = 1, HR109 = 1; at or
     below 0x14 sets HR97 = 43.20 V, HR98 = 58.50 V and marks block 1 dirty. Nothing in the image
     ever sets settings_layout_version above 0x14, so this runs on every boot and HR97/HR98
     written over Modbus last only until the next restart (a316/docs/findings.md);
   - HR101 outside 40..200 becomes 100 with bit 6 of HR102 cleared. */
void cfg_load_all() {
    int i;
    int load_result;
    int block_len;
    uchar *block_data;

    load_result = 0;
    i = 0;
    eeprom_wp_set(0);
    cfg_load_defaults(1);
    load_result = eeprom_load(1, 5);
    if (load_result == 0) {
        block_len = 0xc9;
        block_data = (uchar *)&cfg_settings;
        for (i = 0; i < block_len;) {
            block_data[i] = 0;
            i = (uchar)(i + 1);
        }
        cfg_settings.user_code = 0;
        for (i = 0; i < 0xa; i = (uchar)(i + 1)) {
            cfg_settings.inverter_serial[0][i] = 0x58;
        }
        cfg_load_defaults(1);
        i = eeprom_load(5, 5);
        if (i == 0) {
            cfg_settings.inverter_module_h = 3;
            cfg_settings.inverter_module_l = 0x32;
            cfg_settings.modbus_address = 0x11;
        }
        grid_country_from_setting();
        grid_load_country_limits();
    }
    load_result = eeprom_load(2, 5);
    if (load_result == 2) {
        calib_table_defaults();
        eeprom_dirty = eeprom_dirty | EE_GAINS;
    } else {
        if (load_result == 1) {
            block_len = 0x2d;
            block_data = &fault_log[0];
            for (i = 0; i < block_len; i = (uchar)(i + 1)) {
                block_data[i] = 0;
            }
            eeprom_dirty = eeprom_dirty | EE_GAINS;
        } else {
            if (load_result == 0) {
                calib_table_defaults();
                block_len = 0x2d;
                block_data = &fault_log[0];
                for (i = 0; i < block_len; i = (uchar)(i + 1)) {
                    block_data[i] = 0;
                }
                eeprom_dirty = eeprom_dirty | EE_GAINS;
            }
        }
    }
    load_result = eeprom_load(3, 5);
    if (load_result == 0) {
        eeprom_dirty = eeprom_dirty | EE_EVENTS;
    }
    load_result = eeprom_load(4, 5);
    if (load_result == 0) {
        block_len = 0x7d;
        block_data = (uchar *)&energy_totals;
        for (i = 0; i < block_len; i = (uchar)(i + 1)) {
            block_data[i] = 0;
        }
        eeprom_dirty = eeprom_dirty | EE_ENERGY;
    }
    if (eeprom_dirty > 0) {
        eeprom_load_failed = 1;
    } else {
        eeprom_load_ok = EE_LOADED;
    }
    if (grid_country_from_setting() != 0) {
        grid_load_country_limits();
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
    }
    if (cfg_settings.f06 != 1) {
        grid_load_country_limits();
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
    }
    grid_load_country_bytes();
    cal_gains_validate_all();
    hr31_value = cfg_settings.hr31 >> 4;
    hr32_value = cfg_settings.hr31 & 0xf;
    cfg_settings.f09 = 0;
    if (cfg_settings.f09 == 1) {
        cfg_settings.inverter_state = 0;
    } else {
        cfg_settings.inverter_state = 1;
    }
    hr31_value = cfg_settings.hr31 >> 4;
    hr32_value = cfg_settings.hr31 & 0xf;
    if (cfg_settings.settings_layout_version < 0x13) { /* settings layout version (inference) */
        cfg_settings.settings_layout_version = 0x14;
        cfg_settings.meter_type = 1;
        cfg_settings.bms_full_poll = 1;
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
    }
    if (cfg_settings.settings_layout_version <= 0x14) {
        cfg_settings.settings_layout_version = 0x14;
        cfg_settings.battery_low_voltage_limit = 0x10e0;
        cfg_settings.battery_high_voltage_limit = 0x16da;
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
    }
    if (cfg_settings.grid_import_limit_amps < 0x28 || cfg_settings.grid_import_limit_amps > 0xc8) {
        cfg_settings.grid_import_limit_amps = 0x64;
        cfg_settings.import_eps_flags = cfg_settings.import_eps_flags & ~IMPORT_LIMIT_ON;
        eeprom_dirty = eeprom_dirty | EE_SETTINGS;
    }
}

/* PA4, the meter indicator (led_meter_set), as a push-pull output. */
void led_meter_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x10;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOA_BASE, &gpio_config);
    return;
}

/* Drives PB5. It follows output_enabled (inv_output_enable_ctrl, TIM3_IRQHandler); what it is wired
   to is not in the code. */
void output_drive_pin_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x20);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x20);
    }
    return;
}

/* PB5 as a push-pull output, low. */
void output_drive_gpio_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x20;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOB_BASE, &gpio_config);
    output_drive_pin_set(0);
    return;
}

/* PB6, PB7, PB8 (I2C SCL, SDA, EEPROM write protect) as push-pull outputs. */
void i2c_gpio_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x1c0;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOB_BASE, &gpio_config);
    return;
}

/* PD2 as a floating input (sampled by ADC1_2_IRQHandler). */
void gpio_pd2_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x20, 1);
    gpio_config.GPIO_Pin = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x4;
    GPIO_Init((uint *)GPIOD_BASE, &gpio_config);
    return;
}

/* PB9, the fault LED, as a push-pull output. */
void led_fault_gpio_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x200;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOB_BASE, &gpio_config);
    return;
}

/* Sets status LED 1 (PB1) or 2 (PB0) on (1) or off (0); other numbers and values do nothing. */
void led_set(int led, int level) {

    if (led == 1) {
        if (level == 1) {
            GPIO_SetBits(GPIOB_BASE, 2);
        } else if (level == 0) {
            GPIO_ResetBits(GPIOB_BASE, 2);
        }
    } else if (led == 2) {
        if (level == 1) {
            GPIO_SetBits(GPIOB_BASE, 1);
        } else if (level == 0) {
            GPIO_ResetBits(GPIOB_BASE, 1);
        }
    }
    return;
}

/* PB0 and PB1, the status LEDs, as push-pull outputs. */
void led_gpio_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x3;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOB_BASE, &gpio_config);
    return;
}

/* The panel indicator pins PB12-PB15, PC6 and PC7 as push-pull outputs. */
void panel_gpio_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0xf000;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOB_BASE, &gpio_config);
    gpio_config.GPIO_Pin = 0xc0;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOC_BASE, &gpio_config);
    return;
}

/* Board bring-up, in order: panel, LED, fault LED, PD2, I2C, output drive and meter LED pins, then
   cfg_load_all (settings from the EEPROM), TIM3, ADC with DMA, PC9, the UARTs and the run-time
   variables. */
void board_init() {

    panel_gpio_init();
    led_gpio_init();
    led_set(1, 0);
    led_set(2, 0);
    led_fault_gpio_init();
    gpio_pd2_init();
    i2c_gpio_init();
    output_drive_gpio_init();
    led_meter_init();
    cfg_load_all();
    tim3_init();
    adc_dma_init();
    gpio_pc9_init();
    uart_init_all();
    sys_runtime_vars_init();
    return;
}

/* Dead. 0-9 to "0"-"9", 10-15 to "A"-"F". */
uchar hex_nibble_to_ascii(int nibble) {

    if (nibble < 0xa) {
        return (uchar)(nibble + 0x30);
    }
    return (uchar)(nibble + 0x37);
}

/* The range check the Modbus handlers call for grid voltage (kind 0) and frequency (kind 1) limits
   (HR63-66, 71-74, 79-82): it accepts everything. Whether a real check was removed or never written
   is not known. */
uint cfg_limit_check(uint country, int kind, int value) { return 1; }

/* Drives PB2, the RS485 driver enable, and clears the release counter; SysTick_Handler
   releases it two ticks after the last byte has gone (uart_tx_isr_usart3 starts the count). */
void rs485_modbus_de_set(int level) {

    rs485_modbus_de_hold = 0;
    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 4);
    } else {
        GPIO_SetBits(GPIOB_BASE, 4);
    }
    return;
}

/* Drives PB9, the fault LED. */
void led_fault_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x200);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x200);
    }
    return;
}

/* Drives PA4, the meter indicator: meter_rx_frame toggles it with the replies it accepts. */
void led_meter_set(int level) {

    if (level == 1) {
        GPIO_SetBits(GPIOA_BASE, 0x10);
    } else if (level == 0) {
        GPIO_ResetBits(GPIOA_BASE, 0x10);
    }
    return;
}

/* Dead. TIM4 update interrupt at 72 MHz / 10 / 37; nothing calls it, and TIM4_IRQHandler only
   clears the flag. */
void tim4_init() {
    TIM_TimeBaseInitTypeDef timer_config;

    RCC_APB1PeriphClockCmd(4, 1);
    timer_config.TIM_Prescaler = 9;
    timer_config.TIM_CounterMode = 0;
    timer_config.TIM_Period = 0x24;
    timer_config.TIM_ClockDivision = 0;
    timer_config.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit(TIM4_BASE, &timer_config);
    TIM_ITConfig(TIM4_BASE, 1, 1);
    TIM_Cmd(TIM4_BASE, 1);
}

/* Moves the vector table to 0x08014000 (the application starts there; a bootloader sits below,
   inference), selects priority group 0 (no preemption between these IRQs, 4 bits of
   sub-priority) and enables, in sub-priority order: TIM3 (0), ADC1_2 (1), USART1 (5), USART3
   (6), UART4 (7). Then turns interrupts on. The USB code later changes the priority
   grouping again (usb_bsp.c, finally group 1); these five keep priority bytes below 0x80, so they
   still all have preemption level 0. */
void nvic_init() {
    NVIC_InitTypeDef irq_config;

    NVIC_SetVectorTable(0x8000000, 0x14000);
    NVIC_PriorityGroupConfig(0x700);
    irq_config.NVIC_IRQChannel = 0x1d;
    irq_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    irq_config.NVIC_IRQChannelSubPriority = 0x0;
    irq_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&irq_config);
    irq_config.NVIC_IRQChannel = 0x12;
    irq_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    irq_config.NVIC_IRQChannelSubPriority = 0x1;
    irq_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&irq_config);
    irq_config.NVIC_IRQChannel = 0x25;
    irq_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    irq_config.NVIC_IRQChannelSubPriority = 0x5;
    irq_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&irq_config);
    irq_config.NVIC_IRQChannel = 0x27;
    irq_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    irq_config.NVIC_IRQChannelSubPriority = 0x6;
    irq_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&irq_config);
    irq_config.NVIC_IRQChannel = 0x34;
    irq_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    irq_config.NVIC_IRQChannelSubPriority = 0x7;
    irq_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&irq_config);
    sys_irq_enable();
    return;
}

/* Dead. Returns at once. */
void stub_noop_1() { return; }

/* Dead. Returns at once. */
void stub_noop_2() { return; }

/* Dead. Returns at once. */
void stub_noop_3() { return; }

/* Dead. Returns at once. */
void stub_noop_4() { return; }

/* Dead. PE2 as a push-pull output. */
void gpio_pe2_init() {
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x40, 1);
    gpio_config.GPIO_Pin = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((uint *)GPIOE_BASE, &gpio_config);
    return;
}

/* Dead. Drives PE2. */
void gpio_pe2_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOE_BASE, 4);
    } else {
        GPIO_SetBits(GPIOE_BASE, 4);
    }
    return;
}

/* Drives PC7 (on when the charge status is not 1-4 and not 7). */
void panel_led_pc7_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOC_BASE, 0x80);
    } else {
        GPIO_SetBits(GPIOC_BASE, 0x80);
    }
    return;
}

/* Drives PC6 (on while the charge status is 1-4). */
void panel_led_pc6_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOC_BASE, 0x40);
    } else {
        GPIO_SetBits(GPIOC_BASE, 0x40);
    }
    return;
}

/* Drives PB13 (PV present). */
void panel_led_pv_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x2000);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x2000);
    }
    return;
}

/* Drives PB12 (load present). */
void panel_led_load_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x1000);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x1000);
    }
    return;
}

/* Drives PB15: status_outputs_update lights it while ct_power is below 0, power taken from the
   grid. */
void panel_led_import_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x8000);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x8000);
    }
    return;
}

/* Drives PB14: lit while ct_power is 0 or more, power given to the grid. */
void panel_led_export_set(int level) {

    if (level == 0) {
        GPIO_ResetBits(GPIOB_BASE, 0x4000);
    } else {
        GPIO_SetBits(GPIOB_BASE, 0x4000);
    }
    return;
}
