#ifndef IJIM_SITH_WORLD_TYPES_H
#define IJIM_SITH_WORLD_TYPES_H

#include "sith_types.h"
#include "f5_ovl_types.h"

/* Additive Sith-hi overlay types (0x41054000..0x41087400): local padded
 * structs from matched standalone_c bodies, verbatim layouts (offsets
 * preserved by exact-object byte verification), deduplicated by body. */

typedef struct SithWorldRenderDstNode SithWorldRenderDstNode;
typedef struct SithWorldRenderSlotObj SithWorldRenderSlotObj;
typedef struct sSithPathMove SithPathMove;
typedef struct sSithPathFrameEntry SithPathFrameEntry;
typedef struct SithPhysicsMoveState SithPhysicsMoveState;
typedef union SithPhysicsUpdateFlags SithPhysicsUpdateFlags;
typedef struct sSurfObj SurfObj;
/* wave19_w1 co-include dedup: Vec3s typedef suppressed when ui/rs3d included first
 * (their guarded copies already typedef Vec3s; identical s16x3 layout). */
#if !defined(IJIM_F5_OVL_UI_TYPES_H) && !defined(IJIM_F5_OVL_RS3D_TYPES_H)
typedef struct sVec3s Vec3s;
#endif
typedef struct sSithAttachedSurfaceCell SithAttachedSurfaceCell;
typedef struct sMtx4f Mtx4f;
typedef struct sSithPlayerClimbMoveState SithPlayerClimbMoveState;
typedef struct sSithPuppetTrackTable SithPuppetTrackTable;
typedef struct sSithMountWallSlot SithMountWallSlot;
typedef struct sSithPlayerProbeVecBlock SithPlayerProbeVecBlock;
typedef struct sSithPlayerCollSurfNode SithPlayerCollSurfNode;
typedef struct sObjSub ObjSub;
typedef struct sHitObj HitObj;
typedef struct sSithPlayerProbeNode SithPlayerProbeNode;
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
typedef struct SurfEntry SurfEntry;
#ifndef IJIM_F5_OVL_UI_TYPES_H
typedef struct F5Mtx4x4Buf F5Mtx4x4Buf;
#endif
typedef struct SithPlayerMotionSub SithPlayerMotionSub;
typedef struct SithPlayerTurnThrustSub SithPlayerTurnThrustSub;
typedef struct WaterSurfVecS16 WaterSurfVecS16;
typedef struct sActorDef ActorDef;
typedef struct TargetChainNode TargetChainNode;
typedef struct SithClimbMountSlot SithClimbMountSlot;
typedef struct SithClimbMountPuppet SithClimbMountPuppet;
typedef struct sSithDriveThrustStepState SithDriveThrustStepState;
typedef struct sSithFaceBboxCenter SithFaceBboxCenter;
typedef struct sTriNorm TriNorm;
typedef struct sSithFloorClearanceVec3s SithFloorClearanceVec3s;
typedef struct sChainNode ChainNode;
typedef struct sSithClimbShimmyState SithClimbShimmyState;
typedef struct sSithClimbChainItem SithClimbChainItem;
typedef struct sItemWrap ItemWrap;
typedef struct sSithClimbShimmyPadSample SithClimbShimmyPadSample;
/* wave19_w1: AnimTrack typedef deleted (zero users store+repo; ui-side
   AnimTrack=RdPuppetTrack is canon; struct sAnimTrack tag unaffected). */
