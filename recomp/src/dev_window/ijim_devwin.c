/* ijim_v2 — L2 DEVICE WINDOW (MMIO) register dispatch — implementation.
 *
 * Lane v2DevWindowW2. See ijim_devwin.h for the fence, window ownership and
 * the chokepoint rule. Every latch below carries a file:line citation into the
 * read-only reference implementation (~/git_repos/ares/ares/n64 tree); nothing
 * here was authored from plausibility. Where the cited reference EXECUTES
 * something this model may not (a DMA engine, the PIF boot ROM/HLE, the RSP
 * interpreter), the access REFUSES with a named code AFTER any pure register
 * latch it cites has been applied; the refusal witness records the exact
 * request — the model never pretends an unrun engine finished.
 */
#include "dev_window/ijim_devwin.h"
/* [rs14]->[interruptLevelBX] Cause.IP seam coupling, widened to the FULL ares
 * poll() law. Original [rs14] scope: every MI line LOWERING IS a device
 * interrupt ACK; on hardware the acked IP bit drops COMBINATIONALLY at the
 * same instant, and libultra's next_interrupt loop re-reads Cause between
 * handlers precisely to see that drop. [interruptLevelBX] adds the two named
 * missing poll sites: ares n64/mi/mi.cpp raise() (:21-32) and lower() (:34-44)
 * BOTH terminate in poll(), and writeWord MI_INTR_MASK (n64/mi/io.cpp:83) ends
 * in poll() too -- so Cause.IP always reflects LIVE level&mask state AT the
 * mutating access, never a stale view until some later scheduler boundary.
 * The observer body (main.c mi_poll_refold_ip) is a PURE recomputation from
 * live MI.line & MI.mask, hence idempotent: firing it at additional faithful
 * sites cannot fabricate an edge that the levels do not already hold. Lines
 * themselves remain held LEVEL state asserted by device completion and cleared
 * ONLY through the six cited guest-ack paths (SP_STATUS pair law io.cpp:125,
 * DP MODE bit11 io.cpp:56, VI V_CURRENT_LINE vi/io.cpp, PI_STATUS pi/io.cpp:133,
 * AI_STATUS ai/io.cpp, SI_STATUS si/io.cpp:110-115). Coupled via an optional
 * observer so standalone devwin suites keep their link surface. */
static void (*g_mi_poll_ip_cb)(unsigned src) = NULL;
void ijim_devwin_set_mi_poll_observer(void (*cb)(unsigned src)) { g_mi_poll_ip_cb = cb; }
/* [ig21] _DBG MI.MASK write-history observer (see header). Inert by default. */
static void (*g_mi_mask_obs_cb)(uint32_t, uint32_t, uint32_t) = NULL;
void ijim_devwin_set_mi_mask_observer(void (*cb)(uint32_t, uint32_t, uint32_t))
{ g_mi_mask_obs_cb = cb; }

#include <stddef.h>
#include <execinfo.h>   /* [cp26] corruption-tripwire backtrace */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Index decode laws (cited):
 *   SI : index = (addr & 0x1f) >> 2   (ares n64/si/io.cpp:12)     -> 8 words
 *   PI : index = (addr & 0x3f) >> 2   (ares n64/pi/io.cpp:2)      -> 16 words
 *   VI : index = (addr & 0x3f) >> 2   (ares n64/vi/io.cpp:2)      -> 14 regs
 *   SP : index = (addr & 0x1f) >> 2   (ares n64/rsp/io.cpp:11,86) -> 8 cases
 *   SP status port: (addr & 0x1f) >> 2 (ares rsp/io.cpp:172,188)  -> 2 cases
 *   PIF: a = addr & 0x7ff; a <= 0x7bf ROM else RAM word (a-0x7c0)/4
 *        (ares n64/pif/io.cpp:1-17; the RAM window origin is 0x7c0, so the
 *         command byte ram[0x3f] is the byte at 0x7ff — pif/hle.cpp:33-35)
 * Unhandled ioRead cases in ares return its default-initialised n32 = 0;
 * unhandled ioWrite cases are no-ops. We mirror that law per window.
 */

/* ============================ busy timing ================================= */
/* Busy bits expire on the SIMULATED TICK clock (clock.h) only. The tick-domain
 * constants stand in for cited ares cycle figures; the exact cycles->ticks
 * conversion needs a substrate cycles-per-tick constant: TODO(DEVWIN-RCP-
 * TIMING). No consumer may treat these as hardware cycle counts.
 * [aiCadenceH199] PARTIAL LANDING DECLARED: the AI drain cadence below no
 * longer rides the IDENTITY stand-in — its cycles->ticks factor is MEASURED
 * (DEVWIN_AI_CYCLES_PER_TICK, derivation table in docs/aiCadenceH_status.md).
 * SI/PIF constants above stay identity until THEIR OWN reference measurements
 * fund a move; this lane deliberately touched nothing else.
 */
#define DEVWIN_SI_BUS_WRITE_TICKS 20u /* ares si/io.cpp:64 queueInsert(SI_BUS_Write, 2150*3); ->writeFinished si/io.cpp:118-124 */
#define DEVWIN_PIF_HLE_TICKS      80u /* ares pif/hle.cpp:263 clocks=10240*8 per mainHLE step */

/* ============================ mutable state ============================== */
/* SI io struct mirrors ares n64/si/si.hpp:39-51 field-for-field; power-on
 * law io = {} at ares n64/si/si.cpp:22-24 (every field 0). */
typedef struct {
    uint32_t dram_address;   /* n24 write-masked & ~7 (si/io.cpp:76)           */
    uint32_t read_address;   /* & ~1 latch (si/io.cpp:79)                      */
    uint32_t write_address;  /* & ~1 latch (si/io.cpp:97)                      */
    uint32_t bus_latch;      /* last PIF-window write (si/io.cpp:63)           */
    uint32_t dma_busy, io_busy, read_pending, dma_error, interrupt; /* n1      */
    uint32_t pch_state;      /* n4 (si/io.cpp:61-62, 81-82, 99-100)            */
    uint32_t dma_state;      /* n4                                             */
    uint64_t bus_write_expires; /* tick when writeFinished() would have run    */
    int      bus_write_armed;
} si_state_t;

/* PI io struct mirrors ares pi/io.cpp cases 0..12; power-on io={},bsd1={},
 * bsd2={} (ares n64/pi/pi.cpp:24-30). */
typedef struct {
    uint32_t dram_address;   /* n24 & ~1 (pi/io.cpp:100-101)                   */
    uint32_t pbus_address;   /* & ~1 (pi/io.cpp:104-105)                       */
    uint32_t read_length;    /* n24 (pi/io.cpp:108)                            */
    uint32_t write_length;   /* n24 (pi/io.cpp:115)                            */
    uint32_t dma_busy, io_busy, error, interrupt; /* n1 (pi/io.cpp:38-41)      */
    uint32_t bsd1_lat, bsd1_pwd, bsd1_pgs, bsd1_rls;
    uint32_t bsd2_lat, bsd2_pwd, bsd2_pgs, bsd2_rls; /* pi/io.cpp:44-87,128-158 */
    uint32_t bus_latch;      /* ioRead idx13/14 (pi/io.cpp:79-87). ares never
                              * writes io.busLatch in this build -> stays 0.   */
    /* [pc12] DMA-arm bookkeeping (NOT registers; power-on memset covers them):
     * dma_armed + dma_expiry model the queueInsert(PI_DMA_Write, duration)
     * effect window cited from ares n64/pi/io.cpp:113-118. expiry==0 while
     * armed means the OWNING engine has not handed its completion tick back
     * yet (ijim_devwin_pi_dma_arm); retire then cannot fire by construction. */
    int      dma_armed;
    uint64_t dma_expiry;
} pi_state_t;

/* VI io: 14 latched words with per-index field masks harvested from the
 * ioRead bitfields (ares n64/vi/io.cpp:5-95). VI_V_CURRENT_LINE (idx4) is
 * {bit0 field, bits1-9 vcounter} + forceSynchronize (vi/io.cpp:33-38): the
 * vertical counter is VI device state we do not model -> its READ refuses
 * (TODO(VI-vertical-regs), src/l2_substrate/vi.h:37). Its WRITE lowers the MI
 * VI line (vi/io.cpp:135-138) and stores nothing. Power-on io={} at
 * vi/vi.cpp:228-234. */
typedef struct {
    uint32_t io[14];
} vi_state_t;

/* RI io struct mirrors ares n64/ri/ri.hpp:31-41 field-for-field; power-on law
 * io = {} + refreshWarned = 0 at ares n64/ri/ri.cpp:20-25 (bootStageSeedS8). */
typedef struct {
    uint32_t mode;           /* io.mode       (write idx0: ri/io.cpp:57-60)     */
    uint32_t config;         /* io.config     (write idx1: ri/io.cpp:62-65)     */
    uint32_t current_load;   /* io.currentLoad(write idx2: ri/io.cpp:67-71)     */
    uint32_t select;         /* io.select     (write idx3: ri/io.cpp:73-76)     */
    uint32_t refresh;        /* io.refresh    (write idx4: ri/io.cpp:78-81)     */
    uint32_t latency;        /* io.latency    (write idx5: ri/io.cpp:83-86)     */
    uint32_t error;          /* io.error      (write idx6 CLEARS: ri/io.cpp:88-91)*/
    uint32_t bank_status;    /* io.bankStatus (write idx7 := 0x00ff,:93-96)     */
    uint32_t current_loaded; /* io.currentLoaded n1 (ri/io.cpp:70)              */
} ri_state_t;

/* intrEnableS13 [ie13] AI io struct mirrors ares n64/ai/io.cpp field set
 * (io.dmaAddress[2]/dmaLength[2]/dmaEnable/dmaCount/dacRate/bitRate); power-on
 * law io={} CITED from ares n64/ai/ai.cpp:73 (AI::powerOn `io = {};`). The ROM's
 * OWN os_interrupt_handler_entry device-line walk (emitted @0x4003CA38-CA40:
 * lui $at,0xA450; sw $t1,0xC($at)) stores to AI_STATUS as its MI-AI-line ack,
 * so refusing this window halts the organic first-boot interrupt teardown. */
typedef struct {
    uint32_t dram_addr[2];   /* io.dmaAddress[2] (write idx0: ai/io.cpp:36-41)  */
    uint32_t length[2];      /* io.dmaLength[2]  (write idx1: ai/io.cpp:43-51)  */
    uint32_t count;          /* io.dmaCount                                    */
    uint32_t enable;         /* io.dmaEnable  (write idx2: ai/io.cpp:53-56)     */
    uint32_t dac_rate;       /* io.dacRate    (write idx4: ai/io.cpp:64-73)     */
    uint32_t bit_rate;       /* io.bitRate    (write idx5: ai/io.cpp:75-78)     */
    /* [aiDrainC195] DMA-drain promotion bookkeeping (NOT registers; power-on
     * memset covers them — same pattern as pi dma_armed/dma_expiry). These
     * model ONLY the time a slot's bytes spend draining (ares ai/ai.cpp:38-48
     * decrements dmaLength[0] by one Word per DAC sample); NO host code ever
     * reads/writes/synthesizes SAMPLE BYTES through these fields.            */
    uint64_t drain_ref_tick;   /* tick drained-up-to (SIMULATED clock only)    */
    uint32_t carry_ticks;      /* sub-sample-period ticks banked while active   */
    uint64_t promotions;       /* retires that shifted slot1->slot0 + raised    */
    uint64_t retires_last;     /* final-slot retires (count->0, raise NOTHING   */
                               /*  per ares ai.cpp:51 `if(--io.dmaCount)` guard)*/
    uint64_t first_complete_tick; /* 0 = none yet; else tick of FIRST retire    */
    /* [audioOutputSinkCureAOSC827] HOST-SINK SHADOW PAIR (host-side only,
     * power-on memset covers — same pattern as drain_ref_tick above). These
     * keep each slot's FULL enqueue-latched (address, length) because the
     * drain countdown legitimately destroys length[0]; the host PCM sink must
     * see the whole played payload at slot retirement. NO guest-visible path
     * ever reads them; they mirror register writes verbatim and are consumed
     * ONLY by the ai_sink_feed() observer hook. Byte access itself stays OUT
     * of this device model (zero-fabrication boundary intact): the observer
     * receives (paddr,len) and copies through its own RDRAM handle.          */
    uint32_t sink_addr[2];   /* AI_DRAM_ADDRESS latch, per-slot                */
    uint32_t sink_len[2];    /* AI_LENGTH latch (ORIGINAL, pre-countdown)      */
} ai_state_t;

/* RSP interface state per ares n64/rsp/io.cpp + rsp.cpp:121-135. */
typedef struct {
    /* dma.pending (io.cpp:90-119) vs dma.current (io.cpp:14-30): current is
     * only advanced by dmaTransferStart/dmaTransferEnd (RSP engine) which we
     * never run -> reads answer dma.current = {} (rsp.cpp:125 dma={}). */
    uint32_t pend_pbus, pend_dram, pend_length, pend_count, pend_skip;
    /* status struct (ares n64/rsp/rsp.hpp status fields) */
    uint32_t halted;          /* power-on 1 (rsp.cpp:132)                      */
    uint32_t broken;          /* power-on 0 (rsp.cpp:134)                      */
    uint32_t single_step, interrupt_on_break;
    uint32_t signal[8];       /* rsp.cpp:136 for(auto& signal:..) signal=0     */
    uint32_t semaphore;       /* rsp.cpp:130 status.semaphore = 0              */
    uint32_t pc;              /* rsp.cpp:137 ipu.pc = 0                        */
    /* SP_* misc latched words (SP_PBUS/DRAM pending regs are the stored ones) */
    uint8_t  dmem[0x1000];    /* power-on fill 0xFF (rsp.cpp:123 dmem.fill();
                               * memory/writable.hpp:28 fill default ~0ull)    */
    uint8_t  imem[0x1000];
} rsp_state_t;

/* PIF (ares n64/pif/pif.cpp:32-51): rom = NOT POSSESSED (loaded from
 * pif.ntsc.rom/pif.pal.rom pak files we do not have) — no field exists for it.
 * ram: 0x800-byte window origin 0x7C0 per pif/io.cpp addressing; power-on
 * ram.fill() (pif.cpp:40) = every byte 0xFF (writable.hpp:28). */
typedef struct {
    uint8_t ram[0x800];       /* addressed by (addr & 0x7ff) - 0x7c0 + 0x7c0…
                               * we store the full 0x800 span indexed by the
                               * masked address to keep pif.cpp addressing.   */
} pif_state_t;

typedef struct {
    /* ares n64/mi/mi.hpp struct IO: repeatLength(n7), repeatMode, ebusTestMode,
     * rdramRegisterSelect (io.cpp:5-10 read composition). */
    uint32_t repeat_length;        /* MI_MODE bits(0,6)          */
    uint32_t repeat_mode;          /* bit(7)                     */
    uint32_t ebus_test_mode;       /* bit(8)                     */
    uint32_t rdram_register_select;/* bit(9)                     */
    /* ares mi.hpp struct IRQs { Interrupt sp,si,ai,vi,pi,dp }: each holds
     * { b1 line = 1; b1 mask; }. Stored here as two 6-bit sets, bit order
     * SP=0 SI=1 AI=2 VI=3 PI=4 DP=5 exactly as io.cpp:22-27/31-36 compose them. */
    uint32_t line;
    uint32_t mask;
} mi_state_t;

static si_state_t  SI;
static pi_state_t  PI;
static vi_state_t  VI;
static mi_state_t  MI;
static ri_state_t  RI;
static ai_state_t  AI;
static rsp_state_t RS;
static void        mi_poweron(void);   /* definition in the MI section below   */
static pif_state_t PF;
static const ijim_clock_t *CLOCK;
/* Opt-in MI window engagement flag (fullRomExecS1): declared here so the
 * classifier predicates can consult it; law comment in the MI section below. */
static int g_mi_enabled;
/* Opt-in RI window engagement flag (bootStageSeedS8): same discipline; law
 * comment in the RI section below. */
static int g_ri_enabled;
static int g_ai_enabled;   /* [ie13] opt-in AI register model (see AI section)  */
/* [pc12] Opt-in PI DMA-engagement flag: DEFAULT-OFF keeps the pre-existing
 * DENY-UNMODELED-EFFECT arm refusals byte-for-byte for every suite and binary
 * that does not opt in. The FULL-ROM composition root calls
 * ijim_devwin_enable_pi_dma(). Law comment at pi_write case 3. */
static int g_pi_dma_enabled;

/* [dpcC dpcDoneC164] Opt-in RDP-window engagement. DEFAULT-OFF keeps both
 * RDP windows (WIN_RDP=DPC io.cpp:1-124 via bus.hpp:10, WIN_RDP_IO=DPS
 * io.cpp:126-193 via bus.hpp:11) at DENY-WINDOW-UNMODELED byte-for-byte for
 * every suite/binary that does not opt in. When opted in, WIN_RDP forwards to
 * the ONE authoritative DPC register file through the installed bridge (no
 * second state machine => no MMIO/COP0 alias divergence); WIN_RDP_IO answers
 * from the self-contained DPS latches below. Header law at ijim_devwin.h. */
static int g_dpc_enabled;
static int (*g_dpc_bridge_rd)(unsigned idx, uint32_t *out);
static int (*g_dpc_bridge_wr)(unsigned idx, uint32_t value);
/* DPS sub-window power-on {io.bist={}; io.test={}} (rdp.cpp:47-53). Field
 * widths cited verbatim from n64/rdp/rdp.hpp struct IO bits; decode per
 * io.cpp:126-193. bist.fail is a 8-bit field read at data.bit(3,10). */
typedef struct {
    uint32_t tbist;      /* word0: check(b0) go(b1) done(b2) fail(bits3-10)   */
    uint32_t test_mode;  /* word1: enable(b0)                                  */
    uint32_t buf_addr;   /* word2: address(bits0-5)                            */
    uint32_t buf_data[64];
} dps_state_t;
static dps_state_t DPS;

/* witness + boundary counters */
static ijim_devwin_access_t WIT[IJIM_DEVWIN_WITNESS_CAP];
/* contPreserveEretS26 [cp26] UNSIGNED-COUNTER HARDENING LAW (witness-guard
 * class fix): this counter was measured poisoned to 0x80000000 by an as-yet
 * unnamed host writer; the signed `int` shape made witness()'s bound check
 * (WIT_N < CAP) evaluate FALSE-for-negative==TRUE and the slot store landed
 * at &WIT - 2^44 -> SIGSEGV. Unsigned typing makes ANY corrupt bit pattern a
 * rejected index (or, worst case, an in-array slot), never an out-of-array
 * one, and the saturating increment below removes the wrap-back-under-cap
 * path entirely. Accessors keep exact values for every realistic run. */
static unsigned WIT_N;
/* [dp125D] VI-window post-saturation spool (law comment at the append site;
 * header documents the API). Device/register state is NEVER derived from it.
 * [rs126] GENERALIZED to the full functional-window set {VI, PI, SI}: the
 * WIT ring is a SHARED 1024-entry budget and the measured default boot
 * spends 4,000,010 of its 4,013,958 accesses in the MI window alone
 * (census RS126-WITSTARVE, this lane) — i.e. the ring is functionally DEAD
 * for every window past tick ~9849. bridges_poll's PI arm (bridge_pi_write
 * -> ijim_pi_start_dma + devwin busy-window arm) and SI arm
 * (ijim_si_pif_dma_start) are ACCEPTED-ONLY FUNCTIONAL consumers of that
 * same ring, exactly like the VI arm dp125D cured; at today's budgets PI
 * (7) and SI (3) traffic is early-boot and fully in-cap (starved_okw=0),
 * but the reference boot carries ~1976 PI DMAs (R1 §4.1 pi_dma_all.csv)
 * that a progressing run will deliver AFTER saturation — the identical
 * silent-starvation class, caught before it produces a false "PI/SI
 * stalled" verdict. Same mechanism as landed, no second invention:
 * exclusive append at the SAME bound test, wrap ring, monotone serial,
 * conservative LOUD overwrite counter, per-window cursor drained every
 * pump pass under the unchanged ACCEPTED-ONLY WITNESS LAW. */
typedef struct {
    ijim_devwin_access_t rec[IJIM_DEVWIN_VI_SPOOL_CAP];
    uint64_t total, dropped;
} devwin_spool_t;
static devwin_spool_t SPOOL_VI, SPOOL_PI, SPOOL_SI;
static devwin_spool_t *spool_for(ijim_devw_window_t w)
{
    switch (w) {
    case IJIM_DEVW_WIN_VI: return &SPOOL_VI;
    case IJIM_DEVW_WIN_PI: return &SPOOL_PI;
    case IJIM_DEVW_WIN_SI: return &SPOOL_SI;
    default:               return NULL;   /* non-functional windows: no
                                           * second home (census counts
                                           * their starvation LOUD)      */
    }
}
/* Legacy VI-named aliases kept for the [dp125D] consumer sites + law. */
#define VI_SPOOL         SPOOL_VI.rec
#define VI_SPOOL_TOTAL   SPOOL_VI.total
#define VI_SPOOL_DROPPED SPOOL_VI.dropped
/* [rs126] WIT-STARVE CENSUS (observability ONLY — records, never decides;
 * same law as the ic15 telemetry above). The WIT bound test silently drops
 * every record past boot-serial 1024; bridges_poll's PI/SI/RI arms consume
 * THAT ring as a functional feed, so the census that decides which arms this
 * class can starve must be measured, not assumed. C_WIN_ACC counts every
 * witnessed access per window (budget consumption, reads included);
 * C_WIT_STARVE_OKW counts exactly the records the bound test dropped whose
 * shape (is_write && rc==OK) is what the ACCEPTED-ONLY WITNESS LAW forwards
 * — the functional-loss class. Pure uint64 counters: default legs print
 * NOTHING from them (capseam-gated readout in the composition root). */
static uint64_t C_WIN_ACC[IJIM_DEVW_WIN_COUNT];
static uint64_t C_WIT_STARVE_OKW[IJIM_DEVW_WIN_COUNT];
static unsigned WIT_SEEN_LAST;   /* [cp26] tripwire: value witness() last left
                                  * behind; any other delta == external write */
static ijim_devwin_refusal_t LAST_REFUSAL;
static int LAST_REFUSAL_VALID;
static uint64_t C_RSP_EXEC, C_MISSING, C_PIF_LATCH, C_UNMODELED_EFFECT;
static uint32_t PIF_LAST_CTRL;

static inline uint64_t now_tick(void) { return CLOCK ? CLOCK->tick : 0u; }

/* ====================== cited power-on register table ===================== */
/* Every reset value is the ares power-on law cited in `cite`; the register
 * suite (tests/dev_window/test_devwin_registers.c) reads the LIVE model and
 * asserts each row, so this table is the anti-coincidence anchor, not the
 * source of truth. */
