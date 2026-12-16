/* ijim_v2 — ISR-TAIL-TRANSFER TRAMPOLINE [tj16] (isrTailJumpS16).
 *
 * THE DEFECT THIS CLOSES (measured at HEAD 7aeb898, docs/intrCadenceS15_status):
 * the pinned emitter lowers every guest CONTROL-FLOW tail transfer that crosses
 * an emitted-extent boundary (`jr $reg`, or a `b`/`j` whose target lives in
 * another extent) as a HOST CALL followed by `return;`:
 *     LOOKUP_FUNC(ctx->rN)(rdram, ctx); return;         (indirect jr form)
 *     some_body(rdram, ctx);                return;      (static-edge form)
 * On hardware such a transfer REPLACES the fetch stream: PC := target, host /
 * machine stack unchanged, forever-flat for a loop. As nested C calls, one
 * guest loop iteration adds ~4 host frames, so any cyclic chain (the ROM's ISR
 * event-walk back-edge b 0x4003C8D0 @0x4003CB48 returning through
 * resume_site_4003CB44 after os_event_message_post's `jr $s2`) exhausts the
 * host stack -> SIGSEGV rc=139. The link value itself was verified CORRECT
 * against raw ROM words (scripts/exec_lane/mipsdump_tj16.py: jal@0x4003CB3C
 * links 0x4003CB44 = jal+8 per the es6-jalink-v2 law; jr $s2 returns there),
 * so this is a LOWERING-MODEL defect, not guest-state corruption.
 *
 * THE MECHANISM (successor replacement = what "PC := target" IS):
 * scripts/exec_lane/tail_transfer_tj16.py rewrites exactly those two
 * tail-position patterns to IJIM_TAIL_EDGE(expr)/IJIM_TAIL_EDGE_PC(imm), which
 * call ijim_exec_tail_edge() here. It records the successor PC on the ACTIVE
 * driver instance and longjmps to it; the driver drains successors in strict
 * FIFO order (capacity is one live successor because the ISA has exactly one
 * PC — the queue is the drain LOOP, replacing the abandoned host-frame chain;
 * ordering semantics are identical because each edge abandons precisely the
 * stream the hardware abandons). Guest-visible state never lives in the C
 * frames between edges (all of it is ec.ctx + guest RAM), so abandoning them
 * is architecturally faithful; genuine guest JAL nesting still uses ordinary
 * host recursion (bounded by the guest stack, as on hardware).
 *
 * BACKSTOP GUARDS (NOT the cure — the iterativization above removed the crash;
 * these only convert pathological non-progress cycles into NAMED frontier
 * refusals that land on the existing rc=47 funnel instead of rc=139):
 *   G1 consecutive-identical-successor cap (same pattern as the step driver's
 *      CONT-LIVELOCK guard at 16; ours is 512 because legitimate dispatch
 *      chains bounce through small PC sets);
 *   G2 absolute per-arm transfer cap;
 *   G3 host-stack watermark vs the driver entry address (catches any FUTURE
 *      reintroduction of recursive lowering structurally — a regression signal
 *      that can no longer silently return as rc=139).
 * All three raise through ijim_exec_raise(), so every composition root with an
 * unwind hook routes them to its named-refusal exit code; binaries without one
 * keep the deliberate hard stop (governance item 39 unchanged).
 */
#include "exec_core/ijim_recomp_contract.h"
#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_funcs.h"
#include "exec_core/ijim_exec_resumehead.h"  /* [rhFH299] starved-head law    */
#include "l2_substrate/clock.h"          /* [tj16] _DBG witness only           */
#include "l2_substrate/mem.h"            /* [rda888] ijim_ptr_normalize        */

#include <setjmp.h>
#include <stdio.h>
#include <string.h>

#define TJ16_LIVELOCK_CONSEC  512u          /* G1 */
#define TJ16_ARM_TRANSFER_CAP 2000000ull    /* G2 */
#define TJ16_STACK_WATERMARK  (6u << 20)    /* G3 bytes below driver entry     */

typedef struct tj16_tramp {
    jmp_buf   jb;
    int       pending_valid;
    uint32_t  pending_pc;
    unsigned  consec_same;                  /* G1 bookkeeping                  */
    uint32_t  last_pc;
    uint64_t  arm_transfers;                /* this invocation                 */
    char     *stack_base;                   /* G3 reference                    */
    recomp_context *m;                      /* [cr517] active machine          */
    struct cr517_slot *cr_top;              /* [cr517] slot chain ownership    */
    struct tj16_tramp *parent;              /* [cr517] enclosing driver        */
} tj16_tramp_t;

static tj16_tramp_t *g_cur;                          /* active driver or NULL  */
/* [fhFH299 poisonWriterFH299] READ-ONLY tail-arrival witness seam (declared
 * in ijim_exec_core.h): one optional callback per DRAINED successor receiving
 * (producer PC, arriving PC). The producer PC is the PREVIOUS drained
 * successor's entry within this armed driver instance; 0 means "the armed
 * driver's own FIRST body" (a hop raised while nested inside host-jal
 * recursion of that body — its registry name rides the composition-root
 * ENTRY census so attribution stays complete). This is the ONLY chokepoint
 * that sees a fetch-stream hop landing ON an interior registry head: such
 * arrivals never pass fre_body_enter/green_slice ([evRT] route-1 law line
 * above). Unarmed cost: ONE static load + branch per drained successor.
 * Never raises; observation only. */
