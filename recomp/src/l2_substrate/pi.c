/* ijim_v2 — L2 PI (cart DMA) real deterministic model — implementation.
 *
 * See pi.h for the doctrine boundary, measured-behavior provenance, and the
 * SIMULATED-CLOCK timing law. This file contains NO host time-of-day or
 * host-monotonic read, NO region-tag mask of its own, NO direct backing-store
 * write, and NO direct TLB call: destination resolution goes exclusively
 * through ijim_mem_translate() (mem.c), which routes off-RDRAM destinations
 * through the TLB resolver at mem.c:60.
 */
#include "l2_substrate/pi.h"
#include "l2_substrate/events.h"
#include "l2_substrate/ijim_memwatch.h" /* [mwsMWS725] DMA-landing belt (inert) */

#include <string.h>
#include <stdlib.h>              /* [tj16] _DBG staging witness (getenv)      */
#include <stdio.h>               /* [tj16] _DBG staging witness (fprintf)     */
#include <stdint.h>

/* [psph745CTX] Weak guest-context supplier for the PIOOR call-level seam
 * ([piSentinelProducerPSPH745], brief step-2 authorization: "minimal _DBG
 * call-level seam at the guest->PI entry capturing {pc, ra, sp, tcb,
 * dram_addr, dev, len} — inert unless env-gated"). Strong definition lives in
 * main.c beside ijim_mws_guest_probe (same law: EPC is NOT recorded by the
 * recomp — gap G1 declared there; attribution rides ra+sp+tcb + offline
 * body resolution). Reaches ONLY the already IJIM_DBG_PIWAL-gated print site;
 * default-off posture prints nothing and touches no world state.            */
__attribute__((weak)) extern void ijim_psph745_latch_ctx_probe(
    uint32_t *ra_out, uint32_t *sp_out, uint32_t *tcb_out);

/* One PI device per console: module-singleton state (same style as tlb.c). */
static ijim_mem_t        *g_pi_mem;
static const ijim_rom_t  *g_pi_rom;

typedef struct {
    int      active;
    uint64_t complete_tick;
    ijim_mq *done_mq;
} pi_outstanding_t;

#define PI_OUTSTANDING_CAP 64
static pi_outstanding_t g_pi_out[PI_OUTSTANDING_CAP];
/* [cp26] UNSIGNED-COUNTER HARDENING LAW (mirror of dev_window witness law):
 * signed ring counters turn any corrupt bit pattern into a negative index;
 * unsigned makes every `< CAP` guard below total over ALL values. */
static unsigned g_pi_out_n;
static unsigned g_pi_out_active;   /* [perfRealtime] O(1) active-DMA counter */

static ijim_pi_witness_t g_pi_witness[IJIM_PI_WITNESS_CAP];
static unsigned          g_pi_witness_n;   /* [cp26] see hardening law above */

/* [pc12] Monotonic completions counter: poll()-observed arrivals of
 * complete_tick (= ares n64/pi/dma.cpp dmaFinished() analogue). The
 * composition root drives the MI PI line from THIS (completion-time truth)
 * instead of from witness/staging counts (issue-time conflation removed). */
static uint64_t            g_pi_completions;
/* [rs126] Completion registrations LOST to an all-LIVE outstanding table
 * (SLOT-RECLAIM LAW at ijim_pi_start_dma): DMAs 65..N used to vanish from
 * the completion census SILENTLY while returning success; the residual
 * all-LIVE drop is now tallied here and disclosed LOUD (main.c
 * RS126-STARVE). A nonzero count means PI completion evidence on that leg
 * is UNDER-inclusive by exactly this many — never a silent "absent". */
static uint64_t            g_pi_out_reg_drops;

void ijim_pi_init(ijim_mem_t *mem, const ijim_rom_t *rom) {
    g_pi_mem = mem;
    g_pi_rom = rom;
    for (int i = 0; i < PI_OUTSTANDING_CAP; i++) {
        g_pi_out[i].active = 0;
        g_pi_out[i].complete_tick = 0;
        g_pi_out[i].done_mq = NULL;
    }
    g_pi_out_n = 0;
    g_pi_out_active = 0;
    g_pi_witness_n = 0;
    g_pi_completions = 0;
    g_pi_out_reg_drops = 0;   /* [rs126] */
}

