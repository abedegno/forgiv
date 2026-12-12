/* periph_boot_stubs.c: stand-ins for the ST StdPeriph functions the firmware calls on its way
   to OSStart and in its first minute of running, until the peripheral models replace this
   file (Task 4). Each does nothing and returns 0. A status read of 0 means "not ready" or
   "not set", and every firmware loop that polls one either gives up after a count
   (SetSysClockTo72, the SPI and RTC waits) or waits for 0 (the ADC calibration). The
   functions not listed here are still unresolved, and the firmware does not reach them in the
   tests. */

#define STUB(name) \
    unsigned int name(); \
    unsigned int name() { return 0; }

/* Called by SystemInit, the board set-up and OSStart's callers in main. */
STUB(ADC_Cmd)
STUB(ADC_DMACmd)
STUB(ADC_GetCalibrationStatus)
STUB(ADC_GetResetCalibrationStatus)
STUB(ADC_Init)
STUB(ADC_ITConfig)
STUB(ADC_RegularChannelConfig)
STUB(ADC_ResetCalibration)
STUB(ADC_StartCalibration)
STUB(ADC_TempSensorVrefintCmd)
STUB(DMA_Cmd)
STUB(DMA_DeInit)
STUB(DMA_Init)
STUB(EXTI_ClearITPendingBit)
STUB(EXTI_Init)
STUB(GPIO_EXTILineConfig)
STUB(GPIO_Init)
STUB(GPIO_PinRemapConfig)
STUB(GPIO_ResetBits)
STUB(GPIO_SetBits)
STUB(NVIC_Init)
STUB(NVIC_PriorityGroupConfig)
STUB(NVIC_SetVectorTable)
STUB(RCC_ADCCLKConfig)
STUB(RCC_AHBPeriphClockCmd)
STUB(RCC_APB1PeriphClockCmd)
STUB(RCC_APB2PeriphClockCmd)
STUB(SPI_Cmd)
STUB(SPI_I2S_ClearFlag)
STUB(SPI_Init)
STUB(TIM_Cmd)
STUB(TIM_ITConfig)
STUB(TIM_TimeBaseInit)
STUB(USART_ClearITPendingBit)
STUB(USART_Cmd)
STUB(USART_Init)
STUB(USART_ITConfig)

/* Called by the tasks: the AFE SPI waits, the RTC start in runtime_slow_tick and the
   input pins. */
STUB(BKP_DeInit)
STUB(BKP_ReadBackupRegister)
STUB(GPIO_ReadInputDataBit)
STUB(PWR_BackupAccessCmd)
STUB(RCC_GetFlagStatus)
STUB(RCC_LSEConfig)
STUB(RTC_GetCounter)
STUB(SPI_I2S_GetFlagStatus)