static void (*g_fh_tail_arrival_obs)(uint32_t from_pc, uint32_t to_pc);
void ijim_exec_tail_set_arrival_observer(void (*obs)(uint32_t, uint32_t)) {
    g_fh_tail_arrival_obs = obs;
}
/* [afAF461 trampledFrameAF461] READ-ONLY cp26 interior-ARM witness seam
 * (law in ijim_exec_core.h + sink block in src/app/main.c): sees every
 * NONZERO production set of ijim_resume_target at THIS chokepoint (app's
 * fre_body_enter carries chokepoint #2's twin). Unarmed cost: one static
 * load + branch. Never raises; observation only. */
/* [iarIAR860] site codes: 1u = THIS file's cr517 PART-A contig direct-call
 * hop; 2u = driver drain-loop tail-edge successor arrival. from_pc carries
 * the site-documented producer PC. Witness-only; production formula and
 * arming behavior are UNCHANGED by this extension. */
static void (*g_af_interior_arm_obs)(uint32_t interior_pc,
                                     const recomp_context *m,
                                     unsigned site, uint32_t from_pc);
void ijim_exec_set_interior_arm_observer(
    void (*obs)(uint32_t, const recomp_context *, unsigned, uint32_t)) {
    g_af_interior_arm_obs = obs;
}
static uint64_t g_tail_total, g_tail_peak_arm;       /* lifetime aggregates    */
/* [runtimeDispatchArmingRDA888] WALL #3: the guest PC of the last successor
 * entered through the ACTIVE driver's drain loop (see the publish site in
 * ijim_exec_tramp_run); cleared at every driver entry, so after a completed leg
 * a NONZERO read proves THAT leg drained at least one successor. Read-only
 * telemetry exported by ijim_exec_tramp_last_pc() for the app's continuation
 * self-replay test: no guest state written, no dispatch decision taken here. */
static uint32_t g_ijim_tramp_last_drain;
static uint32_t g_tail_last_refuse_pc;
static uint64_t g_tail_last_refuse_n;

/* ========================= [cr517] returnTailFixCR517 ======================
 * OWNER RULING 2026-11-27: "Do NOT play whack-a-mole across 39,843 resume_site_*
 * return cells — fix why rsp_matrix_pack (0x4000B024) needed a key at all."
 *
 * PART A — contigTail direct call: every [bn253-fallthrough] walk-off edge whose
 * ROM-adjacent successor is a statically-known contiguous island (target pc ==
 * body last-decoded word + 4, island registered faithful — materialized-state
 * guards in scripts/exec_lane/contig_tail_cr517.py) is authored as
 *     IJIM_TAIL_CONTIG(<island_pc>, <island_fn>, <caller_head>); return;
 * instead of IJIM_TAIL_EDGE_PC(<island_pc>). ijim_exec_tail_contig() below then
 * performs the DIRECT HOST C CALL keeping the host call stack intact: when the
 * island's own terminal transfer C-returns (the corpus `jr $ra` lowering) the
 * fetch continuation lands in the caller body's post-call statements — which by
 * the es6-jalink-v2 emission law ARE the compiled words of the island's
 * jr-target return cell in the caller's caller — so no resume-site / cp26 key
 * is ever demanded for the ordinary jal-return hop. (Receipts: caller
 * matrix_invert_scale_rsp_pack jal@0x4000B01C links r31=0x4000B024, calls
 * rsp_matrix_pack as a host C call; rsp_matrix_pack falls off at 0x40021A9C
 * into main_island_40021aa0@0x40021AA0 which restores $ra:=$t9 and ends
 * `jr $ra`; pre-fix the edge longjmped to the drain, the island retired the
 * driver, and the main-loop cont route demanded a registry key for the plain
 * return cell 0x4000B024 — rc=42. Post-fix the C chain carries it.)
 *
 * PART B — active-caller fast return: a `jr $reg` island return lowered to
 * IJIM_TAIL_EDGE(ctx->rN) normally longjmps to the driver drain and demands a
 * registry key for the target. When ALL of the exact guards below hold, the
 * transfer is instead a NORMAL C RETURN into the armed ijim_exec_tail_contig
 * frame (the ACTIVE C CALLER):
 *   G-a  the firing edge's target pc == the $ra value captured at the caller's
 *        contig call site (slot.ra), the innermost armed slot of THIS driver
 *        (slot.owner == g_cur);
 *   G-b  that $ra == the $ra the caller body held AT ITS OWN ENTRY (entry_ra —
 *        the caller never wrote $ra since entering, so the link belongs to the
 *        body directly below it on the C stack, whose es6-jalink post-call
 *        continuation is the compiled text of the target cell);
 *   G-c  the caller was entered HOST-JAL nested (NOT driver-dispatched): a
 *        driver-entered caller would C-unwind past the drain loop that the old
 *        path needed for its continuation; those keep the drain path.
 *   G-d  the innermost recorded body entry IS the slot's island (the edge
 *        belongs to the island body itself — no deeper body entered since the
 *        island's prologue; conservative: island->jal->edge traversals keep the
 *        legacy drain);
 *   G-e  the firing frame lies DEEPER than the caller's frame (stack discipline
 *        invariant; catches slot-chain corruption).
 * Mismatches fall through to the unchanged IJIM_TAIL_EDGE drain. Cross-region
 * and unkeyed targets keep the existing edge machinery. NO key is ever installed
 * here (owner directive: make holes not-fire, never paper over them).
 *
 * The active-caller ledger is fed from ijim_cpu_block_charge — the ONLY corpus
 * chokepoint that sees every body entry (emitted first statement of every
 * region head; ijim_exec_funcs_name_at() gates it to heads only). Each entry
 * records {pc, $ra at entry, entry mode (driver flag consumed), body frame
 * base}; entries are popped by frame-address discipline (a body at a shallower
 * frame than a recorded entry proves that entry's body has returned), so the
 * ledger needs no corpus return hook and is conservative under cross-thread
 * frame interleavings (lookup miss => legacy path).
 *
 * Census parity: every transfer the legacy drain accounted (g_tail_total,
 * per-arm arm_transfers, peak, G1 consec bookkeeping, [evRT] route-1 note,
 * fhFH299 arrival observer) is accounted identically by cr517_note_transfer()
 * at the contig call (island hop) and at the fast return (ra hop), so the
 * SUMMARY tail_xfers/tail_peak banner is untouched. The guest-visible clock
 * DOES differ where the legacy drain re-entered a keyed body and re-billed its
 * head charge (the fast return runs the same words inline with no re-entry):
 * that over-billing is removed, which is closer to the 1-cycle-per-retired-
 * instruction charge law; declared class-A mechanism change, forensics in
 * docs/cReturnTailFixCR517_impl_2026-11-27.md.
 *
 * _DBG witness (stderr-only, default OFF): env IJIM_DBG_CR517_TAILWIT prints
 * every A hit (contig direct call executed) and B hit (fast return fired) with
 * {target_pc, caller_ra, island, tick}. Unset => zero prints, zero getenv in
 * the hot path beyond one static resolve.                                */