static const ijim_devwin_regrow_t REG_TABLE[] = {
    /* -- SI block (power-on io = {} : ares n64/si/si.cpp:22-24) ---------- */
    { "SI", "SI_DRAM_ADDRESS",          0x00, 0x00000000, 0x00FFFFF8,
      "ares si/si.cpp:23 io={}; write n24&~7 si/io.cpp:76" },
    { "SI", "SI_PIF_ADDRESS_READ64B",   0x04, 0x00000000, 0xFFFFFFFE,
      "ares si/si.cpp:23; write &~1 si/io.cpp:79 (arm refused, see si_write)" },
    { "SI", "SI_INT_ADDRESS_WRITE64B",  0x08, 0x00000000, 0x00000000,
      "ares si/io.cpp:84-85 no case (read 0 / write no-op)" },
    { "SI", "SI_RESERVED",              0x0C, 0x00000000, 0x00000000,
      "ares si/io.cpp:88-89 no case" },
    { "SI", "SI_PIF_ADDRESS_WRITE64B",  0x10, 0x00000000, 0xFFFFFFFE,
      "ares si/si.cpp:23; write &~1 si/io.cpp:97 (arm refused)" },
    { "SI", "SI_INT_ADDRESS_READ64B",   0x14, 0x00000000, 0x00000000,
      "ares si/io.cpp:105-106 no case" },
    { "SI", "SI_STATUS",                0x18, 0x00000000, 0x00000000,
      "ares si/si.cpp:23; ioRead recomputes {dmaBusy,ioBusy,readPending,"
      "dmaError,pchState,dmaState,interrupt} si/io.cpp:39-49 (read-only)" },
    { "SI", "SI_UNUSED_1C",             0x1C, 0x00000000, 0x00000000,
      "ares si/io.cpp index 7 has no case (n32 default 0)" },
    /* -- PI block (power-on io={},bsd1={},bsd2={} : ares n64/pi/pi.cpp:24-30) */
    { "PI", "PI_DRAM_ADDRESS",          0x00, 0x00000000, 0x00FFFFFE,
      "ares pi/pi.cpp:25; write n24&~1 pi/io.cpp:100-101" },
    { "PI", "PI_CART_ADDRESS",          0x04, 0x00000000, 0xFFFFFFFE,
      "ares pi/pi.cpp:25; write &~1 pi/io.cpp:104-105" },
    { "PI", "PI_READ_LENGTH",           0x08, 0x00000000, 0x00FFFFFF,
      "ares pi/pi.cpp:25; write n24 pi/io.cpp:108 (arm refused: RAM->bus sink"
      " unmodeled, zero measured events)" },
    { "PI", "PI_WRITE_LENGTH",          0x0C, 0x00000000, 0x00FFFFFF,
      "ares pi/pi.cpp:25; write n24 pi/io.cpp:115 ([pc12] arm ENGAGED iff"
      " ijim_devwin_enable_pi_dma(), data flow DEVICE->RDRAM per dma.cpp"
      " dmaWrite(); DEFAULT-OFF keeps arm refused)" },
    { "PI", "PI_STATUS",                0x10, 0x00000000, 0x00000003,
      "ares pi/pi.cpp:25; bits {dmaBusy,ioBusy,error,interrupt} pi/io.cpp:38-41;"
      " write bit0 clears dmaBusy+error, bit1 clears interrupt pi/io.cpp:120-127" },
    { "PI", "PI_BSD_DOM1_LAT",          0x14, 0x00000000, 0x000000FF,
      "ares pi/pi.cpp:26 bsd1={}; pi/io.cpp:44-45,128-129" },
    { "PI", "PI_BSD_DOM1_PWD",          0x18, 0x00000000, 0x000000FF,
      "ares pi/io.cpp:48-49,140-141" },
    { "PI", "PI_BSD_DOM1_PGS",          0x1C, 0x00000000, 0x0000000F,
      "ares pi/io.cpp:52-53,144-145" },
    { "PI", "PI_BSD_DOM1_RLS",          0x20, 0x00000000, 0x00000003,
      "ares pi/io.cpp:56-57,148-149" },
    { "PI", "PI_BSD_DOM2_LAT",          0x24, 0x00000000, 0x000000FF,
      "ares pi/pi.cpp:27 bsd2={}; pi/io.cpp:60-61,152-153" },
    { "PI", "PI_BSD_DOM2_PWD",          0x28, 0x00000000, 0x000000FF,
      "ares pi/io.cpp:64-65,156-157" },
    { "PI", "PI_BSD_DOM2_PGS",          0x2C, 0x00000000, 0x000000FF,
      "ares pi/io.cpp:68-69,160-161" },
    { "PI", "PI_BSD_DOM2_RLS",          0x30, 0x00000000, 0x000000FF,
      "ares pi/io.cpp:72-73,164-165" },
    { "PI", "PI_BUS_LATCH_13",          0x34, 0x00000000, 0x00000000,
      "ares pi/io.cpp:79-81 ioRead only (busLatch never written in ares)" },
    { "PI", "PI_BUS_LATCH_14",          0x38, 0x00000000, 0x00000000,
      "ares pi/io.cpp:83-85 ioRead only" },
    /* -- VI block (power-on io={} : ares n64/vi/vi.cpp:228-234) ---------- */
    { "VI", "VI_CONTROL",               0x00, 0x00000000, 0x0000FFFF,
      "ares vi/vi.cpp:231 io={}; fields vi/io.cpp:5-16,105-115" },
    { "VI", "VI_FRAME_BUFFER",          0x04, 0x00000000, 0x00FFFFFF,
      "ares vi/io.cpp:18-19,117-118 (VI_DRAM_ADDRESS 24-bit)" },
    { "VI", "VI_H_WIDTH",               0x08, 0x00000000, 0x00000FFF,
      "ares vi/io.cpp:22-23,121-122" },
    { "VI", "VI_V_INTR",                0x0C, 0x00000000, 0x000003FF,
      "ares vi/io.cpp:26-27,125-126" },
    { "VI", "VI_V_CURRENT_LINE",        0x10, 0x00000000, 0x00000000,
      "ares vi/io.cpp:33-37 read = {field,vcounter}+forceSync -> THIS MODEL"
      " REFUSES the read (vertical counter unmodeled, vi.h:37 TODO); write"
      " lowers MI.VI only (vi/io.cpp:135-138) and stores nothing" },
    { "VI", "VI_TIMING",                0x14, 0x00000000, 0x3FFFFFFF,
      "ares vi/io.cpp:40-45,140-146" },
    { "VI", "VI_V_SYNC",                0x18, 0x00000000, 0x000003FF,
      "ares vi/io.cpp:48-49,149-150" },
    { "VI", "VI_H_SYNC",                0x1C, 0x00000000, 0x001F0FFF,
      "ares vi/io.cpp:52-54,153-155" },
    { "VI", "VI_H_SYNC_LEAP",           0x20, 0x00000000, 0x0FFF0FFF,
      "ares vi/io.cpp:57-59,158-160" },
    { "VI", "VI_H_VIDEO",               0x24, 0x00000000, 0x03FF03FF,
      "ares vi/io.cpp:62-64,163-165" },
    { "VI", "VI_V_VIDEO",               0x28, 0x00000000, 0x03FF03FF,
      "ares vi/io.cpp:70-72,168-170" },
    { "VI", "VI_V_BURST",               0x2C, 0x00000000, 0x03FF03FF,
      "ares vi/io.cpp:75-77,173-175" },
    { "VI", "VI_X_SCALE",               0x30, 0x00000000, 0x0FFF0FFF,
      "ares vi/io.cpp:80-82,178-180" },
    { "VI", "VI_Y_SCALE",               0x34, 0x00000000, 0x0FFF0FFF,
      "ares vi/io.cpp:85-87,183-185" },
    /* -- RSP interface (power-on rsp.cpp:121-139) ------------------------- */
    { "SP", "SP_PBUS_ADDRESS",          0x00, 0x00000000, 0x00001FF8,
      "ares rsp/rsp.cpp:125 dma={}; write dma.pending bits3-11+region"
      " rsp/io.cpp:88-92; read = dma.current (stays 0: engine never runs)" },
    { "SP", "SP_DRAM_ADDRESS",          0x04, 0x00000000, 0x00FFFFF8,
      "ares rsp/io.cpp:94-96 pending; read dma.current rsp/io.cpp:19-21" },
    { "SP", "SP_READ_LENGTH",           0x08, 0x00000000, 0x00000000,
      "ares rsp/io.cpp:98-107 WRITE arms dmaTransferStart -> REFUSED"
      " (IJIM_DEVWIN_DENY_RSP_EXEC); read = dma.current rsp/io.cpp:24-29" },
    { "SP", "SP_WRITE_LENGTH",          0x0C, 0x00000000, 0x00000000,
      "ares rsp/io.cpp:109-118 same refusal law" },
    { "SP", "SP_STATUS",                0x10, 0x00000001, 0x00000000,
      "ares rsp/rsp.cpp:132 status.halted=1 -> read bit0=1 (io.cpp:33-48);"
      " write is a set/reset pair bitfield law io.cpp:120-155" },
    { "SP", "SP_DMA_FULL",              0x14, 0x00000000, 0x00000000,
      "ares rsp/io.cpp:51-53 dma.full.any ({} at power-on); write no-op"
      " (read-only, io.cpp:157-158)" },
    { "SP", "SP_DMA_BUSY",              0x18, 0x00000000, 0x00000000,
      "ares rsp/io.cpp:55-57 dma.busy.any; read-only (io.cpp:160-161)" },
    { "SP", "SP_SEMAPHORE",             0x1C, 0x00000000, 0x00000000,
      "ares rsp/rsp.cpp:130 semaphore=0; read-then-set-1 io.cpp:60-65;"
      " write=0 io.cpp:163-165 (the pair the guest SP queue uses)" },
    { "SP_STATUS", "SP_PC_REG",         0x00, 0x00000000, 0x00000FFC,
      "ares rsp/io.cpp:176-183 read only when halted (else random() ->"
      " REFUSED here); write ipu.pc=data&0xFFC io.cpp:192-195; rsp.cpp:137" },
    { "SP_STATUS", "SP_IBIST",          0x04, 0x00000000, 0x00000000,
      "ares rsp/io.cpp:185-186,197-198 empty cases (read 0 / write no-op)" },
    /* -- PIF RAM (ares pif/pif.cpp:40 ram.fill(); writable.hpp:28 fill=~0) */
    { "PIF_RAM", "PIF_INTERFACE_64B_0", 0x7C0, 0xFFFFFFFF, 0xFFFFFFFF,
      "ares pif/pif.cpp:40 + memory/writable.hpp:28 (bytes 0x7C0..0x7DF)" },
    { "PIF_RAM", "PIF_COMMAND_WORD",    0x7FC, 0xFFFFFFFF, 0xFFFFFFFF,
      "same fill law; command byte = byte at 0x7FF (pif/hle.cpp:33-35);"
      " bit0 set at power-on => every window write would dispatch the PIF"
      " HLE (pif/hle.cpp:63-70 + pif/io.cpp:20-24) -> REFUSED MISSING-INPUT" },
    { NULL, NULL, 0, 0, 0, NULL },
};

const ijim_devwin_regrow_t *ijim_devwin_reg_table(void) { return REG_TABLE; }

/* ============================ names ====================================== */
const char *ijim_devwin_rc_name(ijim_devwin_rc_t rc)
{
    switch (rc) {
    case IJIM_DEVWIN_OK:                    return "OK";
    case IJIM_DEVWIN_DENY_NOT_DEVICE:       return "DENY-NOT-DEVICE";
    case IJIM_DEVWIN_DENY_UNMAPPED:         return "DENY-UNMAPPED";
    case IJIM_DEVWIN_DENY_WINDOW_UNMODELED: return "DENY-WINDOW-UNMODELED";
    case IJIM_DEVWIN_DENY_OUT_OF_RANGE:     return "DENY-OUT-OF-RANGE";
    case IJIM_DEVWIN_DENY_ALIGN:            return "DENY-ALIGN";
    case IJIM_DEVWIN_DENY_WIDTH:            return "DENY-WIDTH";
    case IJIM_DEVWIN_DENY_READONLY:         return "DENY-READONLY";
    case IJIM_DEVWIN_DENY_MISSING_INPUT:    return "DENY-MISSING-INPUT";
    case IJIM_DEVWIN_DENY_RSP_EXEC:         return "DENY-RSP-EXEC-REQUIRED";
    case IJIM_DEVWIN_DENY_UNMODELED_STATE:  return "DENY-UNMODELED-STATE";
    case IJIM_DEVWIN_DENY_UNMODELED_EFFECT: return "DENY-UNMODELED-EFFECT";
    case IJIM_DEVWIN_DENY_UNKNOWN_REG:      return "DENY-UNKNOWN-REG";
    default:                                return "DENY-?";
    }
}

const char *ijim_devwin_window_name(ijim_devw_window_t w)
{
    switch (w) {
    case IJIM_DEVW_WIN_NONE:          return "NONE(RDRAM/below)";
    case IJIM_DEVW_WIN_RSP_MEM:       return "RSP-DMEM/IMEM";
    case IJIM_DEVW_WIN_RSP_IO:        return "RSP-IO";
    case IJIM_DEVW_WIN_RSP_STATUS:    return "RSP-STATUS";
    case IJIM_DEVW_WIN_UNMAPPED_40C:  return "UNMAPPED(0x040C)";
    case IJIM_DEVW_WIN_RDP:           return "RDP";
    case IJIM_DEVW_WIN_RDP_IO:        return "RDP-IO(DPC)";
    case IJIM_DEVW_WIN_MI:            return "MI";
    case IJIM_DEVW_WIN_VI:            return "VI";
    case IJIM_DEVW_WIN_AI:            return "AI";
    case IJIM_DEVW_WIN_PI:            return "PI";
    case IJIM_DEVW_WIN_RI:            return "RI";
    case IJIM_DEVW_WIN_SI:            return "SI";
    case IJIM_DEVW_WIN_UNMAPPED_490:  return "UNMAPPED(0x0490)";
    case IJIM_DEVW_WIN_CART:          return "PI-CART";
    case IJIM_DEVW_WIN_PIF_ROM:       return "PIF-ROM";
    case IJIM_DEVW_WIN_PIF_RAM:       return "PIF-RAM";
    default:                          return "?";
    }
}

/* ============================ lifecycle ================================== */
/* Opt-in VI vertical-counter state (fullRomExecS1): storage hoisted here so
 * install_poweron() can restart it; full law comment in the VI section below. */
#define DEVWIN_MMIO_TIME_CHARGE_TICKS 1u
static int      g_vi_ctr_enabled;
static int      g_vi_ctr_epoch_valid;
static uint64_t g_vi_ctr_next_line_tick;
static uint64_t g_vi_coinc_cache_tick;   /* [perfRealtime] cached next coincide */
static int      g_vi_coinc_cache_valid;
static uint64_t g_ai_next_sample_tick = UINT64_MAX; /* [perfRealtime] skip ai_lazy_retire until next sample */
static uint32_t g_vi_ctr_vcounter;
static uint32_t g_vi_ctr_field;
static uint64_t g_vi_ctr_reads;
/* [viPeriodAH227] Bresenham remainder of the line-period domain conversion,
 * the exact analogue of ares' VI::clockFraction (n64/vi/vi.cpp:9-14). Carries
 * the sub-tick residue of video-clock->CP0-tick scaling BETWEEN line steps so
 * the realized grid equals the rational law with NO accumulated rounding. */
static uint64_t g_vi_ctr_step_frac;
/* [tj16] coincidence-pump telemetry (raise EVENTS produced by scanline law,
 * distinct from heartbeat re-calls retired with sync_mi_lines' witness loop). */
static uint64_t g_vi_coincide_n;
static uint64_t g_vi_last_coincide_tick;

/* ---- [cs75] CAPTURE-SEAM: era-relative VI raise-ordinal trigger -----------
 * Lane capSeamS75 (owner-critical path): gives the substrate a stop/capture
 * point AT a VI raise ordinal so captures stop being step-targeted.
 * WHEN the scanline machine inside vi_ctr_step_ex() fires coincidence raise
 * #(g_vi_coincide_n) and that ordinal has REACHED the configured target, we
 * record, AT THE COINCIDENCE EVENT ITSELF, (a) the leg's T_ref anchor (the
 * tick of raise #1), (b) a snapshot of the VI.io[] register file, (c) the
 * fire ordinal and fire tick, and we raise an internal FLAG. The composition
 * root polls that flag at its pump tail (same posture as the fullRomExecS1
 * step-budget "STOP" clean-exit precedent) and stops the leg there; the
 * capture is then anchored to the coincidence event, not to a step count.
 * CONFIG: forensic sentinel env IJIM_DBG_CS75_SEAM=<decimal ordinal>=1>,
 * cached ONCE on first consultation (IJIM_DBG_PIW precedent). UNSET keeps the
 * probe fully inert (no stores, no prints, no state change — default legs are
 * byte-identical, proven by the capSeamS75 twin-boot NORMSHA tuple). An
 * UNPARSEABLE value is a NAMED config refusal: the seam stays UNARMED and the
 * composition root prints SEAM-CONFIG-REFUSED. NO fabricated VI state: we
 * READ VI.io[] and never write any register, line, or counter; the flag does
 * not itself stop anything — accepted rc discipline lives in the root. */
#define CAPSEAM_ENV "IJIM_DBG_CS75_SEAM"
static int      g_capseam_cfg_cached;   /* env consulted exactly once        */
static int      g_capseam_cfg_state;    /* 0 UNSET | 1 ARMED | -1 REFUSED    */
static char     g_capseam_cfg_raw[65];  /* bounded echo for the named refusal */
static uint64_t g_capseam_target;       /* armed target ordinal (>=1), else 0 */
static uint64_t g_capseam_tref_tick;    /* anchored tick of raise #1          */
static uint64_t g_capseam_fire_ordinal; /* ordinal that tripped the seam      */
static uint64_t g_capseam_fire_tick;    /* simulated tick AT that raise       */
static uint32_t g_capseam_latch_io[14]; /* VI.io[0..13] AT the raise          */
static int      g_capseam_fired;        /* pump-tail flag (root polls)        */
static void   (*g_capseam_observer)(uint64_t ordinal, uint64_t tick);

/* [captureHarnessAI228] dense per-field capture observer (see header law).
 * Fires on EVERY coincidence raise (not just a target ordinal); NULL-inert. */
static void (*g_vi_raise_observer)(uint64_t ordinal, uint64_t tick);

void ijim_devwin_set_vi_raise_observer(void (*cb)(uint64_t ordinal,
                                                 uint64_t tick))
{ g_vi_raise_observer = cb; }

/* [poisonCellAutopsyPOIC594] address-keyed guest-RAM readback-witness observer
 * (see header law). INDEPENDENT fourth slot on the SAME coincidence raise so a
 * cell-history sampler can coexist with an ARMED camera leg (fieldcap owns
 * g_vi_raise_observer; stealing its slot would blind the ordinal<->tick table).
 * Fires on EVERY raise with the same (ordinal, tick); NULL (default) => one
 * predictable branch-false test — default boots byte-identical. */
static void (*g_vi_readback_witness)(uint64_t ordinal, uint64_t tick);

void ijim_devwin_set_vi_readback_witness(void (*cb)(uint64_t ordinal,
                                                   uint64_t tick))
{ g_vi_readback_witness = cb; }

/* [fixALiteTS388 FIX-A-lite] scanout-refresh observer (see header law).
 * Fires at the vstart half-line (ares vi.cpp:88-98 refresh point) instead of
 * the coincidence raise, so a consumer can latch a SAME-FIELD copy of VI.io[]
 * alongside the raise-time copy. NULL-inert exactly like g_vi_raise_observer. */
static void (*g_vi_refresh_observer)(uint64_t ordinal, uint64_t tick);

void ijim_devwin_set_vi_refresh_observer(void (*cb)(uint64_t ordinal,
                                                   uint64_t tick))
{ g_vi_refresh_observer = cb; }

/* [captureHarnessAI228] accepted-write ever-mask for the VI window. Updated
 * ONLY on the vi_write() success path below (post-mask-commit), so a refused
 * store (DENY_UNKNOWN_REG etc.) can never forge a proof bit — the same
 * accepted-only asymmetry the backend's [cs37b][F1] witness law enforces. */
static unsigned g_vi_io_written_mask;

const uint32_t *ijim_devwin_vi_io_view(void) { return VI.io; }
unsigned ijim_devwin_vi_io_written_mask(void) { return g_vi_io_written_mask; }

void ijim_devwin_capseam_set_observer(void (*cb)(uint64_t ordinal,
                                                 uint64_t tick))
{ g_capseam_observer = cb; }

static void capseam_config_once(void)
{
    if (g_capseam_cfg_cached) return;
    g_capseam_cfg_cached = 1;
    const char *e = getenv(CAPSEAM_ENV);
    if (!e || !*e) return;                       /* UNSET: inert forever     */
    (void)snprintf(g_capseam_cfg_raw, sizeof g_capseam_cfg_raw, "%s", e);
    char *end = NULL;
    unsigned long long v = strtoull(e, &end, 10);
    if (end != e && end && *end == '\0' && v >= 1ull) {
        g_capseam_target = (uint64_t)v;
        g_capseam_cfg_state = 1;
    } else {
        g_capseam_cfg_state = -1;                /* named config refusal     */
    }
}
static uint64_t capseam_target(void) { capseam_config_once();
                                       return g_capseam_target; }

static void install_poweron(void)
{
    memset(&SI, 0, sizeof(SI));            /* ares si.cpp:23 io = {}          */
    memset(&PI, 0, sizeof(PI));            /* ares pi.cpp:25-27 io/bsd = {}   */
    memset(&VI, 0, sizeof(VI));            /* ares vi.cpp:231 io = {}         */
    memset(&RI, 0, sizeof(RI));            /* ares ri/ri.cpp:20-25 io={}      */
    memset(&AI, 0, sizeof(AI));            /* ares ai/ai.cpp:73 powerOn io={} ; *
                                            * [aiDrainC195] drain bookkeeping    *
                                            * (drain_ref/carry/completion tallies)*
                                            * zeroed by this same memset         */
    mi_poweron();                          /* ares mi.cpp:57-60 + mi.hpp Interrupt
                                            * defaults (all six LINES = 1)      */
    /* Opt-in vertical-counter machine restarts UNPROGRAMMED with io={} : the
     * port keeps refusing until guest timing writes land (see VI section). */
    g_vi_ctr_epoch_valid = 0;
    g_vi_coinc_cache_valid = 0;
    g_ai_next_sample_tick = UINT64_MAX;
    g_vi_ctr_vcounter = 0;
    g_vi_ctr_field = 0;
    g_vi_ctr_step_frac = 0;              /* [viPeriodAH227] fresh Bresenham */
    g_vi_coincide_n = 0;                 /* [tj16]                             */
    g_vi_last_coincide_tick = 0;
    /* [cs75] capture-seam FIRE-STATE restarts with the machine (the env
     * sentinel cache is process-static, matching the IJIM_DBG_PIW precedent;
     * a re-init may re-TRIP an armed target from raise #1 anew).            */
    g_capseam_tref_tick = 0;
    g_capseam_fire_ordinal = 0;
    g_capseam_fire_tick = 0;
    g_capseam_fired = 0;
    memset(g_capseam_latch_io, 0, sizeof g_capseam_latch_io);
    g_vi_io_written_mask = 0;            /* [captureHarnessAI228] power-on
                                        * reinstall clears the proof mask */
    memset(&RS, 0, sizeof(RS));
    RS.halted = 1;                         /* ares rsp.cpp:132 status.halted=1 */
    memset(RS.dmem, 0xFF, sizeof(RS.dmem));/* ares rsp.cpp:123 dmem.fill(),
                                              writable.hpp:28 fill=~0ull       */
    memset(RS.imem, 0xFF, sizeof(RS.imem));/* ares rsp.cpp:124 imem.fill()     */
    memset(PF.ram, 0xFF, sizeof(PF.ram));  /* ares pif.cpp:40 ram.fill()       */
    /* PIF ROM (masked a <= 0x7bf): NO FIELD EXISTS. ares loads it from
     * pif.ntsc.rom / pif.pal.rom (pif/pif.cpp:32-38); ijim_v2 does not
     * possess those bytes -> reads REFUSE DENY-MISSING-INPUT. We never
     * synthesize boot-firmware bytes (Rung-3 forbidden). */
}

/* Power-on-truth armed flag (DEV-HOOK-SEAM law, see ijim_devwin.h): device
 * answers may only flow from state that install_poweron() cited in. Static
 * zero storage before init is the FORBIDDEN "plausible zero" — the production
 * seam checks this predicate before dispatching. */
static int DEVWIN_ARMED;

void ijim_devwin_init(const ijim_clock_t *clock)
{
    CLOCK = clock;
    install_poweron();
    DEVWIN_ARMED = 1;
    WIT_N = 0; WIT_SEEN_LAST = 0;      /* [cp26] tripwire sync at reset */
    memset(&SPOOL_VI, 0, sizeof SPOOL_VI);  /* [dp125D]/[rs126] spool reset  */
    memset(&SPOOL_PI, 0, sizeof SPOOL_PI);
    memset(&SPOOL_SI, 0, sizeof SPOOL_SI);
    memset(C_WIN_ACC, 0, sizeof C_WIN_ACC);     /* [rs126] census reset     */
    memset(C_WIT_STARVE_OKW, 0, sizeof C_WIT_STARVE_OKW);
    LAST_REFUSAL_VALID = 0;
    C_RSP_EXEC = C_MISSING = C_PIF_LATCH = C_UNMODELED_EFFECT = 0;
    PIF_LAST_CTRL = 0;
}

void ijim_devwin_reset(void) { install_poweron(); }

int ijim_devwin_is_armed(void) { return DEVWIN_ARMED; }

/* SI writeFinished() (ares si/io.cpp:118-124) minus mi.raise(MI::IRQ::SI):
 * the interrupt FLAG (SI_STATUS bit 12, si/io.cpp:46) is SI-own state and is
 * set; the MI line itself is declared UNMODELED (see header). */
static void si_lazy_retire(void)
{
    if (SI.bus_write_armed && now_tick() >= SI.bus_write_expires) {
        SI.bus_write_armed = 0;
        SI.io_busy = 0;
        SI.dma_busy = 0;
        SI.pch_state = 0;
        SI.dma_state = 0;
        SI.interrupt = 1;
    }
}

void ijim_devwin_poll(uint64_t now_tick_arg)
{
    (void)now_tick_arg; /* this model reads the bound clock directly; the hook
                         * exists so a driver can force lazy retirement.      */
    si_lazy_retire();
}

/* ---- [dp125] PIF ROMDMA composition-root support (see si_write 1/4) ------ */

/* Byte view of the 0x800 PIF mirror (addressed by masked offset; RAM part is
 * 0x7BC..0x7FF). l2 si.c ROMDMA binds this and touches ONLY the RAM part.
 * devwin retains sole ownership; caller never frees, never sees the ROM part
 * (arm-time ownership law in pif_dma_range_owned). */
uint8_t *ijim_devwin_pif_ram_view(void) { return PF.ram; }

/* Read the three io-address latches (ares si/io.cpp:76,79,97) for the
 * composition root's bridges_poll arm bridge. Read-only. */
void ijim_devwin_si_latches(uint32_t *dram, uint32_t *rd, uint32_t *wr)
{
    si_lazy_retire();
    if (dram) *dram = SI.dram_address;
    if (rd)   *rd   = SI.read_address;
    if (wr)   *wr   = SI.write_address;
}

/* ares n64/si/dma.cpp dmaRead()/dmaWrite() epilogue field set MINUS
 * mi.raise (the MI line edge is the composition root's, per devwin's
 * declared MI law and the si_lazy_retire precedent above): called by
 * main.c/sync_mi_lines exactly once per l2 si.c PIF completion, keeping
 * SI_STATUS ioRead's {dmaBusy,pchState,dmaState,interrupt} recomputation
 * (:791-796) truthful while the DMA body runs one layer down. */
void ijim_devwin_si_note_pif_dma_complete(void)
{
    SI.dma_busy = 0;
    SI.pch_state = 0;
    SI.dma_state = 0;
    SI.interrupt = 1;                          /* si/io dma.cpp: io.interrupt=1 */
}

/* ---- [ic15] intrCadenceS15 line-lifecycle + access telemetry --------------
 * Pure read-only observability for the interrupt-cadence census: bounded rings
 * of the most recent MI raise()/lower() CALLS (with whether each one actually
 * changed MI.line) and of the most recent window accesses. NOTHING here feeds
 * device state or CP0: it records, it never decides. Storage sits above the
 * witness hook because both recorders write into these rings inline. */
#define IC15_EDGE_RING 64u
static ijim_devwin_mi_edge_t IC15_EDGES[IC15_EDGE_RING];
static uint64_t IC15_EDGE_N;
static uint64_t IC15_RAISE_CALLS[6], IC15_RAISE_EFF[6];
static uint64_t IC15_LOWER_CALLS[6], IC15_LOWER_EFF[6];

#define IC15_ACC_RING 64u
static ijim_devwin_acc_t IC15_ACC[IC15_ACC_RING];
static uint64_t IC15_ACC_N;

static void ic15_note_edge(unsigned src, int raising, int effective);

/* ============================ witness ==================================== */

uint64_t g_ijim_devwin_write_seq;

static void witness(uint32_t ga, uint32_t phys, uint32_t val, int wr,
                    ijim_devwin_rc_t rc, ijim_devw_window_t w, unsigned width)
{
    if (__builtin_expect(wr || WIT_N < IJIM_DEVWIN_WITNESS_CAP, 0))
        g_ijim_devwin_write_seq++;
    if (__builtin_expect(WIT_N != WIT_SEEN_LAST, 0)) {
        void *bt[16];
        int n = backtrace(bt, 16);
        fprintf(stderr, "[devwin] WIT-N-CORRUPTION-TRIPWIRE prev=%u now=%u "
                        "tick=%llu (counter written outside witness(); "
                        "frames below; failing loud)\n",
                WIT_SEEN_LAST, WIT_N, (unsigned long long)now_tick());
        fflush(stderr);
        backtrace_symbols_fd(bt, n, 2);
        abort();
    }
    const uint64_t t = now_tick();
    /* [rs126] census bookkeeping (observe-only, see declaration law above) */
    if (__builtin_expect((unsigned)w < IJIM_DEVW_WIN_COUNT, 1)) {
        C_WIN_ACC[w]++;
        if (__builtin_expect(wr && WIT_N >= IJIM_DEVWIN_WITNESS_CAP && rc == IJIM_DEVWIN_OK, 0))
            C_WIT_STARVE_OKW[w]++;
    }
    if (__builtin_expect(WIT_N < IJIM_DEVWIN_WITNESS_CAP, 0)) {
        WIT[WIT_N].tick = t;
        WIT[WIT_N].guest_addr = ga;
        WIT[WIT_N].phys = phys;
        WIT[WIT_N].value = val;
        WIT[WIT_N].is_write = wr;
        WIT[WIT_N].rc = (int)rc;
        WIT[WIT_N].window = (int)w;
    } else if (__builtin_expect(w == IJIM_DEVW_WIN_VI || w == IJIM_DEVW_WIN_PI ||
                                w == IJIM_DEVW_WIN_SI, 0)) {
        devwin_spool_t *sp = (w == IJIM_DEVW_WIN_VI) ? &SPOOL_VI :
                             (w == IJIM_DEVW_WIN_PI) ? &SPOOL_PI : &SPOOL_SI;
        unsigned slot = (unsigned)(sp->total & (IJIM_DEVWIN_VI_SPOOL_CAP - 1u));
        if (sp->total >= IJIM_DEVWIN_VI_SPOOL_CAP)
            sp->dropped++;
        sp->rec[slot].tick = t;
        sp->rec[slot].guest_addr = ga;
        sp->rec[slot].phys = phys;
        sp->rec[slot].value = val;
        sp->rec[slot].is_write = wr;
        sp->rec[slot].rc = (int)rc;
        sp->rec[slot].window = (int)w;
        sp->total++;
        if ((sp->total & 63u) == 0u) g_ijim_devwin_write_seq++;
    }
    if (__builtin_expect(WIT_N < 0x7FFFFFFFu, 1)) WIT_N++;
    WIT_SEEN_LAST = WIT_N;
    /* [ic15] rolling window of the last IC15_ACC_RING accesses */
    {
        ijim_devwin_acc_t *ac = &IC15_ACC[IC15_ACC_N & (IC15_ACC_RING - 1u)];
        ac->tick = t;
        ac->phys = phys;
        ac->value = val;
        ac->is_write = wr;
        ac->rc = (int)rc;
        ac->window = (int)w;
        IC15_ACC_N++;
    }
    if (__builtin_expect(rc != IJIM_DEVWIN_OK, 0)) {
        LAST_REFUSAL_VALID = 1;
        LAST_REFUSAL.guest_addr = ga;
        LAST_REFUSAL.phys = phys;
        LAST_REFUSAL.rc = (int)rc;
        LAST_REFUSAL.window = (int)w;
        LAST_REFUSAL.width = width;
        LAST_REFUSAL.is_write = wr;
        if (rc == IJIM_DEVWIN_DENY_RSP_EXEC) C_RSP_EXEC++;
        if (rc == IJIM_DEVWIN_DENY_MISSING_INPUT) C_MISSING++;
        if (rc == IJIM_DEVWIN_DENY_UNMODELED_EFFECT) C_UNMODELED_EFFECT++;
    }
}