/* Source-side device-address decode: the cart window 0x10______ maps to the ROM
 * file offset by dropping the device-window tag (src_form column of
 * pi_dma_all.csv: every measured source is ROM_WINDOW_0x10______). This is
 * DEVICE addressing on the SOURCE side — it is NOT the destination
 * translation, which goes only through ijim_mem_translate(). The dropped tag
 * bits are a multiple of every bus page size in the corpus (tag >= 0x1000_0000
 * == 0 mod 512), so the page/buffer decomposition below is invariant under
 * either spelling (reference-side dmaDuration computes pages on the tagged
 * address; identical page COUNTS and intra-page offsets either way). */
static uint32_t pi_cart_file_off(uint32_t dev_addr) {
    return dev_addr & 0x0FFFFFFFu;
}

/* ===== [t2b743PIOOR] OUT-OF-RANGE-DESTINATION PI READ LAW ==================
 * (lane tier2BabylonPushT2B743, 2026-12-02). DISCOVERY: boot T2B743_PROBE2
 * (base c5315218a, EEP parity ON, passive, cap 4e9) — the guest latched
 * PI_DRAM_ADDRESS raw=0xFFFFFFFF twice (ticks 1,798,844,959 / 1,798,991,250;
 * cart 0x1ACEFAC7 / +0x4000, len 0x4000, READ). The old chokepoint answered
 * -3 REFUSE: no completion registered, the DevMgr event funnel never got its
 * reply, the entire cart-IO funnel died (PI silent for 2.2e9 ticks; screen
 * black f2340..cap). Out-of-tree Ares observer T2B_ARES_PI1 (f0..f2700,
 * observe-only): retail PI dram-latch high-water 0x007FE000, ZERO latches
 * >= 0x00E00000 — the refusal path is a substrate-only world the reference
 * NEVER produces, and no Ares-state-diff of a refused DMA exists.
 * REFERENCE LAW (Ares, sole behavioral ground truth): the PI device refuses
 * NOTHING. rdram Writable write() under identity map is
 * `if (address >= size) return;` (ares n64/rdram/rdram.hpp): a latch whose
 * per-halfword destination lies at/above RDRAM size SILENTLY DROPS those
 * bytes, one whose u32-wrapped destination lands below size lands normally,
 * and in every case the transfer RUNS TO COMPLETION — dmaBusy clears, the
 * PI interrupt raises, the requester's OSMesg event returns. Ares floating
 * bus for a device-less cart cursor: busAddress() latches
 * busLatch=u16(c)<<16|u16(c) and busReadHalf() answers it (pi/device.hpp +
 * pi/bus.hpp). LATCH-WIDTH CORRECTION [psph745N24]: Ares narrows the guest's
 * DRAM-address WRITE at ioWrite time (`io.dramAddress = n24(data) & ~1`,
 * n64/pi/io.cpp:97), so a reference-machine -1-class latch arms IN-RAM at
 * 0x0FFFFFE; the wrap-through-zero destination arithmetic below is reachable
 * only via host-internal callers once the bridge applies
 * ijim_pi_latch_dram_address() at its register-latch seam (f2295 INT-GAP
 * UNMAPPED-VICTIM receipts: an unmasked u32 -1 wrapped through PA 0 and
 * trampled the exception-vector page under PS_PH_ARMED posture).
 * This executes that law for READs whose destination failed translate or
 * overran the RDRAM span: source = ROM file bytes when file_off+len is in
 * range, else the floating-bus byte pattern; landing = per-halfword,
 * destination translated PER-WORD through the SAME chokepoint (no local
 * mask — bypass law preserved); bytes whose translation fails or whose PA
 * span crosses size are dropped and COUNTED; completion registration,
 * witness and done_mq reply are IDENTICAL to in-range transfers.
 * ZERO-KNOB DIRECT: reached only by requests that previously died as -3/-4
 * refusals; every in-range byte of every existing boot is untouched.
 * Census: ijim_pi_oor_executions() / ijim_pi_oor_dropped_bytes().          */
static uint64_t g_pi_oor_exec, g_pi_oor_drop;
uint64_t ijim_pi_oor_executions(void)   { return g_pi_oor_exec; }
uint64_t ijim_pi_oor_dropped_bytes(void){ return g_pi_oor_drop; }

