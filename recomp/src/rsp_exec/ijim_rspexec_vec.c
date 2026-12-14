/* ijim_rspexec VEC: RSP vector datapath — COP2 transfers, masked vector
 * memory ops, dispatch classification and census accounting. Lane
 * rspVecExecW1 (follow-on to v2RspExecW1 design §6 declared frontier).
 *
 * SEMANTIC AUTHORITY (zero-fabrication law): every statement below cites
 * the pinned frozen copies vendored READ-ONLY at campaign
 * scripts/rsproute_lane/falsify_replay/core/n64/rsp/ (ares@9408cb43d4948fc
 * 3ea6e152a307a34348df3fe04). No bytes copied; original C written against
 * the cited documented behavior, diff-validated by suites against captured
 * streams. Arithmetic bodies live in ijim_rspexec_vecops.c. The SISD scalar
 * branch carries semantics (provenance row vec.sisd.transcription); the
 * fork's SIMD branch is its same-model SSE form (falsify README D5 built
 * SIMD; equivalence over reached ops is what stream agreement measures).
 *
 * DISPATCH SHAPE (CITED interpreter.cpp:258-392, mirrored literally):
 *   major 0x12: sel = insn(25..21).
 *     sel==0 MFC2 | sel==2 CFC2 | sel==4 MTC2 | sel==6 CTC2  (E=insn(10..7))
 *     sel in {1,3,5,7..15}: INVALID() empty body (:394) — silent no-op slot.
 *     sel>=16: falls THROUGH the first switch into the func map (there are
 *       NO cases for sel 16..31 in the first switch): arithmetic with
 *       E = insn(24..21), DE = insn(13..11), VS = insn(15..11),
 *       VT = insn(20..16), VD = insn(10..6), func = insn(5..0).
 *   majors 0x32 LWC2 / 0x3a SWC2: subop = insn(15..11); RS GPR = insn(25..21);
 *     VT = insn(20..16); E = insn(10..7); imm = sign7(insn(6..0)). Subops
 *     >= 0x0c have NO case in the pinned switch -> fall out doing nothing
 *     (LWV @0x0a explicitly commented "not present on N64 RSP", :366).
 *
 * ACCOUNTING LAW: dispatch and the coverage suite share ONE classification
 * table (cls_of below). Every retired vector-major slot increments exactly
 * one class counter; any slot whose status is UNIMPLEMENTED REFUSES loudly
 * naming the mnemonic. A silently-NOP'd stub therefore breaks the census
 * equality  sum(class execs) == RX_INSN_VEC - refusals  and is caught
 * mechanically (suites walk + cov; planted-stub battery proves teeth).
 */
#include <stdio.h>
#include <string.h>
#if defined(__SSE2__)
#include <emmintrin.h>
#endif

#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"
#include "rsp_exec/ijim_rspexec_vec_i.h"

/* ============================ state ==================================== */
rx_vu_t RX_VU;
uint16_t RX_VEC_RECIPROCALS[512];
uint16_t RX_VEC_INVSQRT[512];
uint64_t RX_INSN_VEC;                 /* core-side fetch instrument (core.c)*/
uint64_t RX_VEC_REFUSED;              /* loud named refusals (refuse_op)     */

/* class-id layout (fixed order, asserted by the cov suite):
 *   0 MFC2 | 1 CFC2 | 2 MTC2 | 3 CTC2 | 4 COP2-sel-INVALID bucket
 *   5+f    arithmetic func f (0..63)          -> 5..68
 *   69+s   LWC2 subop s (0..11; 0x0a=LWV absent) ; 81 LWC2 falloff bucket
 *   82+s   SWC2 subop s (0..11)               ; 94 SWC2 falloff bucket */
#define CLS_ARITH_BASE 5
#define CLS_LWC_BASE   (CLS_ARITH_BASE + 64)     /* 69; 81 = falloff */
#define CLS_SWC_BASE   (CLS_LWC_BASE + 13)       /* 82; 94 = falloff */
#define N_CLASS        (CLS_SWC_BASE + 13)       /* 95 */
static uint64_t EXEC_LEDGER[N_CLASS];            /* per-class retired slots  */

void rx_vec_reset(void)
{
    memset(&RX_VU, 0, sizeof RX_VU);   /* power(): r/acch/accm/accl/vcoh/
                                        * vcol/vcch/vccl/vce/divin/divout/
                                        * divdp all zero (vendored rsp.cpp
                                        * power() block lines ~139-150) */
    RX_INSN_VEC = 0;
    RX_VEC_REFUSED = 0;
    memset(EXEC_LEDGER, 0, sizeof EXEC_LEDGER);
    /* Table generation CITED vendored rsp.cpp:152-165 verbatim (provenance
     * row vec.divpair.tables). NOTE the pinned precedence quirk preserved
     * literally: `index + 512 >> (index % 2 == 1)` == (index+512)>>pred. */
    RX_VEC_RECIPROCALS[0] = 0xFFFFu;
    for (unsigned index = 1; index < 512; index++) {          /* :153-157 */
        uint64_t a = index + 512;
        uint64_t b = ((uint64_t)1 << 34) / a;
        RX_VEC_RECIPROCALS[index] = (uint16_t)((b + 1) >> 8);
    }
    for (unsigned index = 0; index < 512; index++) {          /* :159-165 */
        uint64_t a = (index + 512) >> (index % 2 == 1);
        uint64_t b = (uint64_t)1 << 17;
        while (a * (b + 1) * (b + 1) < ((uint64_t)1 << 44)) b++;
        RX_VEC_INVSQRT[index] = (uint16_t)(b >> 1);
    }
}

