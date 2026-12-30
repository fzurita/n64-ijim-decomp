/* MATCHING TIER-1 GROUP TU (19 fns): sithAIUtil_AIResetWaypoints + sithAIUtil_AIConnectWpnts + sithAIUtil_SelectWpntLink + sithAIUtil_AIAdvanceToNextWpnt + sithAIUtil_CheckWpntMoveAlign + sithAIUtil_AIFindNearestWpnt + sithAIUtil_RankWpntsFromPlayer + sithAIUtil_RankWpntsFromThing + sithAIUtil_AISetWpnt + sithAIUtil_AIGetWpntThing + sithAIUtil_AISetWpntRank + sithAIUtil_AIMoveToNextWpnt + sithAIUtil_AITraverseWpnts + sithAIUtil_CreateAIWaypoint + sithAIUtil_ClearAIWaypoint + sithAIUtil_AISetWpntFlags + sithAIUtil_AIClearWpntFlags + sithAIUtil_AISetActiveWpntLayer + sithAIUtil_GetAIWaypointNum
   union 0x4103e960..0x410402c4 (6500 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_ai_types.h"
#include "sith_types.h"

/* --- member 0 (head): sithAIUtil_AIResetWaypoints --- */


extern SithAiWpNode ai_waypoint_node_table_60[60];
extern SithWpTurnCacheEntry sithAIUtil_aWpntOwners[10];
extern u32 sithAIUtil_activeWpntLayer;

extern f32 vec3_normalize();
extern s32 rand_next(void);
extern void sithAIUtil_RankWpntsFromPlayer();
extern void sithAIUtil_RankWpntsFromThing();
extern f32 sithAIUtil_fleeDotMin;
extern f32 sithAIUtil_fleeDotMax;
extern f32 g_sithAIUtil_fleeMinPlayerDist;
extern f32 g_sithAIUtil_fleeMaxPlayerDist;
extern SithAiScalePackedFlags g_sithAIUtil_wpntEntryFlags[];
extern SithAiWpBestScoreRec sith_lo_rec12_table[];
extern s32 sithAIUtil_GetAIWaypointNum();
extern u32 sithCog_ThingSendMessageEx();
extern s32 sithAIMove_AISetMovePos(void *, void *, f32);
extern void sithAIMove_AISetLookPosEyeLevel();
extern void sithAIUtil_CheckWpntMoveAlign();
extern void sithAIUtil_AIClearMode();
extern F5Vec3f def_plane_org_x;
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;
extern s32 sithAIUtil_CheckPathToPoint(void *arg0, void *arg1, f32 arg2, void *arg3, void *arg4, s32 arg5, s32 arg6);
extern void *heap_alloc(s32, s32);
extern void mem_zero_dcache(void *, s32);
extern void sithAIUtil_AITraverseWpnts(void *pLocal, u32 wpntIdx, f32 moveSpeed, f32 degTurn, u32 mode);
extern void sithAIMove_AIStop(void *);
extern s32 sithAIUtil_CreateAIWaypoint(F5_PTR_CELL(void) *thingPtrSlotArg, f32 turnAngleDeg);
extern float g_sithAIUtil_wpntEntryPos;
extern f32 __cosf(f32);

void sithAIUtil_AIResetWaypoints(void) {
    s32 i;
    for (i = 0; i < 60; i++) {
        ai_waypoint_node_table_60[i].active = 0;
        ai_waypoint_node_table_60[i].flags = 0x1000;
        ai_waypoint_node_table_60[i].count = 0;
        ai_waypoint_node_table_60[i].rank = 0;
    }
    for (i = 0; i < 10; i++) {
        sithAIUtil_aWpntOwners[i].a = -1;
        sithAIUtil_aWpntOwners[i].b = 0;
        sithAIUtil_aWpntOwners[i].c = 0;
    }
    sithAIUtil_activeWpntLayer = 0x1000;
}
/* --- member 1: sithAIUtil_AIConnectWpnts --- */
void sithAIUtil_AIConnectWpnts(s32 wpntIdx1Value, s32 wpntIdx2Value, u8 connectWpnt1To2Flag) {
    u8 *base = (u8 *)ai_waypoint_node_table_60;
    s32 off0;
    s32 off1;
    s8 cnt;
    u8 *p0;
    u8 *p1;
    off0 = wpntIdx1Value * 0x24;
    p0 = base + off0;
    cnt = (((SithWpNode *)p0)->flags_s8);
    if (cnt < 8) {
        *(s8 *)(base + (cnt + off0)) = wpntIdx2Value;
        (((SithWpNode *)p0)->flags_s8) += 1;
    }
    if (connectWpnt1To2Flag) {
        off1 = wpntIdx2Value * 0x24;
        p1 = base + off1;
        cnt = (((SithWpNode *)p1)->flags_s8);
        *(s8 *)(base + (cnt + off1)) = wpntIdx1Value;
        (((SithWpNode *)p1)->flags_s8) += 1;
    }
}
/* --- member 2: sithAIUtil_SelectWpntLink --- */


