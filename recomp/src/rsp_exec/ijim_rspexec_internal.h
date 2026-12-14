/* ijim_rspexec internal shared state — NOT a public header.
 * Engine state is defined in ijim_rspexec_core.c; ipu/dpc/task files share
 * it through these externs. Nothing here may bypass the dev_window chokepoint
 * (tests/rsp_exec statically enforces it). */
#ifndef IJIM_V2_RSP_EXEC_INTERNAL_H
#define IJIM_V2_RSP_EXEC_INTERNAL_H

#include "rsp_exec/ijim_rspexec.h"
#include <string.h>

/* Guest-space memory ops (all routed through ijim_devwin_read32/write32 at
 * the RSP memory window; byte lanes follow devwin's stored-word convention —
 * see ijim_rspexec_core.c memory-layer header comment). */
uint32_t rspex_dmem_word(uint32_t addr);                 /* addr & 0xFFF     */
void     rspex_dmem_word_write(uint32_t addr, uint32_t v);
uint32_t rspex_dmem_read_u(uint32_t addr, unsigned nbytes); /* 1/2/4 unalgn */
void     rspex_dmem_write_u(uint32_t addr, uint32_t v, unsigned nbytes);
uint32_t rspex_imem_fetch(uint32_t pc);                  /* u12(pc) word     */

/* [perfRealtime] Fast direct LE XOR-3/XOR-2 DMEM/IMEM pointers (armed only
 * after IC15 census via ijim_rspexec_set_fast_mem(1); NULL otherwise). */
extern uint8_t *g_rx_fast_dmem;
extern uint8_t *g_rx_fast_imem;
extern int      g_rx_fast_interactive;
/* [playableDrive] Thread-safe internal clock & async state helpers (zero cost
 * when single-threaded / non-interactive). */
uint64_t rx_internal_tick(void);
int      rx_async_is_active(void);
int      rx_async_is_worker(void);
uint64_t rx_async_saved_fs(void);
uint64_t rx_async_saved_kicks(void);

