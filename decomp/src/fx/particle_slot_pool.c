/* MATCHING TIER-1 GROUP TU (8 fns): particle_pool_construct + particle_slot_spawn + particle_slot_claim + particle_pool_tick + particle_slot_expire_release + particle_dir_vecs_fill + particle_slot_spin_update + particle_slot_sink_update
   union 0x41021400..0x41021fc8 (3016 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): particle_pool_construct --- */
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *, s32);
extern F5_RET_ABI(s32, u16) tex_desc_load_register(void *, s32, s32);
extern void particle_dir_vecs_fill(Rs3dParticleExpirePos *pOutDirVecs, s32 count, f32 lo, f32 hi);
extern s32 g_particle_dir_vecs_buf;
extern s32 g_fx_texname_debris;
extern s32 g_fx_texname_blood;
extern s32 g_fx_texname_blood_green;

extern u32 world_ptr;
extern u8 particle_slot_ptr_value[];
extern u8 g_particle_blood_rgba5551_ramp[];
extern f32 vec3_normalize();
extern f32 sithPhysics_GetThingHeight(SithThing *src);
extern void particle_slot_spin_update();
extern s32 particle_slot_claim_ptr_value;
extern s32 g_particle_debris_uv_keyframes;
extern s32 rand_next(void);
extern void particle_slot_sink_update();
extern s32 sithSoundMixer_PlaySoundPos(s32, F5Vec3f *, SithSectorRec *, f32, f32, f32, s32);
extern void particle_slot_expire_release();
extern f32 frame_dt;
extern u8 g_sys_bLowMemSkipFx;
extern void heap_free(void *);
extern void vec3_add_inplace(s32, f32, f32, f32);
extern void rot_matrix_angle_neg_call(s32, f32);
extern void matrix_scale_init(s32, f32, f32, f32);
extern f32 math_ease_in_out_quad(f32);
extern void rot_matrix_angle_scaled_call(s32, f32);

ParticlePoolBlock *particle_pool_construct(void) {
    ParticlePoolBlock *pool;
    u16 tex_id;
    u8 *hob_ptr;
    u32 *node_slot_ptr;
    u8 *draw_sub_ptr;
    s32 i;
    u32 init_flags;

    pool = (ParticlePoolBlock *)heap_alloc(sizeof(ParticlePoolBlock), 0);
    mem_zero_dcache(pool, sizeof(ParticlePoolBlock));
    pool->tex_debris = tex_desc_load_register(&g_fx_texname_debris, 0, 0);
    pool->tex_blood = tex_desc_load_register(&g_fx_texname_blood, 0, 0);
    tex_id = tex_desc_load_register(&g_fx_texname_blood_green, 0, 0);
    init_flags = 0x320200;
    draw_sub_ptr = (u8 *)&pool->slots[0].render_sub;
    node_slot_ptr = &pool->slots[0].node_ptr;
    hob_ptr = pool->slots[0].hob_pad_00;
    pool->tex_blood_green = tex_id;
    for (i = 0; i < 8; i++) {
        ((ParticlePoolSlot *)(hob_ptr - ((u8 *)&((ParticlePoolSlot *)0)->hob_pad_00 - (u8 *)0)))->hob_desc = (u32)draw_sub_ptr;
        draw_sub_ptr += sizeof(ParticlePoolSlot);
        ((ParticlePoolSlot *)(hob_ptr - ((u8 *)&((ParticlePoolSlot *)0)->hob_pad_00 - (u8 *)0)))->link_ptr = (u32)node_slot_ptr;
        node_slot_ptr = (u32 *)((u8 *)node_slot_ptr + sizeof(ParticlePoolSlot));
        ((ParticlePoolSlot *)(hob_ptr - ((u8 *)&((ParticlePoolSlot *)0)->hob_pad_00 - (u8 *)0)))->node_ptr = (u32)hob_ptr;
        ((ParticlePoolSlot *)(hob_ptr - ((u8 *)&((ParticlePoolSlot *)0)->hob_pad_00 - (u8 *)0)))->hob_flags = init_flags;
        hob_ptr += sizeof(ParticlePoolSlot);
    }
    g_particle_dir_vecs_buf = (s32)heap_alloc(0x100, 0);
    particle_dir_vecs_fill((void *)((u32)g_particle_dir_vecs_buf), 0x20, 0.0f, 1.0f);
    return pool;
}

