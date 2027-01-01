/* pc_hle_closure_stubs.c — link-closure support for the 15 retail ASM-only
 * functions that have no C source in decomp/src/.
 *
 * Ten are faithfully transcribed from their byte-exact retail MIPS ASM
 * bodies (3 math helpers, 6 sector-queue/portal helpers from Phase 4e T225,
 * and cog_message_pair_enqueue).
 *
 * cog_program_step (53-opcode MIPS COG VM) is implemented in
 * pc_hle_cog_vm.c. [ws1Audio] fmt_vsnprintf and the three GSM tails
 * are now real bodies below (transliterated from retail ASM); no weak
 * zero stubs remain in this TU.
 * Weak so any future C body in libmatched_game.a overrides silently. */
#include <stdint.h>
#include <stdio.h>

/* --- real implementations from retail ASM --- */

/* vec3_cross_product(a0=$4, a1=$5, a2=$6): 4-float quaternion product
 * a (x) b written to out, component formulas transcribed from
 * vec3_cross_product.s (loads/muls/subs in order).
 * Alias-safe: anim_channel.c calls vec3_cross_product(&q_slerp, &q1, &q1)
 * and vec3_cross_product(&q2, &q1, &q1) with out == b. */
void vec3_cross_product(const float *a, const float *b, float *out)
{
    float tmp[4];
    tmp[0] = a[0] * b[0] - a[1] * b[1] - a[2] * b[2] - a[3] * b[3];
    tmp[1] = a[2] * b[3] - a[3] * b[2] + a[0] * b[1] + a[1] * b[0];
    tmp[2] = a[3] * b[1] - a[1] * b[3] + a[0] * b[2] + a[2] * b[0];
    tmp[3] = a[1] * b[2] - a[2] * b[1] + a[0] * b[3] + a[3] * b[0];
    out[0] = tmp[0];
    out[1] = tmp[1];
    out[2] = tmp[2];
    out[3] = tmp[3];
}

/* vec2_cross_product($4,$5) -> f32: a0*b1 - a1*b0 (vec2_cross_product.s). */
float vec2_cross_product(const float *a, const float *b)
{
    return a[0] * b[1] - a[1] * b[0];
}

/* three_component_dot_product($4,$5) -> f32: a0b0+a1b1+a2b2. */
float three_component_dot_product(const float *a, const float *b)
{
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
}

/* --- T225 (Phase 4e): sector-queue & portal closure transliterations ---
 *
 * slot_alloc/remove, best_slot_pick, link_propagate, distance_relax,
 * portal_chain_build, portal_in_frustum have REAL retail ASM bodies
 * (rom_match/rom_build/asm/nonmatchings/overlay/sector_*.s; instruction
 * counts 15..205, verified non-placeholder) and are hand-written ASM in
 * retail. Addressing guest globals through the data_symbols.S names bound
 * in the pc_guestmem mirror:
 *   g_sector_portal_queue      queue words (sec<<16)|slot          @0x40049b40
 *   sector_resolution_float_table  f32 per slot                @0x40049c40 (+0x100)
 *   sector_resolution_table        u64 table[slot] (ASM +0x200)@0x40049d40
 *   sector_resolution_table_first  u64 first[slot] (ASM +0x400)@0x40049f40
 *   sector_resolution_table_second u64 second[slot] (ASM +0x600)@0x4004a140
 *   g_sector_queue_slot_mask   u64 slot mask               @0x40070560
 * ROM constants read from ijim_game.elf .ovl.text (BE): 0x41022370 =
 * 0.00390625f (vert scale), 0x41022374 = 1e-5f (near epsilon),
 * 0x41022378 = 1.0f (ndc bound), 0x41022ae0 = 0.03125f (depth const).
 * FP accumulation order follows the ASM mul/add sequence; volatile
 * temporaries block host FMA contraction (retail MIPS has no FMA). */

#include <string.h>

extern uint64_t g_sector_queue_slot_mask;
extern int32_t g_sector_portal_queue[];
extern float sector_resolution_float_table[];
extern uint64_t sector_resolution_table[];
extern uint64_t sector_resolution_table_first[];
extern uint64_t sector_resolution_table_second[];
extern float g_cam_proj_cot_half_fov;
extern float g_cam_proj_aspect_scale;
extern uint32_t motion_cull_ctx_pp; /* 4-byte guest pointer cell @0x4004d070 */

static float pc225_f32_from_bits(uint32_t b)
{
    float f;
    memcpy(&f, &b, sizeof(f));
    return f;
}

static uint32_t pc225_bits_from_f32(float f)
{
    uint32_t b;
    memcpy(&b, &f, sizeof(b));
    return b;
}

/* ASM slot_alloc: lowest clear bit of the u64 slot mask, set and return
 * its index (return counted through the beqz delay-slot increment and
 * the jr delay decrement). All-bits-set returns 64 with mask unchanged
 * (bit shifts to 0, mask|0 store is a no-op). */
