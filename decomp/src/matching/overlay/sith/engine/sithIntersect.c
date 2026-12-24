/* MATCHING TIER-1 GROUP TU (13 fns): sithIntersect_CheckSphereFaceHitVerticesIntersection + sithIntersect_CheckSphereThingModelIntersection + sithIntersect_CheckSphereMeshIntersection + sithIntersect_CheckSphereIntersection + sithIntersect_CheckFaceVertices2D + sithIntersect_CheckSphereFaceIntersectionEx + sithIntersect_CheckSphereFaceIntersection + sithIntersect_TestSphereFaceHit + sithIntersect_CheckSphereFaceEdgeHit + sithIntersect_IsSphereInSector + sithIntersect_CheckSphereThingIntersection + sithIntersect_GetProjectionAxes + sithIntersect_CheckFaceVerticesIntersection
   union 0x41050b60..0x410535b4 (10836 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_fpu_intrinsics.h"
#include "sith_ai_types.h"
#include "f5_ovl_types.h"
#include "types.h"
#include "sith_types.h"

/* --- member 0 (head): sithIntersect_CheckSphereFaceHitVerticesIntersection --- */


extern F5Ptr32 tri_idx_list_ptr;
extern u8 candidate_tri_backface_cell;
extern u32 vert_pool_ptr;
extern f32 vert_pos_scale_f;

extern f32 vec3_normalize();

extern rdVector3 accepted_tri_nrm_x;
extern s32 sithIntersect_CheckSphereIntersection(rdVector3 *startPos, rdVector3 *moveNorm, f32 moveDist, f32 radius, rdVector3 *endPos, f32 sizeArg, f32 *hitDistancePtr, u8 bCheckEndPos, s32 colFlags);
extern void mtx_inverse_3x3(f32 *, f32 *);
extern void math_scalar_util_4(f32 *, f32 *, f32 *);
extern void math_scalar_util_5(f32 *, void *, void *);
extern s32 sithIntersect_CheckSphereThingIntersection(s32 rayOriginVecWord, s32 rayDirLocalVecWord, f32 moveDistFloat, f32 radiusFloat, F5_PTR_CELL(SithLoMeshHdr) *ppMeshHdr, f32 *pOutHitDistFloat, s32 pOutHitNormVecWord);
extern u32 world_ptr;
extern u32 tri_nrm_table_base_cell;
extern rdVector3 candidate_tri_nrm_x;
extern u16 cur_tri_head_index_cell;
extern u32 accepted_tri_meta_w;
extern u16 *link_word_tile_cell_lookup(void *);
extern u16 staged_meta_u16_cell;
extern s32 sithIntersect_CheckSphereFaceIntersectionEx(rdVector3 *ray_origin, rdVector3 *ray_dir, f32 max_t, f32 pad_f, f32 *t_out, rdVector3 *nrm_out, u32 flags);
extern void sithIntersect_GetProjectionAxes(f32 *pNormal, s32 *pAxis1, s32 *pAxis2);
extern s32 sithIntersect_CheckSphereFaceEdgeHit(rdVector3 *pRayOriginVec, rdVector3 *pPlaneDirVec, f32 maxTFloat, f32 snapDistFloat, u32 vertPairCountWord, f32 *pBestTOut, rdVector3 *pHitPosVec);
extern F5_PTR_CELL(WpCtx) wp_ctx_ptr;
extern void mesh_vertex_slot_alloc(SithLoMeshHdr *, s32 *, s32 *);
extern u8 sith_intersect_projection_axes_table[3][2];

s32 sithIntersect_CheckSphereFaceHitVerticesIntersection(rdVector3 *pPointVec, f32 testRadiusFloat, u32 edgeFlagsWord, rdVector3 *pOutClosestVec) {
    SithVec3Padded edgeVert0Vec;
    SithVec3Padded edgeVert1Vec;
    SithVec3Padded pointRelVert0Vec;
    SithVec3Padded edgeDirVec;
    SithVec3Padded closestPointVec;
    s32 ret;
    f32 best_dist;
    s32 idx;

    ret = 0;
    idx = 0;
    best_dist = testRadiusFloat + 1.0f;
    while (edgeFlagsWord != 0) {
        if (edgeFlagsWord & 1) {
            s32 idx0 = ((u16 *)tri_idx_list_ptr)[idx];
            s32 next_i;
            s32 idx1;
            f32 len;
            f32 proj;
            s32 kind;
            f32 dx, dy, dz, dist;

            if (idx0 & 0x8000) {
                next_i = 0;
                idx0 &= 0x7FFF;
            } else {
                next_i = idx + 1;
            }
            idx1 = ((u16 *)tri_idx_list_ptr)[next_i] & 0x7FFF;
            if (candidate_tri_backface_cell != 0) {
                idx0 ^= idx1;
                idx1 ^= idx0;
                idx0 ^= idx1;
            }

            edgeVert0Vec.x = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].x * vert_pos_scale_f;
            edgeVert0Vec.y = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].y * vert_pos_scale_f;
            edgeVert0Vec.z = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].z * vert_pos_scale_f;

            edgeVert1Vec.x = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].x * vert_pos_scale_f;
            edgeVert1Vec.y = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].y * vert_pos_scale_f;
            edgeVert1Vec.z = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].z * vert_pos_scale_f;

            pointRelVert0Vec.x = pPointVec->x - edgeVert0Vec.x;
            pointRelVert0Vec.y = pPointVec->y - edgeVert0Vec.y;
            pointRelVert0Vec.z = pPointVec->z - edgeVert0Vec.z;

            edgeDirVec.x = edgeVert1Vec.x - edgeVert0Vec.x;
            edgeDirVec.y = edgeVert1Vec.y - edgeVert0Vec.y;
            edgeDirVec.z = edgeVert1Vec.z - edgeVert0Vec.z;

            len = vec3_normalize(&edgeDirVec);
            proj = edgeDirVec.x * pointRelVert0Vec.x + edgeDirVec.y * pointRelVert0Vec.y + edgeDirVec.z * pointRelVert0Vec.z;
            if (!(proj < -testRadiusFloat) && !((proj - testRadiusFloat) > len)) {
                kind = 0x10;
                if (proj < 0.0f) {
                    closestPointVec.x = edgeVert0Vec.x;
                    closestPointVec.y = edgeVert0Vec.y;
                    closestPointVec.z = edgeVert0Vec.z;
                } else if (len < proj) {
                    closestPointVec.x = edgeVert1Vec.x;
                    closestPointVec.y = edgeVert1Vec.y;
                    closestPointVec.z = edgeVert1Vec.z;
                } else {
                    closestPointVec.x = edgeVert0Vec.x + edgeDirVec.x * proj;
                    closestPointVec.y = edgeVert0Vec.y + edgeDirVec.y * proj;
                    closestPointVec.z = edgeVert0Vec.z + edgeDirVec.z * proj;
                    kind = 8;
                }

                dx = pPointVec->x - closestPointVec.x;
                dy = pPointVec->y - closestPointVec.y;
                dz = pPointVec->z - closestPointVec.z;
                dist = sqrtf(dx * dx + dy * dy + dz * dz);
                if ((dist <= testRadiusFloat) & (dist < best_dist)) {
                    ret = kind;
                    best_dist = dist;
                    if (pOutClosestVec != 0) {
                        pOutClosestVec->x = closestPointVec.x;
                        pOutClosestVec->y = closestPointVec.y;
                        pOutClosestVec->z = closestPointVec.z;
                    }
                }
            }
        }
        edgeFlagsWord >>= 1;
        idx++;
    }
    return ret;
}

