/* ijim_v2 — Phase-1b EXECUTION CORE: function-lookup map (gap G3).
 *
 * Honors the upstream contract `recomp_func_t* get_function(int32_t vram)`
 * (recomp.h@598ce208:448-451) and the LOOKUP_FUNC emission (hooks_spec seq
 * 14/45; 185 dynamic sites call it with data-flow GPR values).
 *
 * SEGMENT-FORM CANONICALIZATION: every key — at registration and at lookup —
 * passes through ijim_ptr_normalize() (l2_substrate/mem.h: the ONE engine-wide
 * canonicalizer). This is the R1 §3.4 fix: 0x41____ raw, 0x81____ KSEG0 and
 * sign-extended 0xffffffff81______ forms all collapse to 0x4_______, so the
 * bit-24 sext-KSEG0 alias hazard cannot split the map (measured: those two
 * natural forms DISAGREE on exactly the overlay window).
 *
 * NULL POLICY (hooks_spec seq 45: "NULL-return policy DECISION-NEEDED"):
 * DECISION (this lane, following orchestrator governance item 39's
 * synchronous-first / raise-and-REPORT stance; owner-overridable):
 * a lookup miss RAISES AND REPORTS ([exec-raise] FUNC-UNMAPPED-REFUSE ...)
 * instead of returning NULL, because generated call sites invoke
 * `LOOKUP_FUNC(v)(rdram, ctx)` directly — a NULL return would deref into a
 * host segmentation fault with no diagnostic, which the campaign law
 * forbids ("refuse
 * loudly"). A quiet predicate (ijim_exec_func_lookup) is exposed for tests
 * and tooling that must probe the map without the refusal.
 */
#ifndef IJIM_V2_EXEC_FUNCS_H
#define IJIM_V2_EXEC_FUNCS_H

#include "exec_core/ijim_recomp_contract.h"

/* Host-side open-addressing capacity (NOT guest state): sized from the corpus.
 * [cu17] demand-v2 anchor sweep grew emitted bodies past 6.5k (3067 symtab +
 * 3491 closure-measured return-demand anchors), overflowing the previous
 * 4096 map mid-population (measured FUNC-MAP-FULL-REFUSE @vram=0x4105E3C8).
 * Linear-probe order stays a pure function of registration sequence, so every
 * deterministic witness is unchanged; load factor 6558/16384 ~= 0.40. */
#define IJIM_EXEC_FUNC_MAP_CAPACITY 16384

void ijim_exec_funcs_reset(void);

/* Register a compiled body at a guest vram (key is canonicalized; re-adding
 * the SAME (vram,fn) pair is a no-op; a CONFLICTING duplicate for one key
 * raises (deterministic registration discipline). Full map raises. */
void ijim_exec_funcs_add(uint32_t vram, recomp_func_t *fn, const char *name);

/* ---- contPreserveEretS26 [cp26] INTRA-BODY RESUME ALIASES -----------------
 * An alias registers an INTERIOR word address of an existing emitted body as
 * an additional lookup key resolving to that same body (containment measured
 * by scripts/exec_lane/intra_body_alias_cp26.py from census extents; never a
 * new body, never a split). The prologue the transform injects into the
 * containing body consumes ijim_resume_target (below) and routes control to
 * the interior label within the SAME register era. Interior-marked slots are
 * the ONLY keys allowed to consume a resume target; every ordinary resolution
 * zeroes it (total set/clear discipline lives at the two entry chokepoints:
 * ijim_exec_tramp_run's successor drain and the app's fre_body_enter). */
void ijim_exec_funcs_add_interior(uint32_t vram, recomp_func_t *fn,
                                  const char *name);
int  ijim_exec_funcs_is_interior(uint32_t vram);   /* quiet; 0 when unmapped */
/* [iarIAR860] 1 iff interior membership comes from the ll520 resume-cell
 * COVER fallback ONLY (see law at its definition in ijim_exec_funcs.c): the
 * total set/clear chokepoints gate these arrivals on return-link evidence
 * (ctx r31 == arriving pc); registry-marked interiors are unaffected. */
