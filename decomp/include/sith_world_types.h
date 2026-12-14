#ifndef IJIM_SITH_WORLD_TYPES_H
#define IJIM_SITH_WORLD_TYPES_H

#include "sith_types.h"
#include "f5_ovl_types.h"

/* Additive Sith-hi overlay types (0x41054000..0x41087400): local padded
 * structs from matched standalone_c bodies, verbatim layouts (offsets
 * preserved by exact-object byte verification), deduplicated by body. */

typedef struct SithWorldRenderDstNode SithWorldRenderDstNode;
typedef struct SithWorldRenderSlotObj SithWorldRenderSlotObj;
typedef struct sSithPathMoveState SithPathMoveState;
typedef struct sSithPathVelState SithPathVelState;
typedef struct sSithPathMoveToFrameState SithPathMoveToFrameState;
typedef struct sSithPathFrameEntry SithPathFrameEntry;
typedef struct sSithPathFrameTable SithPathFrameTable;
typedef struct sSithPathFrameHolder SithPathFrameHolder;
typedef struct SithPhysicsMoveState SithPhysicsMoveState;
typedef union SithPhysicsUpdateFlags SithPhysicsUpdateFlags;
typedef struct SithPhysicsAttachObj SithPhysicsAttachObj;
typedef struct sSurfObj SurfObj;
typedef struct sPhysBlock PhysBlock;
typedef struct sActor Actor;
/* wave19_w1 co-include dedup: Vec3s typedef suppressed when ui/rs3d included first
 * (their guarded copies already typedef Vec3s; identical s16x3 layout). */
#if !defined(IJIM_F5_OVL_UI_TYPES_H) && !defined(IJIM_F5_OVL_RS3D_TYPES_H)
typedef struct sVec3s Vec3s;
#endif
typedef struct sSithAttachedSurfaceCell SithAttachedSurfaceCell;
typedef struct sMtx4f Mtx4f;
typedef struct sSectorInfo SectorInfo;
typedef struct sSithCollisionHitSlot SithCollisionHitSlot;
typedef struct ActorSlot ActorSlot;
typedef struct sSithPlayerClimbMoveState SithPlayerClimbMoveState;
typedef struct sSithPuppetTrackTable SithPuppetTrackTable;
typedef struct sSithCollisionTargetThing SithCollisionTargetThing;
typedef struct sSithMountWallSlot Ovl04MountWallSlot;
typedef struct sSithPlayerProbeVecBlock SithPlayerProbeVecBlock;
typedef struct sSithPlayerCollSurfNode SithPlayerCollSurfNode;
typedef struct sDrawSlot DrawSlot;
typedef struct sObjSub ObjSub;
typedef struct sHitObj HitObj;
typedef struct sHitRec HitRec;
typedef struct sSithPlayerProbeNode SithPlayerProbeNode;
typedef struct sWorldObj WorldObj;
typedef struct sWorld World;
typedef struct sSithActorUpdateArg SithActorUpdateArg;
typedef struct SithPuppetTrackTable SithClimbMountTable;
typedef struct sSithPuppetEventItem SithPuppetEventItem;
typedef struct sSithPuppetEventTable SithPuppetEventTable;
typedef struct sSithPuppetSectorFlags SithPuppetSectorFlags;
typedef struct sSithPuppetCtrlSub SithPuppetCtrlSub;
typedef struct sSithClimbPuppetSlot SubSlot;
typedef struct sSithClimbPuppetSlotTable SubSlotTable;
typedef struct sMultiSub MultiSub;
typedef struct sMultiObj MultiObj;
typedef struct AnimTbl AnimTbl;
typedef struct AnimSlot AnimSlot;
typedef struct Actor SithGeneralMoveActor;
typedef struct SurfEntry SurfEntry;
#ifndef IJIM_F5_OVL_UI_TYPES_H /* wave19_w1: ui-first already defined struct F5Mtx4x4Buf + typedef */
typedef struct F5Mtx4x4Buf F5Mtx4x4Buf;
#endif
typedef struct SithPlayerMotionSub SithPlayerMotionSub;
typedef struct SithPlayerTurnThrustSub SithPlayerTurnThrustSub;
typedef struct WaterSurfVecS16 WaterSurfVecS16;
typedef struct sActorDef ActorDef;
typedef struct ActorObj ActorObj;
typedef struct AiInfo AiInfo;
typedef struct TargetChainNode TargetChainNode;
typedef struct SithClimbMountSlot SithClimbMountSlot;
typedef struct SithClimbMountPuppet SithClimbMountPuppet;
typedef struct SithClimbMountActor SithClimbMountActor;
typedef struct sSithDriveThrustStepState SithDriveThrustStepState;
typedef struct sSithFaceBboxCenter SithFaceBboxCenter;
typedef struct sTriNorm TriNorm;
typedef struct SithThingFlagsView SithThingFlagsView;
typedef struct SithPuppetPlayKeySlotView SithPuppetPlayKeySlotView;
typedef struct SithThingDirXView SithThingDirXView;
typedef struct SithThingDirYView SithThingDirYView;
typedef struct SithThingDirZView SithThingDirZView;
typedef struct SithThingIdView SithThingIdView;
typedef struct SithThingCmdTargetView SithThingCmdTargetView;
typedef struct SithThingCmdParamView SithThingCmdParamView;
typedef struct SithSlotOwnerPtrView SithSlotOwnerPtrView;
typedef struct SithSlotActionDistView SithSlotActionDistView;
typedef struct SithHitSurfacePtrView SithHitSurfacePtrView;
typedef struct SithDisplayHeightView SithDisplayHeightView;
typedef struct SithSurfaceTypeView SithSurfaceTypeView;
typedef struct SithThingPosZView SithThingPosZView;
typedef struct SithThingPosXView SithThingPosXView;
typedef struct SithThingPosYView SithThingPosYView;
typedef struct SithThingRightXView SithThingRightXView;
typedef struct SithThingRightYView SithThingRightYView;
typedef struct SithThingRightZView SithThingRightZView;
typedef struct SithThingLookXView SithThingLookXView;
typedef struct SithThingLookYView SithThingLookYView;
typedef struct SithThingLookZView SithThingLookZView;
typedef struct sSithFloorClearanceVec3s SithFloorClearanceVec3s;
typedef struct sSithFloorClearanceFlags SithFloorClearanceFlags;
typedef struct sSithClimbActor SithClimbActor;
typedef struct sChainNode ChainNode;
typedef struct sSithClimbShimmyState SithClimbShimmyState;
typedef struct sSithClimbChainItem SithClimbChainItem;
typedef struct sItemWrap ItemWrap;
typedef struct sSithClimbShimmyPadSample SithClimbShimmyPadSample;
/* wave19_w1: AnimTrack typedef deleted (zero users store+repo; ui-side
   AnimTrack=RdPuppetTrack is canon; struct sAnimTrack tag unaffected). */
