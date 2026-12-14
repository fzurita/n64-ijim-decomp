/* ijim_rspexec_jit.c — Bit-exact x86-64 native basic-block JIT recompiler for
 * the N64 RSP (IPU + SSE2 VU + aligned vector DMEM fast paths).
 *
 * Design laws:
 *  - 100% bit-exact parity with ijim_rspexec_core.c / ipu.c / vec.c / vecops.c:
 *    identical GPR, VU, accumulator, flag, DMEM, RX_PC, RX_CYCLES (+1 stall on
 *    taken branch delay slots), RX_INSN, RX_INSN_VEC, EXEC_LEDGER[0..94],
 *    dispatch trapmon, DMA/DPC cycle deadlines, and DRAIN_CAP enforcement.
 *  - Multi-page IMEM cache (16 snapshots keyed by 64-bit FNV-1a + 4 KiB memcmp)
 *    eliminates recompilation across F5Indi <-> MusyX frame-by-frame swaps.
 *  - Direct block-to-block native chaining through page->dispatch[1024] (r15).
 *  - Zero external dependencies; supports both Linux x86-64 (SysV ABI) and
 *    Windows x86-64 (Win64 ABI); zero forbidden tokens (prov-clean). */

#if !defined(_WIN32) && !defined(_POSIX_C_SOURCE)
#define _POSIX_C_SOURCE 200112L
#endif

#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"
#include "rsp_exec/ijim_rspexec_vec_i.h"
#include "rsp_exec/ijim_rspexec_jit.h"

#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

/* Disable JIT automatically on non-x86-64 hosts or mutation-plant builds. */
#if (defined(__x86_64__) || defined(_M_X64)) \
    && !defined(RX_VEC_PLANT_STRIDE_HILO) \
    && !defined(RX_VEC_PLANT_ZEROFILL) \
    && !defined(RX_VEC_PLANT_MASKINV) \
    && !defined(RX_VEC_PLANT_SILENTNOP) \
    && !defined(RX_VEC_PLANT_SEXT) \
    && !defined(RX_EPOCH_PLANT_LENSEL) \
    && !defined(RX_EPOCH_PLANT_DRAMMASK)
#define RX_JIT_SUPPORTED 1
#else
#define RX_JIT_SUPPORTED 0
#endif

static int g_rx_jit_enabled = 1;

void ijim_rspexec_set_jit_enable(int on) { g_rx_jit_enabled = on ? 1 : 0; }
int  ijim_rspexec_jit_enabled(void)      { return RX_JIT_SUPPORTED && g_rx_jit_enabled; }

#if !RX_JIT_SUPPORTED

void rx_jit_reset(void) {}
void rx_jit_invalidate_imem(void) {}
int64_t rx_jit_run(int64_t budget_cycles, int64_t cap_rem,
                   int64_t next_ev_cycle, int is_pump,
                   int64_t *out_slots, int *out_stop_reason)
{
    (void)budget_cycles; (void)cap_rem; (void)next_ev_cycle; (void)is_pump;
    if (out_slots) *out_slots = 0;
    if (out_stop_reason) *out_stop_reason = 0;
    return 0;
}

#else /* RX_JIT_SUPPORTED */

#if defined(_WIN32)
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#include <unistd.h>
#endif

/* =========================================================================
 * Runtime context passed to JIT trampoline in r14
 * ========================================================================= */
typedef struct {
    int64_t   budget_rem;   /* +0  */
    int64_t   init_limit;   /* +8  */
    uint64_t  stalls;       /* +16 (taken-branch delay stalls: insns = cyc - stalls) */
    uint64_t  vec_insns;    /* +24 */
    uint32_t  pc;           /* +32 */
    uint32_t  stop_reason;  /* +36: 0=budget/cap, 1=interp-slot, 2=uncompiled */
    uint64_t *ledger;       /* +40 */
    void     *exit_stub;    /* +48 */
} rx_jit_ctx_t;

enum {
    OFF_BUDGET_REM = 0,
    OFF_INIT_LIMIT = 8,
    OFF_STALLS     = 16,
    OFF_VEC_INSNS  = 24,
    OFF_PC         = 32,
    OFF_STOP       = 36,
    OFF_LEDGER     = 40,
    OFF_EXIT_STUB  = 48,
    STOP_BUDGET    = 0,
    STOP_INTERP    = 1,
    STOP_UNCOMPILED= 2
};

_Static_assert(offsetof(rx_jit_ctx_t, budget_rem)  == OFF_BUDGET_REM, "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, init_limit)  == OFF_INIT_LIMIT, "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, stalls)      == OFF_STALLS,     "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, vec_insns)   == OFF_VEC_INSNS,  "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, pc)          == OFF_PC,         "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, stop_reason) == OFF_STOP,       "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, ledger)      == OFF_LEDGER,     "ctx off");
_Static_assert(offsetof(rx_jit_ctx_t, exit_stub)   == OFF_EXIT_STUB,  "ctx off");

/* VU struct field offsets (via offsetof for total safety) */
#define VU_OFF_R(v)  ((int32_t)(offsetof(rx_vu_t, r) + ((v) & 31u) * sizeof(rx_vreg)))
#define VU_OFF_ACCH  ((int32_t)offsetof(rx_vu_t, acch))
#define VU_OFF_ACCM  ((int32_t)offsetof(rx_vu_t, accm))
#define VU_OFF_ACCL  ((int32_t)offsetof(rx_vu_t, accl))
#define VU_OFF_VCOH  ((int32_t)offsetof(rx_vu_t, vcoh))
#define VU_OFF_VCOL  ((int32_t)offsetof(rx_vu_t, vcol))
#define VU_OFF_VCCH  ((int32_t)offsetof(rx_vu_t, vcch))
#define VU_OFF_VCCL  ((int32_t)offsetof(rx_vu_t, vccl))
#define VU_OFF_VCE   ((int32_t)offsetof(rx_vu_t, vce))

/* Trampoline scratch frame layout (rsp is 0 mod 16 inside every block):
 * Linux SysV (6 pushes = 48 B -> rsp%16==8 -> sub 24 -> rsp%16==0):
 *   [rsp +  0.. 7] Saved indirect branch target (JR / JALR)
 * Win64 (8 pushes = 64 B -> rsp%16==8 -> sub 232 -> rsp%16==0):
 *   [rsp +   0.. 31] Win64 32-byte shadow space
 *   [rsp +  32.. 47] Win64 arg5/arg6 slots
 *   [rsp +  48.. 55] Saved indirect branch target (JR / JALR)
 *   [rsp +  64..223] Win64 xmm6..xmm15 callee-save area (10 x 16 = 160 B) */
#if defined(_WIN32)
#define FRAME_BYTES      232
#define FRAME_TARGET     48
#define FRAME_XMM_SAVE   64
#else
#define FRAME_BYTES      24
#define FRAME_TARGET     0
#endif

/* =========================================================================
 * Executable memory allocator (prov-clean: posix_memalign+mprotect / Win32)
 * ========================================================================= */
static void *rx_jit_alloc_exec(size_t sz)
{
#if defined(_WIN32)
    return VirtualAlloc(NULL, sz, MEM_COMMIT | MEM_RESERVE,
                        PAGE_EXECUTE_READWRITE);
#else
    void *p = NULL;
    size_t pgz = 4096;
    sz = (sz + pgz - 1u) & ~(pgz - 1u);
    if (posix_memalign(&p, pgz, sz) != 0 || !p) return NULL;
    if (mprotect(p, sz, PROT_READ | PROT_WRITE | PROT_EXEC) != 0) {
        free(p);
        return NULL;
    }
    return p;
#endif
}

/* =========================================================================
 * Out-of-line C helpers called by JIT code (thin, exact, no extra ledger)
 * ========================================================================= */
static uint32_t jit_dmem_rd16_unaligned(uint32_t addr) { return rx_dmem_rd16_fast(addr); }
static uint32_t jit_dmem_rd32_unaligned(uint32_t addr) { return rx_dmem_rd32_fast(addr); }
static void     jit_dmem_wr16_unaligned(uint32_t addr, uint32_t v) { rx_dmem_wr16_fast(addr, v); }
static void     jit_dmem_wr32_unaligned(uint32_t addr, uint32_t v) { rx_dmem_wr32_fast(addr, v); }

static void jit_vec_arith_call(uint32_t func_vd_vs_vt, uint32_t e_de)
{
    unsigned func = func_vd_vs_vt & 0x3Fu;
    unsigned vdn  = (func_vd_vs_vt >> 6) & 31u;
    unsigned vsn  = (func_vd_vs_vt >> 11) & 31u;
    unsigned vtn  = (func_vd_vs_vt >> 16) & 31u;
    unsigned e    = e_de & 15u;
    unsigned de   = (e_de >> 4) & 7u;
    rx_vec_arith(func, vdn, vsn, vtn, e, de);
}

static void jit_cop2_xfer_call(uint32_t packed)
{
    unsigned sel = packed & 31u;
    unsigned rt  = (packed >> 5) & 31u;
    unsigned rdn = (packed >> 10) & 31u;
    unsigned e   = (packed >> 15) & 15u;
    rx_vec_jit_cop2_xfer(sel, rt, rdn, e);
}

static void jit_lwc2_call(uint32_t packed, uint32_t rs_u)
{
    unsigned sub = packed & 31u;
    unsigned vtn = (packed >> 5) & 31u;
    unsigned e   = (packed >> 10) & 15u;
    int32_t  imm = (int32_t)(int8_t)((packed >> 14) & 0xFFu);
    rx_vec_jit_lwc2(sub, vtn, rs_u, imm, e);
}

static void jit_swc2_call(uint32_t packed, uint32_t rs_u)
{
    unsigned sub = packed & 31u;
    unsigned vtn = (packed >> 5) & 31u;
    unsigned e   = (packed >> 10) & 15u;
    int32_t  imm = (int32_t)(int8_t)((packed >> 14) & 0xFFu);
    rx_vec_jit_swc2(sub, vtn, rs_u, imm, e);
}

static void jit_observe_disp_call(uint32_t site_pc, uint32_t insn, uint32_t target)
{
    rx_observe_dispatch_jit(site_pc, insn, target);
}

static uint32_t jit_mfc0_call(rx_jit_ctx_t *ctx, int64_t budget_now, uint32_t rd, uint32_t cyc_off)
{
    uint64_t saved = RX_CYCLES;
    RX_CYCLES = saved + (uint64_t)(ctx->init_limit - budget_now) + (uint64_t)cyc_off;
    uint32_t v = ijim_rspexec_cop0_read(rd);
    RX_CYCLES = saved;
    return v;
}

static void jit_mtc0_sync(rx_jit_ctx_t *ctx, int64_t budget_now, uint32_t rd_off, uint32_t val)
{
    uint64_t saved = RX_CYCLES;
    uint32_t rd = rd_off & 31u;
    uint32_t cyc_off = rd_off >> 8;
    RX_CYCLES = saved + (uint64_t)(ctx->init_limit - budget_now) + (uint64_t)cyc_off;
    ijim_rspexec_cop0_write(rd, val);
    RX_CYCLES = saved;
}

/* =========================================================================
 * x86-64 / SSE2 minimal code emitter
 * ========================================================================= */
enum {
    RAX = 0, RCX = 1, RDX = 2, RBX = 3, RSP = 4, RBP = 5, RSI = 6, RDI = 7,
    R8  = 8, R9  = 9, R10 = 10, R11 = 11, R12 = 12, R13 = 13, R14 = 14, R15 = 15
};
enum {
    XMM0 = 0, XMM1 = 1, XMM2 = 2, XMM3 = 3, XMM4 = 4, XMM5 = 5,
    XMM6 = 6, XMM7 = 7, XMM8 = 8, XMM9 = 9, XMM10 = 10, XMM11 = 11
};

typedef struct {
    uint8_t *buf;
    size_t   pos;
    size_t   cap;
    int      oom;
} xbuf_t;

static inline void xb_u8(xbuf_t *b, uint8_t v)
{
    if (b->pos < b->cap) b->buf[b->pos++] = v;
    else b->oom = 1;
}
static inline void xb_u32(xbuf_t *b, uint32_t v)
{
    if (b->pos + 4 <= b->cap) { memcpy(b->buf + b->pos, &v, 4); b->pos += 4; }
    else b->oom = 1;
}
static inline void xb_u64(xbuf_t *b, uint64_t v)
{
    if (b->pos + 8 <= b->cap) { memcpy(b->buf + b->pos, &v, 8); b->pos += 8; }
    else b->oom = 1;
}

static inline void xb_rex(xbuf_t *b, int w, int r, int x, int base)
{
    uint8_t v = (uint8_t)(0x40u | ((w & 1) << 3) | (((r >> 3) & 1) << 2)
                                | (((x >> 3) & 1) << 1) | ((base >> 3) & 1));
    if (v != 0x40u) xb_u8(b, v);
}
static inline void xb_rex_force(xbuf_t *b, int w, int r, int x, int base)
{
    uint8_t v = (uint8_t)(0x40u | ((w & 1) << 3) | (((r >> 3) & 1) << 2)
                                | (((x >> 3) & 1) << 1) | ((base >> 3) & 1));
    xb_u8(b, v);
}