int32_t sector_queue_slot_alloc(void)
{
    uint64_t mask = g_sector_queue_slot_mask;
    uint64_t bit = 1ULL;
    int32_t i = 0;
    for (;;) {
        if ((mask & bit) == 0)
            break;
        i++;
        bit <<= 1;
        if (bit == 0)
            return 64;
    }
    g_sector_queue_slot_mask = mask | bit;
    return i;
}

/* ASM slot_remove(slot): slot==0x40 (the select_sector_resolution
 * sentinel) returns (mask==0). Otherwise clears the bit; if the mask
 * becomes 0 it returns 1 WITHOUT storing the cleared mask (the beqz
 * jumps over the sd — faithful quirk; the caller resets the mask to 0
 * at frame entry). If bits remain: stores mask, then for every set
 * bit k clears bit(slot) from table[k] and first[k], returns 0.
 * (ASM loop-incarnate stores are value-identical when skipped.) */
int32_t sector_queue_slot_remove(int32_t slot)
{
    uint64_t mask = g_sector_queue_slot_mask;
    if (slot == 0x40)
        return mask == 0;
    uint64_t notbit = ~(1ULL << (slot & 63));
    mask &= notbit;
    if (mask == 0)
        return 1;
    g_sector_queue_slot_mask = mask;
    for (int32_t k = 0; k < 64; k++) {
        if (mask & (1ULL << k)) {
            sector_resolution_table[k] &= notbit;
            /* Retail ASM (.L_41022a80) writes back original $10 (first[k]),
             * leaving sector_resolution_table_first[k] unchanged. */
        }
    }
    return 0;
}

/* ASM best_slot_pick(qCnt): over queue entries, slot = entry&0xFFFF
 * (the (entry<<16)>>13 offset), T=table[slot], F=first[slot].
 * T==0 exits immediately returning the current queue index.
 * Track A = min popcount(T) over all entries (strict <, earliest wins);
 * track B = min popcount(T) over entries with (F&T)==0. Returns the
 * B index if any B update happened, else the A index. Popcount uses
 * __builtin_popcountll (ASM SWAR masks 0x1111../0x0f0f... at 0x41022910 —
 * value-identical, harness-proven). qCnt<=0 cannot occur via the sole
 * caller (remove()==0 implies a non-empty queue); ASM reads uninit
 * registers there, we return queue slot 0's index 0. */
int32_t sector_queue_best_slot_pick(int32_t qCnt)
{
    int32_t bestA = 65, bestB = 65;
    int32_t ptrA = 0, ptrB = 0;
    if (qCnt > 64) {
        qCnt = 64;
    }
    for (int32_t i = 0; i < qCnt; i++) {
        uint32_t entry = (uint32_t)g_sector_portal_queue[i];
        uint32_t idx = entry & 0xFFFFu;
        if (idx >= 64u) {
            continue;
        }
        uint64_t t = sector_resolution_table[idx];
        if (t == 0)
            return i;
        uint64_t f = sector_resolution_table_first[idx];
        int32_t pop = __builtin_popcountll(t);
        if (pop < bestA) {
            bestA = pop;
            ptrA = i;
        }
        if ((f & t) == 0 && pop < bestB) {
            bestB = pop;
            ptrB = i;
        }
    }
    return bestB != 65 ? ptrB : ptrA;
}

/* ASM link_propagate(sec, qCnt, slot): src = (Fsrc=first[slot],
 * Tsrc=table[slot]); A = Fsrc&~Tsrc, B = Fsrc&Tsrc (disjoint, A|B=Fsrc).
 * For each queue entry with entrySec != sec (bit_i = 1<<(entry&63)):
 *   phase 1 (only if Fsrc!=0): if A&bit_i { Fi|=B; Ti|=B; }
 *     if B&bit_i { Fi|=A; Ti&=~A; } store Fi,Ti.
 *   phase 2 (mutual-exclusion repair, see ASM .L_410228ac..): if
 *     Tsrc&bit_i and Ti&bitSrc: if Fi&bitSrc==0 Ti&=~bitSrc; then if
 *     Fsrc&bit_i==0 Tsrc&=~bit_i; then (recomputed) if Ti&bitSrc and
 *     Tsrc&bit_i: Tsrc&=~bit_i, Ti&=~bitSrc. Store Ti.
 * Tsrc is a register across entries, stored once at the end. */
