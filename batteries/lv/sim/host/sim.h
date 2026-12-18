/* sim.h: the simulator's public C API. A test, a scenario or a Modbus master under test needs
   only this header.

   The per-module headers (clock.h, periph.h, pack_model.h, fw_readers.h, memory.h and the
   internal ones) include it and add what the models share with each other. */
#ifndef SIM_H
#define SIM_H
#include <stddef.h>
#include <stdint.h>

/* ---- Battery time, the boot and the run (clock.c) ----

   Battery time is a 64-bit count of milliseconds. The firmware never reads it: it sees only its
   1 ms SysTick interrupt, which drives its own task periods. sim_run_ms moves battery time on
   one millisecond at a time. In each millisecond it delivers SysTick and any raised interrupt,
   then runs the firmware's tasks until every one of them waits again. Nothing here reads the
   wall clock, starts a thread or draws a random number, so a run is the same every time. */

/* Sets battery time to start_ms for the next sim_boot. Without it sim_boot starts at 0. The
   firmware never sees this value: its only time base is the tick, which it counts from zero
   in each task's 16-bit period count. */
void sim_clock_init(uint64_t start_ms);

/* Battery time in milliseconds. */
uint64_t sim_now_ms(void);

/* Resets the chip and runs the firmware's main up to OSStart: RAM back to its loaded image,
   the start-up copy (sim_memory_init), peripherals and system control registers cleared, and
   battery time from sim_clock_init or 0. On return the five tasks exist and no time has
   passed. Aborts if version is not the firmware this binary was built with. */
void sim_boot(int version);

/* Moves battery time on until it is ms milliseconds later, 1 ms at a time. A task that spins
   on a busy serial port moves time on by itself (README, "Busy waits"); if it does so past the
   end, the run ends where the spin ended. */
void sim_run_ms(uint64_t ms);

/* Raises interrupt irqn (the STM32F105 vector number, 0 for WWDG). Aborts if the firmware has
   no handler for it. Pending interrupts are taken in NVIC priority order (the IP byte, then
   the vector number), and only once the firmware has enabled them in the NVIC; SysTick has
   the lowest priority. Raised while every task waits, the handler runs before the tasks run
   again. Raised while a task runs, it runs at the task's next __enable_irq (the
   OS_EXIT_CRITICAL in os_flags_pend comes before OS_Sched picks the next task), which is
   where the chip would take it once interrupts are unmasked. */
void sim_irq_raise(int irqn);

/* Quiet millisecond skipping: off (the default) or on. On, sim_run_ms passes over a stretch of
   milliseconds in which only SysTick and the idle task would run, and nothing would change but
   the tick counts, at once (clock.c says when). The firmware's RAM, its registers and every
   byte on the ports are the same as without it; sim_stats counts the skipped ticks and idle
   passes too. It pays off with ADC batching on (sim_adc_batching), since TIM3's interrupts
   would otherwise make every millisecond busy. */
void sim_quiet_skipping(int on);

/* Why the last run ended early: "aircr" (SYSRESETREQ written to SCB AIRCR), "wwdg" (the
   window watchdog switched on), "bootloader" (the firmware asked to write the boot-loader
   word in flash) or "standby" (PWR_EnterSTANDBYMode). NULL if no reset happened since the
   last sim_boot. sim_run_ms stops in the millisecond the reset happens and does nothing more
   until the next sim_boot. */
const char *sim_reset_reason(void);

/* Called at the start of every sim_boot. Up to 8 callbacks; for test helpers. */
void sim_on_boot(void (*cb)(void));

/* Called on every task switch with the priorities (TCB indexes) of the task that leaves the
   CPU and the one that gets it. NULL turns it off. */
void sim_on_task_switch(void (*cb)(int from, int to));

/* The run guard: a millisecond of battery time in which tasks switch, or os_flags_pend
   returns, more than this many times in all stops the run with a message naming the task
   (abort). Normal running needs a few dozen; a task whose wait never blocks needs more than
   any count. */
#define SIM_GUARD_LIMIT 10000

/* The spin guard: a busy wait (serial_send on a busy port) that lasts longer than this many
   milliseconds of battery time stops the run with a message (abort). The longest real one,
   a 1030-byte firmware block on USART1, takes about 1.1 s. */
#define SIM_SPIN_LIMIT_MS 10000

