/* MATCHING TIER-1 GROUP TU (8 fns): drive_ring_xfer_request + knar_cell_free_reset + str_table_get + rgb_eased_anim_step + record_clone_from_static + color_ramp_state_retarget + obj_flag1_set_inverted + color_ramp_underwater_mode_set
   union 0x41006100..0x410067fc (1788 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_shared_types.h"
#include "f5_ovl_types.h"
#include "f5_ovl_rs3d_types.h"
#include "types.h"

/* --- member 0 (head): drive_ring_xfer_request --- */

typedef struct DriveDirSeg {
    u16 count;
    u16 str_count;
    u32 offsets[1];
} DriveDirSeg;


extern EngineGameState g_engine_game_state;
extern s32 drive_ring_active_slot;
extern DriveDirSeg drive_dir_seg_count;
extern u16 drive_xfer_str_count;
extern s32 xfer_str_pool_p;

extern s32 drive_ring_post_open(void *, s32, void *, u16);
extern void drive_ring_post_close(s32);
extern u8 drive_ring_post_read(void *, s32, s32, s32, void *);
extern void *heap_alloc(u32, u16);

extern s32 heap_free();
extern f32 frame_dt;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern f32 math_ease_in_out_quad(f32 x);
extern void coldtbl_gradient_range_set(f32 a0, f32 a1);
extern void dl_color_bytes_store(u8 r, u8 g, u8 b);
extern void tex_alt_state_flag_set(u8);
extern void mem_zero_dcache(void *, s32);
extern LevelFogPreset rs3d_lo_static_record_table[];

void drive_ring_xfer_request(void *pXferPathPtr) {
    s32 handle;
    u32 sz;
    u8 key;
    u8 *p;

    handle = drive_ring_post_open(0, drive_ring_active_slot, pXferPathPtr, 1);
    drive_ring_post_read(0, handle, 0, 0xC, &drive_dir_seg_count);
    drive_xfer_str_count = drive_dir_seg_count.str_count;
    if (g_engine_game_state.sel_bytes_u.bytes.seg_idx >= drive_dir_seg_count.count) {
        g_engine_game_state.sel_bytes_u.bytes.seg_idx = 0;
    }
    sz = drive_dir_seg_count.offsets[g_engine_game_state.sel_bytes_u.bytes.seg_idx + 1] - drive_dir_seg_count.offsets[g_engine_game_state.sel_bytes_u.bytes.seg_idx];
    xfer_str_pool_p = heap_alloc(sz, 0);
    drive_ring_post_read(0, handle, drive_dir_seg_count.offsets[g_engine_game_state.sel_bytes_u.bytes.seg_idx], sz, ((u32)xfer_str_pool_p));
    drive_ring_post_close(handle);
    p = F5_PTR(u8, xfer_str_pool_p + drive_xfer_str_count * 2);
    sz -= drive_xfer_str_count * 2;
    key = 0xF5;
    while (sz != 0) {
        *p ^= key;
        key ^= *p;
        sz--;
        p++;
    }
}

/* --- member 1: knar_cell_free_reset --- */

void knar_cell_free_reset(void) {
    if (xfer_str_pool_p != 0) {
        heap_free(xfer_str_pool_p);
    }
    xfer_str_pool_p = 0;
}

/* --- member 2: str_table_get --- */

u32 str_table_get(int str_idx)

{
  if ((-1 < str_idx) && (str_idx < (int)(u32)drive_xfer_str_count)) {
    return xfer_str_pool_p + (u32)F5_PTR(u16, xfer_str_pool_p)[str_idx];
  }
  return 0;
}

/* --- member 3: rgb_eased_anim_step --- */
/* @rodata_f32 0x3f800000=kRodata_rgb_eased_anim_step_one_f32 0x4f000000=kRgbEasedAnimStep_UintToFloatBias 0x4f000000=kRodata_rgb_eased_anim_step_two31_f32 0x4f000000=kRodata_rgb_eased_anim_step_two31_f32_b 0x3f333333=kRodata_rgb_eased_anim_step_0p7_f32 0x43480000=kRodata_rgb_eased_anim_step_200_f32 0x41800000=kRodata_rgb_eased_anim_step_16_f32 0x42400000=kRodata_rgb_eased_anim_step_48_f32 0x43000000=kRodata_rgb_eased_anim_step_128_f32 0x42000000=kRodata_rgb_eased_anim_step_32_f32 0x41c00000=kRodata_rgb_eased_anim_step_24_f32 0x4f000000=kRodata_rgb_eased_anim_step_two31_f32_c 0x4f000000=kRodata_rgb_eased_anim_step_two31_f32_d 0x4f000000=kRodata_rgb_eased_anim_step_two31_f32_e 0x42c80000=kRgbEasedAnimStep_MaxAlphaScale 0x42f00000=kRodata_rgb_eased_anim_step_120_f32 */


