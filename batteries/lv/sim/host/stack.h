/* stack.h: a stack of paralleled packs, each running its own copy of the firmware, in one
   process (stack.c).

   On the battery each pack has its own BMS board. One of them, the master at pack address 0,
   answers the inverter for the whole stack and polls the others over USART1, the pack-to-pack
   RS485 link (register_protocol.c). Here every pack is a full firmware instance with its own
   RAM, registers, peripheral models, pack model, EEPROM and tasks. They share the firmware's
   fixed address ranges by taking turns: sim_stack_select puts one pack's memory in place
   (stack.c says how), and sim_stack_run_ms moves every pack on one battery millisecond at a
   time, in pack order. Everything in sim.h then works on the selected pack: its pins, its
   pack model, its EEPROM, its USARTs. Only pack 0's USART3 is the inverter port, as only the
   master answers the inverter; the USART1 of every pack is on one simulated bus.

   A pack's address comes from PB12 to PB15 (runtime_read_pack_address, runtime.c:244-270):
   PB12 low gives 1, PB13 low 2, PB14 low 3, PB15 low 4, and with all four high (their pull-ups)
   the pack is 0. sim_stack_create drives pack n's pin low, so pack n has address n. Five
   addresses can be expressed, so a stack has at most five packs. */
#ifndef SIM_STACK_H
#define SIM_STACK_H
#include <stdint.h>
#include "sim.h"

#define SIM_STACK_MAX 5

/* Makes a stack of packs (2 to 5) out of the one simulated battery there is now: each pack
   starts as a copy of it, so whatever was set before (fast paths, pack model, pins) holds for
   every pack, and then gets its address pin. Call it before any boot, with no EEPROM file
   open (sim_eeprom_open(NULL)); then select each pack to set it up and open its EEPROM, and
   boot them with sim_stack_boot. Pack 0 is selected on return. Aborts for a bad count or a
   stack that exists already. */
void sim_stack_create(int packs);

/* Ends the stack: pack 0 stays as the one battery, selected. Boot it again before running it
   with sim_run_ms. */
void sim_stack_destroy(void);

/* The number of packs, or 0 without a stack. */
int sim_stack_packs(void);

/* Puts pack n in place, so the calls in sim.h work on it. */
void sim_stack_select(int pack);
int sim_stack_selected(void);

/* Boots every pack that runs at battery time start_ms (sim_clock_init and sim_boot for each).
   Pack 0 is selected on return. */
void sim_stack_boot(int version, uint64_t start_ms);

/* Moves every running pack on ms milliseconds, one millisecond at a time in pack order (README,
   "Stacks"). sim_run_ms must not be used while the stack exists. A pack whose firmware resets
   is booted again at the same battery time before its next millisecond. The pack selected
   before the call is selected after it. */
void sim_stack_run_ms(uint64_t ms);

/* The stack's battery time: every running pack is at this millisecond between runs. */
uint64_t sim_stack_now_ms(void);

/* Connects pack n to the others (on, the default) or leaves it on its own (off). Connected, its
   USART1 is on the bus and its terminals are joined to theirs (ADC index 8 reads the bus, and
   with sim_stack_physics it takes its share of the inverter's current). On its own, its
   bytes reach no other pack and theirs do not reach it, its terminals read its own voltage,
   and it carries none of the stack's current. */
void sim_stack_connect(int pack, int on);
/* 1 while pack n is connected to the others, 0 while it is on its own. */
int sim_stack_connected(int pack);

/* Puts pack n on the pack-to-pack link (on, the default) or takes it off (off), as plugging or
   pulling its RS485 cable: off, its bytes reach no other pack and theirs do not reach it, while
   its terminals stay joined to the others' as sim_stack_connect has them. */
void sim_stack_comms(int pack, int on);
/* 1 while pack n is on the pack-to-pack link, 0 while it is off. */
int sim_stack_talking(int pack);

/* Switches pack n off for good: its firmware runs no more, it sends nothing and carries no
   current. */
void sim_stack_stop(int pack);
int sim_stack_running(int pack);

/* How often pack n's firmware has reset since sim_stack_boot. */
unsigned sim_stack_resets(int pack);

/* The bus: bytes put on it, and bytes that met another pack's byte on the line (each of the
   two is counted). */
struct sim_stack_bus_stats {
    uint64_t bytes;
    uint64_t collided;
};
const struct sim_stack_bus_stats *sim_stack_bus_stats(void);

/* The inverter on the stack, with each pack's physics on (sim_pack_physics): the current the
   inverter puts in or takes out splits between the packs as on a common bus (stack.c says
   how). These take the place of sim_pack_set_current, sim_pack_set_charger and
   sim_pack_set_discharger, which work on one pack. The charger and discharger read HR26 and
   HR27 from pack 0's register bank, as an inverter reads them from the master. Off until
   sim_stack_physics(1); while off, each pack's own source in pack_model.c applies. */
void sim_stack_physics(int on);
void sim_stack_set_current(int32_t mA);
void sim_stack_set_charger(int32_t cvl_mV, int32_t limit_mA);
void sim_stack_set_discharger(int32_t limit_mA);

/* What an inverter on the stack's terminals sees, from what each pack showed at the end of its
   last step, without selecting a pack: *mV the bus voltage (the mean terminal voltage of the
   running, connected packs with a switch closed; pack 0's own with none), *mA the current all
   the running packs carry, positive to charge, and *closed how many packs made up *mV. */
void sim_stack_terminal(int32_t *mV, int32_t *mA, int *closed);

#endif
