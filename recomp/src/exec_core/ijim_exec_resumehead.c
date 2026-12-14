/* ijim_v2 — STARVED-HEAD ADMISSION REDIRECT policy kernel. See header for the
 * full defect anatomy, hardware-fidelity argument and measured receipts
 * (lane poisonWriterFH299). Pure logic; rows pinned by test_ec_resumehead. */
#include "exec_core/ijim_exec_resumehead.h"

/* The complete measured starved-head set. An entry is listed iff its emitted
 * top block CONSUMES a register whose ONLY producers sit in upstream blocks
 * reachable solely through edges that carry their own delay-slot reloads — so
 * an external activation at this pc is the sole route to a producer-less
 * consumer (poisonWriterFH299 CFG audit over gen/recomp/ijim_game.c).        */
static const struct { uint32_t starved, lawful; } g_rh_tbl[] = {
    /* thread_entry_loop_37 recv band: jal sync_acquire's $a1 lives ONLY in
     * [loop_sp+0x14] (constant cell) reloaded at 0x40021168.              */
    { 0x4002116Cu, 0x40021168u },
};

uint32_t ijim_rh_lawful_head(uint32_t entry_pc)
{
    for (unsigned i = 0u; i < sizeof g_rh_tbl / sizeof g_rh_tbl[0]; i++)
        if (g_rh_tbl[i].starved == entry_pc) return g_rh_tbl[i].lawful;
    return 0u;                                   /* identity: admit as-is     */
}