static inline void xb_modrm_rr(xbuf_t *b, int reg, int rm)
{
    xb_u8(b, (uint8_t)(0xC0u | ((reg & 7) << 3) | (rm & 7)));
}

static void xb_modrm_disp(xbuf_t *b, int reg, int base, int32_t disp)
{
    int b7 = base & 7;
    if (disp == 0 && b7 != 5) {
        xb_u8(b, (uint8_t)(((reg & 7) << 3) | b7));
        if (b7 == 4) xb_u8(b, 0x24u);
    } else if (disp >= -128 && disp <= 127) {
        xb_u8(b, (uint8_t)(0x40u | ((reg & 7) << 3) | b7));
        if (b7 == 4) xb_u8(b, 0x24u);
        xb_u8(b, (uint8_t)(int8_t)disp);
    } else {
        xb_u8(b, (uint8_t)(0x80u | ((reg & 7) << 3) | b7));
        if (b7 == 4) xb_u8(b, 0x24u);
        xb_u32(b, (uint32_t)disp);
    }
}

/* [base + index*(1<<scale) + disp] (index != RSP) */
static void xb_modrm_sib(xbuf_t *b, int reg, int base, int idx, int scale, int32_t disp)
{
    int b7 = base & 7;
    uint8_t sib = (uint8_t)(((scale & 3) << 6) | ((idx & 7) << 3) | b7);
    if (disp == 0 && b7 != 5) {
        xb_u8(b, (uint8_t)(((reg & 7) << 3) | 4));
        xb_u8(b, sib);
    } else if (disp >= -128 && disp <= 127) {
        xb_u8(b, (uint8_t)(0x40u | ((reg & 7) << 3) | 4));
        xb_u8(b, sib);
        xb_u8(b, (uint8_t)(int8_t)disp);
    } else {
        xb_u8(b, (uint8_t)(0x80u | ((reg & 7) << 3) | 4));
        xb_u8(b, sib);
        xb_u32(b, (uint32_t)disp);
    }
}

/* Basic GPR emitters */
static void e_push(xbuf_t *b, int r) { if (r >= 8) xb_u8(b, 0x41u); xb_u8(b, (uint8_t)(0x50u + (r & 7))); }
static void e_pop(xbuf_t *b, int r)  { if (r >= 8) xb_u8(b, 0x41u); xb_u8(b, (uint8_t)(0x58u + (r & 7))); }
static void e_ret(xbuf_t *b)         { xb_u8(b, 0xC3u); }

static void e_mov_rr32(xbuf_t *b, int d, int s)
{ xb_rex(b, 0, s, 0, d); xb_u8(b, 0x89u); xb_modrm_rr(b, s, d); }
static void e_mov_rr64(xbuf_t *b, int d, int s)
{ xb_rex(b, 1, s, 0, d); xb_u8(b, 0x89u); xb_modrm_rr(b, s, d); }
static void e_mov_ri32(xbuf_t *b, int d, uint32_t imm)
{ if (imm == 0) { xb_rex(b, 0, d, 0, d); xb_u8(b, 0x31u); xb_modrm_rr(b, d, d); return; }
  xb_rex(b, 0, 0, 0, d); xb_u8(b, (uint8_t)(0xB8u + (d & 7))); xb_u32(b, imm); }
static void e_mov_ri64(xbuf_t *b, int d, uint64_t imm)
{ xb_rex(b, 1, 0, 0, d); xb_u8(b, (uint8_t)(0xB8u + (d & 7))); xb_u64(b, imm); }

static void e_ld32(xbuf_t *b, int d, int base, int32_t disp)
{ xb_rex(b, 0, d, 0, base); xb_u8(b, 0x8Bu); xb_modrm_disp(b, d, base, disp); }
static void e_st32(xbuf_t *b, int base, int32_t disp, int s)
{ xb_rex(b, 0, s, 0, base); xb_u8(b, 0x89u); xb_modrm_disp(b, s, base, disp); }
static void e_st32_imm(xbuf_t *b, int base, int32_t disp, uint32_t imm)
{ xb_rex(b, 0, 0, 0, base); xb_u8(b, 0xC7u); xb_modrm_disp(b, 0, base, disp); xb_u32(b, imm); }
static void e_ld64(xbuf_t *b, int d, int base, int32_t disp)
{ xb_rex(b, 1, d, 0, base); xb_u8(b, 0x8Bu); xb_modrm_disp(b, d, base, disp); }
static void e_st64(xbuf_t *b, int base, int32_t disp, int s)
{ xb_rex(b, 1, s, 0, base); xb_u8(b, 0x89u); xb_modrm_disp(b, s, base, disp); }

static void e_ld16_sx(xbuf_t *b, int d, int base, int32_t disp)
{ xb_rex(b, 0, d, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xBFu); xb_modrm_disp(b, d, base, disp); }
static void e_ld16_zx(xbuf_t *b, int d, int base, int32_t disp)
{ xb_rex(b, 0, d, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xB7u); xb_modrm_disp(b, d, base, disp); }
static void e_st16(xbuf_t *b, int base, int32_t disp, int s)
{ xb_u8(b, 0x66u); xb_rex(b, 0, s, 0, base); xb_u8(b, 0x89u); xb_modrm_disp(b, s, base, disp); }
static void e_ld8_zx(xbuf_t *b, int d, int base, int32_t disp)
{ xb_rex(b, 0, d, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xB6u); xb_modrm_disp(b, d, base, disp); }
static void e_st8(xbuf_t *b, int base, int32_t disp, int s)
{ if (s >= 4) xb_rex_force(b, 0, s, 0, base); else xb_rex(b, 0, s, 0, base);
  xb_u8(b, 0x88u); xb_modrm_disp(b, s, base, disp); }

/* SIB indexed DMEM memory ops: [base + idx] */
static void e_ld8_sib_sx(xbuf_t *b, int d, int base, int idx)
{ xb_rex(b, 0, d, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xBEu); xb_modrm_sib(b, d, base, idx, 0, 0); }
static void e_ld8_sib_zx(xbuf_t *b, int d, int base, int idx)
{ xb_rex(b, 0, d, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xB6u); xb_modrm_sib(b, d, base, idx, 0, 0); }
static void e_ld16_sib_sx(xbuf_t *b, int d, int base, int idx)
{ xb_rex(b, 0, d, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xBFu); xb_modrm_sib(b, d, base, idx, 0, 0); }
static void e_ld16_sib_zx(xbuf_t *b, int d, int base, int idx)
{ xb_rex(b, 0, d, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xB7u); xb_modrm_sib(b, d, base, idx, 0, 0); }
static void e_ld32_sib(xbuf_t *b, int d, int base, int idx)
{ xb_rex(b, 0, d, idx, base); xb_u8(b, 0x8Bu); xb_modrm_sib(b, d, base, idx, 0, 0); }
static void e_st8_sib(xbuf_t *b, int base, int idx, int s)
{ if (s >= 4) xb_rex_force(b, 0, s, idx, base); else xb_rex(b, 0, s, idx, base);
  xb_u8(b, 0x88u); xb_modrm_sib(b, s, base, idx, 0, 0); }
static void e_st16_sib(xbuf_t *b, int base, int idx, int s)
{ xb_u8(b, 0x66u); xb_rex(b, 0, s, idx, base); xb_u8(b, 0x89u); xb_modrm_sib(b, s, base, idx, 0, 0); }
static void e_st32_sib(xbuf_t *b, int base, int idx, int s)
{ xb_rex(b, 0, s, idx, base); xb_u8(b, 0x89u); xb_modrm_sib(b, s, base, idx, 0, 0); }

/* 32-bit ALU r, imm / r, r / r, [base+disp] */
static void e_alu32_ri(xbuf_t *b, int opext, int r, int32_t imm)
{
    xb_rex(b, 0, 0, 0, r);
    if (imm >= -128 && imm <= 127) {
        xb_u8(b, 0x83u); xb_modrm_rr(b, opext, r); xb_u8(b, (uint8_t)(int8_t)imm);
    } else {
        xb_u8(b, 0x81u); xb_modrm_rr(b, opext, r); xb_u32(b, (uint32_t)imm);
    }
}
static void e_alu32_rr(xbuf_t *b, uint8_t op, int d, int s)
{ xb_rex(b, 0, s, 0, d); xb_u8(b, op); xb_modrm_rr(b, s, d); }
static void e_alu32_rm(xbuf_t *b, uint8_t op, int d, int base, int32_t disp)
{ xb_rex(b, 0, d, 0, base); xb_u8(b, op); xb_modrm_disp(b, d, base, disp); }
static void e_not32(xbuf_t *b, int r)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xF7u); xb_modrm_rr(b, 2, r); }
static void e_sh32_imm(xbuf_t *b, int ext, int r, uint8_t cnt)
{ if (cnt == 0) return; xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xC1u); xb_modrm_rr(b, ext, r); xb_u8(b, cnt); }
static void e_sh32_cl(xbuf_t *b, int ext, int r)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xD3u); xb_modrm_rr(b, ext, r); }
static void e_ror32_16(xbuf_t *b, int r)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xC1u); xb_modrm_rr(b, 1, r); xb_u8(b, 16); }

static void e_setcc_zx(xbuf_t *b, uint8_t cc, int d)
{
    /* setcc dl; movzx d, dl (using d==RAX -> no REX needed) */
    xb_rex(b, 0, 0, 0, d); xb_u8(b, 0x0Fu); xb_u8(b, (uint8_t)(0x90u + cc)); xb_modrm_rr(b, 0, d);
    xb_rex(b, 0, d, 0, d); xb_u8(b, 0x0Fu); xb_u8(b, 0xB6u); xb_modrm_rr(b, d, d);
}
static void e_test32_ri(xbuf_t *b, int r, uint32_t imm)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xF7u); xb_modrm_rr(b, 0, r); xb_u32(b, imm); }
static void e_test32_rr(xbuf_t *b, int a, int c)
{ xb_rex(b, 0, c, 0, a); xb_u8(b, 0x85u); xb_modrm_rr(b, c, a); }

static void e_movsx16_32(xbuf_t *b, int d, int s)
{ xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, 0xBFu); xb_modrm_rr(b, d, s); }
static void e_movzx16_32(xbuf_t *b, int d, int s)
{ xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, 0xB7u); xb_modrm_rr(b, d, s); }

/* 64-bit arithmetic on [base+disp] and registers */
static void e_add64_ri(xbuf_t *b, int r, int32_t imm)
{
    xb_rex(b, 1, 0, 0, r);
    if (imm >= -128 && imm <= 127) { xb_u8(b, 0x83u); xb_modrm_rr(b, 0, r); xb_u8(b, (uint8_t)(int8_t)imm); }
    else { xb_u8(b, 0x81u); xb_modrm_rr(b, 0, r); xb_u32(b, (uint32_t)imm); }
}
static void e_sub64_ri(xbuf_t *b, int r, int32_t imm)
{
    xb_rex(b, 1, 0, 0, r);
    if (imm >= -128 && imm <= 127) { xb_u8(b, 0x83u); xb_modrm_rr(b, 5, r); xb_u8(b, (uint8_t)(int8_t)imm); }
    else { xb_u8(b, 0x81u); xb_modrm_rr(b, 5, r); xb_u32(b, (uint32_t)imm); }
}
static void e_cmp64_ri(xbuf_t *b, int r, int32_t imm)
{
    xb_rex(b, 1, 0, 0, r);
    if (imm >= -128 && imm <= 127) { xb_u8(b, 0x83u); xb_modrm_rr(b, 7, r); xb_u8(b, (uint8_t)(int8_t)imm); }
    else { xb_u8(b, 0x81u); xb_modrm_rr(b, 7, r); xb_u32(b, (uint32_t)imm); }
}
static void e_add64_mi(xbuf_t *b, int base, int32_t disp, int32_t imm)
{
    if (imm == 0) return;
    xb_rex(b, 1, 0, 0, base);
    if (imm >= -128 && imm <= 127) {
        xb_u8(b, 0x83u); xb_modrm_disp(b, 0, base, disp); xb_u8(b, (uint8_t)(int8_t)imm);
    } else {
        xb_u8(b, 0x81u); xb_modrm_disp(b, 0, base, disp); xb_u32(b, (uint32_t)imm);
    }
}
static void e_sub64_mi(xbuf_t *b, int base, int32_t disp, int32_t imm)
{
    if (imm == 0) return;
    xb_rex(b, 1, 0, 0, base);
    if (imm >= -128 && imm <= 127) {
        xb_u8(b, 0x83u); xb_modrm_disp(b, 5, base, disp); xb_u8(b, (uint8_t)(int8_t)imm);
    } else {
        xb_u8(b, 0x81u); xb_modrm_disp(b, 5, base, disp); xb_u32(b, (uint32_t)imm);
    }
}
static void e_cmp64_mi(xbuf_t *b, int base, int32_t disp, int32_t imm)
{
    xb_rex(b, 1, 0, 0, base);
    if (imm >= -128 && imm <= 127) {
        xb_u8(b, 0x83u); xb_modrm_disp(b, 7, base, disp); xb_u8(b, (uint8_t)(int8_t)imm);
    } else {
        xb_u8(b, 0x81u); xb_modrm_disp(b, 7, base, disp); xb_u32(b, (uint32_t)imm);
    }
}

