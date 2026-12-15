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
typedef struct sSithLoKeyRecord SithLoKeyRecord;
typedef struct sSithLoMtx4f SithLoMtx4f;
typedef struct sSithLoTargetEnt SithLoTargetEnt;
typedef struct sSithAiInstinctTimerArg SithAiInstinctTimerArg;
typedef struct sSithAiListenAlertState SithAiListenAlertState;
typedef struct sSithAiDangerTarget SithAiDangerTarget;
typedef struct sSithAiDangerAlertFlags SithAiDangerAlertFlags;
typedef struct sSithAiSenseDangerState SithAiSenseDangerState;
typedef struct sSithLoActorInner SithLoActorInner;
typedef struct sSithLoEntity SithLoEntity;
typedef struct sSithAiPushState SithAiPushState;
typedef struct sSithAiTargetPosView SithAiTargetPosView;
typedef struct sSithAiTargetPosArg SithAiTargetPosArg;
typedef struct sSithAiTransformPad SithAiTransformPad;
typedef struct sSithLoJointEntry SithLoJointEntry;
typedef struct sSithAiGoalMotionState SithAiGoalMotionState;
typedef struct sSithAiVelVectorState SithAiVelVectorState;
typedef struct sSithAiMoveAnimSlot SithAiMoveAnimSlot;
typedef struct sSithAiMoveAnimHolder SithAiMoveAnimHolder;
typedef struct sSithAiQuetzStrikeRow SithAiQuetzStrikeRow;
typedef struct sSithAiQuetzStrikeTable SithAiQuetzStrikeTable;
typedef struct sSithAiQuetzPosView SithAiQuetzPosView;
typedef struct sSithAiQuetzStrikeAnimState SithAiQuetzStrikeAnimState;
typedef struct sSithLoChainSeg SithLoChainSeg;
typedef struct sSithLoChainBlock SithLoChainBlock;
typedef struct sSithAiQuetzAnimControl SithAiQuetzAnimControl;
typedef struct sSithAiQuetzAnimContext SithAiQuetzAnimContext;
typedef struct sSithAiQuetzAnim2Control SithAiQuetzAnim2Control;
typedef struct sSithLoItemInfo SithLoItemInfo;
typedef struct sSithAiWpTriRef SithAiWpTriRef;
typedef sSithAiModelTargetEntry SithAiModelTargetEntry;
typedef struct sSithAiWpDrawSlot SithAiWpDrawSlot;
typedef struct sSithAiIntPairPad SithAiIntPairPad;
typedef struct sSithAiVecPairPad SithAiVecPairPad;
typedef struct sSithLoArg1Color SithLoArg1Color;
typedef struct sSithAiRoamPosActor SithAiRoamPosActor;
typedef struct sSithAiWpPathEntry SithAiWpPathEntry;
typedef struct sSithAiScalePackedFlags SithAiScalePackedFlags;
typedef struct sSithAiWpBestScoreRec SithAiWpBestScoreRec;
typedef struct sSithAiWpConfigEntry SithAiWpConfigEntry;
typedef struct sSithLoWpNode SithLoWpNode;
typedef struct sSithLoActorObj SithLoActorObj;
typedef struct sSithAiWpTraverseEntry SithAiWpTraverseEntry;
typedef struct sSithLoCfgTbl SithLoCfgTbl;
typedef struct sSithAiWpCacheIdEntry SithAiWpCacheIdEntry;
typedef struct sSithLoActorCountdownSub SithLoActorCountdownSub;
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
typedef struct sSithLoLinkRec SithLoLinkRec;
typedef struct sSithCogWpCountBlock SithCogWpCountBlock;
typedef struct sSithCogResetWpBlock SithCogResetWpBlock;
typedef struct sSithLoWpCtx SithLoWpCtx;
typedef struct sSithLoTileEntry SithLoTileEntry;
typedef struct sSithLoTileObj SithLoTileObj;
typedef union sSithCollVecPadUnion SithCollVecPadUnion;
typedef struct sSithLoPhysInfo SithLoPhysInfo;
typedef struct sSithCollMoveActor SithCollMoveActor;
typedef struct sSithLoDrawSlot SithLoDrawSlot;
typedef struct sSithLoCollEntry SithLoCollEntry;
typedef struct sSithCollCmdLatchItem SithCollCmdLatchItem;
typedef struct sSithCollCmdLatchSlot SithCollCmdLatchSlot;
typedef struct sSithCollRoItemView SithCollRoItemView;
typedef struct sSithCollRoSlotView SithCollRoSlotView;
typedef struct sSithCollHitResultSlot SithCollHitResultSlot;
typedef struct sSithLoLatchItem SithLoLatchItem;
typedef struct sSithLoLatchSlot SithLoLatchSlot;
typedef struct sSithLoRoSlot SithLoRoSlot;
typedef struct sSithCollBestSlotInfo SithCollBestSlotInfo;
typedef struct sSithCollSurfaceHitArg SithCollSurfaceHitArg;
typedef struct sSithCollDistBoundRec SithCollDistBoundRec;
typedef struct sSithCollWpBlockPad SithCollWpBlockPad;
typedef struct sSithCollTriResultSlot SithCollTriResultSlot;
typedef struct sSithCollNodeMtxView SithCollNodeMtxView;
typedef struct sSithLoS8Vec3 SithLoS8Vec3;
typedef struct sSithIntersectCountArg SithIntersectCountArg;
typedef struct sSithLoTriVert SithLoTriVert;
typedef struct sSithLoTriEntry SithLoTriEntry;
typedef struct sSithLoMeshHdr SithLoMeshHdr;
typedef struct sSithPathPyrElem SithPathPyrElem;
typedef struct sSithPathPyrState SithPathPyrState;
typedef struct sSithPathMatPad SithPathMatPad;
typedef struct sSithPathRotateState SithPathRotateState;

 /* SithLoSlot18 ex Slot18 @0x4102b064 */

 /* SithAiInstinctRule ex RecD0 @0x4102b064 */

 /* SithAiInstinctRuleTable ex F4Hdr @0x4102b064 */

 /* SithLoGateCtx ex GateCtx @0x4102b064 */

 /* SithAiModelSubEntry ex Sub2B404 @0x4102b404 */

 /* SithAiModelHeader ex Model2B404 @0x4102b404 */

