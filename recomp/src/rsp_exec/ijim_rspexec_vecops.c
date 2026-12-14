/* ijim_rspexec VECOPS: RSP vector ARITHMETIC bodies — func slots 0x00..0x3f
 * of interpreterVU()'s second switch (interpreter.cpp:282-347), transcribed
 * op-by-op from interpreter-vpu.cpp SISD branch (line refs per body). Lane
 * rspVecExecW1. Pinned template<bool U/u8 e> parameters arrive as runtime
 * arguments (provenance row vec.sisd.transcription); pinned wrapper bindings
 * VMULU->VMULF<U=1>, VMACU->VMACF<U=1>, VRCPL->VRCP<L=1>, VRNDP->VRND<D=1>
 * are cited rsp.hpp declarations (vendored copy lines ~530-565).
 *
 * Field map for every slot here (interpreter.cpp:42-44,280-281):
 *   VD = insn(10..6), VS = insn(15..11), VT = insn(20..16),
 *   E  = insn(24..21), DE = insn(13..11), func = insn(5..0).
 * Register aliasing behaves exactly like the pinned C++ references: bodies
 * read S/T and write D lane-by-lane in identical order (D==S or D==T keeps
 * the same in-place interleave).
 */
#include "rsp_exec/ijim_rspexec_internal.h"
#include "rsp_exec/ijim_rspexec_vec_i.h"

#if defined(__SSE2__)
#include <emmintrin.h>

static inline __m128i vx_ld(const rx_vreg *r)
{ return _mm_loadu_si128((const __m128i *)r->e); }
static inline void vx_st(rx_vreg *r, __m128i v)
{ _mm_storeu_si128((__m128i *)r->e, v); }

static inline __m128i vx_shuf_sse2(const rx_vreg *t, unsigned e)
{
    if (e >= 8u) return _mm_set1_epi16((short)t->e[e & 7u]);
    __m128i v = vx_ld(t);
    switch (e) {
    case 0: case 1: return v;
    case 2: return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(2,2,0,0)), _MM_SHUFFLE(2,2,0,0));
    case 3: return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(3,3,1,1)), _MM_SHUFFLE(3,3,1,1));
    case 4: return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(0,0,0,0)), _MM_SHUFFLE(0,0,0,0));
    case 5: return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(1,1,1,1)), _MM_SHUFFLE(1,1,1,1));
    case 6: return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(2,2,2,2)), _MM_SHUFFLE(2,2,2,2));
    default:return _mm_shufflehi_epi16(_mm_shufflelo_epi16(v, _MM_SHUFFLE(3,3,3,3)), _MM_SHUFFLE(3,3,3,3));
    }
}

static inline void vacc_add48_sse2(__m128i ah, __m128i am, __m128i al,
                                   __m128i dh, __m128i dm, __m128i dl,
                                   __m128i *oh, __m128i *om, __m128i *ol)
{
    const __m128i ones = _mm_set1_epi16(-1);
    __m128i nl = _mm_add_epi16(al, dl);
    __m128i c1 = _mm_xor_si128(_mm_cmpeq_epi16(nl, _mm_adds_epu16(al, dl)), ones);
    __m128i m1 = _mm_add_epi16(am, dm);
    __m128i c2a = _mm_xor_si128(_mm_cmpeq_epi16(m1, _mm_adds_epu16(am, dm)), ones);
    __m128i nm = _mm_sub_epi16(m1, c1);
    __m128i c2b = _mm_and_si128(c1, _mm_cmpeq_epi16(m1, ones));
    __m128i c2 = _mm_or_si128(c2a, c2b);
    __m128i nh = _mm_sub_epi16(_mm_add_epi16(ah, dh), c2);
    *oh = nh; *om = nm; *ol = nl;
}

static inline __m128i vacc_sat_sse2(__m128i ah, __m128i am, __m128i al, int slice)
{
    const __m128i zero = _mm_setzero_si128();
    const __m128i ones = _mm_set1_epi16(-1);
    __m128i hi_neg    = _mm_srai_epi16(ah, 15);
    __m128i lo_neg    = _mm_srai_epi16(am, 15);
    __m128i hi_not_m1 = _mm_xor_si128(_mm_cmpeq_epi16(ah, ones), ones);
    __m128i hi_not_0  = _mm_xor_si128(_mm_cmpeq_epi16(ah, zero), ones);
    __m128i neg_ovf   = _mm_and_si128(hi_neg, _mm_or_si128(hi_not_m1, _mm_xor_si128(lo_neg, ones)));
    __m128i pos_ovf   = _mm_andnot_si128(hi_neg, _mm_or_si128(hi_not_0, lo_neg));
    if (slice) {
        const __m128i neg_v = _mm_set1_epi16((short)0x8000);
        const __m128i pos_v = _mm_set1_epi16(0x7FFF);
        __m128i r = _mm_or_si128(_mm_and_si128(pos_ovf, pos_v), _mm_andnot_si128(pos_ovf, am));
        return _mm_or_si128(_mm_and_si128(neg_ovf, neg_v), _mm_andnot_si128(neg_ovf, r));
    } else {
        __m128i r = _mm_or_si128(al, pos_ovf);
        return _mm_andnot_si128(neg_ovf, r);
    }
}

static inline __m128i vacc_sat_u_sse2(__m128i ah, __m128i am)
{
    const __m128i zero = _mm_setzero_si128();
    const __m128i ones = _mm_set1_epi16(-1);
    __m128i hi_neg  = _mm_srai_epi16(ah, 15);
    __m128i pos_ovf = _mm_or_si128(_mm_xor_si128(_mm_cmpeq_epi16(ah, zero), ones),
                                   _mm_srai_epi16(am, 15));
    return _mm_andnot_si128(hi_neg, _mm_or_si128(am, pos_ovf));
}
#endif

#define VO_BODY_PROLOGUE(VD, VS, VT) \
    rx_vreg *const vd = &RX_VU.r[(VD) & 31u]; \
    const rx_vreg *const vs = &RX_VU.r[(VS) & 31u]; \
    const rx_vreg *const vt = &RX_VU.r[(VT) & 31u]; \
    rx_vreg vte; vx_shuffle(vt, e, &vte)

