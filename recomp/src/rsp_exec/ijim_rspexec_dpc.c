/* ijim_rspexec DPC adapter: the upper COP0 window ($8..$15 -> DPC_START..)
 * wired to a coarse, list-granular display-processor completion model.
 *
 * Where all 9 gated sites resolve (P3 §3/§4: "NEW explicit: upper-window <->
 * DP adapter ... where all 9 gates actually resolve; coarse completion
 * modeling provably sufficient (current advances at kick)").
 *
 * Citation base: ~/git_repos/ares/ares/n64/rdp/io.cpp (the pinned RDP; the
 * frozen RSP copy set routes here via interpreter-scc.cpp:4,10).
 *   START  io.cpp:73-76  latch only when !startValid; ALWAYS startValid=1
 *   END    io.cpp:78-86  end&~7; if startValid { current=start;
 *                        startValid=0; } flushCommands()
 *   STATUS io.cpp:19-32  read bits; io.cpp:88-97 xfc write bits
 *   CURRENT/CLOCK/BUSY read-only io.cpp:99-118
 * Coarse-completion constants are DECLARED (provenance rows
 * dpc.coarse_completion / dpc.pipeline_counters / dp.ready): the ORDERING
 * and current-advance semantics are cited; drain LATENCY is a model constant,
 * never presented as a hardware measurement.
 */
#include <stdarg.h>   /* [supplyGateLM401] lm_print() varargs              */
#include <stdio.h>
#include <string.h>

#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"

#define DPC_DRAIN_CYCLES_PER_8B 8u /* DECLARED model constant (provenance
                                     * row dpc.coarse_completion); tick-
                                     * derived progression only */

/* [rs48] Authoritative display-list bracket log: EVERY END-write that closed
 * a START->END pair (the ONLY boundary-defining writes, spec
 * DPC_WINDOW_SPEC_S29 §A.6) records its REAL guest-authored [start,end) here
 * at KICK time. Pure bookkeeping over values already latched by the cited
 * law — no synthesis, no renderer coupling. Ring holds the newest entries;
 * total counter never wraps. */
/* [bracketResumeBRK565 CAPACITY] 64 was sized for PAIRED kicks only. Once
 * UNPAIRED forward-DPC_END WINDOW-EXTENSION writes are also recorded (the
 * retail streaming law, docs/bracketResumeBRK565_impl_2026-11-29.md §2),
 * the burst that one VI field carries exceeds 64 IN THE GAME'S OWN
 * BEHAVIOUR: the banked Ares DPC register trace (ares_tri_f860, file
 * rdp_io.raw.txt) shows max 669 DPC_END writes in a single VI frame
 * (vi=864; 155,618 END writes over 695 lit frames). A per-field consumer
 * (fc_feed_new_kicks runs at the field boundary) with a 64-entry ledger
 * would EVICT the field's own extension windows before ever reading them —
 * the resume cure would be capacity-capped at 64 brackets/field. 1024
 * covers the observed worst-case field burst with headroom; eviction
 * beyond that stays HONESTLY counted (evicted=). Pure ledger capacity over
 * MMIO events that already happened — no new state, no synthesis.
 * [dgl775+ODKF776 RAISE 1024->16384] Under FULL PLAY POSTURE (Babylon-era
 * interactive ride, BDR773 lineage) the per-field DPC_END burst exceeds the
 * f860-attract figure this constant was sized against: the banked LEGA-class
 * receipts show cumulative evicted=23,912 by ~f1230, which silently destroys
 * bracket-resume framing on BOTH consumers (evicted kicks count into g_p.evicted
 * / g_fc_feed_evicted and their captured operands are lost WITH the slots).
 * Since the fetch-immediacy cure makes every certified bracket's WORD BYTES
 * live in this ring (CAP below), eviction now also = operand loss, not just
 * window bookkeeping loss. 16384 x {8B KICKS + 4KiB CAP} keeps the raise pure
 * ledger capacity (virtual BSS; CAP pages touch only as slots cycle); producer
 * and both consumers already negotiate size solely through
 * ijim_rspexec_dpc_kick_ring() -- zero literal mirrors downstream. */
#define RX_DPC_KICK_RING 16384
typedef struct { uint32_t start, end; } rx_dpc_kick_t;
static rx_dpc_kick_t KICKS[RX_DPC_KICK_RING];
static uint64_t C_KICKS;                  /* monotone total                   */

