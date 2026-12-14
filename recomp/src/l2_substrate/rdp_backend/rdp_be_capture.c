/* ijim-v2 — L2 RDP backend — organic DPC RANGE CAPTURE HOOK (lane rdpLinkS21).
 *
 * Opt-in ONLY (--rdp-capture argv flag; default fully inert, never called).
 * Scans the dev_window access witness for guest writes into the RDP-IO(DPC)
 * window and dumps every observed DPC_START..DPC_END pair to a text file for
 * future STEP-1 replay. Observation ONLY: mutates no state, posts no events.
 * Register map citation: ~/git_repos/ares/ares/n64/rdp/io.cpp word indices
 * 0=DPC_START 1=DPC_END 2=DPC_CURRENT 3=DPC_STATUS (verified read-back order).
 */
#include "ijim_rdp_be.h"

#include <stdio.h>
#include <string.h>

#include "dev_window/ijim_devwin.h"

int ijim_rdp_capture_dpc(const char *out_path, unsigned *writes_out,
                         unsigned *ranges_out)
{
    FILE *f = out_path ? fopen(out_path, "wb") : NULL;
    unsigned writes = 0, ranges = 0;
    int have_start = 0;
    uint32_t cur_start = 0, cur_tick = 0;

    if (out_path && !f)
        return IJIM_RDP_BE_E_SINK;

    if (writes_out) *writes_out = 0;
    if (ranges_out) *ranges_out = 0;

    const int n = ijim_devwin_access_count();
    const int n_cap = n < IJIM_DEVWIN_WITNESS_CAP ? n : IJIM_DEVWIN_WITNESS_CAP;
    for (int i = 0; i < n_cap; i++)
    {
        const ijim_devwin_access_t *a = ijim_devwin_access_get(i);
        if (!a || !a->is_write) continue;
        /* [cs37b][F1 consistency] Same accepted-only law as the VI-witness
         * corroboration filter (rdp_be_impl.cpp substrate_vi_write_bits): a
         * REFUSED store (DENY_ALIGN / DENY_WIDTH / DENY_UNKNOWN_REG on this
         * window) must never be counted as organic guest DPC traffic, nor latch
         * a DPC_START/DPC_END pair that the machine never actually performed. */
        if (a->rc != (int)IJIM_DEVWIN_OK) continue;
        if (a->window != (int)IJIM_DEVW_WIN_RDP_IO) continue;   /* RDP-IO(DPC) only */
        writes++;
        const unsigned reg = (a->phys >> 2) & 0xFu;             /* io.cpp word idx  */
        if (reg == 0u)                                           /* DPC_START       */
        { have_start = 1; cur_start = a->value; cur_tick = (uint32_t)a->tick; }
        else if (reg == 1u && have_start)                        /* DPC_END         */
        {
            ranges++;
            if (f)
                fprintf(f, "DPCRANGE tick=%llu start=0x%08X end=0x%08X bytes=%u\n",
                        (unsigned long long)cur_tick, cur_start & 0xFFFFFFu,
                        a->value & 0xFFFFFFu,
                        (unsigned)((a->value & 0xFFFFFFu) - (cur_start & 0xFFFFFFu)));
            have_start = 0;
        }
    }

    if (f)
    {
        fprintf(f, "# [rl21] organic DPC capture — observation only.\n");
        fprintf(f, "# rdp_io_witnessed_guest_writes=%u dpc_start_end_ranges=%u\n",
                writes, ranges);
        fprintf(f, "%s\n", ranges ? "# END" : "# NONE OBSERVED (STEP-1 seam not yet emitting organic DPC traffic; instrument WAS armed)");
        fclose(f);
    }
    if (writes_out) *writes_out = writes;
    if (ranges_out) *ranges_out = ranges;
    return IJIM_RDP_BE_OK;
}