struct sim_stats {
    uint64_t task_passes[5]; /* times each task (TCB 0 to 4) came back from its main wait */
    uint64_t systicks;       /* SysTick interrupts delivered since the boot */
    uint64_t skipped_ms;     /* of them, those in quiet stretches passed over at once */
    uint64_t light_ticks;    /* and those counted, not taken, in a busy millisecond */
};
const struct sim_stats *sim_stats(void);

/* ---- The inverter port (usart_model.c) ----

   USART3 is the inverter's RS485 link, on which the battery is a Modbus slave. Bytes in both
   directions take 10 bits at 9600 baud, 1.0417 ms. The model keeps their times in cycles of
   the 72 MHz core, so a long run keeps the exact rate: 96 bytes take 100 ms. Battery time
   itself stays in whole milliseconds, so the firmware sees a byte land at the first
   millisecond tick at or after the moment its stop bit ends. */

/* Puts n bytes on the line to the battery, starting now, or when the bytes already queued
   have been sent; byte k lands in the receiver (k + 1) x 1.0417 ms after the start. */
void sim_inverter_send(const uint8_t *bytes, size_t n);

/* Copies out up to max of the bytes the battery has sent on USART3 whose stop bit has ended,
   oldest first, and forgets them. *first_byte_ms (if not NULL) gets the battery time, rounded
   down to the millisecond, at which the first of them started; it is left alone if there is
   none. Returns the number copied. */
size_t sim_inverter_recv(uint8_t *buf, size_t max, uint64_t *first_byte_ms);

/* The battery time, in microseconds rounded down, at which the stop bit of the last byte put
   on the line to the battery by sim_inverter_send ends; the current time if that line is idle.
   An outside master uses it to log when its request ends and to hold bytes back while the
   line is still busy with earlier ones. */
uint64_t sim_inverter_line_free_us(void);

/* The battery time of the last rise of PB2, the RS485 driver enable of USART3; UINT64_MAX if
   it has not risen since sim_boot. */
uint64_t sim_rs485_dir_high_ms(void);

/* The same for any of USART1 to UART5 (usart 1 to 5). USART1 is the pack-to-pack link
   (direction pin PA8), UART4 the ASCII link; nothing outside is connected to them yet.
   sim_usart_send queues bytes as sim_inverter_send does. sim_usart_recv works as
   sim_inverter_recv, giving each byte's start in microseconds of battery time, rounded down,
   in start_us[i] if start_us is not NULL. Each port keeps the last 4096 bytes. A byte only
   lands while the USART and its receiver are enabled. */
void sim_usart_send(int usart, const uint8_t *bytes, size_t n);
size_t sim_usart_recv(int usart, uint8_t *buf, size_t max, uint64_t *start_us);

/* sim_usart_send of one byte, and sim_usart_recv without times: the names of Task 3. */
void sim_usart_queue_rx(int usart, uint8_t byte);
size_t sim_usart_take_tx(int usart, uint8_t *buf, size_t max);

/* ---- Pins, ADC and backup registers (periph_*.c) ----

   Inputs set here (pin levels, ADC codes) are the battery's surroundings: they stay as set
   across sim_boot. Register state is reset by each sim_boot. */

/* The level the chip drives on an output pin (its ODR bit): 0 or 1. port is 'A' to 'E'. */
int sim_gpio_out(char port, int pin);

/* Drives an input pin from outside: level 0 or 1, or -1 to let go of it, so that its pull-up
   or pull-down (or 0 for a floating pin) decides. An edge on a pin routed to an EXTI line
   raises that line's interrupt as the chip would. */
void sim_gpio_in(char port, int pin, int level);

/* Called on every GPIO_SetBits and GPIO_ResetBits (the only writes the firmware makes), with
   the pins written and the level. NULL turns it off. One callback at a time. */
void sim_on_gpio_write(void (*cb)(char port, uint16_t pins, int level));

/* The code the ADC converts for DMA buffer index 0 to 10 (the rank order of
   board_initialize_adc_dma: 0 PA1, 1 PA2, 2 PA3, 3 PA4, 4 PB0, 5 PB1, 6 PC0, 7 PC1, 8 PC2,
   9 PC3, 10 PA0). The buffer address comes from DMA_Init, so it is the firmware's own. The
   pack model sets indices 0 to 3 and 6 to 9 when its values change, and the measuring chip
   model sets 4 and 5 whenever the firmware changes its cell or mode register; a code set
   here lasts until then. */
void sim_adc_set_code(int index, uint16_t code);