/* [bfc742 BEGIN] FETCH-IMMEDIACY CAPTURE AT THE PRODUCER SEAM.
 * The cited reference consumes a bracket's bytes SYNCHRONOUSLY inside the very
 * DPC_END write that opened it: io.cpp:85 flushCommands() -> render(), and its
 * GPU-accel bridge fetches EXACTLY [current,end) whole pairs at that instant
 * (~/git_repos/ares/ares/n64/vulkan/vulkan.cpp:94-109 READ-ONLY cite). Our feed
 * is batched to the field boundary (devwin fc_feed_new_kicks / of92 replay), so
 * reading DL bytes at WALK time can consume a LATER heap generation than the
 * one the DP would have DMA'd — lane dlistFramingAutopsyDLFA598 §DF-A receipted
 * such rewrites happening under live brackets at f856. Cure law = verbatim
 * hardware/Ares semantics, NOT policy: capture the bracket words NOW (bytes as
 * they exist when END closes), hand consumers a read-only overlay of exactly
 * what the modelled DP fetched. Nothing is suppressed, clamped, reordered or
 * authored here: same MMIO events already happened; this copies their operands.
 * Lifecycle = the ring slot's own: a new kick overwriting slot i also retires
 * slot i's bytes, so no extra eviction bookkeeping exists. Brackets larger
 * than RX_KICK_CAP_BYTES stay UNCERTIFIED (nwords==0 => consumers fall back to
 * today's walk-time reads, honestly disclosed by counter); dmem-sourced lists
 * (DPC.source==1, rare io.cpp:56 family) are likewise not captured. */
#define RX_KICK_CAP_BYTES 0x1000u          /* per-bracket capture ceiling     */
#define RX_KICK_CAP_WORDS (RX_KICK_CAP_BYTES / 4u)
static uint32_t CAP[RX_DPC_KICK_RING][RX_KICK_CAP_WORDS];
static uint32_t CAPN[RX_DPC_KICK_RING];    /* captured word count (0 = none)  */
static uint64_t C_CAP_OK, C_CAP_BIG, C_CAP_DMEM;   /* census (never printed mid-run) */

/* [supplyGateLM401 LM1] INDEPENDENT WIDE-WINDOW KICK WITNESS (_DBG probe).
 * Lane supplyGateLM401 mission LM1 adjudicates whether "kicks == 96" is a
 * real wall or an artifact of the 64-entry rs48 ring as SAMPLED by the
 * piwAL DLCLASS walk. This instrument reconstructs the register-write
 * history AT THE PRODUCER SEAM ITSELF (rx_dpc_write, the sole entry for the
 * RSP COP0 $8..$B window per ijim_rspexec_core.c:1685/1719) with its OWN
 * wider resident ring plus uncapped monotone counters covering ALL four
 * writable regs (START/END/CURRENT-attempt/XFC), including writes that did
 * NOT close a pair (latch-blocked START attempts while start_valid — visible
 * on silicon too via io.cpp:73-76). It shares NO state with the rs48 ring:
 * agreement between the two families is corroboration, disagreement is a
 * named finding. ARMING IS COMPOSITION-ROOT-OWNED (main.c reads the env
 * sentinel and calls ijim_rspexec_kicklog_arm — rsp_exec keeps ZERO env
 * names per prov lint, same law as [ceCensus]). Emission is stderr-only:
 * stdout/XNORM byte-inert by construction. Counters are ALWAYS live once
 * armed; the print cap governs LINES only and drops are disclosed. */
#define LM_KICK_SLOTS 512u                /* 8x wider than the rs48 ring      */
#define LM_PRINT_CAP  2048u               /* immediate-row line cap           */
void ijim_rspexec_kicklog_arm(int on);    /* fwd (declared in rsp_exec hdr)   */
static int       g_lm_on;
static lm_kick_rec_t LM_RECS[LM_KICK_SLOTS];
static lm_kick_stats_t LM_ST;             /* zero-init; re-zeroed at arm      */
int ijim_rspexec_kicklog_armed(void) { return g_lm_on; }
void ijim_rspexec_kicklog_stats(lm_kick_stats_t *out) { if (out) *out = LM_ST; }
const lm_kick_rec_t *ijim_rspexec_kicklog_rec(uint64_t seq)
{
    if (!g_lm_on) return NULL;
    if (seq >= LM_ST.kicks || (LM_ST.kicks > LM_KICK_SLOTS &&
        seq < LM_ST.kicks - LM_KICK_SLOTS)) return NULL;   /* evicted/absent  */
    return &LM_RECS[seq % LM_KICK_SLOTS];
}
static uint64_t lm_now(void)
{ return rx_internal_tick(); }
static void lm_print(const char *what, const char *fmt, ...)
{
    if (!g_lm_on) return;
    if (LM_ST.lines >= LM_PRINT_CAP) { LM_ST.print_dropped++; return; }
    LM_ST.lines++;
    fprintf(stderr, "[lmLM401] %s ", what);
    va_list ap; va_start(ap, fmt); vfprintf(stderr, fmt, ap); va_end(ap);
    fputc('\n', stderr);
}
void ijim_rspexec_kicklog_arm(int on)
{
    memset(&LM_ST, 0, sizeof LM_ST);
    memset(LM_RECS, 0, sizeof LM_RECS);
    g_lm_on = on ? 1 : 0;                 /* composition-root re-arm reset    */
}