typedef struct cr517_slot {
    jmp_buf  jb;                            /* resume point in the caller      */
    uint32_t ra;                            /* $ra captured at the contig call */
    uint32_t island_pc;                     /* island registry head entered    */
    uint32_t entry_ra;                      /* caller's $ra at ITS entry       */
    int      entry_ok;                      /* ledger resolved the caller      */
    int      entry_host;                    /* caller host-jal nested (G-c)    */
    void    *owner;                         /* driver instance (G-a)           */
    char    *frame;                         /* caller body frame base (G-e)    */
    struct cr517_slot *prev;
} cr517_slot_t;

#define CR517_LEDGER_MAX 256
typedef struct cr517_ledger_ent {
    uint32_t pc;
    uint32_t ra;                            /* machine $ra at body-head entry  */
    int      mode_driver;                   /* entered under a driver dispatch */
    char    *frame;                         /* body frame base                 */
} cr517_ledger_ent_t;

static cr517_ledger_ent_t g_cr_ledger[CR517_LEDGER_MAX];
static unsigned   g_cr_ledger_n;
static cr517_slot_t *g_cr_top;              /* innermost armed contig slot     */
static uint32_t   g_cr_drv_entry_flag;      /* set before every driver body    */
static uint32_t   g_cr_fh_last;             /* observer producer parity        */
static uint64_t   g_cr517_a_hits, g_cr517_b_hits;

uint64_t ijim_cr517_a_total(void) { return g_cr517_a_hits; }
uint64_t ijim_cr517_b_total(void) { return g_cr517_b_hits; }

static int cr517_wit_armed(void)
{
    static int w = -1;
    if (w < 0) w = getenv("IJIM_DBG_CR517_TAILWIT") ? 1 : 0;
    return w;
}

/* Ledger push from the charge chokepoint (frame = body frame base captured by
 * ijim_exec_mem.c with __builtin_frame_address(1)). */
void ijim_exec_cr517_note_head(uint32_t pc, char *frame)
{
    uint32_t ra = (g_cur && g_cur->m) ? (uint32_t)g_cur->m->r31 : 0u;
    int drv = (int)g_cr_drv_entry_flag;
    g_cr_drv_entry_flag = 0;
    while (g_cr_ledger_n && g_cr_ledger[g_cr_ledger_n - 1].frame <= frame)
        g_cr_ledger_n--;
    if (__builtin_expect(g_cr_ledger_n >= CR517_LEDGER_MAX, 0)) {
        memmove(&g_cr_ledger[0], &g_cr_ledger[1],
                (CR517_LEDGER_MAX - 1) * sizeof g_cr_ledger[0]);
        g_cr_ledger_n = CR517_LEDGER_MAX - 1;
    }
    g_cr_ledger[g_cr_ledger_n].pc          = pc;
    g_cr_ledger[g_cr_ledger_n].ra          = ra;
    g_cr_ledger[g_cr_ledger_n].mode_driver = drv;
    g_cr_ledger[g_cr_ledger_n].frame       = frame;
    g_cr_ledger_n++;
}

