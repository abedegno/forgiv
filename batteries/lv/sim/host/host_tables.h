/* host_tables.h: the tables tools/gen_host_tables.py writes into build/<version>/host_tables.c
   from the firmware objects and the code addresses in the at comments. */
#ifndef SIM_HOST_TABLES_H
#define SIM_HOST_TABLES_H
#include <stdint.h>

/* One firmware function and its code address on the battery (without the Thumb bit). In
   address order; sim_code_address (clock.h) searches it. */
struct sim_code_entry {
    uint32_t addr;
    void *fn;
};
extern const struct sim_code_entry sim_code_table[];
extern const unsigned sim_code_table_count;

/* The code address of usb_host_task, the task the simulator replaces with its idle task. */
extern const uint32_t sim_usb_host_task_addr;

/* Every global variable the firmware objects define, with its size. Most sit in RAM at their
   at comment address; sim_boot also resets the few that have no at comment and so live in
   the host's own data. */
struct sim_data_entry {
    void *addr;
    uint32_t size;
};
extern const struct sim_data_entry sim_fw_data_table[];
extern const unsigned sim_fw_data_table_count;

#endif
