/* ijim_v2 — Phase-1b EXECUTION CORE: runtime hook entry points.
 *
 * Every entry point here is one row of scripts/v2hooks_lane/hooks_spec.jsonl
 * (sha 4402670d...). Signatures are contract-frozen (ijim_recomp_contract.h).
 * Each hook flushes MEM_* proxy slots FIRST — the invariant that makes the
 * lvalue proxy-slot data path (ijim_exec_mem.c) equivalent to direct access
 * across hook boundaries.
 *
 * Row map:  seq 36 cop0_status_read | seq 37 cop0_status_write |
 *           seq 38 do_break | seq 45 get_function (+14 LOOKUP_FUNC macro) |
 *           seq 46 pause_self | seq 47 recomp_cache_op |
 *           seq 48 recomp_cp0_eret | seq 49 recomp_tlb_op |
 *           seq 34 cop0_reg_read | seq 35 cop0_reg_write |
 *           seq 52 switch_error | (recomp_syscall_handler: contract-declared,
 *           zero measured sites — explicit named TODO seam) |
 *           (recomp_cp0_sync: fork hook, zero measured sites — REPORT).
 */
#include "exec_core/ijim_recomp_contract.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_ctx.h"
#include "exec_core/ijim_exec_funcs.h"
#include "exec_core/ijim_exec_mem.h"
#include "exec_core/ijim_exec_tlb.h"
#include "exec_core/ijim_exec_cache.h"

#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"      /* [rda888] ijim_ptr_normalize             */
#include "l2_substrate/threads.h"

#include <stdio.h>

/* [capWindowsNF347] App-composition-root tick-cap edge consulted at the
 * COMPLETION of the pause service (pause_self tail). Weak extern + NULL
 * guard: identical link-time activation law to ijim_app_clock_service /
 * ijim_app_anchor_take_probe (src/exec_core/ijim_exec_mem.c) -- binaries
 * that link exec_core without the app composition root resolve NULL and
 * keep pure pause accounting. See pause_self for the placement law. */
__attribute__((weak)) extern void ijim_app_tick_cap_edge(const char *site);

/* ---- contract data: section_addresses (declared in recomp_contract.h) -----
 * Consumed only by the GET_IMM_HI/LO macro family. MEASURED: zero references
 * in the entire pinned green corpus (fork emits absolute immediates for the
 * ELF target). The AUTHORITATIVE values are LOADER supply (L1 rom image +
 * overlay loader own the section bases); this substrate therefore owns ONLY
 * the seam, never authors values (zero-fabrication law). NULL default: any
 * future body that starts dereferencing this before the loader wires it is a
 * hard host segfault — the Phase-1b walk leg that first needs it must call
 * ijim_exec_set_section_addresses() (named seam: section-table-seam). */
int32_t *section_addresses = NULL;
void ijim_exec_set_section_addresses(int32_t *tbl) { section_addresses = tbl; }

/* Guard: generated code always passes the machine context bound at init. A
 * different ctx means a context-switch model exists that this substrate has
 * NOT implemented yet (dispatch-thread context swap = Phase-1b walk scope);
 * refuse rather than silently using the wrong Status register.
 * TODO(P1b-walk): when __osDispatchThread-style bodies start swapping
 * contexts, this check becomes the re-bind seam (named: ctx-rebind-seam). */
static recomp_context *machine_ctx(recomp_context *seen, const char *hook) {
    ijim_exec_context_t *owner = ijim_exec_context_bound();
    recomp_context *bound = owner ? &owner->ctx : NULL;
    if (!bound) {
        ijim_exec_raise(IJIM_EXEC_RAISE_CTX_MISMATCH,
                        "%s: no machine context bound (ijim_exec_context_bind missing)", hook);
    }
    if (seen != bound) {
        ijim_exec_raise(IJIM_EXEC_RAISE_CTX_MISMATCH,
                        "%s: ctx=%p differs from bound machine ctx=%p "
                        "(ctx-rebind-seam unimplemented)", hook, (void*)seen, (void*)bound);
    }
    return bound;
}