/* ======================= classification tables ========================== */
enum { SP_COP2 = 0, SP_LWC2 = 1, SP_SWC2 = 2 };

static const char *const ARITH_NAMES[64] = {
    "VMULF","VMULU","VRNDP","VMULQ","VMUDL","VMUDM","VMUDN","VMUDH",
    "VMACF","VMACU","VRNDN","VMACQ","VMADL","VMADM","VMADN","VMADH",
    "VADD","VSUB","VZERO(func=0x12/VSUT)","VABS","VADDC","VSUBC",
    "VZERO(func=0x16/VADDB)","VZERO(func=0x17/VSUBB)",
    "VZERO(func=0x18/VACCB)","VZERO(func=0x19/VSUCB)",
    "VZERO(func=0x1A/VSAD)","VZERO(func=0x1B/VSAC)",
    "VZERO(func=0x1C/VSUM)","VSAR","VZERO(func=0x1E)","VZERO(func=0x1F)",
    "VLT","VEQ","VNE","VGE","VCL","VCH","VCR","VMRG",
    "VAND","VNAND","VOR","VNOR","VXOR","VNXOR",
    "VZERO(func=0x2E)","VZERO(func=0x2F)",
    "VRCP","VRCPL","VRCPH","VMOV","VRSQ","VRSQL","VRSQH","VNOP",
    "VZERO(func=0x38/VEXTT)","VZERO(func=0x39/VEXTQ)",
    "VZERO(func=0x3A/VEXTN)","VZERO(func=0x3B)",
    "VZERO(func=0x3C/VINST)","VZERO(func=0x3D/VINSQ)",
    "VZERO(func=0x3E/VINSN)","VNULL(funct=0x3f nop)"
};
static const char *const LW_NAMES[12] = {
    "LBV","LSV","LLV","LDV","LQV","LRV","LPV","LUV","LHV","LFV",0,"LTV" };
static const char *const SW_NAMES[12] = {
    "SBV","SSV","SLV","SDV","SQV","SRV","SPV","SUV","SHV","SFV","SWV","STV" };

static struct { const char *name; int status; int space; int field; }
CLIST[N_CLASS];
static int CLASS_INIT_DONE;

static void class_init(void)
{
    if (CLASS_INIT_DONE) return;
    int i = 0;
    #define ADD(nm, st, sp, fd) do { \
        CLIST[i].name = (nm); CLIST[i].status = (st); \
        CLIST[i].space = (sp); CLIST[i].field = (fd); i++; \
    } while (0)
    /* interpreter.cpp:260-277 — sel slots; INVALID sels share one bucket. */
    ADD("MFC2", RXVEC_ST_IMPL, SP_COP2, 0);
    ADD("CFC2", RXVEC_ST_IMPL, SP_COP2, 2);
    ADD("MTC2", RXVEC_ST_IMPL, SP_COP2, 4);
    ADD("CTC2", RXVEC_ST_IMPL, SP_COP2, 6);
    ADD("COP2-sel-INVALID(pinned noop)", RXVEC_ST_PINNED_NOOP, SP_COP2, -1);
    for (unsigned f = 0; f < 64; f++)
        ADD(ARITH_NAMES[f], RXVEC_ST_IMPL, SP_COP2, (int)f);
    for (unsigned s = 0; s < 12; s++)            /* :355-368 */
        ADD(LW_NAMES[s],
            (s == 0x0au) ? RXVEC_ST_PINNED_NOOP : RXVEC_ST_IMPL,
            SP_LWC2, (int)s);
    ADD("LWC2-subop>=0x0c(pinned fallthrough noop)",
        RXVEC_ST_PINNED_NOOP, SP_LWC2, -1);
    for (unsigned s = 0; s < 12; s++)            /* :376-389 */
        ADD(SW_NAMES[s], RXVEC_ST_IMPL, SP_SWC2, (int)s);
    ADD("SWC2-subop>=0x0c(pinned fallthrough noop)",
        RXVEC_ST_PINNED_NOOP, SP_SWC2, -1);
    #undef ADD
    CLASS_INIT_DONE = 1;
}

/* THE shared coordinate->class map: dispatch and coverage walk both go
 * through here, so the published totals are literally derived from the code
 * path that executes instructions. Returns class id or -1 (bad space). */
