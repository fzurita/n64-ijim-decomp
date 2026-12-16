/* ijim_v2 — Phase-1b EXECUTION CORE: function-lookup map implementation.
 * Deterministic open addressing: FNV-1a over the canonical key + linear probe;
 * no randomness anywhere, so probe order is a pure function of registrations.
 */
#include "exec_core/ijim_exec_funcs.h"

#include "exec_core/ijim_exec_core.h"

#include "l2_substrate/mem.h"   /* ijim_ptr_normalize — the single canonicalizer */
#include "l2_substrate/clock.h" /* ijim_clock_now via ijim_exec_clock */

#include <stdio.h>   /* [recompFragile] loud-warn path in compat wrappers */
#include <string.h>

typedef struct {
    int            used;
    uint32_t       canon;      /* canonicalized key (0x4_______ form) */
    recomp_func_t *fn;
    const char    *name;
    int            interior;   /* [cp26] intra-body resume alias key        */
} ec_func_slot_t;

static ec_func_slot_t g_slots[IJIM_EXEC_FUNC_MAP_CAPACITY];
static uint64_t g_count, g_hits, g_misses;

/* [perfRealtime] 4096-entry direct-mapped cache over (g_slots U g_cover) for
 * O(1) lookup/is_interior/name_at. Cleared on any mutation (reset/add/mark/cover). */
#define EC_FCACHE_SIZE 4096u
typedef struct {
    uint32_t       canon;      /* 0 => empty slot */
    recomp_func_t *fn;
    const char    *name;
    int            interior;
    int            from_cover;
} ec_fcache_ent_t;
static ec_fcache_ent_t g_fcache[EC_FCACHE_SIZE];
static inline void fcache_clear(void) { memset(g_fcache, 0, sizeof(g_fcache)); }
static inline uint32_t fcache_idx(uint32_t canon) {
    return ((canon >> 2) ^ (canon >> 14)) & (EC_FCACHE_SIZE - 1u);
}

uint32_t ijim_resume_target;   /* [cp26] see law in ijim_exec_funcs.h */

uint64_t g_ijim_head_bits_main[4096];
uint64_t g_ijim_head_bits_ovl[4096];
uint32_t g_ijim_head_bits_overflow;

static void head_bits_mark(uint32_t canon) {
    if ((canon & 3u) == 0u) {
        uint32_t m_off = canon - 0x40000000u;
        if (m_off < 0x00100000u) {
            uint32_t w = m_off >> 2;
            g_ijim_head_bits_main[w >> 6] |= (1ull << (w & 63u));
            return;
        }
        uint32_t o_off = canon - 0x41000000u;
        if (o_off < 0x00100000u) {
            uint32_t w = o_off >> 2;
            g_ijim_head_bits_ovl[w >> 6] |= (1ull << (w & 63u));
            return;
        }
    }
    g_ijim_head_bits_overflow = 1u;
}

static void head_bits_rebuild_all(void);

static uint32_t canon_key(uint32_t vram) { return ijim_ptr_normalize(vram); }

static uint32_t slot_of(uint32_t canon) {
    uint32_t h = 2166136261u;
    for (int i = 0; i < 4; i++) { h ^= (canon >> (8 * i)) & 0xFFu; h *= 16777619u; }
    uint32_t idx = h % IJIM_EXEC_FUNC_MAP_CAPACITY;
    for (int i = 0; i < IJIM_EXEC_FUNC_MAP_CAPACITY; i++) {
        ec_func_slot_t *s = &g_slots[(idx + (uint32_t)i) % IJIM_EXEC_FUNC_MAP_CAPACITY];
        if (!s->used) return (idx + (uint32_t)i) % IJIM_EXEC_FUNC_MAP_CAPACITY;
        if (s->canon == canon) return (idx + (uint32_t)i) % IJIM_EXEC_FUNC_MAP_CAPACITY;
    }
    return 0xFFFFFFFFu; /* full */
}