typedef struct {
    uint32_t start, end, current;
    int      start_valid;                 /* io.cpp:73-76 */
    uint32_t source, freeze, flush;       /* xfc latches io.cpp:88-97 */
    uint64_t clock_reset_cycle;           /* io.cpp:97 clock reset bit9 */
    /* [dpcC] ares command-struct pipeline state (rdp.hpp:84-90 field names;
     * STATUS read io.cpp:25-37; write-clears io.cpp:101-103): */
    int      buffer_busy;                 /* io.cpp:31 bit6 / :103          */
    int      pipe_busy;                   /* io.cpp:30 bit5 / :102          */
    int      start_gclk;                  /* io.cpp:28 bit3 (startGclk)     */
    int      ready;                       /* io.cpp:32 bit7; POWER-ON 1 per
                                           * rdp.hpp:90 `n1 ready = 1` AND
                                           * MEASURED row dp.status_read.bits
                                           * (rdp_io seq=18 value 0x80).     */
    /* tmemBusy (bit4/io.cpp:29,:101) stays 0: no TMEM consumer modeled
     * (DECLARED family of the dpc.pipeline_counters provenance row).        */
    /* coarse drain state: */
    int      drain_active;
    int64_t  drain_due_cycle;
    int      list_kicks;                  /* completed END-kicks           */
    int      event_posted;                /* drain completion(s) logged     */
    /* [dpcC] monotone count of SYNC_FULL command bodies retired inside a
     * completed span — the model's execution tally of the ONE site carrying
     * mi.raise(MI::IRQ::DP) in the cited reference (render.cpp:617-623).    */
    uint64_t full_sync_events;
} rx_dpc_t;

static rx_dpc_t DPC;
int g_rx_dpc_drain_active;
int64_t g_rx_dpc_due_cycle;

void rx_dpc_reset(void)
{
    memset(&DPC, 0, sizeof DPC);
    g_rx_dpc_drain_active = 0;
    g_rx_dpc_due_cycle = 0;
    DPC.ready = 1;                        /* ares rdp.hpp:90 power-on truth  */
    memset(KICKS, 0, sizeof KICKS);
    C_KICKS = 0;                          /* composition-root re-arm reset   */
    /* [bfc742] capture pool dies with its ring across re-arms (same law). */
    memset(CAP, 0, sizeof CAP);
    memset(CAPN, 0, sizeof CAPN);
    C_CAP_OK = C_CAP_BIG = C_CAP_DMEM = 0;
    /* [supplyGateLM401] keep the independent witness consistent with the
     * production ring across re-arms (same instant, same zeroing law). */
    if (g_lm_on) { memset(&LM_ST, 0, sizeof LM_ST);
                   memset(LM_RECS, 0, sizeof LM_RECS); }
}

uint32_t ijim_rspexec_dpc_current(void) { return DPC.current; }
int      ijim_rspexec_dpc_list_kicks(void) { return DPC.list_kicks; }
int      ijim_rspexec_dpc_event_posted(void) { return DPC.event_posted; }
/* [dpcC] see full_sync_events above. Monotone boot-wide; consumed by the
 * composition root's MI_DP edge law (docs/dpcC_status.md). */
uint64_t ijim_rspexec_dpc_full_sync_completions(void)
{
    if (__builtin_expect(rx_async_is_active() && !rx_async_is_worker(), 0))
        return rx_async_saved_fs();
    return DPC.full_sync_events;
}
uint64_t ijim_rspexec_dpc_kick_total(void)
{
    if (__builtin_expect(rx_async_is_active() && !rx_async_is_worker(), 0))
        return rx_async_saved_kicks();
    return C_KICKS;
}
unsigned ijim_rspexec_dpc_kick_ring(void) { return RX_DPC_KICK_RING; }
int ijim_rspexec_dpc_kick_get(uint64_t seq, uint32_t *start, uint32_t *end)
{
    if (!start || !end) return -1;
    if (seq >= C_KICKS || (C_KICKS > RX_DPC_KICK_RING &&
        seq < C_KICKS - RX_DPC_KICK_RING)) return -1;  /* evicted/absent     */
    *start = KICKS[seq % RX_DPC_KICK_RING].start;
    *end   = KICKS[seq % RX_DPC_KICK_RING].end;
    return 0;
}

/* [bfc742] Read-only view of the bytes this bracket's DP would have DMA'd at
 * END-close instant (see rx_kick_capture law block). *nwords==0 => UNCERTIFIED
 * (oversized/dmem/unreachable): caller must fall back to walk-time reads.
 * The returned pointer aliases the ring slot and stays valid only until that
 * slot is reused by a later kick — consumers use it within the same pass. */
