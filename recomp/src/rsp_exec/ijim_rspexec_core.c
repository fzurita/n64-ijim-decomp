/* ijim_rspexec core: lifecycle, chokepoint facade, SP-DMA engine, live
 * status view, event/exec logs, cooperative quantum stepping.
 *
 * Citations name the pinned frozen copies (campaign
 * scripts/rsproute_lane/falsify_replay/core/n64/rsp/ files, ares@9408cb43d) and
 * the measured artifacts; see docs/RSP_EXEC_DESIGN.md §2 for the map from the
 * P3 glue list to these files. No ares bytes are compiled or copied here:
 * everything below is original C written against the cited documented
 * behavior, and the suites diff-validate it against captured bytes. */
#include <stdio.h>
#include <stdarg.h>   /* [ceCensus] rx_ce() varargs                        */
#include <string.h>

#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"
#include "rsp_exec/ijim_rspexec_jit.h"
#include "dev_window/ijim_devwin.h"
#include "l2_substrate/events.h"
#include "l2_substrate/mem_fast.h"

/* ============================ refusal names ============================ */
const char *ijim_rspexec_rc_name(ijim_rspexec_rc_t rc)
{
    switch (rc) {
    case IJIM_RSPEXEC_OK:                     return "OK";
    case IJIM_RSPEXEC_REFUSE_NOT_ARMED:       return "REFUSE-NOT-ARMED";
    case IJIM_RSPEXEC_REFUSE_MISSING_INPUT:   return "REFUSE-MISSING-INPUT";
    case IJIM_RSPEXEC_REFUSE_WINDOW:          return "REFUSE-NOT-RSP-WINDOW";
    case IJIM_RSPEXEC_REFUSE_READONLY:        return "REFUSE-READONLY";
    case IJIM_RSPEXEC_REFUSE_ALIGN:           return "REFUSE-ALIGN";
    case IJIM_RSPEXEC_REFUSE_WIDTH:           return "REFUSE-WIDTH";
    case IJIM_RSPEXEC_REFUSE_UNKNOWN_REG:     return "REFUSE-UNKNOWN-REG";
    case IJIM_RSPEXEC_REFUSE_UNMODELED_STATE: return "REFUSE-UNMODELED-STATE";
    case IJIM_RSPEXEC_REFUSE_VECTOR_OP:       return "REFUSE-VECTOR-OP-NOT-IMPLEMENTED";
    case IJIM_RSPEXEC_REFUSE_OPCODE:          return "REFUSE-OPCODE";
    case IJIM_RSPEXEC_REFUSE_BUDGET:          return "REFUSE-BUDGET";
    case IJIM_RSPEXEC_REFUSE_INSTRUCTION_CAP: return "REFUSE-INSTRUCTION-CAP";
    case IJIM_RSPEXEC_REFUSE_STEP_CAP:        return IJIM_RSPEXEC_TOKEN_STEP_CAP;
    case IJIM_RSPEXEC_REFUSE_ISSUE_LOCUS:     return IJIM_RSPEXEC_TOKEN_ISSUE_LOCUS;
    default:                                  return "REFUSE-UNKNOWN-CODE";
    }
}

/* ========================= provenance table ===========================
 * kind + citation for EVERY bit/constant/law this module stores or answers.
 * The provenance scan (tests/rsp_exec) fails the build if code names a
 * status-bit/engine semantic that has no row here, and flags any DECLARED
 * row presented as cited hardware. A planted invented status bit with no
 * cited setter FAILS this scan (deliberate-FAIL battery). */
