/* at: FLASH_SetLatency 0x08023764, FLASH_HalfCycleAccessCmd 0x08023776, FLASH_PrefetchBufferCmd 0x0802378C, FLASH_Unlock 0x080237A2, FLASH_UnlockBank1 0x080237AE, FLASH_Lock 0x080237BA, FLASH_LockBank1 0x080237C8, FLASH_GetBank1Status 0x080237D6, FLASH_WaitForLastOperation 0x08023806, FLASH_ErasePage 0x0802382C, FLASH_EraseAllPages 0x08023874, FLASH_WaitForLastBank1Operation 0x080238B8, FLASH_EraseAllBank1Pages 0x080238DE, FLASH_GetReadOutProtectionStatus 0x08023922, FLASH_EraseOptionBytes 0x08023936, FLASH_ProgramWord 0x080239CC, FLASH_ProgramHalfWord 0x08023A32, FLASH_ProgramOptionByteData 0x08023A6E, FLASH_EnableWriteProtection 0x08023AB6, FLASH_ReadOutProtection 0x08023B7E, FLASH_UserOptionByteConfig 0x08023C1A, FLASH_GetUserOptionByte 0x08023C72, FLASH_GetWriteProtectionOptionByte 0x08023C7A, FLASH_GetPrefetchBufferStatus 0x08023C80, FLASH_ITConfig 0x08023C94, FLASH_GetFlagStatus 0x08023CAE, FLASH_ClearFlag 0x08023CD8, FLASH_GetStatus 0x08023CDE */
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