s32 sithAIUtil_SelectWpntLink(SithAIControlBlock *pActor, u32 neighborCountLimit, u8 *pNeighborIdxArr, u32 startIdxWord, s32 waypointRecIdx)
{
  SithVec3Padded toWaypointVec;
  SithVec3Padded toNeighborVec;
  u32 neighborIdxCursor;
  SithAiWpBestScoreRec *pWaypointRec;
  u8 idx;
  f32 dot;
  if (pActor->modeU.mode & SITHAI_MODE_HUNTING)
  {
    sithAIUtil_RankWpntsFromPlayer();
  }
  else
    if (pActor->modeU.mode & SITHAI_MODE_FLEEING)
  {
    if (pActor->modeU.mode & SITHAI_MODE_FLEEINGTOWAYPOINT)
    {
      sithAIUtil_RankWpntsFromThing(F5_PTR(SithThing, pActor->pFleeFromThing));
    }
    else
    {
      sithAIUtil_RankWpntsFromPlayer();
    }
  }
  idx = pNeighborIdxArr[startIdxWord];
  neighborIdxCursor = startIdxWord + 1;
  if (neighborIdxCursor < neighborCountLimit)
  {
    pWaypointRec = &sith_lo_rec12_table[waypointRecIdx];
    do
    {
      u8 idx2 = pNeighborIdxArr[neighborIdxCursor];
      u32 flags = g_sithAIUtil_wpntEntryFlags[idx2].scale_flags_view.w;
      if ((!(flags & 0x100)) && (flags & sithAIUtil_activeWpntLayer))
      {
        s32 flags2 = g_sithAIUtil_wpntEntryFlags[idx].scale_flags_view.b.b3;
        s32 flags3 = flags & 0xFF;
        if (pActor->modeU.mode & SITHAI_MODE_FLEEING)
        {
          SithThing *thing = F5_PTR(SithThing, pActor->pFleeFromThing);
          if (thing != 0)
          {
            if (!(pActor->modeU.mode & SITHAI_MODE_FLEEINGTOWAYPOINT))
            {
              f32 t;
              f32 dist;
              s32 diff;
              if (ai_waypoint_node_table_60[idx].rank == 0xFF)
              {
                flags2 -= 0xE;
              }
              else
                if (ai_waypoint_node_table_60[idx2].rank == 0xFF)
              {
                flags3 -= 0xE;
              }
              toNeighborVec.x = thing->pos.x - F5_PTR(SithThing, pActor->pOwner)->pos.x;
              toNeighborVec.y = thing->pos.y - F5_PTR(SithThing, pActor->pOwner)->pos.y;
              toNeighborVec.z = thing->pos.z - F5_PTR(SithThing, pActor->pOwner)->pos.z;
              {
                f32 norm = vec3_normalize(&toNeighborVec);
                f32 sc = (sithAIUtil_fleeDotMax - sithAIUtil_fleeDotMin) / (g_sithAIUtil_fleeMaxPlayerDist - g_sithAIUtil_fleeMinPlayerDist);
                t = sithAIUtil_fleeDotMin + ((norm - g_sithAIUtil_fleeMinPlayerDist) * sc);
              }
              if (t < sithAIUtil_fleeDotMin)
              {
                dist = sithAIUtil_fleeDotMin;
              }
              else
                if (sithAIUtil_fleeDotMax < t)
              {
                dist = sithAIUtil_fleeDotMax;
              }
              else
              {
                dist = t;
              }
              toWaypointVec.x = ai_waypoint_node_table_60[idx].pos[0] - F5_PTR(SithThing, pActor->pOwner)->pos.x;
              toWaypointVec.y = ai_waypoint_node_table_60[idx].pos[1] - F5_PTR(SithThing, pActor->pOwner)->pos.y;
              toWaypointVec.z = ai_waypoint_node_table_60[idx].pos[2] - F5_PTR(SithThing, pActor->pOwner)->pos.z;
              vec3_normalize(&toWaypointVec);
              dot = ((toNeighborVec.x * toWaypointVec.x) + (toNeighborVec.y * toWaypointVec.y)) + (toNeighborVec.z * toWaypointVec.z);
              if (dist < dot)
              {
                flags2 -= 0xA;
              }
              toWaypointVec.x = ai_waypoint_node_table_60[idx2].pos[0] - F5_PTR(SithThing, pActor->pOwner)->pos.x;
              toWaypointVec.y = ai_waypoint_node_table_60[idx2].pos[1] - F5_PTR(SithThing, pActor->pOwner)->pos.y;
              toWaypointVec.z = ai_waypoint_node_table_60[idx2].pos[2] - F5_PTR(SithThing, pActor->pOwner)->pos.z;
              vec3_normalize(&toWaypointVec);
              dot = ((toNeighborVec.x * toWaypointVec.x) + (toNeighborVec.y * toWaypointVec.y)) + (toNeighborVec.z * toWaypointVec.z);
              if (dist < dot)
              {
                flags3 -= 0xA;
              }
              diff = ai_waypoint_node_table_60[idx2].rank - ai_waypoint_node_table_60[idx].rank;
              if (diff < 0)
              {
                flags3 += (-diff) * 3;
              }
              else
                if (diff > 0)
              {
                flags2 += diff * 3;
              }
              if (waypointRecIdx != (-1))
              {
                u8 b = pWaypointRec->prevWpntIdx;
                if (b < 0x3C)
                {
                  flags3 -= idx2 == b;
                  flags2 -= idx == b;
                }
              }
              goto done_score;
            }
          }
          if (pActor->modeU.mode & SITHAI_MODE_FLEEING)
          {
            if (thing != 0)
            {
              if (pActor->modeU.mode & SITHAI_MODE_FLEEINGTOWAYPOINT)
              {
                flags2 = 0;
                flags3 = 0;
                if (waypointRecIdx != (-1))
                {
                  u8 b = pWaypointRec->prevWpntIdx;
                  if (b < 0x3C)
                  {
                    flags3 = (idx2 == b) ? (-6) : (0);
                    flags2 = (idx == b) ? (-6) : (0);
                  }
                }
                if (((u32) ai_waypoint_node_table_60[idx2].rank) > ((u32) ai_waypoint_node_table_60[idx].rank))
                {
                  flags3 += 7;
                }
                else
                  if (((u32) ai_waypoint_node_table_60[idx2].rank) < ((u32) ai_waypoint_node_table_60[idx].rank))
                {
                  flags2 += 7;
                }
                goto done_score;
              }
            }
          }
        }
        if ((pActor->modeU.mode & SITHAI_MODE_HUNTING) && (F5_PTR(void, pActor->pTargetThing) != 0))
        {
          flags2 = 0;
          flags3 = 0;
          if (waypointRecIdx != (-1))
          {
            u8 b = pWaypointRec->prevWpntIdx;
            if (b < 0x3C)
            {
              flags3 = (idx2 == b) ? (-6) : (0);
              flags2 = (idx == b) ? (-6) : (0);
            }
          }
          if (((u32) ai_waypoint_node_table_60[idx2].rank) > ((u32) ai_waypoint_node_table_60[idx].rank))
          {
            flags3 += 7;
          }
          else
            if (((u32) ai_waypoint_node_table_60[idx2].rank) < ((u32) ai_waypoint_node_table_60[idx].rank))
          {
            flags2 += 7;
          }
        }
        else
          if (pActor->modeU.mode & (SITHAI_MODE_ATTACKING | SITHAI_MODE_SEARCHING))
        {
          if (waypointRecIdx != (-1))
          {
            u8 b = pWaypointRec->prevWpntIdx;
            if (b < 0x3C)
            {
              if (idx2 == b)
              {
                flags3 -= 6;
              }
              if (idx == b)
              {
                flags2 -= 6;
              }
            }
          }
          if (flags3 < flags2)
          {
            if ((((f32) rand_next()) * 0.00003051f) > ((((f32) flags2) + 0.5f) - (((f32) flags3) * 0.1f)))
            {
              flags2 = -flags2;
            }
          }
        }
        done_score:
        if ((flags2 < flags3) || ((flags3 == flags2) && ((((f32) rand_next()) * 0.00003051f) > 0.5f)))
        {
          idx = idx2;
        }

      }
      neighborIdxCursor++;
    }
    while (neighborIdxCursor < neighborCountLimit);
  }
  return idx;
}
/* --- member 3: sithAIUtil_AIAdvanceToNextWpnt --- */


