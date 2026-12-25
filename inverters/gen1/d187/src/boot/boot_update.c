#include "boot.h"
#include "util.h"
/* boot_update.c: the boot loader's entry for an update, at the fixed address 0x3F5000. boot_main
   comes here when there is no valid application. */

/* Runs the update routine from RAM (boot_copy_run); it does not return. */
void boot_update(void)
{
    boot_copy_run();
}
