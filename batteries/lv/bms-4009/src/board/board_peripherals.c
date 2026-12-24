/* Board GPIO, UART, ADC/DMA, timers, SPI and interrupt initialization.
   I recovered this complete unsplit unit using the A316 board source as a crib. */
/* at: board_initialize_pb6_pb7_pc3 0x08025F68, board_initialize_uarts 0x08025FB0, board_set_pb2 0x080261A6, board_set_pa8 0x080261C2, board_initialize_pc12 0x080261DE, board_set_pc12 0x08026210, board_read_tim3_counter 0x08026226, board_initialize_pd2_interrupt 0x0802622C, board_set_tim3_compare2 0x08026290, board_initialize_watchdog_pin 0x08026298, board_toggle_watchdog 0x080262C8, board_initialize_control_outputs 0x080262E6, board_set_control_output 0x0802630C, board_initialize_pc13_output 0x08026342, board_set_pc13_output 0x08026398, board_set_pc9 0x080263AE, board_initialize_pc9 0x080263C4, board_initialize_auxiliary_outputs 0x080263F2, board_initialize_pull_up_inputs 0x08026454, board_initialize_pa0_input 0x08026486, board_set_pc13 0x080264A4, board_initialize_pc13 0x080264BA, board_initialize_debug_pins 0x080264E8, board_enter_standby 0x080264FE, board_initialize_rtc_alarm_interrupt 0x08026550, board_initialize_pa0_interrupt 0x08026596, board_initialize_pa1_input 0x080265F8, board_initialize_pb4_interrupt 0x08026616, board_initialize_adc_dma 0x08026678, board_initialize_afe_chip_select 0x080267FC, board_set_afe_chip_select 0x0802682A, board_initialize_spi1 0x08026840, board_set_pb14 0x080268D2, board_set_pb15 0x080268E8, board_initialize_pb14_pb15 0x080268FE, board_initialize_serial_lines 0x08026926, board_initialize_tim3_pwm 0x0802697C, board_initialize_tim4 0x08026A12, board_initialize_tim5 0x08026A56, board_initialize_interrupts 0x08026A98, board_initialize_usb_line_settings 0x08026B66, board_initialize_peripherals 0x08026B7A, RCC_APB2PeriphClockCmd 0x08031936, GPIO_Init 0x080313F2, GPIO_SetBits 0x080314D0, USART_Init 0x08032AD4, USART_ITConfig 0x08032BE2, USART_Cmd 0x08032BCA, USART_ClearITPendingBit 0x08032DBC, serial_rx_initialize 0x08014C24, RCC_APB1PeriphClockCmd 0x0803194C, usart3_tx_done 0x20000051, GPIO_ResetBits 0x080314D4, usart1_tx_done 0x20000052, GPIO_PinRemapConfig 0x08031514, shutdown_request_flags 0x200000A7, os_task_dly_idx 0x200006FE, RTC_GetCounter 0x08031A36, RTC_SetAlarm 0x08031A7E, RTC_WaitForLastTask 0x08031AAC, RTC_ITConfig 0x08031A04, RCC_APB2PeriphResetCmd 0x08031978, os_task_delay 0x080331CE, PWR_WakeUpPinCmd 0x080315EA, PWR_EnterSTANDBYMode 0x0803161C, NVIC_PriorityGroupConfig 0x0802FF10, NVIC_Init 0x0802FF1A, EXTI_ClearITPendingBit 0x08030E6A, EXTI_Init 0x08030DAC, GPIO_EXTILineConfig 0x0803156A, RCC_ADCCLKConfig 0x08031804, RCC_AHBPeriphClockCmd 0x08031920, DMA_DeInit 0x08030BA8, DMA_Init 0x08030C96, DMA_Cmd 0x08030CEA, ADC_Init 0x08030020, ADC_RegularChannelConfig 0x08030134, ADC_TempSensorVrefintCmd 0x080302E4, ADC_DMACmd 0x08030088, ADC_ITConfig 0x080300A0, ADC_Cmd 0x08030070, ADC_ResetCalibration 0x080300B6, ADC_GetResetCalibrationStatus 0x080300C0, ADC_StartCalibration 0x080300CE, ADC_GetCalibrationStatus 0x080300D8, SPI_Init 0x08031B70, SPI_Cmd 0x08031CBC, SPI_I2S_ClearFlag 0x08031DC2, TIM_TimeBaseInit 0x08031FE8, TIM_ITConfig 0x080325BE, TIM_Cmd 0x0803258A, NVIC_SetVectorTable 0x0802FF7A, sys_irq_enable 0x08014240, usb_line_config 0x2000078C, adc_dma_buf 0x20003E4A, watchdog_state 0x200005DA, pack_address 0x20000191, all_peers_ready 0x200000B8, TIM_GetCounter 0x08032A08, TIM_SetCompare2 0x080329D8, TIM_OC2Init 0x080320CC, TIM_OC2PreloadConfig 0x0803279C, can1_initialize 0x0802AEA4, can2_initialize 0x0802AF96, runtime_read_pack_address 0x08015822 */
/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast */
/* I keep board GPIO, USART/UART, ADC/DMA, SPI and timer setup together.
   The pin wrappers and board_initialize_peripherals share this matched unit;
   RAM objects are caller bindings owned elsewhere. Measurement and serial tasks use them.
   name: I use a descriptive filename; I have no original vendor filename evidence. */
