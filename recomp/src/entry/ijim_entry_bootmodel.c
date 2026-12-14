/* ijim_v2 — Phase-1b ENTRY: boot model implementation (lane v2EntryWireW1).
 * See header for the evidence chain. No value here is authored: every known
 * row cites ROM program counter(s) or a measured fixture column; every
 * unknown row says UNKNOWN and installs a neutral value the walk never reads
 * as an input (verified body-by-body; asserted structurally here).
 */
#include "entry/ijim_entry_bootmodel.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_ctx.h"

#include <stddef.h>

/* ROM-decoded entry transfer window citations reused in rows: */
#define C_SP    "ROM 0x80000400/0x80000404 lui+ori (ijim.z64 @0x1000, pinned md5 70de1eab...)"
#define C_RA1   "ROM jal @0x80000414 return addr; == tlb_writes.csv writer_ra_hex 0xffffffff8000041c (seq 1-31)"
#define C_RA2   "ROM jal @0x80000434 return addr; == tlb_writes.csv writer_ra_hex 0xffffffff8000043c (seq 32)"
#define C_ARGS  "ROM 0x80000420..0x80000430 lui/ori stream"
#define C_CTX   "ROM 0x80000410 mtc0 $zero, Context (routed reg4)"
#define C_IDX   "ROM 0x8000041C mtc0 $zero, Index (routed reg0)"
#define C_UNK   "hardware reset / IPL3 hand-off state NOT observable in evidence; walk body read-sets verified not to consume it"
#define C_MEM   "RDRAM reset content NOT observable; boot chain WRITES every byte it later reads (verified body-by-body); neutral zero install"

static const ijim_entry_bootstate_row_t g_table[] = {
    { "GPR $sp (r29)",        "0x403FFFF0", 1, C_SP   },
    { "GPR $ra (r31) pass0",  "0x4000041C", 1, C_RA1  },
    { "GPR $ra (r31) pass1",  "0x4000043C", 1, C_RA2  },
    { "GPR $a0 (r4) pass1",   "0x007FE000", 1, C_ARGS },
    { "GPR $a1 (r5) pass1",   "0x40000000", 1, C_ARGS },
    { "GPR $a2 (r6) pass1",   "0x00000000", 1, C_ARGS },
    { "GPR $a3 (r7) pass1",   "0x00400000", 1, C_ARGS },
    { "GPR r0",               "0",          1, "hardware constant (zero register)" },
    { "GPR all others",       "UNKNOWN",    0, C_UNK  },
    { "CP0 Index (reg0)",     "0",          1, C_IDX  },
    { "CP0 Context (reg4)",   "0",          1, C_CTX  },
    { "CP0 Wired (reg6)=1",   "UNKNOWN",    0,
      "ROM 0x8000040C writes 1, but reg6 is OUTSIDE the exec-core measured routed set "
      "(ijim_exec_cp0.h); ijim_exec_cp0_put(6,1) REFUSES (proved by fixture); install "
      "impossible -> declared UNKNOWN; walk consumes Wired nowhere (zero TLBWR)" },
    { "CP0 Status",           "UNKNOWN",    0, C_UNK  },
    { "CP0 Count",            "UNKNOWN(0-base,tick-derived)", 0,
      "reset value unobserved; G7 mapping installed at base 0, tick-derived thereafter "
      "(ijim_exec_cp0.h G7 law); walk bodies never read Count" },
    { "FPU mips3_float_mode", "UNKNOWN(0)", 0,
      "exec-core declared default; zero FPR/CHECK_FR traffic in walk bodies" },
    { "RDRAM contents",       "UNKNOWN(0)", 0, C_MEM  },
    { "TLB table",            "EMPTY(reset)", 1,
      "ijim_exec_init resets it; the boot TLBWI stream (measured seq 1-32) then fills "
      "it via authentic commits — pre-installing measured rows would destroy the witness" },
    { NULL, NULL, 0, NULL },
};

const ijim_entry_bootstate_row_t *ijim_entry_bootstate_table(void) {
    return g_table;
}

void ijim_entry_install_boot_state(int pass) {
    ijim_exec_context_t *owner = ijim_exec_context_bound();
    if (!owner) return;                 /* harness asserts binding separately */
    recomp_context *ctx = &owner->ctx;

    /* GPRs: neutral zero for UNKNOWN rows, cited values where established.
     * r0..r31 are 32 contiguous gpr (uint64_t) members (contract layout). */
    gpr *regs = &ctx->r0;
    for (int i = 0; i < 32; i++) regs[i] = 0;
    ctx->r29 = IJIM_ENTRY_BOOT_SP;
    ctx->r31 = (pass == 0) ? IJIM_ENTRY_BOOT_RA_PASS1 : IJIM_ENTRY_BOOT_RA_MAP0;
    /* hi/lo: reset state UNKNOWN, never read before written by these bodies. */
    ctx->hi = 0; ctx->lo = 0;

    if (pass == 0) {
        /* CP0 Context written before jal #1 (ROM 0x80000410). */
        ijim_exec_cp0_put(4, 0);
    } else {
        /* CP0 Index staged after jal #1 returned (ROM 0x8000041C), plus the
         * a0..a3 argument registers for the entry-0 map commit. */
        ijim_exec_cp0_put(4, 0);
        ijim_exec_cp0_put(0, 0);
        ctx->r4 = IJIM_ENTRY_BOOT_ARG_PAGEMASK;
        ctx->r5 = IJIM_ENTRY_BOOT_ARG_ENTRYHI;
        ctx->r6 = IJIM_ENTRY_BOOT_ARG_LO0PA;
        ctx->r7 = IJIM_ENTRY_BOOT_ARG_LO1PA;
    }
    /* WIRED (reg6) intentionally NOT staged — see header + table row. */
}