/* --- member 1: sithIntersect_CheckSphereThingModelIntersection --- */


s32 sithIntersect_CheckSphereThingModelIntersection(SithThing *pAltObj, rdVector3 *pRayOriginVec, rdVector3 *pRayDirVec, f32 moveDistFloat, f32 radiusFloat, SithThing *pObj, u32 hitFlagsWord, f32 *pOutHitDistFloat, rdVector3 *pOutHitNormVec) {
    f32 invMtxArr[16];
    f32 rayDirLocalArr[16];
    f32 rayOriginLocalArr[16];
    f32 objForwardArr[16];
    f32 hitDistFloat;
    s32 val = 0;

    if (pObj->flagsU.flags & SITH_TF_JEEPSTOP) {
        if (pAltObj == 0 || pAltObj->type != SITH_THING_PLAYER) {
            return 0;
        }
        if (pAltObj->flags3U.flags3 & SITH_PF_JEEP) {
            objForwardArr[0] = pObj->orient.rvec.y;
            objForwardArr[1] = pObj->orient.lvec.y;
            objForwardArr[2] = pObj->orient.uvec.y;
            if (objForwardArr[0] * pAltObj->physVelX + objForwardArr[1] * pAltObj->physVelY + objForwardArr[2] * pAltObj->physVelZ >= 0.0f) {
                return 0;
            }
        } else if (!(pAltObj->flags3U.flags3 & SITH_PF_MINECAR)) {
            return 0;
        }
    }

    if (!(hitFlagsWord & 0x80)) {
        if (pObj->finished_anim == SITH_COLLIDE_FACE) {
            val = 1;
        } else if (pAltObj != 0 && pAltObj->finished_anim == SITH_COLLIDE_FACE) {
            val = 1;
        }
    }

    if (sithIntersect_CheckSphereIntersection(pRayOriginVec, pRayDirVec, moveDistFloat, radiusFloat, ((rdVector3 *)&pObj->pos), (f32)pObj->collide_size_q12 * F5_INV_FX12_F, &hitDistFloat, val, hitFlagsWord) == 0) {
        return 0;
    }
    if (val == 0) {
        pOutHitNormVec->x = pRayOriginVec->x + pRayDirVec->x * hitDistFloat;
        pOutHitNormVec->y = pRayOriginVec->y + pRayDirVec->y * hitDistFloat;
        pOutHitNormVec->z = pRayOriginVec->z + pRayDirVec->z * hitDistFloat;
        pOutHitNormVec->x -= pObj->pos.x;
        pOutHitNormVec->y -= pObj->pos.y;
        pOutHitNormVec->z = 0.0f;
        vec3_normalize(pOutHitNormVec);
        *pOutHitDistFloat = hitDistFloat;
        return 1;
    } else {
        s32 flip = 1;
        SithThing *obj;
        s32 ret;

        if (pObj->finished_anim == SITH_COLLIDE_FACE) {
            flip = 0;
            obj = pObj;
            rayDirLocalArr[0] = pRayDirVec->x;
            rayDirLocalArr[1] = pRayDirVec->y;
            rayDirLocalArr[2] = pRayDirVec->z;
            rayOriginLocalArr[0] = pRayOriginVec->x;
            rayOriginLocalArr[1] = pRayOriginVec->y;
            rayOriginLocalArr[2] = pRayOriginVec->z;
        } else {
            obj = pAltObj;
            radiusFloat = (f32)pObj->collide_size_q12 * F5_INV_FX12_F;
            rayDirLocalArr[0] = -pRayDirVec->x;
            rayDirLocalArr[1] = -pRayDirVec->y;
            rayDirLocalArr[2] = -pRayDirVec->z;
            rayOriginLocalArr[0] = pObj->pos.x;
            rayOriginLocalArr[1] = pObj->pos.y;
            rayOriginLocalArr[2] = pObj->pos.z;
        }
        obj->orient.dvec.x = obj->pos.x;
        obj->orient.dvec.y = obj->pos.y;
        obj->orient.dvec.z = obj->pos.z;
        mtx_inverse_3x3(invMtxArr, &obj->orient.rvec.x);
        math_scalar_util_4(invMtxArr, rayOriginLocalArr, rayOriginLocalArr);
        math_scalar_util_5(invMtxArr, rayDirLocalArr, rayDirLocalArr);
        ret = sithIntersect_CheckSphereThingIntersection(rayOriginLocalArr, rayDirLocalArr, moveDistFloat, radiusFloat, ((u8 *)&obj->aux88U.aux88), pOutHitDistFloat, pOutHitNormVec);
        if (ret != 0) {
            math_scalar_util_5(&obj->orient.rvec.x, pOutHitNormVec, pOutHitNormVec);
            math_scalar_util_5(&obj->orient.rvec.x, &accepted_tri_nrm_x, &accepted_tri_nrm_x);
            if (flip != 0) {
                accepted_tri_nrm_x.x = -accepted_tri_nrm_x.x;
                accepted_tri_nrm_x.y = -accepted_tri_nrm_x.y;
                accepted_tri_nrm_x.z = -accepted_tri_nrm_x.z;
                pOutHitNormVec->x = -pOutHitNormVec->x;
                pOutHitNormVec->y = -pOutHitNormVec->y;
                pOutHitNormVec->z = -pOutHitNormVec->z;
            }
            ret |= 1;
        }
        return ret;
    }
}
/* --- member 2: sithIntersect_CheckSphereMeshIntersection --- */