/* Jumps & Calls */
static size_t e_jcc32_fwd(xbuf_t *b, uint8_t cc)
{ xb_u8(b, 0x0Fu); xb_u8(b, (uint8_t)(0x80u + cc)); size_t p = b->pos; xb_u32(b, 0); return p; }
static size_t e_jmp32_fwd(xbuf_t *b)
{ xb_u8(b, 0xE9u); size_t p = b->pos; xb_u32(b, 0); return p; }
static void e_patch32(xbuf_t *b, size_t patch_pos)
{
    if (b->oom) return;
    int32_t rel = (int32_t)(b->pos - (patch_pos + 4));
    memcpy(b->buf + patch_pos, &rel, 4);
}
static void e_call_r(xbuf_t *b, int r)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xFFu); xb_modrm_rr(b, 2, r); }
static void e_jmp_r(xbuf_t *b, int r)
{ xb_rex(b, 0, 0, 0, r); xb_u8(b, 0xFFu); xb_modrm_rr(b, 4, r); }
static void e_jmp_m(xbuf_t *b, int base, int32_t disp)
{ xb_rex(b, 0, 0, 0, base); xb_u8(b, 0xFFu); xb_modrm_disp(b, 4, base, disp); }
static void e_jmp_sib(xbuf_t *b, int base, int idx, int scale)
{ xb_rex(b, 0, 0, idx, base); xb_u8(b, 0xFFu); xb_modrm_sib(b, 4, base, idx, scale, 0); }

/* Condition codes */
enum {
    CC_B = 2, CC_AE = 3, CC_E = 4, CC_NE = 5,
    CC_L = 12, CC_GE = 13, CC_LE = 14, CC_G = 15
};

/* =========================================================================
 * SSE2 emitters (100% verified encodings)
 * ========================================================================= */
static void e_movdqu_xm(xbuf_t *b, int x, int base, int32_t disp)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x6Fu); xb_modrm_disp(b, x, base, disp); }
static void e_movdqu_mx(xbuf_t *b, int base, int32_t disp, int x)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x7Fu); xb_modrm_disp(b, x, base, disp); }
static void e_movdqu_xsib(xbuf_t *b, int x, int base, int idx)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x6Fu); xb_modrm_sib(b, x, base, idx, 0, 0); }
static void e_movdqu_sibx(xbuf_t *b, int base, int idx, int x)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x7Fu); xb_modrm_sib(b, x, base, idx, 0, 0); }

static void e_movq_xm(xbuf_t *b, int x, int base, int32_t disp)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x7Eu); xb_modrm_disp(b, x, base, disp); }
static void e_movq_mx(xbuf_t *b, int base, int32_t disp, int x)
{ xb_u8(b, 0x66u); xb_rex(b, 0, x, 0, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xD6u); xb_modrm_disp(b, x, base, disp); }
static void e_movq_xsib(xbuf_t *b, int x, int base, int idx)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, x, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0x7Eu); xb_modrm_sib(b, x, base, idx, 0, 0); }
static void e_movq_sibx(xbuf_t *b, int base, int idx, int x)
{ xb_u8(b, 0x66u); xb_rex(b, 0, x, idx, base); xb_u8(b, 0x0Fu); xb_u8(b, 0xD6u); xb_modrm_sib(b, x, base, idx, 0, 0); }

static void e_movd_xr(xbuf_t *b, int x, int r)
{ xb_u8(b, 0x66u); xb_rex(b, 0, x, 0, r); xb_u8(b, 0x0Fu); xb_u8(b, 0x6Eu); xb_modrm_rr(b, x, r); }

static void e_sse_rr(xbuf_t *b, uint8_t op, int d, int s)
{ xb_u8(b, 0x66u); xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, op); xb_modrm_rr(b, d, s); }
static void e_movdqa(xbuf_t *b, int d, int s) { if (d != s) e_sse_rr(b, 0x6Fu, d, s); }
static void e_pxor(xbuf_t *b, int d, int s)   { e_sse_rr(b, 0xEFu, d, s); }
static void e_pand(xbuf_t *b, int d, int s)   { e_sse_rr(b, 0xDBu, d, s); }
static void e_pandn(xbuf_t *b, int d, int s)  { e_sse_rr(b, 0xDFu, d, s); }
static void e_por(xbuf_t *b, int d, int s)    { e_sse_rr(b, 0xEBu, d, s); }
static void e_paddw(xbuf_t *b, int d, int s)  { e_sse_rr(b, 0xFDu, d, s); }
static void e_paddsw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xEDu, d, s); }
static void e_paddusw(xbuf_t *b, int d, int s){ e_sse_rr(b, 0xDDu, d, s); }
static void e_psubw(xbuf_t *b, int d, int s)  { e_sse_rr(b, 0xF9u, d, s); }
static void e_psubsw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xE9u, d, s); }
static void e_psubusw(xbuf_t *b, int d, int s){ e_sse_rr(b, 0xD9u, d, s); }
static void e_paddd(xbuf_t *b, int d, int s)  { e_sse_rr(b, 0xFEu, d, s); }
static void e_psubd(xbuf_t *b, int d, int s)  { e_sse_rr(b, 0xFAu, d, s); }
static void e_pmullw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xD5u, d, s); }
static void e_pmulhw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xE5u, d, s); }
static void e_pmulhuw(xbuf_t *b, int d, int s){ e_sse_rr(b, 0xE4u, d, s); }
static void e_pminsw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xEAu, d, s); }
static void e_pmaxsw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0xEEu, d, s); }
static void e_pcmpeqw(xbuf_t *b, int d, int s){ e_sse_rr(b, 0x75u, d, s); }
static void e_pcmpgtw(xbuf_t *b, int d, int s){ e_sse_rr(b, 0x65u, d, s); }
static void e_punpcklwd(xbuf_t *b, int d, int s){ e_sse_rr(b, 0x61u, d, s); }
static void e_punpckhwd(xbuf_t *b, int d, int s){ e_sse_rr(b, 0x69u, d, s); }
static void e_packssdw(xbuf_t *b, int d, int s) { e_sse_rr(b, 0x6Bu, d, s); }

static void e_pshuflw(xbuf_t *b, int d, int s, uint8_t imm)
{ xb_u8(b, 0xF2u); xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, 0x70u); xb_modrm_rr(b, d, s); xb_u8(b, imm); }
static void e_pshufhw(xbuf_t *b, int d, int s, uint8_t imm)
{ xb_u8(b, 0xF3u); xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, 0x70u); xb_modrm_rr(b, d, s); xb_u8(b, imm); }
static void e_pshufd(xbuf_t *b, int d, int s, uint8_t imm)
{ xb_u8(b, 0x66u); xb_rex(b, 0, d, 0, s); xb_u8(b, 0x0Fu); xb_u8(b, 0x70u); xb_modrm_rr(b, d, s); xb_u8(b, imm); }

static void e_psllw(xbuf_t *b, int x, uint8_t cnt)
{ xb_u8(b, 0x66u); xb_rex(b, 0, 0, 0, x); xb_u8(b, 0x0Fu); xb_u8(b, 0x71u); xb_modrm_rr(b, 6, x); xb_u8(b, cnt); }
static void e_psrlw(xbuf_t *b, int x, uint8_t cnt)
{ xb_u8(b, 0x66u); xb_rex(b, 0, 0, 0, x); xb_u8(b, 0x0Fu); xb_u8(b, 0x71u); xb_modrm_rr(b, 2, x); xb_u8(b, cnt); }
static void e_psraw(xbuf_t *b, int x, uint8_t cnt)
{ xb_u8(b, 0x66u); xb_rex(b, 0, 0, 0, x); xb_u8(b, 0x0Fu); xb_u8(b, 0x71u); xb_modrm_rr(b, 4, x); xb_u8(b, cnt); }
static void e_psrad(xbuf_t *b, int x, uint8_t cnt)
{ xb_u8(b, 0x66u); xb_rex(b, 0, 0, 0, x); xb_u8(b, 0x0Fu); xb_u8(b, 0x72u); xb_modrm_rr(b, 4, x); xb_u8(b, cnt); }

/* Cross-ABI C helper call: arg registers on Linux SysV vs Windows Win64 */
#if defined(_WIN32)
#define ABI_ARG0 RCX
#define ABI_ARG1 RDX
#define ABI_ARG2 R8
#define ABI_ARG3 R9
#else
#define ABI_ARG0 RDI
#define ABI_ARG1 RSI
#define ABI_ARG2 RDX
#define ABI_ARG3 RCX
#endif

static void e_call_fn(xbuf_t *b, void *fn)
{
    e_mov_ri64(b, RAX, (uint64_t)(uintptr_t)fn);
    e_call_r(b, RAX);
}

/* =========================================================================
 * Inline SSE2 Vector Arithmetic Emitters (1:1 exact with ijim_rspexec_vecops.c)
 * ========================================================================= */
static void emit_vx_shuf(xbuf_t *b, int dst, unsigned vtn, unsigned e)
{
    int32_t off = VU_OFF_R(vtn);
    if (e >= 8u) {
        e_ld16_zx(b, RAX, R13, off + (int32_t)((e & 7u) * 2u));
        e_movd_xr(b, dst, RAX);
        e_pshuflw(b, dst, dst, 0x00u);
        e_pshufd(b, dst, dst, 0x00u);
        return;
    }
    e_movdqu_xm(b, dst, R13, off);
    static const uint8_t SHUF_IMM[8] = {
        0x00u, 0x00u, 0xA0u, 0xF5u, 0x00u, 0x55u, 0xAAu, 0xFFu
    };
    if (e >= 2u) {
        uint8_t imm = SHUF_IMM[e];
        e_pshuflw(b, dst, dst, imm);
        e_pshufhw(b, dst, dst, imm);
    }
}

/* Adds (dh=XMM0, dm=XMM1, dl=XMM2) to RX_VU.acch/accm/accl.
 * Leaves nh=XMM3, nm=XMM4, nl=XMM5 (clobbers XMM6..XMM9). */
static void emit_vacc_add48(xbuf_t *b)
{
    e_movdqu_xm(b, XMM3, R13, VU_OFF_ACCH);
    e_movdqu_xm(b, XMM4, R13, VU_OFF_ACCM);
    e_movdqu_xm(b, XMM5, R13, VU_OFF_ACCL);
    e_pcmpeqw(b, XMM6, XMM6);          /* ones */

    e_movdqa(b, XMM7, XMM5);           /* al */
    e_paddw(b, XMM5, XMM2);            /* nl = al + dl */
    e_paddusw(b, XMM7, XMM2);          /* adds_epu16(al, dl) */
    e_pcmpeqw(b, XMM7, XMM5);
    e_pxor(b, XMM7, XMM6);             /* c1 */

    e_movdqa(b, XMM8, XMM4);           /* am */
    e_paddw(b, XMM4, XMM1);            /* m1 = am + dm */
    e_paddusw(b, XMM8, XMM1);          /* adds_epu16(am, dm) */
    e_pcmpeqw(b, XMM8, XMM4);
    e_pxor(b, XMM8, XMM6);             /* c2a */

    e_movdqa(b, XMM9, XMM4);           /* m1 */
    e_pcmpeqw(b, XMM9, XMM6);          /* m1 == ones */
    e_pand(b, XMM9, XMM7);             /* c2b = c1 & (m1 == ones) */
    e_por(b, XMM8, XMM9);              /* c2 = c2a | c2b */

    e_psubw(b, XMM4, XMM7);            /* nm = m1 - c1 */
    e_paddw(b, XMM3, XMM0);            /* ah + dh */
    e_psubw(b, XMM3, XMM8);            /* nh = (ah + dh) - c2 */
}

/* Saturate (ah, am, al) -> returns result XMM register (XMM7 if slice, XMM10 if !slice).
 * Preserves ah, am, al; clobbers XMM6..XMM11. */
static int emit_vacc_sat(xbuf_t *b, int ah, int am, int al, int slice)
{
    e_pxor(b, XMM6, XMM6);             /* zero */
    e_pcmpeqw(b, XMM7, XMM7);          /* ones */
    e_movdqa(b, XMM8, ah); e_psraw(b, XMM8, 15);  /* hi_neg */
    e_movdqa(b, XMM9, am); e_psraw(b, XMM9, 15);  /* lo_neg */

    /* neg_ovf = hi_neg & ((ah != ones) | (~lo_neg)) */
    e_movdqa(b, XMM10, ah);
    e_pcmpeqw(b, XMM10, XMM7);
    e_pxor(b, XMM10, XMM7);            /* hi_not_m1 */
    e_movdqa(b, XMM11, XMM9);
    e_pxor(b, XMM11, XMM7);            /* ~lo_neg */
    e_por(b, XMM10, XMM11);
    e_pand(b, XMM10, XMM8);            /* neg_ovf */

    /* pos_ovf = (~hi_neg) & ((ah != zero) | lo_neg) */
    e_movdqa(b, XMM11, ah);
    e_pcmpeqw(b, XMM11, XMM6);
    e_pxor(b, XMM11, XMM7);            /* hi_not_0 */
    e_por(b, XMM11, XMM9);
    e_pandn(b, XMM8, XMM11);           /* pos_ovf in XMM8 */

    if (slice) {
        e_movdqa(b, XMM6, XMM7); e_psrlw(b, XMM6, 1); /* 0x7FFF */
        e_pand(b, XMM6, XMM8);         /* pos_ovf & 0x7FFF */
        e_movdqa(b, XMM9, XMM8);
        e_pandn(b, XMM9, am);          /* (~pos_ovf) & am */
        e_por(b, XMM6, XMM9);          /* r */

        e_psllw(b, XMM7, 15);          /* 0x8000 */
        e_pand(b, XMM7, XMM10);        /* neg_ovf & 0x8000 */
        e_pandn(b, XMM10, XMM6);       /* (~neg_ovf) & r */
        e_por(b, XMM7, XMM10);
        return XMM7;
    } else {
        e_movdqa(b, XMM7, al);
        e_por(b, XMM7, XMM8);          /* r = al | pos_ovf */
        e_pandn(b, XMM10, XMM7);       /* (~neg_ovf) & r */
        return XMM10;
    }
}