void ijim_exec_funcs_reset(void) {
    memset(g_slots, 0, sizeof(g_slots));
    g_count = g_hits = g_misses = 0;
    ijim_resume_target = 0;          /* [cp26] no stale resume across resets */
    head_bits_rebuild_all();
}

void ijim_exec_funcs_add(uint32_t vram, recomp_func_t *fn, const char *name) {
    if (!fn) {
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_DUP,
                        "func-map add: NULL body for vram=0x%08x (name=%s)",
                        vram, name ? name : "?");
    }
    uint32_t canon = canon_key(vram);
    uint32_t idx = slot_of(canon);
    if (idx == 0xFFFFFFFFu) {
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_MAP_FULL,
                        "func-map full (%d slots) at vram=0x%08x",
                        IJIM_EXEC_FUNC_MAP_CAPACITY, vram);
    }
    ec_func_slot_t *s = &g_slots[idx];
    if (s->used) {
        if (s->fn == fn) return;               /* idempotent re-register */
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_DUP,
                        "func-map conflict at canon=0x%08x (existing=%s new=%s)",
                        canon, s->name ? s->name : "?", name ? name : "?");
    }
    s->used = 1; s->canon = canon; s->fn = fn; s->name = name;
    if (name) head_bits_mark(canon);
    fcache_clear();
    g_count++;
}

/* [cp26] Same law as add() with the interior mark pre-set (see header): the
 * alias key is a DISTINCT canonical key resolving to the containing body's
 * existing function pointer, so add()'s duplicate discipline is untouched. */
void ijim_exec_funcs_add_interior(uint32_t vram, recomp_func_t *fn,
                                  const char *name) {
    ijim_exec_funcs_add(vram, fn, name);       /* insert or idempotent hit */
    uint32_t idx = slot_of(canon_key(vram));   /* both branches: slot exists */
    if (idx != 0xFFFFFFFFu) { g_slots[idx].interior = 1; fcache_clear(); }
}

/* [regenNewElf] corpus naming-era compat wrappers: substrate/test callers
 * reference two corpus bodies by their frozen-era names. These WEAK
 * wrappers route to the corpus bodies; in frozen-era corpora the strong
 * corpus definitions of the old names win at link and these wrappers are
 * discarded.
 * [recompFragile] routing is now VA-keyed: the target body is resolved
 * through the func map at the body's VA (sector-tiles 0x4101D9B0,
 * osDestroyThread 0x4003C5B0) — src/ carries NO link-time dependency on
 * corpus function names, so a rename wave cannot break this seam. A
 * missing VA registration warns LOUD on stderr (was: silent no-op via a
 * null weak ref) and returns without executing a body. NOTE: callers
 * must have populated the registry (entry preload) before invoking a
 * wrapper; production main() does so before any guest dispatch. */
__attribute__((weak)) void guest_proc1_8101d9b0(uint8_t *rdram,
                                                recomp_context *ctx) {
    recomp_func_t *fn = ijim_exec_func_lookup(0x4101D9B0u);
    if (fn) fn(rdram, ctx);
    else fprintf(stderr, "[recompFragile] WARN guest_proc1_8101d9b0 compat "
                         "wrapper: no body registered at VA 0x4101D9B0 "
                         "(registry not populated?)\n");
}
__attribute__((weak)) void os_destroy_thread(uint8_t *rdram,
                                             recomp_context *ctx) {
    recomp_func_t *fn = ijim_exec_func_lookup(0x4003C5B0u);
    if (fn) fn(rdram, ctx);
    else fprintf(stderr, "[recompFragile] WARN os_destroy_thread compat "
                         "wrapper: no body registered at VA 0x4003C5B0 "
                         "(registry not populated?)\n");
}