int ijim_rspexec_dpc_kick_get_captured(uint64_t seq, const uint32_t **words,
                                       unsigned *nwords)
{
    if (!words || !nwords) return -1;
    if (seq >= C_KICKS || (C_KICKS > RX_DPC_KICK_RING &&
        seq < C_KICKS - RX_DPC_KICK_RING)) return -1;  /* evicted/absent     */
    const unsigned slot = (unsigned)(seq % RX_DPC_KICK_RING);
    *words  = CAPN[slot] ? CAP[slot] : NULL;
    *nwords = CAPN[slot];
    return 0;
}

void ijim_rspexec_dpc_capture_census(unsigned long long *ok,
                                     unsigned long long *big,
                                     unsigned long long *dmem)
{
    if (ok)   *ok   = (unsigned long long)C_CAP_OK;
    if (big)  *big  = (unsigned long long)C_CAP_BIG;
    if (dmem) *dmem = (unsigned long long)C_CAP_DMEM;
}

uint32_t rx_dpc_read(unsigned idx)
{
    uint32_t v = 0;
    switch (idx & 7) {
    case 0: v = DPC.start;   break;                    /* io.cpp:3-8  */
    case 1: v = DPC.end;     break;                    /* io.cpp:10-14 */
    case 2: v = DPC.current; break;                    /* io.cpp:16-20 */
    case 3:
        v  = (DPC.source & 1u) << 0;                   /* io.cpp:22-25 */
        v |= ((DPC.freeze) ? 1u : 0u) << 1;            /* io.cpp:25 (freeze||crashed) */
        v |= (DPC.flush & 1u) << 2;                    /* io.cpp:26 */
        v |= ((DPC.start_gclk) ? 1u : 0u) << 3;        /* [dpcC] io.cpp:28 startGclk
                                                        * (latch at flushCommands
                                                        * :199, clear at syncFull
                                                        * render.cpp:623) */
        /* bit4 tmemBusy: structurally 0 (DECLARED row dpc.pipeline_counters);
         * bits 5/6 pipeBusy/bufferBusy: [dpcC] MODELED since dpcDoneC164 from
         * the flushCommands set (:197-198) / syncFull clear (:620-621) /
         * xfc-bit7/8 clear (io.cpp:102-103) laws. The retired divergence
         * (read-as-0 vs MEASURED reference 0xa8 mid-epoch) is closed here. */
        v |= 0u << 4;                                  /* io.cpp:29 tmemBusy    */
        v |= ((DPC.pipe_busy)   ? 1u : 0u) << 5;       /* io.cpp:30             */
        v |= ((DPC.buffer_busy) ? 1u : 0u) << 6;       /* io.cpp:31             */
        v |= ((DPC.ready) ? 1u : 0u) << 7;             /* io.cpp:32; field init
                                                        * 1 per rdp.hpp:90 +
                                                        * MEASURED dp.ready row */
        v |= 0u << 8;                                  /* io.cpp:33 DMA busy: 0 */
        v |= 0u << 9;                                  /* endValid: ares itself
                                                        * never SETS command.endValid
                                                        * (rg n64/: only serialize+
                                                        * read), so 0 is CITED, not
                                                        * placeholder; TODO marker
                                                        * kept below for history.  */
        v |= (DPC.start_valid ? 1u : 0u) << 10;        /* io.cpp:31 */
        break;
    case 4: v = (uint32_t)((RX_CYCLES - DPC.clock_reset_cycle) / 3);
            break;                                     /* io.cpp:33-42 clock
                                                        * derived from cycles */
    case 5: v = (uint32_t)(DPC.buffer_busy ? 1u : 0u); break; /* [dpcC] io.cpp:46-50
                                                        * DPC_BUSY counter word */
    case 6: v = (uint32_t)(DPC.pipe_busy   ? 1u : 0u); break; /* [dpcC] io.cpp:52-56
                                                        * DPC_PIPE_BUSY          */
    case 7: v = 0; break;                              /* TMEM_BUSY: struct 0  */
    }
    rx_event(1, (int)(idx & 7), 0, v, 0);
    return v;
}

/* [dpcC] flushCommands() analogue — transcribed from ares n64/rdp/io.cpp:195-209.
 * Call sites mirror the cited reference EXACTLY two places: DPC_END write
 * (io.cpp:85) and STATUS freeze-CLEAR write (io.cpp:97 `command.freeze = 0,
 * flushCommands()`). Coarse divergence DECLARED: ares renders inline here via
 * Thread synchronization; we arm/re-arm nothing while a drain is already in
 * flight (a re-entry would only extend latency; double-counting list_kicks is
 * impossible with that guard and IS prevented). bufferBusy clears before
 * return exactly as io.cpp:207; ready sets at io.cpp:208. pipeBusy/startGclk
 * DELIBERATELY persist past return whenever no SYNC_FULL retired inside the
 * rendered span — in ares they are cleared ONLY by syncFull's body
 * (render.cpp:617-623), never by flushCommands; faithfully observable busy
 * persistence until an xfc bit7/bit8 clear (io.cpp:102-103). */