typedef ParticleSlot sSithAiParticleModelHead;
 /* SithAiParticleModelHead ex ModelHead2B404 @0x4102b404 */



 /* SithLoArg2B404 ex Arg2B404 @0x4102b404 */

 /* SithLoSub0 ex Sub0 @0x4102b740 */


 /* SithLoObjB740 ex ObjB740 @0x4102b740 */

 /* SithLoArg2Obj ex Arg2Obj @0x4102b740 */

struct sSithAiFlagStateSlot {
s32 flags_s32;
    u32 pad[5];
}; /* SithAiFlagStateSlot ex SithPuppetSectorFlags @0x4102bd60 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiClassTable -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiClassTable {
u8 pad0[4];
    u32 arr; /* HANDLE of s8* arr */
    u8 pad8[8];
    SithAiFlagStateSlot sub[1];
}; /* SithAiClassTable ex Obj2bd60 @0x4102bd60 */


struct sSithLoKeyRecord {
s32 transmitting_range_s32;
    u32 thing; /* HANDLE of void* unk4 */
    rdVector3 transmitting_range_rd_vector3;
    u32 event_type;
    f32 levelAtTransmittingPos;
}; /* SithLoKeyRecord ex KeyRecord @0x4102c3a8 */

 /* SithLoSub70 ex Sub70 @0x4102c618 */


struct sSithLoMtx4f {
f32 m[16];
}; /* SithLoMtx4f ex Mtx4f @0x4102c720 */

 /* SithLoTargetEnt ex TargetEnt @0x4102c720 */

 /* SithLoSub4_4102c720 ex Sub4 @0x4102c720 */

 /* SithLoArg1 ex Arg1 @0x4102c720 */

struct sSithAiInstinctTimerArg {
u32 flags_u32;
    u32 nextUpdateTimeMsec;
    f32 lastAlertTime;
}; /* SithAiInstinctTimerArg ex Arg2 @0x4102c720 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiListenAlertState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiListenAlertState {
u32 processID;
    f32 listenLevel;
    u8 pad8[0xC];
    rdVector3 alert_pos_x;
    u8 pad20[0x24];
    u32 s_sith_lo_target_ent_ptr; /* HANDLE of sSithLoTargetEnt* f44 */
}; /* SithAiListenAlertState ex Sub2B8 @0x4102c720 */

 /* SithLoActor_4102c720 ex Actor @0x4102c720 */

 /* SithLoTargetCdf4 ex TargetCdf4 @0x4102cdf4 */

 /* SithLoArg1Cdf4 ex Arg1Cdf4 @0x4102cdf4 */

 /* SithLoActorCdf4 ex ActorCdf4 @0x4102cdf4 */

 /* SithLoSubD224 ex SubD224 @0x4102d224 */

 /* SithAiDangerTarget ex TargetD224 @0x4102d224 */

 /* SithLoArg1D224 ex Arg1D224 @0x4102d224 */

struct sSithAiDangerAlertFlags {
u32 flags_u32;
    u32 msecNextUpdate;
}; /* SithAiDangerAlertFlags ex Arg2D224 @0x4102d224 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiSenseDangerState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiSenseDangerState {
u32 flags;
    u8 pad4[8];
    f32 dangerLevel;
    u8 pad10[0x3C];
    u32 danger_target; /* HANDLE of sSithAiDangerTarget* f4C */
}; /* SithAiSenseDangerState ex Sub2B8 @0x4102d224 */

 /* SithLoActorD224 ex ActorD224 @0x4102d224 */

 /* SithLoSubD4f4 ex SubD4f4 @0x4102d4f4 */

 /* SithLoActorD4f4 ex ActorD4f4 @0x4102d4f4 */

 /* SithLoArg1D4f4 ex Arg1D4f4 @0x4102d4f4 */

 /* SithLoObjInner ex ObjInner @0x4102d6e0 */

 /* SithLoObjD6E0 ex ObjD6E0 @0x4102d6e0 */

 /* SithLoArg2_D6E0 ex Arg2_D6E0 @0x4102d6e0 */