void ijim_exec_funcs_mark_interior(uint32_t vram) {
    uint32_t canon = canon_key(vram);
    uint32_t idx = slot_of(canon);
    ec_func_slot_t *s = (idx == 0xFFFFFFFFu) ? NULL : &g_slots[idx];
    if (!s || !s->used || s->canon != canon)
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_UNMAPPED,
                        "mark-interior MISS at vram=0x%08x: intra-body alias "
                        "key not present in registry (config/corpus drift)",
                        vram);
    s->interior = 1;
    fcache_clear();
}

/* ==== logoLoopGapLL520 [ll520-resumecover] RESUME-CELL COVERAGE ============
 * Law + rationale live at the API block in exec_core/ijim_exec_funcs.h. The
 * table is installed ONCE by the composition root from the generated
 * gen/recomp/resume_cell_cover_ll520.c, canonicalized + sorted here, consulted
 * ONLY on registry-miss paths (lookup/is_interior/name_at). Registry telemetry
 * (g_count/g_hits/g_misses) is UNTOUCHED by every path below: coverage hits
 * count into g_cover_resolutions only. Witness rows are STDERR-only behind
 * IJIM_DBG_LL520_COVERWIT (stdout purity law; resolved once at install). */
#include <stdio.h>
#include <stdlib.h>          /* qsort, getenv                                 */
#include "l2_substrate/clock.h"   /* ijim_clock_now for the armed witness row  */

#define IJIM_EXEC_COVER_MAX 8192u   /* generator wave measured 4957 @ LL520   */
typedef struct {
    uint32_t       canon;
    const char    *name;
    recomp_func_t *fn;
} ec_cover_ent_i_t;
static ec_cover_ent_i_t g_cover[IJIM_EXEC_COVER_MAX];
static unsigned    g_cover_n;
static uint64_t    g_cover_resolutions;
static int         g_cover_wit_armed = -1;   /* -1 unresolved / 0 off / 1 on  */

static int cover_cmp(const void *pa, const void *pb)
{
    const ec_cover_ent_i_t *a = pa, *b = pb;
    return (a->canon < b->canon) ? -1 : (a->canon > b->canon) ? 1 : 0;
}

static int cover_find(uint32_t canon)        /* ascending bsearch; -1 miss    */
{
    unsigned lo = 0, hi = g_cover_n;
    while (lo < hi) {
        unsigned mid = lo + (hi - lo) / 2u;
        if (g_cover[mid].canon == canon) return (int)mid;
        if (g_cover[mid].canon < canon) lo = mid + 1u; else hi = mid;
    }
    return -1;
}

static void head_bits_rebuild_all(void)
{
    fcache_clear();
    memset(g_ijim_head_bits_main, 0, sizeof(g_ijim_head_bits_main));
    memset(g_ijim_head_bits_ovl, 0, sizeof(g_ijim_head_bits_ovl));
    g_ijim_head_bits_overflow = 0u;
    for (unsigned i = 0; i < IJIM_EXEC_FUNC_MAP_CAPACITY; i++) {
        if (g_slots[i].used && g_slots[i].name)
            head_bits_mark(g_slots[i].canon);
    }
    for (unsigned i = 0; i < g_cover_n; i++) {
        if (g_cover[i].name)
            head_bits_mark(g_cover[i].canon);
    }
}

void ijim_exec_funcs_set_resume_cover(const ijim_exec_cover_ent_t *ents,
                                      unsigned n)
{
    if (!ents || n == 0u) { g_cover_n = 0u; head_bits_rebuild_all(); return; }
    if (n > IJIM_EXEC_COVER_MAX)
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_MAP_FULL,
                        "resume-cover table overflow %u > %u capacity",
                        n, IJIM_EXEC_COVER_MAX);
    for (unsigned i = 0; i < n; i++) {
        g_cover[i].canon = canon_key(ents[i].vram);
        g_cover[i].name  = ents[i].name;
        g_cover[i].fn    = ents[i].fn;
    }
    qsort(g_cover, n, sizeof g_cover[0], cover_cmp);
    for (unsigned i = 1; i < n; i++)          /* DISTINCT law, enforced post-sort */
        if (g_cover[i].canon == g_cover[i - 1].canon)
            ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_DUP,
                            "resume-cover duplicate key canon=0x%08x after sort",
                            g_cover[i].canon);
    g_cover_n = n;
    head_bits_rebuild_all();
    if (g_cover_wit_armed < 0)
        g_cover_wit_armed = getenv("IJIM_DBG_LL520_COVERWIT") ? 1 : 0;
    if (g_cover_wit_armed)
        fprintf(stderr, "[ll520] RESUME-CELL COVERAGE installed rows=%u "
                "(lookup-fallback + interior-mark extension over the es6-"
                "jalink-v2 return-cell class; stderr witness armed)\n", n);
}

