/* test_runtime.c: the memory image at the real addresses and armcc's arithmetic results.
   Built once per firmware version, linked with the firmware. */
#include <math.h>
#include <fcntl.h>
#include <signal.h>
#include <stdint.h>
#include <string.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "bms_peer_types.h"
#include "protocol_params.h"
#include "helpers.h"
#include "memory.h"
#include "testmain.h"

/* OSUnMapTbl is a table of ushorts here. Entries 1 to 15 are uC/OS-II's standard values; the
   scheduler never reads entry 0, which the start-up data sets to 0xFF. Addresses are from the at
   comments in rtos/os_core.c. */
#if SIM_FW_VERSION == 3020
#define OS_UNMAP_TBL_AT 0x200005E2u
#else
#define OS_UNMAP_TBL_AT 0x200005FAu
#endif
extern ushort OSUnMapTbl[];
static const ushort OSUnMapTbl_expected[16] = {0xFF, 0, 1, 0, 2, 0, 1, 0,
                                               3,    0, 1, 0, 2, 0, 1, 0};

/* RAM globals with C initial values that no initial_ram_* array covers. */
extern uint SystemCoreClock;
extern ushort peer_charge_ramp_ticks, soc_correction_interval;
extern uchar uart4_rx_state;
#if SIM_FW_VERSION == 3022
extern uchar heating_soc_reference;
#endif

/* Two of the globals that sit below the alignment GCC gives them (build/<v>/misaligned.tsv). */
extern BmsPeerRecord protocol_pack[7];
extern ProtocolParams protocol_pending[7];
_Static_assert(sizeof(BmsPeerRecord) * 7 == 1015, "BmsPeerRecord is not packed");
_Static_assert(sizeof(ProtocolParams) * 7 == 798, "ProtocolParams is not packed");

TEST(idiv_by_zero_is_zero)      { volatile int z = 0; CHECK_EQ(7 / z, 0); CHECK_EQ(7u % (unsigned)z, 0u); }
/* The conversion tests below are for the armel build. In the native 32-bit x86 build (README,
   "The native 32-bit x86 build") the compiler's own out-of-range conversions give x86's results,
   which no flag changes; there a run is checked instead with a build that traps on any of them. */
#if defined(__arm__)
TEST(f2iz_saturates)            { volatile float f = 3.0e10f; CHECK_EQ((int)f, 0x7FFFFFFF); f = -3.0e10f; CHECK_EQ((int)f, (int)0x80000000); }
TEST(f2uiz_negative_is_zero)    { volatile float f = -5.0f; CHECK_EQ((unsigned)f, 0u); }
#endif
TEST(char_is_unsigned)          { char c = (char)0xF0; CHECK(c > 0); }
TEST(initial_ram_is_loaded)     { sim_memory_init(); CHECK_EQ(memcmp(sim_ram(OS_UNMAP_TBL_AT), OSUnMapTbl_expected, 16), 0); }

TEST(division_by_zero_other_forms) {
    volatile int z = 0;
    volatile unsigned uz = 0;
    volatile long long lz = 0;
    volatile unsigned long long ulz = 0;
    CHECK_EQ(-7 / z, 0);
    CHECK_EQ(7 % z, 0);
    CHECK_EQ(7u / uz, 0u);
    CHECK_EQ(7LL / lz, 0);
    CHECK_EQ(-7LL / lz, 0);
    CHECK_EQ(7LL % lz, 0);
    CHECK_EQ(7ULL / ulz, 0);
    CHECK_EQ(7ULL % ulz, 0);
    CHECK_EQ(100 / (z + 7), 14); /* ordinary division still works */
}

#if defined(__arm__)
TEST(conversions_saturate_as_armcc) {
    volatile float f;
    volatile double d;
    f = 5.0e9f; CHECK_EQ((unsigned)f, 0xFFFFFFFFu);
    f = NAN; CHECK_EQ((int)f, 0); CHECK_EQ((unsigned)f, 0u);
    f = -2.75f; CHECK_EQ((int)f, -2);
    f = 2.75f; CHECK_EQ((unsigned)f, 2u);
    d = 3.0e10; CHECK_EQ((int)d, 0x7FFFFFFF);
    d = -3.0e10; CHECK_EQ((int)d, (int)0x80000000);
    d = 5.0e9; CHECK_EQ((unsigned)d, 0xFFFFFFFFu);
    d = -5.0; CHECK_EQ((unsigned)d, 0u);
    d = NAN; CHECK_EQ((int)d, 0); CHECK_EQ((unsigned)d, 0u);
    d = -2.75; CHECK_EQ((int)d, -2);
    d = 4294967295.0; CHECK_EQ((unsigned)d, 0xFFFFFFFFu);
}
#endif

TEST(os_unmap_table_is_the_full_scheduler_table) {
    CHECK_EQ(sim_memory_init(), 0);
    CHECK_EQ((uintptr_t)OSUnMapTbl, OS_UNMAP_TBL_AT);
    CHECK_EQ(memcmp(sim_ram(OS_UNMAP_TBL_AT), OSUnMapTbl_expected, sizeof OSUnMapTbl_expected), 0);
    for (int i = 1; i < 16; i++)
        CHECK_EQ(OSUnMapTbl[i], OSUnMapTbl_expected[i]);
}

TEST(every_initial_ram_array_is_at_its_address) {
    CHECK_EQ(sim_memory_init(), 0);
    CHECK_EQ(sim_initial_ram_count, 11);
    for (unsigned i = 0; i < sim_initial_ram_count; i++) {
        const struct sim_copy *c = &sim_initial_ram[i];
        CHECK_RANGE(c->dest, SIM_RAM_BASE, SIM_RAM_BASE + SIM_RAM_SIZE - c->size);
        CHECK_EQ(memcmp(sim_ram(c->dest), c->src, c->size), 0);
    }
}

