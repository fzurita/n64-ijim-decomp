/* MATCHING TIER-1 GROUP TU (7 fns): sithRender_Draw + sithRender_BuildSectorThingList + sithRender_RenderThing + sithRender_UpdateMotionRectGate + sithRender_UpdateProgressGate + sithRender_UpdateScreenFade + sithRender_UpdateWhiteFade
   union 0x41069a00..0x4106a66c (3180 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_world_types.h"
#include "f5_fpu_intrinsics.h"
#include "sith_types.h"

/* --- member 0 (head): sithRender_Draw --- */
extern void pulsed_glow_entry_emit(SithWorldRenderSlotObj *arg0);
extern void velocity_glow_trail_emit(SithWorldRenderSlotObj *ctx);
extern void rgb_eased_anim_step(void *arg0);
extern void camera_motion_probe_ring_build(void *ctx, void *splice_anchor_pp);
extern void particle_pool_tick(void *arg0, void *arg1);
extern void muzzle_slot_lifetime_tick(void *arg0, void *arg1);
extern void proximity_particle_emit_slot_sweep(SithWorldRenderSlotObj *ctx);
extern Node *select_sector_resolution(s32 ctx, void *cam, s32 camPos);
extern void sithRender_BuildSectorThingList();
extern void sithRender_UpdateMotionRectGate();
extern F5_PTR_CELL(SithWorldRenderDstNode) *pos_color_node_list_build(SithWorldRenderSlotObj *arg0);
extern void entry_pool_light_shadow_update(SithWorldRenderSlotObj *world_rec);
extern void actor_type_shadow_quad_build_if(s32 arg0);
extern void target_sticky_lock_update(void *arg0, void *arg1);
extern void mode_b_a_rgb_tint_store(void *ctx, void *head);
extern void glow_trail_transform_build_then_emit(void *arg0, SithWorldRenderModeSub *arg1);
extern void sithRender_UpdateProgressGate(u8 progressUpFlagArg, f32 canvasScaleFloat);
extern void sithRender_UpdateScreenFade();
extern void sithRender_UpdateWhiteFade();
extern void record_table16_timeout_sweep(void *arg0);
extern void record_table64_age_sweep(void *arg0);

extern u32 world_ptr;
extern u8 g_sithCamera_bUseRigCamera;
extern s32 motion_cull_ctx_pp;
extern F5_PTR_CELL(ScaleCtx) g_sithRender_pActiveCameraCtx;
extern s32 sithCamera_pCutsceneCameraState;
extern s32 player_ctrl_ptr;
extern u8 sithCamera_bLetterboxActive;

extern f32 frame_dt;
extern Vec4 sithRender_aSectorClipRects[];
extern u16 sector_resolution_table_fourth[];
extern f32 tint_stage_scale_f;
extern void matrix_scale_mul(SithWorldMat4x3Pad *, f32, f32, f32);
extern void math_scalar_util_3(void *, SithWorldMat4x3Pad *, SithWorldMat4x3Pad *);
extern void distance_fade_alpha_update();
extern s32 cull_range_instance_create(void *, F5Vec3f *);
extern void euler_to_rotation_matrix(SithWorldMat4x3Pad *, F5Vec3f *);
extern s32 instance_tint_blend_update();
extern s32 frustum_rect_visibility_test(F5Vec3f *, f32, f32, f32, f32, f32);
extern void sithRender_RenderThing();
extern void sithThing_MarkSwapEntriesDirty(SithThing *);
extern s32 sithTime_curFrame;
extern void group_entry_nodes_val_set_all(s32, s32);
extern void thing_shadow_update(s8 *, s32);
extern void sithFX_RandomizeSpriteFrame(s8 *);
extern s32 target_pos_quad_node_build(s8 *);
extern s32 sithFX_UpdateDistanceFadeAlpha(s8 *);
extern s32 simple_quad_node_build(s8 *);
extern void sithCog_ThingSendMessageEx(s8 *, s32, s32, s32, s32, s32, s32);
extern s8 sithCog_cutsceneSkipCountdown;
extern s32 wp_ctx_ptr;
extern rdVector3 cull_pos_w0_f;
extern f32 rectsup_gate_f;
extern u32 mode_desc_tbl_pp;
extern u8 g_sith_mempakExpansionEnabled;
extern f32 scene_boot_elapsed_seconds;
extern f32 vec3_length(void *);
extern u32 g_sithDisplay_progressScaleFlags;
extern volatile f32 progress_gate_f;
extern f32 math_ease_in_out_quad(f32);
extern void canvas_scale_word_store(s32);
extern f32 screen_fade_pos_f;
extern f32 screen_fade_rate_f;
extern f32 screen_fade_rate;
extern f32 screen_fade_level;