#include "bms_hardware_types.h"
ushort TIM_GetCounter(void *);
void TIM_SetCompare2(void *, ushort);
void TIM_OC2Init(void *, TIM_OCInitTypeDef *);
void TIM_OC2PreloadConfig(void *, ushort);
void can1_initialize(int, int, int, int);
void can2_initialize(int, int, int, int);
void runtime_read_pack_address(void);
extern uchar pack_address, all_peers_ready;
/* The external watchdog kick level. */
uchar watchdog_state = 0;

/* 4009: PB6 and PB7 open drain and PC3 driven high. */
void board_initialize_pb6_pb7_pc3(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x18, 1);
    gpio_config.GPIO_Pin = 0xc0;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x14;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    gpio_config.GPIO_Pin = 0x8;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    GPIO_SetBits((void *)0x40011000, 8);
    return;
}

/* Configures USART1, UART4 and UART5 at 9600 baud. */
void board_initialize_uarts(void)

{
    GPIO_InitTypeDef gpio_config;
    USART_InitTypeDef usart_config;

    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x100;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40010800, &gpio_config);
    RCC_APB2PeriphClockCmd(0x4000, 1);
    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x200;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010800, &gpio_config);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010800, &gpio_config);
    usart_config.USART_BaudRate = 0x2580;
    usart_config.USART_WordLength = 0x0;
    usart_config.USART_StopBits = 0x0;
    usart_config.USART_Parity = 0x0;
    usart_config.USART_HardwareFlowControl = 0x0;
    usart_config.USART_Mode = 0xc;
    USART_Init(&(*(uint *)0x40013800), &usart_config);
    USART_ITConfig((void *)0x40013800, 0x525, 1);
    USART_ITConfig((void *)0x40013800, 0x626, 1);
    USART_Cmd((void *)0x40013800, 1);
    USART_ClearITPendingBit(&(*(uint *)0x40013800), 0x626);
    serial_rx_initialize(0, 0x96);
    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    RCC_APB1PeriphClockCmd(0x40000, 1);
    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    gpio_config.GPIO_Pin = 0x800;
    gpio_config.GPIO_Mode = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    usart_config.USART_BaudRate = 0x2580;
    usart_config.USART_WordLength = 0x0;
    usart_config.USART_StopBits = 0x0;
    usart_config.USART_Parity = 0x0;
    usart_config.USART_HardwareFlowControl = 0x0;
    usart_config.USART_Mode = 0xc;
    USART_Init(&(*(uint *)0x40004800), &usart_config);
    USART_ITConfig((void *)0x40004800, 0x525, 1);
    USART_Cmd((void *)0x40004800, 1);
    serial_rx_initialize(2, 0x96);
    RCC_APB1PeriphClockCmd(0x80000, 1);
    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x400;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40011000, &gpio_config);
    gpio_config.GPIO_Pin = 0x800;
    gpio_config.GPIO_Mode = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40011000, &gpio_config);
    usart_config.USART_BaudRate = 0x2580;
    usart_config.USART_WordLength = 0x0;
    usart_config.USART_StopBits = 0x0;
    usart_config.USART_Parity = 0x0;
    usart_config.USART_HardwareFlowControl = 0x0;
    usart_config.USART_Mode = 0xc;
    USART_Init(&(*(uint *)0x40004C00), &usart_config);
    USART_ITConfig((void *)0x40004c00, 0x525, 1);
    USART_Cmd((void *)0x40004c00, 1);
    serial_rx_initialize(3, 0x96);
    return;
}