static void rx_dpc_flush_commands(void)
{
    if (DPC.freeze) return;               /* io.cpp:196 (crashed unmodeled ≡0)*/
    DPC.buffer_busy = 1;                  /* io.cpp:197                       */
    DPC.pipe_busy   = 1;                  /* io.cpp:198                       */
    DPC.start_gclk  = 1;                  /* io.cpp:199                       */
    if (DPC.end > DPC.current && !DPC.drain_active) {
        /* render(): coarse byte-derived drain latency (DECLARED row
         * dpc.coarse_completion; ORDERING cited io.cpp:200-206). */
        DPC.drain_active = 1;
        g_rx_dpc_drain_active = 1;
        DPC.drain_due_cycle = (int64_t)RX_CYCLES +
            (int64_t)((DPC.end - DPC.current) / 8 * DPC_DRAIN_CYCLES_PER_8B);
        g_rx_dpc_due_cycle = DPC.drain_due_cycle;
    }
    DPC.buffer_busy = 0;                  /* io.cpp:207                       */
    DPC.ready = 1;                        /* io.cpp:208                       */
}

/* [dpcC] Did the just-consumed span [cur,end) contain a Sync_Full command?
 * Walk with the SAME length law the substrate's own staged walker applies
 * (rdp_be_impl.cpp ijim_rdp_be_dpc_range: nwords = 2 + ((op&0x80)==0 ?
 * ((op>>5)&3)*2 : 0)); opcode field per lane-wf65 F5 audit: (first_u32 >> 24)
 * & 0x3F == 0x29 (ares render.cpp:194 op>>56&0x3f on the big-endian pair ==
 * first-word byte3; parallel-rdp rdp_device.cpp:923 (words[0]>>24)&63; the
 * brief-literal >>26 is NOT the cited field — declared there, adopted here).
 * Memory source follows ares render():59 `!command.source ? rdram.ram :
 * rsp.dmem`. A read gap stops honestly and yields found=0 with *complete=0:
 * callers must never treat incomplete as proven-absent. */
extern uint32_t rx_ram_read(uint64_t phys);      /* core.c accessor seam       */
extern uint32_t rspex_dmem_read_u(uint32_t addr, unsigned nbytes); /* core.c   */
extern const uint8_t *g_rx_fast_rdram;           /* [wslFastRealtime] bulk cap */
extern uint32_t       g_rx_fast_rdram_size;

/* [bfc742] Copy the bracket operands at the instant END closes them (see law
 * block above). Side-effect-free reads through the SAME accessor the span-sync
 * walker below already uses on this path (rx_dpc_span_has_fullsync). Returns
 * captured word count stored for slot `seq`; 0 => uncertified (consumer falls
 * back to walk-time reads). */
static void rx_kick_capture(uint64_t seq, uint32_t begin, uint32_t end)
{
    const unsigned slot = (unsigned)(seq % RX_DPC_KICK_RING);
    CAPN[slot] = 0;
    if (DPC.source) { C_CAP_DMEM++; return; }          /* dmem list: not modeled */
    const uint64_t need = (uint64_t)end - (uint64_t)begin;
    if (need > RX_KICK_CAP_BYTES) { C_CAP_BIG++; return; }
    uint32_t n = 0;
    if (g_rx_fast_rdram && !(begin & 3u) && !(end & 3u) &&
        end <= g_rx_fast_rdram_size) {
        n = (uint32_t)(need >> 2);
        if (n > RX_KICK_CAP_WORDS) n = RX_KICK_CAP_WORDS;
        if (n) memcpy(CAP[slot], g_rx_fast_rdram + begin, (size_t)n * 4u);
    } else {
        for (uint32_t a = begin; a < end && n < RX_KICK_CAP_WORDS; a += 4u, n++)
            CAP[slot][n] = rx_ram_read((uint64_t)a);
    }
    CAPN[slot] = n;
    if (n) C_CAP_OK++;
}