typedef struct sAnimSys AnimSys;
typedef struct sGain5 Gain5;
typedef struct sGainSlot GainSlot;
typedef union sSithPuppetFlagWord SithPuppetFlagWord;
typedef struct sSithPuppetMoveAnimSys SithPuppetMoveAnimSys;
typedef struct sActorInfo ActorInfo;
typedef struct sSithPuppetActivateSlot SithPuppetActivateSlot;
typedef struct sSithPuppetActivatePool SithPuppetActivatePool;
typedef struct sSithPuppetActorFlagRec SithPuppetActorFlagRec;
typedef struct sSithPuppetCommitSlotA SithPuppetCommitSlotA;
typedef struct sSithPuppetCommitPoolA SithPuppetCommitPoolA;
typedef struct sEvSlotRes EvSlotRes;
typedef struct sSithPuppetCommitSlotB SithPuppetCommitSlotB;
typedef struct sSithPuppetCommitPoolB SithPuppetCommitPoolB;
typedef struct sSlotData SlotData;
typedef struct sSithPuppetSynchTrackSet SithPuppetSynchTrackSet;
typedef struct sSithPuppetLocalVelState SithPuppetLocalVelState;
typedef struct Node Node;
typedef struct sScaleCtx ScaleCtx;
typedef struct sSithWorldRenderModeSub SithWorldRenderModeSub;
typedef struct sSithWorldRenderFlagsSub SithWorldRenderFlagsSub;
typedef struct sVec4 Vec4;
typedef struct sMatBase MatBase;
typedef struct sSithWorldMat4x3Pad SithWorldMat4x3Pad;
typedef struct sSithSectorPropHeader SithSectorPropHeader;
typedef struct sSithSectorLightItem SithSectorLightItem;
typedef struct sModelInfo ModelInfo;
typedef sDrawRef DrawRef;
typedef struct sSithVisSweepSector SithVisSweepSector;
typedef struct sSithVisSweepCtx SithVisSweepCtx;
typedef sPropInst PropInst;
typedef struct sSithVisSweepProp SithVisSweepProp;
typedef struct sSithVisSweepMeshMgr SithVisSweepMeshMgr;
typedef struct sSithCameraMotionWorld SithCameraMotionWorld;
typedef struct sSithSpriteTintPulseSub SithSpriteTintPulseSub;
typedef struct sSithSpriteTintAgeSub SithSpriteTintAgeSub;
typedef struct sSithSpriteTintPulseState SithSpriteTintPulseState;
typedef struct sSithSpriteTintWorld SithSpriteTintWorld;
typedef struct sSithActorDistanceFadeState SithActorDistanceFadeState;
typedef struct sSithThingInterpVec SithThingInterpVec;
typedef struct sSithAnimMoveSeqElem SithAnimMoveSeqElem;
typedef struct sSithAnimMoveSeqArg SithAnimMoveSeqArg;
typedef struct sSithWorldSlotLinkTable SithWorldSlotLinkTable;
typedef struct sActorB ActorB;
typedef struct sSlotEntry SlotEntry_SithWorld; /* wave19_w1: renamed from SlotEntry (ui SlotEntry canon) */
typedef struct sSlotTable SlotTable;
typedef struct sSithSlotField6Entry SithSlotField6Entry;
typedef struct sSithSlotField6Table SithSlotField6Table;
typedef struct sSithSlotFieldCEntry SithSlotFieldCEntry;
typedef struct sSithSlotFieldCTable SithSlotFieldCTable;
typedef struct sSithSlotFlagBit0Entry SithSlotFlagBit0Entry;
typedef struct sSithSlotFlagBit0Table SithSlotFlagBit0Table;
typedef struct sSurface Surface;
typedef struct sSithWeaponActorSub SithWeaponActorSub;
typedef struct SithWeaponUpdateSub SithWeaponUpdateSub;
typedef struct SithWeaponImpactSub SithWeaponImpactSub;
typedef struct SithCollisionTargetThing SithWeaponImpactTarget;
typedef struct sSithWorldVecPad SithWorldVecPad;
typedef struct SithWeaponImpactInfo SithWeaponImpactInfo;
typedef struct sSithWeaponSurfCollisionState SithWeaponSurfCollisionState;
typedef struct sSithWeaponExplosionMatPad SithWeaponExplosionMatPad;
typedef struct SithHolsterSlotDesc SithHolsterSlotDesc;
typedef struct SithAiTargetPosSub SithAiTargetPosSub;
typedef struct SithWhipAimTrackSlot SithWhipAimTrackSlot;
typedef struct sSithWhipSwingThing SithWhipSwingThing;
typedef struct sSithActorPosView SithActorPosView;
typedef struct sSithActiveChainNodeRec SithActiveChainNodeRec;
typedef struct sSithActiveChainNodeTable SithActiveChainNodeTable;
typedef struct SithSwimBubbleState SithSwimBubbleState;
typedef struct SithAttachedFxSub SithAttachedFxSub;
typedef struct sVec3s SithRaftRippleVec3s; /* wave19_w1: was struct Vec3s stray tag */
typedef struct SithFxSectorSub SithFxSectorSub;
typedef struct OptionsTexMatEntry OptionsTexMatEntry;
typedef SithThing SithThingHandleAlias;
typedef struct sSithTemplateSpawnWorld SithTemplateSpawnWorld;
typedef struct SithMeshSwapPoolEntry SithMeshSwapPoolEntry;
typedef struct SithMeshSwapRec SithMeshSwapRec;
typedef struct SithMeshSwapModelHdr SithMeshSwapModelHdr;
typedef struct SithMeshSwapNode SithMeshSwapNode;
typedef struct SithMeshSwapMgrSlot SithMeshSwapMgrSlot;
typedef struct SithMeshSwapMgr SithMeshSwapMgr;
typedef struct sSithSlotEntryTail SithSlotEntryTail;
typedef struct sSithJeepWheelContactNorm SithJeepWheelContactNorm;
typedef struct sSlotNode SlotNode;
typedef struct sOutArg1 OutArg1;
typedef struct sCorner Corner;
typedef struct sSithJeepWheelsArg SithJeepWheelsArg;
typedef struct sCornerRec CornerRec;
typedef struct sJointCtx JointCtx;
typedef struct sBodyVel BodyVel;
typedef struct sSithJeepWheelCoeff SithJeepWheelCoeff;
typedef struct sSithJeepPhysicsBlock SithJeepPhysicsBlock;
typedef struct sSithJeepWheelIdList SithJeepWheelIdList;
typedef struct sSithExhaustFxVelState SithExhaustFxVelState;
typedef struct sSithMineCarPartsList SithMineCarPartsList;
typedef struct sSithMineCarUserCfg SithMineCarUserCfg;
typedef struct sVehicleCfg VehicleCfg;
typedef struct sSithJeepFxWheelElem SithJeepFxWheelElem;
typedef struct sPhysCtx PhysCtx;
typedef struct sSithMineCarPhysState SithMineCarPhysState;
typedef struct sSithMineCarSpeedCfg SithMineCarSpeedCfg;
typedef struct sEntityCfg EntityCfg;
typedef struct sSolverResult SolverResult;
typedef struct sActorSub ActorSub;
typedef struct sSithMineCarTrackActorDef SithMineCarTrackActorDef;
typedef struct sActorAux ActorAux;
typedef struct sArg5Solver Arg5Solver;
typedef struct sSithMineCarFxState SithMineCarFxState;
typedef struct sSithMineCarFxVehicleCfg SithMineCarFxVehicleCfg;
typedef struct sSithMineCarFxPhysState SithMineCarFxPhysState;
typedef struct sSndCtx SndCtx;
typedef struct sSithWaterSurfaceHit SithWaterSurfaceHit;
typedef struct sSithWaterHitFlags SithWaterHitFlags;
typedef struct sSithWaterSlotFlags SithWaterSlotFlags;
typedef struct sVec3x4Pad Vec3x4Pad;
typedef struct sS32x4Pad S32x4Pad;
typedef struct sTriTbl TriTbl;
typedef struct sSithRaftWallProbeResult SithRaftWallProbeResult;
typedef struct sProbeRes ProbeRes;
typedef struct sSithVehiclePuppetPhysState SithVehiclePuppetPhysState;
typedef struct sSithVehicleBoardActor SithVehicleBoardActor;
typedef struct sSithVehicleDirCheckActor SithVehicleDirCheckActor;
typedef struct sSlotSurf SlotSurf;
typedef struct sSithVehicleExitMtxPad SithVehicleExitMtxPad;
typedef struct sSithVehicleExitHeightSub SithVehicleExitHeightSub;
typedef struct SithVehicleExitActor SithVehicleExitActor;
typedef struct HangState HangState;
typedef struct sMat3x3Pad Mat3x3Pad;
typedef struct sSithMineCarAuxState SubAux;
typedef struct sSithMineCarPlayerMoveSub SithMineCarPlayerMoveSub;
typedef struct sMoveCtrl MoveCtrl;
typedef struct sSndTbl SndTbl;
typedef struct SndRec SithSoundPlayRec;
typedef struct NodeHdr NodeHdr;
typedef struct NodeObj NodeObj;

