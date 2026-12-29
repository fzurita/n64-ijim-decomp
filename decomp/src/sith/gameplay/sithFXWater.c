/* MATCHING TIER-1 GROUP TU (5 fns): sithFX_CreateRipple + sithFX_CreateRaftWake + sithFX_CreateRowWaterFx + sithFX_CreateRaftRipple + sithFX_CreatePaddleSplash
   union 0x41074f60..0x41075aa4 (2884 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"
#include "sith_world_types.h"
#include "f5_fpu_intrinsics.h"

/* --- member 0 (head): sithFX_CreateRipple --- */


extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern rdVector3 def_plane_nrm_x;
extern SithThing *sithTemplate_MasterFileGetTemplateByIndex(s32);
extern s32 rand_next(void);
extern u16 *link_word_tile_cell_lookup(SithSurfRec *);
extern void * sithThing_CreateFromTemplate();
extern void build_orient_basis_matrix_from_dir_vec();
extern void * sithAnimate_StartSpriteSizeAnim(void *, void *, void *, f32);

extern rdVector3 rdroid_xVector3;
extern void math_scalar_util_2(SithVec3Padded *, rdVector3 *);
extern f32 dot_class_signed_result(rdVector3 *, SithVec3Padded *, rdVector3 *);
extern f32 time_accum_f;
extern f32 sithFX_secLastCreatedRowRipple;
extern rdVector3 water_row_fx_last_spawn_pos_vec3;
extern f32 sithPhysics_GetThingHeight(SithThing *);
extern void math_scalar_util_4(void *, SithVec3Padded *, SithVec3Padded *);
extern void sithFX_CreatePaddleSplash();

void sithFX_CreateRipple(SithThing *pThing, f32 sizeFloat)
{
  u8 *pTemplateData;
  float zLiftFloat;
  SithVec3Padded startVec;
  SithVec3Padded endVec;
  SithVec3Padded ripplePosVec;
  SithVec3Padded attachedFaceVert;
  SithVec3Padded faceNormalVec;
  if (pThing->attachFlags & SITH_ATTACH_SURFACE)
  {
    SithThing *act = sithTemplate_MasterFileGetTemplateByIndex(0xE);
    u16 *idxp;
    SithThing *ret;
    startVec.x = sizeFloat;
    startVec.y = sizeFloat;
    startVec.z = 1.0f;
    endVec.z = 0.0f;
    endVec.x = sizeFloat + sizeFloat;
    endVec.y = sizeFloat + sizeFloat;
    ripplePosVec.x = (((((f32) rand_next()) * 3.051e-05f) - 0.5f) * sizeFloat) * 0.5f;
    ripplePosVec.y = (((((f32) rand_next()) * 3.051e-05f) - 0.5f) * sizeFloat) * 0.5f;
    zLiftFloat = 0.002f;
    ripplePosVec.x += pThing->pos.x;
    ripplePosVec.y += pThing->pos.y;
    ripplePosVec.z = pThing->pos.z + zLiftFloat;
    faceNormalVec.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].x) * F5_INV_FX14_F;
    faceNormalVec.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].y) * F5_INV_FX14_F;
    faceNormalVec.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].z) * F5_INV_FX14_F;
    idxp = link_word_tile_cell_lookup(&F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
    attachedFaceVert.x = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].x) * F5_INV_FX8_F;
    attachedFaceVert.y = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].y) * F5_INV_FX8_F;
    pTemplateData = ((u8 *)&act->orient);
    attachedFaceVert.z = ((f32) F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].z) * F5_INV_FX8_F;
    ripplePosVec.z = ripplePosVec.z - (((faceNormalVec.x * (pThing->pos.x - attachedFaceVert.x)) + (faceNormalVec.y * (pThing->pos.y - attachedFaceVert.y))) + (faceNormalVec.z * (pThing->pos.z - attachedFaceVert.z)));
    ret = sithThing_CreateFromTemplate(act, &ripplePosVec, pTemplateData, pThing->inSector.sectorIndex, 0);
    if (ret != 0)
    {
      build_orient_basis_matrix_from_dir_vec(((u8 *)&ret->orient), &def_plane_nrm_x);
      sithAnimate_StartSpriteSizeAnim(ret, &startVec, &endVec, 2.5f);
    }
  }
}

/* --- member 1: sithFX_CreateRaftWake --- */