s32 sithIntersect_CheckSphereMeshIntersection(s32 startPosWord, rdVector3 *pMoveNormVec, f32 moveDistFloat, f32 radiusFloat, f32 *pHitDistFloat, SithIntersectCountArg *pMeshDesc, rdVector3 *pHitNormVec)
{
  SithVec3Padded hitNormLocal;
  f32 best_dot = 1.0f;
  s32 best_type = 0;
  u32 count = pMeshDesc->tri_count_packed >> 6;
  u16 *p = (pMeshDesc->idx_u16 != 0xFFFF) ? ((u16 *) &F5_PTR(u8, ((WorldMeshCtx *)((WorldCtx *)world_ptr)->mesh_ctx)->face_indices_base)[pMeshDesc->idx_u16]) : (0);
  u16 *start = p;
  u32 i;
  for (i = 0; i < count; i++)
  {
    u16 idx = *p;
    SithLoS8Vec3 *nrm;
    u32 flags;
    s32 hit;
    candidate_tri_nrm_x.x = (f32) (((f64) (&((SithLoS8Vec3 *)tri_nrm_table_base_cell)[idx & 0x3FFF])->x) * 0.015625);
    candidate_tri_nrm_x.y = (f32) (((f64) (&((SithLoS8Vec3 *)tri_nrm_table_base_cell)[idx & 0x3FFF])->y) * 0.015625);
    candidate_tri_nrm_x.z = (f32) (((f64) (&((SithLoS8Vec3 *)tri_nrm_table_base_cell)[idx & 0x3FFF])->z) * 0.015625);
    p++;
    tri_idx_list_ptr = (F5Ptr32)(u32)p;
    flags = idx & 0xC000;
    hit = sithIntersect_CheckSphereFaceIntersectionEx(F5_PTR(void, startPosWord), pMoveNormVec, moveDistFloat, radiusFloat, pHitDistFloat, &hitNormLocal, 0);
    if (hit != 0)
    {
      f32 dot = ((candidate_tri_nrm_x.x * pMoveNormVec->x) + (candidate_tri_nrm_x.y * pMoveNormVec->y)) + (candidate_tri_nrm_x.z * pMoveNormVec->z);
      if ((((*pHitDistFloat) < moveDistFloat) || ((best_type != 4) && (hit == 4))) || (dot < best_dot))
      {
        moveDistFloat = *pHitDistFloat;
        best_type = hit;
        best_dot = dot;
        staged_meta_u16_cell = cur_tri_head_index_cell;
        pHitNormVec->x = hitNormLocal.x;
        pHitNormVec->y = hitNormLocal.y;
        pHitNormVec->z = hitNormLocal.z;
        accepted_tri_meta_w = flags | ((p - start) - 1);
        accepted_tri_nrm_x.x = candidate_tri_nrm_x.x;
        accepted_tri_nrm_x.y = candidate_tri_nrm_x.y;
        accepted_tri_nrm_x.z = candidate_tri_nrm_x.z;
      }
    }
    while (!((*(p++)) & 0x8000))
    {
    }

  }

  return best_type & 0xFF;
}
/* --- member 3: sithIntersect_CheckSphereIntersection --- */
/* match_v102: prof=gcc295_fpfix_o2_r4k_asn64 */


s32 sithIntersect_CheckSphereIntersection(rdVector3 *startPos, rdVector3 *moveNorm, f32 moveDist, f32 radius, rdVector3 *endPos, f32 sizeArg, f32 *hitDistancePtr, u8 bCheckEndPos, s32 colFlags) {
    SithVec3Padded diff;
    SithVec3Padded closest;
    f32 rsum;
    f32 rsum_sq;
    f32 dist_sq;

    diff.x = endPos->x - startPos->x;
    diff.y = endPos->y - startPos->y;
    diff.z = endPos->z - startPos->z;
    rsum = radius + sizeArg;
    rsum_sq = rsum * rsum;

    if (moveDist != 0.0f) {
        f32 dot = moveNorm->x * diff.x + moveNorm->y * diff.y + moveNorm->z * diff.z;
        if (dot < 0.0f) {
            if (!bCheckEndPos) {
                return 0;
            }
        } else {
            if (dot > moveDist + rsum) {
                return 0;
            }
            {
                f32 cx = startPos->x + moveNorm->x * dot;
                f32 dx = endPos->x - cx;
                f32 cy = startPos->y + moveNorm->y * dot;
                f32 dy = endPos->y - cy;
                f32 cz = startPos->z + moveNorm->z * dot;
                f32 dz = endPos->z - cz;
                dist_sq = dx * dx + dy * dy + dz * dz;
                closest.x = cx;
                closest.y = cy;
                closest.z = cz;
                if (dist_sq < rsum_sq) {
                    f32 t = dot - sqrtf(rsum_sq - dist_sq);
                    if (t < 0.0f) {
                        *hitDistancePtr = 0.0f;
                        return 1;
                    }
                    if (t > moveDist) {
                        return 0;
                    }
                    *hitDistancePtr = t;
                    return 1;
                }
            }
            return 0;
        }
    }

    dist_sq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
    if (dist_sq < rsum_sq) {
        if (colFlags & 0x400) {
            *hitDistancePtr = sqrtf(dist_sq);
        } else {
            *hitDistancePtr = 0.0f;
        }
        return 1;
    }
    return 0;
}

/* --- member 4: sithIntersect_CheckFaceVertices2D --- */


s32 sithIntersect_CheckFaceVertices2D(f32 *pFaceVertsFloat, f32 unusedArg1Float, u32 *pOutSideMaskWord) {
    F5Vec3fPadded candidatePtVec;
    F5Vec3fPadded edgeVec;
    F5Vec3fPadded curVertRelVec;
    s32 projAxis1;
    s32 projAxis2;
    s32 idx;
    s32 count;
    u32 mask;
    s32 prev_side;
    s32 next_idx;
    s32 idx1;

    if (pOutSideMaskWord != 0) {
        *pOutSideMaskWord = 0;
    }
    sithIntersect_GetProjectionAxes(((f32 *)(&candidate_tri_nrm_x)), &projAxis1, &projAxis2);
    idx = 0;
    count = 0;
    mask = 1;
    prev_side = -1;
    candidatePtVec.x = pFaceVertsFloat[projAxis1];
    candidatePtVec.y = pFaceVertsFloat[projAxis2];

    do {
        u16 raw0 = ((u16 *)tri_idx_list_ptr)[idx];
        u16 raw1;
        f32 s0x, s1x;

        if (raw0 & 0x8000) {
            raw0 &= 0x7FFF;
            idx1 = 0;
            next_idx = idx + 1;
        } else {
            idx1 = idx + 1;
            next_idx = idx1;
        }

        curVertRelVec.x = (f32)(-projAxis1[((SithLoTriVert *)vert_pool_ptr)[raw0].c]) * vert_pos_scale_f;
        raw1 = ((u16 *)tri_idx_list_ptr)[idx1] & 0x7FFF;
        curVertRelVec.y = (f32)(-projAxis2[((SithLoTriVert *)vert_pool_ptr)[raw0].c]) * vert_pos_scale_f;
        s1x = (f32)(-projAxis1[((SithLoTriVert *)vert_pool_ptr)[raw1].c]) * vert_pos_scale_f;
        s0x = curVertRelVec.x;
        edgeVec.x = s0x - s1x;
        edgeVec.y = curVertRelVec.y - (f32)(-projAxis2[((SithLoTriVert *)vert_pool_ptr)[raw1].c]) * vert_pos_scale_f;

        s0x += candidatePtVec.x;
        s1x += candidatePtVec.x;
        if ((s0x != 0.0f) | (s1x != 0.0f)) {
            f32 cross;
            s32 lt0;

            curVertRelVec.x += candidatePtVec.x;
            curVertRelVec.y += candidatePtVec.y;
            cross = curVertRelVec.x * edgeVec.y - curVertRelVec.y * edgeVec.x;
            lt0 = cross < 0.0f;
            if ((lt0 != candidate_tri_backface_cell) && (pOutSideMaskWord != 0)) {
                *pOutSideMaskWord |= mask;
            }
            if (edgeVec.x != 0.0f) {
                u8 side = (edgeVec.x > 0.0f) ? (candidate_tri_backface_cell == 0) : candidate_tri_backface_cell;
                if ((prev_side < 0) | (prev_side != side)) {
                    s32 lt0x = s0x < 0.0f;
                    s32 lt1x = s1x < 0.0f;
                    if (((s0x == 0.0f) | (s1x == 0.0f)) || (lt0x != lt1x)) {
                        if (cross != 0.0f) {
                            if (lt0 != ((cross - edgeVec.x * 4096.0f) < 0.0f)) {
                                count++;
                                prev_side = side;
                            }
                        } else if (side != 0) {
                            count++;
                            prev_side = side;
                        }
                    }
                }
            }
        }
        mask <<= 1;
        idx = next_idx;
    } while (idx1 != 0);

    return count & 1;
}