/* ---- seq 45/14: get_function + LOOKUP_FUNC -------------------------------- */
recomp_func_t *get_function(int32_t vram) {
    /* [evRT P-1] route-2 census: keyed/jr consumption (covers [dp97]/registry
     * alias-key arrivals incl. any 0x8______ form entering resolution). Watched
     * heads are all registered, so pre-resolution note cannot over-count.     */
    const uint32_t raw = (uint32_t)(int64_t)vram;
    if (ijim_evrt_active) ijim_evrt_note_route(2, raw);
    /* Canonicalization + NULL policy inside (ijim_exec_funcs.c). */
    recomp_func_t *fn = ijim_exec_funcs_get(raw);
    /* ---- [runtimeDispatchArmingRDA888] WALL #1: THIS is the third total
     * set/clear chokepoint the cp26 law always needed. Every LOOKUP_FUNC /
     * non-tail `jalr $reg` arrival resolves HERE (~238 sites), yet only the
     * two slice-entry chokepoints armed ijim_resume_target, so a guest-authored
     * call into an INTERIOR resume alias entered its containing body at the
     * HEAD instead of the alias label (measured fatal: Cog verb 0x133 jalr $t0
     * -> intra_resume_4102AA98 ran ovl_island_4102a8e8 head 0x4102A8E8, which
     * hands a RAW Thing ID in $a1 where the interior expects a Thing pointer =>
     * MEM-ALIGN-REFUSE addr32=0x20E). Registry-marked interiors arm on plain
     * membership (the cs562 back-edge class); cover-class cells do NOT arm here,
     * because a data-flow lookup carries no suspended-continuation evidence --
     * those keep the return-link-free arming of the trampoline/FRE chokepoints.
     * Non-interiors zero it: same TOTAL set/clear discipline as both twins. */
    const uint32_t canon = ijim_ptr_normalize(raw);
    ijim_resume_target =
        (ijim_exec_funcs_is_interior(canon) &&
         !ijim_exec_funcs_is_cover_interior(canon)) ? canon : 0u;
    return fn;
}

/* [diag-lookup] ctx-carrying dispatch (see contract header). Records
 * the caller for the miss path in ijim_exec_funcs_get, then resolves
 * exactly as get_function. IJIM_DIAG_LOOKUP_LOG=N additionally logs
 * the first N dispatches (format self-test; off by default). */
recomp_func_t *get_function_ctx(int32_t vram, recomp_context *ctx)
{
    ijim_exec_note_lookup_caller(ctx ? (uint32_t)ctx->r31 : 0u,
                                 ctx ? (uint32_t)ctx->r25 : 0u,
                                 ctx ? (uint32_t)ctx->r4 : 0u,
                                 ctx ? (uint32_t)ctx->r29 : 0u);
    {
        static int diag_left = -1;
        if (diag_left < 0) {
            const char *e = getenv("IJIM_DIAG_LOOKUP_LOG");
            diag_left = e ? atoi(e) : 0;
        }
        if (diag_left > 0) {
            const uint32_t cpc = ctx ? (uint32_t)ctx->r31 : 0u;
            const char *cname = cpc ? ijim_exec_funcs_name_at(cpc) : NULL;
            diag_left--;
            fprintf(stderr,
                    "[diag-lookup] call target=0x%08x caller_pc=0x%08x caller=%s\n",
                    (uint32_t)vram, cpc, cname ? cname : "(unknown)");
        }
    }
    return get_function(vram);
}

/* ---- seq 36/37: cop0_status_read / cop0_status_write ---------------------- */
/* schedRedispS3 [srd]: defined here (used by status_write below; setter lives
 * next to the eret-sink further down). */
static void (*g_status_observer)(uint32_t value);

gpr cop0_status_read(recomp_context *ctx) {
    recomp_context *m = machine_ctx(ctx, "cop0_status_read");
    /* MFC0 view is sign-extended (ares interpreter-scc.cpp:312
     * rt.u64 = s32(getControlRegister(rd))). */
    return (gpr)(int32_t)ijim_exec_cp0_status_read(m);
}

void cop0_status_write(recomp_context *ctx, gpr value) {
    recomp_context *m = machine_ctx(ctx, "cop0_status_write");
    ijim_exec_cp0_status_write(m, (uint32_t)value);
    /* schedRedispS3 [srd]: optional composition-root observer at the ONE
     * privileged-register write every emitted copy of __osDispatchThread
     * performs between publishing __osRunningThread and its context-restore
     * loads. The green layer freezes outgoing trees here (the architecturally
     * last shared instruction before per-thread register truth takes over).
     * NULL observer (every other binary) => behavior byte-identical. */
    if (g_status_observer) g_status_observer((uint32_t)value);
}