static const ijim_rspprov_row_t PROV[] = {
 {"sp.status.halted",            IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:132 power-on; io.cpp:122-123 pair-law", "STATUS bit0 read (io.cpp:33)"},
 {"sp.status.broken",            IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:134 power-on; io.cpp:124 clear; interpreter-ipu.cpp:54-58 BREAK sets", "STATUS bit1 read (io.cpp:34)"},
 {"sp.status.full",              IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:133 power-on; io.cpp:37 read bit4", "STATUS bit4 read"},
 {"sp.status.singleStep",        IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:135; io.cpp:127-128 pair-law; io.cpp:38 read", "STATUS bit5; single-step EXECUTION never modeled (no driver path sets it in the captured epoch: declared)"},
 {"sp.status.interruptOnBreak",  IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:136; io.cpp:129-130 pair-law; io.cpp:39 read", "STATUS bit6 read"},
 {"sp.status.signal0",           IJIM_RSPPROV_CITED, "io.cpp:40 read bit7; io.cpp:131-132 pair-law (bit9 clear / bit10 set)", "gate-tested bit (P3 §2 site 0x28). TODO(U1): ZERO sig0 SETters in either captured epoch; mechanism kept, nothing invented"},
 {"sp.status.signal1",           IJIM_RSPPROV_CITED, "io.cpp:41 read bit8; io.cpp:133-134 pair-law", "MEASURED clear at 0x2800 RSP self-write (sp_stream seq 645034)"},
 {"sp.status.signal2",           IJIM_RSPPROV_CITED, "io.cpp:42 read bit9; io.cpp:135-136 pair-law", "MEASURED set by overlay#2 mtc0 0x4000 (sp_stream seq 645297; P3 §2 ov2 byte-match)"},
 {"sp.status.signal3",           IJIM_RSPPROV_CITED, "io.cpp:43 read bit10; io.cpp:137-138 pair-law", "MEASURED clear at epilogue 0x8008 (seq 645370). TODO(U5): no setter in-window"},
 {"sp.status.signal4..7",        IJIM_RSPPROV_CITED, "io.cpp:44-47 read bits11-14; io.cpp:139-146 pair-law", "untouched in the captured epoch"},
 {"sp.status.semaphore",         IJIM_RSPPROV_CITED, "rsp.cpp:130 power-on; io.cpp:61-66 read-then-set; io.cpp:158-162 write-clear", "read side effect lives in the LIVE view (authoritative)"},
 {"sp.dma.pbusAddress",          IJIM_RSPPROV_CITED, "io.cpp:84-88 write latch bits3-11 + region bit12; io.cpp:13-17 read dma.current", "region bit12 selects IMEM (dma.cpp:32 pbusRegion) (measured: pbus 0x4001000 boot upload trio)"},
 {"sp.dma.dramAddress",          IJIM_RSPPROV_CITED, "io.cpp:90-93 latch bits3-23; io.cpp:19-22 read; dma.cpp:44/59/66 advance + skip", ""},
 {"sp.dma.length.count.skip",    IJIM_RSPPROV_CITED, "io.cpp:95-118 RD_LEN/WR_LEN latches + full.read/write + dmaTransferStart; dma.cpp:64-67 count chain", ""},
 {"sp.dma.busy",                 IJIM_RSPPROV_CITED, "io.cpp:56-59 read; io.cpp:154-156 write read-only; dma.cpp:6-12,15-22,69 engine", "engine bit (io.cpp:35 STATUS bit2)"},
 {"sp.dma.full",                 IJIM_RSPPROV_CITED, "io.cpp:51-55 read; dma.cpp:16-21 full->busy", "engine bit (io.cpp:36 STATUS bit3)"},
 {"sp.dma.duration",             IJIM_RSPPROV_CITED, "dma.cpp:20 (length+8)/8*3 clocks per batch; dma.cpp:67 requeue per count", "tick-derived cycle-space expiry"},
 {"sp.pc_reg",                   IJIM_RSPPROV_CITED, "io.cpp:192-196 write ipu.pc = data.bit(0,11)&~3; io.cpp:171-177 read only when halted else random()", "running-PC read REFUSES (UNMODELED-STATE): random() is never invoked here"},
 {"rsp.pc.u12",                  IJIM_RSPPROV_CITED, "rsp.hpp:352-355 Branch begin/take u12 masks; rsp.hpp:349 setPc", "all PC/RA targets wrap to 12 bits"},
 {"rsp.delay_slot",              IJIM_RSPPROV_CITED, "rsp.hpp:352-355 + rsp.cpp:57-58,94-104 two-stage deferral", "classical MIPS: taken branch runs its own next slot, then the target; the delay slot carries the +1 pipeline stall (rsp.cpp:94-99 branch.inDelaySlot stall)"},
 {"rsp.ipu.semantics",           IJIM_RSPPROV_CITED, "interpreter-ipu.cpp:4-180 op bodies; interpreter.cpp:49-117 major map; decoder.cpp validity maps", "port laws recorded per op in ijim_rspexec_ipu.c"},
 {"rsp.invalid.noop",            IJIM_RSPPROV_CITED, "interpreter.cpp:394 INVALID() empty body; interpreter-ipu.cpp:182-184 SPECIAL_INVALID = SRLV(rd,rs,rs)", "mirrored; census classifier counts such words INVALID"},
 {"rsp.emux.inert",              IJIM_RSPPROV_CITED, "falsify_replay README DIFF LEDGER D4: all ten X* bodies begin if(!system.homebrewMode) return; homebrewMode=false", "SCC low-6 X* cases execute as observed no-ops here"},
 {"vec.dispatch.map",            IJIM_RSPPROV_CITED, "interpreter.cpp:258-392 interpreterVU sel-map + func double-switch (:260/:282), interpreterLWC2 :353-368, interpreterSWC2 :374-389; vu/op macro maps always RETURN (:12-27); INVALID() empty body :394", "sel>=16 falls through first switch; LWC2 subop 0x0a commented-out LWV + falloff >=0x0c are pinned no-op classes (ijim_rspexec_vec.c CLIST)"},
 {"vec.sisd.transcription",      IJIM_RSPPROV_DECLARED, "bodies transcribed from interpreter-vpu.cpp SISD branches line-by-line (refs per op in ijim_rspexec_vecops.c); the falsify harness build selects the fork's SSE branch instead (README DIFF LEDGER D5)", "scalar C carries the same documented lane algebra; static SISD-vs-SIMD equivalence over reached ops is NOT claimed — capture stream agreement (test_rx_walk f=2 epoch) is the arbiter; unreached-op semantics declared unverified by capture"},
 {"vec.divpair.tables",          IJIM_RSPPROV_CITED, "rsp.cpp:152-165 reciprocals/inverseSquareRoots power-on generation incl. 'index + 512 >> (index % 2 == 1)' precedence quirk; rsp.hpp:450-457 divin/divout/divdp", "regenerated identically at every rx_vec_reset; VRCP/VRSQL pair mechanics cite interpreter-vpu.cpp:1333-1415"},
 {"vec.lane.model",              IJIM_RSPPROV_CITED, "rsp.hpp:413-447 union r128 byte(i)=mem[15-i], element(n)=word[7-n] on LE host => even byte = high half of element b>>1; get/set bool view stores 0xFFFF/0", "rx_vreg e[8] lanes + vx_byte/vx_set_byte helpers preserve that pairing exactly"},
 {"rsp.break.epilogue",          IJIM_RSPPROV_CITED, "interpreter-ipu.cpp:54-58 BREAK(): halted=1 broken=1 + mi.raise(SP) if interruptOnBreak", "MI SP raise is DELIVERED as OS_EVENT_SP to the retQueue (declared mapping onto events.h + mesgq contract); [vp108-C] the MI SP LINE itself is now driven by the composition root, one ijim_devwin_mi_raise(MI_SP) per ijim_rspexec_sp_completions() unit (main.c sync_mi_lines, PI/pc12 pattern)"},
 {"dpc.start_valid",             IJIM_RSPPROV_CITED, "~/git_repos/ares/ares/n64/rdp/io.cpp:73-76 START write: latch only when !startValid; always startValid=1", ""},
 {"dpc.end_kick",                IJIM_RSPPROV_CITED, "~/git_repos/ares/ares/n64/rdp/io.cpp:78-86 END: end&~7; if startValid current=start, startValid=0", "the P3 §4 'current advances AT kick time' citation"},
 {"dpc.status_read.bits",        IJIM_RSPPROV_CITED, "~/git_repos/ares/ares/n64/rdp/io.cpp:19-32", "bit7 ready MEASURED set at power-on (rdp_io.txt seq=18 value 0x80; also cited power-on truth rdp.hpp:90 n1 ready=1); bit9/10 endValid/startValid per state (endValid==0 is CITED: ares itself never assigns command.endValid); bits 3/5/6 startGclk/pipeBusy/bufferBusy MODELED since dpcDoneC164 from flushCommands/syncFull/xfc laws (see dpc.pipeline_counters); bit4 tmemBusy structurally 0"},
 {"dpc.xfc.write",               IJIM_RSPPROV_CITED, "~/git_repos/ares/ares/n64/rdp/io.cpp:88-97", "source/freeze/flush/clock-reset xfc bits"},
 {"dpc.pipeline_counters",       IJIM_RSPPROV_DECLARED, "docs/RSP_EXEC_DESIGN.md §4 + ~/git_repos/ares/ares/n64/rdp/io.cpp:195-209 flushCommands + render.cpp:612-623 syncFull", "[dpcDoneC164] pipeBusy/bufferBusy/startGclk now LIVE: set at flushCommands (:197-199), cleared only by a Sync_Full retiring inside the consumed span (render.cpp:620-623) or xfc bit7/8 write-clears (io.cpp:102-103); MEASURED reference 0xa8 mid-epoch (rdp_io seq 645283) is now REPRODUCED by the model post-kick; remaining DECLARED residue: tmemBusy structurally 0 (no TMEM consumer) and drain LATENCY constant (dpc.coarse_completion)"},
 {"dpc.coarse_completion",       IJIM_RSPPROV_DECLARED, "docs/RSP_EXEC_DESIGN.md §4 (P3 §4: coarse list-granular completion provably sufficient: current advances at kick, io.cpp:82)", "dp.drain.cycles_per_8B = 8 model constant; list-order/current-advance semantics are cited, latency is NOT a hardware claim"},
 {"rsp.cycle_profile",           IJIM_RSPPROV_DECLARED, "docs/RSP_EXEC_DESIGN.md §4", "1 simulated cycle per instruction slot (+1 delay-slot stall); ares dual-issue (rsp.cpp:49-86) NOT replicated; never claimed cycle-faithful"},
 {"rsp.halted.quantum",          IJIM_RSPPROV_CITED, "rsp.cpp:37-39 halted branch steps 128 clocks per loop iteration", "halted/broken clock granularity"},
 {"rsp.status.mi_line_pair",     IJIM_RSPPROV_CITED, "n64/rsp/io.cpp:125-126 write pair law bit3&&!bit4 -> mi.lower(MI::IRQ::SP), bit4&&!bit3 -> mi.raise(MI::IRQ::SP)", "[rspGoM205] applied by EXACTLY ONE origin per access: devwin's ic15 path for CPU writes it latched OK; the serviced GO bucket and the RSP mtc0 route via status_write_law(owns_line_pair=1). Level line => coexists idempotently with the composition root's completion-driven sync_mi_lines drive"},
 {"rsp.view.live_dma_state",     IJIM_RSPPROV_CITED, "n64/rsp/io.cpp:14-30 dma.current reads + io.cpp:35-37 bits2/3/4 + dma.cpp:14-22/:64-72 lifecycle", "[rspGoM205] READ-ONLY triplet accessor ijim_rspexec_dma_current_triplet() lets the armed engine answer dev_window's standalone SP_PBUS/DRAM/LEN view instead of {}; status.full rides RX_ST.full whose only cited transition is power-on 0 (ares rsp.cpp:132; grep receipt: no other setter in the pinned tree)"},
 {"task.record.addr",            IJIM_RSPPROV_MEASURED, "caps/P4v2 dmem_anchor0.bin @0xFC0 + sp_stream seq 644577-644599 (DRAM 0x6ad50 -> pbus 0x4000fc0 len 0x3f)", "48-byte record our SP-DMA lands"},
 {"task.word0.label",            IJIM_RSPPROV_MEASURED, "caps/P4v2 dmem_anchor0.bin 0xFC0 word0=0x00000001; P3 §6 + lane brief read it as the task type (GFX)", "TODO(RSP-TASKTYPE-LAYOUT): if the record is a libultra OSTask head then word0=flags and type=word1=0x0; raw word carried so BOTH readings stay auditable"},
 {"ucode.boot.size",             IJIM_RSPPROV_MEASURED, "boot upload 0x400371b0/0x1000 (record field + sp_stream seq 644645-644649) + imem_anchor0.bin 4096 B sha 7695b661...f0ef", "complete=4096 gate on the ucode tap"},
 {"boot.pc.mask",                IJIM_RSPPROV_MEASURED, "sp_stream seq 644561 PC_REG <= 0x04001000; law io.cpp:194 bits0-11 & ~3 => pc=0", "P3 §4 'boot PC mask => IMEM 0'"},
 {"vec.execution",               IJIM_RSPPROV_DECLARED, "docs/RSP_EXEC_DESIGN.md §1 scope", "COP2/LWC2/SWC2 REFUSE by name: no vector execution authored; a fabricated accumulator result would be Rung-3"},
 {"dp.ready",                    IJIM_RSPPROV_MEASURED, "rdp_io.txt seq=18 DPC_STATUS => 0x00000080", "[dpcDoneC164] ready is a FIELD: power-on 1 (cited rdp.hpp:90 n1 ready = 1 + this measurement), re-set by every unfrozen flushCommands (io.cpp:208); never cleared anywhere in the cited reference"},
  {"rsp.epoch.syncDrain",         IJIM_RSPPROV_DECLARED, "docs/ri70_execution_contract.md §8 PRE-2026 TIMING RULING (era #5-#8 literal provenance; RETIRED FOR THE DEFAULT BUILD by OWNER RULING 2026-11-24 per the §8 retirement banner)", "[dr71] RETIRED-FOR-DEFAULT-BUILD DECLARED policy kept so tests/rsp_exec drive their published contracts: halt-clear service point drains to break/halt inside that access charging ZERO simulated ticks; NOT what src/app/main.c selects anymore (see rsp.epoch.concurrentHw)"},
  {"rsp.epoch.concurrentHw",      IJIM_RSPPROV_DECLARED, "OWNER RULING 2026-11-24 (docs/ri70_execution_contract.md §8 retirement banner) + calibration datum ${IJIM_RUNS}/rspTimeRuns/LEG2_shallow_cearm.err [ce]DPC-WR cyc ledger (C=1,795 slots inter-bracket, constant x3 beats, era-#8 XNORM-exact world) vs retail band 1,025-1,182 t (docs/rspLatencyY217_step0_2026-11-24.md; docs/secondGoAB_impl_2026-11-24.md PAIRING CORRECTION)", "DECLARED MODEL POLICY + constants: default build runs the RSP CONCURRENTLY with the CPU in simulated time (ares n64/rsp/rsp.cpp:34-45 thread model); DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM/DEN = 13/8 engine-slots-per-tick is a MEASURED-BAND MIDPOINT CALIBRATION correcting host slot inflation (hardware cross-check 62.556MHz(RCP)/46.875MHz(tick)=1.3345 declared NON-applicable directly because rsp.cycle_profile is 1-slot/cycle no-dual-issue); completion-answer residual lag 0 SUBSUMES rspLatencyY217's +1,248 compensation once intra-epoch sim-time is real; zero host wall-clock, budgets pure functions of the tick sequence"},
  {"rsp.epoch.stepParking",       IJIM_RSPPROV_CITED, "core/n64/rsp/rsp.cpp:37-39 halted step(128) quanta + dma.cpp engine progress", "[dr71] under the sync-drain policy ijim_rspexec_step() keeps EXACTLY this parked-device job and refuses to issue instructions by name (single advancement locus)"},
  {"rsp.drain.stepCap",           IJIM_RSPPROV_DECLARED, "docs/ri70_execution_contract.md §7 trap table + §8 hard budget 2^22 slots (IJIM_RSPUCODE_STEP_CAP); sizing datum = observed max insns-at-break measured by this lane (docs/rspDrainS71_impl_2026-11-22.md)", "exhaustion latches the named refusal RSP-STEP-CAP with partial-state disclosure; never silent truncation"},
  {"rsp.drain.reentryGuard",      IJIM_RSPPROV_DECLARED, "lane brief Mission A(2); no pinned-hardware citation exists for a host driver re-entering its own executor", "named refusals RSP-DRAIN-REENTRY-REFUSED (nested service request from inside an epoch) and RSP-STEP-ISSUE-FROM-PUMP-REFUSED (second locus): neither recurses, neither is UB"},
  {"rsp.dispatch.jrSites",        IJIM_RSPPROV_MEASURED, "$IJIM_RUNS/specAuditRuns/blob_disasm.lst off_0054/off_005C == region file 0x37E04/0x37E0C, both word 0x00400008 (jr $v0), reached from the srl / lhu 0xB6(v1) / lhu -0x9C(v1) dispatcher [sa66] C3", "the two audited dispatch jumps the observer keys on; PC-exact so ordinary jr $ra returns never classify"},
  {"rsp.dispatch.trapMonitor",    IJIM_RSPPROV_MEASURED, "handler halfwords ROM[0x48210,+0xEC) md5 2b8520a78336aa926b52c52fedfef3ee (unique copy); coordinates asserted equal to src/rsp_ucode SLOTS[] by tests/rsp_exec/test_rx_trapmon.c", "[dr71] OBSERVER-only coordinate-to-named-token witness; mutates no device register, no DMEM/IMEM byte, emits no stream event"},
 };

const ijim_rspprov_row_t *ijim_rspexec_provenance_table(int *count_out)
{
    if (count_out) *count_out = (int)(sizeof(PROV) / sizeof(PROV[0]));
    return PROV;
}

const char *ijim_rspexec_prov_kind_name(ijim_rspprov_kind_t kind)
{
    switch (kind) {
    case IJIM_RSPPROV_CITED:    return "CITED";
    case IJIM_RSPPROV_MEASURED: return "MEASURED";
    case IJIM_RSPPROV_DECLARED: return "DECLARED";
    default:                    return 0;
    }
}

/* ============================ engine state ============================= */
ijim_rspexec_status_t RX_ST;
rx_dma_t RX_DMA;
uint32_t RX_GPR[32];
uint32_t RX_PC, RX_NEXTPC;
int      RX_DELAY_PENDING;      /* taken branch awaits its own delay slot   */
uint32_t RX_DELAY_TARGET;
int      RX_TARGET_APPLY;       /* apply RX_DELAY_TARGET at next advance    */
int      RX_ENTERED_AS_DELAY;   /* current slot IS a delay slot (+1 stall)  */
uint64_t RX_CYCLES, RX_INSN;
ijim_rspexec_state_t RX_STATE = IJIM_RSPEX_ST_UNARMED;
ijim_rspexec_ucode_tap_t RX_TAP;
const ijim_clock_t *RX_CLOCK;
ijim_mq *RX_RETQ;
int      RX_ARMED;
int      RX_SP_EVENT_POSTED, RX_RETQ_WOKEN;
/* [vp108-C] Monotonic SP-completion counter: every BREAK epilogue that
 * posted OS_EVENT_SP (the cited ares rsp/interpreter-ipu.cpp:54-58
 * "mi.raise(SP) if interruptOnBreak" truth locus). Style-mirror of
 * src/l2_substrate/pi.c g_pi_completions (never reset): the composition
 * root drives the MI SP LINE from this completion-time count. */
uint64_t RX_SP_COMPLETIONS;

/* [fnFN305] per-epoch service-span bookkeeping lives just below the law
 * constants; its sentinel flag rides the PUBLIC arm seam
 * ijim_rspexec_fnsentinel_arm() (same shape as steptrace_arm), keeping this
 * library free of environment lookups per the zero-knob component law. */
static uint64_t g_rx_issue_tick;
/* Class evidence: bitmasks of WHICH DPC-window registers ($8..$F -> idx 0..7,
 * SP_STATUS/CAUSE never route here — RSP-origin aliases normalize to $4/$5
 * before decode, rspGoM205) an epoch touched while RUNNING, split READ vs
 * WRITE. Retail discriminator is MI.DP co-raise == display-list EXECUTION;
 * our host-side proxy for execution is DEVICE-DRIVING TRAFFIC: writes drive
 * DPC start/end/status (flushCommands/startGclk transitions follow), reads
 * are polls. A smoke receipt showed a poll-only ~8.0K-t per-field epoch
 * (dpc_touch=1, no pipe activity), so klass routes on WR-mask only; both
 * masks print so the census adjudicates class OFFLINE from raw evidence if
 * the routing rule needs revision without another boot. */
static uint32_t g_rx_dpc_rmask, g_rx_dpc_wmask;
static int g_rx_fn_on;           /* armed ONLY via the public seam           */
void ijim_rspexec_fnsentinel_arm(int on) { g_rx_fn_on = on ? 1 : 0; }
#define rx_fn_dbg() (g_rx_fn_on)

/* ========= [rspLatencyY217 -> rspTimeRX223] COMPLETION-ANSWER LATENCY ======
 * HISTORY (era #8 law, kept for provenance): docs/rspLatencyY217_step0_
 * 2026-11-24.md measured retail's ISSUE->first-CPU-visible-RCP answer locking
 * at +1,248/+1,249 ticks across steady seal-era frames f7..f16 (n=10) and
 * +2,070..+2,081 early era f2-f6, and shipped DEVWIN_RSP_DONE_LATENCY_TICKS=
 * 1248 as a COMPENSATION constant because our epoch then executed in ZERO
 * simulated time (ri70 §8 sync-drain): without it we answered at Δ=0/+1, a
 * phase no version of the game's relay logic was authored against.
 * SUBSUMPTION (OWNER RULING 2026-11-24, ri70 §8 retirement banner): under the
 * CONCURRENT_HW policy genuine intra-epoch sim-time accrues — the ucode's own
 * MFC0 spin-sites and instruction stream consume cycles that map to ticks via
 * DEVWIN_RSP_MEASURED_SLOT_RATIO_* below — so the issue->answer phase now
 * EMERGES from real interleaved execution. Keeping the +1,248 shift on top of
 * emergent timing would DOUBLE-CHARGE the latency this engine already pays by
 * construction, so the compensation retires: the pending edge's deadline lands
 * AT the BREAK tick (residual lag 0) and rx_retire_pending() delivers on the
 * next flush visit (pump-granular coarse-boundary posture unchanged; FIFO /
 * ring-full-oldest-early laws unchanged). Receipt obligation (delivered in
 * docs/rspTimeRX223_impl_2026-11-24.md): post-change measured issue->first-
 * answer deltas per round vs BOTH retail bands, printed from the [ce]/[cem]
 * ledgers. Removal-with-receipts is a fidelity SIMPLIFICATION under this
 * ruling, not a regression: the constant existed ONLY because zero time passed
 * inside an epoch. */
#define DEVWIN_RSP_RESIDUAL_ANSWER_LAG_TICKS 0u /* subsumed compensation; the */
/*   emergent phase carries the whole latency. Derivation + receipts:          */
/*   docs/rspTimeRX223_impl_2026-11-24.md (rspLatencyY217 absorption).         */

/* ========== [fairnessSpanFN305] RETAIL RSP SERVICE-DURATION LAW ============
 * MEASURED-BANKED-EVIDENCE-FIRST law family (FD piDoneLatencyFD295 methodology
 * repeated for the RSP side). Quantity: per-task SP service span from the
 * guest's own SP_STATUS GO(0x125) write to that task's MI.SP raise, derived
 * FIFO-paired from the ordered MMIO stream of the posture-tripled reference
 * capture reference MMIO capture logs
 * (epoch anchors game_boot_vector @18,253,993 / osContInit @19,742,103 EXACT;
 * extractor scripts/fairnessSpanFN_lane/s1_rsp_span_law.py -> rows JSON
 * s1_rsp_span_rows.json; CAPPROV family fn305-retail-rsp-service-span-ledger):
 *   GFX/display-list class (task whose OWN MI.SP is co-raised with MI.DP
 *     within +-50 t — ares render.cpp syncFull fires ONLY inside display-list
 *     processing; first-of-field every field f2..f17):
 *       steady cohort f7..f17  n=11 {min 1255 MEDIAN 1264 max 1299}
 *       early  cohort f2..f6   n= 5 {min 1028 MEDIAN 1034 max 1034}
 *   AUDIO/MusyX class (second-of-field task, NEVER DP-co-raised):
 *       paired cohort f4..f17  n=14 {min 3186 MEDIAN 5938 max 5953} bimodal
 *       (two ~3.2K light-mix outliers); corroborating tail singletons f18,f19
 *       {5897, 5946}.
 * CROSS-ERA LINEAGE: era #8 banked DEVWIN_RSP_DONE_LATENCY_TICKS = 1248 sits
 * -1.27% off this table's gfx-class median — the same quantity class measured
 * at a slightly earlier joint (docs/rspLatencyY217_step0_2026-11-24.md), and
 * docs/CANONICAL_BANK_substrate_2026-11-23.md ERA#8 records exactly this
 * constant dissolving the mq[FFF8] starvation spiral WITHOUT scheduler change.
 * PREMISE CORRECTION declared honestly: dpcChannelFM304 §4 read "retail bounds
 * the AUDIO completion at +17.4K..+27.3K after gfx-completion" as a service-
 * span floor; direct GO->raise measurement shows that band is the SECOND-MI.SP
 * OFFSET which includes the second task's ~14-21K-t LAUNCH DELAY — true audio
 * service spans are 3.2K..6.0K t. These constants therefore HOLD FAST TASKS UP
 * TO their class median and NEVER SHORTEN a genuinely longer execution (see
 * the max() at the arm site): conservative direction = over-hold vs individual
 * faster instances, never under-hold vs the class truth. Early-cohort gfx
 * instances would be over-held by <= +22.2% (1264/1034) — declared ceiling;
 * a future per-era split may refine, single-constant posture follows the
 * era #8 precedent. CAPPROV honesty label: capture timestamps are the pinned
 * reference implementation's OWN device-model answers under retail-authored
 * state; Ares is the INSTRUMENT, not authority (semantics cited from
 * ~/git_repos/ares n64/rsp/{io.cpp:120-148 pair-law, interpreter-ipu.cpp:
 * 54-58 BREAK}, code never copied). */
#define RSP_SERVICE_LAW_GFX_TICKS   1264u /* display-list-touch epoch        */
#define RSP_SERVICE_LAW_AUDIO_TICKS 5938u /* no-DPC-touch epoch              */

/* ========== [spPairDeliveryFX315] PER-FIELD SP-COMPLETION PAIR COMPOSITION ==
 * MEASURED-BANKED-EVIDENCE-FIRST family (FD piDoneLatency / FN fairnessSpan
 * methodology repeated for the intra-field ANSWER-COMPOSITION axis). Quantity:
 * retail NEVER lands two MI.SP-visible completions closer together inside one
 * field than its WITNESSED pair deltas. Rows (CAPPROV family
 * fx315-sp-pair-composition): BI248 bi12 MI.SP ledger as tabulated in
 * docs/wallDivergenceBW262 family + reference relay-body diff logs
 * bi_sp_pairs.txt: intra-field Δ-pair set {17,389; 20,236; 20,363; 23,080;
 * 23,155; 25,387; 25,445; 25,384} retail Counts, reproduced EXACTLY by
 * purseSupplyCA ca_f12 ("reproduces the BI banked pair-Delta set
 * {17,389…25,445} EXACTLY", purseSupplyCA266 §2); join conversion
 * R = T*1.03854 + 20,092,985 declared by rendezvousPacingFT311 §4. The floor
 * is therefore ceil(minΔ/slope) = ceil(17,389/1.03854) = ceil(16,743.6) =
 * 16,744 OUR ticks. Composition classes are the FN cohorts measured from the
 * same posture-tripled capture (scripts/fairnessSpanFN_lane/s1_rsp_span_rows.
 * json): GFX/display-list task FIRST-of-field every field f2..f17, AUDIO/MusyX
 * SECOND-of-field — silicon answers BOTH per field, each in its own response
 * window; a coalesced single-window answer to two completions is a shape NO
 * version of the game's relay bookkeeping was authored against (the loop_37
 * DONE-mint window at rom_build/asm/nonmatchings/main/thread_entry_loop_37.s
 * .L_400212fc needs event#2 to arrive AFTER event#1 has been fully answered
 * and cleared — relayBodyDiffBY264 mint-window theorem). CONSERVATIVE
 * DIRECTION DECLARED: this law only ever HOLDS AN ANSWER LONGER (never lands
 * an answer earlier, never shortens a genuinely longer run, NEVER fabricates
 * or duplicates an event — one raise unit per real BREAK stays inviolate,
 * provenance row rsp.break.epilogue untouched). With single-completion-per-
 * field supply (our current world: 156 singleton units at ~783K-t cadence,
 * spPairDeliveryFX315 S2 census legs/s2_census) the floor NEVER FIRES and the
 * tree is byte-inert BY CONSTRUCTION; it becomes load-bearing for exactly the
 * multi-outstanding shapes (dual-channel fields, re-GO bursts) where BX's
 * TOP_RISK #2 demanded the BW observables be re-checked on THAT world.
 * Ares remains INSTRUMENT not authority (semantics cited from ~/git_repos/ares
 * n64/mi/{mi.cpp poll level law, io.cpp live-bit INTR}; code never copied). */
#define RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS \
        IJIM_RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS /* authoritative value lives in */
/*   rsp_exec/ijim_rspexec.h next to ijim_rsp_pair_law; one constant, no       */
/*   drift surface (test LAW-A pins the pair).                                 */

/* Pure composition law shared VERBATIM by the arm site below and the ctest
 * suite test_rx_pairlaw (one implementation, no divergence possible —
 * asyncDevicePumpS20 precedent law used by rx_dma_batch_cost above). Chains
 * successive VISIBLE answers so consecutive committed deadline N+1 >=
 * deadline N + gap; a first-ever answer (prev_valid=0) passes through. */
uint64_t ijim_rsp_pair_law(uint64_t proposed_dl, uint64_t prev_answer_tick,
                           int prev_valid)
{
    if (!prev_valid) return proposed_dl;
    const uint64_t floor_dl = prev_answer_tick
                            + (uint64_t)RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS;
    return proposed_dl < floor_dl ? floor_dl : proposed_dl;
}
static uint64_t g_rx_last_answer_tick;   /* last COMMITTED visible-answer dl  */
static int      g_rx_last_answer_valid;  /* 0 until the first edge is armed   */

/* ========== [rspTimeRX223] PROFILED CLOCK-RATIO CONSTANTS ==================
 * The concurrent pump converts elapsed SIMULATED TICKS into engine CYCLES at
 * a fixed-point ratio. DERIVATION (MEASURED-BANKED-EVIDENCE-FIRST law, per the
 * owner ruling's calibration clause):
 *   C = 1,795 engine slots between consecutive DPC bracket-authoring writes
 *       ({START,END} pair -> {START,END} pair within one GO epoch), CONSTANT
 *       across all three seal-era beats witnessed leg ${IJIM_RUNS}/rspTimeRuns/
 *       LEG2_shallow_cearm.err ([ce]DPC-WR cyc ledger @cyc 1629420->1631215,
 *       2445210->2447005, 3261000->3262795; era-#8 world, XNORM byte-exact to
 *       bank shallow literal => datum taken on the published world).
 *   Retail gate for THE SAME known work: inter-bracket serialization band
 *       1,025..1,182 ticks (docs/rspLatencyY217_step0_2026-11-24.md row
 *       "staging shape f2..f17"; docs/secondGoAB_impl_2026-11-24.md §2 pairing
 *       correction — both worlds author the same two brackets per beat).
 *   Band midpoint 1,103.5 t / C = 0.6150 t/slot => cycles-per-tick 1.6267 ~=
 *       NUM/DEN = 13/8 = 1.625 EXACTLY => predicted reproduced spacing
 *       1795*8/13 = 1,104 t, centered in the measured band (±79 half-width).
 * HARDWARE CROSS-CHECK (declared honestly): the silicon RCP/tick-domain ratio
 *   is 62.556MHz(RSP)/46.875MHz(tick = CP0 Count rate per cpEpochL law; see
 *   DEVWIN_AI_CYCLES_PER_TICK precedent) = 1.3345 cycles/t, which would place
 *   this epoch's spacing at 1795/1.3345 = 1,345 t — OUTSIDE the +13.8% of the
 *   retail band because OUR cycle profile is DECLARED non-faithful in slot
 *   units (provenance row rsp.cycle_profile: 1 cycle/instruction slot, ares
 *   dual-issue NOT replicated). The constants therefore correct for HOST
 *   PROFILE INFLATION and are named MEASURED_SLOT_RATIO, never "RCP clock".
 * Determinism: integer carry, zero host wall-clock (SIMULATED-CLOCK LAW).     */
#define DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM 13u /* 13 engine slots            */
#define DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN  8u /* per 8 simulated ticks      */
typedef struct { int      armed;
                 uint64_t deadline;    /* sim tick at which the visible lands */
                 unsigned sig_snap;    /* rx_ce_sig() AT the real BREAK       */
                 uint32_t pc_snap;     /* RX_PC & 0xFFF   AT the real BREAK   */
                 uint64_t cyc_snap;    /* [rspTimeRX223] RX_CYCLES AT the real
                                        * BREAK — calibration datum for the
                                        * concurrent-RSP ratio + emergent-answer
                                        * latency receipts (stderr-only print)  */
                 /* [fairnessSpanFN305] per-edge service-span identity: GO tick
                  * of THIS epoch, its class-routing law constant and class tag
                  * (1 = GFX/display-list-touch, 0 = AUDIO). Carried PER EDGE so
                  * overlapping re-GO shapes keep their own provenance. In this
                  * commit they witness the census rows only; the enforcement
                  * rides the max() at the arm site below.                    */
                 uint64_t issue_tick;
                 uint32_t law_hold;
                 unsigned klass;
                 /* [fairnessSpanFN305] 1 iff LAW extended THIS edge's visible
                  * answer beyond break+lag. Only extended edges may mask the
                  * halted/broken bits pre-deadline (STATUS face of the hold);
                  * non-extended epochs keep the pre-FN face exactly.         */
                 unsigned extended;
               } rx_pend_edge_t;
static rx_pend_edge_t g_rx_pend[4];           /* FIFO: one epoch per slot;
                                               * depth>1 = re-GO raced its
                                               * own answer — legal silicon
                                               * reuse shape, order kept. */
static unsigned       g_rx_pend_head;
unsigned              g_ijim_rspexec_pend_n;
#define g_rx_pend_n   g_ijim_rspexec_pend_n
static void rx_release_pending_edge(const rx_pend_edge_t *e);
static void rx_retire_pending(void);   /* flush vs SIMULATED clock at entries */

/* ========== [playableDrive] OPTIONAL ASYNC PURE-LLE HOOK SEAM ============
 * Pure-C callback hooks installed ONLY by front_end/play566_rsp_async.c during
 * interactive play. Zero threading APIs in src/rsp_exec/; 100% inert (hooks
 * unset) for all headless, era, and ctest builds. */
static ijim_rspexec_async_hooks_t g_rx_ah;
static int               g_rx_ah_on = 0;
static uint64_t          g_rx_async_start_tick = 0;
static uint64_t          g_rx_async_start_cyc = 0;
static uint64_t          g_rx_async_saved_fs = 0;
static uint64_t          g_rx_async_saved_kicks = 0;
static uint64_t          g_rx_async_saved_wit_seq = 0;
static uint64_t          g_rx_async_saved_sp_comp = 0;
static uint32_t          g_rx_async_saved_dma_busy = 0;
static uint32_t          g_rx_async_saved_dma_full = 0;
static rx_pend_edge_t    g_rx_async_pend_edge;
static int               g_rx_async_pend_armed = 0;
static int               g_rx_async_mi_sp_op = 0; /* 0=none, 1=lower, 2=raise */
static void rx_async_launch(void);
static void rx_async_sync(int cancel);

void ijim_rspexec_install_async_hooks(const ijim_rspexec_async_hooks_t *hooks)
{
    rx_async_sync(1);
    if (hooks && hooks->launch && hooks->sync && hooks->is_active &&
        hooks->is_worker && hooks->is_busy && hooks->done_tick &&
        hooks->start_tick && hooks->next_tick) {
        g_rx_ah = *hooks;
        g_rx_ah_on = 1;
    } else {
        memset(&g_rx_ah, 0, sizeof g_rx_ah);
        g_rx_ah_on = 0;
    }
}

int rx_async_is_active(void) { return g_rx_ah_on && g_rx_ah.is_active(); }
int rx_async_is_worker(void) { return g_rx_ah_on && g_rx_ah.is_worker(); }
uint64_t rx_async_saved_fs(void) { return g_rx_async_saved_fs; }
uint64_t rx_async_saved_kicks(void) { return g_rx_async_saved_kicks; }
uint64_t rx_internal_tick(void)
{
    if (rx_async_is_worker()) {
        uint64_t dc = (RX_CYCLES >= g_rx_async_start_cyc)
                    ? (RX_CYCLES - g_rx_async_start_cyc) : 0ull;
        return g_rx_async_start_tick +
               (dc * DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN) /
               DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM;
    }
    return RX_CLOCK ? ijim_clock_now(RX_CLOCK) : 0ull;
}

uint64_t RX_SEQ;
uint64_t RX_REFUSALS;

/* ============ [dr71/rspTimeRX223] epoch-advancement policy state ==========
 * NONE of this is device or ucode state: it is host-side advancement book
 * keeping (counters + one guard flag). It never feeds a register answer.   */
static int      RX_EPOCH_MODE;     /* ijim_rspexec_epoch_policy_t value       */
static uint64_t RX_RATIO_CARRY;             /* [rspTimeRX223] tick->cycle fxp carry */
static uint64_t RX_EPOCH_ISSUED;            /* [rspTimeRX223] slots issued since the
                                             * epoch entered RUNNING (runaway-guard
                                             * basis for RSP-STEP-CAP in sliced mode)*/
static int      RX_DRAIN_ACTIVE;            /* reentrancy guard              */
static uint64_t RX_DRAINS, RX_DRAIN_SLOTS, RX_DRAIN_MAXSLOTS;
static uint64_t RX_CAP_FIRINGS, RX_REENTRY_REFUSALS, RX_LOCUS_REFUSALS;
static uint64_t RX_WIT_SEQ;   /* [playableDrive] dirty seq for rsp_epoch_witness */
uint64_t ijim_rspexec_witness_seq(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return g_rx_async_saved_wit_seq;
    return RX_WIT_SEQ;
}
static uint64_t RX_PUMP_SLOTS;              /* slots issued from step() only */
static int64_t  RX_LAST_DRAIN_TICKS;        /* SIMULATED ticks charged last  */
static int      RX_LAST_STOP;               /* ijim_rspexec_drain_stop_t     */

/* RDRAM endpoint: the guest store of record is installed by the LEG DRIVER
 * (tests/fixtures) as an IO hook — nothing under src/rsp_exec reads host
 * files; a DMA whose endpoint hook is missing REFUSES loudly (no plausible
 * data). */
static uint32_t (*RAM_READ)(uint64_t phys);
static void     (*RAM_WRITE)(uint64_t phys, uint32_t be_word);
const uint8_t  *g_rx_fast_rdram = NULL;
uint32_t        g_rx_fast_rdram_size = 0u;
void ijim_rspexec_install_ram_io(uint32_t (*read_fn)(uint64_t),
                                 void (*write_fn)(uint64_t, uint32_t))
{
    RAM_READ = read_fn;
    RAM_WRITE = write_fn;
}
int             g_rx_fast_interactive = 0;
void ijim_rspexec_set_fast_rdram(const uint8_t *phys, uint32_t size)
{
    rx_async_sync(1);
    g_rx_fast_rdram = phys;
    g_rx_fast_rdram_size = phys ? size : 0u;
}
void ijim_rspexec_set_fast_interactive(int on)
{
    rx_async_sync(1);
    g_rx_fast_interactive = (on != 0);
}

/* [dpcC dpcDoneC164] Read-only guest-RAM accessor seam for the DPC span scan
 * (rx_dpc_span_has_fullsync): same installed function pair the DMA engine
 * consumes (core DMA loads above). Answers 0 when no io has been installed —
 * the SCAN caller must treat zero-backed words as no-evidence, which it does
 * via its complete/found split (a Sync_Full can never be FOUNDED on an
 * unwritten word unless the memory genuinely contains one). */
uint32_t rx_ram_read(uint64_t phys)
{
    if (__builtin_expect(g_rx_fast_interactive && g_rx_fast_rdram != NULL &&
                         g_rx_fast_rdram_size != 0u &&
                         (g_rx_fast_rdram_size & (g_rx_fast_rdram_size - 1u)) == 0u &&
                         !(phys & 3u) && phys <= 0xFFFFFFull, 0)) {
        uint32_t m = (uint32_t)phys & (g_rx_fast_rdram_size - 1u);
        return ijim_mem_load32_raw(g_rx_fast_rdram, m);
    }
    return RAM_READ ? RAM_READ(phys) : 0u;
}

static ijim_rspexec_event_t EVENTS[IJIM_RSPEXEC_EVENT_CAP];
/* [cp26] UNSIGNED-COUNTER HARDENING LAW (mirror of dev_window witness law):
 * signed ring counters turn any corrupt bit pattern into a negative index;
 * unsigned makes the existing min()/cap ternaries total over ALL values. */
static unsigned N_EVENTS;
/* [rs126] LOUD-STARVATION counter for the ring's OVERWRITE-LAST behavior
 * (every event past the cap used to collapse into slot CAP-1 uncounted —
 * silent census distortion at deep horizons; the ring itself is diagnostic
 * (AF73/_DBG consumers only), so the right cure is a counter, not growth):
 * monotone tally of events that could NOT get a fresh slot. */
static uint64_t RX_EVENTS_PAST_CAP;
static char EXECLOG[IJIM_RSPEXEC_EXECLOG_CAP][192];
static unsigned N_EXECLOG;
static ijim_rspexec_refusal_t LAST_REFUSAL;
static int HAVE_REFUSAL;
static uint64_t REFUSALS_SERVICED;
static uint64_t DEVWIN_BASE_REFUSALS;

void rx_event(int space, int reg_idx, int is_write, uint32_t value,
              int origin_cpu)
{
    if (__builtin_expect(g_rx_fast_interactive && N_EVENTS >= IJIM_RSPEXEC_EVENT_CAP, 1)) {
        RX_EVENTS_PAST_CAP++;
        RX_SEQ++;
        return;
    }
    int i = N_EVENTS < IJIM_RSPEXEC_EVENT_CAP ? N_EVENTS
                                              : IJIM_RSPEXEC_EVENT_CAP - 1;
    if (N_EVENTS >= IJIM_RSPEXEC_EVENT_CAP) RX_EVENTS_PAST_CAP++;  /*[rs126]*/
    ijim_rspexec_event_t *e = &EVENTS[i];
    e->seq = RX_SEQ++;
    e->tick = rx_internal_tick();
    e->cycle = RX_CYCLES;
    e->reg_idx = reg_idx;
    e->is_write = is_write;
    e->value = value;
    e->origin_cpu = origin_cpu;
    e->space[0] = space == 1 ? 'D' : 'S';
    e->space[1] = space == 1 ? 'P' : 'P';
    e->space[2] = space == 1 ? 'C' : '\0';
    e->space[3] = '\0';
    if (N_EVENTS < IJIM_RSPEXEC_EVENT_CAP) N_EVENTS++;
}

void rx_exec_log(const char *line)
{
    if (N_EXECLOG < IJIM_RSPEXEC_EXECLOG_CAP) {
        snprintf(EXECLOG[N_EXECLOG], 192, "%s", line);
        N_EXECLOG++;
    }
}

/* [ceCensus completionEdgeV214] ---- STEP-0 pair-vs-list census -------------
 * U's stageZeroU213 §7 designed probe: per drain cycle capture {retq/list
 * transitions, sp_completions monotonicity w/ pre-captured identity ONLY,
 * MI.line assert/lower pairs w/ timestamps, tickets-posted proxies}. Every
 * value printed is a DEVICE-SIDE word already material or a model counter;
 * NO guest-RAM reader is ever invoked from any callback (R's instrument law).
 * ARMED BY THE COMPOSITION ROOT (main.c reads the env sentinel exactly like
 * IJIM_DBG_WCENS at its own seam; rsp_exec keeps ZERO env names per prov
 * lint). stderr only; stdout untouched => XNORM invariant. */
static int g_rx_ce_on;                               /* off unless armed      */
void ijim_rspexec_ce_arm(int on) { g_rx_ce_on = on ? 1 : 0; }
int rx_ce_dbg(void) { return g_rx_ce_on; }
#define RX_CE_CAP 8192u
static unsigned RX_CE_N;
static void rx_ce_print(const char *what, const char *fmt, va_list ap)
{
    if (!rx_ce_dbg()) return;
    if (RX_CE_N++ >= RX_CE_CAP) return;             /* deterministic cap     */
    fprintf(stderr, "[ce]%s ", what);
    vfprintf(stderr, fmt, ap);
    fputc('\n', stderr);
}
void rx_ce(const char *what, const char *fmt, ...)
{
    if (!rx_ce_dbg()) return;
    va_list ap; va_start(ap, fmt); rx_ce_print(what, fmt, ap); va_end(ap);
}
static uint64_t rx_ce_tick(void)
{ return rx_internal_tick(); }
static unsigned rx_ce_sig(void)     /* signal[0..7] as one bitmap byte       */
{
    unsigned b = 0;
    for (int i = 0; i < 8; i++) b |= (unsigned)(RX_ST.signal[i] & 1) << i;
    return b;
}

/* ---- [winRspLatchUP487] _DBG DEFAULT-OFF RSP-ORIGIN LATCH TWIN -------------
 * EYES ONLY census twin of src/dev_window/ijim_devwin.c up487_latch(): covers
 * the ONE route that never touches devwin — an in-epoch mtc0 write through
 * ijim_rspexec_cop0_write case 1 (interpreter-scc.cpp:9-12 routes rd<8 to
 * ioWrite((rd&7)<<2), so rd==1 IS SP DRAM ADDR). CPU-origin stores are counted
 * ONCE by the devwin probe (window_write32 calls ijim_devwin_write32 first,
 * same value, identical mask law), which is why window_write32 case 1 carries
 * NO probe here — double counting would poison the denominators. ARMING: this
 * module runs the ZERO-KNOB law (test_rx_prov env detector), so no environment
 * read lives here; the composition root (src/app/main.c, sentinel
 * IJIM_DBG_UP487) arms this twin through ijim_rspexec_up487_arm(), exactly like
 * ijim_rspexec_kicklog_arm / ijim_rspexec_ce_arm precedents. Same predicate and
 * classes as the devwin probe, stderr-only, zero effect while unarmed.
 * Denominators print at the first event and every 512th so absence can never be
 * misread as instrument sleep. */
static int g_up487_on;
static uint64_t g_up487_tot;
static uint64_t g_up487_flagged;

void ijim_rspexec_up487_arm(int on) { g_up487_on = on ? 1 : 0; }

static void up487_cop0_latch(uint32_t raw, uint32_t masked)
{
    if (!g_up487_on) return;
    const uint64_t tot = ++g_up487_tot;
    const char *cls = "-";
    if (raw < 0x100u || masked < 0x100u)                 cls = "PAGE-ZERO";
    else if (raw >= 0xFFFFFFF0u)                         cls = "NEG-FINGERPRINT";
    else if (masked == 0x00FFFFF8u)                      cls = "POSTMASK-MAX";
    const int flagged = (cls[0] != '-');
    if (flagged) g_up487_flagged++;
    if (!flagged && tot != 1ull && (tot % 512ull) != 0ull) return;
    fprintf(stderr, "[upUP487] LATCH fam=RSP_COP0 raw=0x%08X masked=0x%08X"
            " cls=%s fam_total=%llu flagged=%llu tick=%llu pc_top=0x%03X\n",
            (unsigned)raw, (unsigned)masked, cls,
            (unsigned long long)tot, (unsigned long long)g_up487_flagged,
            (unsigned long long)rx_ce_tick(), RX_PC & 0xFFFu);
}

/* ---- [haltClearCF269] RSP STEP-TRACE + BREAK SNAPSHOT (_DBG probe) --------
 * Declared-leg instrument of lane haltClearBisectCF269: answers WHY our
 * boot-class audio task (GO tick 3,221,777; retail join cf_rsp_f8 pair-B
 * Count 21,762,302) retired a BREAK at IMEM pc=0x464 while the silicon-side
 * stream of the SAME submission continued sample-fetch and writeback DMAs.
 * Windowed by SIMULATED TICK so a declared leg captures exactly one task's
 * instruction stream. Same discipline as rx_ce: composition root owns the
 * env sentinel (zero env names here, prov lint); emission is stderr-only;
 * NO engine state is read-and-mutated — every field printed is a pure read.
 * hi==0 means DISARMED (hot path cost: one integer test per slot).        */
static uint64_t g_rx_st_lo, g_rx_st_hi;         /* tick window (hi=0 off)   */
#define RX_STEP_CAP 20000u
static unsigned RX_ST_N, RX_ST_DROP;            /* emitted / dropped counters */
void ijim_rspexec_steptrace_arm(uint64_t lo, uint64_t hi)
{
    g_rx_st_lo = lo; g_rx_st_hi = hi;
    RX_ST_N = 0; RX_ST_DROP = 0;
}
static void rx_step_emit(uint64_t tick, uint32_t pc, uint32_t insn)
{
    if (RX_ST_N >= RX_STEP_CAP) { RX_ST_DROP++; return; }
    RX_ST_N++;
    fprintf(stderr, "[ceSTEP] #%u pc=0x%03X insn=0x%08X cyc=%llu tick=%llu\n",
            RX_ST_N, pc & 0xFFFu, insn, (unsigned long long)RX_CYCLES,
            (unsigned long long)tick);
}
static void rx_break_snapshot(const rx_pend_edge_t *e)
{
    /* State truth AT the real break (snapshot fields from the pending-edge
     * record per ceCensus law) + full GPR/IMEM/DMEM image for offline decode. */
    fprintf(stderr, "[ceSNAP] comp=%llu sig=0x%02X pc_snap=0x%03X halted=%d"
            " broken=%d iob=%d sst=%d sig_bits=0x%02X cycles=%llu insns=%llu\n",
            (unsigned long long)RX_SP_COMPLETIONS,
            e ? e->sig_snap : rx_ce_sig(), e ? e->pc_snap : (RX_PC & 0xFFFu),
            RX_ST.halted, RX_ST.broken, RX_ST.interrupt_on_break,
            RX_ST.single_step, rx_ce_sig(),
            (unsigned long long)RX_CYCLES, (unsigned long long)RX_INSN);
    for (int base = 0; base < 32; base += 8) {
        char ln[512]; int o = 0;
        o = snprintf(ln, sizeof ln, "[ceSNAP] R%-2d:", base);
        for (int i = base; i < base + 8 && o < (int)sizeof ln - 12; i++)
            o += snprintf(ln + o, (size_t)(sizeof ln - (size_t)o),
                          " r%d=0x%08X", i, RX_GPR[i]);
        fprintf(stderr, "%s\n", ln);
    }
    /* Snapshot accessors BYPASS the MMIO witness ledger on purpose (see
     * devwin law at ijim_devwin_snapshot_word): this leg's own IC15 census
     * must stay byte-identical to the un-probed harvest tuple. */
    for (uint32_t row = 0; row < 0x1000u; row += 0x40u) {
        char ln[640]; int o = 0; uint32_t w0 = 0;
        if (ijim_devwin_snapshot_word(1u, row, &w0) != 0) break;
        o = snprintf(ln, sizeof ln, "[ceSNAP] IMEM+%03X: %08X", row, w0);
        for (uint32_t w = 4u; w < 0x40u && o < (int)sizeof ln - 12; w += 4u) {
            uint32_t v = 0;
            if (ijim_devwin_snapshot_word(1u, row + w, &v) != 0) break;
            o += snprintf(ln + o, (size_t)(sizeof ln - (size_t)o), " %08X", v);
        }
        fprintf(stderr, "%s\n", ln);
    }
    for (uint32_t row = 0; row < 0x1000u; row += 0x40u) {
        char ln[640]; int o = 0; uint32_t w0 = 0;
        if (ijim_devwin_snapshot_word(0u, row, &w0) != 0) break;
        o = snprintf(ln, sizeof ln, "[ceSNAP] DMEM+%03X: %08X", row, w0);
        for (uint32_t w = 4u; w < 0x40u && o < (size_t)(sizeof ln - 12); w += 4u) {
            uint32_t v = 0;
            if (ijim_devwin_snapshot_word(0u, row + w, &v) != 0) break;
            o += snprintf(ln + o, (size_t)(sizeof ln - (size_t)o), " %08X", v);
        }
        fprintf(stderr, "%s\n", ln);
    }
}

void rx_refuse(ijim_rspexec_rc_t rc, uint32_t addr, uint32_t value,
               uint32_t pc)
{
    LAST_REFUSAL.rc = rc;
    LAST_REFUSAL.guest_addr = addr;
    LAST_REFUSAL.value = value;
    LAST_REFUSAL.pc = pc;
    HAVE_REFUSAL = 1;
    RX_REFUSALS++;
    RX_STATE = IJIM_RSPEX_ST_REFUSED;
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][refusal] rc=%s addr=0x%08x value=0x%08x pc=0x%03x",
                 ijim_rspexec_rc_name(rc), addr, value, pc & 0xFFF);
        rx_exec_log(ln);
    }
}

/* ============================ memory layer =============================
 * Every store/load reaches dev_window's window dispatch (the ONE array of
 * record: ijim_devwin.c rsp_mem_read/write over RS.dmem / RS.imem). A private
 * shadow store would be the planted-second-path the FAIL battery hunts.
 * Byte-lane law (provenance row mem.byte.lanes): ares byte access is
 * *(u8*)&data[address^3] (lsb/readable.hpp:49) — guest byte 0 of a stored
 * word is its MSB — and readUnaligned composes MSB-first windows over that
 * byte stream (readable.hpp:59-76: upper<<8|lower, upper<<16|lower). So the
 * uniform model here is a BIG-ENDIAN WINDOW over the stored-word byte
 * stream: guest byte at (base+o) = word bits 8*(3-o)+, and every load/store
 * of width n is the n-byte BE window. Word VALUES are guest ISA values
 * throughout; BE capture fixtures land word-for-word unchanged. */
#define WIN_MEM 0x04000000u   /* devwin class IJIM_DEVW_WIN_RSP_MEM  */
#define WIN_IO  0x04040000u   /* IJIM_DEVW_WIN_RSP_IO                */
#define WIN_STA 0x04080000u   /* IJIM_DEVW_WIN_RSP_STATUS            */

uint8_t *g_rx_fast_dmem;
uint8_t *g_rx_fast_imem;
static rx_dec_t g_rx_imem_dec[1024];

void ijim_rspexec_set_fast_mem(int on)
{
    rx_async_sync(1);
    if (on) {
        g_rx_fast_dmem = ijim_devwin_rsp_dmem_ptr();
        g_rx_fast_imem = ijim_devwin_rsp_imem_ptr();
    } else {
        g_rx_fast_dmem = NULL;
        g_rx_fast_imem = NULL;
    }
    rx_jit_invalidate_imem();
}

uint32_t rspex_dmem_word(uint32_t addr)
{
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint32_t v;
        memcpy(&v, g_rx_fast_dmem + (addr & 0xFFCu), 4u);
        return v;
    }
    uint32_t v = 0;
    ijim_devwin_read32(WIN_MEM | (addr & 0xFFFu), &v);
    return v;
}
void rspex_dmem_word_write(uint32_t addr, uint32_t v)
{
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        memcpy(g_rx_fast_dmem + (addr & 0xFFCu), &v, 4u);
        return;
    }
    ijim_devwin_write32(WIN_MEM | (addr & 0xFFFu), v);
}
uint32_t rspex_dmem_read_u(uint32_t addr, unsigned nbytes)
{
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        const uint8_t *dm = g_rx_fast_dmem;
        uint32_t a = addr & 0xFFFu;
        if (nbytes == 4u && (a & 3u) == 0u) {
            uint32_t v; memcpy(&v, dm + a, 4u); return v;
        }
        if (nbytes == 2u && (a & 1u) == 0u) {
            uint16_t h; memcpy(&h, dm + (a ^ 2u), 2u); return (uint32_t)h;
        }
        if (nbytes == 1u) return (uint32_t)dm[a ^ 3u];
        uint32_t v = 0;
        for (unsigned i = 0; i < nbytes; i++)
            v = (v << 8) | (uint32_t)dm[((a + i) & 0xFFFu) ^ 3u];
        return v;
    }
    uint32_t v = 0;
    for (unsigned i = 0; i < nbytes; i++) {
        uint32_t w = rspex_dmem_word((addr + i) & ~3u);
        v = (v << 8) | ((w >> (8 * (3u - ((addr + i) & 3u)))) & 0xFFu);
    }
    return v;
}
void rspex_dmem_write_u(uint32_t addr, uint32_t v, unsigned nbytes)
{
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint8_t *dm = g_rx_fast_dmem;
        uint32_t a = addr & 0xFFFu;
        if (nbytes == 4u && (a & 3u) == 0u) {
            memcpy(dm + a, &v, 4u); return;
        }
        if (nbytes == 2u && (a & 1u) == 0u) {
            uint16_t h = (uint16_t)v; memcpy(dm + (a ^ 2u), &h, 2u); return;
        }
        if (nbytes == 1u) { dm[a ^ 3u] = (uint8_t)v; return; }
        for (unsigned i = 0; i < nbytes; i++)
            dm[((a + i) & 0xFFFu) ^ 3u] = (uint8_t)(v >> (8u * (nbytes - 1u - i)));
        return;
    }
    for (unsigned i = 0; i < nbytes; i++) {
        uint32_t a = addr + i;
        uint32_t base = a & ~3u;
        unsigned shift = 8 * (3u - (a & 3u));
        uint32_t w = rspex_dmem_word(base);
        w &= ~(0xFFu << shift);
        w |= ((v >> (8 * (nbytes - 1u - i))) & 0xFFu) << shift;
        rspex_dmem_word_write(base, w);
    }
}
uint32_t rspex_imem_fetch(uint32_t pc)
{
    if (__builtin_expect(g_rx_fast_imem != NULL, 1)) {
        uint32_t v;
        memcpy(&v, g_rx_fast_imem + (pc & 0xFFCu), 4u);
        return v;
    }
    uint32_t v = 0;
    ijim_devwin_read32(WIN_MEM | 0x1000u | (pc & 0xFFFu), &v);
    return v;
}

