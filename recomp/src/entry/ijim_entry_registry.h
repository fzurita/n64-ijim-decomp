/* ijim_v2 — Phase-1b ENTRY: function registry population + CONTROL-TRANSFER
 * AT FUNCTION-ENTRY GRANULARITY ONLY (orchestrator governance 45 ruling).
 *
 * The registry (exec-core ijim_exec_funcs) is populated from generated
 * funcs.h names: every generated body a consumer compiles is registered at
 * its guest vram through ijim_exec_funcs_add() (segment-form canonicalization
 * + raise-on-miss law inside exec-core, untouched). The library owns the
 * TRANSFER CONTRACT; the body set is supplied by the consumer (tests/entry
 * registers this lane's boot-chain subset; the remainder of funcs.h' 2,829
 * names is declared NOT-registered — a transfer to any of them raises with
 * diagnostics).
 *
 * TRANSFER CONTRACT (governance 45): control transfer happens EXCLUSIVELY
 * through canonicalized function entries via the existing get_function map.
 * ijim_entry_transfer() is the walker's ONLY transfer call site:
 *   - canonicalize (ijim_ptr_normalize, single normalizer law);
 *   - quiet probe (ijim_exec_func_lookup) — HIT: return the body;
 *   - MISS: RAISE LOUDLY via ijim_exec_raise(FUNC_UNMAPPED) with FULL
 *     diagnostics: raw guest PC, canonical form, alias region, nearest
 *     registered entry (address + name) and its DISTANCE. Never silently
 *     round to a nearby entry.
 *
 * WHAT WOULD BREAK THIS CONTRACT (named seam, per governance 45):
 * interrupt-driven exception delivery landing EPC mid-function. Today no
 * async injection exists (SYNCHRONOUS-FIRST), every guest-visible transfer
 * in emitted code is a call/jr to a function entry, and ERET already raises
 * ERET-NO-PC-SEAM. If G1 exception delivery ever lands, its EPC targets are
 * mid-function addresses this contract refuses by design — that leg must
 * either emit internal labels from the generator (pinned generator: NOT to
 * be modified by this project tier) or model handlers at entry granularity.
 * Seam name: entry-granularity-vs-exception-EPC seam.
 */
#ifndef IJIM_V2_ENTRY_REGISTRY_H
#define IJIM_V2_ENTRY_REGISTRY_H

#include <stdint.h>

#include "exec_core/ijim_recomp_contract.h"

/* One registrable entry (caller-owned static table). */
typedef struct {
    uint32_t vram;          /* guest vram key (canonicalized inside)  */
    const char *name;       /* generated funcs.h name                 */
    recomp_func_t *fn;      /* compiled body pointer                  */
} ijim_entry_body_t;

/* Register a caller-provided body set through ijim_exec_funcs_add (idempotent
 * re-add of identical (vram,fn) is a no-op per exec-core law). Call AFTER
 * each ijim_exec_init(), which resets the map. The table must outlive use. */
void ijim_entry_registry_populate(const ijim_entry_body_t *bodies, uint32_t n);

/* Diagnostics of the most recent refused transfer (deterministic scalars;
 * zeroed at populate time). */
typedef struct {
    uint32_t raw_target;
    uint32_t canon_target;
    uint32_t nearest_entry;   /* nearest registered entry vram */
    int64_t  distance;        /* canon_target - nearest_entry   */
    const char *nearest_name; /* NULL if table empty            */
    int region_view;          /* ijim_view_t of raw target      */
} ijim_entry_refusal_t;

const ijim_entry_refusal_t *ijim_entry_last_refusal(void);

/* THE transfer call site. Hit: returns body pointer. Miss: raises
 * IJIM_EXEC_RAISE_FUNC_UNMAPPED (never returns). */
recomp_func_t *ijim_entry_transfer(uint32_t raw_target, const char *why);

#endif /* IJIM_V2_ENTRY_REGISTRY_H */