typedef ParticleSub sSithLoActorInner;
 /* SithLoActorInner ex ActorInner @0x4102d6e0 */



 /* SithLoArg1_4102dac4 ex Arg1 @0x4102dac4 */

 /* SithLoSub2DC80 ex Sub2DC80 @0x4102dc80 */

 /* SithLoArg0_2DC80 ex Arg0_2DC80 @0x4102dc80 */

 /* SithLoArg2_2DC80 ex Arg2_2DC80 @0x4102dc80 */

 /* SithLoSubDf2c ex SubDf2c @0x4102df2c */

 /* SithLoActorDf2c ex ActorDf2c @0x4102df2c */

 /* SithLoArg1Df2c ex Arg1Df2c @0x4102df2c */

 /* SithLoActorObj ex ActorObj @0x4102e1d4 */

 /* SithLoTargetObj ex TargetObj @0x4102e1d4 */

 /* SithLoBrainObj ex BrainObj @0x4102e1d4 */

 /* SithLoAttackCfg ex AttackCfg @0x4102e1d4 */


 /* SithLoTargetE89c ex TargetE89c @0x4102e89c */

 /* SithLoActorE89c ex ActorE89c @0x4102e89c */

 /* SithLoArg1E89c ex Arg1E89c @0x4102e89c */


 /* SithLoSub4 ex Sub4 @0x4102ed30 */


 /* SithLoInterParams ex InterParams @0x4102ed30 */


 /* SithLoLink1F8 ex Link1F8 @0x4102f424 */


 /* SithLoSub42F424 ex Sub42F424 @0x4102f424 */


 /* SithLoArg12F424 ex Arg12F424 @0x4102f424 */

 /* SithLoArg22F424 ex Arg22F424 @0x4102f424 */

 /* SithLoSub2fb40 ex Sub2fb40 @0x4102fb40 */

 /* SithLoEnt2fb40 ex Ent2fb40 @0x4102fb40 */


 /* SithLoSubFe7c ex SubFe7c @0x4102fe7c */

 /* SithLoActorFe7c ex ActorFe7c @0x4102fe7c */

 /* SithLoSub0_300a0 ex Sub0_300a0 @0x410300a0 */

 /* SithLoTarget_300a0 ex Target_300a0 @0x410300a0 */

 /* SithLoActor_300a0 ex Actor_300a0 @0x410300a0 */

 /* SithLoArg1_300a0 ex Arg1_300a0 @0x410300a0 */


 /* SithLoSub03049C ex Sub03049C @0x4103049c */

 /* SithLoTarget3049C ex Target3049C @0x4103049c */

 /* SithLoActor3049C ex Actor3049C @0x4103049c */

 /* SithLoArg13049C ex Arg13049C @0x4103049c */

 /* SithLoArg23049C ex Arg23049C @0x4103049c */

 /* SithLoObj0_30 ex Obj0_30 @0x41030ed8 */

 /* SithLoEnt_30 ex Ent_30 @0x41030ed8 */


 /* SithLoObj0 ex Obj0 @0x41031330 */

 /* SithLoObj17 ex ParticleInterpDesc @0x41031330 */

 /* SithLoObj19 ex Obj19 @0x41031330 */


 /* SithLoObj21 ex Obj21 @0x41031330 */

struct sSithLoEntity {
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
    union { s32 i; u8 b[4]; } phys_flags;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
}; /* SithLoEntity ex Entity @0x410317ac */


 /* SithLoSub0_410325ac ex Sub0 @0x410325ac */

 /* SithLoObj0_410325ac ex Obj0 @0x410325ac */

 /* SithLoOut2 ex Out2 @0x410325ac */


 /* SithLoWpCtx ex WpCtx @0x410325ac */

 /* SithAiPushState ex SubF8 @0x410329dc */



struct sSithAiTargetPosView {
u8 pad0[0x44];
    f32 rvecY;
    u8 pad48[8];
    f32 lvecY;
    u8 pad54[8];
    f32 uvecY;
    u8 pad60[0x10];
    rdVector3 pos;
}; /* SithAiTargetPosView ex Sub32DDC @0x41032ddc */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiTargetPosArg -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiTargetPosArg {
u32 pOwner; /* HANDLE of SithAiTargetPosView* f0 */
}; /* SithAiTargetPosArg ex Arg32DDC @0x41032ddc */

 /* SithLoPhysState ex PhysState @0x410330f4 */

 /* SithLoActorArg0 ex ActorArg0 @0x410330f4 */


struct sSithAiTransformPad {
u8 pad0[0x24];
    f32 tx;
    f32 ty;
    f32 tz;
    u8 pad30[0x10];
}; /* SithAiTransformPad ex F5Mtx4x4Buf @0x41034104 */

struct sSithLoJointEntry {
f32 pitch;
    f32 yaw;
    f32 roll;
}; /* SithLoJointEntry ex JointEntry @0x41034104 */

 /* SithLoAIMoveSubRec ex AIMoveSubRec @0x41034104 */

 /* SithLoMineCarThing ex MineCarThing @0x41034104 */

 /* SithLoMineCarMoveCtx ex MineCarMoveCtx @0x41034104 */

 /* SithLoActor34688 ex Actor34688 @0x41034688 */

 /* SithLoWrap34688 ex Wrap34688 @0x41034688 */

 /* SithLoObj0_41034b14 ex Obj0 @0x41034b14 */

 /* SithLoObj17_41034b14 ex ParticleInterpDesc @0x41034b14 */

 /* SithLoCell8 ex Cell8 @0x41035128 */

 /* SithLoWpCtx_41035128 ex WpCtx @0x41035128 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiGoalMotionState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
}; /* SithAiGoalMotionState ex ParticleInterpSlot @0x41035128 */

 /* SithLoObj20_SithAIMoveGetGoalTolerance ex Obj20 @0x41035128 */




 /* SithLoHolder5a38 ex Holder5a38 @0x41035a38 */

struct sSithAiVelVectorState {
u32 flags_u32;
    rdVector3 flags_rd_vector3;
}; /* SithAiVelVectorState ex SithPathVelState @0x41035e34 */

 /* SithLoSubE0 ex SithPuppetCtrlSub @0x41035e34 */

 /* SithLoObj5E34 ex Obj5E34 @0x41035e34 */

 /* SithLoObj5E34Wrap ex Obj5E34Wrap @0x41035e34 */

struct sSithAiMoveAnimSlot {
u8 pad0[3];
  s8 anim_type;
  s16 anim_slot;
}; /* SithAiMoveAnimSlot ex AnimRec656c @0x41035e34 */