/* ---- [ic15] intrCadenceS15 line-lifecycle + access telemetry --------------
 * Pure read-only observability for the interrupt-cadence census: bounded rings
 * of the most recent MI raise()/lower() CALLS (with whether each one actually
 * changed MI.line) and of the most recent window accesses. NOTHING here feeds
 * device state or CP0: it records, it never decides. */
#define IC15_EDGE_RING 64u
static ijim_devwin_mi_edge_t IC15_EDGES[IC15_EDGE_RING];
static uint64_t IC15_EDGE_N;
static uint64_t IC15_RAISE_CALLS[6], IC15_RAISE_EFF[6];
static uint64_t IC15_LOWER_CALLS[6], IC15_LOWER_EFF[6];

#define IC15_ACC_RING 64u
static ijim_devwin_acc_t IC15_ACC[IC15_ACC_RING];
static uint64_t IC15_ACC_N;

void ic15_note_edge(unsigned src, int raising, int effective)
{
    if (src > 5u) return;
    if (raising) { IC15_RAISE_CALLS[src]++; if (effective) IC15_RAISE_EFF[src]++; }
    else         { IC15_LOWER_CALLS[src]++; if (effective) IC15_LOWER_EFF[src]++; }
    IC15_EDGES[IC15_EDGE_N % IC15_EDGE_RING].tick = now_tick();
    IC15_EDGES[IC15_EDGE_N % IC15_EDGE_RING].src = src;
    IC15_EDGES[IC15_EDGE_N % IC15_EDGE_RING].raising = raising;
    IC15_EDGES[IC15_EDGE_N % IC15_EDGE_RING].effective = effective;
    IC15_EDGE_N++;
}

uint64_t ijim_devwin_mi_edge_total(void) { return IC15_EDGE_N; }

unsigned ijim_devwin_mi_edges_recent(ijim_devwin_mi_edge_t *out, unsigned want)
{
    if (!out || !want) return 0u;
    uint64_t avail = IC15_EDGE_N < IC15_EDGE_RING ? IC15_EDGE_N : IC15_EDGE_RING;
    if (want > avail) want = (unsigned)avail;
    for (unsigned i = 0; i < want; i++)          /* newest first            */
        out[i] = IC15_EDGES[(unsigned)((IC15_EDGE_N - 1u - i) % IC15_EDGE_RING)];
    return want;
}

void ijim_devwin_mi_line_counters(uint64_t raises[6], uint64_t raise_eff[6],
                                  uint64_t lowers[6], uint64_t lower_eff[6])
{
    for (unsigned i = 0; i < 6u; i++) {
        if (raises)     raises[i]     = IC15_RAISE_CALLS[i];
        if (raise_eff)  raise_eff[i]  = IC15_RAISE_EFF[i];
        if (lowers)     lowers[i]     = IC15_LOWER_CALLS[i];
        if (lower_eff)  lower_eff[i]  = IC15_LOWER_EFF[i];
    }
}

uint64_t ijim_devwin_access_total(void) { return WIT_N; }

unsigned ijim_devwin_accesses_recent(ijim_devwin_acc_t *out, unsigned want)
{
    if (!out || !want) return 0u;
    uint64_t avail = IC15_ACC_N < IC15_ACC_RING ? IC15_ACC_N : IC15_ACC_RING;
    if (want > avail) want = (unsigned)avail;
    for (unsigned i = 0; i < want; i++)          /* newest first            */
        out[i] = IC15_ACC[(unsigned)((IC15_ACC_N - 1u - i) % IC15_ACC_RING)];
    return want;
}

int ijim_devwin_access_count(void) { return WIT_N; }
const ijim_devwin_access_t *ijim_devwin_access_get(int i)
{
    if (i < 0 || (unsigned)i >= WIT_N || i >= IJIM_DEVWIN_WITNESS_CAP) return NULL;
    return &WIT[i];
}

/* [dp125D] spool consumers (see append-site law comment) */
uint64_t ijim_devwin_vi_spool_total(void)   { return VI_SPOOL_TOTAL; }
uint64_t ijim_devwin_vi_spool_dropped(void) { return VI_SPOOL_DROPPED; }
const ijim_devwin_access_t *ijim_devwin_vi_spool_at(uint64_t serial)
{
    if (serial >= VI_SPOOL_TOTAL) return NULL;                    /* future  */
    if (VI_SPOOL_TOTAL - serial > IJIM_DEVWIN_VI_SPOOL_CAP)
        return NULL;                     /* overwritten (DROPPED counted)    */
    return &VI_SPOOL[(unsigned)(serial % IJIM_DEVWIN_VI_SPOOL_CAP)];
}
/* [rs126] windowed spool API (same law for PI/SI as VI above; non-spool
 * windows read as empty). */
uint64_t ijim_devwin_spool_total(ijim_devw_window_t w)
{
    devwin_spool_t *sp = spool_for(w);
    return sp ? sp->total : 0u;
}
uint64_t ijim_devwin_spool_dropped(ijim_devw_window_t w)
{
    devwin_spool_t *sp = spool_for(w);
    return sp ? sp->dropped : 0u;
}
const ijim_devwin_access_t *ijim_devwin_spool_at(ijim_devw_window_t w,
                                                 uint64_t serial)
{
    devwin_spool_t *sp = spool_for(w);
    if (!sp) return NULL;
    if (serial >= sp->total) return NULL;                  /* future         */
    if (sp->total - serial > IJIM_DEVWIN_VI_SPOOL_CAP)
        return NULL;                                       /* overwritten    */
    return &sp->rec[(unsigned)(serial % IJIM_DEVWIN_VI_SPOOL_CAP)];
}
void ijim_devwin_witness_reset(void) { WIT_N = 0; WIT_SEEN_LAST = 0; LAST_REFUSAL_VALID = 0; }
/* [rs126] WIT-STARVE census readouts (see declaration law; NOT reset by
 * ijim_devwin_witness_reset — they are boot-telemetry like IC15 counters,
 * cleared only at ijim_devwin_init). */
uint64_t ijim_devwin_window_access_total(ijim_devw_window_t w)
{
    return (unsigned)w < IJIM_DEVW_WIN_COUNT ? C_WIN_ACC[w] : 0u;
}
uint64_t ijim_devwin_window_wit_starved_okwrites(ijim_devw_window_t w)
{
    return (unsigned)w < IJIM_DEVW_WIN_COUNT ? C_WIT_STARVE_OKW[w] : 0u;
}
const ijim_devwin_refusal_t *ijim_devwin_last_refusal(void)
{
    return LAST_REFUSAL_VALID ? &LAST_REFUSAL : NULL;
}
uint64_t ijim_devwin_rsp_exec_refusals(void) { return C_RSP_EXEC; }
uint64_t ijim_devwin_missing_input_refusals(void) { return C_MISSING; }
uint64_t ijim_devwin_pif_command_latches(void) { return C_PIF_LATCH; }
uint64_t ijim_devwin_pif_command_value(void) { return PIF_LAST_CTRL; }
uint64_t ijim_devwin_unmodeled_effect_refusals(void) { return C_UNMODELED_EFFECT; }

/* ============================ addressing ================================= */
uint32_t ijim_devwin_phys(uint32_t guest_addr)
{
    /* ONE normalizer (src/l2_substrate/mem.h ijim_ptr_normalize) + the 29-bit
     * physical mask; identical arithmetic to ijim_mem_translate, so any
     * address landing in a device window here is one the TLB view also maps. */
    return (uint32_t)ijim_ptr_normalize((uintptr_t)(int32_t)guest_addr) &
           0x1FFFFFFFu;
}

ijim_devw_window_t ijim_devwin_window_of(uint32_t guest_addr)
{
    uint32_t p = ijim_devwin_phys(guest_addr);
    /* range-for-range from ares n64/memory/bus.hpp:6-21 (read) / :44-59
     * (write). Fast dispatch by top 12 bits for RCP 0x040..0x048. */
    if (p <= 0x03FFFFFFu) return IJIM_DEVW_WIN_NONE;
    switch (p >> 20) {
    case 0x040u:
        if (p <= 0x0403FFFFu) return IJIM_DEVW_WIN_RSP_MEM;
        if (p <= 0x0407FFFFu) return IJIM_DEVW_WIN_RSP_IO;
        if (p <= 0x040BFFFFu) return IJIM_DEVW_WIN_RSP_STATUS;
        return IJIM_DEVW_WIN_UNMAPPED_40C;
    case 0x041u: return IJIM_DEVW_WIN_RDP;
    case 0x042u: return IJIM_DEVW_WIN_RDP_IO;
    case 0x043u: return IJIM_DEVW_WIN_MI;
    case 0x044u: return IJIM_DEVW_WIN_VI;
    case 0x045u: return IJIM_DEVW_WIN_AI;
    case 0x046u: return IJIM_DEVW_WIN_PI;
    case 0x047u: return IJIM_DEVW_WIN_RI;
    case 0x048u: return IJIM_DEVW_WIN_SI;
    default: break;
    }
    if (p <= 0x04FFFFFFu) return IJIM_DEVW_WIN_UNMAPPED_490;
    if (p <= 0x1FBFFFFFu) return IJIM_DEVW_WIN_CART;
    if (p <= 0x1FC007BFu) return IJIM_DEVW_WIN_PIF_ROM;
    if (p <= 0x1FC007FFu) return IJIM_DEVW_WIN_PIF_RAM;
    if (p <= 0x1FCFFFFFu) return IJIM_DEVW_WIN_PIF_ROM;
    return IJIM_DEVW_WIN_CART;
}

int ijim_devwin_is_modelled(uint32_t guest_addr)
{
    switch (ijim_devwin_window_of(guest_addr)) {
    case IJIM_DEVW_WIN_SI:
    case IJIM_DEVW_WIN_PI:
    case IJIM_DEVW_WIN_VI:
    case IJIM_DEVW_WIN_RSP_MEM:
    case IJIM_DEVW_WIN_RSP_IO:
    case IJIM_DEVW_WIN_RSP_STATUS:
    case IJIM_DEVW_WIN_PIF_RAM:
    case IJIM_DEVW_WIN_PIF_ROM:     /* modelled AS a MISSING-INPUT refusal */
        return 1;
    case IJIM_DEVW_WIN_MI:          /* modelled ONLY once opted in (MI section)*/
        return g_mi_enabled;
    case IJIM_DEVW_WIN_RI:          /* modelled ONLY once opted in (RI section)*/
        return g_ri_enabled;
    case IJIM_DEVW_WIN_AI:          /* [ie13] modelled ONLY once opted in     */
        return g_ai_enabled;
    case IJIM_DEVW_WIN_RDP:         /* [dpcC] DPC io window — opted-in bridge */
    case IJIM_DEVW_WIN_RDP_IO:      /* [dpcC] DPS latch window                */
        return g_dpc_enabled;
    default:
        return 0;
    }
}

/* ============================ helpers ==================================== */
static uint32_t load32(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) | ((uint32_t)p[2] << 16) |
           ((uint32_t)p[3] << 24);
}
static void store32(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)v; p[1] = (uint8_t)(v >> 8);
    p[2] = (uint8_t)(v >> 16); p[3] = (uint8_t)(v >> 24);
}

/* ---- [winRspLatchUP487] _DBG DEFAULT-OFF DMA-address LATCH-STORE census ---
 * EYES ONLY — this lane ships NO cure and adds NO guard. One stderr row per
 * ACCEPTED latch-store into any page-zero-capable DMA address register of a
 * modeled device window:
 *    fam=SP_DRAM  rsp_io_write case 1   (mask & 0x00FFFFF8, io.cpp:94-96)
 *    fam=PI_RAM   pi_write idx 0        (mask & 0x00FFFFFE, pi/io.cpp:100)
 *    fam=SI_BUF   si_write idx 0        (mask & 0x00FFFFF8, si/io.cpp:76)
 *    fam=AI_DRAM  ai_write idx 0        (mask & 0x00FFFFF8, ai/io.cpp:36-41)
 * Each row carries BOTH the RAW guest value and the MASKED value actually
 * latched, so the two poison classes are separable: PAGE-ZERO (raw or masked
 * < 0x100 — the SB-banked wipe-class base that stamps exception vectors at
 * PA[0..len]) and the negative/-1 FINGERPRINT family (raw >= 0xFFFFFFF0, plus
 * the post-mask maxima 0x00FFFFF8 / 0x00FFFFFE / 0x00FFFFFF that RN banked as
 * phys=0xFFFFF8). Unflagged events still COUNT: every family prints its first
 * event and then every 512th denominator, and flagged rows carry cumulative
 * counters, so "no door fired" can never be confused with "instrument asleep".
 * Sentinel IJIM_DBG_UP487 memoized presence-only (kbGetenvMemo329 doctrine);
 * unset => zero calls, zero bytes, byte-identical default world (leg proves it
 * by stdout-byte-equality against the banked curtip stream). STDERR only —
 * stdout belongs to ijim_v2_exec's XNORM recipe alone. The RSP-origin cspace
 * twin (mtc0-routed SP DRAM ADDR writes, which NEVER reach devwin) lives in
 * src/rsp_exec/ijim_rspexec_core.c under the same sentinel and predicate. */
static int g_up487_on = -1;
static uint64_t g_up487_tot[4];    /* 0=SP_DRAM 1=PI_RAM 2=SI_BUF 3=AI_DRAM */
static uint64_t g_up487_flagged;

static void up487_latch(unsigned fam, uint32_t raw, uint32_t masked)
{
    if (g_up487_on < 0) g_up487_on = getenv("IJIM_DBG_UP487") ? 1 : 0;
    if (!g_up487_on) return;
    const uint64_t tot = ++g_up487_tot[fam & 3u];
    const char *cls = "-";
    if (raw < 0x100u || masked < 0x100u)                 cls = "PAGE-ZERO";
    else if (raw >= 0xFFFFFFF0u)                         cls = "NEG-FINGERPRINT";
    else if (masked == 0x00FFFFF8u || masked == 0x00FFFFFEu ||
             masked == 0x00FFFFFFu)                      cls = "POSTMASK-MAX";
    const int flagged = (cls[0] != '-');
    if (flagged) g_up487_flagged++;
    if (!flagged && tot != 1ull && (tot % 512ull) != 0ull) return;
    static const char *const nm[4] = { "SP_DRAM", "PI_RAM", "SI_BUF",
                                       "AI_DRAM" };
    fprintf(stderr, "[upUP487] LATCH fam=%s raw=0x%08X masked=0x%08X cls=%s"
            " fam_total=%llu flagged=%llu tick=%llu\n",
            nm[fam & 3u], (unsigned)raw, (unsigned)masked, cls,
            (unsigned long long)tot,
            (unsigned long long)g_up487_flagged,
            (unsigned long long)now_tick());
}

/* ============================== SI ========================================
 * Window 0x0480_0000 (register block) + the 0x1FC0_0000 PIF mirror, both
 * owned by the ares SI device (bus.hpp:17,19). Decode index=(addr&0x1f)>>2.
 */
static ijim_devwin_rc_t si_read(uint32_t off, uint32_t *out)
{
    si_lazy_retire();
    unsigned idx = (off & 0x1fu) >> 2; /* ares si/io.cpp:12 */
    switch (idx) {
    case 0: *out = SI.dram_address; break;                    /* si/io.cpp:14-16 */
    case 1: *out = SI.read_address; break;                    /* si/io.cpp:18-20 */
    case 2: *out = 0; break; /* SI_INT_ADDRESS_WRITE64B: no case -> n32{} = 0
                                 (ares si/io.cpp:22-24)                           */
    case 3: *out = 0; break; /* SI_RESERVED (ares si/io.cpp:26-28)               */
    case 4: *out = SI.write_address; break;                   /* si/io.cpp:30-32 */
    case 5: *out = 0; break; /* SI_INT_ADDRESS_READ64B (ares si/io.cpp:34-36)    */
    case 6:                                                        /* SI_STATUS
        * ares si/io.cpp:38-49: bit0 dmaBusy, bit1 ioBusy, bit2 readPending,
        * bit3 dmaError, bits4-7 pchState, bits8-11 dmaState, bit12 interrupt.
        * Reset = 0 -> the SI busy-spin at the frontier
        * (si_transfer_busy_test @0x40041274, `& 3`) sees NOT BUSY, matching
        * what the measured boot (tlb_writes fixture <=f1800) walked through. */
        *out = (SI.dma_busy & 1u) | ((SI.io_busy & 1u) << 1) |
               ((SI.read_pending & 1u) << 2) | ((SI.dma_error & 1u) << 3) |
               ((SI.pch_state & 0xFu) << 4) | ((SI.dma_state & 0xFu) << 8) |
               ((SI.interrupt & 1u) << 12);
        break;
    default: *out = 0; break; /* index 7: no case in ares (n32 default 0)        */
    }
    return IJIM_DEVWIN_OK;
}

/* [dp125] A 64B PIF ROMDMA span is MODELABLE only when fully inside the PIF
 * RAM command block (masked 0x7BC..0x7FF). Anything reaching <=0x7BF touches
 * the UNPOSSSESSED boot ROM (ares loads a real 2MB image there; we hold none:
 * the pif_window handlers refuse masked a<=0x7BF with DENY-MISSING-INPUT,
 * :863/:898 precedent). Checked at ARM time so no latch is disturbed on a
 * refused arm. Masked-span law per ares pif/io.cpp readInt/writeInt (a&0x7ff). */
static int pif_dma_range_owned(uint32_t dev_addr)
{
    uint32_t a = dev_addr & 0x7FFu;
    return a >= 0x7BCu && (a + 64u) <= 0x800u;
}

static ijim_devwin_rc_t si_write(uint32_t off, uint32_t v)
{    si_lazy_retire();
    unsigned idx = (off & 0x1fu) >> 2;
    switch (idx) {
    case 0:                                                  /* SI_DRAM_ADDRESS
        * ares si/io.cpp:76: io.dramAddress = data.bit(0,23) & ~7. Pure latch. */
        SI.dram_address = v & 0x00FFFFF8u;
        up487_latch(2u, v, SI.dram_address);   /* [winRspLatchUP487] _DBG only */
        return IJIM_DEVWIN_OK;
    case 1: {                                                /* PIF READ64B arm
        * ares si/io.cpp:79-83: latch readAddress&~1, THEN dmaBusy=1,
        * dmaState=1, pchState=4 and queueInsert(SI_DMA_Read): the DMA body
        * (si/dma.cpp:1-8 -> pif.dmaRead: 64B PIF->RDRAM + mi.raise) is modeled
        * [dp125] in l2 si.c (ijim_si_pif_dma_start, armed by the composition
        * root's bridges_poll ACCEPTED-only bridge; completion + MI_SI edge at
        * sync_mi_lines). devwin keeps ONLY the cited pure latches. The former
        * DENY_UNMODELED_EFFECT refusal is REMOVED per the arm's own comment:
        * the effect now has a body. A span touching the UNPOSSSESSED PIF boot
        * ROM (masked <=0x7BF) refuses at ARM time with DENY-MISSING-INPUT,
        * before any state changes — honest absence, never a half-move. */
        SI.read_address = v & 0xFFFFFFFEu;
        if (!pif_dma_range_owned(SI.read_address))
            return IJIM_DEVWIN_DENY_MISSING_INPUT;   /* PIF-ROM-UNPOSSSESSED  */
        SI.dma_busy = 1; SI.dma_state = 1; SI.pch_state = 4;  /* io.cpp:80-83 */
        return IJIM_DEVWIN_OK;
    }
    case 2: case 3: return IJIM_DEVWIN_OK; /* no case in ares -> no-op         */
    case 4:                                                  /* PIF WRITE64B arm
        * ares si/io.cpp:97-101: latch writeAddress&~1 then arm
        * (dmaBusy=1, dmaState=4, pchState=1, queueInsert(SI_DMA_Write,4065*3));
        * body si/dma.cpp:10-16 moves DRAM->PIF [dp125: modeled in si.c;
        * its mainHLE() tail stays DECLARED-UNMODELED — boot ROM unpossessed,
        * see si.c si_pif_dma_finish comment]. Same arm-time refusal law as 1. */
        SI.write_address = v & 0xFFFFFFFEu;
        if (!pif_dma_range_owned(SI.write_address))
            return IJIM_DEVWIN_DENY_MISSING_INPUT;   /* PIF-ROM-UNPOSSSESSED  */
        SI.dma_busy = 1; SI.dma_state = 4; SI.pch_state = 1;  /* io.cpp:98-101*/
        return IJIM_DEVWIN_OK;
    case 5: return IJIM_DEVWIN_OK;                            /* no case        */
    case 6: {                                                /* SI_STATUS write
        * ares si/io.cpp:110-115: io.interrupt = 0; mi.lower(MI::IRQ::SI).
        * The flag is SI-own state (latch); MI line lowering went LIVE with
        * miIntDeliverS1 (self-gated on g_mi_enabled); clearing is not an effect
        * that a spin can be fooled by (busy bits are outputs, never stored). */
        SI.interrupt = 0;
        ijim_devwin_mi_lower(IJIM_DEVWIN_MI_SI);
        return IJIM_DEVWIN_OK;
    }
    default: return IJIM_DEVWIN_OK;                           /* no case        */
    }
}

/* PIF mirror window (masked a = phys & 0x7ff): ares SI::readWord/:writeWord
 * tail (si/io.cpp:1-8, 52-68) then n64/pif/io.cpp. */
