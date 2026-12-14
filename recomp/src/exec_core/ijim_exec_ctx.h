/* ijim_v2 — Phase-1b EXECUTION CORE: guest register file (recomp_context).
 *
 * The struct layout below is the CONTRACT layout from
 * ~/git_repos/N64ModernRuntime/N64Recomp/include/recomp.h @ pin
 * 598ce2080004a5672d604dceadbda436045307b7 (header sha190dd641...):
 * 32 GPRs as `gpr` (uint64), 32 FPRs as the `fpr` union, uint64 hi/lo,
 * uint32_t* f_odd, uint32_t status_reg, uint8_t mips3_float_mode.
 * Generated bodies index these fields by name; the layout is FROZEN by the
 * codegen contract and is reproduced verbatim in ijim_recomp_contract.h.
 *
 * This module owns the f_odd BINDING.  Since [fprPairSemanticsFQ529] the
 * binding is an ALIAS into the contract register file
 * (`ctx.f_odd = (uint32_t *)&ctx.f0`), which is what VR4300 FR=0 pair-single
 * semantics require: odd register n IS the high half of pair (n-1, n).  The
 * pre-cure design kept a separate 64-slot backing array, which made the odd
 * register's 32-bit view and its .d view two different storages (see
 * docs/trigExecAutopsyMA526_impl_2026-11-27.md, class E_semantics).
 *
 * hi/lo: the generated bodies use per-body locals `uint64_t hi, lo, result`
 * fed into ctx->hi / ctx->lo (hooks_spec §5 "Context-field data-side
 * requirements" — there are NO lo/hi symbols); the contract fields provide the
 * machine-level pair.
 */
#ifndef IJIM_V2_EXEC_CTX_H
#define IJIM_V2_EXEC_CTX_H

#include <stddef.h>

#include "exec_core/ijim_recomp_contract.h"

/* f_odd capacity.  PRE-CURE this was a separately allocated backing array; under
 * the [fprPairSemanticsFQ529] FR=0 pair law it is the capacity the ALIASED
 * register file itself provides: 32 fpr unions x 2 uint32 slots = 64.  The
 * largest index the emission form can ask for is IJIM_FODD_IDX(31) == 61
 * (f31 -> f30.u32h), so the aliased file covers the whole address space with
 * two slots to spare -- the same 64 the old backing reserved. */
#define IJIM_EXEC_FODD_SLOTS 64

_Static_assert(IJIM_FODD_IDX(31) + 1 <= IJIM_EXEC_FODD_SLOTS,
              "[fprPairSemanticsFQ529] aliased f_odd must cover the max odd index");

/* One guest execution context.  As of the FR=0 pair-semantics cure this owns NO
 * separate f_odd backing store: ctx.f_odd is bound to &ctx.f0, so the odd
 * register halves live INSIDE the contract register file (see the layout law in
 * ijim_recomp_contract.h).  The wrapper type stays as the bind/reset anchor. */
typedef struct {
    recomp_context ctx;                    /* CONTRACT layout (must stay first) */
} ijim_exec_context_t;

/* The machine context bound by ijim_exec_init() via this helper; single-VM
 * model (mirrors threads.c process-global state). */
ijim_exec_context_t *ijim_exec_context_bind(ijim_exec_context_t *owner);
ijim_exec_context_t *ijim_exec_context_bound(void);

/* Zero the bound context and wire f_odd -> the register file itself.  Called
 * from ijim_exec_init(); NULL context resets nothing (init-order tolerant). */
void ijim_exec_ctx_reset(void);

#endif /* IJIM_V2_EXEC_CTX_H */
