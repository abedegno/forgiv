// cflags: -Ooff
/* app_header.c: the application's header words, which the boot loader reads. Each is a section
   of its own, placed by the link.
     version    0x01C4 = 452 at the start of the application's flash (0x3E8000)
     app_entry  0x3E8004: the boot loader's jump into the application, a call of start()
     app_valid  0x00AA at 0x3F3FFC: the boot loader starts the application when it is there */
void start(void);

#pragma DATA_SECTION(version, "version")
const unsigned int version = 0x01C4;    /* 452 */
#pragma DATA_SECTION(app_valid, "app_valid")
const unsigned int app_valid = 0x00AA;

#pragma CODE_SECTION(app_entry, "app_entry")
/* The boot loader's jump into the application. */
void app_entry(void)
{
    start();
}
