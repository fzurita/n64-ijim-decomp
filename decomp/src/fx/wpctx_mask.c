/* MATCHING TIER-1 GROUP TU (3 fns): sticky_lock_ctx_construct + target_sticky_lock_update + sticky_lock_target_set
   union 0x41020e20..0x410213fc (1500 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_rs3d_types.h"
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): sticky_lock_ctx_construct --- */
/* @rodata_f32 0x42b40000=kRodata_sticky_lock_ctx_construct_90_f32 */
/* @rodata_f64 0x41f0000000000000=kRodata_sticky_lock_ctx_construct_two32_f64 */


extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern F5_RET_ABI(s32, u16) tex_desc_load_register(void *, s32, s32);
extern s32 g_fx_texname_target;

extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern s32 sithPlayerControls_pStickyTargetThing;
extern u32 target_sticky_lock_pp;
extern u32 g_game_options_flags;
extern f32 frame_dt;
extern F5_PTR_CELL(F5Vec3f) motion_cull_ctx_pp;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void sticky_lock_target_set();
extern f32 vec3_length(void *arg0);
extern f32 math_ease_in_out_quad(f32 arg0);
extern void cast_walk_rec_init_triple(void *arg0, f32 arg1, f32 arg2, f32 arg3);
extern s32 sithSoundMixer_PlaySound(s32 arg0, s32 arg1, s32 arg2, f32 arg3, f32 arg4, f32 arg5, f32 arg6, f32 arg7, s32 arg8);
extern u32 world_ptr;

StickyLockCtx *sticky_lock_ctx_construct(void) {
    StickyLockCtx *obj = (StickyLockCtx *)heap_alloc(0x154, 0);
    u32 i;
    mem_zero_dcache(obj, 0x154);
    obj->node_ptr_slot = (u32)(&obj->render_node);
    obj->render_node = (u32)obj->render_node_buf;
    obj->prims = (u32)(&obj->elems[0]);
    obj->render_flags = 0x40160000;
    obj->target_tex_id = tex_desc_load_register(&g_fx_texname_target, 0, F5_TEX_FLAG_XLU_INTENSITY);
    for (i = 0; i < 4; i++) {
        obj->elems[i].draw_flags = 0x301;
        obj->elems[i].next = (u32)((i < 3) ? &obj->elems[i + 1] : NULL);
        obj->elems[i].tag = obj->target_tex_id;
        obj->elems[i].rot_angle = (f32)i * 90.0f;
    }
    return obj;
}

/* --- member 1: target_sticky_lock_update --- */
/* @rodata_f32 0x3d4ccccd=kRodata_target_sticky_lock_update_0p05_f32 0x3eb33333=kStickyLock_AlphaMinBase 0x3f000000=kStickyLock_DistPadding 0x3f266666=kStickyLock_AlphaLockSpan 0x3f800000=kRodata_target_sticky_lock_update_one_f32,kRodata_target_sticky_lock_update_one_f32_b,kRodata_target_sticky_lock_update_one_f32_c 0x3faccccd=kRodata_target_sticky_lock_update_1p35_f32 0x40400000=kStickyLock_FadeInRate 0x40600000=kRodata_target_sticky_lock_update_3p5_f32 0x40800000=kStickyLock_FadeOutRate,kStickyLock_LockInRate 0x41000000=kRodata_target_sticky_lock_update_8_f32 0x41800000=kStickyLock_BlueUnlockedSpan 0x42700000=kRodata_target_sticky_lock_update_60_f32 0x43160000=kStickyLock_GreenUnlockedSpan 0x43480000=kStickyLock_EaseLockShrink 0x437f0000=kRodata_target_sticky_lock_update_255_f32 0x43af0000=kStickyLock_EaseBaseOffset 0x44960000=kStickyLock_EaseOuterSpan 0x4f000000=kStickyLock_UintToFloatBias */