/* ---- multiply family ---------------------------------------------------- */
/* VMULF/VMULU  interpreter-vpu.cpp:1169-1181 (SISD + SSE2 exact) */
static void vo_VMULF(unsigned vdn, unsigned vsn, unsigned vtn,
                     unsigned e, int U)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i lo = _mm_mullo_epi16(s, t);
    __m128i hi = _mm_mulhi_epi16(s, t);
    __m128i ah_p = _mm_srai_epi16(hi, 15);
    __m128i am_p = _mm_or_si128(_mm_slli_epi16(hi, 1), _mm_srli_epi16(lo, 15));
    __m128i al_p = _mm_slli_epi16(lo, 1);
    const __m128i sign_bit = _mm_set1_epi16((short)0x8000);
    const __m128i ones     = _mm_set1_epi16(-1);
    __m128i al = _mm_xor_si128(al_p, sign_bit);
    __m128i c1 = _mm_srai_epi16(al_p, 15);
    __m128i am = _mm_sub_epi16(am_p, c1);
    __m128i c2 = _mm_and_si128(c1, _mm_cmpeq_epi16(am_p, ones));
    __m128i ah = _mm_sub_epi16(ah_p, c2);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], U ? vacc_sat_u_sse2(ah, am) : vacc_sat_sse2(ah, am, al, 1));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, (uint64_t)(((int64_t)vx_s16(vs, n) * (int64_t)vx_s16(&vte, n)
                                * 2) + 0x8000));            /* :1174 */
        if (!U) {
            vd->e[n] = vacc_sat(n, 1, 0x8000u, 0x7FFFu);    /* :1176 */
        } else {
            vd->e[n] = ((int16_t)RX_VU.acch.e[n] < 0) ? 0x0000u
                : (((int16_t)RX_VU.acch.e[n] ^ (int16_t)RX_VU.accm.e[n]) < 0)
                      ? 0xFFFFu : RX_VU.accm.e[n];          /* :1179 */
        }
    }
#endif
}
/* VMULQ  interpreter-vpu.cpp:1213-1224 */
static void vo_VMULQ(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int32_t product = (int32_t)vx_s16(vs, n) * (int32_t)vx_s16(&vte, n); /*:1217*/
        if (product < 0) product += 31;                     /* :1218 round */
        RX_VU.acch.e[n] = (uint16_t)(uint32_t)((int32_t)product >> 16); /*:1219*/
        RX_VU.accm.e[n] = (uint16_t)(uint32_t)((int32_t)product >> 0);  /*:1220*/
        RX_VU.accl.e[n] = 0;                                /* :1221 */
        vd->e[n] = (uint16_t)(uint16_t)v_sclamp16((int64_t)product >> 1)
                                            & (uint16_t)~(int16_t)15;   /*:1222*/
    }
}
/* VMUDL  interpreter-vpu.cpp:1101-1108. */
static void vo_VMUDL(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__) && !defined(RX_VEC_PLANT_STRIDE_HILO)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i al = _mm_mulhi_epu16(s, t);
    __m128i z = _mm_setzero_si128();
    vx_st(&RX_VU.acch, z); vx_st(&RX_VU.accm, z); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], al);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
#ifdef RX_VEC_PLANT_STRIDE_HILO
    for (unsigned n = 0; n < 8; n++)
        vacc_set(n, (uint64_t)(((unsigned)vs->e[n] * (unsigned)vte.e[n]) & 0xFFFFu));
#else
    for (unsigned n = 0; n < 8; n++)
        vacc_set(n, (uint64_t)(uint16_t)(((unsigned)vs->e[n]
                                          * (unsigned)vte.e[n]) >> 16));
#endif
    vx_copy(&RX_VU.accl, vd);                               /* :1108 */
#endif
}
/* VMUDM  interpreter-vpu.cpp:1121-1129 (signed VS x unsigned VT) */
static void vo_VMUDM(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i al = _mm_mullo_epi16(s, t);
    __m128i am = _mm_add_epi16(_mm_mulhi_epi16(s, t), _mm_and_si128(s, _mm_srai_epi16(t, 15)));
    __m128i ah = _mm_srai_epi16(am, 15);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], am);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++)
        vacc_set(n, (uint64_t)(int64_t)(int32_t)((int32_t)vx_s16(vs, n)
                                                 * (int32_t)vte.e[n]));   /* :1124 */
    vx_copy(&RX_VU.accm, vd);                               /* :1128 */
#endif
}
/* VMUDN  interpreter-vpu.cpp:1145-1153 (unsigned VS x signed VT) */
static void vo_VMUDN(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i al = _mm_mullo_epi16(s, t);
    __m128i am = _mm_add_epi16(_mm_mulhi_epi16(s, t), _mm_and_si128(t, _mm_srai_epi16(s, 15)));
    __m128i ah = _mm_srai_epi16(am, 15);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], al);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++)
        vacc_set(n, (uint64_t)(int64_t)(int32_t)((int32_t)vs->e[n]
                                                 * (int32_t)vx_s16(&vte, n)));
    vx_copy(&RX_VU.accl, vd);                               /* :1152 */
#endif
}
/* VMUDH  interpreter-vpu.cpp:1078-1086 (signed product << 16) */
static void vo_VMUDH(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i am = _mm_mullo_epi16(s, t);
    __m128i ah = _mm_mulhi_epi16(s, t);
    __m128i al = _mm_setzero_si128();
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], vacc_sat_sse2(ah, am, al, 1));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, (uint64_t)(((int64_t)vx_s16(vs, n) * (int64_t)vx_s16(&vte, n))
                               << 16));                     /* :1083 */
        vd->e[n] = vacc_sat(n, 1, 0x8000u, 0x7FFFu);        /* :1084 */
    }
#endif
}

/* ---- multiply-add family -------------------------------------------------*/
/* VMACF/VMACU  interpreter-vpu.cpp:839-852 (product*2 added, no rounding) */
static void vo_VMCF(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e, int U)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i lo = _mm_mullo_epi16(s, t);
    __m128i hi = _mm_mulhi_epi16(s, t);
    __m128i dh = _mm_srai_epi16(hi, 15);
    __m128i dm = _mm_or_si128(_mm_slli_epi16(hi, 1), _mm_srli_epi16(lo, 15));
    __m128i dl = _mm_slli_epi16(lo, 1);
    __m128i ah, am, al;
    vacc_add48_sse2(vx_ld(&RX_VU.acch), vx_ld(&RX_VU.accm), vx_ld(&RX_VU.accl),
                    dh, dm, dl, &ah, &am, &al);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], U ? vacc_sat_u_sse2(ah, am) : vacc_sat_sse2(ah, am, al, 1));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, vacc_get(n) + (uint64_t)((int64_t)vx_s16(vs, n)
                                             * (int64_t)vx_s16(&vte, n) * 2));
        if (!U) {
            vd->e[n] = vacc_sat(n, 1, 0x8000u, 0x7FFFu);    /* :846 */
        } else {
            vd->e[n] = ((int16_t)RX_VU.acch.e[n] < 0) ? 0x0000u
                : ((RX_VU.acch.e[n] != 0 || (int16_t)RX_VU.accm.e[n] < 0)
                       ? 0xFFFFu : RX_VU.accm.e[n]);        /* :849 */
        }
    }