s32 sithAIUtil_AIAdvanceToNextWpnt(SithAIControlBlock *pLocalAiBlock, u8 notifyFlagByte) {
    s32 idx;
    s32 wpntIdx;
    s32 i;
    s32 found;
    s32 res;
    u8 *aLinks;

    idx = sithAIUtil_GetAIWaypointNum(pLocalAiBlock);
    if (idx != -1) {
        wpntIdx = (sithAIUtil_aWpntOwners[idx].b >> 8) & 0xFF;
        sithCog_ThingSendMessageEx(((s32)pLocalAiBlock->pOwner), 0, SITHCOG_MSG_UPDATEWPNTS, 0, 0, 0, 0);
        if (wpntIdx < 0x3C) {
            if (ai_waypoint_node_table_60[wpntIdx].count > 0) {
                aLinks = ai_waypoint_node_table_60[wpntIdx].neighbors;
                found = 0;
                for (i = 0; i < ai_waypoint_node_table_60[wpntIdx].count; i++) {
                    u32 flags;
                    res = aLinks[i];
                    flags = ((s32)ai_waypoint_node_table_60[res].flags);
                    if (flags & sithAIUtil_activeWpntLayer) {
                        if (!(flags & 0x100)) {
                            found = 1;
                            break;
                        }
                    }
                }
                if ((found != 0) && (((ai_waypoint_node_table_60[wpntIdx].count != 1) || (aLinks[0] != (sithAIUtil_aWpntOwners[idx].b & 0xFF))) || (pLocalAiBlock->submodeU.submode_s & (SITHAI_SUBMODE_CONTINUOUSWPNTMOTION | SITHAI_SUBMODE_SEMICONTINUOUSWPNTMOTION)))) {
                    f32 *pos;
                    res = sithAIUtil_SelectWpntLink(pLocalAiBlock, ai_waypoint_node_table_60[wpntIdx].count, aLinks, i, idx);
                    pos = ai_waypoint_node_table_60[res].pos;
                    if (sithAIMove_AISetMovePos(pLocalAiBlock, pos, pLocalAiBlock->moveSpeed) != 0) {
                        sithAIMove_AISetLookPosEyeLevel(pLocalAiBlock, pos);
                        sithAIUtil_CheckWpntMoveAlign(pLocalAiBlock);
                        sithAIUtil_aWpntOwners[idx].b |= 0xFF;
                        if (wpntIdx != -1) {
                            sithAIUtil_aWpntOwners[idx].b = (sithAIUtil_aWpntOwners[idx].b & ~0xFF) | wpntIdx;
                        }
                        sithAIUtil_aWpntOwners[idx].b = (sithAIUtil_aWpntOwners[idx].b & 0xFFFF00FF) | (res << 8);
                        if (notifyFlagByte != 0) {
                            sithCog_ThingSendMessageEx(((s32)pLocalAiBlock->pOwner), 0, SITHCOG_MSG_ARRIVEDWPNT, wpntIdx, res, 0, 0);
                        }
                        return 1;
                    }
                }
            }
        }
        sithCog_ThingSendMessageEx(((s32)pLocalAiBlock->pOwner), 0, SITHCOG_MSG_ARRIVEDWPNT, wpntIdx, -1, 0, 0);
        sithCog_ThingSendMessageEx(((s32)pLocalAiBlock->pOwner), 0, SITHCOG_MSG_ARRIVED, 0, 0, 0, 0);
    }
    sithAIUtil_AIClearMode(pLocalAiBlock, 0x04000000);
    return 0;
}
/* --- member 4: sithAIUtil_CheckWpntMoveAlign --- */