void sithRender_Draw(s32 worldArg) {
    Node *selectedSector;
    Node *old_head;
    s32 cullCtxValue;
    s32 *pp = &motion_cull_ctx_pp;

    if (g_sithCamera_bUseRigCamera == 0) {
        cullCtxValue = player_ctrl_ptr + 0x64;
    } else {
        cullCtxValue = sithCamera_pCutsceneCameraState;
    }
    *pp = cullCtxValue;
    pulsed_glow_entry_emit(((SithWorldRenderSlotObj *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->glow_sub), void))));
    velocity_glow_trail_emit(((SithWorldRenderSlotObj *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->glow_sub), void))));
    if (*((u8 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->color_ramp), void))) != 0) {
        rgb_eased_anim_step(((u8 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->color_ramp), void))));
    }
    if ((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->ring_build_u32), void)) != NULL) {
        camera_motion_probe_ring_build((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->ring_build_u32), void)), F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx));
    }
    if (*((s32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->particle_pool), void))) != 0) {
        particle_pool_tick(((s32 *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->particle_pool), void))), F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx));
    }
    if (((SithWorldRenderFlagsSub *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->muzzle_obj), void)))->flags_s32 != 0) {
        muzzle_slot_lifetime_tick(((SithWorldRenderFlagsSub *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->muzzle_obj), void))), F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx));
    }
    proximity_particle_emit_slot_sweep(((SithWorldRenderSlotObj *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->glow_sub), void))));
    selectedSector = select_sector_resolution(worldArg, F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx), motion_cull_ctx_pp);
    sithRender_BuildSectorThingList(worldArg);
    sithRender_UpdateMotionRectGate();
    F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx)->glow_node_head = (u32)(pos_color_node_list_build(((SithWorldRenderSlotObj *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->glow_sub), void)))));
    entry_pool_light_shadow_update(((SithWorldRenderSlotObj *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->glow_sub), void))));
    actor_type_shadow_quad_build_if(((s32)((WorldCtx *)world_ptr)->group_rec_base));
    target_sticky_lock_update((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->lock_update_u32), void)), F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx));
    old_head = F5_PTR(Node, F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx)->nodeListHead);
    F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx)->nodeListHead = (u32)(selectedSector);
    selectedSector->next = (u32)old_head;
    if ((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->tint_store_u32), void)) != NULL) {
        if (((SithWorldRenderModeSub *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sub74_ctx), void)))->mode_code_u8 != 0) {
            mode_b_a_rgb_tint_store((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->tint_store_u32), void)), F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx));
        }
    }
    glow_trail_transform_build_then_emit(F5_PTR_GET(g_sithRender_pActiveCameraCtx, ScaleCtx), ((SithWorldRenderModeSub *)(F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->sub74_ctx), void))));
    sithRender_UpdateProgressGate(sithCamera_bLetterboxActive, 14.0f);
    sithRender_UpdateScreenFade();
    sithRender_UpdateWhiteFade();
    record_table16_timeout_sweep((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->table16_recs), void)));
    record_table64_age_sweep((F5_PTR_LOAD(&(((WorldCtx *)world_ptr)->age_sweep_u32), void)));
}
/* --- member 1: sithRender_BuildSectorThingList --- */