static ijim_devwin_rc_t pif_window_read(uint32_t phys, uint32_t *out)
{
    uint32_t a = phys & 0x7FFu;                     /* ares pif/io.cpp:1,10    */
    if (SI.io_busy) {
        /* ares si/io.cpp:3-8: a window READ while ioBusy FORCE-FINISHES the
         * bus write (writeForceFinish, si/io.cpp:126-129) and returns the bus
         * latch — faithful, and the reason the busy spin can never deadlock a
         * reader. */
        SI.io_busy = 0;
        SI.bus_write_armed = 0;
        *out = SI.bus_latch;
        return IJIM_DEVWIN_OK;
    }
    if (a <= 0x7BFu)
        /* PIF boot ROM (bootboot): ares reads it from pak files pif.ntsc.rom /
         * pif.pal.rom (n64/pif/pif.cpp:32-38). ijim_v2 does NOT possess this
         * dump -> REFUSE. We never synthesize boot-firmware bytes. */
        return IJIM_DEVWIN_DENY_MISSING_INPUT;
    if (a > 0x7FFu) return IJIM_DEVWIN_DENY_OUT_OF_RANGE; /* masked math guard */
    /* intA(Read, Size4) is a NO-OP for Size4 (ares pif/hle.cpp:52-62 only acts
     * on Size64) -> pure RAM word read, power-on 0xFFFFFFFF (pif.cpp:40). */
    *out = load32(&PF.ram[a]);
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t pif_window_write(uint32_t phys, uint32_t v)
{
    if (SI.io_busy) return IJIM_DEVWIN_OK; /* ares si/io.cpp:54 `if(io.ioBusy)
                                            * return;` — window writes are
                                            * DROPPED while the bus is busy;
                                            * faithful, not a fabrication.    */
    uint32_t a = phys & 0x7FFu;
    /* ares si/io.cpp:56-64 latches BEFORE the PIF call: ioBusy=1, dmaBusy=1,
     * pchState=0xb, dmaState=0x9, busLatch=data, queueInsert(SI_BUS_Write,
     * 2150*3) -> writeFinished() at si/io.cpp:118-124. All pure device latches. */
    SI.io_busy = 1;
    SI.dma_busy = 1;
    SI.pch_state = 0xB;
    SI.dma_state = 0x9;
    SI.bus_latch = v;
    SI.bus_write_armed = 1;
    SI.bus_write_expires = now_tick() + DEVWIN_SI_BUS_WRITE_TICKS;

    if (a <= 0x7BFu)
        /* ares pif/io.cpp:26-29 writeWord -> writeInt(rom.write!) + intA +
         * mainHLE. The ROM array is firmware space we do not possess: we do
         * NOT store, and we REFUSE the access with the named missing input.
         * (The bus latches above are the SI-side truth ares applied first.) */
        return IJIM_DEVWIN_DENY_MISSING_INPUT;
    store32(&PF.ram[a], v);                    /* ares pif/io.cpp:26 writeInt  */
    /* [tj16] RAM-HALF WRITE LAW (the blanket refusal below over-denied the
     * a > 0x7BF class since lane v2DevWindowW2; transform #5 made the guest's
     * own word-stores explicit, so the over-refusal became a boot wall at the
     * __osEPromWriteData-class `sw $t6,0x0($t8)` -> PIF_RAM[0x7FC]).
     * Cited decomposition of ares pif/io.cpp:24-29 writeWord for a > 0x7bf:
     *   (1) writeInt = ram.write<Word>(address,data)           io.cpp:12-17
     *       -> DONE above (store32), power-on fill per pif.cpp:40.
     *   (2) intA(Write,Size4)                                   hle.cpp:52-62
     *       Gate byte: ares ram ALLOCATES 0x040 (pif.cpp:12) and Writable
     *       masks index&0x3f, so ram.read<Byte>(0x3f) IS the LSB byte of the
     *       most recent Word written at masked 0x7fc. Our PF.ram indexes by
     *       FULL masked address (struct comment :150) and store32() here is
     *       host-LE byte order, so our mirror of ares byte(0x3f) is
     *       PF.ram[0x7FF] == (v & 0xFF) read AFTER our store32 — exactly the
     *       value ares held when intA ran (io.cpp orders writeInt THEN intA).
     *       if(cmd & 0x01){ ramWriteCommand(cmd & ~0x01); } applied below.
     *       joyInit(); joyParse() mutate ONLY intram.joyStatus/joyAddress,
     *       whose sole consumer is joyRun() reached exclusively via
     *       intA(Read,Size64)/si/dma.cpp DMA arms - every one of which THIS
     *       model refuses by name (SI-DMA-ENGINE-UNMODELED, si_io case1/
     *       case4): unobservable through any modeled interface, therefore
     *       DECLARED-INERT here rather than half-modeled (silently divergent
     *       state was the rejected alternative).
     *   (3) mainHLE()                                           hle.cpp:262+
     *       step(clocks); if(intram.bootTimeout>0) bootTimeout-=clocks; then
     *       the state==Init CIC-handshake / Run interpreter. bootTimeout is
     *       written ONLY by the bootboot firmware flow (state machine driven
     *       by PIF::main Thread + cic.readNibble, pif.cpp:27-30, hle.cpp:
     *       271-285) - no PIF Thread exists in this model, so intram.
     *       bootTimeout is power-on 0 FOREVER and the arithmetic branch never
     *       fires; the Init/Run bodies need the ROM image we do not possess.
     *       DECLARED-INERT; NEVER dispatch a synthetic command.
     * The guest-visible surface of this class (ram word + command byte) is
     * now faithful; the two declared-inert effects cannot reach any modeled
     * observation channel without the refused SI-DMA engine or the PIF pak. */
    {
        uint8_t cmd = PF.ram[0x7FF];                      /* ares byte(0x3f)  */
        if (cmd & 0x1u) {                                 /* hle.cpp:57       */
            PF.ram[0x7FF] = (uint8_t)(cmd & 0xFEu);       /* ramWriteCommand  */
            C_PIF_LATCH++;          /* counted with the latch family [tj16]   */
        }
    }
    if (a == 0x7FCu) { C_PIF_LATCH++; PIF_LAST_CTRL = v; }
    return IJIM_DEVWIN_OK;
    /* Legacy blanket-refusal text kept for provenance archaeology only:
     * At our power-on state ram[0x7FF]=0xFF so bit0 IS set, and mainHLE would
     * run bootboot from a ROM image we do not possess. The pure latches above
     * are applied; the EFFECT refuses. NEVER dispatch a synthetic command. */
}

/* ============================== PI ========================================
 * Window 0x0460_0000, decode index=(addr&0x3f)>>2 (ares pi/io.cpp:2).
 * Power-on io={}, bsd1={}, bsd2={} (pi/pi.cpp:24-30) -> PI_STATUS reads 0 and
 * the frontier PI busy-spin (guest_raw2_80040880 @0x40040884, `& 3`) sees
 * NOT BUSY exactly as the measured boot passed it.
 */
/* [pc12] _DBG forensic arm (sentinel class per IJIM_DBG_SR/IJIM_DBG_DEVWIT
 * precedent): every decoded PI-window access with its index, raw/computed
 * value and live io fields. Default-off: zero effect on any suite or boot log.
 * Observation ONLY. */
static int piw_dbg = -1;
static int piw_dbg_on(void)
{
    if (piw_dbg < 0) piw_dbg = getenv("IJIM_DBG_PIW") ? 1 : 0;
    return piw_dbg;
}
static const char *pi_reg_name(unsigned idx)
{
    static const char *n[16] = { "DRAM", "CART", "RD_LEN", "WR_LEN", "STATUS",
        "D1LAT", "D1PWD", "D1PGS", "D1RLS", "D2LAT", "D2PWD", "D2PGS", "D2RLS",
        "LATCH13", "LATCH14", "IDX15" };
    return n[idx & 15u];
}
#define PIW_DBG(dir, idxx, v_) \
    do { if (piw_dbg_on()) \
        fprintf(stderr, "[piw] %s %-7s val=0x%08X busy=%d err=%d intr=%d " \
                "armed=%d tick=%llu\n", dir, pi_reg_name(idxx), (unsigned)(v_),\
                (int)PI.dma_busy, (int)PI.error, (int)PI.interrupt, \
                (int)PI.dma_armed, (unsigned long long)now_tick()); } while (0)

/* [pc12] PI DMA busy-retirement law (see case-3 engagement note in pi_write).
 * Mirrors the si_lazy_retire precedent: every PI-window access first lets a
 * pending transfer retire against the bound SIMULATED clock. Cited body:
 * ares n64/pi/dma.cpp dmaFinished(): io.dmaBusy = 0; io.interrupt = 1;
 * mi.raise(MI::IRQ::PI). The MI LINE itself is raised by the composition root
 * (sync_mi_lines -> ijim_devwin_mi_raise, viWakeChain/miIntDeliverS1 pattern);
 * this module only owns its own io fields (chokepoint rule intact). */
static void pi_lazy_retire(void)
{
    if (PI.dma_armed && PI.dma_expiry && now_tick() >= PI.dma_expiry) {
        PI.dma_armed = 0;
        PI.dma_busy = 0;
        PI.interrupt = 1;
    }
}

static ijim_devwin_rc_t pi_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x3fu) >> 2;
    pi_lazy_retire();
    switch (idx) {
    case 0: *out = PI.dram_address; break;                    /* pi/io.cpp:5-7  */
    case 1: *out = PI.pbus_address; break;                    /* pi/io.cpp:9-11 */
    case 2: *out = PI.read_length;  break;                    /* pi/io.cpp:13-15*/
    case 3: *out = PI.write_length; break;                    /* pi/io.cpp:17-19*/
    case 4:                                                        /* PI_STATUS
        * ares pi/io.cpp:36-41: bit0 dmaBusy, bit1 ioBusy, bit2 error,
        * bit3 interrupt. */
        *out = (PI.dma_busy & 1u) | ((PI.io_busy & 1u) << 1) |
               ((PI.error & 1u) << 2) | ((PI.interrupt & 1u) << 3);
        break;
    case 5: *out = PI.bsd1_lat; break;  /* pi/io.cpp:43-45 (8-bit fields)      */
    case 6: *out = PI.bsd1_pwd; break;  /* pi/io.cpp:47-49                     */
    case 7: *out = PI.bsd1_pgs; break;  /* pi/io.cpp:51-53                     */
    case 8: *out = PI.bsd1_rls; break;  /* pi/io.cpp:55-57                     */
    case 9: *out = PI.bsd2_lat; break;  /* pi/io.cpp:59-61                     */
    case 10: *out = PI.bsd2_pwd; break; /* pi/io.cpp:63-65                     */
    case 11: *out = PI.bsd2_pgs; break; /* pi/io.cpp:67-69                     */
    case 12: *out = PI.bsd2_rls; break; /* pi/io.cpp:71-73                     */
    case 13: case 14: *out = PI.bus_latch; break;             /* pi/io.cpp:75-81*/
    default: *out = 0; break; /* index 15: no case (n32 default 0)             */
    }
    PIW_DBG("READ ", idx, *out);
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t pi_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x3fu) >> 2;
    pi_lazy_retire();
    PIW_DBG("WRITE", idx, v);
    /* ares pi/io.cpp:92-95: "only PI_STATUS can be written while PI is busy"
     * — every other write while dmaBusy||ioBusy sets io.error=1 and drops. */
    if (idx != 4 && (PI.dma_busy || PI.io_busy)) { PI.error = 1; return IJIM_DEVWIN_OK; }
    switch (idx) {
    case 0: PI.dram_address = v & 0x00FFFFFEu;
            up487_latch(1u, v, PI.dram_address);  /* [winRspLatchUP487] _DBG  */
            return IJIM_DEVWIN_OK; /* :100   */
    case 1: PI.pbus_address = v & 0xFFFFFFFEu; return IJIM_DEVWIN_OK; /* :104   */
    case 2:
        /* ares pi/io.cpp:107-112: latch readLength (pure, n24), then arm
         * (dmaBusy=1, originPc, queueInsert(PI_DMA_Read)). Cited DATA FLOW of
         * that armed transfer (ares n64/pi/dma.cpp dmaRead():1-14): reads
         * rdram.ram at io.dramAddress and busWriteHalf() to the device — i.e.
         * RDRAM->cart. No cart write sink exists in this substrate
         * (TODO(PI-cart-write-sink)) and ZERO such events were measured
         * <=f1800 (pi_dma_all.csv direction column). Keep the named refusal
         * even when DMA engagement is opted in: nothing organic needs it yet. */
        PI.read_length = v & 0x00FFFFFFu;
        return IJIM_DEVWIN_DENY_UNMODELED_EFFECT; /* PI-DMA-ENGINE-UNMODELED  */
    case 3:
        /* [pc12] WR_LEN ARM LAW. Register names inherit from ares io fields;
         * the cited DATA FLOW of this strobe is DEVICE -> RDRAM: ares
         * n64/pi/io.cpp:113-118 latches writeLength(n24), sets io.dmaBusy=1
         * and queueInsert(PI_DMA_Write, dmaDuration(false)); the engine body
         * ares n64/pi/dma.cpp dmaWrite():16-63 loop does busReadHalf() (the
         * cartridge RomDevice answers pbus 0x10______ from ROM file bytes,
         * n64/cartridge/cartridge.hpp:8-20 piViewOffset=address-0x1000_0000)
         * and writes them into rdram.ram at io.dramAddress. MEASURED match:
         * scripts/arestrace_lane/tables_primary1800b/pi_dma_all.csv event #2
         * trigger_pc=0x40040848 (=this guest instruction inside
         * __osPiRawStartDma @0x800407A0, rom_build matched twin
         * libultra/io/pirawdma.c) dest_pa=0x81d60 src_pbus=0x1010c250
         * rom_file_off=0x10c250 programmed_len=0x3f actual_len=64; ALL 1976
         * organic boot DMAs <=f1800 arrive through THIS offset. DEFAULT-OFF
         * keeps the legacy DENY-UNMODELED-EFFECT for every pre-existing
         * binary/suite; with ijim_devwin_enable_pi_dma() the cited pure law
         * applies: latch (above) + io.dmaBusy=1 + armed window opens. The
         * byte-moving engine runs in l2_substrate/pi.c via the composition-
         * root bridge, which hands back its completion tick through
         * ijim_devwin_pi_dma_arm(); retire clears busy + sets interrupt per
         * ares dmaFinished() (see pi_lazy_retire). */
        PI.write_length = v & 0x00FFFFFFu;
        if (!g_pi_dma_enabled)
            return IJIM_DEVWIN_DENY_UNMODELED_EFFECT; /* PI-DMA-ENGINE-UNMODELED */
        PI.dma_busy  = 1;                    /* ares pi/io.cpp case 3 arm     */
        PI.dma_armed = 1;
        PI.dma_expiry = 0;                   /* awaiting engine handoff       */
        return IJIM_DEVWIN_OK;
    case 4:                                                        /* PI_STATUS
        * ares pi/io.cpp:119-127: bit0 -> dmaBusy=0, error=0, drop queued DMA;
        * bit1 -> interrupt=0 + mi.lower(MI::IRQ::PI) (live since miIntDeliverS1). */
        if (v & 1u) {
            PI.dma_busy = 0; PI.error = 0;
            /* ares removes the queued DMA (pi/io.cpp:122-123): the [pc12]
             * armed window closes WITHOUT retirement semantics — a dropped
             * transfer never reaches dmaFinished(), so no interrupt latch is
             * set and expiry stops mattering. The length registers are
             * separate io fields and stay latched. */
            PI.dma_armed = 0; PI.dma_expiry = 0;
        }
        if (v & 2u) { PI.interrupt = 0; ijim_devwin_mi_lower(IJIM_DEVWIN_MI_PI); }
        return IJIM_DEVWIN_OK;
    case 5: PI.bsd1_lat = v & 0xFFu; return IJIM_DEVWIN_OK;   /* :128-129      */
    case 6: PI.bsd1_pwd = v & 0xFFu; return IJIM_DEVWIN_OK;   /* :140-141      */
    case 7: PI.bsd1_pgs = v & 0x0Fu; return IJIM_DEVWIN_OK;   /* :144-145      */
    case 8: PI.bsd1_rls = v & 0x03u; return IJIM_DEVWIN_OK;   /* :148-149      */
    case 9: PI.bsd2_lat = v & 0xFFu; return IJIM_DEVWIN_OK;   /* :152-153      */
    case 10: PI.bsd2_pwd = v & 0xFFu; return IJIM_DEVWIN_OK;  /* :156-157      */
    case 11: PI.bsd2_pgs = v & 0xFFu; return IJIM_DEVWIN_OK;  /* :160-161      */
    case 12: PI.bsd2_rls = v & 0xFFu; return IJIM_DEVWIN_OK;  /* :164-165      */
    default: return IJIM_DEVWIN_OK; /* 13..15: no write case in ares -> no-op  */
    }
}

/* ---- [pc12] PI DMA engagement seam (law comment at pi_write case 3) -------
 * DEFAULT-OFF: every pre-existing binary/suite keeps the exact legacy
 * DENY-UNMODELED-EFFECT arm refusals. The FULL-ROM composition root opts in
 * alongside ijim_devwin_enable_mi()/enable_vi_counter()/pi_enable_readthrough().
 * ijim_devwin_pi_dma_arm() is the engine->device handoff of the completion
 * tick computed from the SAME public timing law the engine used
 * (l2_substrate/pi.h ijim_pi_completion_tick), so STATUS busy-bit visibility
 * and the engine's event posting share ONE clock truth (no drift). */
void     ijim_devwin_enable_pi_dma(void) { g_pi_dma_enabled = 1; }
int      ijim_devwin_pi_dma_enabled(void) { return g_pi_dma_enabled; }
uint64_t ijim_devwin_pi_dma_pending_ticks(uint64_t now)
{
    if (!PI.dma_armed || !PI.dma_expiry) return 0u;
    return (now >= PI.dma_expiry) ? 0u : PI.dma_expiry - now;
}
void ijim_devwin_pi_dma_arm(uint64_t expiry_tick)
{
    /* Only meaningful while an armed window is open (a WR_LEN strobe happened
     * that this module accepted); late/duplicate hands are witnessed loudly
     * rather than silently mutating state outside any arm. */
    if (!PI.dma_armed) {
        fprintf(stderr, "[devwin] PI-DMA-ARM-HANDOFF-WITHOUT-ARM expiry=%llu "
                        "tick=%llu (reported, state unchanged)\n",
                (unsigned long long)expiry_tick,
                (unsigned long long)now_tick());
        return;
    }
    PI.dma_expiry = expiry_tick;
}

/* ============================== VI ========================================
 * Window 0x0440_0000, decode index=(addr&0x3f)>>2, 14 registers
 * (ares n64/vi/io.cpp:2, cases 0..13). Power-on io={} (vi/vi.cpp:228-234).
 * Field masks per index as in the REG_TABLE rows. The vertical counter that
 * VI_V_CURRENT_LINE (idx 4) would expose is VI device state this lane does
 * not model -> its READ refuses (TODO(VI-vertical-regs), vi.h:37); its WRITE
 * lowers the MI VI line (vi/io.cpp:135-138) and stores nothing (MI line
 * declared UNMODELED per the header).
 */
static const uint32_t VI_WMASK[14] = {
    0x0000FFFFu, /* 0 VI_CONTROL       (vi/io.cpp:105-115)      */
    0x00FFFFFFu, /* 1 VI_DRAM_ADDRESS  (vi/io.cpp:117-118)      */
    0x00000FFFu, /* 2 VI_H_WIDTH       (vi/io.cpp:121-122)      */
    0x000003FFu, /* 3 VI_V_INTR        (vi/io.cpp:125-126)      */
    0x00000000u, /* 4 VI_V_CURRENT_LINE: write stores nothing   */
    0x3FFFFFFFu, /* 5 VI_TIMING        (vi/io.cpp:140-146)      */
    0x000003FFu, /* 6 VI_V_SYNC        (vi/io.cpp:149-150)      */
    0x001F0FFFu, /* 7 VI_H_SYNC        (vi/io.cpp:153-155)      */
    0x0FFF0FFFu, /* 8 VI_H_SYNC_LEAP   (vi/io.cpp:158-160)      */
    0x03FF03FFu, /* 9 VI_H_VIDEO       (vi/io.cpp:163-165)      */
    0x03FF03FFu, /* 10 VI_V_VIDEO      (vi/io.cpp:168-170)      */
    0x03FF03FFu, /* 11 VI_V_BURST      (vi/io.cpp:173-175)      */
    0x0FFF0FFFu, /* 12 VI_X_SCALE      (vi/io.cpp:178-180)      */
    0x0FFF0FFFu, /* 13 VI_Y_SCALE      (vi/io.cpp:183-185)      */
};
static const uint32_t VI_RMASK[14] = {
    0x0000FFFFu, 0x00FFFFFFu, 0x00000FFFu, 0x000003FFu, 0x000003FFu,
    0x3FFFFFFFu, 0x000003FFu, 0x001F0FFFu, 0x0FFF0FFFu, 0x03FF03FFu,
    0x03FF03FFu, 0x03FF03FFu, 0x0FFF0FFFu, 0x0FFF0FFFu,
};

/* --- OPT-IN VI vertical counter (lane fullRomExecS1) ----------------------
 * Retail organic code busy-polls VI_V_CURRENT_LINE waiting for vertical blank
 * (MEASURED site: display_mode_params_install_and_vi_start @0x400423EC /
 * spin body 0x400423FC-0x40042408 tests VCOUNT < 11 before flipping). The
 * default DENY-UNMODELED-STATE refusal stays for every pre-existing binary
 * and suite (tests/dev_window/test_devwin_registers.c:194 etc.); the FULL-ROM
 * composition root calls ijim_devwin_enable_vi_counter() to engage this model.
 *
 * Semantics are a tick-domain transcription of the ares scanline machine
 * (n64/vi/vi.cpp:78-90): one ++io.vcounter per simulated line period
 * (quarterLineDuration+1), wrap when (vcounter<<1|field) >= halfLinesPerField
 * +1 with field += !(halfLinesPerField&1), and the port value is
 * bit(0)=field, bit(1,9)=vcounter (vi/io.cpp:34-38). BOTH timing fields come
 * EXCLUSIVELY from guest-authored register writes already latched in this
 * same shadow — VI_V_SYNC bits(0,9)=halfLinesPerField (vi/io.cpp:149-150) and
 * VI_H_SYNC bits(0,11)=quarterLineDuration (vi/io.cpp:153-155). While either
 * is still unprogrammed we keep refusing by name: NO invented NTSC constant.
 *
 * TIME CHARGE: a real poll iteration retires CPU cycles and ares charges bus
 * accesses to its Thread clock; without any charge the cooperative scheduler
 * would leave the tick frozen inside one guest body and the wait could never
 * end. Every modeled current-line READ therefore advances the bound simulated
 * clock by DEVWIN_MMIO_TIME_CHARGE_TICKS (simulated time only — SIMULATED-
 * CLOCK LAW holds; no host wall clock anywhere).
 */

void     ijim_devwin_enable_vi_counter(void) { g_vi_ctr_enabled = 1; }

int      ijim_devwin_vi_counter_enabled(void) { return g_vi_ctr_enabled; }
uint64_t ijim_devwin_vi_counter_reads(void) { return g_vi_ctr_reads; }
/* [capWindowsNF347] Public read of the per-charged-read time charge (see
 * header). Derived-from-code bound source for the tick-cap W2 overshoot
 * table (tests/test_tick_cap.c T10); accessor precedent
 * ijim_exec_mem_blkchg_quantum(). */
uint64_t ijim_devwin_mmio_time_charge_ticks(void) {
    return (uint64_t)DEVWIN_MMIO_TIME_CHARGE_TICKS;
}

/* [capWindowsNF347] App-composition-root tick-cap edge (weak extern +
 * NULL-guard; identical link-time activation law to ijim_app_clock_service
 * in src/exec_core/ijim_exec_mem.c). Called at the COMPLETION edge of a
 * charged MMIO read service -- value produced, read counted, and
 * DEVWIN_MMIO_TIME_CHARGE_TICKS committed to the bound simulated clock --
 * so a cap crossed by THIS window's own charge terminates HERE instead of
 * riding to the enclosing body return (6a window #2: "mid-body, no service
 * hook follows"). The edge only TERMINATES: zero scheduling decisions, zero
 * guest writes, zero wall-clock reads; never stops mid-read-sequence -- the
 * call sits strictly AFTER the charge completes. Resolves NULL for binaries
 * that link devwin without the app root (pure accounting preserved). */
__attribute__((weak)) extern void ijim_app_tick_cap_edge(const char *site);
uint32_t ijim_devwin_vi_vcounter(void) { return g_vi_ctr_vcounter; }
/* [viFieldParityFeedVIF612] Pure observation of the SAME scalars the charged
 * idx4 read answers with (see header law): composite bit(0)=field,
 * bit(1,9)=vcounter per ares io.cpp:36-37 WITHOUT advancing or billing. Both
 * inputs are device-generated state already maintained by vi_ctr_step_ex from
 * guest-authored timing regs off the simulated tick clock only. */
uint32_t ijim_devwin_vi_vcurrent_line_peek(void)
{
    return (g_vi_ctr_field & 1u) | ((g_vi_ctr_vcounter & 0x1FFu) << 1);
}

/* [ic15] Read-only view of the guest-authored vertical timing fields that drive
 * the modeled scanline machine (VI_V_SYNC bits(0,9)=halfLinesPerField, VI_H_SYNC
 * bits(0,11)=quarterLineDuration, VI_V_INTR bits(0,9)=coincidence; ares
 * n64/vi/io.cpp:125-138). Lets a census quote the CITED field period law
 * ((halfLinesPerField+1)/2 lines x (quarterLineDuration+1) ticks per line,
 * n64/vi/vi.cpp:78-90) against the cadence actually used to raise MI::IRQ::VI. */
void ijim_devwin_vi_timing(uint32_t *half_lines_per_field, uint32_t *quarter_line_duration,
                           uint32_t *coincidence)
{
    if (half_lines_per_field)   *half_lines_per_field   = VI.io[6] & 0x000003FFu;
    if (quarter_line_duration)  *quarter_line_duration  = VI.io[7] & 0x00000FFFu;
    if (coincidence)            *coincidence            = VI.io[3] & 0x000003FFu;
}

/* [tj16] ONE stepping core for the vertical machine, mirroring the ares scan
 * loop n64/vi/vi.cpp:77-135 exactly once so the READ path and the async pump
 * can never diverge:
 *   while(Thread::clock < 0) { ++io.vcounter;                     :80
 *     halfline = vcounter<<1|field; wrap at halfLinesPerField+1   :81-86
 *     coincidence raise law                                        :100-118
 *     step(quarterLineDuration+1)                                  :120-123 }
 * DECLARED DIVERGENCES (documented, unchanged from fullRomExecS1): the leap
 * modulation io.hsyncLeap[leapPattern.bit(leapCounter)] applied when
 * vcounter==1 (vi.cpp:120-122) is NOT modeled — period stays qld+1 always;
 * the vstart scanout refresh (:88-98) drives no state we expose.
 * do_raise=1 additionally applies the CITED RAISE LAW (only ever wired by the
 * time-driven pump below; VI line assertion becomes impossible while the
 * guest has not programmed colorDepth/halfLinesPerField/quarterLineDuration,
 * replacing the retired IJIM_TICKS_PER_VI_FRAME heartbeat entirely). */
/* [adp20] asyncDevicePumpS20: the ONE stepping core gained two optional
 * dry-run parameters so the idle-pump's deadline query can run THIS EXACT
 * arithmetic (never a second model): dry_run=1 suppresses every side effect
 * (mi_raise, coincide stamps/counters) and stops at the FIRST comparison hit,
 * reporting through first_fire_tick_out the EARLIEST simulated tick at which a
 * pump call would observe the raise (= the line-boundary tick whose iteration
 * satisfied the compare). With dry_run=0 behavior is byte-for-byte the
 * historical step. */
/* [viPeriodAH227] VI line-period CLOCK-DOMAIN constants. FIDELITY FIX under
 * OWNER RULING 2026-11-24 item 3 for the defect bootPhaseAC221 §4 AC4 named
 * and MEASURED: our field period ran 813,722 ticks where physical-law
 * projection says 783,521+-jitter at identical guest regs hlpf=525/qld=3093,
 * because VI_H_SYNC.quarterLineDuration carries VIDEO-clock units and this
 * model consumed (qld+1) as raw sim-ticks. Domain labels after the AI-block
 * precedent (DEVWIN_AI_SYSTEM_HZ / DEVWIN_AI_VIDEO_NTSC_HZ /
 * DEVWIN_AI_CYCLES_PER_TICK at :2242-2251):
 *   DEVWIN_VI_SYSTEM_HZ       ares n64/system/system.hpp:37 (93'750'000*2)
 *   DEVWIN_VI_VIDEO_NTSC_HZ   ares n64/system/system.cpp:101 NTSC video clock
 *   DEVWIN_VI_CYCLES_PER_TICK device-cycle->tick factor, the SAME measured
 *                             4:1 as DEVWIN_AI_CYCLES_PER_TICK (aiCadenceH
 *                             STEP-0; cpEpochL pins our tick domain 1:1 to
 *                             CP0 Count = CPU/2 = 46'875'000 Hz =
 *                             DEVWIN_VI_SYSTEM_HZ / 4).
 * Faithful field law (bootPhaseAC D7): field_ticks = ceil((hlpf+1)/2) x
 * (qld+1) x 46'875'000 / 48'681'818 = 783,521 predicted vs retail
 * 783,561+-~830 mean n=24 (R2 AI corpus frame periods) AND corroborated by
 * the oracleFieldsAE224 dense capture 16.6924 ms / 59.9075 Hz n=210
 * (band 16.587-16.780 ms contains the law's 16.7151 ms; no hsyncLeap-bound
 * violation through f210). */
#define DEVWIN_VI_SYSTEM_HZ       187500000u /* ares n64/system/system.hpp:37  */
#define DEVWIN_VI_VIDEO_NTSC_HZ   48681818u /* ares n64/system/system.cpp:101 */
#define DEVWIN_VI_CYCLES_PER_TICK          4u /* == DEVWIN_AI_CYCLES_PER_TICK  */

/* [viPeriodAH227] ONE line period in OUR tick domain, mirroring ares'
 * VI::step() rational accumulator EXACTLY (n64/vi/vi.cpp:9-14:
 *   scaled = clocks*system.frequency() + clockFraction;
 *   Thread::clock += scaled / videoFrequency;
 *   clockFraction = scaled % videoFrequency )
 * with clocks = quarterLineDuration+1 (vi.cpp:117) in VIDEO-clock units and
 * the numerator pre-divided into our CP0-Count tick domain
 * (DEVWIN_VI_SYSTEM_HZ/DEVWIN_VI_CYCLES_PER_TICK = 46'875'000 Hz).
 * Deterministic integer math with carried remainder exactly like the
 * reference: at hlpf=525/qld=3093 line periods alternate {2979,2980} and
 * field periods realize {783,520,783,521} (83.3% at 783,521; mean
 * 783,520.83 == D7 ceil law 783,521 minus sub-tick carry). DECLARED JITTER
 * BOUND: +-1 tick/field from the Bresenham carry ONLY; the ares hsyncLeap
 * per-line modulation (vi.cpp:120-122) stays UNMODELED exactly as before
 * (bootPhaseAC §4 secondary divergence unchanged). */