struct sSithPathMoveState {
    f32 aFrames;
    f32 deltaPos[3];
    f32 time_remaining;
    f32 move_dist;
    u8 pad18[0x50];
    u8 flags_u8;
    u8 count_u8;
};

struct sSithPathVelState {
    s32 to_pos_s32;
    u8 pad4[0x10];
    f32 move_vel;
    u8 pad18[0x50];
    u8 move_flags;
    u8 path_active;
    u8 pad6A[3];
    s8 prev_frame;
    s8 cur_frame;
    s8 to_pos_s8;
};

struct sSithPathMoveToFrameState {
    s32 aFrames;
    u8 pad4[0x10];
    s32 move_speed_word;
    SithThingOrient startOrient; /* 0x18 (+0x19C); dvec @ 0x3C overwritten with deltaPos */
    f32 invMoveSpeed;            /* 0x48 */
    rdVector3 rotDir;            /* 0x4C */
    s16 targetPosQ10[3];         /* 0x58 */
    u8 pad5E[6];                 /* 0x5E */
    s32 elapsedTime;             /* 0x64 */
    u8 path_move_state;          /* 0x68 */
    u8 path_active;              /* 0x69 */
    u8 pad6A[3];                 /* 0x6A */
    s8 prev_frame;               /* 0x6D */
    s8 path_move_state_f6_e;
    s8 frame_index;
};

struct sSithPathFrameEntry {
    f32 x, y, z;
    f32 pyr[3];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithPathFrameTable -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithPathFrameTable {
    u32 ptr; /* HANDLE of SithPathFrameEntry* ptr */
    u8 pad4[0x66];
    u8 sizeFrames;
    s8 curFrame;
    s8 numFrames;
};

struct sSithPathFrameHolder {
    u8 pad0[0x184];
    SithPathFrameTable entry4870_ptr;
};

struct SithPhysicsMoveState {
    u32 phys_flags;
    f32 velX;
    f32 velY;
    f32 velZ;
    u8 pad10[0xC];
    f32 physics_x;
    f32 physics_y;
    f32 thrust_z;
    u8 pad28[0x30];
    f32 gravAccel;
    f32 physics_y_f5_c;
    f32 physics_z;
    f32 delta_vel_z;
};

union SithPhysicsUpdateFlags {
    u32 w;
    u16 h;
};





/* WAVE24-W1 HANDLE (design A): pointer fields of SithPhysicsAttachObj -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithPhysicsAttachObj {
    u8 pad0[0x24];
    u32 floor552_a8_ptr; /* HANDLE of SithFloorThrustSurface* f24 */
    u8 pad28[0x18];
    u8 util_5_u8[0x144];
    SithPhysicsInfo sith_physics_info_sith_physics_info; /* was Sub552A8_410552a8 @0x184 */
};

struct sSurfObj {
  union 
  {
    u32 flags;
    u16 flags16;
  } u;
  u8 pad04[0x26];
  s16 thrustX;
  s16 thrustY;
  s16 thrustZ;
};

struct sPhysBlock {
  u32 flags;
  rdVector3 vel;
  rdVector3 ang_vel;
  rdVector3 accel;
  u8 pad28[4];
  f32 rotThrustY;
  u8 pad30[4];
  f32 mass;
  u8 pad38[8];
  f32 drag;
  f32 drag2;
  f32 max_ang;
  u8 pad4c[4];
  f32 orientSpeed;
  u8 pad54[8];
  rdVector3 disp;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sActor {
  u8 pad00[4];
  u8 type;
  u8 pad05[2];
  u8 state7;
  u8 pad08[0x1c];
  u32 surf; /* HANDLE of SurfObj* surf */
  u8 pad28[0x18];
  f32 rvecX;
  f32 lvecX;
  f32 uvecX;
  f32 rvecY;
  f32 lvecY;
  f32 uvecY;
  f32 rvecZ;
  f32 lvecZ;
  f32 uvecZ;
  u8 pad64[0x7c];
  u32 pPuppetState; /* HANDLE of s8* obj_e0 */
  u8 pade4[0x20];
  u32 thingInfoFlags;
  u8 pad108[0x7c];
  PhysBlock phys;
};

#ifndef IJIM_F5_OVL_RS3D_TYPES_H /* wave19_w1: rs3d-first already defined struct sVec3s */
struct sVec3s {
    s16 x, y, z;
};
#endif

struct sSithAttachedSurfaceCell {
    u16 flagsLo;
    u16 flagsHi;
    u16 flags_u16;
    u16 surfData;
};

struct sMtx4f {
    f32 m[16]; 
};

struct sSectorInfo {
    u16 flags;
    u8 pad02[0x28];
    s16 nrm_x;
    s16 nrm_y;
    s16 nrm_z; 
};






struct sSithCollisionHitSlot {
    u8 flags_u8;
    u8 pad1[3];
    u16 idx_u16;
    u8 pad6[0xE];
    f32 hitDist;
};

struct ActorSlot {
  u32 flags;
  u8 kind;
  u8 pad[0x1F7];
};

struct sSithPlayerClimbMoveState {
    u8 pad0[4];
    f32 x;
    f32 y;
    f32 z;
    u8 pad10[4];
    f32 angVelY;
};



struct sSithPuppetTrackTable {
    SithPuppetAnimTrack items[1];
};


struct sSithCollisionTargetThing {
    u8 pad0[4];
    u8 thing_type_u8;
};

struct sSithMountWallSlot {
    u8 flags_u8;
};

struct sSithPlayerProbeVecBlock {
    rdVector3 a[2];
    rdVector3 b;
    u8 pad24[0x1C];
};


struct sSithPlayerCollSurfNode {
    s32 flags;    /* was f0: SithSurfRec.flags@0 anchor (SearchForCollision assigns DrawSlot.f10 to SithSurfRec*) */
    u16 norm_idx; /* was f4: SithSurfRec.norm_idx@4 anchor (verts_08 index &0x3FFF) */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sDrawSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sDrawSlot {
    u8 slot_flags_byte_a;
    u8 pad1[7];
    u32 hit_actor; /* HANDLE of s32* f8 */
    u8 padC[4];
    u32 node10_ptr; /* HANDLE of SithPlayerCollSurfNode* f10 */
    f32 distance;
    f32 hit_pos_x;
    f32 hit_pos_y;
    f32 hit_pos_z;
    f32 hitNormX;
    f32 hitNormY;
    f32 hitNormZ;
    u32 surf_flags;
};




struct sObjSub {
    u16 modelFlags;
    u16 model_id;
};



struct sHitObj {
    u32 flags;
};


/* WAVE24-W1 HANDLE (design A): pointer fields of sHitRec -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sHitRec {
    u8 kind;
    u8 pad01[0xB];
    s32 sectorId;
    u32 surf; /* HANDLE of SithSurfRec* surf */
    f32 dist;
    u8 pad18[0xC];
    F5Vec3f normal;
    u32 surf_flags;
};


struct sSithPlayerProbeNode {
    u8 pad00[0x08];
};


struct sWorldObj {
    u8 pad00[0x1FC];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sWorld -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sWorld {
    u8 pad00[0x14];
    u32 things; /* HANDLE of WorldObj* f14 */
};

struct sSithActorUpdateArg {
    u32 flags;
    u8 type;
    u8 pad05[0x02];
    u8 moveStatus;
    u8 pad08[0x1C];
    s32 inSector;
    u8 pad28[0x1C];
    f32 fwdX;
    u8 pad48[0x08];
    f32 fwdY;
    u8 pad54[0x1C];
    rdVector3 pos;
    u8 pad7C[0x38];
    u16 movesize;
    u8 padB6[0x06];
    u16 attachFlags;
    u8 padBE[0x02];
    union {
        s32 w;
        u16 h[2];
    } surfIdx;
    u8 padC4[0x40];
    u32 actorFlags;
};









struct SithPuppetTrackTable { SithPuppetAnimTrack items[1]; };



struct sSithPuppetEventTable {
    u8 hdr[0x64];
    sSithPuppetEventItem items[1];
};

struct sSithPuppetSectorFlags {
    u32 sector_flags_u32;
};

struct sSithPuppetCtrlSub {
    u8 pad0;
    s8 moveMode;
};


struct sSithClimbPuppetSlot {
    s32 id_s32;
    u8 pad04[0x58];
    s32 anim_key_ptr;
    u8 pad60[0x04];
};

struct sSithClimbPuppetSlotTable {
    u8 pad00[0x04];
    SubSlot slots[4];
};



/* WAVE24-W1 HANDLE (design A): pointer fields of sMultiObj -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sMultiObj {
    s32 anim_flags;
    u8 pad04[0x58];
    u32 puppet_sub; /* HANDLE of sMultiSub* f5C */
};

struct AnimTbl {
  s32 a[8];
  s32 pad[8];
};

struct AnimSlot {
  s32 active;
  u8 pad04[0x58];
  s32 animId;
  s32 pfCallback;
};





/* WAVE24-W1 HANDLE (design A): pointer fields of Actor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct Actor {
  s32 flags;
  u8 type;
  u8 subType;
  u8 controlType;
  u8 state;
  u8 pad08[0x38];
  f32 rightX;
  f32 fwdX;
  f32 upX;
  f32 rightY;
  f32 fwdY;
  f32 upY;
  f32 rightZ;
  f32 fwdZ;
  u8 pad60[0x2C];
  u32 animCtx; /* HANDLE of u8* animCtx */
  u8 pad90[0x2C];
  u16 attachFlags;
  u16 surfDistScaled;
  u32 attachSurfIdx;
  u8 padC4[0x1C];
  u32 pPuppetState; /* HANDLE of s8* fE0 */
  u8 padE4[0x20];
  SithThingFlags2Sub thingInfo;
  u8 pad120[0x34];
  u8 bForceMovePlay;
  s8 bControlsDisabled;
  u8 pad156[0x2E];
  SithPhysicsInfo phys; /* was PhysInfo @0x184 */
  u8 pad1AC[0x40];
  u8 pathMoveFlags;
  u8 pad1ED[0x0F];
};