/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiMoveAnimHolder -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiMoveAnimHolder {
u32 sith_thing_ptr; /* HANDLE of SithThing* f0 */
}; /* SithAiMoveAnimHolder ex Holder656c @0x41035e34 */

 /* SithLoSub61E0 ex Sub61E0 @0x41035e34 */

 /* SithLoObj61E0 ex Obj61E0 @0x41035e34 */


 /* SithLoActor367BC ex Actor367BC @0x410367bc */

 /* SithLoActorPhys ex ActorPhys @0x41037010 */

 /* SithLoActorWrap ex ActorWrap @0x41037010 */

 /* SithLoSub7af8 ex Sub7af8 @0x41037af8 */

 /* SithLoArg7af8 ex Arg7af8 @0x41037af8 */

 /* SithLoSub104 ex SithThingFlags2Alias @0x41037d80 */





 /* SithLoEntity390ec ex Entity390ec @0x410390ec */

 /* SithLoSub0_410391e0 ex Sub0 @0x410391e0 */

 /* SithLoActor91E0 ex Actor91E0 @0x410391e0 */


 /* SithLoSub9250 ex Sub9250 @0x41039250 */

 /* SithLoArg9250 ex Arg9250 @0x41039250 */

 /* SithAiQuetzStrikeRow ex Row24 @0x410394e0 */

 /* SithAiQuetzStrikeTable ex Sub624 @0x410394e0 */

 /* SithLoSubF8_SithAIMoveUpdateQuetzStrike ex SubF8 @0x410394e0 */

typedef SithQuetzV1 sSithAiQuetzPosView;
 /* SithAiQuetzPosView ex PosA0 @0x410394e0 */

 /* SithLoObj94E0 ex Obj94E0 @0x410394e0 */


struct sSithAiQuetzStrikeAnimState {
s32 mode;
    f32 p_strike_flt;
    f32 snapShot;
    s32 numSnapShots;
    sSithAiQuetzStrikeRow entries[15];
}; /* SithAiQuetzStrikeAnimState ex Sub624 @0x410398c4 */

 /* SithLoDstBlock ex DstBlock @0x410398c4 */

 /* SithLoCfgSrc ex CfgSrc @0x410398c4 */

struct sSithLoChainSeg {
f32 v_y;
    f32 attachOffsetZ;
    f32 nextAttachOffsetY;
    rdVector3 vecDirection;
    rdVector3 vecDirectionNextAttach;
    f32 segTotalLength;
    f32 remainingLen;
    rdVector3 attachRotPYR;
    f32 v2_d_x;
}; /* SithLoChainSeg ex ChainSeg @0x41039dfc */

struct sSithLoChainBlock {
SithLoChainSeg segs[0x1A];
    u32 num_segs;
    u8 mode_code_u8;
}; /* SithLoChainBlock ex ChainBlock @0x41039dfc */


/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiQuetzAnimControl -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiQuetzAnimControl {
s32 id_s32;
  f32 snap_shot;
  s32 snap_shot_idx;
  s32 num_snap_shots;
  SithAiQuetzStrikeRow p_strike_sith_lo_row24[0]; /* row-array view @0x10, size-preserving (Wave19-W2) */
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
}; /* SithAiQuetzAnimControl ex V0 @0x4103a6d8 */

struct sSithAiQuetzAnimContext {
u8 pad_0[0x624];
  SithAiQuetzAnimControl v0;
}; /* SithAiQuetzAnimContext ex S2 @0x4103a6d8 */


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
}; /* SithAiQuetzAnim2Control ex V0 @0x4103a8d0 */


 /* SithLoArgB328 ex ArgB328 @0x4103b328 */



/* WAVE24-W1 HANDLE (design A): pointer fields of sSithLoItemInfo -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithLoItemInfo {
u8 pad0[0xC];
    u32 pCog; /* HANDLE of void* fC */
    u8 pad10[0xF8];
    u32 message_ex_u32;
    f32 weaponDamage;
    u8 pad110[0x7C];
    f32 projSpeed;
}; /* SithLoItemInfo ex ItemInfo @0x4103b930 */

 /* SithLoTargetInfo ex TargetInfo @0x4103b930 */

 /* SithLoModelEnt ex ModelEnt @0x4103b930 */

 /* SithLoSub4_4103b930 ex Sub4 @0x4103b930 */

 /* SithLoActor_4103b930 ex Actor @0x4103b930 */

struct sSithAiWpTriRef {
u32 flags; u16 v0; u16 pad6;
}; /* SithAiWpTriRef ex WPTri3C @0x4103c014 */

 /* SithLoWPCtx3C ex WPCtx3C @0x4103c014 */

 /* SithAiModelTargetEntry ex ModelEnt3C @0x4103c014 */

 /* SithLoWorld3C ex World3C @0x4103c014 */


 /* SithLoActor3C ex Actor3C @0x4103c014 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiWpDrawSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiWpDrawSlot {
u8 flags_u8;
    u8 pad1[3];
    u16 idx_u16;
    u16 pad6;
    u32 s_sith_lo_model_ent3_c_ptr; /* HANDLE of sSithAiModelTargetEntry* f8 */
    u32 pFaceCollided;
    u32 pSurface; /* HANDLE of SithAiWpTriRef* f10 */
}; /* SithAiWpDrawSlot ex DrawSlot3C @0x4103c014 */

struct sSithAiIntPairPad {
s32 v[2];
    u8 pad08[0x38];
}; /* SithAiIntPairPad ex IntPair40 @0x4103cc24 */

