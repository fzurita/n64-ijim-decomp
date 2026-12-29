/* MATCHING TIER-1 GROUP TU (22 fns): load_level_cog_link_tables + send_level_reset_messages_to_cogs + sithCog_ProcessCogs + sithCog_ProcessCog + cog_linked_send_by_target + apply_level_reset_cog_message_kthg_sweep_and_actor_health_floor + hud_state_force_update + clear_level_reset_gate_byte_and_latch_cog_pointer + resolve_world_table_entry_ptr_by_index + sithCog_SendMessageEx + sithCog_BroadcastMessageEx + sithCog_ThingSendMessageEx + sithCog_SectorSendMessageEx + sithCog_SurfaceSendMessageEx + send_cog_message6_for_slot_to_thing + relay_one_coglink_table_entry_to_draw_entry + sithCog_UpdateThingTimer + clear_last_dispatched_cog_msg_type + was_cog_msg_dispatched_since_clear + is_latch_cog_record_executed_byte_nonzero + tile_ptr_pair_fill + cog_msg_result_accumulate
   union 0x41048ca0..0x4104a944 (7332 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_ai_types.h"
#include "types.h"

/* --- member 0 (head): load_level_cog_link_tables --- */


 /* sizeof == 0x1FC */


extern void sprintf(char *, const char *, ...);
extern void * res_load_by_name();
extern s32 get_string_length(char *);
extern void *cgso_asset_ctx_construct(void);
extern void gate_tick_clamp_calc(s32, void *, s32, s32);
extern void sixteen_cell_yield_sweep(void);
extern u32 relay_one_coglink_table_entry_to_draw_entry();
extern u32 world_ptr;
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;

extern void apply_level_reset_cog_message_kthg_sweep_and_actor_health_floor();
extern s32 sithCog_SendMessageEx();
extern void sithCog_BroadcastMessageEx();
extern u8 cog_level_reset_gate_flag;
extern u32 g_sithCog_pUiControlCog;
extern void sithCog_ProcessCog();
extern void hud_state_force_update(SithCogMsgNode *pCogRecord, u8 forceFlagByte);
extern f32 frame_dt;
extern s8 sithCog_cutsceneSkipCountdown;
extern u8 sithCamera_bCutsceneCamActive;
extern f32 mode_adv_timer_f;
extern u8 sithCamera_bCutsceneDisabled;
extern f32 gate_thresh_f;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern f32 time_accum_f;
extern s32 sithSoundMixer_IsChannelActive(SithThing *);
extern s32 *sithAnimate_GetAnim(SithThing *);
extern f32 sithWeapon_GetMountWait(void);
extern void sithCogExec_Execute(SithCogMessageTarget *);
extern void tile_ptr_pair_fill();
extern void sithCogExec_ExecuteMessage();
extern s32 cog_msg_result_accumulate();
extern s8 cog_last_dispatched_msg_type;
extern void heap_free(void *ptr);
extern void c_memcpy();
extern s32 hud_quick_slot_assign(void *obj, s32 idx, u32 key, u8 *found_ptr, u8 do_commit);
extern void sithThing_DestroyThing(void *entry);
extern s16 sithInventory_GetInventory(s32 slot_idx);
extern s32 sithInventory_IsInventoryAvailable(s32 arg0);
extern s32 mode_cell_ptr;
extern EngineGameState g_engine_game_state;
extern u8 g_hud_saved_quick_slots[];
extern u8 pak_eeprom_staging_bytes[];
extern u8 g_sith_checkpointFlagsBuf[];
extern s32 hud_slot_item_get(s32, s32);
extern u8 hud_config_dirty_flag;
extern s32 sithSector_GetSectorIndex(s32);
extern s32 sithThing_GetThingIndex(s32);
extern SithTileObj *tile_ptr_by_index(u16);