/* [psph745N24] PI_DRAM_ADDRESS latch-width law (see declaration in pi.h):
 * byte-for-byte the width rule of ares n64/pi/io.cpp:97
 *     io.dramAddress = n24(data) & ~1;
 * applied at OUR equivalent seam (the bridge's PI-register latch store).
 * Identity on every retail-authored latch observed in any boot or Ares
 * capture (all < RDRAM size and even); moves ONLY pathological latches
 * (guest -1 -> 0x0FFFFFE, in-RAM), exactly as the reference machine does. */
uint32_t ijim_pi_latch_dram_address(uint32_t raw) {
    return raw & 0x00FFFFFEu;   /* n24(data) & ~1 — ares pi/io.cpp:97 */
}

static int pi_start_dma_oor(const ijim_pi_dma_req_t *req, uint64_t issue_tick,
                            ijim_mq *done_mq)
{
    uint8_t  stage[256];
    const uint32_t file_off = pi_cart_file_off(req->dev_addr);
    const int src_ok = ((uint64_t)file_off + (uint64_t)req->len <=
                        (uint64_t)g_pi_rom->size);
    for (uint32_t done = 0u; done < req->len; ) {
        uint32_t chunk = req->len - done;
        if (chunk > sizeof stage) chunk = sizeof stage;
        if (src_ok) {
            if (ijim_rom_read(g_pi_rom, file_off + done, stage, chunk) != 0)
                return -6;
        } else {
            /* Floating-bus fill (ares busLatch halfword at the cursor, BE
             * byte order as the guest word reads see it). */
            for (uint32_t i = 0; i < chunk; i++) {
                uint32_t c = (req->dev_addr & 0x0FFFFFFFu) + done + i;
                stage[i] = (uint8_t)((c >> ((i & 1u) ? 0 : 8)) & 0xFFu);
            }
        }
        /* Ares dma arithmetic is a RAW u32 running sum of the latched
         * value: destination for byte i is (u32)(dram_vaddr + done + i);
         * n32 wraparound (0xFFFFFFFF+2 -> 0x1) is part of the law. The
         * drop predicate is evaluated PER HALFWORD (ares dma unit) and the
         * bytes land individually through the same translate chokepoint. */
        for (uint32_t i = 0; i < chunk; i += 2u) {
            uint32_t dest = req->dram_vaddr + done + i;
            uint32_t dpa  = 0u;
            unsigned n = (i + 2u <= chunk) ? 2u : 1u;
            if (ijim_mem_translate(dest, &dpa) == 0 &&
                (uint64_t)dpa + n <= (uint64_t)IJIM_RDRAM_SIZE) {
                for (unsigned b = 0; b < n; b++)
                    if (ijim_mem_write8(g_pi_mem, dest + b, stage[i + b]) != 0)
                        return -7;
            } else {
                g_pi_oor_drop += n;    /* ares: address>=size -> return;    */
            }
        }
        done += chunk;
    }
    g_pi_oor_exec++;
    {   /* [t2b743PIOOR] event-time census under the PIWAL sentinel family
         * (memoized presence-only, kbGetenvMemo329 doctrine). */
        static int oor_w_on = -1;
        if (oor_w_on < 0) oor_w_on = getenv("IJIM_DBG_PIWAL") ? 1 : 0;
        if (oor_w_on && g_pi_oor_exec <= 8u) {
            uint32_t gra = 0xDEADDEADu, gsp = 0xDEADDEADu, gtcb = 0xDEADDEADu;
            if (ijim_psph745_latch_ctx_probe)
                ijim_psph745_latch_ctx_probe(&gra, &gsp, &gtcb);
            fprintf(stderr, "[piwAL] PIOOR exec #%llu dram=0x%08X dev=0x%08X "
                    "len=%u src_ok=%d dropped_total=%llu issue_tick=%llu "
                    "guest_ra=0x%08X guest_sp=0x%08X tcb=0x%08X "
                    "(ares reference law: execute + complete + reply)\n",
                    (unsigned long long)g_pi_oor_exec,
                    (unsigned)req->dram_vaddr, (unsigned)req->dev_addr,
                    (unsigned)req->len, src_ok,
                    (unsigned long long)g_pi_oor_drop,
                    (unsigned long long)issue_tick,
                    gra, gsp, gtcb);
        }
    }

    if (g_pi_witness_n < IJIM_PI_WITNESS_CAP) {
        ijim_pi_witness_t *w = &g_pi_witness[g_pi_witness_n++];
        w->rom_file_off = file_off;
        w->dest_vaddr   = req->dram_vaddr;
        w->dest_pa      = req->dram_vaddr; /* RAW spelling (alias identity) */
        w->len_req      = req->len;
        w->len_moved    = req->len;
        w->via_tlb      = 0;
    }
    /* Completion registration — IDENTICAL to the in-range SLOT-RECLAIM LAW. */
    int slot = -1;
    for (unsigned k = 0; k < g_pi_out_n; k++)
        if (!g_pi_out[k].active) { slot = (int)k; break; }
    if (slot < 0 && g_pi_out_n < PI_OUTSTANDING_CAP)
        slot = (int)g_pi_out_n++;
    if (slot < 0) {
        g_pi_out_reg_drops++;
    } else {
        pi_outstanding_t *o = &g_pi_out[slot];
        o->active = 1;
        g_pi_out_active++;
        o->complete_tick = ijim_pi_completion_tick(req, issue_tick);
        o->done_mq = done_mq;
    }
    return 0;
}

