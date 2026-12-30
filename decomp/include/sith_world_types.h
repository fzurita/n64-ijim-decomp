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
/* wave19_w1 co-include dedup: Vec3s typedef suppressed when ui/rs3d included first
 * (their guarded copies already typedef Vec3s; identical s16x3 layout). */
#if !defined(IJIM_F5_OVL_UI_TYPES_H) && !defined(IJIM_F5_OVL_RS3D_TYPES_H)
typedef struct sVec3s Vec3s;
#endif
typedef struct sSithMountWallSlot SithMountWallSlot;
typedef struct AnimTbl AnimTbl;
#ifndef IJIM_F5_OVL_UI_TYPES_H
typedef struct F5Mtx4x4Buf F5Mtx4x4Buf;
#endif
typedef struct sSithFaceBboxCenter SithFaceBboxCenter;
typedef struct sChainNode ChainNode;
typedef struct sSithClimbShimmyState SithClimbShimmyState;
typedef struct sSithClimbShimmyPadSample SithClimbShimmyPadSample;
typedef struct sSithPuppetAnimGains SithPuppetAnimGains;
typedef struct sGainSlot GainSlot;
typedef struct Node Node;
typedef struct sScaleCtx ScaleCtx;
typedef struct sVec4 Vec4;
typedef sDrawRef DrawRef;
typedef sPropInst PropInst;
typedef struct sSithAnimMoveSeqElem SithAnimMoveSeqElem;
typedef struct sSithAnimMoveSeqArg SithAnimMoveSeqArg;
typedef struct sSithWorldSlotLinkTable SithWorldSlotLinkTable;
typedef struct SithSwimBubbleState SithSwimBubbleState;
typedef struct OptionsTexMatEntry OptionsTexMatEntry;
typedef SithThing SithThingHandleAlias;
typedef struct SithMeshSwapPoolEntry SithMeshSwapPoolEntry;
typedef struct SithMeshSwapRec SithMeshSwapRec;
typedef struct SithMeshSwapModelHdr SithMeshSwapModelHdr;
typedef struct SithMeshSwapNode SithMeshSwapNode;
typedef struct SithMeshSwapMgrSlot SithMeshSwapMgrSlot;
typedef struct SithMeshSwapMgr SithMeshSwapMgr;
typedef struct sSithSlotEntryTail SithSlotEntryTail;
typedef struct sSithTrackSegmentSolver SithTrackSegmentSolver;
typedef struct sVec3x4Pad Vec3x4Pad;
typedef struct sS32x4Pad S32x4Pad;
typedef struct sSithRaftWallProbeResult SithRaftWallProbeResult;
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

#ifndef IJIM_F5_OVL_RS3D_TYPES_H
struct sVec3s {
    s16 x, y, z;
};
#endif

struct sSithMountWallSlot {
    u8 flags_u8;
};

struct AnimTbl {
  s32 a[8];
  s32 pad[8];
};

#ifndef IJIM_F5_OVL_UI_TYPES_H
struct F5Mtx4x4Buf {
    s32 d[16];
};
#endif

struct sSithFaceBboxCenter {
    f32 x;
    f32 y;
    f32 z;
    f32 max_z;
};


struct sChainNode {
    f32 dist2;
    u32 actor; /* HANDLE of sSithClimbActor* actor */
    s8 prev;
    s8 next;
    s8 chain_prev;
    s8 chain_next;
};


struct sSithClimbShimmyPadSample {
    u16 button;
    s8 axis_x;
    s8 axis_y;
};

struct sSithPuppetAnimGains {
  f32 v[5];
};

struct sGainSlot {
  SithPuppetAnimGains g;
  u8 pad[0x2C];
};

struct Node {
    u32 next; /* HANDLE of struct Node* next */
};

struct sScaleCtx {
    u32 nodeListHead; /* HANDLE of Node* head */
    u32 glow_node_head; /* HANDLE of SithWorldRenderDstNode* f4 */
};


struct sVec4 {
    f32 x, y, z, w;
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

struct SithSwimBubbleState {
    f32 stream_age;
    f32 last_spawn_time;
    s32 bubble_pos_z;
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
  u8 pad_134[0x0C];
};

struct sVec3x4Pad {
  rdVector3 v[4];
  u8 pad30[0x10];
};

struct sS32x4Pad {
  s32 v[4];
  u8 pad10[0x30];
};

struct sSithRaftWallProbeResult {
  u32 pSurface; /* HANDLE of void* f0 */
  f32 dot;
  rdVector3 dir;
  rdVector3 faceNormal;
  f32 distance;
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

#endif /* IJIM_SITH_WORLD_TYPES_H */