void rgb_eased_anim_step(Rs3dDriveRingStrObj *pAnimObj) {
    f32 r;
    f32 g;
    f32 b;
    f32 mul;

    if (pAnimObj->ease_t < 1.0f) {
        f32 e;
        pAnimObj->ease_t += frame_dt * pAnimObj->ease_rate;
        if (pAnimObj->ease_t > 1.0f) {
            pAnimObj->ease_t = 1.0f;
        }
        e = math_ease_in_out_quad(pAnimObj->ease_t);
        pAnimObj->cur_color.r = (u32)(e * (f32)(pAnimObj->target_color.r - pAnimObj->start_color.r) + (f32)pAnimObj->start_color.r);
        pAnimObj->cur_color.g = (u32)(e * (f32)(pAnimObj->target_color.g - pAnimObj->start_color.g) + (f32)pAnimObj->start_color.g);
        pAnimObj->cur_color.b = (u32)(e * (f32)(pAnimObj->target_color.b - pAnimObj->start_color.b) + (f32)pAnimObj->start_color.b);
        pAnimObj->cur_fog_near = e * (pAnimObj->target_fog_near - pAnimObj->start_fog_near) + pAnimObj->start_fog_near;
        pAnimObj->cur_fog_far = e * (pAnimObj->target_fog_far - pAnimObj->start_fog_far) + pAnimObj->start_fog_far;
    }

    if (pAnimObj->underwater_mode != 0) {
        f32 d = F5_PTR_GET(wp_ctx_ptr, WpCtx)->v_z;
        r = 16.0f;
        g = 48.0f;
        b = 128.0f;
        coldtbl_gradient_range_set(0.7f / d, 200.0f / d);
    } else {
        f32 d = F5_PTR_GET(wp_ctx_ptr, WpCtx)->v_z;
        f32 a = pAnimObj->cur_fog_near / (d * 32.0f);
        f32 c = pAnimObj->cur_fog_far / (d * 24.0f);
        r = (f32)pAnimObj->cur_color.r;
        g = (f32)pAnimObj->cur_color.g;
        b = (f32)pAnimObj->cur_color.b;
        coldtbl_gradient_range_set(a, c);
    }

    mul = F5_PTR_GET(wp_ctx_ptr, WpCtx)->tint_scale;
    r *= mul;
    g *= mul;
    b *= mul;
    dl_color_bytes_store((u32)r, (u32)g, (u32)b);
    if ((u8)pAnimObj->mode_code_u8 != 0) {
        coldtbl_gradient_range_set(100.0f, 120.0f);
    }
}
/* --- member 4: record_clone_from_static --- */


Rs3dDriveRingStrObj *record_clone_from_static(s32 staticRecIndex) {
    Rs3dDriveRingStrObj *obj = heap_alloc(0x34, 0);
    LevelFogPreset *src;
    s32 b1, b2, b3;
    f32 one;

    mem_zero_dcache(obj, 0x34);
    src = &rs3d_lo_static_record_table[staticRecIndex];
    obj->alt_state = src->fog_enable;
    one = 1.0f;
    b1 = src->fog_r;
    b2 = src->fog_g;
    b3 = src->fog_b;
    obj->cur_color.r = b1;
    obj->cur_color.g = b2;
    obj->cur_color.b = b3;
    obj->cur_fog_near = src->fog_near;
    obj->cur_fog_far = src->fog_far;
    obj->ease_t = one;
    tex_alt_state_flag_set(obj->alt_state);
    return obj;
}
/* --- member 5: color_ramp_state_retarget --- */


void color_ramp_state_retarget(Rs3dDriveRingStrObj *rampStatePtr, Rs3dColor *targetColorPtr, f32 rampValF8Arg, f32 rampValFCArg, f32 rampDurationFArg) {
    if (rampStatePtr->ramp_active != 0) {
        if (rampStatePtr->ease_t == 1.0f) {
            if (targetColorPtr->r != rampStatePtr->cur_color.r ||
                targetColorPtr->g != rampStatePtr->cur_color.g ||
                targetColorPtr->b != rampStatePtr->cur_color.b ||
                rampValF8Arg != rampStatePtr->cur_fog_near ||
                rampValFCArg != rampStatePtr->cur_fog_far) {
                rampStatePtr->start_fog_near = rampStatePtr->cur_fog_near;
                rampStatePtr->target_fog_near = rampValF8Arg;
                rampStatePtr->target_fog_far = rampValFCArg;
                rampStatePtr->start_fog_far = rampStatePtr->cur_fog_far;
                rampStatePtr->start_color = rampStatePtr->cur_color;
                rampStatePtr->target_color = *targetColorPtr;
                rampStatePtr->ease_t = 0.0f;
                rampStatePtr->ease_rate = 1.0f / rampDurationFArg;
            }
        }
    } else {
        rampStatePtr->cur_color = *targetColorPtr;
        rampStatePtr->cur_fog_near = rampValF8Arg;
        rampStatePtr->cur_fog_far = rampValFCArg;
        rampStatePtr->ramp_active = 1;
    }
}
/* --- member 6: obj_flag1_set_inverted --- */

void obj_flag1_set_inverted(Rs3dDriveRingStrObj *obj_ptr, s32 flag_value_to_invert) {
    obj_ptr->mode_code_u8 = (s8) ((flag_value_to_invert & 0xFF) == 0);
}

/* --- member 7: color_ramp_underwater_mode_set --- */

void color_ramp_underwater_mode_set(ColorRampState *ramp, u8 byte_val)
{
  ramp->underwater_mode = byte_val;
}