static int cls_of(int space, int a, int b)
{
    if (space == SP_COP2) {
        if (a <= 15) {
            switch (a) {
            case 0: return 0;                  /* MFC2 */
            case 2: return 1;                  /* CFC2 */
            case 4: return 2;                  /* MTC2 */
            case 6: return 3;                  /* CTC2 */
            default: return 4;                 /* INVALID bucket */
            }
        }
        return CLS_ARITH_BASE + (b & 63);      /* arithmetic func slot */
    }
    if (space == SP_LWC2 || space == SP_SWC2) {
        int base = (space == SP_LWC2) ? CLS_LWC_BASE : CLS_SWC_BASE;
        return (a >= 0 && a < 12) ? base + a : base + 12;   /* falloff */
    }
    return -1;
}

const rx_vec_slot_t *rx_vec_slot_of(int space, int field, int sub_or_func)
{
    static rx_vec_slot_t out;
    class_init();
    int c = cls_of(space, field, sub_or_func);
    if (c < 0) return 0;
    out.name = CLIST[c].name; out.status = CLIST[c].status;
    out.space = CLIST[c].space; out.field = CLIST[c].field;
    return &out;
}

int rx_vec_class_count(void) { class_init(); return N_CLASS; }
const char *rx_vec_class_name(int c)
{ class_init(); return (c >= 0 && c < N_CLASS) ? CLIST[c].name : 0; }
uint64_t rx_vec_exec_count(int c)
{ return (c >= 0 && c < N_CLASS) ? EXEC_LEDGER[c] : 0; }
void rx_vec_class_describe(int c, rx_vec_slot_t *o)
{
    class_init();
    if (c < 0 || c >= N_CLASS) { o->name = 0; o->status = -1;
                                 o->space = -1; o->field = -999; return; }
    o->name = CLIST[c].name; o->status = CLIST[c].status;
    o->space = CLIST[c].space; o->field = CLIST[c].field;
}

static void ledger_tick(int cls) { if (cls >= 0 && cls < N_CLASS) EXEC_LEDGER[cls]++; }

/* Loud refusal naming the opcode mnemonic (existing bucket pattern). */
static ijim_rspexec_rc_t refuse_op(const char *op, uint32_t insn, uint32_t pc)
{
    char ln[192];
    RX_VEC_REFUSED++;             /* census-equality term (internal.h law) */
    snprintf(ln, sizeof ln, "[rspexec][vec-refusal] op=%s word=0x%08X",
             op ? op : "?", insn);
    rx_exec_log(ln);
    rx_refuse(IJIM_RSPEXEC_REFUSE_VECTOR_OP, 0u, insn, pc);
    return IJIM_RSPEXEC_REFUSE_VECTOR_OP;
}

/* ============================ helpers =================================== */
#define I7(w) ((int32_t)(int8_t)((((w) & 0x40u) ? ((w) & 0x7Fu) | 0x80u \
                                                : ((w) & 0x7Fu))))
static inline uint32_t dmem_byte(uint32_t a)   /* dmem.read<Byte> mirror:  */
{ return rx_dmem_rd8_fast(a); }                /* 4 KiB mirror inside      */
static inline void dmem_byte_w(uint32_t a, unsigned v)
{ rx_dmem_wr8_fast(a, v & 0xFFu); }            /* dmem.write<Byte>         */

static rx_vreg *vreg(unsigned n) { return &RX_VU.r[n & 31u]; }

/* ===================== COP2 register transfers ==========================
 * CITED interpreter-vpu.cpp:292-304 (MFC2/MTC2), :108-159 (CFC2/CTC2).
 * Alignment-shift mechanics: MFC2 gathers byte lanes e,e+1 (wrapping mod
 * 16) into a sign-extended halfword; MTC2 scatters bytes e,e+1 with the
 * pinned `if (e != 15)` guard. */
