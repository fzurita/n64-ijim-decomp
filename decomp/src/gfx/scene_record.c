/* MATCHING TIER-1 GROUP TU (6 fns): scene_record_pool_build + camera_motion_probe_ring_build + jitter_fx_geom_build + fx_position_tint_update + mode_b_a_rgb_tint_store + pickup_desc_construct
   union 0x410077e0..0x41008b64 (4996 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "sith_types.h"

/* --- member 0 (head): scene_record_pool_build --- */


extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 scene_record_pool_ptr_value;
extern s32 g_snow_flake_size_keyframes;
extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern s32 rand_next(void);
extern s32 tex_desc_load_register();
extern f32 vec3_length(void *);

extern F5_PTR_CELL(f32) motion_cull_ctx_pp;
extern f32 time_accum_f;
extern f32 frame_dt;
extern f32 math_sin(f32);
extern f32 __cosf(f32);
extern void matrix_scale_init(void *, f32, f32, f32);
extern void vec3_add_inplace(void *, f32, f32, f32);
extern s32 is_world_sphere_in_view_frustum(void *, f32);
extern void rot_matrix_angle_scaled_call(f32 *m, f32 deg);
extern void sincos_rotate_buffer_apply(f32 *m, f32 deg);
extern void math_scalar_util_5(f32 *m, void *arg1, void *arg2);
extern void read_authoritative_position(f32 *);
extern void rot_matrix_angle_fill(void *, f32);
extern void math_scalar_util_4(void *, f32 *, f32 *);
extern void cast_walk_rec_init_triple(void *, f32, f32, f32);
extern s32 mode_cell_ptr;
extern void *texture_quad_instance_construct();
extern s32 sprite_rec_find_by_key();
extern u32 world_ptr;