/* Unsigned saturation for VMULU/VMACU -> result in XMM8. Clobbers XMM6..XMM10. */
static int emit_vacc_sat_u(xbuf_t *b, int ah, int am)
{
    e_pxor(b, XMM6, XMM6);
    e_pcmpeqw(b, XMM7, XMM7);
    e_movdqa(b, XMM8, ah); e_psraw(b, XMM8, 15);  /* hi_neg */
    e_movdqa(b, XMM9, ah);
    e_pcmpeqw(b, XMM9, XMM6);
    e_pxor(b, XMM9, XMM7);                        /* ah != 0 */
    e_movdqa(b, XMM10, am); e_psraw(b, XMM10, 15);/* am < 0 */
    e_por(b, XMM9, XMM10);                        /* pos_ovf */
    e_por(b, XMM9, am);
    e_pandn(b, XMM8, XMM9);                       /* (~hi_neg) & (am | pos_ovf) */
    return XMM8;
}

static void emit_vu_arith(xbuf_t *b, uint32_t insn)
{
    unsigned func = insn & 63u;
    unsigned vdn  = (insn >> 6) & 31u;
    unsigned vsn  = (insn >> 11) & 31u;
    unsigned vtn  = (insn >> 16) & 31u;
    unsigned e    = (insn >> 21) & 15u;
    unsigned de   = vsn & 7u;

    switch (func) {
    case 0x37u: /* VNOP */
    case 0x3Fu: /* VNULL */
        return;

    case 0x1Du: /* VSAR */
        if (e == 0x8u)      { e_movdqu_xm(b, XMM0, R13, VU_OFF_ACCH); }
        else if (e == 0x9u) { e_movdqu_xm(b, XMM0, R13, VU_OFF_ACCM); }
        else if (e == 0xAu) { e_movdqu_xm(b, XMM0, R13, VU_OFF_ACCL); }
        else                { e_pxor(b, XMM0, XMM0); }
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x33u: /* VMOV */
        emit_vx_shuf(b, XMM0, vtn, e);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_ld16_zx(b, RAX, R13, VU_OFF_ACCL + (int32_t)(de * 2u));
        e_st16(b, R13, VU_OFF_R(vdn) + (int32_t)(de * 2u), RAX);
        return;

    case 0x28u: case 0x29u: case 0x2Au: case 0x2Bu: case 0x2Cu: case 0x2Du:
        /* VAND, VNAND, VOR, VNOR, VXOR, VNXOR */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        if (func == 0x28u || func == 0x29u)      e_pand(b, XMM0, XMM1);
        else if (func == 0x2Au || func == 0x2Bu) e_por(b, XMM0, XMM1);
        else                                     e_pxor(b, XMM0, XMM1);
        if (func == 0x29u || func == 0x2Bu || func == 0x2Du) {
            e_pcmpeqw(b, XMM2, XMM2);
            e_pxor(b, XMM0, XMM2);
        }
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x00u: case 0x01u: { /* VMULF / VMULU */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqa(b, XMM2, XMM0); e_pmullw(b, XMM2, XMM1);   /* lo */
        e_movdqa(b, XMM3, XMM0); e_pmulhw(b, XMM3, XMM1);   /* hi */
        e_movdqa(b, XMM0, XMM3); e_psraw(b, XMM0, 15);      /* ah_p */
        e_movdqa(b, XMM1, XMM3); e_psllw(b, XMM1, 1);
        e_movdqa(b, XMM4, XMM2); e_psrlw(b, XMM4, 15);
        e_por(b, XMM1, XMM4);                               /* am_p */
        e_psllw(b, XMM2, 1);                                /* al_p */

        e_pcmpeqw(b, XMM5, XMM5);                           /* ones */
        e_movdqa(b, XMM4, XMM5); e_psllw(b, XMM4, 15);      /* 0x8000 */
        e_movdqa(b, XMM3, XMM2); e_psraw(b, XMM3, 15);      /* c1 = al_p >> 15 */
        e_pxor(b, XMM2, XMM4);                              /* al = al_p ^ 0x8000 */
        e_movdqa(b, XMM4, XMM1); e_pcmpeqw(b, XMM4, XMM5);  /* am_p == ones */
        e_pand(b, XMM4, XMM3);                              /* c2 */
        e_psubw(b, XMM1, XMM3);                             /* am = am_p - c1 */
        e_psubw(b, XMM0, XMM4);                             /* ah = ah_p - c2 */

        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM1);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM2);
        int res = (func == 0x01u) ? emit_vacc_sat_u(b, XMM0, XMM1)
                                  : emit_vacc_sat(b, XMM0, XMM1, XMM2, 1);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x04u: /* VMUDL */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pmulhuw(b, XMM0, XMM1);
        e_pxor(b, XMM2, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x05u: /* VMUDM (signed VS x unsigned VT) */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqa(b, XMM2, XMM0); e_pmullw(b, XMM2, XMM1);  /* al */
        e_movdqa(b, XMM3, XMM0); e_pmulhw(b, XMM3, XMM1);  /* mulhi */
        e_psraw(b, XMM1, 15);
        e_pand(b, XMM1, XMM0);
        e_paddw(b, XMM3, XMM1);                            /* am */
        e_movdqa(b, XMM0, XMM3); e_psraw(b, XMM0, 15);     /* ah */
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM3);
        return;

    case 0x06u: /* VMUDN (unsigned VS x signed VT) */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqa(b, XMM2, XMM0); e_pmullw(b, XMM2, XMM1);  /* al */
        e_movdqa(b, XMM3, XMM0); e_pmulhw(b, XMM3, XMM1);  /* mulhi */
        e_psraw(b, XMM0, 15);
        e_pand(b, XMM0, XMM1);
        e_paddw(b, XMM3, XMM0);                            /* am */
        e_movdqa(b, XMM0, XMM3); e_psraw(b, XMM0, 15);     /* ah */
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM2);
        return;

    case 0x07u: { /* VMUDH */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqa(b, XMM2, XMM0); e_pmullw(b, XMM2, XMM1);  /* am */
        e_pmulhw(b, XMM0, XMM1);                           /* ah */
        e_pxor(b, XMM3, XMM3);                             /* al = 0 */
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM3);
        int res = emit_vacc_sat(b, XMM0, XMM2, XMM3, 1);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x08u: case 0x09u: { /* VMACF / VMACU */
        e_movdqu_xm(b, XMM3, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM4, vtn, e);
        e_movdqa(b, XMM2, XMM3); e_pmullw(b, XMM2, XMM4);  /* lo */
        e_pmulhw(b, XMM3, XMM4);                           /* hi */
        e_movdqa(b, XMM0, XMM3); e_psraw(b, XMM0, 15);     /* dh */
        e_movdqa(b, XMM1, XMM3); e_psllw(b, XMM1, 1);
        e_movdqa(b, XMM5, XMM2); e_psrlw(b, XMM5, 15);
        e_por(b, XMM1, XMM5);                              /* dm */
        e_psllw(b, XMM2, 1);                               /* dl */
        emit_vacc_add48(b);
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM5);
        int res = (func == 0x09u) ? emit_vacc_sat_u(b, XMM3, XMM4)
                                  : emit_vacc_sat(b, XMM3, XMM4, XMM5, 1);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x0Cu: { /* VMADL */
        e_movdqu_xm(b, XMM2, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM3, vtn, e);
        e_pmulhuw(b, XMM2, XMM3);                          /* dl */
        e_pxor(b, XMM0, XMM0);
        e_pxor(b, XMM1, XMM1);
        emit_vacc_add48(b);
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM5);
        int res = emit_vacc_sat(b, XMM3, XMM4, XMM5, 0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x0Du: { /* VMADM */
        e_movdqu_xm(b, XMM3, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM4, vtn, e);
        e_movdqa(b, XMM2, XMM3); e_pmullw(b, XMM2, XMM4);  /* dl */
        e_movdqa(b, XMM1, XMM3); e_pmulhw(b, XMM1, XMM4);
        e_psraw(b, XMM4, 15);
        e_pand(b, XMM4, XMM3);
        e_paddw(b, XMM1, XMM4);                            /* dm */
        e_movdqa(b, XMM0, XMM1); e_psraw(b, XMM0, 15);     /* dh */
        emit_vacc_add48(b);
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM5);
        int res = emit_vacc_sat(b, XMM3, XMM4, XMM5, 1);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x0Eu: { /* VMADN */
        e_movdqu_xm(b, XMM3, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM4, vtn, e);
        e_movdqa(b, XMM2, XMM3); e_pmullw(b, XMM2, XMM4);  /* dl */
        e_movdqa(b, XMM1, XMM3); e_pmulhw(b, XMM1, XMM4);
        e_psraw(b, XMM3, 15);
        e_pand(b, XMM3, XMM4);
        e_paddw(b, XMM1, XMM3);                            /* dm */
        e_movdqa(b, XMM0, XMM1); e_psraw(b, XMM0, 15);     /* dh */
        emit_vacc_add48(b);
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM5);
        int res = emit_vacc_sat(b, XMM3, XMM4, XMM5, 0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x0Fu: { /* VMADH */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqa(b, XMM2, XMM0); e_pmullw(b, XMM2, XMM1);  /* dm */
        e_pmulhw(b, XMM0, XMM1);                           /* dh */
        e_movdqu_xm(b, XMM3, R13, VU_OFF_ACCH);
        e_movdqu_xm(b, XMM4, R13, VU_OFF_ACCM);
        e_pcmpeqw(b, XMM5, XMM5);                          /* ones */
        e_movdqa(b, XMM6, XMM4);
        e_paddw(b, XMM4, XMM2);                            /* nm = am + dm */
        e_paddusw(b, XMM6, XMM2);
        e_pcmpeqw(b, XMM6, XMM4);
        e_pxor(b, XMM6, XMM5);                             /* c */
        e_paddw(b, XMM3, XMM0);
        e_psubw(b, XMM3, XMM6);                            /* nh */
        e_movdqu_mx(b, R13, VU_OFF_ACCH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCM, XMM4);
        int res = emit_vacc_sat(b, XMM3, XMM4, XMM4, 1);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), res);
        return;
    }

    case 0x10u: /* VADD */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqu_xm(b, XMM2, R13, VU_OFF_VCOL);
        e_pxor(b, XMM3, XMM3);
        e_movdqa(b, XMM4, XMM0); e_paddw(b, XMM4, XMM1); e_psubw(b, XMM4, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM4);
        e_movdqa(b, XMM4, XMM0); e_pminsw(b, XMM4, XMM1); e_psubsw(b, XMM4, XMM2);
        e_pmaxsw(b, XMM0, XMM1);
        e_paddsw(b, XMM4, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM4);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM3);
        return;

    case 0x11u: /* VSUB */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqu_xm(b, XMM2, R13, VU_OFF_VCOL);
        e_pxor(b, XMM3, XMM3);
        e_movdqa(b, XMM4, XMM0); e_psubw(b, XMM4, XMM1); e_paddw(b, XMM4, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM4);

        e_movdqa(b, XMM4, XMM3); e_punpcklwd(b, XMM4, XMM0); e_psrad(b, XMM4, 16); /* slo */
        e_movdqa(b, XMM5, XMM3); e_punpckhwd(b, XMM5, XMM0); e_psrad(b, XMM5, 16); /* shi */
        e_movdqa(b, XMM6, XMM3); e_punpcklwd(b, XMM6, XMM1); e_psrad(b, XMM6, 16); /* tlo */
        e_movdqa(b, XMM7, XMM3); e_punpckhwd(b, XMM7, XMM1); e_psrad(b, XMM7, 16); /* thi */
        e_movdqa(b, XMM8, XMM3); e_punpcklwd(b, XMM8, XMM2); e_psrad(b, XMM8, 16); /* clo */
        e_movdqa(b, XMM9, XMM3); e_punpckhwd(b, XMM9, XMM2); e_psrad(b, XMM9, 16); /* chi */
        e_psubd(b, XMM4, XMM6); e_paddd(b, XMM4, XMM8);
        e_psubd(b, XMM5, XMM7); e_paddd(b, XMM5, XMM9);
        e_packssdw(b, XMM4, XMM5);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM4);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM3);
        return;

    case 0x13u: /* VABS */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_movdqa(b, XMM3, XMM0); e_psraw(b, XMM3, 15);    /* s_neg */
        e_pcmpeqw(b, XMM0, XMM2);                         /* s_zero */
        e_pandn(b, XMM0, XMM1);                           /* tm */
        e_pxor(b, XMM0, XMM3);                            /* x */
        e_movdqa(b, XMM4, XMM0); e_psubw(b, XMM4, XMM3);
        e_psubsw(b, XMM0, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x14u: /* VADDC */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pcmpeqw(b, XMM2, XMM2);
        e_movdqa(b, XMM3, XMM0); e_paddw(b, XMM3, XMM1);  /* sum */
        e_paddusw(b, XMM0, XMM1);
        e_pcmpeqw(b, XMM0, XMM3);
        e_pxor(b, XMM0, XMM2);                            /* vcol */
        e_pxor(b, XMM4, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM3);
        return;

    case 0x15u: /* VSUBC */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_pcmpeqw(b, XMM3, XMM3);
        e_movdqa(b, XMM4, XMM0); e_psubw(b, XMM4, XMM1);  /* diff */
        e_movdqa(b, XMM5, XMM1); e_psubusw(b, XMM5, XMM0);
        e_pcmpeqw(b, XMM5, XMM2);
        e_pxor(b, XMM5, XMM3);                            /* vcol */
        e_pcmpeqw(b, XMM0, XMM1);
        e_pxor(b, XMM0, XMM3);                            /* vcoh */
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM5);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM4);
        return;

    case 0x20u: /* VLT */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_movdqa(b, XMM3, XMM1); e_pcmpgtw(b, XMM3, XMM0); /* lt = t > s */
        e_movdqa(b, XMM4, XMM0); e_pcmpeqw(b, XMM4, XMM1); /* eq */
        e_movdqu_xm(b, XMM5, R13, VU_OFF_VCOL);
        e_movdqu_xm(b, XMM6, R13, VU_OFF_VCOH);
        e_pand(b, XMM5, XMM6);
        e_pand(b, XMM4, XMM5);
        e_por(b, XMM3, XMM4);                              /* vccl */
        e_movdqu_mx(b, R13, VU_OFF_VCCL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCCH, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM2);
        e_pand(b, XMM0, XMM3);
        e_pandn(b, XMM3, XMM1);
        e_por(b, XMM0, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x21u: /* VEQ */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_movdqa(b, XMM3, XMM0); e_pcmpeqw(b, XMM3, XMM1);
        e_movdqu_xm(b, XMM4, R13, VU_OFF_VCOH);
        e_pandn(b, XMM4, XMM3);                            /* vccl = ~vcoh & eq */
        e_movdqu_mx(b, R13, VU_OFF_VCCL, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_VCCH, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM2);
        e_pand(b, XMM0, XMM4);
        e_pandn(b, XMM4, XMM1);
        e_por(b, XMM0, XMM4);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x22u: /* VNE */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_pcmpeqw(b, XMM5, XMM5);
        e_movdqa(b, XMM3, XMM0); e_pcmpeqw(b, XMM3, XMM1);
        e_pxor(b, XMM3, XMM5);                             /* neq */
        e_movdqu_xm(b, XMM4, R13, VU_OFF_VCOH);
        e_por(b, XMM3, XMM4);                              /* vccl */
        e_movdqu_mx(b, R13, VU_OFF_VCCL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCCH, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM2);
        e_pand(b, XMM0, XMM3);
        e_pandn(b, XMM3, XMM1);
        e_por(b, XMM0, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x23u: /* VGE */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_pxor(b, XMM2, XMM2);
        e_pcmpeqw(b, XMM7, XMM7);
        e_movdqa(b, XMM3, XMM0); e_pcmpgtw(b, XMM3, XMM1); /* gt */
        e_movdqa(b, XMM4, XMM0); e_pcmpeqw(b, XMM4, XMM1); /* eq */
        e_movdqu_xm(b, XMM5, R13, VU_OFF_VCOL);
        e_movdqu_xm(b, XMM6, R13, VU_OFF_VCOH);
        e_pand(b, XMM5, XMM6);
        e_pxor(b, XMM5, XMM7);                             /* not_both */
        e_pand(b, XMM4, XMM5);
        e_por(b, XMM3, XMM4);                              /* vccl */
        e_movdqu_mx(b, R13, VU_OFF_VCCL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCCH, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM2);
        e_pand(b, XMM0, XMM3);
        e_pandn(b, XMM3, XMM1);
        e_por(b, XMM0, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    case 0x27u: /* VMRG */
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vsn));
        emit_vx_shuf(b, XMM1, vtn, e);
        e_movdqu_xm(b, XMM2, R13, VU_OFF_VCCL);
        e_pxor(b, XMM3, XMM3);
        e_pand(b, XMM0, XMM2);
        e_pandn(b, XMM2, XMM1);
        e_por(b, XMM0, XMM2);
        e_movdqu_mx(b, R13, VU_OFF_VCOH, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_VCOL, XMM3);
        e_movdqu_mx(b, R13, VU_OFF_ACCL, XMM0);
        e_movdqu_mx(b, R13, VU_OFF_R(vdn), XMM0);
        return;

    default: {
        /* Remaining rarer VU arithmetic ops (VRCP/VRSQ/VCL/VCH/VCR/VMULQ/VMACQ/VRND/VZERO) */
        uint32_t p0 = func | (vdn << 6) | (vsn << 11) | (vtn << 16);
        uint32_t p1 = e | (de << 4);
        e_mov_ri32(b, ABI_ARG0, p0);
        e_mov_ri32(b, ABI_ARG1, p1);
        e_call_fn(b, (void *)(uintptr_t)jit_vec_arith_call);
        return;
    }
    }
}