/* --- member 1: particle_slot_spawn --- */


static __inline__ ParticlePoolSlot *alloc_slot(ParticlePoolBlock *pool_hdr) {
    s32 slot_idx;
    u32 fill_val = g_particle_dir_vecs_buf;
    ParticlePoolSlot *slot;
    for (slot_idx = 0; slot_idx < 8; slot_idx++) {
        if ((pool_hdr->mask & (1 << slot_idx)) == 0) {
            break;
        }
    }
    if (slot_idx >= 8) {
        return (ParticlePoolSlot *)0;
    }
    slot = &pool_hdr->slots[slot_idx];
    slot->flags = 0;
    if (fill_val == 0) {
        slot->buf = (u32)heap_alloc(0x100, 0);
        slot->flags |= 1;
    } else {
        slot->buf = fill_val;
    }
    {
        f32 c0 = 1.0f;
        f32 c1 = 1.1111112f;
        u32 pool_bits = pool_hdr->mask;
        slot->render_sub.particle_count = 0x20;
        slot->update_fn = 0;
        slot->prog = c0;
        slot->decay_rate = c1;
        pool_hdr->mask = pool_bits | (1 << slot_idx);
    }
    return slot;
}

void particle_slot_spawn(SithThing *src_ctx, SithThing *obj_ctx, f32 scale_in) {
    ParticlePoolSlot *slot = alloc_slot(F5_PTR(ParticlePoolBlock, ((WorldCtx *)world_ptr)->particle_pool));

    if (slot != (ParticlePoolSlot *)0) {
        ParticleSub *sub;
        f32 scale_f;
        if (scale_in < 50.0f) {
            scale_f = 0.25f;
        } else if (scale_in > 200.0f) {
            scale_f = 1.0f;
        } else {
            scale_f = scale_in * 0.005f;
        }
        sub = &slot->render_sub;
        sub->frame_desc_ptr = particle_slot_ptr_value;
        sub->keyframe_ramp_ptr = g_particle_blood_rgba5551_ramp;
        sub->cols = 1;
        sub->rows = 1;
        sub->quad_h = 0.02f;
        sub->quad_w = 0.02f;
        if (src_ctx->flags2U.flags2_s < 0) {
            sub->particle_pool_word = ((ParticlePoolBlock *)((WorldCtx *)world_ptr)->particle_pool)->tex_blood_green;
        } else {
            sub->particle_pool_word = ((ParticlePoolBlock *)((WorldCtx *)world_ptr)->particle_pool)->tex_blood;
        }
        {
            f32 scale;
            SithSectorRec *rec5;
            scale = 8.5f * scale_f;
            rec5 = F5_PTR(SithSectorRec, obj_ctx->inSector.pInSector);
            sub->scale_y = scale;
            sub->scale_x = scale;
            sub->color_r = rec5->tintRgb[0];
        }
        sub->color_g = F5_PTR(SithSectorRec, obj_ctx->inSector.pInSector)->tintRgb[1];
        sub->color_b = F5_PTR(SithSectorRec, obj_ctx->inSector.pInSector)->tintRgb[2];
        sub->eased_byte = 0xFF;
        slot->vel.x = obj_ctx->physDispX;
        slot->vel.y = obj_ctx->physDispY;
        slot->vel.z = 0.01f;
        vec3_normalize(&slot->vel);
        slot->pos.x = src_ctx->pos.x + slot->vel.x * 0.02f;
        slot->pos.y = src_ctx->pos.y + slot->vel.y * 0.02f;
        slot->pos.z = src_ctx->pos.z + sithPhysics_GetThingHeight(src_ctx) * 0.4f;
        slot->update_fn = (u32)particle_slot_spin_update;
    }
}
/* --- member 2: particle_slot_claim --- */