/* ADC batching: off (exact delivery, the default) or on. Off, each of TIM3's 4931.5 updates a
   second raises TIM3_IRQHandler, which starts a scan whose end raises ADC1_2_IRQHandler. On,
   the scans are owed and done in a batch just before any firmware code that could read their
   results runs, with what ADC1_2_IRQHandler does written out in the simulator (periph_adc.c).
   The firmware's readings are the same either way (tests/test_scenario.c compares them every
   millisecond); only the handlers' call counts differ. */
void sim_adc_batching(int on);

/* Sets a backup register, now and for the next sim_boot (after that boot the registers
   start at 0 again). reg is the value the firmware passes to BKP_ReadBackupRegister: ST's
   BKP_DRx constant, the register's offset from the BKP base. The firmware's RTC mark uses
   4, which is BKP_DR1. */
void sim_bkp_set(int reg, uint16_t v);

/* ---- The I2C EEPROM (eeprom_model.c) ----

   32 KB, device address 0xA0, 16-bit word addresses of which a 32 KB part ignores the top
   bit, on the firmware's bit-banged bus (PB6 SCL, PB7 SDA, both open drain). The model
   decodes the firmware's pin writes and pulls SDA low for its ACKs and data bits, as a
   24-series part does.

   The EEPROM is the battery's own storage, so its contents survive sim_boot: a reset of the
   chip leaves them as they were. A test that wants a particular EEPROM calls sim_eeprom_open
   before sim_boot. The test runner (tests/helpers.c) starts every test with a blank EEPROM
   (sim_eeprom_open(NULL)), so a test that never calls it gets a blank one in memory only.

   sim_eeprom_open reads path, which must hold exactly 32 KB (0x8000 bytes); any 32 KB is
   taken as an image, and the firmware decides what to make of it. It returns 1 if it loaded
   the image, 0 for a NULL path or a file that does not exist (a blank EEPROM, every byte 0xFF,
   that sim_eeprom_flush may write there), and -1, with a message on stderr, for a file that
   exists but cannot be read or is not 32 KB. After -1 the EEPROM is blank and the path is
   forgotten, so a flush never writes over a file that was not an image.

   The file is only ever written by sim_eeprom_flush, which writes the whole 32 KB image to
   the path sim_eeprom_open remembered (nothing if there is none): it writes a temporary file
   in the same directory and renames it over the path, so the path holds the old image or the
   new one and never part of one. Nothing flushes on its own, at the end of a run or anywhere
   else: a run never touches the file unless asked, so runs stay the same and fast. Returns 0,
   or -1 with a message on stderr if the file cannot be written; the old file is then left as
   it was and no temporary file stays behind. */
int sim_eeprom_open(const char *path);
int sim_eeprom_flush(void);

/* The 16-bit word at byte address byte_addr, high byte first, as eeprom_write_word stores it:
   the settings word at offset n is sim_eeprom_word(0x7800 + n). The address wraps at 32 KB. */
uint16_t sim_eeprom_word(uint16_t byte_addr);

/* ---- The pack (pack_model.c) ----

   The pack holds what the scenario sets: 16 cell voltages, the pack current and five
   temperatures, which the measuring chip and the ADC give the firmware (pack_model.h says
   how). The struct also shows what the firmware drives: the charge and discharge switches
   (PB3, and PC8 or PD2) and the balance mask it writes to the measuring chip. The pack stays
   as set across sim_boot. At program start every cell is 3300 mV, the current 0 and every
   temperature 25.0 C. */
#define SIM_PACK_CELLS 16
#define SIM_PACK_TEMPS 5

struct sim_pack {
    uint16_t cell_mV[SIM_PACK_CELLS]; /* measuring chip input 0 to 15 */
    int32_t current_mA;               /* as set, or with physics what flows; + is charge */
    int16_t temp_dC[SIM_PACK_TEMPS];  /* 0.1 C; index i is the firmware's temperature_readings[i] */
    uint8_t charge_on, discharge_on;  /* PB3 high; PC8 or PD2 high */
    uint16_t balance_mask;            /* measuring chip register 8 (high byte) and 9 (low byte) */
};

void sim_pack_set_cells(const uint16_t mV[SIM_PACK_CELLS]);
void sim_pack_set_current(int32_t mA);
void sim_pack_set_temps(const int16_t dC[SIM_PACK_TEMPS]);
const struct sim_pack *sim_pack(void);

