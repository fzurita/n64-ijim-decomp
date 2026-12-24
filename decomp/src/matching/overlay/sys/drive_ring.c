/* MATCHING TIER-1 GROUP TU (8 fns): drive_register_movement + sine_osc_anim_step + rig_record_spawn_from_src + containing_sector_index_resolve + rig_pose_update_chain + cam_rec_triple_zero12 + matrix_axis_permute_scale + read_authoritative_position
   union 0x41009ff0..0x4100a89c (2220 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): drive_register_movement --- */
/* @rodata_f32 0x3e800000=kDriveRing_MoveSpeedSlowA 0x3f8ccccd=kDriveRing_MoveSpeedFastA 0x3e800000=kDriveRing_MoveSpeedSlowB 0x3f8ccccd=kDriveRing_MoveSpeedFastB 0x3cf5c28f=kRodata_drive_register_movement_0p03_f32_b 0xbcf5c28f=kDriveRing_StickDeadzoneNeg 0x3cf5c28f=kRodata_drive_register_movement_0p03_f32 0xbcf5c28f=kDriveRing_StickDeadzoneNegY 0x41080000=kDriveRing_StickTurnSpeed 0x41c80000=kRodata_drive_register_movement_25_f32 */


extern F5Vec3f drive_register_movement_vec3;
extern f32 frame_dt;
extern u32 input_held_buttons(u32 a0);
extern f32 pad_stick_x_get(u8 a0);
extern f32 pad_stick_y_get(u8 a0);
extern void math_scalar_util_6(F5Vec3fPadded *dst, F5Vec3f *a, F5Vec3f *b);
extern f32 vec3_normalize(void *v);
extern void drive_trig_pair_step(void *mat, void *axis, f32 angle);
extern void quat_rotate_vector(void *mat, void *dst, void *src);

extern F5_PTR_CELL(SithPlayerControlBlock) player_ctrl_ptr;
extern u32 world_ptr;
extern void ambient_particle_orbit_emit_pump(void);
extern f32 math_sin(f32);
extern f32 __cosf(f32);
extern void matrix_scale_init(f32 *, f32, f32, f32);
extern void rot_matrix_angle_scaled_call(f32 *, f32);
extern void math_scalar_util_3(s32, f32 *, s32);
extern void color_ramp_underwater_mode_set(s32, u8);
extern void *heap_alloc(u32, u16);
extern void mem_zero_dcache();
extern void basis_orthonormalize();
extern u16 containing_sector_index_resolve(void *pos_rec, u16 hint_sector);
extern F5Ptr32 sithCamera_pCutsceneCameraState;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern s32 sithIntersect_IsSphereInSector(void *, u16);
extern void basis_matrix_scaled_copy(void *, void *, f32, s32);
extern u8 g_sithCamera_bUseRigCamera;