void particle_slot_claim(SithThing *pParticleTemplate) {
    ParticlePoolBlock *mgr = F5_PTR(ParticlePoolBlock, ((WorldCtx *)world_ptr)->particle_pool);
    ParticlePoolSlot *slot;
    s32 i;
    void *buf = ((u32)g_particle_dir_vecs_buf);

    for (i = 0; i < 8; i++) {
        if (!(mgr->mask & (1 << i))) {
            break;
        }
    }
    if (i >= 8) {
        slot = 0;
    } else {
        ParticlePoolSlot *s = &mgr->slots[i];
        s->flags = 0;
        if (buf == 0) {
            s->buf = (u32)heap_alloc(0x100, 0);
            s->flags |= 1;
        } else {
            s->buf = (u32)buf;
        }
        s->render_sub.particle_count = 0x20;
        F5_PTR_STORE(&(s->update_fn), F5_PTR_CELL(void), 0);
        s->prog = 1.0f;
        s->decay_rate = 0.5714286f;
        mgr->mask |= (1 << i);
        slot = s;
    }
    if (slot != 0) {
        ParticleSub *sub = &slot->render_sub;
        ParticlePoolBlock *mgr2 = F5_PTR(ParticlePoolBlock, ((WorldCtx *)world_ptr)->particle_pool);
        f32 scale;
        sub->frame_desc_ptr = (u32)(&particle_slot_claim_ptr_value);
        sub->keyframe_ramp_ptr = (u32)(&g_particle_debris_uv_keyframes);
        sub->particle_pool_word = mgr2->tex_debris;
        sub->quad_h = 0.02f;
        sub->quad_w = 0.02f;
        sub->cols = 4;
        sub->rows = 4;
        scale = ((f32)rand_next() * 3.051e-05f * 1.1f) + 6.0f;
        sub->scale_y = scale;
        sub->scale_x = scale;
        sub->color_r = (u8)(rand_next() | 0xE0U);
        sub->color_g = (u8)(rand_next() | 0xE0U);
        sub->color_b = (u8)(rand_next() | 0xE0U);
        sub->eased_byte = 0xFF;
        sub->color_r = (sub->color_r * F5_PTR(SithSectorRec, pParticleTemplate->inSector.pInSector)->tintRgb[0]) >> 8;
        sub->color_g = (sub->color_g * F5_PTR(SithSectorRec, pParticleTemplate->inSector.pInSector)->tintRgb[1]) >> 8;
        sub->color_b = (sub->color_b * F5_PTR(SithSectorRec, pParticleTemplate->inSector.pInSector)->tintRgb[2]) >> 8;
        slot->pos.x = pParticleTemplate->pos.x + (((f32)rand_next() * 3.051e-05f - 0.5f) * 0.02f);
        slot->pos.y = pParticleTemplate->pos.y + (((f32)rand_next() * 3.051e-05f - 0.5f) * 0.02f);
        slot->pos.z = pParticleTemplate->pos.z + ((f32)rand_next() * 3.051e-05f * 0.02f);
        F5_PTR_STORE(&(slot->update_fn), F5_PTR_CELL(void), &particle_slot_sink_update);
        sithSoundMixer_PlaySoundPos(0x101, &pParticleTemplate->pos, F5_PTR(SithSectorRec, *(u32 *)&pParticleTemplate->inSector.pInSector), 1.0f, 0.5f, 2.0f, 2);
    }
}
/* --- member 3: particle_pool_tick --- */


void particle_pool_tick(ParticlePoolBlock *particlePoolPtr, u32 *liveHeadSlotPtr) {
    s32 i;
    f32 t;
    s32 (*fn)(void *, void *);

    for (i = 0; i < 8; i++) {
        if (*(u32 *)&particlePoolPtr->mask & (1 << i)) {
            ParticlePoolSlot *e = &particlePoolPtr->slots[i];
            t = e->prog - (frame_dt * e->decay_rate);
            e->prog = t;
            if (t < 0.0f) {
                particle_slot_expire_release(particlePoolPtr, e);
            } else {
                {
                    typedef s32 (*_f5_fn_t)(void *, void *);
                    fn = F5_FPTR_LOAD(&e->update_fn, _f5_fn_t);
                }
                if (fn != NULL) {
                    fn(e, e->state_buf);
                }
                if (g_sys_bLowMemSkipFx == 0) {
                    u32 prev = *liveHeadSlotPtr;
                    *liveHeadSlotPtr = (u32)&e->next_live;
                    e->next_live = prev;
                }
            }
        }
    }
}

/* --- member 4: particle_slot_expire_release --- */


void particle_slot_expire_release(ParticlePoolBlock *tbl, ParticlePoolSlot *entry) {
    tbl->mask &= ~(1 << (entry - tbl->slots));
    if (entry->flags & 1) {
        heap_free(F5_PTR(void, entry->buf));
        entry->buf = (u32)NULL;
    }
}