int  ijim_exec_funcs_is_cover_interior(uint32_t vram);

/* Set by exactly those chokepoints immediately before invoking a resolved
 * body: = vram when the slot is marked interior, else 0. Consumed-and-zeroed
 * by the aliased body's injected prologue; zero for every historical path. */
extern uint32_t ijim_resume_target;

/* Mark an ALREADY-registered key interior (raises FUNC-MARK-MISS if absent);
 * used by the composition root over the generated ijim_intra_pcs table. */
void ijim_exec_funcs_mark_interior(uint32_t vram);

/* ---- logoLoopGapLL520 [ll520-resumecover] RESUME-CELL COVERAGE ------------
 * The cp26 ledger above digests es6-jalink-v2 RETURN-CELL demands ONE-BY-
 * WITNESSED-DEMAND, so every fresh unkeyed return cell dies first (rc=42
 * FRONTIER "cont-unmapped"). This layer closes the CLASS mechanically: the
 * generator scripts/logoLoopGapLL520tools/resume_cover_ll520.py derives the whole
 * static demand universe from committed corpus facts and injects into each
 * elected owner body the SAME interior-dispatch shape cp26 uses (tagged
 * [ll520-resumecover]), but installs NO registry row and NO intra_alias.toml
 * row - the banner census (`REGISTRY functions registered`, `INTRA-BODY
 * aliases marked`) is UNMOVED, which is what keeps the era stream byte-inert.
 * Resolution instead rides this SEPARATE table through a lookup FALLBACK:
 *   - ijim_exec_func_lookup() miss path consults it (canon-keyed bsearch);
 *   - ijim_exec_funcs_is_interior() returns TRUE for covered cells, so the
 *     two total set/clear chokepoints arm ijim_resume_target exactly as they
 *     do for cp26 alias keys (same consumption contract: the body's injected
 *     prologue compare zeroes-and-routes; unmatched targets are never eaten);
 *   - ijim_exec_funcs_name_at() falls back to the row name for witnesses.
 * Counters g_count/g_hits/g_misses stay pure registry telemetry: fallback hits
 * count ONLY into ijim_exec_cover_resolutions(). A covered pc that is ALSO a
 * registry key never reaches the fallback (registry wins; the generator never
 * plans such pcs anyway). Inert below cap: a fallback resolution can occur
 * only at a pc whose demand previously meant instant rc=42 death. Capacity
 * overflow or duplicate rows raise loudly (never silently drop coverage). */
typedef struct {
    uint32_t       vram;   /* guest pc of the es6-jalink return cell          */
    const char    *name;   /* witness name ("resume_cell_<pc>")               */
    recomp_func_t *fn;     /* containing emitted body carrying the label      */
} ijim_exec_cover_ent_t;

/* Install (or with n==0/NULL, clear) the coverage table. Composition-root
 * call site: main.c right after the mark-interior loop. The table persists
 * across ijim_exec_funcs_reset() by design (static corpus truth). */
void ijim_exec_funcs_set_resume_cover(const ijim_exec_cover_ent_t *ents,
                                      unsigned n);
unsigned ijim_exec_cover_count(void);        /* installed rows                */
uint64_t ijim_exec_cover_resolutions(void);  /* fallback hits served          */


/* Contract-facing: canonicalize + LOOKUP. Miss raises FUNC-UNMAPPED-REFUSE.
 * (get_function in hooks.c wraps this with the int32_t contract argument.) */
recomp_func_t *ijim_exec_funcs_get(uint32_t vram);

/* [diag-lookup] Caller note for the most recent LOOKUP_FUNC / tail-edge
 * dispatch, consumed by the miss path in ijim_exec_funcs_get() so a
 * FUNC-UNMAPPED refusal names the calling guest function (jalr link PC or
 * tail-edge source PC, full GPRs, and a 16-entry recent indirect/tail ring). */
void ijim_exec_note_lookup_caller(uint32_t caller_pc, uint32_t r25_t9,
                                  uint32_t r4_a0, uint32_t r29_sp);