void *scene_record_pool_build(s32 poolKindWord)
{
  f32 boundsExtentArr[16];
  f32 boundsCenterArr[16];
  Rs3dScenePool *pool;
  void *pool_block_raw;
  s32 count;
  s32 i;
  s32 z;
  SceneShort4 *sp_ptr;
  Rs3dFxPoint *pt;
  float five_value;
  float tenth_dup;
  float five75_value;
  if (((u32) (poolKindWord - 2)) >= 2U)
  {
    return (void *) 0;
  }
  five_value = 5.0f;
  five75_value = 5.75f;
  pool_block_raw = heap_alloc(0xD540, 0);
  pool = (Rs3dScenePool *) pool_block_raw;
  mem_zero_dcache(pool, 0xD540);
  count = 0xBE0;
  if (poolKindWord == 2)
  {
    count = 0x17C0;
  }
  for (i = 0; i < (count / 32); i++)
  {
    pool->nodes[i].fx_params = pool->fx_params_buf;
    pool->nodes[i].jitter_offsets = pool->jitter_offsets;
    pool->nodes[i].next = &pool->nodes[i + 1];
    pool->nodes[i].node_type = -1;
  }

  pool->nodes[i + -1].next = (void *) 0;
  {
    s16 *pz = &pool->jitter_offsets[0].z;
    z = -0x64;
    for (i = 0x1F; i >= 0; i--, pz += 4, z -= 0xA)
    {
      pz[-2] = (rand_next() & 0x3F) - 0x20;
      pz[-1] = (rand_next() & 0x3F) - 0x20;
      *pz = z;
    }

  }
  pool->node_list_head = (u32)(&pool->first_node);
  pool->first_node = (u32)pool->first_node_sentinel;
  pool->render_desc = (u32)(&pool->particle_flags);
  pool->particle_flags = 0x220F;
  pool->render_flags = 0x320200;
  pool->uv_scale_u = 4;
  pool->uv_scale_v = 4;
  pool->flake_tex_id = tex_desc_load_register("flake", 0, 0);
  pool->size_anim_cb = (u32)(&scene_record_pool_ptr_value);
  pool->size_keyframes = (u32)(&g_snow_flake_size_keyframes);
  pool->scale_y = 0.1f;
  pool->scale_x = 0.1f;
  if (poolKindWord == 3)
  {
    pool->scale_y = 0.1f;
    pool->fade_dist = five_value;
  }
  else
  {
    tenth_dup = 0.1f;
    pool->scale_x = tenth_dup;
    pool->fade_dist = five75_value;
  }
  pool->color_r = 0xFF;
  pool->color_g = 0xFF;
  pool->color_b = 0xFF;
  pool->color_a = 0xFF;
  pool->bounds_min_x = -0x2000;
  pool->bounds_min_y = -0x2000;
  pool->bounds_min_z = -0x800;
  pool->node_head = (u32)pool;
  pool->bounds_size_x = 0x4000;
  pool->bounds_size_y = 0x4000;
  pool->bounds_size_z = 0x2000;
  pool->fade_dist_scaled = pool->fade_dist * 1.3333334f;
  for (i = 0; i < count; i++)
  {
    pt = &pool->nodes[i >> 5].pts[i & 0x1F];
    pt->x = (rand_next() & 0x3FFF) - 0x2000;
    pt->y = ((rand_next() >> 1) & 0x3FFF) - 0x2000;
    pt->z = ((rand_next() >> 2) & 0x1FFF) - 0x800;
    pt->uv_v = rand_next() & 0xC;
    pt->uv_u = rand_next() & 0xC;
  }

  for (i = 0; i < (F5_PTR_LOAD(F5_PTR_GET(wp_ctx_ptr, WpCtx), WpInner))->box_count; i++)
  {
    Rs3dWpBoundsS16 *b = &((Rs3dWpBoundsS16 *)(F5_PTR_LOAD(F5_PTR_GET(wp_ctx_ptr, WpCtx), WpInner))->bounds_boxes)[i];
    boundsCenterArr[0] = (((f32) (b->max_x + b->min_x)) * F5_INV_FX8_F) * 0.5f;
    boundsCenterArr[1] = (((f32) (b->max_y + b->min_y)) * F5_INV_FX8_F) * 0.5f;
    boundsCenterArr[2] = (((f32) (b->max_z + b->min_z)) * F5_INV_FX8_F) * 0.5f;
    boundsExtentArr[0] = ((f32) (b->max_x - b->min_x)) * F5_INV_FX8_F;
    boundsExtentArr[1] = ((f32) (b->max_y - b->min_y)) * F5_INV_FX8_F;
    boundsExtentArr[2] = ((f32) (b->max_z - b->min_z)) * F5_INV_FX8_F;
    pool->radii[i] = vec3_length(boundsExtentArr) * 0.5f;
    pool->centers[i] = *((F5Vec3f *) boundsCenterArr);
  }

  pool->probe_ring_buf = (u32)pool->probe_ring_storage;
  pool->box_count = (F5_PTR_LOAD(F5_PTR_GET(wp_ctx_ptr, WpCtx), WpInner))->box_count;
  return pool;
}
/* --- member 1: camera_motion_probe_ring_build --- */


#define CLAMP_TO(dst, val, lo_chk, hi_chk, lo_set, hi_set) \
    { \
        f32 _c; \
        if ((val) < (lo_chk)) { _c = (lo_set); } \
        else if ((val) > (hi_chk)) { _c = (hi_set); } \
        else { _c = (val); } \
        (dst) = _c; \
    }