void sector_queue_link_propagate(uint32_t sec, int32_t qCnt, int32_t slot)
{
    if (slot < 0 || slot >= 64) {
        return;
    }
    if (qCnt > 64) {
        qCnt = 64;
    }
    uint64_t fsrc = sector_resolution_table_first[slot];
    uint64_t tsrc = sector_resolution_table[slot];
    uint64_t a = fsrc & ~tsrc;
    uint64_t b = fsrc & tsrc;
    uint64_t bitsrc = 1ULL << (slot & 63);
    for (int32_t i = 0; i < qCnt; i++) {
        uint32_t entry = (uint32_t)g_sector_portal_queue[i];
        if ((entry >> 16) == sec)
            continue;
        uint64_t biti = 1ULL << (entry & 63);
        uint32_t idx = entry & 0xFFFFu;
        if (idx >= 64u) {
            continue;
        }
        uint64_t fi = sector_resolution_table_first[idx];
        uint64_t ti = sector_resolution_table[idx];
        if (fsrc != 0) {
            if (a & biti) {
                fi |= b;
                ti |= b;
            }
            if (b & biti) {
                fi |= a;
                ti &= ~a;
            }
            sector_resolution_table_first[idx] = fi;
            sector_resolution_table[idx] = ti;
        }
        if ((tsrc & biti) != 0 && (ti & bitsrc) != 0) {
            if ((fi & bitsrc) == 0)
                ti &= ~bitsrc;
            if ((fsrc & biti) == 0)
                tsrc &= ~biti;
            if ((ti & bitsrc) != 0 && (tsrc & biti) != 0) {
                tsrc &= ~biti;
                ti &= ~bitsrc;
            }
        }
        sector_resolution_table[idx] = ti;
    }
    sector_resolution_table[slot] = tsrc;
}

/* ASM distance_relax(argSec, packed, flag): srcSec = packed>>16,
 * srcSlot = packed&0x7F, count = (packed>>8)&0x7F. For each queue
 * entry i<count with entrySec != srcSec (biti, idx as in link_propagate):
 *  - entrySec==argSec: flag!=0: Tsrc&=~biti; Ti|=bitSrc; Fsrc|=biti;
 *      Fi|=bitSrc; t=(~Ti)&Fi&~Fsrc; Tsrc&=~t; Fsrc|=t.
 *    flag==0 (.L_410227c0, beqz delay already cleared biti): Tsrc|=biti;
 *      Ti&=~bitSrc; Fsrc|=biti; Fi|=bitSrc; t=Ti&Fi&~Fsrc; Tsrc|=t;
 *      Fsrc|=t. Both store Ti,Fi.
 *  - else if float_table[srcSlot] < float_table[idx] (c.lt.s):
 *      if Fi&bitSrc==0 Ti|=bitSrc; if Fsrc&biti==0 Tsrc&=~biti; store Ti.
 *    else: if Fsrc&biti==0 Tsrc|=biti; if Fi&bitSrc==0 Ti&=~bitSrc;
 *      store Ti. (beql delay slots execute only when the branch is taken.)
 * Tsrc/Fsrc stored once at the end. */
void sector_queue_distance_relax(int32_t argSec, int32_t packed, int32_t flag)
{
    uint32_t srcSec = (uint32_t)packed >> 16;
    uint32_t srcSlot = (uint32_t)packed & 0x7Fu;
    int32_t count = (int32_t)(((uint32_t)packed >> 8) & 0x7Fu);
    if (srcSlot >= 64u) {
        return;
    }
    if (count > 64) {
        count = 64;
    }
    float srcDist = sector_resolution_float_table[srcSlot];
    uint64_t fsrc = sector_resolution_table_first[srcSlot];
    uint64_t tsrc = sector_resolution_table[srcSlot];
    uint64_t bitsrc = 1ULL << srcSlot;
    for (int32_t i = 0; i < count; i++) {
        uint32_t entry = (uint32_t)g_sector_portal_queue[i];
        uint32_t entrySec = entry >> 16;
        if (entrySec == srcSec)
            continue;
        uint32_t idx = entry & 0xFFFFu;
        if (idx >= 64u) {
            continue;
        }
        float d = sector_resolution_float_table[idx];
        uint64_t fi = sector_resolution_table_first[idx];
        uint64_t ti = sector_resolution_table[idx];
        uint64_t biti = 1ULL << (entry & 63);
        if ((int32_t)entrySec == argSec) {
            if (flag == 0) {
                tsrc &= ~biti;
                tsrc |= biti;
                ti &= ~bitsrc;
                fsrc |= biti;
                fi |= bitsrc;
                uint64_t t = ti & fi & ~fsrc;
                tsrc |= t;
                fsrc |= t;
            } else {
                tsrc &= ~biti;
                ti |= bitsrc;
                fsrc |= biti;
                fi |= bitsrc;
                uint64_t t = (~ti) & fi & ~fsrc;
                tsrc &= ~t;
                fsrc |= t;
            }
            sector_resolution_table[idx] = ti;
            sector_resolution_table_first[idx] = fi;
        } else if (srcDist < d) {
            if ((fi & bitsrc) == 0)
                ti |= bitsrc;
            if ((fsrc & biti) == 0)
                tsrc &= ~biti;
            sector_resolution_table[idx] = ti;
        } else {
            if ((fsrc & biti) == 0)
                tsrc |= biti;
            if ((fi & bitsrc) == 0)
                ti &= ~bitsrc;
            sector_resolution_table[idx] = ti;
        }
    }
    sector_resolution_table[srcSlot] = tsrc;
    sector_resolution_table_first[srcSlot] = fsrc;
}