/* DMA landing endpoint per dma.cpp:31-46 (region selects IMEM Dual-8B vs
 * DMEM two-words). */
void rspex_dma_store(uint32_t pbus, uint32_t region,
                     uint32_t word0, uint32_t word1)
{
    if (region) {
        uint32_t a = pbus & 0xFFFu;
        if (__builtin_expect(g_rx_fast_interactive && g_rx_fast_imem != NULL, 0)) {
            uint32_t a0 = a & 0xFFCu;
            uint32_t a1 = (a + 4u) & 0xFFCu;
            memcpy(g_rx_fast_imem + a0, &word0, 4u);
            memcpy(g_rx_fast_imem + a1, &word1, 4u);
        } else {
            ijim_devwin_write32(WIN_MEM | 0x1000u | a, word0);
            ijim_devwin_write32(WIN_MEM | 0x1000u | ((a + 4) & 0xFFFu), word1);
        }
        rx_jit_invalidate_imem();
        /* payload tap: big-endian composition in capture order (§6). */
        if (RX_TAP.count + 8 <= sizeof RX_TAP.bytes) {
            uint8_t *b = &RX_TAP.bytes[RX_TAP.count];
            b[0] = (uint8_t)(word0 >> 24); b[1] = (uint8_t)(word0 >> 16);
            b[2] = (uint8_t)(word0 >> 8);  b[3] = (uint8_t)word0;
            b[4] = (uint8_t)(word1 >> 24); b[5] = (uint8_t)(word1 >> 16);
            b[6] = (uint8_t)(word1 >> 8);  b[7] = (uint8_t)word1;
            RX_TAP.count += 8;
        }
    } else {
        rspex_dmem_word_write(pbus & 0xFFFu, word0);
        rspex_dmem_word_write((pbus + 4) & 0xFFFu, word1);
    }
}