void sithAIUtil_CheckWpntMoveAlign(void *pLocal)
{
  F5Vec3f uvec;
  
  F5Vec3f lvec;
  
  F5Vec3f dir;
  
  s32 wpntNumber = sithAIUtil_GetAIWaypointNum(pLocal);
  if (wpntNumber >= 0)
  {
    SithThing *obj = F5_PTR(SithThing, ((SithAIControlBlock *)pLocal)->pOwner);
    f32 goalLVec_x = ((SithAIControlBlock *)pLocal)->goalLVec.x;
    f32 goalLVec_dx = goalLVec_x - def_plane_org_x.x;
    f32 goalLVec_y = ((SithAIControlBlock *)pLocal)->goalLVec.y;
    f32 goalLVec_z = ((SithAIControlBlock *)pLocal)->goalLVec.z;
    f32 neg_plane_dist;
    f32 dot;
    uvec.x = obj->orient.rvec.z;
    uvec.y = obj->orient.lvec.z;
    uvec.z = obj->orient.uvec.z;
    neg_plane_dist = -(((uvec.x * goalLVec_dx) + (uvec.y * (goalLVec_y - def_plane_org_x.y))) + (uvec.z * (goalLVec_z - def_plane_org_x.z)));
    lvec.x = obj->orient.rvec.y;
    lvec.y = obj->orient.lvec.y;
    lvec.z = obj->orient.uvec.y;
    dir.x = goalLVec_x + (uvec.x * neg_plane_dist);
    dir.y = goalLVec_y + (uvec.y * neg_plane_dist);
    dir.z = goalLVec_z + (uvec.z * neg_plane_dist);
    vec3_normalize(&dir);
    if (((SithAIControlBlock *)pLocal)->modeU.mode_s & SITHAI_MODE_WALLCRAWLING)
    {
      dot = ((dir.x * lvec.x) + (dir.y * lvec.y)) + (dir.z * lvec.z);
    }
    else
    {
      dot = (dir.x * lvec.x) + (dir.y * lvec.y);
    }
    if ((sithAIUtil_aWpntOwners[wpntNumber].fview[0] <= dot) || (!(((SithAIControlBlock *)pLocal)->modeU.mode_s & SITHAI_MODE_TURNING)))
    {
      ((SithAIControlBlock *)pLocal)->submodeU.submode_s &= ~SITHAI_SUBMODE_WAIT_ALIGN;
    }
    else
    {
      SithThing *o = F5_PTR(SithThing, ((SithAIControlBlock *)pLocal)->pOwner);
      o->physVelX = (o->physVelY = (o->physVelZ = 0.0f));
    }
    return;
  }
  sithAIUtil_AIClearMode(pLocal, 0x04000000);
}

