/* sith_ai_types.h - canonical N64-calibrated Sith AI/Animate/Cog/Collision/Intersect/Camera/PathMove local view types.
 * Extracted from matched overlay functions in [0x4102b000,0x41054000) (c_matches.json store md5 at lane noted in manifest);
 * layouts are verbatim matched-corpus layouts. Pad/unk field names are retained ONLY where the matched
 * functions access no named field in that byte range; they name no invented semantics. Types that already
 * exist in sith_types.h are reused there and not redefined here. */
#ifndef IJIM_SITH_AI_TYPES_H
#define IJIM_SITH_AI_TYPES_H

#include "sith_types.h"
#include "f5_ovl_types.h"

typedef struct sSithAiInstinctRule SithAiInstinctRule;
typedef struct sSithAiInstinctRuleTable SithAiInstinctRuleTable;
typedef struct sSithAiModelSubEntry SithAiModelSubEntry;
typedef struct sSithAiModelHeader SithAiModelHeader;
typedef struct sSithAiParticleModelHead SithAiParticleModelHead;
typedef struct sSithKeyRecord SithKeyRecord;
typedef struct sSithMtx4f SithMtx4f;
typedef struct sSithAiInstinctTimerArg SithAiInstinctTimerArg;
typedef struct sSithAiDangerAlertFlags SithAiDangerAlertFlags;
typedef struct sSithAiFollowThing SithAiFollowThing;
typedef struct sSithAiTargetPosArg SithAiTargetPosArg;
typedef struct sSithAiTransformPad SithAiTransformPad;
typedef struct sSithJointEntry SithJointEntry;
typedef struct sSithAiVelVectorState SithAiVelVectorState;
typedef struct sSithAiMoveAnimSlot SithAiMoveAnimSlot;
typedef struct sSithAiMoveAnimHolder SithAiMoveAnimHolder;
typedef struct sSithAiWpTriRef SithAiWpTriRef;
typedef struct sSithAiIntPairPad SithAiIntPairPad;
typedef struct sSithAiVecPairPad SithAiVecPairPad;
typedef struct sSithAiScalePackedFlags SithAiScalePackedFlags;
typedef struct sSithAiWpBestScoreRec SithAiWpBestScoreRec;
typedef struct sSithAiWpNode SithAiWpNode;
typedef struct sSithActorCountdownSub SithActorCountdownSub;
typedef struct sSithAiPlayerCtrlActor SithAiPlayerCtrlActor;
typedef struct sSithCogWpTriIndices SithCogWpTriIndices;
typedef struct sSithCogWpEdgePair SithCogWpEdgePair;
typedef struct sSithCogStateFlags SithCogStateFlags;
typedef sSithCogTargetView SithCogTargetView;
typedef struct sSithCogMessageTarget SithCogMessageTarget;
typedef struct sSithLinkRec SithLinkRec;
typedef struct sSithTileEntry SithTileEntry;
typedef struct sSithTileObj SithTileObj;
typedef union sSithCollVecPadUnion SithCollVecPadUnion;
typedef struct sSithCollEntry SithCollEntry;
typedef struct sSithLatchSlot SithLatchSlot;
typedef struct sSithCollSectorBucket SithCollSectorBucket;
typedef struct sSithCollDistBoundRec SithCollDistBoundRec;
typedef struct sSithCollWpBlockPad SithCollWpBlockPad;
typedef struct sSithCollNodeMtxView SithCollNodeMtxView;
typedef struct sSithS8Vec3 SithS8Vec3;
typedef struct sSithIntersectCountArg SithIntersectCountArg;
typedef struct sSithTriVert SithTriVert;
typedef struct sSithTriEntry SithTriEntry;
typedef struct sSithCollMeshHdr SithCollMeshHdr;
typedef struct sSithPathMatPad SithPathMatPad;


typedef ParticleSlot sSithAiParticleModelHead;


struct sSithKeyRecord {
s32 transmitting_range_s32;
    u32 thing; /* HANDLE of void* unk4 */
    rdVector3 transmitting_range_rd_vector3;
    u32 event_type;
    f32 levelAtTransmittingPos;
};


