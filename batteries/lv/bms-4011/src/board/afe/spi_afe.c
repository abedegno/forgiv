/* opts: --cpu Cortex-M3 -O1 --loose_implicit_cast -DSTM32F10X_CL -I{root}/lib/stdperiph35/Libraries/STM32F10x_StdPeriph_Driver/inc -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/CoreSupport -I{root}/lib/stdperiph35/Libraries/CMSIS/CM3/DeviceSupport/ST/STM32F10x */
/* at: afe_spi_set_baud_divider 0x08024024, afe_measurement_task 0x0802403C, afe_state 0x20000629, afe_divider 0x2000062A, afe_failures 0x2000062B, afe_balance_hold 0x200000D6, afe_cell_index 0x2000009A, afe_ready 0x200000DA, measurement_cell_count 0x20000190, task_heartbeat_ticks 0x20000C2C, pb5_output_state 0x20000063, update_mode 0x200000E7, update_comm_hold 0x200000E4, control_scheduler_words 0x2000AB5C, afe_initialize 0x08027F86, afe_read_cells 0x08028094, afe_schedule_balancing 0x08028292, afe_store_readings 0x08028428, afe_apply_config 0x08028192, os_flags_pend 0x08034C24 */
/* I follow the AFE task here. 4009 moved the AFE register access, cell reads and balancing
   to a separate driver; this unit keeps the SPI clock helper and the task that sequences the
   driver: thirteen idle cycles, one initialisation attempt, then cell reads, temperatures,
   balancing and an indicator update every eleventh cycle. Five failures restart it.
   name: I use a descriptive subsystem filename, not a recovered original filename. */
#include "../../include/ghidra_types.h"
#include "stm32f10x_spi.h"
uint os_flags_pend(ushort);
int afe_initialize(void);
int afe_read_cells(void);
void afe_schedule_balancing(void);
void afe_store_readings(void);
int afe_apply_config(void);
extern ushort afe_balance_hold;
extern uchar afe_cell_index, afe_ready, measurement_cell_count;
extern ushort task_heartbeat_ticks[], control_scheduler_words[];

/* Replaces SPI1 CR1 baud divider bits 3..5 then enables SPI.
   I retain the CR1 read/write order and pass the constant enable value directly. */
void afe_spi_set_baud_divider(int baud_divider) {

    *(volatile ushort *)0x40013000 = *(volatile ushort *)0x40013000 & ~0x38;
    *(volatile ushort *)0x40013000 = *(volatile ushort *)0x40013000 | baud_divider;
    SPI_Cmd((SPI_TypeDef *)0x40013000, (FunctionalState)1);
}

uchar afe_state = 0;
uchar afe_divider = 0;
uchar afe_failures = 0;

extern uchar pb5_output_state, update_mode, update_comm_hold;

/* Runs the AFE driver sequence each scheduler cycle. With PB5 high it pauses during an
   update, because the external flash shares SPI1. */
void afe_measurement_task(void) {
    while (1) {
        os_flags_pend(0);
        if (++afe_cell_index >= measurement_cell_count) {
            if (afe_balance_hold == 0)
                afe_cell_index = 0;
            else
                afe_cell_index = measurement_cell_count - 1;
        }
        if (afe_state <= 12) {
            afe_state++;
        } else if (afe_state == 13) {
            afe_state = 14;
            if (afe_initialize() == 1)
                afe_state = 0;
            else
                afe_ready = 1;
        } else if (pb5_output_state == 0 || (update_mode != 1 && update_comm_hold != 1)) {
            if (afe_balance_hold == 0) {
                if (afe_read_cells() != 0)
                    afe_failures++;
                else
                    afe_failures = 0;
            }
            afe_schedule_balancing();
            afe_store_readings();
            if (afe_divider++ >= 10) {
                afe_divider = 0;
                if (afe_apply_config() != 0)
                    afe_failures++;
                else
                    afe_failures = 0;
            }
            if (afe_failures >= 5) {
                afe_failures = 0;
                afe_ready = 0;
                afe_state = 0;
            }
        }
        task_heartbeat_ticks[1] = 0;
        control_scheduler_words[16] = 0;
        control_scheduler_words[15] = 20;
    }
}
