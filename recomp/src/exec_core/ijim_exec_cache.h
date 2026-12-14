/* ijim_v2 — Phase-1b EXECUTION CORE: recomp_cache_op (gap G6).
 *
 * IJIM DESIGN INTENT (hooks_spec seq 47, layer L2 mem): L2 mem.c models NO
 * cache, so every CACHE instruction is an EXPLICITLY-LABELED ARCHITECTURAL
 * NO-OP here. This is NOT a silent dismissal:
 *
 *   COHERENCE-RISK TODO (gap G6, hookSpecP1bPrepS1 §6 rank 6): the dependency
 *   question is UNMEASURED <=f1800 — "whether any guest site depends on
 *   invalidate/writeback effects (e.g. invalidate-before-DMA coherence)".
 *   Until a measurement leg closes G6, this no-op carries that risk. Every
 *   invocation is therefore RECORDED (op histogram + last addr) so a future
 *   coherence audit can enumerate exactly which ops the guest issued and
 *   where. Hardware op-code meanings live in
 *   ~/git_repos/ares/ares/n64/cpu/{decoder,interpreter,dcache}.cpp and are
 *   deliberately NOT paraphrased here (spec §5 discipline).
 *
 * The no-op is trivially deterministic and touches no guest memory; the slot
 * flush keeps host-visible ordering between a cache op and adjacent MEM_*
 * traffic exact.
 */
#ifndef IJIM_V2_EXEC_CACHE_H
#define IJIM_V2_EXEC_CACHE_H

#include <stdint.h>

void ijim_exec_cache_reset(void);

/* Architectural no-op + audit record (see header block). */
void ijim_exec_cache_op(uint32_t address, int op);

/* Audit reads: total cache ops; histogram for one op value; last op/addr. */
uint64_t ijim_exec_cache_op_total(void);
uint64_t ijim_exec_cache_op_hist(int op);
void     ijim_exec_cache_last(uint32_t *addr_out, int *op_out);

#endif /* IJIM_V2_EXEC_CACHE_H */