static inline uint32_t rx_dmem_rd8_fast(uint32_t addr) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1))
        return (uint32_t)g_rx_fast_dmem[(addr & 0xFFFu) ^ 3u];
    return rspex_dmem_read_u(addr, 1u);
}
static inline void rx_dmem_wr8_fast(uint32_t addr, uint32_t v) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        g_rx_fast_dmem[(addr & 0xFFFu) ^ 3u] = (uint8_t)v;
        return;
    }
    rspex_dmem_write_u(addr, v, 1u);
}
static inline uint32_t rx_dmem_rd16_fast(uint32_t addr) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint32_t a = addr & 0xFFFu;
        if (__builtin_expect((a & 1u) == 0u, 1)) {
            uint16_t h; memcpy(&h, g_rx_fast_dmem + (a ^ 2u), 2u);
            return (uint32_t)h;
        }
        return ((uint32_t)g_rx_fast_dmem[a ^ 3u] << 8) |
               (uint32_t)g_rx_fast_dmem[((a + 1u) & 0xFFFu) ^ 3u];
    }
    return rspex_dmem_read_u(addr, 2u);
}
static inline void rx_dmem_wr16_fast(uint32_t addr, uint32_t v) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint32_t a = addr & 0xFFFu;
        if (__builtin_expect((a & 1u) == 0u, 1)) {
            uint16_t h = (uint16_t)v;
            memcpy(g_rx_fast_dmem + (a ^ 2u), &h, 2u);
            return;
        }
        g_rx_fast_dmem[a ^ 3u] = (uint8_t)(v >> 8);
        g_rx_fast_dmem[((a + 1u) & 0xFFFu) ^ 3u] = (uint8_t)v;
        return;
    }
    rspex_dmem_write_u(addr, v, 2u);
}
static inline uint32_t rx_dmem_rd32_fast(uint32_t addr) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint32_t a = addr & 0xFFFu;
        if (__builtin_expect((a & 3u) == 0u, 1)) {
            uint32_t v; memcpy(&v, g_rx_fast_dmem + a, 4u);
            return v;
        }
        return ((uint32_t)g_rx_fast_dmem[a ^ 3u] << 24) |
               ((uint32_t)g_rx_fast_dmem[((a + 1u) & 0xFFFu) ^ 3u] << 16) |
               ((uint32_t)g_rx_fast_dmem[((a + 2u) & 0xFFFu) ^ 3u] << 8) |
               (uint32_t)g_rx_fast_dmem[((a + 3u) & 0xFFFu) ^ 3u];
    }
    return rspex_dmem_read_u(addr, 4u);
}
static inline void rx_dmem_wr32_fast(uint32_t addr, uint32_t v) {
    if (__builtin_expect(g_rx_fast_dmem != NULL, 1)) {
        uint32_t a = addr & 0xFFFu;
        if (__builtin_expect((a & 3u) == 0u, 1)) {
            memcpy(g_rx_fast_dmem + a, &v, 4u);
            return;
        }
        g_rx_fast_dmem[a ^ 3u] = (uint8_t)(v >> 24);
        g_rx_fast_dmem[((a + 1u) & 0xFFFu) ^ 3u] = (uint8_t)(v >> 16);
        g_rx_fast_dmem[((a + 2u) & 0xFFFu) ^ 3u] = (uint8_t)(v >> 8);
        g_rx_fast_dmem[((a + 3u) & 0xFFFu) ^ 3u] = (uint8_t)v;
        return;
    }
    rspex_dmem_write_u(addr, v, 4u);
}
static inline uint32_t rx_imem_rd32_fast(uint32_t pc) {
    if (__builtin_expect(g_rx_fast_imem != NULL, 1)) {
        uint32_t v; memcpy(&v, g_rx_fast_imem + (pc & 0xFFCu), 4u);
        return v;
    }
    return rspex_imem_fetch(pc);
}

/* [perfRealtime] Pre-decoded IMEM instruction cache entry (keyed by raw word
 * + slot pc so self-modifying/DMA'd IMEM is always automatically coherent). */
typedef struct {
    uint32_t raw;
    uint8_t  op;
    uint8_t  rs;
    uint8_t  rt;
    uint8_t  rd;
    uint8_t  sa;
    uint8_t  fn;
    uint8_t  is_vec;
    uint8_t  valid;
    int32_t  simm;
    uint32_t btarget;     /* precomputed branch/jump u12 target */
} rx_dec_t;

ijim_rspexec_rc_t rx_ipu_slot_dec(const rx_dec_t *d, uint32_t pc);
/* DMA landing endpoint (dma.cpp:31-46 equivalent); IMEM-region stores also
 * feed the ucode payload tap. */
void     rspex_dma_store(uint32_t pbus, uint32_t region,
                         uint32_t word0, uint32_t word1);

/* engine-visible state (defined in core.c) */
extern ijim_rspexec_status_t RX_ST;

typedef struct {
    /* pending/current per io.cpp:84-118; cycle-space expiry per dma.cpp */
    ijim_spdma_regs_t pending, current;
    uint32_t full_read, full_write;
    uint32_t busy_read, busy_write;
    int64_t  due_cycle;
    uint64_t transfers_done;
} rx_dma_t;
extern rx_dma_t RX_DMA;

extern uint32_t RX_GPR[32];
extern uint32_t RX_PC;
extern int      RX_DELAY_PENDING;   /* taken branch awaits its own slot     */
extern uint32_t RX_DELAY_TARGET;
extern int      RX_TARGET_APPLY;    /* apply RX_DELAY_TARGET at next advance*/
extern int      RX_ENTERED_AS_DELAY;/* current slot IS a delay slot (+1 cyc)*/
extern uint64_t RX_CYCLES;          /* accumulated simulated rsp cycles     */
extern uint64_t RX_INSN;            /* instruction slots issued             */
extern ijim_rspexec_state_t RX_STATE;
extern const ijim_clock_t *RX_CLOCK;