/* ============================== events log ============================= */
int ijim_rspexec_event_count(void) { return N_EVENTS; }
/* [rs126] events that found the ring at cap (overwrite-last collapse
 * tally; see RX_EVENTS_PAST_CAP law). rsp_event_count() alone saturates
 * at cap; a deeper boot MUST report both numbers or nothing. */
uint64_t ijim_rspexec_events_past_cap(void) { return RX_EVENTS_PAST_CAP; }
const ijim_rspexec_event_t *ijim_rspexec_event_get(int i)
{
    if (i < 0 || i >= N_EVENTS) return 0;
    return &EVENTS[i];
}
const char *ijim_rspexec_event_regname(int space, int reg_idx)
{
    static const char *sp[9] = { "SP_PBUS_ADDRESS", "SP_DRAM_ADDRESS",
        "SP_READ_LENGTH", "SP_WRITE_LENGTH", "SP_STATUS", "SP_DMA_FULL",
        "SP_DMA_BUSY", "SP_SEMAPHORE", "SP_PC_REG" };
    static const char *dpc[8] = { "DPC_START", "DPC_END", "DPC_CURRENT",
        "DPC_STATUS", "DPC_CLOCK", "DPC_BUSY", "DPC_PIPE_BUSY",
        "DPC_TMEM_BUSY" };
    if (space == 1) return reg_idx < 8 ? dpc[reg_idx] : "?";
    return reg_idx < 9 ? sp[reg_idx] : "?";
}
int ijim_rspexec_exec_log_count(void) { return N_EXECLOG; }
const char *ijim_rspexec_exec_log_get(int i)
{
    return (i >= 0 && i < N_EXECLOG) ? EXECLOG[i] : 0;
}
uint64_t ijim_rspexec_cycle_count(void) { return RX_CYCLES; }
uint32_t ijim_rspexec_pc(void) { return RX_PC; }
uint32_t ijim_rspexec_gpr(int i) { return (i >= 0 && i < 32) ? RX_GPR[i] : 0; }
void ijim_rspexec_get_status(ijim_rspexec_status_t *o) { if (o) *o = RX_ST; }
const ijim_rspexec_ucode_tap_t *ijim_rspexec_ucode_tap(void) { return &RX_TAP; }
uint32_t ijim_rspexec_dma_busy(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return g_rx_async_saved_dma_busy;
    return RX_DMA.busy_read | RX_DMA.busy_write;
}
uint32_t ijim_rspexec_dma_full(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return g_rx_async_saved_dma_full;
    return RX_DMA.full_read | RX_DMA.full_write;
}
/* [rspGoM205] READ-ONLY live views so the dev_window standalone decode can
 * derive its SP_* answers from REAL engine state when an executor is armed
 * (io.cpp:14-30 dma.current layout composed exactly as the read cases emit
 * it). Mutates NOTHING — safe under repeated polling (idempotence same law
 * as ijim_rspexec_cycles_to_dma_idle). */
void ijim_rspexec_dma_current_triplet(uint32_t *w_pbus, uint32_t *w_dram,
                                      uint32_t *w_len)
{
    if (w_pbus) *w_pbus = RX_DMA.current.pbus_addr |
                          (RX_DMA.current.pbus_region ? 0x1000u : 0u); /* io.cpp:14-17 */
    if (w_dram) *w_dram = RX_DMA.current.dram_addr;                     /* io.cpp:19-22 */
    if (w_len)  *w_len  = RX_DMA.current.length |
                          (RX_DMA.current.count << 12) |
                          (RX_DMA.current.skip << 20);                  /* io.cpp:23-30 */
}
uint32_t ijim_rspexec_status_full(void) { return RX_ST.full & 1u; }     /* io.cpp:37; power-on-only transition rsp.cpp:132 */

/* [rs48] READ-ONLY dry-run twin of the DMA drain law (rspExecFrontS48).
 * Returns the remaining SIMULATED CYCLES until busy_read|busy_write AND
 * full_read|full_write are all zero as seen from RX_CYCLES now; 0 when the
 * engine is already idle. Mirrors dma_transfer_start/dma_transfer_step/
 * dma_queue_batch arithmetic through the SAME rx_dma_batch_cost() the live
 * queue uses (asyncDevicePumpS20 one-implementation law), so a caller that
 * injects exactly this much budget (in cited <=RX_HALT_QUANTUM parking
 * quanta while HALTED/BROKEN, or freely while RUNNING) provably observes
 * SP_STATUS bits2/3 clear afterwards. NO state is mutated here — pollers
 * may call it any number of times with zero effect (idempotence asserted by
 * unit test rs48_device_progress). Cited cost shape: dma.cpp:14-22 start +
 * (:20) per-batch cycle charge + (:64-68) count-chain re-arms.          */
static int64_t rx_dma_batch_cost(uint32_t length); /* fwd: shared cost core */
int64_t ijim_rspexec_cycles_to_dma_idle(void)
{
    int64_t rem = 0;
    if (RX_DMA.busy_read || RX_DMA.busy_write) {
        int64_t due_wait = RX_DMA.due_cycle - (int64_t)RX_CYCLES;
        rem += (due_wait > 0) ? due_wait : 0;
        /* count-chain links still pending for THIS transfer (dma.cpp:64-68):
         * each link re-arms one batch at current.length via dma_queue_batch */
        rem += (int64_t)RX_DMA.current.count *
               rx_dma_batch_cost(RX_DMA.current.length);
    }
    if (RX_DMA.full_read || RX_DMA.full_write) {
        /* armed-not-yet-started chain (io.cpp:95-118 -> dmaTransferStart):
         * starts the instant busy clears: one initial batch + count links   */
        rem += rx_dma_batch_cost(RX_DMA.pending.length) *
               ((int64_t)RX_DMA.pending.count + 1);
    }
    return rem;
}
uint64_t ijim_rspexec_instructions_issued(void) { return RX_INSN; }
uint64_t ijim_rspexec_devwin_rsp_exec_refusals_serviced(void)
{
    return REFUSALS_SERVICED;
}
uint64_t ijim_rspexec_refusal_count(void) { return RX_REFUSALS; }
const ijim_rspexec_refusal_t *ijim_rspexec_last_refusal(void)
{
    return HAVE_REFUSAL ? &LAST_REFUSAL : 0;
}
int ijim_rspexec_sp_event_posted(void) { return RX_SP_EVENT_POSTED; }
/* [vp108-C] completion-time truth driving the composition root's MI SP line
 * (sync_mi_lines), style-mirror of ijim_pi_completions(). */
uint64_t ijim_rspexec_sp_completions(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return g_rx_async_saved_sp_comp;
    return RX_SP_COMPLETIONS;
}
/* [rspLatencyY217] Public flush of expired pending-answer edges — devwin's
 * dispatch() calls this weak-guarded as the catch-all visitor (ai_lazy_retire
 * precedent); engine entries below also flush inline. Never fabricates an
 * edge: only releases what break_raised armed against REAL completions. */
void ijim_rspexec_lazy_retire(void)
{
    if (!RX_ARMED) return;
    if (rx_async_is_active() && !rx_async_is_worker()) {
        if (!g_rx_ah.is_busy() &&
            RX_CLOCK && ijim_clock_now(RX_CLOCK) >= g_rx_ah.done_tick()) {
            rx_async_sync(0);
            rx_retire_pending();
        }
        return;
    }
    rx_retire_pending();
}
/* [rspLatencyY217] Observability ONLY: how many real-BREAK-armed edges await
 * their measured-latency deadline. Fixtures use it to keep an executor thread
 * alive until the organic answer has actually landed (mirrors main.c, whose
 * continuous clock advance can strand nothing). Never gates any behavior. */
unsigned ijim_rspexec_pending_edges(void) { return g_rx_pend_n; }
/* [completionProducerCO278] Existence-explicit peek at the FIFO-HEAD armed
 * deadline (the tick at which the OLDEST unlanded completion edge becomes
 * landable): returns 1 and writes *deadline_out when an edge is armed, else
 * 0. A bare uint64 could NOT encode "none": deadlines equal to simulated
 * tick 0 are legal (measured in test_rx_completionedge: tiny fixture jobs
 * arm before the ratio floor moves the clock). Same observe-only class as
 * pending_edges(). The composition root needs it so a scheduled device-clock
 * transition can never be slept past: hardware raises the MI line because
 * TIME reached the BREAK epilogue, not because somebody happened to look
 * (ares n64/rsp/interpreter-ipu.cpp:54-58 raise rides the BREAK itself;
 * n64/mi/mi.cpp poll ANDs live levels every pass). FIFO order makes
 * head==min-deadline by construction. */
int ijim_rspexec_pending_deadline(uint64_t *deadline_out)
{
    if (!g_rx_pend_n || !g_rx_pend[g_rx_pend_head].armed) return 0;
    if (deadline_out) *deadline_out = g_rx_pend[g_rx_pend_head].deadline;
    return 1;                              /* head always armed (FIFO law)   */
}
int ijim_rspexec_retqueue_woken(void) { return RX_RETQ_WOKEN; }
void ijim_rspexec_note_retqueue_woken(void) { RX_RETQ_WOKEN = 1; }

/* ============================ status view ==============================
 * Read-side composition per io.cpp:31-49; bit2/bit3 come from the ENGINE.
 * [fairnessSpanFN305] STATUS FACE of the measured service-duration hold:
 * while the FIFO-head armed edge is one the LAW EXTENDED (issue+law beat
 * break+lag), the guest-visible halted/broken read as 0 until the deadline
 * lands — silicon was still executing that task, so its own busy-gate poll
 * (rsp_status_poll_busy_gate @0x40041A80 spins until bit0 HALTED) keeps
 * spinning exactly as it does against retail. Non-extended heads keep the
 * pre-FN face (bits visible immediately at BREAK): minimal-touch law. The
 * raw engine status fields stay authoritative for internals (PC_REG refusal
 * law, state-machine mirrors, devwin latch) — only THIS composed guest answer
 * window is held; both faces (MI line via the deferred raise, STATUS via
 * this mask) flip together when rx_retire_pending delivers the head.     */
static unsigned rx_fn_head_holds(void)
{
    if (rx_async_is_worker()) return (unsigned)g_rx_async_pend_armed;
    return g_rx_pend_n && g_rx_pend[g_rx_pend_head].armed
        && g_rx_pend[g_rx_pend_head].extended;
}
uint32_t ijim_rspexec_compose_status(void)
{
    const uint32_t hold = rx_fn_head_holds();   /* 0 or 1 visibility gate   */
    uint32_t d = 0;
    d |= ((RX_ST.halted & 1u) & ~hold) << 0;               /* io.cpp:33 FN */
    d |= ((RX_ST.broken & 1u) & ~hold) << 1;               /* io.cpp:34 FN */
    d |= (ijim_rspexec_dma_busy() ? 1u : 0u) << 2;    /* io.cpp:35 */
    d |= (ijim_rspexec_dma_full() ? 1u : 0u) << 3;    /* io.cpp:36 */
    d |= (RX_ST.full & 1u) << 4;                      /* io.cpp:37 */
    d |= (RX_ST.single_step & 1u) << 5;               /* io.cpp:38 */
    d |= (RX_ST.interrupt_on_break & 1u) << 6;        /* io.cpp:39 */
    for (int i = 0; i < 8; i++)                       /* io.cpp:40-47 */
        d |= (RX_ST.signal[i] & 1u) << (7 + i);
    return d;
}

/* Write-side pair law per io.cpp:120-148, applied to the LIVE view. Returns
 * 1 when the write CLEARS halt (the exact bucket devwin refuses:
 * ijim_devwin.c rsp_io_write case 4 halt-clear comment).
 * [rspGoM205] owns_line_pair: THE ONE-SIDE-EFFECT LAW for io.cpp:125-126
 * (bit3&&!bit4 -> mi.lower(SP), bit4&&!bit3 -> mi.raise(SP)). Exactly one
 * applier exists per access origin:
 *   - CPU-origin writes that DEVWIN latched OK (no halt-clear): devwin's own
 *     ic15 path (ijim_devwin.c :2045-2046) already moved the line before this
 *     mirror re-applies the pure fields -> caller passes 0 here.
 *   - The DENY-RSP-EXEC GO bucket (devwin applied NOTHING, all-or-nothing law)
 *     and the RSP-side mtc0 route (never touches devwin's decode at all):
 *     nobody else can apply the cited pair -> caller passes 1. Provenance row
 *     rsp.status.mi_line_pair. Before this wave those two origins silently
 *     DROPPED bit3/bit4 carried on a GO or in-band STATUS word — the last
 *     unapplied field of the resume-pair law this lane was chartered to close.
 * The MI line is level state (ares mi.hpp Interrupt{line}): raise-on-raised
 * and lower-on-lowered are no-ops, so coexistence with the composition root's
 * completion-driven sync_mi_lines drive adds no phantom edges. */
static int status_write_law(uint32_t v, int owns_line_pair, const char *org)
{
    int halt_clear = (v & 0x1u) && !(v & 0x2u);            /* io.cpp:122 */
    if (halt_clear) RX_ST.halted = 0;
    else if ((v & 0x2u) && !(v & 0x1u)) RX_ST.halted = 1;  /* io.cpp:123 */
    if (v & 0x4u) RX_ST.broken = 0;                        /* io.cpp:124 */
    if (owns_line_pair) {                                  /* io.cpp:125-126 */
        if (rx_async_is_worker()) {
            if (((v >> 3) & 1u) && !((v >> 4) & 1u)) g_rx_async_mi_sp_op = 1;
            if (((v >> 4) & 1u) && !((v >> 3) & 1u)) g_rx_async_mi_sp_op = 2;
        } else {
            if (((v >> 3) & 1u) && !((v >> 4) & 1u))
                ijim_devwin_mi_lower(IJIM_DEVWIN_MI_SP);
            if (((v >> 4) & 1u) && !((v >> 3) & 1u))
                ijim_devwin_mi_raise(IJIM_DEVWIN_MI_SP);
        }
    }
    if (v & 0x20u) RX_ST.single_step = 0;                  /* io.cpp:127 */
    if (v & 0x40u) RX_ST.single_step = 1;                  /* io.cpp:128 */
    if (v & 0x80u) RX_ST.interrupt_on_break = 0;           /* io.cpp:129 */
    if (v & 0x100u) RX_ST.interrupt_on_break = 1;          /* io.cpp:130 */
    for (int i = 0; i < 8; i++) {                /* io.cpp:131-146 pairs */
#ifdef RX_EPOCH_PLANT_SIGPAIR
        /* PLANT (NEVER defined in normal builds; battery: make plants):
         * signal-pair window shifted one bit DOWN. The f=3 epoch's 0x2b00
         * pre-start write then fails to CLEAR sig2 that f=2's epilogue
         * 0x4000 set, so the f=3 pre-start STATUS reads leave the capture
         * vocabulary {0x43,0x47} (bit9 appears). Caught by test_rx_epoch2's
         * per-epoch vocabulary check — a formula ONLY the second epoch's
         * inherited signal state exercises. */
        uint32_t clr = 1u << (8 + 2 * i), set = 1u << (9 + 2 * i);
#else
        uint32_t clr = 1u << (9 + 2 * i), set = 1u << (10 + 2 * i);
#endif
        if ((v & clr) && !(v & set)) RX_ST.signal[i] = 0;
        if ((v & set) && !(v & clr)) RX_ST.signal[i] = 1;
    }
    /* TODO(U1): signal[0] — the pair law above is the ONLY setter mechanism
     * in the pinned semantics (P3 §2), yet ZERO sig0 SETs occur in either
     * captured epoch. Mechanism kept, nothing invented. */
    /* [ceCensus] every STATUS word the fence applied, with post-state gate
     * identity (sig bitmap drives the game's 0x20-vs-0x58 event choice).
     * [haltClearCF269] pc_from_top: the IMEM PC the RSP would start/RESUME AT
     * if this write cleared halt (RX_ST.pc as latched by the SP_PC port —
     * ares rsp/io.cpp:192-196 names it the sole author). Printed on EVERY
     * armed ST-WR row so the retail join cf_rsp_f8 can compare "PC written
     * before GO" ordering directly; stderr-only census family, world-inert
     * (CD f4BisectCD L2-vs-L3 identity proof covers it). */
    rx_ce("ST-WR", "org=%s v=0x%08X hc=%d hlt=%d brk=%d sst=%d iob=%d"
          " sig=0x%02X pair=%d pc_top=0x%03X tick=%llu", org ? org : "?", v,
          halt_clear, RX_ST.halted, RX_ST.broken, RX_ST.single_step,
          RX_ST.interrupt_on_break, rx_ce_sig(), owns_line_pair,
          RX_ST.pc & 0xFFFu, (unsigned long long)rx_ce_tick());
    return halt_clear;
}

/* ============================== DMA engine =============================
 * dma.cpp equivalents, clocked in RX_CYCLES (simulated cycles). */
/* ONE batch-cost implementation shared by the live queueing site AND the
 * rs48 dry-run twin below (asyncDevicePumpS20 precedent law: "the dry-run
 * query runs the SAME core as the live pump — one implementation, no
 * divergence possible"). Cited formula: dma.cpp:20 (length+8)/8*3. */
static int64_t rx_dma_batch_cost(uint32_t length)
{
    return (int64_t)((length + 8) / 8 * 3);
}
static void dma_queue_batch(void)      /* dma.cpp:20 */
{
    RX_DMA.due_cycle = (int64_t)RX_CYCLES + rx_dma_batch_cost(RX_DMA.current.length);
}
static void dma_transfer_start(void)   /* dma.cpp:14-22 */
{
    if (ijim_rspexec_dma_busy()) return;
    if (ijim_rspexec_dma_full()) {
        RX_DMA.current = RX_DMA.pending;
        RX_DMA.busy_read = RX_DMA.full_read;
        RX_DMA.busy_write = RX_DMA.full_write;
        RX_DMA.full_read = RX_DMA.full_write = 0;
        dma_queue_batch();
    }
}
/* [t2p741DMAWRAP] _DBG witness (inert unless IJIM_DBG_CE census is armed):
 * fires when a DRAM advance ACTUALLY crosses the n24 boundary, printing the
 * full chain context (the latched quad + position) so the boundary event is
 * directly witnessed against the retail Ares state-diff (this lane's
 * T2P_ARES* legs). Observation-only; emission-capped deterministic. */