void ijim_exec_cr517_body_entry(uint32_t pc, uint32_t ra_at_entry,
                                int driver_entry, char *frame)
{
    while (g_cr_ledger_n && g_cr_ledger[g_cr_ledger_n - 1].frame <= frame)
        g_cr_ledger_n--;                    /* returned (deeper or reused frame)*/
    if (g_cr_ledger_n >= CR517_LEDGER_MAX) {          /* overflow: drop oldest  */
        memmove(&g_cr_ledger[0], &g_cr_ledger[1],
                (CR517_LEDGER_MAX - 1) * sizeof g_cr_ledger[0]);
        g_cr_ledger_n = CR517_LEDGER_MAX - 1;
    }
    g_cr_ledger[g_cr_ledger_n].pc          = pc;
    g_cr_ledger[g_cr_ledger_n].ra          = ra_at_entry;
    g_cr_ledger[g_cr_ledger_n].mode_driver = driver_entry;
    g_cr_ledger[g_cr_ledger_n].frame       = frame;
    g_cr_ledger_n++;
}

/* Innermost record for body (pc, frame); NULL = unknown (fast return disabled,
 * legacy drain preserved). */
static const cr517_ledger_ent_t *cr517_ledger_find(uint32_t pc, const char *frame)
{
    for (unsigned i = g_cr_ledger_n; i-- > 0; ) {
        if (g_cr_ledger[i].frame == frame && g_cr_ledger[i].pc == pc)
            return &g_cr_ledger[i];
    }
    return NULL;
}

int ijim_exec_cr517_take_driver_entry_flag(void)
{
    uint32_t f = g_cr_drv_entry_flag;
    g_cr_drv_entry_flag = 0;
    return (int)f;
}

const recomp_context *ijim_exec_cr517_cur_m(void)
{
    return g_cur ? g_cur->m : NULL;
}

uint32_t ijim_exec_cr517_ledger_top_pc(void)
{
    return g_cr_ledger_n ? g_cr_ledger[g_cr_ledger_n - 1].pc : 0u;
}

/* Census parity for one guest fetch-stream hop that the fast path consumed
 * without the drain loop: identical bookkeeping to the drain accounting block
 * (G1 consec, G2 arm cap, totals, peak, [evRT] route-1, fhFH299 observer).
 * The two backstop raises are replicated with the same triggers so a pathology
 * that the old drain named is still named (refusal classes unchanged). */
static void cr517_note_transfer(uint32_t pc)
{
    tj16_tramp_t *t = g_cur;
    if (t) {
        if (pc == t->last_pc) t->consec_same++;
        else { t->last_pc = pc; t->consec_same = 1u; }
        if (t->consec_same >= TJ16_LIVELOCK_CONSEC) {
            g_tail_last_refuse_pc = pc; g_tail_last_refuse_n = t->consec_same;
            g_cur = t->parent;              /* driver retires BEFORE the raise */
            g_cr_top = t->cr_top;
            ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_LIVELOCK,
                            "successor PC 0x%08x re-entered %u consecutive "
                            "times through the tail-transfer drain with no "
                            "other successor in between (flat fetch-stream "
                            "cycle; named frontier instead of host spin)",
                            pc, t->consec_same);
            abort();
        }
        if (++t->arm_transfers > TJ16_ARM_TRANSFER_CAP) {
            g_tail_last_refuse_pc = pc;
            g_tail_last_refuse_n = t->arm_transfers;
            g_cur = t->parent;
            g_cr_top = t->cr_top;
            ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_LIVELOCK,
                            "tail-transfer drain exceeded %llu successors in "
                            "ONE armed invocation (last pc=0x%08x); runaway "
                            "chain reported as named frontier",
                            (unsigned long long)TJ16_ARM_TRANSFER_CAP, pc);
            abort();
        }
        if (t->arm_transfers > g_tail_peak_arm) g_tail_peak_arm = t->arm_transfers;
    }
    g_tail_total++;
    if (ijim_evrt_active) ijim_evrt_note_route(1, pc);
    if (g_fh_tail_arrival_obs) g_fh_tail_arrival_obs(g_cr_fh_last, pc);
    g_cr_fh_last = pc;
}

/* PART A runtime: the direct-call replacement of a [bn253-fallthrough] edge.
 * caller_head is the statically known registry head of the emitting body (the
 * materializer knows it); it + this frame identify the caller's ledger record. */