/* ===== [piDoneLatencyFD295] MEASURED PI DONE-ANSWER LAW ====================
 * Pure completion-timing function (ticks only, no side effects). Replaces the
 * legacy declared-shape stub (issue + 16 + len/32; TODO(PI-cycle-timing)) with
 * the capture-fitted answer-latency form; constants + provenance table at
 * pi.h. Reference-side functional-form citation (semantics independently
 * re-derived from OUR capture fit; their code never copied): pinned Ares
 * n64/pi/dma.cpp dmaDuration() decomposes an armed transfer into per-bus-page
 * setup latency, a half-word cadence term from pulse-width+release, full-
 * buffer quanta, and partial-byte terms, scaled into the bus cycle domain.
 * OUR coefficients: BSD DOM1 bytes are the retail-authored latches written by
 * the ROM inside recapR1_f17 (LAT 0x40/PWD 0x12/PGS 7/RLS 3 @counts
 * 26212/26233/26254/26275); SCALE_X3 and BUFFER_CYCLES carry the same bus
 * semantics; CYCLES_PER_TICK=4 is fitted over all 60 organic arm->done deltas
 * (median ratio 4.0079, asymptote 4.0000 at the 1 MiB IPL span) and equals
 * era #6's banked DEVWIN_AI_CYCLES_PER_TICK for the shared peripheral domain.
 * Validation vs capture medians: >=1 KiB classes |err| <= 4.76% (med 0.20%),
 * 16 KiB +0.02..0.05%, 1 MiB +0.00%; sub-KiB over-holds up to +31% (<= 190 t
 * absolute; conservative direction declared — see impl doc §S1 error bars).
 * This tick horizon answers BOTH faces of the device: PI_STATUS bit0 busy /
 * bit3 interrupt retirement via the main.c bridge handoff (devwin
 * ijim_devwin_pi_dma_arm -> pi_lazy_retire feeding pi_read case idx 4, the
 * register loop_37's relay gate band 0x4002127C reads through
 * guest_raw0_80041b70), and g_pi_out[].complete_tick consumed by
 * ijim_pi_poll()/g_pi_completions -> MI PI line. Wake order, dispatcher and
 * message-queue semantics are NOT consulted or altered here (BH law).      */