void drive_register_movement(Rs3dDriveRingVec3Triad *pDriveObj) {
    F5Vec3fPadded vecBuf;
    struct {
        F5Vec3f v;
        u8 pad[0x34];
    } v50;
    u8 mat[0x40];
    f32 dt;
    f32 sx;
    f32 sy;
    f32 t;

    v50.v = drive_register_movement_vec3;
    dt = frame_dt;

    if (input_held_buttons(0) & A_BUTTON) {
        u32 btns = input_held_buttons(0);
        f32 s = 0.25f;
        if (btns & R_TRIG) {
            s = 1.1f;
        }
        pDriveObj->pos.x += (pDriveObj->fwd.x * dt) * s;
        pDriveObj->pos.y += (pDriveObj->fwd.y * dt) * s;
        pDriveObj->pos.z += (pDriveObj->fwd.z * dt) * s;
    }
    if (input_held_buttons(0) & B_BUTTON) {
        u32 btns = input_held_buttons(0);
        f32 s = 0.25f;
        if (btns & R_TRIG) {
            s = 1.1f;
        }
        pDriveObj->pos.x -= (pDriveObj->fwd.x * dt) * s;
        pDriveObj->pos.y -= (pDriveObj->fwd.y * dt) * s;
        pDriveObj->pos.z -= (pDriveObj->fwd.z * dt) * s;
    }

    t = 0.03f;
    if (__builtin_fabsf(pad_stick_x_get(0)) > t) {
        f32 v = pad_stick_x_get(0);
        if (pad_stick_x_get(0) < 0.0f) {
            sx = v - -0.03f;
        } else {
            sx = v - t;
        }
    } else {
        sx = 0.0f;
    }

    t = 0.03f;
    if (__builtin_fabsf(pad_stick_y_get(0)) > t) {
        f32 v = pad_stick_y_get(0);
        if (pad_stick_y_get(0) < 0.0f) {
            sy = v - -0.03f;
        } else {
            sy = v - t;
        }
    } else {
        sy = 0.0f;
    }

    math_scalar_util_6(&vecBuf, &pDriveObj->util_6_f5_vec3f, &pDriveObj->fwd);
    vec3_normalize(&vecBuf);
    drive_trig_pair_step(mat, &vecBuf, sy * 8.5f * dt * 25.0f);
    quat_rotate_vector(mat, &pDriveObj->fwd, &pDriveObj->fwd);
    quat_rotate_vector(mat, &pDriveObj->util_6_f5_vec3f, &pDriveObj->util_6_f5_vec3f);

    drive_trig_pair_step(mat, &v50.v, -sx * 8.5f * dt * 25.0f);
    quat_rotate_vector(mat, &pDriveObj->fwd, &pDriveObj->fwd);
    quat_rotate_vector(mat, &pDriveObj->util_6_f5_vec3f, &pDriveObj->util_6_f5_vec3f);
}
/* --- member 1: sine_osc_anim_step --- */


void sine_osc_anim_step(SineOscAnimCtx *ctx, s32 dstMtxWord) {
    f32 mtx[16];
    f32 sx;
    f32 sy;
    f32 sz;
    f32 w;

    if ((*((u16 *)F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->pSector) & 2) != 0) {
        if ((ctx->flags & 1) == 0) {
            ctx->osc_amp = (((s32)F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->mode) == 0x200) ? 3.0f : 0.0f;
            ctx->flags |= 1;
        }
        ambient_particle_orbit_emit_pump();
        ctx->osc_time += frame_dt;
        if (ctx->osc_amp >= 0.0f) {
            sx = math_sin((ctx->osc_time + 26.0f) * ctx->osc_amp) * 0.02f * ctx->osc_amp + 1.0f;
            sy = __cosf((ctx->osc_time + 26.0f) * ctx->osc_amp) * 0.02f * ctx->osc_amp + 1.0f;
        } else {
            sx = 1.0f;
            sy = 1.0f;
        }
        ctx->osc_amp -= frame_dt * 2.15f;
        if (ctx->osc_amp <= 0.0f) {
            w = 1.0f;
        } else if (ctx->osc_amp >= 1.0f) {
            w = 0.0f;
        } else {
            w = 1.0f - ctx->osc_amp;
        }
        sx += w * math_sin(ctx->osc_time * 1.4717f) * 0.04f;
        sy += w * __cosf(ctx->osc_time * 1.4717f) * 0.03f;
        sz = w * __cosf(ctx->osc_time * 0.65f) * 0.015f + 1.0f;
        matrix_scale_init(mtx, sx, sy, sz);
        rot_matrix_angle_scaled_call(mtx, math_sin(ctx->osc_time * 0.666f) * 2.5f);
        math_scalar_util_3(dstMtxWord, mtx, dstMtxWord);
        color_ramp_underwater_mode_set(((s32)((WorldCtx *)world_ptr)->color_ramp), 1);
    } else {
        if (((s32)F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock)->mode) == 0x200) {
            ctx->flags &= ~1;
        }
        color_ramp_underwater_mode_set(((s32)((WorldCtx *)world_ptr)->color_ramp), 0);
    }
}
/* --- member 2: rig_record_spawn_from_src --- */