TEST(c_initial_values_survive_memory_init) {
    CHECK_EQ(sim_memory_init(), 0);
    CHECK_EQ((uintptr_t)&SystemCoreClock, 0x2000000Cu);
    CHECK_EQ(SystemCoreClock, 72000000);
    CHECK_EQ(peer_charge_ramp_ticks, 600);
    CHECK_EQ(soc_correction_interval, 1800);
    CHECK_EQ(uart4_rx_state, 1);
#if SIM_FW_VERSION == 3022
    CHECK_EQ(heating_soc_reference, 100);
#endif
}

TEST(sim_ram_and_sim_reg_point_at_the_real_addresses) {
    CHECK_EQ((uintptr_t)sim_ram(0x20000000), 0x20000000u);
    CHECK_EQ((uintptr_t)sim_ram(0x2000FFFF), 0x2000FFFFu);
    volatile uint32_t *r = sim_reg(0x40011010);
    CHECK_EQ((uintptr_t)r, 0x40011010u);
    *r = 0x1234u;
    CHECK_EQ(*(volatile uint32_t *)0x40011010, 0x1234u);
    *r = 0;
    r = sim_reg(0xE000ED04);
    CHECK_EQ((uintptr_t)r, 0xE000ED04u);
    CHECK_EQ((uintptr_t)sim_reg(0x4002FFFC), 0x4002FFFCu);
    CHECK_EQ((uintptr_t)sim_reg(0xE000EFFC), 0xE000EFFCu);
}

/* Runs one call in a child process and returns the signal that ended it, or 0. The child's
   message and core file are not wanted. */
static int dies_with(void (*fn)(uint32_t), uint32_t addr) {
    pid_t pid = fork();
    if (pid == 0) {
        struct rlimit none = {0, 0};
        setrlimit(RLIMIT_CORE, &none);
        int null = open("/dev/null", O_WRONLY);
        if (null >= 0)
            dup2(null, 2);
        fn(addr);
        _exit(0);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFSIGNALED(status) ? WTERMSIG(status) : 0;
}
static void call_sim_ram(uint32_t addr) { (void)sim_ram(addr); }
static void call_sim_reg(uint32_t addr) { (void)sim_reg(addr); }

TEST(addresses_outside_the_ranges_abort) {
    CHECK_EQ(dies_with(call_sim_ram, 0x1FFFFFFF), SIGABRT);
    CHECK_EQ(dies_with(call_sim_ram, 0x20010000), SIGABRT);
    CHECK_EQ(dies_with(call_sim_ram, 0x40000000), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0x20000000), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0x3FFFFFFC), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0x40030000), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0xE000DFFC), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0xE000F000), SIGABRT);
    CHECK_EQ(dies_with(call_sim_reg, 0x40000000), 0);
}

TEST(misaligned_protocol_records_work_through_their_own_types) {
    CHECK((uintptr_t)protocol_pack % 4 != 0);
    CHECK((uintptr_t)protocol_pending % 4 != 0);
    for (int i = 0; i < 7; i++) {
        BmsPeerRecord *p = &protocol_pack[i];
        p->reply_seen = (ushort)(0xA500 + i);
        p->pack_current = -100000 - i;
        p->full_capacity = 0x12345678u + i;
        p->remaining_capacity = 0x0BADF00Du ^ i;
        p->cell_voltages[15] = (ushort)(3300 + i);
        p->soc_voltage_hold = (uchar)i;
        BmsPeerRecord copy = *p;
        CHECK_EQ(copy.pack_current, -100000 - i);
        CHECK_EQ(copy.full_capacity, 0x12345678u + i);
        copy.pack_current += 1;
        copy.cycle_count = (ushort)(700 + i);
        protocol_pack[i] = copy;
        CHECK_EQ(memcmp(&protocol_pack[i], &copy, sizeof copy), 0);
        CHECK_EQ(protocol_pack[i].pack_current, -99999 - i);
        CHECK_EQ(protocol_pack[i].remaining_capacity, 0x0BADF00Du ^ i);
        CHECK_EQ(protocol_pack[i].cell_voltages[15], 3300 + i);
        CHECK_EQ(protocol_pack[i].cycle_count, 700 + i);

        ProtocolParams *q = &protocol_pending[i];
        q->flags = 0xDEADBEEFu - i;
        q->spare = 0x01020304u + i;
        q->x8 = (ushort)(0x1111 * i);
        q->xE = (ushort)(0xFFFF - i);
        q->pad[97] = (uchar)(0x80 + i);
        ProtocolParams pending = *q;
        CHECK_EQ(pending.flags, 0xDEADBEEFu - i);
        pending.spare ^= 0xFFFFFFFFu;
        protocol_pending[i] = pending;
        CHECK_EQ(memcmp(&protocol_pending[i], &pending, sizeof pending), 0);
        CHECK_EQ(protocol_pending[i].flags, 0xDEADBEEFu - i);
        CHECK_EQ(protocol_pending[i].spare, ~(0x01020304u + i));
        CHECK_EQ(protocol_pending[i].xE, 0xFFFF - i);
        CHECK_EQ(protocol_pending[i].pad[97], 0x80 + i);
    }
    memset(protocol_pack, 0, sizeof(BmsPeerRecord) * 7);
    memset(protocol_pending, 0, sizeof(ProtocolParams) * 7);
}