/* Writes PB2 and clears its software state byte. */
void board_set_pb2(int level)

{
    usart3_tx_done = 0;
    if (level != 0) {
        GPIO_SetBits((void *)0x40010c00, 4);
        return;
    }
    GPIO_ResetBits((void *)0x40010c00, 4);
    return;
}

/* Writes PA8 and clears its software state byte. */
void board_set_pa8(int level)

{
    usart1_tx_done = 0;
    if (level != 0) {
        GPIO_SetBits((void *)0x40010800, 0x100);
        return;
    }
    GPIO_ResetBits((void *)0x40010800, 0x100);
    return;
}

/* 4009: PC12 output driven high. */
void board_initialize_pc12(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x1000;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    GPIO_SetBits((void *)0x40011000, 0x1000);
    return;
}

/* Writes PC12 according to nonzero input. */
void board_set_pc12(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40011000, 0x1000);
        return;
    }
    GPIO_ResetBits((void *)0x40011000, 0x1000);
    return;
}

/* Reads the TIM3 counter. */
ushort board_read_tim3_counter(void) { return TIM_GetCounter((void *)0x40000400); }

/* Routes PD2 to EXTI2 and enables IRQ8. */
void board_initialize_pd2_interrupt(void) {
    GPIO_InitTypeDef gpio_config;
    NVIC_InitTypeDef interrupt_config;
    EXTI_InitTypeDef exti_config;
    RCC_APB2PeriphClockCmd(0x20, 1);
    gpio_config.GPIO_Pin = 4;
    gpio_config.GPIO_Mode = 40;
    GPIO_Init((uint *)0x40011400, &gpio_config);
    GPIO_EXTILineConfig(3, 2);
    exti_config.EXTI_Line = 4;
    exti_config.EXTI_Mode = 0;
    exti_config.EXTI_Trigger = 12;
    exti_config.EXTI_LineCmd = 1;
    EXTI_Init(&exti_config);
    NVIC_PriorityGroupConfig(1536);
    interrupt_config.NVIC_IRQChannel = 8;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 2;
    interrupt_config.NVIC_IRQChannelSubPriority = 2;
    interrupt_config.NVIC_IRQChannelCmd = 1;
    NVIC_Init(&interrupt_config);
}

/* Sets the TIM3 channel 2 compare value. */
void board_set_tim3_compare2(ushort value) { TIM_SetCompare2((void *)0x40000400, value); }

/* Configures the external watchdog kick pin, PD2, low. */
void board_initialize_watchdog_pin(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x20, 1);
    gpio_config.GPIO_Pin = 0x4;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011400, &gpio_config);
    GPIO_ResetBits((void *)0x40011400, 4);
    return;
}

/* Toggles the external watchdog kick pin. */
void board_toggle_watchdog(void)

{
    if (watchdog_state != 0) {
        watchdog_state = 0;
        GPIO_SetBits((void *)0x40011400, 4);
        return;
    }
    watchdog_state = 1;
    GPIO_ResetBits((void *)0x40011400, 4);
    return;
}

/* Configures PC6 and PC7 outputs. */
void board_initialize_control_outputs(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0xc0;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    return;
}

/* Selects PC6 or PC7 for channel 1 or 2. */
void board_set_control_output(int channel, int level)

{
    if (channel == 1) {
        if (level == 1) {
            GPIO_SetBits((void *)0x40011000, 0x40);
            return;
        }
        if (level == 0) {
            GPIO_ResetBits((void *)0x40011000, 0x40);
            return;
        }
    } else if (channel == 2) {
        if (level == 1) {
            GPIO_SetBits((void *)0x40011000, 0x80);
            return;
        }
        if (level == 0) {
            GPIO_ResetBits((void *)0x40011000, 0x80);
            return;
        }
    }
    return;
}

/* 4009: PC13 output at full speed. */
void board_initialize_pc13_output(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x2000;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    return;
}

/* Writes PC13 according to nonzero input. */
void board_set_pc13_output(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40011000, 0x2000);
        return;
    }
    GPIO_ResetBits((void *)0x40011000, 0x2000);
    return;
}