uint64_t ijim_pi_completion_tick(const ijim_pi_dma_req_t *req, uint64_t issue_tick) {
    if (!req || req->len == 0u) return issue_tick;

    const uint64_t len = req->len;
    /* Bus cursor per the measured form: source pbus low-28 (odd LSBs cannot
     * occur on organic arms; mask mirrors the reference io latch &~1). */
    const uint32_t first = pi_cart_file_off(req->dev_addr) & ~1u;
    const unsigned page_shift = IJIM_PI_MEASURED_BSD1_PGS + 2u;   /* bytes */
    const uint32_t page_size  = 1u << page_shift;                 /* 512   */
    const uint32_t page_mask  = page_size - 1u;
    const uint32_t last = first + (len >= 2u ? (uint32_t)(len - 2u) : 0u);

    uint64_t pages    = (last >> page_shift) - (first >> page_shift) + 1u;
    uint64_t buffers  = 0u, partials = 0u;
    if (pages == 1u) {
        /* Single-page transfer: one full-buffer quantum only at exactly 128 B,
         * otherwise a single partial burst (measured small-size shape). */
        if (len == 128u) buffers = 1u; else partials = len;
    } else {
        if ((first & page_mask) == 0u) buffers += 1u;
        else partials += page_size - (first & page_mask);
        if (((last + 2u) & page_mask) == 0u) buffers += 1u;
        else partials += (last & page_mask) + 2u;
        if ((first >> page_shift) + 1u < (last >> page_shift))
            buffers += (pages - 2u) * (page_size / 128u);
    }

    uint64_t cycles =
          (uint64_t)(IJIM_PI_ANSWER_PAGE_SETUP_CYCLES + IJIM_PI_MEASURED_BSD1_LAT + 1u)
              * pages
        + (uint64_t)(IJIM_PI_MEASURED_BSD1_PWD + 1u + IJIM_PI_MEASURED_BSD1_RLS + 1u)
              * (len / 2u)
        + buffers * (uint64_t)IJIM_PI_ANSWER_BUFFER_CYCLES
        + partials;
    cycles *= (uint64_t)IJIM_PI_ANSWER_SCALE_X3;
    return issue_tick + cycles / (uint64_t)IJIM_PI_ANSWER_CYCLES_PER_TICK;
}