/* =========================================================================
 * Inline Vector Load/Store Emitters (fast aligned SSE2 + C fallback)
 * ========================================================================= */
static void emit_lwc2(xbuf_t *b, uint32_t insn)
{
    unsigned sub = (insn >> 11) & 31u;
    unsigned rsf = (insn >> 21) & 31u;
    unsigned vtn = (insn >> 16) & 31u;
    unsigned e   = (insn >>  7) & 15u;
    int32_t  imm = (int32_t)(int8_t)((insn & 0x40u) ? ((insn & 0x7Fu) | 0x80u) : (insn & 0x7Fu));

    if (sub == 0x0Au || sub >= 0x0Cu) return; /* LWV absent / falloff noop */

    if (sub == 0x00u) { /* LBV: always inline */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_alu32_ri(b, 6, RAX, 3);
        e_ld8_sib_zx(b, RDX, R12, RAX);
        e_st8(b, R13, VU_OFF_R(vtn) + (int32_t)(e ^ 1u), RDX);
        return;
    }

    uint32_t packed = sub | (vtn << 5) | (e << 10) | (((uint32_t)(uint8_t)(int8_t)imm) << 14);

    if (sub == 0x01u && (e & 1u) == 0u) { /* LSV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 2);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 1u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_alu32_ri(b, 6, RAX, 2);
        e_ld16_sib_zx(b, RDX, R12, RAX);
        e_st16(b, R13, VU_OFF_R(vtn) + (int32_t)e, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_lwc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x02u && (e & 3u) == 0u && e <= 12u) { /* LLV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 4);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 3u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_ld32_sib(b, RDX, R12, RAX);
        e_ror32_16(b, RDX);
        e_st32(b, R13, VU_OFF_R(vtn) + (int32_t)e, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_lwc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x03u && (e == 0u || e == 8u)) { /* LDV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 8);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 7u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_movq_xsib(b, XMM0, R12, RAX);
        e_pshuflw(b, XMM0, XMM0, 0xB1u);
        e_movq_mx(b, R13, VU_OFF_R(vtn) + (int32_t)e, XMM0);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_lwc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x04u && e == 0u) { /* LQV aligned fast path (hottest!) */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 16);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 15u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_movdqu_xsib(b, XMM0, R12, RAX);
        e_pshuflw(b, XMM0, XMM0, 0xB1u);
        e_pshufhw(b, XMM0, XMM0, 0xB1u);
        e_movdqu_mx(b, R13, VU_OFF_R(vtn), XMM0);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_lwc2_call);
        e_patch32(b, j_done);
        return;
    }

    /* All other LWC2 variants: direct helper call */
    e_mov_ri32(b, ABI_ARG0, packed);
    if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
    else e_mov_ri32(b, ABI_ARG1, 0);
    e_call_fn(b, (void *)(uintptr_t)jit_lwc2_call);
}

static void emit_swc2(xbuf_t *b, uint32_t insn)
{
    unsigned sub = (insn >> 11) & 31u;
    unsigned rsf = (insn >> 21) & 31u;
    unsigned vtn = (insn >> 16) & 31u;
    unsigned e   = (insn >>  7) & 15u;
    int32_t  imm = (int32_t)(int8_t)((insn & 0x40u) ? ((insn & 0x7Fu) | 0x80u) : (insn & 0x7Fu));

    if (sub >= 0x0Cu) return; /* falloff noop */

    if (sub == 0x00u) { /* SBV: always inline */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_alu32_ri(b, 6, RAX, 3);
        e_ld8_zx(b, RDX, R13, VU_OFF_R(vtn) + (int32_t)(e ^ 1u));
        e_st8_sib(b, R12, RAX, RDX);
        return;
    }

    uint32_t packed = sub | (vtn << 5) | (e << 10) | (((uint32_t)(uint8_t)(int8_t)imm) << 14);

    if (sub == 0x01u && (e & 1u) == 0u) { /* SSV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 2);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 1u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_alu32_ri(b, 6, RAX, 2);
        e_ld16_zx(b, RDX, R13, VU_OFF_R(vtn) + (int32_t)e);
        e_st16_sib(b, R12, RAX, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_swc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x02u && (e & 3u) == 0u && e <= 12u) { /* SLV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 4);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 3u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_ld32(b, RDX, R13, VU_OFF_R(vtn) + (int32_t)e);
        e_ror32_16(b, RDX);
        e_st32_sib(b, R12, RAX, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_swc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x03u && (e == 0u || e == 8u)) { /* SDV aligned fast path */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 8);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 7u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_movq_xm(b, XMM0, R13, VU_OFF_R(vtn) + (int32_t)e);
        e_pshuflw(b, XMM0, XMM0, 0xB1u);
        e_movq_sibx(b, R12, RAX, XMM0);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_swc2_call);
        e_patch32(b, j_done);
        return;
    }

    if (sub == 0x04u && e == 0u) { /* SQV aligned fast path (hottest!) */
        if (rsf) e_ld32(b, RAX, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (imm) e_alu32_ri(b, 0, RAX, imm * 16);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 15u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_movdqu_xm(b, XMM0, R13, VU_OFF_R(vtn));
        e_pshuflw(b, XMM0, XMM0, 0xB1u);
        e_pshufhw(b, XMM0, XMM0, 0xB1u);
        e_movdqu_sibx(b, R12, RAX, XMM0);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_ri32(b, ABI_ARG0, packed);
        if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
        else e_mov_ri32(b, ABI_ARG1, 0);
        e_call_fn(b, (void *)(uintptr_t)jit_swc2_call);
        e_patch32(b, j_done);
        return;
    }

    /* All other SWC2 variants: direct helper call */
    e_mov_ri32(b, ABI_ARG0, packed);
    if (rsf) e_ld32(b, ABI_ARG1, RBX, (int32_t)(rsf * 4u));
    else e_mov_ri32(b, ABI_ARG1, 0);
    e_call_fn(b, (void *)(uintptr_t)jit_swc2_call);
}

/* =========================================================================
 * Non-branch instruction emitter (IPU + COP2 + LWC2 + SWC2)
 * ========================================================================= */