void sithRender_BuildSectorThingList(SithVisSweepCtx *pSectorCtx) {
    s32 lit;
    u32 mask = 0;
    u32 i;

    tint_stage_scale_f = frame_dt * 2.42717f;
    for (i = 0; i < F5_PTR(sSithSectorPropHeader, pSectorCtx->s_arg0_sub0_ptr)->sub0_entry_count; i++) {
        u32 bit = i & 0x1F;
        if (bit == 0) {
            mask = pSectorCtx->sector_vis_mask[i >> 5];
            if (mask == 0) {
                i += 0x1F;
                continue;
            }
        }
        if (mask & (1 << bit)) {
            Vec4 *v = &sithRender_aSectorClipRects[sector_resolution_table_fourth[i]];
            f32 vx = v->x;
            f32 vz = v->z;
            f32 vy = v->y;
            f32 vw = v->w;
            u16 idx = pSectorCtx->sector_indices[i];
            SithVisSweepSector *sec;
            SithThing *act;
            DrawRef *dref;
            u16 packed;

            lit = 1;

            if (idx != 0xFFFF) {
                {
                    u32 tmp = F5_PTR(sSithSectorLightItem, pSectorCtx->s_sub68_item_array)[idx].lit_flag_u32 & 8;
                    lit = (tmp == 0);
                }
            }

            sec = &F5_PTR(SithVisSweepSector, pSectorCtx->sectors)[i];
            for (act = F5_PTR(SithSectorActorNode, sec->actors); act != NULL; act = F5_PTR(SithThing, act->pNextThingInSector)) {
                if (!(act->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_INVISIBLE | SITH_TF_DISABLED))) {
                    f32 radius;
                    dref = ((DrawRef *)&act->aux88U.aux88);
                    switch (dref->flags & 7) {
                        case RD_THING_MODEL3:
                            if (cull_range_instance_create(dref, ((F5Vec3f *)&act->pos)) != 0 && ((s32)act->swapEntries) != 0) {
                                sithThing_MarkSwapEntriesDirty(act);
                            }
                            if (F5_PTR(sModelInfo, dref->u.info)->info_flags_u16 & 0x4000) {
                                goto draw_act;
                            }
                            radius = (f32)F5_PTR(sModelInfo, dref->u.info)->bounds_radius_u16 * F5_INV_FX12_F;
                            break;
                        case RD_THING_POLYLINE:
                            radius = *F5_PTR(f32, dref->u.radius_ptr);
                            break;
                        case RD_THING_SPRITE3:
                            {
                            SithActorCombatState *sub = ((SithActorCombatState *)&act->flags2U.flags2);
                            radius = sqrtf((sub->pos.x * sub->pos.x + sub->pos.y * sub->pos.y) * 0.25f);
                            break;
                        }
                        case RD_THING_PARTICLE:
                            radius = act->maxHealth;
                            break;
                        default:
                            continue;
                    }
                    if (frustum_rect_visibility_test(((F5Vec3f *)&act->pos), radius, vx, vy, vz, vw) != 0) {
                    draw_act:
                        if (lit != 0) {
                            dref->flags |= 0x20;
                        } else {
                            dref->flags &= ~0x20;
                        }
                        sithRender_RenderThing(act);
                    }
                }
            }

            if (sec->packed_props != 0) {
                u32 cnt = sec->packed_props >> 10;
                SithVisSweepProp *p = &F5_PTR(SithVisSweepProp, ((WorldCtx *)world_ptr)->gate_table)[sec->packed_props & 0x3FF];
                u32 j;
                for (j = 0; j < cnt; p++, j++) {
                    dref = (DrawRef *)&p->draw;
                    cull_range_instance_create(dref, &p->pos);
                    if (F5_PTR(sPropInst, p->draw.inst) != NULL) {
                        F5Vec3f *ppos = &p->pos;
                        if (frustum_rect_visibility_test(ppos, (f32)F5_PTR(sModelInfo, p->draw.info)->bounds_radius_u16 * F5_INV_FX12_F, vx, vy, vz, vw) != 0) {
                            SithWorldMat4x3Pad *mat = (SithWorldMat4x3Pad *)((SithWorldMat4x3Pad *)F5_PTR(sPropInst, p->draw.inst)->mat)->sub_mat;
                            if (mat->pos.x != p->pos.x || mat->pos.y != p->pos.y || mat->pos.z != p->pos.z) {
                                euler_to_rotation_matrix(mat, &p->rot);
                                math_scalar_util_3(&((u8 (*)[0x30])(u32)F5_PTR(SithVisSweepMeshMgr, ((WorldCtx *)world_ptr)->mesh_mgr)->util_3_u8)[F5_PTR(sPropInst, p->draw.inst)->util_3_u8_idx], mat, mat);
                                matrix_scale_mul(mat, 0.0625f, 0.0625f, 0.0625f);
                                mat->pos.x = p->pos.x;
                                mat->pos.y = p->pos.y;
                                mat->pos.z = p->pos.z;
                            }
                            distance_fade_alpha_update(dref, ppos);
                            if (p->draw.visible != 0) {
                                if (lit != 0) {
                                    p->draw.flags |= 0x20;
                                } else {
                                    p->draw.flags &= ~0x20;
                                }
                                instance_tint_blend_update(0, dref, sec);
                            }
                        }
                    }
                }
            }
        }
    }
}
/* --- member 2: sithRender_RenderThing --- */