void rx_event(int space, int reg_idx, int is_write, uint32_t value,
              int origin_cpu);
void rx_exec_log(const char *line);
/* [ceCensus completionEdgeV214] STEP-0 pair-vs-list census witness gate:
 * env-sentinel IJIM_DBG_CE, STDERR-only, deterministic per-process latch.
 * Observation-only (instrument law: device-side values already in hand at
 * every print site; ZERO guest-RAM reads, ZERO state mutation). Shared by
 * core.c and dpc.c; devwin/main.c keep local twins (no cross-fence header). */
int  rx_ce_dbg(void);
void rx_ce(const char *what, const char *fmt, ...);
void rx_refuse(ijim_rspexec_rc_t rc, uint32_t addr, uint32_t value,
               uint32_t pc);

/* SCC routes (declared publicly so suites can drive both origins). */
uint32_t ijim_rspexec_cop0_read(unsigned rd);
void     ijim_rspexec_cop0_write(unsigned rd, uint32_t value);
void     ijim_rspexec_break_raised(void);

/* DPC adapter (ijim_rspexec_dpc.c) — routed by the SCC decoder per
 * interpreter-scc.cpp:4,10 (rd >= 8 -> rdp.readWord/writeWord((rd&7)<<2)). */
uint32_t rx_dpc_read(unsigned idx);
void     rx_dpc_write(unsigned idx, uint32_t value);
extern int g_rx_dpc_drain_active;      /* [perfRealtime] fast O(1) guard     */
extern int64_t g_rx_dpc_due_cycle;     /* [rspRecomp] O(1) DPC deadline      */
void     rx_dpc_clock_advance(void);   /* per-cycle drain progress (tick-dep)*/
/* [dpcC] read-only guest-RAM accessor seam (installed via install_ram_io):
 * used by the DPC span scan for Sync_Full detection. 0 when uninstalled. */
uint32_t rx_ram_read(uint64_t phys);
void     rx_dpc_reset(void);
size_t   rx_dpc_ckpt_size(void);
int      rx_dpc_ckpt_save(void *buf, size_t cap);
int      rx_dpc_ckpt_load(const void *buf, size_t len);

/* task layer (ijim_rspexec_task.c) */
void ijim_rspexec_task_reset(void);

/* instruction layer (ijim_rspexec_ipu.c): execute ONE slot at RX_PC.
 * Returns IJIM_RSPEXEC_OK or a named refusal (already recorded). */
ijim_rspexec_rc_t rx_ipu_slot(uint32_t insn);

/* =================== vector unit (lane rspVecExecW1) =====================
 * Port law: every semantic in ijim_rspexec_vec.c / ijim_rspexec_vecops.c is
 * transcribed from the cited bodies of interpreter-vpu.cpp (ares pin
 * 9408cb43d, vendored read-only copy under campaign
 * scripts/rsproute_lane/falsify_replay/core/n64/rsp/) plus the COP2/LWC2/
 * SWC2 dispatch maps of interpreter.cpp:258-392 and the r128 lane accessors
 * of rsp.hpp. Line refs ride each op body as comments. The SISD scalar
 * branch carries the semantics (provenance row vec.sisd.transcription). */

/* VU register file + accumulators + flags + divide-pair state. Element n of
 * a register mirrors pinned r128::element(n) (MSB-first u16 lanes); byte b
 * mirrors r128::byte(b) = element b>>1 half (even b -> high half). */
typedef struct { uint16_t e[8]; } rx_vreg;
typedef struct {
    rx_vreg r[32];                   /* vpu.r[32]                            */
    rx_vreg acch, accm, accl;        /* accumulator slices                   */
    rx_vreg vcoh, vcol, vcch, vccl;  /* compare flags (u16 lanes, bool!=0)   */
    rx_vreg vce;                     /*                                      */
    int16_t   divin, divout;         /* s16 divide-pair regs                */
    uint16_t  divdp;                 /* divide-pair pending flag            */
} rx_vu_t;
extern rx_vu_t RX_VU;
/* power-of-two lookup tables generated at power-on exactly per the pinned
 * rsp.cpp:152-165 loop (provenance row vec.divpair.tables). */