struct sSithAiVecPairPad {
rdVector3 v[2];
    u8 pad18[0x28];
}; /* SithAiVecPairPad ex VecPair40 @0x4103cc24 */



 /* SithLoDrawSlot ex DrawSlot @0x4103cc24 */

 /* SithLoActorPhys_4103cc24 ex ActorPhys @0x4103cc24 */

 /* SithLoWrapMeta ex WrapMeta @0x4103cc24 */

 /* SithLoActorWrap_4103cc24 ex ActorWrap @0x4103cc24 */


 /* SithLoActor3d614 ex Actor3d614 @0x4103d614 */

 /* SithLoDrawSlot3d614 ex DrawSlot3d614 @0x4103d614 */



typedef RgbTailRecord sSithLoArg1Color;
 /* SithLoArg1Color ex Arg1Color @0x4103dfc8 */


typedef SithAisSithLoActor sSithAiRoamPosActor;
 /* SithAiRoamPosActor ex Actor @0x4103e3a0 */

 /* SithLoActorWrap_SithAIUtilMakeRoamPos ex ActorWrap @0x4103e3a0 */

 /* SithLoEntry36 ex Entry36 @0x4103e960 */

struct sSithAiWpPathEntry {
s32 a;
    s32 b;
    s32 c;
}; /* SithAiWpPathEntry ex Entry12 @0x4103e960 */

 /* SithLoPosEnt ex PosEnt @0x4103ea40 */


 /* SithLoNode36 ex Node36 @0x4103ea40 */

struct sSithAiScalePackedFlags {
union 
  {
    u32 w;
    struct 
    {
#ifdef PC_PORT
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
}; /* SithAiScalePackedFlags ex Scale36 @0x4103ea40 */

struct sSithAiWpBestScoreRec {
u8 pad0[3];
  u8 prevWpntIdx;
  u8 pad4[8];
}; /* SithAiWpBestScoreRec ex Rec12 @0x4103ea40 */

 /* SithLoArg0_3F0C4 ex Arg0_3F0C4 @0x4103f0c4 */

struct sSithAiWpConfigEntry {
s32 thingNum;
    u32 waypointNum;
    s32 cosTurnAlignAngle;
}; /* SithAiWpConfigEntry ex Cfg3F0C4 @0x4103f0c4 */

 /* SithLoData3F0C4 ex Data3F0C4 @0x4103f0c4 */

struct sSithLoWpNode {
u8 neighbors[8];
    u32 flags;
    s32 rank;
    f32 pos[3];
    s8 count;
    u8 active;
    s8 prev;
    s8 next;
    f32 distSq;
}; /* SithLoWpNode ex WpNode @0x4103f530 */

typedef SithThing sSithLoActorObj;
 /* SithLoActorObj ex ActorObj @0x4103f530 */


 /* SithLoActorObj_4103f970 ex ActorObj @0x4103f970 */

 /* SithLoEntry36_4103fd60 ex Entry36 @0x4103fd60 */

 /* SithLoEntry36_4103fdec ex Entry36 @0x4103fdec */

struct sSithAiWpTraverseEntry {
s32 b;
  s32 c;
  s32 a;
}; /* SithAiWpTraverseEntry ex Entry12 @0x4103febc */

struct sSithLoCfgTbl {
s32 pad;
  SithAiWpTraverseEntry arr[1];
}; /* SithLoCfgTbl ex CfgTbl @0x4103febc */

 /* SithLoEntry36_4103febc ex Entry36 @0x4103febc */

struct sSithAiWpCacheIdEntry {
s32 id;
    u8 pad[8];
}; /* SithAiWpCacheIdEntry ex Entry12 @0x41040268 */

 /* SithLoObjA ex ObjA @0x41040268 */

 /* SithLoEntry5C ex Entry5C @0x410402d0 */



 /* SithLoArg0_41040444 ex SithActorUpdateArg @0x41040444 */

 /* SithLoSub104_SithAnimateUpdateSpriteSizeAnim ex SithThingFlags2Alias @0x410407b0 */


 /* SithLoArg0_410407b0 ex SithActorUpdateArg @0x410407b0 */


 /* SithLoArg0904 ex Arg0904 @0x41040904 */


 /* SithLoAnim40b54 ex Anim40b54 @0x41040b54 */

 /* SithLoPair40FCC ex Pair40FCC @0x41040cec */

 /* SithLoActor40FCC ex Actor40FCC @0x41040cec */

 /* SithLoObj40FCC ex Obj40FCC @0x41040cec */

 /* SithLoEntry5C_410412a8 ex Entry5C @0x410412a8 */

 /* SithLoRec_415dc ex Rec_415dc @0x410415dc */

 /* SithLoEntry5C_41041634 ex Entry5C @0x41041634 */

 /* SithLoEntry5C_41042130 ex Entry5C @0x41042130 */

 /* SithLoEntry8 ex Entry8 @0x4104262c */


struct sSithLoActorCountdownSub {
u8 pad0[0xB];
    u8 countdown;
}; /* SithLoActorCountdownSub ex ActorCountdownSub @0x41042760 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiActorUpdateRec -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
}; /* SithAiActorUpdateRec ex ActorUpdateRec104 @0x41042760 */

struct sSithAiActorFlagState {
u32 flags;
}; /* SithAiActorFlagState ex ActorFlagSub184 @0x41042760 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiActorSectorState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAiActorSectorState {
u32 flags;
    u8 pad4[0x3];
    u8 moveStatus;
    u8 pad8[0x2];
    u16 idx;
    u8 padC[0x18];
    u32 pInSector; /* HANDLE of SithSectorRec* f24 */ /* retyped Wave19-W2 (was SithLoFloor42760) */
    u8 pad28[0x18];
    u8 orientAxes[0x24];
    f32 dvecX;
    f32 dvecY;
    f32 dvecZ;
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad7C[0xC];
    SithLoActorCountdownSub renderSub;
    u8 pad94[0x70];
    SithAiActorUpdateRec actorInfo;
    SithAiActorFlagState physInfo;
}; /* SithAiActorSectorState ex Actor42760 @0x41042760 */