#endif
}
/* VMADL  interpreter-vpu.cpp:936-944 (add mulhi-unsigned to accumulator) */
static void vo_VMADL(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i dl = _mm_mulhi_epu16(s, t);
    __m128i z = _mm_setzero_si128();
    __m128i ah, am, al;
    vacc_add48_sse2(vx_ld(&RX_VU.acch), vx_ld(&RX_VU.accm), vx_ld(&RX_VU.accl),
                    z, z, dl, &ah, &am, &al);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], vacc_sat_sse2(ah, am, al, 0));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, vacc_get(n)
                 + (uint64_t)(uint32_t)(((unsigned)vs->e[n] * (unsigned)vte.e[n])
                                        >> 16));            /* :941 */
        vd->e[n] = vacc_sat(n, 0, 0x0000u, 0xFFFFu);        /* :942 */
    }
#endif
}
/* VMADM  interpreter-vpu.cpp:971-979 (signed VS x unsigned VT addend) */
static void vo_VMADM(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i dl = _mm_mullo_epi16(s, t);
    __m128i dm = _mm_add_epi16(_mm_mulhi_epi16(s, t), _mm_and_si128(s, _mm_srai_epi16(t, 15)));
    __m128i dh = _mm_srai_epi16(dm, 15);
    __m128i ah, am, al;
    vacc_add48_sse2(vx_ld(&RX_VU.acch), vx_ld(&RX_VU.accm), vx_ld(&RX_VU.accl),
                    dh, dm, dl, &ah, &am, &al);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], vacc_sat_sse2(ah, am, al, 1));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, vacc_get(n) + (uint64_t)(int64_t)((int32_t)vx_s16(vs, n)
                                                      * (int32_t)vte.e[n]));
        vd->e[n] = vacc_sat(n, 1, 0x8000u, 0x7FFFu);        /* :977 */
    }
#endif
}
/* VMADN  interpreter-vpu.cpp:1008-1016 (unsigned VS x signed VT addend) */
static void vo_VMADN(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__) && !defined(RX_VEC_PLANT_ZEROFILL)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i dl = _mm_mullo_epi16(s, t);
    __m128i dm = _mm_add_epi16(_mm_mulhi_epi16(s, t), _mm_and_si128(t, _mm_srai_epi16(s, 15)));
    __m128i dh = _mm_srai_epi16(dm, 15);
    __m128i ah, am, al;
    vacc_add48_sse2(vx_ld(&RX_VU.acch), vx_ld(&RX_VU.accm), vx_ld(&RX_VU.accl),
                    dh, dm, dl, &ah, &am, &al);
    vx_st(&RX_VU.acch, ah); vx_st(&RX_VU.accm, am); vx_st(&RX_VU.accl, al);
    vx_st(&RX_VU.r[vdn & 31u], vacc_sat_sse2(ah, am, al, 0));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        vacc_set(n, vacc_get(n) + (uint64_t)(int64_t)((int32_t)vs->e[n]
                                                      * (int32_t)vx_s16(&vte, n)));
#ifdef RX_VEC_PLANT_ZEROFILL
        vd->e[n] = 0x0000u;      /* PLANTED WRONG SEMANTICS (battery P1):
                                  * capture-exactness MUST notice. */
#else
        vd->e[n] = vacc_sat(n, 0, 0x0000u, 0xFFFFu);        /* :1014 */
#endif
    }
#endif
}
/* VMADH  interpreter-vpu.cpp:906-916. */
static void vo_VMADH(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i dm = _mm_mullo_epi16(s, t);
    __m128i dh = _mm_mulhi_epi16(s, t);
    __m128i am = vx_ld(&RX_VU.accm);
    __m128i ah = vx_ld(&RX_VU.acch);
    const __m128i ones = _mm_set1_epi16(-1);
    __m128i nm = _mm_add_epi16(am, dm);
    __m128i c  = _mm_xor_si128(_mm_cmpeq_epi16(nm, _mm_adds_epu16(am, dm)), ones);
    __m128i nh = _mm_sub_epi16(_mm_add_epi16(ah, dh), c);
    vx_st(&RX_VU.acch, nh); vx_st(&RX_VU.accm, nm);
    vx_st(&RX_VU.r[vdn & 31u], vacc_sat_sse2(nh, nm, nm, 1));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int32_t result = (int32_t)(vacc_get(n) >> 16)
                       + (int32_t)vx_s16(vs, n) * (int32_t)vx_s16(&vte, n); /*:911*/
        RX_VU.acch.e[n] = (uint16_t)(uint32_t)(result >> 16); /* :912 */
        RX_VU.accm.e[n] = (uint16_t)(uint32_t)(result >> 0);  /* :913 */
        vd->e[n] = vacc_sat(n, 1, 0x8000u, 0x7FFFu);          /* :914 */
    }
#endif
}
/* VMACQ  interpreter-vpu.cpp:895-904 (accumulator round-to-32 correction).
 * No E shuffle in the pinned body — operates on accumulator slices only. */
static void vo_VMACQ(unsigned vdn)
{
    rx_vreg *const vd = &RX_VU.r[vdn & 31u];
    for (unsigned n = 0; n < 8; n++) {
        int32_t product = (int32_t)((uint32_t)RX_VU.acch.e[n] << 16
                                    | (uint32_t)RX_VU.accm.e[n]);  /* :897 */
        if (product < 0 && !(product & (1 << 5))) product += 32;   /* :898 */
        else if (product >= 32 && !(product & (1 << 5))) product -= 32; /*:899*/
        RX_VU.acch.e[n] = (uint16_t)(uint32_t)(product >> 16);     /* :900 */
        RX_VU.accm.e[n] = (uint16_t)(uint32_t)(product >> 0);      /* :901 */
        vd->e[n] = (uint16_t)((uint16_t)v_sclamp16((int64_t)product >> 1)
                              & (uint16_t)~(int16_t)15);           /* :902 */
    }
}