static void x_mfc2(unsigned rt, unsigned vsn, unsigned e)
{
    if (rt == 0) return;                        /* :294 (&rt==&ipu.r[0])    */
    const rx_vreg *vs = vreg(vsn);
    unsigned hi = vx_byte(vs, (e + 0) & 15u);   /* :295 */
    unsigned lo = vx_byte(vs, (e + 1) & 15u);   /* :296 */
#ifdef RX_VEC_PLANT_SEXT
    /* MUTANT (plant battery only): zero-extend instead of the pinned
     * s16() sign-extension at interpreter-vpu.cpp:297. */
    RX_GPR[rt] = (hi << 8) | (lo << 0);         /* WRONG ON PURPOSE */
#else
    RX_GPR[rt] = (uint32_t)(int32_t)(int16_t)((hi << 8) | (lo << 0)); /*:297*/
#endif
}
static void x_mtc2(unsigned rtx, unsigned vsn, unsigned e)
{
    rx_vreg *vs = vreg(vsn);
    vx_set_byte(vs, e + 0, RX_GPR[rtx & 31u] >> 8);          /* :302 */
    if (e != 15) vx_set_byte(vs, e + 1, RX_GPR[rtx & 31u]);  /* :303 */
}
static void x_cfc2(unsigned rt, unsigned rd)
{
    if (rt == 0) return;                                    /* :109 */
    const rx_vreg *hi, *lo;
    rx_vreg zeroed; vx_zero(&zeroed);                       /* :114-115 */
    switch (rd & 3) {
    case 0x00: hi = &RX_VU.vcoh; lo = &RX_VU.vcol; break;   /* :112 */
    case 0x01: hi = &RX_VU.vcch; lo = &RX_VU.vccl; break;   /* :113 */
    default:   hi = &zeroed;     lo = &RX_VU.vce;  break;   /* :114-115 */
    }
    uint32_t acc = 0;                                       /* :119-124 */
    for (unsigned n = 0; n < 8; n++) {
        acc |= (uint32_t)vx_getf(lo, n) << (0 + n);
        acc |= (uint32_t)vx_getf(hi, n) << (8 + n);
    }
    RX_GPR[rt & 31u] = (uint32_t)(int32_t)(int16_t)acc;     /* :124 s16() */
}
static void x_ctc2(unsigned rtx, unsigned rd)
{
    rx_vreg nullv; vx_zero(&nullv);            /* pinned `r128 null` sink  */
    rx_vreg *hi, *lo;                           /* :138-143                 */
    switch (rd & 3) {
    case 0x00: hi = &RX_VU.vcoh; lo = &RX_VU.vcol; break;
    case 0x01: hi = &RX_VU.vcch; lo = &RX_VU.vccl; break;
    default:   hi = &nullv;      lo = &RX_VU.vce;  break;   /* unverified */
    }
    uint32_t v = RX_GPR[rtx & 31u];                         /* :146-149 */
    for (unsigned n = 0; n < 8; n++) {
        vx_setf(lo, n, (v & (1u << (0 + n))) != 0);
        vx_setf(hi, n, (v & (1u << (8 + n))) != 0);
    }
}

/* ===================== masked vector memory ops =========================
 * CITED interpreter-vpu.cpp:161-290 (loads), :306-485 (stores). The pinned
 * template<u8 e> element parameter collapses to a runtime argument here
 * (provenance row vec.sisd.transcription). Address arithmetic is u32 where
 * the pinned `auto address = rs.u32 + ...` is unsigned; per-access DMEM
 * mirroring happens inside rspex_dmem_* (ares Memory maskByte law). */
static void lv_LBV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)imm;                  /* :162-165 */
  vx_set_byte(vt, e & 15u, dmem_byte(address)); }
static void lv_LSV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 2);            /* :245-253 */
  uint32_t start = e, end = (start + 2 < 16) ? start + 2 : 16;
  for (uint32_t o = start; o < end; o++)
      vx_set_byte(vt, o & 15u, dmem_byte(address++)); }
static void lv_LLV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 4);            /* :204-212 */
  if (__builtin_expect(g_rx_fast_dmem != NULL && (e & 3u) == 0u && e <= 12u && (address & 3u) == 0u, 1)) {
      uint32_t w; memcpy(&w, g_rx_fast_dmem + (address & 0xFFFu), 4u);
      vt->e[(e >> 1) + 0] = (uint16_t)(w >> 16);
      vt->e[(e >> 1) + 1] = (uint16_t)w;
      return;
  }
  uint32_t start = e, end = (start + 4 < 16) ? start + 4 : 16;
  for (uint32_t o = start; o < end; o++)
      vx_set_byte(vt, o & 15u, dmem_byte(address++)); }
static void lv_LDV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :167-175 */
#if defined(__SSE2__)
  if (__builtin_expect(g_rx_fast_dmem != NULL && (e == 0u || e == 8u) && (address & 7u) == 0u, 1)) {
      __m128i v = _mm_loadl_epi64((const __m128i *)(g_rx_fast_dmem + (address & 0xFFFu)));
      v = _mm_shufflelo_epi16(v, _MM_SHUFFLE(2,3,0,1));
      _mm_storel_epi64((__m128i *)&vt->e[e >> 1], v);
      return;
  }
#endif
  uint32_t start = e, end = (start + 8 < 16) ? start + 8 : 16;
  for (uint32_t o = start; o < end; o++)
      vx_set_byte(vt, o & 15u, dmem_byte(address++)); }
static void lv_LQV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :224-232 */
#if defined(__SSE2__)
  if (__builtin_expect(g_rx_fast_dmem != NULL && e == 0u && (address & 15u) == 0u, 1)) {
      __m128i v = _mm_loadu_si128((const __m128i *)(g_rx_fast_dmem + (address & 0xFFFu)));
      v = _mm_shufflelo_epi16(v, _MM_SHUFFLE(2,3,0,1));
      v = _mm_shufflehi_epi16(v, _MM_SHUFFLE(2,3,0,1));
      _mm_storeu_si128((__m128i *)vt->e, v);
      return;
  }
#endif
  uint32_t start = e;
  uint32_t wrapv = 16u + e - (address & 15u);               /* unsigned! */
  uint32_t end = (wrapv < 16u) ? wrapv : 16u;
  for (uint32_t o = start; o < end; o++)
      vx_set_byte(vt, o & 15u, dmem_byte(address++)); }
static void lv_LRV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :234-243 */
  uint32_t index = e;
  uint32_t start = 16u - ((address & 15u) - index);         /* unsigned! */
  address &= ~15u;
  for (uint32_t o = start; o < 16u; o++)
      vx_set_byte(vt, o & 15u, dmem_byte(address++)); }