extern uint16_t RX_VEC_RECIPROCALS[512];
extern uint16_t RX_VEC_INVSQRT[512];
void rx_vec_reset(void);             /* zero state + regenerate tables       */

/* Dispatch entries called by the IPU majors 0x12 / 0x32 / 0x3a. Each
 * consults the SAME classification table the coverage suite walks
 * (mechanically-derived coverage: one source of truth for both execution
 * and accounting) and executes only IMPL or PINNED_NOOP slots; any other
 * status REFUSES loudly naming the opcode mnemonic. */
ijim_rspexec_rc_t rx_vu_slot(uint32_t insn);     /* major 0x12              */
ijim_rspexec_rc_t rx_lwc2_slot(uint32_t insn);   /* major 0x32              */
ijim_rspexec_rc_t rx_swc2_slot(uint32_t insn);   /* major 0x3a              */

/* Independent core-side instrument: vector-major slots FETCHED+issued in
 * step() (computed from the fetched word alone — cannot be influenced by
 * the vec module itself; census-equality law below). */
extern uint64_t RX_INSN_VEC;

/* Vector-major slots REFUSED loudly naming their opcode (vec.c refuse_op).
 * Census equality uses this: sum(class execs) + RX_VEC_REFUSED == RX_INSN_VEC. */
extern uint64_t RX_VEC_REFUSED;

/* Per-class execution ledger + slot classification (vec.c owns both).
 * Census equality law (asserted by suites): sum(rx_vec_exec_count over all
 * classes) == RX_INSN_VEC - (vector-slot refusals). A silently-NOP'd stub
 * breaks this equation and is caught mechanically. */
int      rx_vec_class_count(void);
const char *rx_vec_class_name(int cls);
uint64_t rx_vec_exec_count(int cls);
typedef struct {
    const char *name;   /* opcode mnemonic as the decoder names it          */
    int         status; /* rx_vec_status_t                                   */
    int         space;  /* 0 = COP2 transfer/arith, 1 = LWC2, 2 = SWC2       */
    int         field;  /* sel (space0 transfers), func (space0 arith>=16)   */
                        /* or subop (spaces 1/2)                             */
} rx_vec_slot_t;
typedef enum {
    RXVEC_ST_IMPL = 0,        /* ported pinned body                          */
    RXVEC_ST_PINNED_NOOP,     /* pinned fork itself no-ops (INVALID maps)    */
    RXVEC_ST_UNIMPLEMENTED    /* refuses loudly naming `name`                */
} rx_vec_status_t;
/* The classifier IS dispatch's lookup path: returns the descriptor for a
 * fully-specified encodable slot, or NULL when the coordinate pair is not
 * an addressable class (e.g. space0 sel<16 handled via field=sel). */
const rx_vec_slot_t *rx_vec_slot_of(int space, int field, int sub_or_func);
/* enumerate every class id (0 .. count-1): */
void rx_vec_class_describe(int cls, rx_vec_slot_t *out);

/* [rspRecomp] JIT internal helpers (no-ledger execution & class lookup) */
uint64_t *rx_vec_ledger_ptr(void);
int       rx_vec_slot_class(uint32_t insn);
void      rx_vec_jit_cop2_xfer(unsigned sel, unsigned rt, unsigned rdn, unsigned e);
void      rx_vec_jit_lwc2(unsigned sub, unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e);
void      rx_vec_jit_swc2(unsigned sub, unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e);
void      rx_observe_dispatch_jit(uint32_t site_pc, uint32_t insn, uint32_t target);

#endif /* IJIM_V2_RSP_EXEC_INTERNAL_H */