 /* SithLoSlot554 ex Slot554 @0x41043c80 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiPlayerCtrlActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
    union { s32 i; f32 f; } focus_flags_view;
    rdVector3 velocity;
}; /* SithAiPlayerCtrlActor ex Actor @0x41044030 */

 /* SithLoCtrlObj ex CtrlObj @0x41046e3c */

 /* SithLoSlot554_410472ac ex Slot554 @0x410472ac */

 /* SithLoSubObj ex SubObj @0x410472ac */

 /* SithLoPlayerCtrl ex PlayerCtrl @0x410472ac */







 /* SithLoPlayerObjBa4 ex PlayerObjBa4 @0x41048ba4 */

struct sSithCogWpTriIndices {
u16 link_idx;
    u16 mask;
    u16 packedCogLink;
}; /* SithCogWpTriIndices ex Tri8CA0 @0x41048ca0 */

struct sSithCogWpEdgePair {
u16 source_id_word;
    u16 linkOffset;
}; /* SithCogWpEdgePair ex Pair8CA0 @0x41048ca0 */

 /* SithLoEnt8CA0 ex Ent8CA0 @0x41048ca0 */

 /* SithLoWorld8CA0 ex World8CA0 @0x41048ca0 */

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
}; /* SithCogWaypointRec ex Wp08CA0 @0x41048ca0 */

struct sSithCogStateFlags {
u8 flags_u8;
    u8 extraFlags;
}; /* SithCogStateFlags ex Flag8CA0 @0x41048ca0 */

 /* SithLoWpCtx8CA0 ex WpCtx8CA0 @0x41048ca0 */

 /* SithLoEntry8f18 ex Entry8f18 @0x41048f18 */

 /* SithLoWorld8f18 ex World8f18 @0x41048f18 */

typedef sSithCogTargetView sSithCogTargetViewAlias;
 /* SithCogTargetView ex Sub1F8_4914C @0x4104914c */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithCogTargetActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
}; /* SithCogTargetActor ex Target4914C @0x4104914c */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithCogMessageTarget -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
}; /* SithCogMessageTarget ex Obj4914C @0x4104914c */

 /* SithLoCurActorInner ex CurActorInner @0x4104914c */


struct sSithLoLinkRec {
u16 id;
    u16 mask;
    u8 cog_idx;
    u8 link_id;
}; /* SithLoLinkRec ex LinkRec @0x41049444 */


 /* SithLoCogObj ex CogObj @0x41049444 */

 /* SithLoWorldEntry ex WorldEntry @0x41049444 */

 /* SithLoWorldCtx ex WorldCtx @0x41049444 */

struct sSithCogWpCountBlock {
u8 pad0[0x10E];
    u16 count;
}; /* SithCogWpCountBlock ex WpSub0 @0x41049444 */

 /* SithLoWpCtx_41049444 ex WpCtx @0x41049444 */

 /* SithLoCogObj_41049a14 ex CogObj @0x41049a14 */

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
}; /* SithCogResetWpBlock ex WpSub0 @0x41049a14 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithLoWpCtx -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithLoWpCtx {
u32 pSub0; /* HANDLE of SithCogResetWpBlock* pSub0 */
    u8 pad4[0x10];
    u32 u8_array; /* HANDLE of u8* f14 */
    u32 portal_lists; /* HANDLE of SithCogWpEdgePair* f18 */
}; /* SithLoWpCtx ex WpCtx @0x41049a14 */

 /* SithLoSub88 ex SithThingSubFlagsView @0x41049a14 */

 /* SithLoWorldEntry_41049a14 ex WorldEntry @0x41049a14 */

 /* SithLoWorld49A14 ex World49A14 @0x41049a14 */

 /* SithLoBaseD0D8_41049a14 ex BaseD0D8 @0x41049a14 */

 /* SithLoArg9E90 ex Arg9E90 @0x41049e90 */

 /* SithLoActor9E90 ex Actor9E90 @0x41049e90 */

 /* SithLoWorld9E90 ex World9E90 @0x41049e90 */

 /* SithLoWpCtxA074 ex WpCtxA074 @0x4104a074 */

 /* SithLoWorldA074 ex WorldA074 @0x4104a074 */

 /* SithLoObjA0c4 ex ObjA0c4 @0x4104a0c4 */

 /* SithLoWpSubA0c4 ex WpSubA0c4 @0x4104a0c4 */

 /* SithLoWpCtxA0c4 ex WpCtxA0c4 @0x4104a0c4 */

 /* SithLoWorldA0c4 ex WorldA0c4 @0x4104a0c4 */

 /* SithLoWorldA248 ex WorldA248 @0x4104a248 */

 /* SithLoWpCtxA248 ex WpCtxA248 @0x4104a248 */

 /* SithLoWpCtxA4e0 ex WpCtxA4e0 @0x4104a4e0 */

 /* SithLoWorldA4e0 ex WorldA4e0 @0x4104a4e0 */

 /* SithLoWpCtxA5ac ex WpCtxA5ac @0x4104a5ac */


 /* SithLoWorldA5ac ex WorldA5ac @0x4104a5ac */

struct sSithLoTileEntry {
u16 id;
  u16 pad2;
}; /* SithLoTileEntry ex TileEntry @0x4104a878 */

struct sSithLoTileObj {
u8 pad0[6];
  u8 count;
  u8 pad7;
  SithLoTileEntry entries[1];
}; /* SithLoTileObj ex TileObj @0x4104a878 */