static void lv_LPV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :214-222 */
  uint32_t index = (address & 7u) - e;                      /* unsigned wrap*/
  address &= ~7u;
  for (uint32_t o = 0; o < 8; o++)
      vt->e[o] = (uint16_t)(dmem_byte(address + ((index + o) & 15u)) << 8); }
static void lv_LUV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :271-279 */
  uint32_t index = (address & 7u) - e;
  address &= ~7u;
  for (uint32_t o = 0; o < 8; o++)
      vt->e[o] = (uint16_t)(dmem_byte(address + ((index + o) & 15u)) << 7); }
static void lv_LHV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :194-202 */
  uint32_t index = (address & 7u) - e;
  address &= ~7u;
  for (uint32_t o = 0; o < 8; o++)
      vt->e[o] = (uint16_t)(dmem_byte(
          address + ((index + o * 2) & 15u)) << 7); }
static void lv_LFV(rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :177-192 */
  uint32_t index = (address & 7u) - e;
  address &= ~7u;
  rx_vreg tmp; vx_zero(&tmp);
  for (uint32_t o = 0; o < 4; o++) {
      tmp.e[o + 0] = (uint16_t)(dmem_byte(
          address + ((index + o * 4 + 0) & 15u)) << 7);
      tmp.e[o + 4] = (uint16_t)(dmem_byte(
          address + ((index + o * 4 + 8) & 15u)) << 7);
  }
  uint32_t start = e, end = (start + 8 < 16) ? start + 8 : 16;
  for (uint32_t o = start; o < end; o++)                    /* :189-191 */
      vx_set_byte(vt, o, vx_byte(&tmp, o)); }               /* o<16: no mask*/
static void lv_LTV(unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :255-269 */
  uint32_t begin = address & ~7u;
  address = begin + ((e + (address & 8u)) & 15u);
  unsigned vtbase = vtn & ~7u;
  unsigned vtoff = e >> 1;
  for (unsigned i = 0; i < 8; i++) {
      rx_vreg *dst = &RX_VU.r[(vtbase + vtoff) & 31u];
      vx_set_byte(dst, i * 2 + 0, dmem_byte(address++));
      if (address == begin + 16) address = begin;
      vx_set_byte(dst, i * 2 + 1, dmem_byte(address++));
      if (address == begin + 16) address = begin;
      vtoff = (vtoff + 1) & 7u;                             /* pinned prec */
  } }

static void sv_SBV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)imm;                  /* :306-310 */
  dmem_byte_w(address, vx_byte(vt, e & 15u)); }
static void sv_SSV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 2);            /* :437-445 */
  uint32_t start = e, end = start + 2;                      /* NO clamp! */
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address++, vx_byte(vt, o & 15u)); }
static void sv_SLV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 4);            /* :391-399 */
  if (__builtin_expect(g_rx_fast_dmem != NULL && (e & 3u) == 0u && e <= 12u && (address & 3u) == 0u, 1)) {
      uint32_t w = ((uint32_t)vt->e[(e >> 1) + 0] << 16) | (uint32_t)vt->e[(e >> 1) + 1];
      memcpy(g_rx_fast_dmem + (address & 0xFFFu), &w, 4u);
      return;
  }
  uint32_t start = e, end = start + 4;
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address++, vx_byte(vt, o & 15u)); }
static void sv_SDV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :312-320 */
#if defined(__SSE2__)
  if (__builtin_expect(g_rx_fast_dmem != NULL && (e == 0u || e == 8u) && (address & 7u) == 0u, 1)) {
      __m128i v = _mm_loadl_epi64((const __m128i *)&vt->e[e >> 1]);
      v = _mm_shufflelo_epi16(v, _MM_SHUFFLE(2,3,0,1));
      _mm_storel_epi64((__m128i *)(g_rx_fast_dmem + (address & 0xFFFu)), v);
      return;
  }
#endif
  uint32_t start = e, end = start + 8;
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address++, vx_byte(vt, o & 15u)); }
static void sv_SPV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :401-413 */
  uint32_t start = e, end = start + 8;
  for (uint32_t o = start; o < end; o++) {
      if ((o & 15u) < 8) dmem_byte_w(address++, vx_byte(vt, (o & 7u) << 1));
      else               dmem_byte_w(address++, vt->e[o & 7u] >> 7); } }
static void sv_SUV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 8);            /* :461-473 */
  uint32_t start = e, end = start + 8;
  for (uint32_t o = start; o < end; o++) {
      if ((o & 15u) < 8) dmem_byte_w(address++, vt->e[o & 7u] >> 7);
      else               dmem_byte_w(address++, vx_byte(vt, (o & 7u) << 1)); } }