/* ASM portal_chain_build(ctx, portalIdx, pvs_bits, packed): walks
 * portalLinks from portalIdx until a link with bit31 set. For each
 * link whose nextSec is set in the PVS bitset (arg2 = pvs_bits from
 * rom_block_cache_fetch_lru; bit nextSec&7 of pvs[nextSec>>3]):
 * cached depth = void_ptr[portals16[link&0xFFFF][1]] (s16 array at
 * guest ctx+0x1C); if 0 computes
 * (int)((normals[vi].x*sx + normals[vi].y*sy + normals[vi].z*sz) * 0.03125f)
 * with camPos vec = *(float**)0x4004d070 and caches it. flag =
 * (portal[2] < depth) inverted when link&0x40000000. If flag and
 * !(link&0x10000000): sets bit (link ordinal) in the output mask.
 * Every link then calls distance_relax(nextSec, packed, flag).
 * Output mask stored to second[packed&0x7F]. Field offsets are guest
 * offsets (+8 normals, +0x14 portals, +0x18 portalLinks, +0x1C depth
 * cache) read through u8 casts. */
typedef struct SectorPortalCtx {
    uint8_t  pad_00[0x08];
    uint32_t verts_va;   /* +0x08: s16* vertex/normal array */
    uint8_t  pad_0C[0x08];
    uint32_t portals_va; /* +0x14: u16* portal records */
    uint32_t links_va;   /* +0x18: u32* portal link words */
    uint32_t depth_va;   /* +0x1C: s16* cached depth array */
} SectorPortalCtx;

#define PORTAL_LINK_INVERT_SIGN  0x40000000u
#define PORTAL_LINK_BLOCKED      0x10000000u
#define PORTAL_DEPTH_SCALE       0.03125f

void sector_portal_chain_build(void *ctxv, uint16_t portalIdx,
                               int32_t pvs_bits, int32_t packed)
{
    const SectorPortalCtx *ctx = (const SectorPortalCtx *)ctxv;
    const uint8_t *pvs = (const uint8_t *)(uintptr_t)(uint32_t)pvs_bits;
    uint32_t *links   = (uint32_t *)(uintptr_t)ctx->links_va;
    uint16_t *portals = (uint16_t *)(uintptr_t)ctx->portals_va;
    int16_t  *depth   = (int16_t  *)(uintptr_t)ctx->depth_va;
    int16_t  *verts   = (int16_t  *)(uintptr_t)ctx->verts_va;
    float *scale = (float *)(uintptr_t)motion_cull_ctx_pp;
    volatile float sx = scale[0], sy = scale[1], sz = scale[2];
    uint64_t maskOut = 0;
    uint64_t bit = 1;
    uint32_t *p = &links[portalIdx];
    for (;;) {
        uint32_t link = *p++;
        uint32_t nextSec = (link >> 16) & 0xFFFu;
        int32_t flag = 0;
        if (pvs != NULL &&
            (pvs[nextSec >> 3] & (uint8_t)(1u << (nextSec & 7))) != 0) {
            uint16_t *portal = &portals[link & 0xFFFFu];
            uint32_t vi = portal[1];
            int32_t cached = depth[vi];
            if (cached == 0) {
                volatile float fx = (float)verts[vi * 3 + 0] * sx;
                volatile float fy = (float)verts[vi * 3 + 1] * sy;
                volatile float fz = (float)verts[vi * 3 + 2] * sz;
                volatile float dot = fx;
                dot += fy;
                dot += fz;
                dot *= PORTAL_DEPTH_SCALE;
                cached = (int32_t)dot;
                depth[vi] = (int16_t)cached;
            }
            int32_t portalDepth = (int16_t)portal[2];
            flag = portalDepth < cached;
            if (link & PORTAL_LINK_INVERT_SIGN)
                flag ^= 1;
            if (flag != 0 && (link & PORTAL_LINK_BLOCKED) == 0)
                maskOut |= bit;
        }
        sector_queue_distance_relax((int32_t)nextSec, packed, flag);
        if ((int32_t)link < 0)
            break;
        bit <<= 1;
    }
    sector_resolution_table_second[(uint32_t)packed & 0x7Fu] = maskOut;
}