unsigned ijim_exec_cover_count(void)       { return g_cover_n; }
uint64_t ijim_exec_cover_resolutions(void) { return g_cover_resolutions; }

int ijim_exec_funcs_is_interior(uint32_t vram) {
    uint32_t canon = canon_key(vram);
    ec_fcache_ent_t *fc = &g_fcache[fcache_idx(canon)];
    if (__builtin_expect(fc->canon == canon, 1)) return fc->interior;
    uint32_t idx = slot_of(canon);
    if (idx != 0xFFFFFFFFu) {
        ec_func_slot_t *s = &g_slots[idx];
        if (s->used && s->canon == canon) {
            fc->canon = canon; fc->fn = s->fn; fc->name = s->name;
            fc->interior = s->interior; fc->from_cover = 0;
            return s->interior;
        }
    }
    int ci = cover_find(canon);
    if (ci >= 0) {
        fc->canon = canon; fc->fn = g_cover[ci].fn; fc->name = g_cover[ci].name;
        fc->interior = 1; fc->from_cover = 1;
        return 1;
    }
    return 0;
}

/* [iarIAR860 armProvenanceIAR860] Pure CLASSIFIER over the two-tier interior
 * universe. Returns 1 ONLY when vram's interior membership comes from the
 * ll520 RESUME-CELL COVER fallback (es6-jalink-v2 return cells installed
 * WITHOUT a registry row). Registry-marked interiors — cp26 intra aliases and
 * cs562 back-edge re-placement keys, i.e. the branch-target arrival class
 * where r31 legitimately carries foreign links (measured census leg
 * IAR_DIAG_PAD: ALL 327 ra!=alias DRAIN arms of the run are this class at
 * 0x41098FE8, ticks 136M..391M) — return 0 here and keep unconditional
 * membership arming. For COVER cells the corpus-wide zero-producer proof
 * leaves callee-return jr $ra as the only legal producer, so an arrival with
 * ctx->r31 != pc cannot be a suspended continuation and must not arm a
 * fabricated mid-body entry (hardware law: PC+GPR migrate together; there is
 * no side-band). Registry-wins-by-law per ijim_exec_funcs.h §ll520. Reads
 * authoritative tables only; never mutates the function cache. */
int ijim_exec_funcs_is_cover_interior(uint32_t vram) {
    uint32_t canon = canon_key(vram);
    uint32_t idx = slot_of(canon);
    if (idx != 0xFFFFFFFFu) {
        const ec_func_slot_t *s = &g_slots[idx];
        if (s->used && s->canon == canon) return 0;   /* registry-class wins */
    }
    return cover_find(canon) >= 0 ? 1 : 0;
}

