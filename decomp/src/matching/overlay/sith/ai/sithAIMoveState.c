/* MATCHING TIER-1 GROUP TU (3 fns): sithAIMove_AISetMoveTargetPos2 + sithAIMove_AIGetMoveState + sithAIMove_CheckMoveAlign
   union 0x410390ec..0x41039250 (356 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_ai_types.h"

/* --- member 0 (head): sithAIMove_AISetMoveTargetPos2 --- */

extern s32 sithAIMove_AISetMovePos(SithAIControlBlock *, void *, f32);
static __inline__ u8 sithAIMove_set_move_pos_flag(SithAIControlBlock *entity, void *pos, f32 rad) {
    if (sithAIMove_AISetMovePos(entity, pos, rad) != 0) {
        entity->submodeU.submode |= 1;
        return 1;
    }
    return 0;
}
s32 sithAIMove_AISetMoveTargetPos2(SithAIControlBlock *entity, void *pos) {
    f32 uninit_rad;
    if (entity != NULL) {
        u32 fl = entity->submodeU.submode;
        if (fl & 1) {
            return 0;
        }
        if (fl & 2) {
            return 0;
        }
        entity->submodeU.submode = fl & ~1U;
        entity->savedMovePos.x = entity->movePos.x;
        entity->savedMovePos.y = entity->movePos.y;
        entity->savedMovePos.z = entity->movePos.z;
        if (sithAIMove_set_move_pos_flag(entity, pos, uninit_rad)) {
            entity->submodeU.submode |= 2;
            return 1;
        }
    }
    return 0;
}

/* --- member 1: sithAIMove_AIGetMoveState --- */


s32 sithAIMove_AIGetMoveState(SithAIControlBlock *aiControlBlockPtr) {
    switch (F5_PTR(SithThing, aiControlBlockPtr->pOwner)->moveStatusU.moveStatus) {
        case SITHPLAYERMOVE_ROLLING_LEFT:
        case SITHPLAYERMOVE_ROLLING_RIGHT:
        case SITHPLAYERMOVE_STRAFING_LEFT:
        case SITHPLAYERMOVE_STRAFING_RIGHT:
        case SITHPLAYERMOVE_SLIDEDOWNFORWARD:
        case SITHPLAYERMOVE_STAND_TO_CRAWL:
        case SITHPLAYERMOVE_CRAWL_TO_STAND:
        case SITHPLAYERMOVE_WALK2STAND:
        case SITHPLAYERMOVE_STAND2WALK:
        case SITHPLAYERMOVE_RUN2STAND:
        case SITHPLAYERMOVE_STAND2RUN:
        case SITHPLAYERMOVE_WALK2RUN:
        case SITHPLAYERMOVE_RUN2WALK:
        case SITHPLAYERMOVE_SLIDEDOWNBACK:
        case SITHPLAYERMOVE_KNOCKEDOUT:
        case SITHPLAYERMOVE_RUNOVER:
            return 1;
        case SITHPLAYERMOVE_MOUNTING_WALL:
        case SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES:
        case SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES:
        case SITHPLAYERMOVE_TURNING_180_DEGREES:
            return 2;
        default:
            return 0;
    }
}

/* --- member 2: sithAIMove_CheckMoveAlign --- */


void sithAIMove_CheckMoveAlign(SithAIControlBlock *aiControlPtrWord) {
    SithVec3Padded ownerLookVec;
    u32 flags = aiControlPtrWord->submodeU.submode;
    if (flags & 0x80) {
        SithThing *s = F5_PTR(SithThing, aiControlPtrWord->pOwner);
        ownerLookVec.x = s->orient.rvec.y;
        ownerLookVec.y = s->orient.lvec.y;
        ownerLookVec.z = s->orient.uvec.y;
        if ((aiControlPtrWord->goalLVec.x * ownerLookVec.x + aiControlPtrWord->goalLVec.y * ownerLookVec.y + aiControlPtrWord->goalLVec.z * ownerLookVec.z) >= 0.0f) {
            aiControlPtrWord->submodeU.submode = flags & ~0x10;
        }
    } else {
        aiControlPtrWord->submodeU.submode = flags & ~0x10;
    }
}