static int rx_dpc_span_has_fullsync(uint32_t cur, uint32_t end, int *complete)
{
    int found = 0;
    *complete = 1;
    const int fast = (!DPC.source && g_rx_fast_rdram && !(cur & 3u) &&
                      end <= g_rx_fast_rdram_size);
    while (cur < end) {
        uint32_t w0;
        if (fast) {
            memcpy(&w0, g_rx_fast_rdram + cur, 4u);
        } else {
            w0 = DPC.source ? rspex_dmem_read_u(cur & 0xFFFu, 4u)
                            : rx_ram_read((uint64_t)cur);
        }
        const unsigned ob = (w0 >> 24) & 0xFFu;   /* opcode byte (walker law) */
        if ((ob & 0x3Fu) == 0x29u) found = 1;     /* Sync_Full (render.cpp
                                                   * commandNames index 0x29) */
        const unsigned nwords = 2u + (((ob & 0x80u) == 0u) ? (((ob >> 5) & 3u) * 2u)
                                                           : 0u);
        if (cur + nwords * 4u > end) { *complete = 0; break; } /* truncated tail */
        cur += nwords * 4u;
    }
    return found;
}

void rx_dpc_write(unsigned idx, uint32_t value)
{
    rx_event(1, (int)(idx & 7), 1, value, 0);
    /* [ceCensus] kick-authoring spine: ucode-authored $8/$9/$B words. */
    /* [rspTimeRX223] cyc= added: engine-cycle coordinate of every kick-authoring
     * write — THE calibration datum for the concurrent-RSP clock-ratio constant
     * (docs/rspTimeRX_status.md constants table; retail band gate 1,025–1,182t).
     * stderr-only when armed => stdout/XNORM invariant (dpcDoneX inertness law). */
    if ((idx & 7u) <= 3u && rx_ce_dbg())
        rx_ce("DPC-WR", "reg=%u v=0x%08X sv=%d cur=0x%08X end=0x%08X"
              " kicks=%u fs=%llu drain=%d tick=%llu cyc=%llu", (unsigned)(idx & 7u),
              value, DPC.start_valid, DPC.current, DPC.end,
              (unsigned)C_KICKS, (unsigned long long)DPC.full_sync_events,
              DPC.drain_active,
              (unsigned long long)rx_internal_tick(),
              (unsigned long long)RX_CYCLES);
    switch (idx & 7) {
    case 0: {                                         /* io.cpp:73-76 */
        /* [supplyGateLM401] witness-only record BEFORE the latch law so a
         * latch-blocked attempt is visible exactly as silicon sees it. */
        if (g_lm_on) {
            LM_ST.wr_start++;
            if (DPC.start_valid) {
                LM_ST.start_latch_blocked++;
                lm_print("START-LATCH-BLOCKED", "v=0x%08X t=%llu cur=0x%08X"
                         " end=0x%08X pending_start=0x%08X",
                         value, (unsigned long long)lm_now(),
                         DPC.current, DPC.end, DPC.start);
            }
        }
        if (!DPC.start_valid) DPC.start = value & 0x00FFFFF8u;
        DPC.start_valid = 1;
        break; }
    case 1: {                                        /* io.cpp:78-86 */
        if (g_lm_on) LM_ST.wr_end++;
        const uint32_t prev_end = DPC.end;  /* [brk565] window BEFORE this write */
        DPC.end = value & 0x00FFFFF8u;
        int kicked = 0;
        if (DPC.start_valid) {
            DPC.current = DPC.start;
            DPC.start_valid = 0;
            kicked = 1;
            /* [rs48] bracket becomes AUTHORITATIVE at this instant (spec
             * §A.6): log real [current,end) before any drain modeling.     */
            KICKS[C_KICKS % RX_DPC_KICK_RING].start = DPC.current;
            KICKS[C_KICKS % RX_DPC_KICK_RING].end   = DPC.end;
            rx_kick_capture(C_KICKS, DPC.current, DPC.end); /* [bfc742] */
            /* [supplyGateLM401] independent wide-ring stamp at THE SAME
             * producer instant (own counters, own tick stamp, no shared
             * state with the rs48 ring above). */
            if (g_lm_on) {
                const uint64_t t = lm_now();
                LM_RECS[C_KICKS % LM_KICK_SLOTS].start = DPC.current;
                LM_RECS[C_KICKS % LM_KICK_SLOTS].end   = DPC.end;
                LM_RECS[C_KICKS % LM_KICK_SLOTS].t     = t;
                if (!LM_ST.first_kick_t) LM_ST.first_kick_t = t;
                LM_ST.last_kick_t = t;
                LM_ST.kicks++;
                lm_print("KICK", "seq=%llu t=%llu span=[0x%08X,0x%08X)"
                         " len=%u", (unsigned long long)(C_KICKS),
                         (unsigned long long)t, DPC.current, DPC.end,
                         (unsigned)(DPC.end - DPC.current));
            }
            C_KICKS++;
        } else if (DPC.end > prev_end && prev_end != 0u) {
            /* [bracketResumeBRK565] DPC_END WINDOW-EXTENSION kick. Retail
             * ground truth (Ares DPC register trace ares_tri_f860, file
             * rdp_io.raw.txt, banked by Lane triangleSpaceTS564 — see
             * docs/triangleSpaceTS564_impl_2026-11-29.md §2/§8 and
             * docs/bracketResumeBRK565_impl_2026-11-29.md §2 for the run
             * root; iter=926 vi=867): after START=0x74f000 + END=0x74f0b0,
             * the game's
             * DPC driver STREAMS the list by writing DPC_END FORWARD (+0xB0 =
             * exactly one 44-word Shaded_Texture_Zbuffer_Triangle per write:
             * 0x74f160, 0x74f210, 0x74f2c0, 0x74f370, ...) WITHOUT rewriting
             * DPC_START. In the cited reference (ares n64/rdp/io.cpp:78-86)
             * such a write keeps command.current AT the fetch boundary and
             * flushCommands() renders [current, end) — the DP RESUMES the same
             * bracket where the previous window stopped. Pre-change our ring
             * recorded NOTHING for these writes, so every downstream content
             * consumer (fieldcap live feed, of92 feed) walked only the first
             * bracket and ABANDONED every later one — the receipted root cause
             * of 1 enqueued triangle where retail streams the whole list
             * (docs/triangleSpaceTS564_impl_2026-11-29.md §8). This record is
             * PURE BOOKKEEPING of an MMIO event that already happened and
             * already ran flushCommands(): ZERO change to busy bits, drain
             * arming, current law, or DP interrupt timing (rx_dpc_flush_commands
             * below is byte-unchanged). start = prev_end is the ares-clamped
             * fetch boundary (after every render ares leaves current == end;
             * the trace's DPC_CURRENT readbacks 0074f0b0 => after the
             * END<=0074f0b0 write confirm the clamp law). Consumers pair this
             * record with the walker's pending-bracket resume
             * (rdp_be_impl.cpp [brk565]) to handle windows whose extension
             * start falls mid-command. */
            KICKS[C_KICKS % RX_DPC_KICK_RING].start = prev_end;
            KICKS[C_KICKS % RX_DPC_KICK_RING].end   = DPC.end;
            rx_kick_capture(C_KICKS, prev_end, DPC.end);    /* [bfc742] */
            if (g_lm_on)
            {
                const uint64_t t = lm_now();
                LM_RECS[C_KICKS % LM_KICK_SLOTS].start = prev_end;
                LM_RECS[C_KICKS % LM_KICK_SLOTS].end   = DPC.end;
                LM_RECS[C_KICKS % LM_KICK_SLOTS].t     = t;
                if (!LM_ST.first_kick_t) LM_ST.first_kick_t = t;
                LM_ST.last_kick_t = t;
                LM_ST.kicks++;
                lm_print("END-EXTEND", "seq=%llu t=%llu span=[0x%08X,0x%08X)"
                         " len=%u (unpaired forward DPC_END, io.cpp:78-86"
                         " resume window)", (unsigned long long)(C_KICKS),
                         (unsigned long long)t, prev_end, DPC.end,
                         (unsigned)(DPC.end - prev_end));
            }
            C_KICKS++;
        } else if (g_lm_on) {
            /* END-write without a latched START: flushCommands still runs
             * per io.cpp:85 cited law — count and print as NON-KICK pair. */
            lm_print("END-WITHOUT-START", "v=0x%08X t=%llu cur=0x%08X",
                     value, (unsigned long long)lm_now(), DPC.current);
        }
        /* [dpcC] io.cpp:85 flushCommands() runs UNCONDITIONALLY after an END
         * write in the cited reference (not only for a valid pair). Its busy
         * latch half covers every unfrozen END; its render half is our coarse
         * drain (latency bytes/8*constant DECLARED row dpc.coarse_completion;
         * ORDERING/current=start cited io.cpp:81-83,200-206). */
        rx_dpc_flush_commands();
        if (kicked && DPC.end <= DPC.current)
            DPC.list_kicks++;      /* empty list: already at end            */
        break; }
    case 3:                                          /* io.cpp:88-97 xfc */
        if (g_lm_on) LM_ST.wr_xfc++;
        if (value & 0x1u) DPC.source = 0;
        if (value & 0x2u) DPC.source = 1;
        if (value & 0x4u) { DPC.freeze = 0;
                            /* [dpcC] io.cpp:97: freeze-CLEAR ALSO invokes
                             * flushCommands() in the cited reference.       */
                            rx_dpc_flush_commands(); }
        if (value & 0x8u) DPC.freeze = 1;
        if (value & 0x10u) DPC.flush = 0;
        if (value & 0x20u) DPC.flush = 1;
        /* [dpcC] bits 6/7/8 clear tmem/pipe/buffer counters when !crashed
         * (io.cpp:101-103; crashed unmodeled ≡0): tmem stays structurally 0,
         * pipeBusy/bufferBusy are LIVE state since dpcDoneC164. */
        if (value & 0x40u) { /* tmemBusy := 0 — already structurally 0 */ }
        if (value & 0x80u) DPC.pipe_busy = 0;
        if (value & 0x100u) DPC.buffer_busy = 0;
        if (value & 0x200u) DPC.clock_reset_cycle = RX_CYCLES; /* io.cpp:97 */
        break;
    case 2: if (g_lm_on) LM_ST.wr_current_attempt++; break;
    case 4: case 5: case 6: case 7:
        break;                     /* read-only registers: cited no-op
                                    * writes (io.cpp:99-118) */
    }
    /* TODO(DPC-endValid): HISTORICAL marker retained for lineage — CLOSED on
     * evidence since dpcDoneC164: ares ITSELF never ASSIGNS command.endValid
     * anywhere under n64/ (declaration rdp.hpp:88, READ io.cpp:34, save/load
     * serialization.cpp:15 and NOTHING else; rg over rdp/+rsp/), so bit9==0
     * is CITED behavior of the pinned reference, not an unfilled placeholder.
     * The captured epoch's RSP likewise never reads endValid (break epilogue). */
}