/* --- member 5: particle_dir_vecs_fill --- */
/* @rodata_f32 0x37ffefba=kRodata_particle_dir_vecs_fill_3p051eneg_05_f32 0x3f000000=kRodata_particle_dir_vecs_fill_half_f32 0x43800000=kRodata_particle_dir_vecs_fill_256_f32 */


void particle_dir_vecs_fill(Rs3dParticleExpirePos *pOutDirVecs, s32 count, f32 lo, f32 hi) {
    SithVec3Padded vec;
    s32 i;
    for (i = 0; i < count; i++) {
        f32 diff;
        s32 r1, r2;
        vec.x = (f32)rand_next() * 3.051e-05f - 0.5f;
        vec.y = (f32)rand_next() * 3.051e-05f - 0.5f;
        vec.z = (f32)rand_next() * 3.051e-05f - 0.5f;
        vec3_normalize(&vec);
        diff = hi - lo;
        pOutDirVecs->x = (s16)((diff * vec.x + lo) * 256.0f);
        pOutDirVecs->y = (s16)((diff * vec.y + lo) * 256.0f);
        pOutDirVecs->z = (s16)((diff * vec.z + lo) * 256.0f);
        r1 = rand_next();
        r2 = rand_next();
        pOutDirVecs->w = ((r1 & 0xC) << 8) | (r2 & 0xC);
        pOutDirVecs++;
    }
}

/* --- member 6: particle_slot_spin_update --- */
/* @rodata_f32 0x3ca3d70a=kRodata_particle_slot_spin_update_0p02_f32 0x3d4ccccd=kRodata_particle_slot_spin_update_0p05_f32 0x3e0f5c29=kParticleSlotSpin_VelTimeScale 0x3f733333=kRodata_particle_slot_spin_update_0p95_f32 0x3f800000=kRodata_particle_slot_spin_update_one_f32 0x437f0000=kRodata_particle_slot_spin_update_255_f32 0x43b40000=kRodata_particle_slot_spin_update_360_f32 0x4f000000=kRodata_particle_slot_spin_update_two31_f32 */


void particle_slot_spin_update(ParticleSlot *obj, s32 mtx) {
    f32 scale = ((1.0f - obj->prog) * 0.95f) + 0.05f;
    f32 eased = math_ease_in_out_quad(obj->prog);
    scale *= 0.02f;
    matrix_scale_init(mtx, scale, scale, scale);
    rot_matrix_angle_neg_call(mtx, eased * 360.0f);
    vec3_add_inplace(mtx, obj->pos.x, obj->pos.y, obj->pos.z);
    obj->pos.x += obj->vel.x * frame_dt * 0.14f;
    obj->pos.y += obj->vel.y * frame_dt * 0.14f;
    obj->pos.z += obj->vel.z * frame_dt * 0.14f;
    obj->draw_sub.eased_byte = (s8)(u32)(eased * 255.0f);
}
/* --- member 7: particle_slot_sink_update --- */
/* @rodata_f32 0x3d4ccccd=kRodata_particle_slot_sink_update_0p05_f32 0x3de147ae=kParticleSlotSink_SizeXYScale 0x3e9eb852=kRodata_particle_slot_sink_update_0p31_f32 0x3f733333=kRodata_particle_slot_sink_update_0p95_f32 0x3f800000=kRodata_particle_slot_sink_update_one_f32 0x437f0000=kRodata_particle_slot_sink_update_255_f32 0x43b40000=kRodata_particle_slot_sink_update_360_f32 0x4f000000=kParticleSlotSink_UintToFloatBias */


void particle_slot_sink_update(ParticleSlot *obj, s32 mtx) {
    f32 scale = ((1.0f - obj->prog) * 0.95f) + 0.05f;
    f32 eased = math_ease_in_out_quad(obj->prog);
    matrix_scale_init(mtx, scale * 0.11f, scale * 0.11f, scale * 0.31f);
    rot_matrix_angle_scaled_call(mtx, eased * 360.0f);
    vec3_add_inplace(mtx, obj->pos.x, obj->pos.y, obj->pos.z);
    obj->pos.z -= frame_dt * scale;
    obj->draw_sub.eased_byte = (u32)(eased * 255.0f);
}