void sithFX_CreateRaftWake(SithThing *pThing) {
    SithVec3Padded startVec;
    SithVec3Padded endVec;
    SithVec3Padded faceNormalVec;
    SithVec3Padded attachedFaceVert;
    SithVec3Padded wakePosVec;
    SithVec3Padded velDirVec;

    if (pThing->attachFlags & SITH_ATTACH_SURFACE) {
        SithThing *act = sithTemplate_MasterFileGetTemplateByIndex(0xD);
        u16 *idxp;
        SithThing *ret;

        endVec.z = 0.0f;
        startVec.x = 0.175f;
        startVec.y = 0.1f;
        startVec.z = 0.75f;
        endVec.x = 0.275f;
        endVec.y = 0.4f;
        wakePosVec.x = pThing->pos.x;
        wakePosVec.y = pThing->pos.y;
        wakePosVec.z = pThing->pos.z;
        faceNormalVec.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].x * F5_INV_FX14_F;
        faceNormalVec.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].y * F5_INV_FX14_F;
        faceNormalVec.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF].z * F5_INV_FX14_F;
        idxp = link_word_tile_cell_lookup(&F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
        attachedFaceVert.x = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].x * F5_INV_FX8_F;
        attachedFaceVert.y = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].y * F5_INV_FX8_F;
        attachedFaceVert.z = (f32)F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts)[*idxp].z * F5_INV_FX8_F;
        wakePosVec.z = (wakePosVec.z - (faceNormalVec.x * (pThing->pos.x - attachedFaceVert.x) + faceNormalVec.y * (pThing->pos.y - attachedFaceVert.y) + faceNormalVec.z * (pThing->pos.z - attachedFaceVert.z))) + 0.002f;
        ret = sithThing_CreateFromTemplate(act, &wakePosVec, ((u8 *)&act->orient), pThing->inSector.sectorIndex, 0);
        if (ret != 0) {
            build_orient_basis_matrix_from_dir_vec(((u8 *)&ret->orient), &def_plane_nrm_x);
            math_scalar_util_2(&velDirVec, ((rdVector3 *)&pThing->physVelX));
            ret->head_pyr_vec_x.x = dot_class_signed_result(&rdroid_xVector3, &velDirVec, &def_plane_nrm_x) + 180.0f;
            sithAnimate_StartSpriteSizeAnim(ret, &startVec, &endVec, 0.5f);
        }
    }
}
/* --- member 2: sithFX_CreateRowWaterFx --- */


void sithFX_CreateRowWaterFx(SithThing *pObj, f32 startTimeFloat) {
    SithVec3Padded spriteStartSizeVec;
    SithVec3Padded spriteEndSizeVec;
    SithVec3Padded spawnPosVec;
    f32 dt;
    f32 dt_prev;
    s32 spawn;

    dt = time_accum_f - startTimeFloat;
    dt_prev = time_accum_f - sithFX_secLastCreatedRowRipple;
    switch (pObj->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT:
            spawnPosVec.x = -0.075f;
            spawnPosVec.y = 0.09f;
            spawnPosVec.z = -sithPhysics_GetThingHeight(pObj);
            spawnPosVec.y -= dt * 0.32f;
            break;
        case SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT:
            spawnPosVec.x = 0.075f;
            spawnPosVec.y = 0.09f;
            spawnPosVec.z = -sithPhysics_GetThingHeight(pObj);
            spawnPosVec.y -= dt * 0.32f;
            break;
        case SITHPLAYERMOVE_RAFT_TURN_LEFT:
        case SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT:
            spawnPosVec.x = -0.07f;
            spawnPosVec.y = -0.04f;
            spawnPosVec.z = -sithPhysics_GetThingHeight(pObj);
            spawnPosVec.y += dt * 0.12f;
            break;
        case SITHPLAYERMOVE_RAFT_TURN_RIGHT:
        case SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT:
            spawnPosVec.x = 0.07f;
            spawnPosVec.y = -0.04f;
            spawnPosVec.z = -sithPhysics_GetThingHeight(pObj);
            spawnPosVec.y += dt * 0.12f;
            break;
        default:
            return;
    }

    math_scalar_util_4(((u8 *)&pObj->orient), &spawnPosVec, &spawnPosVec);
    spawnPosVec.x += pObj->pos.x;
    spawnPosVec.y += pObj->pos.y;
    spawnPosVec.z = spawnPosVec.z + pObj->pos.z + 0.001f;

    spawn = 0;
    if ((dt == 0.0f) | (dt_prev >= 0.2f)) {
        spawn = 1;
    } else {
        f32 dx = spawnPosVec.x - water_row_fx_last_spawn_pos_vec3.x;
        f32 dy = spawnPosVec.y - water_row_fx_last_spawn_pos_vec3.y;
        f32 dz = spawnPosVec.z - water_row_fx_last_spawn_pos_vec3.z;
        if (sqrtf(dx * dx + dy * dy + dz * dz) > 0.005f) {
            spawn = 1;
        }
    }

    if (spawn != 0) {
        SithThing *tgt = sithTemplate_MasterFileGetTemplateByIndex(0xE);
        SithThing *res;
        spriteEndSizeVec.z = 0.0f;
        spriteStartSizeVec.x = 0.005f;
        spriteStartSizeVec.y = 0.005f;
        spriteStartSizeVec.z = 1.0f;
        spriteEndSizeVec.x = 0.03f;
        spriteEndSizeVec.y = 0.03f;
        res = sithThing_CreateFromTemplate(tgt, &spawnPosVec, ((u8 *)&tgt->orient), pObj->inSector.sectorIndex, 0);
        if (res != 0) {
            build_orient_basis_matrix_from_dir_vec(((u8 *)&res->orient), ((f32 *)(&def_plane_nrm_x)));
            sithAnimate_StartSpriteSizeAnim(res, &spriteStartSizeVec, &spriteEndSizeVec, (f32)rand_next() * 3.051e-05f + 1.0f);
            res->msecLifeLeft = 0x834;
        }
        water_row_fx_last_spawn_pos_vec3.x = spawnPosVec.x;
        water_row_fx_last_spawn_pos_vec3.y = spawnPosVec.y;
        water_row_fx_last_spawn_pos_vec3.z = spawnPosVec.z;
        sithFX_secLastCreatedRowRipple = time_accum_f;
        spawnPosVec.z += 0.008f;
        sithFX_CreatePaddleSplash(pObj, &spawnPosVec);
    }
}