recomp_func_t *ijim_exec_func_lookup(uint32_t vram) {
    uint32_t canon = canon_key(vram);
    ec_fcache_ent_t *fc = &g_fcache[fcache_idx(canon)];
    if (__builtin_expect(fc->canon == canon, 1)) {
        if (__builtin_expect(fc->from_cover, 0)) {
            g_cover_resolutions++;
            if (g_cover_wit_armed > 0)
                fprintf(stderr, "[ll520] COVER-RESOLVE pc=0x%08X name=%s "
                        "tick=%llu total=%llu\n", canon,
                        fc->name ? fc->name : "?",
                        (unsigned long long)ijim_clock_now(ijim_exec_clock()),
                        (unsigned long long)g_cover_resolutions);
        }
        return fc->fn;
    }
    uint32_t idx = slot_of(canon);
    if (idx != 0xFFFFFFFFu) {
        ec_func_slot_t *s = &g_slots[idx];
        if (s->used && s->canon == canon) {
            fc->canon = canon; fc->fn = s->fn; fc->name = s->name;
            fc->interior = s->interior; fc->from_cover = 0;
            return s->fn;
        }
    }
    int ci = cover_find(canon);
    if (ci >= 0) {
        fc->canon = canon; fc->fn = g_cover[ci].fn; fc->name = g_cover[ci].name;
        fc->interior = 1; fc->from_cover = 1;
        g_cover_resolutions++;
        if (g_cover_wit_armed > 0)
            fprintf(stderr, "[ll520] COVER-RESOLVE pc=0x%08X name=%s "
                    "tick=%llu total=%llu\n", canon,
                    g_cover[ci].name ? g_cover[ci].name : "?",
                    (unsigned long long)ijim_clock_now(ijim_exec_clock()),
                    (unsigned long long)g_cover_resolutions);
        return g_cover[ci].fn;
    }
    return NULL;
}


/* [diag-lookup] last LOOKUP_FUNC / tail-edge caller + 16-entry ring buffer
 * (TLS; set by get_function_ctx and ijim_exec_tramp). */
#define DIAG_LOOKUP_RING_N 16u
typedef struct {
    const char *kind;
    uint32_t    caller_pc;
    uint32_t    target;
} diag_lookup_ent_t;
static __thread const char *t_lookup_kind;
static __thread uint32_t t_lookup_caller_pc;
static __thread uint32_t t_lookup_r25, t_lookup_r4, t_lookup_r29;
static __thread const recomp_context *t_lookup_ctx;
static __thread diag_lookup_ent_t t_lookup_ring[DIAG_LOOKUP_RING_N];
static __thread uint32_t t_lookup_ring_seq;

void ijim_exec_note_lookup_caller(uint32_t caller_pc, uint32_t r25_t9,
                                  uint32_t r4_a0, uint32_t r29_sp)
{
    t_lookup_kind = "jalr";
    t_lookup_caller_pc = caller_pc;
    t_lookup_r25 = r25_t9;
    t_lookup_r4 = r4_a0;
    t_lookup_r29 = r29_sp;
    t_lookup_ctx = NULL;
}

void ijim_exec_note_lookup_ctx(const char *kind, uint32_t caller_pc,
                               uint32_t target, const recomp_context *ctx)
{
    t_lookup_kind = kind ? kind : "jalr";
    t_lookup_caller_pc = caller_pc;
    t_lookup_r25 = ctx ? (uint32_t)ctx->r25 : 0u;
    t_lookup_r4  = ctx ? (uint32_t)ctx->r4  : 0u;
    t_lookup_r29 = ctx ? (uint32_t)ctx->r29 : 0u;
    t_lookup_ctx = ctx;
    diag_lookup_ent_t *e = &t_lookup_ring[t_lookup_ring_seq & (DIAG_LOOKUP_RING_N - 1u)];
    e->kind = t_lookup_kind;
    e->caller_pc = caller_pc;
    e->target = target;
    t_lookup_ring_seq++;
}