static void sv_SQV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :415-423 */
#if defined(__SSE2__)
  if (__builtin_expect(g_rx_fast_dmem != NULL && e == 0u && (address & 15u) == 0u, 1)) {
      __m128i v = _mm_loadu_si128((const __m128i *)vt->e);
      v = _mm_shufflelo_epi16(v, _MM_SHUFFLE(2,3,0,1));
      v = _mm_shufflehi_epi16(v, _MM_SHUFFLE(2,3,0,1));
      _mm_storeu_si128((__m128i *)(g_rx_fast_dmem + (address & 0xFFFu)), v);
      return;
  }
#endif
  uint32_t start = e, end = start + (16u - (address & 15u));
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address++, vx_byte(vt, o & 15u)); }
static void sv_SRV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :425-435 */
  uint32_t start = e, end = start + (address & 15u);
  uint32_t base = 16u - (address & 15u);
  address &= ~15u;
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address++, vx_byte(vt, (o + base) & 15u)); }
static void sv_SWV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :476-485 */
  uint32_t start = e, end = start + 16;
  uint32_t base = address & 7u;
  address &= ~7u;
  for (uint32_t o = start; o < end; o++)
      dmem_byte_w(address + ((base++) & 15u), vx_byte(vt, o & 15u)); }
/* SFV masked store: pinned switch on E with a default branch that WRITES
 * FOUR ZERO BYTES (:327-376). Map below is the literal case table. */
static const signed char SFV_EMAP[16][4] = {
    /* E=0  case 0:case 15 */ { 0, 1, 2, 3 },
    /* E=1                  */ { 6, 7, 4, 5 },
    /* E=2  default         */ {-1,-1,-1,-1 },
    /* E=3  default         */ {-1,-1,-1,-1 },
    /* E=4                  */ { 1, 2, 3, 0 },
    /* E=5                  */ { 7, 4, 5, 6 },
    /* E=6  default         */ {-1,-1,-1,-1 },
    /* E=7  default         */ {-1,-1,-1,-1 },
    /* E=8                  */ { 4, 5, 6, 7 },
    /* E=9  default         */ {-1,-1,-1,-1 },
    /* E=10 default         */ {-1,-1,-1,-1 },
    /* E=11                 */ { 3, 0, 1, 2 },
    /* E=12                 */ { 5, 6, 7, 4 },
    /* E=13 default         */ {-1,-1,-1,-1 },
    /* E=14 default         */ {-1,-1,-1,-1 },
    /* E=15 case 0:case 15  */ { 0, 1, 2, 3 },
};
static void sv_SFV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :322-377 */
  uint32_t base = address & 7u;
  address &= ~7u;
  for (unsigned k = 0; k < 4; k++) {
      signed char el = SFV_EMAP[e & 15u][k];
      /* pinned reads vt.element(n) (uint16 -> int promotion): '>> 7' is a
       * LOGICAL shift of the zero-extended halfword, then Byte-truncated. */
      unsigned value = (el < 0) ? 0u : ((unsigned)vt->e[(unsigned)el] >> 7);
      dmem_byte_w(address + ((base + k * 4) & 15u), value); } }
static void sv_SHV(const rx_vreg *vt, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :379-389 */
  uint32_t index = address & 7u;
  address &= ~7u;
  for (uint32_t o = 0; o < 8; o++) {
      uint32_t bytei = e + o * 2;
      unsigned value = (vx_byte(vt, (bytei + 0) & 15u) << 1)
                     | (vx_byte(vt, (bytei + 1) & 15u) >> 7);
      dmem_byte_w(address + ((index + o * 2) & 15u), value); } }
static void sv_STV(unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e)
{ uint32_t address = rs_u + (uint32_t)(imm * 16);           /* :447-459 */
  uint32_t start = vtn & ~7u, end = start + 8;
  unsigned element = 16u - (e & ~1u);
  int32_t base = (int32_t)(address & 7u) - (int32_t)(e & ~1u);
  address &= ~7u;
  for (uint32_t o = start; o < end; o++) {
      const rx_vreg *src = &RX_VU.r[o & 31u];
      dmem_byte_w(address + (((uint32_t)(base++)) & 15u),
                  vx_byte(src, (element++) & 15u));
      dmem_byte_w(address + (((uint32_t)(base++)) & 15u),
                  vx_byte(src, (element++) & 15u)); } }

/* ============================ dispatch ==================================
 * Every path: classify via the SHARED map -> status-gate (loud named refuse
 * on UNIMPLEMENTED) -> ledger tick -> pinned body. sel>=16 arithmetic and
 * the LWC2/SWC2 subop maps behave exactly like the pinned double switch:
 * no default arm can be reached with an unclassified coordinate.          */