static void ijim_exec_tail_contig_impl(uint32_t entry_pc, uint32_t island_pc,
                                       uint32_t caller_head, int force_resume,
                                       recomp_func_t *fn, uint8_t *rdram,
                                       recomp_context *ctx, char *cframe)
{
    const cr517_ledger_ent_t *rec = cr517_ledger_find(caller_head, cframe);

    cr517_slot_t slot;
    memset(&slot, 0, sizeof slot);
    slot.ra         = (uint32_t)ctx->r31;
    slot.island_pc  = entry_pc;
    slot.owner      = (void *)g_cur;
    slot.frame      = cframe;
    slot.prev       = g_cr_top;
    slot.entry_ok   = rec != NULL;
    slot.entry_ra   = rec ? rec->ra : 0u;
    slot.entry_host = rec ? !rec->mode_driver : 0;

    if (cr517_wit_armed())
        fprintf(stderr, "[cr517] kind=A island=0x%08X caller=0x%08X ra=0x%08X "
                "tick=%llu\n", entry_pc, caller_head, slot.ra,
                (unsigned long long)ijim_clock_now(ijim_exec_clock()));
    g_cr517_a_hits++;

    volatile int jv = setjmp(slot.jb);
    if (jv == 0) {
        g_cr_top = &slot;
        cr517_note_transfer(entry_pc);      /* census parity for the island hop */
        /* Identical successor prep to the drain loop (interior resume-target
         * law + [afAF461] interior-arm witness): heads are not interior, but
         * reproduce the formula rather than assume. When force_resume is set
         * (overlay function-split switch transfer into an island body), set
         * ijim_resume_target to entry_pc directly so the island prologue
         * jumps straight to that case label.
         * [iarIAR860] EVIDENCE-GATED ARMING (SUPERSEDED by rda888 WALL #2): it
         * required a cover-class arrival to carry its own return link in $ra
         * (es6-jalink-v2 producer law) and armed nothing otherwise.
         * [runtimeDispatchArmingRDA888] WALL #2: that requirement assumed ll520
         * cover cells can ONLY be entered via `jr $ra`. Ten Cog stack-pop
         * helpers (ovl_island_4102a8e8 + its static_9_/resume_site_ family) save
         * $ra into $t6/$t7, clobber $ra through nested jals and RETURN VIA
         * `jr $t6`/`jr $t7`, so their successors arrive as tail-edge transfers
         * whose ctx->r31 is deliberately NOT the arriving pc. The veto therefore
         * refused legitimate arms (measured twin of this site: TAIL-LIVELOCK-
         * REFUSE pc=0x41029E54 $ra=0x4102A9E4 -> ovl_sub_41029e40 spinning at
         * its own head because no continuation was armed). IAR860's own law text
         * records that its motivating zero-producer hypothesis was FALSIFIED and
         * that the clause is inert on every banked era; removing it changes
         * nothing where it never fired and retires the wall where it did. The
         * arming key is canonicalized so an alias-view arrival publishes the SAME
         * canon value the injected prologue compares against. */
        if (force_resume) {
            ijim_resume_target = entry_pc;
        } else {
            ijim_resume_target =
                ijim_exec_funcs_is_interior(island_pc)
                    ? ijim_ptr_normalize(island_pc) : 0u;
        }
        if (g_af_interior_arm_obs && ijim_resume_target)
            g_af_interior_arm_obs(ijim_resume_target, ctx, 1u, caller_head);
        fn(rdram, ctx);                     /* island runs; plain `jr $ra`
                                             * lowering returns normally; a
                                             * jr-$reg edge either fast-
                                             * returns here or longjmps to the
                                             * drain (slot retired below by the
                                             * driver's snapshot restore)      */
        g_cr_top = slot.prev;               /* normal retirement of the slot   */
    } else {
        /* PART B fast return landed here from ijim_exec_tail_edge. */
        g_cr_top = slot.prev;
    }
}

void ijim_exec_tail_contig(uint32_t island_pc, uint32_t caller_head,
                           recomp_func_t *fn, uint8_t *rdram,
                           recomp_context *ctx)
{
    ijim_exec_tail_contig_impl(island_pc, island_pc, caller_head, 0,
                               fn, rdram, ctx, (char *)__builtin_frame_address(1));
}

void ijim_exec_tail_contig_at(uint32_t entry_pc, uint32_t island_pc,
                              uint32_t caller_head, recomp_func_t *fn,
                              uint8_t *rdram, recomp_context *ctx)
{
    ijim_exec_tail_contig_impl(entry_pc, island_pc, caller_head,
                               entry_pc != island_pc,
                               fn, rdram, ctx, (char *)__builtin_frame_address(1));
}


void          *ijim_exec_tramp_suspend(void)
{
    tj16_tramp_t *c = g_cur;
    if (c) c->cr_top = g_cr_top;            /* [cr517] slot chain rides the driver */
    g_cur = NULL;
    g_cr_top = NULL;
    return c;
}
void           ijim_exec_tramp_resume(void *cookie)
{
    tj16_tramp_t *c = (tj16_tramp_t *)cookie;
    g_cur = c;
    g_cr_top = c ? c->cr_top : NULL;        /* [cr517] restore with the driver */
}
void           ijim_exec_tramp_deactivate(void) { g_cur = NULL; g_cr_top = NULL; }