recomp_func_t *ijim_exec_funcs_get(uint32_t vram) {
    recomp_func_t *fn = ijim_exec_func_lookup(vram);
    if (!fn) {
        g_misses++;
        /* [diag-lookup] Name the calling guest function + key GPRs + last 16
         * indirect/tail dispatches. Misses are fatal (raise below), so stderr
         * forensics are zero-cost on the hot path. */
        {
            const char *cname = t_lookup_caller_pc
                ? ijim_exec_funcs_name_at(t_lookup_caller_pc) : NULL;
            const ijim_clock_t *clk = ijim_exec_clock();
            uint64_t tick = clk ? ijim_clock_now(clk) : 0ull;
            fprintf(stderr,
                    "[diag-lookup] UNMAPPED kind=%s target=0x%08x canon=0x%08x "
                    "caller_pc=0x%08x caller=%s t9(r25)=0x%08x a0(r4)=0x%08x "
                    "sp(r29)=0x%08x tick=%llu\n",
                    t_lookup_kind ? t_lookup_kind : "direct",
                    vram, canon_key(vram), t_lookup_caller_pc,
                    cname ? cname : "(unknown)",
                    t_lookup_r25, t_lookup_r4, t_lookup_r29,
                    (unsigned long long)tick);
            if (t_lookup_ctx) {
                const recomp_context *c = t_lookup_ctx;
                fprintf(stderr,
                        "[diag-lookup] REGS v0=0x%08x v1=0x%08x a0=0x%08x a1=0x%08x "
                        "a2=0x%08x a3=0x%08x s0=0x%08x s1=0x%08x s2=0x%08x s3=0x%08x "
                        "gp=0x%08x sp=0x%08x fp=0x%08x ra=0x%08x t9=0x%08x sr=0x%08x\n",
                        (uint32_t)c->r2, (uint32_t)c->r3, (uint32_t)c->r4, (uint32_t)c->r5,
                        (uint32_t)c->r6, (uint32_t)c->r7, (uint32_t)c->r16, (uint32_t)c->r17,
                        (uint32_t)c->r18, (uint32_t)c->r19, (uint32_t)c->r28, (uint32_t)c->r29,
                        (uint32_t)c->r30, (uint32_t)c->r31, (uint32_t)c->r25,
                        (uint32_t)c->status_reg);
            }
            uint32_t n = t_lookup_ring_seq < DIAG_LOOKUP_RING_N
                       ? t_lookup_ring_seq : DIAG_LOOKUP_RING_N;
            uint32_t start = t_lookup_ring_seq - n;
            for (uint32_t i = 0; i < n; i++) {
                const diag_lookup_ent_t *e =
                    &t_lookup_ring[(start + i) & (DIAG_LOOKUP_RING_N - 1u)];
                const char *cn = e->caller_pc ? ijim_exec_funcs_name_at(e->caller_pc) : NULL;
                const char *tn = e->target ? ijim_exec_funcs_name_at(e->target) : NULL;
                fprintf(stderr,
                        "[diag-lookup] RING[-%u] kind=%s from=0x%08x(%s) -> 0x%08x(%s)\n",
                        n - 1u - i, e->kind ? e->kind : "?",
                        e->caller_pc, cn ? cn : "?",
                        e->target, tn ? tn : "?");
            }
            fflush(stderr);
        }
        /* NULL POLICY (header-documented decision): refuse loudly. */
        ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_UNMAPPED,
                        "get_function: no body at vram=0x%08x (canon=0x%08x); "
                        "generated call-site would deref NULL — refusing (G3 policy)",
                        vram, canon_key(vram));
    }
    g_hits++;
    return fn;
}

uint64_t ijim_exec_funcs_count(void)  { return g_count; }
uint64_t ijim_exec_funcs_hits(void)   { return g_hits; }
uint64_t ijim_exec_funcs_misses(void) { return g_misses; }

const char *ijim_exec_funcs_name_at(uint32_t vram) {
    uint32_t canon = canon_key(vram);
    ec_fcache_ent_t *fc = &g_fcache[fcache_idx(canon)];
    if (__builtin_expect(fc->canon == canon, 1)) return fc->name;
    uint32_t idx = slot_of(canon);
    if (idx != 0xFFFFFFFFu && g_slots[idx].used && g_slots[idx].canon == canon) {
        fc->canon = canon; fc->fn = g_slots[idx].fn; fc->name = g_slots[idx].name;
        fc->interior = g_slots[idx].interior; fc->from_cover = 0;
        return g_slots[idx].name;
    }
    int ci = cover_find(canon);              /* [ll520] coverage-row naming   */
    if (ci >= 0) return g_cover[ci].name;
    return NULL;
}

