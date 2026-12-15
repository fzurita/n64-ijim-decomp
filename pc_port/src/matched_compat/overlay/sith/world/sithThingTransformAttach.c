/* MATCHING TIER-1 GROUP TU (3 fns): sithSurface_GetFaceVertexAndNormal + sithThing_SetPosAndOrientWithChildren + sithThing_SetPos
   union 0x4108b720..0x4108bb88 (1128 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "f5_ovl_ui_types.h"
#include "types.h"

/* --- member 0 (head): sithSurface_GetFaceVertexAndNormal --- */


 /* 0x16 */


 /* 0x1FC */


extern void math_scalar_util_5();
extern void mesh_vertex_slot_alloc(SithThingMeshHeader *hdr, s32 *out_verts, s32 *out_extra);
extern u32 world_ptr;

extern void c_memcpy();
extern void dual_color_add_clamp();
extern void sithCamera_Update();
extern void sithPhysics_FindFloor();
extern void sithThing_SetSector(void *, void *, u8);
extern void sithThing_DetachThing();
extern s32 player_ctrl_ptr;
extern F5_PTR_CELL(s32) cur_actor_ptr;
extern u32 sithCollision_FindSectorAtThing(u32, void *, void *, f32);

void sithSurface_GetFaceVertexAndNormal(u32 packedKeyWord, F5Vec3f *pOutVertex, F5Vec3f *pOutNormal) {
    s32 vertBaseWord;
    s32 extraBaseWord;
    s32 normIndexWord;
    s32 vertIndexWord;
    u16 *pFaceIndices;
    SithThing *pWorldObj;
    s32 sub_off;
    sPropInst *sub;
    s32 face_off;
    Vec3s *pVertVec;
    Vec3b *pNormVec;

    pWorldObj = &F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(packedKeyWord >> 0x10) & 0xFFF];
    mesh_vertex_slot_alloc(F5_PTR(SithThingMeshHeader, pWorldObj->aux88U.aux88p), &vertBaseWord, &extraBaseWord);
    sub = (sPropInst *)&((u8 *)((SithThingMeshHeader *)F5_PTR(SithThing, ((WorldCtx *)world_ptr)->things)[(packedKeyWord >> 0x10) & 0xFFF].aux88U.aux88p))[(sub_off = (((packedKeyWord & 0x3C00) >> 0xA) | ((packedKeyWord >> 0x18) & 0xF0)) * 0x16 + 0x22)];
    face_off = (packedKeyWord & 0x3FF) * 2;
    if (sub->util_3_u8_idx != 0xFFFF) {
        pFaceIndices = (u16 *)(F5_PTR(WorldMeshCtx, ((WorldCtx *)world_ptr)->mesh_ctx)->face_indices_base + sub->util_3_u8_idx + face_off);
    } else {
        pFaceIndices = (u16 *)((u32)face_off);
    }
    normIndexWord = pFaceIndices[0];
    vertIndexWord = pFaceIndices[1];
    normIndexWord &= 0x3FFF;
    vertIndexWord &= 0x7FFF;
    if (pOutVertex != NULL) {
        s32 verts = vertBaseWord;
        pVertVec = F5_PTR(Vec3s, (vertIndexWord * 6) + verts);
        pOutVertex->x = (f32)pVertVec->x * 0.00024414062f;
        pOutVertex->y = (f32)pVertVec->y * 0.00024414062f;
        pOutVertex->z = (f32)pVertVec->z * 0.00024414062f;
        math_scalar_util_5(((u8 *)&pWorldObj->orient), pOutVertex, pOutVertex);
        pOutVertex->x += pWorldObj->pos.x;
        pOutVertex->y += pWorldObj->pos.y;
        pOutVertex->z += pWorldObj->pos.z;
    }
    if (pOutNormal != NULL) {
        pNormVec = F5_PTR(Vec3b, (normIndexWord * 3) + extraBaseWord);
        pOutNormal->x = (f32)((f64)pNormVec->x * 0.015625);
        pOutNormal->y = (f32)((f64)pNormVec->y * 0.015625);
        pOutNormal->z = (f32)((f64)pNormVec->z * 0.015625);
        math_scalar_util_5(((u8 *)&pWorldObj->orient), pOutNormal, pOutNormal);
    }
}
/* --- member 1: sithThing_SetPosAndOrientWithChildren --- */
/* @rodata_f32 0x3b800000=kRodata_propagate_transform_to_attached_things_0p00390625_f32 */