int32_t sector_portal_in_frustum(int32_t vertsVa, void *frustumV,
                                 uint16_t *portal, float *out)
{
    const float *m = (const float *)frustumV;
    int16_t *verts = (int16_t *)(uintptr_t)(uint32_t)vertsVa;
    const float cone = 1.0f;                      /* 0x41022378 */
    volatile float minX = cone;                   /* min x */
    volatile float minY = cone;                   /* min y */
    volatile float maxX = -cone;                  /* max x */
    volatile float maxY = -cone;                  /* max y */
    const float vscale = 0.00390625f;             /* 0x41022370 */
    const float nearEps = 9.999999747378752e-06f; /* 0x41022374 */
    const float aspect = g_cam_proj_aspect_scale;
    const float focal = g_cam_proj_cot_half_fov;
    const int16_t *pp0 = (const int16_t *)portal + 3;
    const int16_t *pp = pp0;
    /* frustum rows */
    volatile float m0 = m[0], m1 = m[1], m2 = m[2];
    volatile float m3 = m[3], m4 = m[4], m5 = m[5];
    volatile float m6 = m[6], m7 = m[7], m8 = m[8];
    volatile float m9 = m[9], m10 = m[10], m11 = m[11];

    int32_t vertWord = 0;
    int32_t clipState = 0;
    int32_t curInside = 0;
    int32_t prevInside = 0;
    int32_t firstInside = 0;
    int32_t interpPass = 0;
    uint32_t bitsX = 0, bitsY = 0, bitsZ = 0;
    uint32_t prevX = 0, prevY = 0, prevZ = 0;
    uint32_t savedX = 0, savedY = 0, savedZ = 0;
    volatile float curX = 0, curY = 0, curZ = 0;
    volatile float projZ = 0;

vertex_fetch: /* .L_41022458 */
    vertWord = *pp++;
    {
        int16_t *v = &verts[(vertWord & 0x7FFF) * 3];
        volatile float vx = (float)v[0] * vscale;
        volatile float vy = (float)v[1] * vscale;
        volatile float vz = (float)v[2] * vscale;
        volatile float acc = m0 * vx;
        volatile float term = m1 * vy;
        acc += term;
        term = m2 * vz;
        acc += term;
        curX = acc;
        curX += m9;
        acc = m3 * vx;
        term = m4 * vy;
        acc += term;
        term = m5 * vz;
        acc += term;
        curY = acc;
        curY += m10;
        acc = m6 * vx;
        term = m7 * vy;
        acc += term;
        term = m8 * vz;
        acc += term;
        curZ = acc;
        curZ += m11;
    }
    bitsX = pc225_bits_from_f32(curX);
    bitsY = pc225_bits_from_f32(curY);
    bitsZ = pc225_bits_from_f32(curZ);
    curInside = 0;
    interpPass = 0;
    projZ = curZ;
    if (curZ <= nearEps)
        goto near_handling;
    curInside = 1;

project_update: /* .L_41022514 */
    {
        volatile float invZ = focal / projZ;
        volatile float px = curX * invZ;
        px *= aspect;
        volatile float py = curY * invZ;
        if (px < minX)
            minX = px;
        if (py < minY)
            minY = py;
        if (px > maxX)
            maxX = px;
        if (py > maxY)
            maxY = py;
    }
    if (clipState < 0)
        goto verdict;
    if (interpPass != 0)
        goto prev_bookkeeping;

near_handling: /* .L_41022578 */
    if (clipState == 0) {
        clipState = 1;
        firstInside = curInside;
        savedX = bitsX;
        savedY = bitsY;
        savedZ = bitsZ;
        goto prev_bookkeeping;
    }
    clipState++;
    if (curInside == prevInside)
        goto prev_bookkeeping;

interpolate: /* .L_41022588 */
    {
        volatile float cZ = pc225_f32_from_bits(bitsZ);
        volatile float cY = pc225_f32_from_bits(bitsY);
        volatile float cX = pc225_f32_from_bits(bitsX);
        volatile float pZ = pc225_f32_from_bits(prevZ);
        volatile float pY = pc225_f32_from_bits(prevY);
        volatile float pX = pc225_f32_from_bits(prevX);
        volatile float dz = cZ - pZ;
        volatile float num = pZ - nearEps;
        num = -num;
        volatile float frac = num / dz;
        volatile float nx = cX - pX;
        volatile float ny = cY - pY;
        nx *= frac;
        ny *= frac;
        nx += pX;
        ny += pY;
        curX = nx;
        curY = ny;
        projZ = nearEps;
    }
    interpPass = -1;
    goto project_update;

prev_bookkeeping: /* .L_410225e4 */
    prevInside = curInside;
    prevX = bitsX;
    prevY = bitsY;
    prevZ = bitsZ;
    if (vertWord >= 0)
        goto vertex_fetch;
    if (firstInside == curInside)
        goto verdict;
    bitsX = savedX;
    bitsY = savedY;
    bitsZ = savedZ;
    clipState = -1;
    goto interpolate;

verdict: /* .L_41022614 */
    if (maxY <= -cone)
        return 0;
    if (!(minY < cone))
        return 0;
    if (maxX <= -cone)
        return 0;
    if (!(minY < cone))
        return 0;
    out[0] = minX;
    out[1] = maxX;
    out[2] = minY;
    out[3] = maxY;
    return 1;
}

typedef struct CogCallStackSlot {
    uint32_t w0;
    uint32_t w1;
} CogCallStackSlot;

typedef struct CogEnqueueRec {
    uint32_t         head0;         /* +0x00 */
    uint32_t         exec_w0;       /* +0x04 */
    uint32_t         exec_w1;       /* +0x08 */
    uint32_t         pad_0C;        /* +0x0C */
    uint8_t          call_depth;    /* +0x10 */
    uint8_t          pad_11[0x2F];  /* +0x11..0x3F */
    CogCallStackSlot call_stack[4]; /* +0x40..0x5F */
} CogEnqueueRec;

