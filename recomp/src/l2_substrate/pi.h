/* ijim_v2 — L2 PI (Parallel Interface / cart DMA) — REAL deterministic model.
 *
 * Phase-1b work item ① (docs/PHASE1B_ENTRY.md item 3): unclamped raw .z64 ->
 * XOR-swizzled RDRAM with the destination resolved EXCLUSIVELY through the
 * single translation chokepoint: ijim_mem_translate() -> (off-RDRAM) ->
 * mem.c:60 ijim_tlb_translate() for the 0x41______ overlay window. This
 * module NEVER decodes the destination itself: no region-tag mask, no direct
 * backing-store write, no direct TLB call (enforced by a static scan test,
 * tests/test_pi.c "chokepoint bypass scan", plus behavioral refusal tests).
 *
 * DOCTRINE BOUNDARY: this is device SEMANTICS — legitimate substrate
 * (docs/LAYERING.md fabrication boundary). It supplies ZERO game content:
 * ROM bytes flow READ-ONLY through DUALSPAN via the L1 ijim_rom_t handle
 * (l1_loader/rom_image.h), and every stimulus that drives this model in tests
 * is labeled synthetic test instrumentation.
 *
 * Measured behavior reproduced against
 * ~/git_repos/indiana_jones/scripts/arestrace_lane/tables_primary1800b/:
 *  - Chunk ladder (pi_dma_all.csv, 1976 events): 256 B x1773, 4 KiB x128,
 *    16 KiB x12 + small metadata pokes. The model transfers EXACTLY the
 *    length it is given — UNCLAMPED. The legacy im_dmatok 0x40000 clamp is
 *    NOT carried (G-DMA-OVERLAY requires clamp == 0).
 *  - Same-span reloads (overlay_dma.csv: 160 events / 50 load sequences;
 *    R1 §4.2 table: ROM span 0x4dc30 loaded at vi ~2 -> PA 0x7a5000,
 *    ~61-421 -> PA 0x7df000, ~431 -> PA 0x7e1000): the model carries NO
 *    one-shot-load assumption. Any ROM span may be DMA'd to any window any
 *    number of times; each transfer is independently byte-faithful.
 *  - All observed traffic was cart->RDRAM (R1 §4.1: "Every guest DMA through
 *    f1800 was cart->RDRAM ... READ-direction events: 0" under the table's
 *    cart_to_dram_write naming). The RDRAM->cart direction is modeled as a
 *    named refusal: TODO(PI-cart-write-sink) — no cart write target exists
 *    in v2 and zero such events were measured <=f1800.
 *  - [pc12] DIRECTION-OF-ARRIVAL law (lane piCartWriteS12, cited from the
 *    reference tree): every one of those 1976 organic transfers is STROBED by
 *    the guest store `sw $t7,0xC($t8)` @0x40040848 = PI_WRITE_LENGTH inside
 *    __osPiRawStartDma @0x800407A0 (trigger_pc column; matched twins
 *    rom_build/src/matching/libultra/io/pirawdma.c + devmgr.c dispatch
 *    dm->dma(0,...)). Per ares n64/pi/io.cpp:113-118 + n64/pi/dma.cpp
 *    dmaWrite() the offset-0x0C strobe moves bytes DEVICE->RDRAM, i.e. it IS
 *    this module's IJIM_PI_DMA_READ data flow; the enum semantics here are
 *    unchanged (READ == device->RDRAM), only the register that arms it is
 *    pinned to truth. See ijim_devwin.h "[pc12]" block for the device seam.
 *
 * Completion timing is a function of TICKS ONLY (SIMULATED-CLOCK LAW,
 * clock.h). [piDoneLatencyFD295] RETIRES TODO(PI-cycle-timing): the legacy
 * declared-shape pair (BASE_TICKS=16, BYTES_PER_TICK=32 — ~285x too fast vs
 * reference answer timing) is replaced by the MEASURED ANSWER-TIMING LAW
 * below, compiled in as constants following the DEVWIN_AI_CYCLES_PER_TICK
 * (era #6) / DEVWIN_RSP_DONE_LATENCY_TICKS (era #8) "measured device
 * serialization law" lineage. DERIVATION TABLE (full provenance: campaign-
 * mirrored docs/piDoneLatencyFD295_impl_2026-11-25.md §S1): arm->done deltas
 * of 60 organic cart DMAs captured in reference PI DMA captures
 * recapR1_f17 (posture-tripled reference run, epoch anchors game_boot_vector
 * @count 18,253,993 / osContInit @19,742,103 EXACT), paired pi_dma_arm -> MI
 * PI raise (dmaFinished analogue). The page/buffer/bus-phase functional form
 * reproduces every >=1 KiB transfer to median |err| 0.20% (max 4.76%), and
 * the 1 MiB IPL boot span to +0.00%; sub-KiB classes over-hold up to +31%
 * (declared conservative direction; absolute error <= 190 t). Cross-era
 * consistency: the fitted domain divisor 4.0079 +/- 0.008 cycles/tick equals
 * era #6's banked AI-domain ratio DEVWIN_AI_CYCLES_PER_TICK = 4 (same
 * peripheral bus domain). BSD DOM1 values are RETAIL-AUTHORED register
 * latches written by the ROM at boot inside that capture (final set: LAT
 * 0x40 @count 26212, PWD 0x12 @26233, PGS 7 @26254, RLS 3 @26275); all
 * organic corpus arms execute under those settings with bsdForAddress
 * resolving the 0x10______ cart window to DOM1. No host time-of-day or
 * host-monotonic read exists anywhere in this file.
 *
 * Mid-transfer visibility: bytes are staged at issue time. Under the
 * cooperative scheduler the submitting thread blocks on the completion queue
 * before touching the buffer (the libultra osPiStartDma contract), so
 * mid-transfer reads are unobservable; TODO(PI-midtransfer-visibility) if a
 * future leg needs strict partial-transfer semantics.
 */