/* Writes PC9 according to nonzero input. */
void board_set_pc9(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40011000, 0x200);
        return;
    }
    GPIO_ResetBits((void *)0x40011000, 0x200);
    return;
}

/* Configures PC9 output and drives it high. */
void board_initialize_pc9(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x200;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    board_set_pc9(1);
    return;
}

/* Configures PB3, PC8 and PA15 outputs. */
void board_initialize_auxiliary_outputs(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0x8;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x100;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x8000;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40010800, &gpio_config);
    return;
}

/* Configures PB0, PB1, PC4 and PC5 as pull-up inputs. */
void board_initialize_pull_up_inputs(void)

{
    GPIO_InitTypeDef gpio_config;

    gpio_config.GPIO_Pin = 0x3;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x48;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    gpio_config.GPIO_Pin = 0x30;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x48;
    GPIO_Init((void *)0x40011000, &gpio_config);
    return;
}

/* Configures PA0 as a pull-down input. */
void board_initialize_pa0_input(void)

{
    GPIO_InitTypeDef gpio_config;

    gpio_config.GPIO_Pin = 0x1;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x28;
    GPIO_Init((void *)0x40010800, &gpio_config);
    return;
}

/* Writes PC13 according to nonzero input. */
void board_set_pc13(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40011000, 0x2000);
        return;
    }
    GPIO_ResetBits((void *)0x40011000, 0x2000);
    return;
}

/* Configures PC13 output and drives it low. */
void board_initialize_pc13(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x2000;
    gpio_config.GPIO_Speed = 0x2;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40011000, &gpio_config);
    board_set_pc13(0);
    return;
}

/* Enables AFIO GPIO clocks and applies SWJ remap. */
void board_initialize_debug_pins(void)

{
    RCC_APB2PeriphClockCmd(0xd, 1);
    GPIO_PinRemapConfig(0x300200, 1);
    return;
}

/* Optionally schedules RTC alarm then enters standby. */
void board_enter_standby(void)

{
    int rtc_counter;

    if ((int)((uint)shutdown_request_flags << 0x1d) < 0) {
        rtc_counter = RTC_GetCounter();
        RTC_SetAlarm(rtc_counter + 10);
        RTC_WaitForLastTask();
        RTC_ITConfig(2, 1);
        RTC_WaitForLastTask();
    }
    RCC_APB2PeriphResetCmd(0x1fc, 0);
    os_task_delay((uint)(byte)os_task_dly_idx, 0x5dc, 10);
    RCC_APB1PeriphClockCmd(0x10000000, 1);
    PWR_WakeUpPinCmd(1);
    PWR_EnterSTANDBYMode();
    return;
}

/* Configures EXTI17 and RTC alarm IRQ41. */
void board_initialize_rtc_alarm_interrupt(void) {
    NVIC_InitTypeDef interrupt_config;
    EXTI_InitTypeDef exti_config;
    NVIC_PriorityGroupConfig(0x600);
    interrupt_config.NVIC_IRQChannel = 0x29;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 1;
    interrupt_config.NVIC_IRQChannelSubPriority = 0;
    interrupt_config.NVIC_IRQChannelCmd = 1;
    NVIC_Init(&interrupt_config);
    EXTI_ClearITPendingBit(0x20000);
    exti_config.EXTI_Line = 0x20000;
    exti_config.EXTI_LineCmd = 1;
    exti_config.EXTI_Mode = 0;
    exti_config.EXTI_Trigger = 8;
    EXTI_Init(&exti_config);
}
/* Routes PA0 to EXTI0 and enables IRQ6. */
void board_initialize_pa0_interrupt(void) {
    GPIO_InitTypeDef gpio_config;
    NVIC_InitTypeDef interrupt_config;
    EXTI_InitTypeDef exti_config;
    RCC_APB2PeriphClockCmd(5, 1);
    gpio_config.GPIO_Pin = 1;
    gpio_config.GPIO_Mode = 40;
    GPIO_Init((uint *)1073809408, &gpio_config);
    GPIO_EXTILineConfig(0, 0);
    exti_config.EXTI_Line = 1;
    exti_config.EXTI_Mode = 0;
    exti_config.EXTI_Trigger = 8;
    exti_config.EXTI_LineCmd = 1;
    EXTI_Init(&exti_config);
    NVIC_PriorityGroupConfig(1536);
    interrupt_config.NVIC_IRQChannel = 6;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 2;
    interrupt_config.NVIC_IRQChannelSubPriority = 2;
    interrupt_config.NVIC_IRQChannelCmd = 1;
    NVIC_Init(&interrupt_config);
}
/* 4009: PA1 as a pull-down input. */
void board_initialize_pa1_input(void)