u16 *load_level_cog_link_tables(s32 levelNumWord) {
    char pathBufArr[64];
    u16 *halfPtr;
    SithCogWpTriIndices *cogWpTriIndices;
    u32 i;
    s32 prev;
    s32 val;
    u32 cnt;

    sprintf(pathBufArr, "level/l%02ld/cogp", levelNumWord);
    halfPtr = res_load_by_name(pathBufArr);
    pathBufArr[get_string_length(pathBufArr) - 1] = 'o';
    F5_PTR_STORE(&((WorldCtx *)world_ptr)->cog_offsets, u16, res_load_by_name(pathBufArr));
    sprintf(pathBufArr, "level/l%02ld/clnk", levelNumWord);
    F5_PTR_STORE(&((WorldCtx *)world_ptr)->cog_links, SithCogWpTriIndices, (SithCogWpTriIndices *)res_load_by_name(pathBufArr));
    ((WorldCtx *)world_ptr)->tile_ctx = cgso_asset_ctx_construct();
    gate_tick_clamp_calc(4, (void *)relay_one_coglink_table_entry_to_draw_entry, 0, 2);
    sixteen_cell_yield_sweep();

    ((WorldCtx *)world_ptr)->cog_count = F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->cog_count;
    cogWpTriIndices = &((SithCogWpTriIndices *)((WorldCtx *)world_ptr)->cog_links)[F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->surfLinkStartIdx];
    for (i = 0; i < F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->num_surf_links; i++, cogWpTriIndices++) {
        SithCogStateFlags *b = &F5_PTR(SithCogStateFlags, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[F5_U32_LO16(&F5_PTR(SithCogWpEdgePair, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[cogWpTriIndices->link_idx])];
        b->flags_u8 |= 0x40;
    }

    if (F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->id_u16 != 0) {
        SithCogWpEdgePair *p;
        sprintf(pathBufArr, "level/l%02ld/cp2s", levelNumWord);
        ((WorldCtx *)world_ptr)->cog_remap = (u32)(SithCogWpEdgePair *)res_load_by_name(pathBufArr);
        p = F5_PTR(SithCogWpEdgePair, ((WorldCtx *)world_ptr)->cog_remap);
        for (i = 0; i < F5_PTR_LOAD(&F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr, SithCogWaypointRec)->id_u16; i++, p++) {
            SithCogStateFlags *b = &F5_PTR(SithCogStateFlags, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[F5_U32_LO16(&F5_PTR(SithCogWpEdgePair, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[p->source_id_word])];
            if (b->flags_u8 & 0x40) {
                b->flags_u8 |= 0x80;
            }
        }
    }

    prev = -1;
    val = 0;
    cogWpTriIndices = &((SithCogWpTriIndices *)((WorldCtx *)world_ptr)->cog_links)[F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->thingLinkStartIdx];
    cnt = F5_PTR(SithCogWaypointRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->numThingLinks;
    for (i = 0; i < cnt; i++) {
        u16 idx = cogWpTriIndices->link_idx;
        cogWpTriIndices++;
        if (idx != prev) {
            val = i;
            prev = idx;
        }
        F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[idx].cogLinkIdx = val;
    }
    return halfPtr;
}
/* --- member 1: send_level_reset_messages_to_cogs --- */


void send_level_reset_messages_to_cogs(void) {
    u32 i;

    cog_level_reset_gate_flag = 1;
    sithCog_BroadcastMessageEx(SITHCOG_MSG_STARTUP, 0, 0, 0, 0, 0, 0, 0, 0);
    apply_level_reset_cog_message_kthg_sweep_and_actor_health_floor(g_sithCog_pUiControlCog);
    for (i = 0; i < ((WorldCtx *)world_ptr)->thing_count; i++) {
        SithThing *e = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[i];
        if (e->pCog != 0 && !(e->flagsU.flags_s & SITH_TF_DESTROYED)) {
            sithCog_SendMessageEx(e->pCog, SITHCOG_MSG_INITIALIZED, 3, e->idx, 0, 0, 0, 0, 0, 0, 0);
            sithCog_SendMessageEx(e->pCog, SITHCOG_MSG_CREATED, 3, e->idx, 0, 0, 0, 0, 0, 0, 0);
        }
    }
}

/* --- member 2: sithCog_ProcessCogs --- */


void sithCog_ProcessCogs(void) {
    u32 i;

    for (i = 0; i < ((WorldCtx *)world_ptr)->cog_count; i++) {
        sithCog_ProcessCog(((WorldCtx *)world_ptr)->cog_nodes + *(u16 *)(i * 2 + ((WorldCtx *)world_ptr)->cog_offsets));
    }
    if (sithCog_cutsceneSkipCountdown == -1 &&
        ((F5_PHYS0_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->active_state == 0 || F5_PHYS0_PTR(SithCogMsgNode, g_sithCog_pUiControlCog)->mode_code != SITHCOG_MSG_USER2) &&
         sithCamera_bCutsceneCamActive == 0)) {
        if (sithCamera_bCutsceneDisabled != 0) {
            mode_adv_timer_f = 0.0f;
        }
        mode_adv_timer_f += frame_dt;
        if (3.0f < mode_adv_timer_f) {
            hud_state_force_update(g_sithCog_pUiControlCog, 0);
            mode_adv_timer_f = 0.0f;
        }
    }
}

/* --- member 3: sithCog_ProcessCog --- */


void sithCog_ProcessCog(SithCogMessageTarget *pCog) {
    SithThing *p;
    if ((pCog->flags_u8 & 4) && (f32)pCog->p_cog <= gate_thresh_f) {
        pCog->p_cog = (u32)(gate_thresh_f + (f32)pCog->pulse_interval);
        sithCog_SendMessageEx(pCog, SITHCOG_MSG_PULSE, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    if ((pCog->flags_u8 & 8) && (f32)pCog->msecTimerTimeout <= gate_thresh_f) {
        pCog->flags_u8 &= ~8;
        pCog->msecTimerTimeout = 0;
        sithCog_SendMessageEx(pCog, SITHCOG_MSG_TIMER, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    }
    switch (pCog->status) {
    case SITHCOG_STATUS_SLEEPING:
        if ((f32)pCog->target_ptr_view.u < gate_thresh_f) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_PLAYER_TO_STOP:
        if (F5_PTR(SithThing, (F5_PTR_LOAD((&cur_actor_ptr), SithAIControlBlock))->pOwner)->moveStatusU.moveStatus == SITHPLAYERMOVE_STILL) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_THING_TO_STOP:
        if ((F5_PTR(SithCogTargetActor, pCog->target_ptr_view.p)->flags_u8 & 3) == 0) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_SOUND_TO_STOP:
        if (sithSoundMixer_IsChannelActive(F5_PTR(SithCogTargetActor, pCog->target_ptr_view.p)) == 0) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_KEYFRAME_TO_STOP:
        {
        s32 fc = pCog->target_sig;
        if (!(F5_PTR(SithCogTargetActor, pCog->target_ptr_view.p)->flags_u32 & 2) || F5_PTR(SithCogTargetActor, pCog->target_ptr_view.p)->keyframe_id != fc) {
            sithCogExec_Execute(pCog);
        }
        break;
    }
    case SITHCOG_STATUS_WAITING_ANIMATION_TO_STOP:
        if (sithAnimate_GetAnim(F5_PTR(SithCogTargetActor, pCog->target_ptr_view.p)) == 0) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_AI_TO_STOP:
        p = F5_PTR(SithThing, pCog->target_ptr_view.p);
        if (p == 0 || p->type == 0 || F5_PTR(SithAIControlBlock, p->pAIControl) == 0 || !(F5_PTR(SithAIControlBlock, p->pAIControl)->modeU.mode & (SITHAI_MODE_MOVING | SITHAI_MODE_TURNING))) {
            sithCogExec_Execute(pCog);
        }
        break;
    case SITHCOG_STATUS_WAITING_ACTOR_WEAPON_DESELECT_FINISH:
        p = F5_PTR(SithThing, pCog->target_ptr_view.p);
        if (p->deselectedWeaponID == -1) {
            f32 *tp = &time_accum_f;
            if (sithWeapon_GetMountWait() <= *tp) {
                sithCogExec_Execute(pCog);
            }
        }
        break;
    case SITHCOG_STATUS_STOPPED:
    case SITHCOG_STATUS_EXECUTING:
    case SITHCOG_STATUS_EXECUTION_SUSPENDED:
        break;
    default:
        sithCogExec_Execute(pCog);
        break;
    }
}
/* --- member 4: cog_linked_send_by_target --- */


static inline s32 send_cog_msg(
    SithCogMsgNode *cog,
    s32 msg,
    s32 source_type,
    u16 source_id,
    s32 sender_type,
    s32 sender_id,
    u8 link_id,
    s32 p0,
    s32 p1,
    s32 p2,
    s32 p3)
{
    F5_PTR_CELL(void) obj;
    F5_PTR_CELL(void) entry;

    if (cog_level_reset_gate_flag == 0) {
        return 0;
    }

    tile_ptr_pair_fill(cog, &obj, &entry, msg);
    cog_last_dispatched_msg_type = msg;
    if (F5_PTR_GET(entry, void) != NULL) {
        cog->link_id = link_id;
        cog->source_id = source_id;
        cog->source_type = source_type;
        cog->sender_id = sender_id;
        cog->sender_type = sender_type;
        cog->p0 = p0;
        cog->p1 = p1;
        cog->p2 = p2;
        cog->p3 = p3;
        cog->ret = -9999;

        if (msg == SITHCOG_MSG_CROSSED) {
            WpCtx *wp = F5_PTR_GET(wp_ctx_ptr, WpCtx);
            u32 off = F5_U32_LO16(&F5_PTR(SithCogWpEdgePair, wp->portal_lists)[source_id]) << 1;
            if (F5_PTR(u8, wp->portals)[off] & 0x80) {
                u32 k;
                SithCogWpEdgePair *p = F5_PTR(SithCogWpEdgePair, ((WorldCtx *)world_ptr)->cog_remap);
                for (k = 0; k < F5_PTR(SithCogWpCountBlock, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->count; p++, k++) {
                    if (p->source_id_word == source_id) {
                        cog->source_id = p->linkOffset;
                        break;
                    }
                }
                if (k == F5_PTR(SithCogWpCountBlock, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->count) {
                    return -9999;
                }
            }
        }

        sithCogExec_ExecuteMessage(cog, F5_PTR_GET(obj, void), F5_PTR_GET(entry, void));
        return cog->ret;
    }

    return -9999;
}

s32 cog_linked_send_by_target(
    SithLinkRec *links,
    u32 count,
    s32 target_id,
    s32 source_type,
    SithThing *sender,
    s32 msg,
    s32 p0,
    s32 p1,
    s32 p2,
    s32 p3)
{
    s32 res;
    s32 sender_id;
    s32 sender_type;
    s32 mask;
    s32 idx;

    res = (msg == SITHCOG_MSG_DAMAGED) ? p0 : 0;
    if (sender != NULL) {
        sender_id = sender->idx;
        sender_type = 3;
        mask = 1 << sender->type;
    } else {
        sender_id = -1;
        sender_type = 0;
        mask = 1;
    }
    if (msg == SITHCOG_MSG_KILLED) {
        mask = -1;
    }

    idx = 0;
    if (source_type == 3) {
        SithThing *ent = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[target_id];
        if (((SithCogMsgNode *)ent->pCog) != NULL) {
            s32 val = send_cog_msg(F5_PTR(SithCogMsgNode, ent->pCog), msg, source_type, ent->idx, sender_type, sender_id, 0, p0, p1, p2, p3);
            res = cog_msg_result_accumulate(res, val, msg, &p0);
        }
        if (F5_PTR(SithCogMsgNode, ent->pCaptureCog) != NULL) {
            s32 val = send_cog_msg(F5_PTR(SithCogMsgNode, ent->pCaptureCog), msg, 3, ent->idx, sender_type, sender_id, 0, p0, p1, p2, p3);
            res = cog_msg_result_accumulate(res, val, msg, &p0);
        }
        idx = ent->cogLinkIdx;
        if (idx == -1) {
            return res;
        }
        links += idx;
    }

    for (; (u32)idx < count && links->id <= target_id; idx++, links++) {
        if (links->id == target_id && (links->mask & mask)) {
            SithCogMsgNode *cog = (SithCogMsgNode *)(F5_PTR(u8, ((WorldCtx *)world_ptr)->cog_nodes) + ((u16 *)((WorldCtx *)world_ptr)->cog_offsets)[links->cog_idx]);
            s32 val = send_cog_msg(cog, msg, source_type, links->id, sender_type, sender_id, links->link_id, p0, p1, p2, p3);
            res = cog_msg_result_accumulate(res, val, msg, &p0);
        }
    }

    return res;
}
/* --- member 5: apply_level_reset_cog_message_kthg_sweep_and_actor_health_floor --- */


static inline s32 sithCog_SendMessageExInline(
    SithCogMsgNode *cog,
    s32 msg,
    s32 source_type,
    u16 source_id,
    s32 sender_type,
    s32 sender_id,
    u8 link_id,
    s32 p0,
    s32 p1,
    s32 p2,
    s32 p3)
{
    s32 obj;
    s32 entry;

    if (cog_level_reset_gate_flag == 0) {
        return 0;
    }

    tile_ptr_pair_fill(cog, &obj, &entry, msg);
    cog_last_dispatched_msg_type = msg;
    if (entry != 0) {
        cog->link_id = link_id;
        cog->source_id = source_id;
        cog->source_type = source_type;
        cog->sender_id = sender_id;
        cog->sender_type = sender_type;
        cog->p0 = p0;
        cog->p1 = p1;
        cog->p2 = p2;
        cog->p3 = p3;
        cog->ret = -0x270F;

        if (msg == SITHCOG_MSG_CROSSED) {
            SithWpCtxView *wp = (SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx);
            u32 off = F5_U32_LO16(&F5_PTR(SithCogWpEdgePair, wp->portal_lists)[source_id]) << 1;
            if (F5_PTR(u8, wp->u8_array)[off] & 0x80) {
                u32 k;
                SithCogWpEdgePair *p = F5_PTR(SithCogWpEdgePair, ((WorldCtx *)world_ptr)->cog_remap);
                for (k = 0; k < F5_PTR(SithCogResetWpBlock, ((SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->pSub0)->count10E; p++, k++) {
                    if (p->source_id_word == source_id) {
                        cog->source_id = p->linkOffset;
                        break;
                    }
                }
                if (k == F5_PTR(SithCogResetWpBlock, ((SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->pSub0)->count10E) {
                    return -0x270F;
                }
            }
        }

        sithCogExec_ExecuteMessage(cog, F5_PTR_GET(obj, void), F5_PTR_GET(entry, void));
        return cog->ret;
    }

    return -0x270F;
}

void apply_level_reset_cog_message_kthg_sweep_and_actor_health_floor(SithCogMsgNode *pCog) {
    char cogMsgBuf[0x40];
    u16 *res;
    u16 i;
    SithThing *ent;

    if (pCog != (void *)0) {
        u8 byteVal = g_engine_game_state.difficulty20;
        s32 val2 = ((s32)g_engine_game_state.difficulty10);
        s32 val3 = ((s32)g_engine_game_state.cog_state_word);

        sithCog_SendMessageExInline(pCog, SITHCOG_MSG_USER2, 0, 0, 0, 0, 0, val2, byteVal, val3, 0);

        c_memcpy(g_sith_checkpointFlagsBuf, g_sith_checkpointFlagsBuf - 0x1B, 0x16);
        c_memcpy(g_sith_checkpointFlagsBuf + 0x16, g_sith_checkpointFlagsBuf - 0x3A, 8);
        sprintf(cogMsgBuf, "level/l%02ld/kthg", mode_cell_ptr);
        res = res_load_by_name(cogMsgBuf);

        for (i = 0; i < F5_PTR(SithCogResetWpBlock, ((SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->pSub0)->count30; i++) {
            if (((u32 *)(g_sith_checkpointFlagsBuf - 0x3A))[i >> 5] & (1 << (i & 0x1F))) {
                ent = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[res[i]];
                if (ent->flagsU.flags & SITH_TF_COGLINKED) {
                    s32 msg = SITHCOG_MSG_KILLED;
                    if ((F5_PTR(SithCogMsgNode, ent->pCaptureCog) != (void *)0) || (((SithCogMsgNode *)ent->pCog) != (void *)0) || (ent->cogLinkIdx != -1)) {
                        SithCogResetWpBlock *wp = F5_PTR(SithCogResetWpBlock, ((SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->pSub0);
                        cog_linked_send_by_target(&((SithLinkRec *)((WorldCtx *)world_ptr)->cog_links)[wp->idx_u16], wp->by_target_u16, ent->idx, 3, (void *)0, msg, 0, 0, 0, 0);
                    }
                }
                sithThing_DestroyThing(ent);
            }
        }
        heap_free(res);

        {
            u16 base_idx = mode_cell_ptr * 10;
            for (i = 0; i < 10; i++) {
                s32 bit = base_idx + i;
                if ((pak_eeprom_staging_bytes[bit >> 3] >> (bit & 7)) & 1) {
                    SithThingMeshHeader *sub;
                    ent = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[F5_PTR(SithCogResetWpBlock, ((SithWpCtxView *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->pSub0)->key_thing_indices[i]];
                    sub = F5_PTR(SithThingMeshHeader, ent->aux88U.aux88p);
                    if ((mode_cell_ptr != 0x10 || (sub->masked_id_or_flag_word & 0xFFF) != 0x426) &&
                        (mode_cell_ptr != 9 || (sub->masked_id_or_flag_word & 0xFFF) != 0x196)) {
                        ent->flagsU.flags |= SITH_TF_DESTROYED;
                    }
                }
            }
        }

        {
            f32 val;
            ent = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
            if (g_engine_game_state.health_floor >= 0x50) {
                val = (f32)g_engine_game_state.health_floor;
            } else {
                val = 80.0f;
            }
            ent->health = val;
            if (g_engine_game_state.cog_health_msg_en != 0) {
                sithCog_SendMessageExInline(F5_PTR(SithCogMsgNode, ent->pCog), SITHCOG_MSG_USER6, 0, 0, 0, 0, 0, 0, 0, 0, 0);
                if (ent->health < 333.0f) {
                    ent->health = 333.0f;
                }
            }
        }

        for (i = 0; i < 3; i++) {
            u8 slot = g_hud_saved_quick_slots[i];
            if ((sithInventory_GetInventory(slot) == 0) || (sithInventory_IsInventoryAvailable(slot) == 0)) {
                slot = 0;
            }
            hud_quick_slot_assign(F5_PTR(void, ((WorldCtx *)world_ptr)->sprite_tex), i + 2, slot, (u8 *)0, 1);
        }
    }
}
/* --- member 6: hud_state_force_update --- */


void hud_state_force_update(SithCogMsgNode *pCogRecord, u8 forceFlagByte)
{
  s32 val;
  s32 val2;
  SithThing *actor;
  u8 t;
  s32 i;
  int copySrcOffWord;
  u8 *p;
  if (pCogRecord == ((SithCogMsgNode *) 0))
  {
    return;
  }
  actor = F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing);
  if (actor->flagsU.flags & (SITH_TF_DESTROYED | SITH_TF_DYING))
  {
    return;
  }
  t = actor->moveStatusU.moveStatus;
  if ((t == 0xF) || (t == 0x3E))
  {
    return;
  }
  if ((t == 0x5A) || (t == 0x10))
  {
    return;
  }
  if (t == 0x11)
  {
    return;
  }
  if (cog_level_reset_gate_flag != 0)
  {
    tile_ptr_pair_fill(pCogRecord, &val, &val2, SITHCOG_MSG_USER3);
    cog_last_dispatched_msg_type = 0x1E;
    if (val2 != 0)
    {
      do
      {
        pCogRecord->link_id = 0;
        pCogRecord->source_id = 0;
        pCogRecord->source_type = 0;
        pCogRecord->sender_id = 0;
        pCogRecord->sender_type = 0;
        pCogRecord->p0 = 0;
        pCogRecord->p1 = 0;
        pCogRecord->p2 = 0;
        pCogRecord->p3 = 0;
        pCogRecord->ret = -0x270F;
      }
      while (0);
      sithCogExec_ExecuteMessage(pCogRecord, val, val2);
    }
  }
  if ((hud_config_dirty_flag != 0) | (forceFlagByte != 0))
  {
    c_memcpy(pak_eeprom_staging_bytes, pak_eeprom_staging_bytes + 0x1B, 0x16);
    c_memcpy(pak_eeprom_staging_bytes - 0x1F, pak_eeprom_staging_bytes + (copySrcOffWord = 0x31), 8);
    p = pak_eeprom_staging_bytes - 0x37;
    p[0x21] = (actor->flags2U.flags2 >> 0xD) & 1;
    *((s16 *) (p + 0x22)) = (s16) ((u32) actor->health);
  }
  for (i = 0; i < 3; i++)
  {
    ((s8 *)g_hud_saved_quick_slots)[i] = hud_slot_item_get(((s32)((WorldCtx *)world_ptr)->sprite_tex), i + 2);
  }

}
/* --- member 7: clear_level_reset_gate_byte_and_latch_cog_pointer --- */

void clear_level_reset_gate_byte_and_latch_cog_pointer(void)

{
  cog_level_reset_gate_flag = 0;
  g_sithCog_pUiControlCog = 0;
  return;
}

/* --- member 8: resolve_world_table_entry_ptr_by_index --- */


u32 resolve_world_table_entry_ptr_by_index(u32 entry_index) {
    if (entry_index <= 0x1E) {
        return ((s32)((WorldCtx *)world_ptr)->cog_nodes) + ((u16 *)((WorldCtx *)world_ptr)->cog_offsets)[(F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(WpInner)), WpInner))->count_s16[entry_index]];
    }
    return 0;
}
/* --- member 9: sithCog_SendMessageEx --- */


s32 sithCog_SendMessageEx(SithCogMsgNode *tileObj, s32 modeWord, s32 f12InitWord, s32 f14InitWord, s32 f13InitWord, s32 f16InitWord, s32 f18InitWord, s32 f2CInitWord, s32 f30InitWord, s32 f34InitWord, s32 f38InitWord) {
    s32 tilePairOutA;
    s32 tilePairOutB;

    if (cog_level_reset_gate_flag == 0) {
        return 0;
    }
    tile_ptr_pair_fill(tileObj, &tilePairOutA, &tilePairOutB, modeWord);
    cog_last_dispatched_msg_type = (u8)modeWord;
    if (tilePairOutB != 0) {
        tileObj->link_id = f18InitWord;
        tileObj->source_id = f14InitWord;
        tileObj->source_type = f12InitWord;
        tileObj->sender_id = f16InitWord;
        tileObj->sender_type = f13InitWord;
        tileObj->p0 = f2CInitWord;
        tileObj->p1 = f30InitWord;
        tileObj->p2 = f34InitWord;
        tileObj->p3 = f38InitWord;
        tileObj->ret = -0x270F;
        if (modeWord == SITHCOG_MSG_CROSSED) {
            u8 *b14 = F5_PTR(u8, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals);
            s32 off = F5_U32_LO16(&F5_PTR(u32, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portal_lists)[f14InitWord]) * 2;
            if (b14[off] & 0x80) {
                u16 *p = F5_PTR(u16, ((WorldCtx *)world_ptr)->cog_remap);
                u32 i;
                for (i = 0; i < F5_PTR(SithCogWorldWpState, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->wp08ca0_or_res_count_ptr_word; i++, p += 2) {
                    if (p[0] == f14InitWord) {
                        tileObj->source_id = p[1];
                        break;
                    }
                }
                if (i == F5_PTR(SithCogWorldWpState, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->wp08ca0_or_res_count_ptr_word) {
                    return -0x270F;
                }
            }
        }
        sithCogExec_ExecuteMessage(tileObj, tilePairOutA, tilePairOutB);
        return tileObj->ret;
    }
    return -0x270F;
}
/* --- member 10: sithCog_BroadcastMessageEx --- */


void sithCog_BroadcastMessageEx(s32 cogModeWord, s32 f12InitByte, s32 f14InitWord, s32 f13InitByte, s32 f16InitWord, s32 f2CInitWord, s32 f30InitWord, s32 f34InitWord, s32 f38InitWord) {
    s32 outStateWord;
    s32 outHandlerWord;
    u32 i;

    for (i = 0; i < ((WorldCtx *)world_ptr)->cog_count; i++) {
        SithCogMsgNode *cogMsgNode = (SithCogMsgNode *)(F5_PTR(u8, ((WorldCtx *)world_ptr)->cog_nodes) + ((u16 *)((WorldCtx *)world_ptr)->cog_offsets)[i]);
        if (cog_level_reset_gate_flag != 0) {
            tile_ptr_pair_fill(cogMsgNode, &outStateWord, &outHandlerWord, cogModeWord);
            cog_last_dispatched_msg_type = cogModeWord;
            if (outHandlerWord != 0) {
                cogMsgNode->link_id = 0;
                cogMsgNode->source_id = f14InitWord;
                cogMsgNode->source_type = (s8)f12InitByte;
                cogMsgNode->sender_id = (s16)f16InitWord;
                cogMsgNode->sender_type = (s8)f13InitByte;
                cogMsgNode->p0 = f2CInitWord;
                cogMsgNode->p1 = f30InitWord;
                cogMsgNode->p2 = f34InitWord;
                cogMsgNode->p3 = f38InitWord;
                cogMsgNode->ret = -0x270F;
                if (cogModeWord == SITHCOG_MSG_CROSSED) {
                    WpCtx *ctx = F5_PTR_GET(wp_ctx_ptr, WpCtx);
                    s32 idx2 = F5_U32_LO16(&F5_PTR(SithCogWpEdgePair, ctx->portal_lists)[f14InitWord]);
                    u8 *b14 = F5_PTR(u8, ctx->portals);
                    s32 off = idx2 * 2;
                    if (b14[off] & 0x80) {
                    u32 j;
                    SithCogWpEdgePair *p = F5_PTR(SithCogWpEdgePair, ((WorldCtx *)world_ptr)->cog_remap);
                    for (j = 0; j < F5_PTR(SithCogWorldWpState, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->wp08ca0_or_res_count_ptr_word; p++, j++) {
                        if (p->source_id_word == f14InitWord) {
                            cogMsgNode->source_id = p->linkOffset;
                            break;
                        }
                    }
                    if (j != F5_PTR(SithCogWorldWpState, F5_PTR_GET(wp_ctx_ptr, WpCtx)->wp08ca0_or_res_count_ptr)->wp08ca0_or_res_count_ptr_word) {
                        goto call_proc3;
                    }
                    } else {
                        goto call_proc3;
                    }
                } else {
                call_proc3:
                    sithCogExec_ExecuteMessage(cogMsgNode, outStateWord, outHandlerWord);
                }
            }
        }
    }
}
/* --- member 11: sithCog_ThingSendMessageEx --- */
typedef struct CogSendObjRec {
    u8 pad0[0xA];
    u16 idx;
    s16 cog_id;
    u8 padE[0xC6];
    s32 class_cog;
    s32 capture_cog;
} CogSendObjRec;

u32 sithCog_ThingSendMessageEx(CogSendObjRec *obj_ptr, u32 arg_b, s32 kind, u32 result_val, u32 arg_e, u32 arg_f, u32 arg_g) {
    if (obj_ptr->capture_cog == 0 && obj_ptr->class_cog == 0 && obj_ptr->cog_id == -1) {
        return result_val & -(u32)(kind == SITHCOG_MSG_DAMAGED);
    }
    return cog_linked_send_by_target(((WorldCtx *)world_ptr)->cog_links + (u32)F5_PTR_LOAD(F5_PTR_LOAD(&wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner)->thing_cog_link_start * 6,
        F5_PTR_LOAD(F5_PTR_LOAD(&wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner)->thing_cog_link_count,
        obj_ptr->idx,
        3, arg_b, kind, result_val, arg_e, arg_f, arg_g);
}

/* --- member 12: sithCog_SectorSendMessageEx --- */


void sithCog_SectorSendMessageEx(s32 sectorRecPtrArg, s32 messageArg1, s32 messageArg2, s32 messageArg3, s32 messageArg4, s32 messageArg5, s32 messageArg6)
{
  WpInner *ctx = F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(WpInner)), WpInner);
  s32 msgTailWord;
  s32 sectorIdxFromRec;
  s32 worldTargetBaseWord;
  s32 val;
  s32 sectorIndexWord;
  s32 val2 = ((WorldCtx *)world_ptr)->cog_links + (ctx->cog_link_start * 6);
  u16 count = ctx->cog_link_count;
  sectorIdxFromRec = sithSector_GetSectorIndex(sectorRecPtrArg);
  worldTargetBaseWord = val2;
  {
  }
  sectorIndexWord = sectorIdxFromRec;
  msgTailWord = messageArg6;
  cog_linked_send_by_target(((u32)worldTargetBaseWord), count, sectorIndexWord, 5, F5_PTR(void, messageArg1), messageArg2, messageArg3, messageArg4, val2 = messageArg5, msgTailWord);
}
/* --- member 13: sithCog_SurfaceSendMessageEx --- */


void sithCog_SurfaceSendMessageEx(s32 thingPtrArg, s32 relayWord1Arg, s32 relayWord2Arg, s32 relayWord3Arg, s32 relayWord4Arg, s32 relayWord5Arg, s32 relayWord6Arg) {
    WpInner *ctx = F5_PTR_LOAD(F5_PTR_LOAD((&wp_ctx_ptr), F5_PTR_CELL(WpInner)), WpInner);
    SithLinkRec *links = &((SithLinkRec *)((WorldCtx *)world_ptr)->cog_links)[ctx->surface_cog_link_start];
    u16 count = ctx->surface_cog_link_count;
    s32 target_id = sithThing_GetThingIndex(thingPtrArg);
    cog_linked_send_by_target(links, count, target_id, 6, F5_PTR(void, relayWord1Arg), relayWord2Arg, relayWord3Arg, relayWord4Arg, relayWord5Arg, relayWord6Arg);
}
/* --- member 14: send_cog_message6_for_slot_to_thing --- */

void send_cog_message6_for_slot_to_thing(u32 fwd_arg_1, u32 fwd_arg_2, u32 fwd_arg_3)
{
  cog_linked_send_by_target(((WorldCtx *)world_ptr)->cog_links + (u32)F5_PTR_LOAD(F5_PTR_LOAD(&wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner)->slot_cog_link_start * 6,
               F5_PTR_LOAD(F5_PTR_LOAD(&wp_ctx_ptr, F5_PTR_CELL(WpInner)), WpInner)->slot_cog_link_count, fwd_arg_1, 6, fwd_arg_2, fwd_arg_3, 0, 0, 0, 0);
}

/* --- member 15: relay_one_coglink_table_entry_to_draw_entry --- */

u32 relay_one_coglink_table_entry_to_draw_entry(u32 unusedSender, s32 *pCoglinkEntryFields)
{
  WorldCtx *world = (WorldCtx *)world_ptr;
  SithCogMsgNode *entry;

  entry = (SithCogMsgNode *)(F5_PTR(u8, world->cog_nodes) + F5_PTR(u16, world->cog_offsets)[pCoglinkEntryFields[0]]);
  sithCog_SendMessageEx(entry, SITHCOG_MSG_TIMER, 9, entry->cog_id, 0, 0, pCoglinkEntryFields[1], pCoglinkEntryFields[2],
               pCoglinkEntryFields[3], 0, 0);
  return 1;
}

/* --- member 16: sithCog_UpdateThingTimer --- */

void sithCog_UpdateThingTimer(u32 *gate_rec)

{
  if (((*gate_rec & 0x20000) != 0) && ((float)(int)gate_rec[7] <= gate_thresh_f)) {
    gate_rec[7] = (int)(gate_thresh_f + (float)(int)*(short *)(gate_rec + 8));
    sithCog_ThingSendMessageEx(gate_rec,gate_rec,SITHCOG_MSG_PULSE,0,0,0,0);
  }
  if (((*gate_rec & 0x40000) != 0) && ((float)(int)gate_rec[6] <= gate_thresh_f)) {
    *gate_rec = *gate_rec & 0xfffbffff;
    sithCog_ThingSendMessageEx(gate_rec,gate_rec,SITHCOG_MSG_TIMER,0,0,0,0);
  }
  return;
}

/* --- member 17: clear_last_dispatched_cog_msg_type --- */

void clear_last_dispatched_cog_msg_type(void)

{
  cog_last_dispatched_msg_type = (-1);
  return;
}

/* --- member 18: was_cog_msg_dispatched_since_clear --- */

s32 was_cog_msg_dispatched_since_clear(void)

{
  return cog_last_dispatched_msg_type != -1;
}

/* --- member 19: is_latch_cog_record_executed_byte_nonzero --- */

s32 is_latch_cog_record_executed_byte_nonzero(void) {
    s32 bNonZero;

    bNonZero = 0;
    if (g_sithCog_pUiControlCog != 0) {
        bNonZero = ((SithCogMsgNode *)g_sithCog_pUiControlCog)->active_state != 0;
    }
    return bNonZero;
}

/* --- member 20: tile_ptr_pair_fill --- */

typedef struct CogTileRef {
    u16 pad_0;
    u16 tile_idx;
} CogTileRef;

void tile_ptr_pair_fill(CogTileRef *cogTileRecPtr, F5_PTR_CELL(SithTileObj) *outTileObj, F5_PTR_CELL(SithTileEntry) *outTileEntry, s32 soughtEntryId) {
    SithTileObj *obj;
    SithTileEntry *entries;
    u32 i;
    F5_PTR_STORE(outTileEntry, SithTileEntry, 0);
    obj = tile_ptr_by_index(cogTileRecPtr->tile_idx);
    entries = obj->entries;
    for (i = 0; i < obj->count; i++) {
        if (soughtEntryId == entries[i].id) {
            break;
        }
    }
    if (i != obj->count) {
        F5_PTR_STORE(outTileEntry, SithTileEntry, &entries[i]);
        F5_PTR_STORE(outTileObj, SithTileObj, obj);
    }
}

/* --- member 21: cog_msg_result_accumulate --- */

s32 cog_msg_result_accumulate(s32 accumulatorWord, s32 resultWord, s32 resultKindWord, s32 *outResultPtr) {
    if (resultWord != -0x270F) {
        if (resultKindWord == SITHCOG_MSG_DAMAGED) {
            *outResultPtr = resultWord;
            return resultWord;
        }
        return accumulatorWord + resultWord;
    }
    return accumulatorWord;
}