typedef struct sAnimSys AnimSys;
typedef struct sSithPuppetAnimGains SithPuppetAnimGains;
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
typedef struct sSithVisSweepCtx SithVisSweepCtx;
typedef sPropInst PropInst;
typedef struct sSithVisSweepProp SithVisSweepProp;
typedef struct sSithVisSweepMeshMgr SithVisSweepMeshMgr;
typedef struct sSithCameraMotionWorld SithCameraMotionWorld;
typedef struct sSithSpriteTintPulseSub SithSpriteTintPulseSub;
typedef struct sSithSpriteTintAgeSub SithSpriteTintAgeSub;
typedef struct sSithSpriteTintWorld SithSpriteTintWorld;
typedef struct sSithThingInterpVec SithThingInterpVec;
typedef struct sSithAnimMoveSeqElem SithAnimMoveSeqElem;
typedef struct sSithAnimMoveSeqArg SithAnimMoveSeqArg;
typedef struct sSithWorldSlotLinkTable SithWorldSlotLinkTable;
typedef struct sActorB ActorB;
typedef struct sSlotEntry SlotEntry_SithWorld;
typedef struct sSlotTable SlotTable;
typedef struct sSithWallCelOverrideEntry SithWallCelOverrideEntry;
typedef struct sSithWallCelOverrideTable SithWallCelOverrideTable;
typedef struct sSithSlotFieldCEntry SithSlotFieldCEntry;
typedef struct sSithSlotFieldCTable SithSlotFieldCTable;
typedef struct sSithLightModeOverrideEntry SithLightModeOverrideEntry;
typedef struct sSithLightModeOverrideTable SithLightModeOverrideTable;
typedef struct sSurface Surface;
typedef struct sSithWeaponActorSub SithWeaponActorSub;
typedef struct SithWeaponUpdateSub SithWeaponUpdateSub;
typedef struct SithWeaponImpactSub SithWeaponImpactSub;
typedef struct sSithWorldVecPad SithWorldVecPad;
typedef struct sSithWeaponExplosionMatPad SithWeaponExplosionMatPad;
typedef struct SithSwimBubbleState SithSwimBubbleState;
typedef struct SithAttachedFxSub SithAttachedFxSub;
typedef struct sVec3s SithRaftRippleVec3s;
typedef struct SithFxSectorSub SithFxSectorSub;
typedef struct OptionsTexMatEntry OptionsTexMatEntry;
typedef SithThing SithThingHandleAlias;
typedef struct SithMeshSwapPoolEntry SithMeshSwapPoolEntry;
typedef struct SithMeshSwapRec SithMeshSwapRec;
typedef struct SithMeshSwapModelHdr SithMeshSwapModelHdr;
typedef struct SithMeshSwapNode SithMeshSwapNode;
typedef struct SithMeshSwapMgrSlot SithMeshSwapMgrSlot;
typedef struct SithMeshSwapMgr SithMeshSwapMgr;
typedef struct sSithSlotEntryTail SithSlotEntryTail;
typedef struct sSolverResult SolverResult;
typedef struct sSithTrackSegmentSolver SithTrackSegmentSolver;
typedef struct sVec3x4Pad Vec3x4Pad;
typedef struct sS32x4Pad S32x4Pad;
typedef struct sTriTbl TriTbl;
typedef struct sSithRaftWallProbeResult SithRaftWallProbeResult;
typedef struct sProbeRes ProbeRes;
typedef struct HangState HangState;
typedef struct sMoveCtrl MoveCtrl;
typedef struct sSndTbl SndTbl;
typedef struct SndRec SithSoundPlayRec;

/* Unified SithPathMove (0x70 B, embedded at SithThing + 0x184):
 * Replaces 6 overlapping sparse views (SithPathMoveState, SithPathVelState,
 * SithPathMoveToFrameState, SithPathFrameTable, SithPathFrameHolder, SithPathPyrState). */
struct sSithPathMove {
    union {
        u32 u;
        s32 s;
        f32 f;
    } aFrames;                   /* 0x00 (HANDLE of SithPathFrameEntry*) */
    f32 deltaPos[3];             /* 0x04 */
    f32 time_remaining;          /* 0x10 */
    union {
        f32 f;
        s32 s;
    } moveSpeed;                 /* 0x14 (move_dist / move_vel / move_speed_word) */
    SithThingOrient startOrient; /* 0x18 (+0x19C); dvec @ 0x3C overwritten with deltaPos */
    f32 invMoveSpeed;            /* 0x48 (rotRate) */
    rdVector3 rotDir;            /* 0x4C (rotDelta) */
    s16 targetPosQ10[3];         /* 0x58 */
    s16 goalPyrQ8[3];            /* 0x5E (goal_pitch_q8, goalYawQ8, goalRollQ8) */
    union {
        s32 s;
        f32 f;
    } elapsedTime;               /* 0x64 (rotProgress) */
    u8 moveFlags;                /* 0x68 (flags_u8 / move_flags / path_move_state / motionFlags) */
    u8 pathActive;               /* 0x69 (count_u8 / path_active) */
    u8 sizeFrames;               /* 0x6A */
    s8 curFrame;                 /* 0x6B */
    s8 numFrames;                /* 0x6C */
    s8 prevFrame;                /* 0x6D */
    s8 activeFrame;              /* 0x6E (cur_frame / path_move_state_f6_e) */
    s8 goalFrame;                /* 0x6F (to_pos_s8 / frame_index) */
};

