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
typedef struct sSithAiFlagStateSlot SithAiFlagStateSlot;
typedef struct sSithAiClassTable SithAiClassTable;
typedef struct sSithKeyRecord SithKeyRecord;
typedef struct sSithMtx4f SithMtx4f;
typedef struct sSithAiInstinctTimerArg SithAiInstinctTimerArg;
typedef struct sSithAiListenAlertState SithAiListenAlertState;
typedef struct sSithAiDangerTarget SithAiDangerTarget;
typedef struct sSithAiDangerAlertFlags SithAiDangerAlertFlags;
typedef struct sSithAiSenseDangerState SithAiSenseDangerState;
typedef struct sSithAiFollowThing SithAiFollowThing;
typedef struct sSithAiPushState SithAiPushState;
typedef struct sSithAiTargetPosView SithAiTargetPosView;
typedef struct sSithAiTargetPosArg SithAiTargetPosArg;
typedef struct sSithAiTransformPad SithAiTransformPad;
typedef struct sSithJointEntry SithJointEntry;
typedef struct sSithAiGoalMotionState SithAiGoalMotionState;
typedef struct sSithAiVelVectorState SithAiVelVectorState;
typedef struct sSithAiMoveAnimSlot SithAiMoveAnimSlot;
typedef struct sSithAiMoveAnimHolder SithAiMoveAnimHolder;
typedef struct sSithAiQuetzStrikeRow SithAiQuetzStrikeRow;
typedef struct sSithAiQuetzStrikeTable SithAiQuetzStrikeTable;
typedef struct sSithAiQuetzPosView SithAiQuetzPosView;
typedef struct sSithAiQuetzStrikeAnimState SithAiQuetzStrikeAnimState;
typedef struct sSithChainSeg SithChainSeg;
typedef struct sSithChainBlock SithChainBlock;
typedef struct sSithAiQuetzAnimControl SithAiQuetzAnimControl;
typedef struct sSithAiQuetzAnimContext SithAiQuetzAnimContext;
typedef struct sSithAiQuetzAnim2Control SithAiQuetzAnim2Control;
typedef struct sSithAiWeaponInfo SithAiWeaponInfo;
typedef struct sSithAiWpTriRef SithAiWpTriRef;
typedef sSithAiModelTargetEntry SithAiModelTargetEntry;
typedef struct sSithAiWpDrawSlot SithAiWpDrawSlot;
typedef struct sSithAiIntPairPad SithAiIntPairPad;
typedef struct sSithAiVecPairPad SithAiVecPairPad;
typedef struct sSithAiWpPathEntry SithAiWpPathEntry;
typedef struct sSithAiScalePackedFlags SithAiScalePackedFlags;
typedef struct sSithAiWpBestScoreRec SithAiWpBestScoreRec;
typedef struct sSithAiWpConfigEntry SithAiWpConfigEntry;
typedef struct sSithAiWpNode SithAiWpNode;
typedef struct sSithAiWpTraverseEntry SithAiWpTraverseEntry;
typedef struct sSithAiWpCacheIdEntry SithAiWpCacheIdEntry;
typedef struct sSithActorCountdownSub SithActorCountdownSub;
typedef struct sSithAiActorUpdateRec SithAiActorUpdateRec;
typedef struct sSithAiActorFlagState SithAiActorFlagState;
typedef struct sSithAiActorSectorState SithAiActorSectorState;
typedef struct sSithAiPlayerCtrlActor SithAiPlayerCtrlActor;
typedef struct sSithCogWpTriIndices SithCogWpTriIndices;
typedef struct sSithCogWpEdgePair SithCogWpEdgePair;
typedef struct sSithCogWaypointRec SithCogWaypointRec;
typedef struct sSithCogStateFlags SithCogStateFlags;
typedef sSithCogTargetView SithCogTargetView;
typedef struct sSithCogTargetActor SithCogTargetActor;
typedef struct sSithCogMessageTarget SithCogMessageTarget;
typedef struct sSithLinkRec SithLinkRec;
typedef struct sSithCogWpCountBlock SithCogWpCountBlock;
typedef struct sSithCogResetWpBlock SithCogResetWpBlock;
typedef struct sSithWpCtxView SithWpCtxView;
typedef struct sSithTileEntry SithTileEntry;
typedef struct sSithTileObj SithTileObj;
typedef union sSithCollVecPadUnion SithCollVecPadUnion;
typedef struct sSithPhysInfo SithPhysInfo;
typedef struct sSithCollMoveActor SithCollMoveActor;
typedef struct sSithCollSlot SithCollSlot;
typedef struct sSithCollEntry SithCollEntry;
typedef struct sSithCollCmdLatchItem SithCollCmdLatchItem;
typedef struct sSithCollCmdLatchSlot SithCollCmdLatchSlot;
typedef struct sSithCollRoItemView SithCollRoItemView;
typedef struct sSithCollRoSlotView SithCollRoSlotView;
typedef struct sSithCollHitResultSlot SithCollHitResultSlot;
typedef struct sSithLatchItem SithLatchItem;
typedef struct sSithLatchSlot SithLatchSlot;
typedef struct sSithCollSectorBucket SithCollSectorBucket;
typedef struct sSithCollBestSlotInfo SithCollBestSlotInfo;
typedef struct sSithCollSurfaceHitArg SithCollSurfaceHitArg;
typedef struct sSithCollDistBoundRec SithCollDistBoundRec;
typedef struct sSithCollWpBlockPad SithCollWpBlockPad;
typedef struct sSithCollTriResultSlot SithCollTriResultSlot;
typedef struct sSithCollNodeMtxView SithCollNodeMtxView;
typedef struct sSithS8Vec3 SithS8Vec3;
typedef struct sSithIntersectCountArg SithIntersectCountArg;
typedef struct sSithTriVert SithTriVert;
typedef struct sSithTriEntry SithTriEntry;
typedef struct sSithCollMeshHdr SithCollMeshHdr;
typedef struct sSithPathPyrElem SithPathPyrElem;
typedef struct sSithPathPyrState SithPathPyrState;
typedef struct sSithPathMatPad SithPathMatPad;
typedef struct sSithPathRotateState SithPathRotateState;


