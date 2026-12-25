/* at: ADC_DeInit 0x08022EE0, ADC_Init 0x08022F2E, ADC_StructInit 0x08022F74, ADC_Cmd 0x08022F86, ADC_DMACmd 0x08022F9C, ADC_ITConfig 0x08022FB2, ADC_ResetCalibration 0x08022FCA, ADC_GetResetCalibrationStatus 0x08022FD4, ADC_StartCalibration 0x08022FE8, ADC_GetCalibrationStatus 0x08022FF2, ADC_SoftwareStartConvCmd 0x08023006, ADC_GetSoftwareStartConvStatus 0x0802301C, ADC_DiscModeChannelCountConfig 0x08023030, ADC_DiscModeCmd 0x08023048, ADC_RegularChannelConfig 0x0802305E, ADC_ExternalTrigConvCmd 0x08023116, ADC_GetConversionValue 0x0802312C, ADC_GetDualModeConversionValue 0x08023134, ADC_AutoInjectedConvCmd 0x0802313C, ADC_InjectedDiscModeCmd 0x08023152, ADC_ExternalTrigInjectedConvConfig 0x08023168, ADC_ExternalTrigInjectedConvCmd 0x08023178, ADC_SoftwareStartInjectedConvCmd 0x0802318E, ADC_GetSoftwareStartInjectedConvCmdStatus 0x080231A4, ADC_InjectedChannelConfig 0x080231B8, ADC_InjectedSequencerLengthConfig 0x0802323A, ADC_SetInjectedOffset 0x08023252, ADC_GetInjectedConversionValue 0x08023266, ADC_AnalogWatchdogCmd 0x08023282, ADC_AnalogWatchdogThresholdsConfig 0x08023292, ADC_AnalogWatchdogSingleChannelConfig 0x08023298, ADC_TempSensorVrefintCmd 0x080232A8, ADC_GetFlagStatus 0x080232E8, ADC_ClearFlag 0x080232FA, ADC_GetITStatus 0x08023300, ADC_ClearITPendingBit 0x08023324 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_adc.c: the ADC driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: board.c sets up and calibrates the ADCs for the measurement sampling (adc_dma_init);
   ADC1_2_IRQHandler in stm32f10x_it.c reads the results.
   Changes: none. The included file is V3.5.0 as shipped, built with STM32F10X_CL and
   USE_STDPERIPH_DRIVER.
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_adc.c"