/* cog_message_pair_enqueue — transcribed faithfully from retail ASM
 * (rom_match/rom_build/asm/nonmatchings/overlay/cog_message_pair_enqueue.s). */
void cog_message_pair_enqueue(void *rec_ptr)
{
    CogEnqueueRec *rec = (CogEnqueueRec *)rec_ptr;
    uint8_t cnt = rec->call_depth;
    if (cnt >= 4)
        return;
    rec->call_stack[cnt].w0 = rec->exec_w0;
    rec->call_stack[cnt].w1 = rec->exec_w1;
    rec->call_depth = (uint8_t)(cnt + 1u);
}

/* --- [ws1Audio] GSM 06.10 decoder tails + fmt_vsnprintf ------------------
 *
 * Transliterated from the byte-exact retail ASM bodies (rom_match/
 * rom_build/asm/nonmatchings/overlay/gsm_*.s + ovl_island_410b4558.s;
 * instruction counts 68/177/52 + 121, all real bodies). Callers are the
 * Tier-1 gsm_decode cluster (overlay/audio/gsm_param_subframe_decode.c:
 * 19,38-39 declarations; :74-75,135-136 call sites). The Factor5
 * "island" trick (bltzal $0 + PC-relative addiu) reads two ROM tables:
 *   - LPC weights s8[8] @0x410b449c = {c7 d7 e3 e7 f1 f3 f5 f7}
 *     (ELF .ovl.text bytes; link 0x410b43c8 + 0xD4)
 *   - synthesis gains u16[4] @0x410b4558 = {0x0ccd,0x2ccd,0x5333,0x7fff}
 *     (link 0x410b44d4 + 0x84; the same bytes decode as the island's
 *     jal/.word -- data table overlapping code, read as data here)
 * Subframe variant entries verified by address counting from the .s:
 * sf0->0x410b491c, sf1->0x410b4934, sf2->0x410b4944, sf3->0x410b4960
 * (links 0x478c/0x47b0/0x47d4/0x47f8 + 0x190/0x184/0x170/0x164).
 * All mults are MIPS mflo (low 32); emulate via uint32 products.
 * Host-only spot checks prove the weight/clip/shift recurrences on
 * known vectors (see ws1Audio FINDINGS). */

#include <stdarg.h>
#include <stdlib.h>

static int32_t pc_gsm_mulhi15(int32_t a, int32_t b)
{
    uint32_t p = (uint32_t)a * (uint32_t)b;
    return (int32_t)(p + 0x4000u) >> 15;
}
static int16_t pc_gsm_lh(const uint8_t *b, unsigned off)
{
    int16_t v;
    memcpy(&v, b + off, 2);
    return v;
}
static void pc_gsm_sh(uint8_t *b, unsigned off, int16_t v)
{
    memcpy(b + off, &v, 2);
}

/* gsm_lpc_weighting_filter(xmaxc, Mc, xMcr[13], erp[40]) -- ASM
 * gsm_lpc_weighting_filter.s: $4=xmaxc,#5=Mc,$6=xMcr,$7=erp. */
void gsm_lpc_weighting_filter(int16_t xmaxc, int16_t Mc, int16_t *xMcr,
                              void *erpv)
{
    static const int8_t wt[8] = {
        (int8_t)0xc7, (int8_t)0xd7, (int8_t)0xe3, (int8_t)0xe7,
        (int8_t)0xf1, (int8_t)0xf3, (int8_t)0xf5, (int8_t)0xf7};
    int32_t shift, w9, coef, i;
    int16_t *erp = (int16_t *)erpv;
    if ((int32_t)xmaxc - 7 > 0) {
        shift = ((int32_t)xmaxc - 8) >> 3;
        w9 = (int32_t)xmaxc & 7;
    } else {
        int32_t t = (xmaxc >= 0 && xmaxc <= 7) ? wt[xmaxc] : wt[0];
        shift = t >> 4;
        w9 = t & 7;
    }
    coef = (w9 << 11) + 0x47FF;
    {
        int32_t sh10 = 6 - shift;
        uint32_t round1 = 1u << ((uint32_t)(sh10 - 1) & 31u);
        for (i = 0; i < 13; i++) {
            int32_t v = (int32_t)xMcr[i];
            v = (int32_t)(((uint32_t)v << 13) - 0x7000u);
            v = pc_gsm_mulhi15(v, coef);
            v = (int32_t)((uint32_t)v + round1);
            v >>= (sh10 & 31);
            xMcr[i] = (int16_t)v;
        }
    }
    for (i = 0; i < 40; i++)
        erp[i] = 0;
    for (i = 0; i < 13; i++)
        erp[Mc + 3 * i] = xMcr[i];
}

/* gsm_synthesis_filter_add(S, Ncr, bcr, erp[40]) -- ASM
 * gsm_synthesis_filter_add.s: $4=S,$5=Ncr,$6=bcr,$7=erp. */
