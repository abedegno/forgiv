/* board.h: board I/O: LEDs, the output drive pin PB5, panel indicators, GPIO and timer
   set-up (board.c, monitor.c's output drive and LED functions).
   name: descriptive (readability step 1). */
#ifndef BOARD_H
#define BOARD_H

#include "firmware_types.h"

/* data */
extern uchar output_drive_phase;
extern uchar settings_commit_flags;
extern uchar g_20000148;
extern uchar g_20000149; /* set to 10 at boot, never read */
extern uchar g_200001E5;
extern ushort num_mppt_phases; /* served as HR3 */
extern uchar hr32_value;
extern uchar g_200001F5;
extern uchar g_200001F8;
extern uchar g_2000021A;
extern uchar g_200002A5;
extern uchar g_200002A6;
extern uchar g_200002A7;
extern uchar g_200002A8;
extern uchar g_200002A9;
extern uchar g_200002AB[];
extern uchar
    fault_recover_window; /* set after fault 25, 30 or 31 lasts 3 s (scheduler_periodic_update) */
extern uchar g_200002CE;
extern uchar g_200002CF;
extern uchar g_200002DB;
extern uchar led_status_tick; /* blink counter of led_status_update */

/* functions */
void __aeabi_memclr(int, int);
void adc_dma_init();
void board_init();
void output_drive_gpio_init();
void output_drive_off();
void output_drive_on();
void output_drive_pin_set(int level);
void led_meter_init();
void led_meter_set(int level);
void gpio_pc9_init();
void gpio_pc9_set(int level);
void gpio_pd2_init();
void gpio_pe2_init();
void gpio_pe2_set(int level);
void led_fault_gpio_init();
void led_fault_set(int level);
void led_gpio_init();
void led_set(int led, int level);
void led_status_update();
void nvic_init();
void panel_gpio_init();
void panel_led_export_set(int level);
void panel_led_import_set(int level);
void panel_led_pc6_set(int level);
void panel_led_pc7_set(int level);
void panel_led_load_set(int level);
void panel_led_pv_set(int level);
void stub_noop_1();
void stub_noop_2();
void stub_noop_3();
void stub_noop_4();
void tim3_init();
void tim4_init();

#endif