{
    GPIO_InitTypeDef gpio_config;

    gpio_config.GPIO_Pin = 0x2;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x28;
    GPIO_Init((void *)0x40010800, &gpio_config);
    return;
}
/* Routes PB4 to EXTI4 and enables IRQ10. */
void board_initialize_pb4_interrupt(void) {
    GPIO_InitTypeDef gpio_config;
    NVIC_InitTypeDef interrupt_config;
    EXTI_InitTypeDef exti_config;
    RCC_APB2PeriphClockCmd(9, 1);
    gpio_config.GPIO_Pin = 16;
    gpio_config.GPIO_Mode = 72;
    GPIO_Init((uint *)1073810432, &gpio_config);
    GPIO_EXTILineConfig(1, 4);
    exti_config.EXTI_Line = 16;
    exti_config.EXTI_Mode = 0;
    exti_config.EXTI_Trigger = 12;
    exti_config.EXTI_LineCmd = 1;
    EXTI_Init(&exti_config);
    NVIC_PriorityGroupConfig(1536);
    interrupt_config.NVIC_IRQChannel = 10;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0;
    interrupt_config.NVIC_IRQChannelCmd = 1;
    NVIC_Init(&interrupt_config);
}

/* Configures six ADC1 channels and DMA1 channel1 then calibrates.
   match: I keep ADC, GPIO and DMA local declarations and assignments in their matched order. */
void board_initialize_adc_dma(void)

{
    bool calibration_busy;
    ADC_InitTypeDef adc_config;
    GPIO_InitTypeDef gpio_config;
    DMA_InitTypeDef dma_config;

    RCC_APB2PeriphClockCmd(0x201, 1);
    RCC_ADCCLKConfig(0x8000);
    RCC_AHBPeriphClockCmd(1, 1);
    RCC_APB2PeriphClockCmd(0x10, 1);
    gpio_config.GPIO_Pin = 0x7;
    gpio_config.GPIO_Mode = 0x0;
    GPIO_Init((void *)0x40011000, &gpio_config);
    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0xc;
    gpio_config.GPIO_Mode = 0x0;
    GPIO_Init((void *)0x40010800, &gpio_config);
    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x1;
    gpio_config.GPIO_Mode = 0x28;
    GPIO_Init((void *)0x40010800, &gpio_config);
    DMA_DeInit((void *)0x40020008);
    dma_config.DMA_PeripheralBaseAddr = 0x4001244c;
    dma_config.DMA_MemoryBaseAddr = (uint)adc_dma_buf;
    dma_config.DMA_DIR = 0;
    dma_config.DMA_BufferSize = 0x6;
    dma_config.DMA_PeripheralInc = 0;
    dma_config.DMA_MemoryInc = 0x80;
    dma_config.DMA_PeripheralDataSize = 0x100;
    dma_config.DMA_MemoryDataSize = 0x400;
    dma_config.DMA_Mode = 0x20;
    dma_config.DMA_Priority = 0x2000;
    dma_config.DMA_M2M = 0;
    DMA_Init((void *)0x40020008, &dma_config);
    DMA_Cmd((void *)0x40020008, 1);
    adc_config.ADC_Mode = 0x0;
    adc_config.ADC_ScanConvMode = 0x1;
    adc_config.ADC_ContinuousConvMode = 0x0;
    adc_config.ADC_ExternalTrigConv = 0xe0000;
    adc_config.ADC_DataAlign = 0x0;
    adc_config.ADC_NbrOfChannel = 0x6;
    ADC_Init((void *)0x40012400, &adc_config);
    ADC_RegularChannelConfig((void *)0x40012400, 2, 1, 4);
    ADC_RegularChannelConfig((void *)0x40012400, 3, 2, 4);
    ADC_RegularChannelConfig((void *)0x40012400, 10, 3, 4);
    ADC_RegularChannelConfig((void *)0x40012400, 0xb, 4, 4);
    ADC_RegularChannelConfig((void *)0x40012400, 0xc, 5, 4);
    ADC_RegularChannelConfig((void *)0x40012400, 0, 6, 4);
    ADC_TempSensorVrefintCmd(1);
    ADC_DMACmd((void *)0x40012400, 1);
    ADC_ITConfig((void *)0x40012400, 0x220, 1);
    ADC_Cmd((void *)0x40012400, 1);
    ADC_ResetCalibration((void *)0x40012400);
    do {
        calibration_busy = ADC_GetResetCalibrationStatus((void *)0x40012400);
    } while (calibration_busy);
    ADC_StartCalibration((void *)0x40012400);
    do {
        calibration_busy = ADC_GetCalibrationStatus((void *)0x40012400);
    } while (calibration_busy);
    return;
}

