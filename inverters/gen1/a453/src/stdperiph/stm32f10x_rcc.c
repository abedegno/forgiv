/* at: RCC_DeInit 0x08024148, RCC_HSEConfig 0x08024196, RCC_GetFlagStatus 0x080241DC, RCC_WaitForHSEStartUp 0x08024214, RCC_AdjustHSICalibrationValue 0x0802424C, RCC_HSICmd 0x08024260, RCC_PLLConfig 0x08024266, RCC_PLLCmd 0x0802427E, RCC_PREDIV1Config 0x08024284, RCC_PREDIV2Config 0x0802429C, RCC_PLL2Config 0x080242AE, RCC_PLL2Cmd 0x080242C0, RCC_PLL3Config 0x080242C6, RCC_PLL3Cmd 0x080242D8, RCC_SYSCLKConfig 0x080242DE, RCC_GetSYSCLKSource 0x080242F0, RCC_HCLKConfig 0x080242FA, RCC_PCLK1Config 0x0802430C, RCC_PCLK2Config 0x0802431E, RCC_ITConfig 0x08024332, RCC_OTGFSCLKConfig 0x0802434C, RCC_ADCCLKConfig 0x08024354, RCC_I2S2CLKConfig 0x08024366, RCC_I2S3CLKConfig 0x0802436C, RCC_LSEConfig 0x08024374, RCC_LSICmd 0x080243A6, RCC_RTCCLKConfig 0x080243AC, RCC_RTCCLKCmd 0x080243B8, RCC_GetClocksFreq 0x080243C0, RCC_AHBPeriphClockCmd 0x08024564, RCC_APB2PeriphClockCmd 0x0802457E, RCC_APB1PeriphClockCmd 0x08024598, RCC_AHBPeriphResetCmd 0x080245B2, RCC_APB2PeriphResetCmd 0x080245CC, RCC_APB1PeriphResetCmd 0x080245E6, RCC_BackupResetCmd 0x08024600, RCC_ClockSecuritySystemCmd 0x08024606, RCC_MCOConfig 0x0802460C, RCC_ClearFlag 0x08024612, RCC_GetITStatus 0x08024620, RCC_ClearITPendingBit 0x08024634, APBAHBPrescTable 0x200004D5, ADCPrescTable 0x200004E5 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -DHSE_VALUE=8000000 -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_rcc.c: the reset and clock control driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: peripheral clock enables (board.c, usb_bsp.c), the LSE and RTC clock
   (rtc.c), the USB OTG FS clock divider (usb_bsp.c). USART_Init gets the bus clocks from
   RCC_GetClocksFreq here.
   Changes: none in the file. HSE_VALUE is 8000000 (an 8 MHz crystal) where V3.5.0's
   stm32f10x.h sets 25000000 for STM32F10X_CL: RCC_GetClocksFreq loads 8000000 for the HSE
   and PREDIV1 cases and its pool has no 25000000. A project define (the -DHSE_VALUE in the
   opts line) and an edit of the HSE_VALUE line in stm32f10x.h give the same bytes, so I
   cannot tell which the vendor did (a316/docs/matching.md, round 4).
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_rcc.c"