int ijim_pi_start_dma(const ijim_pi_dma_req_t *req, uint64_t issue_tick,
                      ijim_mq *done_mq) {
    if (!req || req->len == 0u) return -1;
    if (!ijim_mem_ready(g_pi_mem) || !g_pi_rom || !g_pi_rom->f) return -2;

    if (req->dir == (int)IJIM_PI_DMA_WRITE) {
        /* TODO(PI-cart-write-sink): no cart write target exists in v2 and
         * zero RDRAM->cart events were measured <=f1800 (R1 §4.1). Refuse
         * rather than pretend. */
        return -9;
    }

    /* --- DESTINATION: the single chokepoint. No local mask, no local TLB.
     * [t2b743PIOOR] translate/span failure is NO LONGER a dead-world -3/-4
     * refusal: it hands off to the reference-law executor above (Ares drops
     * out-of-range landing bytes silently and ALWAYS completes + replies).
     * The in-range path below is byte-identical to history.               */
    uint32_t pa = 0;
    if (ijim_mem_translate(req->dram_vaddr, &pa) != 0)
        return pi_start_dma_oor(req, issue_tick, done_mq);
    const int via_tlb = ijim_mem_needs_tlb(req->dram_vaddr);
    if ((uint64_t)pa + (uint64_t)req->len > (uint64_t)IJIM_RDRAM_SIZE)
        return pi_start_dma_oor(req, issue_tick, done_mq);

    const uint32_t file_off = pi_cart_file_off(req->dev_addr);
    if ((uint64_t)file_off + (uint64_t)req->len > (uint64_t)g_pi_rom->size) return -5;

    /* --- Stage the bytes. Word-aligned body via the unswizzled word path
     * (the .z64 image is big-endian and the word path reads BE, so guest
     * word reads see ROM bytes in file order); any sub-word tail via the
     * lane-swizzled byte path (consistent with guest byte reads). This is
     * the width-consistent composition of the XOR swizzle (R1 §3.6: the
     * PI FIFO swizzle composes page-locally AFTER translation). */
    uint8_t stage[4096];
    uint32_t done = 0u;
    while (done < req->len) {
        uint32_t chunk = req->len - done;
        if (chunk > sizeof(stage)) chunk = (uint32_t)sizeof(stage);
        if (ijim_rom_read(g_pi_rom, file_off + done, stage, chunk) != 0) return -6;
        uint32_t i = 0u;
        for (; i + 4u <= chunk; i += 4u) {
            uint32_t w = ((uint32_t)stage[i] << 24) | ((uint32_t)stage[i+1] << 16) |
                         ((uint32_t)stage[i+2] << 8) | (stage[i+3]);
            /* [tj16] _DBG one-shot witness over the __osIntOffTable span.
             * [kbGetenvMemo329] B1: the sentinel is memoized because this test
             * sits INSIDE the per-word staging loop (one getenv per 4-byte DMA
             * word was 2.13 % of all host instructions across the hot sites).
             * Presence-only test, and nothing in this process putenv()/setenv()s
             * IJIM_DBG_TBLWATCH (rg-verified: the only setenv() callers are the
             * test harness and the RDP backend's own knob family), so a
             * first-call memo returns exactly what a per-call getenv() returns. */
            static int tbl_witnessed;
            static int tblwatch_on = -1;
            if (tblwatch_on < 0) tblwatch_on = getenv("IJIM_DBG_TBLWATCH") ? 1 : 0;
            if (!tbl_witnessed && tblwatch_on &&
                req->dram_vaddr + done + i >= 0x800455E0u &&
                req->dram_vaddr + done + i <= 0x80045624u) {
                tbl_witnessed = 1;   /* print the whole covering batch once    */
                fprintf(stderr, "[pi-tbl] staging pass over PA 0x455EC..0x45624:"
                                " file_off_base=0x%X\n", file_off + done);
                for (uint32_t q = (i > 16u ? i - 16u : 0u);
                     q + 4u <= chunk && (req->dram_vaddr + done + q) <= 0x80045624u;
                     q += 4u) {
                    uint32_t wq = ((uint32_t)stage[q] << 24)|((uint32_t)stage[q+1]<<16)|
                                  ((uint32_t)stage[q+2] << 8) | stage[q+3];
                    fprintf(stderr, "[pi-tbl]   dst=0x%08X src_file=0x%07X w=0x%08X\n",
                            req->dram_vaddr + done + q, file_off + done + q, wq);
                }
            }
            if (ijim_mem_write32(g_pi_mem, req->dram_vaddr + done + i, w) != 0) return -7;
        }
        for (; i < chunk; i++) {
            if (ijim_mem_write8(g_pi_mem, req->dram_vaddr + done + i, stage[i]) != 0) return -7;
        }
        done += chunk;
    }
    /* [mwsMWS725] belt range report AFTER the commit loop: every byte landed
     * via ijim_mem_write32/write8 above (WR32/WR8 seam), but the DMA-LANDING
     * helper boundary is asserted independently per the WDW713 next-lane
     * enumeration law (inert until IJIM_DBG_MWS725 arms it). */
    ijim_mws_test_range(NULL, pa, pa + req->len, "PIB");

    /* --- Witness (clamp == 0 by construction: len_moved == len_req). */
    if (g_pi_witness_n < IJIM_PI_WITNESS_CAP) {
        ijim_pi_witness_t *w = &g_pi_witness[g_pi_witness_n++];
        w->rom_file_off = file_off;
        w->dest_vaddr   = req->dram_vaddr;
        w->dest_pa      = pa;
        w->len_req      = req->len;
        w->len_moved    = req->len;
        w->via_tlb      = via_tlb;
    }

    /* --- Completion registration (tick-derived; event posted by poll).
     * [rs126] SLOT-RECLAIM LAW: the append below used to be APPEND-ONLY —
     * g_pi_out_n never recycled a COMPLETED slot, so once 64 registrations
     * had accumulated in one process, later DMAs staged bytes, returned
     * SUCCESS, and SILENTLY lost their completion: no g_pi_completions
     * bump => the MI PI edge in sync_mi_lines never fires => the same
     * false-"PI stalled" class this lane caught on devwin WIT (measured
     * default boot uses 2 slots today; the reference boot carries ~1976 PI
     * DMAs per R1 §4.1 pi_dma_all.csv, so progression turns this live).
     * NOW: a completed (inactive) slot is reclaimed first; while any slot
     * is free, or the table still grows, registration behavior is
     * IDENTICAL to history at measured budgets (pi_dma=2; test_pi's 1913
     * DMA ladder never polls mid-script, so its all-LIVE drops below stay
     * byte-identical too). If ALL slots are LIVE the registration is
     * dropped — bytes stay staged (hardware busy-window posture and the
     * ladder's pinned expectations preserved; NO new refusal code, per the
     * ctest-#8 witness) — and the drop is COUNTED + disclosed
     * (ijim_pi_outstanding_reg_drops + RS126-STARVE line in main.c),
     * never again silent. */
    int slot = -1;
    for (unsigned i = 0; i < g_pi_out_n; i++)
        if (!g_pi_out[i].active) { slot = (int)i; break; }
    if (slot < 0 && g_pi_out_n < PI_OUTSTANDING_CAP)
        slot = (int)g_pi_out_n++;
    if (slot < 0) {
        g_pi_out_reg_drops++;            /* LOUD census, silent no more */
    } else {
        pi_outstanding_t *o = &g_pi_out[slot];
        o->active = 1;
        g_pi_out_active++;
        o->complete_tick = ijim_pi_completion_tick(req, issue_tick);
        o->done_mq = done_mq;
    }
    return 0;
}