/* ---- add/sub family -------------------------------------------------------*/
/* VADD  interpreter-vpu.cpp:523-534 (+VCOL carry-in; flags cleared) */
static void vo_VADD(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i c = vx_ld(&RX_VU.vcol);
    __m128i z = _mm_setzero_si128();
    vx_st(&RX_VU.accl, _mm_sub_epi16(_mm_add_epi16(s, t), c));
    __m128i mn = _mm_subs_epi16(_mm_min_epi16(s, t), c);
    __m128i mx = _mm_max_epi16(s, t);
    vx_st(&RX_VU.r[vdn & 31u], _mm_adds_epi16(mn, mx));
    vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int32_t result = (int32_t)vx_s16(vs, n) + (int32_t)vx_s16(&vte, n)
                       + (vx_getf(&RX_VU.vcol, n) ? 1 : 0);   /* :528 */
        RX_VU.accl.e[n] = (uint16_t)(int16_t)result;           /* :529 */
        vd->e[n] = (uint16_t)v_sclamp16(result);               /* :530 */
    }
    vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh);               /* :532-533 */
#endif
}
/* VSUB  interpreter-vpu.cpp:1427-1438 (-VCOL borrow-in; flags cleared) */
static void vo_VSUB(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i c = vx_ld(&RX_VU.vcol);
    __m128i z = _mm_setzero_si128();
    vx_st(&RX_VU.accl, _mm_add_epi16(_mm_sub_epi16(s, t), c));
    /* Exact 32-bit sign-extended sub + packs_epi32: zero corner cases. */
    __m128i slo = _mm_srai_epi32(_mm_unpacklo_epi16(z, s), 16);
    __m128i shi = _mm_srai_epi32(_mm_unpackhi_epi16(z, s), 16);
    __m128i tlo = _mm_srai_epi32(_mm_unpacklo_epi16(z, t), 16);
    __m128i thi = _mm_srai_epi32(_mm_unpackhi_epi16(z, t), 16);
    __m128i clo = _mm_srai_epi32(_mm_unpacklo_epi16(z, c), 16);
    __m128i chi = _mm_srai_epi32(_mm_unpackhi_epi16(z, c), 16);
    __m128i rlo = _mm_add_epi32(_mm_sub_epi32(slo, tlo), clo);
    __m128i rhi = _mm_add_epi32(_mm_sub_epi32(shi, thi), chi);
    vx_st(&RX_VU.r[vdn & 31u], _mm_packs_epi32(rlo, rhi));
    vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int32_t result = (int32_t)vx_s16(vs, n) - (int32_t)vx_s16(&vte, n)
                       - (vx_getf(&RX_VU.vcol, n) ? 1 : 0);    /* :1432 */
        RX_VU.accl.e[n] = (uint16_t)(int16_t)result;            /* :1433 */
        vd->e[n] = (uint16_t)v_sclamp16(result);                /* :1434 */
    }
    vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh);                /* :1436-37 */
#endif
}
/* VADDC  interpreter-vpu.cpp:551-562 (sets VCOL carry; clears VCOH) */
static void vo_VADDC(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i ones = _mm_set1_epi16(-1);
    __m128i sum = _mm_add_epi16(s, t);
    __m128i vcol = _mm_xor_si128(_mm_cmpeq_epi16(sum, _mm_adds_epu16(s, t)), ones);
    vx_st(&RX_VU.accl, sum);
    vx_st(&RX_VU.vcol, vcol);
    vx_st(&RX_VU.vcoh, _mm_setzero_si128());
    vx_st(&RX_VU.r[vdn & 31u], sum);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        uint32_t result = (uint32_t)vs->e[n] + (uint32_t)vte.e[n]; /* :556 */
        RX_VU.accl.e[n] = (uint16_t)result;                      /* :557 */
        vx_setf(&RX_VU.vcol, n, (result >> 16) != 0);            /* :558 */
    }
    vx_zero(&RX_VU.vcoh);                                        /* :560 */
    vx_copy(&RX_VU.accl, vd);                                    /* :561 */
#endif
}
/* VSUBC  interpreter-vpu.cpp:1455-1466 (borrow -> VCOL, nonzero -> VCOH) */
static void vo_VSUBC(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i zero = _mm_setzero_si128();
    __m128i ones = _mm_set1_epi16(-1);
    __m128i diff = _mm_sub_epi16(s, t);
    __m128i vcol = _mm_xor_si128(_mm_cmpeq_epi16(_mm_subs_epu16(t, s), zero), ones);
    __m128i vcoh = _mm_xor_si128(_mm_cmpeq_epi16(s, t), ones);
    vx_st(&RX_VU.accl, diff);
    vx_st(&RX_VU.vcol, vcol);
    vx_st(&RX_VU.vcoh, vcoh);
    vx_st(&RX_VU.r[vdn & 31u], diff);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        uint32_t result = (uint32_t)vs->e[n] - (uint32_t)vte.e[n]; /*:1460*/
        RX_VU.accl.e[n] = (uint16_t)result;                        /*:1461*/
        vx_setf(&RX_VU.vcol, n, (result >> 16) != 0);              /*:1462*/
        vx_setf(&RX_VU.vcoh, n, result != 0);                      /*:1463*/
    }
    vx_copy(&RX_VU.accl, vd);                                      /*:1465*/
#endif
}

/* ---- logical family -------------------------------------------------------*/
#if defined(__SSE2__)
#define VO_LOGIC_SSE(NAME, OP, INV) \
static void NAME(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e) { \
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]); \
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e); \
    __m128i r = OP(s, t); \
    if (INV) r = _mm_xor_si128(r, _mm_set1_epi16(-1)); \
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r); \
}
VO_LOGIC_SSE(vo_VAND,  _mm_and_si128, 0)
VO_LOGIC_SSE(vo_VOR,   _mm_or_si128,  0)
VO_LOGIC_SSE(vo_VXOR,  _mm_xor_si128, 0)
VO_LOGIC_SSE(vo_VNAND, _mm_and_si128, 1)
VO_LOGIC_SSE(vo_VNOR,  _mm_or_si128,  1)
VO_LOGIC_SSE(vo_VNXOR, _mm_xor_si128, 1)
#undef VO_LOGIC_SSE
#else
#define VO_LOGIC(NAME, EXPR) \
static void NAME(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e) { \
    VO_BODY_PROLOGUE(vdn, vsn, vtn); \
    for (unsigned n = 0; n < 8; n++) RX_VU.accl.e[n] = (EXPR); \
    vx_copy(&RX_VU.accl, vd); \
}
VO_LOGIC(vo_VAND,  vs->e[n] &  vte.e[n])   /* :577-584  */
VO_LOGIC(vo_VOR,   vs->e[n] |  vte.e[n])   /* :1315-1321*/
VO_LOGIC(vo_VXOR,  vs->e[n] ^  vte.e[n])   /* :1482-1488*/
VO_LOGIC(vo_VNAND, ~(vs->e[n] & vte.e[n])) /* :1226-1233*/
VO_LOGIC(vo_VNOR,  ~(vs->e[n] | vte.e[n])) /* :1277-1283*/
VO_LOGIC(vo_VNXOR, ~(vs->e[n] ^ vte.e[n])) /* :1296-1302*/
#undef VO_LOGIC
#endif