struct SurfEntry {
  s32 flags;
  u16 normIdx;
  u16 surfData;
};


/* WAVE24-W1 HANDLE (design A): pointer fields of World -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct World {
  u8 pad00[0x14];
  u32 actors; /* HANDLE of SithGeneralMoveActor* actors */
};


#ifndef IJIM_F5_OVL_UI_TYPES_H /* wave19_w1: ui-first F5Mtx4x4Buf def wins in co-include */
struct F5Mtx4x4Buf {
    s32 d[16];
};
#endif

struct SithPlayerMotionSub {
    s32 motionFlags;
    rdVector3 velocity;
    f32 zero_flt;
    f32 turn_rate_deg;
    f32 angVelZ;
    f32 thrustX;
    f32 thrustY;
    f32 sec_delta_time_flt;
};




struct SithPlayerTurnThrustSub {
    u8 pad0[0x18];
    f32 maxRotVelocity;
};

struct WaterSurfVecS16 { s16 x; s16 y; s16 z; };



struct sActorDef {
  u16 modelFlags;
  u16 id;
};


/* WAVE24-W1 HANDLE (design A): pointer fields of ActorObj -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct ActorObj {
  s32 flags;
  u8 pad04[3];
  s8 moveStatus;
  u8 pad08;
  u8 entityKind;
  u8 pad0A[0x1A];
  s32 room;
  u8 pad28[0xC];
  u32 child; /* HANDLE of SithThing* child */
  u8 pad38[0x8];
  f32 rvecX;
  f32 lvecX;
  f32 uvecX;
  f32 rvecY;
  f32 lvecY;
  f32 uvecY;
  f32 rvecZ;
  f32 lvecZ;
  u8 pad60[0x10];
  f32 px;
  f32 py;
  f32 pz;
  u8 pad7C[0xC];
  u32 modelDef; /* HANDLE of ActorDef* def */
  u8 pad8C[4];
  u8 kind;
  u8 pad91[0xE];
  u8 alpha;
  u8 padA0[0x14];
  u16 radius;
  u8 padB6[0x3E];
  f32 swapRefVal;
  u8 padF8[0xC];
  s32 actorFlags;
  f32 health;
  u8 pad10C[0x49];
  s8 bControlsDisabled;
};



/* WAVE24-W1 HANDLE (design A): pointer fields of AiInfo -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct AiInfo {
    /* 0x000 */ u8 pad00[0x08];
    /* 0x008 */ u32 flags;
    /* 0x00C */ u8 pad0C[0x1DC];
    /* 0x1E8 */ u32 target; /* HANDLE of struct SithThing* target */
    /* 0x1EC */ u8 pad1EC[0x120];
    /* 0x30C */ u32 count_u32;
};



/* WAVE24-W1 HANDLE (design A): pointer fields of TargetChainNode -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct TargetChainNode {
    /* 0x00 */ s32 distSq;
    /* 0x04 */ u32 actor; /* HANDLE of SithThing* actor */
    /* 0x08 */ s8 prev;
    /* 0x09 */ s8 next;
    /* 0x0A */ u8 pad0A[2];
};



/* WAVE24-W1 HANDLE (design A): pointer fields of SithClimbMountSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithClimbMountSlot {
    u32 flags_u32;
    u8 pad4[0x10];
    f32 cur_time;
    u8 pad18[0x44];
    u32 ovl63_sub5_c_ptr; /* HANDLE of SithClimbMountSlotSub* f5C */
    s32 pfCallback;
};