/* --- member 5: sithAIUtil_AIFindNearestWpnt --- */


s32 sithAIUtil_AIFindNearestWpnt(SithThing *pThing, s32 wpntSearchModeWord) {
    s32 best = 0;
    s32 found = 0;
    s32 arg1_b = wpntSearchModeWord & 0xFF;
    f32 radius;
    f32 radSq;
    s32 head;
    s32 i;
    s8 path[64];
    u8 buf60[64];
    s32 tmpVal;

    if (pThing != (F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))) {
        sithCog_ThingSendMessageEx((s32)pThing, 0, SITHCOG_MSG_UPDATEWPNTS, 0, 0, 0, 0);
    }

    radius = (f32)pThing->movesizeU.movesize * F5_INV_FX12_F + 0.03f;
    radSq = radius * radius;
    head = -1;

    for (i = 0; i < 60; i++) {
        f32 dx;
        f32 dy;
        f32 dz;
        f32 d2;
        s32 prev;
        s32 cur;

        if (ai_waypoint_node_table_60[i].flags & 0x100) {
            continue;
        }
        if (!(ai_waypoint_node_table_60[i].flags & sithAIUtil_activeWpntLayer)) {
            continue;
        }
        if (ai_waypoint_node_table_60[i].active == 0) {
            continue;
        }

        dx = pThing->pos.x - ai_waypoint_node_table_60[i].pos[0];
        dy = pThing->pos.y - ai_waypoint_node_table_60[i].pos[1];
        dz = pThing->pos.z - ai_waypoint_node_table_60[i].pos[2];
        d2 = dx * dx + dy * dy + dz * dz;
        if (d2 <= radSq) {
            return i;
        }

        found = 1;
        ai_waypoint_node_table_60[i].distSq = d2;

        prev = -1;
        cur = head;
        while (cur >= 0) {
            if (d2 < ai_waypoint_node_table_60[cur].distSq) {
                prev = ai_waypoint_node_table_60[cur].prev;
                ai_waypoint_node_table_60[cur].prev = i;
                break;
            }
            prev = cur;
            cur = ai_waypoint_node_table_60[cur].next;
        }
        ai_waypoint_node_table_60[i].prev = prev;
        ai_waypoint_node_table_60[i].next = cur;
        if (prev >= 0) {
            ai_waypoint_node_table_60[prev].next = i;
        } else {
            head = i;
        }
    }

    if (!found) {
        return -1;
    }

    if (arg1_b != 0) {
        found = 0;
        i = head;
        while (i != 0) {
            best = i;
            if (sithAIUtil_CheckPathToPoint(pThing, ai_waypoint_node_table_60[i].pos, (f32)pThing->movesizeU.movesize * F5_INV_FX12_F, &tmpVal, buf60, 1, 0) == 0) {
                found = 1;
                break;
            }
            i = ai_waypoint_node_table_60[i].next;
        }
        if (!found) {
            return -1;
        }
    } else {
        best = head;
    }

    if (pThing == (F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))) {
        return best;
    }

    {
        s32 pathLen = 1;
        s32 steps = 0;
        path[0] = best;
        i = ai_waypoint_node_table_60[best].next;
        while (i >= 0) {
            s32 j;
            for (j = 0; j < ai_waypoint_node_table_60[best].count; j++) {
                if (ai_waypoint_node_table_60[best].neighbors[j] == i) {
                    steps++;
                    if (sithAIUtil_CheckPathToPoint(pThing, ai_waypoint_node_table_60[i].pos, (f32)pThing->movesizeU.movesize * F5_INV_FX12_F, &tmpVal, buf60, 1, 0) == 0) {
                        path[pathLen] = i;
                        pathLen++;
                        break;
                    }
                }
            }
            if (steps == ai_waypoint_node_table_60[best].count) {
                break;
            }
            i = ai_waypoint_node_table_60[i].next;
        }
        return sithAIUtil_SelectWpntLink(F5_PTR(void, pThing->pAIControl), pathLen, path, 0, -1);
    }
}

