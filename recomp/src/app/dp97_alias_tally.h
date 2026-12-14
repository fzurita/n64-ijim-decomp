/* ijim_v2 — [dp97] depthProbeS97 PURE-OBSERVATION alias-key tally.
 *
 * MISSION: make installed intra-body resume alias keys (contPreserveEretS26
 * [cp26], gen/recomp/intra_alias.toml) MEASURABLY consumed-or-not over a whole
 * boot, independently of the capped DFUNC/STEP-HIST printers. This answers
 * "did dispatch ever ROUTE a fresh entry through THIS keyed path" (lookups)
 * versus "did the containing body's injected prologue actually BRANCH on this
 * key" (consumes), which separates attribution (b) dispatch-never-routes from
 * (c) consumption-happened-but-was-never-printed.
 *
 * PURITY LAW (owner brief): header-only pure host bookkeeping. It reads only
 * its own state + caller-supplied values; ZERO writes to guest memory, guest
 * registers, device state, or ijim_resume_target; scheduling decisions never
 * read any field here. The identical code objects are unit-tested synthetically
 * by tests/test_dp97_alias_counters.c (host-level, zero boots).
 *
 * CONSUME-EQUIVALENCE ARGUMENT (mechanical, not heuristic): at the app-entry
 * chokepoint fre_body_enter (src/app/main.c) the written value
 * `ijim_resume_target = entry_pc` executes immediately before
 * ijim_exec_tramp_run(f,...), whose FIRST body call (ijim_exec_tramp.c:113
 * `first(rdram,m)`) runs with NO intervening store; the generated prologue test
 * is `if (ijim_resume_target == 0x<KEY>u)` against the registry-canonical
 * literal (gen/recomp/ijim_game.c). Hence when canon(entry_pc)==KEY AND
 * raw entry_pc==KEY, the branch IS taken — counted as consumes. A hit whose
 * raw form differs from the canonical literal routes through the key but does
 * NOT guarantee the branch; it is tallied separately as raw_form_anomalies.
 */
#ifndef IJIM_V2_DP97_ALIAS_TALLY_H
#define IJIM_V2_DP97_ALIAS_TALLY_H

#include "l2_substrate/mem.h"   /* ijim_ptr_normalize — the ONE engine-wide canonicalizer */

#include <string.h>            /* memset                                                   */

#define DP97_MAX_KEYS 32u       /* installed-key table bound; overflow stays COUNTED        */

typedef struct {
    uint32_t    key;            /* installed interior alias key (registry-canonical form)  */
    const char *name;           /* registry name_at(key); NULL when unnamed                */
    uint64_t    lookups;        /* fresh app-dispatch entries with canon(entry_pc)==key    */
    uint64_t    consumes;       /* subset with raw entry_pc == key literal (see above law) */
    uint64_t    raw_form_anoms; /* keyed-path hits delivered in a non-canonical raw form   */
    uint64_t    post_residual;  /* body returned with resume_target STILL == key: proved   */
                                /* NOT consumed by that body's prologue (anomaly probe)    */
} dp97_slot_t;

typedef struct {
    dp97_slot_t s[DP97_MAX_KEYS];
    unsigned    n;              /* populated slots                                         */
    uint64_t    bloom;          /* [perfRealtime] O(1) 64-bit bloom prefilter on key>>2    */
    uint64_t    overflow_keys;  /* keys beyond capacity: counted, untracked (loud)         */
    uint64_t    total_lookups;
    uint64_t    total_consumes;
} dp97_tally_t;

/* Mirror the installed key set (same source array the composition root marks
 * interior). Order-preserving; deterministic. namer may be NULL. */
static inline void dp97_populate(dp97_tally_t *T, const uint32_t *keys,
                                 unsigned count, const char *(*namer)(uint32_t))
{
    memset(T, 0, sizeof(*T));
    for (unsigned i = 0; i < count; i++) {
        if (T->n >= DP97_MAX_KEYS) { T->overflow_keys++; continue; }
        T->s[T->n].key  = keys[i];
        T->s[T->n].name = namer ? namer(keys[i]) : (const char *)0;
        T->bloom |= (1ULL << ((keys[i] >> 2) & 63u));
        T->n++;
    }
}

/* Classify one fresh-entry PC against the installed key set. Uses the SAME
 * canonicalization as the exec func-map (ijim_exec_funcs.c canon_key), so an
 * idx>=0 result agrees exactly with ijim_exec_funcs_is_interior() whenever the
 * tally mirrors the marked set. Returns slot index or -1. */
static inline int dp97_find(const dp97_tally_t *T, uint32_t entry_pc_raw)
{
    if (__builtin_expect((T->bloom & (1ULL << ((entry_pc_raw >> 2) & 63u))) == 0ULL, 1))
        return -1;
    uint32_t c = ijim_ptr_normalize(entry_pc_raw);
    for (unsigned i = 0; i < T->n; i++)
        if (T->s[i].key == c) return (int)i;
    return -1;
}

/* Routing observation at the app-entry chokepoint — see consume-equivalence
 * law at the top of this header. Pure increments; no control flow depends on
 * any counter value. */
static inline void dp97_note_entry(dp97_tally_t *T, int idx, uint32_t entry_pc_raw)
{
    if (idx < 0) return;
    T->s[idx].lookups++;      T->total_lookups++;
    if (T->s[idx].key == entry_pc_raw) { T->s[idx].consumes++; T->total_consumes++; }
    else T->s[idx].raw_form_anoms++;
}

/* Post-body anomaly probe: resume_target still holding KEY after the entered
 * body returned means its prologue did NOT branch. Ambiguous zeroes (target
 * re-written by a later nested entry through either cp26 chokepoint) are not
 * attributed here — consumes stays governed by the equivalence law above. */
static inline void dp97_note_post(dp97_tally_t *T, int idx, uint32_t target_after_body)
{
    if (idx >= 0 && T->s[idx].key == target_after_body) T->s[idx].post_residual++;
}

#endif /* IJIM_V2_DP97_ALIAS_TALLY_H */