typedef ParticleSlot sSithAiParticleModelHead;


struct sSithAiFlagStateSlot {
s32 flags_s32;
    u32 pad[5];
};

struct sSithAiClassTable {
u8 pad0[4];
    u32 arr; /* HANDLE of s8* arr */
    u8 pad8[8];
    SithAiFlagStateSlot sub[1];
};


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

struct sSithAiListenAlertState {
u32 processID;
    f32 listenLevel;
    u8 pad8[0xC];
    rdVector3 alert_pos_x;
    u8 pad20[0x24];
    u32 target_ent_ptr; /* HANDLE of SithTargetEnt* f44 */
};


struct sSithAiDangerAlertFlags {
u32 flags_u32;
    u32 msecNextUpdate;
};

struct sSithAiSenseDangerState {
u32 flags;
    u8 pad4[8];
    f32 dangerLevel;
    u8 pad10[0x3C];
    u32 danger_target; /* HANDLE of sSithAiDangerTarget* f4C */
};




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


struct sSithAiTargetPosView {
u8 pad0[0x44];
    f32 rvecY;
    u8 pad48[8];
    f32 lvecY;
    u8 pad54[8];
    f32 uvecY;
    u8 pad60[0x10];
    rdVector3 pos;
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


struct sSithAiGoalMotionState {
u8 pad0[0x7];
    u8 mode_code_u8;
    u8 pad8[0x1C];
    u32 u16_ptr; /* HANDLE of u16* f_24 */
    u8 pad28[0x18];
    f32 v_d_x;
    u8 pad44[0x8];
    f32 v_d_y;
    u8 pad50[0x8];
    f32 v_d_z;
    u8 pad5C[0x1C];
    f32 posZ;
    u8 pad7C[0x38];
    u16 val_u16;
    u8 padB6[0x6];
    u16 flags_u16;
    u8 padBE[0x2];
    s32 idx_s32;
    u8 padC4[0xC0];
    u32 flags_u32;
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


typedef SithQuetzJointState sSithAiQuetzPosView;


struct sSithAiQuetzStrikeAnimState {
s32 mode;
    f32 p_strike_flt;
    f32 snapShot;
    s32 numSnapShots;
    sSithAiQuetzStrikeRow entries[15];
};


struct sSithChainSeg {
f32 v_y;
    f32 attachOffsetZ;
    f32 nextAttachOffsetY;
    rdVector3 vecDirection;
    rdVector3 vecDirectionNextAttach;
    f32 segTotalLength;
    f32 remainingLen;
    rdVector3 attachRotPYR;
    f32 v2_d_x;
};

struct sSithChainBlock {
SithChainSeg segs[0x1A];
    u32 num_segs;
    u8 mode_code_u8;
};


struct sSithAiQuetzAnimControl {
s32 id_s32;
  f32 snap_shot;
  s32 snap_shot_idx;
  s32 num_snap_shots;
  SithAiQuetzStrikeRow strike_snapshots[0]; /* row-array view @0x10, size-preserving */
  f32 strike_anim_block_ptr_flt;
  f32 target_thing_quetz_ptr;
  f32 snap0_angle2;
  f32 snap0_angle3;
  f32 snap0_angle4;
  f32 snap0_angle5;
  f32 snap1_time;
  u8 pad_1[0x14];
  f32 snap2_time;
  u8 pad_2[0x14];
  f32 snap3_time;
  u8 pad_3[0x14];
  f32 snap4_time;
  u8 pad_4[0x14];
  f32 snap5_time;
  f32 snap5_angle1;
  f32 snap5_angle2;
  f32 snap5_angle3;
  f32 snap5_angle4;
  f32 snap5_angle5;
};

struct sSithAiQuetzAnimContext {
u8 pad_0[0x624];
  SithAiQuetzAnimControl v0;
};


struct sSithAiQuetzAnim2Control {
s32 mode;
  f32 cur_time;
  s32 snap_shot;
  s32 num_snap_shots;
  f32 snap0Time;
  f32 angle_table_ptr;
  f32 snap0_angle2;
  f32 snap0_angle3;
  f32 snap0_angle4;
  f32 snap0_angle5;
  f32 snap1_time;
  u8 pad_1[0x14];
  f32 snap2_time;
  u8 pad_2[0x14];
  f32 snap3_time;
  f32 snap3_angle1;
  f32 snap3_angle2;
  f32 snap3_angle3;
  f32 snap3_angle4;
  f32 snap3_angle5;
};


struct sSithAiWeaponInfo {
u8 pad0[0xC];
    u32 pCog; /* HANDLE of void* fC */
    u8 pad10[0xF8];
    u32 message_ex_u32;
    f32 weaponDamage;
    u8 pad110[0x7C];
    f32 projSpeed;
};


struct sSithAiWpTriRef {
u32 flags;
u16 v0;
u16 pad6;
};


struct sSithAiWpDrawSlot {
u8 flags_u8;
    u8 pad1[3];
    u16 idx_u16;
    u16 pad6;
    u32 s_sith_lo_model_ent3_c_ptr; /* HANDLE of sSithAiModelTargetEntry* f8 */
    u32 pFaceCollided;
    u32 pSurface; /* HANDLE of SithAiWpTriRef* f10 */
};

struct sSithAiIntPairPad {
s32 v[2];
    u8 pad08[0x38];
};

struct sSithAiVecPairPad {
rdVector3 v[2];
    u8 pad18[0x28];
};




struct sSithAiWpPathEntry {
s32 a;
    s32 b;
    s32 c;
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


struct sSithAiWpConfigEntry {
s32 thingNum;
    u32 waypointNum;
    s32 cosTurnAlignAngle;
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



struct sSithAiWpTraverseEntry {
s32 b;
  s32 c;
  s32 a;
};


struct sSithAiWpCacheIdEntry {
s32 id;
    u8 pad[8];
};


struct sSithActorCountdownSub {
u8 pad0[0xB];
    u8 countdown;
};

struct sSithAiActorUpdateRec {
u32 flags_u32;
    u8 pad4[0x8];
    f32 endurance;
    u8 pad10[0x3C];
    u32 pJointCtx; /* HANDLE of SithAiActorSectorState* f4C */
    u8 pad50[0x5];
    u8 to_dst_u8;
    u8 pad56[0x26];
    s32 voice_channel;
};

struct sSithAiActorFlagState {
u32 flags;
};

struct sSithAiActorSectorState {
u32 flags;
    u8 pad4[0x3];
    u8 moveStatus;
    u8 pad8[0x2];
    u16 idx;
    u8 padC[0x18];
    u32 pInSector; /* HANDLE of SithSectorRec* f24 */
    u8 pad28[0x18];
    u8 orientAxes[0x24];
    f32 dvecX;
    f32 dvecY;
    f32 dvecZ;
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad7C[0xC];
    SithActorCountdownSub renderSub;
    u8 pad94[0x70];
    SithAiActorUpdateRec actorInfo;
    SithAiActorFlagState physInfo;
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


struct sSithCogWaypointRec {
u8 pad0[0x26];
    u16 cog_count;
    u8 pad28[0x28];
    u16 thingLinkStartIdx;
    u16 surfLinkStartIdx;
    u8 pad54[4];
    u16 numThingLinks;
    u16 num_surf_links;
    u8 pad5C[0xB2];
    u16 id_u16;
};

struct sSithCogStateFlags {
u8 flags_u8;
    u8 extraFlags;
};


typedef sSithCogTargetView sSithCogTargetViewAlias;

struct sSithCogTargetActor {
u32 flags_u32;
    u8 type;
    u8 pad5[0x57];
    s32 keyframe_id;
    u8 pad60[0x112];
    s8 deselectedWeaponID;
    u8 pad173[0x79];
    u8 flags_u8;
    u8 pad1ED[0xB];
    u32 pAIControl; /* HANDLE of sSithCogTargetView* f1F8 */
};

struct sSithCogMessageTarget {
u8 flags_u8;
    u8 pad1[0x4];
    u8 status;
    u8 pad6[0x2];
    union {
        u32 u;
        u32 p; /* HANDLE of SithCogTargetActor* p */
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


struct sSithCogWpCountBlock {
u8 pad0[0x10E];
    u16 count;
};


struct sSithCogResetWpBlock {
u8 pad0[0x30];
    u16 count30;
    u8 pad32[0x1E];
    u16 idx_u16;
    u8 pad52[6];
    u16 by_target_u16;
    u8 pad5A[0xB4];
    u16 count10E;
    u16 key_thing_indices[10];
};

struct sSithWpCtxView {
u32 pSub0; /* HANDLE of SithCogResetWpBlock* pSub0 */
    u8 pad4[0x10];
    u32 u8_array; /* HANDLE of u8* f14 */
    u32 portal_lists; /* HANDLE of SithCogWpEdgePair* f18 */
};


struct sSithTileEntry {
u16 id;
  u16 pad2;
};

struct sSithTileObj {
u8 pad0[6];
  u8 count;
  u8 pad7;
  SithTileEntry entries[1];
};

union sSithCollVecPadUnion {
rdVector3 v;
    u8 pad[0x40];
};

struct sSithPhysInfo {
/* 0x00 */ s32 flags;
    /* 0x04 */ rdVector3 vel;
    /* 0x10 */ u8 pad10[0x48];
    /* 0x58 */ f32 gravityForceZ;
    /* 0x5C */ rdVector3 vel5C;
};

struct sSithCollMoveActor {
/* 0x000 */ s32 flags;
    /* 0x004 */ u8 type;
    /* 0x005 */ u8 subType;
    /* 0x006 */ u8 controlType;
    /* 0x007 */ u8 state;
    /* 0x008 */ u8 pad08[0x06];
    /* 0x00E */ u8 extraFlags;
    /* 0x00F */ u8 sizeGrowSteps;
    /* 0x010 */ u8 pad10[0x14];
    /* 0x024 */ u32 sector; /* HANDLE of s32* sector */
    /* 0x028 */ u8 pad28[0x0C];
    /* 0x034 */ u32 child; /* HANDLE of SithCollMoveActor* child */
    /* 0x038 */ u32 next; /* HANDLE of SithCollMoveActor* next */
    /* 0x03C */ u8 pad3C[0x04];
    /* 0x040 */ u8 mtx40[0x24];
    /* 0x064 */ rdVector3 dvec;
    /* 0x070 */ rdVector3 pos;
    /* 0x07C */ rdVector3 forceMoveStartPos;
    /* 0x088 */ u8 aux88[0x08];
    /* 0x090 */ u8 aux90;
    /* 0x091 */ s8 renderState;
    /* 0x092 */ u8 pad92[0x12];
    /* 0x0A4 */ u32 pRenderObj; /* HANDLE of void* fA4 */
    /* 0x0A8 */ u8 padA8[0x0C];
    /* 0x0B4 */ u16 radius;
    /* 0x0B6 */ u16 collideSize;
    /* 0x0B8 */ u8 collideType;
    /* 0x0B9 */ u8 padB9[0x03];
    /* 0x0BC */ u16 attachFlags;
    /* 0x0BE */ u16 surfDistScaled;
    /* 0x0C0 */ s32 surfIdx;
    /* 0x0C4 */ s16 attachOffX;
    /* 0x0C6 */ s16 attachOffY;
    /* 0x0C8 */ s16 attachOffZ;
    /* 0x0CA */ u8 padCA[0x1E];
    /* 0x0E8 */ rdVector3 velE8;
    /* 0x0F4 */ u8 padF4[0x60];
    /* 0x154 */ u8 bForceMovePlay;
    /* 0x155 */ u8 pad155[0x2F];
    /* 0x184 */ SithPhysInfo phys;
};

struct sSithCollSlot {
/* 0x00 */ u8 flags;
    /* 0x01 */ u8 popped_flag;
    /* 0x02 */ u16 to_thing_u16;
#if defined(__mips__) || defined(_MIPS_SZPTR)
    /* Big-endian N64 stores the high halfword (flags_u16) at +0x04 and low halfword (portal_off) at +0x06;
     * little-endian x86-64 hosts swap the two halfwords within the 32-bit word. */
    /* 0x04 */ u16 flags_u16;
    /* 0x06 */ u16 portal_off;
#else
    /* 0x04 */ u16 portal_off;
    /* 0x06 */ u16 flags_u16;
#endif
    /* 0x08 */ u32 other; /* HANDLE of SithCollMoveActor* other */
    /* 0x0C */ s32 collidedIdx;
    /* 0x10 */ s32 pSurfaceCollided;
    /* 0x14 */ f32 dist;
};

struct sSithCollEntry {
    u32 fn; /* fnptr: s32 (*)(SithCollMoveActor *, SithCollMoveActor *, SithCollSlot *, s32) */
    s32 pSearchFunc;
    u8 swap;
    u8 pad[3];
};


struct sSithCollCmdLatchItem {
u8 mode_code_u8;
    s8 bEnumerated;
    u8 pad2[2];
    u32 flags_u32;
    u8 pad8[0xC];
    f32 distance;
    u8 pad18[0x20];
};

struct sSithCollCmdLatchSlot {
SithCollCmdLatchItem items[0x20];
};

struct sSithCollRoItemView {
u8 pad0[0x10];
    u16 pairIdx;
};

struct sSithCollRoSlotView {
u32 items[24]; /* HANDLEs of SithCollRoItemView* items[24] */
};


struct sSithCollHitResultSlot {
s8 coll_kind_byte_arg;
  s8 bEnumerated;
  u16 pad_2;
  u32 packed_sector_surf;
  s32 pThingCollided;
  s32 collided_idx_arg;
  s32 surf_ptr_arg;
  f32 hit_dist_float;
  rdVector3 hit_normal_ptr_rd_vector3;
  rdVector3 surf_ptr_arg_rd_vector3;
  u8 pad30[8];
};


struct sSithLatchItem {
u8 hitType;
  s8 bEnumerated;
  s16 portalIdx;
  u32 adjoinWord;
  s32 pThingCollided;
  s32 collidedIdx;
  s32 pSurfaceCollided;
  f32 distance;
  u8 pad18[0x20];
};

struct sSithLatchSlot {
SithLatchItem items[0x20];
};

struct sSithCollSectorBucket {
u32 items[24];
};

struct sSithCollBestSlotInfo {
u8 best_d_byte;
  u8 mode_code_u8;
  u8 pad2[0x12];
  f32 distance;
  u8 pad18[0xC];
  rdVector3 best_slot_alias_ptr_rd_vector3;
  u8 pad30[8];
};


struct sSithCollSurfaceHitArg {
u8 flags_u8;
    u8 pad1[0xF];
    s32 bbox_center_s32;
    f32 distance;
    f32 hitNormX;
    f32 hitNormY;
    f32 hitNormZ;
    u8 pad24[8];
    f32 surfNormZ;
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


struct sSithCollTriResultSlot {
s8 result_kind_byte;
  s8 bEnumerated;
  u8 pad2[6];
  s32 collider_thing_ptr;
  s32 collidedIdx;
  s32 pSurfaceCollided;
  f32 hit_dist_float;
  rdVector3 hit_pos_vec_ptr_rd_vector3;
  rdVector3 accepted_tri_nrm_x_rd_vector3;
  s32 tri_meta_word;
  u16 tri_flags;
  u16 pad36;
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


struct sSithPathPyrElem {
u8 pad0[0xC];
    rdVector3 to_pyr_rd_vector3;
};


struct sSithPathPyrState {
u8 pad0[0x18];
    u8 c_memcpy_u8[0x24];
    f32 rot_off_x;
    f32 rot_off_y;
    f32 rot_off_z;
    f32 rotRate;
    f32 rot_delta_x;
    f32 rotDeltaY;
    f32 rotDeltaZ;
    u8 pad58[6];
    s16 goal_pitch_q8;
    s16 goalYawQ8;
    s16 goalRollQ8;
    f32 rotProgress;
    u8 motionFlags;
};


struct sSithPathMatPad {
u8 pad00[0x24];
    rdVector3 pos;
    u8 pad30[0x10];
};

struct sSithPathRotateState {
u8 pad00[0x18];
    u8 c_memcpy_u8[0x30];
    f32 rotSpeed;
    rdVector3 path_offset_vec_x;
    s16 anchor_offset_vec_x[3];
    s16 anchor_offset_vec_x_f5_e[3];
    f32 rotProgress;
    u8 flags_u8;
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

/* sithAIMove_UpdateHeadTrackTarget (0x4103808c) */

typedef struct SithAiMoveTargetSub {
    u32 flags;
    u8 pad04[0x18];
    f32 sp_x;
    f32 sp_y;
    f32 sp_z;
    rdVector3 eyeOffset;
    s16 val_s16;
    s16 maxHeadPitch;
    s16 max_head_yaw;
    s16 max_head_vel;
} SithAiMoveTargetSub;

typedef struct SithAiMoveActorView {
    u8 pad00[0x4];
    u8 type;
    u8 pad05[0x3B];
    f32 rvecX;
    f32 rvecY;
    f32 rvecZ;
    f32 lvecX;
    f32 lvecY;
    f32 lvecZ;
    f32 uvecX;
    f32 uvecY;
    f32 uvecZ;
    u8 pad64[0xC];
    rdVector3 pos;
    u8 pad7C[0x88];
    SithAiMoveTargetSub actorInfo;
} SithAiMoveActorView;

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
