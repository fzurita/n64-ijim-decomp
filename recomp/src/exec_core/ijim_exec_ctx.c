/* ijim_v2 — Phase-1b EXECUTION CORE: guest register file implementation. */
#include "exec_core/ijim_exec_ctx.h"

#include <string.h>

static ijim_exec_context_t *g_bound_context;

ijim_exec_context_t *ijim_exec_context_bind(ijim_exec_context_t *owner) {
    if (!owner) return NULL;
    g_bound_context = owner;
    memset(owner, 0, sizeof(*owner));
    /* [fprPairSemanticsFQ529] FR=0 pair-single alias: the odd-register 32-bit
     * view walks the contract fpr array itself, so f_odd[n] and the pair that
     * owns it are THE SAME storage.  With f_odd == &f0 the mapping is
     * 2k -> f_k.u32l and 2k+1 -> f_k.u32h, so odd register n lands at
     * IJIM_FODD_IDX(n) == f(n-1).u32h (layout law + static pins in
     * ijim_recomp_contract.h).  Legal under C11 6.5p7: uint32_t is a type
     * associated with a member of the fpr union that includes the object. */
    owner->ctx.f_odd = (uint32_t *)&owner->ctx.f0;
    /* mips3_float_mode: VR4300 is a MIPS-III-class FPU; upstream consumers set
     * this at boot from Status bit 26 (ares interpreter-scc.cpp:203
     * floatingPointMode = data.bit(26)). We keep it explicit: 0 = FR cleared;
     * cop0_status_write() mirrors Status bit 26 into it (cited above).
     * NOTE (declared UNKNOWN): the authentic boot's chosen FR value is a
     * measured-supply question for the Phase-1b walk, not ours to bake in. */
    owner->ctx.mips3_float_mode = 0;
    return owner;
}

ijim_exec_context_t *ijim_exec_context_bound(void) { return g_bound_context; }

void ijim_exec_ctx_reset(void) {
    if (!g_bound_context) return;
    memset(g_bound_context, 0, sizeof(*g_bound_context));
    /* re-install the FR=0 pair alias after the zeroing (see bind above). */
    g_bound_context->ctx.f_odd = (uint32_t *)&g_bound_context->ctx.f0;
    g_bound_context->ctx.mips3_float_mode = 0;
}
