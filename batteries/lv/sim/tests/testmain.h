/* testmain.h: the C tests' checks and runner. TEST(name) { ... } registers a test; helpers.c
   holds main, which runs every registered test and exits 1 if any check failed. */
#ifndef TESTMAIN_H
#define TESTMAIN_H
void sim_test_register(const char *name, void (*fn)(void));
void sim_test_fail(const char *file, int line, const char *what, long long a, long long b);
#define TEST(name) \
    static void test_##name(void); \
    __attribute__((constructor)) static void reg_##name(void) { sim_test_register(#name, test_##name); } \
    static void test_##name(void)
#define CHECK(c) do { if (!(c)) sim_test_fail(__FILE__, __LINE__, #c, 0, 0); } while (0)
#define CHECK_EQ(a, b) do { long long a_ = (long long)(a), b_ = (long long)(b); \
    if (a_ != b_) sim_test_fail(__FILE__, __LINE__, #a " == " #b, a_, b_); } while (0)
void sim_test_fail_range(const char *file, int line, const char *what, long long v, long long lo,
                         long long hi);
#define CHECK_RANGE(v, lo, hi) do { long long v_ = (long long)(v), lo_ = (long long)(lo), \
    hi_ = (long long)(hi); \
    if (v_ < lo_ || v_ > hi_) \
        sim_test_fail_range(__FILE__, __LINE__, #v " in [" #lo ", " #hi "]", v_, lo_, hi_); \
    } while (0)
#endif