static uint64_t vi_line_period_ticks(uint32_t qld)
{
    uint64_t scaled = ((uint64_t)qld + 1u)
                       * (DEVWIN_VI_SYSTEM_HZ / DEVWIN_VI_CYCLES_PER_TICK)
                       + g_vi_ctr_step_frac;
    g_vi_ctr_step_frac = scaled % DEVWIN_VI_VIDEO_NTSC_HZ;
    return scaled / DEVWIN_VI_VIDEO_NTSC_HZ;
}

static int vi_ctr_step_ex(uint64_t now, int do_raise, uint64_t *raises_out,
                          int dry_run, uint64_t *first_fire_tick_out)
{
    uint32_t hlpf = VI.io[6] & 0x000003FFu;   /* VI_V_SYNC  halfLinesPerField */
    uint32_t qld  = VI.io[7] & 0x00000FFFu;   /* VI_H_SYNC  quarterLineDur.   */
    if (!hlpf || !qld) return -1;             /* organic data absent -> refuse */
    if (!g_vi_ctr_epoch_valid) {
        g_vi_ctr_next_line_tick = now;
        g_vi_ctr_epoch_valid = 1;
    }
    for (;;) {
        if ((int64_t)(now - g_vi_ctr_next_line_tick) < 0) break;
        uint64_t period = vi_line_period_ticks(qld); /* [viPeriodAH227] was
                                                     * (qld+1) raw video-clock
                                                     * units consumed as ticks */
        g_vi_ctr_next_line_tick += period;
        g_vi_ctr_vcounter = (g_vi_ctr_vcounter + 1u) & 0x1FFu;  /* vi.cpp:80 n9 */
        if (((g_vi_ctr_vcounter << 1) | g_vi_ctr_field) >= hlpf + 1u) {
            g_vi_ctr_vcounter = 0;                             /* vi.cpp:82-83 */
            /* [viFieldQC405] n1 FIELD STATE LAW (cures supplyGateLM401 S3).
             * ares declares `n1 field` (vi.hpp:66): the += at vi.cpp:84 is a
             * MOD-2 WRAP, not an increment. Our previous transcription stepped
             * an unbounded uint32, so after the first EVEN-hlpf (interlaced)
             * mode-step the half-line form (vctr<<1)|field went COMPARE-
             * UNREACHABLE within two frame cycles: field==2 OR-collapsed
             * vctr=0/vctr=1 into the same halfline (the observed #152/#153
             * DOUBLE-FIRE) and field>=3 never matched the small even coincide
             * again (PERMANENT AUTHORING SILENCE from t=127,694,121 while
             * live=1, qld=3093, coinc=2 stayed programmed and vctr cycled).
             * XOR-toggle ONLY on even hlpf reproduces n1 exactly: odd hlpf
             * adds 0 (field frozen, progressive), even hlpf flips 0<->1
             * forever. THE FIX LIVES AT THIS STATE SITE AND NOWHERE ELSE —
             * masking field at the COMPARISON sites instead would keep
             * VI_CURRENT reads looking right while re-authoring the
             * coincidence timeline differently from silicon in other even-
             * hlpf regimes; tests/vifieldqc405_field_law_selftest.py plants
             * exactly that shortcut as a mutant and requires it to FAIL. */
            if (!(hlpf & 1u)) g_vi_ctr_field ^= 1u;            /* vi.cpp:84 n1 */
        }
        /* [fixALiteTS388 FIX-A-lite] scanout-refresh observer (see header
         * law). Fires at the vstart half-line where ares runs screen->frame()
         * (vi.cpp:88-98), reusing the already-counted raise ordinal so the
         * consumer's field=ordinal-1 naming does NOT move. Guarded exactly like
         * g_vi_raise_observer: an UNARMED leg runs ONE branch-false test per
         * line and mints nothing. do_raise keeps it on the capture pump's event
         * stream; !dry_run keeps the deadline probe from minting phantom
         * refreshes. PAIRING: this ROM programs coinc>>1(1) <= vstart>>1(18),
         * so the cycle's raise already bumped g_vi_coincide_n before this
         * fires; the consumer matches the ordinal to its pending field. */
        if (g_vi_refresh_observer && do_raise && !dry_run) {
            const uint32_t vstart = (VI.io[10] >> 16) & 0xFFu;  /* VI_V_VIDEO */
            if (g_vi_ctr_vcounter == (vstart >> 1))
                g_vi_refresh_observer(g_vi_coincide_n, now);
        }
        if (do_raise) {
            /* ---- raise law verbatim from vi.cpp:100-118 (ares) ---- */
            const uint32_t coinc = VI.io[3] & 0x000003FFu;     /* VI_V_INTR    */
            uint32_t vc = g_vi_ctr_vcounter;
            int fire = 0;
            if (hlpf & 1u) {                                   /* progressive */
                if (vc == (coinc >> 1)) fire = 1;              /* :101-103     */
            } else {                                           /* interlaced  */
                if (coinc & 1u) {                              /* :105-108    */
                    if (vc == (coinc >> 1)) fire = 1;
                } else {                                       /* :109-117    */
                    uint32_t halfline = (vc << 1) | g_vi_ctr_field;
                    if (!(g_vi_ctr_field & 1u) && halfline == coinc) fire = 1;
                    if  ((g_vi_ctr_field & 1u) && halfline + 1u == coinc) fire = 1;
                    if (!(g_vi_ctr_field & 1u) && halfline == hlpf && coinc == 0u)
                        fire = 1;
                }
            }
            if (fire) {
                if (dry_run) {
                    /* Earliest observable raise instant for THIS comparison:
                     * the processed line-boundary tick (= next_line_tick had
                     * been before its += period above). Stop stepping.      */
                    if (first_fire_tick_out && *first_fire_tick_out == 0u)
                        *first_fire_tick_out =
                            g_vi_ctr_next_line_tick - period;
                    return 0;
                }
                ijim_devwin_mi_raise(IJIM_DEVWIN_MI_VI);
                if (raises_out) (*raises_out)++;
                g_vi_last_coincide_tick = now;
                g_vi_coincide_n++;
                /* [cs75] capture-seam probe (see block comment at storage):
                 * consults the cached-once sentinel ONLY at raise events, so
                 * an UNSET leg executes two predictable branch-false tests
                 * and NOTHING else here (zero prints, zero state change). */
                if (capseam_target() != 0ull) {
                    if (g_vi_coincide_n == 1ull)
                        g_capseam_tref_tick = now;   /* this leg's T_ref      */
                    if (!g_capseam_fired &&
                        g_vi_coincide_n == g_capseam_target) {
                        g_capseam_fired = 1;
                        g_capseam_fire_ordinal = g_vi_coincide_n;
                        g_capseam_fire_tick = now;
                        for (unsigned li = 0; li < 14u; li++)
                            g_capseam_latch_io[li] = VI.io[li];
                        if (g_capseam_observer)
                            g_capseam_observer(g_capseam_fire_ordinal, now);
                    }
                }
                /* [captureHarnessAI228] dense per-field observer: fires on
                 * EVERY raise with the same (ordinal, tick) the MI::VI line
                 * just saw. NULL default => one branch-false test, zero prints,
                 * zero state consulted (default-boot byte-identity law). */
                if (g_vi_raise_observer)
                    g_vi_raise_observer(g_vi_coincide_n, now);
                /* [poisonCellAutopsyPOIC594] independent readback-witness slot
                 * (NULL-inert by the same default-boot law as the two slots
                 * above; observation-only consumer contract enforced in app). */
                if (g_vi_readback_witness)
                    g_vi_readback_witness(g_vi_coincide_n, now);
            }
        }
    }
    return 0;
}

/* Historical entry points UNCHANGED in behavior by the [adp20] refactor. */
static int vi_ctr_step(uint64_t now, int do_raise, uint64_t *raises_out)
{ return vi_ctr_step_ex(now, do_raise, raises_out, 0, NULL); }

static int vi_ctr_advance_to(uint64_t now) { return vi_ctr_step(now, 0, NULL); }

/* ---- [adp20] asyncDevicePumpS20 deadline query --------------------------
 * Pure READ-THEN-RESTORE probe of the live scanline machine: "if simulated
 * time advanced to X with no thread executing, WHEN would MI::IRQ::VI next
 * be raised?" Steps the SAME core (vi_ctr_step_ex dry-run) over a bounded
 * lookahead window = 3 x the cited field span ((halfLinesPerField+1)/2 lines
 * x (quarterLineDuration+1) ticks; ares n64/vi/vi.cpp:78-90 law already
 * transcribed above), which covers every coincidence form of vi.cpp:100-118
 * at least once per frame. Machine state is snapshotted and restored EXACTLY
 * (vcounter/field/epoch scalars only — those are all the core mutates); NO
 * line is raised, no counter advances, no clock moves. Returns:
 *   0  *ticks_out = ticks from `now` to the earliest raise boundary
 *      (0 when one is due AT now), *boundary_out = absolute tick;
 *  -1 machine not clocking / organic timing regs absent (same gates as
 *      ijim_devwin_vi_ctr_live());
 *  -2 programmed compare condition unreachable within the cited bound.     */
int ijim_devwin_vi_ticks_to_coincide(uint64_t now, uint64_t *ticks_out,
                                     uint64_t *boundary_out)
{
    if (!ijim_devwin_vi_ctr_live()) return -1;
    /* [viPeriodAH227] hlpf/qld no longer read here: the lookahead span comes
     * from ijim_devwin_vi_field_period() (tick-domain ceil law) below. */
    /* Snapshot the mutable machine scalars the stepping core touches.
     * [viPeriodAH227] g_vi_ctr_step_frac is now among them: the dry-run
     * steps the SAME Bresenham accumulator and MUST NOT leak its residue. */
    const uint32_t sv = g_vi_ctr_vcounter, sf = g_vi_ctr_field;
    const uint64_t sn = g_vi_ctr_next_line_tick;
    const uint64_t sfrac = g_vi_ctr_step_frac;
    const int        se = g_vi_ctr_epoch_valid;
    if (!g_vi_ctr_epoch_valid) {          /* epoch rule identical to pump's   */
        g_vi_ctr_next_line_tick = now;    /* first live call at this same now */
        g_vi_ctr_epoch_valid = 1;
    }
    /* [viPeriodAH227] lookahead window = 3 x the TICK-DOMAIN cited field span
     * (was raw (hlpf+1)/2 x (qld+1) video-clock units; the corrected ceil law
     * below keeps the window at exactly 3 fields of OUR ticks). */
    const uint64_t span = ijim_devwin_vi_field_period();
    if (!span) {   /* regs vanished between live() and here: restore + refuse */
        g_vi_ctr_vcounter = sv; g_vi_ctr_field = sf;
        g_vi_ctr_next_line_tick = sn; g_vi_ctr_epoch_valid = se;
        return -1;
    }
    uint64_t fire_at = 0u;                /* 0 == not found sentinel          */
    /* do_raise=1 so the CITED compare law block executes; every side effect in
     * it (mi_raise, stamps, counters) sits behind the fire branch, which the
     * dry_run guard short-circuits into the boundary record + return. */
    (void)vi_ctr_step_ex(now + 3u * span + 8u, 1, NULL, 1, &fire_at);
    g_vi_ctr_vcounter = sv; g_vi_ctr_field = sf;
    g_vi_ctr_next_line_tick = sn; g_vi_ctr_epoch_valid = se;
    g_vi_ctr_step_frac = sfrac;           /* [viPeriodAH227] restore residue */
    if (!fire_at) return -2;
    if (boundary_out) *boundary_out = fire_at;
    if (ticks_out) *ticks_out = (fire_at > now) ? (fire_at - now) : 0u;
    return 0;
}

static ijim_devwin_rc_t vi_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x3fu) >> 2;
    if (idx > 13) return IJIM_DEVWIN_DENY_UNKNOWN_REG; /* no case beyond idx13
                                                          (vi/io.cpp:2-97)     */
    if (idx == 4) {
        if (!g_vi_ctr_enabled) return IJIM_DEVWIN_DENY_UNMODELED_STATE;
        uint64_t now = now_tick();
        /* ares VI::active() is io.colorDepth != 0 (vi.hpp:25), and colorDepth
         * is VCONTROL bits(0,1) (vi/io.cpp:108-109). With video INACTIVE the
         * scanline machine does not clock at all and ares holds vcounter at
         * ZERO (vi.cpp:124-131 else-branch: "the real VI is not clocking at
         * all when inactive"); the port still answers with bit(0)=field,
         * bit(1,9)=vcounter (io.cpp:34-38). */
        if ((VI.io[0] & 0x00000003u) == 0u) {
            g_vi_ctr_vcounter = 0;
            g_vi_ctr_epoch_valid = 0;
    g_vi_coinc_cache_valid = 0;
    g_ai_next_sample_tick = UINT64_MAX;
            *out = (g_vi_ctr_field & 1u);
            g_vi_ctr_reads++;
            if (CLOCK) ijim_clock_advance((ijim_clock_t *)CLOCK,
                                          DEVWIN_MMIO_TIME_CHARGE_TICKS);
            /* [capWindowsNF347] W2 completion edge (VI-inactive charged
             * read): service complete, charge committed -> cap edge runs. */
            if (ijim_app_tick_cap_edge)
                ijim_app_tick_cap_edge("devwin-mmio-charge");
            return IJIM_DEVWIN_OK;
        }
        if (vi_ctr_advance_to(now) != 0)
            return IJIM_DEVWIN_DENY_UNMODELED_STATE;  /* regs unprogrammed    */
        /* io.cpp:36-37: bit(0)=field, bit(1,9)=vcounter. */
        *out = (g_vi_ctr_field & 1u) | ((g_vi_ctr_vcounter & 0x1FFu) << 1);
        g_vi_ctr_reads++;
        if (CLOCK) ijim_clock_advance((ijim_clock_t *)CLOCK,
                                      DEVWIN_MMIO_TIME_CHARGE_TICKS);
        /* [capWindowsNF347] W2 completion edge (VI-active charged read):
         * the read service is COMPLETE (value in *out, counter bumped,
         * DEVWIN_MMIO_TIME_CHARGE_TICKS committed) -- the cap predicate
         * runs at this post-service edge, never inside the read sequence. */
        if (ijim_app_tick_cap_edge)
            ijim_app_tick_cap_edge("devwin-mmio-charge");
        return IJIM_DEVWIN_OK;
    }
    *out = VI.io[idx] & VI_RMASK[idx];
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t vi_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x3fu) >> 2;
    if (idx > 13) return IJIM_DEVWIN_DENY_UNKNOWN_REG;
    VI.io[idx] = (VI.io[idx] & ~VI_WMASK[idx]) | (v & VI_WMASK[idx]);
    g_vi_io_written_mask |= (1u << idx);   /* [captureHarnessAI228] accepted-
                                           * write proof bit (success path
                                           * only; refusals returned above) */
    if (idx == 4) ijim_devwin_mi_lower(IJIM_DEVWIN_MI_VI);
    else g_vi_coinc_cache_valid = 0;       /* timing/intr/ctrl write invalidates */
    return IJIM_DEVWIN_OK;
}

/* ---- [tj16] TIME-DRIVEN VI COINCIDENCE PUMP -------------------------------
 * THE SYNTHETIC STIMULUS THIS REPLACES (owner-critical): sync_mi_lines() raised
 * MI::IRQ::VI once per l2_substrate/vi.c frame-latch WITNESS, whose cadence is
 * tick/IJIM_TICKS_PER_VI_FRAME(1000u) — device stimulus untethered from any
 * modeled VI state (measured IC15-VI-LAW #1: guest hlpf=qld=coinc=0 yet VI
 * asserted at tick 9842). Cited honest law instead: MI::raise(VI) happens ONLY
 * when the vertical counter reaches the compare condition
 *   progressive(halfLinesPerField odd): vcounter == coincidence>>1
 *   interlaced even-coincidence half-line comparisons (+ coinc==0 end-of-field
 *   case), one evaluation per stepped line of quarterLineDuration+1 ticks
 * (ares n64/vi/vi.cpp:77-135; laws transcribed in vi_ctr_step above, never
 * copied). VI inactive (VCONTROL colorDepth==0, vi.hpp:25 + vi.cpp:124-133
 * "the real VI is not clocking at all") or timing regs unprogrammed => NO VI
 * ASSERTION EVER. Ack remains the VI_V_CURRENT_LINE write lowering the line
 * (n64/vi/io.cpp:135-138, wired in vi_write above).
 * Pump granularity = one call per composition-root step-loop boundary via
 * bridges_poll(); the machine itself steps whole lines from the simulated
 * clock, so interrupt PHASE lands on exact line periods regardless of poll
 * spacing (declared divergence vs ares' continuously-stepped Thread clock:
 * none observable — both derive from the same monotone tick domain). */
void ijim_devwin_vi_pump(uint64_t now)
{
    if (!g_vi_ctr_enabled || !g_mi_enabled) return;
    if ((VI.io[0] & 0x00000003u) == 0u) {      /* colorDepth==0: NOT clocking */
        g_vi_ctr_vcounter = 0;                 /* vi.cpp:128                  */
        g_vi_ctr_epoch_valid = 0;
    g_vi_coinc_cache_valid = 0;
    g_ai_next_sample_tick = UINT64_MAX;              /* restart clean upon activation*/
        g_vi_ctr_next_line_tick = now;
        return;
    }
    (void)vi_ctr_step(now, 1, NULL);           /* raises counted internally    */
}

uint64_t ijim_devwin_vi_coincide_events(void)  { return g_vi_coincide_n; }
uint64_t ijim_devwin_vi_last_coincide_tick(void)
{ return g_vi_last_coincide_tick; }
uint64_t ijim_devwin_vi_next_line_tick(void)
{
    if (!g_vi_ctr_enabled || !g_mi_enabled || (VI.io[0] & 0x00000003u) == 0u)
        return 0ull;
    return g_vi_ctr_epoch_valid ? g_vi_ctr_next_line_tick : 1ull;
}
uint64_t ijim_devwin_vi_next_coincide_tick_cached(uint64_t now)
{
    if (!g_vi_ctr_enabled || !g_mi_enabled || (VI.io[0] & 0x00000003u) == 0u)
        return 0ull;
    if (__builtin_expect(g_vi_coinc_cache_valid && g_vi_coinc_cache_tick > now, 1))
        return g_vi_coinc_cache_tick;
    uint64_t b = 0ull;
    if (ijim_devwin_vi_ticks_to_coincide(now, NULL, &b) == 0) {
        g_vi_coinc_cache_tick = b;
        g_vi_coinc_cache_valid = 1;
        return b;
    }
    g_vi_coinc_cache_valid = 0;
    return 0ull;
}
int      ijim_devwin_vi_ctr_live(void)         /* would the machine clock?     */
{
    uint32_t hlpf = VI.io[6] & 0x000003FFu, qld = VI.io[7] & 0x00000FFFu;
    return g_vi_ctr_enabled && g_mi_enabled &&
           (VI.io[0] & 3u) != 0u && hlpf != 0u && qld != 0u;
}

/* ---- [cs75] capture-seam public state (see block comment at storage) -----
 * Everything below is a pure READ of fire-event state recorded AT the
 * coincidence event; nothing here can advance or invent machine state. */
uint64_t ijim_devwin_capseam_target(void)  { return capseam_target(); }
int      ijim_devwin_capseam_config_refused(void)
{ capseam_config_once(); return g_capseam_cfg_state == -1 ? 1 : 0; }
const char *ijim_devwin_capseam_config_raw(void) { return g_capseam_cfg_raw; }
int      ijim_devwin_capseam_fired(void)   { return g_capseam_fired; }
uint64_t ijim_devwin_capseam_fire_ordinal(void) { return g_capseam_fire_ordinal; }
uint64_t ijim_devwin_capseam_fire_tick(void)    { return g_capseam_fire_tick; }
uint64_t ijim_devwin_capseam_tref_tick(void)    { return g_capseam_tref_tick; }
const uint32_t *ijim_devwin_capseam_latch_io(void)
{ return g_capseam_fired ? g_capseam_latch_io : NULL; }
/* NAMED-REFUSAL predicate the composition root prints SEAM-NOT-REACHED on:
 * armed, and the leg ended WITHOUT tripping the target (never silently
 * substituted by a nearest step boundary). */
int      ijim_devwin_capseam_not_reached(void)
{ return (capseam_target() != 0ull && !g_capseam_fired) ? 1 : 0; }

/* [cs75] Grid period from the GUEST-PROGRAMMED timing words ONLY — the same
 * ceil law the IC15-VI-LAW print cites (ares n64/vi/vi.cpp:78-90):
 * period = ceil((halfLinesPerField+1)/2) * (quarterLineDuration+1).
 * [viPeriodAH227] TICK-DOMAIN CORRECTION: that closure is in VIDEO-clock
 * units; converting through the same rational law as vi_line_period_ticks
 * (x DEVWIN_VI_SYSTEM_HZ/DEVWIN_VI_CYCLES_PER_TICK / DEVWIN_VI_VIDEO_NTSC_HZ,
 * i.e. x 46'875'000/48'681'818) gives the period in OUR sim-ticks:
 * at the boot-programmed words (hlpf=525, qld=3093) this is 783,521
 * (bootPhaseAC D7; retail R2 mean 783,561+-~830 n=24, AE dense band
 * 16.587-16.780 ms ∋ 16.7151 ms). Realized raise deltas carry the
 * Bresenham alternation {783,520,783,521}; this ceil is the grid-law value
 * (>= every realized field period, < realized + 1 line). At the cs75-era
 * snapshot words (hlpf=625, qld=3177) it is 957,796. Returns 0 when the
 * words are unprogrammed (never guesses). */
uint64_t ijim_devwin_vi_field_period(void)
{
    uint32_t hlpf = VI.io[6] & 0x000003FFu, qld = VI.io[7] & 0x00000FFFu;
    if (!hlpf || !qld) return 0ull;
    uint64_t num = (uint64_t)(((hlpf + 1u) / 2u) + ((hlpf + 1u) & 1u))
                   * (qld + 1u)
                   * (DEVWIN_VI_SYSTEM_HZ / DEVWIN_VI_CYCLES_PER_TICK);
    return (num + DEVWIN_VI_VIDEO_NTSC_HZ - 1ull) / DEVWIN_VI_VIDEO_NTSC_HZ;
}
/* Owner timeline law (verified against both legitimate T_ref epochs by
 * tests/dev_window/test_devwin_seam.c): gold field N <-> raise ordinal
 * #(N+1), so raise #K is expected at T_ref + (K-1)*field_period. Returns 0
 * (unknown, never a guess) if anchor, ordinal, or period is missing. */
uint64_t ijim_devwin_capseam_expected_tick(uint64_t tref, uint64_t ordinal)
{
    uint64_t p = ijim_devwin_vi_field_period();
    if (!p || !tref || ordinal == 0ull) return 0ull;
    return tref + (ordinal - 1ull) * p;
}

/* ---- OPT-IN MI (MIPS Interface) register model (lane fullRomExecS1) ------
 * Default OFF keeps the whole MI window on the pre-existing named refusal
 * DENY-WINDOW-UNMODELED (asserted by tests/dev_window/test_devwin_registers.c:216);
 * the FULL-ROM composition root calls ijim_devwin_enable_mi().
 * Measured organic driver: main_fn_4003cf78 @0x4003CFA0 composes $k0 = 0xA430_000C
 * (= MI_INTR_MASK, hardware offsets 0x00 MODE / 0x04 VERSION / 0x08 INTR /
 * 0x0C INTR_MASK inside the 0x0430_0000 window, ares n64/mi/io.cpp decode
 * (address & 0xf)>>2) and stores the interrupt-mask word there; __osSetIntMask
 * then reads it back. Semantics are a field-faithful transcription of
 * mi/io.cpp:2-45 (read) and :47-84 (write, per-bit set/clear pairs), with the
 * CITED power-on state of mi.cpp:57-60 (`irq = {}; io = {};`) combined with the
 * default member initializers of mi.hpp struct Interrupt { b1 line = 1; b1 mask; }
 * -> every interrupt LINE powers on ASSERTED (line set = SP|SI|AI|VI|PI|DP =
 * 0x3F) and every MASK deasserted, io fields zero.
 * WHAT THE SEAM ADDED (lane miIntDeliverS1): the poll() CPU-line output plus
 * raise()/lower() entry points below let the composition root drive Cause.IP;
 * devwin itself still performs no CP0 access (chokepoint rule intact); writes
 * to MI_MODE bit11 lower the DP line exactly as io.cpp:70 does because that is
 * pure device state, nothing more. MI_VERSION refuses DENY-MISSING-INPUT: we do not
 * possess measured retail revision bytes and will not invent them.
 * NOTE ON THE REG TABLE: MI deliberately has NO ijim_devwin_reg_table() rows.
 * That table's contract (tests/dev_window/test_devwin_registers.c §1) is
 * "EVERY row reads back its cited power-on value", which a default-OFF window
 * and an unpossessed MI_VERSION can neither satisfy nor opt out of without
 * editing another lane's gate; the citations therefore live here verbatim.
 */

void     ijim_devwin_enable_mi(void) { g_mi_enabled = 1; }
int      ijim_devwin_mi_enabled(void) { return g_mi_enabled; }
uint32_t ijim_devwin_mi_line_mask(void) { return MI.line; }
uint32_t ijim_devwin_mi_irq_mask(void)  { return MI.mask; }

/* [rs14] mask-open accessor for the composition root's per-line Cause.IP fold:
 * when the MI file model is disengaged the fold must not erase legacy-authored
 * pending bits (mask semantics unowned). */
uint32_t ijim_devwin_mi_irq_mask_or_open(void) { return g_mi_enabled ? MI.mask : 0xFFu; }

/* miIntDeliverS1 — see header for citations. poll() output + raise/lower. */
int ijim_devwin_mi_cpu_interrupt(void)
{
    /* viWakeChainS5 [vw5] forensic (_DBG class): resolve the census paradox
     * where caller-side mask reads disagree with this fold's result. */
    static int mi_tr = -1;
    if (mi_tr < 0) mi_tr = getenv("IJIM_DBG_SR") ? 1 : 0;
    if (mi_tr)
        fprintf(stderr, "[mi-dbg] cpu_interrupt line=0x%02X mask=0x%02X -> %d tick=%llu\n",
                MI.line, MI.mask, (MI.line & MI.mask & 0x3Fu) ? 1 : 0,
                (unsigned long long)now_tick());
    return (MI.line & MI.mask & 0x3Fu) ? 1 : 0;  /* mi.cpp poll(): SP..DP fold  */
}
/* [ceCensus completionEdgeV214] _DBG forensic arm (_DBG sentinel class per
 * IJIM_DBG_PIW precedent directly above): MI-line EDGE ledger with effective/
 * held distinction plus MI register reads/writes, STDERR-only, default-off,
 * observation-only, deterministic cap. Existence rationale (stageZeroU213 §7
 * candidate 2): the ic15 rings print only recent-N at DELIVERY boundaries, so
 * an assert/lower pair that never rode a printed delivery can be invisible;
 * this ledger is uncapped-in-order on stderr. */
static int cew_dbg = -1;
static unsigned cew_n = 0;
#define CEW_CAP 8192u
static int cew_on(void)
{
    if (cew_dbg < 0) cew_dbg = getenv("IJIM_DBG_CE") ? 1 : 0;
    return cew_dbg && cew_n < CEW_CAP;
}
#define CEW(...) do { if (cew_on()) { cew_n++; \
        fprintf(stderr, "[cew] "); fprintf(stderr, __VA_ARGS__); \
        fputc('\n', stderr); } } while (0)