int ijim_rspexec_dpc_busy(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return 0;
    return DPC.drain_active != 0;
}

void rx_dpc_clock_advance(void)
{
    if (!DPC.drain_active) return;
    if ((int64_t)RX_CYCLES < DPC.drain_due_cycle) return;
    DPC.drain_active = 0;
    g_rx_dpc_drain_active = 0;
    uint32_t span_cur = DPC.current;      /* [dpcC] capture before overwrite  */
    DPC.current = DPC.end;                /* list fully consumed (coarse)     */
    DPC.list_kicks++;
    DPC.event_posted = 1;
    /* [dpcC] SYNC_FULL retirement law (ares render.cpp:612-623): the ONE
     * mi.raise(MI::IRQ::DP) call site in the whole tree sits inside syncFull,
     * together with the bufferBusy/pipeBusy clears (:620-621) and the
     * startGclk clear (:623). They fire ONLY when a Sync_Full command body
     * actually retired inside this span; a span without one leaves busy and
     * startGclk latched (observable until an xfc bit7/bit8 write-clears them,
     * io.cpp:102-103) exactly like the device. full_sync_events is therefore
     * the model's execution tally OF THE RAISE SITE itself; the composition
     * root consumes it as the MI_DP edge truth locus (docs/dpcC_status.md). */
    int complete = 1;
    int fs = rx_dpc_span_has_fullsync(span_cur, DPC.end, &complete);
    if (fs) {
        DPC.full_sync_events++;           /* == mi.raise(MI::IRQ::DP) locus   */
        DPC.pipe_busy   = 0;              /* render.cpp:620-621               */
        DPC.buffer_busy = 0;              /* (already 0 post-flushCommands)   */
        DPC.start_gclk  = 0;              /* render.cpp:623                   */
    }
    {
        char ln[160];
        snprintf(ln, sizeof ln, "[rspexec][dpc] list drain complete (coarse "
                 "model): current=end fullsync_seen=%d scan_complete=%d",
                 fs, complete);
        rx_exec_log(ln);
    }
    /* [ceCensus] coarse list retirement edge (DP-line truth locus family). */
    if (rx_ce_dbg() && C_KICKS)
        rx_ce("DPC-DONE", "span=[0x%08X,0x%08X) fullsync=%d complete=%d"
              " fs_total=%llu kicks=%u tick=%llu", span_cur, DPC.end, fs,
              complete, (unsigned long long)DPC.full_sync_events,
              (unsigned)C_KICKS,
              (unsigned long long)rx_internal_tick());
}

typedef struct {
    rx_dpc_t dpc;
    int      drain_active;
    int64_t  due_cycle;
    uint64_t c_kicks;
} rx_dpc_ckpt_t;

size_t rx_dpc_ckpt_size(void) {
    return sizeof(rx_dpc_ckpt_t);
}

int rx_dpc_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(rx_dpc_ckpt_t)) return -1;
    rx_dpc_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.dpc          = DPC;
    s.drain_active = g_rx_dpc_drain_active;
    s.due_cycle    = g_rx_dpc_due_cycle;
    s.c_kicks      = C_KICKS;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int rx_dpc_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(rx_dpc_ckpt_t)) return -1;
    rx_dpc_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    DPC                   = s.dpc;
    g_rx_dpc_drain_active = s.drain_active;
    g_rx_dpc_due_cycle    = s.due_cycle;
    C_KICKS               = s.c_kicks;
    memset(KICKS, 0, sizeof KICKS);
    memset(CAPN, 0, sizeof CAPN);
    return 0;
}
