/*
 * Minimal stand-in for the munit.h used by boot.dev's C course.
 * Supports: munit_case, munit_test, munit_null_test, munit_suite,
 * munit_suite_main, and the common munit_assert_* macros.
 */
#ifndef MUNIT_SHIM_H
#define MUNIT_SHIM_H

#include <stdio.h>
#include <string.h>

typedef int (*munit_test_fn)(void);

typedef struct {
    const char *name;
    munit_test_fn fn;
} MunitTest;

typedef struct {
    const char *name;
    MunitTest *tests;
} MunitSuite;

#define munit_case(mode, name, ...) \
    static int name(void) { __VA_ARGS__ return 0; }

#define munit_test(name, fn) { name, fn }
#define munit_null_test { NULL, NULL }
#define munit_suite(name, tests) { name, tests }

#define MUNIT_FAIL_(fmt, ...)                                              \
    do {                                                                   \
        fprintf(stderr, "%s:%d: assertion failed: " fmt "\n",              \
                __FILE__, __LINE__, __VA_ARGS__);                          \
        return 1;                                                          \
    } while (0)

#define munit_assert_int(a, op, b, msg)                                    \
    do {                                                                   \
        long long munit_a_ = (long long)(a);                               \
        long long munit_b_ = (long long)(b);                               \
        if (!(munit_a_ op munit_b_))                                       \
            MUNIT_FAIL_("%s %s %s (%lld %s %lld): %s", #a, #op, #b,       \
                        munit_a_, #op, munit_b_, msg);                     \
    } while (0)

#define munit_assert_double(a, op, b, msg)                                 \
    do {                                                                   \
        double munit_a_ = (double)(a);                                     \
        double munit_b_ = (double)(b);                                     \
        if (!(munit_a_ op munit_b_))                                       \
            MUNIT_FAIL_("%s %s %s (%g %s %g): %s", #a, #op, #b,           \
                        munit_a_, #op, munit_b_, msg);                     \
    } while (0)

#define munit_assert_string_equal(a, b, msg)                               \
    do {                                                                   \
        const char *munit_a_ = (a);                                        \
        const char *munit_b_ = (b);                                        \
        if (munit_a_ == NULL || munit_b_ == NULL ||                        \
            strcmp(munit_a_, munit_b_) != 0)                               \
            MUNIT_FAIL_("string %s == %s (\"%s\" == \"%s\"): %s", #a, #b,  \
                        munit_a_ ? munit_a_ : "(null)",                    \
                        munit_b_ ? munit_b_ : "(null)", msg);              \
    } while (0)

#define munit_assert_true(expr, msg)                                       \
    do {                                                                   \
        if (!(expr)) MUNIT_FAIL_("%s is not true: %s", #expr, msg);        \
    } while (0)

#define munit_assert_false(expr, msg)                                      \
    do {                                                                   \
        if (expr) MUNIT_FAIL_("%s is not false: %s", #expr, msg);          \
    } while (0)

#define munit_assert_ptr_equal(a, b, msg)                                  \
    do {                                                                   \
        const void *munit_a_ = (const void *)(a);                          \
        const void *munit_b_ = (const void *)(b);                          \
        if (munit_a_ != munit_b_)                                          \
            MUNIT_FAIL_("%s == %s (%p == %p): %s", #a, #b,                 \
                        munit_a_, munit_b_, msg);                          \
    } while (0)

#define munit_assert_ptr_not_equal(a, b, msg)                              \
    do {                                                                   \
        const void *munit_a_ = (const void *)(a);                          \
        const void *munit_b_ = (const void *)(b);                          \
        if (munit_a_ == munit_b_)                                          \
            MUNIT_FAIL_("%s != %s (%p != %p): %s", #a, #b,                 \
                        munit_a_, munit_b_, msg);                          \
    } while (0)

#define munit_assert_null(p, msg)                                          \
    do {                                                                   \
        if ((p) != NULL) MUNIT_FAIL_("%s is not NULL: %s", #p, msg);       \
    } while (0)

#define munit_assert_not_null(p, msg)                                      \
    do {                                                                   \
        if ((p) == NULL) MUNIT_FAIL_("%s is NULL: %s", #p, msg);           \
    } while (0)

static int munit_suite_main(MunitSuite *suite, void *data, int argc,
                            char **argv) {
    (void)data;
    (void)argc;
    (void)argv;
    int passed = 0;
    int total = 0;
    for (MunitTest *t = suite->tests; t->name != NULL; t++) {
        total++;
        int failed = t->fn();
        printf("%s%s [ %s ]\n", suite->name, t->name, failed ? "FAIL" : "OK");
        if (!failed) {
            passed++;
        }
    }
    printf("%d of %d tests passed\n", passed, total);
    return passed == total ? 0 : 1;
}

#endif