static void rx_n24_note_wrap(uint32_t pre, uint32_t inc, const char *site)
{
    static unsigned t2p_wrap_rows;
    if(!rx_ce_dbg()) return;
    if(pre + inc <= 0xFFFFFFu) return;                 /* no crossing        */
    if(t2p_wrap_rows++ >= 64u) return;                 /* deterministic cap  */
    fprintf(stderr, "[t2p741DMAWRAP] %s dram=0x%08X +%u -> 0x%08X pbus=0x%03X"
            " len=0x%03X cnt=%u skip=0x%03X busyR=%d busyW=%d cyc=%llu"
            " tick=%llu\n", site, pre, inc, (pre + inc) & 0xFFFFFFu,
            RX_DMA.current.pbus_addr, RX_DMA.current.length,
            RX_DMA.current.count, RX_DMA.current.skip,
            (int)RX_DMA.busy_read, (int)RX_DMA.busy_write,
            (unsigned long long)RX_CYCLES,
            (unsigned long long)rx_ce_tick());
}
static int dma_transfer_step(void)     /* dma.cpp:24-73; -1 on refusal */
{
    /* [t2p741] n24/n12 REGISTER-WIDTH FIDELITY (tier2TitleMenuProgressionT2P741):
     * the pinned reference declares these fields by WIDTH — ares rsp.hpp:281-285
     *   n12 pbusAddress; n24 dramAddress; n12 length; n12 skip; n8 count;
     * so EVERY unmasked advance in ares/n64/rsp/dma.cpp:44/47/60/66
     *   dma.current.dramAddress += 8;  dma.current.pbusAddress += 8;
     *   dma.current.dramAddress += dma.current.skip;
     * TRUNCATES modulo the declared width inside the n* type. Our twin stored
     * both in wide uint32_t (ijim_rspexec.h ijim_spdma_regs_t) and advanced
     * them raw, so a long count-chained staging transfer (this game's audio
     * sample DMA: count>=0xF0, length=0xFF8, skip=0xFF8) whose dram sat near
     * the top of the 24-bit physical segment WALKED UP past 0xFFFFFF into
     * 0x0100xxxx instead of wrapping like retail (0x00FFFFF8+8 -> 0x00000000).
     * The SP-DMA RAM tap then hit its REFUSE-OOR exit(3) at tick 698,366,878
     * (field 881; SCMP734_CF1 archived leg: spdma{dram=0x01003000
     * len=0xFF800FF8 pbus=0xFF6D0 busy=1}), a death class retail never suffers
     * because the retail register CANNOT leave the 24-bit space. Masking the
     * advances to the pinned widths reproduces the retail register arithmetic
     * exactly; below the boundary the results are identical (mask is a no-op),
     * and the DMEM/IMEM store/fetch taps already masked &0xFFF internally, so
     * only (a) the out-of-segment walk-up and (b) the SP_DRAM/SP_PBUS ioRead
     * register readback (io.cpp:13-22 returns the narrow fields verbatim)
     * ever differed. Zero fabricated data: bytes staged are the real RDRAM
     * words the retail tap reads. */
    if (RX_DMA.busy_read) {
        if (!RAM_READ) {
            rx_refuse(IJIM_RSPEXEC_REFUSE_MISSING_INPUT,
                      RX_DMA.current.dram_addr, 0, RX_PC);
            return -1;
        }
        const int fast_rd = g_rx_fast_interactive && g_rx_fast_rdram != NULL &&
                            g_rx_fast_rdram_size != 0u &&
                            (g_rx_fast_rdram_size & (g_rx_fast_rdram_size - 1u)) == 0u;
        const uint32_t rmask = g_rx_fast_rdram_size - 1u;
        for (uint32_t i = 0; i <= RX_DMA.current.length; i += 8) {
            uint32_t lo, hi;
            if (fast_rd && !(RX_DMA.current.dram_addr & 3u)) {
                uint32_t m0 = (RX_DMA.current.dram_addr + 0u) & rmask;
                uint32_t m1 = (RX_DMA.current.dram_addr + 4u) & rmask;
                lo = ijim_mem_load32_raw(g_rx_fast_rdram, m0);
                hi = ijim_mem_load32_raw(g_rx_fast_rdram, m1);
            } else {
                lo = RAM_READ((uint64_t)RX_DMA.current.dram_addr + 0);
                hi = RAM_READ((uint64_t)RX_DMA.current.dram_addr + 4);
            }
            rspex_dma_store(RX_DMA.current.pbus_addr,
                            RX_DMA.current.pbus_region, lo, hi);
            rx_n24_note_wrap(RX_DMA.current.dram_addr, 8u, "read");
            RX_DMA.current.dram_addr = (RX_DMA.current.dram_addr + 8u) & 0xFFFFFFu;
            RX_DMA.current.pbus_addr = (RX_DMA.current.pbus_addr + 8u) & 0xFFFu;
        }
    }
    if (RX_DMA.busy_write) {
        if (!RAM_WRITE) {
            rx_refuse(IJIM_RSPEXEC_REFUSE_MISSING_INPUT,
                      RX_DMA.current.dram_addr, 0, RX_PC);
            return -1;
        }
        const int fast_wr = g_rx_fast_interactive && g_rx_fast_rdram != NULL &&
                            g_rx_fast_rdram_size != 0u &&
                            (g_rx_fast_rdram_size & (g_rx_fast_rdram_size - 1u)) == 0u;
        const uint32_t rmask = g_rx_fast_rdram_size - 1u;
        uint8_t *rdram_rw = (uint8_t *)(uintptr_t)g_rx_fast_rdram;
        for (uint32_t i = 0; i <= RX_DMA.current.length; i += 8) {
            uint32_t lo, hi;
            if (RX_DMA.current.pbus_region) {
                lo = rspex_imem_fetch(RX_DMA.current.pbus_addr);
                hi = rspex_imem_fetch(RX_DMA.current.pbus_addr + 4);
            } else {
                lo = rspex_dmem_word(RX_DMA.current.pbus_addr);
                hi = rspex_dmem_word(RX_DMA.current.pbus_addr + 4);
            }
            if (fast_wr && !(RX_DMA.current.dram_addr & 3u)) {
                uint32_t m0 = (RX_DMA.current.dram_addr + 0u) & rmask;
                uint32_t m1 = (RX_DMA.current.dram_addr + 4u) & rmask;
                ijim_mem_store32_raw(rdram_rw, m0, lo);
                ijim_mem_store32_raw(rdram_rw, m1, hi);
            } else {
                RAM_WRITE((uint64_t)RX_DMA.current.dram_addr + 0, lo);
                RAM_WRITE((uint64_t)RX_DMA.current.dram_addr + 4, hi);
            }
            rx_n24_note_wrap(RX_DMA.current.dram_addr, 8u, "write");
            RX_DMA.current.dram_addr = (RX_DMA.current.dram_addr + 8u) & 0xFFFFFFu;
            RX_DMA.current.pbus_addr = (RX_DMA.current.pbus_addr + 8u) & 0xFFFu;
        }
    }
    if (RX_DMA.current.count) {            /* dma.cpp:64-68 count chain */
        RX_DMA.current.count -= 1;
        rx_n24_note_wrap(RX_DMA.current.dram_addr, RX_DMA.current.skip, "skip");
        RX_DMA.current.dram_addr =
            (RX_DMA.current.dram_addr + RX_DMA.current.skip) & 0xFFFFFFu;
        dma_queue_batch();
    } else {
        /* A busy.read transfer whose landing region is IMEM and whose count
         * chain just EXHAUSTED means the whole uploaded payload reached the
         * tap: mark the ucode tap complete (witness §6 ucode_sha256 floor).
         * Partial/truncated uploads can never reach this branch. */
        if (RX_DMA.busy_read && RX_DMA.current.pbus_region && RX_TAP.count)
            RX_TAP.complete = 1;
        RX_DMA.busy_read = RX_DMA.busy_write = 0;
        RX_DMA.current.length = 0xFF8;      /* dma.cpp:70 */
        RX_DMA.transfers_done++;
        dma_transfer_start();
    }
    return 0;
}
static int dma_step(void)     /* dma.cpp:5-12 via the cycle clock; -1 refusal */
{
    int rc = 0;
    while (ijim_rspexec_dma_busy() && (int64_t)RX_CYCLES >= RX_DMA.due_cycle)
        if (dma_transfer_step()) { rc = -1; break; }
    return rc;
}

/* =================== [dr71] DISPATCH-TRAP MONITOR =========================
 * OBSERVER ONLY (Mission B): classifies the retirement of the TWO audited
 * dispatch jumps and counts named tokens. It writes NO device register, NO
 * DMEM/IMEM byte, emits NO rx_event (so the capture-diff suites' ordered
 * write streams are untouched) and cannot change which instruction runs next.
 * Keys (all MEASURED, provenance rows rsp.dispatch.jrSites /
 * rsp.dispatch.trapMonitor):
 *   site PCs   IMEM 0x1054 / 0x105C  (region file 0x37E04 / 0x37E0C, word
 *              0x00400008 = jr $v0) — PC-exact so the ucode's ordinary
 *              `jr $ra` handler returns never classify;
 *   targets    the audited handler coordinates of the pinned vector blob
 *              ROM[0x48210,+0xEC); this table is asserted EQUAL to the
 *              src/rsp_ucode SLOTS[] handler set by tests/rsp_exec/
 *              test_rx_trapmon.c (one source of truth, verified mechanically
 *              without a link dependency between the two modules).          */
typedef struct { uint32_t target_u12; int token; const char *slot; } rx_disp_ent_t;
#define RX_DISP_SITES_N 2
/* Dispatch sites as U12 engine PCs (IMEM band addresses minus 0x1000):
 * IMEM 0x1054 / 0x105C == region file 0x37E04 / 0x37E0C. */
static const uint32_t RX_DISP_SITES[RX_DISP_SITES_N] = { 0x054u, 0x05Cu };
/* Audited handler coordinates, stored in the SAME U12 form the engine's PC
 * uses (blob value - 0x1000 per contract §"table targets are 0x1xxx-band
 * tagged"). tests/rsp_exec/test_rx_trapmon.c asserts this set equals the
 * src/rsp_ucode SLOTS[] handler set tag-for-tag.                            */
static const rx_disp_ent_t RX_DISP_AUDITED[] = {
    { 0x020, -1, "SNOOP_RESUME(00)"   }, { 0xC90, -1, "MOVEMEM+SUBMODES(01)" },
    { 0xD18, -1, "SET_DLIST_ADDR(02)" }, { 0x060, -1, "NOP_SINK(03/04/08/09/0A/BD)" },
    { 0xA5C, IJIM_RSPEX_TRAP_GEOMGEN_OFFMODE, "GEOMETRY_GEN(05)" },
    { 0x750, -1, "DL(06)"             }, { 0x768, -1, "BRANCHDL(07)"        },
    { 0xB40, -1, "QUAD+(B4)"          }, { 0x068, -1, "JUMPDL+(B5)"         },
    { 0xA6C, IJIM_RSPEX_TRAP_B6_UNRESOLVED,  "UNRESOLVED_B6(B6)" },
    { 0xA64, IJIM_RSPEX_TRAP_B7_UNRESOLVED,  "UNRESOLVED_B7(B7)" },
    { 0x774, -1, "ENDDL+(B8)"         }, { 0x7CC, -1, "OTHERMODE+(B9)"      },
    { 0x7DC, -1, "OTHERMODE2+(BA)"    },
    { 0xA7C, IJIM_RSPEX_TRAP_BB_UNRESOLVED,  "UNRESOLVED_BB(BB)" },
    { 0xA74, -1, "MOVEWORD+(BC)"      },
    { 0xAF8, IJIM_RSPEX_TRAP_BE_NEVER_EMITT, "NEVER_EMITTED(BE)" },
    { 0xB20, -1, "TRI1+(BF)"          },
};
/* NOP-sink coordinates share 0x1060 (tags 03/04/08/09/0A/BD all land there). */
#define N_RX_DISP ((int)(sizeof RX_DISP_AUDITED / sizeof RX_DISP_AUDITED[0]))

static uint64_t RX_DISP_JR_SEEN;
static uint64_t RX_TRAP_HITS[IJIM_RSPEX_TRAP_COUNT];
static char     RX_TRAP_LAST_TOKEN[48];
static uint32_t RX_TRAP_LAST_TARGET;

const char *ijim_rspexec_trap_token_name(int which)
{
    switch (which) {
    case IJIM_RSPEX_TRAP_B6_UNRESOLVED:   return "TRAP-RSPCMD-B6-UNRESOLVED";
    case IJIM_RSPEX_TRAP_B7_UNRESOLVED:   return "TRAP-RSPCMD-B7-UNRESOLVED";
    case IJIM_RSPEX_TRAP_BB_UNRESOLVED:   return "TRAP-RSPCMD-BB-UNRESOLVED";
    case IJIM_RSPEX_TRAP_GEOMGEN_OFFMODE: return "TRAP-RSPCMD-GEOMGEN-OFFMODE";
    case IJIM_RSPEX_TRAP_BE_NEVER_EMITT:  return "TRAP-RSPCMD-BE-NEVER-EMITTED";
    case IJIM_RSPEX_TRAP_TAG_OUTSIDE:     return
        "TRAP-RSPCMD-TAG-OUTSIDE-AUDITED-DISPATCH";
    default:                              return 0;
    }
}
uint64_t ijim_rspexec_trap_hits(int which)
{
    return (which >= 0 && which < IJIM_RSPEX_TRAP_COUNT) ? RX_TRAP_HITS[which]
                                                         : 0u;
}
uint64_t ijim_rspexec_dispatch_jr_seen(void) { return RX_DISP_JR_SEEN; }
const char *ijim_rspexec_trap_last_token(void) { return RX_TRAP_LAST_TOKEN; }
uint32_t ijim_rspexec_trap_last_target(void) { return RX_TRAP_LAST_TARGET; }
static void rx_trapmon_reset(void)
{
    RX_DISP_JR_SEEN = 0;
    for (int i = 0; i < IJIM_RSPEX_TRAP_COUNT; i++) RX_TRAP_HITS[i] = 0;
    RX_TRAP_LAST_TOKEN[0] = 0; RX_TRAP_LAST_TARGET = 0;
}
static void rx_trap_fire(int token, uint32_t target, const char *slot)
{
    if (token < 0 || token >= IJIM_RSPEX_TRAP_COUNT) return;
    RX_TRAP_HITS[token]++;
    RX_WIT_SEQ++;
    RX_TRAP_LAST_TARGET = target;
    snprintf(RX_TRAP_LAST_TOKEN, sizeof RX_TRAP_LAST_TOKEN, "%s",
             ijim_rspexec_trap_token_name(token));
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][trapmon] %s slot=%s target=0x%04X jr_site_pc=0x%03X"
                 " (observer only: no device or ucode state changed)",
                 RX_TRAP_LAST_TOKEN, slot ? slot : "?", target & 0xFFFu,
                 RX_PC & 0xFFFu);
        rx_exec_log(ln);
    }
}
/* Public read-backs of the audited coordinate set (single source of truth for
 * tests + future lanes; values are U12 engine PCs = blob value - 0x1000).   */
int ijim_rspexec_audited_coord_count(void) { return N_RX_DISP; }
uint32_t ijim_rspexec_audited_coord(int i)
{
    return (i >= 0 && i < N_RX_DISP) ? RX_DISP_AUDITED[i].target_u12 : 0xFFFFFFFFu;
}
int ijim_rspexec_audited_coord_token(int i)
{
    return (i >= 0 && i < N_RX_DISP) ? RX_DISP_AUDITED[i].token : -2;
}
const char *ijim_rspexec_audited_coord_slot(int i)
{
    return (i >= 0 && i < N_RX_DISP) ? RX_DISP_AUDITED[i].slot : 0;
}
/* Called by the shared slot issuer immediately after a dispatch jump has
 * taken. `target` is the U12 branch target the engine actually committed to
 * (read of RX_DELAY_TARGET — pure read, no mutation).                      */
static void rx_observe_dispatch(uint32_t site_pc, uint32_t insn,
                                uint32_t target)
{
    /* word must be exactly jr $v0 and the PC must be an audited site       */
    if (insn != 0x00400008u) return;
    int known = 0;
    for (int i = 0; i < RX_DISP_SITES_N; i++)
        if (RX_DISP_SITES[i] == (site_pc & 0xFFFu)) known = 1;
    if (!known) return;
    RX_DISP_JR_SEEN++;
    for (int i = 0; i < N_RX_DISP; i++) {
        if (RX_DISP_AUDITED[i].target_u12 != (target & 0xFFFu)) continue;
        if (RX_DISP_AUDITED[i].token >= 0)
            rx_trap_fire(RX_DISP_AUDITED[i].token, target,
                         RX_DISP_AUDITED[i].slot);
        return;                    /* in-universe hit: nothing to name       */
    }
    rx_trap_fire(IJIM_RSPEX_TRAP_TAG_OUTSIDE, target, "OUTSIDE-TABLE");
}
void rx_observe_dispatch_jit(uint32_t site_pc, uint32_t insn, uint32_t target)
{
    uint32_t saved_pc = RX_PC;
    RX_PC = site_pc & 0xFFFu;
    rx_observe_dispatch(site_pc, insn, target);
    RX_PC = saved_pc;
}
static inline int64_t rx_next_event_cycle(void)
{
    int64_t ev = INT64_MAX;
    if ((RX_DMA.busy_read | RX_DMA.busy_write) != 0u) ev = RX_DMA.due_cycle;
    if (g_rx_dpc_drain_active && g_rx_dpc_due_cycle < ev) ev = g_rx_dpc_due_cycle;
    return ev;
}
/* GEOMETRY_GEN mode witness (see header): we DECODE NOTHING. A caller that
 * holds an already-witnessed mode value supplies it; we classify against the
 * audited implemented set {15,18,24,27} ([sa66] C5) only while a GEOMGEN
 * dispatch coordinate has actually been witnessed.                          */
int ijim_rspexec_note_geomgen_mode(uint32_t already_decoded_mode)
{
    static const uint32_t MODES[4] = { 15u, 18u, 24u, 27u };
    for (unsigned i = 0; i < 4; i++)
        if (MODES[i] == already_decoded_mode) return 0;
    rx_trap_fire(IJIM_RSPEX_TRAP_GEOMGEN_OFFMODE, 0x0A5Cu, "GEOMETRY_GEN(05)");
    return 1;
}

/* ================= [dr71] SINGLE-LOCUS SYNCHRONOUS DRAIN =================
 * One instruction slot, shared by BOTH entry points so the semantics cannot
 * diverge (asyncDevicePumpS20 one-implementation law). `pump` names which
 * locus asked (accounting only — the work is identical). Charges engine-
 * internal RX_CYCLES ONLY: the SIMULATED CLOCK is never touched here, which
 * is exactly what contract §8 requires of the drain and what makes the legacy
 * parked quanta tick-neutral as well. Returns cycles charged (>0) or -1 on a
 * named refusal already recorded by the engine.                            */
static inline void rx_dec_fill(rx_dec_t *d, uint32_t insn, uint32_t pc)
{
    uint8_t op = (uint8_t)(insn >> 26);
    int32_t simm = (int32_t)(int16_t)(insn & 0xFFFFu);
    d->raw    = insn;
    d->op     = op;
    d->rs     = (uint8_t)((insn >> 21) & 31u);
    d->rt     = (uint8_t)((insn >> 16) & 31u);
    d->rd     = (uint8_t)((insn >> 11) & 31u);
    d->sa     = (uint8_t)((insn >>  6) & 31u);
    d->fn     = (uint8_t)(insn & 0x3Fu);
    d->is_vec = (op == 0x12u || op == 0x32u || op == 0x3Au) ? 1u : 0u;
    d->simm   = simm;
    d->btarget = (op == 0x02u || op == 0x03u)
                     ? ((insn << 2) & 0xFFFu)
                     : ((pc + 4u + (uint32_t)(simm << 2)) & 0xFFFu);
    d->valid  = 1u;
}

static int64_t rx_issue_slot(int pump)
{
    uint32_t pc = RX_PC & 0xFFFu;
    uint32_t insn = rx_imem_rd32_fast(pc);
    rx_dec_t *d = &g_rx_imem_dec[pc >> 2];
    if (__builtin_expect(!d->valid || d->raw != insn, 0))
        rx_dec_fill(d, insn, pc);
    /* [haltClearCF269] tick-windowed step trace (observer only; one test +
     * bounded fprintf when DISARMED: hi==0 fails every window check). */
    if (__builtin_expect(g_rx_st_hi != 0u, 0)) {
        uint64_t t = rx_ce_tick();
        if (t >= g_rx_st_lo && t <= g_rx_st_hi) rx_step_emit(t, pc, insn);
    }
    /* vector-major census instrument: classified from the FETCHED WORD
     * alone (internal.h independence law). */
    RX_INSN_VEC += d->is_vec;
    ijim_rspexec_rc_t rc = rx_ipu_slot_dec(d, pc);
    int64_t used = 1 + RX_ENTERED_AS_DELAY;   /* delay slot carries the
                                               * +1 stall (rsp.cpp:94-99) */
    RX_INSN++;
    RX_CYCLES += (uint64_t)used;
    if (pump) RX_PUMP_SLOTS++;
    else RX_DRAIN_SLOTS++;
    /* OBSERVER ONLY (Mission B): classify a dispatch consume while the branch
     * it just executed is still committed in RX_DELAY_PENDING/RX_DELAY_TARGET
     * (the PC bookkeeping below consumes them). Reads only; mutates nothing
     * in the device or ucode worlds and emits no stream event.             */
    if (insn == 0x00400008u && RX_DELAY_PENDING)
        rx_observe_dispatch(pc, insn, RX_DELAY_TARGET & 0xFFFu);
    if (RX_DELAY_PENDING) {
        RX_PC = (pc + 4) & 0xFFFu;            /* delay slot runs next */
        RX_DELAY_PENDING = 0;
        RX_TARGET_APPLY = 1;
        RX_ENTERED_AS_DELAY = 1;
    } else if (RX_TARGET_APPLY) {
        RX_PC = RX_DELAY_TARGET & 0xFFFu;
        RX_TARGET_APPLY = 0;
        RX_ENTERED_AS_DELAY = 0;
    } else {
        RX_PC = (pc + 4) & 0xFFFu;
        RX_ENTERED_AS_DELAY = 0;
    }
    RX_NEXTPC = RX_PC;
    if (__builtin_expect(g_rx_dpc_drain_active, 0))
        rx_dpc_clock_advance();
    if (__builtin_expect((RX_DMA.busy_read | RX_DMA.busy_write) != 0u, 0))
        if (dma_step()) return -1;
    if (rc != IJIM_RSPEXEC_OK) return -1;
    return used;
}

void ijim_rspexec_set_epoch_policy(ijim_rspexec_epoch_policy_t p)
{
    if ((int)p < IJIM_RSPEX_EPOCH_LEGACY_PUMP ||
        (int)p > IJIM_RSPEX_EPOCH_CONCURRENT_HW) p = IJIM_RSPEX_EPOCH_LEGACY_PUMP;
    RX_EPOCH_MODE = (int)p;
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][epoch] advancement locus = %s",
                 RX_EPOCH_MODE == IJIM_RSPEX_EPOCH_SYNC_DRAIN
                     ? "SYNC-DRAIN (step() parks only)"
                     : RX_EPOCH_MODE == IJIM_RSPEX_EPOCH_CONCURRENT_HW
                     ? "CONCURRENT-HW (pump issues at profiled ratio; owner"
                       " ruling 2026-11-24)"
                     : "LEGACY-PUMP (step() issues slots)");
        rx_exec_log(ln);
    }
}
ijim_rspexec_epoch_policy_t ijim_rspexec_epoch_policy(void)
{
    return (ijim_rspexec_epoch_policy_t)RX_EPOCH_MODE;
}

/* [rspTimeRX223] Deterministic tick->cycle budget for the CONCURRENT_HW pump
 * (fixed-point carry: DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM engine cycles per
 * DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN ticks; derivation table beside that
 * constant). Pure function of the tick sequence -- SIMULATED-CLOCK LAW holds
 * absolutely.                                                               */
int64_t ijim_rspexec_pump_budget_for_ticks(uint64_t delta_ticks)
{
    uint64_t raw = RX_RATIO_CARRY + delta_ticks * DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM;
    RX_RATIO_CARRY = raw % DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN;
    return (int64_t)(raw / DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN);
}
/* [rspTimeRX223] Refund cycles a granted budget did NOT spend. CALLER LAW
 * (main.c IDLE-COPROCESSOR EARNS NOTHING): refunds apply ONLY to grants whose
 * window STARTED with the engine RUNNING; halted/broken parking leftovers are
 * discarded there (idle RSP time belongs to the CPU's bus, ares rsp.cpp:37-45
 * thread model), which BOUNDS RX_RATIO_CARRY to the sub-tick residue plus
 * short RUNNING-window leftovers and keeps the effective tick->cycle mapping
 * UNIFORM-RATE within one slice of DEVWIN_RSP_MEASURED_SLOT_RATIO_* — so the bracket-spacing datum below calibrates the RATIO ITSELF with no
 * banked-burst inflation (L8 receipt: naive refund-all banked ~53k boot
 * cycles and burned brackets at local 2.15 c/t, undershooting retail band).  */