/* --- member 3: sithFX_CreateRaftRipple --- */


void sithFX_CreateRaftRipple(SithThing *pThing)
{
  SithVec3Padded a;
  SithVec3Padded b;
  SithVec3Padded pos;
  SithVec3Padded nrm;
  SithVec3Padded vtx;
  SithThing *tgt;
  SithThing *res;
  SithWpNorm *nptr;
  SithWpNorm *verts;
  u16 *cell;
  f32 scale;
  f32 valF;
  f32 d;
  if (!(pThing->attachFlags & SITH_ATTACH_SURFACE))
  {
    return;
  }
  tgt = sithTemplate_MasterFileGetTemplateByIndex(0xE);
  scale = ((f32) pThing->movesizeU.movesize) * F5_INV_FX12_F;
  a.z = 1.0f;
  b.z = 0.0f;
  valF = scale * 4.0f;
  a.x = scale;
  a.y = scale;
  b.x = valF;
  b.y = valF;
  pos.x = pThing->pos.x;
  pos.y = pThing->pos.y;
  pos.z = pThing->pos.z;
  ;
  nrm.x = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF])->x) * 6.1035156e-05f;
  nrm.y = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF])->y) * 6.1035156e-05f;
  nrm.z = ((f32) (&F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals)[F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s].norm_idx & 0x3FFF])->z) * 6.1035156e-05f;
  cell = link_word_tile_cell_lookup(&F5_PTR(SithSurfRec, F5_PTR_GET(wp_ctx_ptr, WpCtx)->surfaces)[pThing->surfIdxU.surfIdx_s]);
  verts = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts);
  vtx.x = ((f32) verts[cell[0]].x) * F5_INV_FX8_F;
  vtx.y = ((f32) verts[cell[0]].y) * F5_INV_FX8_F;
  vtx.z = ((f32) verts[cell[0]].z) * F5_INV_FX8_F;
  pos.x = pThing->pos.x + (((((f32) rand_next()) * 3.051e-05f) - 0.5) * 0.03f);
  pos.y = pThing->pos.y + (((((f32) rand_next()) * 3.051e-05f) - 0.5) * 0.03f);
  d = ((nrm.x * (pThing->pos.x - vtx.x)) + (nrm.y * (pThing->pos.y - vtx.y))) + (nrm.z * (pThing->pos.z - vtx.z));
  pos.z = (pThing->pos.z - d) + 0.002f;
  res = sithThing_CreateFromTemplate(tgt, &pos, ((f32 *)&tgt->orient), pThing->inSector.sectorIndex, 0);
  if (res != 0)
  {
    build_orient_basis_matrix_from_dir_vec(((f32 *)&res->orient), &def_plane_nrm_x);
    sithAnimate_StartSpriteSizeAnim(res, &a, &b, (((f32) rand_next()) * 3.051e-05f) + 1.5f);
  }
}

/* --- member 4: sithFX_CreatePaddleSplash --- */

void sithFX_CreatePaddleSplash(void) {

}