#ifndef IJIM_V2_PI_H
#define IJIM_V2_PI_H

#include <stddef.h>
#include <stdint.h>
#include "l1_loader/rom_image.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"

/* ===== [piDoneLatencyFD295] MEASURED DONE-ANSWER LAW CONSTANTS =============
 * Compile-time measured device-latency constants (era #6/#8 DEVWIN_* lineage;
 * derivation table pi.h header note + docs/piDoneLatencyFD295_impl_2026-11-25.md).
 * ijim_pi_completion_tick() is the SINGLE clock truth consumed BOTH by the
 * STATUS busy-bit visibility handoff (main.c bridge -> ijim_devwin_pi_dma_arm
 * -> devwin pi_lazy_retire answering PI_STATUS bit0/bit3) AND by the engine
 * completion/MI posting path (g_pi_out[].complete_tick -> ijim_pi_poll ->
 * g_pi_completions -> MI PI line). Zero env knobs; applies to ALL transfers
 * by size/address — no per-caller special cases. */
#define IJIM_PI_MEASURED_BSD1_LAT   0x40u /* DOM1 latency byte  (retail latch) */
#define IJIM_PI_MEASURED_BSD1_PWD   0x12u /* DOM1 pulse width   (retail latch) */
#define IJIM_PI_MEASURED_BSD1_PGS      7u /* DOM1 page-size nibble: page bytes */
                                          /*   = 1 << (PGS + 2) = 512          */
#define IJIM_PI_MEASURED_BSD1_RLS     3u  /* DOM1 release width (retail latch) */
#define IJIM_PI_ANSWER_PAGE_SETUP_CYCLES  14u /* bus-address phase constant    */
                                          /*   term per touched bus page       */
#define IJIM_PI_ANSWER_BUFFER_CYCLES      28u /* full 128-byte buffer quantum  */
#define IJIM_PI_ANSWER_SCALE_X3             3u /* bus-cycle domain scale       */
#define IJIM_PI_ANSWER_CYCLES_PER_TICK    4u  /* fitted 4.0079 +/- 0.008; ==   */
    /* era #6 banked peripheral-domain ratio DEVWIN_AI_CYCLES_PER_TICK (dev_    */
    /* window/ijim_devwin.c:2387) — same silicon bus domain, cross-era joined.  */