void sithRender_RenderThing(s8 *actorPtr) {
    s8 *renderSubPtr = actorPtr + 0x88;
    u8 renderTypeByte;
    s32 visibleFlag = 0;
    f32 actorPosZ;

    ((SithThing *)actorPtr)->last_update_frame = sithTime_curFrame;
    ((SithThing *)actorPtr)->orient.dvec.x = ((SithThing *)actorPtr)->pos.x;
    ((SithThing *)actorPtr)->orient.dvec.y = ((SithThing *)actorPtr)->pos.y;
    ((SithThing *)actorPtr)->orient.dvec.z = ((SithThing *)actorPtr)->pos.z;
    renderTypeByte = ((SithThing *)(renderSubPtr - 0x88))->aux90U.aux90;
    switch (renderTypeByte & 7) {
    case RD_THING_MODEL3:
        {
            s32 val = ((SithThing *)(renderSubPtr - 0x88))->render_group;
            if (val != 0) {
                s8 *ptr;
                if (*F5_PTR_LOAD(&((SithThing *)actorPtr)->aux88U.aux88p, u16) & 0x2000) {
                    WorldGlowCtx *glow = F5_PTR_LOAD(&((WorldCtx *)world_ptr)->glow_sub, WorldGlowCtx);
                    if (glow->out_count < glow->out_cap) {
                        u16 idx = glow->out_count;
                        s32 arr = glow->out_recs;
                        ((SithThing *)(renderSubPtr - 0x88))->aux90U.aux90 = renderTypeByte | 0x20;
                        group_entry_nodes_val_set_all(val, arr + idx * 0x194);
                        idx = glow->out_count++;
                        F5_PTR_STORE((glow->entry_ptrs + idx * 4), s8, actorPtr);
                    } else {
                        group_entry_nodes_val_set_all(val, 0);
                    }
                }
                distance_fade_alpha_update(renderSubPtr, (s8 *)&((SithThing *)actorPtr)->pos);
                visibleFlag = instance_tint_blend_update(actorPtr, renderSubPtr, ((SithThing *)actorPtr)->inSector.sectorIndex);
                ptr = F5_PTR(s8, ((SithThing *)actorPtr)->pShadowNodes);
                if (ptr != 0 && !(((SithThing *)ptr)->type & 8)) {
                    thing_shadow_update(actorPtr, 0);
                }
            }
        }
        break;
    case RD_THING_POLYLINE:
        sithFX_RandomizeSpriteFrame(actorPtr);
        visibleFlag = target_pos_quad_node_build(actorPtr);
        break;
    case RD_THING_SPRITE3:
        visibleFlag = sithFX_UpdateDistanceFadeAlpha(actorPtr);
        break;
    case RD_THING_PARTICLE:
        visibleFlag = simple_quad_node_build(actorPtr);
        break;
    }
    actorPosZ = 0.0f;
    ((SithThing *)actorPtr)->orient.dvec.z = actorPosZ;
    ((SithThing *)actorPtr)->orient.dvec.y = actorPosZ;
    ((SithThing *)actorPtr)->orient.dvec.x = actorPosZ;
    if ((((((SithThing *)actorPtr)->flagsU.flags >> 0x14) ^ 1) & 1) & (visibleFlag != 0)) {
        if (((SithThing *)actorPtr)->flagsU.flags & SITH_TF_COGLINKED) {
            sithCog_ThingSendMessageEx(actorPtr, 0, SITHCOG_MSG_SIGHTED, 0, 0, 0, 0);
        }
        if (((SithThing *)actorPtr)->controlType == SITH_CT_AI) {
            s8 *p = (s8 *)F5_PTR(SithAIControlBlock, ((SithThing *)actorPtr)->pAIControl);
            if (p != 0) {
                ((SithAIControlBlock *)p)->modeU.mode &= ~SITHAI_MODE_SLEEPING;
            }
        }
        ((SithThing *)actorPtr)->flagsU.flags |= SITH_TF_SEEN;
    }
}
/* --- member 3: sithRender_UpdateMotionRectGate --- */