/* ---- seq 34/35: cop0_reg_read / cop0_reg_write ---------------------------- */
gpr cop0_reg_read(recomp_context *ctx, int reg) {
    machine_ctx(ctx, "cop0_reg_read");
    /* Reads are pure register-file views (hooks_spec seq 34 determinism:
     * "Count/Compare MUST be tick-derived" — enforced inside cp0_get via the
     * bound clock; no host time participates). */
    return (gpr)(int32_t)ijim_exec_cp0_get(reg);
}

/* [greenRegfileGD321 BEGIN] guest-visible CP0 write observer (see the law block
 * on cop0_reg_write below). NULL default (every other binary + every other
 * composition root): one static load + branch per cp0 write; behavior is
 * byte-identical (same contract class as g_status_observer above). */
static void (*g_cp0_write_observer)(recomp_context *m, int reg, gpr value);
void ijim_exec_set_cp0_write_observer(void (*obs)(recomp_context *, int, gpr)) {
    g_cp0_write_observer = obs;
}
/* [greenRegfileGD321 END] */

void cop0_reg_write(recomp_context *ctx, int reg, gpr value) {
    recomp_context *m = machine_ctx(ctx, "cop0_reg_write");
    ijim_exec_cp0_put(reg, (uint32_t)value);
    /* [greenRegfileGD321] The composition root may observe every GUEST-authored
     * CP0 register write AT this single contract chokepoint. This is the ONLY
     * host seam through which emitted `mtc0` instructions reach CP0, so an mtc0
     * of EPC (reg 14) executed by corpus code is exactly observable here. MEASURED
     * uniqueness receipt for the cure law: the ENTIRE pinned green corpus emits
     * `cop0_reg_write(ctx, 14, ...)` at EXACTLY THREE sites, all three being the
     * same ROM word 0x4003CF1C (`mtc0 $k1, EPC`, fed by 0x4003CF18
     * `lw $k1, 0x11C($k0)`) inside the three emitter copies of the dispatch
     * context-restore tail (gen/recomp/ijim_game.c :123085 os_thread_suspend_park,
     * :697058 os_dispatch_next_thread, :768993 main_island_4003ce94). Host-side
     * exception-delivery EPC staging calls ijim_exec_cp0_put() directly and does
     * NOT pass through this hook. Observer writes NOTHING to guest state.       */
    if (g_cp0_write_observer) g_cp0_write_observer(m, reg, value);
    /* [greenRegfileGD321 END] */
}

/* ---- seq 49: recomp_tlb_op ------------------------------------------------ */
void recomp_tlb_op(recomp_context *ctx, int op) {
    machine_ctx(ctx, "recomp_tlb_op");
    /* [tlb64] forensic attribution latch (_DBG class only; see
     * exec_core/ijim_exec_tlb.h). Level-0 here IS the emitted corpus body's
     * return address, which nm maps back to the ROM site (corpus bodies are
     * named by guest vaddr). Zero behavioural effect. */
    ijim_exec_tlb_note_caller(__builtin_return_address(0));
    ijim_exec_tlb_op(op);   /* flushes slots first (map mutation hazard) */
}

/* ---- seq 47: recomp_cache_op ---------------------------------------------- */
void recomp_cache_op(recomp_context *ctx, uint32_t address, int op) {
    machine_ctx(ctx, "recomp_cache_op");
    ijim_exec_cache_op(address, op);  /* labeled architectural no-op + G6 TODO */
}

/* ---- seq 48: recomp_cp0_eret ---------------------------------------------- */
/* miIntDeliverS1: optional composition-root sink for ERETs that COMPLETE an
 * interrupt-handler body delivered through the exec seam. When armed (app sets
 * it around such a call), the hook applies the register side per the cited
 * model and hands control back to the step driver instead of aborting; the
 * PC transfer stays DECLARED (G1): resumption continues from guest-visible
 * scheduler state. Outside a delivered handler the legacy raise-and-report is
 * unchanged (preserves every pre-existing binary's behavior). */
