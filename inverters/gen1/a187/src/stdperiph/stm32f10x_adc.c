/* at: ADC_DeInit 0x080254F0, ADC_Init 0x0802553E, ADC_StructInit 0x08025584, ADC_Cmd 0x08025596, ADC_DMACmd 0x080255AC, ADC_ITConfig 0x080255C2, ADC_ResetCalibration 0x080255DA, ADC_GetResetCalibrationStatus 0x080255E4, ADC_StartCalibration 0x080255F8, ADC_GetCalibrationStatus 0x08025602, ADC_SoftwareStartConvCmd 0x08025616, ADC_GetSoftwareStartConvStatus 0x0802562C, ADC_DiscModeChannelCountConfig 0x08025640, ADC_DiscModeCmd 0x08025658, ADC_RegularChannelConfig 0x0802566E, ADC_ExternalTrigConvCmd 0x08025726, ADC_GetConversionValue 0x0802573C, ADC_GetDualModeConversionValue 0x08025744, ADC_AutoInjectedConvCmd 0x0802574C, ADC_InjectedDiscModeCmd 0x08025762, ADC_ExternalTrigInjectedConvConfig 0x08025778, ADC_ExternalTrigInjectedConvCmd 0x08025788, ADC_SoftwareStartInjectedConvCmd 0x0802579E, ADC_GetSoftwareStartInjectedConvCmdStatus 0x080257B4, ADC_InjectedChannelConfig 0x080257C8, ADC_InjectedSequencerLengthConfig 0x0802584A, ADC_SetInjectedOffset 0x08025862, ADC_GetInjectedConversionValue 0x08025876, ADC_AnalogWatchdogCmd 0x08025892, ADC_AnalogWatchdogThresholdsConfig 0x080258A2, ADC_AnalogWatchdogSingleChannelConfig 0x080258A8, ADC_TempSensorVrefintCmd 0x080258B8, ADC_GetFlagStatus 0x080258F8, ADC_ClearFlag 0x0802590A, ADC_GetITStatus 0x08025910, ADC_ClearITPendingBit 0x08025934 */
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