/* ==== [evRT-P1 eventRouteProbeBG246] ========================================
 * Alias-widened body-entry watch per BD243 §4 probe P-1. Watched heads carry
 * rom_build ground-truth names; target[1] is the LIVENESS CONTROL: BD proved
 * __osContInit's body EXECUTED (memory/device witnesses), so route-3 hits > 0
 * there prove THIS instrument sees continuation/static-jal-routed execution
 * that the exact-match fre_body_enter-class watches demonstrably missed. */
/* (l2_substrate/clock.h included at file top) */
int ijim_evrt_active;                    /* set once at composition-root arm   */
static const uint32_t g_evrt_tg[IJIM_EVTROUTE_N_TGT] = {
    0x40000F90u,   /* engine_game_main@0x40000F90 (BD MUST-recheck subject)     */
    0x4003BF80u,   /* ai_dma_handshake_once_service = __osContInit (LIVE ctrl)  */
    0x4003BCB0u,   /* joybus_status_cmd_cycle = osContStartQuery (absent fam.)  */
    0x4003BD60u,   /* joybus_readpad_cmd_cycle = osContStartReadData            */
};
static ijim_evrt_tgt_t g_evrt_st[IJIM_EVTROUTE_N_TGT];

static int evrt_match(uint32_t pc)       /* LOW-28 compare (alias-widened)    */
{
    for (unsigned i = 0; i < IJIM_EVTROUTE_N_TGT; i++)
        if (((pc ^ g_evrt_tg[i]) & 0x0FFFFFFFu) == 0u) return (int)i;
    return -1;
}
static void evrt_raw(int i, uint32_t raw)
{   /* v2 fix: scan matches AND first-empty-slot in ONE pass (v1 bug: the
     * exist-only loop ran k to SLOTS whenever nothing matched yet, so the
     * "full" guard returned before any insertion => raw[] stayed dead zero;
     * route/block COUNTS were unaffected — separate statements).            */
    unsigned k = 0;
    for (; k < IJIM_EVTROUTE_RAW_SLOTS; k++) {
        if (g_evrt_st[i].raw[k] == raw) { g_evrt_st[i].raw_n[k]++; return; }
        if (g_evrt_st[i].raw[k] == 0u) break;           /* first free slot    */
    }
    if (k >= IJIM_EVTROUTE_RAW_SLOTS) return;           /* table genuinely full */
    g_evrt_st[i].raw[k] = raw; g_evrt_st[i].raw_n[k] = 1;
}
static void evrt_stamp(int i)
{
    const uint64_t t = (uint64_t)ijim_clock_now(ijim_exec_clock());
    if (!g_evrt_st[i].t_first) g_evrt_st[i].t_first = t;
    g_evrt_st[i].t_last = t;
}
void ijim_evrt_note_block(uint32_t pc)
{
    const int i = evrt_match(pc);
    if (i < 0) return;
    g_evrt_st[i].n_blk++; evrt_raw(i, pc); evrt_stamp(i);
}
void ijim_evrt_note_route(int route, uint32_t raw_pc)
{
    const int i = evrt_match(raw_pc);
    if (i < 0 || route < 0 || route > 2) return;
    g_evrt_st[i].n_route[route]++; evrt_raw(i, raw_pc); evrt_stamp(i);
}
const ijim_evrt_tgt_t *ijim_evrt_stats(const uint32_t **tgts_out)
{
    if (tgts_out) *tgts_out = g_evrt_tg;
    return g_evrt_st;
}
/* ==== [evRT-P1 END] ======================================================= */
