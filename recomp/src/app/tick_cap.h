/* ijim_v2 — [maxTicksHO338] SIMULATED-TICK EXIT CAP: pure operand law +
 * pure boundary predicate.
 *
 * WHY THIS HEADER EXISTS (and why the logic is NOT inline in main.c):
 *   The cap makes exactly TWO decisions, and both are pure integer logic:
 *     (1) is this argv token ours, and if so is the operand LEGAL?
 *     (2) has a given simulated tick reached a given cap?
 *   Lifting them out of the composition root lets ctest PROVE the boundary
 *   arithmetic with ZERO BOOTS (tests/test_tick_cap.c), while main.c keeps the
 *   only thing that actually needs a boot to prove: WHERE the check is placed.
 *   Splitting that way is deliberate — the risky half is the arithmetic (an
 *   off-by-one silently moves every leg), the boot-provable half is placement.
 *
 * SIMULATED-CLOCK LAW (docs/LAYERING.md; AGENTS §3.3):
 *   The operand is a count of GUEST TICKS, compared against ijim_clock_now(),
 *   the sole source of guest-visible time. NO HOST WALL-CLOCK PARTICIPATES IN
 *   ANY DECISION IN THIS FILE. Two legs capped at the same N therefore stop at
 *   the same tick on any host, under any load, whatever IM_LEG_WALL_SECS says.
 *   This is the whole point of the instrument: the existing wall watchdog
 *   (scripts/exec_lane/boot_leg.sh IM_LEG_WALL_SECS) is a HOST-TIME hammer —
 *   its rc (143/124) and even its stream length depend on host speed and on a
 *   TERM-vs-KILL race (docs/hotelBreachIJ327_impl_2026-11-25.md discloses the
 *   124-vs-143 race). A tick cap is a SIMULATED-TIME scalpel.
 *
 * rc=50 MAX-TICKS-CLEAN — SUBSTRATE-LOCAL, DECLARED:
 *   This is NOT the campaign's rc vocabulary. It does not mean 42 (named
 *   FRONTIER), 44 (step-budget CLEAN-CAP) or 45 (all-idle frontier): those
 *   name properties of the WORLD. rc=50 names a property of the OPERATOR —
 *   "you told me to stop at tick N and I stopped there". It is honest (the
 *   stop really happened at the cap) and non-anomalous (NOT the 124/137
 *   WATCHDOG-FIRE class), but it is NOT a bank-grade green terminal either:
 *   a capped stream is a PREFIX, not a horizon. Verified free before claiming:
 *   main.c already occupies 0,2,3,5,42,43,44,45,46,47,48,49 and `rg
 *   'rc=50|exit\(50\)'` returned zero hits across src/, tests/ and scripts/.
 *
 * ZERO-KNOB DIRECT CURE (AGENTS §3.4): no getenv() sentinel lives here. The
 * flag's ABSENCE is the off switch, and absence is proven byte-identical by
 * leg, not asserted.
 */
#ifndef IJIM_V2_APP_TICK_CAP_H
#define IJIM_V2_APP_TICK_CAP_H

#include <stdint.h>
#include <string.h>

/* The argv token this instrument owns. Operand form mirrors [ie13] --steps=N
 * (src/app/main.c argv loop) so the two caps read alike at a leg call site. */
#define IJIM_MAX_TICKS_FLAG "--max-ticks="

/* Substrate-local terminal class for a cap hit. See rc note in the header. */
#define IJIM_MAX_TICKS_RC 50

/* Sentinel meaning "cap DISABLED". 0 is the natural choice because the
 * simulated clock starts at 0, so 0 can never be a reachable cap; it is also
 * rejected as an OPERAND (see parse) so a typo'd `--max-ticks=0` can never
 * silently mean "run forever" nor "stop immediately". */
#define IJIM_MAX_TICKS_OFF 0ull

typedef enum {
    IJIM_TICKCAP_NOT_MINE = 0,  /* token is not --max-ticks=... : caller continues */
    IJIM_TICKCAP_OK       = 1,  /* ours and legal; *out holds the cap               */
    IJIM_TICKCAP_BAD      = -1  /* ours but ILLEGAL: caller must refuse LOUDLY      */
} ijim_tickcap_parse_t;

/* ---- (1) OPERAND LAW -----------------------------------------------------
 * Strict decimal: ASCII digits ONLY, non-empty, no sign, no whitespace, no
 * 0x/hex, no trailing junk, no overflow, and NOT zero.
 *
 * Why so strict: this operand decides when a two-hour leg dies. A permissive
 * parser (e.g. bare sscanf("%llu")) silently accepts "12M" as 12 and silently
 * accepts a leading "-" as a wrapped huge value — both turn a typo into a leg
 * that appears to run "forever" or stops 12 ticks in. Every rejection here is
 * a LOUD usage error at the caller (rc=2, nothing booted), which is the same
 * class the existing argv loop already uses for unknown flags. */
static inline ijim_tickcap_parse_t ijim_tick_cap_parse(const char *arg,
                                                     uint64_t *out) {
    const size_t flen = sizeof(IJIM_MAX_TICKS_FLAG) - 1;
    if (arg == NULL || strncmp(arg, IJIM_MAX_TICKS_FLAG, flen) != 0)
        return IJIM_TICKCAP_NOT_MINE;
    if (out == NULL) return IJIM_TICKCAP_BAD;

    const char *p = arg + flen;
    if (*p == '\0') return IJIM_TICKCAP_BAD;          /* "--max-ticks="     */

    uint64_t v = 0ull;
    for (const char *q = p; *q != '\0'; q++) {
        if (*q < '0' || *q > '9') return IJIM_TICKCAP_BAD;   /* sign/space/hex/junk */
        const uint64_t d = (uint64_t)(*q - '0');
        /* Pre-multiply overflow guard (no UB, no wrap): v*10+d must fit. */
        if (v > (UINT64_MAX - d) / 10ull) return IJIM_TICKCAP_BAD;
        v = v * 10ull + d;
    }
    if (v == IJIM_MAX_TICKS_OFF) return IJIM_TICKCAP_BAD;    /* zero cap: nonsense  */

    *out = v;
    return IJIM_TICKCAP_OK;
}

/* ---- (2) BOUNDARY PREDICATE --------------------------------------------
 * "Has the simulated clock reached the cap?" INCLUSIVE at the boundary:
 * now >= cap fires, so a cap set exactly ON a tick stops AT that tick rather
 * than one batch later. Inclusive is the honest reading of "stop at tick N"
 * and it is what the ctest boundary cases pin (now == cap-1 => NO, now == cap
 * => YES). Disabled cap short-circuits first, so the armed test is free on
 * the hot path when the flag is absent. */
static inline int ijim_tick_cap_hit(uint64_t cap, uint64_t now) {
    return cap != IJIM_MAX_TICKS_OFF && now >= cap;
}

#endif /* IJIM_V2_APP_TICK_CAP_H */
