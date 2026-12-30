/* MATCHING TIER-1 C FUNCTION: spawn_attached_fx_thing_at_offset @ 0x41074b30 (204 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "sith_types.h"
#include "sith_world_types.h"


extern u32 sithTemplate_MasterFileGetTemplateByIndex(s32);
extern void math_scalar_util_4(void *, rdVector3 *, f32 *);
extern SithThing *sithThing_CreateFromTemplate(s32, f32 *, s32, s32, s32);

void spawn_attached_fx_thing_at_offset(SithThing *pOwnerThing, rdVector3 *pAttachedFxOffsetVec) {
    F5Vec3fPadded spawnPosScratchBuf;
    s32 pFxTemplateThing;
    SithThing *pSpawnedFxThing;

    pFxTemplateThing = sithTemplate_MasterFileGetTemplateByIndex(0x14);
    math_scalar_util_4(((s32 *)&pOwnerThing->orient), pAttachedFxOffsetVec, ((f32 *)&spawnPosScratchBuf.x));
    spawnPosScratchBuf.x += pOwnerThing->pos.x;
    spawnPosScratchBuf.y += pOwnerThing->pos.y;
    spawnPosScratchBuf.z += pOwnerThing->pos.z;
    pSpawnedFxThing = sithThing_CreateFromTemplate(pFxTemplateThing, ((f32 *)&spawnPosScratchBuf.x), pFxTemplateThing + 0x40, pOwnerThing->inSector.sectorIndex, 0);
    if (pSpawnedFxThing != 0) {
        SithFxAttachInfo *pSpawnedFxSub104 = ((SithFxAttachInfo *)&pSpawnedFxThing->flags2U.flags2);
        pSpawnedFxSub104->attachOffset[0] = pAttachedFxOffsetVec->x;
        pSpawnedFxSub104->attachOffset[1] = pAttachedFxOffsetVec->y;
        F5_PTR_STORE(&pSpawnedFxSub104->ovl76_obj_ptr, void, pOwnerThing);
        pSpawnedFxSub104->flags_u32 |= 3;
        pSpawnedFxSub104->attachOffset[2] = pAttachedFxOffsetVec->z;
    }
}