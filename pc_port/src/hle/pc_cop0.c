/* pc_cop0.c — COP0 Count/Compare HLE + ASM-body C rewrites (batch 1).
 *
 * Each rewrite below quotes the ASM it replaces (rom_match/rom_build/asm/
 * nonmatchings/**). Batch 1 = the two 3-instruction COP0 accessors:
 *
 *   os_get_count.s:            mfc0 $2, $9 ; jr $31 ; nop
 *   __osSetCompare.s:          mtc0 $4, $11 ; jr $31 ; nop
 *
 * Count law: hardware Count increments at half the CPU clock. We keep a
 * monotonic microsecond clock and scale by the nominal IJM CPU frequency
 * (93.75 MHz, Count = cycles/2) — enough for scheduler/timer consumers,
 * which only ever difference Count values. When the OS HLE lands proper
 * virtual-time scheduling, this becomes the same counter the scheduler
 * reads (single source of guest time).
 *
 * [tick-stage2 W2] virtual Count: when the token layer is linked and
 * IJIM_TICK_TOKEN is on, Count derives from the virtual tick counter
 * (pc_hle_thread.c): counts = ticks * 781250 / ticks_per_field, i.e.
 * 93.75 MHz/2/60 Hz per VI field. A Count read BY THE TOKEN OWNER
 * advances the tick by 1 first, so guest busy-wait loops on Count
 * differences terminate after a deterministic number of iterations
 * (retail loops spin on a hardware counter that always advances).
 * Non-owner reads return the current value without advancing.
 * Token-off / unlinked falls back to the legacy wall clock above.
 * Compare remains a stored shadow (no type-14 timer-interrupt
 * synthesis exists in either mode — pre-existing gap, see
 * TICKSTAGE2 findings R-TT6).
 */
#define _GNU_SOURCE
#include "pc_hle.h"

#include <fenv.h>
#include <stdint.h>
#include <time.h>

#define COP0_SR_RESET_DEFAULT     0x10400001u /* KU/IE + CU1-ish reset pattern */
#define FCSR_RM_MASK              3u

static uint32_t g_compare;
static uint32_t g_fcr31;
static uint32_t g_gp;
static uint32_t g_status = COP0_SR_RESET_DEFAULT;

uint64_t pc_hle_now_us(void)
{
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (uint64_t)ts.tv_sec * 1000000ull + (uint64_t)ts.tv_nsec / 1000ull;
}

extern uint64_t pc_hle_virtual_tick(void) __attribute__((weak));
extern void pc_hle_virtual_tick_bump(void) __attribute__((weak));
extern int pc_hle_token_is_owner(void) __attribute__((weak));
extern int pc_hle_token_enabled(void) __attribute__((weak));
extern int pc_hle_virtual_inject_enabled(void) __attribute__((weak));
extern uint64_t pc_hle_ticks_per_field(void) __attribute__((weak));

#define N64_COUNT_PER_FIELD       781250ull /* 93.75 MHz / 2 / 60 Hz */
#define N64_COUNT_PER_US_NUM      46875ull  /* 93.75 MHz / 2 = 46.875 counts/us */
#define N64_COUNT_PER_US_DEN      1000ull

typedef enum FcsrRoundMode {
    FCSR_RM_NEAREST   = 0,
    FCSR_RM_ZERO      = 1,
    FCSR_RM_PLUS_INF  = 2,
    FCSR_RM_MINUS_INF = 3
} FcsrRoundMode;

uint32_t pc_hle_count(void)
{
    /* [tick-stage2] virtual Count (see header). Opt-in via IJIM_VIRTUAL_INJECT=1. */
    if (pc_hle_virtual_tick && pc_hle_ticks_per_field &&
        pc_hle_token_enabled && pc_hle_token_enabled() &&
        pc_hle_virtual_inject_enabled && pc_hle_virtual_inject_enabled()) {
        if (pc_hle_token_is_owner && pc_hle_token_is_owner())
            pc_hle_virtual_tick_bump();
        uint64_t tick = pc_hle_virtual_tick();
        uint64_t k = pc_hle_ticks_per_field();
        return (uint32_t)((tick * N64_COUNT_PER_FIELD) / k);
    }
    uint64_t us = pc_hle_now_us();
    return (uint32_t)((us * N64_COUNT_PER_US_NUM) / N64_COUNT_PER_US_DEN);
}

uint32_t pc_hle_status_get(void) {
    return g_status;
}
void pc_hle_status_set(uint32_t value) {
    g_status = value;
}

void pc_hle_set_compare(uint32_t value) {
    g_compare = value;
}
uint32_t pc_hle_get_compare(void) {
    return g_compare;
}

/* --- ASM rewrites (symbol names match the ROM linkage) ------------------- */

/* os_get_count / osGetCount @0x4003D070 — mfc0 $v0, Count */
int os_get_count(void)
{
    return (int)pc_hle_count();
}
#ifndef PC_PORT_LUS /* mergeLast8 LUS-link fix: Libultraship provides osGetCount in LUS mode */
int osGetCount(void) __attribute__((alias("os_get_count")));
#endif

/* __osSetCompare — mtc0 $a0, Compare (restored campaign name;
 * pre-restore placeholder was guest_proc1_80042270) */
void __osSetCompare(unsigned int value)
{
    pc_hle_set_compare(value);
}

/* __osSetFpcCsr — cfc1 $v0,$31 ; ctc1 $a0,$31 : returns old FCR31,
 * installs new value (restored name for the 0x80040c40 stub). */
uint32_t __osSetFpcCsr(uint32_t value)
{
    return pc_hle_fcr31_exchange(value);
}

uint32_t pc_hle_fcr31_exchange(uint32_t new_value)
{
    uint32_t old = g_fcr31;
    g_fcr31 = new_value;
    /* FCSR bits 1:0 = rounding mode (matches FE_*). */
    switch ((FcsrRoundMode)(new_value & FCSR_RM_MASK)) {
    case FCSR_RM_NEAREST:
        fesetround(FE_TONEAREST);
        break;
    case FCSR_RM_ZERO:
        fesetround(FE_TOWARDZERO);
        break;
    case FCSR_RM_PLUS_INF:
        fesetround(FE_UPWARD);
        break;
    case FCSR_RM_MINUS_INF:
    default:
        fesetround(FE_DOWNWARD);
        break;
    }
    return old;
}

uint32_t pc_hle_fcr31_peek(void) {
    return g_fcr31;
}

void pc_hle_set_gp(uint32_t value) {
    g_gp = value;
}
uint32_t pc_hle_get_gp(void) {
    return g_gp;
}