void ijim_rspexec_pump_refund(int64_t unused_cycles)
{
    if (unused_cycles > 0)
        RX_RATIO_CARRY += (uint64_t)unused_cycles * DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN;
}

const char *ijim_rspexec_drain_stop_name(ijim_rspexec_drain_stop_t s)
{
    switch (s) {
    case IJIM_RSPDRAIN_STOP_NONE:    return "NONE";
    case IJIM_RSPDRAIN_STOP_BREAK:   return "BREAK";
    case IJIM_RSPDRAIN_STOP_HALT:    return "HALT";
    case IJIM_RSPDRAIN_STOP_REFUSAL: return "REFUSAL";
    case IJIM_RSPDRAIN_STOP_STEP_CAP:return IJIM_RSPEXEC_TOKEN_STEP_CAP;
    default:                         return "?";
    }
}
uint64_t ijim_rspexec_drain_count(void)       { return RX_DRAINS; }
uint64_t ijim_rspexec_drain_slots_total(void) { return RX_DRAIN_SLOTS; }
uint64_t ijim_rspexec_drain_max_slots(void)   { return RX_DRAIN_MAXSLOTS; }
uint64_t ijim_rspexec_step_cap_firings(void)  { return RX_CAP_FIRINGS; }
uint64_t ijim_rspexec_reentry_refusals(void)  { return RX_REENTRY_REFUSALS; }
uint64_t ijim_rspexec_locus_refusals(void)    { return RX_LOCUS_REFUSALS; }
uint64_t ijim_rspexec_pump_issued_slots(void) { return RX_PUMP_SLOTS; }
int      ijim_rspexec_drain_active(void)      { return RX_DRAIN_ACTIVE; }
ijim_rspexec_drain_stop_t ijim_rspexec_last_drain_stop(void)
{
    return (ijim_rspexec_drain_stop_t)RX_LAST_STOP;
}
int64_t ijim_rspexec_last_drain_ticks_charged(void) { return RX_LAST_DRAIN_TICKS; }

/* The reentrancy guard's own named refusal (NOT an engine state latch: the
 * outer drain is legitimately still running, and latching REFUSED there would
 * destroy organic execution of a ucode that merely clears its own halt bit). */
static void rx_note_reentry(const char *context)
{
    RX_REENTRY_REFUSALS++;
    RX_WIT_SEQ++;
    /* [ceCensus] a service request that NEVER became a drain cycle. */
    rx_ce("REENTRY-SUPPRESSED", "ctx=%s pc=0x%03X n=%llu tick=%llu",
          context ? context : "?", RX_PC & 0xFFFu,
          (unsigned long long)RX_REENTRY_REFUSALS,
          (unsigned long long)rx_ce_tick());
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][refusal] rc=%s context=%s pc=0x%03x slots_so_far=%llu"
                 " — service request SUPPRESSED (no recursion, no double issue)",
                 IJIM_RSPEXEC_TOKEN_REENTRY, context ? context : "?",
                 RX_PC & 0xFFFu, (unsigned long long)RX_DRAIN_SLOTS);
        rx_exec_log(ln);
    }
}

int64_t ijim_rspexec_drain(int64_t insn_budget)
{
    if (!RX_ARMED) return -1;
    rx_async_sync(1);
    rx_retire_pending();   /* [rspLatencyY217] FIFO order vs next epoch kept */
    if (insn_budget <= 0) insn_budget = (int64_t)IJIM_RSPEXEC_DRAIN_CAP;
    if (RX_STATE != IJIM_RSPEX_ST_RUNNING) return 0;   /* nothing to advance */
    if (RX_DRAIN_ACTIVE) {          /* NAMED refusal, never recursion        */
        rx_note_reentry("drain-while-draining");
        return -1;
    }
    uint64_t t0 = RX_CLOCK ? ijim_clock_now(RX_CLOCK) : 0ull;
    RX_DRAIN_ACTIVE = 1;
    RX_DRAINS++;
    RX_WIT_SEQ++;
    int64_t slots = 0;
    int cap_hit = 0;
    int jit_bail = 0;
    while (RX_STATE == IJIM_RSPEX_ST_RUNNING) {
        if (slots >= insn_budget) { cap_hit = 1; break; }
        if (!jit_bail && !RX_DELAY_PENDING && !RX_TARGET_APPLY && !RX_ENTERED_AS_DELAY &&
            g_rx_st_hi == 0u && g_rx_fast_dmem && g_rx_fast_imem) {
            int64_t jslots = 0;
            int jstop = 0;
            int64_t jcyc = rx_jit_run(INT64_MAX / 4, insn_budget - slots,
                                      rx_next_event_cycle(), 0, &jslots, &jstop);
            if (jcyc > 0) {
                RX_NEXTPC = RX_PC;
                RX_DRAIN_SLOTS += (uint64_t)jslots;
                slots += jslots;
                if (jstop == 0) jit_bail = 1;
                continue;
            }
            if (jstop == 0) jit_bail = 1;
        }
        if (rx_issue_slot(0) < 0) break;      /* named refusal already latched*/
        slots++;
    }
    if (cap_hit && RX_STATE == IJIM_RSPEX_ST_RUNNING) {
        /* HARD BUDGET EXHAUSTED: named refusal + partial-state disclosure.
         * Never silent truncation (contract §7 row "step-budget exhaustion"). */
        RX_CAP_FIRINGS++;
        RX_WIT_SEQ++;
        rx_refuse(IJIM_RSPEXEC_REFUSE_STEP_CAP, 0u, (uint32_t)slots, RX_PC);
        {
            char ln[256];
            snprintf(ln, sizeof ln,
                     "[rspexec][refusal] %s budget=%lld issued=%lld PARTIAL STATE:"
                     " pc=0x%03x cycles=%llu total_insn=%llu state=RUNNING"
                     " dma_busy=%u dpc_kicks=%d — epoch NOT complete, NO break,"
                     " NO signal claimed",
                     IJIM_RSPEXEC_TOKEN_STEP_CAP, (long long)insn_budget,
                     (long long)slots, RX_PC & 0xFFFu,
                     (unsigned long long)RX_CYCLES,
                     (unsigned long long)RX_INSN,
                     ijim_rspexec_dma_busy(), ijim_rspexec_dpc_list_kicks());
            rx_exec_log(ln);
        }
    }
    if (RX_STATE == IJIM_RSPEX_ST_BROKEN) RX_LAST_STOP = IJIM_RSPDRAIN_STOP_BREAK;
    else if (RX_STATE == IJIM_RSPEX_ST_HALTED) RX_LAST_STOP = IJIM_RSPDRAIN_STOP_HALT;
    else if (RX_STATE == IJIM_RSPEX_ST_REFUSED)
        RX_LAST_STOP = cap_hit ? IJIM_RSPDRAIN_STOP_STEP_CAP
                               : IJIM_RSPDRAIN_STOP_REFUSAL;
    else RX_LAST_STOP = IJIM_RSPDRAIN_STOP_NONE;
    if ((uint64_t)slots > RX_DRAIN_MAXSLOTS) RX_DRAIN_MAXSLOTS = (uint64_t)slots;
    uint64_t t1 = RX_CLOCK ? ijim_clock_now(RX_CLOCK) : 0ull;
    RX_LAST_DRAIN_TICKS = (int64_t)(t1 - t0);       /* MUST be 0 (§8 law)     */
    RX_DRAIN_ACTIVE = 0;
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][drain] #%llu slots=%llu stop=%s pc=0x%03x"
                 " cycles=%llu ticks_charged=%lld",
                 (unsigned long long)RX_DRAINS, (unsigned long long)slots,
                 ijim_rspexec_drain_stop_name(
                     (ijim_rspexec_drain_stop_t)RX_LAST_STOP),
                 RX_PC & 0xFFFu, (unsigned long long)RX_CYCLES,
                 (long long)RX_LAST_DRAIN_TICKS);
        rx_exec_log(ln);
        /* [ceCensus] drain-cycle ordinal + completion counter AFTER the epoch
         * (pair-vs-list spine: DRAIN#n vs BREAK comp=#m vs kick ledger). */
        rx_ce("DRAIN", "#%llu slots=%llu stop=%s comp_after=%llu sig=0x%02X"
              " state=%d tick=%llu cyc=%llu", (unsigned long long)RX_DRAINS,
              (unsigned long long)slots,
              ijim_rspexec_drain_stop_name(
                  (ijim_rspexec_drain_stop_t)RX_LAST_STOP),
              (unsigned long long)RX_SP_COMPLETIONS, rx_ce_sig(),
              (int)RX_STATE, (unsigned long long)rx_ce_tick(),
              (unsigned long long)RX_CYCLES);
    }
    return slots;
}

/* The halt-clear -> RUNNING service point (PRE-2026 contract §8): every place
 * the pair law can leave the engine RUNNING funnels here, so ONE locus
 * advances the epoch under the SYNC policy. LEGACY and CONCURRENT_HW are both
 * no-ops HERE: their sole issue locus is the pump in ijim_rspexec_step().
 * [rspTimeRX223] OWNER RULING 2026-11-24: in CONCURRENT_HW the halt-clear
 * access ARMS the epoch and executes NOTHING inside itself -- like real
 * hardware, where writing SP_STATUS to clear the halt merely releases the
 * RSP thread, which then earns cycles concurrently with the CPU.            */
static void rx_service_epoch(const char *context)
{
    if (RX_EPOCH_MODE != IJIM_RSPEX_EPOCH_SYNC_DRAIN) return;
    if (RX_STATE != IJIM_RSPEX_ST_RUNNING) return;
    if (RX_DRAIN_ACTIVE) {          /* ucode-side self halt-clear mid-epoch  */
        rx_note_reentry(context);
        return;
    }
    (void)ijim_rspexec_drain((int64_t)IJIM_RSPEXEC_DRAIN_CAP);
}


/* ========================= lifecycle / facade ========================== */
ijim_rspexec_rc_t ijim_rspexec_init(const ijim_clock_t *clock, ijim_mq *retq)
{
    rx_async_sync(1);
    if (!ijim_devwin_is_armed()) return IJIM_RSPEXEC_REFUSE_NOT_ARMED;
    if (!clock || !retq) return IJIM_RSPEXEC_REFUSE_MISSING_INPUT;
    RX_CLOCK = clock;
    RX_RETQ = retq;
    /* power-on constants (rsp.cpp:121-150): the dmem/imem arrays belong to
     * devwin (its reset installs the cited power-on fill 0xFF dmem / imem
     * fill); we reset the engine view. */
    RX_ST.halted = 1; RX_ST.broken = 0; RX_ST.full = 0;
    RX_ST.single_step = 0; RX_ST.interrupt_on_break = 0; RX_ST.semaphore = 0;
    RX_ST.pc = 0;
    for (int i = 0; i < 8; i++) RX_ST.signal[i] = 0;
    memset(&RX_DMA, 0, sizeof RX_DMA);
    memset(RX_GPR, 0, sizeof RX_GPR);
    RX_PC = 0; RX_NEXTPC = 0;
    RX_DELAY_PENDING = 0; RX_DELAY_TARGET = 0;
    RX_TARGET_APPLY = 0; RX_ENTERED_AS_DELAY = 0;
    RX_CYCLES = 0; RX_INSN = 0; RX_SEQ = 0; RX_REFUSALS = 0;
    rx_vec_reset();   /* VU file + divpair tables + vec census (lane W1) */
    N_EVENTS = 0; N_EXECLOG = 0; HAVE_REFUSAL = 0;
    RX_EVENTS_PAST_CAP = 0;   /* [rs126] LOUD-starvation census reset      */
    REFUSALS_SERVICED = 0;
    memset(&RX_TAP, 0, sizeof RX_TAP);
    RX_SP_EVENT_POSTED = 0; RX_RETQ_WOKEN = 0;
    memset(&g_rx_pend, 0, sizeof g_rx_pend);   /* [rspLatencyY217] power-on:
        * no edge may survive a re-arm into a new world un-delivered. */
    g_rx_pend_head = g_rx_pend_n = 0u;
    /* [spPairDeliveryFX315] pair-composition chain re-powers with the engine
     * (same posture as RX_SP_COMPLETIONS directly below): no cross-world
     * answer joint may leak across an init boundary. */
    g_rx_last_answer_tick = 0; g_rx_last_answer_valid = 0;
    RX_SP_COMPLETIONS = 0;  /* [vp108-C] re-powered with the engine, exactly
                             * as pi.c re-powers g_pi_completions in its init */
    /* [dr71] advancement bookkeeping re-powered with the engine (the POLICY
     * itself is host-driver configuration and deliberately survives a power
     * cycle: src/app/main.c selects it once at the arming site).            */
    RX_DRAIN_ACTIVE = 0;
    RX_DRAINS = 0; RX_DRAIN_SLOTS = 0; RX_DRAIN_MAXSLOTS = 0;
    RX_CAP_FIRINGS = 0; RX_REENTRY_REFUSALS = 0; RX_LOCUS_REFUSALS = 0; RX_WIT_SEQ = 0;
    RX_PUMP_SLOTS = 0; RX_LAST_DRAIN_TICKS = 0; RX_LAST_STOP = 0;
    RX_RATIO_CARRY = 0; RX_EPOCH_ISSUED = 0;   /* [rspTimeRX223] re-powered    */
    rx_trapmon_reset();
    DEVWIN_BASE_REFUSALS = ijim_devwin_rsp_exec_refusals();
    rx_dpc_reset();
    ijim_rspexec_task_reset();
    rx_jit_reset();
    RX_ARMED = 1;
    RX_STATE = IJIM_RSPEX_ST_HALTED;
    {   /* cited-power-on equivalence guard: while the engine has never run,
         * the LIVE composition and devwin's frozen-latch SP_STATUS read must
         * agree (both derive from the same cited rsp.cpp:129-137). */
        uint32_t live = ijim_rspexec_compose_status();
        uint32_t dw = 0;
        ijim_devwin_read32(WIN_IO | 0x10u, &dw);
        if (dw != live) { RX_ARMED = 0; RX_STATE = IJIM_RSPEX_ST_UNARMED;
                          return IJIM_RSPEXEC_REFUSE_MISSING_INPUT; }
    }
    (void)DEVWIN_BASE_REFUSALS;
    return IJIM_RSPEXEC_OK;
}

int ijim_rspexec_is_armed(void) { return RX_ARMED; }
ijim_rspexec_state_t ijim_rspexec_state(void)
{
    if (rx_async_is_active() && !rx_async_is_worker()) return IJIM_RSPEX_ST_RUNNING;
    return RX_STATE;
}

/* [cpuBlockChargeAX237] RETIRED ACCESSOR: ijim_rspexec_epoch_running() existed ONLY to
 * gate the O-c epoch-window charging variant behind IJIM_RSPEX_CPUCHARGE. Owner ruling
 * ("remove/retire O-c once O-b lands") executed with the default-ON per-basic-block
 * charge in src/exec_core/ijim_exec_mem.c; concurrent-RSP epoch machinery (arm/BREAK/
 * halt/state above) untouched. O-c survives only in git history. */

static ijim_rspexec_rc_t map_dw(ijim_devwin_rc_t rc)
{
    switch (rc) {
    case IJIM_DEVWIN_OK:                     return IJIM_RSPEXEC_OK;
    case IJIM_DEVWIN_DENY_UNMAPPED:          return IJIM_RSPEXEC_REFUSE_WINDOW;
    case IJIM_DEVWIN_DENY_WINDOW_UNMODELED:  return IJIM_RSPEXEC_REFUSE_WINDOW;
    case IJIM_DEVWIN_DENY_OUT_OF_RANGE:      return IJIM_RSPEXEC_REFUSE_WINDOW;
    case IJIM_DEVWIN_DENY_NOT_DEVICE:        return IJIM_RSPEXEC_REFUSE_WINDOW;
    case IJIM_DEVWIN_DENY_ALIGN:             return IJIM_RSPEXEC_REFUSE_ALIGN;
    case IJIM_DEVWIN_DENY_WIDTH:             return IJIM_RSPEXEC_REFUSE_WIDTH;
    case IJIM_DEVWIN_DENY_READONLY:          return IJIM_RSPEXEC_REFUSE_READONLY;
    case IJIM_DEVWIN_DENY_MISSING_INPUT:     return IJIM_RSPEXEC_REFUSE_MISSING_INPUT;
    case IJIM_DEVWIN_DENY_UNMODELED_STATE:   return IJIM_RSPEXEC_REFUSE_UNMODELED_STATE;
    case IJIM_DEVWIN_DENY_UNKNOWN_REG:       return IJIM_RSPEXEC_REFUSE_UNKNOWN_REG;
    default:                                 return IJIM_RSPEXEC_REFUSE_WINDOW;
    }
}

static int sp_reg_of(uint32_t phys) { return (int)((phys & 0x1Fu) >> 2); }

/* RD_LEN / WR_LEN service law (io.cpp:95-118): latch length/count/skip, set
 * full.read/xor full.write, dmaTransferStart. Shared by the CPU bucket and
 * the RSP mtc0 $3/$2 route. */
static void dma_len_write(unsigned reg, uint32_t value)
{
    RX_DMA.pending.length = value & 0xFF8u;            /* bits(3,11) */
    RX_DMA.pending.count  = (value >> 12) & 0xFFu;     /* bits(12,19) */
    RX_DMA.pending.skip   = (value >> 20) & 0xFF8u;    /* bit(23,31)->(3,11) */
#ifdef RX_EPOCH_PLANT_LENSEL
    /* PLANT (NEVER defined in normal builds; battery: make plants): the
     * RD_LEN/WR_LEN role select inverted. Both captured epochs arm every
     * ONE of their 9 DMA trios through this switch, so the inversion turns
     * each READ upload into a WRITE: nothing ever lands in DMEM/IMEM, the
     * write-back shadow fills with wrong regions, and the RSP-origin stream
     * tail never emits. Caught by test_rx_epoch2's stream + shadow checks. */
    if (reg == 2) { RX_DMA.full_write = 1; RX_DMA.full_read = 0; }
    else          { RX_DMA.full_read = 1; RX_DMA.full_write = 0; }
#else
    if (reg == 2) { RX_DMA.full_read = 1; RX_DMA.full_write = 0; }
    else          { RX_DMA.full_write = 1; RX_DMA.full_read = 0; }
#endif
    /* [ceCensus] C3 candidate census: every RSP-window staging transfer as
     * its FULL pending quad at strobe time ("pi_dma_read_write_issue_if_idle"
     * family = these 0xA404xxxx trio writes; identity pre-captured so no
     * later guest-RAM read can be needed).
     * [haltClearCF269] ARG-ALIGN FIX (forensic tooling bug found by this lane):
     * the committed format had ELEVEN specifiers but passed drain-active BEFORE
     * the tick value, so every committed row printed the drain flag under the
     * literal label "tick=" (always 0) and silently dropped the real tick as an
     * extra argument — which is exactly why banked L3 ledgers could not ORDER
     * staging events against GO rows. Now drainActive gets its own labeled
     * column and tick=%llu receives rx_ce_tick(). Byte-inert: stderr-only when
     * armed; no engine state touched. */
    rx_ce("DMA-LEN", "reg=%u dram=0x%08X pbus=0x%X region=%u len=0x%03X"
          " cnt=%u skip=0x%03X fullR=%u fullW=%u busyQ=%d drainAct=%d"
          " tick=%llu", reg,
          RX_DMA.pending.dram_addr, RX_DMA.pending.pbus_addr,
          RX_DMA.pending.pbus_region, RX_DMA.pending.length,
          RX_DMA.pending.count, RX_DMA.pending.skip,
          RX_DMA.full_read, RX_DMA.full_write,
          ijim_rspexec_dma_busy(), (int)RX_DRAIN_ACTIVE,
          (unsigned long long)rx_ce_tick());
    dma_transfer_start();                              /* io.cpp:105/117 */
}