/* --- member 5: sithIntersect_CheckSphereFaceIntersectionEx --- */


static __inline__ f32 sithIntersect_MaxFloat(f32 a, f32 b) {
    if (!(a < b)) {
        return a;
    }
    return b;
}

static __inline__ f32 sithIntersect_MinFloat(f32 a, f32 b) {
    if (!(a > b)) {
        return a;
    }
    return b;
}

static __inline__ f32 sithIntersect_ClipNearZero(f32 x) {
    if (((x < 0.0f) ? -x : x) > 1e-5f) {
        return x;
    }
    return 0.0f;
}

static __inline__ u8 sithIntersect_CheckSpherePlaneHitInline(rdVector3 *ray_origin, rdVector3 *ray_dir, SithVec3Padded *tri_vert, f32 max_t, f32 pad_f, u32 flags, f32 *out_t) {
    f32 dist;
    f32 d0;
    f32 denom;

    dist = candidate_tri_nrm_x.x * (ray_origin->x - tri_vert->x) +
           candidate_tri_nrm_x.y * (ray_origin->y - tri_vert->y) +
           candidate_tri_nrm_x.z * (ray_origin->z - tri_vert->z);

    if (dist < -0.0f) {
        return 0;
    }
    dist -= pad_f;
    d0 = dist - 0.0f;
    if (d0 > max_t) {
        return 0;
    }
    if (dist < -0.0f) {
        if (flags & 0x400) {
            *out_t = pad_f;
        } else {
            *out_t = 0.0f;
        }
        return 1;
    }
    denom = -(candidate_tri_nrm_x.x * ray_dir->x +
              candidate_tri_nrm_x.y * ray_dir->y +
              candidate_tri_nrm_x.z * ray_dir->z);
    if (denom <= 0.0f) {
        return 0;
    }
    if (denom * max_t < d0) {
        return 0;
    }
    *out_t = dist / denom;
    *out_t = sithIntersect_MaxFloat(*out_t, 0.0f);
    *out_t = sithIntersect_MinFloat(*out_t, max_t);
    return 1;
}

s32 sithIntersect_CheckSphereFaceIntersectionEx(rdVector3 *ray_origin, rdVector3 *ray_dir, f32 max_t, f32 pad_f, f32 *t_out, rdVector3 *nrm_out, u32 flags) {
    SithVec3Padded hit_pt;
    SithVec3Padded tri_vert;
    u32 probe_out;
    SithWpNorm *vp;
    f32 dist;
    f32 t;

    candidate_tri_backface_cell = 0;

    if ((flags & 0x400) == 0) {
        if (ray_dir->x * candidate_tri_nrm_x.x + ray_dir->y * candidate_tri_nrm_x.y + ray_dir->z * candidate_tri_nrm_x.z >= 0.0f) {
            return 0;
        }
    }

    cur_tri_head_index_cell = *(u16 *)tri_idx_list_ptr;
    vp = &((SithWpNorm *)vert_pool_ptr)[cur_tri_head_index_cell];
    tri_vert.x = (f32)vp->x * vert_pos_scale_f;
    tri_vert.y = (f32)vp->y * vert_pos_scale_f;
    tri_vert.z = (f32)vp->z * vert_pos_scale_f;

    if (!sithIntersect_CheckSpherePlaneHitInline(ray_origin, ray_dir, &tri_vert, max_t, pad_f, flags, &t)) {
        return 0;
    }

    if (t != 0.0f) {
        hit_pt.x = ray_origin->x + ray_dir->x * t;
        hit_pt.y = ray_origin->y + ray_dir->y * t;
        hit_pt.z = ray_origin->z + ray_dir->z * t;
    } else {
        hit_pt.x = ray_origin->x;
        hit_pt.y = ray_origin->y;
        hit_pt.z = ray_origin->z;
    }

    {
        f32 d2;
        dist = candidate_tri_nrm_x.x * (hit_pt.x - tri_vert.x) +
               candidate_tri_nrm_x.y * (hit_pt.y - tri_vert.y) +
               candidate_tri_nrm_x.z * (hit_pt.z - tri_vert.z);

        d2 = sithIntersect_ClipNearZero(dist);

        if (d2 != 0.0f) {
            d2 = -d2;
            hit_pt.x += candidate_tri_nrm_x.x * d2;
            hit_pt.y += candidate_tri_nrm_x.y * d2;
            hit_pt.z += candidate_tri_nrm_x.z * d2;
        }
    }

    if (sithIntersect_CheckFaceVertices2D(&hit_pt, pad_f, &probe_out) != 0) {
        if (nrm_out != 0) {
            nrm_out->x = candidate_tri_nrm_x.x;
            nrm_out->y = candidate_tri_nrm_x.y;
            nrm_out->z = candidate_tri_nrm_x.z;
        }
        *t_out = t;
        return 4;
    }

    if (pad_f != 0.0f) {
        return sithIntersect_CheckSphereFaceEdgeHit(ray_origin, ray_dir, max_t, pad_f, probe_out, t_out, nrm_out);
    }

    return 0;
}

/* --- member 6: sithIntersect_CheckSphereFaceIntersection --- */


inline static u8 sithIntersect_CheckSphereHitInline(rdVector3 *pStartPosVec, rdVector3 *pMoveNormVec, f32 moveDistFloat, f32 radiusFloat, f32 *pOutTFloat, u32 hitFlagsWord, f32 *v)
{
  f32 d0 = ((candidate_tri_nrm_x.x * (pStartPosVec->x - v[0])) + (candidate_tri_nrm_x.y * (pStartPosVec->y - v[1]))) + (candidate_tri_nrm_x.z * (pStartPosVec->z - v[2]));
  f32 d1m;
  f32 nd;
  if (d0 < (-0.0f))
  {
    return 0;
  }
  d0 -= radiusFloat;
  d1m = d0 - 0.0f;
  if (d1m > moveDistFloat)
  {
    return 0;
  }
  if (d0 < (-0.0f))
  {
    if (hitFlagsWord & 0x400)
    {
      *pOutTFloat = radiusFloat;
    }
    else
    {
      *pOutTFloat = 0.0f;
    }
    return 1;
  }
  nd = -(((candidate_tri_nrm_x.x * pMoveNormVec->x) + (candidate_tri_nrm_x.y * pMoveNormVec->y)) + (candidate_tri_nrm_x.z * pMoveNormVec->z));
  if (nd <= 0.0f)
  {
    return 0;
  }
  if ((nd * moveDistFloat) < d1m)
  {
    return 0;
  }
  *pOutTFloat = d0 / nd;
  *pOutTFloat = ((*pOutTFloat) < 0.0f) ? (0.0f) : (*pOutTFloat);
  *pOutTFloat = ((*pOutTFloat) > moveDistFloat) ? (moveDistFloat) : (*pOutTFloat);
  return 1;
}

