/* ijim_rspexec_jit.h — x86-64 native basic-block JIT recompiler for N64 RSP.
 * Internal header (NOT public API). Zero external dependencies, works on both
 * Linux x86-64 (SysV ABI) and Windows x86-64 (Win64 ABI). Falls back cleanly
 * to the interpreter on non-x86-64 hosts or plant-mutation builds. */
#ifndef IJIM_V2_RSP_EXEC_JIT_H
#define IJIM_V2_RSP_EXEC_JIT_H

#include <stdint.h>

void    rx_jit_reset(void);
void    rx_jit_invalidate_imem(void);

/* Execute compiled basic blocks starting at RX_PC while RX_STATE==RUNNING,
 * no delay slot is pending, step-trace is disarmed, and budget/cap/event
 * deadlines allow atomic block execution. Returns total cycles spent (>= 0),
 * and sets *out_slots to instructions retired. Returns 0 when the current
 * slot requires single-step interpreter execution (BREAK, MFC0, MTC0,
 * partial-block budget tail, or pending DMA/DPC deadline). */
int64_t rx_jit_run(int64_t budget_cycles, int64_t cap_rem,
                   int64_t next_ev_cycle, int is_pump,
                   int64_t *out_slots, int *out_stop_reason);

#endif /* IJIM_V2_RSP_EXEC_JIT_H */