/* Configures PA4 output high; SPI register frames drive it low/high. */
void board_initialize_afe_chip_select(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(4, 1);
    gpio_config.GPIO_Pin = 0x10;
    gpio_config.GPIO_Mode = 0x10;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010800, &gpio_config);
    GPIO_SetBits((void *)0x40010800, 0x10);
    return;
}

/* Writes PA4 level around AFE SPI frames. */
void board_set_afe_chip_select(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40010800, 0x10);
        return;
    }
    GPIO_ResetBits((void *)0x40010800, 0x10);
    return;
}

/* Configures PA5..PA7 and SPI1.
   match: The ten halfwords retain their original array representation and order. */
void board_initialize_spi1(void)

{
    GPIO_InitTypeDef gpio_config;
    ushort spi_config_words[10];

    RCC_APB2PeriphClockCmd(5, 1);
    RCC_APB2PeriphClockCmd(0x1000, 1);
    gpio_config.GPIO_Pin = 0xe0;
    gpio_config.GPIO_Mode = 0x18;
    gpio_config.GPIO_Speed = 0x3;
    GPIO_Init((void *)0x40010800, &gpio_config);
    GPIO_SetBits((void *)0x40010800, 0xe0);
    spi_config_words[0] = 0;
    spi_config_words[1] = 0x104;
    spi_config_words[2] = 0;
    spi_config_words[3] = 2;
    spi_config_words[4] = 1;
    spi_config_words[5] = 0x200;
    spi_config_words[6] = 0x28;
    spi_config_words[7] = 0;
    spi_config_words[8] = 7;
    SPI_Init(&(*(uint *)0x40013000), spi_config_words);
    SPI_Cmd(&(*(uint *)0x40013000), 1);
    SPI_I2S_ClearFlag((void *)0x40013000, 2);
    SPI_I2S_ClearFlag((void *)0x40013000, 1);
    return;
}

/* Writes PB14 according to nonzero input. */
void board_set_pb14(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40010c00, 0x4000);
        return;
    }
    GPIO_ResetBits((void *)0x40010c00, 0x4000);
    return;
}

/* Writes PB15 according to nonzero input. */
void board_set_pb15(int level)

{
    if (level != 0) {
        GPIO_SetBits((void *)0x40010c00, 0x8000);
        return;
    }
    GPIO_ResetBits((void *)0x40010c00, 0x8000);
    return;
}

/* Configures PB14 and PB15 outputs. */
void board_initialize_pb14_pb15(void)

{
    GPIO_InitTypeDef gpio_config;

    RCC_APB2PeriphClockCmd(8, 1);
    gpio_config.GPIO_Pin = 0xc000;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x10;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    return;
}

/* 4009: sets up the two new serial channels and the PB14 and PB15 line controls. */
void board_initialize_serial_lines(void)

{
    can1_initialize(0, 3, 3, 8);
    can2_initialize(0, 3, 3, 8);
    board_initialize_pb14_pb15();
    if (pack_address == 0)
        board_set_pb14(0);
    else
        board_set_pb14(1);
    if (all_peers_ready == 1) {
        if (pack_address != 0)
            board_set_pb15(1);
        else
            board_set_pb15(1);
    } else
        board_set_pb15(1);
    return;
}