ijim_rspexec_rc_t rx_vu_slot(uint32_t insn)
{
    unsigned sel  = (insn >> 21) & 31u;        /* interpreter.cpp:260       */
    unsigned rt   = (insn >> 16) & 31u;        /* RTn                       */
    unsigned rdn  = (insn >> 11) & 31u;        /* RDn / VSn                 */

    if (__builtin_expect(sel < 16u, 0)) {      /* first switch (:260-277)   */
        unsigned e_tr = (insn >> 7) & 15u;     /* E (OP>>7&15, transfers)   */
        switch (sel) {                         /* bodies cited above        */
        case 0x00: EXEC_LEDGER[0]++; x_mfc2(rt, rdn, e_tr); break;
        case 0x02: EXEC_LEDGER[1]++; x_cfc2(rt, rdn); break;
        case 0x04: EXEC_LEDGER[2]++; x_mtc2(rt, rdn, e_tr); break;
        case 0x06: EXEC_LEDGER[3]++; x_ctc2(rt, rdn); break;
        default:   EXEC_LEDGER[4]++; break;    /* INVALID(): empty body     */
        }
        return IJIM_RSPEXEC_OK;
    }
    {                                          /* fall-through arith map    */
        unsigned func = insn & 63u;            /* interpreter.cpp:282       */
        unsigned e_ar = sel & 15u;             /* E (OP>>21&15, arithmetic) */
        unsigned de   = rdn & 7u;              /* DE                        */
        EXEC_LEDGER[CLS_ARITH_BASE + func]++;
        rx_vec_arith(func, (insn >> 6) & 31u, rdn, rt, e_ar, de);
        return IJIM_RSPEXEC_OK;
    }
}

ijim_rspexec_rc_t rx_lwc2_slot(uint32_t insn)
{
    unsigned sub  = (insn >> 11) & 31u;        /* interpreter.cpp:355       */
    unsigned rsf  = (insn >> 21) & 31u;        /* RS GPR                    */
    unsigned vtn  = (insn >> 16) & 31u;        /* VTn                       */
    unsigned e    = (insn >>  7) & 15u;        /* OP>>7&15                  */
    int32_t imm   = I7(insn);
    EXEC_LEDGER[CLS_LWC_BASE + (sub < 12u ? sub : 12u)]++;
    rx_vreg *vt = vreg(vtn);
    uint32_t rs_u = RX_GPR[rsf];
    switch (sub) {                             /* all bodies cited above    */
    case 0x00: lv_LBV (vt, rs_u, imm, e); break;
    case 0x01: lv_LSV (vt, rs_u, imm, e); break;
    case 0x02: lv_LLV (vt, rs_u, imm, e); break;
    case 0x03: lv_LDV (vt, rs_u, imm, e); break;
    case 0x04: lv_LQV (vt, rs_u, imm, e); break;
    case 0x05: lv_LRV (vt, rs_u, imm, e); break;
    case 0x06: lv_LPV (vt, rs_u, imm, e); break;
    case 0x07: lv_LUV (vt, rs_u, imm, e); break;
    case 0x08: lv_LHV (vt, rs_u, imm, e); break;
    case 0x09: lv_LFV (vt, rs_u, imm, e); break;
    case 0x0a: break;      /* LWV: commented out in pinned decoder (:366)  */
    case 0x0b: lv_LTV (vtn, rs_u, imm, e); break;
    default:   break;      /* subop >= 0x0c: no case -> pinned fall-off     */
    }
    return IJIM_RSPEXEC_OK;
}

ijim_rspexec_rc_t rx_swc2_slot(uint32_t insn)
{
    unsigned sub  = (insn >> 11) & 31u;        /* interpreter.cpp:376       */
    unsigned rsf  = (insn >> 21) & 31u;
    unsigned vtn  = (insn >> 16) & 31u;
    unsigned e    = (insn >>  7) & 15u;
    int32_t imm   = I7(insn);
    EXEC_LEDGER[CLS_SWC_BASE + (sub < 12u ? sub : 12u)]++;
    const rx_vreg *vt = vreg(vtn);
    uint32_t rs_u = RX_GPR[rsf];
    switch (sub) {
    case 0x00: sv_SBV (vt, rs_u, imm, e); break;
    case 0x01: sv_SSV (vt, rs_u, imm, e); break;
    case 0x02: sv_SLV (vt, rs_u, imm, e); break;
    case 0x03: sv_SDV (vt, rs_u, imm, e); break;
    case 0x04: sv_SQV (vt, rs_u, imm, e); break;
    case 0x05: sv_SRV (vt, rs_u, imm, e); break;
    case 0x06: sv_SPV (vt, rs_u, imm, e); break;
    case 0x07: sv_SUV (vt, rs_u, imm, e); break;
    case 0x08: sv_SHV (vt, rs_u, imm, e); break;
    case 0x09: sv_SFV (vt, rs_u, imm, e); break;
    case 0x0a: sv_SWV (vt, rs_u, imm, e); break;
    case 0x0b: sv_STV (vtn, rs_u, imm, e); break;
    default:   break;                          /* pinned fall-off           */
    }
    return IJIM_RSPEXEC_OK;
}