void ijim_exec_note_lookup_ctx(const char *kind, uint32_t caller_pc,
                               uint32_t target, const recomp_context *ctx);

/* Quiet probe (no raise). Returns NULL on miss. */
recomp_func_t *ijim_exec_func_lookup(uint32_t vram);

/* Introspection for tests/telemetry. */
uint64_t ijim_exec_funcs_count(void);
uint64_t ijim_exec_funcs_hits(void);
uint64_t ijim_exec_funcs_misses(void);
const char *ijim_exec_funcs_name_at(uint32_t vram); /* NULL if unmapped */

/* [perfRealtime] O(1) head-presence bitset matching `ijim_exec_funcs_name_at(v) != NULL`.
 * Covers 0x40000000..0x400FFFFC (main) and 0x41000000..0x410FFFFC (overlay),
 * 64 KiB total; any out-of-range named entry sets g_ijim_head_bits_overflow and
 * triggers exact fallback to ijim_exec_funcs_name_at(). */
extern uint64_t g_ijim_head_bits_main[4096];
extern uint64_t g_ijim_head_bits_ovl[4096];
extern uint32_t g_ijim_head_bits_overflow;

static inline int ijim_exec_funcs_has_name_fast(uint32_t vram) {
    uint32_t canon = 0x40000000u | (vram & 0x1FFFFFFFu);
    if (__builtin_expect((canon & 3u) == 0u, 1)) {
        uint32_t m_off = canon - 0x40000000u;
        if (m_off < 0x00100000u) {
            uint32_t w = m_off >> 2;
            return (int)((g_ijim_head_bits_main[w >> 6] >> (w & 63u)) & 1ull);
        }
        uint32_t o_off = canon - 0x41000000u;
        if (o_off < 0x00100000u) {
            uint32_t w = o_off >> 2;
            return (int)((g_ijim_head_bits_ovl[w >> 6] >> (w & 63u)) & 1ull);
        }
    }
    return g_ijim_head_bits_overflow ? (ijim_exec_funcs_name_at(vram) != NULL) : 0;
}

/* ---- [evRT-P1 eventRouteProbeBG246] alias-widened body-entry watch --------
 * Probe spec P-1 of docs/contInitHandshakeBD243_impl_2026-11-24.md §4: exact-
 * match entry watches (dev161_note @ fre_body_enter) are BLIND to bodies that
 * execute via static-jal host recursion, tail-edge successor drain, or keyed/
 * alias resolution; this watch counts the SAME targets by LOW-28 compare over
 * FOUR arrival routes incl. the corpus-wide block-charge seam (route 3), which
 * every emitted body-entry block bills regardless of arrival path. READ-ONLY
 * counters behind one sentinel flag installed by the composition root
 * (IJIM_DBG_EVTROUTE presence). Zero behavior change when inactive.        */
#define IJIM_EVTROUTE_N_TGT 4u          /* watched heads (table lives in .c)  */
#define IJIM_EVTROUTE_RAW_SLOTS 6u      /* distinct raw alias forms recorded   */
extern int ijim_evrt_active;            /* arm site installs; default 0       */
typedef struct {
    uint64_t n_blk;                     /* route 3: head-block charges seen   */
    uint64_t n_route[3];                /* 0=fre_body_enter 1=tramp-drain     */
                                        /* 2=get_function (keyed/jr resolve)  */
    uint64_t t_first, t_last;           /* stamped on any-route hit (tick)    */
    uint32_t raw[IJIM_EVTROUTE_RAW_SLOTS];  /* distinct raw pcs observed      */
    uint64_t raw_n[IJIM_EVTROUTE_RAW_SLOTS];
} ijim_evrt_tgt_t;
void ijim_evrt_note_block(uint32_t pc);              /* route 3 site         */
void ijim_evrt_note_route(int route, uint32_t raw_pc);                       /* routes 0..2 */
const ijim_evrt_tgt_t *ijim_evrt_stats(const uint32_t **tgts_out);           /* read side   */

#endif /* IJIM_V2_EXEC_FUNCS_H */