void ijim_devwin_mi_raise(unsigned src)
{
    if (src <= 5u && g_mi_enabled) {
        uint32_t before_r = MI.line;
        int was = (MI.line >> src) & 1u;
        MI.line |= (1u << src);  /* mi.cpp:19-28     */
        ic15_note_edge(src, 1, !was);   /* [ic15] re-raise of a held line is
                                         * recorded as an EDGE-LESS assert: the
                                         * level stays up, no new event fired. */
        CEW("MI-RAISE line=%u eff=%d pre=0x%02X post=0x%02X tick=%llu",
            src, !was, before_r, MI.line,
            (unsigned long long)now_tick());
        /* [interruptLevelBX] CITED completion of ares n64/mi/mi.cpp:21-32:
         * raise() TERMINATES in poll(), so the masked level reaches the CPU's
         * pending input AT the asserting access itself -- including asserts made
         * mid-step inside device bodies reached through MMIO visits (the
         * ai_lazy_retire promotion raise at :~2420 is the measured in-horizon
         * instance). Before this wave such raises waited for composition until
         * the next scheduler-boundary fold in sync_mi_lines, i.e. Cause.IP was
         * composed from whatever the boundary happened to see -- the edge-vs-
         * level posture BW262 §6 named. Firing here unconditionally mirrors
         * ares polling even for a re-raise of an already-lit line: the fold is
         * pure over live state, so held re-calls add zero phantom edges. */
        if (g_mi_poll_ip_cb) g_mi_poll_ip_cb(src);
    }
}
void ijim_devwin_mi_lower(unsigned src)
{
    if (src <= 5u && g_mi_enabled) {
        uint32_t before = MI.line;
        MI.line &= ~(1u << src); /* mi.cpp:30-46     */
        ic15_note_edge(src, 0, before != MI.line);   /* [ic15] */
        CEW("MI-LOWER line=%u eff=%d pre=0x%02X post=0x%02X tick=%llu",
            src, before != MI.line, before, MI.line,
            (unsigned long long)now_tick());
        /* [rs14]->[interruptLevelBX] Fire at EVERY lowering access, effective
         * or not, mirroring ares mi.cpp:34-44 lower()'s unconditional poll();
         * the fold is pure over live state so a lower-on-lowered recomputes the
         * same value. The observer drops/recomputes the shared Cause.IP term. */
        if (g_mi_poll_ip_cb) g_mi_poll_ip_cb(src);
    }
}

#define MI_IRQ_ALL 0x3Fu   /* SP=0 SI=1 AI=2 VI=3 PI=4 DP=5 (mi.hpp IRQ enum) */

static void mi_poweron(void)
{
    MI.repeat_length = 0; MI.repeat_mode = 0;
    MI.ebus_test_mode = 0; MI.rdram_register_select = 0;
    MI.line = MI_IRQ_ALL;      /* mi.hpp Interrupt::line = 1 for all six lines */
    MI.mask = 0u;              /* Interrupt::mask default 0                    */
}

static ijim_devwin_rc_t mi_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0xfu) >> 2;      /* mi/io.cpp:2                       */
    switch (idx) {
    case 0:                                /* MI_MODE (io.cpp:5-10)             */
        *out = (MI.repeat_length & 0x7Fu) | ((MI.repeat_mode & 1u) << 7) |
               ((MI.ebus_test_mode & 1u) << 8) |
               ((MI.rdram_register_select & 1u) << 9);
        return IJIM_DEVWIN_OK;
    case 1:                                /* MI_VERSION (io.cpp:12-17)         */
        return IJIM_DEVWIN_DENY_MISSING_INPUT; /* revision bytes unpossessed    */
    case 2: *out = MI.line & MI_IRQ_ALL;   /* MI_INTR  (io.cpp:19-27)           */
        CEW("MI-INTR-RD val=0x%02X mask=0x%02X tick=%llu", *out, MI.mask,
            (unsigned long long)now_tick());
        return IJIM_DEVWIN_OK;
    case 3: *out = MI.mask & MI_IRQ_ALL;   /* MI_INTR_MASK (io.cpp:29-36)       */
        /* NOT witnessed: the boot-era island polls this register every 2
         * ticks (~4k times pre-window) and starved the capped stderr ledger
         * of death-window coverage (CE_A disclosure); mask state prints with
         * every MI-INTR-RD line instead. */
        return IJIM_DEVWIN_OK;
    default: return IJIM_DEVWIN_DENY_UNKNOWN_REG; /* io.cpp has no other case   */
    }
}

/* One bit pair per line: even bit clears, odd bit sets (mi/io.cpp:63-81). */
static void mi_bitpair(uint32_t *field, uint32_t v, unsigned bit, unsigned line)
{
    if (v & (1u << bit))       *field &= ~(1u << line);
    else if (v & (1u << (bit + 1))) *field |= (1u << line);
}

static ijim_devwin_rc_t mi_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0xfu) >> 2;      /* mi/io.cpp:40                      */
    switch (idx) {
    case 0:                                /* MI_MODE (io.cpp:46-58)            */
        MI.repeat_length = v & 0x7Fu;
        if (v & (1u << 7))  MI.repeat_mode = 0;
        if (v & (1u << 8))  MI.repeat_mode = 1;
        if (v & (1u << 9))  MI.ebus_test_mode = 0;
        if (v & (1u << 10)) MI.ebus_test_mode = 1;
        /* [ic15] DEFECT-3b REPAIR: this cleared 0x10 == MI IRQ enum bit 4 ==
         * the PI LINE, while ares n64/mi/io.cpp:56 lowers MI::IRQ::DP, which is
         * enum bit 5 (n64/mi/mi.hpp:24 {SP,SI,AI,VI,PI,DP}). A raw MI.line edit
         * also bypassed the ack->Cause.IP coupling and its telemetry. Now routed
         * through the ONE lowering entry point, so MI_MODE bit11 (the ROM's dp
         * handler store at ~/opt/ultralib/src/os/exceptasm.s:835 writing
         * MI_INIT_MODE_REG) acknowledges the DP phantom power-on line correctly
         * and stops re-raising Cause.IP2 through it. */
        if (v & (1u << 11)) ijim_devwin_mi_lower(IJIM_DEVWIN_MI_DP);
        if (v & (1u << 12)) MI.rdram_register_select = 0;
        if (v & (1u << 13)) MI.rdram_register_select = 1;
        CEW("MI-MODE-WR v=0x%08X line=0x%02X tick=%llu", v, MI.line,
            (unsigned long long)now_tick());
        return IJIM_DEVWIN_OK;
    case 1: return IJIM_DEVWIN_OK;         /* MI_VERSION read-only (io.cpp:60)  */
    case 2: return IJIM_DEVWIN_OK;         /* MI_INTR   read-only (io.cpp:61-62)*/
    case 3: {                              /* MI_INTR_MASK (io.cpp:63-81)      */
        uint32_t pre = MI.mask;            /* [ig21] write-history witness      */
        mi_bitpair(&MI.mask, v, 0, 0);     /* SP                            :63 */
        mi_bitpair(&MI.mask, v, 2, 1);     /* SI                                  */
        mi_bitpair(&MI.mask, v, 4, 2);     /* AI                                  */
        mi_bitpair(&MI.mask, v, 6, 3);     /* VI                                  */
        mi_bitpair(&MI.mask, v, 8, 4);     /* PI                                  */
        mi_bitpair(&MI.mask, v, 10, 5);    /* DP                              :80 */
        if (g_mi_mask_obs_cb) g_mi_mask_obs_cb(pre, MI.mask, v);   /* [ig21]    */
        /* [interruptLevelBX] ares n64/mi/io.cpp:83: the MI_INTR_MASK writeWord
         * branch ends in poll(). A line that was masked OUT when its device
         * completed must reach the CPU pending input on the SAME store that
         * opens its gate -- level&mask is re-ORed live, never left stale until
         * some later boundary. Sentinel src 0xFFu = "mask mutation, no single
         * line"; the fold consumes only the fact of a poll point. */
        if (g_mi_poll_ip_cb) g_mi_poll_ip_cb(0xFFu);
        return IJIM_DEVWIN_OK;
    }
    default: return IJIM_DEVWIN_DENY_UNKNOWN_REG;
    }
}

/* ============================== RI ========================================
 * FIRMWARE/HLE BOOT-EFFECT ACCEPTANCE WINDOW (lane bootStageSeedS8).
 * Window 0x0470_0000, decode index=(addr&0x1f)>>2 -> exactly 8 registers
 * (ares n64/ri/io.cpp:2 readWord, :54 writeWord). Power-on io={} CITED from
 * ares n64/ri/ri.cpp:20-25 (RI::power: `io = {}; refreshWarned = 0;`).
 * WHY THIS WINDOW IS MODELLED NOW (owner-authorized decision): the console
 * boot chain's RDRAM-sizing stage — the true author of the PA 0x318 memsize
 * slot consumed by thread_entry_loop_11 (heapSeedWriterS7 receipt: cart blob
 * store `sw $s6,0x18(0xA0000300)` at file[0x39C]) — programs this register
 * block as its FIRST act: decoded listing ipl2_listing.txt shows writes at
 * offsets +0x04<=0x40 (file[0x94]), +0x08<=0 (file[0xAC]), +0x0C<=0x14
 * (file[0xB4]), +0x00<=0 (file[0xB8]), +0x00<=0xE (file[0xD4]) and
 * +0x10<=(0x63634|size-field) followed by a READ-BACK lw (files[0x380/0x384]).
 * These are GENUINE hardware-boundary registers, so accepting them here is
 * window modeling WITH CITATION — never arbitrary-RAM widening. Like MI there
 * are deliberately NO ijim_devwin_reg_table() rows (§1 contract vs default-OFF);
 * citations live verbatim here. Semantics = pure latch round-trip per
 * ri/io.cpp:57-99 (full-word stores into mode/config/select/refresh/latency;
 * idx2 RI_CURRENT_LOAD latches data + currentLoaded=1 and its READ answers the
 * COMPOSED word {bit0=error.bit0, bit1=1, bit2=1, bit3=mode.bit3,
 * bit4=select.bit4} per io.cpp:15-22 "write-only; unintended read returns
 * mixed bits"; idx6 WRITE CLEARS error (:88-91); idx7 WRITE FORCES bankStatus
 * =0x00ff (:93-96)). No timing side effects are modeled: ares' only consumers
 * of these fields are internal RDRAM-refresh/CPC logic (n64/rdram tree), which
 * we do not run; nothing here fakes device activity.
 */

void ijim_devwin_enable_ri(void) { g_ri_enabled = 1; }
int  ijim_devwin_ri_enabled(void) { return g_ri_enabled; }

static ijim_devwin_rc_t ri_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x1fu) >> 2;      /* ares ri/io.cpp:2                */
    switch (idx) {
    case 0: *out = RI.mode;         break;  /* RI_MODE        io.cpp:5-8       */
    case 1: *out = RI.config;       break;  /* RI_CONFIG      io.cpp:10-13     */
    case 2:                                /* RI_CURRENT_LOAD composed read
         * ares ri/io.cpp:15-22: bit(0)=error.bit(0), bit(1)=1, bit(2)=1,
         * bit(3)=mode.bit(3), bit(4)=select.bit(4).                     */
        *out = (RI.error & 1u) | (1u << 1) | (1u << 2) |
               ((RI.mode & 0x8u) ? (1u << 3) : 0u) |
               ((RI.select & 0x10u) ? (1u << 4) : 0u);
        break;
    case 3: *out = RI.select;       break;  /* RI_SELECT      io.cpp:24-27     */
    case 4: *out = RI.refresh;      break;  /* RI_REFRESH     io.cpp:29-32     */
    case 5: *out = RI.latency;      break;  /* RI_LATENCY     io.cpp:34-37     */
    case 6: *out = RI.error;        break;  /* RI_ERROR       io.cpp:39-42     */
    case 7: *out = RI.bank_status;  break;  /* RI_BANK_STATUS io.cpp:44-47     */
    default: *out = 0;              break;  /* masked decode cannot reach      */
    }
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t ri_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x1fu) >> 2;      /* ares ri/io.cpp:54               */
    switch (idx) {
    case 0: RI.mode = v;       return IJIM_DEVWIN_OK;   /* io.cpp:57-60        */
    case 1: RI.config = v;     return IJIM_DEVWIN_OK;   /* io.cpp:62-65        */
    case 2:                                        /* RI_CURRENT_LOAD arm
         * io.cpp:67-71 latches currentLoad + currentLoaded=1. ares' further
         * use of these fields is INTERNAL RDRAM CPC logic we do not run
         * (declared unmodeled); the latch itself answers faithfully.        */
        RI.current_load = v; RI.current_loaded = 1;
        return IJIM_DEVWIN_OK;
    case 3: RI.select = v;     return IJIM_DEVWIN_OK;   /* io.cpp:73-76        */
    case 4: RI.refresh = v;    return IJIM_DEVWIN_OK;   /* io.cpp:78-81        */
    case 5: RI.latency = v;    return IJIM_DEVWIN_OK;   /* io.cpp:83-86        */
    case 6: RI.error = 0;      return IJIM_DEVWIN_OK;   /* write CLEARS :88-91 */
    case 7: RI.bank_status = 0xFFu; return IJIM_DEVWIN_OK; /* forces 0xff :93-96 */
    default: return IJIM_DEVWIN_OK;                     /* unreachable          */
    }
}

/* ============================ RSP interface ===============================
 * Ares owns 0x0400_0000..0x0407_FFFF as ONE device whose readWord splits at
 * 0x0403_FFFF (rsp.hpp:2-6): below = DMEM/IMEM, above = SP_* ioRead with
 * index=(addr&0x1f)>>2 (rsp/io.cpp:11). The 0x0408_0000 status port splits
 * SP_PC_REG/SP_IBIST (rsp/io.cpp:172+).
 * Power-on (rsp.cpp:121-139): dma={}, semaphore=0, halted=1, broken=0,
 * full=0, singleStep=0, interruptOnBreak=0, signals=0, pc=0, dmem/imem
 * fill()=0xFF.
 */
static ijim_devwin_rc_t rsp_mem_read(uint32_t phys, uint32_t *out)
{
    /* ares rsp.hpp:2-6: (address & 0x1000) selects imem, else dmem; each
     * array is 0x1000 bytes so the effective index is address & 0xFFF. */
    uint32_t a = phys & 0x0FFFu;
    *out = (phys & 0x1000u) ? load32(&RS.imem[a]) : load32(&RS.dmem[a]);
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t rsp_mem_write(uint32_t phys, uint32_t v)
{
    uint32_t a = phys & 0x0FFFu;
    if (phys & 0x1000u) store32(&RS.imem[a], v);
    else                store32(&RS.dmem[a], v);
    /* ares rsp.hpp:44 also invalidates the RSP recompiler for imem writes —
     * we run no RSP, so there is nothing to invalidate (declared). */
    return IJIM_DEVWIN_OK;
}

/* [rspGoM205] DEVICE-MODEL CURE WAVE: when an embedded RSP executor is ARMED
 * (link-time presence + runtime arming, same WEAK-SYMBOL discipline as the
 * exec_mem takeover seam in src/exec_core/ijim_exec_mem.c:95-106), this decode
 * derives its live SP_* bits from REAL ENGINE STATE instead of answering the
 * frozen-latch {} view: dma.current words (ares n64/rsp/io.cpp:14-30),
 * SP_STATUS bits2/3/4 = dma.busy.any()/dma.full.any()/status.full
 * (io.cpp:35-37), SP_DMA_FULL/SP_DMA_BUSY (.any(), io.cpp:51-59). The engine
 * accessors mutate NOTHING (idempotence law shared with
 * ijim_rspexec_cycles_to_dma_idle). UNARMED (every standalone suite, every
 * historical boot shape): symbols resolve NULL and the documented CONSERVATIVE
 * answer stays — dma={} + status.full=0, which IS the cited power-on truth
 * (ares rsp.cpp:125 dma={}, rsp.cpp:132 status.full=0; grep receipt over the
 * pinned tree shows no other reachable setter for status.full). Declared
 * consequence: post-arm witness records now carry the composed device truth,
 * so era literals move (DECLARED pin-mover wave, docs/rspGoM_status.md). */
__attribute__((weak)) extern int ijim_rspexec_is_armed(void);
__attribute__((weak)) extern uint32_t ijim_rspexec_dma_busy(void);
__attribute__((weak)) extern uint32_t ijim_rspexec_dma_full(void);
__attribute__((weak)) extern uint32_t ijim_rspexec_status_full(void);
/* [rspLatencyY217] catch-all visitor for the measured RSP completion-answer
 * latency law (see ijim_rspexec_core.c DEVWIN_RSP_DONE_LATENCY_TICKS +
 * docs/rspLatencyY217_step0_2026-11-24.md): guarantees a pending answer edge
 * can never be stranded by RSP-window silence — ANY device-bus visit flushes
 * expired edges, the same coarse-boundary posture as ai/pi/si_lazy_retire. */
__attribute__((weak)) extern void ijim_rspexec_lazy_retire(void);
__attribute__((weak)) extern void ijim_rspexec_dma_current_triplet(
    uint32_t *w_pbus, uint32_t *w_dram, uint32_t *w_len);

static int rspgo_engine_live(void)
{
    return ijim_rspexec_is_armed && ijim_rspexec_dma_busy &&
           ijim_rspexec_dma_full && ijim_rspexec_status_full &&
           ijim_rspexec_dma_current_triplet && ijim_rspexec_is_armed();
}

static ijim_devwin_rc_t rsp_io_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x1fu) >> 2; /* ares rsp/io.cpp:11 */
    int live = rspgo_engine_live();    /* [rspGoM205] see weak-extern block  */
    uint32_t w_pbus = 0, w_dram = 0, w_len = 0;
    if (live) ijim_rspexec_dma_current_triplet(&w_pbus, &w_dram, &w_len);
    switch (idx) {
    case 0: *out = live ? w_pbus : 0u; break; /* SP_PBUS_ADDRESS read =
                                  dma.current (rsp/io.cpp:14-17); dma={} at
                                  power-on (rsp.cpp:125), engine view when
                                  armed ([rspGoM205]). */
    case 1: *out = live ? w_dram : 0u; break; /* SP_DRAM_ADDRESS (:19-21)    */
    case 2: case 3: *out = live ? w_len : 0u; break; /* SP_READ/WRITE_LENGTH
                                  read dma.current length/count/skip
                                  (rsp/io.cpp:23-30)                          */
    case 4:                                                        /* SP_STATUS
        * ares rsp/io.cpp:32-49: bit0 halted, bit1 broken, bit2 dma.busy.any,
        * bit3 dma.full.any, bit4 status.full, bit5 singleStep,
        * bit6 interruptOnBreak, bits7-14 signal[0..7]. [rspGoM205]: bits2/3
        * come from the ENGINE's live dma state when armed (dma.cpp:14-22/
        * :64-72 lifecycle); unarmed they keep the cited {} law. bit4 rides
        * RX_ST.full (pinned setter set = power-on only, rsp.cpp:132). */
        *out = (RS.halted & 1u) | ((RS.broken & 1u) << 1) |
               ((RS.single_step & 1u) << 5) |
               ((RS.interrupt_on_break & 1u) << 6);
        if (live) {
            if (ijim_rspexec_dma_busy()) *out |= 1u << 2;   /* io.cpp:35     */
            if (ijim_rspexec_dma_full()) *out |= 1u << 3;   /* io.cpp:36     */
            if (ijim_rspexec_status_full()) *out |= 1u << 4;/* io.cpp:37     */
        }
        for (int i = 0; i < 8; i++)
            *out |= (RS.signal[i] & 1u) << (7 + i);
        break;
    case 5: *out = (live && ijim_rspexec_dma_full()) ? 1u : 0u;
                                           break; /* SP_DMA_FULL (.any(),
                                           io.cpp:51-53; {} law unarmed)     */
    case 6: *out = (live && ijim_rspexec_dma_busy()) ? 1u : 0u;
                                           break; /* SP_DMA_BUSY (:55-57)    */
    case 7:                                                        /* SP_SEMAPHORE
        * ares rsp/io.cpp:59-65: return status.semaphore, THEN set it to 1. */
        *out = RS.semaphore & 1u;
        RS.semaphore = 1;
        break;
    default: return IJIM_DEVWIN_DENY_UNKNOWN_REG; /* only 8 indices exist     */
    }
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t rsp_io_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x1fu) >> 2;
    switch (idx) {
    case 0:                                                        /* PBUS addr
        * ares rsp/io.cpp:88-92: dma.pending.pbusAddress bits3-11 + region.
        * Pure pending latch (invisible to reads, which show dma.current, but
        * it is the cited state transition; harmless to keep). */
        RS.pend_pbus = v;
        return IJIM_DEVWIN_OK;
    case 1: RS.pend_dram = v & 0x00FFFFF8u;                    /* io.cpp:94-96 */
        up487_latch(0u, v, RS.pend_dram);  /* [winRspLatchUP487] _DBG census   */
        return IJIM_DEVWIN_OK;
    case 2: case 3:
        /* SP_READ/WRITE_LENGTH: ares rsp/io.cpp:98-118 latches pending fields,
         * sets dma.full.read/write and calls dmaTransferStart -> the RSP-side
         * DMA engine moves bytes between RDRAM and RSP memory and FINISHES by
         * raising status bits + MI. Running it = executing the RSP data path.
         * FENCE: REFUSE the whole write with the named RSP-EXEC code (we do
         * not latch dma.full, because a half-armed engine whose full flag a
         * spin could test would be indistinguishable from a fabricated
         * completion). */
        return IJIM_DEVWIN_DENY_RSP_EXEC;
    case 4: {                                                       /* SP_STATUS
        * ares rsp/io.cpp:120-155 set/reset pair law:
        *   bit0&&!bit1 -> halted=0  (RESUME request -> FENCE below)
        *   bit1&&!bit0 -> halted=1
        *   bit2        -> broken=0
        *   bit3/4 pair -> mi.lower/raise(MI::IRQ::SP)  (MI line: declared)
        *   bit5/6 pair -> singleStep 0/1
        *   bit7/8 pair -> interruptOnBreak 0/1
        *   bits 9..24  -> signal[0..7] reset/set pairs                       */
        if ((v & 0x1u) && !(v & 0x2u)) {
            /* clearing halt = asking the RSP to RUN: named refusal; we apply
             * NONE of the bitfield writes for this access (ares stores after
             * deciding; an execution-triggered access cannot be partially
             * honored without risking a fake-run observable). [rspGoM205]
             * ROUTING CONTRACT: this bucket is exactly what the armed embedded
             * executor consumes as a REAL launch — ijim_rspexec_window_write32
             * (core.c "THE bucket" arm) applies the COMPLETE io.cpp:120-147
             * pair law once, INCLUDING the :125-126 MI line pair, and serves
             * the epoch (halt-clear -> RUNNING service point). Unarmed boots
             * keep this named refusal unchanged (declared all-or-nothing). */
            return IJIM_DEVWIN_DENY_RSP_EXEC;
        }
        if ((v & 0x2u) && !(v & 0x1u)) RS.halted = 1;
        if (v & 0x4u) RS.broken = 0;
        /* [ic15] DEFECT-3a REPAIR (was "declared UNMODELED, counted"): ares
         * n64/rsp/io.cpp:125-126 makes THIS write the acknowledge path of the SP
         * interrupt line: bit3&&!bit4 lowers MI::IRQ::SP, bit4&&!bit3 raises it.
         * Ares powers every MI line up ASSERTED (n64/mi/mi.hpp Interrupt{line=1};
         * mi.cpp power()), so the SP phantom line is only ever removable through
         * exactly this store -- libultra's RCP dispatcher performs
         * `li t1,(SP_CLR_INTR|SP_CLR_SIG3); sw t1,PHYS_TO_K1(SP_STATUS_REG)`
         * (~/opt/ultralib/src/os/exceptasm.s:700-703; PR/rcp.h SP_CLR_INTR=(1<<3),
         * SP_CLR_SIG3=(1<<15)). Leaving the pair unmodelled made that phantom
         * line permanently unacknowledgeable, so Cause.IP re-latched at every
         * architectural boundary. Pure device-state coupling: no RSP execution is
         * implied, faked, or required. */
        if (((v >> 3) & 1u) && !((v >> 4) & 1u)) ijim_devwin_mi_lower(IJIM_DEVWIN_MI_SP);
        if (((v >> 4) & 1u) && !((v >> 3) & 1u)) ijim_devwin_mi_raise(IJIM_DEVWIN_MI_SP);
        if (v & 0x20u) RS.single_step = 0;
        if (v & 0x40u) RS.single_step = 1;
        if (v & 0x80u) RS.interrupt_on_break = 0;
        if (v & 0x100u) RS.interrupt_on_break = 1;
        for (int i = 0; i < 8; i++) {
            uint32_t rst = 1u << (9 + 2 * i), set = 1u << (10 + 2 * i);
            if ((v & rst) && !(v & set)) RS.signal[i] = 0;
            if ((v & set) && !(v & rst)) RS.signal[i] = 1;
        }
        return IJIM_DEVWIN_OK;
    }
    case 5: return IJIM_DEVWIN_DENY_READONLY; /* SP_DMA_FULL (io.cpp:157-158)  */
    case 6: return IJIM_DEVWIN_DENY_READONLY; /* SP_DMA_BUSY (io.cpp:160-161)  */
    case 7: RS.semaphore = 0; return IJIM_DEVWIN_OK; /* io.cpp:163-165         */
    default: return IJIM_DEVWIN_DENY_UNKNOWN_REG;
    }
}

/* 0x0408_0000 status port (ares rsp/io.cpp:170-200). */
static ijim_devwin_rc_t rsp_status_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x1fu) >> 2;
    switch (idx) {
    case 0:                                                        /* SP_PC_REG
        * ares rsp/io.cpp:176-183: if (halted) data = ipu.pc else random().
        * A running RSP's PC is unknowable in the cited contract -> REFUSE
        * (UNMODELED-STATE) rather than invent one. */
        if (!RS.halted) return IJIM_DEVWIN_DENY_UNMODELED_STATE;
        *out = RS.pc;
        return IJIM_DEVWIN_OK;
    case 1: *out = 0; return IJIM_DEVWIN_OK; /* SP_IBIST empty case (:185-186) */
    default: *out = 0; return IJIM_DEVWIN_OK; /* unhandled n32 default = 0     */
    }
}

static ijim_devwin_rc_t rsp_status_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x1fu) >> 2;
    switch (idx) {
    case 0: RS.pc = v & 0x00000FFCu; return IJIM_DEVWIN_OK; /* ipu.pc = data &
        ~3 over bits 0-11 (ares rsp/io.cpp:192-195; branch.setPc is RSP-
        internal, declared) */
    case 1: return IJIM_DEVWIN_OK;  /* SP_IBIST empty case (:197-198)          */
    default: return IJIM_DEVWIN_OK; /* unhandled no-op                         */
    }
}