/* ---- compare / flag family ------------------------------------------------*/
/* VCH  interpreter-vpu.cpp:595-619. PLANTED-SILENT-STUB battery target P5. */
static void vo_VCH(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#ifdef RX_VEC_PLANT_SILENTNOP
    (void)vdn; (void)vsn; (void)vtn; (void)e;
    return;                     /* PLANTED unimplemented-but-NOP'd op: the
                                 * effect-probe battery MUST catch this and
                                 * MUST NOT let it pass as green. */
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        if ((vx_s16(vs, n) ^ vx_s16(&vte, n)) < 0) {          /* :600 */
            int16_t result = (int16_t)(vx_s16(vs, n) + vx_s16(&vte, n));
            RX_VU.accl.e[n] = (uint16_t)(result <= 0 ? -vx_s16(&vte, n)
                                                     :  vx_s16(vs, n)); /*:602*/
            vx_setf(&RX_VU.vccl, n, result <= 0);             /* :603 */
            vx_setf(&RX_VU.vcch, n, vx_s16(&vte, n) < 0);     /* :604 */
            vx_setf(&RX_VU.vcol, n, 1);                       /* :605 */
            vx_setf(&RX_VU.vcoh, n, result != 0 &&
                      vs->e[n] != (uint16_t)(vte.e[n] ^ 0xFFFFu)); /*:606*/
            vx_setf(&RX_VU.vce, n, result == -1);             /* :607 */
        } else {
            int16_t result = (int16_t)(vx_s16(vs, n) - vx_s16(&vte, n));
            RX_VU.accl.e[n] = (uint16_t)(result >= 0 ?  vx_s16(&vte, n)
                                                     :  vx_s16(vs, n)); /*:610*/
            vx_setf(&RX_VU.vccl, n, vx_s16(&vte, n) < 0);     /* :611 */
            vx_setf(&RX_VU.vcch, n, result >= 0);             /* :612 */
            vx_setf(&RX_VU.vcol, n, 0);                       /* :613 */
            vx_setf(&RX_VU.vcoh, n, result != 0 &&
                      vs->e[n] != (uint16_t)(vte.e[n] ^ 0xFFFFu)); /*:614*/
            vx_setf(&RX_VU.vce, n, 0);                        /* :615 */
        }
    }
    vx_copy(&RX_VU.accl, vd);                                 /* :618 */
#endif
}
/* VCL  interpreter-vpu.cpp:647-676 */
static void vo_VCL(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        if (vx_getf(&RX_VU.vcol, n)) {                        /* :652 */
            if (vx_getf(&RX_VU.vcoh, n)) {                    /* :653 */
                RX_VU.accl.e[n] = vx_getf(&RX_VU.vccl, n)
                    ? (uint16_t)(-(int32_t)vte.e[n]) : vs->e[n]; /* :654 */
            } else {
                uint16_t sum = (uint16_t)(vs->e[n] + vte.e[n]);   /* :656 */
                int carry = ((unsigned)vs->e[n] + (unsigned)vte.e[n])
                            != (unsigned)sum;                     /* :657 */
                if (vx_getf(&RX_VU.vce, n)) {                     /* :658 */
                    RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n,
                        (!sum || !carry))
                        ? (uint16_t)(-(int32_t)vte.e[n]) : vs->e[n]; /*:659*/
                } else {
                    RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n,
                        (!sum && !carry))
                        ? (uint16_t)(-(int32_t)vte.e[n]) : vs->e[n]; /*:661*/
                }
            }
        } else {
            if (vx_getf(&RX_VU.vcoh, n)) {                      /* :665 */
                RX_VU.accl.e[n] = vx_getf(&RX_VU.vcch, n)
                    ? vte.e[n] : vs->e[n];                      /* :666 */
            } else {
                RX_VU.accl.e[n] = vx_setf(&RX_VU.vcch, n,
                    (int32_t)vs->e[n] - (int32_t)vte.e[n] >= 0)
                    ? vte.e[n] : vs->e[n];                      /* :668 */
            }
        }
    }
    vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); vx_zero(&RX_VU.vce); /*:672*/
    vx_copy(&RX_VU.accl, vd);                                   /* :675 */
}
/* VCR  interpreter-vpu.cpp:711-728 */
static void vo_VCR(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        if ((vx_s16(vs, n) ^ vx_s16(&vte, n)) < 0) {           /* :716 */
            vx_setf(&RX_VU.vcch, n, vx_s16(&vte, n) < 0);      /* :717 */
            RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n,
                vx_s16(vs, n) + vx_s16(&vte, n) + 1 <= 0)
                ? (uint16_t)~vte.e[n] : vs->e[n];              /* :718 */
        } else {
            vx_setf(&RX_VU.vccl, n, vx_s16(&vte, n) < 0);      /* :720 */
            RX_VU.accl.e[n] = vx_setf(&RX_VU.vcch, n,
                vx_s16(vs, n) - vx_s16(&vte, n) >= 0)
                ? vte.e[n] : vs->e[n];                         /* :721 */
        }
    }
    vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); vx_zero(&RX_VU.vce); /*:724*/
    vx_copy(&RX_VU.accl, vd);                                  /* :727 */
}
/* VEQ  interpreter-vpu.cpp:752-763 */
static void vo_VEQ(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i z = _mm_setzero_si128();
    __m128i vccl = _mm_andnot_si128(vx_ld(&RX_VU.vcoh), _mm_cmpeq_epi16(s, t));
    __m128i r = _mm_or_si128(_mm_and_si128(vccl, s), _mm_andnot_si128(vccl, t));
    vx_st(&RX_VU.vccl, vccl);
    vx_st(&RX_VU.vcch, z); vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++)
        RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n,
            !vx_getf(&RX_VU.vcoh, n) && vs->e[n] == vte.e[n])
            ? vs->e[n] : vte.e[n];                             /* :757 */
    vx_zero(&RX_VU.vcch); vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); /*:759*/
    vx_copy(&RX_VU.accl, vd);                                  /* :762 */