/* The cells' physics (pack_model.c says how). Off (the default), the values above stay as set.
   On, each cell holds a charge on an LFP open-circuit curve with 1 mOhm in series (or a curve
   and resistance given by sim_pack_set_curve, below), the capacity
   is 160 Ah until set, and the cells start where their voltages say. The current is what the
   source asks for, taken at each millisecond boundary, and only while the firmware's switch
   for its direction is closed: charge while PB3 is high, discharge while PC8 or PD2 is high.
   cell_mV and current_mA in sim_pack then show the cells' voltages under that current and
   the current that flows.

   With physics on, sim_pack_set_cells sets each cell's charge from its open-circuit voltage
   and sim_pack_set_current makes the source a fixed current. sim_pack_set_soc (0.01 %) moves
   every cell by the same charge to that mean state of charge; sim_pack_set_imbalance spreads
   the cells' open-circuit voltages by mV around the mean, cell 1 lowest; the capacity keeps
   each cell's state of charge. sim_pack_set_charger is an inverter that charges at up to
   limit_mA, never above HR26, until the pack reaches cvl_mV and then holds it there;
   sim_pack_set_discharger one that discharges at up to limit_mA, never above HR27. A current
   past what the firmware's inputs can measure gives one warning a run on stderr.
   sim_pack_soc is the cells' mean state of charge in 0.01 %, sim_pack_wanted_mA what the
   source asks for before the switches.

   Balancing: each cell the firmware's balance mask selects (bit i for cell i + 1) loses
   sim_pack_set_balance_mA's current every millisecond, 50 mA until set. The 50 mA is an
   assumption: the board's balance resistor value is not known.

   The curve: sim_pack_set_curve gives every cell the curve of points points, state of charge
   soc_ppm[k] (millionths, 0 to 1000000) and open-circuit voltage mV[k] (2000 to 4500), both
   strictly increasing, and a series resistance of uohm micro-ohms (above 0). Between points
   the voltage is a straight line; beyond the ends it goes on with the end segments' slopes.
   Each cell keeps its state of charge, so its voltage moves to the new curve. points 0 puts
   back the built-in curve and 1 mOhm. Returns 0, or -1 (nothing changed) for a curve outside
   those rules or with more than SIM_CURVE_POINTS_MAX points. The curve belongs to the pack,
   as its charge does: it stays across sim_boot, and the scenario runner puts the built-in one
   back at the start of each run. */
#define SIM_CURVE_POINTS_MAX 64
int sim_pack_set_curve(int points, const int32_t soc_ppm[], const int16_t mV[], int32_t uohm);
void sim_pack_physics(int on);
void sim_pack_set_capacity_mAh(uint32_t mAh);
void sim_pack_set_soc(int32_t hundredths);
void sim_pack_set_imbalance(int32_t mV);
void sim_pack_set_charger(int32_t cvl_mV, int32_t limit_mA);
void sim_pack_set_discharger(int32_t limit_mA);
void sim_pack_set_balance_mA(int32_t mA);
/* Works the voltages and the current out now rather than at the next millisecond. */
void sim_pack_update(void);
int32_t sim_pack_soc(void);
uint32_t sim_pack_capacity_mAh(void);
int32_t sim_pack_wanted_mA(void);

/* ---- What the firmware measured (fw_readers.c), read from its named globals ---- */

/* compensated_cell_voltages[i], the cell voltages the firmware publishes and balances on, mV. */
uint16_t fw_cell_mV(int i);
/* measurement_current, mA, positive is charge (truncated toward 0). */
int32_t fw_current_mA(void);
/* temperature_readings[i] less 2730 (the firmware keeps 0.1 K), so 0.1 C. */
int16_t fw_temp_dC(int i);
/* independent_pack_voltage, mV (the ADC's own pack voltage input). */
int32_t fw_pack_mV(void);
/* afe_calibration_ready, current_adc_gain and the zero at 0x200000CC (g_200000CC, which no
   at comment names otherwise): the measuring chip calibration of spi_afe.c. */
int fw_afe_ready(void);
float fw_afe_gain(void);
uint16_t fw_afe_zero(void);
/* afe_balance_mask, the cells the firmware balances. */
uint16_t fw_balance_mask(void);
/* measurement_cell_count. */
int fw_cell_count(void);

/* ---- Registers (memory.c) ----

   A peripheral or system control register by address, as the firmware sees it. Aborts for
   an address outside those ranges. */
volatile uint32_t *sim_reg(uint32_t addr);

#endif