/* ============================== AI ========================================
 * intrEnableS13 [ie13] OPT-IN Audio Interface register block, base PA
 * 0x04500000 (ares memory/bus.hpp window). DEFAULT-OFF keeps every legacy
 * suite's DENY-WINDOW-UNMODELED pin intact (tests/dev_window/
 * test_devwin_registers.c asserts it at :216-220). Engaged by the FULL-ROM
 * composition root because the ROM's own MI-line walk inside
 * os_interrupt_handler_entry ACKs the power-on-pending AI line with a genuine
 * AI_STATUS store (emitted @0x4003CA40 `sw $t1(=1), 0xC($at)` after
 * `lui $at,0xA450`) — refusing that hardware-boundary write halts the boot AT
 * the first interrupt teardown, which is exactly what leg_smoke1 measured.
 * Law transcription of cited ares n64/ai/io.cpp: readWord :1-33, writeWord
 * :35-97; decode idx=(addr&0x1f)>>2. [aiDrainC195] CURE (per docs/
 * bootSilenceA193_impl_2026-11-23.md §6): the previously-declared missing DMA
 * drain/sample-promotion (bootSilenceA root cause: nothing cleared count/
 * length => busy bits stuck after 2 arms => MI.AI never completed => MusyX
 * pump + gfx-kick feeder starved) is now modelled by ai_lazy_retire() below,
 * mirroring ares n64/ai/ai.cpp sample() SEMANTICS (file:lines inline there).
 * STILL DECLARABLY UNMODELED and staying so: the DAC OUTPUT STREAM itself
 * (ai.cpp:28-33 main() loop feeding Node::Audio::Stream, dac.left/right decay
 * :59-64) — there is no host audio sink and inventing sample content would be
 * Rung-3 fabrication; we model ONLY the register-visible consequence of the
 * drain (dmaLength[0] countdown, slot promotion, MI.AI edge), never any byte
 * value: sample bytes live exclusively in guest-authored RDRAM and this model
 * NEVER reads them (zero-fabrication boundary, cf. l2_substrate/ai.h law). */
void ijim_devwin_enable_ai(void) { g_ai_enabled = 1; }
int  ijim_devwin_ai_enabled(void) { return g_ai_enabled; }

/* [musyxLockMC382 _DBG AIMC] OBSERVE-ONLY AI window write ledger + state
 * snapshot for the pending-audio-DMA lockout diagnosis. No register semantic
 * is altered; every line lands on stderr through main.c's readout. Ledger:
 * every writeWord on the AI window while armed (tick, io-decode idx, data),
 * first AI_LEDGER_FIRST_KEEP rows plus a rolling last AI_LEDGER_KEEP tail. */
#define AI_LEDGER_KEEP        256u
#define AI_LEDGER_FIRST_KEEP   64u
typedef struct { uint64_t tick; uint32_t idx; uint32_t data; } ai_wrow_t;
static int      g_ai_ledger_on;
static uint64_t g_ai_writes_total;
static ai_wrow_t g_ai_w_first[AI_LEDGER_FIRST_KEEP];
static ai_wrow_t g_ai_w_ring[AI_LEDGER_KEEP];
static uint32_t  g_ai_w_ring_n;

void ijim_devwin_ai_ledger_enable(void) { g_ai_ledger_on = 1; }

static void ai_ledger_note(uint32_t idx, uint32_t data)
{
    if (!g_ai_ledger_on) return;
    ai_wrow_t r = { now_tick(), idx, data };
    if (g_ai_writes_total < AI_LEDGER_FIRST_KEEP)
        g_ai_w_first[g_ai_writes_total] = r;
    g_ai_w_ring[g_ai_w_ring_n] = r;
    g_ai_w_ring_n = (g_ai_w_ring_n + 1u) % AI_LEDGER_KEEP;
    g_ai_writes_total++;
}

uint64_t ijim_devwin_ai_ledger_rows(void) { return g_ai_writes_total; }

int ijim_devwin_ai_ledger_get(uint64_t i, uint64_t *tick,
                              uint32_t *idx, uint32_t *data)
{
    ai_wrow_t *r = NULL;
    if (!g_ai_ledger_on) return -1;
    if (i < AI_LEDGER_FIRST_KEEP) {
        if (i >= g_ai_writes_total) return -1;
        r = &g_ai_w_first[i];
    } else {
        /* tail rows: the LAST AI_LEDGER_KEEP writes, oldest first */
        uint64_t tail_n = (g_ai_writes_total > AI_LEDGER_KEEP)
                          ? AI_LEDGER_KEEP : g_ai_writes_total;
        uint64_t k = i - g_ai_writes_total + tail_n;
        if (k >= tail_n) return -1;
        uint64_t start = (g_ai_writes_total > AI_LEDGER_KEEP)
                         ? g_ai_w_ring_n : 0u;   /* ring next-write == oldest */
        r = &g_ai_w_ring[(start + k) % AI_LEDGER_KEEP];
    }
    *tick = r->tick; *idx = r->idx; *data = r->data;
    return 0;
}

/* Read-only final-state snapshot (observability law next to
 * ijim_devwin_ai_completions below). */
void ijim_devwin_ai_snap(uint32_t *length0, uint32_t *length1, uint32_t *count,
                         uint32_t *enable, uint32_t *dac_rate, uint32_t *carry,
                         uint64_t *promotions, uint64_t *retires,
                         uint64_t *first_complete)
{
    if (length0)      *length0      = AI.length[0];
    if (length1)      *length1      = AI.length[1];
    if (count)        *count        = AI.count;
    if (enable)       *enable       = AI.enable;
    if (dac_rate)     *dac_rate     = AI.dac_rate;
    if (carry)        *carry        = AI.carry_ticks;
    if (promotions)   *promotions   = AI.promotions;
    if (retires)      *retires      = AI.retires_last;
    if (first_complete) *first_complete = AI.first_complete_tick;
}

/* ---- [aiDrainC195] DMA drain / slot-promotion machine --------------------
 * Cycle->tick conversion stance FOR THIS BLOCK ([aiCadenceH199], replaces the
 * former IDENTITY ride on :47-53 TODO(DEVWIN-RCP-TIMING)): MEASURED 4:1 ratio.
 * Retail ground truth measured FROM DATA (retail R2 AI-arm corpus, kind=3
 * LENGTH-write arms stamped ares effectiveCount()>>1 domain = CP0
 * Count exposed view): steady inter-arm mean 408,166 +/- 865 (n=43), median
 * 0.5208 of the retail frame period -> half-frame slot cadence CONFIRMED.
 * Artifact paths + derivation table live in docs/aiCadenceH_status.md STEP-0
 * (kept out of this CAPPROV-scanned tree per capture-root law).
 * Our ticks are pinned 1:1 to that same counter domain by the banked cpEpochL
 * law (exec_core/ijim_exec_cp0.h:56-104: absolute immediate 23,437,500 ==
 * 500 ms @ 46.875 MHz; epoch origin read from c0probe effectiveCount>>1).
 * ares' dac.period numerator system.frequency()=93'750'000*2 (system.hpp:37)
 * lives in the 187.5 MHz device-cycle domain = 4x the 46.875 MHz counter/tick
 * domain, so period_ticks = (frequency()/4)/dac.frequency predicts slot-0x300
 * lifetime 408,192 tick-units vs measured 408,166 (-0.006%); the old identity
 * ride ran EXACTLY 4.000x slow (1,632,768-tick retirements, aiDrainC TOP_RISK).
 * Reference cadence math mirrored EXACTLY (no invented timing):
 *   io.cpp:61  dac.frequency = max(1, system.videoFrequency()/(io.dacRate+1))
 *   io.cpp:62  dac.period    = system.frequency()/dac.frequency   (clocks)
 *   ai.cpp:30  step(dac.period); ai.cpp:38-48 one Word (4B) consumed per period
 *   system.hpp:37 frequency=93'750'000*2 ; system.cpp:101 NTSC videoFreq=48'681'818
 * ares advances dmaAddress[0] alongside each read (ai.cpp:39-45) because it
 * samples real bytes; our model consumes NO bytes, so address advancement has
 * ZERO observable surface here (every non-STATUS AI read returns the
 * dmaLength[0] mirror per io.cpp:5-8) and is intentionally omitted.          */
#define DEVWIN_AI_SYSTEM_HZ      187500000u /* ares n64/system/system.hpp:37   */
#define DEVWIN_AI_VIDEO_NTSC_HZ   48681818u /* ares n64/system/system.cpp:101  */
#define DEVWIN_AI_SAMPLE_BYTES         4u   /* ares n64/ai/ai.cpp:44,46 (+4/-4) */
/* [aiCadenceH199] MEASURED cycles->ticks factor for THIS block's dac.period:
 * ares' device-cycle domain (system.frequency()=93'750'000*2, system.hpp:37)
 * ÷ our SIMULATED-TICK domain, which cpEpochL pins 1:1 to the CP0 Count view
 * (R4300 counts at CPU/2 = 46.875 MHz; ijim_exec_cp0.h:56-104). Ratio 4 was
 * NOT assumed: retail R2 measured AI-arm mean interval 408,166 matches this
 * law's prediction 408,192 (-0.006%) where identity rode 4.000x slow.       */
#define DEVWIN_AI_CYCLES_PER_TICK        4u /* derivation: docs/aiCadenceH_status.md STEP-0 */
/* stderr ledger bound ([devwin] lines ride STDERR = OUTSIDE the hashed stdout
 * stream by design, contDevA161 banner precedent): every retirement prints
 * until this ordinal, then silence (state keeps advancing regardless).        */
#define AI_LEDGER_CAP_PRINTS           128ull
/* [aiVoicePumpAV545] _DBG widening (default-off IJIM_DBG_AV545): when armed,
 * the promote/retire ledger prints run to a far higher cap and TWO event
 * kinds that are permanently silent today (raise-on-enqueue, ack-lower) gain
 * rows, so a teardown-window audit can reconstruct the FULL AI completion
 * timeline instead of its first 128 ordinals. Rows are STDERR-only; the
 * hashed stdout stream is byte-inert under both postures (proven per-leg via
 * XNORM equality). Counters below compile UNCONDITIONALLY (two u64 ++ on
 * paths that already exist; no new branches in the default posture beyond
 * the existing switch arms).                                                   */
#define AV545_LEDGER_CAP_PRINTS       8192ull
static int av545_dbg(void)
{
    static int v = -1;
    if (v < 0) v = getenv("IJIM_DBG_AV545") ? 1 : 0;
    return v;
}
/* [av545-counters] accepted-enqueues-into-empty-FIFO (the io.cpp:40 raise SITE
 * pre-cure; under the [AV545 CURE] silicon posture these now arm SILENTLY and
 * get paid at their own end-of-transfer instead) + STATUS ack lowers, counted
 * always (read at readout for the census summary; zero behavior).            */
static uint64_t g_av545_enq_arms;
static uint64_t g_av545_len_stores;   /* every ACCEPTED AI_LENGTH arm (depth 1|2) */
static uint64_t g_av545_lowers;

static uint32_t g_ai_cached_dac_rate = 0xFFFFFFFFu;
static uint32_t g_ai_cached_period   = 1u;

static inline uint32_t ai_dac_period_ticks(void)
{
    /* ares io.cpp:61-62 with [aiCadenceH199] tick-domain numerator: the
     * frequency() numerator is divided by the MEASURED DEVWIN_AI_CYCLES_PER_TICK
     * before division by dac.frequency; dac_rate is the masked latch of idx4
     * write. At guest DACRATE=0x89F -> freq=22,047 Hz -> period=2,126 ticks
     * (identity stance had 8,504 = exactly 4.000x slow vs retail R2 cadence). */
    if (__builtin_expect(AI.dac_rate == g_ai_cached_dac_rate, 1))
        return g_ai_cached_period;
    uint32_t freq = DEVWIN_AI_VIDEO_NTSC_HZ / (AI.dac_rate + 1u);
    if (freq < 1u) freq = 1u;                 /* ares max(1, ...)              */
    uint64_t p = (uint64_t)(DEVWIN_AI_SYSTEM_HZ / DEVWIN_AI_CYCLES_PER_TICK)
                 / (uint64_t)freq;            /* 46,875,000 tick-units/sec     */
    g_ai_cached_dac_rate = AI.dac_rate;
    g_ai_cached_period   = p < 1u ? 1u : (uint32_t)p;
    return g_ai_cached_period;
}

/* ---- [audioOutputSinkCureAOSC827] host PCM sink observer ------------------
 * See ijim_devwin.h contract. Registration stores ONE function pointer and
 * nothing else; until then every tap site costs one NULL branch. The feed
 * call sites sit AFTER all timing/register mutations of their retire step,
 * so the guest-visible completion cadence (ai_lazy_retire raise law,
 * [AV545] silicon end-of-transfer semantics) is bit-for-bit untouched.     */
static ijim_devwin_ai_sink_fn g_ai_sink_cb;
void ijim_devwin_set_ai_sink_cb(ijim_devwin_ai_sink_fn cb) { g_ai_sink_cb = cb; }
static inline void ai_sink_feed(uint32_t addr, uint32_t len)
{
    if (__builtin_expect(g_ai_sink_cb == NULL || len == 0u, 1)) return;
    g_ai_sink_cb(addr, len);
}
uint32_t ijim_devwin_ai_sample_rate_hz(void)
{
    /* Same numerator/divisor law as ai_dac_period_ticks() (ares io.cpp:64-73
     * dac.frequency = videoFrequency/(dacRate+1)); returns Hz for the host
     * stream/WAV format header. Pre-latch (dac_rate=0) answers the NTSC
     * reset-law rate, exactly what the drain model runs on.                 */
    uint32_t f = DEVWIN_AI_VIDEO_NTSC_HZ / (AI.dac_rate + 1u);
    return f ? f : 1u;
}

/* Drain machine mirroring ares ai.cpp sample() progress (:38-48), RETIRED with
 * the [aiVoicePumpAV545 CURE] silicon end-of-transfer event law below (the raw
 * ares :50-57 retirement guard is deliberately NOT mirrored -- see the cure
 * block). Called LAZILY from dispatch() on every device-window bus
 * transaction — generalizing the pi_lazy_retire/si_lazy_retire precedent
 * ("every ... access first lets a pending transfer retire against the bound
 * SIMULATED clock"): SI pad-polls and MI polls run to wall in every measured
 * leg, so the drain can never be stranded by register silence. Because time
 * is accounted linearly between visits, late visiting loses no bytes and no
 * event — only the raise lands at the next bus visit after expiry, matching
 * this substrate's established coarse-boundary raise posture (PI completes are
 * folded at scheduler boundaries too, sync_mi_lines [pc12]). Raise happens
 * IN-DEVICE exactly as ares raises inside sample(); lower rides the existing
 * AI_STATUS ack law (io.cpp:52-55). No new lowering authored.                */
static void ai_lazy_retire(void)
{
    if (!g_ai_enabled || !DEVWIN_ARMED) { g_ai_next_sample_tick = UINT64_MAX; return; }
    uint64_t now = now_tick();
    uint64_t elapsed = (now > AI.drain_ref_tick) ? now - AI.drain_ref_tick : 0u;
    AI.drain_ref_tick = now;
    /* ares sample():38 gates consumption on dmaCount && dmaLength[0] &&
     * dmaEnable; time spent NOT draining is never banked (a buffer armed later
     * earns no retroactive drain), so carry resets whenever the gate is shut. */
    if (AI.count == 0u || !AI.enable) { AI.carry_ticks = 0u; g_ai_next_sample_tick = UINT64_MAX; return; }
    const uint64_t period = (uint64_t)ai_dac_period_ticks();
    uint64_t work = (uint64_t)AI.carry_ticks + elapsed;
    if (__builtin_expect(AI.length[0] != 0u && work < period, 1)) {
        AI.carry_ticks = (uint32_t)work;
        g_ai_next_sample_tick = now + (period - work);
        return;
    }
    for (;;) {
        if (AI.length[0] == 0u) {
            /* --- ares ai.cpp:50-57 verbatim promotion semantics --- */
            if (AI.first_complete_tick == 0u) {
                AI.first_complete_tick = now;
                fprintf(stderr, "[devwin] AI-DRAIN first-completion tick=%llu "
                        "count_pre=%u dacRate=0x%X period=%llu\n",
                        (unsigned long long)now, (unsigned)AI.count,
                        (unsigned)AI.dac_rate, (unsigned long long)period);
            }
            AI.count--;
            if (AI.count != 0u) {
                /* [audioOutputSinkCureAOSC827] slot0 finished playing on the
                 * SIMULATED DAC clock: hand its ORIGINAL payload span to the
                 * host sink observer BEFORE the ares ai.cpp:52-54 shift
                 * overwrites the latches. Observer-only; timing/raise order
                 * below are untouched.                                        */
                ai_sink_feed(AI.sink_addr[0], AI.sink_len[0]);
                AI.dram_addr[0] = AI.dram_addr[1];   /* ai.cpp:52-54 slot shift */
                AI.length[0]    = AI.length[1];
                AI.sink_addr[0] = AI.sink_addr[1];   /* [AOSC827] shadow shift */
                AI.sink_len[0]  = AI.sink_len[1];
                AI.sink_addr[1] = 0u; AI.sink_len[1] = 0u;
                AI.promotions++;
                ijim_devwin_mi_raise(IJIM_DEVWIN_MI_AI); /* ai.cpp:55 mi.raise  */
                if (AI.promotions <= (av545_dbg() ? AV545_LEDGER_CAP_PRINTS
                                                  : AI_LEDGER_CAP_PRINTS))
                    fprintf(stderr, "[devwin] AI-DRAIN promote #%llu len=0x%X "
                            "count=%u tick=%llu\n",
                            (unsigned long long)AI.promotions,
                            (unsigned)AI.length[0], (unsigned)AI.count,
                            (unsigned long long)now);
                if (av545_dbg())
                    fprintf(stderr, "[avAI545] PROMOTE_RAISE #%llu len=0x%X "
                            "tick=%llu\n",
                            (unsigned long long)AI.promotions,
                            (unsigned)AI.length[0],
                            (unsigned long long)now);
                continue;                 /* the shifted slot drains onward    */
            }
            /* [aiVoicePumpAV545 CURE] last slot retired: RAISE anyway.
             * SILICON END-OF-TRANSFER LAW: every armed output DMA raises MI.AI
             * at transfer end unconditionally -- there is no hardware state in
             * the AI peripheral that knows or cares whether another buffer was
             * queued behind it. The ares posture (ai.cpp:51 `if(--io.dmaCount)`
             * pays each buffer's event EARLY instead -- io.cpp:40 at submit for
             * the burst-first buffer, ai.cpp:55 at promote for the rest -- so a
             * FIFO-draining retirement leaves NO event behind.) MEASURED
             * CONSEQUENCE (docs/aiVoicePumpAuditAV545_impl_2026-11-28.md, leg
             * avA_precure_anatomy): the ROM daemon audio_stream_dma_consume_
             * daemon@0x400305b0 consumes exactly ONE osRecvMesg wake per arm
             * (census DAEMON_ITER==AIDMA_ARM_TRY==events==1412, zero refusals
             * -- its gate twin osAiSetNextBuffer@0x4003AFB0 accepts whenever
             * AI_STATUS bit31 (depth>1) is clear, and every historical wake
             * landed with depth<=1), so after the terminal silent retire at
             * t~455.7M the daemon blocks forever, musyx_mixer_update (sole
             * voice-busy-byte decrementer) stops (last pass 455,365,144), 26 of
             * 27 SYNTH-VOICE records stay busy=0x02, and audio_music_ctx_shutdown's
             * UNGUARDED poller main_fn_4002fd2c spins past cap (SLOT_PREDICATE
             * 22.06M hits, running tcb 0x800AF2E8 to tick-cap). Raising here
             * restores the silicon event->arm keepalive cycle. No time banked
             * while idle (unchanged). */
            /* [audioOutputSinkCureAOSC827] final-slot retirement: same
             * observer tap as the promotion path — the whole buffer has now
             * spent its drain time on the SIMULATED clock.                   */
            ai_sink_feed(AI.sink_addr[0], AI.sink_len[0]);
            AI.sink_addr[0] = 0u; AI.sink_len[0] = 0u;
            AI.retires_last++;
            if (AI.first_complete_tick == 0u) AI.first_complete_tick = now;
            ijim_devwin_mi_raise(IJIM_DEVWIN_MI_AI); /* silicon end-of-xfer   */
            if (AI.retires_last <= (av545_dbg() ? AV545_LEDGER_CAP_PRINTS
                                                : AI_LEDGER_CAP_PRINTS))
                fprintf(stderr, "[devwin] AI-DRAIN last-slot-retire #%llu "
                        "(silicon end-of-transfer raise [AV545 cure])"
                        " count=%u->0 tick=%llu\n",
                        (unsigned long long)AI.retires_last, (unsigned)AI.count,
                        (unsigned long long)now);
            if (av545_dbg())
                fprintf(stderr, "[avAI545] RETIRE_LAST #%llu RAISED"
                        " tick=%llu\n",
                        (unsigned long long)AI.retires_last,
                        (unsigned long long)now);
            AI.carry_ticks = 0u;
            g_ai_next_sample_tick = UINT64_MAX;
            return;
        }
        uint64_t words = ((uint64_t)AI.length[0] + DEVWIN_AI_SAMPLE_BYTES - 1u)
                         / DEVWIN_AI_SAMPLE_BYTES;
        uint64_t need = period * words;              /* ticks to empty slot0   */
        if (work < need) {                           /* partial drain this hop */
            uint64_t samples = work / period;
            uint64_t bytes = samples * DEVWIN_AI_SAMPLE_BYTES;
            if (bytes > AI.length[0]) bytes = AI.length[0]; /* unreachable by */
            AI.length[0] -= (uint32_t)bytes;         /* io.cpp dmaLength[0] live*/
            AI.carry_ticks = (uint32_t)(work - samples * period);
            g_ai_next_sample_tick = now + (period - (uint64_t)AI.carry_ticks);
            return;
        }
        work -= need;
        AI.length[0] = 0u;                           /* land on zero -> promote*/
    }
}

/* [musyxLockMC382 CURE] Clock-boundary AI drain pump. The ares reference runs
 * sample() from its hardware DAC main loop (ai.cpp:28-33 step(dac.period)):
 * "drain is autonomous DAC-clock hardware progress needing zero guest
 * cooperation; only EVENT SERVICE needs software" (aiTruthND383 §2, hardware
 * law; ares n64/ai/ai.cpp + n64/system main loop). The device model's ONLY
 * ai_lazy_retire() caller was dispatch(), i.e. guest MMIO — the comment there
 * ("device-silence can never strand it") assumed a bus visit always follows an
 * expiry. MEASURED COUNTEREXAMPLE (mc_diag1, capped 121M leg, stdout
 * byte-equal to banked jw_c): final AI arm t=119,620,149 (addr 0x000B27E0
 * len 0x300, on the exact 408,181-tick cadence); drain last advanced at the
 * world's LAST-EVER device bus visit t=119,874,280 leaving len0=768-476=292=
 * 0x124 exactly as snapshotted (carry=1374); promote #269 therefore came due
 * at ~120,028,1xx with the device armed (count=2, enable=1, len0>0) — and the
 * promotion counter stayed 268 through 121M here and 500M banked, because the
 * busy-spinning guest emits ZERO bus transactions forever after 119,874,280.
 * Hardware WOULD have raised MI.AI at 120,028,1xx into the pri-122 daemon's
 * mq; our model never emitted it. Fix surface = the missing INVOCATION, not
 * any semantics: ai_lazy_retire() is already pure (now,state)-idempotent, so
 * invoking it additionally at every composition-root clock-advance service
 * pass (bridges_poll, the same pass rs48 names "SERVICE BEFORE DECIDE") makes
 * the drain advance against the SIMULATED CLOCK like ares' DAC loop, landing
 * each promote-raise at the first boundary after expiry instead of at an
 * arbitrary future guest visit. Zero guest writes, zero new edges, zero
 * scheduler involvement; raise rides the existing sync_mi_lines fold +
 * delivery (rcpIntr mid-spin delivery is banked-proven live), ack rides the
 * guest's own AI_STATUS store law. */
void ijim_devwin_ai_pump(void) { ai_lazy_retire(); }

/* Read-only observability for a future composition-root wiring of these edges
 * into adp_next_event() (main.c is FENCE-PROTECTED from this lane — declared
 * follow-up so an all-blocked world could jump straight to an AI expiry).
 * [musyxLockMC382] follow-up NOW SHIPPED: adp_next_event() consumes
 * ijim_devwin_ai_next_completion_tick below (see main.c). */
uint64_t ijim_devwin_ai_completions(void)
{ return AI.promotions + AI.retires_last; }
uint64_t ijim_devwin_ai_first_completion_tick(void) { return AI.first_complete_tick; }

/* [aiVoicePumpAV545] read-only census accessors for the AV545 readout: the
 * raise-site totals (enqueue-posture counter + STATUS ack total) and a pure
 * copy-out of the FIFO drain state so a leg can close honestly with
 * armed-but-unretired vs empty-FIFO distinction (OE384 gap-spec item (a)).
 * Zero behavior; zero guest visibility.                                      */
uint64_t ijim_devwin_ai_enq_arms(void) { return g_av545_enq_arms; }
uint64_t ijim_devwin_ai_len_stores(void) { return g_av545_len_stores; }
uint64_t ijim_devwin_ai_lowers(void) { return g_av545_lowers; }
uint64_t ijim_devwin_ai_promotions(void) { return AI.promotions; }
uint64_t ijim_devwin_ai_retires_last(void) { return AI.retires_last; }
void ijim_devwin_ai_state_snapshot(uint32_t *count, uint32_t *enable,
                                   uint32_t *len0, uint32_t *carry,
                                   uint64_t *drain_ref_tick)
{
    if (count)   *count   = AI.count;
    if (enable)  *enable  = AI.enable;
    if (len0)    *len0    = AI.length[0];
    if (carry)   *carry   = AI.carry_ticks;
    if (drain_ref_tick) *drain_ref_tick = AI.drain_ref_tick;
}
uint64_t ijim_devwin_ai_next_completion_tick(uint64_t now)
{
    if (!g_ai_enabled || !DEVWIN_ARMED) return 0u;
    if (AI.count == 0u || !AI.enable) return 0u;
    if (AI.length[0] == 0u)
        return now;
    const uint64_t period = (uint64_t)ai_dac_period_ticks();
    uint64_t words = ((uint64_t)AI.length[0] + DEVWIN_AI_SAMPLE_BYTES - 1u)
                     / DEVWIN_AI_SAMPLE_BYTES;
    uint64_t elapsed = (now > AI.drain_ref_tick) ? (now - AI.drain_ref_tick) : 0u;
    int64_t rem = (int64_t)(period * words) - (int64_t)(AI.carry_ticks + elapsed);
    if (rem <= 0) return now;                        /* due already: next visit*/
    return now + (uint64_t)rem;
}

static ijim_devwin_rc_t ai_read(uint32_t off, uint32_t *out)
{
    unsigned idx = (off & 0x1fu) >> 2;      /* io.cpp:2 address mask           */
    if (idx != 3u) {
        /* io.cpp:5-8: EVERY non-STATUS register reads back the dmaLength[0]
         * mirror bits(0,17) — quirk transcribed verbatim, not "fixed".       */
        *out = AI.length[0] & 0x0003FFFFu;
        return IJIM_DEVWIN_OK;
    }
    /* io.cpp:10-24 AI_STATUS decode */
    uint32_t v = 0;
    if (AI.count > 1u) v |= 1u << 0;
    v |= 1u << 20;                          /* fixed '1' bits per :14-15       */
    v |= 1u << 24;
    if (AI.enable)   v |= 1u << 25;
    if (AI.count > 0u) v |= 1u << 30;
    if (AI.count > 1u) v |= 1u << 31;
    *out = v;
    return IJIM_DEVWIN_OK;                  /* (forceSynchronize: N/A here)    */
}

