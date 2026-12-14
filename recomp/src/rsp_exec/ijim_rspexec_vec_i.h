/* ijim_rspexec vector-unit PRIVATE helpers shared by ijim_rspexec_vec.c
 * (transfers + masked memory ops + dispatch/accounting) and
 * ijim_rspexec_vecops.c (arithmetic bodies). Not a public header; not a
 * second bus path (DMEM traffic flows ONLY through rspex_dmem_* from
 * ijim_rspexec_internal.h). Lane rspVecExecW1.
 *
 * Port law: every rule below cites the pinned frozen copy
 * scripts/rsproute_lane/falsify_replay/core/n64/rsp/ (ares@9408cb43d):
 *   - r128 lane accessors        : rsp.hpp struct r128 byte()/element()
 *     (byte(i) = ((u8*)&u128)[15-i], element(i) = ((u16*)&u128)[7-i]):
 *     element n is the MSB-first nth u16 lane; even byte b is the HIGH half
 *     of element b>>1, odd byte b the LOW half.
 *   - flag get/set               : rsp.hpp r128::get/set — bool view:
 *     get(i) = (u16(i) != 0); set(i,v) stores v?0xFFFF:0x0000.
 *   - accumulatorGet/Set/Saturate: interpreter-vpu.cpp:87-106.
 *   - sclamp/sclip               : nall/bit.hpp (~/git_repos/ares/nall,
 *     read-only hardware-behavior reference per AGENTS boundary):
 *       sclamp<bits>(x) = x>m ? m : (x < -b ? -b : x), b=1<<(bits-1),m=b-1
 *       sclip<bits>(x)  = ((x & (b*2-1)) ^ b) - b
 *   - vt(e) broadcast/shuffle    : interpreter-vpu.cpp:31-53 (SISD branch;
 *     assignments applied IN SOURCE ORDER on the working copy, exactly as
 *     the pinned chained assignments do).
 */
#ifndef IJIM_V2_RSP_EXEC_VEC_I_H
#define IJIM_V2_RSP_EXEC_VEC_I_H

#include "rsp_exec/ijim_rspexec_internal.h"

/* ---- lane views --------------------------------------------------------- */
static inline uint16_t vx_el(const rx_vreg *r, unsigned n) { return r->e[n]; }
static inline void vx_set_el(rx_vreg *r, unsigned n, uint16_t v) { r->e[n] = v; }
static inline int16_t vx_s16(const rx_vreg *r, unsigned n)
{ return (int16_t)r->e[n]; }
static inline unsigned vx_byte(const rx_vreg *r, unsigned b)
{   /* rsp.hpp byte(index) = ((uint8_t*)&u128)[15-index]. CALLERS pass b&15
     * exactly where the pinned bodies mask (`byte(e + 0 & 15)` etc.); an
     * unmasked >=16 here is a transcription bug, not defined behavior. */
    return (r->e[b >> 1] >> (((~b) & 1u) * 8u)) & 0xFFu;
}
static inline void vx_set_byte(rx_vreg *r, unsigned b, unsigned v)
{
    uint16_t *el = &r->e[b >> 1];
    if ((b & 1u) == 0) *el = (uint16_t)((*el & 0x00FFu) | ((v & 0xFFu) << 8));
    else               *el = (uint16_t)((*el & 0xFF00u) |  (v & 0xFFu));
}
static inline int vx_getf(const rx_vreg *r, unsigned n)   /* bool flag view */
{ return r->e[n] != 0; }
static inline int vx_setf(rx_vreg *r, unsigned n, int val)
{ r->e[n] = val ? 0xFFFFu : 0x0000u; return val ? 1 : 0; }
static inline void vx_zero(rx_vreg *d) { for (unsigned i = 0; i < 8; i++) d->e[i] = 0; }
static inline void vx_copy(const rx_vreg *s, rx_vreg *d) { *d = *s; }