uint64_t ijim_exec_tail_xfer_total(void) { return g_tail_total; }
uint64_t ijim_exec_tail_xfer_peak(void)  { return g_tail_peak_arm; }
uint32_t ijim_exec_tail_refuse_pc(void)  { return g_tail_last_refuse_pc; }
uint64_t ijim_exec_tail_refuse_count(void) { return g_tail_last_refuse_n; }

/* [runtimeDispatchArmingRDA888] WALL #3 consumer seam: the guest PC of the LAST
 * body entered through a tail-transfer drain since the most recent
 * ijim_exec_tramp_run began, or 0 when that leg drained nothing. A slice whose
 * control left the initial entry body long ago (multi-hop tail chains) still
 * reports only the FINAL executed body, which is what a jr-$ra continuation must
 * be compared against to tell a real self-replay from a legitimate return into
 * the cell the chain was working toward. Pure read of host-side bookkeeping. */
uint32_t ijim_exec_tramp_last_pc(void)   { return g_ijim_tramp_last_drain; }

/* Contract hook invoked by [tj16-tailxfer]-transformed bodies. Never returns
 * on success: the successor runs from the driver loop. */
void ijim_exec_tail_edge(int32_t vram)
{
    if (!g_cur) {
        ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_NO_DRIVER,
                        "tail transfer to vram=0x%08x with NO trampoline driver "
                        "armed (every guest body must be entered via "
                        "ijim_exec_tramp_run after [tj16] corpus transform)",
                        (uint32_t)vram);
        abort();   /* unreachable while unwind hooks behave */
    }
    tj16_tramp_t *t = g_cur;

    /* ---- [cr517] PART B: jr-$reg return fast path (active-C-caller law in
     * the block header above). Fires ONLY when every guard below holds; any
     * mismatch falls through to the UNCHANGED drain/registry machinery.     */
    cr517_slot_t *s = g_cr_top;
    if (s && (uint32_t)vram == s->ra) {
        char probe;
        if (s->owner == (void *)t &&
            s->entry_ok && s->entry_host && s->ra == s->entry_ra &&
            g_cr_ledger_n &&
            g_cr_ledger[g_cr_ledger_n - 1].pc == s->island_pc &&
            (char *)&probe < s->frame) {
            cr517_note_transfer((uint32_t)vram);   /* census parity for hop    */
            g_cr517_b_hits++;
            if (cr517_wit_armed())
                fprintf(stderr, "[cr517] kind=B target=0x%08X caller_ra=0x%08X "
                        "island=0x%08X kind=B tick=%llu\n",
                        (uint32_t)vram, s->ra, s->island_pc,
                        (unsigned long long)ijim_clock_now(ijim_exec_clock()));
            longjmp(s->jb, 2);              /* normal C return into the armed
                                             * ijim_exec_tail_contig frame     */
        }
    }

    t->pending_valid = 1;
    t->pending_pc    = (uint32_t)vram;
    longjmp(t->jb, 1);
}