#endif
}
/* VNE  interpreter-vpu.cpp:1245-1256 */
static void vo_VNE(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i z = _mm_setzero_si128();
    __m128i ones = _mm_set1_epi16(-1);
    __m128i neq = _mm_xor_si128(_mm_cmpeq_epi16(s, t), ones);
    __m128i vccl = _mm_or_si128(neq, vx_ld(&RX_VU.vcoh));
    __m128i r = _mm_or_si128(_mm_and_si128(vccl, s), _mm_andnot_si128(vccl, t));
    vx_st(&RX_VU.vccl, vccl);
    vx_st(&RX_VU.vcch, z); vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++)
        RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n,
            vs->e[n] != vte.e[n] || vx_getf(&RX_VU.vcoh, n))
            ? vs->e[n] : vte.e[n];                             /* :1250 */
    vx_zero(&RX_VU.vcch); vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); /*:1252*/
    vx_copy(&RX_VU.accl, vd);                                  /* :1255 */
#endif
}
/* VGE  interpreter-vpu.cpp:779-790 */
static void vo_VGE(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i z = _mm_setzero_si128();
    __m128i ones = _mm_set1_epi16(-1);
    __m128i gt = _mm_cmpgt_epi16(s, t);
    __m128i eq = _mm_cmpeq_epi16(s, t);
    __m128i not_both = _mm_xor_si128(_mm_and_si128(vx_ld(&RX_VU.vcol), vx_ld(&RX_VU.vcoh)), ones);
    __m128i vccl = _mm_or_si128(gt, _mm_and_si128(eq, not_both));
    __m128i r = _mm_or_si128(_mm_and_si128(vccl, s), _mm_andnot_si128(vccl, t));
    vx_st(&RX_VU.vccl, vccl);
    vx_st(&RX_VU.vcch, z); vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int cond = vx_s16(vs, n) > vx_s16(&vte, n)
                || (vx_s16(vs, n) == vx_s16(&vte, n)
                    && (!vx_getf(&RX_VU.vcol, n)
                        || !vx_getf(&RX_VU.vcoh, n)));         /* :784 */
        RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n, cond)
                        ? vs->e[n] : vte.e[n];                 /* :784 */
    }
    vx_zero(&RX_VU.vcch); vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); /*:786*/
    vx_copy(&RX_VU.accl, vd);                                  /* :789 */
#endif
}
/* VLT  interpreter-vpu.cpp:809-820 */
static void vo_VLT(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i z = _mm_setzero_si128();
    __m128i lt = _mm_cmpgt_epi16(t, s);
    __m128i eq = _mm_cmpeq_epi16(s, t);
    __m128i both = _mm_and_si128(vx_ld(&RX_VU.vcol), vx_ld(&RX_VU.vcoh));
    __m128i vccl = _mm_or_si128(lt, _mm_and_si128(eq, both));
    __m128i r = _mm_or_si128(_mm_and_si128(vccl, s), _mm_andnot_si128(vccl, t));
    vx_st(&RX_VU.vccl, vccl);
    vx_st(&RX_VU.vcch, z); vx_st(&RX_VU.vcol, z); vx_st(&RX_VU.vcoh, z);
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        int cond = vx_s16(vs, n) < vx_s16(&vte, n)
                || (vx_s16(vs, n) == vx_s16(&vte, n)
                    && vx_getf(&RX_VU.vcol, n)
                    && vx_getf(&RX_VU.vcoh, n));               /* :814 */
        RX_VU.accl.e[n] = vx_setf(&RX_VU.vccl, n, cond)
                        ? vs->e[n] : vte.e[n];                 /* :814 */
    }
    vx_zero(&RX_VU.vcch); vx_zero(&RX_VU.vcol); vx_zero(&RX_VU.vcoh); /*:816*/
    vx_copy(&RX_VU.accl, vd);                                  /* :819 */
#endif
}
/* VMRG  interpreter-vpu.cpp:1057-1066. Battery P3 target (mask inversion). */
static void vo_VMRG(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__) && !defined(RX_VEC_PLANT_MASKINV)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i m = vx_ld(&RX_VU.vccl);
    __m128i z = _mm_setzero_si128();
    __m128i r = _mm_or_si128(_mm_and_si128(m, s), _mm_andnot_si128(m, t));
    vx_st(&RX_VU.vcoh, z); vx_st(&RX_VU.vcol, z);
    vx_st(&RX_VU.accl, r); vx_st(&RX_VU.r[vdn & 31u], r);
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
#ifdef RX_VEC_PLANT_MASKINV
        int sel = !vx_getf(&RX_VU.vccl, n); /* PLANTED WRONG SEMANTICS (P3) */
#else
        int sel = vx_getf(&RX_VU.vccl, n);                     /* :1061 */
#endif
        RX_VU.accl.e[n] = sel ? vs->e[n] : vte.e[n];           /* :1061 */
    }
    vx_zero(&RX_VU.vcoh); vx_zero(&RX_VU.vcol);                /* :1063-64 */
    vx_copy(&RX_VU.accl, vd);                                  /* :1065 */
#endif
}

/* ---- misc family -----------------------------------------------------------*/
/* VABS  interpreter-vpu.cpp:488-508 */
static void vo_VABS(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
#if defined(__SSE2__)
    __m128i s = vx_ld(&RX_VU.r[vsn & 31u]);
    __m128i t = vx_shuf_sse2(&RX_VU.r[vtn & 31u], e);
    __m128i z = _mm_setzero_si128();
    __m128i s_neg  = _mm_srai_epi16(s, 15);
    __m128i s_zero = _mm_cmpeq_epi16(s, z);
    __m128i tm     = _mm_andnot_si128(s_zero, t);
    __m128i x      = _mm_xor_si128(tm, s_neg);
    vx_st(&RX_VU.accl, _mm_sub_epi16(x, s_neg));
    vx_st(&RX_VU.r[vdn & 31u], _mm_subs_epi16(x, s_neg));
#else
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {
        if (vx_s16(vs, n) < 0) {                               /* :492 */
            if (vx_s16(&vte, n) == -32768) {                   /* :493 */
                RX_VU.accl.e[n] = (uint16_t)(int16_t)-32768;   /* :494 */
                vd->e[n] = (uint16_t)(int16_t)32767;           /* :495 */
            } else {
                RX_VU.accl.e[n] = (uint16_t)(int16_t)(-vx_s16(&vte, n)); /*:497*/
                vd->e[n]      = (uint16_t)(int16_t)(-vx_s16(&vte, n));   /*:498*/
            }
        } else if (vx_s16(vs, n) > 0) {                        /* :500 */
            RX_VU.accl.e[n] = (uint16_t)(int16_t)vx_s16(&vte, n);
            vd->e[n] = (uint16_t)(int16_t)vx_s16(&vte, n);     /* :501-502 */
        } else {
            RX_VU.accl.e[n] = 0; vd->e[n] = 0;                 /* :504-505 */
        }
    }
#endif
}
/* VRNDP/VRNDN  interpreter-vpu.cpp:1365-1383. The `vs` operand is the VS
 * REGISTER NUMBER (`vu(0x02, VRNDP, VD, VSn, VT)` — pinned passes VSn):
 * body tests `vs & 1`. The acc reassembly's '<<=16; >>=16' sign-walks bit
 * 63 exactly as the pinned int64 ops do (quirk preserved by identity). */