void sithThing_SetPosAndOrientWithChildren(void *pThing, s32 orientSrcWord, f32 *pThingPos, s32 sectorPtrWord, u8 bChildFlag)
{
  SithAttachTransformFrame _sf;
  s32 canDetachWord;
  void *unusedAux88Ptr;
  void *pChildThing;
  if (sectorPtrWord != 0)
  {
    canDetachWord = bChildFlag == 0;
    if ((((SithThing *)pThing)->attachFlags != 0) && canDetachWord)
    {
      sithThing_DetachThing(pThing); /* [pc_port H16] restore dropped $a0 arg (retail passes pThing; empty-proto call read garbage SysV register) */
    }
    if (orientSrcWord != 0)
    {
      c_memcpy(&((SithThing *)pThing)->orient, orientSrcWord, 0x30);
    }
    ((SithThing *)pThing)->pos.x = pThingPos[0];
    ((SithThing *)pThing)->pos.y = pThingPos[1];
    ((SithThing *)pThing)->pos.z = pThingPos[2];
    sithThing_SetSector(pThing, F5_PTR(void, sectorPtrWord), 0);
    if (((SithThing *)pThing)->state_5 == 1)
    {
      if ((((u32)((SithThing *)pThing)->flags3U.flags3) >> 6) & 1 && (canDetachWord))
      {
        sithPhysics_FindFloor(pThing, 1);
      }
    }
    unusedAux88Ptr = &((SithThing *)pThing)->aux88U;
    if (pThing == ((void *)*F5_PTR_GET(cur_actor_ptr, u32)))
    {
      sithCamera_Update(player_ctrl_ptr);
      ;
    }
    dual_color_add_clamp(&((SithThing *)pThing)->aux88U, ((SithThing *)pThing)->inSector.sectorIndex, pThing, ((SithThing *)pThing)->tintRgb);
    pChildThing = F5_PTR_LOAD(&((SithThing *)pThing)->pAttachedThing, void);
    if (pChildThing != NULL)
    {
      do
      {
        _sf.attach_off_x = ((f32) ((s32) (((SithThing *)pChildThing)->attachOffX))) * 0.00390625f;
        _sf.attach_off_y = ((f32) ((s32) (((SithThing *)pChildThing)->attachOffY))) * 0.00390625f;
        _sf.attach_off_z = ((f32) (((SithThing *)pChildThing)->attachOffZ)) * 0.00390625f;
        math_scalar_util_5(&((SithThing *)pThing)->orient, &_sf.attach_off_x, &_sf.world_pos_x);
        _sf.world_pos_x += pThingPos[0];
        _sf.world_pos_y += pThingPos[1];
        _sf.world_pos_z += pThingPos[2];
        sithThing_SetPosAndOrientWithChildren(pChildThing, orientSrcWord, &_sf.world_pos_x, sectorPtrWord, 1U);
        pChildThing = F5_PTR_LOAD(&((SithThing *)pChildThing)->pNextAttachedThing, void);
      }
      while (pChildThing != NULL);
    }
  }
}

/* --- member 2: sithThing_SetPos --- */

void sithThing_SetPos(SithThing *thing, rdVector3 *posVec) {
    s32 newSectorWord;

    newSectorWord = sithCollision_FindSectorAtThing(thing->inSector.sectorIndex, &thing->pos, posVec, 0);
    thing->pos.x = posVec->x;
    thing->pos.y = posVec->y;
    thing->pos.z = posVec->z;
    if (newSectorWord != thing->inSector.sectorIndex) {
        sithThing_SetSector(thing, ((u32)newSectorWord), 1);
    }
}