/* --- member 6: sithAIUtil_RankWpntsFromPlayer --- */


void sithAIUtil_RankWpntsFromPlayer(void)
{
  u32 i;
  s32 stack[64];
  s32 start;
  s32 sp_idx;
  s32 cur;
  s32 next_val;
  u8 nb;
  u32 flags;
  if (!((F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing))->flags2U.flags2 & SITH_AF_INVISIBLE))
  {
    for (i = 0; i < 60; i++)
    {
      ai_waypoint_node_table_60[i].rank = 0;
    }

    start = sithAIUtil_AIFindNearestWpnt(F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing), 0);
    if (start != (-1))
    {
      next_val = 255;
      sp_idx = 0;
      stack[0] = start;
      ai_waypoint_node_table_60[start].rank = next_val;
      do
      {
        cur = stack[sp_idx--];
        next_val = ai_waypoint_node_table_60[cur].rank - 1;
        for (i = 0; i < ((u32) ai_waypoint_node_table_60[cur].count); i++)
        {
          nb = ai_waypoint_node_table_60[cur].neighbors[i];
          flags = ai_waypoint_node_table_60[nb].flags;
          if (((!(flags & 0x100)) && (flags & sithAIUtil_activeWpntLayer)) && (((u32) ai_waypoint_node_table_60[nb].rank) < ((u32) next_val)))
          {
            ai_waypoint_node_table_60[nb].rank = next_val;
            if (ai_waypoint_node_table_60[nb].count >= 2)
            {
              stack[++sp_idx] = nb;
            }
          }
        }

      }
      while (sp_idx >= 0);
    }
  }
}
/* --- member 7: sithAIUtil_RankWpntsFromThing --- */


void sithAIUtil_RankWpntsFromThing(SithThing *pThing)
{
  u32 stack[64];
  u32 wpntNum;
  u32 found;
  u32 start;
  s32 sp_idx;
  u32 cur;
  u32 next_val;
  u8 nb;
  u32 flags;
  found = 0;
  for (wpntNum = 0; wpntNum < 60; wpntNum++)
  {
    ai_waypoint_node_table_60[wpntNum].rank = 0;
  }

  start = 0;
  wpntNum = 0;
  do
  {
    if (((pThing->pos.x == ai_waypoint_node_table_60[wpntNum].pos[0]) && (pThing->pos.y == ai_waypoint_node_table_60[wpntNum].pos[1])) && (pThing->pos.z == ai_waypoint_node_table_60[wpntNum].pos[2]))
    {
      found = 1;
      start = wpntNum;
      break;
    }
    wpntNum++;
  }
  while (wpntNum < 60);
  if (found != 0)
  {
    next_val = 0xFF;
    sp_idx = 0;
    stack[0] = start;
    ai_waypoint_node_table_60[start].rank = next_val;
    do
    {
      cur = stack[sp_idx];
      sp_idx--;
      next_val = ai_waypoint_node_table_60[cur].rank - 1;
      for (wpntNum = 0; wpntNum < ((u32) ai_waypoint_node_table_60[cur].count); wpntNum++)
      {
        nb = ai_waypoint_node_table_60[cur].neighbors[wpntNum];
        flags = ai_waypoint_node_table_60[nb].flags;
        if (((!(flags & 0x100)) && (flags & sithAIUtil_activeWpntLayer)) && (((u32) ai_waypoint_node_table_60[nb].rank) < ((u32) next_val)))
        {
          ai_waypoint_node_table_60[nb].rank = next_val;
          if (ai_waypoint_node_table_60[nb].count >= 2)
          {
            sp_idx++;
            stack[sp_idx] = nb;
          }
        }
      }

    } while (sp_idx >= 0);

  }
}
/* --- member 8: sithAIUtil_AISetWpnt --- */