union sSithCollVecPadUnion {
rdVector3 v;
    u8 pad[0x40];
}; /* SithCollVecPadUnion ex Vec40U @0x4104ace8 */

struct sSithLoPhysInfo {
/* 0x00 */ s32 flags;
    /* 0x04 */ rdVector3 vel;
    /* 0x10 */ u8 pad10[0x48];
    /* 0x58 */ f32 gravityForceZ;
    /* 0x5C */ rdVector3 vel5C;
}; /* SithLoPhysInfo ex PhysInfo @0x4104ace8 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithCollMoveActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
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
    /* 0x184 */ SithLoPhysInfo phys;
}; /* SithCollMoveActor ex Actor @0x4104ace8 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithLoDrawSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithLoDrawSlot {
/* 0x00 */ u8 flags;
    /* 0x01 */ u8 popped_flag;
    /* 0x02 */ u16 to_thing_u16;
#if defined(__mips__) || defined(_MIPS_SZPTR)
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
}; /* SithLoDrawSlot ex DrawSlot @0x4104ace8 */

struct sSithLoCollEntry {
    u32 fn; /* fnptr: s32 (*)(SithCollMoveActor *, SithCollMoveActor *, SithLoDrawSlot *, s32) */
    s32 pSearchFunc;
    u8 swap;
    u8 pad[3];
}; /* SithLoCollEntry ex CollEntry @0x4104ace8 */

 /* SithLoWpCtx_4104ace8 ex WpCtx @0x4104ace8 */

 /* SithLoPlayerCtrl_4104ace8 ex PlayerCtrl @0x4104ace8 */

struct sSithCollCmdLatchItem {
u8 mode_code_u8;
    s8 bEnumerated;
    u8 pad2[2];
    u32 flags_u32;
    u8 pad8[0xC];
    f32 distance;
    u8 pad18[0x20];
}; /* SithCollCmdLatchItem ex LatchItemBB3C @0x4104bb3c */

struct sSithCollCmdLatchSlot {
SithCollCmdLatchItem items[0x20];
}; /* SithCollCmdLatchSlot ex LatchSlotBB3C @0x4104bb3c */

struct sSithCollRoItemView {
u8 pad0[0x10];
    u16 pairIdx;
}; /* SithCollRoItemView ex RoItemBB3C @0x4104bb3c */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithCollRoSlotView -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithCollRoSlotView {
u32 items[24]; /* HANDLEs of SithCollRoItemView* items[24] */
}; /* SithCollRoSlotView ex RoSlotBB3C @0x4104bb3c */

 /* SithLoWp10BB3C ex Wp10BB3C @0x4104bb3c */

 /* SithLoWpCtxBB3C ex WpCtxBB3C @0x4104bb3c */


 /* SithLoDrawSlot4BE58 ex DrawSlot4BE58 @0x4104be58 */

 /* SithLoEnt ex Ent @0x4104c11c */

 /* SithLoEnt_4104c358 ex Ent @0x4104c358 */

 /* SithLoWorld ex World @0x4104c358 */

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
}; /* SithCollHitResultSlot ex SlotC6a8 @0x4104c6a8 */

 /* SithLoWpCtxC6a8 ex WpCtxC6a8 @0x4104c6a8 */



 /* SithLoWpCtx_4104c894 ex WpCtx @0x4104c894 */


struct sSithLoLatchItem {
u8 hitType;
  s8 bEnumerated;
  s16 portalIdx;
  u32 adjoinWord;
  s32 pThingCollided;
  s32 collidedIdx;
  s32 pSurfaceCollided;
  f32 distance;
  u8 pad18[0x20];
}; /* SithLoLatchItem ex LatchItem @0x4104c894 */

struct sSithLoLatchSlot {
SithLoLatchItem items[0x20];
}; /* SithLoLatchSlot ex LatchSlot @0x4104c894 */

struct sSithLoRoSlot {
u32 items[24];
}; /* SithLoRoSlot ex RoSlot @0x4104c894 */

struct sSithCollBestSlotInfo {
u8 best_d_byte;
  u8 mode_code_u8;
  u8 pad2[0x12];
  f32 distance;
  u8 pad18[0xC];
  rdVector3 best_slot_alias_ptr_rd_vector3;
  u8 pad30[8];
}; /* SithCollBestSlotInfo ex SlotCf60 @0x4104cf60 */

 /* SithLoNodeD114 ex NodeD114 @0x4104d114 */

 /* SithLoArg0D304 ex Arg0D304 @0x4104d304 */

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
}; /* SithCollSurfaceHitArg ex Arg2D304 @0x4104d304 */

struct sSithCollDistBoundRec {
u32 flags;
    f32 velX;
    f32 velY;
    f32 velZ;
}; /* SithCollDistBoundRec ex SubD304 @0x4104d304 */


 /* SithLoActor15 ex Actor15 @0x4104d7a8 */

 /* SithLoArg0De70 ex Arg0De70 @0x4104de70 */

 /* SithLoSlotDe70 ex SlotDe70 @0x4104de70 */


 /* SithLoDrawSlot_4104eb9c ex DrawSlot @0x4104eb9c */

 /* SithLoWpCtx_4104eb9c ex WpCtx @0x4104eb9c */

 /* SithLoActor_4104ede4 ex Actor @0x4104ede4 */


 /* SithLoWpCtxF994 ex WpCtxF994 @0x4104f994 */

 /* SithLoClaimF994 ex ClaimF994 @0x4104f994 */