s32 sithIntersect_CheckSphereFaceIntersection(rdVector3 *startPos, rdVector3 *moveNorm, f32 moveDistance, f32 radius, u32 pFace, f32 *aVertices, u32 hitDistPtr)
{
  f32 hitPointArr[16];
  f32 triVertArr[16];
  s32 insideTestWord;
  u16 *tri;
  SithWpNorm *verts;
  SithWpNorm *nrms;
  f32 nx;
  f32 ny;
  f32 nz;
  s32 ret;
  tri = &F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals)[(u16) pFace];
  verts = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->verts);
  triVertArr[0] = ((f32) verts[tri[3]].x) * vert_pos_scale_f;
  triVertArr[1] = ((f32) verts[tri[3]].y) * vert_pos_scale_f;
  ret = tri[3];
  triVertArr[2] = ((f32) verts[ret].z) * vert_pos_scale_f;
  nrms = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
  nx = ((f32) nrms[tri[1]].x) * 6.1035156e-05f;
  candidate_tri_nrm_x.x = nx;
  ny = ((f32) nrms[tri[1]].y) * 6.1035156e-05f;
  candidate_tri_nrm_x.y = ny;
  nz = ((f32) nrms[tri[1]].z) * 6.1035156e-05f;
  vert_pool_ptr = (u32)(verts);
  tri_idx_list_ptr = (F5Ptr32)(u32)(tri + 3);
  candidate_tri_nrm_x.z = nz;
  if (pFace & 0x40000000)
  {
    candidate_tri_backface_cell = 1;
    candidate_tri_nrm_x.x = -nx;
    candidate_tri_nrm_x.y = -ny;
    candidate_tri_nrm_x.z = -nz;
  }
  else
  {
    candidate_tri_backface_cell = 0;
  }
  if (sithIntersect_CheckSphereHitInline(startPos, moveNorm, moveDistance, radius, aVertices, hitDistPtr, triVertArr) == 0)
  {
    candidate_tri_backface_cell = 0;
    return 0;
  }
  if (radius == 0.0f)
  {
    f32 t = *aVertices;
    if (t != 0.0f)
    {
      hitPointArr[0] = startPos->x + (moveNorm->x * t);
      hitPointArr[1] = startPos->y + (moveNorm->y * t);
      hitPointArr[2] = startPos->z + (moveNorm->z * t);
    }
    else
    {
      hitPointArr[0] = startPos->x;
      hitPointArr[1] = startPos->y;
      hitPointArr[2] = startPos->z;
    }
    if (sithIntersect_CheckFaceVertices2D(hitPointArr, 0.0f, &insideTestWord) == 0)
    {
      ret = 0;
      return ret;
    }
    return 4;
  }
  return 4;
}

/* --- member 7: sithIntersect_TestSphereFaceHit --- */


u8 sithIntersect_TestSphereFaceHit(rdVector3 *pRayOriginVec, rdVector3 *pRayDirVec, f32 rayParamFloat, f32 triPlaneEpsFloat, u32 facePackedWord, f32 *pOutTFloat) {
    SithVec3Padded hitPointVec;
    SithVec3Padded probePointVec;
    SithVec3Padded triVertPosVec;
    u32 outsideEdgeMask;
    u16 *p;
    SithWpNorm *wpNorm;
    f32 nx, ny, nz;
    WpCtx *wp;
    u16 *p2;
    SithWpNorm *wpNorm2;
    f32 d0;

    u32 idx = facePackedWord & 0xFFFF;
        u16 *ptr = F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals);
        p = (u16 *)(((facePackedWord & 0xFFFF) * 2) + (u32)F5_PTR(u16, F5_PTR_GET(wp_ctx_ptr, WpCtx)->portals));
    wpNorm = F5_PTR(SithWpNorm, F5_PTR_GET(wp_ctx_ptr, WpCtx)->normals);
    nx = (f32)wpNorm[p[1]].x * 6.1035156e-05f;
    candidate_tri_nrm_x.x = nx;
    ny = (f32)wpNorm[p[1]].y * 6.1035156e-05f;
    candidate_tri_nrm_x.y = ny;
    nz = (f32)wpNorm[p[1]].z * 6.1035156e-05f;
    candidate_tri_nrm_x.z = nz;
    if (facePackedWord & 0x40000000) {
        candidate_tri_backface_cell = 1;
        candidate_tri_nrm_x.x = -nx;
        candidate_tri_nrm_x.y = -ny;
        candidate_tri_nrm_x.z = -nz;
    } else {
        candidate_tri_backface_cell = 0;
    }

    wp = F5_PTR_GET(wp_ctx_ptr, WpCtx);
    p2 = &F5_PTR(u16, wp->portals)[facePackedWord & 0xFFFF];
    wpNorm2 = F5_PTR(SithWpNorm, wp->verts);
    triVertPosVec.x = (f32)wpNorm2[p2[3]].x * vert_pos_scale_f;
    triVertPosVec.y = (f32)wpNorm2[p2[3]].y * vert_pos_scale_f;
    triVertPosVec.z = (f32)wpNorm2[p2[3]].z * vert_pos_scale_f;

    d0 = candidate_tri_nrm_x.x * (pRayOriginVec->x - triVertPosVec.x) + candidate_tri_nrm_x.y * (pRayOriginVec->y - triVertPosVec.y) + candidate_tri_nrm_x.z * (pRayOriginVec->z - triVertPosVec.z);
    vert_pool_ptr = (u32)(wpNorm2);
    tri_idx_list_ptr = (F5Ptr32)(u32)(p2 + 3);
    if (d0 < 0.0f) {
        return 0;
    }
    if (d0 >= triPlaneEpsFloat) {
        f32 d1;
        f32 t;
        probePointVec.x = pRayOriginVec->x + pRayDirVec->x * rayParamFloat;
        probePointVec.y = pRayOriginVec->y + pRayDirVec->y * rayParamFloat;
        probePointVec.z = pRayOriginVec->z + pRayDirVec->z * rayParamFloat;
        d1 = candidate_tri_nrm_x.x * (probePointVec.x - triVertPosVec.x) + candidate_tri_nrm_x.y * (probePointVec.y - triVertPosVec.y) + candidate_tri_nrm_x.z * (probePointVec.z - triVertPosVec.z);
        if (d1 >= triPlaneEpsFloat) {
            return 0;
        }
        t = (rayParamFloat * (d0 - triPlaneEpsFloat)) / (d0 - d1);
        *pOutTFloat = t;
        hitPointVec.x = pRayOriginVec->x + pRayDirVec->x * t;
        hitPointVec.y = pRayOriginVec->y + pRayDirVec->y * t;
        hitPointVec.z = pRayOriginVec->z + pRayDirVec->z * t;
    } else {
        *pOutTFloat = 0.0f;
        hitPointVec.x = pRayOriginVec->x;
        hitPointVec.y = pRayOriginVec->y;
        hitPointVec.z = pRayOriginVec->z;
    }

    if (sithIntersect_CheckFaceVertices2D(&hitPointVec, triPlaneEpsFloat, &outsideEdgeMask) != 0) {
        return 4;
    }
    if (triPlaneEpsFloat != 0.0f) {
        return sithIntersect_CheckSphereFaceEdgeHit(pRayOriginVec, pRayDirVec, rayParamFloat, triPlaneEpsFloat, outsideEdgeMask, pOutTFloat, 0);
    }
    return 0;
}