void gsm_synthesis_filter_add(void *Sv, int16_t Ncr, int16_t bcr, void *erpv)
{
    static const uint16_t gain_tab[4] = {0x0ccd, 0x2ccd, 0x5333, 0x7fff};
    uint8_t *S = (uint8_t *)Sv;
    int16_t *erp = (int16_t *)erpv;
    int32_t k = pc_gsm_lh(S, 0x166);
    int32_t gain, i;
    if (Ncr >= 0x28 && Ncr <= 0x78)
        k = Ncr;
    pc_gsm_sh(S, 0x166, (int16_t)k);
    gain = (bcr >= 0 && bcr < 4) ? gain_tab[bcr] : gain_tab[0];
    for (i = 0; i < 120; i++) {
        uint16_t v;
        memcpy(&v, S + 0x50 + (size_t)i * 2u, 2);
        memcpy(S + (size_t)i * 2u, &v, 2);
    }
    for (i = 0; i < 40; i++) {
        int32_t idx = 120 - k + i;
        int32_t v = pc_gsm_mulhi15(pc_gsm_lh(S, (unsigned)idx * 2u), gain);
        v += erp[i];
        pc_gsm_sh(S, 0xF0u + (unsigned)i * 2u, (int16_t)v);
    }
}

/* Subframe synthesis variants (ASM .L_410b491c/4934/4944 + common clip
 * .L_410b4960): (a,b) -> clipped u16 packing value. */
static uint16_t pc_gsm_clip(int32_t x)
{
    int32_t neg = 0, t, y;
    if (x < 0) {
        neg = 1;
        x = -x;
    }
    if (x < 0x2B33)
        t = x << 1;
    else if (x < 0x4E66)
        t = x + 0x2B33;
    else
        t = (x >> 2) + 0x6600;
    y = (t - 0x7FFF <= 0) ? t : 0x7FFF;
    if (neg)
        y = -y;
    return (uint16_t)y;
}
typedef enum GsmSubframeBlend {
    GSM_BLEND_SF0 = 0,
    GSM_BLEND_SF1 = 1,
    GSM_BLEND_SF2 = 2,
    GSM_BLEND_SF3 = 3
} GsmSubframeBlend;

static uint16_t pc_gsm_variant(GsmSubframeBlend which, int32_t a, int32_t b)
{
    switch (which) {
    case GSM_BLEND_SF0: /* 491c: a=(a>>2)+(b>>1)+((b>>1)>>1) */
        a >>= 2;
        b >>= 1;
        a += b;
        b >>= 1;
        a += b;
        break;
    case GSM_BLEND_SF1: /* 4934: a=(a>>1)+(b>>1) */
        a >>= 1;
        b >>= 1;
        a += b;
        break;
    case GSM_BLEND_SF2: /* 4944: a=(a>>1)+((a>>1)+(b>>2)) */
        a >>= 1;
        b >>= 2;
        b += a;
        a >>= 1;
        a += b;
        break;
    default: /* GSM_BLEND_SF3: clip only */
        break;
    }
    return pc_gsm_clip(a);
}

/* gsm_subframe_synthesis_decode(S, srcWord, dstWord) -- ASM
 * gsm_subframe_synthesis_decode.s ($4=S,$5=src,$6=dst) + inner synthesis
 * func_410b4560 (ovl_island_410b4558.s glabel_mid). State: s32x8 @S+0x140
 * (persisted), s16 @S+0x164 (nrp, in/out), coefficient arrays @S+0x168/
 * 0x178 selected by s16 @S+0x188. */
