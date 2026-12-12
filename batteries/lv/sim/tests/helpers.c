/* helpers.c: the C test runner. Each test binary links the firmware, whose main is renamed
   fw_main at object level, so this main is the test binary's own. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "clock.h"
#include "helpers.h"
#include "periph.h"
#include "testmain.h"

#define MAX_TESTS 256

static struct { const char *name; void (*fn)(void); } tests[MAX_TESTS];
static int test_count, failures_in_test;

void sim_test_register(const char *name, void (*fn)(void)) {
    if (test_count == MAX_TESTS) {
        fprintf(stderr, "too many tests\n");
        exit(2);
    }
    tests[test_count].name = name;
    tests[test_count].fn = fn;
    test_count++;
}

void sim_test_fail(const char *file, int line, const char *what, long long a, long long b) {
    fprintf(stderr, "%s:%d: check failed: %s (got %lld and %lld)\n", file, line, what, a, b);
    failures_in_test++;
}

void sim_test_fail_range(const char *file, int line, const char *what, long long v, long long lo,
                         long long hi) {
    fprintf(stderr, "%s:%d: check failed: %s (got %lld, outside %lld to %lld)\n", file, line,
            what, v, lo, hi);
    failures_in_test++;
}

int sim_test_dies(void (*fn)(void)) {
    fflush(NULL);
    pid_t pid = fork();
    if (pid == 0) {
        struct rlimit none = {0, 0};
        setrlimit(RLIMIT_CORE, &none);
        int null = open("/dev/null", O_WRONLY);
        if (null >= 0) {
            dup2(null, 1);
            dup2(null, 2);
        }
        fn();
        _exit(0);
    }
    int status = 0;
    waitpid(pid, &status, 0);
    return WIFSIGNALED(status) ? WTERMSIG(status) : 0;
}

/* Call counting. The test link wraps each function below (--wrap=name), so every call from
   another firmware object, and from the simulator's interrupt table, comes here first. */
static const char *const counted_names[] = {"runtime_timers_tick", "ADC1_2_IRQHandler"};
#define COUNTED (sizeof counted_names / sizeof counted_names[0])
static long long counted[COUNTED];

void (*sim_test_on_ctxsw)(void);
void (*sim_test_in_timers_tick)(void);
static void (*const no_hook)(void);

#define COUNT_VOID_CALLS(index, fn, hook) \
    void __real_##fn(void);               \
    void __wrap_##fn(void);               \
    void __wrap_##fn(void) {              \
        counted[index]++;                 \
        if (hook)                         \
            hook();                       \
        __real_##fn();                    \
    }
COUNT_VOID_CALLS(0, runtime_timers_tick, sim_test_in_timers_tick)
COUNT_VOID_CALLS(1, ADC1_2_IRQHandler, no_hook)

void __real_OSCtxSw(void);
void __wrap_OSCtxSw(void);
void __wrap_OSCtxSw(void) {
    if (sim_test_on_ctxsw)
        sim_test_on_ctxsw();
    __real_OSCtxSw();
}

long long count_calls(const char *name) {
    for (unsigned i = 0; i < COUNTED; i++)
        if (strcmp(name, counted_names[i]) == 0)
            return counted[i];
    fprintf(stderr, "count_calls: %s is not wrapped for counting\n", name);
    abort();
}

static void reset_counts(void) { memset(counted, 0, sizeof counted); }
__attribute__((constructor)) static void count_from_each_boot(void) { sim_on_boot(reset_counts); }

/* SIM_TEST_ONLY=name runs only the tests whose names contain name. */
int main(void) {
    int failed = 0, ran = 0;
    const char *only = getenv("SIM_TEST_ONLY");
    for (int i = 0; i < test_count; i++) {
        if (only && !strstr(tests[i].name, only))
            continue;
        ran++;
        failures_in_test = 0;
        sim_test_on_ctxsw = NULL;
        sim_test_in_timers_tick = NULL;
        sim_eeprom_open(NULL); /* every test starts with a blank EEPROM and no file */
        tests[i].fn();
        printf("%s %s\n", failures_in_test ? "FAIL" : "ok  ", tests[i].name);
        failed += failures_in_test != 0;
    }
    printf("%d of %d tests passed (firmware %d)\n", ran - failed, ran, SIM_FW_VERSION);
    return failed != 0;
}