/* DMA direction. IJIM_PI_DMA_READ = device -> RDRAM (the measured
 * cart_to_dram_write class); IJIM_PI_DMA_WRITE = RDRAM -> device. */
typedef enum {
    IJIM_PI_DMA_READ  = 0,
    IJIM_PI_DMA_WRITE = 1
} ijim_pi_dir_t;

/* Request descriptor: device address, RDRAM destination, length, direction. */
typedef struct {
    uint32_t dev_addr;    /* cart bus address, ROM_WINDOW_0x10______ form
                           * (src_form column of pi_dma_all.csv); the ROM file
                           * offset is derived by the cart-window decode
                           * dev_addr & 0x0FFFFFFF (source-side device
                           * addressing — NOT destination translation). */
    uint32_t dram_vaddr;  /* RDRAM destination (any alias view; normalized +
                           * translated ONLY by ijim_mem_translate). */
    uint32_t len;         /* bytes; never clamped */
    int      dir;         /* ijim_pi_dir_t */
    int      prio;        /* libultra OS_PRIORITY_HIGH/NORMAL ordering hook
                           * (single-issuer model: recorded, not yet queued) */
} ijim_pi_dma_req_t;

/* Witness log entry — the raw material for gate G-DMA-OVERLAY. */
typedef struct {
    uint32_t rom_file_off;
    uint32_t dest_vaddr;
    uint32_t dest_pa;
    uint32_t len_req;
    uint32_t len_moved;
    int      via_tlb;     /* 1 = destination resolved through the TLB path
                           * (canonical offset >= RDRAM size -> mem.c:60) */
} ijim_pi_witness_t;

#define IJIM_PI_WITNESS_CAP 4096

/* Attach the read-only ROM source and clear all device state + witness log.
 * The ROM handle MUST already have passed the L1 MD5 integrity gate. */
void ijim_pi_init(ijim_mem_t *mem, const ijim_rom_t *rom);

/* Pure completion-timing function: ticks only, no side effects. */
uint64_t ijim_pi_completion_tick(const ijim_pi_dma_req_t *req, uint64_t issue_tick);

/* Start a DMA. Stages the bytes immediately (cooperative-model rationale in
 * the header) and registers completion at ijim_pi_completion_tick(). * Returns 0 on success. Refusals:
 *   -1 bad args, -2 no ROM/mem attached, -3 destination translation failure
 *   (TLB miss / unmapped — the chokepoint refusing), -4 destination span
 *   beyond RDRAM, -5 source span beyond ROM, -6 ROM read error,
 *   -7 mem write error, -9 WRITE-direction (TODO(PI-cart-write-sink)).
 * On refusal NOTHING is staged and NO witness is recorded.
 * [rs126] Completion-slot pressure is NOT a refusal: slots reclaim on
 * completion, and an all-LIVE table keeps the historical staged-but-
 * unregistered posture while COUNTING the loss (see SLOT-RECLAIM LAW and
 * ijim_pi_outstanding_reg_drops). */
int ijim_pi_start_dma(const ijim_pi_dma_req_t *req, uint64_t issue_tick,
                      ijim_mq *done_mq);

/* [rs126] Count of completion registrations lost to an all-LIVE
 * outstanding table since init (0 at every measured budget to date). */
uint64_t ijim_pi_outstanding_reg_drops(void);