/* ---- accumulator helpers (interpreter-vpu.cpp:87-106) -------------------- */
static inline uint64_t vacc_get(unsigned n)
{
    return (uint64_t)RX_VU.acch.e[n] << 32 | (uint64_t)RX_VU.accm.e[n] << 16
         | (uint64_t)RX_VU.accl.e[n] << 0;
}
static inline void vacc_set(unsigned n, uint64_t value)
{
    RX_VU.acch.e[n] = (uint16_t)(value >> 32);
    RX_VU.accm.e[n] = (uint16_t)(value >> 16);
    RX_VU.accl.e[n] = (uint16_t)(value >>  0);
}
/* interpreter-vpu.cpp:97-106 verbatim (slice=0 -> ACCL result, 1 -> ACCM). */
static inline uint16_t vacc_sat(unsigned n, int slice,
                                uint16_t negative, uint16_t positive)
{
    if ((int16_t)RX_VU.acch.e[n] < 0) {
        if (RX_VU.acch.e[n] != 0xFFFFu) return negative;
        if ((int16_t)RX_VU.accm.e[n] >= 0) return negative;
    } else {
        if (RX_VU.acch.e[n] != 0x0000u) return positive;
        if ((int16_t)RX_VU.accm.e[n] < 0) return positive;
    }
    return !slice ? RX_VU.accl.e[n] : RX_VU.accm.e[n];
}

/* ---- nall/bit.hpp saturation + wrap ------------------------------------- */
static inline int16_t v_sclamp16(int64_t x)   /* sclamp<16> */
{ return (int16_t)((x > 32767) ? 32767 : (x < -32768) ? -32768 : x); }
static inline int64_t v_sclip48(int64_t x)    /* sclip<48>  */
{
    const uint64_t b = 1ull << 47, m = b * 2 - 1;
    return (int64_t)((((uint64_t)x & m) ^ b) - b);
}

/* ---- vt(e) broadcast/shuffle class (interpreter-vpu.cpp:31-53 SISD) ------
 * Source-order chained assignments transcribed literally. */
static inline void vx_shuffle(const rx_vreg *t, unsigned e, rx_vreg *v)
{
    *v = *t;
    switch (e) {
    case  0: break;
    case  1: break;
    case  2: v->e[1] = v->e[0]; v->e[3] = v->e[2];
             v->e[5] = v->e[4]; v->e[7] = v->e[6]; break;
    case  3: v->e[0] = v->e[1]; v->e[2] = v->e[3];
             v->e[4] = v->e[5]; v->e[6] = v->e[7]; break;
    case  4: v->e[1] = v->e[2] = v->e[3] = v->e[0];
             v->e[5] = v->e[6] = v->e[7] = v->e[4]; break;
    case  5: v->e[0] = v->e[2] = v->e[3] = v->e[1];
             v->e[4] = v->e[6] = v->e[7] = v->e[5]; break;
    case  6: v->e[0] = v->e[1] = v->e[3] = v->e[2];
             v->e[4] = v->e[5] = v->e[7] = v->e[6]; break;
    case  7: v->e[0] = v->e[1] = v->e[2] = v->e[3];
             v->e[4] = v->e[5] = v->e[6] = v->e[7]; break;
    case  8: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[0]; break;
    case  9: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[1]; break;
    case 10: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[2]; break;
    case 11: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[3]; break;
    case 12: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[4]; break;
    case 13: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[5]; break;
    case 14: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[6]; break;
    default: for (unsigned n = 0; n < 8; n++) v->e[n] = v->e[7]; break; /*15*/
    }
}

/* arithmetic bodies (ijim_rspexec_vecops.c): one entry per pinned func. */
void rx_vec_arith(unsigned func, unsigned vd, unsigned vs, unsigned vt,
                  unsigned e, unsigned de);

#endif /* IJIM_V2_RSP_EXEC_VEC_I_H */