static void (*g_eret_sink)(recomp_context *m, uint32_t epc);
void ijim_exec_set_eret_sink(void (*sink)(recomp_context *, uint32_t)) {
    g_eret_sink = sink;
}

/* schedRedispS3 [srd]: SR-write observer (see cop0_status_write above). */
void ijim_exec_set_status_observer(void (*obs)(uint32_t value)) {
    g_status_observer = obs;
}

void recomp_cp0_eret(recomp_context *ctx) {
    recomp_context *m = machine_ctx(ctx, "recomp_cp0_eret");
    /* Register-side effects per the cited model FIRST (ares interpreter-scc.cpp
     * :291-303), then REPORT: the emitted C model has NO guest-PC seam, so the
     * PC restore physically cannot happen here (hooks_spec seq 48 + gap G1 +
     * governance item 39). Reaching eret means an exception-handler island
     * executed under SYNCHRONOUS-FIRST scope that never delivers exceptions —
     * that itself is the anomaly to report. */
    /* [wbf899P1] name the re-entering machinery BEFORE the register side:
     * level-0 return address identifies the corpus body (or, for TCO'd single-
     * eret bodies whose call became a tail jump, its caller continuation) that
     * executed THIS eret word. Gated inside the setter on IJIM_DBG_IEEDGE;
     * unarmed cost = one predictable branch. See block in ijim_exec_cp0.c.   */
    ijim_exec_cp0_eret_note_caller((uintptr_t)__builtin_return_address(0));
    uint32_t epc = ijim_exec_cp0_eret_apply_register_side();
    /* schedRedispS3: a sink now OWNS the transfer completely -- either it never
     * returns (legacy ISR longjmp) or its return IS the post-ERET continuation
     * (green frozen-tree resume: hardware-equivalent flow up through the
     * epilogue/caller chain). The raise below stays untouched for every binary
     * that does not install a persistent sink (unchanged default law). */
    if (g_eret_sink) { g_eret_sink(m, epc); return; }
    ijim_exec_raise(IJIM_EXEC_RAISE_ERET_NO_PC_SEAM,
                    "eret executed; register side applied; PC-restore target EPC=0x%08x "
                    "cannot be installed in the recomp C model (G1 exception model absent)",
                    epc);
}

/* ---- fork hook: recomp_cp0_sync (zero measured sites) ----------------------
 * The fork emits it for `sync`; the green output contains 0 sites (spec §5).
 * No measured guest behavior exists; inventing one (fence ordering etc.)
 * would author unstated semantics — REPORT instead. */
void recomp_cp0_sync(recomp_context *ctx) {
    machine_ctx(ctx, "recomp_cp0_sync");
    ijim_exec_mem_flush_all();   /* keep the memory window exact up to here */
    ijim_exec_raise(IJIM_EXEC_RAISE_SYNC_UNMODELED,
                    "sync executed but has ZERO measured emission sites; behavior unmodeled");
}

/* ---- seq 38: do_break ------------------------------------------------------ */
void do_break(uint32_t vram) {
    /* TRAP POLICY DECISION (hooks_spec seq 38: "hard abort vs deliver
     * exception DECISION-NEEDED"). Chosen: deterministic REPORT-abort, per
     * governance item 39 synchronous-first (exception delivery to the guest
     * vector is async-model scope; 211 sites are guest assert/panic paths —
     * reaching one IS a hard anomaly). The vram is printed for diagnosis. */
    ijim_exec_mem_flush_all();
    ijim_exec_raise(IJIM_EXEC_RAISE_BREAK_TRAP,
                    "break instruction at guest vram=0x%08x", vram);
}

/* ---- seq 52: switch_error -------------------------------------------------- */
void switch_error(const char *func, uint32_t vram, uint32_t jtbl) {
    /* hooks_spec seq 52: "deterministic abort with (func,vram,jtbl)
     * diagnostics for unmatched jump-table indices; wire to gate harness".
     * Wire-in to src/gates happens at root-CMake integration (their lane);
     * until then the diagnostics are the contract. */
    ijim_exec_mem_flush_all();
    ijim_exec_raise(IJIM_EXEC_RAISE_SWITCH_ERROR,
                    "unmatched jump-table index: func=%s vram=0x%08x jtbl=0x%08x",
                    func ? func : "?", vram, jtbl);
}

