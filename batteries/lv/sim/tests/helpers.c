/* helpers.c: the C test runner. Each test binary links the firmware, whose main is renamed
   fw_main at object level, so this main is the test binary's own. */
#include <stdio.h>
#include <stdlib.h>
#include <fcntl.h>
#include <sys/resource.h>
#include <sys/wait.h>
#include <unistd.h>
#include "helpers.h"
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

int main(void) {
    int failed = 0;
    for (int i = 0; i < test_count; i++) {
        failures_in_test = 0;
        tests[i].fn();
        printf("%s %s\n", failures_in_test ? "FAIL" : "ok  ", tests[i].name);
        failed += failures_in_test != 0;
    }
    printf("%d of %d tests passed (firmware %d)\n", test_count - failed, test_count,
           SIM_FW_VERSION);
    return failed != 0;
}