struct sSithMtx4f {
f32 m[16];
};


struct sSithAiInstinctTimerArg {
    u32 flags_u32;
    u32 nextUpdateTimeMsec;
    f32 lastAlertTime;
};

struct sSithAiDangerAlertFlags {
    u32 flags_u32;
    u32 msecNextUpdate;
};

/* Kept for GCC 2.95.1 alias-class match in sithAIInstinct_BasicFallow (plain
 * movesize/flags2/flags_s32 fields prevent union-alias reload after pState stores). */
struct sSithAiFollowThing {
    s32 flags_s32;
    u8 mode_code_u8;
    u8 pad_0[0x1F];
    s32 to_pos_s32;
    u8 pad_1[0x48];
    f32 path_pos_vec_x;
    f32 path_pos_vec_y;
    f32 path_pos_vec_z;
    u8 pad_2[0x38];
    u16 movesize;
    u8 pad_3[0x4E];
    s32 flags2;
    u8 pad_4[0x69];
    s8 aim_distance_s8;
    u8 pad_5[0x12];
    union {
        s32 i;
        u8 b[4];
    } phys_flags;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
};

struct sSithAiTargetPosArg {
u32 pOwner; /* HANDLE of SithAiTargetPosView* f0 */
};


struct sSithAiTransformPad {
u8 pad0[0x24];
    f32 tx;
    f32 ty;
    f32 tz;
    u8 pad30[0x10];
};

struct sSithJointEntry {
    f32 pitch;
    f32 yaw;
    f32 roll;
};

struct sSithAiVelVectorState {
u32 flags_u32;
    rdVector3 flags_rd_vector3;
};


struct sSithAiMoveAnimSlot {
u8 pad0[3];
  s8 anim_type;
  s16 anim_slot;
};


struct sSithAiMoveAnimHolder {
    u32 sith_thing_ptr; /* HANDLE of SithThing* f0 */
};

struct sSithAiWpTriRef {
    u32 flags;
    u16 v0;
};

struct sSithAiIntPairPad {
s32 v[2];
    u8 pad08[0x38];
};

struct sSithAiVecPairPad {
rdVector3 v[2];
    u8 pad18[0x28];
};




struct sSithAiScalePackedFlags {
union 
  {
    u32 w;
    struct 
    {
#ifdef PC_PORT
      /* Big-endian N64 orders bytes b0..b3 MSB-to-LSB within the u32; little-endian x86-64 reverses them. */
      u8 b3;
      u8 b2;
      u8 b1;
      u8 b0;
#else
      u8 b0;
      u8 b1;
      u8 b2;
      u8 b3;
#endif
    } b;
  } scale_flags_view;
  s32 bfsScore;
  f32 x;
  f32 y;
  f32 z;
  u8 pad14[0x10];
};

struct sSithAiWpBestScoreRec {
#ifdef PC_PORT
  /* Big-endian N64 overlays this struct on sithAIUtil_aWpntOwners[].b (u32),
   * so the low byte (prevWpntIdx) lives at +3 on N64 and at +0 on little-endian PC. */
  u8 prevWpntIdx;
  u8 pad1[3];
#else
  u8 pad0[3];
  u8 prevWpntIdx;
#endif
  u8 pad4[8];
};


struct sSithAiWpNode {
u8 neighbors[8];
    u32 flags;
    s32 rank;
    f32 pos[3];
    s8 count;
    u8 active;
    s8 prev;
    s8 next;
    f32 distSq;
};



struct sSithActorCountdownSub {
    u8 pad0[0xB];
    u8 countdown;
};

struct sSithAiPlayerCtrlActor {
u8 pad0[0x4];
    u8 state4;
    u8 state5;
    u8 controlType;
    u8 type7;
    u8 pad8[0x1C];
    u32 pInSector; /* HANDLE of u32* flags24 */
    u8 pad28[0x18];
    SithMtx34 mat40;
    rdVector3 pos70;
    u8 pad7C[0x38];
    u16 range_limit_u16;
    u8 padB6[0x6];
    u16 attachFlags;
    u8 padBE[0x62];
    rdVector3 sp_x;
    rdVector3 util_4_rd_vector3;
    u8 pad138[0x4C];
    union {
        s32 i;
        f32 f;
    } focus_flags_view;
    rdVector3 velocity;
};