void rig_record_spawn_from_src(Rs3dRigSpawnVec3i *src) {
    Rs3dCursorRec *c;
    f32 z;

    sithCamera_pCutsceneCameraState = (F5Ptr32)(u32)heap_alloc(0x6C, 0);
    mem_zero_dcache((void *)sithCamera_pCutsceneCameraState, 0x6C);
    c = (Rs3dCursorRec *)sithCamera_pCutsceneCameraState;
    c->pos = *src;
    z = *(f32 *)&c->pos.z + 0.2f;
    c->axis_a_x = 0;
    c->axis_a_y = 1.0f;
    c->axis_a_z = 0;
    c->axis_b_x = 0;
    c->axis_b_y = 0;
    c->axis_b_z = 1.0f;
    *(f32 *)&c->pos.z = z;
    basis_orthonormalize(c);
    F5_PTR_GET(wp_ctx_ptr, WpCtx)->sector_idx = containing_sector_index_resolve(src, 0);
}

/* --- member 3: containing_sector_index_resolve --- */


u16 containing_sector_index_resolve(void *pos_rec, u16 hint_sector) {
    u32 sector_idx;

    if (sithIntersect_IsSphereInSector(pos_rec, hint_sector) != 0) {
        return hint_sector;
    }
    for (sector_idx = 0; sector_idx < F5_PTR(WpResCountHdr, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->count; sector_idx++) {
        if (sithIntersect_IsSphereInSector(pos_rec, (u16)sector_idx) != 0) {
            return (u16)sector_idx;
        }
    }
    return hint_sector;
}
/* --- member 4: rig_pose_update_chain --- */

void rig_pose_update_chain(u32 ctx_base)
{
  drive_register_movement(F5_PTR(void, ctx_base));
  basis_orthonormalize(F5_PTR(void, ctx_base));
  basis_matrix_scaled_copy(F5_PTR(void, ctx_base + 0x30), F5_PTR(void, ctx_base), ((WpCtx *)wp_ctx_ptr)->v_z, 0);
  sine_osc_anim_step(F5_PTR(void, ctx_base + 0x60), F5_PTR(void, ctx_base + 0x30));
}

/* --- member 5: cam_rec_triple_zero12 --- */

void cam_rec_triple_zero12(u32 word_arg)

{
  mem_zero_dcache(word_arg,0xc);
  return;
}

/* --- member 6: matrix_axis_permute_scale --- */

void matrix_axis_permute_scale(u32 unusedCamMatrixPtrArg, f32 *src_mat, f32 *dst_mat)
{
  WpCtx *wp = (WpCtx *)wp_ctx_ptr;

  dst_mat[0] = src_mat[0] * ((WpCtx *)wp_ctx_ptr)->v_z;
  dst_mat[3] = src_mat[3] * wp->v_z;
  dst_mat[6] = src_mat[6] * wp->v_z;
  dst_mat[1] = -src_mat[2] * wp->v_z;
  dst_mat[4] = -src_mat[5] * wp->v_z;
  dst_mat[7] = -src_mat[8] * wp->v_z;
  dst_mat[2] = src_mat[1] * wp->v_z;
  dst_mat[5] = src_mat[4] * wp->v_z;
  dst_mat[8] = src_mat[7] * wp->v_z;
  dst_mat[9] = src_mat[9];
  dst_mat[10] = src_mat[10];
  dst_mat[11] = src_mat[11];
}

/* --- member 7: read_authoritative_position --- */


void read_authoritative_position(F5Vec3f *outVec3PtrWord) {
    if (g_sithCamera_bUseRigCamera != 0) {
        Rs3dCursorCtrl *c = (Rs3dCursorCtrl *)sithCamera_pCutsceneCameraState;
        ((Rs3dRigSpawnVec3i *)outVec3PtrWord)->x = c->x;
        ((Rs3dRigSpawnVec3i *)outVec3PtrWord)->y = c->y;
        ((Rs3dRigSpawnVec3i *)outVec3PtrWord)->z = c->z;
    } else {
        SithPlayerControlBlock *p = F5_PTR_GET(player_ctrl_ptr, SithPlayerControlBlock);
        outVec3PtrWord->x = p->orient.r0[1];
        outVec3PtrWord->y = p->orient.r1[1];
        outVec3PtrWord->z = p->orient.r2[1];
    }
}