void sithAIUtil_AISetWpnt(SithThing *srcThing, s32 frameIdxWord) {
    SithAiWpNode *node = (SithAiWpNode *)((frameIdxWord * (s32)sizeof(SithAiWpNode)) + (u8 *)ai_waypoint_node_table_60);
    node->active = 1;
    node->count = 0;
    node->pos[0] = srcThing->pos.x;
    node->pos[1] = srcThing->pos.y;
    node->flags = 0x1000;
    node->pos[2] = srcThing->pos.z;
}

/* --- member 9: sithAIUtil_AIGetWpntThing --- */
void *sithAIUtil_AIGetWpntThing(SithAIControlBlock *aiCtrl, s32 wpntDataIndex) {
    SithThing *wpntThing;
    if (F5_PTR_LOAD(&aiCtrl->pWpntThing, SithThing) == NULL) {
        F5_PTR_STORE(&aiCtrl->pWpntThing, SithThing, heap_alloc(sizeof(SithThing), 0));
        mem_zero_dcache(F5_PTR_LOAD(&aiCtrl->pWpntThing, SithThing), sizeof(SithThing));
    }
    wpntThing = F5_PTR_LOAD(&aiCtrl->pWpntThing, SithThing);
    wpntThing->pos.x = ai_waypoint_node_table_60[wpntDataIndex].pos[0];
    wpntThing->pos.y = ai_waypoint_node_table_60[wpntDataIndex].pos[1];
    wpntThing->pos.z = ai_waypoint_node_table_60[wpntDataIndex].pos[2];
    return wpntThing;
}

/* --- member 10: sithAIUtil_AISetWpntRank --- */

void sithAIUtil_AISetWpntRank(s32 rec_idx, u32 byte_value) {
    if (byte_value > 0xff) {
        byte_value = 0xff;
    }
    ai_waypoint_node_table_60[rec_idx].flags = (ai_waypoint_node_table_60[rec_idx].flags & ~0xff) | byte_value;
}

/* --- member 11: sithAIUtil_AIMoveToNextWpnt --- */

s32 sithAIUtil_AIMoveToNextWpnt(SithAIControlBlock *ai, f32 moveSpeedFloat, f32 degTurnFloat, s32 traverseModeWord) {
    f32 curDegTurn = degTurnFloat;
    s32 nearestWpntIdx = sithAIUtil_AIFindNearestWpnt(F5_PTR(void, ai->pOwner), 1);
    if (nearestWpntIdx >= 0) {
        if (ai->submodeU.submode_s & SITHAI_SUBMODE_LOOK_AT_MOVEPOS) {
            curDegTurn = 180.0f;
        }
        sithAIUtil_AITraverseWpnts(ai, nearestWpntIdx, moveSpeedFloat, curDegTurn, traverseModeWord);
        return 1;
    }
    return 0;
}

/* --- member 12: sithAIUtil_AITraverseWpnts --- */


void sithAIUtil_AITraverseWpnts(void *pLocal, u32 wpntIdx, f32 moveSpeed, f32 degTurn, u32 mode)
{
  f32 effDegTurn;
  s32 ownerNum;
  void *pThingPos;
  effDegTurn = degTurn;
  if (wpntIdx < 0x3CU)
  {
    if (effDegTurn == 0.0f)
    {
      effDegTurn = F5_PTR(SithAIClass, ((SithAIControlBlock *)pLocal)->ai_class_or_instinct_recs_ptr)->degTurnAlign;
      if (effDegTurn == 0.0f)
      {
        effDegTurn = 45.0f;
      }
    }
    ownerNum = sithAIUtil_CreateAIWaypoint(pLocal, effDegTurn);
    if (ownerNum == (-1))
    {
      sithAIMove_AIStop(pLocal);
      return;
    }
    ((SithAIControlBlock *)pLocal)->modeU.mode_s |= SITHAI_MODE_TRAVERSEWPNTS;
    if (mode == 1)
    {
      ((SithAIControlBlock *)pLocal)->submodeU.submode_s |= SITHAI_SUBMODE_SEMICONTINUOUSWPNTMOTION;
    }
    else
      if (mode >= 2U)
    {
      ((SithAIControlBlock *)pLocal)->submodeU.submode_s |= SITHAI_SUBMODE_CONTINUOUSWPNTMOTION;
    }
    sithAIUtil_aWpntOwners[ownerNum].b = (sithAIUtil_aWpntOwners[ownerNum].b & 0xFFFF00FF) | (wpntIdx << 8);
    pThingPos = (f32 *) (((u8 *) (&g_sithAIUtil_wpntEntryPos)) + (wpntIdx * 0x24));
    if (sithAIMove_AISetMovePos(pLocal, pThingPos, moveSpeed) != 0)
    {
      sithAIMove_AISetLookPosEyeLevel(pLocal, pThingPos);
      sithAIUtil_CheckWpntMoveAlign(pLocal);
      return;
    }
    ((SithAIControlBlock *)pLocal)->moveSpeed = moveSpeed;
    sithAIUtil_AIAdvanceToNextWpnt(pLocal, 0);
  }
}
/* --- member 13: sithAIUtil_CreateAIWaypoint --- */