static void emit_nonbranch(xbuf_t *b, uint32_t insn, uint32_t cyc_off)
{
    unsigned op   = (insn >> 26) & 0x3Fu;
    unsigned rs   = (insn >> 21) & 31u;
    unsigned rt   = (insn >> 16) & 31u;
    unsigned rd   = (insn >> 11) & 31u;
    unsigned sa   = (insn >>  6) & 31u;
    unsigned fn   = insn & 0x3Fu;
    int32_t  simm = (int32_t)(int16_t)(insn & 0xFFFFu);
    uint32_t uimm = insn & 0xFFFFu;

    switch (op) {
    case 0x00u: /* SPECIAL (non-branch, non-BREAK) */
        if (rd == 0u) return;
        switch (fn) {
        case 0x00u: /* SLL */
            if (rt == 0u) { e_st32_imm(b, RBX, (int32_t)(rd * 4u), 0); return; }
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_imm(b, 4, RAX, (uint8_t)sa);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x02u: /* SRL */
            if (rt == 0u) { e_st32_imm(b, RBX, (int32_t)(rd * 4u), 0); return; }
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_imm(b, 5, RAX, (uint8_t)sa);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x03u: /* SRA */
            if (rt == 0u) { e_st32_imm(b, RBX, (int32_t)(rd * 4u), 0); return; }
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_imm(b, 7, RAX, (uint8_t)sa);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x04u: /* SLLV */
            e_ld32(b, RCX, RBX, (int32_t)(rs * 4u));
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_cl(b, 4, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x06u: /* SRLV */
            e_ld32(b, RCX, RBX, (int32_t)(rs * 4u));
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_cl(b, 5, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x07u: /* SRAV */
            e_ld32(b, RCX, RBX, (int32_t)(rs * 4u));
            e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
            e_sh32_cl(b, 7, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x20u: case 0x21u: /* ADD / ADDU */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            if (rt) e_alu32_rm(b, 0x03u, RAX, RBX, (int32_t)(rt * 4u));
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x22u: case 0x23u: /* SUB / SUBU */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            if (rt) e_alu32_rm(b, 0x2Bu, RAX, RBX, (int32_t)(rt * 4u));
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x24u: /* AND */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            e_alu32_rm(b, 0x23u, RAX, RBX, (int32_t)(rt * 4u));
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x25u: /* OR */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            if (rt) e_alu32_rm(b, 0x0Bu, RAX, RBX, (int32_t)(rt * 4u));
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x26u: /* XOR */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            if (rt) e_alu32_rm(b, 0x33u, RAX, RBX, (int32_t)(rt * 4u));
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x27u: /* NOR */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            if (rt) e_alu32_rm(b, 0x0Bu, RAX, RBX, (int32_t)(rt * 4u));
            e_not32(b, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x2Au: /* SLT */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            e_alu32_rm(b, 0x3Bu, RAX, RBX, (int32_t)(rt * 4u));
            e_setcc_zx(b, CC_L, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        case 0x2Bu: /* SLTU */
            e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
            e_alu32_rm(b, 0x3Bu, RAX, RBX, (int32_t)(rt * 4u));
            e_setcc_zx(b, CC_B, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        default: /* SPECIAL_INVALID = R(rs) << (R(rs) & 31) */
            e_ld32(b, RCX, RBX, (int32_t)(rs * 4u));
            e_mov_rr32(b, RAX, RCX);
            e_sh32_cl(b, 4, RAX);
            e_st32(b, RBX, (int32_t)(rd * 4u), RAX); return;
        }

    case 0x08u: case 0x09u: /* ADDI / ADDIU */
        if (rt == 0u) return;
        if (rs == 0u) { e_st32_imm(b, RBX, (int32_t)(rt * 4u), (uint32_t)simm); return; }
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Au: /* SLTI */
        if (rt == 0u) return;
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        e_alu32_ri(b, 7, RAX, simm);
        e_setcc_zx(b, CC_L, RAX);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Bu: /* SLTIU */
        if (rt == 0u) return;
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        e_alu32_ri(b, 7, RAX, simm);
        e_setcc_zx(b, CC_B, RAX);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Cu: /* ANDI */
        if (rt == 0u) return;
        if (rs == 0u) { e_st32_imm(b, RBX, (int32_t)(rt * 4u), 0); return; }
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        e_alu32_ri(b, 4, RAX, (int32_t)uimm);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Du: /* ORI */
        if (rt == 0u) return;
        if (rs == 0u) { e_st32_imm(b, RBX, (int32_t)(rt * 4u), uimm); return; }
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        if (uimm) e_alu32_ri(b, 1, RAX, (int32_t)uimm);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Eu: /* XORI */
        if (rt == 0u) return;
        if (rs == 0u) { e_st32_imm(b, RBX, (int32_t)(rt * 4u), uimm); return; }
        e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        if (uimm) e_alu32_ri(b, 6, RAX, (int32_t)uimm);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x0Fu: /* LUI */
        if (rt == 0u) return;
        e_st32_imm(b, RBX, (int32_t)(rt * 4u), uimm << 16); return;

    case 0x10u: /* SCC: MFC0 & non-trigger MTC0 inline in JIT */
        if (rs == 0x00u) {
            e_mov_rr64(b, ABI_ARG0, R14);
            e_mov_rr64(b, ABI_ARG1, RBP);
            e_mov_ri32(b, ABI_ARG2, rd);
            e_mov_ri32(b, ABI_ARG3, cyc_off);
            e_call_fn(b, (void *)(uintptr_t)jit_mfc0_call);
            if (rt != 0u) e_st32(b, RBX, (int32_t)(rt * 4u), RAX);
            return;
        }
        if (rs == 0x04u) {
            e_mov_rr64(b, ABI_ARG0, R14);
            e_mov_rr64(b, ABI_ARG1, RBP);
            e_mov_ri32(b, ABI_ARG2, rd | (cyc_off << 8));
            if (rt) e_ld32(b, ABI_ARG3, RBX, (int32_t)(rt * 4u));
            else    e_mov_ri32(b, ABI_ARG3, 0);
            e_call_fn(b, (void *)(uintptr_t)jit_mtc0_sync);
            return;
        }
        return;

    case 0x12u: /* COP2 (transfers or vector arithmetic) */
        if (rs < 16u) {
            unsigned e_tr = (insn >> 7) & 15u;
            if (rs == 0x00u && (e_tr & 1u) == 0u) {
                /* MFC2 even e: 2-insn inline sign-extended lane load */
                if (rt != 0u) {
                    e_ld16_sx(b, RAX, R13, VU_OFF_R(rd) + (int32_t)e_tr);
                    e_st32(b, RBX, (int32_t)(rt * 4u), RAX);
                }
                return;
            }
            if (rs == 0x04u && (e_tr & 1u) == 0u) {
                /* MTC2 even e: 2-insn inline halfword lane store */
                if (rt) e_ld32(b, RAX, RBX, (int32_t)(rt * 4u));
                else    e_mov_ri32(b, RAX, 0);
                e_st16(b, R13, VU_OFF_R(rd) + (int32_t)e_tr, RAX);
                return;
            }
            if (rs == 0x00u || rs == 0x02u || rs == 0x04u || rs == 0x06u) {
                uint32_t packed = rs | (rt << 5) | (rd << 10) | (e_tr << 15);
                e_mov_ri32(b, ABI_ARG0, packed);
                e_call_fn(b, (void *)(uintptr_t)jit_cop2_xfer_call);
            }
            return;
        }
        emit_vu_arith(b, insn);
        return;

    case 0x20u: case 0x24u: /* LB / LBU */
        if (rt == 0u) return;
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_alu32_ri(b, 6, RAX, 3);
        if (op == 0x20u) e_ld8_sib_sx(b, RAX, R12, RAX);
        else             e_ld8_sib_zx(b, RAX, R12, RAX);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;

    case 0x21u: case 0x25u: { /* LH / LHU */
        if (rt == 0u) return;
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 1u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_alu32_ri(b, 6, RAX, 2);
        if (op == 0x21u) e_ld16_sib_sx(b, RAX, R12, RAX);
        else             e_ld16_sib_zx(b, RAX, R12, RAX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_rr32(b, ABI_ARG0, RAX);
        e_call_fn(b, (void *)(uintptr_t)jit_dmem_rd16_unaligned);
        if (op == 0x21u) e_movsx16_32(b, RAX, RAX);
        else             e_movzx16_32(b, RAX, RAX);
        e_patch32(b, j_done);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;
    }

    case 0x23u: case 0x27u: { /* LW / LWU */
        if (rt == 0u) return;
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_test32_ri(b, RAX, 3u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_ld32_sib(b, RAX, R12, RAX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_rr32(b, ABI_ARG0, RAX);
        e_call_fn(b, (void *)(uintptr_t)jit_dmem_rd32_unaligned);
        e_patch32(b, j_done);
        e_st32(b, RBX, (int32_t)(rt * 4u), RAX); return;
    }

    case 0x28u: /* SB */
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_alu32_ri(b, 6, RAX, 3);
        e_ld32(b, RDX, RBX, (int32_t)(rt * 4u));
        e_st8_sib(b, R12, RAX, RDX); return;

    case 0x29u: { /* SH */
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_ld32(b, RDX, RBX, (int32_t)(rt * 4u));
        e_test32_ri(b, RAX, 1u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_alu32_ri(b, 6, RAX, 2);
        e_st16_sib(b, R12, RAX, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_rr32(b, ABI_ARG0, RAX);
        e_mov_rr32(b, ABI_ARG1, RDX);
        e_call_fn(b, (void *)(uintptr_t)jit_dmem_wr16_unaligned);
        e_patch32(b, j_done); return;
    }

    case 0x2Bu: { /* SW */
        if (rs) e_ld32(b, RAX, RBX, (int32_t)(rs * 4u));
        else e_mov_ri32(b, RAX, 0);
        if (simm) e_alu32_ri(b, 0, RAX, simm);
        e_alu32_ri(b, 4, RAX, 0xFFF);
        e_ld32(b, RDX, RBX, (int32_t)(rt * 4u));
        e_test32_ri(b, RAX, 3u);
        size_t j_slow = e_jcc32_fwd(b, CC_NE);
        e_st32_sib(b, R12, RAX, RDX);
        size_t j_done = e_jmp32_fwd(b);
        e_patch32(b, j_slow);
        e_mov_rr32(b, ABI_ARG0, RAX);
        e_mov_rr32(b, ABI_ARG1, RDX);
        e_call_fn(b, (void *)(uintptr_t)jit_dmem_wr32_unaligned);
        e_patch32(b, j_done); return;
    }

    case 0x32u: emit_lwc2(b, insn); return;
    case 0x3Au: emit_swc2(b, insn); return;

    default: return; /* INVALID / empty no-op slot */
    }
}

/* =========================================================================
 * Instruction classification for basic-block construction
 * ========================================================================= */
static int is_interp_only(uint32_t insn)
{
    unsigned op = (insn >> 26) & 0x3Fu;
    if (op == 0x00u && (insn & 0x3Fu) == 0x0Du) return 1; /* BREAK */
    if (op == 0x10u) {
        unsigned rs = (insn >> 21) & 31u;
        if (rs == 0x04u) {
            /* MTC0 triggers that start DMA/DPC or mutate HALT stay interp-only;
             * all MFC0 reads and non-trigger MTC0 latches run inline in JIT! */
            unsigned rd = (insn >> 11) & 31u;
            if (rd == 2u || rd == 3u || rd == 4u || rd == 9u || rd == 11u)
                return 1;
        }
    }
    return 0;
}

static int is_branch_or_jump(uint32_t insn)
{
    unsigned op = (insn >> 26) & 0x3Fu;
    if (op == 0x00u) {
        unsigned fn = insn & 0x3Fu;
        return (fn == 0x08u || fn == 0x09u);              /* JR / JALR */
    }
    if (op == 0x01u) {
        unsigned rt = (insn >> 16) & 31u;
        return (rt == 0x00u || rt == 0x01u || rt == 0x10u || rt == 0x11u);
    }
    return (op >= 0x02u && op <= 0x07u);                  /* J/JAL/BEQ/BNE/BLEZ/BGTZ */
}

/* =========================================================================
 * Microcode page cache (16 snapshots x 256 KiB code buffer each)
 * ========================================================================= */
#define JIT_MAX_PAGES     64
#define JIT_PAGE_CODE_SZ  (1024u * 1024u)
#define JIT_STUB_BUF_SZ   4096u
#define JIT_MAX_BLK_INSNS 20

typedef struct {
    int      valid;
    uint64_t hash;
    uint64_t last_use;
    uint32_t words[1024];
    void    *dispatch[1024];
    uint8_t  blk_max_cyc[1024];
    uint8_t  blk_max_ins[1024];
    uint8_t *code;
    size_t   code_pos;
} rx_jit_page_t;

typedef void (*rx_jit_entry_fn)(uint32_t *gpr, uint8_t *dmem, rx_vu_t *vu,
                                rx_jit_ctx_t *ctx, void **dispatch, void *target);

static int             g_jit_init_done;
static int             g_jit_init_ok;
static uint8_t        *g_jit_stub_mem;
static rx_jit_entry_fn g_jit_trampoline;
static void           *g_jit_exit_stub;
static void           *g_jit_uncompiled_stub;
static void           *g_jit_interp_stub;

static rx_jit_page_t   g_jit_pages[JIT_MAX_PAGES];
static rx_jit_page_t  *g_jit_active;
static uint64_t        g_jit_use_seq;
static int             g_jit_imem_dirty = 1;
#ifdef RX_JIT_PROFILE
#include <stdio.h>
static uint64_t g_jp_calls, g_jp_tramp, g_jp_compiles, g_jp_page_miss, g_jp_page_hit, g_jp_flushes;
static uint64_t g_jp_jit_insns, g_jp_jit_cyc, g_jp_bail_small, g_jp_bail_ev, g_jp_bail_blk, g_jp_interp_stub;
static uint64_t g_jp_hlp_vec, g_jp_hlp_lwc, g_jp_hlp_swc, g_jp_hlp_cop2, g_jp_hlp_dmem;
static int g_jp_atexit;
static void jp_dump(void) {
    fprintf(stderr, "[JIT-PROF] calls=%llu tramp=%llu compiles=%llu page_hit=%llu page_miss=%llu flushes=%llu\n"
                    "[JIT-PROF] jit_insns=%llu total_rx_insn=%llu (%.1f%%) jit_cyc=%llu\n"
                    "[JIT-PROF] bail_small=%llu bail_ev=%llu bail_blk=%llu interp_stub=%llu\n"
                    "[JIT-PROF] helpers: vec=%llu lwc=%llu swc=%llu cop2=%llu dmem=%llu\n",
            (unsigned long long)g_jp_calls, (unsigned long long)g_jp_tramp,
            (unsigned long long)g_jp_compiles, (unsigned long long)g_jp_page_hit,
            (unsigned long long)g_jp_page_miss, (unsigned long long)g_jp_flushes,
            (unsigned long long)g_jp_jit_insns, (unsigned long long)RX_INSN,
            RX_INSN ? (100.0 * (double)g_jp_jit_insns / (double)RX_INSN) : 0.0,
            (unsigned long long)g_jp_jit_cyc,
            (unsigned long long)g_jp_bail_small, (unsigned long long)g_jp_bail_ev,
            (unsigned long long)g_jp_bail_blk, (unsigned long long)g_jp_interp_stub,
            (unsigned long long)g_jp_hlp_vec, (unsigned long long)g_jp_hlp_lwc,
            (unsigned long long)g_jp_hlp_swc, (unsigned long long)g_jp_hlp_cop2,
            (unsigned long long)g_jp_hlp_dmem);
}
#endif

static uint64_t rx_hash_imem(const uint8_t *imem)
{
    uint64_t h = 14695981039346656037ull;
    const uint64_t *w = (const uint64_t *)imem;
    for (int i = 0; i < 512; i++) {
        uint64_t v;
        memcpy(&v, w + i, 8);
        h ^= v;
        h *= 1099511628211ull;
    }
    return h;
}

static int rx_jit_init_stubs(void)
{
    if (g_jit_init_done) return g_jit_init_ok;
    g_jit_init_done = 1;
    g_jit_stub_mem = (uint8_t *)rx_jit_alloc_exec(JIT_STUB_BUF_SZ);
    if (!g_jit_stub_mem) return 0;

    xbuf_t b = { g_jit_stub_mem, 0, JIT_STUB_BUF_SZ, 0 };

    /* ---- 1. Exit stub: saves RBP (budget_rem) + restores callee-saved regs ---- */
    g_jit_exit_stub = b.buf + b.pos;
    e_st64(&b, R14, OFF_BUDGET_REM, RBP);
#if defined(_WIN32)
    for (int i = 6; i < 16; i++)
        e_movdqu_xm(&b, i, RSP, FRAME_XMM_SAVE + (i - 6) * 16);
    e_add64_ri(&b, RSP, FRAME_BYTES);
    e_pop(&b, R15);
    e_pop(&b, R14);
    e_pop(&b, R13);
    e_pop(&b, R12);
    e_pop(&b, RSI);
    e_pop(&b, RDI);
    e_pop(&b, RBX);
    e_pop(&b, RBP);
#else
    e_add64_ri(&b, RSP, FRAME_BYTES);
    e_pop(&b, R15);
    e_pop(&b, R14);
    e_pop(&b, R13);
    e_pop(&b, R12);
    e_pop(&b, RBX);
    e_pop(&b, RBP);
#endif
    e_ret(&b);

    /* ---- 2. Uncompiled-block stub (EAX = target PC) ---- */
    g_jit_uncompiled_stub = b.buf + b.pos;
    e_st32(&b, R14, OFF_PC, RAX);
    e_st32_imm(&b, R14, OFF_STOP, STOP_UNCOMPILED);
    e_jmp_m(&b, R14, OFF_EXIT_STUB);

    /* ---- 3. Interp-only slot stub (EAX = target PC) ---- */
    g_jit_interp_stub = b.buf + b.pos;
    e_st32(&b, R14, OFF_PC, RAX);
    e_st32_imm(&b, R14, OFF_STOP, STOP_INTERP);
    e_jmp_m(&b, R14, OFF_EXIT_STUB);

    /* ---- 4. Trampoline entry:
     * void trampoline(gpr, dmem, vu, ctx, dispatch, target_code)
     * SysV:  rdi, rsi, rdx, rcx, r8, r9
     * Win64: rcx, rdx, r8,  r9, [rsp+40], [rsp+48] (pre-push) ---- */
    g_jit_trampoline = (rx_jit_entry_fn)(uintptr_t)(b.buf + b.pos);
#if defined(_WIN32)
    e_push(&b, RBP);
    e_push(&b, RBX);
    e_push(&b, RDI);
    e_push(&b, RSI);
    e_push(&b, R12);
    e_push(&b, R13);
    e_push(&b, R14);
    e_push(&b, R15);
    e_mov_rr64(&b, RBP, RSP);
    e_sub64_ri(&b, RSP, FRAME_BYTES);
    for (int i = 6; i < 16; i++)
        e_movdqu_mx(&b, RSP, FRAME_XMM_SAVE + (i - 6) * 16, i);
    e_mov_rr64(&b, RBX, RCX);          /* gpr      */
    e_mov_rr64(&b, R12, RDX);          /* dmem     */
    e_mov_rr64(&b, R13, R8);           /* vu       */
    e_mov_rr64(&b, R14, R9);           /* ctx      */
    e_ld64(&b, R15, RBP, 104);         /* dispatch */
    e_ld64(&b, R10, RBP, 112);         /* target   */
#else
    e_push(&b, RBP);
    e_push(&b, RBX);
    e_push(&b, R12);
    e_push(&b, R13);
    e_push(&b, R14);
    e_push(&b, R15);
    e_sub64_ri(&b, RSP, FRAME_BYTES);
    e_mov_rr64(&b, RBX, RDI);          /* gpr      */
    e_mov_rr64(&b, R12, RSI);          /* dmem     */
    e_mov_rr64(&b, R13, RDX);          /* vu       */
    e_mov_rr64(&b, R14, RCX);          /* ctx      */
    e_mov_rr64(&b, R15, R8);           /* dispatch */
    e_mov_rr64(&b, R10, R9);           /* target   */
#endif
    e_ld64(&b, RBP, R14, OFF_BUDGET_REM);
    e_ld32(&b, RAX, R14, OFF_PC);
    e_jmp_r(&b, R10);

    if (b.oom) return 0;
    g_jit_init_ok = 1;
    return 1;
}

static rx_jit_page_t *rx_jit_get_page(const uint8_t *imem_ptr)
{
    if (!g_jit_imem_dirty && g_jit_active) return g_jit_active;
    uint64_t h = rx_hash_imem(imem_ptr);
    g_jit_use_seq++;

    if (g_jit_active && g_jit_active->valid && g_jit_active->hash == h &&
        memcmp(g_jit_active->words, imem_ptr, 4096) == 0) {
        g_jit_active->last_use = g_jit_use_seq;
        g_jit_imem_dirty = 0;
#ifdef RX_JIT_PROFILE
        g_jp_page_hit++;
#endif
        return g_jit_active;
    }

    int free_slot = -1;
    int lru_slot = 0;
    uint64_t lru_seq = UINT64_MAX;
    for (int i = 0; i < JIT_MAX_PAGES; i++) {
        if (g_jit_pages[i].valid && g_jit_pages[i].hash == h &&
            memcmp(g_jit_pages[i].words, imem_ptr, 4096) == 0) {
            g_jit_pages[i].last_use = g_jit_use_seq;
            g_jit_active = &g_jit_pages[i];
            g_jit_imem_dirty = 0;
#ifdef RX_JIT_PROFILE
            g_jp_page_hit++;
#endif
            return g_jit_active;
        }
        if (!g_jit_pages[i].valid && free_slot < 0) free_slot = i;
        if (g_jit_pages[i].valid && g_jit_pages[i].last_use < lru_seq) {
            lru_seq = g_jit_pages[i].last_use;
            lru_slot = i;
        }
    }

#ifdef RX_JIT_PROFILE
    g_jp_page_miss++;
#endif

    int slot = (free_slot >= 0) ? free_slot : lru_slot;
    rx_jit_page_t *pg = &g_jit_pages[slot];
    if (!pg->code) {
        pg->code = (uint8_t *)rx_jit_alloc_exec(JIT_PAGE_CODE_SZ);
        if (!pg->code) return NULL;
    }
    pg->valid = 1;
    pg->hash = h;
    pg->last_use = g_jit_use_seq;
    memcpy(pg->words, imem_ptr, 4096);
    pg->code_pos = 0;
    memset(pg->blk_max_cyc, 0, sizeof pg->blk_max_cyc);
    memset(pg->blk_max_ins, 0, sizeof pg->blk_max_ins);
    for (int i = 0; i < 1024; i++) pg->dispatch[i] = g_jit_uncompiled_stub;
    g_jit_active = pg;
    g_jit_imem_dirty = 0;
    return pg;
}

/* Emit aggregated ledger increments for all VU ops in a list of insns */
static void emit_ledger_batch(xbuf_t *b, const int *cls_counts, int n_cls)
{
    int any = 0;
    for (int i = 0; i < n_cls; i++) if (cls_counts[i] > 0) { any = 1; break; }
    if (!any) return;
    e_ld64(b, RDX, R14, OFF_LEDGER);
    for (int i = 0; i < n_cls; i++) {
        if (cls_counts[i] > 0)
            e_add64_mi(b, RDX, (int32_t)(i * 8), cls_counts[i]);
    }
}

/* Emit counter update + chain jump to constant target PC */
static void emit_chain_const(xbuf_t *b, uint32_t target_pc,
                             int32_t n_insns, int32_t n_cycles, int32_t n_vec)
{
    e_sub64_ri(b, RBP, n_cycles);
    if (n_cycles != n_insns) e_add64_mi(b, R14, OFF_STALLS, n_cycles - n_insns);
    if (n_vec) e_add64_mi(b, R14, OFF_VEC_INSNS, n_vec);
    e_mov_ri32(b, RAX, target_pc);
    e_jmp_m(b, R15, (int32_t)((target_pc >> 2) * 8u));
}

/* Emit counter update + chain jump to dynamic target PC in [RSP + FRAME_TARGET] */
static void emit_chain_dyn(xbuf_t *b, int32_t n_insns, int32_t n_cycles, int32_t n_vec)
{
    e_sub64_ri(b, RBP, n_cycles);
    if (n_cycles != n_insns) e_add64_mi(b, R14, OFF_STALLS, n_cycles - n_insns);
    if (n_vec) e_add64_mi(b, R14, OFF_VEC_INSNS, n_vec);
    e_ld32(b, RAX, RSP, FRAME_TARGET);
    /* Preserve unaligned PC edge case by exiting cleanly to interpreter */
    e_test32_ri(b, RAX, 3u);
    size_t j_unaligned = e_jcc32_fwd(b, CC_NE);
    /* dispatch[eax >> 2] = [r15 + rax*2] since (eax & 3) == 0 */
    e_jmp_sib(b, R15, RAX, 1);
    e_patch32(b, j_unaligned);
    e_st32(b, R14, OFF_PC, RAX);
    e_st32_imm(b, R14, OFF_STOP, STOP_INTERP);
    e_jmp_m(b, R14, OFF_EXIT_STUB);
}

/* Compile one basic block starting at start_pc into pg->code */
static void *rx_jit_compile_block(rx_jit_page_t *pg, uint32_t start_pc)
{
    start_pc &= 0xFFCu;
    uint32_t first = pg->words[start_pc >> 2];

    /* Single interp-only slot -> punt straight to interpreter */
    if (is_interp_only(first)) {
        pg->dispatch[start_pc >> 2] = g_jit_interp_stub;
        return g_jit_interp_stub;
    }

    /* Check space in page code buffer; flush page cleanly if nearly full */
    if (pg->code_pos + 24576u > JIT_PAGE_CODE_SZ) {
#ifdef RX_JIT_PROFILE
        g_jp_flushes++;
#endif
        pg->code_pos = 0;
        for (int i = 0; i < 1024; i++) pg->dispatch[i] = g_jit_uncompiled_stub;
    }
#ifdef RX_JIT_PROFILE
    g_jp_compiles++;
#endif

    /* Scan block prefix */
    uint32_t prefix_insns[JIT_MAX_BLK_INSNS];
    int      cls_counts[96];
    memset(cls_counts, 0, sizeof cls_counts);
    int      n_prefix = 0;
    int      prefix_vec = 0;
    uint32_t pc = start_pc;

    int      has_term = 0;
    uint32_t term_pc = 0;
    uint32_t term_insn = 0;
    uint32_t delay_insn = 0;
    int      delay_cls = -1;

    while (n_prefix < JIT_MAX_BLK_INSNS) {
        uint32_t insn = pg->words[pc >> 2];
        if (is_interp_only(insn)) break;
        if (is_branch_or_jump(insn)) {
            uint32_t d_pc = (pc + 4u) & 0xFFCu;
            uint32_t d_insn = pg->words[d_pc >> 2];
            if (is_interp_only(d_insn) || is_branch_or_jump(d_insn)) {
                /* Do not fuse branch/interp inside delay slot */
                if (n_prefix == 0) {
                    pg->dispatch[start_pc >> 2] = g_jit_interp_stub;
                    return g_jit_interp_stub;
                }
                break;
            }
            has_term = 1;
            term_pc = pc;
            term_insn = insn;
            delay_insn = d_insn;
            delay_cls = rx_vec_slot_class(d_insn);
            break;
        }
        prefix_insns[n_prefix++] = insn;
        int vc = rx_vec_slot_class(insn);
        if (vc >= 0 && vc < 96) { cls_counts[vc]++; prefix_vec++; }
        pc = (pc + 4u) & 0xFFCu;
        if (pc == start_pc) break; /* tight non-branch wrap */
    }

    int32_t max_insns  = has_term ? (n_prefix + 2) : n_prefix;
    int32_t max_cycles = has_term ? (n_prefix + 3) : n_prefix;

    xbuf_t b = { pg->code, pg->code_pos, JIT_PAGE_CODE_SZ, 0 };
    void *entry = pg->code + pg->code_pos;

    /* ---- Prologue: verify atomic budget_rem (in RBP; already <= cap_rem!) ---- */
    e_cmp64_ri(&b, RBP, max_cycles);
    size_t j_oob1 = e_jcc32_fwd(&b, CC_L);

    /* ---- Emit straight-line prefix ---- */
    for (int i = 0; i < n_prefix; i++)
        emit_nonbranch(&b, prefix_insns[i], (uint32_t)i);
    if (!g_rx_fast_interactive)
        emit_ledger_batch(&b, cls_counts, 95);

    if (!has_term) {
        /* Straight-line fallthrough to pc */
        emit_chain_const(&b, pc, n_prefix, n_prefix, prefix_vec);
    } else {
        unsigned op = (term_insn >> 26) & 0x3Fu;
        unsigned rs = (term_insn >> 21) & 31u;
        unsigned rt = (term_insn >> 16) & 31u;
        unsigned rd = (term_insn >> 11) & 31u;
        unsigned fn = term_insn & 0x3Fu;
        int32_t  simm = (int32_t)(int16_t)(term_insn & 0xFFFFu);
        uint32_t fall_pc = (term_pc + 4u) & 0xFFCu;
        uint32_t btarget = (op == 0x02u || op == 0x03u)
                               ? ((term_insn << 2) & 0xFFFu)
                               : ((term_pc + 4u + (uint32_t)(simm << 2)) & 0xFFFu);
        uint32_t link_val = (term_pc + 8u) & 0xFFFu;
        int      d_is_vec = (delay_cls >= 0) ? 1 : 0;

        if (op == 0x00u && (fn == 0x08u || fn == 0x09u)) {
            /* JR / JALR (always taken; read target BEFORE writing rd!) */
            if (rs) {
                e_ld32(&b, RAX, RBX, (int32_t)(rs * 4u));
                e_alu32_ri(&b, 4, RAX, 0xFFF);
            } else {
                e_mov_ri32(&b, RAX, 0);
            }
            e_st32(&b, RSP, FRAME_TARGET, RAX);
            if (fn == 0x09u && rd != 0u)
                e_st32_imm(&b, RBX, (int32_t)(rd * 4u), link_val);
            /* Dispatch trapmon witness for audited jr $v0 sites 0x054 / 0x05C */
            if (term_insn == 0x00400008u && (term_pc == 0x054u || term_pc == 0x05Cu)) {
                e_mov_ri32(&b, ABI_ARG0, term_pc);
                e_mov_ri32(&b, ABI_ARG1, term_insn);
                e_ld32(&b, ABI_ARG2, RSP, FRAME_TARGET);
                e_call_fn(&b, (void *)(uintptr_t)jit_observe_disp_call);
            }
            emit_nonbranch(&b, delay_insn, (uint32_t)(n_prefix + 1));
            if (d_is_vec && !g_rx_fast_interactive) {
                e_ld64(&b, RDX, R14, OFF_LEDGER);
                e_add64_mi(&b, RDX, (int32_t)(delay_cls * 8), 1);
            }
            emit_chain_dyn(&b, n_prefix + 2, n_prefix + 3, prefix_vec + d_is_vec);
        } else if (op == 0x02u || op == 0x03u) {
            /* J / JAL (always taken) */
            if (op == 0x03u)
                e_st32_imm(&b, RBX, 31 * 4, link_val);
            emit_nonbranch(&b, delay_insn, (uint32_t)(n_prefix + 1));
            if (d_is_vec && !g_rx_fast_interactive) {
                e_ld64(&b, RDX, R14, OFF_LEDGER);
                e_add64_mi(&b, RDX, (int32_t)(delay_cls * 8), 1);
            }
            if ((btarget & 3u) == 0u) {
                emit_chain_const(&b, btarget, n_prefix + 2, n_prefix + 3, prefix_vec + d_is_vec);
            } else {
                e_st32_imm(&b, RSP, FRAME_TARGET, btarget);
                emit_chain_dyn(&b, n_prefix + 2, n_prefix + 3, prefix_vec + d_is_vec);
            }
        } else {
            /* Conditional branches: BEQ, BNE, BLEZ, BGTZ, BLTZ, BGEZ, BLTZAL, BGEZAL */
            size_t j_not_taken = 0;
            if (op == 0x01u) {
                /* REGIMM: read R(rs) FIRST, then unconditionally write $ra for AL forms! */
                e_ld32(&b, RAX, RBX, (int32_t)(rs * 4u));
                if (rt == 0x10u || rt == 0x11u)
                    e_st32_imm(&b, RBX, 31 * 4, link_val);
                e_test32_rr(&b, RAX, RAX);
                /* BLTZ/BLTZAL taken if < 0 (not taken if >= 0 -> CC_GE)
                 * BGEZ/BGEZAL taken if >= 0 (not taken if < 0 -> CC_L) */
                uint8_t nt_cc = (rt == 0x00u || rt == 0x10u) ? CC_GE : CC_L;
                j_not_taken = e_jcc32_fwd(&b, nt_cc);
            } else if (op == 0x04u || op == 0x05u) {
                e_ld32(&b, RAX, RBX, (int32_t)(rs * 4u));
                if (rt) e_alu32_rm(&b, 0x3Bu, RAX, RBX, (int32_t)(rt * 4u));
                else    e_test32_rr(&b, RAX, RAX);
                uint8_t nt_cc = (op == 0x04u) ? CC_NE : CC_E;
                j_not_taken = e_jcc32_fwd(&b, nt_cc);
            } else if (op == 0x06u || op == 0x07u) {
                e_ld32(&b, RAX, RBX, (int32_t)(rs * 4u));
                e_test32_rr(&b, RAX, RAX);
                /* BLEZ taken if <= 0 (not taken if > 0 -> CC_G)
                 * BGTZ taken if > 0  (not taken if <= 0 -> CC_LE) */
                uint8_t nt_cc = (op == 0x06u) ? CC_G : CC_LE;
                j_not_taken = e_jcc32_fwd(&b, nt_cc);
            }

            /* TAKEN path: execute delay slot, charge n_prefix+2 insns & n_prefix+3 cycles */
            emit_nonbranch(&b, delay_insn, (uint32_t)(n_prefix + 1));
            if (d_is_vec && !g_rx_fast_interactive) {
                e_ld64(&b, RDX, R14, OFF_LEDGER);
                e_add64_mi(&b, RDX, (int32_t)(delay_cls * 8), 1);
            }
            if ((btarget & 3u) == 0u) {
                emit_chain_const(&b, btarget, n_prefix + 2, n_prefix + 3, prefix_vec + d_is_vec);
            } else {
                e_st32_imm(&b, RSP, FRAME_TARGET, btarget);
                emit_chain_dyn(&b, n_prefix + 2, n_prefix + 3, prefix_vec + d_is_vec);
            }

            /* NOT-TAKEN path: delay slot does NOT run as a delay slot; fall through to fall_pc */
            e_patch32(&b, j_not_taken);
            emit_chain_const(&b, fall_pc, n_prefix + 1, n_prefix + 1, prefix_vec);
        }
    }

    /* ---- Budget / cap exit handler ---- */
    e_patch32(&b, j_oob1);
    e_st32_imm(&b, R14, OFF_PC, start_pc);
    e_st32_imm(&b, R14, OFF_STOP, STOP_BUDGET);
    e_jmp_m(&b, R14, OFF_EXIT_STUB);

    if (b.oom) {
        pg->dispatch[start_pc >> 2] = g_jit_interp_stub;
        return g_jit_interp_stub;
    }

    /* Align next block to 16 bytes for optimal front-end fetch */
    pg->code_pos = (b.pos + 15u) & ~15u;
    pg->blk_max_cyc[start_pc >> 2] = (uint8_t)max_cycles;
    pg->blk_max_ins[start_pc >> 2] = (uint8_t)max_insns;
    pg->dispatch[start_pc >> 2] = entry;
    return entry;
}

/* =========================================================================
 * Public internal entry points called from ijim_rspexec_core.c
 * ========================================================================= */
void rx_jit_reset(void)
{
    g_jit_active = NULL;
    g_jit_imem_dirty = 1;
}

void rx_jit_invalidate_imem(void)
{
    g_jit_imem_dirty = 1;
}

int64_t rx_jit_run(int64_t budget_cycles, int64_t cap_rem,
                   int64_t next_ev_cycle, int is_pump,
                   int64_t *out_slots, int *out_stop_reason)
{
    if (out_slots) *out_slots = 0;
    if (out_stop_reason) *out_stop_reason = STOP_BUDGET;
    if (!g_rx_jit_enabled || !g_rx_fast_dmem || !g_rx_fast_imem) return 0;
#ifdef RX_JIT_PROFILE
    if (!g_jp_atexit) { g_jp_atexit = 1; atexit(jp_dump); }
    g_jp_calls++;
#endif
    if ((RX_PC & 3u) != 0u) return 0;
    if (budget_cycles < 3 || cap_rem <= 0) {
#ifdef RX_JIT_PROFILE
        g_jp_bail_small++;
#endif
        return 0;
    }

    /* Clamp cycle budget strictly BEFORE next DMA/DPC deadline and <= cap_rem
     * (since every insn costs >= 1 cycle, cycles <= cap_rem guarantees insns <= cap_rem). */
    int64_t limit = budget_cycles;
    if (cap_rem < limit) limit = cap_rem;
    int clamped_by_ev = 0;
    if (next_ev_cycle != INT64_MAX) {
        int64_t slack = next_ev_cycle - 1 - (int64_t)RX_CYCLES;
        if (slack <= 0) {
#ifdef RX_JIT_PROFILE
            g_jp_bail_ev++;
#endif
            if (out_stop_reason) *out_stop_reason = STOP_INTERP;
            return 0;
        }
        if (slack < limit) { limit = slack; clamped_by_ev = 1; }
    }
    if (limit < 3) {
#ifdef RX_JIT_PROFILE
        if (clamped_by_ev) g_jp_bail_ev++; else g_jp_bail_small++;
#endif
        if (out_stop_reason) *out_stop_reason = clamped_by_ev ? STOP_INTERP : STOP_BUDGET;
        return 0;
    }

    if (!rx_jit_init_stubs()) return 0;
    rx_jit_page_t *pg = rx_jit_get_page(g_rx_fast_imem);
    if (!pg) return 0;

    rx_jit_ctx_t ctx;
    ctx.budget_rem  = limit;
    ctx.init_limit  = limit;
    ctx.stalls      = 0;
    ctx.vec_insns   = 0;
    ctx.pc          = RX_PC & 0xFFCu;
    ctx.stop_reason = STOP_BUDGET;
    ctx.ledger      = rx_vec_ledger_ptr();
    ctx.exit_stub   = g_jit_exit_stub;

    for (;;) {
        unsigned idx = ctx.pc >> 2;
        void *target = pg->dispatch[idx];
        if (target == g_jit_uncompiled_stub) {
            if (ctx.budget_rem < 3) { ctx.stop_reason = STOP_BUDGET; break; }
            target = rx_jit_compile_block(pg, ctx.pc);
        }
        if (target == g_jit_interp_stub) {
#ifdef RX_JIT_PROFILE
            g_jp_interp_stub++;
#endif
            ctx.stop_reason = STOP_INTERP;
            break;
        }
        if (ctx.budget_rem < (int64_t)pg->blk_max_cyc[idx]) {
#ifdef RX_JIT_PROFILE
            g_jp_bail_blk++;
#endif
            ctx.stop_reason = STOP_BUDGET;
            break;
        }

#ifdef RX_JIT_PROFILE
        g_jp_tramp++;
#endif
        g_jit_trampoline(RX_GPR, g_rx_fast_dmem, &RX_VU, &ctx, pg->dispatch, target);
        if (ctx.stop_reason != STOP_UNCOMPILED) break;
    }

    if (out_stop_reason) {
        *out_stop_reason = (ctx.stop_reason == STOP_BUDGET && clamped_by_ev)
                               ? STOP_INTERP : (int)ctx.stop_reason;
    }
    uint64_t done_cyc  = (uint64_t)(limit - ctx.budget_rem);
    uint64_t done_insn = done_cyc - ctx.stalls;
    if (done_insn > 0) {
#ifdef RX_JIT_PROFILE
        g_jp_jit_insns += done_insn;
        g_jp_jit_cyc += done_cyc;
#endif
        RX_PC = ctx.pc & 0xFFFu;
        RX_INSN += done_insn;
        RX_CYCLES += done_cyc;
        RX_INSN_VEC += ctx.vec_insns;
        if (out_slots) *out_slots = (int64_t)done_insn;
        (void)is_pump;
    }
    return (int64_t)done_cyc;
}

#endif /* RX_JIT_SUPPORTED */
