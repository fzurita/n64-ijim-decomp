/* ijim_v2 — Phase-1b ENTRY: registry population + entry-granularity
 * transfer implementation (lane v2EntryWireW1). See header for the contract
 * and the named seam that would break it. */
#include "entry/ijim_entry_registry.h"

#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_funcs.h"
#include "l2_substrate/mem.h"   /* ijim_ptr_normalize + view classification */

#include <stddef.h>

static const ijim_entry_body_t *g_bodies = NULL;
static uint32_t g_n = 0;
static ijim_entry_refusal_t g_last_refusal;

void ijim_entry_registry_populate(const ijim_entry_body_t *bodies, uint32_t n) {
    g_bodies = bodies; g_n = n;
    for (uint32_t i = 0; i < n; i++) {
        ijim_exec_funcs_add(bodies[i].vram, bodies[i].fn, bodies[i].name);
    }
}

const ijim_entry_refusal_t *ijim_entry_last_refusal(void) { return &g_last_refusal; }

recomp_func_t *ijim_entry_transfer(uint32_t raw_target, const char *why) {
    uint32_t canon = ijim_ptr_normalize(raw_target);
    recomp_func_t *fn = ijim_exec_func_lookup(canon);   /* quiet probe */
    if (fn) return fn;

    /* MISS: nearest registered entry + distance (never round silently). */
    uint32_t nearest = 0;
    const char *nearest_name = NULL;
    int64_t best = -1;
    for (uint32_t i = 0; i < g_n; i++) {
        int64_t d = (int64_t)canon - (int64_t)g_bodies[i].vram;
        if (d < 0) d = -d;
        if (best < 0 || d < best) {
            best = d; nearest = g_bodies[i].vram; nearest_name = g_bodies[i].name;
        }
    }

    g_last_refusal.raw_target     = raw_target;
    g_last_refusal.canon_target   = canon;
    g_last_refusal.nearest_entry  = nearest;
    g_last_refusal.distance       = (int64_t)canon - (int64_t)nearest;
    g_last_refusal.nearest_name   = nearest_name;
    g_last_refusal.region_view    = (int)ijim_view_of(raw_target);

    static const char *region_name[4] = { "KUSEG", "HANDLE", "KSEG0", "KSEG1" };
    int rv = g_last_refusal.region_view;
    ijim_exec_raise(IJIM_EXEC_RAISE_FUNC_UNMAPPED,
        "entry-granularity transfer refused: why=%s raw_guest_pc=0x%08x "
        "canon=0x%08x region=%s nearest_registered_entry=0x%08x(%s) "
        "nearest_entry_distance=%lld — non-entry/absent targets are NEVER "
        "rounded to a nearby entry (governance 45)",
        why ? why : "?", raw_target, canon,
        (rv >= 0 && rv < 4) ? region_name[rv] : "?",
        nearest, nearest_name ? nearest_name : "-",
        (long long)g_last_refusal.distance);
}
