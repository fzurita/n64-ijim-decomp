/* ijim_v2 — minimal test harness (no external framework). */
#ifndef IJIM_V2_TEST_UTIL_H
#define IJIM_V2_TEST_UTIL_H

#include <stdio.h>

static int g_checks = 0;
static int g_fails  = 0;

#define CHECK(cond, msg) do {                         \
    g_checks++;                                        \
    if (!(cond)) {                                     \
        g_fails++;                                     \
        printf("  FAIL: %s  [%s:%d]\n", msg, __FILE__, __LINE__); \
    } else {                                           \
        printf("  ok:   %s\n", msg);                   \
    }                                                  \
} while (0)

#define TEST_RESULT() do {                             \
    printf("  ---- %d/%d checks passed ----\n",          \
           g_checks - g_fails, g_checks);               \
    return g_fails == 0 ? 0 : 1;                       \
} while (0)

#endif /* IJIM_V2_TEST_UTIL_H */