struct sSithPathFrameEntry {
    f32 x, y, z;
    f32 pyr[3];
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

#ifndef IJIM_F5_OVL_RS3D_TYPES_H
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


struct sSithMountWallSlot {
    u8 flags_u8;
};

struct sSithPlayerProbeVecBlock {
    rdVector3 a[3];
    u8 pad24[0x1C];
};


struct sSithPlayerCollSurfNode {
    s32 flags;    /* was f0: SithSurfRec.flags@0 anchor */
    u16 norm_idx;
};


struct sObjSub {
    u16 modelFlags;
    u16 model_id;
};


struct sHitObj {
    u32 flags;
};


struct sSithPlayerProbeNode {
    u8 pad00[0x08];
};


struct SithPuppetTrackTable {
    SithPuppetAnimTrack items[1];
};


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


struct SurfEntry {
  s32 flags;
  u16 normIdx;
  u16 surfData;
};


#ifndef IJIM_F5_OVL_UI_TYPES_H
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

struct WaterSurfVecS16 {
    s16 x;
    s16 y;
    s16 z;
};


struct sActorDef {
  u16 modelFlags;
  u16 id;
};

struct TargetChainNode {
    /* 0x00 */ s32 distSq;
    /* 0x04 */ u32 actor; /* HANDLE of SithThing* actor */
    /* 0x08 */ s8 prev;
    /* 0x09 */ s8 next;
};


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

struct sSithFloorClearanceVec3s {
    s16 x, y, z;
};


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

struct sSithPuppetAnimGains {
  f32 v[5];
};

struct sGainSlot {
  SithPuppetAnimGains g;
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

struct Node {
    u32 next; /* HANDLE of struct Node* next */
};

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


struct sSithVisSweepCtx {
    u32 s_arg0_sub0_ptr; /* HANDLE of sSithSectorPropHeader* f0 */
    u8 pad4[0xC];
    u32 sectors; /* HANDLE of SithSectorRec* sectors */
    u8 pad14[0x54];
    u32 s_sub68_item_array; /* HANDLE of sSithSectorLightItem* f68 */
    u8 pad6C[8];
    u16 sector_indices[0x924];
    u32 sector_vis_mask[1];
};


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

struct sSithSpriteTintWorld {
    u8 pad0[0x964];
    f32 pos_z;
};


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
  f32 stepProgress[10];
  f32 fadeRates[10];
};

struct sSithAnimMoveSeqArg {
  s32 count;
  u32 elems[1]; /* HANDLEs of SithAnimMoveSeqElem* elems[1] */
};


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
    s32 id_s32;
    s32 valid_code_s32;
};

struct sSlotTable {
    u8 pad0[8];
    u32 count;
    SlotEntry_SithWorld entries[1];
};


struct sSithWallCelOverrideEntry {
    u16 id;
    u16 cur_val;
    u16 target_val;
    u8 active_flags;
    s32 id_s32;
    s32 valid_code_s32;
};

struct sSithWallCelOverrideTable {
    u8 pad0[8];
    u32 count;
    SithWallCelOverrideEntry entries[1];
};


struct sSithSlotFieldCEntry {
    u16 id;
    u16 cur_mat_idx;
    u16 orig_mat_idx;
    u8 mode_code_u8;
    F5S32Long id_long;
    F5S32Long slot_c_value_s32;
};

struct sSithSlotFieldCTable {
    u8 pad0[8];
    u32 count;
    SithSlotFieldCEntry entries[1];
};


struct sSithLightModeOverrideEntry {
    u16 id;
    u16 orig_mat_idx;
    u16 cur_mat_idx;
    u8 mode_code_u8;
    F5S32Long id_long;
    F5S32Long valid_code_s32;
};

struct sSithLightModeOverrideTable {
    u8 pad0[8];
    u32 count;
    SithLightModeOverrideEntry entries[1];
};


struct sSurface {
    s32 flags;
    u16 nrm_idx;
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

struct sSithWorldVecPad {
    u8 pad0[0x40];
};

struct sSithWeaponExplosionMatPad {
    f32 m[4][3];
    u8 pad[0x10];
};

struct SithSwimBubbleState {
    f32 stream_age;
    f32 last_spawn_time;
    s32 bubble_pos_z;
};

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
    u8 flags;
};

struct SithMeshSwapMgrSlot {
    s16 swap_entry_key;
    u8 count_u8;
    u8 previous_mgr_slot_byte;
    u32 ovl77_node_ptr; /* HANDLE of SithMeshSwapNode* f4 */
};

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

struct sSithTrackSegmentSolver {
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

struct HangState { /* PC SithRaftControlState (sithVehicleControls_curRaftState), same field order */
    /* 0x00 */ s32 moveStatus;
    /* 0x04 */ s32 puppetSubmode;
    /* 0x08 */ rdVector3 exitSurfPos;
    /* 0x14 */ rdVector3 exitSurfPYR;
    /* 0x20 */ f32 moveSize;
    /* 0x24 */ f32 velocity;
    /* 0x28 */ u8 bRowing;
    /* 0x2C */ f32 secRowStartTime;
    /* 0x30 */ f32 secUnboardTime;
};

struct sMoveCtrl {
    f32 stop_timer;
    u32 state;
    f32 turn_time;
    s32 mode33_handle;
    u8 mode33_ready;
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

/* sithThing_ScaleCombatDamage (0x4106eea0) */

typedef struct SithThingCombatDamageView {
    u32 flags;
    s32 id_s32;
    f32 weaponDamage;
    u8 padC[0x18];
    f32 explosionDamage;
} SithThingCombatDamageView;

#endif /* IJIM_SITH_WORLD_TYPES_H */
