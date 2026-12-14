/* ijim_v2 — Phase-1b EXECUTION CORE: shared state implementation. See header. */
#include "exec_core/ijim_exec_core.h"

#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_funcs.h"
#include "exec_core/ijim_exec_mem.h"
#include "exec_core/ijim_exec_tlb.h"
#include "exec_core/ijim_exec_cache.h"
#include "exec_core/ijim_exec_ctx.h"

#include "l2_substrate/tlb.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

static ijim_mem_t       *g_exec_mem;
static const ijim_clock_t *g_exec_clock;
static uint64_t          g_pause_count;

const char *ijim_exec_raise_kind_name(ijim_exec_raise_kind_t k) {
    switch (k) {
        case IJIM_EXEC_RAISE_MEM_TRANSLATE:   return "MEM-TRANSLATE-REFUSE";
        case IJIM_EXEC_RAISE_MEM_ALIGN:       return "MEM-ALIGN-REFUSE";
        case IJIM_EXEC_RAISE_FUNC_UNMAPPED:   return "FUNC-UNMAPPED-REFUSE";
        case IJIM_EXEC_RAISE_FUNC_MAP_FULL:   return "FUNC-MAP-FULL-REFUSE";
        case IJIM_EXEC_RAISE_FUNC_DUP:        return "FUNC-MAP-DUP-REFUSE";
        case IJIM_EXEC_RAISE_BREAK_TRAP:      return "BREAK-TRAP-REPORT";
        case IJIM_EXEC_RAISE_SWITCH_ERROR:    return "SWITCH-ERROR-REPORT";
        case IJIM_EXEC_RAISE_SYSCALL_UNIMPL:  return "SYSCALL-SEAM-UNIMPLEMENTED";
        case IJIM_EXEC_RAISE_ERET_NO_PC_SEAM: return "ERET-NO-PC-SEAM-REPORT";
        case IJIM_EXEC_RAISE_SYNC_UNMODELED:  return "SYNC-UNMODELED-REPORT";
        case IJIM_EXEC_RAISE_TLB_BAD_OP:      return "TLB-OP-UNKNOWN-REFUSE";
        case IJIM_EXEC_RAISE_COP0_BAD_REG:    return "COP0-REG-UNROUTED-REFUSE";
        case IJIM_EXEC_RAISE_CTX_MISMATCH:    return "CTX-MISMATCH-REFUSE";
        case IJIM_EXEC_RAISE_STIMULUS_UNSAFE: return "STIMULUS-FAKE-REACHED-REFUSE";
        case IJIM_EXEC_RAISE_TAIL_LIVELOCK:   return "TAIL-LIVELOCK-REFUSE";
        case IJIM_EXEC_RAISE_TAIL_NO_DRIVER:  return "TAIL-DRIVER-REFUSE";
        default:                              return "UNKNOWN-KIND";
    }
}

/* schedRedispS3 [srd]: composition-root unwind hook consulted by every named
 * refusal BEFORE its deliberate hard stop (NULL = unchanged legacy abort). */
static void (*g_raise_unwind)(int kind);
void ijim_exec_set_raise_unwind(void (*fn)(int kind)) { g_raise_unwind = fn; }

void ijim_exec_raise(ijim_exec_raise_kind_t kind, const char *fmt, ...) {
    va_list ap;
    /* entryContinuityS9 [ec9]: PRINT THE REFUSAL AT ITS SITE OF ORIGIN FIRST,
     * then consult the optional composition-root unwind hook. The previous
     * order (unwind before print) meant an unwound refusal printed NOTHING at
     * origin: bootStageSeedS8 measured the first MEM-ALIGN raise longjmp out
     * silently and only a second, unrelated garbage load during done-path
     * forensics ever surfaced a `[exec-raise]` line (at addr32=0xd instead of
     * the true 0x96 site), followed by the legacy abort() -> SIGABRT rc=134
     * swallowed the SUMMARY. Diagnostics now always belong to their origin;
     * whoever unwinds quotes what was just printed. */
    fprintf(stderr, "[exec-raise] %s ", ijim_exec_raise_kind_name(kind));
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
    fputc('\n', stderr);
    fflush(stderr);
    /* schedRedispS3 [srd]: optional composition-root unwind AFTER the print
     * so a green slice can hand its refusal to the step driver for a
     * NAMED frontier report (the abandoning driver marks the tree dead and
     * still emits the forensic summary). NULL (every other binary) => the
     * deliberate hard stop below, byte-identical pre-existing behavior. */
    if (g_raise_unwind) g_raise_unwind((int)kind);
    /* Deliberate hard stop: raise-and-REPORT (governance item 39). We RAISE a
     * host abort; we never install a handler and never swallow it. Reached
     * only when no unwind context claimed this refusal. */
    abort();
}

void ijim_exec_init(ijim_mem_t *mem, const ijim_clock_t *clock) {
    g_exec_mem   = mem;
    g_exec_clock = clock;
    g_pause_count = 0;

    /* Order: mem slots first (flush() is a no-op on empty slots, and later
     * resets must not race a pending write-back). */
    ijim_exec_mem_reset();
    ijim_exec_cp0_reset();
    ijim_tlb_reset();            /* L2 single translation chokepoint table */
    ijim_exec_tlb_mirror_reset();/* exec-side CP0-readable mirror of it    */
    ijim_exec_funcs_reset();
    ijim_exec_cache_reset();
    ijim_exec_ctx_reset();
}

ijim_mem_t *ijim_exec_mem(void) { return g_exec_mem; }

const ijim_clock_t *ijim_exec_clock(void) { return g_exec_clock; }

uint64_t ijim_exec_pause_count(void) { return g_pause_count; }

/* Internal: pause_self charges the clock; defined here so the quantum constant
 * has exactly one writer. hooks.c calls this. */
void ijim_exec_note_pause(uint64_t *pause_counter_out) {
    g_pause_count++;
    if (pause_counter_out) *pause_counter_out = g_pause_count;
}

uint64_t ijim_exec_pause_ticks_per_pause(void) { return (uint64_t)IJIM_EXEC_PAUSE_TICKS; }