struct sSithCogWpTriIndices {
u16 link_idx;
    u16 mask;
    u16 packedCogLink;
};

struct sSithCogWpEdgePair {
    u16 source_id_word;
    u16 linkOffset;
};

struct sSithCogStateFlags {
u8 flags_u8;
    u8 extraFlags;
};


struct sSithCogMessageTarget {
u8 flags_u8;
    u8 pad1[0x4];
    u8 status;
    union {
        u32 u;
        u32 p; /* HANDLE of void* p */
    } target_ptr_view;
    s32 target_sig;
    u8 pad10[0x10];
    u32 pulse_interval;
    u32 p_cog;
    u32 msecTimerTimeout;
};


struct sSithLinkRec {
    u16 id;
    u16 mask;
    u8 cog_idx;
    u8 link_id;
};

struct sSithTileEntry {
u16 id;
  u16 pad2;
};

struct sSithTileObj {
u8 pad0[6];
  u8 count;
  SithTileEntry entries[1];
};

union sSithCollVecPadUnion {
    rdVector3 v;
    u8 pad[0x40];
};

struct sSithCollEntry {
    u32 fn; /* fnptr: s32 (*)(SithThing *, SithThing *, SithCollSlot *, s32) */
    s32 pSearchFunc;
    u8 swap;
};

struct sSithLatchSlot {
    SithCollSlot items[0x20];
};

struct sSithCollSectorBucket {
    u32 items[24];
};

struct sSithCollDistBoundRec {
    u32 flags;
    f32 velX;
    f32 velY;
    f32 velZ;
};

struct sSithCollWpBlockPad {
    u8 pad0[0x40];
};

typedef SithMtx34 sSithCollNodeMtxView;


struct sSithS8Vec3 {
s8 x;
  s8 y;
  s8 z;
};


struct sSithIntersectCountArg {
u8 pad0[2];
  u16 tri_count_packed;
  u8 pad4[4];
  u16 idx_u16;
};


struct sSithTriVert {
s16 c[3];
};


struct sSithTriEntry {
u8 pad0[8];
    u16 id_u16;
    u8 padA[0xC];
};

struct sSithCollMeshHdr {
u16 flags;
    u8 pad[0x20];
    SithTriEntry tris[1];
};


struct sSithPathMatPad {
    u8 pad00[0x24];
    rdVector3 pos;
    u8 pad30[0x10];
};


typedef struct sSithCameraCtrlStackFrame SithCameraCtrlStackFrame;
struct sSithCameraCtrlStackFrame {
        SithVec3Padded newPYR;
        SithVec3Padded newPos;
        SithVec3Padded prevOrientPos;
        SithMtx34 focusOrient;
        u8 pad_108[0x10];
        SithVec3Padded prevLookPos;
        SithVec3Padded followPYR;
        SithVec3Padded probeOrigin;
        SithVec3Padded focusTargetPos;
        SithVec3Padded followAnchorPos;
        SithVec3Padded lookTargetPos;
        SithVec3Padded scratchDirVec;
        SithVec3Padded rotMtx;
        SithVec3Padded camForwardVec;
        SithVec3Padded lockDirVec;
        SithMtx34 followShakeMtx;
        u8 pad_3c8[0x10];
        SithMtx34 extShakeMtx;
        u8 pad_408[0x10];
        SithVec3Padded lookDeltaVec;
        SithVec3Padded blendLookOffset;
        SithMtx34 cutsceneShakeMtx;
        u8 pad_4c8[0x10];
}; /* SithCameraCtrlStackFrame ex in-function anon frame @0x41044030 */

/* eSithAIMode and SITHAI_SUBMODE_* are defined in sith_types.h (included above). */