int ijim_exec_tramp_run(recomp_func_t *first, uint8_t *rdram, recomp_context *m)
{
    tj16_tramp_t self;
    self.pending_valid = 0;
    self.pending_pc = 0u;
    self.consec_same = 0u;
    self.last_pc = 0u;
    self.arm_transfers = 0ull;
    /* [rda888] per-invocation clear (see the publish site below): a read after
     * this driver returns is NONZERO only if a drain-loop successor was entered
     * by it (or by a deeper driver that ran afterwards and did not finish), so
     * the value can under-report but never fabricate an arm.        */
    g_ijim_tramp_last_drain = 0u;
    self.stack_base = (char *)&self;
    self.m = m;                             /* [cr517] active machine          */
    tj16_tramp_t *prev = g_cur;
    g_cur = &self;
    self.parent = prev;                     /* [cr517] enclosing driver        */
    self.cr_top = g_cr_top;                 /* [cr517] slot-chain snapshot     */

    unsigned drained = 0;
    uint32_t from_pc = 0;                 /* [tj16] _DBG producer tracking only */
    uint32_t fh_from_pc = 0;              /* [fhFH299] arrival-producer track   */
    int sjv = setjmp(self.jb);            /* value 1 = a tail edge is pending  */
    if (sjv == 0) {
        g_cr_drv_entry_flag = 1;          /* [cr517] consumed by first() head-charge */
        first(rdram, m);                  /* normal C return falls through      */
    } else {
        /* [cr517] a longjmp from inside an ijim_exec_tail_contig subtree lands
         * here with the contig frames abandoned: retire that slot chain back
         * to this driver's entry snapshot before continuing the drain.       */
        g_cr_top = self.cr_top;
        for (;;) {
            if (!self.pending_valid) break;                 /* nothing queued  */
            uint32_t pc = self.pending_pc;
            self.pending_valid = 0;
            /* [rhFH299 poisonWriterFH299] STARVED-HEAD ADMISSION REDIRECT
             * (src/exec_core/ijim_exec_resumehead.h carries the law): an
             * activation that would begin on a starved interior head enters
             * instead at its upstream side-effect-free producer head, re-
             * materialising the volatile live-in from guest-visible memory
             * exactly as every corpus edge does via its delay-slot reload.
             * Value-transparent when the era already carries the correct value
             * (the reload target is a provably constant cell); repairs the
             * measured half-era strands. Placed ABOVE the G1/G2 guards so ALL
             * successor bookkeeping keys on one consistent lawful pc. */
            {
                const uint32_t rh_lawful = ijim_rh_lawful_head(pc);
                if (rh_lawful) pc = rh_lawful;
            }
            /* G1 consecutive-identical-successor livelock guard. */
            if (pc == self.last_pc) self.consec_same++;
            else { self.last_pc = pc; self.consec_same = 1u; }
            if (self.consec_same >= TJ16_LIVELOCK_CONSEC) {
                g_tail_last_refuse_pc = pc; g_tail_last_refuse_n = self.consec_same;
                g_cur = prev;             /* driver retires BEFORE the raise   */
                g_cr_top = self.cr_top;   /* [cr517] retire abandoned slots    */
                ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_LIVELOCK,
                                "successor PC 0x%08x re-entered %u consecutive "
                                "times through the tail-transfer drain with no "
                                "other successor in between (flat fetch-stream "
                                "cycle; named frontier instead of host spin)",
                                pc, self.consec_same);
                abort();
            }
            /* G2 absolute per-arm cap. */
            if (++self.arm_transfers > TJ16_ARM_TRANSFER_CAP) {
                g_tail_last_refuse_pc = pc;
                g_tail_last_refuse_n = self.arm_transfers;
                g_cur = prev;
                g_cr_top = self.cr_top;   /* [cr517] retire abandoned slots    */
                ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_LIVELOCK,
                                "tail-transfer drain exceeded %llu successors in "
                                "ONE armed invocation (last pc=0x%08x); runaway "
                                "chain reported as named frontier",
                                (unsigned long long)TJ16_ARM_TRANSFER_CAP, pc);
                abort();
            }
            /* G3 host-stack watermark: below this driver frame only tramp-loop
             * recursion could ever appear; genuine JAL nesting lives INSIDE a
             * single body call and never reaches here deeper than one hop. */
            {
                char probe;
                size_t depth = (size_t)(self.stack_base - &probe);
                if (depth > TJ16_STACK_WATERMARK) {
                    g_tail_last_refuse_pc = pc;
                    g_tail_last_refuse_n = self.arm_transfers;
                    g_cur = prev;
                    g_cr_top = self.cr_top; /* [cr517] retire abandoned slots  */
                    ijim_exec_raise(IJIM_EXEC_RAISE_TAIL_NO_DRIVER,
                                    "host-stack watermark %zu bytes at successor "
                                    "0x%08x: recursive lowering reintroduced under "
                                    "the trampoline (regression signal; NOT rc=139)",
                                    depth, pc);
                    abort();
                }
            }
            ijim_exec_note_lookup_ctx("tail", from_pc, pc, m);
            recomp_func_t *fn = ijim_exec_funcs_get(pc);   /* NULL policy raises */
            drained++;
            g_tail_total++;
            if (g_tail_peak_arm < self.arm_transfers) g_tail_peak_arm = self.arm_transfers;
            /* [tj16] forensic arm (_DBG sentinel class): witness the successor
             * stream + $s0/$t0 walk-snapshot registers without it being on any
             * default path (unset env => zero prints, behavior identical). */
            {
                static int txdbg = -1;
                if (txdbg < 0) txdbg = getenv("IJIM_DBG_TAILX") ? 1 : 0;
                if (txdbg && (self.arm_transfers <= 300u ||
                              (self.arm_transfers % 250000ull) == 0)) {
                    const char *nm = ijim_exec_funcs_name_at(pc);
                    fprintf(stderr, "[tailx] #%llu from=0x%08x -> 0x%08x %-34s "
                            "s0=0x%08X s1=0x%08X t0=0x%08X k0=0x%08llX "
                            "v0=0x%08llX tick=%llu\n",
                            (unsigned long long)self.arm_transfers, from_pc,
                            pc, nm ? nm : "?",
                            (unsigned)m->r16, (unsigned)m->r17, (unsigned)m->r8,
                            (unsigned long long)m->r26,
                            (unsigned long long)m->r2,
                            (unsigned long long)ijim_clock_now(ijim_exec_clock()));
                    /* [tj16] LIVE-DISPATCH probe: recompute the exact __osIntOff-
                     * Table/__osIntTable chain (VA bases baked at C8E8/C8F4) from
                     * LIVE RDRAM so table-driven dispatch targets are auditable
                     * against the ROM-file guesswork in mipsdump_tj16.py. */
                    if (pc == 0x4003C8D0u) {
                        uint32_t s0v = (uint32_t)m->r16, t1v = s0v & 0xFF00u;
                        uint32_t idxv = t1v >> 12;
                        if (!idxv) idxv = (t1v >> 8) + 16u;
                        uint8_t obyte = *ijim_exec_ref8u(
                            (gpr)(int32_t)(0x40040000 + idxv + 0x55E0));
                        uint32_t hv = *ijim_exec_ref32u(
                            (gpr)(int32_t)(0x40040000 + obyte + 0x5600));
                        fprintf(stderr, "[tailx]   DISPATCH s0=0x%08X idx=%u "
                                "off_byte=0x%02X live_handler=0x%08X\n",
                                s0v, idxv, obyte, hv);
                        /* [tj16] window: PA 0x455EC..0x455FF each idle dispatch
                         * (bounded by arm_transfers<=300 cap above). */
                        fprintf(stderr, "[tailx]   BYTES EC..FF: ");
                        for (int q = 0xC; q < 0x14; q++)
                            fprintf(stderr, "%02X ",
                                *ijim_exec_ref8u((gpr)(int32_t)(
                                    0x400455E0 + q)));
                        fprintf(stderr, "\n");
                        /* One-shot census: LIVE off-table over both tables.
                         * Canonical ROM content (signature-verified at file
                         * 0x461e0): 00 14 18 18 1C 1C 1C 1C 20*8 | 00 04 08
                         * 08 0C*4 10*8 ; intTable CB88/CB50/CB30/C994/C940/
                         * CAD4/C908/C914/C920. */
                        static int tbl_done;
                        if (!tbl_done) {
                            tbl_done = 1;
                            fprintf(stderr, "[tailx]   OFFTABLE live: ");
                            for (int q = 0; q < 32; q++)
                                fprintf(stderr, "%02X%s",
                                    *ijim_exec_ref8u((gpr)(int32_t)(
                                        0x400455E0 + q)), q==15?" | ":" ");
                            fprintf(stderr, "\n[tailx]   INTTABLE live: ");
                            for (int q = 0; q < 9; q++)
                                fprintf(stderr, "%08X ",
                                    *ijim_exec_ref32u((gpr)(int32_t)(
                                        0x40045600 + q*4)));
                            fprintf(stderr, "\n");
                        }
                    }
                }
            }
            self.last_pc = pc;                         /* producer for next line */
            /* [runtimeDispatchArmingRDA888] WALL #3 producer: publish the LAST
             * successor THIS driver entered through the drain, canonicalized so
             * an arrival expressed in any segment view publishes ONE value (the
             * same law as the arming key above). Cleared at every ijim_exec_tramp_run
             * entry, so after a completed leg a NONZERO read proves THAT leg
             * drained >= 1 successor; a deeper driver entering mid-leg may take
             * over the publication, which only ever UNDER-reports (the app then
             * falls back to its pre-existing initial-entry-PC rule), never
             * invents a fresh arm. Read-only telemetry: this file makes no
             * dispatch decision from it.                                     */
            g_ijim_tramp_last_drain = ijim_ptr_normalize(pc);
            /* [evRT P-1] route-1 census: tail-edge successor arrival (a body
             * reaching fetch via the driver drain never passes fre_body_enter).
             * READ-only counters behind composition-root sentinel flag.       */
            if (ijim_evrt_active) ijim_evrt_note_route(1, pc);
            /* [cp26] TOTAL set/clear chokepoint #1 (with fre_body_enter):
             * only an interior-marked successor may carry a resume target into
             * its body prologue; every ordinary transfer zeroes it.
             * [iarIAR860] SUPERSEDED return-link evidence gate ((uint32_t)m->r31
             * == pc) removed here by [runtimeDispatchArmingRDA888] WALL #2: the
             * Cog stack-pop helpers end their bodies with `jr $t6`/`jr $t7`, so a
             * cover-cell successor legitimately arrives with a foreign-era link
             * in $ra; keeping the veto refused those arms and livelocked the
             * drain onto ovl_sub_41029e40's head. Registry-class cp26/cs562
             * interiors were already membership-gated and are unchanged; the
             * clause never fired on any banked era (IAR860's own census), so this
             * is inert everywhere except the walled legs. Canonicalized key. */
            ijim_resume_target =
                ijim_exec_funcs_is_interior(pc)
                    ? ijim_ptr_normalize(pc) : 0u;
            /* [afAF461] read-only interior-arm witness (seam law above): a
             * NONZERO set here is a parked-continuation REVIVAL entering an
             * interior cp26 alias head mid-slice (route 1). Unarmed NULL:
             * one static load + branch. */
            if (g_af_interior_arm_obs && ijim_resume_target)
                g_af_interior_arm_obs(ijim_resume_target, m, 2u, fh_from_pc);
            /* [fhFH299] read-only tail-arrival witness (see seam law at the
             * static above): names (producer, arriving) PCs BEFORE the body
             * call. Never raises. */
            if (g_fh_tail_arrival_obs) g_fh_tail_arrival_obs(fh_from_pc, pc);
            fh_from_pc = pc;
            g_cr_fh_last = pc;              /* [cr517] observer producer parity */
            g_cr_drv_entry_flag = 1;        /* [cr517] successor is driver-entry */
            fn(rdram, m);                                 /* returns or edges    */
        }
    }
    g_cur = prev;                        /* normal retirement path              */
    g_cr_top = self.cr_top;              /* [cr517] normal path already popped
                                          * its contig slots; belt-and-suspenders
                                          * against a contig frame retired by a
                                          * deeper normal return                */
    return (int)drained;
}