ijim_rspexec_rc_t ijim_rspexec_window_write32(uint32_t guest_addr,
                                              uint32_t value, int origin_cpu)
{
    if (!RX_ARMED) return IJIM_RSPEXEC_REFUSE_NOT_ARMED;
    rx_async_sync(1);
    rx_retire_pending();   /* [rspLatencyY217] measured answer-latency flush */
    /* 1. dev_window classifies, witnesses and latches (single bus path). */
    ijim_devwin_rc_t dw = ijim_devwin_write32(guest_addr, value);
    uint32_t phys = ijim_devwin_phys(guest_addr);
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    if (win == IJIM_DEVW_WIN_RSP_MEM) {
        if (dw == IJIM_DEVWIN_OK && (phys & 0x1000u)) rx_jit_invalidate_imem();
        return dw == IJIM_DEVWIN_OK ? IJIM_RSPEXEC_OK : map_dw(dw);
    }
    if (win != IJIM_DEVW_WIN_RSP_IO && win != IJIM_DEVW_WIN_RSP_STATUS)
        return IJIM_RSPEXEC_REFUSE_WINDOW;

    int is_status_port = (win == IJIM_DEVW_WIN_RSP_STATUS);
    int reg = sp_reg_of(phys);

    if (dw == IJIM_DEVWIN_DENY_RSP_EXEC) {
        /* THE bucket (devwin named it: requires running the RSP program).
         * devwin applied NO partial latch (its declared all-or-nothing rule),
         * so we apply the complete cited law — no state is duplicated. */
        REFUSALS_SERVICED++;
        if (is_status_port) return IJIM_RSPEXEC_REFUSE_UNKNOWN_REG;
        if (reg == 4) {
            /* [rspGoM205] devwin applied NOTHING on this bucket, so THIS
             * origin owns the io.cpp:125-126 line pair too (=1). */
            int hc = status_write_law(value, 1, "cpuGO");
            rx_event(0, 4, 1, value, origin_cpu);
            if (hc) { RX_STATE = IJIM_RSPEX_ST_RUNNING;
                      rx_jit_invalidate_imem();
                      RX_SP_EVENT_POSTED = 0;
                      RX_EPOCH_ISSUED = 0;   /* [rspTimeRX223] fresh epoch     */
                      g_rx_issue_tick = rx_ce_tick();  /*[fnFN305] arm joint   */
                      g_rx_dpc_rmask = g_rx_dpc_wmask = 0u;             /*[fnFN305] class reset */
                      /* [dr71] THE halt-clear -> RUNNING service point
                       * (contract §8): under the sync-drain policy the epoch
                       * advances RIGHT HERE, inside this access, charging zero
                       * simulated ticks. */
                      rx_service_epoch("cpu-status-halt-clear");
                      rx_async_launch(); }
            else RX_STATE = RX_ST.broken ? IJIM_RSPEX_ST_BROKEN
                     : RX_ST.halted ? IJIM_RSPEX_ST_HALTED : RX_STATE;
            return IJIM_RSPEXEC_OK;
        }
        if (reg == 2 || reg == 3) {
            dma_len_write((unsigned)reg, value);
            rx_event(0, reg, 1, value, origin_cpu);
            return IJIM_RSPEXEC_OK;
        }
        return IJIM_RSPEXEC_REFUSE_UNKNOWN_REG;
    }
    if (dw != IJIM_DEVWIN_OK) return map_dw(dw);

    /* devwin latched it: mirror the engine-relevant half of the SAME law.
     * (tests/rsp_exec property-tests that both views agree for every
     * no-halt-clear STATUS write.) */
    if (is_status_port) {
        if (reg == 0) {                    /* PC_REG: io.cpp:192-195 */
            RX_ST.pc = value & 0xFFCu;
            RX_PC = RX_ST.pc;
            RX_NEXTPC = (RX_PC + 4) & 0xFFFu;
            /* [haltClearCF269] _DBG census row for the SOLE PC authorship
             * seam (ares rsp/io.cpp:192-196): lets the cf_rsp_f8 retail join
             * verify "PC written before GO with pc_top==" in both worlds at
             * the audio launches. stderr-only when CE armed; world-inert. */
            rx_ce("PC-WR", "v=0x%08X latched=0x%03X origin_cpu=%d tick=%llu",
                  value, RX_ST.pc & 0xFFFu, origin_cpu,
                  (unsigned long long)rx_ce_tick());
            rx_event(0, 8, 1, value, origin_cpu);
        }
        return IJIM_RSPEXEC_OK;
    }
#ifdef RS48_SPSTORE_DBG
    {   /* forensic-only store trace (build-local variant flag, NEVER set in
         * default or leg builds): names every guest-authored SP-window word */
        extern int printf(const char *, ...);
        printf("[rs48dbg] SP-WRITE reg=%d val=0x%08X\n", reg, value);
    }
#endif
    switch (reg) {
    case 0: RX_DMA.pending.pbus_addr = value & 0xFF8u;        /* io.cpp:88 bit(3,11) */
            RX_DMA.pending.pbus_region = (value >> 12) & 1u;
            rx_event(0, 0, 1, value, origin_cpu); break;
#ifdef RX_EPOCH_PLANT_DRAMMASK
    /* PLANT (NEVER defined in normal builds; battery: make plants): the
     * DRAM-address clamp (pinned io.cpp:92 bits(3,23)) replaced by a
     * 4-byte-granular mask. Every unaligned task-data trio (0x006b1108 /
     * 0x006b1318 / 0x000542b8 ...) then stages the WRONG 8-byte-shifted
     * bytes; the ucode's own derived endpoints (read back from staged
     * data) diverge VALUE-wise from the capture mid-stream, the boundary
     * DMEM continuity and both anchor digests fail, and neither epoch
     * ever BREAKs. Caught by test_rx_epoch2's stream + digest checks. */
    case 1: RX_DMA.pending.dram_addr = value & 0xFFFFFFF0u;
#else
    case 1: RX_DMA.pending.dram_addr = value & 0x00FFFFF8u;  /* io.cpp:92 */
#endif
            rx_event(0, 1, 1, value, origin_cpu); break;
    case 4: { /* [rspGoM205] devwin's ic15 path moved the MI line for this
               * ALREADY-LATCHED write (:2045-2046): mirror must NOT re-apply
               * the pair (=0), one-side-effect law. */
              int hc2 = status_write_law(value, 0, "cpuMirror");
            rx_event(0, 4, 1, value, origin_cpu);
            RX_STATE = RX_ST.broken ? IJIM_RSPEX_ST_BROKEN
                     : RX_ST.halted ? IJIM_RSPEX_ST_HALTED
                     : IJIM_RSPEX_ST_RUNNING;
            /* [dr71] completeness: if a pair-law halt-clear ever reaches
             * RUNNING through THIS latch mirror, the same single locus serves
             * it (guarded: ordinary in-epoch STATUS writes never re-enter). */
            if (hc2) {                           /*[fnFN305] bookkeeping wrap  */
              g_rx_issue_tick = rx_ce_tick();    /* arm joint                  */
              g_rx_dpc_rmask = g_rx_dpc_wmask = 0u;               /* class reset                */
              rx_service_epoch("cpu-status-latch-mirror");
              rx_async_launch();
            }
            break; }
    case 7: RX_ST.semaphore = 0;                             /* io.cpp:160 */
            rx_event(0, 7, 1, value, origin_cpu); break;
    default: break;      /* FULL/BUSY writes refused READONLY by devwin above
                          * (io.cpp:150-156) via map_dw */
    }
    return IJIM_RSPEXEC_OK;
}

ijim_rspexec_rc_t ijim_rspexec_window_read32(uint32_t guest_addr,
                                             uint32_t *out, int origin_cpu)
{
    if (!RX_ARMED) return IJIM_RSPEXEC_REFUSE_NOT_ARMED;
    if (!out) return IJIM_RSPEXEC_REFUSE_ALIGN;
    rx_async_sync(0);
    rx_retire_pending();   /* [rspLatencyY217] status-poll density = primary
                            * high-frequency delivery path in relay regions */
    uint32_t dwv = 0;
    /* witness first; VALUES for the RSP IO/STATUS windows come from the LIVE
     * view (devwin's frozen-latch copy never sees engine progression — its
     * own header declares this, ijim_devwin.h:81-85 "stays 0: engine never
     * runs"). */
    ijim_devwin_rc_t dw = ijim_devwin_read32(guest_addr, &dwv);
    uint32_t phys = ijim_devwin_phys(guest_addr);
    ijim_devw_window_t win = ijim_devwin_window_of(guest_addr);
    (void)dw;
    if (win == IJIM_DEVW_WIN_RSP_MEM) {
        if (dw != IJIM_DEVWIN_OK) return map_dw(dw);
        *out = dwv;
        return IJIM_RSPEXEC_OK;
    }
    if (win != IJIM_DEVW_WIN_RSP_IO && win != IJIM_DEVW_WIN_RSP_STATUS)
        return IJIM_RSPEXEC_REFUSE_WINDOW;
    int is_status_port = (win == IJIM_DEVW_WIN_RSP_STATUS);
    int reg = sp_reg_of(phys);

    if (is_status_port) {
        if (reg == 0) {
            /* io.cpp:171-177: halted -> pc; else random(). random() is not a
             * deterministic model answer: REFUSE (devwin takes the same
             * stance with DENY-UNMODELED-STATE, ijim_devwin.c
             * rsp_status_read). */
            if (!RX_ST.halted) {
                rx_refuse(IJIM_RSPEXEC_REFUSE_UNMODELED_STATE,
                          guest_addr, 0, RX_PC);
                return IJIM_RSPEXEC_REFUSE_UNMODELED_STATE;
            }
            *out = RX_ST.pc;
        } else {
            *out = 0;                     /* IBIST empty case io.cpp:180-182 */
        }
        rx_event(0, 8, 0, *out, origin_cpu);
        return IJIM_RSPEXEC_OK;
    }
    switch (reg) {
    case 0: *out = RX_DMA.current.pbus_addr |               /* io.cpp:13-17 */
                    (RX_DMA.current.pbus_region ? 0x1000u : 0u); break;
    case 1: *out = RX_DMA.current.dram_addr; break;          /* io.cpp:19-22 */
    case 2: case 3: *out = RX_DMA.current.length |          /* io.cpp:24-29 */
                    (RX_DMA.current.count << 12) |
                    (RX_DMA.current.skip << 20); break;
    case 4: *out = ijim_rspexec_compose_status();            /* io.cpp:31-49 */
             /* [ceCensus] THE ticket-gate readback as the CPU-origin reader
              * receives it (game ISR leg tests val & 0x300). */
             rx_ce("ST-RD", "org=CPU val=0x%08X sig=0x%02X gate0x300=%d"
                   " tick=%llu", *out, rx_ce_sig(), (int)((*out >> 8) & 0x3u),
                   (unsigned long long)rx_ce_tick());
             break;
    case 5: *out = ijim_rspexec_dma_full() ? 1u : 0u; break; /* io.cpp:51-55 */
    case 6: *out = ijim_rspexec_dma_busy() ? 1u : 0u; break; /* io.cpp:56-59 */
    case 7: *out = RX_ST.semaphore & 1u;                     /* io.cpp:61-66 */
            RX_ST.semaphore = 1; break;
    default: return IJIM_RSPEXEC_REFUSE_UNKNOWN_REG;
    }
    rx_event(0, reg, 0, *out, origin_cpu);
    return IJIM_RSPEXEC_OK;
}

/* ================================ SCC route ============================
 * interpreter-scc.cpp:1-11: rd<8 -> rsp.ioRead/ioWrite((rd&7)<<2);
 * rd>=8 -> rdp.readWord/writeWord((rd&7)<<2). Origin RSP-side
 * (origin_cpu=0; pinned tag rule io.cpp:100 `&thread != this`). */
uint32_t ijim_rspexec_cop0_read(unsigned rd)
{
    if (!rx_async_is_worker()) rx_async_sync(1);
    rx_retire_pending();   /* [rspLatencyY217] in-epoch mfc0 visits flush too */
    if (rd & 8) {
        /* [fairnessSpanFN305] upper-window READ evidence: polls land here.
         * Pure bitmask bookkeeping, no answer influence. */
        if (RX_STATE == IJIM_RSPEX_ST_RUNNING)
            g_rx_dpc_rmask |= 1u << (rd & 7u);
        return rx_dpc_read(rd & 7);
    }
    switch (rd & 7) {
    case 0: return RX_DMA.current.pbus_addr |
                   (RX_DMA.current.pbus_region ? 0x1000u : 0u);
    case 1: return RX_DMA.current.dram_addr;
    case 2: case 3:
        return RX_DMA.current.length | (RX_DMA.current.count << 12) |
               (RX_DMA.current.skip << 20);
    case 4: { uint32_t v = ijim_rspexec_compose_status();
              /* [ceCensus] RSP-side self-read of STATUS (in-epoch mfc0 $12). */
              rx_ce("ST-RD", "org=RSP val=0x%08X sig=0x%02X gate0x300=%d"
                    " tick=%llu", v, rx_ce_sig(), (int)((v >> 8) & 0x3u),
                    (unsigned long long)rx_ce_tick());
              rx_event(0, 4, 0, v, 0); return v; }
    case 5: return ijim_rspexec_dma_full() ? 1u : 0u;
    case 6: { uint32_t v = ijim_rspexec_dma_busy() ? 1u : 0u;
              rx_event(0, 6, 0, v, 0); return v; }
    case 7: { uint32_t v = RX_ST.semaphore & 1u; RX_ST.semaphore = 1;
              rx_event(0, 7, 0, v, 0); return v; }
    }
    return 0;
}

void ijim_rspexec_cop0_write(unsigned rd, uint32_t value)
{
    if (!rx_async_is_worker()) rx_async_sync(1);
    rx_retire_pending();   /* [rspLatencyY217] */
    if (rd & 8) {
        /* [fairnessSpanFN305] upper-window WRITE evidence: device-driving
         * DPC traffic ($C/$D aliases normalized away upstream, so idx here is
         * true DPC regs only). Pure bitmask bookkeeping, class routing datum
         * — feeds NO register answer and NO control flow. */
        if (RX_STATE == IJIM_RSPEX_ST_RUNNING)
            g_rx_dpc_wmask |= 1u << (rd & 7u);
        rx_dpc_write(rd & 7, value); return; }
    switch (rd & 7) {
    case 0: RX_DMA.pending.pbus_addr = value & 0xFF8u;        /* io.cpp:88 bit(3,11) */
            RX_DMA.pending.pbus_region = (value >> 12) & 1u;
            rx_event(0, 0, 1, value, 0); break;
#ifdef RX_EPOCH_PLANT_DRAMMASK
    case 1: RX_DMA.pending.dram_addr = value & 0xFFFFFFF0u;   /* PLANT twin */
#else
    case 1: RX_DMA.pending.dram_addr = value & 0x00FFFFF8u;  /* io.cpp:92 */
#endif
            up487_cop0_latch(value, RX_DMA.pending.dram_addr); /*[winRspLatchUP487]*/
            rx_event(0, 1, 1, value, 0); break;
    case 2: case 3:
            dma_len_write(rd & 7u, value);
            rx_event(0, (int)(rd & 7u), 1, value, 0); break;
    case 4: { /* [rspGoM205] RSP-origin mtc0 $4/$12 STATUS writes never pass
               * through devwin's CPU decode at all -> this origin owns the
               * io.cpp:125-126 line pair (=1), exactly as pinned MTC0 ->
               * ioWrite routes it (interpreter-scc.cpp:9-12). */
              int hc = status_write_law(value, 1, "rspMTC0");
            rx_event(0, 4, 1, value, 0);
            if (hc) { RX_STATE = IJIM_RSPEX_ST_RUNNING;
                      rx_jit_invalidate_imem();
                      RX_SP_EVENT_POSTED = 0;
                      RX_EPOCH_ISSUED = 0;   /* [rspTimeRX223] fresh epoch     */
                      g_rx_issue_tick = rx_ce_tick();  /*[fnFN305] arm joint   */
                      g_rx_dpc_rmask = g_rx_dpc_wmask = 0u;             /*[fnFN305] class reset */
                      /* RSP-origin StartGo/halt-clear. Reached ONLY from
                       * inside an epoch, so under the sync policy this is by
                       * construction the guarded nested-service case: named
                       * refusal, no recursion, and the pair law above still
                       * applies ORGANICALLY to the halt bit. */
                      rx_service_epoch("rsp-mtc0-status-halt-clear"); }
            else RX_STATE = RX_ST.broken ? IJIM_RSPEX_ST_BROKEN
                     : RX_ST.halted ? IJIM_RSPEX_ST_HALTED : RX_STATE;
            break; }
    case 7: RX_ST.semaphore = 0;                             /* io.cpp:160 */
            rx_event(0, 7, 1, value, 0); break;
    default: break;      /* FULL/BUSY: read-only no-op writes io.cpp:150-156 */
    }
}

/* ============================ BREAK / events ============================ */
/* [rspLatencyY217] Release ONE pending completion edge: the SAME three
 * effects the pre-law code performed inline at BREAK (cited provenance row
 * rsp.break.epilogue unchanged), just landed at the measured retail-plausible
 * phase. Identity fields ride the snapshots taken AT the real BREAK so no
 * later-state read ever feeds the ticket-gate witness (ceCensus law). */
static void rx_release_pending_edge(const rx_pend_edge_t *e)
{
    ijim_mq_send(RX_RETQ, (void *)(intptr_t)IJIM_OS_EVENT_SP,
                 IJIM_MESG_BLOCK);
    RX_SP_EVENT_POSTED = 1;
    RX_SP_COMPLETIONS++;   /* [vp108-C] completion-time truth for the
                            * composition root's MI SP line drive */
    rx_ce("BREAK", "comp=%llu iob=1 halt=1 broken=1 sig=0x%02X pc=0x%03X"
          " tick=%llu lag=%u break_cyc=%llu", (unsigned long long)RX_SP_COMPLETIONS,
          e->sig_snap, e->pc_snap,
          (unsigned long long)rx_ce_tick(),
          (unsigned)DEVWIN_RSP_RESIDUAL_ANSWER_LAG_TICKS,
          (unsigned long long)e->cyc_snap);
    /* [haltClearCF269] full machine picture at each real break while the
     * step-trace leg is armed (stderr-only; pure reads of committed state). */
    if (g_rx_st_hi) rx_break_snapshot(e);
}
/* Lazy retire against the SIMULATED clock (ai_lazy_retire doctrine): every
 * engine entry flushes edges whose deadline has passed. Popping BEFORE the
 * send makes re-entry through a woken consumer harmless. */
int ijim_rspexec_has_pending_sp(void) { return g_rx_pend_n != 0u; }
static void rx_retire_pending(void)
{
    if (rx_async_is_worker()) return;
    if (!g_rx_pend_n || !RX_CLOCK) return;
    uint64_t now = ijim_clock_now(RX_CLOCK);
    while (g_rx_pend_n && g_rx_pend[g_rx_pend_head].deadline <= now) {
        rx_pend_edge_t e = g_rx_pend[g_rx_pend_head];
        g_rx_pend[g_rx_pend_head].armed = 0;
        g_rx_pend_head = (g_rx_pend_head + 1u) % 4u;
        g_rx_pend_n--;
        rx_release_pending_edge(&e);
    }
}
void ijim_rspexec_break_raised(void)
{
    /* interpreter-ipu.cpp:54-58 */
    RX_ST.halted = 1;
    RX_ST.broken = 1;
    RX_STATE = IJIM_RSPEX_ST_BROKEN;
    if (RX_ST.interrupt_on_break) {
        /* [rspTimeRX223] [rspLatencyY217] The posting is ARMED here against
         * the REAL interpreter BREAK (sole origin unchanged; zero synthetic
         * completions) and LANDED by rx_retire_pending(). Under the retired
         * zero-tick epoch a +1,248t compensation constant carried retail's
         * measured answer phase; under CONCURRENT_HW that phase is EMERGENT
         * (the epoch itself consumed DEVWIN_RSP_MEASURED_SLOT_RATIO-mapped
         * sim-time to reach this BREAK), so the residual shift is ZERO — see
         * the subsumption block beside this file's constants table. */
        unsigned slot = (g_rx_pend_head + g_rx_pend_n) % 4u;
        if (g_rx_pend_n == 4u) {   /* NEVER observed: >3 un-visited epochs.
                                    * Never drop a completion: deliver the
                                    * oldest early, loudly. */
            rx_ce("PEND-OVERFLOW", "forced release comp=%llu tick=%llu",
                  (unsigned long long)(RX_SP_COMPLETIONS + 1ull),
                  (unsigned long long)rx_ce_tick());
            rx_pend_edge_t old = g_rx_pend[g_rx_pend_head];
            g_rx_pend[g_rx_pend_head].armed = 0;
            g_rx_pend_head = (g_rx_pend_head + 1u) % 4u;
            g_rx_pend_n--;
            rx_release_pending_edge(&old);
            slot = (g_rx_pend_head + g_rx_pend_n) % 4u;
        }
        { const uint64_t brk_t = rx_ce_tick();
          const unsigned kl = g_rx_dpc_wmask ? 1u : 0u;
          const uint32_t law = kl ? RSP_SERVICE_LAW_GFX_TICKS
                                  : RSP_SERVICE_LAW_AUDIO_TICKS;
          /* [fairnessSpanFN305] THE LAW AT THE ANSWER SITE (measured-min-hold,
           * NEVER shortens): visible answer tick = max(break+lag, issue+law).
           * Non-extended epochs keep the pre-FN face BYTE-IDENTICALLY (no
           * STATUS masking, same deadline) so only instances faster than their
           * retail class median move. */
          const uint64_t dl_break = brk_t + DEVWIN_RSP_RESIDUAL_ANSWER_LAG_TICKS;
          const uint64_t dl_law   = g_rx_issue_tick + (uint64_t)law;
          const int ext = dl_law > dl_break;
          /* [spPairDeliveryFX315] PAIR-COMPOSITION FLOOR at the answer site:
           * successive VISIBLE answers may never land closer than the retail-
           * witnessed intra-field pair floor (CAPPROV fx315-sp-pair-composition
           * block above). Chained off the previous COMMITTED deadline, so N
           * back-to-back BREAKs serialize into N distinct response windows as
           * silicon's dual-channel fields witness them. Never shortens; fires
           * zero times under single-completion-per-field supply. */
          const uint64_t dl_fn = ext ? dl_law : dl_break;
          const uint64_t dl = ijim_rsp_pair_law(dl_fn, g_rx_last_answer_tick,
                                                g_rx_last_answer_valid);
          g_rx_last_answer_tick = dl;      /* chain joint for the next arm    */
          g_rx_last_answer_valid = 1;
          if (rx_async_is_worker()) {
              g_rx_async_pend_edge = (rx_pend_edge_t){ 1,
                  dl,
                  rx_ce_sig(), RX_PC & 0xFFFu, RX_CYCLES,
                  g_rx_issue_tick, law, kl, 1u };
              g_rx_async_pend_armed = 1;
          } else {
              g_rx_pend[slot] = (rx_pend_edge_t){ 1,
                  dl,
                  rx_ce_sig(), RX_PC & 0xFFFu, RX_CYCLES,
                  g_rx_issue_tick, law, kl, (unsigned)(dl > dl_break) };
              g_rx_pend_n++;
          }
          if (rx_fn_dbg())
              fprintf(stderr, "[fnFN305] SPAN comp=%llu class=%s issue=%llu"
                      " brk=%llu run_span=%llu law_hold=%u extended=%d dl=%llu"
                      " rd_mask=0x%02X wr_mask=0x%02X pc=0x%03X sig=0x%X\n",
                      (unsigned long long)(RX_SP_COMPLETIONS + 1ull),
                      kl ? "GFX" : "AUDIO",
                      (unsigned long long)g_rx_issue_tick,
                      (unsigned long long)brk_t,
                      (unsigned long long)(brk_t - g_rx_issue_tick),
                      (unsigned)law, ext,
                      (unsigned long long)dl,
                      g_rx_dpc_rmask, g_rx_dpc_wmask,
                      (unsigned)(RX_PC & 0xFFFu), rx_ce_sig());
          if (rx_fn_dbg() && dl != dl_fn)   /* floor FIRED (never here-world) */
              fprintf(stderr, "[fxFX315] PAIRLAW comp=%llu dl_fn=%llu dl=%llu"
                      " gap_floor=%u held_extra=%llu\n",
                      (unsigned long long)(RX_SP_COMPLETIONS + 1ull),
                      (unsigned long long)dl_fn, (unsigned long long)dl,
                      (unsigned)RSP_PAIR_LAW_MIN_ANSWER_GAP_TICKS,
                      (unsigned long long)(dl - dl_fn));
        }
        { char ln[120];
          snprintf(ln, sizeof ln, "[rspexec][mi] BREAK+interruptOnBreak:"
                 " OS_EVENT_SP armed lag=%ut -> retQueue",
                   (unsigned)DEVWIN_RSP_RESIDUAL_ANSWER_LAG_TICKS);
          rx_exec_log(ln); }
    } else {
        rx_ce("BRK-NOSIG", "iob=0 halt=1 broken=1 sig=0x%02X pc=0x%03X"
              " tick=%llu", rx_ce_sig(), RX_PC & 0xFFFu,
              (unsigned long long)rx_ce_tick());
    }
    rx_event(0, 4, 0, ijim_rspexec_compose_status(), 0);
}