static void vo_VRND(unsigned vdn, unsigned vsn, unsigned vtn,
                    unsigned e, int D)
{
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    (void)vs;   /* pinned VRND receives the VS REGISTER NUMBER, not lanes */
    for (unsigned n = 0; n < 8; n++) {
        int32_t product = (int32_t)vx_s16(&vte, n);            /* :1369 */
        if (vsn & 1u) product <<= 16;                          /* :1370 */
        int64_t acc = 0;                                       /* :1371-75 */
        acc |= (int64_t)RX_VU.acch.e[n]; acc <<= 16;
        acc |= (int64_t)RX_VU.accm.e[n]; acc <<= 16;
        acc |= (int64_t)RX_VU.accl.e[n]; acc <<= 16;
        acc >>= 16;
        if (D == 0 && acc <  0) acc = v_sclip48(acc + product);/* :1376 */
        if (D == 1 && acc >= 0) acc = v_sclip48(acc + product);/* :1377 */
        RX_VU.acch.e[n] = (uint16_t)(uint64_t)(acc >> 32);     /* :1378 */
        RX_VU.accm.e[n] = (uint16_t)(uint64_t)(acc >> 16);     /* :1379 */
        RX_VU.accl.e[n] = (uint16_t)(uint64_t)(acc >> 0);      /* :1380 */
        vd->e[n] = (uint16_t)v_sclamp16(acc >> 16);            /* :1381 */
    }
}
/* VMOV  interpreter-vpu.cpp:1049-1054 (single-lane move at DE + ACC load) */
static void vo_VMOV(unsigned vdn, unsigned vtn_unused, unsigned vtn,
                    unsigned e, unsigned de)
{
    (void)vtn_unused;
    rx_vreg *const vd = &RX_VU.r[vdn & 31u];
    const rx_vreg *const vt = &RX_VU.r[vtn & 31u];
    rx_vreg vte; vx_shuffle(vt, e, &vte);
    vd->e[de & 7u] = vte.e[de & 7u];                           /* :1052 */
    vx_copy(&vte, &RX_VU.accl);                                /* :1053 */
}
/* VSAR  interpreter-vpu.cpp:1417-1425 — pinned model reads the accumulator
 * slice selected by E nibble {8,9,A}; all other E zero-fill VD. */
static void vo_VSAR(unsigned vdn, unsigned e)
{
    rx_vreg *const vd = &RX_VU.r[vdn & 31u];
    switch (e) {
    case 0x8: vx_copy(&RX_VU.acch, vd); break;                 /* :1420 */
    case 0x9: vx_copy(&RX_VU.accm, vd); break;                 /* :1421 */
    case 0xa: vx_copy(&RX_VU.accl, vd); break;                 /* :1422 */
    default:  vx_zero(vd);                  break;             /* :1423 */
    }
}
/* VRCP/VRCPL (:1333-1355) and VRSQ/VRSQL (:1385-1407). Pinned precedence
 * preserved LITERALLY: VRCP final shift is (31 - shift); VRSQ's parenthesised
 * expression (31 - shift >> 1) groups as ((31 - shift) >> 1). */
static void vo_RCPRSQ(int L, int SQRT, unsigned vdn, unsigned vtn,
                      unsigned e, unsigned de)
{
    rx_vreg *const vd = &RX_VU.r[vdn & 31u];
    const rx_vreg *const vt = &RX_VU.r[vtn & 31u];
    int32_t result = 0;                                        /* :1335 */
    int32_t elem = (int32_t)vt->e[e & 7u];                     /* u16 -> int */
    int32_t input = (L && RX_VU.divdp)                        /* :1336 */
        ? ((int32_t)RX_VU.divin << 16 | elem)
        : (int32_t)(int16_t)elem;
    int32_t mask = input >> 31;                                /* :1337 */
    int32_t data = input ^ mask;                               /* :1338 */
    if (input > -32768) data -= mask;                          /* :1339 */
    if (data == 0) {
        result = 0x7FFFFFFF;                                   /* :1341 */
    } else if (input == -32768) {
        result = (int32_t)0xFFFF0000u;                         /* :1343 */
    } else {
        uint32_t ud = (uint32_t)data;                          /* nonzero */
        unsigned shift = (unsigned)__builtin_clz(ud);          /* :1345 */
        uint32_t index = (uint32_t)((((uint64_t)ud << shift)
                                     & 0x7FC00000ull) >> 22);  /* :1346 */
        result = SQRT ? (int32_t)RX_VEC_INVSQRT[(index & 0x1FEu) | (shift & 1u)]
                      : (int32_t)RX_VEC_RECIPROCALS[index];    /* :1347/:1399*/
        result = (int32_t)(((uint32_t)0x10000u | (uint32_t)result) << 14);
        /* Pinned precedence LITERAL: VRSQ's parenthesised amount is
         * `(31 - shift >> 1)` == ((31 - shift) >> 1) because '-' binds
         * tighter than '>>' in C++. VRCP's is plain (31 - shift). */
        result = SQRT ? (int32_t)(result >> (int)((31u - shift) >> 1u))
                      : (int32_t)(result >> (int)(31u - shift));
        result = result ^ mask;                                /* :1349/1401 */
    }                                                          /* :1349/1401 */
    RX_VU.divdp = 0;                                           /* :1351 */
    RX_VU.divout = (int16_t)(uint16_t)(uint32_t)((uint32_t)(int32_t)result >> 16);
    rx_vreg vte; vx_shuffle(vt, e, &vte);                      /* ACCL=vt(e) */
    vx_copy(&vte, &RX_VU.accl);                                /* :1353 */
    vd->e[de & 7u] = (uint16_t)(uint32_t)result;               /* :1354 */
}
/* VRCPH (:1357-1363) / VRSQH (:1409-1415): identical bodies. */
static void vo_RCPHRSQH(unsigned vdn, unsigned vtn, unsigned e, unsigned de)
{
    const rx_vreg *const vt = &RX_VU.r[vtn & 31u];
    rx_vreg *const vd = &RX_VU.r[vdn & 31u];
    rx_vreg vte; vx_shuffle(vt, e, &vte);
    vx_copy(&vte, &RX_VU.accl);                                /* :1359 */
    RX_VU.divdp = 1;                                           /* :1360 */
    RX_VU.divin = (int16_t)vt->e[e & 7u];                      /* :1361 */
    vd->e[de & 7u] = (uint16_t)RX_VU.divout;                   /* :1362 */
}
/* VZERO family slots (pinned empty-name ops): interpreter-vpu.cpp:1500-1509
 * — ACCL takes the wrap-add, VD is zeroed. Used by funcs 0x12,0x16..0x1c,
 * 0x1e,0x1f,0x2e,0x2f,0x38..0x3e exactly as dispatched at :301-345. */
