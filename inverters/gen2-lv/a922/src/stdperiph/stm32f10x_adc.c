/* at: ADC_DeInit 0x08028D18, ADC_Init 0x08028D66, ADC_StructInit 0x08028DAC, ADC_Cmd 0x08028DBE, ADC_DMACmd 0x08028DD4, ADC_ITConfig 0x08028DEA, ADC_ResetCalibration 0x08028E02, ADC_GetResetCalibrationStatus 0x08028E0C, ADC_StartCalibration 0x08028E20, ADC_GetCalibrationStatus 0x08028E2A, ADC_SoftwareStartConvCmd 0x08028E3E, ADC_GetSoftwareStartConvStatus 0x08028E54, ADC_DiscModeChannelCountConfig 0x08028E68, ADC_DiscModeCmd 0x08028E80, ADC_RegularChannelConfig 0x08028E96, ADC_ExternalTrigConvCmd 0x08028F4E, ADC_GetConversionValue 0x08028F64, ADC_GetDualModeConversionValue 0x08028F6C, ADC_AutoInjectedConvCmd 0x08028F74, ADC_InjectedDiscModeCmd 0x08028F8A, ADC_ExternalTrigInjectedConvConfig 0x08028FA0, ADC_ExternalTrigInjectedConvCmd 0x08028FB0, ADC_SoftwareStartInjectedConvCmd 0x08028FC6, ADC_GetSoftwareStartInjectedConvCmdStatus 0x08028FDC, ADC_InjectedChannelConfig 0x08028FF0, ADC_InjectedSequencerLengthConfig 0x08029072, ADC_SetInjectedOffset 0x0802908A, ADC_GetInjectedConversionValue 0x0802909E, ADC_AnalogWatchdogCmd 0x080290BA, ADC_AnalogWatchdogThresholdsConfig 0x080290CA, ADC_AnalogWatchdogSingleChannelConfig 0x080290D0, ADC_TempSensorVrefintCmd 0x080290E0, ADC_GetFlagStatus 0x08029120, ADC_ClearFlag 0x08029132, ADC_GetITStatus 0x08029138, ADC_ClearITPendingBit 0x0802915C */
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