struct SithClimbMountPuppet {
    u8 pad0[4];
    SithClimbMountSlot slots[4];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithClimbMountActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithClimbMountActor {
    u8 pad0[7];
    s8 moveStatus;
    u8 pad8[0x68];
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 forceMoveStartX;
    f32 forceMoveStartY;
    f32 forceMoveStartZ;
    u8 pad88[4];
    u32 stop_key_u32; /* HANDLE of SithClimbMountPuppet* f8C */
    u8 pad90[0x24];
    s16 movesize;
    u8 padB6[0x106];
    f32 physHeight;
};

struct sSithDriveThrustStepState {
    u8 pad0[0x10];
    f32 extraSpeed;
    f32 maxThrust;
};







struct sSithFaceBboxCenter {
    f32 x;
    f32 y;
    f32 z;
    f32 max_z;
};


struct sTriNorm {
  s16 n[3];
};

struct SithThingFlagsView {
  u8 _pad[260];
  u32 flags_u32;
};

struct SithPuppetPlayKeySlotView {
  u8 _pad[140];
  u32 play_key_u32;
};

struct SithThingDirXView {
  u8 _pad[68];
  f32 actor_dir_vec_x;
};

struct SithThingDirYView {
  u8 _pad[80];
  f32 actor_dir_vec_y;
};

struct SithThingDirZView {
  u8 _pad[92];
  f32 actor_dir_vec_z;
};

struct SithThingIdView {
  u8 _pad[188];
  u16 id_u16;
};

struct SithThingCmdTargetView {
  u8 _pad[36];
  u32 cmd_submit_u32;
};

struct SithThingCmdParamView {
  u8 _pad[180];
  u16 cmd_submit_u16;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithSlotOwnerPtrView -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithSlotOwnerPtrView {
  u8 _pad[8];
  u32 other_thing; /* HANDLE of u8* fld */
};

struct SithSlotActionDistView {
  u8 _pad[20];
  f32 hitDist;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithHitSurfacePtrView -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithHitSurfacePtrView {
  u8 _pad[136];
  u32 model_aux; /* HANDLE of u8* fld */
};

struct SithDisplayHeightView {
  u8 _pad[10];
  s16 height;
};

struct SithSurfaceTypeView {
  u8 _pad[2];
  u16 flags_u16;
};

struct SithThingPosZView {
  u8 _pad[120];
  f32 sp_a_z;
};

struct SithThingPosXView {
  u8 _pad[112];
  f32 sp_a_x;
};

struct SithThingPosYView {
  u8 _pad[116];
  f32 sp_a_y;
};

struct SithThingRightXView {
  u8 _pad[64];
  f32 actor_dir_vec_x;
};

struct SithThingRightYView {
  u8 _pad[76];
  f32 actor_dir_vec_y;
};

struct SithThingRightZView {
  u8 _pad[88];
  f32 actor_dir_vec_z;
};

struct SithThingLookXView {
  u8 _pad[72];
  f32 def_plane_nrm_x_x;
};

struct SithThingLookYView {
  u8 _pad[84];
  f32 def_plane_nrm_x_y;
};

struct SithThingLookZView {
  u8 _pad[96];
  f32 def_plane_nrm_x_z;
};

struct sSithFloorClearanceVec3s { s16 x, y, z; };

struct sSithFloorClearanceFlags { u8 pad0[2]; u16 flags_u16; };




/* WAVE24-W1 HANDLE (design A): pointer fields of sChainNode -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sChainNode {
    f32 dist2;
    u32 actor; /* HANDLE of sSithClimbActor* actor */
    s8 prev;
    s8 next;
    s8 chain_prev;
    s8 chain_next;
};





struct sItemWrap {
  u8 pad0[0x4];
  sSithClimbChainItem items[1];
};

struct sSithClimbShimmyPadSample {
    s8 buttonsHi;
    s8 buttonsLo;
    s8 axis_x;
    s8 axis_y;
};








struct sAnimSys {
  u32 pad00;
  sAnimTrack tracks[4];
};

struct sGain5 {
  f32 v[5];
};

struct sGainSlot {
  Gain5 g;
  u8 pad[0x2C];
};

union sSithPuppetFlagWord {
    u32 w;
    struct {
        u16 hi;
        u16 lo;
    } h;
};



struct sSithPuppetMoveAnimSys {
    u32 pad00;
    RdPuppetTrack tracks[4];
};

struct sActorInfo {
    s8 armedMode;
    s8 moveMode;
    s8 trackIdx;
    s8 submode;
};




struct sSithPuppetActivatePool {
    s32 bPaused;
    sSithPuppetActivateSlot slots[4];
};

struct sSithPuppetActorFlagRec {
    u8 pad0[0xC];
    s32 flags_s32;
};



struct sSithPuppetCommitPoolA {
    s32 bPaused;
    sSithPuppetCommitSlotA slots[4];
};

struct sEvSlotRes {
    s16 anim_track_idx;
    u8 key_flags;
    u8 priority_packed;
};



struct sSithPuppetCommitPoolB {
    s32 bPaused;
    sSithPuppetCommitSlotB slots[4];
};


typedef SithWpNorm sSlotData;




struct sSithPuppetSynchTrackSet {
    u32 bPaused;
    RdPuppetTrack items[5];
};



struct sSithPuppetLocalVelState {
  s32 flags_s32;
  f32 velX;
  f32 velY;
  f32 vel_z;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of Node -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct Node {
    u32 next; /* HANDLE of struct Node* next */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sScaleCtx -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sScaleCtx {
    u32 nodeListHead; /* HANDLE of Node* head */
    u32 glow_node_head; /* HANDLE of SithWorldRenderDstNode* f4 */
};

struct sSithWorldRenderModeSub {
    u8 pad0[0x23A];
    u8 mode_code_u8;
};

struct sSithWorldRenderFlagsSub {
    u8 pad0[0x230];
    s32 flags_s32;
};

struct sVec4 {
    f32 x, y, z, w;
};

typedef WorldCellEntry sMatBase;


struct sSithWorldMat4x3Pad {
    u8 pad0[0x10];
    u8 sub_mat[0x14];
    F5Vec3f pos;
};













/* WAVE24-W1 HANDLE (design A): pointer fields of sSithVisSweepSector -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithVisSweepSector {
    u8 pad0[0x36];
    u16 packed_props;
    u32 actors; /* HANDLE of SithSectorActorNode* actors */
    u8 pad3C[4];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithVisSweepCtx -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithVisSweepCtx {
    u32 s_arg0_sub0_ptr; /* HANDLE of sSithSectorPropHeader* f0 */
    u8 pad4[0xC];
    u32 sectors; /* HANDLE of SithVisSweepSector* sectors */
    u8 pad14[0x54];
    u32 s_sub68_item_array; /* HANDLE of sSithSectorLightItem* f68 */
    u8 pad6C[8];
    u16 sector_indices[0x924];
    u32 sector_vis_mask[1];
};



/* WAVE24-W1 HANDLE (design A): pointer fields of sSithVisSweepProp -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithVisSweepProp {
    F5Vec3f rot;
    F5Vec3f pos;
    struct {
        u32 info; /* HANDLE of sModelInfo* info */
        u8 pad4[4];
        u8 flags;
        u8 pad9;
        u8 visible;
        u8 padB[0x11];
        u32 inst; /* HANDLE of sPropInst* inst */
    } draw;
    u8 pad38[4];
};

struct sSithVisSweepMeshMgr {
    u8 pad0[0x10];
    u32 util_3_u8; /* HANDLE of u8 (*)[0x30] */
};

struct sSithCameraMotionWorld {
    u8 pad[0xDDA];
    u16 mesh_count_u16;
};


struct sSithSpriteTintPulseSub {
    u8 pad0[1];
    u8 mode_code_u8;
    u8 pad2[5];
    u8 alpha_byte;
    f32 pos_x;
    f32 height;
};


struct sSithSpriteTintAgeSub {
    u8 pad0[0xB0];
    f32 ageSec;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSpriteTintPulseState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithSpriteTintPulseState {
    u32 pOwnerThing; /* HANDLE of SithThing* unk0 */
    u8 jointIdx;
    u8 pad5[7];
    f32 width;
    f32 height;
    f32 alpha;
    u8 pad18[8];
    u32 pAgeState; /* HANDLE of SithSpriteTintAgeSub* unk20 */
};

struct sSithSpriteTintWorld {
    u8 pad0[0x964];
    f32 pos_z;
};


/* WAVE24-W1 HANDLE (design A): pointer fields of sSithActorDistanceFadeState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithActorDistanceFadeState {
  u8 pad0[0xC];
  f32 width;
  f32 height;
  f32 alpha;
  f32 fadeAlpha;
  u8 pad1C[4];
  u32 pQuadThing; /* HANDLE of SithThing* unk20 */
};



/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAnimMoveSeqElem -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAnimMoveSeqElem {
  f32 startX;
  f32 startY;
  f32 startZ;
  f32 endY;
  f32 endX;
  f32 endZ;
  f32 fadeDuration;
  f32 stepInterval;
  s32 stepDelta;
  s32 count_s32_a;
  s32 targetSeqId;
  s32 id_s32_b;
  u32 s_sub30_array[10]; /* HANDLEs of sSithThingInterpVec* s_sub30_array[10] */
  f32 stepTimer;
  s32 s_sub30_ptr_c;
  u8 mode_code_u8;
  u8 pad61[3];
  f32 stepProgress[10];
  f32 fadeRates[10];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAnimMoveSeqArg -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAnimMoveSeqArg {
  s32 count;
  u32 elems[1]; /* HANDLEs of SithAnimMoveSeqElem* elems[1] */
};




/* WAVE24-W1 HANDLE (design A): pointer fields of sSithWorldSlotLinkTable -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithWorldSlotLinkTable {
    u8 pad0[4];
    u32 ptrs[1]; /* HANDLEs of u8* ptrs[1] */
};

struct sActorB {
    s32 flags;
    u32 surfInfo;
};

struct sSlotEntry {
    s16 id;
    u16 id_u16;
    u16 cur_mat_idx;
    u8 mode_code_u8;
    u8 pad7;
    s32 id_s32;
    s32 valid_code_s32;
};

struct sSlotTable {
    u8 pad0[8];
    u32 count;
    SlotEntry_SithWorld entries[1]; /* wave19_w1 */
};


struct sSithSlotField6Entry {
    u16 id;
    u16 cur_val;
    u16 target_val;
    u8 active_flags;
    u8 pad7;
    s32 id_s32;
    s32 valid_code_s32;
};

struct sSithSlotField6Table {
    u8 pad0[8];
    u32 count;
    SithSlotField6Entry entries[1];
};


struct sSithSlotFieldCEntry {
    u16 id;
    u16 cur_mat_idx;
    u16 orig_mat_idx;
    u8 mode_code_u8;
    u8 pad7;
    F5S32Long id_long;
    F5S32Long slot_c_value_s32;
};

struct sSithSlotFieldCTable {
    u8 pad0[8];
    u32 count;
    SithSlotFieldCEntry entries[1];
};


struct sSithSlotFlagBit0Entry {
    u16 id;
    u16 orig_mat_idx;
    u16 cur_mat_idx;
    u8 mode_code_u8;
    u8 pad7;
    F5S32Long id_long;
    F5S32Long valid_code_s32;
};

struct sSithSlotFlagBit0Table {
    u8 pad0[8];
    u32 count;
    SithSlotFlagBit0Entry entries[1];
};






struct sSurface {
    s32 flags;
    u16 nrm_idx;
    u16 pad06;
};






struct sSithWeaponActorSub {
    u8 pad0[4];
    f32 secLastRapidFireTime;
    f32 secWeaponActivationWaitEndTime;
    f32 secActivationWaitTime;
    f32 secAimWaitEndTime;
    s8 message_ex_s8;
    s8 curWeaponID;
    s8 by_index_s8;
    u8 pad17;
};

struct SithWeaponUpdateSub {
    u32 flags_u32;
    u32 damageType;
    f32 weapon_sub;
    u8 padC[0xC];
    f32 decayRate;
    f32 minDamage;
    f32 blast_timer_left;
};

struct SithWeaponImpactSub {
    u32 flags_u32;
    u32 damageType;
    f32 damage;
    f32 range;
    f32 imp_x;
    u8 pad14[4];
    f32 decayRate;
    f32 min_damage;
    u8 pad20[4];
    u16 by_id_u16;
};

struct SithCollisionTargetThing {
    u8 pad0[5];
    u8 moveType;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithCollisionHitSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithCollisionHitSlot {
    u8 hitFlags;
    u8 pad1[7];
    u32 hitThing; /* HANDLE of SithWeaponImpactTarget* f8 */
    u8 padC[4];
    s32 hitSurface;
    f32 hitDist;
};

struct sSithWorldVecPad {
    u8 pad0[0x40];
};



/* WAVE24-W1 HANDLE (design A): pointer fields of SithWeaponImpactInfo -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithWeaponImpactInfo {
    u8 pad0[0x10];
    u32 hit_surf; /* HANDLE of void* f10 */
    u8 pad14[0x10];
    u8 util_5_u8[0x10];
};




struct sSithWeaponSurfCollisionState {
  u32 weapon_flags;
  u32 flags_u32;
  f32 damage;
  u8 pad0C[0x18];
  u16 by_id_u16;
  u8 count_u8;
  u8 pad27;
};

struct sSithWeaponExplosionMatPad {
    f32 m[4][3];
    u8 pad[0x10];
};

struct SithHolsterSlotDesc {
    u8 pad0[8];
    s16 slot_entry_s16;
    u8 padA[6];
};



struct SithAiTargetPosSub {
    u8 pad0[0x1EC];
    f32 targetPosX;
    f32 targetPosY;
    f32 targetPosZ;
};



struct SithWhipAimTrackSlot {
    u8 pad0[4];
    u32 flags_u32;
    u8 pad8[7];
    u8 mode_code_u8;
    u8 pad10[0x54];
};


struct sSithWhipSwingThing {
    u32 flags_u32;
    u8 pad4[0x20];
    s32 cull_submit_s32;
    u8 pad28[0x1C];
    f32 fwdX;
    u8 pad48[8];
    f32 fwdY;
    u8 pad54[8];
    f32 fwd_z;
    u8 pad60[0x10];
    rdVector3 cull_submit_rd_vector3;
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sOvlActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithActorPosView {
  u32 flags;
  u8 pad4[0x20];
  u32 pInSector; /* HANDLE of void* f24 */
  u8 pad28[0x48];
  f32 posX;
  f32 posY;
  f32 posZ;
};

struct SithWhipSwingThing {
    u32 flags;
    u8 pad4[3];
    u8 moveStatus;
    u8 pad8[2];
    u16 idx;
    u8 padC[0x38];
    f32 fwdX;
    u8 pad48[8];
    f32 fwdY;
    u8 pad54[8];
    f32 fwdZ;
    u8 pad60[0x10];
    f32 posX;
    f32 posY;
    f32 posZ;
    f32 forceMoveStartX;
    f32 forceMoveStartY;
    f32 forceMoveStartZ;
    u8 pad88[0x2C];
    s16 movesize;
    u8 padB6[0x4E];
    u32 actorFlags;
    u8 pad108[0x4D];
    u8 bControlsDisabled;
    u8 pad156[0x2E];
    u32 physFlags;
};

struct sSithActiveChainNodeRec {
    f32 prevAttachOffset;
    f32 attach_off_z;
    f32 nextAttachOffset;
    f32 dir[3];
    f32 nextDir[3];
    f32 segmentDist;
    f32 total_attach_off;
    f32 table_x;
    f32 table_y;
    f32 table_z;
    f32 probeUpOffset;
};

struct sSithActiveChainNodeTable {
    SithActiveChainNodeRec entries[26];
    s32 count;
    s32 bNeedsHeadAlign;
    s32 bPosFudged;
    s32 tailPosOffset;
    s32 strikeMode;
    s32 strikeCurTime;
    s32 strikeSnapShot;
    u8 pad634[0x85C - 0x634];
};

struct SithSwimBubbleState { f32 stream_age; f32 last_spawn_time; s32 bubble_pos_z; };

/* WAVE24-W1 HANDLE (design A): pointer fields of SithAttachedFxSub -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithAttachedFxSub {
    u32 flags_u32;
    u8 pad4[0x1C];
    f32 attached_fx_offset_vec;
    f32 offsetY;
    f32 offsetZ;
    u32 owner_thing; /* HANDLE of void* f2C */
};








/* wave19_w1: stray struct Vec3s deleted (clashed with ui struct Vec3s tag;
   layout-identical s16x3; SithRaftRippleVec3s repointed to sVec3s). */

struct SithFxSectorSub {
    u16 flags_u16;
};








struct OptionsTexMatEntry {
    u16 flags;
    u16 texmat_table_word;
};





/* WAVE24-W1 HANDLE (design A): pointer fields of sSithTemplateSpawnWorld -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithTemplateSpawnWorld {
    u8 pad0[0x14];
    u32 things; /* HANDLE of SithThing* f14 */
};






struct SithMeshSwapPoolEntry {
  s16 mesh_idx;
  u8 mode_code_u8;
  u8 count_u8;
  s32 inst_handle;
};


struct SithMeshSwapRec {
    s16 src_model;
    s8 mount_entry_value;
    u8 mgr_slot_scan_idx;
};

struct SithMeshSwapModelHdr {
    u16 mount_entry_count;
    u8 pad2[0x12];
    u16 model_key_packed;
};

struct SithMeshSwapNode {
    u8 pad0[0x12];
    u8 flags; /* was f12: |=2 on bind (sithThing_BindMeshSwapEntries) */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithMeshSwapMgrSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithMeshSwapMgrSlot {
    s16 swap_entry_key;
    u8 count_u8;
    u8 previous_mgr_slot_byte;
    u32 ovl77_node_ptr; /* HANDLE of SithMeshSwapNode* f4 */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithMeshSwapMgr -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithMeshSwapMgr {
    u32 ovl77_slot_array; /* HANDLE of SithMeshSwapMgrSlot* f0 */
    u16 count_u16; /* @0x04 (sithThing_AddSwapEntry count; Ovl77Mgr_41077ac0 count_u16) */
};












struct sSithSlotEntryTail {
    u8 pad0[2];
    u8 count_u8;
    u8 evictTimer;
    u8 pad4[4];
};



struct sSithJeepWheelContactNorm {
  u32 flags;
  u16 norm_idx; /* was f4: verts_08 index &0x3FFF (UpdateJeepWheelContact) */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSlotNode -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSlotNode {
  u8 pad00[0x10];
  u32 sp_e_x; /* HANDLE of SithJeepWheelContactNorm* f10 */
  f32 hitDist;
};


struct sOutArg1 {
  s32 contactState;
  f32 neg_penetration_float;
  f32 maxImpulse;
  rdVector3 p_wheel_pos_vec_rd_vector3;
  rdVector3 penetration_depth_float_rd_vector3;
  rdVector3 sp_e0_rd_vector3;
  f32 wheelRadius;
};

struct sCorner {
    s32 state;      /* 0x00 */
    f32 penetration;        /* 0x04 */
    f32 cap;        /* 0x08 */
    u8 pad0C[0xC];  /* 0x0C */
    rdVector3 pos;       /* 0x18 */
    rdVector3 nrm;       /* 0x24 */
    u32 pad30;      /* 0x30 */
};

struct sSithJeepWheelsArg {
    rdVector3 dim;           /* 0x00 */
    Corner corners[4];  /* 0x0C: [0]=0x0C, [1]=0x40, [2]=0x74, [3]=0xA8 */
    rdVector3 avg_pos;       /* 0xDC */
    u8 padE8[0xC];      /* 0xE8 */
    rdVector3 avg_nrm;       /* 0xF4 */
    s32 count;          /* 0x100 */
    u8 flag;            /* 0x104 */
    u8 pad105[3];       /* 0x105 */
    f32 timer;          /* 0x108 */
};




struct sJointCtx {
    u8 pad0[8];
    f32 scale;
    sCornerRec c[4];
    rdVector3 base_pos;
    rdVector3 out_pos;
    u8 padF4[0x10];
    u8 bWheelsLoose;
};

struct sBodyVel {
    s32 pad0;
    rdVector3 vel;
    s32 pad10;
    f32 vel_w;
};





typedef struct sSithJeepFxTimer {
  f32 updateInterval;
  f32 updateTimer;
} SithJeepFxTimer;

struct sSithJeepPhysicsBlock {
  s32 type;
  SithVehicleExhaustSlot sub; /* was Sub4 @0x04 */
  u8 pad4C[0x18];
  rdVector3 wheelOffset;
  u8 pad70[0x30];
  sSithJeepWheelCoeff wheels[4];
  u8 pad170[4];
  f32 fxUpdateInterval;
  s32 fxUpdateTimer;
};

struct sSithJeepWheelIdList {
    u32 count_u32;
    s32 idx_s32[4];
    f32 wheelRadius;
};

struct sSithExhaustFxVelState {
    u8 pad0[0x4];
    rdVector3 vel;       /* 0x04 -> obj+0x188 */
    u8 pad10[0x3C];
    f32 maxVelocity;        /* 0x4C -> obj+0x1D0 */
    u8 pad50[0xC];
    rdVector3 off;       /* 0x5C -> obj+0x1E0 */
};



struct sSithMineCarPartsList {
  s32 count;
  s32 parts[4];
  f32 wheelRadius;
};

struct sSithMineCarUserCfg {
  s32 moveState;
  u8 bOnAdjoinTrack;
  u8 pad05[3];
  f32 surfDrag;
  s32 pEngineAnim;
  u8 bEngineAnim;
  u8 bUpdateRightSparks;
  u8 bUpdateLeftSparks;
  u8 pad13;
  s32 rightSparksTimer;
  f32 leftSparksTimer;
  f32 trackBlendMaxLen;
  f32 trackBlendSpan;
  u8 bUpdateSparks;
  u8 pad25[3];
};



struct sVehicleCfg {
  s32 kind;
  SithVehicleExhaustSlot exhaustInfo;
  SithMineCarPartsList chassisInfo;
  SithMineCarUserCfg mineCarState;
  SithFaceBboxCenter mineCarFxState;
};

struct sSithJeepFxWheelElem { u8 pad0[0x10]; f32 wheelContactState; u8 pad14[0x20]; };

struct sPhysCtx {
  u8 pad00[0xE8];
  rdVector3 centerOfMass;
  rdVector3 torque;
  s32 numTorqueWheels;
  u8 bWheelsLoose;
  u8 pad105[7];
  u8 bSkidding;
};




struct sSithMineCarPhysState {
  s32 flags;
  f32 vel_x;
  f32 vel_y;
  f32 vel_z;
  f32 rot_x;
  f32 rot_y;
  f32 rot_z;
  f32 acc_x;
  f32 acc_y;
  f32 acc_z;
  u8 pad28[0x18];
  f32 surf_drag;
  f32 staticDrag;
  u8 pad48[0x14];
  s32 track_move_s32;
};

struct sSithMineCarSpeedCfg {
  f32 moveState;
  f32 bOnAdjoinTrack;
  f32 cur_speed;
  u8 pad0C[0x18];
  u8 bUpdateSparks;
  u8 pad25[3];
};

struct sEntityCfg {
  s32 kind;
  s32 exhaust_fx_s32[18];
  s32 vehicle_chassis_s32[6];
  SithMineCarSpeedCfg mineCarState;
  s32 car_fx_s32;
};

struct sSolverResult {
    u8 pad00[0xE4];
    rdVector3 posA;
    rdVector3 posB;
    u8 padFC[0x18];
    rdVector3 dir;
    rdVector3 right;
    f32 segLen;
    u8 pad130[0x10];
};

struct sActorSub {
    u8 pad00[0x04];
    f32 v_x;
    f32 v_y;
    f32 v_z;
    f32 sub_w;
    f32 yaw_rate;
    f32 angVelZ;
    f32 thrust_x;
    f32 thrustY;
    f32 thrustZ;
    f32 dir_x;
    f32 dir_y;
    f32 dir_z;
    u8 pad34[0x20];
    f32 buoyancy;
};

struct sSithMineCarTrackActorDef {
    u16 headerFlags;
    u16 flags;
};

struct sActorAux {
    u8 pad00[0x64];
    u32 state;
    u8 pad68[0x18];
    f32 trackBlendThreshold;
    f32 trackBlendSpan;
};




struct sArg5Solver {
  rdVector3 pts[4];
  f32 u[4];
  f32 v[4];
  u32 flags[4];
  rdVector3 edges[4];
  f32 dot_u[4];
  f32 dot_v[4];
  u32 n_pts;
  rdVector3 corners[4];
  rdVector3 mid0;
  rdVector3 mid1;
  rdVector3 mid_avg;
  rdVector3 center;
  rdVector3 dir;
  rdVector3 side;
  f32 distToFront;
  f32 distFromBack;
};


struct sSithMineCarFxState {
    s32 state;
    u8 mode_code_u8;
    u8 pad05[3];
    f32 surfDrag;
    s32 if_flagged_s32;
    u8 bEngineAnim;
    u8 bUpdateRightSparks;
    u8 bUpdateLeftSparks;
    u8 pad13;
    f32 timer14;
    f32 timer18;
    f32 trackBlendThreshold;
    f32 trackBlendSpan;
    u8 bUpdateSparks;
    u8 pad25[3];
};

struct sSithMineCarFxVehicleCfg {
    u8 pad00[0x64];
    SithMineCarFxState mineCarState;
};

struct sSithMineCarFxPhysState {
    s32 flags;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
    u8 pad1C[0x30];
    f32 max_spd;
};

struct sSndCtx {
    f32 secUpdateInterval;
    f32 secUpdateTimer;
    f32 clackTimer;
    f32 clackInterval;
};

struct sSithWaterSurfaceHit {
  u16 flags_u16;
  u8 pad2[0x28];
  s16 thrustX;
  s16 thrustY;
  s16 thrustZ;
  u8 pad30[0x10];
};

struct sSithWaterHitFlags {
  u32 flags_u32;
};


struct sSithWaterSlotFlags {
  u32 flags_u32;
  u16 flags_u16;
};

struct sVec3x4Pad {
  rdVector3 v[4];
  u8 pad30[0x10];
};

struct sS32x4Pad {
  s32 v[4];
  u8 pad10[0x30];
};





struct sTriTbl {
  SithWpNorm items[1];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithRaftWallProbeResult -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithRaftWallProbeResult {
  u32 pSurface; /* HANDLE of void* f0 */
  f32 dot;
  f32 dir_x;
  f32 dir_y;
  f32 dir_z;
  f32 face_normal_vec_x;
  f32 face_normal_vec_y;
  f32 face_normal_vec_z;
  f32 distance;
};


struct sProbeRes {
  s32 hit;
  f32 dist;
  rdVector3 dir;
  rdVector3 nrm;
  s32 pad20;
};

struct sSithVehiclePuppetPhysState {
    s32 flags;
    f32 vel_x;
    f32 vel_y;
    f32 vel_z;
    f32 rot_x;
    f32 rot_y;
    f32 rot_z;
};








/* WAVE24-W1 HANDLE (design A): pointer fields of sSithVehicleBoardActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithVehicleBoardActor {
  u8 pad_0[0x7];
  u8 state;
  u8 pad_8[0x38];
  f32 reverse_dir_vec_x;
  f32 right_x;
  u8 pad_48[0x4];
  f32 reverse_dir_vec_y;
  f32 right_y;
  u8 pad_54[0x4];
  f32 reverse_dir_vec_z;
  f32 right_z;
  u8 pad_60[0x40];
  u32 rd_vector3_array; /* HANDLE of rdVector3* f_0xA0 */
  u8 pad_A4[0x10];
  s16 movesizeQ12;
  u8 pad_B6[0x9F];
  s8 bControlsDisabled;
  u8 pad_156[0x2E];
  SithPhysicsInfo sub; /* was Sub184_410837e8 @0x184 */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithVehicleDirCheckActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithVehicleDirCheckActor {
  u8 pad0[0x24];
  u32 pInSector; /* HANDLE of void* f24 */
  u8 pad28[0x48];
  rdVector3 pos;
};

struct sSlotSurf {
  u8 pad0[4];
  u16 idx;
};



struct sSithVehicleExitMtxPad {
    f32 m[3][3];
    u8 _pad[0x1c];
};

struct sSithVehicleExitHeightSub {
    u8 _pad0[0xA];
    s16 height_scaled; /* was fA: *0.00390625f - GetThingHeight -> z_off (ExitVehicle) */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of SithVehicleExitActor -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithVehicleExitActor {
    u32 flags_u32;
    u8 _pad4[3];
    u8 mode_code_u8;
    u8 _pad8[0x1C];
    s32 pInSector;
    u8 _pad28[0xC];
    u32 actor_sith_player_controls_exit_vehicle_ptr; /* HANDLE of SithVehicleExitActor* f34 */
    u8 _pad38[0x8];
    f32 mtx[3][3];
    u8 _pad64[0xC];
    rdVector3 pos;
    u8 _pad7C[0xC];
    u32 obj_sub88_ptr; /* HANDLE of SithVehicleExitHeightSub* f88 */
    u8 _pad8C[0x13];
    u8 alpha;
    u8 _padA0[0x1C];
    u16 attachFlags;
    u8 _padBE[0x46];
    union {
        struct {
            u32 carried_flags_u32;
            f32 carried_float_f32;
        } p;
        u32 raw[2];
    } paired_raw_view;
};

struct HangState { /* PC SithRaftControlState (sithVehicleControls_curRaftState), same field order */
    /* 0x00 */ s32 moveStatus;
    /* 0x04 */ s32 puppetSubmode;
    /* 0x08 */ rdVector3 exitSurfPos;
    /* 0x14 */ rdVector3 exitSurfPYR;
    /* 0x20 */ f32 moveSize;
    /* 0x24 */ f32 velocity;
    /* 0x28 */ u8 bRowing;
    /* 0x29 */ u8 pad_29[3];
    /* 0x2C */ f32 secRowStartTime;
    /* 0x30 */ f32 secUnboardTime;
};

struct sMat3x3Pad {
    f32 m[3][3];
    u8 pad[0x1C];
};

struct sSithMineCarAuxState {
    u8 pad_0[0x11];
    s8 bUpdateRightSparks;
    s8 bUpdateLeftSparks;
    u8 pad_13[0x11];
    u8 brake_active;
};

struct sSithMineCarPlayerMoveSub {
    u8 pad_0[0x64];
    SubAux aux;
};

struct sMoveCtrl {
    f32 stop_timer;
    u32 state;
    f32 turn_time;
    s32 mode33_handle;
    u8 mode33_ready;
    u8 pad_11[3];
    s32 lean_state;
    s32 lean_handle;
    s32 brake_snd;
    f32 brake_timer;
    f32 dodge_timer;
    u8 dodge_state;
};

struct sSndTbl {
    u16 a[0x8D];
};




struct SndRec {
    u8 sound_flags_byte;
    u8 f6_idx;
    u16 store_handle_u16;
    u8 min_duration_float;
    u8 duration_float;
    u16 sound_ids[1];
};

/* WAVE24-W1 HANDLE (design A): pointer fields of NodeHdr -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct NodeHdr {
    u16 flags;
    u8 pad2[0x36];
    u32 firstThing; /* HANDLE of struct NodeObj* head */
};

/* WAVE24-W1 HANDLE (design A): pointer fields of NodeObj -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct NodeObj {
    u32 flags;
    u8 pad4[0x20];
    u32 pInSector; /* HANDLE of NodeHdr* f24 */
    u8 pad28[4];
    u32 prev; /* HANDLE of struct NodeObj* prev */
    u32 next; /* HANDLE of struct NodeObj* next */
    u8 pad34[0x3C];
    f32 x;
    f32 y;
    f32 z;
};





/* sithThing_ScaleCombatDamage (0x4106eea0) */

typedef struct SithThingCombatDamageView {
    u32 flags;
    s32 id_s32;
    f32 weaponDamage;
    u8 padC[0x18];
    f32 explosionDamage;
} SithThingCombatDamageView;

#endif /* IJIM_SITH_WORLD_TYPES_H */
