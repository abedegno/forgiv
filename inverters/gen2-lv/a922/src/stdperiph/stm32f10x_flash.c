/* at: FLASH_SetLatency 0x0802959C, FLASH_HalfCycleAccessCmd 0x080295AE, FLASH_PrefetchBufferCmd 0x080295C4, FLASH_Unlock 0x080295DA, FLASH_UnlockBank1 0x080295E6, FLASH_Lock 0x080295F2, FLASH_LockBank1 0x08029600, FLASH_GetBank1Status 0x0802960E, FLASH_WaitForLastOperation 0x0802963E, FLASH_ErasePage 0x08029664, FLASH_EraseAllPages 0x080296AC, FLASH_WaitForLastBank1Operation 0x080296F0, FLASH_EraseAllBank1Pages 0x08029716, FLASH_GetReadOutProtectionStatus 0x0802975A, FLASH_EraseOptionBytes 0x0802976E, FLASH_ProgramWord 0x08029804, FLASH_ProgramHalfWord 0x0802986A, FLASH_ProgramOptionByteData 0x080298A6, FLASH_EnableWriteProtection 0x080298EE, FLASH_ReadOutProtection 0x080299B6, FLASH_UserOptionByteConfig 0x08029A52, FLASH_GetUserOptionByte 0x08029AAA, FLASH_GetWriteProtectionOptionByte 0x08029AB2, FLASH_GetPrefetchBufferStatus 0x08029AB8, FLASH_ITConfig 0x08029ACC, FLASH_GetFlagStatus 0x08029AE6, FLASH_ClearFlag 0x08029B10, FLASH_GetStatus 0x08029B16 */
/* opts: --cpu Cortex-M3 -O0 -DSTM32F10X_CL -DUSE_STDPERIPH_DRIVER -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x -I{root}/lib/stdperiph35/Project/STM32F10x_StdPeriph_Template */
/* ST STM32F10x Standard Peripheral Library V3.5.0, stm32f10x_flash.c: the flash memory driver.
   The file includes ST's source from lib/stdperiph35 and compiles it whole.
   Job in this firmware: usbh_usr.c unlocks and programs the internal flash when it takes ARMStore.bin
   from a USB stick (FLASH_Unlock, FLASH_ClearFlag, FLASH_ProgramWord).
   Changes: none. The included file is V3.5.0 as shipped, built with STM32F10X_CL and
   USE_STDPERIPH_DRIVER.
   match: built without --split_sections, as the vendor's build was: the driver is one section,
   so armlink keeps every function in it, and the image holds functions nothing calls. The at:
   line gives each function's address for the proof.
   name: original. The function names and their order are ST's; the gate proves the file whole. */
#include "../../lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/src/stm32f10x_flash.c"