struct sSithCollWpBlockPad {
u8 pad0[0x40];
}; /* SithCollWpBlockPad ex Wp10F994 @0x4104f994 (restored Wave17-W3 landing: live user tex_desc_load_register via Wave17-W2 identical-to-clean migration) */


 /* SithLoSlotFBE8 ex SlotFBE8 @0x4104fbe8 */

 /* SithLoArgFBE8 ex ArgFBE8 @0x4104fbe8 */

 /* SithLoNodeFfb8 ex NodeFfb8 @0x4104ffb8 */

 /* SithLoSlot0104 ex Slot0104 @0x41050104 */

 /* SithLoSlot0258 ex Slot0258 @0x41050258 */


 /* SithLoSlot035c ex Slot035c @0x4105035c */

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
}; /* SithCollTriResultSlot ex Slot04ec @0x410504ec */

typedef SithMtx34 sSithCollNodeMtxView;
 /* SithCollNodeMtxView ex Node0700 @0x41050700 */


 /* SithLoLatchB888 ex LatchB888 @0x41050990 */

 /* SithLoActor0990 ex Actor0990 @0x41050990 */

 /* SithLoBaseD0D8_41050990 ex BaseD0D8 @0x41050990 */


struct sSithLoS8Vec3 {
s8 x;
  s8 y;
  s8 z;
}; /* SithLoS8Vec3 ex S8Vec3 @0x4105123c */

 /* SithLoWorld98 ex World98 @0x4105123c */

 /* SithLoWorldCtx_4105123c ex WorldCtx @0x4105123c */

struct sSithIntersectCountArg {
u8 pad0[2];
  u16 tri_count_packed;
  u8 pad4[4];
  u16 idx_u16;
}; /* SithIntersectCountArg ex Arg5 @0x4105123c */

 /* SithLoVec2_40 ex Vec2_40 @0x410516b4 */

struct sSithLoTriVert {
s16 c[3];
}; /* SithLoTriVert ex TriVert @0x410516b4 */

 /* SithLoWpCtx1E0C ex WpCtx1E0C @0x41051e0c */

 /* SithLoWpCtx_41052184 ex WpCtx @0x41052184 */

struct sSithLoTriEntry {
u8 pad0[8];
    u16 id_u16;
    u8 padA[0xC];
}; /* SithLoTriEntry ex TriEntry @0x41053310 */

struct sSithLoMeshHdr {
u16 flags;
    u8 pad[0x20];
    SithLoTriEntry tris[1];
}; /* SithLoMeshHdr ex MeshHdr @0x41053310 */

 /* SithLoWorld35c0 ex World35c0 @0x410535c0 */

 /* SithLoSub36e0 ex Sub36e0 @0x410536e0 */

 /* SithLoWorld36e0 ex World36e0 @0x410536e0 */

 /* SithLoWpCtx36e0 ex WpCtx36e0 @0x410536e0 */


struct sSithPathPyrElem {
u8 pad0[0xC];
    rdVector3 to_pyr_rd_vector3;
}; /* SithPathPyrElem ex Elem24 @0x41053900 */


 /* SithLoActor_41053900 ex Actor @0x41053900 */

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
}; /* SithPathPyrState ex Sub3A88 @0x41053a88 */

 /* SithLoArg3A88 ex Arg3A88 @0x41053a88 */

struct sSithPathMatPad {
u8 pad00[0x24];
    rdVector3 pos;
    u8 pad30[0x10];
}; /* SithPathMatPad ex SithWorldMat4x3Pad @0x41053d08 */

struct sSithPathRotateState {
u8 pad00[0x18];
    u8 c_memcpy_u8[0x30];
    f32 rotSpeed;
    rdVector3 path_offset_vec_x;
    s16 anchor_offset_vec_x[3];
    s16 anchor_offset_vec_x_f5_e[3];
    f32 rotProgress;
    u8 flags_u8;
}; /* SithPathRotateState ex SithPathVelState @0x41053d08 */

 /* SithLoArg0_41053d08 ex SithActorUpdateArg @0x41053d08 */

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

/* Canonical Sith AI enumerations (verified against Jones3D PC + N64 retail) */
typedef enum eSithAIMode {
    SITHAI_MODE_MOVING            = 0x01,
    SITHAI_MODE_ATTACKING         = 0x02,
    SITHAI_MODE_SEARCHING         = 0x04,
    SITHAI_MODE_TURNING           = 0x08,
    SITHAI_MODE_TOUGHSKIN         = 0x20,
    SITHAI_MODE_NOCHECKFORCLIFF   = 0x40,
    SITHAI_MODE_BLOCK             = 0x100,
    SITHAI_MODE_ACTIVE            = 0x200,
    SITHAI_MODE_TARGETVISIBLE     = 0x400,
    SITHAI_MODE_FLEEING           = 0x800,
    SITHAI_MODE_SLEEPING          = 0x1000,
    SITHAI_MODE_DISABLED          = 0x2000,
    SITHAI_MODE_CIRCLESTRAFING    = 0x4000,
    SITHAI_MODE_WANTALLEVENTS     = 0x10000,
    SITHAI_MODE_LOSTSIGHTOFGOAL   = 0x20000,
    SITHAI_MODE_INSTINCTUSEWPNTS  = 0x40000,
    SITHAI_MODE_CHASE_GOAL        = 0x80000,
    SITHAI_MODE_WALLCRAWLING      = 0x200000,
    SITHAI_MODE_HUNTING           = 0x800000,
    SITHAI_MODE_NOCHASING         = 0x2000000,
    SITHAI_MODE_TRAVERSEWPNTS     = 0x4000000,
    SITHAI_MODE_ARMOREDSKIN       = 0x8000000,
    SITHAI_MODE_FLEEINGTOWAYPOINT = 0x10000000
} SithAIMode;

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