/* ---- contract: recomp_syscall_handler — EXPLICIT UNIMPLEMENTED SEAM --------
 * Contract-declared, ZERO emission sites in the green output (hooks_spec meta
 * contract_declared_but_unreferenced). TODO(syscall-seam): when the fork
 * starts routing `syscall` instructions (or the G1 exception model lands so
 * vectors can reach it), wire (rdram, ctx, instruction_vram) to the guest
 * syscall dispatcher (libultra __apiNew.../__sys_checkbootfuncs chain).
 * Until then: refuse loudly, never silently no-op a control transfer. */
void recomp_syscall_handler(uint8_t *rdram, recomp_context *ctx, int32_t instruction_vram) {
    (void)rdram;
    machine_ctx(ctx, "recomp_syscall_handler");
    ijim_exec_mem_flush_all();
    ijim_exec_raise(IJIM_EXEC_RAISE_SYSCALL_UNIMPL,
                    "recomp_syscall_handler reached (instruction_vram=0x%08x) — "
                    "TODO(syscall-seam) unimplemented by design",
                    (uint32_t)instruction_vram);
}

/* ---- seq 46: pause_self ---------------------------------------------------- */
void pause_self(uint8_t *rdram) {
    (void)rdram;
    /* Emitted for compiled `j self` idle loops (measured: 6 sites in
     * thread/entry worker loops). Contract per hooks_spec seq 46:
     * cooperative-scheduler yield + simulated-clock advance; NEVER host
     * sleep. Cooperation with l2_substrate/threads.c WITHOUT modifying it:
     * we ATTRIBUTE the yield to the scheduler's current thread via the public
     * read-only accessor (ijim_sched_current) — the outer driver owns
     * re-stepping; re-entering ijim_sched_step from inside a step would
     * re-select the current READY thread (documented scheduler model). */
    ijim_exec_mem_flush_all();

    const ijim_clock_t *clk = ijim_exec_clock();
    if (clk) {
        /* The clock object is const to readers; advancing goes through the
         * mutator the substrate already owns (threads.c timer driver uses the
         * same). Cast is the single sanctioned mutation site in exec_core. */
        ijim_clock_advance((ijim_clock_t *)clk, ijim_exec_pause_ticks_per_pause());
    }
    uint64_t seq = 0;
    ijim_exec_note_pause(&seq);
    ijim_thread_t *cur = ijim_sched_current();
    if (cur) {
        /* Attribution only: records that THIS thread id last paused at pause
         * event #seq (tests observe via the pause attribution getters). */
        ijim_exec_pause_attr_note(cur->id, seq);
    }
    /* [capWindowsNF347] W3 completion edge -- PAUSE window (6a window #3:
     * "mid-body" pause ticks-per-pause). The pause's charge/service
     * sequence (mem flush + IJIM_EXEC_PAUSE_TICKS advance + pause note +
     * thread attribution) is COMPLETE at this point; the cap predicate runs
     * AFTER the sequence, never inside the ISR-critical stretch the yield
     * sits in, so the enclosing guest body is not stopped mid-handler.
     * A cap crossed by the pause's own charge now dies at THIS edge
     * (overshoot <= IJIM_EXEC_PAUSE_TICKS - 1) instead of riding to the
     * enclosing body return. Weak extern + NULL guard: same link-time
     * activation law as ijim_app_clock_service (ijim_exec_mem.c); the edge
     * only TERMINATES -- zero scheduling decisions, zero guest writes, zero
     * wall-clock reads. */
    if (ijim_app_tick_cap_edge) ijim_app_tick_cap_edge("pause-service");
}

/* pause attribution telemetry (kept here; simple scalars, single-threaded). */
static int      g_pause_attr_thread = -1;
static uint64_t g_pause_attr_seq = 0;
void ijim_exec_pause_attr_note(int thread_id, uint64_t seq) {
    g_pause_attr_thread = thread_id;
    g_pause_attr_seq = seq;
}
int      ijim_exec_pause_attr_thread(void) { return g_pause_attr_thread; }
uint64_t ijim_exec_pause_attr_seq(void)    { return g_pause_attr_seq; }