static ijim_devwin_rc_t ai_write(uint32_t off, uint32_t v)
{
    unsigned idx = (off & 0x1fu) >> 2;
    ai_ledger_note(idx, v);   /* [musyxLockMC382 _DBG AIMC] observe-only     */
    switch (idx) {
    case 0:                                /* AI_DRAM_ADDRESS (io.cpp:36-41)   */
        if (AI.count < 2u) {
            AI.dram_addr[AI.count] = v & 0x00FFFFF8u; /* bit(0,23) & ~7        */
            AI.sink_addr[AI.count] = AI.dram_addr[AI.count]; /* [AOSC827] shadow */
            up487_latch(3u, v, AI.dram_addr[AI.count]); /* [winRspLatchUP487] */
        }
        return IJIM_DEVWIN_OK;
    case 1:                                /* AI_LENGTH (io.cpp:43-51)         */
        if (AI.count < 2u) {
            if (AI.count == 0u) {
                /* [aiVoicePumpAV545 CURE] ares io.cpp:40 fired mi.raise(AI)
                 * HERE (raise-on-enqueue EARLY-PAY posture: burst-first buffer
                 * got its event at SUBMIT time). SILICON pays every armed
                 * buffer's MI.AI edge at ITS OWN END OF TRANSFER instead --
                 * see the ai_lazy_retire [AV545 CURE] block for the measured
                 * starvation proof (avA_precure_anatomy: silent terminal
                 * retire starves the one-arm-per-wake ROM daemon forever,
                 * musyx_mixer_update stops, and audio_music_ctx_shutdown's voice-idle
                 * poller spins past cap). Enqueue into an empty FIFO now arms
                 * SILENTLY; the event is paid by ai_lazy_retire at drain end.
                 * drain_ref_tick init is NOT the event path and stays
                 * ([aiDrainC195] no-retroactive-credit law unchanged).          */
                g_av545_enq_arms++;      /* accepted arm count (no raise)   */
                /* [aiDrainC195] fresh slot0: its drain starts NOW (ares sample()
                 * consumes only from buffers already queued; no retroactive
                 * credit). Arming into slot1 (count==1) changes nothing here. */
                AI.drain_ref_tick = now_tick();
                AI.carry_ticks = 0u;
                if (av545_dbg())
                    fprintf(stderr, "[avAI545] ENQUEUE_ARM #%llu len=0x%X"
                            " NO_RAISE tick=%llu\n",
                            (unsigned long long)g_av545_enq_arms,
                            (unsigned)(v & 0x0003FFF8u),
                            (unsigned long long)now_tick());
            } else if (av545_dbg()) {
                fprintf(stderr, "[avAI545] ENQUEUE_DEPTH2 #%llu len=0x%X"
                        " tick=%llu\n",
                        (unsigned long long)(g_av545_enq_arms + 1u),
                        (unsigned)(v & 0x0003FFF8u),
                        (unsigned long long)now_tick());
            }
            AI.length[AI.count] = v & 0x0003FFF8u;       /* n18 & ~7          */
            AI.sink_len[AI.count] = AI.length[AI.count]; /* [AOSC827] shadow   */
            g_av545_len_stores++;    /* accepted-arm census total             */
            AI.count++;
            g_ai_next_sample_tick = 0ull;
        }
        return IJIM_DEVWIN_OK;
    case 2: {                              /* AI_CONTROL (io.cpp:53-56)        */
        int was_en = (AI.enable != 0u);
        AI.enable = v & 1u;
        if (AI.enable && !was_en) { AI.drain_ref_tick = now_tick(); AI.carry_ticks = 0u; }
        g_ai_next_sample_tick = AI.enable ? 0ull : UINT64_MAX;
        return IJIM_DEVWIN_OK;
    }
    case 3:                                /* AI_STATUS ack (io.cpp:58-61)     */
        g_av545_lowers++;
        ijim_devwin_mi_lower(IJIM_DEVWIN_MI_AI);
        if (av545_dbg())
            fprintf(stderr, "[avAI545] ACK_LOWER #%llu tick=%llu\n",
                    (unsigned long long)g_av545_lowers,
                    (unsigned long long)now_tick());
        return IJIM_DEVWIN_OK;              /* lowers line; stores nothing     */
    case 4:                                /* AI_DACRATE (io.cpp:64-73)        */
        AI.dac_rate = v & 0x00003FFFu;
        g_ai_next_sample_tick = 0ull;
        return IJIM_DEVWIN_OK;
    case 5:                                /* AI_BITRATE (io.cpp:75-78)        */
        AI.bit_rate = v & 0x0000000Fu;      /* ares: feeds dac.precision ONLY   *
                                             * (io.cpp:69-73) — NOT the Word     *
                                             * drain rate (ai.cpp:44 steps 4B   *
                                             * per sample regardless); latched, *
                                             * zero observable effect here.     */
        return IJIM_DEVWIN_OK;
    default:                               /* io.cpp has no further cases:     */
        return IJIM_DEVWIN_OK;              /* unhandled write is a no-op bus  */
    }
}

/* ===================== [dpcC dpcDoneC164] RDP windows ====================
 * WIN_RDP (phys <= 0x041F_FFFF; ares bus.hpp:10 -> RDP::readWord/writeWord):
 * index law address=(addr & 0x1f)>>2 (io.cpp:2,:69) — every byte offset inside
 * the megabyte window aliases modulo 32 BY THE CITED DECODE, so this model
 * must alias identically instead of refusing "out of range". The register
 * file itself is rsp_exec's rx_dpc (single truth for BOTH the organic COP0
 * $8-$F path and this MMIO path); devwin adds zero state here. A missing or
 * failing bridge answers a NAMED refusal, never a plausible value.
 * WIN_RDP_IO (phys <= 0x042F_FFFF; bus.hpp:11 -> RDP::IO io.cpp:126-193):
 * self-contained TBIST/TEST latches, transcribed below with power-on {}.     */
void ijim_devwin_enable_dpc(int (*bridge_rd)(unsigned idx, uint32_t *out),
                            int (*bridge_wr)(unsigned idx, uint32_t value))
{
    if (!bridge_rd || !bridge_wr) return;   /* refuse to half-arm            */
    g_dpc_bridge_rd = bridge_rd;
    g_dpc_bridge_wr = bridge_wr;
    memset(&DPS, 0, sizeof DPS);            /* rdp.cpp:47-53 io.bist/test={} */
    g_dpc_enabled = 1;
}
int ijim_devwin_dpc_enabled(void) { return g_dpc_enabled; }

static ijim_devwin_rc_t dpc_win_read(uint32_t phys, uint32_t *out)
{
    unsigned idx = ((phys - 0x04100000u) & 0x1Fu) >> 2;   /* io.cpp:2        */
    if (!g_dpc_bridge_rd) return IJIM_DEVWIN_DENY_WINDOW_UNMODELED;
    uint32_t v = 0;
    if (g_dpc_bridge_rd(idx, &v) != 0)
        return IJIM_DEVWIN_DENY_UNKNOWN_REG;  /* loud, never plausible       */
    *out = v;
    return IJIM_DEVWIN_OK;
}

static ijim_devwin_rc_t dpc_win_write(uint32_t phys, uint32_t val)
{
    unsigned idx = ((phys - 0x04100000u) & 0x1Fu) >> 2;   /* io.cpp:69       */
    if (!g_dpc_bridge_wr) return IJIM_DEVWIN_DENY_WINDOW_UNMODELED;
    if (g_dpc_bridge_wr(idx, val) != 0)
        return IJIM_DEVWIN_DENY_UNKNOWN_REG;
    return IJIM_DEVWIN_OK;
}

uint32_t ijim_devwin_dps_read(unsigned idx)
{
    switch (idx) {                          /* io.cpp:126-155 readWord       */
    case 0: return DPS.tbist & 0x7FFu;      /* check|go|done|fail(8b)         */
    case 1: return DPS.test_mode & 1u;      /* test.enable                    */
    case 2: return DPS.buf_addr & 0x3Fu;    /* test.address bits0-5           */
    case 3:                                  /* test.data[test.address] — the
                                             * cited reader indexes LIVE, so a
                                             * 6-bit address can never escape
                                             * the 64-entry array.            */
        return DPS.buf_data[DPS.buf_addr & 0x3Fu];
    default: return 0u;                      /* io.cpp n32 data default {}    */
    }
}

static ijim_devwin_rc_t dps_win_write(uint32_t phys, uint32_t val)
{
    unsigned idx = (phys - 0x04200000u) & 0xFFFFFu;
    idx >>= 2;                              /* io.cpp:158 decode             */
    switch (idx) {                          /* io.cpp:157-193 writeWord      */
    case 0:
        /* io.cpp:163-165 assigns ONLY check(b0)/go(b1), clears done(b2) on a
         * bit2 strobe; bist.fail(bits3,10) has NO writer in the cited model
         * (BIST never executes) and stays structurally 0. */
        DPS.tbist = (DPS.tbist & ~0x3u) | (val & 0x3u);
        if (val & 0x4u) DPS.tbist &= ~0x4u;
        break;
    case 1:
        DPS.test_mode = val & 1u;           /* test.enable                   */
        break;
    case 2:
        DPS.buf_addr = val & 0x3Fu;         /* test.address bits0-5          */
        break;
    case 3: {                               /* column-masked store :179-190  */
        uint32_t value = val;
        unsigned column = (DPS.buf_addr & 0x3Fu) % 4u;
        if (column == 2u) value &= 0xFFu;
        else if (column == 3u) value = 0u;
        DPS.buf_data[DPS.buf_addr & 0x3Fu] = value;
        break; }
    default:
        break;                              /* no case in the cited model:   */
    }                                       /* silent bus no-op              */
    return IJIM_DEVWIN_OK;
}

/* ---- [feFE296] spin-window wait-inventory device-access census (_DBG class
 * per PIW/DEVWIT precedent; STDERR-only consumers, observation ONLY). Counts
 * every window-classified bus visit by {window, register index, direction} so
 * an armed leg can state exactly WHICH host model answered each guest status
 * poll and how often. Default-off: one extern load + branch on the hot path;
 * armed only by the composition root under sentinel IJIM_DBG_SPINFE via
 * ijim_devwin_fe_arm(). No state mutation beyond these counters.            */
int g_ijim_devwin_fe_on = 0;                    /* read at each dispatch site */
static uint64_t g_fe_acc[IJIM_DEVW_WIN_COUNT][8][2]; /* [win][idx&7][rd|wr]    */
/* [latchClearFF297] FE-TOP_RISK mitigation (spinWindowFE296 §7 verbatim price:
 * "extend fe_note() with t_f/t_l rows — zero-boot rebuild for any future leg"):
 * FIRST/LAST SIMULATED tick per {window,idx,direction} class, so a single late
 * bus visit is attributable to an epoch instead of only to whole-leg totals.
 * Counters UNMOVED semantics; extra arrays are stderr-consumed only.          */
static uint64_t g_fe_tf[IJIM_DEVW_WIN_COUNT][8][2];   /* first-touch tick      */
static uint64_t g_fe_tl[IJIM_DEVW_WIN_COUNT][8][2];   /* last-touch tick       */
void ijim_devwin_fe_arm(void) { g_ijim_devwin_fe_on = 1; }
uint64_t ijim_devwin_fe_count(unsigned win, unsigned idx, int wr)
{
    if (win >= IJIM_DEVW_WIN_COUNT || idx > 7u) return 0u;
    return g_fe_acc[win][idx & 7u][wr ? 1 : 0];
}
uint64_t ijim_devwin_fe_stamp(unsigned win, unsigned idx, int wr, int last)
{
    if (win >= IJIM_DEVW_WIN_COUNT || idx > 7u) return 0u;
    return (last ? g_fe_tl : g_fe_tf)[win][idx & 7u][wr ? 1 : 0];
}
static void fe_note(unsigned win, uint32_t paddr, int is_write)
{   /* Register-index decode mirrors each model's own law: PI/VI/AI/SI/MI/RI
     * ioRead use (off&0x3f)>>2 (ares io.cpp:2 family) and RSP windows
     * (off&0x1f)>>2 (rsp/io.cpp:11); every window base here is 0x...0_0000
     * so off bits == phys bits. Un-tabled windows bucket as idx 7 ("all").  */
    unsigned idx = 7u;
    switch ((ijim_devw_window_t)win) {
    case IJIM_DEVW_WIN_PI: case IJIM_DEVW_WIN_VI: case IJIM_DEVW_WIN_AI:
    case IJIM_DEVW_WIN_SI: case IJIM_DEVW_WIN_MI: case IJIM_DEVW_WIN_RI:
        idx = ((paddr & 0x3fu) >> 2) & 7u; break;
    case IJIM_DEVW_WIN_RSP_IO: case IJIM_DEVW_WIN_RSP_STATUS:
        idx = ((paddr & 0x1fu) >> 2) & 7u; break;
    default: break;                            /* mem/RDP/PIF buckets stay 7 */
    }
    g_fe_acc[win][idx][is_write ? 1 : 0]++;
    {   /* [latchClearFF297] epoch-attribution stamps (see g_fe_tf law above) */
        const int d = is_write ? 1 : 0;
        const uint64_t t = now_tick();
        if (g_fe_tf[win][idx][d] == 0ull) g_fe_tf[win][idx][d] = t;
        g_fe_tl[win][idx][d] = t;
    }
}

/* ============================ dispatch =================================== */
static inline ijim_devwin_rc_t dispatch_inner(uint32_t ga, uint32_t phys,
                                              ijim_devw_window_t win,
                                              unsigned width, uint32_t *val,
                                              int is_write, int *answered)
{
    *answered = 0;

    if (win == IJIM_DEVW_WIN_NONE)
        return IJIM_DEVWIN_DENY_NOT_DEVICE;
    if (win == IJIM_DEVW_WIN_UNMAPPED_40C || win == IJIM_DEVW_WIN_UNMAPPED_490)
        return IJIM_DEVWIN_DENY_UNMAPPED;   /* ares bus.hpp:11,16 freezeUnmapped */
    /* [aiDrainC195] Fast O(1) bypass via g_ai_next_sample_tick (UINT64_MAX when idle). */
    if (__builtin_expect(now_tick() >= g_ai_next_sample_tick, 0))
        ai_lazy_retire();
    {
        __attribute__((weak)) extern unsigned g_ijim_rspexec_pend_n;
        if (ijim_rspexec_lazy_retire &&
            __builtin_expect(&g_ijim_rspexec_pend_n == NULL || g_ijim_rspexec_pend_n != 0u, 0))
            ijim_rspexec_lazy_retire(); /* [rspLatencyY217] */
    }
    if ((win == IJIM_DEVW_WIN_RDP && !g_dpc_enabled) ||       /* [dpcC]      */
        (win == IJIM_DEVW_WIN_RDP_IO && !g_dpc_enabled) ||    /* [dpcC]      */
        (win == IJIM_DEVW_WIN_MI && !g_mi_enabled) ||
        (win == IJIM_DEVW_WIN_RI  && !g_ri_enabled) ||
        (win == IJIM_DEVW_WIN_AI  && !g_ai_enabled) ||
        win == IJIM_DEVW_WIN_CART)
        /* Window-classified (bus.hpp:9-15,18,20) but NO model was authored by
         * this lane. Loud refusal with a named code — never a plausible 0.
         * (MI leaves this set only when the composition root opted the MI
         * register model in; see the MI section. RI leaves it only under the
         * bootStageSeedS8 opt-in; see the RI section.) */
        return IJIM_DEVWIN_DENY_WINDOW_UNMODELED;
    if ((ga & 3u) != 0u) return IJIM_DEVWIN_DENY_ALIGN;
    if (width != 32u)
        return IJIM_DEVWIN_DENY_WIDTH; /* DEVWIN-SUBWORD-LANES: the cited
            references decode these registers through word paths only
            (si/io.cpp, pi/io.cpp, vi/io.cpp, rsp/io.cpp are all readWord/
            writeWord); no cited truth exists for RCP byte/half lane
            behaviour, so sub-word widths REFUSE instead of inventing a rule. */

    if (g_ijim_devwin_fe_on) fe_note((unsigned)win, phys, is_write); /*[feFE296]*/

    switch (win) {
    case IJIM_DEVW_WIN_SI: {
        uint32_t off = phys - 0x04800000u;
        *answered = 1;
        return is_write ? si_write(off, *val) : si_read(off, val);
    }
    case IJIM_DEVW_WIN_PI: {
        uint32_t off = phys - 0x04600000u;
        *answered = 1;
        return is_write ? pi_write(off, *val) : pi_read(off, val);
    }
    case IJIM_DEVW_WIN_VI: {
        uint32_t off = phys - 0x04400000u;
        *answered = 1;
        return is_write ? vi_write(off, *val) : vi_read(off, val);
    }
    case IJIM_DEVW_WIN_AI: {            /* [ie13] opt-in model (ares ai/io.cpp)*/
        uint32_t off = phys - 0x04500000u;
        *answered = 1;
        return is_write ? ai_write(off, *val) : ai_read(off, val);
    }
    case IJIM_DEVW_WIN_MI: {              /* fullRomExecS1 opt-in model       */
        uint32_t off = phys - 0x04300000u; /* ares memory/bus.hpp MI base      */
        *answered = 1;
        return is_write ? mi_write(off, *val) : mi_read(off, val);
    }
    case IJIM_DEVW_WIN_RI: {              /* bootStageSeedS8 opt-in model     */
        uint32_t off = phys - 0x04700000u; /* ares bus.hpp RI window base      */
        *answered = 1;
        return is_write ? ri_write(off, *val) : ri_read(off, val);
    }
    case IJIM_DEVW_WIN_RDP: {             /* [dpcC] DPC io bridge (rx_dpc)    */
        *answered = 1;
        return is_write ? dpc_win_write(phys, *val)
                        : dpc_win_read(phys, val);
    }
    case IJIM_DEVW_WIN_RDP_IO: {          /* [dpcC] DPS latch window          */
        *answered = 1;
        return is_write ? dps_win_write(phys, *val)
                        : (*val = ijim_devwin_dps_read(
                               ((phys - 0x04200000u) & 0xFFFFFu) >> 2),
                           IJIM_DEVWIN_OK);
    }
    case IJIM_DEVW_WIN_RSP_MEM:
        *answered = 1;
        return is_write ? rsp_mem_write(phys, *val) : rsp_mem_read(phys, val);
    case IJIM_DEVW_WIN_RSP_IO: {
        uint32_t off = phys - 0x04000000u; /* ares ioRead re-decodes (addr&0x1f)
                                              itself; base offset is cosmetic */
        *answered = 1;
        return is_write ? rsp_io_write(off, *val) : rsp_io_read(off, val);
    }
    case IJIM_DEVW_WIN_RSP_STATUS: {
        uint32_t off = phys - 0x04080000u;
        *answered = 1;
        return is_write ? rsp_status_write(off, *val)
                        : rsp_status_read(off, val);
    }
    case IJIM_DEVW_WIN_PIF_RAM:
    case IJIM_DEVW_WIN_PIF_ROM:
        *answered = 1;
        return is_write ? pif_window_write(phys, *val)
                        : pif_window_read(phys, val);
    default:
        return IJIM_DEVWIN_DENY_UNMAPPED;   /* unreachable by construction   */
    }
}

static ijim_devwin_rc_t dispatch(uint32_t ga, unsigned width, uint32_t *val,
                                 int is_write, int *answered)
{
    uint32_t phys = ijim_devwin_phys(ga);
    ijim_devw_window_t win = ijim_devwin_window_of(ga);
    return dispatch_inner(ga, phys, win, width, val, is_write, answered);
}

ijim_devwin_rc_t ijim_devwin_read32(uint32_t guest_addr, uint32_t *out)
{
    if (!out) return IJIM_DEVWIN_DENY_ALIGN;
    uint32_t v = 0;
    int answered = 0;
    uint32_t phys = ijim_devwin_phys(guest_addr);
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    ijim_devwin_rc_t rc = dispatch_inner(guest_addr, phys, win, 32u, &v, 0, &answered);
    witness(guest_addr, phys, rc == IJIM_DEVWIN_OK ? v : 0, 0, rc, win, 32u);
    if (rc == IJIM_DEVWIN_OK) *out = v;
    return rc;
}

/* [haltClearCF269] SNAPSHOT-ONLY word view of the RSP DMEM/IMEM arrays.
 * Identical BYTES to what rsp_mem_read answers through the windowed path,
 * but bypasses dispatch AND the witness() ledger on purpose: a debug image
 * dump must not pollute the IC15-MMIO census ring of its own instrumented
 * leg (observer-pollution law surfaced by this lane's first probe boot). */
int ijim_devwin_snapshot_word(unsigned is_imem, uint32_t off12, uint32_t *out)
{
    if (!out || (off12 & 3u) || (off12 & ~0xFFFu)) return -1;
    const uint8_t *base = is_imem ? RS.imem : RS.dmem;
    *out = load32(base + off12);   /* SAME byte-order law as rsp_mem_read */
    return 0;
}
uint8_t *ijim_devwin_rsp_dmem_ptr(void) { return RS.dmem; }
uint8_t *ijim_devwin_rsp_imem_ptr(void) { return RS.imem; }

ijim_devwin_rc_t ijim_devwin_write32(uint32_t guest_addr, uint32_t value)
{
    uint32_t v = value;
    int answered = 0;
    uint32_t phys = ijim_devwin_phys(guest_addr);
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    ijim_devwin_rc_t rc = dispatch_inner(guest_addr, phys, win, 32u, &v, 1, &answered);
    witness(guest_addr, phys, value, 1, rc, win, 32u);
    return rc;
}

ijim_devwin_rc_t ijim_devwin_read(uint32_t guest_addr, unsigned width,
                                  uint32_t *out)
{
    if (width == 32u) return ijim_devwin_read32(guest_addr, out);
    if (!out) return IJIM_DEVWIN_DENY_ALIGN;
    uint32_t v = 0;
    int answered = 0;
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    /* Width is refused INSIDE dispatch only after the device/class decisions,
     * so an unmapped address still refuses UNMAPPED (classification first),
     * matching the refusal-priority of the device layer. */
    ijim_devwin_rc_t rc = dispatch(guest_addr, width, &v, 0, &answered);
    witness(guest_addr, ijim_devwin_phys(guest_addr),
            rc == IJIM_DEVWIN_OK ? v : 0, 0, rc, win, width);
    if (rc == IJIM_DEVWIN_OK) *out = v;
    return rc;
}

ijim_devwin_rc_t ijim_devwin_write(uint32_t guest_addr, unsigned width,
                                   uint32_t value)
{
    if (width == 32u) return ijim_devwin_write32(guest_addr, value);
    uint32_t v = value;
    int answered = 0;
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    ijim_devwin_rc_t rc = dispatch(guest_addr, width, &v, 1, &answered);
    witness(guest_addr, ijim_devwin_phys(guest_addr), value, 1, rc, win, width);
    return rc;
}

typedef struct {
    si_state_t  si;
    pi_state_t  pi;
    vi_state_t  vi;
    mi_state_t  mi;
    ri_state_t  ri;
    ai_state_t  ai;
    rsp_state_t rs;
    pif_state_t pf;
    dps_state_t dps;
    int         vi_ctr_epoch_valid;
    uint64_t    vi_ctr_next_line_tick;
    uint64_t    ai_next_sample_tick;
    uint32_t    vi_ctr_vcounter;
    uint32_t    vi_ctr_field;
    uint64_t    vi_ctr_reads;
    uint64_t    vi_ctr_step_frac;
    uint64_t    vi_coincide_n;
    uint64_t    vi_last_coincide_tick;
    unsigned    vi_io_written_mask;
    uint32_t    ai_cached_dac_rate;
    uint32_t    ai_cached_period;
    unsigned    wit_n;
} devwin_ckpt_t;

size_t ijim_devwin_ckpt_size(void) {
    return sizeof(devwin_ckpt_t);
}

int ijim_devwin_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(devwin_ckpt_t)) return -1;
    devwin_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.si  = SI;
    s.pi  = PI;
    s.vi  = VI;
    s.mi  = MI;
    s.ri  = RI;
    s.ai  = AI;
    s.rs  = RS;
    s.pf  = PF;
    s.dps = DPS;
    s.vi_ctr_epoch_valid    = g_vi_ctr_epoch_valid;
    s.vi_ctr_next_line_tick = g_vi_ctr_next_line_tick;
    s.ai_next_sample_tick   = g_ai_next_sample_tick;
    s.vi_ctr_vcounter       = g_vi_ctr_vcounter;
    s.vi_ctr_field          = g_vi_ctr_field;
    s.vi_ctr_reads          = g_vi_ctr_reads;
    s.vi_ctr_step_frac      = g_vi_ctr_step_frac;
    s.vi_coincide_n         = g_vi_coincide_n;
    s.vi_last_coincide_tick = g_vi_last_coincide_tick;
    s.vi_io_written_mask    = g_vi_io_written_mask;
    s.ai_cached_dac_rate    = g_ai_cached_dac_rate;
    s.ai_cached_period      = g_ai_cached_period;
    s.wit_n                 = WIT_N;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_devwin_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(devwin_ckpt_t)) return -1;
    devwin_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    SI  = s.si;
    PI  = s.pi;
    VI  = s.vi;
    MI  = s.mi;
    RI  = s.ri;
    AI  = s.ai;
    RS  = s.rs;
    PF  = s.pf;
    DPS = s.dps;
    g_vi_ctr_epoch_valid    = s.vi_ctr_epoch_valid;
    g_vi_ctr_next_line_tick = s.vi_ctr_next_line_tick;
    g_ai_next_sample_tick   = s.ai_next_sample_tick;
    g_vi_ctr_vcounter       = s.vi_ctr_vcounter;
    g_vi_ctr_field          = s.vi_ctr_field;
    g_vi_ctr_reads          = s.vi_ctr_reads;
    g_vi_ctr_step_frac      = s.vi_ctr_step_frac;
    g_vi_coincide_n         = s.vi_coincide_n;
    g_vi_last_coincide_tick = s.vi_last_coincide_tick;
    g_vi_io_written_mask    = s.vi_io_written_mask;
    g_ai_cached_dac_rate    = s.ai_cached_dac_rate;
    g_ai_cached_period      = s.ai_cached_period;
    g_vi_coinc_cache_valid  = 0;
    /* Preserve saturated WIT_N cap so witness() routing matches post-boot state,
     * while clearing transient post-saturation spools (drained at save point). */
    WIT_N = (s.wit_n > IJIM_DEVWIN_WITNESS_CAP) ? IJIM_DEVWIN_WITNESS_CAP : s.wit_n;
    WIT_SEEN_LAST = WIT_N;
    memset(&SPOOL_VI, 0, sizeof(SPOOL_VI));
    memset(&SPOOL_PI, 0, sizeof(SPOOL_PI));
    memset(&SPOOL_SI, 0, sizeof(SPOOL_SI));
    g_ijim_devwin_write_seq++;
    if (g_mi_poll_ip_cb) g_mi_poll_ip_cb(0xFFu);
    return 0;
}