int ijim_pi_poll(uint64_t now_tick) {
    if (g_pi_out_active == 0u) return 0;
    int fired = 0;
    for (int i = 0; (unsigned)i < g_pi_out_n; i++) {   /* [cp26] unsigned-total compare */
        pi_outstanding_t *o = &g_pi_out[i];
        if (!o->active) continue;
        if (o->complete_tick <= now_tick) {
            o->active = 0;
            g_pi_out_active--;
            g_pi_completions++;   /* [pc12] see g_pi_completions law above    */
            if (o->done_mq) {
                /* libultra contract: completion posts the PI event. NOBLOCK:
                 * a full queue is a real overflow condition; the completion
                 * itself already happened. */
                (void) ijim_mq_send(o->done_mq,
                                   (void *)(uintptr_t)IJIM_OS_EVENT_PI,
                                   IJIM_MESG_NOBLOCK);
            }
            fired++;
        }
    }
    return fired;
}

int ijim_pi_witness_count(void) { return g_pi_witness_n; }

const ijim_pi_witness_t *ijim_pi_witness_get(int i) {
    if (i < 0 || (unsigned)i >= g_pi_witness_n) return NULL;
    return &g_pi_witness[i];
}

void ijim_pi_witness_reset(void) { g_pi_witness_n = 0; }

uint64_t ijim_pi_completions(void) { return g_pi_completions; }

/* [rs126] outstanding-table-full (-8) refusal count (see SLOT-RECLAIM LAW) */
uint64_t ijim_pi_outstanding_reg_drops(void) { return g_pi_out_reg_drops; }

/* [adp20] asyncDevicePumpS20: earliest FUTURE completion among outstanding
 * transfers (pure read over g_pi_out[]), so an all-blocked idle pump can jump
 * simulated time exactly to the next dmaFinished() analogue instead of
 * spinning per-tick. 0 == nothing in flight. Deterministic scan order; no
 * host time anywhere (SIMULATED-CLOCK law unchanged). */
uint64_t ijim_pi_next_completion_tick(void)
{
    if (g_pi_out_active == 0u) return 0u;
    uint64_t best = 0u;
    for (unsigned i = 0; i < g_pi_out_n; i++) {
        if (!g_pi_out[i].active) continue;
        if (best == 0u || g_pi_out[i].complete_tick < best)
            best = g_pi_out[i].complete_tick;
    }
    return best;
}

/* ---- CART READ-THROUGH seam (lane fullRomExecS1; declaration law in pi.h)
 * Opt-in process-scoped flag; NOT cleared by ijim_pi_init(). A LOAD whose bus
 * address lies ABOVE the RDRAM image but BELOW the device-window block is
 * answered from ROM file bytes through THIS module's ONE sanctioned cart
 * decode, pi_cart_file_off() — the same function that resolves DMA sources
 * (measured src_form ROM_WINDOW_0x10______ with rom_file_off = low bits of the
 * programmed bus address, scripts/arestrace_lane/tables_primary1800b/
 * pi_dma_all.csv; the retail .z64 is 0x2000000 bytes so the FULL low-28-bit
 * extent is required, not A[23:0]). All five alias views of one physical bus
 * address share their low 28 bits, so normalize-then-cart-decode reaches the
 * same byte from KUSEG/KSEG0/KSEG1/CKSEG/SSEG spellings; NO local region-tag
 * mask is introduced here (tests/test_pi.c bypass scan forbids one). Stores are
 * never served here: they keep the exec-core named refusal
 * (TODO(PI-cart-write-sink)). Zero authored content: pure ROM-window semantics.
 */