/* ---- CART READ-THROUGH seam (lane fullRomExecS1, mission item 4) ---------
 * Retail organic code (measured: guest_raw2_80040880 @0x400408C4 composes its
 * window base from ROM-header word file[0x308]=0x01074020 | offset | KSEG1)
 * issues direct LOADS through the cartridge address window: the cart answers a
 * bus address with the ROM byte at THIS module's sanctioned cart decode
 * pi_cart_file_off() (pi.h dev_addr law; DUALSPAN anchor PI_BSD 0x1004dc30 ->
 * file 0x4DC30; measured rom_file_off column of
 * scripts/arestrace_lane/tables_primary1800b/pi_dma_all.csv). This is device
 * read semantics, not coprocessor content: zero authored bytes. Opt-in
 * EXCLUSIVELY via ijim_pi_enable_readthrough() (the composition root); every
 * pre-existing binary keeps the exec-core loud MEM-TRANSLATE refusal
 * unchanged. STORES through this window stay refused (TODO(PI-cart-write-sink),
 * unchanged).
 */
void ijim_pi_enable_readthrough(void);
int  ijim_pi_readthrough_enabled(void);
/* Returns 0 + BE-lane-extracted value when the window claims addr32 and the
 * ROM answers it; nonzero = NOT ours (RAM/device-space/beyond-ROM). */
int  ijim_pi_rom_passthrough(uint32_t addr32, unsigned bits, uint32_t *out);

/* Complete all DMAs whose completion tick <= now_tick; posts
 * IJIM_OS_EVENT_PI to each registered queue. Returns the count completed.
 * Driven exclusively by the simulated tick clock. */
int ijim_pi_poll(uint64_t now_tick);

/* [pc12] Monotonic count of poll()-observed completions since init (ares
 * pi/dma.cpp dmaFinished() analogue). Cleared ONLY by ijim_pi_init(). The
 * composition root drives the MI PI line from this completion-time truth. */
uint64_t ijim_pi_completions(void);

/* [t2b743PIOOR] Census of the out-of-range-destination reference-law path
 * (see law block in pi.c): requests EXECUTED through pi_start_dma_oor() and
 * halfword/tail BYTES dropped per Ares' `address >= size -> return;` rule.
 * Cleared only by ijim_pi_init(). */
uint64_t ijim_pi_oor_executions(void);
uint64_t ijim_pi_oor_dropped_bytes(void);

/* [psph745N24] PI_DRAM_ADDRESS LATCH-WIDTH LAW (lane piSentinelProducerPSPH745,
 * 2026-12-02). Ares ioWrite() stores the guest word as `io.dramAddress =
 * n24(data) & ~1` (ares n64/pi/io.cpp:97): bits 24..31 of a DRAM-address
 * register WRITE NEVER SURVIVE THE LATCH. For every retail-authored latch
 * (< RDRAM size, even) this is the identity; only pathological latches move
 * (guest -1 -> 0x0FFFFFE, an IN-RAM destination). The substrate bridge MUST
 * apply the same width at the same seam, or a -1-class latch reaches the OOR
 * landing law as a u32 that wraps through PA 0 and tramples the exception-
 * vector page (f2295 INT-GAP UNMAPPED-VICTIM aftermath, PS_PH_ARMED receipts).
 * T2P741 rspexec n24/n12 register-width family precedent. Pure function. */
uint32_t ijim_pi_latch_dram_address(uint32_t raw);

/* [adp20] asyncDevicePumpS20: minimum complete_tick over currently-outstanding
 * transfers (ares pi/dma.cpp dmaDuration()+dmaFinished() modelled latency), or
 * 0 when none are in flight. Read-only; SIMULATED ticks only. */
uint64_t ijim_pi_next_completion_tick(void);

/* --- witness log accessors (read by gates/gates.c G-DMA-OVERLAY) --------- */
int  ijim_pi_witness_count(void);
const ijim_pi_witness_t *ijim_pi_witness_get(int i);
void ijim_pi_witness_reset(void);

/* Dev-only checkpoint serialization of in-flight PI DMA state. */
size_t ijim_pi_ckpt_size(void);
int    ijim_pi_ckpt_save(void *buf, size_t cap);
int    ijim_pi_ckpt_load(const void *buf, size_t len);

#endif /* IJIM_V2_PI_H */
uint64_t ijim_pi_passthrough_reads(void);   /* answered words/halves/bytes */
uint32_t ijim_pi_passthrough_last_addr(void);