/* 4009: TIM3 channel 2 PWM on PB5 (partial remap). */
void board_initialize_tim3_pwm(void) {
    TIM_TimeBaseInitTypeDef timer_config;
    GPIO_InitTypeDef gpio_config;
    TIM_OCInitTypeDef output_config;
    RCC_APB1PeriphClockCmd(2, 1);
    timer_config.TIM_Prescaler = 199;
    timer_config.TIM_CounterMode = 0;
    timer_config.TIM_Period = 359;
    timer_config.TIM_ClockDivision = 0;
    timer_config.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit((ushort *)0x40000400, &timer_config);
    RCC_APB2PeriphClockCmd(9, 1);
    GPIO_PinRemapConfig(0x1a0800, 1);
    gpio_config.GPIO_Pin = 0x20;
    gpio_config.GPIO_Speed = 0x3;
    gpio_config.GPIO_Mode = 0x18;
    GPIO_Init((void *)0x40010C00, &gpio_config);
    output_config.TIM_OCMode = 0x60;
    output_config.TIM_OutputState = 1;
    output_config.TIM_Pulse = 0;
    output_config.TIM_OCPolarity = 0;
    TIM_OC2Init((void *)0x40000400, &output_config);
    TIM_OC2PreloadConfig((void *)0x40000400, 8);
    TIM_ITConfig((void *)0x40000400, 1, 1);
    TIM_Cmd((ushort *)0x40000400, 1);
}
/* Configures timer at 40000800. */
void board_initialize_tim4(void) {
    TIM_TimeBaseInitTypeDef timer_config;
    RCC_APB1PeriphClockCmd(4, 1);
    timer_config.TIM_Prescaler = 99;
    timer_config.TIM_CounterMode = 0;
    timer_config.TIM_Period = 17999;
    timer_config.TIM_ClockDivision = 0;
    timer_config.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit((ushort *)1073743872, &timer_config);
    TIM_ITConfig((void *)1073743872, 1, 1);
    TIM_Cmd((ushort *)1073743872, 1);
}
/* Configures timer at 40000C00 (TIM5). */
void board_initialize_tim5(void) {
    TIM_TimeBaseInitTypeDef timer_config;
    RCC_APB1PeriphClockCmd(8, 1);
    timer_config.TIM_Prescaler = 199;
    timer_config.TIM_CounterMode = 0;
    timer_config.TIM_Period = 71;
    timer_config.TIM_ClockDivision = 0;
    timer_config.TIM_RepetitionCounter = 0;
    TIM_TimeBaseInit((ushort *)0x40000C00, &timer_config);
    TIM_ITConfig((void *)0x40000C00, 1, 1);
    TIM_Cmd((ushort *)0x40000C00, 1);
}

/* Sets vector base and peripheral interrupt priorities. */
void board_initialize_interrupts(void)

{
    NVIC_InitTypeDef interrupt_config;

    NVIC_SetVectorTable(0x8000000, 0x14000);
    NVIC_PriorityGroupConfig(0x600);
    interrupt_config.NVIC_IRQChannel = 0x1d;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x0;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x1e;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x0;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x32;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x0;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x12;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x1;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x25;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x5;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x27;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x6;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    interrupt_config.NVIC_IRQChannel = 0x34;
    interrupt_config.NVIC_IRQChannelPreemptionPriority = 0x0;
    interrupt_config.NVIC_IRQChannelSubPriority = 0x7;
    interrupt_config.NVIC_IRQChannelCmd = 0x1;
    NVIC_Init(&interrupt_config);
    sys_irq_enable();
    return;
}

/* Sets CDC line coding to 57600 baud 8-bit. */
void board_initialize_usb_line_settings(void)

{
    usb_line_config.baud = 0xe100;
    usb_line_config.bits = 8;
    usb_line_config.parity = 0;
    usb_line_config.stop = 0;
    return;
}

/* Calls board setup routines in original order. */
void board_initialize_peripherals(void) {
    board_initialize_debug_pins();
    board_initialize_pc12();
    board_initialize_control_outputs();
    board_set_control_output(1, 0);
    board_set_control_output(2, 0);
    board_initialize_pc13_output();
    board_initialize_pb6_pb7_pc3();
    board_initialize_auxiliary_outputs();
    board_initialize_pull_up_inputs();
    board_toggle_watchdog();
    board_initialize_tim3_pwm();
    board_toggle_watchdog();
    board_initialize_tim4();
    board_initialize_tim5();
    board_initialize_adc_dma();
    board_initialize_pc9();
    board_initialize_uarts();
    board_initialize_afe_chip_select();
    board_initialize_pc13();
    board_initialize_spi1();
    board_initialize_pb4_interrupt();
    board_initialize_pa1_input();
    runtime_read_pack_address();
    board_initialize_serial_lines();
    board_initialize_usb_line_settings();
    board_initialize_rtc_alarm_interrupt();
    board_initialize_interrupts();
}