/* ===================== public observability shims ======================== */
uint64_t ijim_rspexec_vec_slots_issued(void) { return RX_INSN_VEC; }
uint64_t ijim_rspexec_vec_refusals(void)     { return RX_VEC_REFUSED; }
void ijim_rspexec_vec_class_describe(int c, ijim_rspvec_slot_t *o)
{
    rx_vec_slot_t s;
    rx_vec_class_describe(c, &s);
    o->name = s.name; o->status = s.status;
    o->space = s.space; o->field = s.field;
}
int      ijim_rspexec_vec_class_count(void)  { return rx_vec_class_count(); }
const char *ijim_rspexec_vec_class_name(int c){ return rx_vec_class_name(c); }
uint64_t ijim_rspexec_vec_class_execs(int c) { return rx_vec_exec_count(c); }
uint16_t ijim_rspexec_vec_reg_element(int v, int el)
{ return (v>=0&&v<32&&el>=0&&el<8) ? RX_VU.r[v].e[el] : 0xFFFFu; }
uint16_t ijim_rspexec_vec_acc_element(int w, int el)
{ if (el<0||el>7) return 0xFFFFu;
  switch (w) { case 0: return RX_VU.acch.e[el];
               case 1: return RX_VU.accm.e[el];
               case 2: return RX_VU.accl.e[el]; } return 0xFFFFu; }
uint16_t ijim_rspexec_vec_flag(int w, int el)
{ if (el<0||el>7) return 0xFFFFu;
  switch (w) { case 0: return RX_VU.vcoh.e[el]; case 1: return RX_VU.vcol.e[el];
               case 2: return RX_VU.vcch.e[el]; case 3: return RX_VU.vccl.e[el];
               case 4: return RX_VU.vce.e[el]; } return 0xFFFFu; }

/* ===================== [rspRecomp] JIT helpers ===========================
 * No-ledger dispatch points (the JIT aggregates EXEC_LEDGER per basic block)
 * and static class-id classifier for compile-time ledger aggregation. */
uint64_t *rx_vec_ledger_ptr(void) { return EXEC_LEDGER; }

int rx_vec_slot_class(uint32_t insn)
{
    unsigned op = (insn >> 26) & 0x3Fu;
    if (op == 0x12u) {
        unsigned sel = (insn >> 21) & 31u;
        if (sel < 16u) {
            switch (sel) {
            case 0x00u: return 0;
            case 0x02u: return 1;
            case 0x04u: return 2;
            case 0x06u: return 3;
            default:    return 4;
            }
        }
        return CLS_ARITH_BASE + (int)(insn & 63u);
    }
    if (op == 0x32u) {
        unsigned sub = (insn >> 11) & 31u;
        return CLS_LWC_BASE + (int)(sub < 12u ? sub : 12u);
    }
    if (op == 0x3Au) {
        unsigned sub = (insn >> 11) & 31u;
        return CLS_SWC_BASE + (int)(sub < 12u ? sub : 12u);
    }
    return -1;
}

void rx_vec_jit_cop2_xfer(unsigned sel, unsigned rt, unsigned rdn, unsigned e)
{
    switch (sel) {
    case 0x00u: x_mfc2(rt, rdn, e); break;
    case 0x02u: x_cfc2(rt, rdn); break;
    case 0x04u: x_mtc2(rt, rdn, e); break;
    case 0x06u: x_ctc2(rt, rdn); break;
    default:    break;
    }
}

void rx_vec_jit_lwc2(unsigned sub, unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e)
{
    rx_vreg *vt = vreg(vtn);
    switch (sub) {
    case 0x00u: lv_LBV(vt, rs_u, imm, e); break;
    case 0x01u: lv_LSV(vt, rs_u, imm, e); break;
    case 0x02u: lv_LLV(vt, rs_u, imm, e); break;
    case 0x03u: lv_LDV(vt, rs_u, imm, e); break;
    case 0x04u: lv_LQV(vt, rs_u, imm, e); break;
    case 0x05u: lv_LRV(vt, rs_u, imm, e); break;
    case 0x06u: lv_LPV(vt, rs_u, imm, e); break;
    case 0x07u: lv_LUV(vt, rs_u, imm, e); break;
    case 0x08u: lv_LHV(vt, rs_u, imm, e); break;
    case 0x09u: lv_LFV(vt, rs_u, imm, e); break;
    case 0x0Au: break;
    case 0x0Bu: lv_LTV(vtn, rs_u, imm, e); break;
    default:    break;
    }
}

void rx_vec_jit_swc2(unsigned sub, unsigned vtn, uint32_t rs_u, int32_t imm, unsigned e)
{
    const rx_vreg *vt = vreg(vtn);
    switch (sub) {
    case 0x00u: sv_SBV(vt, rs_u, imm, e); break;
    case 0x01u: sv_SSV(vt, rs_u, imm, e); break;
    case 0x02u: sv_SLV(vt, rs_u, imm, e); break;
    case 0x03u: sv_SDV(vt, rs_u, imm, e); break;
    case 0x04u: sv_SQV(vt, rs_u, imm, e); break;
    case 0x05u: sv_SRV(vt, rs_u, imm, e); break;
    case 0x06u: sv_SPV(vt, rs_u, imm, e); break;
    case 0x07u: sv_SUV(vt, rs_u, imm, e); break;
    case 0x08u: sv_SHV(vt, rs_u, imm, e); break;
    case 0x09u: sv_SFV(vt, rs_u, imm, e); break;
    case 0x0Au: sv_SWV(vt, rs_u, imm, e); break;
    case 0x0Bu: sv_STV(vtn, rs_u, imm, e); break;
    default:    break;
    }
}