void target_sticky_lock_update(StickyLockCtx *pTargetObj, F5_PTR_CELL(StickyLockCtx) *ppPrevTarget) {
    EngineGameState *sub;
    Rs3dVec3u *pos;
    f32 dist;
    f32 clamped;
    f32 ease1;
    f32 ease2;
    f32 sixty;
    f32 dt_rot;
    f32 inv_lock_t;
    f32 wp;
    f32 alpha_mid;
    s32 g;
    s32 b;
    s32 r;
    s32 i;
    Rs3dTaggedNode *elems;

    if ((F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->curWeaponID != 0 && (sithPlayerControls_pStickyTargetThing != 0 || target_sticky_lock_pp != 0)) {
        if (sithPlayerControls_pStickyTargetThing == target_sticky_lock_pp) {
            sticky_lock_target_set(target_sticky_lock_pp, 1);
        } else if (target_sticky_lock_pp != 0) {
            sticky_lock_target_set(target_sticky_lock_pp, 0);
        }
    } else {
        sticky_lock_target_set(0, 0);
    }

    if ((g_game_options_flags & 8) == 0) {
        return;
    }

    sub = F5_PTR(EngineGameState, pTargetObj->target_handle);
    if (sub != 0) {
        pTargetObj->lock_timer += frame_dt * 3.0f;
        if (pTargetObj->lock_timer > 1.0f) {
            pTargetObj->lock_timer = 1.0f;
        }
    } else {
        pTargetObj->lock_timer -= frame_dt * 4.0f;
        if (pTargetObj->lock_timer < 0.0f) {
            pTargetObj->lock_timer = 0.0f;
        }
    }

    if (pTargetObj->lock_mode != 0) {
        pTargetObj->lock_t += frame_dt * 4.0f;
        if (pTargetObj->lock_t > 1.0f) {
            pTargetObj->lock_t = 1.0f;
        }
    } else {
        pTargetObj->lock_t -= frame_dt * 2.0f;
        if (pTargetObj->lock_t < 0.0f) {
            pTargetObj->lock_t = 0.0f;
        }
    }

    if (!(pTargetObj->lock_timer > 0.0f)) {
        return;
    }

    if (sub != 0) {
        pos = ((Rs3dVec3u *)&sub->next_state);
        *(Rs3dVec3u *)&pTargetObj->pos = *pos;
    } else {
        pos = (Rs3dVec3u *)&pTargetObj->pos;
    }

    {
        f32 diff[16];
        diff[0] = F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->x - ((F5Vec3f *)pos)->x;
        diff[1] = F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->y - ((F5Vec3f *)pos)->y;
        diff[2] = F5_PTR_GET(motion_cull_ctx_pp, F5Vec3f)->z - ((F5Vec3f *)pos)->z;
        dist = vec3_length(diff);
    }

    if (dist < 0.05f) {
        clamped = 0.05f;
    } else if (dist > 3.5f) {
        clamped = 3.5f;
    } else {
        clamped = dist;
    }

    {
        f32 inv_wp = 8.0f / F5_PTR_GET(wp_ctx_ptr, WpCtx)->v_z;
        dist = (clamped + 0.5f) * 1.35f;
        dist *= inv_wp;
    }
    ease1 = math_ease_in_out_quad(1.0f - pTargetObj->lock_timer) * 1200.0f + 350.0f;
    ease2 = math_ease_in_out_quad(pTargetObj->lock_t);
    sixty = 60.0f;
    dt_rot = (pTargetObj->lock_timer * sixty + pTargetObj->lock_t * sixty) * frame_dt;
    ease1 -= ease2 * 200.0f;
    inv_lock_t = 1.0f - pTargetObj->lock_t;
    g = (s32)(inv_lock_t * 150.0f + sixty);
    b = (s32)(inv_lock_t * 16.0f);
    wp = F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale;
    alpha_mid = pTargetObj->lock_timer * (pTargetObj->lock_t * 0.65f + 0.35f);
    r = (s32)(wp * 255.0f);
    g = (s32)((f32)g * wp);
    b = (s32)((f32)b * wp);

    elems = pTargetObj->elems;
    for (i = 0; i < 4; i++, elems++) {
        elems->scale_y = dist;
        elems->scale_x = dist;
        elems->ease_val = (s16)ease1;
        elems->rot_angle += dt_rot;
        elems->r = r;
        elems->g = g;
        elems->b = b;
        elems->alpha = (u8)(u32)(alpha_mid * 255.0f);
    }

    cast_walk_rec_init_triple(&pTargetObj->init_triple_u8, ((F5Vec3f *)pos)->x, ((F5Vec3f *)pos)->y, ((F5Vec3f *)pos)->z);
    {
        StickyLockCtx *next = F5_PTR_LOAD(ppPrevTarget, StickyLockCtx);
        F5_PTR_STORE(ppPrevTarget, StickyLockCtx, pTargetObj);
        pTargetObj->next = (u32)next;
    }
}
/* --- member 2: sticky_lock_target_set --- */
void sticky_lock_target_set(s32 lockTargetHandleArg, s32 lockModeByteArg)
{
  u8 lockModeByte;
  StickyLockCtx *lockCtx;
  lockCtx = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->lock_update_u32, StickyLockCtx);
  lockModeByte = lockModeByteArg & 0xFF;
  if (lockTargetHandleArg == lockCtx->target_handle)
  {
    if (lockModeByte != lockCtx->lock_mode)
    {
      do { } while (0);
      goto check_unlock_sfx;
    }
  }
  else
  {
    sithSoundMixer_PlaySound(0x2F8, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
    *(s32 *)&lockCtx->lock_timer = 0;
    lockCtx->lock_mode = 0U;
    check_unlock_sfx:
    if ((lockModeByte != 0) && (lockCtx->lock_mode == 0))
    {
      sithSoundMixer_PlaySound(0x2F9, 0, 0, 1.0f, 0, 0, 0.0f, 0.0f, 0);
    }

    lockCtx->target_handle = lockTargetHandleArg;
    lockCtx->lock_mode = lockModeByte;
  }
}
