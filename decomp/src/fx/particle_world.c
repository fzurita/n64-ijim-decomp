/* MATCHING TIER-1 GROUP TU (14 fns): lighting_entry_pool_init + pos_color_node_list_build + particle_world_cell_append_from_emitter + pulsed_glow_entry_emit + velocity_glow_trail_emit + ambient_particle_orbit_emit_pump + entry_light_blend_update + proximity_particle_emit_slot_sweep + entry_sphere_overlap_test + lighting_pool_cursor_reset + nearest_entry_pos_query + glow_pos_color_entry_append + entry_pool_light_shadow_update + entry_ptr_slot_claim_register
   union 0x410110b0..0x4101362c (9596 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_ui_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): lighting_entry_pool_init --- */
extern void *heap_alloc(u32, u32);
extern void mem_zero_dcache(void *, s32);

extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern float float_fmod_wrap(f32, f32);
extern void rot_matrix_angle_fill(void *, f32);
extern s32 rand_next();
extern void math_scalar_util_4();
extern f32 math_sin(f32);
extern u32 world_ptr;
extern Rs3dColorScale particle_color_scale_table[];
extern Rs3dColorScale rs3d_lo_color_scale_color[];
extern f32 time_accum_f;
extern f32 dt_accum_f;
extern f32 frame_dt;
extern f32 math_ease_in_out_quad(f32 x);
extern void thing_shadow_update(s32, void *);
extern f32 vec3_length();
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern void sincos_rotate_buffer_scaled(s32 scalar_operand, f32 aux_operand);
extern F5_PTR_CELL(F5Vec3f) motion_cull_ctx_pp;
extern f32 vec3_normalize(void *);
extern void read_authoritative_position(void *arg0);
extern s32 is_world_sphere_in_view_frustum(void *arg0, f32 arg1);

Rs3dLightingPoolObj *lighting_entry_pool_init(u32 poolEntryCount) {
    Rs3dLightingPoolObj *obj = (Rs3dLightingPoolObj *)heap_alloc(0xF18, 0);
    u32 i;
    s32 sz;
    mem_zero_dcache(obj, 0xF18);
    for (i = 0; i < 23; i++) {
        obj->bytes220[i][4] = 5;
    }
    obj->ambient_flag = 0;
    obj->ambient_r = 1.0f;
    obj->ambient_g = 1.0f;
    obj->ambient_b = 1.0f;
    sz = poolEntryCount * 0x194;
    obj->out_recs = (u32)(Rs3dLightPoolInitNode *)heap_alloc(sz, 0);
    mem_zero_dcache(F5_PTR(Rs3dLightPoolInitNode, obj->out_recs), sz);
    obj->entry_ptrs = (u32)heap_alloc(poolEntryCount * 4, 0);
    obj->count95A = poolEntryCount;
    for (i = 0; i < poolEntryCount; i++) {
        Rs3dLightPoolInitNode *s = &F5_PTR(Rs3dLightPoolInitNode, obj->out_recs)[i];
        u32 j;
        s->next = (u32)((Rs3dLightPoolInitNode *)s->next_node_buf);
        s->mode = 0;
        s->dir_light_type = 1;
        s->ambient_r = 0;
        s->ambient_g = 0;
        s->ambient_b = 0;
        s->dir_color_r = 1.0f;
        s->dir_color_g = 0;
        s->dir_color_b = 0;
        s->dir_x = 0.3f;
        s->dir_y = 0.3f;
        s->dir_z = 0.9f;
        for (j = 0; j < 3; j++) {
            ((s8 *)s)[0xA4 + j * 0x50] = 1;
        }
    }
    return obj;
}
/* --- member 1: pos_color_node_list_build --- */
typedef union ParticlePosNodeUnion {
    Rs3dLightPoolDstNode n;
    u32 raw[0x50/4];
} ParticlePosNodeUnion;
typedef union ParticlePosElemUnion {
    Rs3dLightPoolSrcElem e;
    u32 raw[0x14/4];
} ParticlePosElemUnion;

F5_PTR_CELL(Rs3dLightPoolDstNode) *pos_color_node_list_build(LightPoolListCtx *nodeListObjPtr) {
    s16 n = nodeListObjPtr->count;
    u32 lastNodeIdx;
    if (n != 0) {
        f32 sc = F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * F5_INV_FX8_F;
        s32 i;
        for (i = 0; i < nodeListObjPtr->count; i++) {
            ParticlePosElemUnion *src = (ParticlePosElemUnion *)&nodeListObjPtr->src[i];
            ParticlePosNodeUnion *dst = (ParticlePosNodeUnion *)&nodeListObjPtr->nodes[i];
            dst->n.next = (u32)(dst + 1);
            dst->n.x = src->e.x;
            dst->n.y = src->e.y;
            dst->n.z = src->e.z;
            dst->n.radius = src->e.radius;
            dst->n.r = sc * ((f32)src->e.c[0]);
            dst->n.g = sc * ((f32)src->e.c[1]);
            dst->n.b = (f32)src->e.c[2];
            dst->n.b = sc * dst->n.b;
        }
        nodeListObjPtr->dst_head = (u32)nodeListObjPtr->nodes;
        lastNodeIdx = (u32)(i - 1);
        nodeListObjPtr->nodes[lastNodeIdx].next = 0;
    } else {
        nodeListObjPtr->dst_head = 0;
    }
    nodeListObjPtr->built_count = nodeListObjPtr->count;
    return (F5_PTR_CELL(Rs3dLightPoolDstNode) *)&nodeListObjPtr->dst_head;
}