/* --- member 8: sithIntersect_CheckSphereFaceEdgeHit --- */
/* wave77: exact=2220/2220B (+1244B) op=2220/2220B dist=100.00% dw=0 | gcc295_fpfix_o2_r4k_asn64 */


s32 sithIntersect_CheckSphereFaceEdgeHit(rdVector3 *pRayOriginVec, rdVector3 *pPlaneDirVec, f32 maxTFloat, f32 snapDistFloat, u32 vertPairCountWord, f32 *pBestTOut, rdVector3 *pHitPosVec) {
    SithVec3Padded vert0PosVec;
    SithVec3Padded vert1PosVec;
    SithVec3Padded planeNormalVec;
    SithVec3Padded originRelVert0Vec;
    SithVec3Padded crossVec;
    SithVec3Padded snapPointVec;
    SithVec3Padded edgeVec;
    s32 idx;
    s32 ret;
    f32 best_t;
    s32 next_i;
    f32 d2;
    f32 r2;

    best_t = 1e30f;
    ret = 0;
    next_i = 1;
    idx = 0;

    while ((next_i != 0) & (vertPairCountWord != 0)) {
        if (vertPairCountWord & 1) {
            u16 idx0 = ((u16 *)tri_idx_list_ptr)[idx];
            u16 idx1;
            f32 dist;

            if (idx0 & 0x8000) {
                idx0 &= 0x7FFF;
                next_i = 0;
            } else {
                next_i = idx + 1;
            }

            vert0PosVec.x = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].x * vert_pos_scale_f;
            vert0PosVec.y = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].y * vert_pos_scale_f;
            vert0PosVec.z = (f32)((SithWpNorm *)vert_pool_ptr)[idx0].z * vert_pos_scale_f;

            idx1 = ((u16 *)tri_idx_list_ptr)[next_i] & 0x7FFF;
            vert1PosVec.x = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].x * vert_pos_scale_f;
            vert1PosVec.y = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].y * vert_pos_scale_f;
            vert1PosVec.z = (f32)((SithWpNorm *)vert_pool_ptr)[idx1].z * vert_pos_scale_f;

            edgeVec.x = vert1PosVec.x - vert0PosVec.x;
            edgeVec.y = vert1PosVec.y - vert0PosVec.y;
            edgeVec.z = vert1PosVec.z - vert0PosVec.z;

            planeNormalVec.x = edgeVec.y * pPlaneDirVec->z - edgeVec.z * pPlaneDirVec->y;
            planeNormalVec.y = edgeVec.z * pPlaneDirVec->x - edgeVec.x * pPlaneDirVec->z;
            planeNormalVec.z = edgeVec.x * pPlaneDirVec->y - edgeVec.y * pPlaneDirVec->x;

            if (vec3_normalize(&planeNormalVec) != 0.0f) {
                originRelVert0Vec.x = pRayOriginVec->x - vert0PosVec.x;
                originRelVert0Vec.y = pRayOriginVec->y - vert0PosVec.y;
                originRelVert0Vec.z = pRayOriginVec->z - vert0PosVec.z;

                dist = planeNormalVec.x * originRelVert0Vec.x + planeNormalVec.y * originRelVert0Vec.y + planeNormalVec.z * originRelVert0Vec.z;
                if (dist < 0.0f) {
                    dist = -dist;
                }

                if (dist < snapDistFloat) {
                    f32 len;
                    f32 denom;
                    f32 t;
                    f32 proj;

                    r2 = snapDistFloat * snapDistFloat;
                    d2 = dist * dist;
                    len = vec3_normalize(&edgeVec);

                    crossVec.x = edgeVec.y * planeNormalVec.z - edgeVec.z * planeNormalVec.y;
                    crossVec.y = edgeVec.z * planeNormalVec.x - edgeVec.x * planeNormalVec.z;
                    crossVec.z = edgeVec.x * planeNormalVec.y - edgeVec.y * planeNormalVec.x;

                    denom = -(crossVec.x * pPlaneDirVec->x + crossVec.y * pPlaneDirVec->y + crossVec.z * pPlaneDirVec->z);
                    if (denom != 0.0f) {
                        t = (crossVec.x * originRelVert0Vec.x + crossVec.y * originRelVert0Vec.y + crossVec.z * originRelVert0Vec.z) / denom;
                    } else {
                        t = 0.0f;
                    }
                    proj = r2 - d2;
                    proj = sqrtf(proj);
                    proj /= denom;
                    t -= proj;

                    if (!(t > maxTFloat)) {
                        SithVec3Padded *ep;

                        if (t < 0.0f) {
                            f32 dx, dy, dz;
                            dist = edgeVec.x * originRelVert0Vec.x + edgeVec.y * originRelVert0Vec.y + edgeVec.z * originRelVert0Vec.z;

                            crossVec.x = vert0PosVec.x + edgeVec.x * dist;
                            crossVec.y = vert0PosVec.y + edgeVec.y * dist;
                            crossVec.z = vert0PosVec.z + edgeVec.z * dist;

                            dx = pRayOriginVec->x - crossVec.x;
                            dy = pRayOriginVec->y - crossVec.y;
                            dz = pRayOriginVec->z - crossVec.z;

                            d2 = dx * dx + dy * dy + dz * dz;
                            if (!(d2 > r2)) {
                                s32 hit = 1;
                                if ((dist > len) | (dist < 0.0f)) {
                                    if (dist < -snapDistFloat) {
                                        hit = 0;
                                    } else if (dist > len + snapDistFloat) {
                                        hit = 0;
                                    } else {
                                        f32 ax = pRayOriginVec->x - vert0PosVec.x;
                                        f32 ay = pRayOriginVec->y - vert0PosVec.y;
                                        f32 az = pRayOriginVec->z - vert0PosVec.z;
                                        if (ax * ax + ay * ay + az * az > r2) {
                                            f32 bx = pRayOriginVec->x - vert1PosVec.x;
                                            f32 by = pRayOriginVec->y - vert1PosVec.y;
                                            f32 bz = pRayOriginVec->z - vert1PosVec.z;
                                            if (bx * bx + by * by + bz * bz > r2) {
                                                hit = 0;
                                            }
                                        }
                                    }
                                }
                                if (hit != 0) {
                                    *pBestTOut = 0.0f;
                                    if (pHitPosVec != 0) {
                                        pHitPosVec->x = candidate_tri_nrm_x.x;
                                        pHitPosVec->y = candidate_tri_nrm_x.y;
                                        pHitPosVec->z = candidate_tri_nrm_x.z;
                                    }
                                    return 8;
                                }
                                crossVec.x = pRayOriginVec->x;
                                crossVec.y = pRayOriginVec->y;
                                crossVec.z = pRayOriginVec->z;
                            } else {
                                goto next_edge;
                            }
                        } else {
                            crossVec.x = pRayOriginVec->x + pPlaneDirVec->x * t;
                            crossVec.y = pRayOriginVec->y + pPlaneDirVec->y * t;
                            crossVec.z = pRayOriginVec->z + pPlaneDirVec->z * t;
                        }

                        crossVec.x = crossVec.x - vert0PosVec.x;
                        crossVec.y = crossVec.y - vert0PosVec.y;
                        crossVec.z = crossVec.z - vert0PosVec.z;
                        proj = edgeVec.x * crossVec.x + edgeVec.y * crossVec.y + edgeVec.z * crossVec.z;

                        ep = 0;
                        if (proj < 0.0f) {
                            ep = &vert0PosVec;
                        } else if (proj > len) {
                            ep = &vert1PosVec;
                        }

                        if (ep != 0) {
                            crossVec.x = ep->x - pRayOriginVec->x;
                            crossVec.y = ep->y - pRayOriginVec->y;
                            crossVec.z = ep->z - pRayOriginVec->z;
                            dist = pPlaneDirVec->x * crossVec.x + pPlaneDirVec->y * crossVec.y + pPlaneDirVec->z * crossVec.z;
                            if (!(dist < 0.0f)) {
                                if (!(dist > maxTFloat)) {
                                    f32 dx, dy, dz;
                                    crossVec.x = pRayOriginVec->x + pPlaneDirVec->x * dist;
                                    crossVec.y = pRayOriginVec->y + pPlaneDirVec->y * dist;
                                    crossVec.z = pRayOriginVec->z + pPlaneDirVec->z * dist;
                                    dx = crossVec.x - ep->x;
                                    dy = crossVec.y - ep->y;
                                    dz = crossVec.z - ep->z;
                                    d2 = dx * dx + dy * dy + dz * dz;
                                    if (d2 < r2) {
                                        proj = r2 - d2;
                                        proj = sqrtf(proj);
                                        t = dist - proj;
                                        if (t < 0.0f) {
                                            t = 0.0f;
                                        }
                                        if ((ret == 0) | (t < best_t)) {
                                            best_t = t;
                                            ret = 0x10;
                                            if (pHitPosVec != 0) {
                                                crossVec.x = pRayOriginVec->x + pPlaneDirVec->x * t;
                                                crossVec.y = pRayOriginVec->y + pPlaneDirVec->y * t;
                                                crossVec.z = pRayOriginVec->z + pPlaneDirVec->z * t;
                                                pHitPosVec->x = crossVec.x - ep->x;
                                                pHitPosVec->y = crossVec.y - ep->y;
                                                pHitPosVec->z = crossVec.z - ep->z;
                                                vec3_normalize(pHitPosVec);
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (t < 0.0f) {
                                t = 0.0f;
                            }
                            if ((ret == 0) | (t < best_t)) {
                                best_t = t;
                                ret = 8;
                                if (pHitPosVec != 0) {
                                    crossVec.x = pRayOriginVec->x + pPlaneDirVec->x * t;
                                    crossVec.y = pRayOriginVec->y + pPlaneDirVec->y * t;
                                    crossVec.z = pRayOriginVec->z + pPlaneDirVec->z * t;
                                    snapPointVec.x = vert0PosVec.x + edgeVec.x * proj;
                                    snapPointVec.y = vert0PosVec.y + edgeVec.y * proj;
                                    snapPointVec.z = vert0PosVec.z + edgeVec.z * proj;
                                    pHitPosVec->x = crossVec.x - snapPointVec.x;
                                    pHitPosVec->y = crossVec.y - snapPointVec.y;
                                    pHitPosVec->z = crossVec.z - snapPointVec.z;
                                    vec3_normalize(pHitPosVec);
                                }
                            }
                        }
                    }
                }
            }
        }
next_edge:
        vertPairCountWord >>= 1;
        idx++;
    }

    if (ret != 0) {
        *pBestTOut = best_t;
    }
    return ret;
}

/* --- member 9: sithIntersect_IsSphereInSector --- */
/* MATCHING TIER-1 C FUNCTION: sithIntersect_IsSphereInSector (profile=gcc295_fpfix_o2_r4k_cop1_gas0) */

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 pad[13];
} SithWorldVecPad;

typedef struct {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct {
    u16 f0;
    u16 f2;
    u8 f4;
    u8 pad5[0xB];
    u16 f10;
    u8 pad12[0x10];
    s16 radius;     /* 0x22 */
    s16 cx;         /* 0x24 */
    s16 cy;         /* 0x26 */
    s16 cz;         /* 0x28 */
    u8 pad2a[0x16];
} SithIntersectSector;         /* size 0x40 */

typedef struct {
    u16 f0;
    u16 nrm_idx;    /* 0x02 */
    u16 f4;
    u16 vtx_idx;    /* 0x06 */
} PlaneRec;

typedef struct {
    u16 f0;
    u16 f2;
    u16 nrm_idx;    /* 0x04 */
    u16 f6;
} TileRec;          /* size 0x08 */

typedef struct {
    u32 f0;
    F5Ptr32 verts;   /* 0x04 */
    union { F5Ptr32 p; F5Ptr32 v; } norms;   /* 0x08 */
    F5Ptr32 tiles; /* 0x0C */
    F5Ptr32 secs; /* 0x10 */
    F5Ptr32 planes;    /* 0x14 */
    F5Ptr32 entries;   /* 0x18 */
} WpCtx52DCC;

s32 sithIntersect_IsSphereInSector(Vec3 *pt, u16 sec_idx) {
    SithWorldVecPad d;
    SithWorldVecPad diff;
    SithIntersectSector *sec;
    f32 rad;
    f32 inv_len;
    f32 dot;
    Vec3s *n;

    sec = &F5_PTR(SithIntersectSector, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->secs)[sec_idx];
    diff.x = (f32)sec->cx * F5_INV_FX8_F - pt->x;
    diff.y = (f32)sec->cy * F5_INV_FX8_F - pt->y;
    diff.z = (f32)sec->cz * F5_INV_FX8_F - pt->z;
    rad = (f32)sec->radius * F5_INV_FX8_F;
    if (rad * rad < diff.x * diff.x + diff.y * diff.y + diff.z * diff.z) {
        return 0;
    }

    if (sec->f10 != 0xFFFF) {
        u32 idx = sec->f10;
        u32 entry;
        do {
            entry = F5_PTR(u32, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->entries)[idx++];
            if (!(entry & 0x10000000)) {
                PlaneRec *pr = (PlaneRec *)(F5_PTR(u16, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->planes) + (entry & 0xFFFF));
                Vec3s *v = &F5_PTR(Vec3s, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->verts)[pr->vtx_idx];
                s32 fail;

                d.x = pt->x - (f32)v->x * F5_INV_FX8_F;
                d.y = pt->y - (f32)v->y * F5_INV_FX8_F;
                n = &F5_PTR(Vec3s, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->norms.p)[pr->nrm_idx];
                d.z = pt->z - (f32)v->z * F5_INV_FX8_F;
                inv_len = F5_INV_FX14_F / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
                dot = ((f32)n->x * d.x + (f32)n->y * d.y + (f32)n->z * d.z) * inv_len;
                fail = (dot < -0.002f) | (dot > 1.002f);
                if (entry & 0x40000000) {
                    fail = !fail;
                }
                if (fail) {
                    return 0;
                }
            }
        } while (!(entry & 0x80000000));
    }

    {
        u32 i;
        for (i = sec->f2; i < (u32)(sec->f2 + sec->f4); i++) {
            TileRec *tr = &F5_PTR(TileRec, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->tiles)[i];
            u16 vidx = *link_word_tile_cell_lookup(tr) & 0x7FFF;
            Vec3s *v = &F5_PTR(Vec3s, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->verts)[vidx];

            d.x = pt->x - (f32)v->x * F5_INV_FX8_F;
            d.y = pt->y - (f32)v->y * F5_INV_FX8_F;
            n = &F5_PTR(Vec3s, ((WpCtx52DCC *)F5_PTR_GET(wp_ctx_ptr, WpCtx))->norms.p)[tr->nrm_idx & SITH_SURF_NRM_IDX_MASK];
            d.z = pt->z - (f32)v->z * F5_INV_FX8_F;
            inv_len = F5_INV_FX14_F / sqrtf(d.x * d.x + d.y * d.y + d.z * d.z);
            dot = ((f32)n->x * d.x + (f32)n->y * d.y + (f32)n->z * d.z) * inv_len;
            if ((dot < -0.002f) | (dot > 1.002f)) {
                return 0;
            }
        }
    }

    return 1;
}

s32 sithIntersect_CheckSphereHit(Vec3 *ray_orig, Vec3 *ray_dir, f32 max_t, f32 radius, Vec3 *plane_nrm, Vec3 *plane_pt, f32 *out_t, u32 flags) {
    f32 dist;
    f32 d0;
    f32 denom;

    dist = plane_nrm->x * (ray_orig->x - plane_pt->x)
         + plane_nrm->y * (ray_orig->y - plane_pt->y)
         + plane_nrm->z * (ray_orig->z - plane_pt->z);
    if (dist < -0.0f) {
        return 0;
    }
    dist -= radius;
    d0 = dist - 0.0f;
    if (d0 > max_t) {
        return 0;
    }
    if (dist < -0.0f) {
        if (flags & 0x400) {
            *out_t = radius;
        } else {
            *out_t = 0.0f;
        }
        return 1;
    }
    denom = -(plane_nrm->x * ray_dir->x + plane_nrm->y * ray_dir->y + plane_nrm->z * ray_dir->z);
    if (denom <= 0.0f) {
        return 0;
    }
    if (denom * max_t < d0) {
        return 0;
    }
    *out_t = dist / denom;
    *out_t = (*out_t < 0.0f) ? 0.0f : *out_t;
    *out_t = (*out_t > max_t) ? max_t : *out_t;
    return 1;
}

/* --- member 10: sithIntersect_CheckSphereThingIntersection --- */


s32 sithIntersect_CheckSphereThingIntersection(s32 rayOriginVecWord, s32 rayDirLocalVecWord, f32 moveDistFloat, f32 radiusFloat, F5_PTR_CELL(SithLoMeshHdr) *ppMeshHdr, f32 *pOutHitDistFloat, s32 pOutHitNormVecWord)
{
    SithLoMeshHdr *hdr = F5_PTR_LOAD(ppMeshHdr, SithLoMeshHdr);
    SithLoTriEntry *tris;
    u32 i;
    s32 ret;
    u32 count;

    mesh_vertex_slot_alloc(hdr, &vert_pool_ptr, &tri_nrm_table_base_cell);
    vert_pos_scale_f = F5_INV_FX12_F;
    count = hdr->flags & 0x3F;
    tris = hdr->tris;
    ret = 0;
    for (i = 0; i < count; i++) {
        SithLoTriEntry *tri = &tris[i];
        if (tri->id_u16 != 0xFFFF) {
            s32 hit = sithIntersect_CheckSphereMeshIntersection(rayOriginVecWord, F5_PTR(void, rayDirLocalVecWord), moveDistFloat, radiusFloat, pOutHitDistFloat, tri, F5_PTR(void, pOutHitNormVecWord));
            if (hit != 0) {
                moveDistFloat = *pOutHitDistFloat;
                ret = hit;
                accepted_tri_meta_w = (accepted_tri_meta_w | ((i << 0xA) & 0x3C00)) | ((i << 0x18) & 0xF0000000);
            }
        }
    }

    return ret & 0xFF;
}
/* --- member 11: sithIntersect_GetProjectionAxes --- */


void sithIntersect_GetProjectionAxes(f32 *pNormal, s32 *pAxis1, s32 *pAxis2) {
    f32 x, y, z;
    s32 idx;

    x = pNormal[0];
    if (x < 0.0f) {
        x = -x;
    }
    y = pNormal[1];
    if (y < 0.0f) {
        y = -y;
    }
    z = pNormal[2];
    if (z < 0.0f) {
        z = -z;
    }
    if (y < x) {
        idx = 2;
        if (z < x) {
            idx = 0;
        }
    } else {
        idx = 2;
        if (z < y) {
            idx = 1;
        }
    }
    if (pNormal[idx] > 0.0f) {
        *pAxis1 = sith_intersect_projection_axes_table[idx][0];
        *pAxis2 = sith_intersect_projection_axes_table[idx][1];
    } else {
        *pAxis1 = sith_intersect_projection_axes_table[idx][1];
        *pAxis2 = sith_intersect_projection_axes_table[idx][0];
    }
}

/* --- member 12: sithIntersect_CheckFaceVerticesIntersection --- */


s32 sithIntersect_CheckFaceVerticesIntersection(s32 pStartPos, f32 radiusFloat, s32 packedFaceHitArgsWord) {
    s32 hitMaskWord;

    if (sithIntersect_CheckFaceVertices2D(F5_PTR(void, pStartPos), radiusFloat, &hitMaskWord) != 0) {
        return 4;
    }
    if (radiusFloat == 0.0f) {
        return 0;
    }
    return sithIntersect_CheckSphereFaceHitVerticesIntersection(F5_PTR(void, pStartPos), radiusFloat, hitMaskWord, F5_PTR(void, packedFaceHitArgsWord));
}