void gsm_subframe_synthesis_decode(void *Sv, int32_t srcWord, int32_t dstWord)
{
    static const unsigned off_bytes[4] = {0x00, 0x1A, 0x36, 0x50};
    static const int32_t cnt_m11[4] = {0xC, 0xD, 0xC, 0x77};
    uint8_t *S = (uint8_t *)Sv;
    int16_t *src = (int16_t *)(uintptr_t)(uint32_t)srcWord;
    int16_t *dst = (int16_t *)(uintptr_t)(uint32_t)dstWord;
    int32_t st[8];
    int32_t nrp7 = pc_gsm_lh(S, 0x164);
    int sf;
    for (sf = 0; sf < 8; sf++)
        memcpy(&st[sf], S + 0x140 + (size_t)sf * 4u, 4);
    for (sf = 0; sf < 4; sf++) {
        /* helper .L_410b4878: 8 variant-weighted coeffs packed */
        const uint8_t *arrA = S + 0x168, *arrB = S + 0x178;
        uint16_t packed[8];
        int32_t c[8];
        int i;
        if (pc_gsm_lh(S, 0x188) != 0) {
            const uint8_t *tmp = arrA;
            arrA = arrB;
            arrB = tmp;
        }
        for (i = 0; i < 8; i++)
            packed[i] = pc_gsm_variant(sf, pc_gsm_lh(arrA, (unsigned)i * 2u),
                                       pc_gsm_lh(arrB, (unsigned)i * 2u));
        /* tap order in glabel_mid_410b4560: t9={v6,v7}, t8={v4,v5},
         * t7={v2,v3}, t6={v0,v1}; evaluated from v7 down to v0 against
         * s7 down to s0, updating s[k+1] = mulhi15(v[k], x) + s[k] for k=6..0. */
        for (i = 0; i < 8; i++)
            c[i] = (int16_t)packed[i];
        /* func_410b4560: $11+1 samples; $9=src+sf_off, $8=dst+sf_off */
        {
            int32_t nrep = cnt_m11[sf] + 1;
            int32_t si;
            int16_t *sp = src + off_bytes[sf] / 2u;
            int16_t *dp = dst + off_bytes[sf] / 2u;
            for (si = 0; si < nrep; si++) {
                int32_t x = *sp++;
                int ti;
                for (ti = 7; ti >= 0; ti--) {
                    int32_t t = c[ti];
                    x -= pc_gsm_mulhi15(st[ti], t);
                    if (ti < 7)
                        st[ti + 1] = pc_gsm_mulhi15(t, x) + st[ti];
                }
                st[0] = x;
                nrp7 = x + pc_gsm_mulhi15(0x6E14, nrp7);
                {
                    int32_t scaled = (int32_t)((uint32_t)nrp7 << 1);
                    int32_t tt = ((scaled >> 15) + 1) >> 1;
                    int32_t outv;
                    if (tt == 0)
                        outv = scaled & 0xFFF8;
                    else if (tt < 0)
                        outv = (-32768) & 0xFFF8;
                    else
                        outv = 0x7FFF & 0xFFF8;
                    *dp++ = (int16_t)outv;
                }
            }
        }
    }
    for (sf = 0; sf < 8; sf++)
        memcpy(S + 0x140 + (size_t)sf * 4u, &st[sf], 4);
    pc_gsm_sh(S, 0x164, (int16_t)nrp7);
}

/* fmt_vsnprintf -- _Printf engine behind guest sprintf (fn_aliases.ld:
 * _Printf = fmt_vsnprintf). The only guest caller in the matched corpus
 * is libultra/libc/sprintf.c:570 (excluded TU; host libc sprintf serves
 * the port), so no MIPS-ABI va_list caller exists in this build
 * (census: grep _Printf( over decomp/src/ = sprintf.c only). Semantics:
 * format with host vsnprintf into a bounded buffer and push through the
 * caller's outputfn (proutSprintf law: append at arg, return arg+len;
 * 0/length accounting per xprintf.c _Printf). */
int fmt_vsnprintf(void *(*pfn)(void *, const char *, size_t), void *arg,
                  const char *fmt, va_list ap)
{
    char buf[8192];
    int n = vsnprintf(buf, sizeof(buf), fmt, ap);
    size_t len;
    if (n < 0)
        return 0;
    len = (size_t)n < sizeof(buf) ? (size_t)n : sizeof(buf) - 1;
    if (pfn == NULL)
        return n;
    if (pfn(arg, buf, len) == NULL)
        return (int)len;
    return (int)len;
}

/* --- weak zero stubs for closure symbols without store bodies --- */

/* cog_program_step is now implemented natively in pc_hle_cog_vm.c. */

/* [pcWinDeploy] On WIN32/PE the weak definitions come out renamed
 * (.weak.<name>.vec3_cross_product clones, weak-undefined primary), so
 * fn_aliases.ld assignments (_Printf = fmt_vsnprintf) cannot resolve.
 * No matched C defines these four symbols (census: this TU is the only
 * definition site), so strong definitions lose nothing on WIN32. */
#ifdef _WIN32
#define IJIM_CLOSURE_STUB_ATTR
#else
#define IJIM_CLOSURE_STUB_ATTR __attribute__((weak))
#endif
#define PC_CLOSURE_STUB(name)                                                  \
    IJIM_CLOSURE_STUB_ATTR long name(void)                                     \
    {                                                                          \
        static int warned;                                                     \
        if (!warned) {                                                         \
            warned = 1;                                                        \
            fprintf(stderr,                                                    \
                    "[pc_hle_closure] WARNING stub called: %s "                \
                    "(no store body; returning 0) TODO-HLE-CLOSURE\n", #name); \
        }                                                                      \
        return 0;                                                              \
    }

/* [ws1Audio] fmt_vsnprintf + the three GSM tails above are now real
 * bodies (no matched-C definition exists, so strong definitions lose
 * nothing; the WIN32 weak-clone hazard that forced stub attributes no
 * longer applies to these four). */
/* All other retail symbols (level_shadow_ctx_build, mesh_entry_vertex_load,
 * sithActor_DamageActor, sithCollision_ThingCollisionHandler,
 * sithIntersect_IsSphereInSector, etc.) are compiled directly from
 * decomp/src/ into libmatched_game.a. */

/* Inert 64DD Leo disk-drive interrupt stubs: libultra/io/leointerrupt.c is
 * excluded on 64-bit PC because its raw 32-bit OSThread/OSMesg pointer walks
 * are N64-only and no 64DD disk hardware exists on PC. */
int32_t __osLeoInterrupt(void) { return 0; }
void __osLeoAbnormalResume(void) {}
void __osLeoResume(void) {}