/* --- member 2: particle_world_cell_append_from_emitter --- */


void particle_world_cell_append_from_emitter(Rs3dLightingPoolSlot *pEmitterSrc, f32 sizeScaleFloat) {
    JpegOpenCfg rgb_buf;
    SithVec3Padded emitterOffsetVec;
    f32 emitterRotMtx[16];
    F5Vec3f *pEmitPos;
    Rs3dEmitCfg *em;
    f32 packedFracFloat;
    f32 colorPulseFloat;
    f32 baseRadius;
    s32 colorTableIdx;
    u16 packedWordU16;
    u8 type;
    WorldGlowCtx *list;
    s32 cnt;

    pEmitPos = &pEmitterSrc->pos[0];
    packedWordU16 = pEmitterSrc->packed_params;
    em = (Rs3dEmitCfg *)pEmitterSrc->emit_cfg_buf;
    type = em->type;
    packedFracFloat = (f32)(packedWordU16 & 0x7F) / 127.0f;
    colorTableIdx = packedWordU16 & 3;
    switch (type) {
    case WORLD_GLOW_BLUE_PULSE:
        colorPulseFloat = (math_sin(time_accum_f + (f32)colorTableIdx) * 0.25f) + 0.5f;
        rgb_buf.w = rgb_buf.h = (u8)(u32)(colorPulseFloat * 72.0f);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * 192.0f);
        baseRadius = 0.4f;
        break;
    case WORLD_GLOW_FLICKER_PULSE:
        colorPulseFloat = float_fmod_wrap(time_accum_f * 0.3f * (packedFracFloat + 0.5f), 2.0f);
        colorPulseFloat = (colorPulseFloat > 1.0f) ? (2.0f - colorPulseFloat) : colorPulseFloat;
        colorPulseFloat = (colorPulseFloat * 0.9f) + ((f32)rand_next() * F5_INV_FX15_F * 0.1f);
        colorPulseFloat = (colorPulseFloat * 135.0f) + 120.0f;
        rgb_buf.w = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].r);
        rgb_buf.h = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].g);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].b);
        baseRadius = 0.45f;
        break;
    case WORLD_GLOW_DYNAMIC_FLICKER:
        colorPulseFloat = (f32)(pEmitterSrc->color_pulse_q10) * 0.002f;
        colorPulseFloat = (colorPulseFloat < 0.0f) ? 0.0f : ((colorPulseFloat > 1.0f) ? 1.0f : colorPulseFloat);
        colorPulseFloat = ((colorPulseFloat * 0.7f) + ((f32)rand_next() * F5_INV_FX15_F * 0.3f)) * 255.0f;
        rgb_buf.w = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].r);
        rgb_buf.h = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].g);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * particle_color_scale_table[colorTableIdx].b);
        baseRadius = 0.5f;
        break;
    case WORLD_GLOW_ORBIT_FLASH:
        colorPulseFloat = ((f32)rand_next() * 3.051e-05f * 0.2f) + 0.8f;
        rgb_buf.w = (u8)(u32)(colorPulseFloat * 255.0f);
        rgb_buf.h = (u8)(u32)(colorPulseFloat * 240.0f);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * 220.0f);
        emitterOffsetVec.x = 0.3f;
        emitterOffsetVec.y = 0.0f;
        emitterOffsetVec.z = 0.0f;
        rot_matrix_angle_fill(emitterRotMtx, time_accum_f * 200.0f);
        math_scalar_util_4(emitterRotMtx, &emitterOffsetVec, &emitterOffsetVec);
        emitterOffsetVec.x += pEmitPos->x;
        emitterOffsetVec.y += pEmitPos->y;
        emitterOffsetVec.z += pEmitPos->z;
        baseRadius = 0.65f;
        pEmitPos = (F5Vec3f *)&emitterOffsetVec;
        break;
    case WORLD_GLOW_TORCH_FLICKER:
        colorPulseFloat = float_fmod_wrap(time_accum_f * 0.3f * (packedFracFloat + 0.5f), 2.0f);
        colorPulseFloat = (colorPulseFloat > 1.0f) ? (2.0f - colorPulseFloat) : colorPulseFloat;
        if (colorTableIdx != 0) {
            colorPulseFloat = (colorPulseFloat * 0.9f) + ((f32)rand_next() * F5_INV_FX15_F * 0.1f);
        } else {
            colorPulseFloat = (colorPulseFloat * 0.2f) + ((f32)rand_next() * F5_INV_FX15_F * 0.8f);
        }
        colorPulseFloat = (colorPulseFloat * 135.0f) + 120.0f;
        rgb_buf.w = (u8)(u32)(colorPulseFloat * rs3d_lo_color_scale_color[colorTableIdx].r);
        rgb_buf.h = (u8)(u32)(colorPulseFloat * rs3d_lo_color_scale_color[colorTableIdx].g);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * rs3d_lo_color_scale_color[colorTableIdx].b);
        baseRadius = 0.55f;
        break;
    case WORLD_GLOW_EMBER_PULSE:
        colorPulseFloat = (math_sin(time_accum_f * 1.5f) * 0.25f) + 0.5f;
        rgb_buf.w = (u8)(u32)(colorPulseFloat * 255.0f);
        rgb_buf.h = (u8)(u32)(colorPulseFloat * 88.0f);
        rgb_buf.mode = (u8)(u32)(colorPulseFloat * 24.0f);
        baseRadius = 0.5f;
        emitterOffsetVec.x = pEmitPos->x;
        emitterOffsetVec.y = pEmitPos->y;
        emitterOffsetVec.z = pEmitPos->z - 0.25f;
        pEmitPos = (F5Vec3f *)&emitterOffsetVec;
        break;
    default:
        if (em->radius < 0.01f) {
            return;
        }
        {
            f32 sz = em->radius * sizeScaleFloat;
            Rs3dEmitterRgbU8 *rp = &em->rgb;
            list = F5_PTR(WorldGlowCtx, ((WorldCtx *)world_ptr)->glow_sub);
            cnt = list->count;
            if (cnt < 0x17) {
                if (sz >= 0.01f) {
                    if ((rp->r != 0) || (rp->g != 0) || (rp->b != 0)) {
                        WorldGlowEntry *it = ((WorldGlowEntry *)&list->items[cnt]);
                        it->pos = *pEmitPos;
                        it->col.rgb_u8 = *(F5ColorRGB *)rp;
                        it->rad = sz;
                        list->count++;
                    }
                }
            }
        }
        return;
    }

    {
        f32 sz = baseRadius * sizeScaleFloat;
        Rs3dEmitterRgbU8 *rp = ((Rs3dEmitterRgbU8 *)&rgb_buf.w);
        list = F5_PTR(WorldGlowCtx, ((WorldCtx *)world_ptr)->glow_sub);
        cnt = list->count;
        if (cnt < 0x17) {
            if (sz >= 0.01f) {
                if ((rp->r != 0) || (rp->g != 0) || (rp->b != 0)) {
                    WorldGlowEntry *it = ((WorldGlowEntry *)&list->items[cnt]);
                    it->pos = *pEmitPos;
                    it->col.rgb_u8 = *(F5ColorRGB *)rp;
                    it->rad = sz;
                    list->count++;
                }
            }
        }
    }
}
/* --- member 3: pulsed_glow_entry_emit --- */