/* ============================ quantum stepping ========================
 * Cooperative handshake per P3 §4 row 4. Slot sequencing mirrors the pinned
 * two-stage deferral (rsp.hpp:352-355 begin()/take() + rsp.cpp:94-104): a
 * taken branch's next slot is its own pc+4 (the MIPS delay slot); the target
 * applies after it. */
#define RX_HALT_QUANTUM 128 /* rsp.cpp:38 step(128) while halted — CITED */

#define RX_ASYNC_MAX_LEAD_TICKS 160000ull

int64_t ijim_rspexec_run_async_chunk(int64_t chunk_budget,
                                     const volatile int *cancel_flag,
                                     uint64_t *done_tick_out)
{
    int64_t spent = 0;
    int jit_bail = 0;
    while (RX_STATE == IJIM_RSPEX_ST_RUNNING && spent < chunk_budget) {
        if (cancel_flag && *cancel_flag) break;
        if (spent + 1 + RX_ENTERED_AS_DELAY > chunk_budget) break;
        if (RX_EPOCH_ISSUED >= (uint64_t)IJIM_RSPEXEC_DRAIN_CAP) {
            RX_CAP_FIRINGS++;
            RX_WIT_SEQ++;
            rx_refuse(IJIM_RSPEXEC_REFUSE_STEP_CAP, 0u,
                      (uint32_t)(RX_EPOCH_ISSUED & 0xFFFFFFFFu), RX_PC);
            break;
        }
        if (!jit_bail && !RX_DELAY_PENDING && !RX_TARGET_APPLY &&
            !RX_ENTERED_AS_DELAY && g_rx_st_hi == 0u &&
            g_rx_fast_dmem && g_rx_fast_imem) {
            int64_t slice = chunk_budget - spent;
            if (slice > 16384) slice = 16384;
            int64_t rem_cap = (int64_t)((uint64_t)IJIM_RSPEXEC_DRAIN_CAP - RX_EPOCH_ISSUED);
            int64_t jslots = 0;
            int jstop = 0;
            int64_t jcyc = rx_jit_run(slice, rem_cap, rx_next_event_cycle(),
                                      1, &jslots, &jstop);
            if (jcyc > 0) {
                RX_NEXTPC = RX_PC;
                RX_PUMP_SLOTS += (uint64_t)jslots;
                RX_EPOCH_ISSUED += (uint64_t)jslots;
                spent += jcyc;
                if (jstop == 0) jit_bail = 1;
                continue;
            }
            if (jstop == 0) jit_bail = 1;
        }
        int64_t used = rx_issue_slot(1);
        if (used < 0) break;
        spent += used;
        RX_EPOCH_ISSUED++;
    }
    uint64_t el_ticks =
        ((uint64_t)spent * DEVWIN_RSP_MEASURED_SLOT_RATIO_DEN +
         DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM - 1u) /
        DEVWIN_RSP_MEASURED_SLOT_RATIO_NUM;
    if (done_tick_out) *done_tick_out = g_rx_async_start_tick + el_ticks;
    return spent;
}

static int rx_async_can_launch(void)
{
    return g_rx_ah_on &&
           g_rx_fast_interactive &&
           RX_EPOCH_MODE == IJIM_RSPEX_EPOCH_CONCURRENT_HW &&
           RX_STATE == IJIM_RSPEX_ST_RUNNING &&
           RX_CLOCK != NULL &&
           g_rx_fast_dmem != NULL &&
           g_rx_fast_imem != NULL &&
           g_rx_fast_rdram != NULL &&
           g_rx_fast_rdram_size != 0u &&
           (g_rx_fast_rdram_size & (g_rx_fast_rdram_size - 1u)) == 0u &&
           g_rx_st_hi == 0u &&
           !g_rx_ce_on && !g_rx_fn_on && !g_up487_on &&
           !ijim_rspexec_kicklog_armed() &&
           g_rx_pend_n == 0u &&
           !g_rx_ah.is_active() &&
           !g_rx_ah.is_worker() &&
           RX_EPOCH_ISSUED < (uint64_t)IJIM_RSPEXEC_DRAIN_CAP;
}

static void rx_async_launch(void)
{
    if (!rx_async_can_launch()) return;
    g_rx_async_start_tick     = ijim_clock_now(RX_CLOCK);
    g_rx_async_start_cyc      = RX_CYCLES;
    g_rx_async_saved_fs       = ijim_rspexec_dpc_full_sync_completions();
    g_rx_async_saved_kicks    = ijim_rspexec_dpc_kick_total();
    g_rx_async_saved_wit_seq  = RX_WIT_SEQ;
    g_rx_async_saved_sp_comp  = RX_SP_COMPLETIONS;
    g_rx_async_saved_dma_busy = (RX_DMA.busy_read | RX_DMA.busy_write) ? 1u : 0u;
    g_rx_async_saved_dma_full = (RX_DMA.full_read | RX_DMA.full_write) ? 1u : 0u;
    g_rx_async_pend_armed     = 0;
    g_rx_async_mi_sp_op       = 0;
    g_rx_ah.launch(g_rx_async_start_tick);
}

static void rx_async_sync(int cancel)
{
    if (!g_rx_ah_on || g_rx_ah.is_worker() || !g_rx_ah.is_active()) return;
    g_rx_ah.sync(cancel);
    if (g_rx_async_mi_sp_op == 1) {
        g_rx_async_mi_sp_op = 0;
        ijim_devwin_mi_lower(IJIM_DEVWIN_MI_SP);
    } else if (g_rx_async_mi_sp_op == 2) {
        g_rx_async_mi_sp_op = 0;
        ijim_devwin_mi_raise(IJIM_DEVWIN_MI_SP);
    }
    if (g_rx_async_pend_armed) {
        unsigned slot = (g_rx_pend_head + g_rx_pend_n) % 4u;
        if (g_rx_pend_n == 4u) {
            rx_pend_edge_t old = g_rx_pend[g_rx_pend_head];
            g_rx_pend[g_rx_pend_head].armed = 0;
            g_rx_pend_head = (g_rx_pend_head + 1u) % 4u;
            g_rx_pend_n--;
            rx_release_pending_edge(&old);
            slot = (g_rx_pend_head + g_rx_pend_n) % 4u;
        }
        g_rx_pend[slot] = g_rx_async_pend_edge;
        g_rx_pend_n++;
        g_rx_async_pend_armed = 0;
    }
    RX_RATIO_CARRY = 0;
}

void ijim_rspexec_async_sync(void) { rx_async_sync(1); }

int ijim_rspexec_async_next_tick(uint64_t now, uint64_t *out_tick)
{
    if (!g_rx_ah_on) return 0;
    return g_rx_ah.next_tick(now, out_tick);
}

int64_t ijim_rspexec_step(int64_t cycle_budget)
{
    if (!RX_ARMED) return -1;
    if (rx_async_is_active()) {
        int busy = g_rx_ah.is_busy();
        uint64_t now = RX_CLOCK ? ijim_clock_now(RX_CLOCK) : 0ull;
        if (!busy) {
            if (now >= g_rx_ah.done_tick()) {
                rx_async_sync(0);
                rx_retire_pending();
                if (RX_STATE == IJIM_RSPEX_ST_REFUSED) return -1;
                if (RX_STATE == IJIM_RSPEX_ST_RUNNING) rx_async_launch();
            }
            return cycle_budget;
        }
        if (now >= g_rx_ah.start_tick() + RX_ASYNC_MAX_LEAD_TICKS) {
            rx_async_sync(0);
            rx_retire_pending();
            if (RX_STATE == IJIM_RSPEX_ST_REFUSED) return -1;
            if (RX_STATE == IJIM_RSPEX_ST_RUNNING) rx_async_launch();
        }
        return cycle_budget;
    }
    rx_retire_pending();   /* [rspLatencyY217] pump visits flush expired edges */
    if (cycle_budget <= 0) return 0;
    if (RX_STATE == IJIM_RSPEX_ST_UNARMED || RX_STATE == IJIM_RSPEX_ST_REFUSED)
        return 0;
    if (RX_STATE == IJIM_RSPEX_ST_RUNNING && rx_async_can_launch()) {
        rx_async_launch();
        return cycle_budget;
    }
    int64_t spent = 0;
    if (RX_STATE == IJIM_RSPEX_ST_HALTED || RX_STATE == IJIM_RSPEX_ST_BROKEN) {
        /* parked: cited 128-cycle quanta advance the clock; the DMA engine
         * keeps finishing transfers (rsp.cpp:37-45) */
        int64_t q = cycle_budget < RX_HALT_QUANTUM ? cycle_budget
                                                   : RX_HALT_QUANTUM;
        RX_CYCLES += (uint64_t)q;
        if (__builtin_expect(g_rx_dpc_drain_active, 0))
            rx_dpc_clock_advance();
        if (__builtin_expect((RX_DMA.busy_read | RX_DMA.busy_write) != 0u, 0))
            if (dma_step()) return -1;
        return q;
    }
    /* RUNNING. [dr71] Under the SYNC-DRAIN policy this function is a DEVICE
     * PARKING pump ONLY (provenance row rsp.epoch.stepParking): asking it to
     * advance the instruction stream while the synchronous drain owns the
     * epoch is the second advancement locus, which is either double execution
     * or order nondeterminism, so it REFUSES BY NAME instead.
     * [rspTimeRX223] Under CONCURRENT_HW this IS the sole issue locus: the
     * composition root feeds it ratio-scaled budgets as simulated time passes
     * (ijim_rspexec_pump_budget_for_ticks), and instruction issue resumes its
     * published legacy-pump mechanics UNDER A RUNAWAY GUARD: cumulative issued
     * slots since the epoch entered RUNNING may not exceed
     * IJIM_RSPEXEC_DRAIN_CAP (the ri70 §7/§8 step-cap stands; retirement
     * banner: "IJIM_RSPUCODE_STEP_CAP stands as runaway guard only").        */
    if (RX_EPOCH_MODE == IJIM_RSPEX_EPOCH_SYNC_DRAIN) {
        RX_LOCUS_REFUSALS++;
        RX_WIT_SEQ++;
        rx_refuse(IJIM_RSPEXEC_REFUSE_ISSUE_LOCUS, 0u,
                  (uint32_t)cycle_budget, RX_PC);
        {
            char ln[192];
            snprintf(ln, sizeof ln,
                     "[rspexec][refusal] rc=%s requested_budget=%lld — the"
                     " halt-clear service point owns this epoch (single locus);"
                     " pump may park devices only",
                     IJIM_RSPEXEC_TOKEN_ISSUE_LOCUS,
                     (long long)cycle_budget);
            rx_exec_log(ln);
        }
        return -1;
    }
    int jit_bail = 0;
    while (RX_STATE == IJIM_RSPEX_ST_RUNNING) {
        /* [rspTimeRX223] STRICT NON-OWERSHOOT: the slot about to retire has a
         * KNOWN charge (delay-slot entries cost the cited +1 stall too), so
         * stop before exceeding the grant instead of after. Together with the
         * pump refund this makes the ledger exactly conserving.              */
        if (spent + 1 + RX_ENTERED_AS_DELAY > cycle_budget) break;
        if (RX_EPOCH_ISSUED >= (uint64_t)IJIM_RSPEXEC_DRAIN_CAP) {
            /* HARD BUDGET EXHAUSTED mid-epoch under the sliced executor: same
             * NAMED token + partial-state disclosure discipline as the drain's
             * cap path (§7 trap table). Never silent truncation.             */
            RX_CAP_FIRINGS++;
        RX_WIT_SEQ++;
            rx_refuse(IJIM_RSPEXEC_REFUSE_STEP_CAP, 0u,
                      (uint32_t)(RX_EPOCH_ISSUED & 0xFFFFFFFFu), RX_PC);
            {
                char ln[256];
                snprintf(ln, sizeof ln,
                         "[rspexec][refusal] %s per-epoch cap=%u issued=%llu"
                         " PARTIAL STATE: pc=0x%03x cycles=%llu state=RUNNING"
                         " dma_busy=%u dpc_kicks=%d -- sliced epoch NOT complete,"
                         " NO break, NO signal claimed",
                         IJIM_RSPEXEC_TOKEN_STEP_CAP,
                         (unsigned)IJIM_RSPEXEC_DRAIN_CAP,
                         (unsigned long long)RX_EPOCH_ISSUED, RX_PC & 0xFFFu,
                         (unsigned long long)RX_CYCLES,
                         ijim_rspexec_dma_busy(), ijim_rspexec_dpc_list_kicks());
                rx_exec_log(ln);
            }
            return -1;
        }
        if (!jit_bail && !RX_DELAY_PENDING && !RX_TARGET_APPLY && !RX_ENTERED_AS_DELAY &&
            g_rx_st_hi == 0u && g_rx_fast_dmem && g_rx_fast_imem) {
            int64_t rem_cap = (int64_t)((uint64_t)IJIM_RSPEXEC_DRAIN_CAP - RX_EPOCH_ISSUED);
            int64_t jslots = 0;
            int jstop = 0;
            int64_t jcyc = rx_jit_run(cycle_budget - spent, rem_cap,
                                      rx_next_event_cycle(), 1, &jslots, &jstop);
            if (jcyc > 0) {
                RX_NEXTPC = RX_PC;
                RX_PUMP_SLOTS += (uint64_t)jslots;
                RX_EPOCH_ISSUED += (uint64_t)jslots;
                spent += jcyc;
                if (jstop == 0) jit_bail = 1;
                continue;
            }
            if (jstop == 0) jit_bail = 1;
        }
        int64_t used = rx_issue_slot(1);
        if (used < 0) return -1;
        spent += used;
        RX_EPOCH_ISSUED++;
    }
    return spent;
}

typedef struct {
    ijim_rspexec_status_t    st;
    rx_dma_t                 dma;
    uint32_t                 gpr[32];
    uint32_t                 pc;
    uint32_t                 nextpc;
    int                      delay_pending;
    uint32_t                 delay_target;
    int                      target_apply;
    int                      entered_as_delay;
    uint64_t                 cycles;
    uint64_t                 insn;
    ijim_rspexec_state_t     state;
    ijim_rspexec_ucode_tap_t tap;
    int                      sp_event_posted;
    int                      retq_woken;
    uint64_t                 sp_completions;
    uint64_t                 issue_tick;
    uint32_t                 dpc_rmask;
    uint32_t                 dpc_wmask;
    uint64_t                 last_answer_tick;
    int                      last_answer_valid;
    rx_pend_edge_t           pend[4];
    unsigned                 pend_head;
    unsigned                 pend_n;
    uint64_t                 ratio_carry;
    uint64_t                 epoch_issued;
    rx_vu_t                  vu;
} rx_core_ckpt_t;

size_t ijim_rspexec_ckpt_size(void) {
    return sizeof(rx_core_ckpt_t) + rx_dpc_ckpt_size();
}

int ijim_rspexec_ckpt_save(void *buf, size_t cap) {
    rx_async_sync(1);
    size_t dpc_sz = rx_dpc_ckpt_size();
    if (!buf || cap < sizeof(rx_core_ckpt_t) + dpc_sz) return -1;
    rx_core_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.st                = RX_ST;
    s.dma               = RX_DMA;
    memcpy(s.gpr, RX_GPR, sizeof(RX_GPR));
    s.pc                = RX_PC;
    s.nextpc            = RX_NEXTPC;
    s.delay_pending     = RX_DELAY_PENDING;
    s.delay_target      = RX_DELAY_TARGET;
    s.target_apply      = RX_TARGET_APPLY;
    s.entered_as_delay  = RX_ENTERED_AS_DELAY;
    s.cycles            = RX_CYCLES;
    s.insn              = RX_INSN;
    s.state             = RX_STATE;
    s.tap               = RX_TAP;
    s.sp_event_posted   = RX_SP_EVENT_POSTED;
    s.retq_woken        = RX_RETQ_WOKEN;
    s.sp_completions    = RX_SP_COMPLETIONS;
    s.issue_tick        = g_rx_issue_tick;
    s.dpc_rmask         = g_rx_dpc_rmask;
    s.dpc_wmask         = g_rx_dpc_wmask;
    s.last_answer_tick  = g_rx_last_answer_tick;
    s.last_answer_valid = g_rx_last_answer_valid;
    memcpy(s.pend, g_rx_pend, sizeof(g_rx_pend));
    s.pend_head         = g_rx_pend_head;
    s.pend_n            = g_rx_pend_n;
    s.ratio_carry       = RX_RATIO_CARRY;
    s.epoch_issued      = RX_EPOCH_ISSUED;
    s.vu                = RX_VU;
    memcpy(buf, &s, sizeof(s));
    return rx_dpc_ckpt_save((uint8_t *)buf + sizeof(rx_core_ckpt_t), dpc_sz);
}

int ijim_rspexec_ckpt_load(const void *buf, size_t len) {
    rx_async_sync(1);
    size_t dpc_sz = rx_dpc_ckpt_size();
    if (!buf || len != sizeof(rx_core_ckpt_t) + dpc_sz) return -1;
    rx_core_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    if (s.pend_head >= 4u || s.pend_n > 4u) return -1;
    RX_ST                  = s.st;
    RX_DMA                 = s.dma;
    memcpy(RX_GPR, s.gpr, sizeof(RX_GPR));
    RX_PC                  = s.pc;
    RX_NEXTPC              = s.nextpc;
    RX_DELAY_PENDING       = s.delay_pending;
    RX_DELAY_TARGET        = s.delay_target;
    RX_TARGET_APPLY        = s.target_apply;
    RX_ENTERED_AS_DELAY    = s.entered_as_delay;
    RX_CYCLES              = s.cycles;
    RX_INSN                = s.insn;
    RX_STATE               = s.state;
    RX_TAP                 = s.tap;
    RX_SP_EVENT_POSTED     = s.sp_event_posted;
    RX_RETQ_WOKEN          = s.retq_woken;
    RX_SP_COMPLETIONS      = s.sp_completions;
    g_rx_issue_tick        = s.issue_tick;
    g_rx_dpc_rmask         = s.dpc_rmask;
    g_rx_dpc_wmask         = s.dpc_wmask;
    g_rx_last_answer_tick  = s.last_answer_tick;
    g_rx_last_answer_valid = s.last_answer_valid;
    memcpy(g_rx_pend, s.pend, sizeof(g_rx_pend));
    g_rx_pend_head         = s.pend_head;
    g_rx_pend_n            = s.pend_n;
    RX_RATIO_CARRY         = s.ratio_carry;
    RX_EPOCH_ISSUED        = s.epoch_issued;
    RX_VU                  = s.vu;
    memset(g_rx_imem_dec, 0, sizeof(g_rx_imem_dec));
    rx_jit_invalidate_imem();
    return rx_dpc_ckpt_load((const uint8_t *)buf + sizeof(rx_core_ckpt_t), dpc_sz);
}
