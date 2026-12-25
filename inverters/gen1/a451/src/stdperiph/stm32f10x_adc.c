/* at: ADC_DeInit 0x080230F8, ADC_Init 0x08023146, ADC_StructInit 0x0802318C, ADC_Cmd 0x0802319E, ADC_DMACmd 0x080231B4, ADC_ITConfig 0x080231CA, ADC_ResetCalibration 0x080231E2, ADC_GetResetCalibrationStatus 0x080231EC, ADC_StartCalibration 0x08023200, ADC_GetCalibrationStatus 0x0802320A, ADC_SoftwareStartConvCmd 0x0802321E, ADC_GetSoftwareStartConvStatus 0x08023234, ADC_DiscModeChannelCountConfig 0x08023248, ADC_DiscModeCmd 0x08023260, ADC_RegularChannelConfig 0x08023276, ADC_ExternalTrigConvCmd 0x0802332E, ADC_GetConversionValue 0x08023344, ADC_GetDualModeConversionValue 0x0802334C, ADC_AutoInjectedConvCmd 0x08023354, ADC_InjectedDiscModeCmd 0x0802336A, ADC_ExternalTrigInjectedConvConfig 0x08023380, ADC_ExternalTrigInjectedConvCmd 0x08023390, ADC_SoftwareStartInjectedConvCmd 0x080233A6, ADC_GetSoftwareStartInjectedConvCmdStatus 0x080233BC, ADC_InjectedChannelConfig 0x080233D0, ADC_InjectedSequencerLengthConfig 0x08023452, ADC_SetInjectedOffset 0x0802346A, ADC_GetInjectedConversionValue 0x0802347E, ADC_AnalogWatchdogCmd 0x0802349A, ADC_AnalogWatchdogThresholdsConfig 0x080234AA, ADC_AnalogWatchdogSingleChannelConfig 0x080234B0, ADC_TempSensorVrefintCmd 0x080234C0, ADC_GetFlagStatus 0x08023500, ADC_ClearFlag 0x08023512, ADC_GetITStatus 0x08023518, ADC_ClearITPendingBit 0x0802353C */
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