void pulsed_glow_entry_emit(WorldGlowCtx *pGlowEntry) {
    f32 cap;
    f32 tmp;
    f32 t;

    if (pGlowEntry->pulse_active != 0) {
        cap = dt_accum_f * 1.25f;
    } else {
        cap = 2.5f;
    }

    if (pGlowEntry->mode_code_u8 == 0) {
        if (((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr) == 0) {
            return;
        }
        pGlowEntry->mode_code_u8 = 1;
        pGlowEntry->glow_entry = (f32)F5_PTR(struct Rs3dPulsedGlowKeySub, ((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr)->intensity_ptr)->intensity_q8 * F5_INV_FX8_F * 2.35f;
        pGlowEntry->glow_entry = (pGlowEntry->glow_entry < 1.0f) ? 1.0f : ((pGlowEntry->glow_entry > cap) ? cap : pGlowEntry->glow_entry);
        pGlowEntry->rgb[1] = rand_next() | 0xC0;
        pGlowEntry->rgb[2] = (rand_next() & 0x1F) - 0x60;
    } else {
        if (((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr) == 0) {
            pGlowEntry->mode_code_u8 = 0;
            return;
        }
    }

    pGlowEntry->glow_fade_t += frame_dt * 5.0f;
    if (pGlowEntry->glow_fade_t > 1.0f) {
        pGlowEntry->glow_fade_t = 1.0f;
    }

    t = float_fmod_wrap(time_accum_f * 0.19f, 2.0f);
    t = math_ease_in_out_quad((t > 1.0f) ? (2.0f - t) : t);
    t = t * 0.7f + (f32)(s32)rand_next() * 3.0517578e-05f * 0.3f;
    pGlowEntry->rgb[0] = (u8)(t * 90.0f + 165.0f);

    if (pGlowEntry->pulse_active != 0) {
        SithActorCombatState *sub = &((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr)->sith_thing_sub104_rs3d_lo_sub104;
        f32 s = math_sin(time_accum_f * 1.6f) * 0.2f + 0.5f;
        pGlowEntry->rgb[0] = (u8)((f32)sub->color_bytes_view.b.b6 * s);
        pGlowEntry->rgb[1] = (u8)((f32)sub->color_bytes_view.b.b7 * s);
        pGlowEntry->rgb[2] = (u8)((f32)sub->timer_color_view.b.b8 * s);
    }

    tmp = (f32)F5_PTR(struct Rs3dPulsedGlowKeySub, ((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr)->intensity_ptr)->intensity_q8 * F5_INV_FX8_F;
    tmp *= 2.35f;
    if (tmp < 1.0f) {
        tmp = 1.0f;
    } else if (cap < tmp) {
        tmp = cap;
    }
    pGlowEntry->glow_entry += (tmp - pGlowEntry->glow_entry) * frame_dt * 1.2717f;
    {
        f32 val = pGlowEntry->glow_entry * 0.35f * pGlowEntry->glow_fade_t;
        s16 n = pGlowEntry->count;
        F5Vec3f *v = &((Rs3dPulsedGlowEmitterSub *)pGlowEntry->glow_emitter_ptr)->glow_pos;
        u8 *uc = pGlowEntry->rgb;
        if (n < 0x17) {
            if (val >= 0.01f) {
                if (uc[0] != 0 || uc[1] != 0 || uc[2] != 0) {
                    WorldGlowEntry *e = ((WorldGlowEntry *)&pGlowEntry->items[n]);
                    e->pos = *v;
                    e->col.rgb_u8 = *(F5ColorRGB *)uc;
                    e->rad = val;
                    pGlowEntry->count++;
                }
            }
        }
    }
}
/* --- member 4: velocity_glow_trail_emit --- */


void velocity_glow_trail_emit(WorldGlowCtx *ctx) {
    u8 c2[0x40];
    u8 c1[0x40];
    struct {
        F5Vec3f v;
        u8 pad[0x34];
    } trailPosHolder;
    SithThing *actor;
    f32 velScale;
    s32 active;
    f32 dt;
    f32 alpha;
    f32 size;

    actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
    velScale = 0.0f;
    if (actor->flags3U.flags3 & SITH_PF_MINECAR) {
        velScale = vec3_length(((F5Vec3f *)&actor->physVelX)) * 1.12f;
        velScale = (velScale < 0.0f) ? 0.0f : ((velScale > 1.0f) ? 1.0f : velScale);
        active = 1;
    } else {
        active = 0;
    }

    {
        f32 cur = ctx->trail_t;
        if (active == 0) {
            f32 neg_dt = -frame_dt;
            ctx->trail_t = cur + neg_dt;
        } else {
            ctx->trail_t = cur + frame_dt;
        }
    }
    ctx->trail_t = (ctx->trail_t < 0.0f) ? 0.0f : ((ctx->trail_t > 1.0f) ? 1.0f : ctx->trail_t);

    if (!(ctx->trail_t <= 0.0f)) {
        u32 val;
        u32 val2;

        trailPosHolder.v.x = 0.0f;
        trailPosHolder.v.y = 0.45f;
        trailPosHolder.v.z = 0.03f;
        math_scalar_util_4(((u8 *)&actor->orient), &trailPosHolder.v, &trailPosHolder.v);
        trailPosHolder.v.x += actor->pos.x;
        trailPosHolder.v.y += actor->pos.y;
        trailPosHolder.v.z += actor->pos.z;

        val = (u32)(((velScale * 0.5f) + 0.5f) * 255.0f * ctx->trail_t);
        c1[2] = val;
        c1[1] = val;
        c1[0] = val;

        size = (velScale * 0.4f) + 0.1f;
        if (velScale > 0.85f) {
            size *= ((f32)rand_next() * 0.00003051f * 0.05f) + 0.95f;
        }

        if (active != 0) {
            ctx->pos1.x = trailPosHolder.v.x;
            ctx->pos1.y = trailPosHolder.v.y;
            ctx->pos1.z = trailPosHolder.v.z;
        } else {
            trailPosHolder.v.x = ctx->pos1.x;
            trailPosHolder.v.y = ctx->pos1.y;
            trailPosHolder.v.z = ctx->pos1.z;
        }

        {
            s16 cnt = ctx->count;
            if (cnt < 0x17) {
                if (size >= 0.01f && (c1[0] != 0 || c1[1] != 0 || c1[2] != 0)) {
                    WorldGlowEntry *e = ((WorldGlowEntry *)&ctx->items[cnt]);
                e->pos = trailPosHolder.v;
                e->col.rgb_u8 = *(F5ColorRGB *)c1;
                e->rad = size;
                    ctx->count++;
                }
            }
        }

        trailPosHolder.v.x = 0.045f;
        trailPosHolder.v.y = -0.08f;
        trailPosHolder.v.z = 0.03f;
        math_scalar_util_4(((u8 *)&actor->orient), &trailPosHolder.v, &trailPosHolder.v);
        trailPosHolder.v.x += actor->pos.x;
        trailPosHolder.v.y += actor->pos.y;
        trailPosHolder.v.z += actor->pos.z;

        c2[0] = (u32)(ctx->trail_t * 255.0f);
        val2 = (u32)(velScale * 128.0f * ctx->trail_t);
        c2[2] = val2;
        c2[1] = val2;

        size = (velScale * 0.13f) + 0.03f;
        if (velScale > 0.82f) {
            size *= ((f32)rand_next() * 0.00003051f * 0.15f) + 0.85f;
        }

        if (active != 0) {
            ctx->pos2.x = trailPosHolder.v.x;
            ctx->pos2.y = trailPosHolder.v.y;
            ctx->pos2.z = trailPosHolder.v.z;
        } else {
            trailPosHolder.v.x = ctx->pos2.x;
            trailPosHolder.v.y = ctx->pos2.y;
            trailPosHolder.v.z = ctx->pos2.z;
        }

        {
            s16 cnt = ctx->count;
            u8 *p = c2;
            if (cnt < 0x17) {
                if (size >= 0.01f && (p[0] != 0 || p[1] != 0 || p[2] != 0)) {
                    WorldGlowEntry *e = ((WorldGlowEntry *)&ctx->items[cnt]);
                    e->pos = trailPosHolder.v;
                    e->col.rgb_u8 = *(F5ColorRGB *)p;
                    e->rad = size;
                    ctx->count++;
                }
            }
        }
    }
}

/* --- member 5: ambient_particle_orbit_emit_pump --- */


void ambient_particle_orbit_emit_pump(void)
{
  JpegOpenCfg rgb_buf;
  Rs3dOrbitEmitVecPad pos;
  f32 mat[16];
  u32 i;
  WorldGlowCtx **ppParticleObj;
  for (i = 0; i < 6; i++)
  {
    f32 r = (math_sin(time_accum_f) * 0.35f) + 0.8f;
    f32 alpha;
    WorldCtx *world;
    WorldGlowCtx *obj;
    s16 idx;
    u8 *rgb;
    pos.v.f.y = 0.0f;
    pos.v.f.z = 0.0f;
    pos.v.f.x = r;
    rot_matrix_angle_fill(mat, (time_accum_f * 60.0f) + (((f32) i) * 60.0f));
    sincos_rotate_buffer_scaled((s32) mat, ((f32) i) * 45.0f);
    math_scalar_util_4((s32) mat, (s32) (&pos), (s32) (&pos));
    pos.v.f.x += F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x;
    pos.v.f.y = pos.v.f.y + F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y;
    pos.v.f.z += F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z;
    rgb_buf.w = 0;
    rgb_buf.h = (u32) (200.0f - (((f32) i) * 30.0f));
    rgb_buf.mode = 0xC8;
    world = (WorldCtx *)world_ptr;
    alpha = ((math_sin(time_accum_f * ((((f32) i) * 0.1f) + 1.0f)) * 0.1f) + 0.9f) * 0.525f;
    obj = F5_PTR(WorldGlowCtx, world->glow_sub);
    idx = obj->count;
    rgb = ((u8 *)&rgb_buf.w);
    if (idx < 0x17)
    {
      if ((alpha >= 0.01f) && (((rgb_buf.w != 0) || (rgb[1] != 0)) || (rgb[2] != 0)))
      {
        WorldGlowEntry *entry = &obj->items[idx];
        entry->pos = *((F5Vec3f *) (&pos.v.w));
        entry->col.rgb_u8 = *(F5ColorRGB *)rgb;
        entry->rad = alpha;
        ppParticleObj = &obj;
        (*ppParticleObj)->count += 1;
      }
    }
  }

}

/* --- member 6: entry_light_blend_update --- */


void entry_light_blend_update(WorldGlowCtx *pEntryTables, s32 entryIdxWord)
{
  struct {
      F5Vec3f v;
      u8 pad[0x34];
  } srcPosVec;
  struct {
      F5Vec3f v;
      u8 pad[0x34];
  } deltaVec;
  F5Vec3fPadded blendDeltaVec;
  struct {
      F5Vec3f v;
      u8 pad[0x34];
  } srcPosScaled;
  F5Vec3fPadded dstPosVec;
  LightBlendTarget *entry = F5_PTR_IDX_LOAD((u32)pEntryTables->entry_ptrs, entryIdxWord, LightBlendTarget);
  f32 r = entry->color_r * 0.003921568f;
  f32 g = entry->color_g * 0.003921568f;
  f32 b = entry->color_b * 0.003921568f;
  LightBlendOutRec *outRec = &F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord];
  float dist_scale;
  Rs3dLightBlendRec *lightBlendRec;
  f32 dt;
  u32 fp;
  f32 valF;
  u32 val;
  f32 dist;
  f32 one = 1.0f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->ambient_rgb.x = r * 0.35f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->ambient_rgb.y = g * 0.35f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->dir_light_rgb.x = r * 0.65f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->ambient_rgb.z = b * 0.35f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->dir_light_rgb.y = g * 0.65f;
  (&F5_PTR(LightBlendOutRec, pEntryTables->out_recs)[entryIdxWord])->dir_light_rgb.z = b * 0.65f;
  dstPosVec.x = entry->dst_pos_vec_x.x;
  dstPosVec.y = entry->dst_pos_vec_x.y;
  dstPosVec.z = entry->dst_pos_vec_x.z;
  lightBlendRec = F5_PTR(Rs3dLightBlendRec, entry->light_blend_rec_ptr);
  if (lightBlendRec->flags_u16 & 0x400)
  {
    srcPosScaled.v.x = lightBlendRec->sp_d_x * F5_INV_FX8_F;
    srcPosScaled.v.y = lightBlendRec->sp_d_y * F5_INV_FX8_F;
    srcPosScaled.v.z = lightBlendRec->sp_d_z * F5_INV_FX8_F;
    deltaVec.v.x = srcPosScaled.v.x - dstPosVec.x;
    deltaVec.v.y = srcPosScaled.v.y - dstPosVec.y;
    deltaVec.v.z = srcPosScaled.v.z - dstPosVec.z;
    outRec->src_pos_vec_f5_vec3f = srcPosScaled.v;
    outRec->dir_light_mode = 0;
  }
  else
  {
    srcPosVec.v.x = lightBlendRec->src_pos_vec_x * F5_INV_FX8_F;
    srcPosVec.v.y = lightBlendRec->src_pos_vec_y * F5_INV_FX8_F;
    srcPosVec.v.z = lightBlendRec->src_pos_vec_z * F5_INV_FX8_F;
    deltaVec.v.x = srcPosVec.v.x - dstPosVec.x;
    deltaVec.v.y = srcPosVec.v.y - dstPosVec.y;
    deltaVec.v.z = 0.0f;
    vec3_normalize(&deltaVec.v);
    {
      deltaVec.v.z = one;
    }
    outRec->src_pos_vec_f5_vec3f = srcPosVec.v;
    outRec->dir_light_mode = 1;
  }
  vec3_normalize(&deltaVec.v);
  blendDeltaVec.x = deltaVec.v.x - outRec->blend_delta_vec_x.x;
  dt = frame_dt * 1.5f;
  blendDeltaVec.y = deltaVec.v.y - outRec->blend_delta_vec_x.y;
  blendDeltaVec.z = deltaVec.v.z - outRec->blend_delta_vec_x.z;
  blendDeltaVec.x = blendDeltaVec.x * dt;
  blendDeltaVec.y = blendDeltaVec.y * dt;
  blendDeltaVec.z = blendDeltaVec.z * dt;
  outRec->blend_delta_vec_x.x += blendDeltaVec.x;
  outRec->blend_delta_vec_x.y += blendDeltaVec.y;
  val = 0.0f;
  outRec->blend_delta_vec_x.z += blendDeltaVec.z;
  fp = 0;
  dist_scale = 0.2f;
  valF = val;
  val = 0;
  if (pEntryTables->id_s16 != 0)
  {
    LightBlendItem *item = ((struct Rs3dWorldGlowItemsView *)pEntryTables)->items;
    do
    {
      deltaVec.v.x = item->delta_vec_x.x - dstPosVec.x;
      deltaVec.v.y = item->delta_vec_x.y - dstPosVec.y;
      deltaVec.v.z = item->delta_vec_x.z - dstPosVec.z;
      dist = vec3_normalize(&deltaVec.v);
      if (!(dist > 0.8f))
      {
        f32 w = 1.0f;
        f32 max_w;
        if (!(dist < 0.25f))
        {
          w = 1.0f - ((dist - 0.25f) * 1.8181818f);
        }
        dist = w;
        if (valF < dist)
        {
          max_w = dist;
        }
        else
        {
          max_w = valF;
        }
        outRec->point_lights[val].next = &outRec->point_lights[val + 1];
        outRec->point_lights[val].identity_mat_arr = deltaVec.v;
        outRec->point_lights[val].light_rgb.x = ((struct Rs3dWorldGlowItemsView *)pEntryTables)->items[fp].entry_pos_vec.x * dist;
        outRec->point_lights[val].light_rgb.y = ((struct Rs3dWorldGlowItemsView *)pEntryTables)->items[fp].entry_pos_vec.y * dist;
        outRec->point_lights[val].light_rgb.z = ((struct Rs3dWorldGlowItemsView *)pEntryTables)->items[fp].entry_pos_vec.z * dist;
        valF = max_w;
        outRec->point_lights[val].light_pos = item->delta_vec_x;
        val++;
        if (val >= 3)
        {
          break;
        }
      }
      item++;
      fp++;
    }
    while (fp < ((u32) pEntryTables->id_s16));
  }
  if (val != 0)
  {
    outRec->point_lights_head = (u32)(&outRec->point_lights[0]);
  }
  else
  {
    outRec->point_lights_head = 0;
  }
  if (val != 0)
  {
    dist = 1.0f - (valF * dist_scale);
    outRec->point_lights[val - 1].next = 0;
    outRec->dir_light_rgb.x *= dist;
    outRec->dir_light_rgb.y *= dist;
    outRec->dir_light_rgb.z *= dist;
    outRec->ambient_rgb.x *= dist;
    outRec->ambient_rgb.y *= dist;
    outRec->ambient_rgb.z *= dist;
  }
  outRec->light_count = (s8) (val + 1);
}
/* --- member 7: proximity_particle_emit_slot_sweep --- */

void proximity_particle_emit_slot_sweep(Rs3dParticleWorldCtx *ctx) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    s32 i;
    Rs3dParticleSweepMask *mask_base;
    F5_PTR_CELL(Rs3dLightingPoolSlot) *slots;

    read_authoritative_position(&vecBuf0);
    i = 0;
    mask_base = &ctx->active_mask;
    slots = (F5_PTR_CELL(Rs3dLightingPoolSlot) *)(u32 *)(ctx->slots);
    do {
        F5_PTR_CELL(Rs3dLightingPoolSlot) *entry;
        Rs3dLightingPoolSlot *slot;
        u32 idx;
        f32 thresh;
        f32 lo;
        f32 dist;
        s32 cell;
        s32 cell_shr6;
        f32 dot;

        if ((mask_base->bits[i >> 5] & (1 << (i & 0x1F))) == 0) {
            goto next;
        }
        entry = &slots[i];
        slot = F5_PTR_LOAD(entry, Rs3dLightingPoolSlot);
        if ((slot->flags & 1) == 0) {
            goto deactivate;
        }
        if (slot->mode_code_u8 == 0) {
            goto deactivate;
        }
        idx = slot->cell_ptr;
        if (idx == 0) {
        deactivate:
            slot->flags &= ~0x4000;
            mask_base->bits[i >> 5] &= ~(1 << (i & 0x1F));
            goto next;
        }
        if ((slot->flags & 0x10) != 0) {
            goto next;
        }

        dot = vecBuf0.x * (slot->pos[0] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[0]) +
              vecBuf0.y * (slot->pos[1] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[1]) +
              vecBuf0.z * (slot->pos[2] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[2]);
        cell = (s32)idx - ((u32)((WorldCtx *)world_ptr)->cells);
        cell_shr6 = cell >> 6;
        if (dot < 0.0f) {
            thresh = 1.0f;
        } else if ((F5_PTR_GET(wp_ctx_ptr, WpCtx)->vis_sector_bits[cell >> 11] & (1 << (cell_shr6 & 0x1F))) != 0) {
            thresh = 4.5f;
        } else {
            if (is_world_sphere_in_view_frustum(slot->pos, slot->radius * 1.5f) == 0) {
                goto next;
            }
            thresh = 4.0f;
        }

        vecBuf1.x = slot->pos[0] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[0];
        vecBuf1.y = slot->pos[1] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[1];
        vecBuf1.z = slot->pos[2] - (F5_PTR_LOAD((&motion_cull_ctx_pp), f32))[2];
        lo = thresh - 0.5f;
        dist = vec3_length(&vecBuf1);
        if (dist < thresh) {
            f32 weight;
            if (lo < dist) {
                weight = 1.0f - ((dist - lo) + (dist - lo));
            } else {
                weight = 1.0f;
            }
            particle_world_cell_append_from_emitter(F5_PTR_LOAD(entry, Rs3dLightingPoolSlot), weight);
        }
    next:
        i++;
    } while (i < 0x60);
}
/* --- member 8: entry_sphere_overlap_test --- */

/* rodata_f32 0x3b800000=kEntrySphereOverlap_PosQ8ToFloat 0x3fc00000=kEntrySphereOverlap_RadiusScale (directive stripped: native .rodata verification) */


s32 entry_sphere_overlap_test(Rs3dParticleEmitBoundsObj *sphereCenterObjPtr)
{
  WorldGlowCtx *sub = F5_PTR(WorldGlowCtx, ((WorldCtx *)world_ptr)->glow_sub);
  u32 i = 0;
  while (i < (u32) sub->count)
  {
    f32 px = ((f32) sphereCenterObjPtr->center_x_q8) * F5_INV_FX8_F;
    f32 py = ((f32) sphereCenterObjPtr->center_y_q8) * F5_INV_FX8_F;
    f32 pz = ((f32) sphereCenterObjPtr->center_z_q8) * F5_INV_FX8_F;
    f32 r = (((f32) sphereCenterObjPtr->radius_q8) * F5_INV_FX8_F) * 1.5f;
    f32 r2 = r * r;
    WorldGlowEntry *e = ((WorldGlowEntry *)&sub->items[i]);
    F5Vec3f d;
    
    d.x = px - e->pos.x;
    d.y = py - e->pos.y;
    d.z = pz - e->pos.z;
    if ((((d.x * d.x) + (d.y * d.y)) + (d.z * d.z)) < (r2 + (e->rad * e->rad)))
    {
      return 1;
    }
    i++;
  }
  return 0;
}

/* --- member 9: lighting_pool_cursor_reset --- */

void lighting_pool_cursor_reset(u16 *record_base)

{
  *record_base = 0;
  record_base[0x4ac] = 0;
  return;
}

/* --- member 10: nearest_entry_pos_query --- */


f32 nearest_entry_pos_query(SithThing *queryObjPtr, F5Vec3f *outNearestPosPtr, f32 maxDistFloat) {
    Rs3dWorldGlowTable *sub = F5_PTR(Rs3dWorldGlowTable, ((WorldCtx *)world_ptr)->glow_sub);
    s32 best_idx = -1;
    f32 best_sq = 1e9f;
    s32 i;
    WorldGlowEntry *e = sub->entries;
    for (i = 0; i < sub->count; i++, e++) {
        F5Vec3f d;
        
        f32 sq;
        d.x = queryObjPtr->pos.x - e->pos.x;
        d.y = queryObjPtr->pos.y - e->pos.y;
        d.z = queryObjPtr->pos.z - e->pos.z;
        sq = d.x * d.x + d.y * d.y + d.z * d.z;
        if (sq < best_sq) {
            best_idx = i;
            best_sq = sq;
        }
    }
    if (best_idx != -1) {
        best_sq = sqrtf(best_sq);
        if (best_sq < maxDistFloat) {
            *outNearestPosPtr = sub->entries[best_idx].pos;
            return best_sq;
        }
    }
    return -1.0f;
}

/* --- member 11: glow_pos_color_entry_append --- */


void glow_pos_color_entry_append(WorldGlowCtx *pool, F5Vec3f *pos_in, f32 size_in, Rs3dColor *color_in) {
    s16 count = pool->count;
    if (count < 23) {
        if (size_in >= 0.01f) {
            if (color_in->r != 0 || color_in->g != 0 || color_in->b != 0) {
                WorldGlowEntry *new_entry = ((WorldGlowEntry *)&pool->items[count]);
                new_entry->pos = *pos_in;
                new_entry->col.rgb_u8 = *(F5ColorRGB *)color_in;
                new_entry->rad = size_in;
                pool->count++;
            }
        }
    }
}

/* --- member 12: entry_pool_light_shadow_update --- */
typedef struct EntryPoolShadowElem {
    u8 data[0x194];
} EntryPoolShadowElem;
typedef struct EntryPoolWorldRec {
    u8 pad0[0x950];
    F5Ptr32 shadows;
    F5Ptr32 chunks;
    u16 count;
} EntryPoolWorldRec;

void entry_pool_light_shadow_update(EntryPoolWorldRec *world_rec) {
    s32 i;
    for (i = 0; i < world_rec->count; i++) {
        SithThing *chunk_ptr;
        SithShadowNodeHdr *chunk_hdr;
        entry_light_blend_update(world_rec, i);
        chunk_ptr = F5_PTR_AT(SithThing, world_rec->chunks, i);
        chunk_hdr = F5_PTR(SithShadowNodeHdr, chunk_ptr->pShadowNodes);
        if (chunk_hdr != NULL && (chunk_hdr->flags & 8) != 0) {
            thing_shadow_update((s32)chunk_ptr, &F5_PTR(EntryPoolShadowElem, world_rec->shadows)[i]);
        }
    }
}

/* --- member 13: entry_ptr_slot_claim_register --- */


void entry_ptr_slot_claim_register(s32 unusedArg0, ParticleClaimItem *itemActorPtr) {
    WorldGlowCtx *sub = F5_PTR(WorldGlowCtx, ((WorldCtx *)world_ptr)->glow_sub);
    s32 i = 0;
    if (sub->bits[0] & 1) {
        do {
            i++;
            if (i >= 0x60) {
                return;
            }
        } while (sub->bits[i >> 5] & (1 << (i & 0x1F)));
    }
    if (i < 0x60) {
        F5_PTR_STORE(&sub->ptrs[i], ParticleClaimItem, itemActorPtr);
        itemActorPtr->flags |= 0x4000;
        sub->map[itemActorPtr->idx] = i;
        sub->bits[i >> 5] |= (1 << (i & 0x1F));
    }
}