void sithRender_UpdateMotionRectGate(void) {
    SithVec3Padded vec;

    if (sithCog_cutsceneSkipCountdown == -1) {
        if ((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->count_u32 != 0 || ((SithCameraMotionWorld *)((WorldCtx *)world_ptr)->mesh_mgr)->mesh_count_u16 != 0) {
            vec.x = cull_pos_w0_f.x - (F5_PTR_LOAD((&motion_cull_ctx_pp), rdVector3))->x;
            vec.y = cull_pos_w0_f.y - (F5_PTR_LOAD((&motion_cull_ctx_pp), rdVector3))->y;
            vec.z = cull_pos_w0_f.z - (F5_PTR_LOAD((&motion_cull_ctx_pp), rdVector3))->z;
            if (vec3_length(&vec) > 0.5f) {
                rectsup_gate_f = 0.0001f;
            }
            if ((((ModeTableEntry *)mode_desc_tbl_pp)->mode_flags & 8) && g_sith_mempakExpansionEnabled == 0 && ((F5_PTR_LOAD((&wp_ctx_ptr), WpCtx))->count_u32 >= 8U || ((SithCameraMotionWorld *)((WorldCtx *)world_ptr)->mesh_mgr)->mesh_count_u16 >= 8U)) {
                if (scene_boot_elapsed_seconds > 3.0f) {
                    rectsup_gate_f = 0.0001f;
                }
            }
        }
    }
    cull_pos_w0_f = *(F5_PTR_LOAD((&motion_cull_ctx_pp), rdVector3));
    scene_boot_elapsed_seconds += frame_dt;
}
/* --- member 4: sithRender_UpdateProgressGate --- */
/* MATCHING TIER-1 C FUNCTION: sithRender_UpdateProgressGate @ 0x4106a470 (192 B, profile=gcc295_fpfix_o2_r4k_cop1_gas0) */


void sithRender_UpdateProgressGate(u8 progressUpFlagArg, f32 canvasScaleFloat) {
    f32 val;

    if (g_sithDisplay_progressScaleFlags & 0x40) {
        canvasScaleFloat += canvasScaleFloat;
    }
    if (progressUpFlagArg != 0) {
        val = progress_gate_f + (frame_dt * 3.5f);
        if (!(val < 1.0f)) {
            val = 1.0f;
        }
    } else {
        val = progress_gate_f - (frame_dt * 3.5f);
        if (!(val > 0.0f)) {
            val = 0.0f;
        }
    }
    progress_gate_f = val;
    canvas_scale_word_store((s32)(math_ease_in_out_quad(*(f32 *)&progress_gate_f) * canvasScaleFloat));
}

/* --- member 5: sithRender_UpdateScreenFade --- */
/* @rodata_f32 0x3f800000=kRodata_tick_screen_fade_position_and_clamp_one_f32 */

void sithRender_UpdateScreenFade(void) {
    f32 newFadePos;

    if (screen_fade_rate_f != 0.0f) {
        newFadePos = screen_fade_pos_f + (screen_fade_rate_f * frame_dt);
        screen_fade_pos_f = newFadePos;
        if (newFadePos < 0.0f) {
            screen_fade_pos_f = 0.0f;
        }
        if (screen_fade_pos_f > 1.0f) {
            screen_fade_pos_f = 1.0f;
        }
        if ((screen_fade_pos_f == 0.0f) || (screen_fade_pos_f == 1.0f)) {
            screen_fade_rate_f = 0.0f;
        }
        F5_PTR(WpCtx, wp_ctx_ptr)->tint_scale = (f32)screen_fade_pos_f;
    }
}

/* --- member 6: sithRender_UpdateWhiteFade --- */
/* @rodata_f32 0x3f800000=fade_white_overlay_bytes_fade_level 0x437f0000=fade_white_overlay_bytes_fade_level_first */

void sithRender_UpdateWhiteFade(void) {
    f32 newFadeLevel;
    f32 easedByteFloat;
    s32 overlayByteValue;

    if (screen_fade_level > 0.0f) {
        newFadeLevel = screen_fade_level - (frame_dt * screen_fade_rate);
        screen_fade_level = newFadeLevel;
        if (newFadeLevel < 0.0f) {
            screen_fade_level = 0.0f;
        }
        easedByteFloat = math_ease_in_out_quad(1.0f - screen_fade_level) * 255.0f;
        F5_PTR(WpCtx, wp_ctx_ptr)->tint_base_r = 0xFF;
        overlayByteValue = (s32) easedByteFloat;
        F5_PTR(WpCtx, wp_ctx_ptr)->tint_base_g = (s8) overlayByteValue;
        F5_PTR(WpCtx, wp_ctx_ptr)->tint_base_b = (s8) overlayByteValue;
    }
}