static void vo_VZERO(unsigned vdn, unsigned vsn, unsigned vtn, unsigned e)
{
    VO_BODY_PROLOGUE(vdn, vsn, vtn);
    for (unsigned n = 0; n < 8; n++) {                         /* :1504-08 */
        int32_t result = (int32_t)vx_s16(vs, n) + (int32_t)vx_s16(&vte, n);
        RX_VU.accl.e[n] = (uint16_t)(int16_t)result;
        vd->e[n] = 0;
    }
}
/* VNOP (:1274-1275) and VNULL slot 0x3f (:346): empty body. */

/* =========================== func dispatch ================================*/
void rx_vec_arith(unsigned func, unsigned vdn, unsigned vsn, unsigned vtn,
                  unsigned e, unsigned de)
{
    switch (func) {                    /* interpreter.cpp:282-347 map order */
    case 0x00: vo_VMULF(vdn, vsn, vtn, e, 0); break;
    case 0x01: vo_VMULF(vdn, vsn, vtn, e, 1); break;   /* VMULU=VMULF<U=1> */
    case 0x02: vo_VRND (vdn, vsn, vtn, e, 1); break;   /* VRNDP=VRND<D=1>  */
    case 0x03: vo_VMULQ(vdn, vsn, vtn, e);     break;
    case 0x04: vo_VMUDL(vdn, vsn, vtn, e);     break;
    case 0x05: vo_VMUDM(vdn, vsn, vtn, e);     break;
    case 0x06: vo_VMUDN(vdn, vsn, vtn, e);     break;
    case 0x07: vo_VMUDH(vdn, vsn, vtn, e);     break;
    case 0x08: vo_VMCF (vdn, vsn, vtn, e, 0); break;
    case 0x09: vo_VMCF (vdn, vsn, vtn, e, 1); break;   /* VMACU=VMACF<U=1> */
    case 0x0a: vo_VRND (vdn, vsn, vtn, e, 0); break;   /* VRNDN=VRND<D=0>  */
    case 0x0b: vo_VMACQ(vdn);                  break;  /* VMACQ(VD) only */
    case 0x0c: vo_VMADL(vdn, vsn, vtn, e);     break;
    case 0x0d: vo_VMADM(vdn, vsn, vtn, e);     break;
    case 0x0e: vo_VMADN(vdn, vsn, vtn, e);     break;
    case 0x0f: vo_VMADH(vdn, vsn, vtn, e);     break;
    case 0x10: vo_VADD (vdn, vsn, vtn, e);     break;
    case 0x11: vo_VSUB (vdn, vsn, vtn, e);     break;
    case 0x13: vo_VABS (vdn, vsn, vtn, e);     break;
    case 0x14: vo_VADDC(vdn, vsn, vtn, e);     break;
    case 0x15: vo_VSUBC(vdn, vsn, vtn, e);     break;
    case 0x1d: vo_VSAR (vdn, e);               break;
    case 0x20: vo_VLT  (vdn, vsn, vtn, e);     break;
    case 0x21: vo_VEQ  (vdn, vsn, vtn, e);     break;
    case 0x22: vo_VNE  (vdn, vsn, vtn, e);     break;
    case 0x23: vo_VGE  (vdn, vsn, vtn, e);     break;
    case 0x24: vo_VCL  (vdn, vsn, vtn, e);     break;
    case 0x25: vo_VCH  (vdn, vsn, vtn, e);     break;
    case 0x26: vo_VCR  (vdn, vsn, vtn, e);     break;
    case 0x27: vo_VMRG (vdn, vsn, vtn, e);     break;
    case 0x28: vo_VAND (vdn, vsn, vtn, e);     break;
    case 0x29: vo_VNAND(vdn, vsn, vtn, e);     break;
    case 0x2a: vo_VOR  (vdn, vsn, vtn, e);     break;
    case 0x2b: vo_VNOR (vdn, vsn, vtn, e);     break;
    case 0x2c: vo_VXOR (vdn, vsn, vtn, e);     break;
    case 0x2d: vo_VNXOR(vdn, vsn, vtn, e);     break;
    case 0x30: vo_RCPRSQ(0, 0, vdn, vtn, e, de); break;   /* VRCP  <L=0> */
    case 0x31: vo_RCPRSQ(1, 0, vdn, vtn, e, de); break;   /* VRCPL <L=1> */
    case 0x32: vo_RCPHRSQH(vdn, vtn, e, de);         break;
    case 0x33: vo_VMOV (vdn, vsn, vtn, e, de);       break;
    case 0x34: vo_RCPRSQ(0, 1, vdn, vtn, e, de); break;   /* VRSQ  <L=0> */
    case 0x35: vo_RCPRSQ(1, 1, vdn, vtn, e, de); break;   /* VRSQL <L=1> */
    case 0x36: vo_RCPHRSQH(vdn, vtn, e, de);         break;
    case 0x37: break;                                   /* VNOP (:1274)  */
    case 0x3f: break;                                   /* VNULL (:346)  */
    default:
        /* every remaining func in 0x00..0x3f is a pinned VZERO slot */
        vo_VZERO(vdn, vsn, vtn, e); break;
    }
}