#define PI_PBUS_RDRAM_CEILING   0x04000000u /* every device window starts at  */
                                            /* 0x0400_0000 (dev_window/       */
                                            /* ijim_devwin.c window_of        */
                                            /* ranges, ares memory/bus.hpp    */
                                            /* lsb ordering); the 8 MiB       */
                                            /* RDRAM image and the whole      */
                                            /* 0x2000000-byte cart extent     */
                                            /* live far below that.           */

static int      g_pi_readthrough_enabled;
static uint64_t g_pi_passthrough_reads;
static uint32_t g_pi_passthrough_last;

void ijim_pi_enable_readthrough(void) { g_pi_readthrough_enabled = 1; }
int  ijim_pi_readthrough_enabled(void) { return g_pi_readthrough_enabled; }
uint64_t ijim_pi_passthrough_reads(void) { return g_pi_passthrough_reads; }
uint32_t ijim_pi_passthrough_last_addr(void) { return g_pi_passthrough_last; }

int ijim_pi_rom_passthrough(uint32_t addr32, unsigned bits, uint32_t *out)
{
    if (!g_pi_readthrough_enabled || !g_pi_rom || !out) return -1;
    if (bits != 8u && bits != 16u && bits != 32u) return -1;
    /* Alias identity first (five-form law), then THE cart decode. */
    uint32_t file_off = pi_cart_file_off(ijim_ptr_normalize(addr32));
    if (file_off < IJIM_RDRAM_SIZE)     return -2;  /* RAM should have served */
    if (file_off >= PI_PBUS_RDRAM_CEILING) return -3; /* device windows own it */
    uint32_t base = file_off & ~3u;
    uint8_t b[4];
    if (ijim_rom_read(g_pi_rom, base, b, 4) != 0) return -4;
    uint32_t word = ((uint32_t)b[0] << 24) | ((uint32_t)b[1] << 16) |
                    ((uint32_t)b[2] << 8) | (uint32_t)b[3];
    unsigned wb = bits / 8u;
    unsigned lane = (unsigned)(file_off & 3u);
    if (lane + wb > 4u) return -5;         /* would cross a cart word        */
    uint32_t mask = (bits == 32u) ? 0xFFFFFFFFu : ((1u << bits) - 1u);
    *out = (word >> (32u - bits - 8u * lane)) & mask;
    g_pi_passthrough_reads++;
    g_pi_passthrough_last = addr32;
    return 0;
}

typedef struct {
    int      active[PI_OUTSTANDING_CAP];
    uint64_t complete_tick[PI_OUTSTANDING_CAP];
    unsigned out_n;
    unsigned out_active;
    uint64_t completions;
    uint64_t out_reg_drops;
    uint64_t oor_exec;
    uint64_t oor_drop;
} pi_ckpt_t;

size_t ijim_pi_ckpt_size(void) {
    return sizeof(pi_ckpt_t);
}

int ijim_pi_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(pi_ckpt_t)) return -1;
    pi_ckpt_t s;
    memset(&s, 0, sizeof(s));
    for (int i = 0; i < PI_OUTSTANDING_CAP; i++) {
        s.active[i]        = g_pi_out[i].active;
        s.complete_tick[i] = g_pi_out[i].complete_tick;
    }
    s.out_n         = g_pi_out_n;
    s.out_active    = g_pi_out_active;
    s.completions   = g_pi_completions;
    s.out_reg_drops = g_pi_out_reg_drops;
    s.oor_exec      = g_pi_oor_exec;
    s.oor_drop      = g_pi_oor_drop;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_pi_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(pi_ckpt_t)) return -1;
    pi_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    if (s.out_n > PI_OUTSTANDING_CAP) return -1;
    unsigned active_cnt = 0u;
    for (int i = 0; i < PI_OUTSTANDING_CAP; i++) {
        g_pi_out[i].active        = s.active[i] ? 1 : 0;
        g_pi_out[i].complete_tick = s.complete_tick[i];
        g_pi_out[i].done_mq       = NULL;
        if ((unsigned)i < s.out_n && g_pi_out[i].active) active_cnt++;
    }
    g_pi_out_n         = s.out_n;
    g_pi_out_active    = active_cnt;
    g_pi_completions   = s.completions;
    g_pi_out_reg_drops = s.out_reg_drops;
    g_pi_oor_exec      = s.oor_exec;
    g_pi_oor_drop      = s.oor_drop;
    g_pi_witness_n     = 0u;
    return 0;
}