s32 sithAIUtil_CreateAIWaypoint(F5_PTR_CELL(void) *thingPtrSlotArg, f32 turnAngleDeg) {
    s32 cachedWaypointKey;
    s32 ownerNum;
    s32 wpntNum;

    wpntNum = -1;
    ownerNum = 0;
    do {
        cachedWaypointKey = sithAIUtil_aWpntOwners[ownerNum].a;
        if (cachedWaypointKey == -1 && wpntNum == -1) {
            wpntNum = ownerNum;
        }
        if (cachedWaypointKey == ((SithThing *)*thingPtrSlotArg)->idx) {
            wpntNum = ownerNum;
            break;
        }
        ownerNum++;
    } while (ownerNum < 10);
    if (wpntNum >= 0) {
        f32 val;
        if (turnAngleDeg < 5.0f) {
            val = 5.0f;
        } else if (turnAngleDeg > 180.0f) {
            val = 180.0f;
        } else {
            val = turnAngleDeg;
        }
        sithAIUtil_aWpntOwners[wpntNum].fview[0] = __cosf(val * F5_DEG2RAD_F);
        sithAIUtil_aWpntOwners[wpntNum].a = ((SithThing *)*thingPtrSlotArg)->idx;
    }
    return wpntNum;
}

/* --- member 14: sithAIUtil_ClearAIWaypoint --- */

void sithAIUtil_ClearAIWaypoint(void *ai) {
    s32 idx;
    idx = sithAIUtil_GetAIWaypointNum(ai);
    if (idx >= 0) {
        sithAIUtil_aWpntOwners[idx].a = -1;
        sithAIUtil_aWpntOwners[idx].b = 0;
        sithAIUtil_aWpntOwners[idx].c = 0;
    }
}

/* --- member 15: sithAIUtil_AISetWpntFlags --- */

void sithAIUtil_AISetWpntFlags(u32 wpntFrameIndex, u32 flagMaskBits) {
    if (wpntFrameIndex < 0x3C) {
        if (flagMaskBits >= 0x100) {
            if (flagMaskBits >= 0xFFFFFF01) {
                flagMaskBits = -0x100;
            }
        } else {
            flagMaskBits = 0x100;
        }
        ai_waypoint_node_table_60[wpntFrameIndex].flags |= flagMaskBits;
    }
}

/* --- member 16: sithAIUtil_AIClearWpntFlags --- */

void sithAIUtil_AIClearWpntFlags(u32 wpntFrameIndex, u32 flagMaskBits) {
    if (wpntFrameIndex < 0x3C) {
        if (flagMaskBits >= 0x100) {
            if (flagMaskBits >= 0xFFFFFF01) {
                flagMaskBits = -0x100;
            }
        } else {
            flagMaskBits = 0x100;
        }
        ai_waypoint_node_table_60[wpntFrameIndex].flags &= ~flagMaskBits;
    }
}

/* --- member 17: sithAIUtil_AISetActiveWpntLayer --- */

void sithAIUtil_AISetActiveWpntLayer(u32 flags)

{
  if ((flags & 0x3f000) != 0) {
    sithAIUtil_activeWpntLayer = flags;
  }
  return;
}

/* --- member 18: sithAIUtil_GetAIWaypointNum --- */


s32 sithAIUtil_GetAIWaypointNum(F5_PTR_CELL(SithThing) *ppWaypointObj) {
    s32 i;
    for (i = 0; i < 0xA; i++) {
        if (sithAIUtil_aWpntOwners[i].a == (F5_PTR_LOAD(ppWaypointObj, SithThing))->idx) {
            break;
        }
    }
    if (i < 0xA) {
        return i;
    }
    return -1;
}