void camera_motion_probe_ring_build(Rs3dScenePool *ctx, F5_PTR_CELL(void) *splice_anchor_pp) {
    F5Vec3sPadded delta;
    F5Vec3sPadded next;
    SithVec3Padded vec;
    SithVec3Padded vec2;
    f32 *cull = F5_PTR_GET(motion_cull_ctx_pp, f32);
    s32 cx;
    s32 cy;
    s32 cz;
    f32 dx;
    f32 dy;
    f32 dz;
    void *d340;
    u32 alpha;
    s32 i;
    void *old_next;

    cx = (s32)(cull[0] * 256.0f);
    cy = (s32)(cull[1] * 256.0f);
    cz = (s32)(cull[2] * 256.0f);
    {
        s32 tx = (u16)ctx->prev.x - cx;
        u16 py = ctx->prev.y;
        s16 sdx = (s16)tx;
        s16 sdy = (s16)(py - cy);
        s16 sdz = (s16)((u16)ctx->prev.z - cz);
        dx = (f32)sdx * 12.5f;
        dy = (f32)sdy * 12.5f;
        dz = (f32)sdz * 12.5f;
    }
    next.x = (s16)cx;
    next.y = (s16)cy;
    next.z = (s16)cz;
    delta.x = (s16)dx;
    delta.y = (s16)dy;
    delta.z = (s16)dz;
    ctx->prev = *(Vec3s *)&next;

    ctx->vel[0] = (s16)((f32)delta.x / frame_dt + math_sin(time_accum_f * 0.15f) * 195.0f);
    {
        f32 c = __cosf(time_accum_f * 0.125f) * 195.0f;
        f32 vz = (f32)delta.z / frame_dt;
        f32 vy = (f32)delta.y / frame_dt + c;
        d340 = ctx->transform_node;
        ctx->vel[2] = (s16)vz;
        ctx->vel[1] = (s16)vy;
    }
    matrix_scale_init(d340, 0.08f, 0.08f, 0.08f);
    vec3_add_inplace(d340, (f32)next.x * F5_INV_FX8_F, (f32)next.y * F5_INV_FX8_F, (f32)next.z * F5_INV_FX8_F);

    ctx->color_r = ctx->color_g = ctx->color_b = (u8)(u32)(F5_PTR_LOAD(&wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);

    ctx->count = 0;
    ctx->dt = frame_dt;
    i = 0;

    if (ctx->box_count > 0) {
        do {
            s32 off = i * 0xC;
            if (is_world_sphere_in_view_frustum((u8 *)ctx->centers + off, ctx->radii[i]) != 0) {
                u8 *wp = F5_PTR(u8, off + *(s32 *)(F5_PTR_LOAD((&wp_ctx_ptr), u8)));
                Vec3s *p0 = (Vec3s *)(wp + 0x12E);
                Vec3s *p1 = (Vec3s *)(wp + 0x134);
                vec.x = (f32)p0->x * F5_INV_FX8_F;
                vec.y = (f32)p0->y * F5_INV_FX8_F;
                vec.z = (f32)p0->z * F5_INV_FX8_F;
                vec2.x = (f32)p1->x * F5_INV_FX8_F;
                vec2.y = (f32)p1->y * F5_INV_FX8_F;
                vec2.z = (f32)p1->z * F5_INV_FX8_F;

                vec.x -= F5_PTR_GET(motion_cull_ctx_pp, f32)[0];
                vec.y -= F5_PTR_GET(motion_cull_ctx_pp, f32)[1];
                vec.z -= F5_PTR_GET(motion_cull_ctx_pp, f32)[2];
                vec.x *= 12.5f;
                vec.y *= 12.5f;
                vec.z *= 12.5f;

                vec2.x -= F5_PTR_GET(motion_cull_ctx_pp, f32)[0];
                vec2.y -= F5_PTR_GET(motion_cull_ctx_pp, f32)[1];
                vec2.z -= F5_PTR_GET(motion_cull_ctx_pp, f32)[2];
                vec2.x *= 12.5f;
                vec2.y *= 12.5f;
                vec2.z *= 12.5f;

                if (!(vec2.x < -32.0f) && !(vec2.y < -32.0f) && !(vec2.z < -8.0f) &&
                    !(vec.x > 32.0f) && !(vec.y > 32.0f) && !(vec.z > 24.0f)) {
                    u32 count;
                    CLAMP_TO(vec.x, vec.x, -32.0f, 32.0f, -32.0f, 32.0f);
                    CLAMP_TO(vec.y, vec.y, -32.0f, 32.0f, -32.0f, 32.0f);
                    CLAMP_TO(vec.z, vec.z, -8.0f, 24.0f, -8.0f, 24.0f);
                    CLAMP_TO(vec2.x, vec2.x, -32.0f, 32.0f, -32.0f, 32.0f);
                    CLAMP_TO(vec2.y, vec2.y, -32.0f, 32.0f, -32.0f, 32.0f);
                    CLAMP_TO(vec2.z, vec2.z, -8.0f, 24.0f, -8.0f, 24.0f);

                    count = ctx->count;
                    if (count < 0x10) {
                        u8 *ring = (u8 *)(count * 0x10 + (s32)ctx);
                        Vec3s *ra = (Vec3s *)(ring + 0xD1D0);
                        Vec3s *rb = (Vec3s *)(ring + 0xD1D8);
                        ctx->count = count + 1;
                        ra->x = (s16)(vec.x * 256.0f);
                        ra->y = (s16)(vec.y * 256.0f);
                        ra->z = (s16)(vec.z * 256.0f);
                        rb->x = (s16)(vec2.x * 256.0f);
                        rb->y = (s16)(vec2.y * 256.0f);
                        rb->z = (s16)(vec2.z * 256.0f);
                    }
                }
            }
            i++;
        } while (i < ctx->box_count);
    }

    old_next = F5_PTR_LOAD(splice_anchor_pp, void);
    F5_PTR_STORE(splice_anchor_pp, void, &ctx->next);
    ctx->next = (u32)old_next;
}

/* --- member 2: jitter_fx_geom_build --- */


void *jitter_fx_geom_build(void) {
    SithVec3Padded originPosVec;
    SithVec3Padded jitterPosVec;
    f32 rotMtxArr[16];
    f32 jitterAmtFloat;
    s16 *lutPairBPtr;
    s16 *lutPairAPtr;
    s32 rampVal;
    s32 randSeedWord;
    s32 shadeIdx;
    s32 iterIdx;
    u8 *rgbaGreenPtr;
    u8 *rgbaRedPtr;
    u8 *rgbaAlphaPtr;
    u8 *rgbaBluePtr;
    s32 colorLevel;
    StarfieldGeomBlock *geom;
    StarfieldPoint *ptCursor;

    geom = (StarfieldGeomBlock *)heap_alloc(sizeof(StarfieldGeomBlock), 0);
    mem_zero_dcache((s32)geom, sizeof(StarfieldGeomBlock));
    F5_PTR_STORE(&geom->link_ptr, void, &geom->node_ptr);
    F5_PTR_STORE(&geom->node_ptr, void, geom->node_hdr);
    geom->node_flags = 0x160200;
    F5_PTR_STORE(&geom->desc_ptr, void, geom->desc_hdr);
    F5_PTR_STORE(&geom->pts_ptr, void, geom->pts);
    geom->tex_id = tex_desc_load_register("star", NULL, 0);
    ptCursor = geom->pts;
    iterIdx = 0;
    geom->pt_count = 0x800;
    F5_PTR_STORE(&geom->pal_ptr, void, geom->pal);
    F5_PTR_STORE(&geom->lut_ptr, void, geom->lut_pairs);
    geom->tile_h = 0x20;
    geom->tile_w = 0x20;
    geom->r = 0xFF;
    geom->g = 0xFF;
    geom->b = 0xFF;
    geom->a = 0xFF;
    geom->scale_y = 0.01f;
    geom->scale_x = 0.01f;
    geom->radius_a = 4.0f;
    geom->radius_b = 3.0f;
    originPosVec.x = 0.0f;
    originPosVec.y = 6.5f;
    originPosVec.z = 0.0f;
    do {
        randSeedWord = rand_next();
        jitterAmtFloat = (f32)randSeedWord * 0.00003051f * ((f32)rand_next() * 0.00003051f);
        sincos_rotate_buffer_apply(rotMtxArr, (jitterAmtFloat * 95.0f) - 5.0f);
        rot_matrix_angle_scaled_call(rotMtxArr, (f32)iterIdx * 360.0f * F5_INV_FX11_F);
        math_scalar_util_5(rotMtxArr, &originPosVec, &jitterPosVec);
        ptCursor->x_q8 = (s16)(s32)(jitterPosVec.x * 256.0f);
        ptCursor->y_q8 = (s16)(s32)(jitterPosVec.y * 256.0f);
        ptCursor->z_q8 = (s16)(s32)(jitterPosVec.z * 256.0f);
        shadeIdx = (s32)((1.0f - jitterAmtFloat) * 31.0f);
        shadeIdx += rand_next() & 3;
        if (shadeIdx >= 0x20) {
            shadeIdx = 0x1F;
        }
        ptCursor->shade_idx = (u8)(shadeIdx * 4);
        ptCursor->size_idx = (u8)(rand_next() & 0xC);
        iterIdx += 1;
        ptCursor++;
    } while (iterIdx < 0x800);
    {
    s32 c_ff = 0xFF;
    lutPairAPtr = &geom->lut_pairs[0][0];
    lutPairBPtr = &geom->lut_pairs[0][1];
    rampVal = -1;
    rgbaAlphaPtr = &geom->pal[0].a;
    rgbaRedPtr = &geom->pal[0].r;
    rgbaGreenPtr = &geom->pal[0].g;
    rgbaBluePtr = &geom->pal[0].b;
    colorLevel = -0x24;
    iterIdx = 0x1F;
    do {
        *rgbaBluePtr = colorLevel;
        *rgbaGreenPtr = colorLevel;
        *rgbaRedPtr = colorLevel;
        *rgbaAlphaPtr = c_ff;
        *lutPairBPtr = rampVal;
        *lutPairAPtr = rampVal;
        lutPairAPtr += 2;
        lutPairBPtr += 2;
        rampVal -= 0x3E8;
        rgbaAlphaPtr += 4;
        rgbaRedPtr += 4;
        rgbaGreenPtr += 4;
        rgbaBluePtr += 4;
        iterIdx -= 1;
        colorLevel -= 5;
    } while (iterIdx >= 0);
    }
    geom->max_dist = 5.0f;
    return geom;
}

/* --- member 3: fx_position_tint_update --- */


void fx_position_tint_update(StarfieldGeomBlock *ctx, F5_PTR_CELL(void) *head) {
    f32 pos[16];
    f32 vec[16];
    f32 mtx[16];
    s32 c;

    read_authoritative_position(pos);
    if (pos[2] < -0.65f) {
        return;
    }
    c = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
    ctx->b = c;
    ctx->g = c;
    ctx->r = c;
    ctx->max_dist -= frame_dt;
    if (ctx->max_dist < 2.0f) {
        f32 half = ctx->max_dist * 0.5f;
        if (half <= 0.0f) {
            half = 0.0f;
            ctx->max_dist = (f32)rand_next() * 3.051e-05f * 10.0f + 7.5f;
            ctx->angle = (f32)rand_next() * 3.051e-05f * 360.0f;
        }
        vec[1] = 1.5f;
        vec[0] = (half - 0.5f) * 11.5f;
        vec[2] = half * 3.0f + 0.2f;
        rot_matrix_angle_fill(mtx, ctx->angle);
        math_scalar_util_4(mtx, vec, vec);
        ctx->pts[0].size_idx = 0;
        ctx->pts[0].shade_idx = 0;
        ctx->pts[0].x_q8 = (s32)(vec[0] * 256.0f);
        ctx->pts[0].y_q8 = (s32)(vec[1] * 256.0f);
        ctx->pts[0].z_q8 = (s32)(vec[2] * 256.0f);
    }
    cast_walk_rec_init_triple(ctx->transform_mat, (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->x, (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->y, (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->z);
    {
        void *old = F5_PTR_LOAD(head, void);
        F5_PTR_STORE(head, void, &ctx->next);
        ctx->next = (u32)old;
    }
}

/* --- member 4: mode_b_a_rgb_tint_store --- */


void mode_b_a_rgb_tint_store(Rs3dTintCtx *ctx, F5_PTR_CELL(Rs3dTexQuadInstObj) *head) {
    if (mode_cell_ptr == 0xB) {
        s32 v = (s32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[0] = v;
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[1] = v;
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[2] = v;
    } else if (mode_cell_ptr == 0xA) {
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[0] = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 255.0f);
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[1] = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 230.0f);
        F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->tail.col[2] = (u32)(F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale * 180.0f);
    }
    F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->pos[0] = (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->x + ctx->x;
    F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->pos[1] = (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->y + ctx->y;
    F5_PTR(Rs3dTexQuadInstObj, ctx->sub)->pos[2] = (F5_PTR_LOAD((&motion_cull_ctx_pp), F5Vec3f))->z + ctx->z;
    {
        Rs3dTexQuadInstObj *sub = F5_PTR(Rs3dTexQuadInstObj, ctx->sub);
        Rs3dTexQuadInstObj *old = F5_PTR_LOAD(head, Rs3dTexQuadInstObj);
        F5_PTR_STORE(head, Rs3dTexQuadInstObj, sub);
        sub->next = (u32)old;
    }
}

/* --- member 5: pickup_desc_construct --- */
/* @rodata_f32 0x3f000000=kRodata_pickup_desc_construct_half_f32 0x3f266666=kRodata_pickup_desc_construct_0p65_f32 0x3f800000=kRodata_pickup_desc_construct_one_f32 0x40800000=kRodata_pickup_desc_construct_4_f32 0x41300000=kPickupDescConstruct_KindScale 0xbf800000=kRodata_pickup_desc_construct_neg_one_f32_b,kRodata_pickup_desc_construct_neg_one_f32 */


s32 pickup_desc_construct(s32 pickupKindArg) {
    PickupDescBlock *pickupDesc;
    Rs3dTexQuadInstObj *texQuadInst;
    s32 tableKey;

    if ((u32) (pickupKindArg - 0xA) >= 2U) {
        return 0;
    }

    pickupDesc = (PickupDescBlock *)heap_alloc(sizeof(PickupDescBlock), 0U);
    mem_zero_dcache(pickupDesc, sizeof(PickupDescBlock));
    tableKey = 0x64;
    if (pickupKindArg == 0xB) {
        tableKey = 0x51;
    }
    texQuadInst = (Rs3dTexQuadInstObj *)texture_quad_instance_construct(((WorldCtx *)world_ptr)->rec1c_base + (sprite_rec_find_by_key(tableKey) * 0x1C));
    pickupDesc->quad_inst = (u32)texQuadInst;
    if (pickupKindArg == 0xB) {
        texQuadInst->tail.scale_y = 11.0f;
        texQuadInst->tail.scale_x = 11.0f;
        pickupDesc->offset.x = 0.0f;
        pickupDesc->offset.y = -1.0f;
        pickupDesc->offset.z = 0.5f;
    } else {
        texQuadInst->tail.scale_y = 4.0f;
        texQuadInst->tail.scale_x = 4.0f;
        pickupDesc->offset.x = 1.0f;
        pickupDesc->offset.y = -1.0f;
        pickupDesc->offset.z = 0.65f;
    }
    F5_PTR(Rs3dTexQuadInstObj, pickupDesc->quad_inst)->node.flags |= 0x2000;
    return (s32)pickupDesc;
}
