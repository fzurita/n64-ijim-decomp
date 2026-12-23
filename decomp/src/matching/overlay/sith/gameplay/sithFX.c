/* MATCHING TIER-1 GROUP TU (3 fns): sithFX_CreatePolylineThing + sithFX_RandomizeSpriteFrame + sithFX_CreateLaserThing
   union 0x41074c00..0x41074f5c (860 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_world_types.h"
#include "f5_ovl_rs3d_types.h"

/* --- member 0 (head): sithFX_CreatePolylineThing --- */


extern SithThing *sithThing_Create(s32);
extern void *sithTemplate_MasterFileGetTemplateByIndex(s32);
extern void sithThing_CopyTemplate(SithThing *, void *, s32);
extern void * waypoint_trail_alloc(u32, void *, void *, f32, f32, u32);
extern void aux88_record_zero_init(SithVec3Padded *, SithThing *);
extern void aux88_kind6_head_set();
extern void sithThing_EnterSector();
extern void sithThing_RemoveThing(SithThing *);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;

extern s32 rand_next(void);
extern s32 tex_inst_rec_ptr_by_entry_get(u32 arg0);
extern void anim_task_pause_frame_set(s32 arg0, s32 arg1);

SithThing *sithFX_CreatePolylineThing(SithThing *pStartThing, SithThing *pLinkThing, rdVector3 *pFreePos, u16 trailId, f32 trailParamA, f32 trailParamB, f32 secLife) {
    SithThing *pTrailThing;
    rdVector3 *pEndPos;
    void *pTrail;
    SithVec3Padded *pRenderSub;

    pTrailThing = sithThing_Create(0xE);
    if (pTrailThing == 0) {
        return 0;
    }
    if (pLinkThing != 0) {
        sithThing_CopyTemplate(pTrailThing, sithTemplate_MasterFileGetTemplateByIndex(0xB), 0);
        pEndPos = ((rdVector3 *)&pLinkThing->pos);
        pTrailThing->pParentThing = (u32)pLinkThing;
    } else {
        sithThing_CopyTemplate(pTrailThing, sithTemplate_MasterFileGetTemplateByIndex(0xA), 0);
        pTrailThing->forceMoveStartPos.x = pFreePos->x;
        pTrailThing->forceMoveStartPos.y = pFreePos->y;
        pTrailThing->forceMoveStartPos.z = pFreePos->z;
        pEndPos = ((rdVector3 *)&pTrailThing->forceMoveStartPos);
    }
    pTrailThing->pos.x = pStartThing->pos.x;
    pTrailThing->pos.y = pStartThing->pos.y;
    pTrailThing->pos.z = pStartThing->pos.z;
    {
        u32 bTrailFlag = (F5_PTR(WpRenderEntry, F5_PTR_GET(wp_ctx_ptr, WpCtx)->render_entries)[trailId].b_trail_flag >> 11) & 1;
        pTrail = waypoint_trail_alloc(trailId, ((rdVector3 *)&pTrailThing->pos), pEndPos, trailParamA, trailParamB, bTrailFlag);
    }
    if (pTrail == 0) {
        sithThing_RemoveThing(pTrailThing);
        return 0;
    }
    pRenderSub = ((SithVec3Padded *)&pTrailThing->aux88U.aux88);
    aux88_record_zero_init(pRenderSub, pTrailThing);
    aux88_kind6_head_set(pRenderSub, pTrail);
    if (secLife > 0.0f) {
        pTrailThing->msecLifeLeft = (s32)(secLife * 1000.0f);
    }
    sithThing_EnterSector(pTrailThing, pStartThing->inSector.sectorIndex, 1, 1);
    return pTrailThing;
}
/* --- member 1: sithFX_RandomizeSpriteFrame --- */


void sithFX_RandomizeSpriteFrame(SithThing *pDrawEntryRec) {
    Rs3dLoTrailAnimObj *m = F5_PTR(Rs3dLoTrailAnimObj, pDrawEntryRec->aux88U.aux88p);
    if (pDrawEntryRec->mode_code_u8_field_9 == 1) {
        s32 rec = tex_inst_rec_ptr_by_entry_get(F5_PTR(Rs3dLoTrailAllocSub, m->sub18_ptr)->wp_id);
        anim_task_pause_frame_set(rec, rand_next() & 7);
    }
}
/* --- member 2: sithFX_CreateLaserThing --- */


SithThing *sithFX_CreateLaserThing(SithThing *srcThing, u16 wpIndex, rdVector3 *startOffset, rdVector3 *endVec, f32 trailArg4, f32 trailArg5, f32 lifeSec) {
    SithThing *newThing;
    f32 *trailWork;
    SithVec3Padded *auxSub;

    newThing = sithThing_Create(0xE);
    if (newThing == 0) {
        return 0;
    }
    sithThing_CopyTemplate(newThing, sithTemplate_MasterFileGetTemplateByIndex(5), 0);
    newThing->pos.x = srcThing->pos.x + startOffset->x;
    newThing->pos.y = srcThing->pos.y + startOffset->y;
    newThing->pos.z = srcThing->pos.z + startOffset->z;
    newThing->forceMoveStartPos.x = endVec->x;
    newThing->forceMoveStartPos.y = endVec->y;
    newThing->forceMoveStartPos.z = endVec->z;
    trailWork = waypoint_trail_alloc(wpIndex, ((rdVector3 *)&newThing->pos), ((rdVector3 *)&newThing->forceMoveStartPos), trailArg4, trailArg5, 1);
    if (trailWork == 0) {
        sithThing_RemoveThing(newThing);
        return 0;
    }
    auxSub = ((SithVec3Padded *)&newThing->aux88U.aux88);
    aux88_record_zero_init(auxSub, newThing);
    aux88_kind6_head_set(auxSub, trailWork);
    newThing->alpha = 0xE5;
    newThing->diff_x = 0;
    newThing->diff_y = 0;
    newThing->diff_z = 0xE6;
    (*(s32 *)&newThing->flagsU.flags_s) |= SITH_TF_EMITLIGHT;
    newThing->light_color_vec_flt = *trailWork + *trailWork;
    newThing->msecLifeLeft = (s32)(1000.0f * lifeSec);
    sithThing_EnterSector(newThing, (F5_PTR_LOAD(&srcThing->inSector.pInSector, u16)), 1, 1);
    return newThing;
}