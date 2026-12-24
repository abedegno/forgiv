/* at: RCC_DeInit 0x08029F80, RCC_HSEConfig 0x08029FCE, RCC_GetFlagStatus 0x0802A014, RCC_WaitForHSEStartUp 0x0802A04C, RCC_AdjustHSICalibrationValue 0x0802A084, RCC_HSICmd 0x0802A098, RCC_PLLConfig 0x0802A09E, RCC_PLLCmd 0x0802A0B6, RCC_PREDIV1Config 0x0802A0BC, RCC_PREDIV2Config 0x0802A0D4, RCC_PLL2Config 0x0802A0E6, RCC_PLL2Cmd 0x0802A0F8, RCC_PLL3Config 0x0802A0FE, RCC_PLL3Cmd 0x0802A110, RCC_SYSCLKConfig 0x0802A116, RCC_GetSYSCLKSource 0x0802A128, RCC_HCLKConfig 0x0802A132, RCC_PCLK1Config 0x0802A144, RCC_PCLK2Config 0x0802A156, RCC_ITConfig 0x0802A16A, RCC_OTGFSCLKConfig 0x0802A184, RCC_ADCCLKConfig 0x0802A18C, RCC_I2S2CLKConfig 0x0802A19E, RCC_I2S3CLKConfig 0x0802A1A4, RCC_LSEConfig 0x0802A1AC, RCC_LSICmd 0x0802A1DE, RCC_RTCCLKConfig 0x0802A1E4, RCC_RTCCLKCmd 0x0802A1F0, RCC_GetClocksFreq 0x0802A1F8, RCC_AHBPeriphClockCmd 0x0802A39C, RCC_APB2PeriphClockCmd 0x0802A3B6, RCC_APB1PeriphClockCmd 0x0802A3D0, RCC_AHBPeriphResetCmd 0x0802A3EA, RCC_APB2PeriphResetCmd 0x0802A404, RCC_APB1PeriphResetCmd 0x0802A41E, RCC_BackupResetCmd 0x0802A438, RCC_ClockSecuritySystemCmd 0x0802A43E, RCC_MCOConfig 0x0802A444, RCC_ClearFlag 0x0802A44A, RCC_GetITStatus 0x0802A458, RCC_ClearITPendingBit 0x0802A46C, APBAHBPrescTable 0x200004A3, ADCPrescTable 0x200004B3 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -DHSE_VALUE=8000000 -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_rcc.c: the reset and clock control driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: peripheral clock enables (board.c, panel_led.c, usb_bsp.c), the LSE and RTC clock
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