typedef enum eSithAIEventType {
    SITHAI_EVENT_NONE                = 0x0,
    SITHAI_EVENT_HIT_SECTOR          = 0x1,
    SITHAI_EVENT_SOUND               = 0x2,
    SITHAI_EVENT_TOUCHED             = 0x4,
    SITHAI_EVENT_MOVE_TARGET_CHANGED = 0x40,
    SITHAI_EVENT_MODECHANGED         = 0x100,
    SITHAI_EVENT_HIT_WALL            = 0x200,
    SITHAI_EVENT_HIT_CLIFF           = 0x400,
    SITHAI_EVENT_GOAL_REACHED        = 0x800,
    SITHAI_EVENT_TARGETED            = 0x1000,
    SITHAI_EVENT_GOAL_SET            = 0x2000,
    SITHAI_EVENT_FIRE                = 0x4000,
    SITHAI_EVENT_HIT_THING           = 0x8000,
    SITHAI_EVENT_PREFIRE             = 0x10000,
    SITHAI_EVENT_POSTFIRE            = 0x20000,
    SITHAI_EVENT_GOAL_UNREACHABLE    = 0x80000,
    SITHAI_EVENT_HIT_FLOOR           = 0x100000,
    SITHAI_EVENT_LAND_FLOOR          = 0x200000,
    SITHAI_EVENT_TALK                = 0x400000
} SithAIEventType;

typedef enum eSithAIStateChange {
    SITHAI_STATECHANGE_NONE        = -1,
    SITHAI_STATECHANGE_ARMEDMODE   = 0,
    SITHAI_STATECHANGE_SPECIALMOVE = 1
} SithAIStateChange;

typedef enum eSithAIFireWhileMovingMode {
    SITHAI_FIREWHILEMOVING_NORMAL   = 0,
    SITHAI_FIREWHILEMOVING_NO_ANIM  = 1,
    SITHAI_FIREWHILEMOVING_SUPPRESS = 2
} SithAIFireWhileMovingMode;

typedef enum eSithAIPathCheckResult {
    SITHAI_PATHCHECK_BLOCKED   = 0,
    SITHAI_PATHCHECK_CLEAR     = 1,
    SITHAI_PATHCHECK_HIT_WORLD = 2,
    SITHAI_PATHCHECK_HIT_THING = 4
} SithAIPathCheckResult;

typedef enum eSithAIMoveState {
    SITHAI_MOVESTATE_NORMAL = 0,
    SITHAI_MOVESTATE_BUSY   = 1,
    SITHAI_MOVESTATE_LOCKED = 2
} SithAIMoveState;

typedef enum eSithAIWalkCheckResult {
    SITHAI_WALKCHECK_BLOCKED   = 0,
    SITHAI_WALKCHECK_OK        = 1,
    SITHAI_WALKCHECK_NONFLOOR  = 2,
    SITHAI_WALKCHECK_HIT_THING = 4,
    SITHAI_WALKCHECK_NO_FLOOR  = 8
} SithAIWalkCheckResult;

typedef enum eSithAISpecialMoveFlags {
    SITHAI_SPECIALMOVE_ROLL      = 0x01,
    SITHAI_SPECIALMOVE_STRAFE    = 0x02,
    SITHAI_SPECIALMOVE_TURN45    = 0x04,
    SITHAI_SPECIALMOVE_TURN90    = 0x08,
    SITHAI_SPECIALMOVE_TURN135   = 0x10,
    SITHAI_SPECIALMOVE_TURN180   = 0x20,
    SITHAI_SPECIALMOVE_WALLMOUNT = 0x40
} SithAISpecialMoveFlags;

typedef enum eSithAIWeaponSlot {
    SITHAI_WEAPON_FIRE1 = 0,
    SITHAI_WEAPON_FIRE2 = 1,
    SITHAI_WEAPON_FIRE3 = 2,
    SITHAI_WEAPON_FIRE4 = 3
} SithAIWeaponSlot;

#endif /* IJIM_SITH_AI_TYPES_H */
