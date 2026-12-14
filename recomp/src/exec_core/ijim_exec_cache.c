/* ijim_v2 — Phase-1b EXECUTION CORE: recomp_cache_op implementation. */
#include "exec_core/ijim_exec_cache.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_mem.h"

#include <string.h>

/* Measured op histogram from the green output spans values {0,1,13,16,17,21,
 * 25} (hookSpecP1bPrepS1 §5). Table width 32 covers the full 5-bit op field. */
#define EC_CACHE_OP_WIDTH 32

static uint64_t g_hist[EC_CACHE_OP_WIDTH];
static uint64_t g_total;
static uint32_t g_last_addr;
static int      g_last_op = -1;

void ijim_exec_cache_reset(void) {
    memset(g_hist, 0, sizeof(g_hist));
    g_total = 0;
    g_last_addr = 0;
    g_last_op = -1;
}

void ijim_exec_cache_op(uint32_t address, int op) {
    /* Keep guest-visible ordering exact across the proxy-slot window. */
    ijim_exec_mem_flush_all();
    /* EXPLICIT ARCHITECTURAL NO-OP (G6; see header for the labeled coherence-
     * risk TODO). Record, then return. Address deliberately not validated:
     * a cache op on an unmapped address is still a no-op under this model,
     * and inventing a refusal here would be authoring unstated semantics. */
    g_total++;
    if (op >= 0 && op < EC_CACHE_OP_WIDTH) g_hist[op]++;
    g_last_addr = address;
    g_last_op = op;
}

uint64_t ijim_exec_cache_op_total(void) { return g_total; }

uint64_t ijim_exec_cache_op_hist(int op) {
    return (op >= 0 && op < EC_CACHE_OP_WIDTH) ? g_hist[op] : 0;
}

void ijim_exec_cache_last(uint32_t *addr_out, int *op_out) {
    if (addr_out) *addr_out = g_last_addr;
    if (op_out) *op_out = g_last_op;
}
