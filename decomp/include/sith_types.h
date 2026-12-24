/* sith_types.h - canonical N64-calibrated Sith/RDroid overlay types.
 *
 * Reconstructed cross-function from the matched N64 corpus
 * (matched sith-named and
 * pad-bearing overlay functions) and cross-checked against the PC retail
 * headers in infernal-machine-decomp-public (Libs/sith/types.h,
 * Libs/rdroid/types.h).  Where the PC (32-bit x86) layout and the N64
 * layout disagree, the N64-corpus offsets win and are marked
 * "N64-calibrated"; PC-only fields keep their PC relative order and are
 * marked "PC-order".  All pointers are 4 bytes and all enums/size_t are
 * carried as u32/s32 on the N64 target, exactly as in the PC headers.
 *
 * u8 pad_XX fields are present ONLY for byte ranges that no matched
 * function accesses through the corresponding struct.  Same-offset type
 * conflicts observed across functions are carried as explicit unions.
 */
#ifndef IJIM_SITH_TYPES_H
#define IJIM_SITH_TYPES_H

#include "types.h"

typedef struct srdVector2 {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
} rdVector2; /* size 0x08 */

typedef struct srdVector3 {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
} rdVector3; /* size 0x0C (PC also aliases x=pitch=red etc. by union) */

typedef struct srdVector4 {
    f32 x; /* 0x00 */
    f32 y; /* 0x04 */
    f32 z; /* 0x08 */
    f32 w; /* 0x0C */
} rdVector4; /* size 0x10 */

typedef struct srdMatrix34 {
    rdVector3 rvec; /* 0x00 */
    rdVector3 lvec; /* 0x0C */
    rdVector3 uvec; /* 0x18 */
    rdVector3 dvec; /* 0x24 */
} rdMatrix34; /* size 0x30 */

typedef struct srdMatrix44 {
    rdVector4 rowA; /* 0x00 */
    rdVector4 rowB; /* 0x10 */
    rdVector4 rowC; /* 0x20 */
    rdVector4 rowD; /* 0x30 */
} rdMatrix44; /* size 0x40 */

typedef struct srdBox3 {
    rdVector3 v0; /* 0x00 */
    rdVector3 v1; /* 0x0C */
} rdBox3; /* size 0x18 */

/* rdFace (PC Libs/rdroid/types.h:360, N64 types identical for accessed head) */
/* WAVE24-W1 HANDLE (design A): pointer fields of srdFace -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct srdFace {
    u32 num;              /* 0x00 */
    u32 flags;            /* 0x04 */
    u32 geometryMode;     /* 0x08 */
    u32 lightingMode;     /* 0x0C */
    u32 numVertices;      /* 0x10 */
    u32 aVertices; /* HANDLE of u32* aVertices */       /* 0x14 */
    u32 aTexVertices; /* HANDLE of u32* aTexVertices */    /* 0x18 */
    u32 pMaterial; /* HANDLE of void* pMaterial */      /* 0x1C */
    s32 matCelNum;        /* 0x20 */
    rdVector2 texVertOffset; /* 0x24 */
    rdVector4 extraLight; /* 0x2C */
} rdFace; /* size 0x3C (PC-order tail) */

/* 0x40-stride scratch vector buffer used pervasively on the N64 overlay
 * (local VecBuf/VecPad40/Pos64 definitions: first vec3 live, rest stride pad). */
typedef struct SithVec3Padded {
    f32 x;           /* 0x00 */
    f32 y;           /* 0x04 */
    f32 z;           /* 0x08 */
    u8 pad_0C[0x34]; /* 0x0C stride to next slot */
} SithVec3Padded; /* size 0x40 */

typedef struct sSithSector SithSector;
typedef struct sSithSurface SithSurface;
typedef struct sSithSurfaceAdjoin SithSurfaceAdjoin;
typedef struct sSithThing SithThing;
typedef struct sSithAIClass SithAIClass;
typedef struct sSithAIControlBlock SithAIControlBlock;
typedef struct sSithWorld SithWorld;
typedef struct sSithCog SithCog;

/* Embedded weapon timer sub-block at SithThing + 0x15C */
typedef struct sSithWeaponTimers {
    f32 activationStartTime; /* 0x00 (+0x15C) */
    f32 lastRapidFired;      /* 0x04 (+0x160) */
    f32 activationWaitEnd;   /* 0x08 (+0x164) */
    f32 activationWaitTime;  /* 0x0C (+0x168) */
    f32 aimWaitEndTime;      /* 0x10 (+0x16C) */
} SithWeaponTimers; /* size 0x14 */

/* Embedded actor block view at SithThing + 0x104 */
typedef struct sSithActorSub {
    u32 flags2;         /* 0x00 (+0x104) */
    f32 health;         /* 0x04 (+0x108) */
    f32 maxHealth;      /* 0x08 (+0x10C) */
    f32 endurance;      /* 0x0C (+0x110) */
    f32 extraThrust;    /* 0x10 (+0x114) */
    f32 maxThrust;      /* 0x14 (+0x118) */
    f32 maxRotVelocity; /* 0x18 (+0x11C) */
    rdVector3 headPyr;  /* 0x1C (+0x120) */
    rdVector3 eyeOffset;/* 0x28 (+0x12C) */
    s16 headPitchMin;   /* 0x34 (+0x138) */
    s16 headPitchMax;   /* 0x36 (+0x13A) */
    s16 headYawMax;     /* 0x38 (+0x13C) */
    s16 headMaxVel;     /* 0x3A (+0x13E) */
    rdVector3 fireOffset; /* 0x3C (+0x140) */
    u8 pad_48[0x02];    /* 0x48 (+0x14C) */
    u16 slotId;         /* 0x4A (+0x14E) */
    u32 parent;         /* 0x4C (+0x150) */
    u8 flags_u8;        /* 0x50 (+0x154) */
    s8 puppetModeFlag;  /* 0x51 (+0x155) */
    u8 pad_52[0x2A];    /* 0x52 (+0x156..+0x17F) */
    s32 voiceSndChan;   /* 0x7C (+0x180) */
} SithActorSub;

/* ---- N64 physics block (embedded in SithThing at +0x184 in vehicle funcs;
 *      PC name SithPhysicsInfo, Libs/sith/types.h:2099) ---- */
typedef struct sSithPhysicsInfo {
    union { s32 flags; u32 flags_u; u8 flags_b; } flagsU; /* 0x00 */
    rdVector3 velocity;          /* 0x04 */
    rdVector3 angularVelocity;   /* 0x10 (MineCar accesses only +0x14 channel) */
    rdVector3 thrust;            /* 0x1C (MineCar local_vel) */
    rdVector3 rotThrust;         /* 0x28 */
    f32 mass;                    /* 0x34 (inside Jeep pad_30 range; unaccessed there) */
    f32 height;                /* 0x38 PC height (neighbors mass/airDrag anchors) */
    f32 airDrag;                /* 0x3C PC airDrag (ApplyDrag coeff) */
    f32 speedScale;              /* 0x40 */
    f32 staticDrag;                /* 0x44 */
    f32 maxRotationVelocity;                /* 0x48 */
    f32 maxForward;              /* 0x4C */
    f32 maxReverse;              /* 0x50 */
    f32 grav;                    /* 0x54 */
    f32 gravityForceZ;                /* 0x58 */
    rdVector3 disp;              /* 0x5C */
} SithPhysicsInfo; /* size 0x68 */

/* Thing sub-object at +0xE0 (puppet callback): byte/s16 state, N64-observed. */
typedef struct sSithPuppetSubSlot {
    u8 puppet_subrecord_ptr_byte;    /* 0x00 */
    s8 byte_val_word;    /* 0x01 */
    s8 cur_track_slot;         /* 0x02 */
    s8 event_slot_id_word;         /* 0x03 */
    s16 scaled_address_s16;   /* 0x04 */
    u16 flags_u16;        /* 0x06 */
} SithPuppetSubSlot; /* size 0x08 */

/* Puppet track entry, stride 0x64 (sithPuppet_DefaultCallback Entry64). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithPuppetAnimTrack -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithPuppetAnimTrack {
    u32 flags_u32;     /* 0x00 */
    u32 flags_u32_field_4;     /* 0x04 */
    u8 pad_8[0x3];   /* 0x08 */
    u8 submode;           /* 0x0B */
    u8 pad_C[0x3];   /* 0x0C */
    u8 trackKey;     /* 0x0F */
    f32 weight;    /* 0x10 */
    f32 invAnimRate; /* 0x14 */
    u8 pad_18[0x44]; /* 0x18 */
    u32 sub5_c_ptr; /* HANDLE of void* f5C */       /* 0x5C */
    u32 pClip; /* HANDLE of u16* p60 */     /* 0x60 */
} SithPuppetAnimTrack; /* size 0x64 */

/* Sector record (wp_ctx_ptr->sectors_10, 0x40 stride). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSectorRec -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithSectorRec {
    u16 flags;         /* 0x00 */
    u16 surfBaseIdx;          /* 0x02 */
    u8 numSurfs;           /* 0x04 */
    u8 pad_5[0x9];     /* 0x05 */
    u16 idxRelocBase;            /* 0x0E */
    u16 pairIdx;           /* 0x10 */
    u16 romOffWordsLo;           /* 0x12 */
    u16 cellSizeOffHi;           /* 0x14 */
    s16 bboxMinX;     /* 0x16 (sector bbox lanes, FindSectorInRadiusByTrace) */
    s16 bboxMinY;     /* 0x18 */
    s16 bboxMinZ;     /* 0x1A */
    s16 bboxMaxX;     /* 0x1C */
    s16 bboxMaxY;     /* 0x1E */
    s16 bboxMaxZ;     /* 0x20 */
    u8 pad_22[0x8];   /* 0x22 */
    s16 thrustX;           /* 0x2A */
    s16 thrustY;           /* 0x2C */
    s16 thrustZ;           /* 0x2E */
    u8 pad_30[0x8];    /* 0x30 */
    u32 pFirstThingInSector; /* HANDLE of void* pFirstThingInSector */         /* 0x38 */
    u8 pad_3C[0x4];    /* 0x3C */
} SithSectorRec; /* 0x40 */

/* ---- SithThing, N64-calibrated (merged from 35 pad-bearing functions and
 *      all sith-named functions; anchors orient@0x40/pos@0x70 in 12+ funcs) ---- */
/* Wave13 canonical promotion: SithPuppetChannelSlot */
typedef struct SithPuppetChannelSlot {
    s32 count_s32;
    s32 track_id;
    u8 pad8[0x5C];

} SithPuppetChannelSlot;

typedef struct sSithThingOrient {
    rdVector3 rvec; /* 0x00 rel orient */
    rdVector3 lvec; /* 0x0C */
    struct { f32 x; f32 y; SithPuppetChannelSlot puppetChansAt60[0]; f32 z; } uvec; /* 0x18, chans @0x20 */
    struct { f32 x; u32 bitsAt68[0]; f32 y; f32 z; } dvec; /* 0x24, bits @0x28 */
} SithThingOrient; /* size 0x30, zero-size array views size-preserving */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithThing -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithThing {
    union { u32 flags; s32 flags_s; } flagsU; /* 0x00 PC flags */
    u8 type;        /* 0x04 PC type (N64 byte; compare 9/10 observed) */
    u8 state_5;     /* 0x05 */
    u8 controlType; /* 0x06 */
    union { u8 moveStatus; s8 moveStatus_s; } moveStatusU; /* 0x07 PC moveStatus */
    u8 p_anim_byte;     /* 0x08 */
    u8 mode_code_u8_field_9;     /* 0x09 (==0xC test in sithAIMove_Update) */
    u16 idx;     /* 0x0A */
    s16 cogLinkIdx;     /* 0x0C */
    u8 flags_u8_field_e;     /* 0x0E */
    u8 size_backoff_q12;     /* 0x0F */
    u16 from_template_u16;   /* 0x10 */
    u8 mode_code_u8;    /* 0x12 */
    u8 message_ex_u8;    /* 0x13 */
    s32 msecLifeLeft;   /* 0x14 */
    u16 pad_18;     /* 0x18 */
    u16 cogIdx;     /* 0x1A */
    u8 pad_1C[0x6]; /* 0x1C */
    u8 treasureId;    /* 0x22 */
    u8 pad_23;      /* 0x23 */
    union {
        s32 sectorIndex;     /* 0x24 index form (several funcs) */
        u32 pInSector; /* HANDLE of SithSectorRec* pInSector */ /* 0x24 pointer form (N64 sector rec, 0x40 stride) */
    } inSector; /* 0x24 */
    u32 pParentThing; /* HANDLE of SithThing* pParent_28 */ /* 0x28 */
    u32 pNextThingInSector; /* HANDLE of SithThing* pPrev_2C */   /* 0x2C */
    u32 pPrevThingInSector; /* HANDLE of SithThing* pNext_30 */   /* 0x30 */
    u32 pAttachedThing; /* HANDLE of SithThing* pAttachedThing */ /* 0x34 linked-thing pointer (sithAIMove_Update) */
    u32 pNextAttachedThing; /* HANDLE of SithThing* pAttachPrev_38 */ /* 0x38 */
    u32 pPrevAttachedThing; /* HANDLE of SithThing* pAttachNext_3C */ /* 0x3C */
    SithThingOrient orient; /* 0x40 (rdMatrix34-shaped) */
    rdVector3 pos;     /* 0x70 PC pos */
    rdVector3 forceMoveStartPos; /* 0x7C PC forceMoveStartPos */
    union { s32 aux88; u32 aux88p; /* HANDLE of void* aux88p */ u8 aux88b; f32 aux88_f; } aux88U; /* 0x88 */
    union { u32 puppetEntries; /* HANDLE of SithPuppetAnimTrack* puppetEntries */ s32 stop_key_s32; u32 pool7850_array; /* HANDLE of void* field_8Cp */ } puppetEntriesU; /* 0x8C */
    union { u8 aux90; s8 aux90_s; } aux90U; /* 0x90 */
    s8 joint_cache_state;       /* 0x91 */
    u8 shadowAlpha;      /* 0x92 (thing_shadow f92) */
    u8 pad_93[0x9];   /* 0x93 */
    u8 tintRgb[3];    /* 0x9C */
    u8 alpha;       /* 0x9F */
    u32 quetz_v1_or_vec3_array_ptr; /* HANDLE of void* field_A0 */    /* 0xA0 */
    s32 render_group;      /* 0xA4 */
    u32 pSelf; /* HANDLE of void* pSelf */    /* 0xA8 */
    u8 tintFlags;     /* 0xAC */
    u8 diff_x;      /* 0xAD (sithFX Ovl4dObj fAD) */
    u8 diff_y;      /* 0xAE (Ovl4dObj fAE) */
    u8 diff_z;      /* 0xAF (Ovl4dObj fAF) */
    f32 light_color_vec_flt;     /* 0xB0 (Ovl4dObj fB0) */
    union { u16 movesize; s16 movesize_s; } movesizeU; /* 0xB4 */
    u16 collide_size_q12;      /* 0xB6 */
    u8 finished_anim;       /* 0xB8 */
    u8 pad_B9[0x3];    /* 0xB9 */
    u16 attachFlags;      /* 0xBC PC SithAttach.flags (SURFACE1/THINGFACE2/THING4/NOMOVE8/CLIMB0x10/TAIL0x40) */
    u16 surfDistScaled;      /* 0xBE */
#ifdef PC_PORT
    union { u32 surfIdx; s32 surfIdx_s; struct { u16 _surfIdx_lo; u16 surfIdx_h; }; } surfIdxU; /* 0xC0 */
#else
    union { u32 surfIdx; s32 surfIdx_s; u16 surfIdx_h; } surfIdxU; /* 0xC0 */
#endif
    s16 attachOffX;      /* 0xC4 */
    s16 attachOffY;      /* 0xC6 */
    s16 attachOffZ;      /* 0xC8 */
    u8 pad_CA[0x2];    /* 0xCA */
    s32 count_s32;      /* 0xCC */
    s32 last_update_frame;      /* 0xD0 */
    s32 pCog;      /* 0xD4 */
    u32 pCaptureCog; /* HANDLE of void* pCaptureCog */    /* 0xD8 */
    s32 pAnimTable;      /* 0xDC */
    u32 pSubE0; /* HANDLE of SithPuppetSubSlot* pSubE0 */ /* 0xE0 */
    f32 distance_moved;     /* 0xE4 (ChainNode fE4 / JointCtx base_pos.z) */
    rdVector3 moveDir;/* 0xE8 */
    f32 entry_flags_word;      /* 0xF4 */
    u32 pUserBlock; /* HANDLE of void* pUserBlock */    /* 0xF8 */
    u32 swapEntries; /* HANDLE of void* swapEntries */    /* 0xFC */
    s32 pShadowNodes;    /* 0x100 (SithJeepWheelsArg count) */
    union { u32 flags2; s32 flags2_s; u16 explosionFlags; } flags2U; /* 0x104 */
    f32 health;     /* 0x108 */
    f32 maxHealth;     /* 0x10C */
    f32 endurance;     /* 0x110 */
    f32 extraThrust;   /* 0x114 */
    f32 maxThrust;     /* 0x118 */
    f32 max_rot_velocity;     /* 0x11C */
    rdVector3 head_pyr_vec_x; /* 0x120 (player_ctrl u184 unk120) */
    rdVector3 eyeOffset; /* 0x12C */
    s16 headPitchMin; /* 0x138 */
    s16 headPitchMax; /* 0x13A */
    s16 headYawMax;   /* 0x13C */
    s16 headMaxVel;   /* 0x13E */
    rdVector3 fireOffset; /* 0x140 (FireProjectileEx) */
    u16 explodeTemplateIdx; /* 0x14C */
    s16 slotId;     /* 0x14E */
    u32 parent; /* HANDLE of SithThing* parent */ /* 0x150 (sithThing_UpdateMove parent_150) */
    u8 flags_u8;      /* 0x154 */
    union { u8 mode_code_u8_field_155; s8 p_thing_sbyte; } puppet_mode_view; /* 0x155 */
    s16 aiArmedModeState;     /* 0x156 */
    s8 aiState;      /* 0x158 */
    u8 whipAttachIdx;  /* 0x159 */
    u8 base_fwd_speed;      /* 0x15A */
    u8 pad_15B;        /* 0x15B */
    f32 secWeaponActivationStartTime;     /* 0x15C */
    f32 secTimeLastRapidFired;     /* 0x160 */
    f32 secWeaponActivationWaitEndTime;     /* 0x164 */
    f32 secWeaponActivationWaitTime;     /* 0x168 */
    f32 secAimWaitEndTime;     /* 0x16C */
    s8 selectedWeaponID;      /* 0x170 */
    s8 curWeaponID;      /* 0x171 */
    s8 deselectedWeaponID;      /* 0x172 */
    s8 weaponSwapRefNum;      /* 0x173 */
    f32 weaponVecX;     /* 0x174 */
    f32 weaponVecY;     /* 0x178 */
    f32 weaponVecZ;     /* 0x17C */
    s32 voice_snd_chan;     /* 0x180 */
    union { u32 flags3; s32 flags3_s; f32 flags3_f; } flags3U; /* 0x184 (vehicle physics alias: see report) */
    f32 physVelX; /* 0x188 */
    f32 physVelY; /* 0x18C */
    f32 physVelZ; /* 0x190 */
    rdVector3 physAngVel; /* 0x194 */
    f32 physThrustX;     /* 0x1A0 */
    f32 physThrustY;     /* 0x1A4 */
    f32 physThrustZ;  /* 0x1A8 */
    rdVector3 physRotThrust; /* 0x1AC */
    f32 physMass;     /* 0x1B8 */
    f32 physHeight;     /* 0x1BC */
    f32 physDragCoeffs[3];  /* 0x1C0 */
    f32 physMaxVel;         /* 0x1CC */
    f32 physMaxAngVel;      /* 0x1D0 */
    f32 physField1D4;       /* 0x1D4 */
    f32 physBuoyancy;       /* 0x1D8 */
    f32 step_vel_z;    /* 0x1DC (MoveThing phys.f58) */
    f32 physDispX;    /* 0x1E0 (ChainNode v1E0.x) */
    f32 physDispY;    /* 0x1E4 (ChainNode v1E0.y) */
    f32 v_d_z;     /* 0x1E8 */
    u8 motionFlags;      /* 0x1EC */
    u8 pad_1ED[0x2];   /* 0x1ED */
    u8 p_obj_byte;      /* 0x1EF */
    s8 numEntries;      /* 0x1F0 */
    u8 curEntryIdx;      /* 0x1F1 */
    u8 pad_1F2[0x2];   /* 0x1F2 */
    s32 id_s32;     /* 0x1F4 */
    u32 pAIControl; /* HANDLE of SithAIControlBlock* pAIControl */ /* 0x1F8 controlInfo.aiControl.pLocal */
}; /* N64 size == 0x1FC */

/* ---- AI instinct state: PC Libs/sith/types.h struct sSithAIInstinctState ---- */
typedef struct sSithAIInstinctState {
    union { s32 flags; u32 flags_u; } flagsU; /* 0x00 */
    u32 msecNextUpdate; /* 0x04 (N64 gate word in BasicFallow) */
    f32 aParams[4];     /* 0x08 (N64 accesses [0]@0x08,[1]@0x0C) */
} SithAIInstinctState; /* size 0x18 */

/* ---- SithAIClass: PC-order preserved; N64 anchors alignment@0x0C/rank@0x10
 *      glimpse (CfgSub), floats@0x10..0x1C (AiParams), s32@0x6C/@0x80. ---- */
struct sSithAIClass {
    s32 num;          /* 0x00 */
    s32 unknown1;     /* 0x04 */
    u32 armedMode;    /* 0x08 */
    f32 alignment;    /* 0x0C */
    f32 rank;         /* 0x10 */
    f32 maxStep;      /* 0x14 */
    f32 sightDistance;/* 0x18 */
    f32 heardDistance;/* 0x1C */
    f32 fov;          /* 0x20 */
    f32 weakupDistance;/* 0x24 */
    f32 accurancy;    /* 0x28 */
    f32 degTurnAlign; /* 0x2C */
    f32 fltArg9;      /* 0x30 (instinct chance/prob f32) */
    f32 fltArg10;     /* 0x34 */
    u8 pad_38[0x10];  /* 0x38 */
    f32 fltArg15;     /* 0x48 */
    f32 fltArg16;     /* 0x4C */
    f32 fltArg17;     /* 0x50 */
    u8 pad_54[0x18];  /* 0x54 */
    s32 nextUpdateDelayMsec;     /* 0x6C */
    s32 attackDelayMsec;     /* 0x70 */
    s32 intArg2;     /* 0x74 */
    s32 intArg3;     /* 0x78 */
#ifdef PC_PORT
    u8 allowBackApproach; /* 0x7C: low byte of swap32'd s32 at +0x7C */
    u8 pad_7C[0x3];
#else
    u8 pad_7C[0x3];   /* 0x7C */
    u8 allowBackApproach;      /* 0x7F */
#endif
    s32 intArg5;     /* 0x80 */
    s32 weaponNum_i6;     /* 0x84 */
    s32 intArg7;     /* 0x88 */
    s32 burstCount;     /* 0x8C */
    s32 intArg9;     /* 0x90 */
    u8 pad_94[0x4];   /* 0x94 */
    s32 weaponNum_i11;     /* 0x98 */
    u8 pad_9C[0x8];   /* 0x9C */
    s32 intArg14;     /* 0xA4 */
}; /* 0xA8 */

/* View at SithThing+0x104 (sithAIMove_AISetLookPosEyeLevel SithThingFlags2Alias cast). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithActorCombatState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithActorCombatState {
    union { u32 flags; struct { u16 f0_lo; u16 f2; } h; } flags_view; /* 0x00 */
    union { s32 flags_s32; struct { u8 b4; u8 b5; u8 b6; u8 b7; } b; } color_bytes_view; /* 0x04 */
    union { f32 flags_f32; struct { u8 b8; u8 b9; u16 pad_a; } b; } timer_color_view; /* 0x08 */
    rdVector3 pos;  /* 0x0C (fC, f10, f14) */
    f32 turnRate;   /* 0x18 */
    union { f32 headPitch; u8 particleStyle; } headPitchU; /* 0x1C */
    u32 linked_thing_or_deadline_word; /* HANDLE of void* f20 */      /* 0x20 */
    f32 headRoll;        /* 0x24 */
    s32 eyeOffsetX;        /* 0x28 */
    s32 util_3_s32;        /* 0x2C */
    f32 owner_eye_pos_flt;   /* 0x30 (thing+0x134) */
    s16 minHeadPitch;        /* 0x34 */
    s16 maxHeadPitch;        /* 0x36 */
    s16 maxHeadYaw;        /* 0x38 */
    u16 pad_3A;     /* 0x3A */
} SithActorCombatState; /* 0x3C */

/* Embedded view at AIControl+0x2B8 (sithAIInstinct_FearGunshot Sub2B8). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiPerceptionState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithAiPerceptionState {
    s32 eventMask;      /* 0x00 */
    u8 pad_4[0];      /* zero-size anchor, 0x04 (views below size-preserving) */
    f32 bit_slot_idx_flt[0];    /* sight-range stamps @0x04 (ex SithLoActor view, Wave19-W2) */
    u8 pad_8[0x10];   /* 0x08 */
    rdVector3 key_record_table_cell_rd_vector3[0]; /* vec stamps @0x14 */
    u8 pad_2C[0x30];  /* 0x1C */
    u32 transmittingThings[0];  /* HANDLE of void* unk2FC stamps @0x44 */
    u8 pad_48[0xC];   /* 0x48 */
    u32 sith_thing_ptr; /* HANDLE of SithThing* field_50 */ /* 0x50 */
} SithAiPerceptionState; /* 0x54 */

/* Surface-hit stub: flags/normal-index head (BasicFallow SurfHit). */

/* Waypoint normal table context (BasicFallow WpCtx shape). */
typedef struct sSithWpNorm {
    s16 x; /* 0x00 */
    s16 y; /* 0x02 */
    s16 z; /* 0x04 */
} SithWpNorm; /* 0x06 */

 /* 0x0C */

/* Floor-collision slot head (sithAnimate_FindAndEnterFloorSurface). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithFloorCollisionSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithFloorCollisionSlot {
    u8 flags_u8;      /* 0x00 */
    u8 pad_1[0xF];  /* 0x01 */
    u32 p_surface; /* HANDLE of s32* field_10 */   /* 0x10 */
} SithFloorCollisionSlot; /* 0x14 */

/* World context with void* at +0x80 (sithThing_UpdateMove WorldCtx). */
 /* 0x84 */

/* Surface record head (SearchForClimb/PlayerActions SurfRec). */
typedef struct sSithSurfRec {
    u32 flags;      /* 0x00 */
    u16 norm_idx;   /* 0x04 */
    u16 vertListIdx;         /* 0x06 */
} SithSurfRec; /* 0x08 */

/* Water surface item/node heads (sithPlayerControls_CheckWaterLedge). */
typedef struct sSithSurfaceItemRec {
    u8 flags_u8;    /* 0x00 */
    u8 pad_1;      /* 0x01 */
    u16 norms_idx;   /* 0x02 */
} SithSurfaceItemRec; /* 0x04 */


/* World arrays head (PlayerActions_Activate WorldCtx). */
 /* 0x14 */

/* Model/item info heads (PlayerActions_Activate). */
typedef struct sSithModelInfo {
    u16 pad_0; /* 0x00 */
    u16 id;    /* 0x02 */
} SithModelInfo; /* 0x04 */


/* Draw-hit record (PlayerActions_Activate HitRec). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithHitRec -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithHitRec {
    u8 flags;          /* 0x00 */
    u8 pad_1[0x3];     /* 0x01 */
    u16 sector_idx;    /* 0x04 */
    u16 pad_6;         /* 0x06 */
    u32 actor; /* HANDLE of SithThing* actor */  /* 0x08 */
    u8 pad_C[0x4];     /* 0x0C */
    u32 surf; /* HANDLE of SithSurfRec* surf */ /* 0x10 */
    f32 dist;          /* 0x14 */
} SithHitRec; /* 0x18 */

/* 3x3 matrix slot (PlayerActions_Activate Mat3Slot). */
typedef struct sSithMat3Slot {
    f32 m[3][3];    /* 0x00 */
    u8 pad_24[0x1C]; /* 0x24 */
} SithMat3Slot; /* 0x40 */

/* Flags word pair view at Thing+0x24 (Puppet Flags24). */
typedef union sSithThingTypeFlags {
    u32 w; /* 0x00 */
    u16 h; /* 0x00 */
} SithThingTypeFlags; /* 0x04 */


/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSoundAttachSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithSoundAttachSlot {
    u16 flags;     /* 0x00 */
    u8 pad_2[0xA]; /* 0x02 */
    u32 pCog; /* HANDLE of void* field_C */ /* 0x0C */
} SithSoundAttachSlot; /* 0x10 */

 /* 0x18 */

 /* 0x10 */

/* Merged waypoint-context view (snap WpCtx + SearchClimb WpCtx union). */
 /* 0x18 */

/* Merged draw-hit record (snap DrawHit + SearchClimb DrawHit union). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithDrawHitMerged -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithDrawHitMerged {
    u8 flags;              /* 0x00 */
    u8 pad_1[0x3];         /* 0x01 */
    s32 flags_s32;           /* 0x04 (snap hit word) */
    s32 id_s32;           /* 0x08 (climb) */
    u8 pad_C[0x4];         /* 0x0C */
    u32 hit_target_ptr; /* HANDLE of void* field_10 */        /* 0x10 (snap node ptr / climb surf ptr) */
    u8 pad_14[0x4];        /* 0x14 */
    rdVector3 hit_pos;     /* 0x18 (climb) */
    u8 pad_24[0xC];        /* 0x24 */
    u32 climbSurfMeta;          /* 0x30 (climb) */
} SithDrawHitMerged; /* 0x34 */

/* Quetz aim record V1 (StartQuetzStrike/Anim2 shared shape). */
typedef struct sSithQuetzV1 {
    u8 pad_0[0xC];    /* 0x00 */
    f32 joint1_pitch;      /* 0x0C */
    f32 joint1_yaw;     /* 0x10 */
    u8 pad_14[0x4];   /* 0x14 */
    f32 joint2_pitch;     /* 0x18 */
    f32 joint2_yaw;     /* 0x1C */
    u8 pad_20[0x130]; /* 0x20 */
    f32 joint28_pitch;    /* 0x150 */
} SithQuetzV1; /* 0x154 */

/* Quetz strike user block at S2+0x624 (StartQuetzStrike/Anim2 V0 merged;
 * +0x08 is void* in Strike, s32 in Anim2 - both only store 0). */
 /* 0xA0 */

/* N64 world head view (PurgeGarbageThings GlobalStruct_world_ptr; thing stride 0x1FC). */
 /* 0xE8 */

/* 3x4 matrix slot (player_ctrl Mtx3x4). */
typedef struct sSithMtx34 {
    f32 r0[3];     /* 0x00 */
    f32 r1[3];     /* 0x0C */
    f32 r2[3];     /* 0x18 */
    rdVector3 pos; /* 0x24 */
} SithMtx34; /* 0x30 */

/* Player control block (player_ctrl PlayerCtrl; field names verbatim). */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithPlayerControlBlock -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithPlayerControlBlock {
    u32 mode;            /* 0x00 */
    u32 pad_4;           /* 0x04 */
    f32 fovDeg;          /* 0x08 */
    u32 pad_C;           /* 0x0C */
    u32 pPrimaryFocusThing; /* HANDLE of SithThing* pPrimaryFocusThing */    /* 0x10 */
    u32 pSecondaryFocusThing; /* HANDLE of SithThing* pSecondaryFocusThing */   /* 0x14 */
    u32 pSector; /* HANDLE of void* pSector */   /* 0x18 */
    rdVector3 offset;     /* 0x1C */
    u8 pad_28[0xC];      /* 0x28 */
    SithMtx34 orient;     /* 0x34 */
    rdVector3 lookPos;     /* 0x64 */
    rdVector3 lookPYR;   /* 0x70 */
    s32 posInterpState;         /* 0x7C */
    s32 lookInterpState;         /* 0x80 */
    s32 focusInterpState;         /* 0x84 */
    rdVector3 curLookInterp;     /* 0x88 */
    rdVector3 pos;     /* 0x94 */
    rdVector3 focusPos;     /* 0xA0 */
    f32 secLookInterpDeltaTime;         /* 0xAC */
    f32 secPosInterpDeltaTime;         /* 0xB0 */
    f32 secFocusInterpDeltaTime;         /* 0xB4 */
    u8 bPosInterp;           /* 0xB8 */
    u8 bLookInterp;           /* 0xB9 */
    u8 pad_BA[0x2];      /* 0xBA */
    f32 interpSpeed;           /* 0xBC */
    s32 followFlags;         /* 0xC0 */
    s32 followOffsetMode;    /* 0xC4 */
    u32 hdlC8; /* HANDLE of void* hdlC8 */         /* 0xC8 */
    f32 yawSpeedMax;           /* 0xCC */
    f32 yawAccel;           /* 0xD0 */
    f32 prevTargetYaw;           /* 0xD4 */
    rdVector3 lookVec; /* 0xD8 look-vec (ex pad_D8, Wave19-W2) */
    f32 smoothedLookY;           /* 0xE4 */
    f32 focusDist;           /* 0xE8 */
    u8 pad_EC[0xC];      /* 0xEC */
    f32 prevDist;           /* 0xF8 */
    f32 smoothDist;           /* 0xFC */
    f32 targetDist;          /* 0x100 */
    f32 distBlendTime;          /* 0x104 */
    f32 p_ctrl_obj_flt;          /* 0x108 */
    f32 camDistParam;          /* 0x10C */
    f32 camDistScale;          /* 0x110 */
    rdVector3 smoothFocusPos;    /* 0x114 */
    rdVector3 smoothCamPos;    /* 0x120 */
    f32 curYaw;          /* 0x12C */
    f32 yawVel;          /* 0x130 */
    f32 curPitch;          /* 0x134 */
    f32 pitchVel;          /* 0x138 */
    f32 pitchDeg;          /* 0x13C */
    s32 yawTrackState;          /* 0x140 */
    f32 yawSettleTimer;          /* 0x144 */
    f32 p_player_ctrl_flt;          /* 0x148 */
    f32 lookAwayTimer;          /* 0x14C */
} SithPlayerControlBlock; /* 0x150 */

/* Accumulator block view (player_ctrl Accum4007b850). */
typedef struct sSithLogoOrientBasis {
    s32 active;        /* 0x00 */
    s32 flags;         /* 0x04 */
    u8 pad_8[0x4];     /* 0x08 */
    rdVector3 vecPosOffset;   /* 0x0C */
    rdVector3 vecAngleOffset;   /* 0x18 */
    f32 scale24;       /* 0x24 */
    f32 scale28;       /* 0x28 */
} SithLogoOrientBasis; /* 0x2C */

/* Accumulator word view at 0x4007b850 (jonesCog_StartCutsceneFunc). */
typedef struct sSithCogColorFlagEntry {
    u8 pad_0[0x4]; /* 0x00 */
    s32 flags_s32;     /* 0x04 */
} SithCogColorFlagEntry; /* 0x08 */

/* ---- SithAIControlBlock, N64-calibrated anchors:
 *      pOwner@0, pClass@4, mode@8, submode@0xC (all funcs),
 *      movePos@0x1B4 (Sub1F8/AiCtx/SithActorUpdateArg family), pGoalThing@0x22C,
 *      targetPos@0x240, field_250, homePos@0x260, savedMovePos@0x2A0.
 *      The 0x10..0x1B4 span holds the instinct-state array (PC-order). ---- */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAIControlBlock -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithAIControlBlock {
    u32 pOwner; /* HANDLE of SithThing* pOwner */    /* 0x00 */
    u32 ai_class_or_instinct_recs_ptr; /* HANDLE of SithAIClass* pClass */  /* 0x04 */
    union { u32 mode; s32 mode_s; } modeU;       /* 0x08 */
    union { u32 submode; s32 submode_s; } submodeU; /* 0x0C */
    SithAIInstinctState aInstinctStates[16]; /* 0x10..0x18F */
    u32 pFrames;        /* 0x190 */
    u16 numFrames;      /* 0x194 */
    u8 aiIdx;           /* 0x196 */
    u8 numInstincts;    /* 0x197 */
    u32 msecNextUpdate; /* 0x198 */
    rdVector3 goalLVec;  /* 0x19C (EyeLevel variant vecs) */
    rdVector3 lookPos;  /* 0x1A8 */
    rdVector3 movePos;    /* 0x1B4 N64 movePos/look target (PC lookPos..movePos span) */
    rdVector3 moveDirection;  /* 0x1C0 */
    f32 moveDistance;        /* 0x1CC */
    f32 moveSpeed;        /* 0x1D0 (AISetMovePos) */
    u32 pFleeFromThing; /* HANDLE of SithThing* pFleeFromThing */ /* 0x1D4 (FearGunshot second thing pointer) */
    s32 pWpntThing;        /* 0x1D8 */
    rdVector3 alertPos;  /* 0x1DC */
    u32 pTargetThing; /* HANDLE of void* pTargetThing */      /* 0x1E8 (sithAIMove_Update look-thing word) */
    rdVector3 lastSightPos; /* 0x1EC */
    u32 lastSightFrame;     /* 0x1F8 */
    rdVector3 toTarget;  /* 0x1FC (IsLineOfFireClear) */
    f32 distance;        /* 0x208 */
    s32 targetSightState;        /* 0x20C */
    rdVector3 combatLookPos;  /* 0x210 */
    u32 msecAttackStart;        /* 0x21C */
    u8 weaponFirePos[0xC];    /* 0x220 */
    u32 pGoalThing; /* HANDLE of SithThing* pGoalThing *//* 0x22C (PC goalThing name, N64 offset) */
    rdVector3 targetPosSnap;  /* 0x230 */
    u32 goalFrameStamp;        /* 0x23C */
    rdVector3 targetPos;  /* 0x240 */
    f32 targetDistance;        /* 0x24C */
    s32 targetSightState2;        /* 0x250 */
    rdVector3 goalPos;  /* 0x254 */
    rdVector3 homePos;  /* 0x260 (AISetMovePos second vec3) */
    rdVector3 homeOrient;  /* 0x26C (ReturnHome vec3) */
    f32 maxHomeDist;        /* 0x278 */
    f32 aimError;        /* 0x27C */
    u32 fireFlags;        /* 0x280 */
    s32 fireWeaponNum;        /* 0x284 */
    f32 fireDot;        /* 0x288 */
    f32 minFireDist;        /* 0x28C */
    f32 maxFireDist;        /* 0x290 */
    u32 msecFireWaitTime;        /* 0x294 */
    u32 msecPauseMoveUntil;        /* 0x298 */
    u32 allowedSurfaceTypes;        /* 0x29C */
    rdVector3 savedMovePos;    /* 0x2A0 */
    rdVector3 moveStartPos;  /* 0x2AC (AISetMovePos third vec3) */
    SithAiPerceptionState awareness; /* 0x2B8 (FearGunshot embedded view) */
}; /* 0x30C */

/* N64 AI class header + instinct entry table (stride 0xD0 at +0xFC) */
typedef struct sSithAIClassN64 {
    u8 pad_00[6];
    u16 puppetBaseSubIdx;  /* 0x06 */
    u8 pad_08[0x24];
    u8 numInstincts;       /* 0x2C */
    u8 pad_2d[0xCF];
    u8 instincts[1];       /* 0xFC (stride 0xD0) */
} SithAIClassN64;

/* N64 AI class byte view (0x06/0x07 overlap in sithAI_Create) */
typedef struct sSithAIClassHeader {
#ifdef PC_PORT
    u8 pad_00[4];
    union {
        u16 baseSubIdx;
        struct { u8 puppetSubByte; u8 pad_05; } b;
    } sub_u;
    u8 pad_06[2];
#else
    u8 pad_00[6];
    union {
        u16 baseSubIdx;
        struct { u8 pad_06; u8 puppetSubByte; } b;
    } sub_u;
#endif
    u8 pad_08[0x24];
    u8 numInstincts;       /* 0x2C */
} SithAIClassHeader;

/* N64 AI instinct descriptor slot (0xD0 B stride inside SithAIClass + 0xFC) */
typedef struct sSithAIInstinctDesc {
    s32 instinctId;
    u8 data[0xCC];
} SithAIInstinctDesc; /* sizeof == 0xD0 */

/* ---- SithSector: PC Libs/sith/types.h struct sSithSector, N64 types.
 *      N64-evidenced: flags is first word (sector ptr deref in Puppet callback
 *      reads flags word at +0). Rest PC-order translated. ---- */
typedef struct sSithSectorLight {
    rdVector3 pos;   /* 0x00 */
    rdVector4 color; /* 0x0C */
    f32 minRadius;   /* 0x1C */
    f32 maxRadius;   /* 0x20 */
} SithSectorLight; /* 0x24 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSector -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithSector {
    u32 flags;                     /* 0x00 */
    rdVector4 ambientLight;        /* 0x04 */
    rdVector4 extraLight;          /* 0x14 */
    rdVector3 tint;                /* 0x24 */
    u32 numVertices;               /* 0x30 */
    u32 aVertIdxs; /* HANDLE of u32* aVertIdxs */                /* 0x34 */
    u32 numSurfaces;               /* 0x38 */
    u32 pFirstSurface; /* HANDLE of SithSurface* pFirstSurface */    /* 0x3C */
    u32 pFirstAdjoin; /* HANDLE of SithSurfaceAdjoin* pFirstAdjoin */ /* 0x40 */
    u32 pFirstThingInSector; /* HANDLE of SithThing* pFirstThingInSector *//* 0x44 */
    rdVector3 center;              /* 0x48 */
    rdVector3 thrust;              /* 0x54 */
    u32 hAmbientSound;             /* 0x60 */
    f32 ambientSoundVolume;        /* 0x64 */
    rdBox3 collideBox;             /* 0x68 */
    rdBox3 boundBox;               /* 0x80 */
    f32 radius;                    /* 0x98 */
    u32 renderTick;                /* 0x9C */
    s32 bBuildingSector;           /* 0xA0 */
    u32 pClipFrustum; /* HANDLE of void* pClipFrustum */            /* 0xA4 */
    s32 pvsIdx;                    /* 0xA8 */
    SithSectorLight light;         /* 0xAC */
}; /* PC-order size 0xD0 */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSurfaceAdjoin -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithSurfaceAdjoin {
    u32 flags;                      /* 0x00 */
    u32 pAdjoinSector; /* HANDLE of SithSector* pAdjoinSector */      /* 0x04 */
    u32 pAdjoinSurface; /* HANDLE of SithSurface* pAdjoinSurface */    /* 0x08 */
    u32 pMirrorAdjoin; /* HANDLE of SithSurfaceAdjoin* pMirrorAdjoin */ /* 0x0C */
    u32 pNextAdjoin; /* HANDLE of SithSurfaceAdjoin* pNextAdjoin */   /* 0x10 */
    u32 pNextVisibleAdjoin; /* HANDLE of SithSurfaceAdjoin* pNextVisibleAdjoin */ /* 0x14 */
    f32 distance;                   /* 0x18 */
}; /* 0x1C */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithSurface -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithSurface {
    u32 renderTick;        /* 0x00 */
    u32 pSector; /* HANDLE of SithSector* pSector */   /* 0x04 */
    u32 pAdjoin; /* HANDLE of SithSurfaceAdjoin* pAdjoin */ /* 0x08 */
    u32 flags;             /* 0x0C */
    rdFace surfFace;           /* 0x10 */
    u32 aIntensities; /* HANDLE of rdVector4* aIntensities */ /* 0x4C */
    u32 msecLastTouched;   /* 0x50 */
}; /* PC-order size 0x54 */

/* ---- sithAnimate camera-zoom record (sithAnimate_CameraZoom) ---- */

/* ---- SithCog (PC Libs/sith/types.h struct sSithCog, N64 types; head PC-order) ---- */
typedef union sSithCogValue {
    u32 pointerValue;  /* 0x00 HANDLE of void* (zero-access census @W25-W9) */
    f32 floatValue;
    s32 intValue;
    u32 pString; /* HANDLE of char* (zero-access census @W25-W9) */
    rdVector3 vecValue;
} SithCogValue; /* 0x0C */

/* WAVE24-W1 HANDLE (design A): pointer fields of sSithCog -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithCog {
    u32 pScript; /* HANDLE of void* pScript */        /* 0x00 */
    u32 flags;            /* 0x04 */
    s32 idx;              /* 0x08 */
    s32 status;           /* 0x0C */
    u32 execPos;          /* 0x10 */
    s32 statusParams[2];  /* 0x14 */
    u32 msecPulseInterval;/* 0x1C */
    u32 msecNextPulseTime;/* 0x20 */
    u32 msecTimerTimeout; /* 0x24 */
    s32 linkId;           /* 0x28 */
    s32 senderIdx;        /* 0x2C */
    s32 senderType;       /* 0x30 */
    s32 sourceIdx;        /* 0x34 */
    s32 sourceType;       /* 0x38 */
    s32 execMsgType;      /* 0x3C */
    s32 params[4];        /* 0x40 */
    s32 returnValue;      /* 0x50 */
}; /* PC-order head through returnValue (callstack/stack tail omitted: unaccessed in converted set) */

/* ---- SithPuppetState (PC struct sSithPuppetState) ---- */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithPuppetState -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithPuppetState {
    s32 armedMode;      /* 0x00 */
    s32 moveMode;       /* 0x04 */
    s32 majorMode;      /* 0x08 */
    s32 submode;        /* 0x0C */
    u32 pFirstTrack; /* HANDLE of void* pFirstTrack */  /* 0x10 */
    u32 msecLastFidgetStillMoveTime; /* 0x14 */
} SithPuppetState; /* 0x18 */

/* ---- SithWorld (PC struct sSithWorld head arrays translated; PC-order).
 *      N64 overlay accesses world sub-objects through small accessor structs
 *      (see offset_union_report.json); the array-head fields below are the
 *      PC-order translated forms used by converted-set world pointers. ---- */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithWorld -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct sSithWorld {
    char aCopyright[1216]; /* 0x000 PC head */
    char aName[64];        /* 0x4C0 */
    s32 state;             /* 0x500 */
    s32 version;           /* 0x504 */
    f32 gravity;           /* 0x508 */
    f32 ceilingSkyHeight;  /* 0x50C */
    f32 horizonDistance;   /* 0x510 */
    rdVector2 horizonSkyOffset; /* 0x514 */
    rdVector2 ceilingSkyOffset; /* 0x51C */
    f32 distancesLOD[4];   /* 0x524 */
    s32 fogEnabled;        /* 0x534 PC SithWorldFog.bEnabled */
    rdVector4 fogColor;    /* 0x538 */
    f32 fogStartDepth;     /* 0x548 */
    f32 fogEndDepth;       /* 0x54C */
    u32 numSounds;         /* 0x550 PC-order */
    u32 numMaterials;      /* 0x554 */
    u32 sizeMaterials;     /* 0x558 */
    u32 aMaterials; /* HANDLE of void* aMaterials */      /* 0x55C */
    u32 apMatArray; /* HANDLE of void* apMatArray */     /* 0x560 */
    u32 numVertices;       /* 0x564 */
    u32 aVertices; /* HANDLE of rdVector3* aVertices */  /* 0x568 */
    u32 aTransformedVertices; /* HANDLE of rdVector3* aTransformedVertices */ /* 0x56C */
}; /* PC-order head; full PC tail in report (converted set does not embed this) */




/* Wave13 canonical promotion: SithVehicleExhaustSlot */
typedef struct SithVehicleExhaustSlot {
  u8 active;
  u8 pad01[3];
  f32 moveLength;
  f32 offsetY;
  f32 offsetZ;
  f32 offsetX;
  f32 velocity;
  f32 velScale;
  f32 smokeLifeScale;
  f32 startMinSize;
  f32 startMaxSize;
  f32 startSizeScale;
  f32 endMinSize;
  f32 endMaxSize;
  f32 endSizeScale;
  f32 dirX;
  f32 scatterX;
  f32 dirZ;
  f32 scatterZ;

} SithVehicleExhaustSlot;

/* Wave13 canonical promotion: SithSoundEntry */
typedef struct SithSoundEntry {
    u8 playFlags;
    u8 numEntries;
    u8 pad[4];
    u16 soundIds[1];

} SithSoundEntry;

/* Wave13 canonical promotion: SithActorHitSlot */
/* WAVE24-W1 HANDLE (design A): pointer fields of SithActorHitSlot -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct SithActorHitSlot {
    u8 flags;
    u8 pad01[7];
    u32 actor; /* HANDLE of struct ActorObj* actor */

} SithActorHitSlot;

/* Wave13 canonical promotion: SithCogWorldWpState */
typedef struct SithCogWorldWpState {
u8 pad0[0x10E];
    u16 wp08ca0_or_res_count_ptr_word;

} SithCogWorldWpState;

/* Wave13 canonical promotion: SithAIInstinctSlot18 */

/* Wave13 canonical promotion: SithAIGateCtx19C */

/* Wave13 canonical promotion: SithQuetzKeyRow */
typedef struct SithQuetzKeyRow {
    f32 time;
    f32 angle1;
    f32 angle2;
    f32 angle3;
    f32 angle4;
    f32 angle5;

} SithQuetzKeyRow;

/* Wave13 canonical promotion: SithQuetzKeyTable */
typedef struct SithQuetzKeyTable {
    s32 mode;
    f32 curTime;
    f32 snapShot;
    s32 numSnapShots;
    SithQuetzKeyRow entries[15];

} SithQuetzKeyTable;

/* Wave13 canonical promotion: SithQuetzAnimStateBlock */
typedef struct SithQuetzAnimStateBlock {
    u8 pad0[0x624];
    SithQuetzKeyTable strike;

} SithQuetzAnimStateBlock;

/* Wave13 canonical promotion: SithAISenseTargetSlot */
typedef struct SithAISenseTargetSlot {
u8 pad0[0xA];
  u16 sith_ai_arg2_c12_word;

} SithAISenseTargetSlot;

/* Wave13 canonical promotion: SithAIMoveVelocityCfg */
typedef struct SithAIMoveVelocityCfg {
u32 flags;
    u8 pad4[0x14];
    f32 max_rot_vel;

} SithAIMoveVelocityCfg;

/* wave13_w4 promoted sith_ai_types.h:sSithAiRoamPosActor */
typedef struct SithAisSithLoActor {

u8 pad0[0x24];
    s32 to_pos_s32;
    u8 pad28[0x1C];
    f32 local_x;
    u8 pad48[0x08];
    f32 local_y;
    u8 pad54[0x08];
    f32 local_z;
    u8 pad60[0x10];
    rdVector3 to_pos_rd_vector3;

} SithAisSithLoActor;

/* wave13_w4 promoted sith_ai_types.h:sSithAiInstinctRule */
typedef struct sSithAiInstinctRule {

u32 req_mode_mask_u32;
    u32 block_mode_mask_u32;
    u8 pad8[0xC4];
    s32 instinct_fn_idx_s32;

} sSithAiInstinctRule;

/* wave13_w4 promoted sith_ai_types.h:sSithAiInstinctRuleTable */
typedef struct sSithAiInstinctRuleTable {

u8 pad0[0x30];
    sSithAiInstinctRule recs[1];

} sSithAiInstinctRuleTable;

/* wave13_w4 promoted sith_ai_types.h:sSithAiModelSubEntry */
typedef struct sSithAiModelSubEntry {

u8 pad0[8];
  u32 triggerEvents;
  u8 padC[0xC0];
  s32 instinctFuncIdx;

} sSithAiModelSubEntry;

/* wave13_w4 promoted sith_ai_types.h:sSithAiModelHeader */
typedef struct sSithAiModelHeader {

u32 num;
  u8 pad4[0x2C];
  sSithAiModelSubEntry subs[1];

} sSithAiModelHeader;

/* wave13_w4 promoted sith_ai_types.h:sSithAiQuetzStrikeRow */
typedef struct sSithAiQuetzStrikeRow {

f32 p_strike_flt;
    f32 angle1;
    f32 angle2;
    f32 angle3;
    f32 angle4;
    f32 angle5;

} sSithAiQuetzStrikeRow;

/* wave13_w4 promoted sith_ai_types.h:sSithAiQuetzStrikeTable */
typedef struct sSithAiQuetzStrikeTable {

s32 mode;
    f32 curTime;
    s32 snapShot;
    s32 numSnapShots;
    sSithAiQuetzStrikeRow aSnapShots[6];

} sSithAiQuetzStrikeTable;

/* wave13_w4 promoted sith_ai_types.h:sSithLoSubF8_SithAIMoveUpdateQuetzStrike */

/* wave13_w4 promoted sith_ai_types.h:sSithLoObj94E0 */

/* wave13_w4 promoted sith_ai_types.h:sSithLoPhysState */

/* wave13_w4 promoted sith_ai_types.h:sSithLoPosEnt */

/* wave13_w4 promoted sith_ai_types.h:sSithLoSub104 */

/* wave13_w4 promoted sith_ai_types.h:sSithLoSub42F424 */

/* wave13_w4 promoted sith_ai_types.h:sSithLoSub70 */

/* wave13_w4 promoted sith_ai_types.h:sSithAiPushState */
typedef struct sSithAiPushState {

u8 pad0[0x61D];
    u8 mode_code_u8;
    u8 pad61E[2];
    f32 pushDist;

} sSithAiPushState;

/* wave13_w4 promoted sith_ai_types.h:sSithAiDangerTarget */
typedef struct sSithAiDangerTarget {

u32 flags;
    u8 type;
    u8 pad5[0xFF];
    u32 flags2;

} sSithAiDangerTarget;

/* wave13_w4 promoted sith_ai_types.h:sSithLoTargetEnt */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithLoTargetEnt -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithLoTargetEnt {

u32 flags;
    u8 type;
    u8 pad5[0x1F];
    u32 pInSector; /* HANDLE of u16* f24 */
    u8 pad28[0x48];
    rdVector3 pos;
    u8 pad7C[0x88];
    u32 flags2;

} sSithLoTargetEnt;

/* wave13_w4 promoted sith_world_types.h:SithFloorThrustSurface */
typedef struct SithFloorThrustSurface {

    u16 flags_u16;
    u8 pad2[0x28];
    s16 thrust_dir_vec_x;
    s16 thrust_dir_vec_y;
    s16 thrust_dir_vec_z;

} SithFloorThrustSurface;

/* wave13_w4 promoted sith_world_types.h:SithClimbMountSlotSub */
typedef struct SithClimbMountSlotSub {

    u8 pad0[4];
    u16 climb_markers_u16;

} SithClimbMountSlotSub;

/* wave13_w4 promoted sith_world_types.h:Ovl77Sub */

/* wave13_w4 promoted sith_world_types.h:sSithClimbActor */
typedef struct sSithClimbActor {

    s32 flags;
    u8 type;
    u8 pad5[0x3F];
    f32 rvecY;
    u8 pad48[8];
    f32 lvecY;
    u8 pad54[8];
    f32 uvecY;
    u8 pad60[0x10];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad7C[0x88];
    s32 flags2;

} sSithClimbActor;

/* wave13_w4 promoted sith_world_types.h:sAnimTrack */
typedef struct sAnimTrack {

  u32 flags;
  u8 pad04[0x07];
  u8 trackSubmodeId;
  u8 pad0C[0x50];
  s32 anim_id;
  u32 pad60;

} sAnimTrack;

/* wave13_w4 promoted sith_world_types.h:sSithSectorPropHeader */
typedef struct sSithSectorPropHeader {

    u8 pad0[0x14];
    u16 sub0_entry_count;

} sSithSectorPropHeader;

/* wave13_w4 promoted sith_world_types.h:sCornerRec */
typedef struct sCornerRec {

    s32 flag;
    u8 pad4[0x14];
    rdVector3 pos;
    f32 contactNormX;
    f32 contactNormY;
    f32 contactNormZ;
    f32 contactBias;

} sCornerRec;

/* wave13_w4 promoted sith_world_types.h:sSithClimbShimmyState */
typedef struct sSithClimbShimmyState {

  u8 pad0[0x4];
  s16 frameCount;

} sSithClimbShimmyState;

/* wave13_w4 promoted sith_world_types.h:sSithClimbChainItem */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithClimbChainItem -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithClimbChainItem {

  u32 flags;
  u8 pad4[0x58];
  u32 pClip; /* HANDLE of sSithClimbShimmyState* f5C */
  u8 pad60[0x4];

} sSithClimbChainItem;


/* wave13_w4 promoted sith_world_types.h:sMultiSub */
typedef struct sMultiSub {

    u8 pad00[0x04];
    s16 dir_code_u16;

} sMultiSub;

/* wave13_w4 promoted sith_world_types.h:sSithPuppetActivateSlot */
typedef struct sSithPuppetActivateSlot {

    s32 flags;
    u8 pad4[0x60];

} sSithPuppetActivateSlot;

/* wave13_w4 promoted sith_world_types.h:sSithPuppetCommitSlotA */
typedef struct sSithPuppetCommitSlotA {

    s32 flags;
    u8 pad4[7];
    s8 slot_id_s8;
    u8 padC[0x58];

} sSithPuppetCommitSlotA;

/* wave13_w4 promoted sith_world_types.h:sSithPuppetCommitSlotB */
typedef struct sSithPuppetCommitSlotB {

    s32 flags;
    u8 pad4[4];
    s8 track_state_s32;
    u8 pad9[0x53];
    s32 track_ptr_s32;
    s32 callback_fn_ptr_s32;

} sSithPuppetCommitSlotB;

/* wave13_w4 promoted sith_world_types.h:sSub04 */


/* wave13_w4 promoted sith_world_types.h:sSithThingInterpVec */
typedef struct sSithThingInterpVec {

  u8 pad0[0xC];
  f32 interpX;
  f32 interpY;
  f32 interpZ;

} sSithThingInterpVec;

/* wave13_w4 promoted sith_world_types.h:sSithPuppetEventItem */
typedef struct sSithPuppetEventItem {

    s32 entry_flags_s32;
    u8 pad4[0x60];

} sSithPuppetEventItem;

/* wave13_w4 promoted sith_world_types.h:sSithSectorLightItem */
typedef struct sSithSectorLightItem {

    u8 pad0[0xC];
    u32 lit_flag_u32;
    u8 pad10[0x34];

} sSithSectorLightItem;

/* wave13_w4 promoted sith_world_types.h:sSithJeepWheelCoeff */
typedef struct sSithJeepWheelCoeff {

  f32 contactBias;
  u8 pad4[0x30];

} sSithJeepWheelCoeff;

/* wave13_w4 promoted sith_ai_types.h:sSithLoLink1F8 */

/* wave13_w4 promoted sith_ai_types.h:sSithLoSub4_SithAIInstinctCircleStrafe */

/* wave13_w4 promoted sith_ai_types.h:sSithAiModelTargetEntry */
/* WAVE24-W1 HANDLE (design A): pointer fields of sSithAiModelTargetEntry -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sSithAiModelTargetEntry {

u32 flags_u32;
    u8 flags_u8;
    u8 pad5[0x1F];
    u32 in_sector; /* HANDLE of u16* f24 */
    u8 pad28[0xC];
    u32 pAttachedThing; /* HANDLE of struct sSithAiModelTargetEntry* f34 */
    u8 pad38[0x10];
    f32 rvecZ;
    u8 pad4C[8];
    f32 lvecZ;
    u8 pad58[8];
    f32 uvecZ;
    u8 pad64[0x58];
    u16 flags_u16;
    u16 padBE;
    u16 surfIdx;
    u16 padC2;
    u8 padC4[0xC0];
    u32 physFlags;
    u8 pad188[0x74];

} sSithAiModelTargetEntry;

/* wave13_w4 promoted sith_world_types.h:sSub88_ThingSlotCreateFromTemplate_2 */

/* wave13_w4 promoted sith_world_types.h:sPropInst */
/* WAVE24-W1 HANDLE (design A): pointer fields of sPropInst -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
typedef struct sPropInst {

    u32 mat; /* HANDLE of void* mat */
    u8 pad4[4];
    u16 util_3_u8_idx;

} sPropInst;


/* wave13_w4 canon-revert promote ('sith_ai_types.h', 'sSithLoCurActorInner') (SithPuppetSubSlot lacked f7) */

/* wave13_w4 promoted sith_ai_types.h:sSithCogTargetViewAlias */
typedef struct sSithCogTargetView sSithCogTargetView;
struct sSithCogTargetView {

u8 pad0[0x8];
    u32 mode;

};

typedef struct SithFxAttachInfo SithFxAttachInfo;
typedef struct SithFxAttachOwner SithFxAttachOwner;
/* wave13_w4 promoted sith_world_types.h:SithFxAttachInfo */
/* WAVE24-W1 HANDLE (design A): pointer fields of SithFxAttachInfo -> u32 guest handles; names/offsets unchanged, cast-on-use at sites. */
struct SithFxAttachInfo {

    u32 flags_u32;
    u8 pad4[0xC];
    f32 rollAngle;
    u8 pad14[0xC];
    f32 attachOffset[3];
    u32 ovl76_obj_ptr; /* HANDLE of SithFxAttachOwner* f2C */

};

/* wave13_w4 promoted sith_world_types.h:SithFxAttachOwner */
struct SithFxAttachOwner {

    u8 pad0[4];
    u8 mode_code_u8;
    u8 pad5[0x1F];
    s32 enter_sector_s32;
    u8 pad28[0x18];
    s32 util_4_s32;
    u8 pad44[0x2C];
    f32 posX;
    f32 posY;
    f32 posZ;
    u8 pad7C[0x88];
    SithFxAttachInfo attachInfo;

};

/* Weapon payload view at SithThing+0x104 (SITH_THING_WEAPON): overlaps ActorParams (flags2/health/maxHealth/head_pyr) */
typedef struct sSithWeaponParams {
    /* 0x00 (0x104) */ u32 typeflags;
    /* 0x04 (0x108) */ union { s32 damageClass; u32 damageClass_u; } damageClassU;
    /* 0x08 (0x10C) */ f32 damage;
    /* 0x0C (0x110) */ u8 pad_0c[0x18];
    /* 0x24 (0x128) */ u16 explodeTemplateIdx;
    /* 0x26 (0x12A) */ u8 ricochetCount;
    /* 0x27 (0x12B) */ u8 pad_27;
} SithWeaponParams; /* sizeof == 0x28 */

/* Explosion timing view at SithThing+0x104 (SITH_THING_EXPLOSION) */
typedef struct sSithExplosionParams {
    /* 0x00 (0x104) */ u16 flags;
    /* 0x02 (0x106) */ u16 pad_02;
    /* 0x04 (0x108) */ u8 pad_04[0x0C];
    /* 0x10 (0x114) */ u32 childSpawnTime;
} SithExplosionParams; /* sizeof == 0x14 */

/* Canonical rdroid / Sith engine enumerations (verified against Jones3D PC + N64 retail) */
typedef enum erdThingType {
    RD_THING_NONE     = 0,
    RD_THING_MODEL3   = 1,
    RD_THING_CAMERA   = 2,
    RD_THING_LIGHT    = 3,
    RD_THING_SPRITE3  = 4,
    RD_THING_PARTICLE = 5,
    RD_THING_POLYLINE = 6
} rdThingType;

typedef enum erdKeyMarkerType {
    RDKEYMARKER_TRACK_END            = 0,
    RDKEYMARKER_LEFTFOOT             = 1,
    RDKEYMARKER_RIGHTFOOT            = 2,
    RDKEYMARKER_ATTACK               = 3,
    RDKEYMARKER_SWING                = 4,
    RDKEYMARKER_SWINGFINISH          = 5,
    RDKEYMARKER_SWIMLEFT             = 6,
    RDKEYMARKER_TREAD                = 7,
    RDKEYMARKER_RUNLEFTFOOT          = 8,
    RDKEYMARKER_RUNRIGHTFOOT         = 9,
    RDKEYMARKER_DIED                 = 10,
    RDKEYMARKER_JUMP                 = 11,
    RDKEYMARKER_JUMPUP               = 12,
    RDKEYMARKER_SWIMRIGHT            = 13,
    RDKEYMARKER_DUCK                 = 14,
    RDKEYMARKER_CLIMB                = 15,
    RDKEYMARKER_ACTIVATE             = 16,
    RDKEYMARKER_CRAWL                = 17,
    RDKEYMARKER_RUNJUMPLAND          = 18,
    RDKEYMARKER_ACTIVATERIGHTARM     = 19,
    RDKEYMARKER_ACTIVATERIGHTARMREST = 20,
    RDKEYMARKER_PLACERIGHTARM        = 21,
    RDKEYMARKER_PLACERIGHTARMREST    = 22,
    RDKEYMARKER_REACHRIGHTARM        = 23,
    RDKEYMARKER_REACHRIGHTARMREST    = 24,
    RDKEYMARKER_PICKUP               = 25,
    RDKEYMARKER_DROP                 = 26,
    RDKEYMARKER_MOVE                 = 27,
    RDKEYMARKER_INVENTORYPULL        = 28,
    RDKEYMARKER_INVENTORYPUT         = 29,
    RDKEYMARKER_ATTACKFINISH         = 30,
    RDKEYMARKER_TURNOFF              = 31,
    RDKEYMARKER_ROW                  = 32,
    RDKEYMARKER_ROWFINISH            = 33,
    RDKEYMARKER_LEFTHAND             = 34,
    RDKEYMARKER_RIGHTHAND            = 35
} rdKeyMarkerType;

typedef enum eSithThingType {
    SITH_THING_FREE      = 0,
    SITH_THING_CAMERA    = 1,
    SITH_THING_ACTOR     = 2,
    SITH_THING_WEAPON    = 3,
    SITH_THING_DEBRIS    = 4,
    SITH_THING_ITEM      = 5,
    SITH_THING_EXPLOSION = 6,
    SITH_THING_COG       = 7,
    SITH_THING_GHOST     = 8,
    SITH_THING_CORPSE    = 9,
    SITH_THING_PLAYER    = 10,
    SITH_THING_PARTICLE  = 11,
    SITH_THING_HINT      = 12,
    SITH_THING_SPRITE    = 13,
    SITH_THING_POLYLINE  = 14,
    SITH_THING_NUMTYPES  = 15
} SithThingType;

typedef enum eSithThingMoveType {
    SITH_MT_NONE    = 0,
    SITH_MT_PHYSICS = 1,
    SITH_MT_PATH    = 2
} SithThingMoveType;

typedef enum eSithControlType {
    SITH_CT_PLOT      = 0,
    SITH_CT_PLAYER    = 1,
    SITH_CT_AI        = 2,
    SITH_CT_EXPLOSION = 6,
    SITH_CT_PARTICLE  = 7
} SithControlType;

/* Note: On N64, status 3 and 4 are swapped vs PC Jones3D (verified in sithCog.c, sithCogExec.c, sithCogFunctionThing_WaitForStop). */
typedef enum eSithCogStatus {
    SITHCOG_STATUS_STOPPED                              = 0x0,
    SITHCOG_STATUS_EXECUTING                            = 0x1,
    SITHCOG_STATUS_SLEEPING                             = 0x2,
    SITHCOG_STATUS_EXECUTION_SUSPENDED                  = 0x3,
    SITHCOG_STATUS_WAITING_THING_TO_STOP                = 0x4,
    SITHCOG_STATUS_WAITING_KEYFRAME_TO_STOP             = 0x5,
    SITHCOG_STATUS_WAITING_SOUND_TO_STOP                = 0x6,
    SITHCOG_STATUS_WAITING_AI_TO_STOP                   = 0x7,
    SITHCOG_STATUS_WAITING_ACTOR_WEAPON_SELECT_FINISH   = 0x8,
    SITHCOG_STATUS_WAITING_ACTOR_WEAPON_DESELECT_FINISH = 0x9,
    SITHCOG_STATUS_WAITING_ANIMATION_TO_STOP            = 0xA,
    SITHCOG_STATUS_WAITING_AI_HEAD_TRACK                = 0xB,
    SITHCOG_STATUS_WAITING_PLAYER_TO_STOP               = 0xC
} SithCogStatus;

typedef enum eSithDamageType {
    SITH_DAMAGE_IMPACT      = 0x1,
    SITH_DAMAGE_ENERGY      = 0x2,
    SITH_DAMAGE_FIRE        = 0x4,
    SITH_DAMAGE_FISTS       = 0x8,
    SITH_DAMAGE_WHIP        = 0x10,
    SITH_DAMAGE_MACHETE     = 0x20,
    SITH_DAMAGE_DROWN       = 0x40,
    SITH_DAMAGE_CRUSH       = 0x80,
    SITH_DAMAGE_POISON      = 0x100,
    SITH_DAMAGE_LAVA        = 0x200,
    SITH_DAMAGE_ELECTROWHIP = 0x800,
    SITH_DAMAGE_IMP1        = 0x1000,
    SITH_DAMAGE_IMP2        = 0x2000,
    SITH_DAMAGE_IMP3        = 0x3000,
    SITH_DAMAGE_IMP4        = 0x4000,
    SITH_DAMAGE_IMP5        = 0x5000,
    SITH_DAMAGE_LIGHTNING   = 0x100000,
    SITH_DAMAGE_LASER       = 0x200000,
    SITH_DAMAGE_RAZOR_ROCK  = 0x400000,
    SITH_DAMAGE_RAFT_LEAK   = 0x800000,
    SITH_DAMAGE_VEHICLE     = 0x2000000,
    SITH_DAMAGE_BONK        = 0x4000000,
    SITH_DAMAGE_IMP_BLAST   = 0x10000000,
    SITH_DAMAGE_COLD_WATER  = 0x40000000
} SithDamageType;

typedef enum eSithWeaponId {
    SITHWEAPON_NO_WEAPON     = 0,
    SITHWEAPON_FISTS         = 1,
    SITHWEAPON_WHIP          = 2,
    SITHWEAPON_PISTOL        = 3,
    SITHWEAPON_TOKAREV       = 4,
    SITHWEAPON_MAUSER        = 5,
    SITHWEAPON_SIMONOV       = 6,
    SITHWEAPON_MACHETE       = 7,
    SITHWEAPON_SUBMACHINE    = 8,
    SITHWEAPON_SHOTGUN       = 9,
    SITHWEAPON_BAZOOKA       = 10,
    SITHWEAPON_GRENADE       = 11,
    SITHWEAPON_SATCHEL       = 12,
    SITHWEAPON_ZIPPO         = 13,
    SITHWEAPON_IMP1          = 14,
    SITHWEAPON_IMP2          = 15,
    SITHWEAPON_IMP3          = 16,
    SITHWEAPON_IMP4          = 17,
    SITHWEAPON_IMP5          = 18,
    SITHWEAPON_COMFISTS      = 19,
    SITHWEAPON_COMTOKAREV    = 20,
    SITHWEAPON_COMMAUSER     = 21,
    SITHWEAPON_COMSIMONOV    = 22,
    SITHWEAPON_COMSUBMACHINE = 23,
    SITHWEAPON_COMSHOTGUN    = 24,
    SITHWEAPON_CHALK         = 47,
    SITHWEAPON_MIRROR        = 50
} SithWeaponId;

typedef enum eSithWeaponHolsterSlot {
    SITHWEAPON_HOLSTER_WHIP   = 1,
    SITHWEAPON_HOLSTER_PISTOL = 2,
    SITHWEAPON_HOLSTER_BACK   = 3
} SithWeaponHolsterSlot;

typedef enum eSithThingMoveStatus {
    SITHPLAYERMOVE_STILL                              = 0,
    SITHPLAYERMOVE_WALKING                            = 1,
    SITHPLAYERMOVE_RUNNING                            = 2,
    SITHPLAYERMOVE_CRAWL_STILL                        = 3,
    SITHPLAYERMOVE_CRAWL_MOVING                       = 4,
    SITHPLAYERMOVE_CRAWL_BACK                         = 5,
    SITHPLAYERMOVE_HANGING                            = 6,
    SITHPLAYERMOVE_PUSHING                            = 7,
    SITHPLAYERMOVE_PULLING                            = 8,
    SITHPLAYERMOVE_CLIMBIDLE                          = 9,
    SITHPLAYERMOVE_WHIPSWINGING                       = 10,
    SITHPLAYERMOVE_WHIPCLIMBIDLE                      = 11,
    SITHPLAYERMOVE_SWIMIDLE                           = 12,
    SITHPLAYERMOVE_JUMPFWD                            = 13,
    SITHPLAYERMOVE_JUMPUP                             = 14,
    SITHPLAYERMOVE_FALLING                            = 15,
    SITHPLAYERMOVE_LAND                               = 16,
    SITHPLAYERMOVE_JEEP_IMPACT                        = 17,
    SITHPLAYERMOVE_JUMP_READY                         = 18,
    SITHPLAYERMOVE_PUSHPULL_READY                     = 19,
    SITHPLAYERMOVE_MOUNTING_WALL                      = 20,
    SITHPLAYERMOVE_CLIMBING_UP                        = 22,
    SITHPLAYERMOVE_CLIMBING_DOWN                      = 23,
    SITHPLAYERMOVE_CLIMBING_LEFT                      = 24,
    SITHPLAYERMOVE_CLIMBING_RIGHT                     = 25,
    SITHPLAYERMOVE_PULLINGUP                          = 26,
    SITHPLAYERMOVE_PULLINGUP_1M                       = 27,
    SITHPLAYERMOVE_WHIP_CLIMB_START                   = 28,
    SITHPLAYERMOVE_WHIP_CLIMB_MOVING                  = 29,
    SITHPLAYERMOVE_MINECAR_IDLE                       = 30,
    SITHPLAYERMOVE_JEEP_STILL                         = 31,
    SITHPLAYERMOVE_RAFT_STILL                         = 32,
    SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_LEFT           = 33,
    SITHPLAYERMOVE_RAFT_PADDLE_FORWARD_RIGHT          = 34,
    SITHPLAYERMOVE_RAFT_TURN_LEFT                     = 35,
    SITHPLAYERMOVE_RAFT_TURN_RIGHT                    = 36,
    SITHPLAYERMOVE_RAFT_PADDLE_BACK_LEFT              = 37,
    SITHPLAYERMOVE_RAFT_PADDLE_BACK_RIGHT             = 38,
    SITHPLAYERMOVE_RAFT_STARTPADDLE_LEFT              = 39,
    SITHPLAYERMOVE_RAFT_ENDPADDLE_LEFT                = 40,
    SITHPLAYERMOVE_RAFT_ENDPADDLE_RIGHT               = 41,
    SITHPLAYERMOVE_RAFT_STARTPADDLE_RIGHT             = 42,
    SITHPLAYERMOVE_RAFT_PADDLERIGHT_STARTPADDLE_LEFT  = 43,
    SITHPLAYERMOVE_RAFT_PADDLE_LEFT_STARTPADDLE_RIGHT = 44,
    SITHPLAYERMOVE_RAFT_UNBOARD_PENDING               = 45,
    SITHPLAYERMOVE_RAFT_UNUSED_46                     = 46,
    SITHPLAYERMOVE_SLIDING                            = 47,
    SITHPLAYERMOVE_MINECAR_BOARDING                   = 48,
    SITHPLAYERMOVE_MINECAR_UNBOARDING_LEFT            = 49,
    SITHPLAYERMOVE_MINECAR_UNBOARDING_RIGHT           = 50,
    SITHPLAYERMOVE_MINECAR_DUCKING                    = 51,
    SITHPLAYERMOVE_MINECAR_DUCKED                     = 52,
    SITHPLAYERMOVE_MINECAR_GETTING_UP                 = 53,
    SITHPLAYERMOVE_JEEP_BOARDING                      = 54,
    SITHPLAYERMOVE_ROLLING_LEFT                       = 55,
    SITHPLAYERMOVE_ROLLING_RIGHT                      = 56,
    SITHPLAYERMOVE_STRAFING_LEFT                      = 57,
    SITHPLAYERMOVE_STRAFING_RIGHT                     = 58,
    SITHPLAYERMOVE_ACTIVATING                         = 59,
    SITHPLAYERMOVE_JUMPBACK                           = 61,
    SITHPLAYERMOVE_SLIDEDOWNFORWARD                   = 62,
    SITHPLAYERMOVE_STAND_TO_CRAWL                     = 64,
    SITHPLAYERMOVE_CRAWL_TO_STAND                     = 65,
    SITHPLAYERMOVE_JUMPROLLBACK                       = 66,
    SITHPLAYERMOVE_JUMPROLLFWD                        = 67,
    SITHPLAYERMOVE_CLIMB_DOWN_TO_MOUNT                = 68,
    SITHPLAYERMOVE_CLIMB_TO_HANG                      = 69,
    SITHPLAYERMOVE_RAFT_BOARDING                      = 70,
    SITHPLAYERMOVE_RAFT_UNBOARDING_LEFT               = 71,
    SITHPLAYERMOVE_RAFT_UNBOARDING_RIGHT              = 72,
    SITHPLAYERMOVE_RAFT_UNBOARD_START                 = 73,
    SITHPLAYERMOVE_TURNING_LEFT                       = 74,
    SITHPLAYERMOVE_TURNING_RIGHT                      = 75,
    SITHPLAYERMOVE_WALK2STAND                         = 76,
    SITHPLAYERMOVE_STAND2WALK                         = 77,
    SITHPLAYERMOVE_RUN2STAND                          = 78,
    SITHPLAYERMOVE_STAND2RUN                          = 79,
    SITHPLAYERMOVE_WALK2RUN                           = 80,
    SITHPLAYERMOVE_RUN2WALK                           = 81,
    SITHPLAYERMOVE_JEEP_AIRBORNE                      = 82,
    SITHPLAYERMOVE_JEEP_ROLLOVER_DEATH                = 83,
    SITHPLAYERMOVE_JEEP_FALL_DEATH                    = 84,
    SITHPLAYERMOVE_JEEP_UNBOARDING                    = 85,
    SITHPLAYERMOVE_JEWELFLYING                        = 87,
    SITHPLAYERMOVE_JEWELFLYING_HOVER                  = 88,
    SITHPLAYERMOVE_JEWELFLYING_LANDING                = 89,
    SITHPLAYERMOVE_SLIDEDOWNBACK                      = 90,
    SITHPLAYERMOVE_KNOCKEDOUT                         = 91,
    SITHPLAYERMOVE_JUMPLEFT                           = 92,
    SITHPLAYERMOVE_JUMPRIGHT                          = 93,
    SITHPLAYERMOVE_LEAPFWD                            = 94,
    SITHPLAYERMOVE_RUNOVER                            = 95,
    SITHPLAYERMOVE_TURNING_LEFT_45_DEGREES            = 96,
    SITHPLAYERMOVE_TURNING_RIGHT_45_DEGREES           = 97,
    SITHPLAYERMOVE_TURNING_LEFT_90_DEGREES            = 98,
    SITHPLAYERMOVE_TURNING_RIGHT_90_DEGREES           = 99,
    SITHPLAYERMOVE_TURNING_LEFT_135_DEGREES           = 100,
    SITHPLAYERMOVE_TURNING_RIGHT_135_DEGREES          = 101,
    SITHPLAYERMOVE_TURNING_180_DEGREES                = 102
} SithThingMoveStatus;

typedef enum eSithPuppetMoveMode {
    SITHPUPPET_MOVEMODE_NORMAL = 0,
    SITHPUPPET_MOVEMODE_SWIM   = 1,
    SITHPUPPET_MOVEMODE_CRAWL  = 2
} SithPuppetMoveMode;

typedef enum eSithPuppetSubMode {
    SITHPUPPETSUBMODE_STAND             = 1,
    SITHPUPPETSUBMODE_WALK              = 2,
    SITHPUPPETSUBMODE_RUN               = 3,
    SITHPUPPETSUBMODE_WALKBACK          = 4,
    SITHPUPPETSUBMODE_HOPBACK           = 5,
    SITHPUPPETSUBMODE_HOPLEFT           = 6,
    SITHPUPPETSUBMODE_HOPRIGHT          = 7,
    SITHPUPPETSUBMODE_STRAFELEFT        = 8,
    SITHPUPPETSUBMODE_STRAFERIGHT       = 9,
    SITHPUPPETSUBMODE_TURNLEFT          = 10,
    SITHPUPPETSUBMODE_TURNRIGHT         = 11,
    SITHPUPPETSUBMODE_SLIDEDOWNFWD      = 12,
    SITHPUPPETSUBMODE_SLIDEDOWNBACK     = 13,
    SITHPUPPETSUBMODE_LEAP              = 14,
    SITHPUPPETSUBMODE_JUMPREADY         = 15,
    SITHPUPPETSUBMODE_JUMPUP            = 16,
    SITHPUPPETSUBMODE_JUMPFWD           = 17,
    SITHPUPPETSUBMODE_RISING            = 18,
    SITHPUPPETSUBMODE_FALL              = 19,
    SITHPUPPETSUBMODE_DEATH             = 20,
    SITHPUPPETSUBMODE_DEATH2            = 21,
    SITHPUPPETSUBMODE_FIDGET            = 22,
    SITHPUPPETSUBMODE_FIDGET2           = 23,
    SITHPUPPETSUBMODE_PICKUP            = 24,
    SITHPUPPETSUBMODE_PUSHPULLREADY     = 25,
    SITHPUPPETSUBMODE_PUSHITEM          = 26,
    SITHPUPPETSUBMODE_PULLITEM          = 27,
    SITHPUPPETSUBMODE_MOUNTLEDGE        = 28,
    SITHPUPPETSUBMODE_GRABLEDGE         = 29,
    SITHPUPPETSUBMODE_HANGLEDGE         = 30,
    SITHPUPPETSUBMODE_HANGSHIMLEFT      = 31,
    SITHPUPPETSUBMODE_HANGSHIMRIGHT     = 32,
    SITHPUPPETSUBMODE_MOUNTWALL         = 33,
    SITHPUPPETSUBMODE_CLIMBWALLIDLE     = 34,
    SITHPUPPETSUBMODE_CLIMBWALLUP       = 35,
    SITHPUPPETSUBMODE_CLIMBWALLDOWN     = 36,
    SITHPUPPETSUBMODE_CLIMBWALLLEFT     = 37,
    SITHPUPPETSUBMODE_CLIMBWALLRIGHT    = 38,
    SITHPUPPETSUBMODE_CLIMBPULLINGUP    = 39,
    SITHPUPPETSUBMODE_WHIPCLIMBMOUNT    = 40,
    SITHPUPPETSUBMODE_WHIPCLIMBIDLE     = 41,
    SITHPUPPETSUBMODE_WHIPCLIMBUP       = 42,
    SITHPUPPETSUBMODE_WHIPCLIMBDOWN     = 43,
    SITHPUPPETSUBMODE_WHIPCLIMBLEFT     = 44,
    SITHPUPPETSUBMODE_WHIPCLIMBRIGHT    = 45,
    SITHPUPPETSUBMODE_WHIPCLIMBDISMOUNT = 46,
    SITHPUPPETSUBMODE_WHIPSWINGMOUNT    = 47,
    SITHPUPPETSUBMODE_WHIPSWING         = 48,
    SITHPUPPETSUBMODE_MOUNTFROMWATER    = 49,
    SITHPUPPETSUBMODE_DIVEFROMSURFACE   = 50,
    SITHPUPPETSUBMODE_MOUNT1MSTEP       = 51,
    SITHPUPPETSUBMODE_MOUNT2MLEDGE      = 52,
    SITHPUPPETSUBMODE_JUMPROLLBACK      = 53,
    SITHPUPPETSUBMODE_JUMPROLLFWD       = 54,
    SITHPUPPETSUBMODE_LAND              = 55,
    SITHPUPPETSUBMODE_HITHEADL          = 56,
    SITHPUPPETSUBMODE_HITHEADR          = 57,
    SITHPUPPETSUBMODE_HITSIDEL          = 58,
    SITHPUPPETSUBMODE_HITSIDER          = 59,
    SITHPUPPETSUBMODE_ACTIVATE          = 60,
    SITHPUPPETSUBMODE_ACTIVATEHIGH      = 61,
    SITHPUPPETSUBMODE_DRAWWEAPON        = 62,
    SITHPUPPETSUBMODE_AIMWEAPON         = 63,
    SITHPUPPETSUBMODE_HOLSTERWEAPON     = 64,
    SITHPUPPETSUBMODE_FIRE              = 65,
    SITHPUPPETSUBMODE_FIRE2             = 66,
    SITHPUPPETSUBMODE_FIRE3             = 67,
    SITHPUPPETSUBMODE_FIRE4             = 68,
    SITHPUPPETSUBMODE_STAND2WALK        = 69,
    SITHPUPPETSUBMODE_WALK2STAND        = 70,
    SITHPUPPETSUBMODE_STAND2CRAWL       = 71,
    SITHPUPPETSUBMODE_CRAWL2STAND       = 72,
    SITHPUPPETSUBMODE_WALK2ATTACK       = 73,
    SITHPUPPETSUBMODE_VICTORY           = 74,
    SITHPUPPETSUBMODE_HIT               = 75,
    SITHPUPPETSUBMODE_HIT2              = 76,
    SITHPUPPETSUBMODE_GRABARMS          = 77,
    SITHPUPPETSUBMODE_RESERVED          = 78,
    SITHPUPPETSUBMODE_CLIMBTOCLIMB      = 79,
    SITHPUPPETSUBMODE_CLIMBTOHANG       = 80,
    SITHPUPPETSUBMODE_LEAPLEFT          = 81,
    SITHPUPPETSUBMODE_LEAPRIGHT         = 82,
    SITHPUPPETSUBMODE_FALLFORWARD       = 83
} SithPuppetSubMode;

typedef enum eSithSoundClassMode {
    SITHSOUNDCLASS_CREATE         = 1,
    SITHSOUNDCLASS_ACTIVATE       = 2,
    SITHSOUNDCLASS_STARTMOVE      = 3,
    SITHSOUNDCLASS_STOPMOVE       = 4,
    SITHSOUNDCLASS_MOVING         = 5,
    SITHSOUNDCLASS_LWALKHARD      = 6,
    SITHSOUNDCLASS_RWALKHARD      = 7,
    SITHSOUNDCLASS_LRUNHARD       = 8,
    SITHSOUNDCLASS_RRUNHARD       = 9,
    SITHSOUNDCLASS_LWALKMETAL     = 10,
    SITHSOUNDCLASS_RWALKMETAL     = 11,
    SITHSOUNDCLASS_LRUNMETAL      = 12,
    SITHSOUNDCLASS_RRUNMETAL      = 13,
    SITHSOUNDCLASS_LWALKWATER     = 14,
    SITHSOUNDCLASS_RWALKWATER     = 15,
    SITHSOUNDCLASS_LRUNWATER      = 16,
    SITHSOUNDCLASS_RRUNWATER      = 17,
    SITHSOUNDCLASS_LWALKPUDDLE    = 18,
    SITHSOUNDCLASS_RWALKPUDDLE    = 19,
    SITHSOUNDCLASS_LRUNPUDDLE     = 20,
    SITHSOUNDCLASS_RRUNPUDDLE     = 21,
    SITHSOUNDCLASS_LWALKEARTH     = 22,
    SITHSOUNDCLASS_RWALKEARTH     = 23,
    SITHSOUNDCLASS_LRUNEARTH      = 24,
    SITHSOUNDCLASS_RRUNEARTH      = 25,
    SITHSOUNDCLASS_LWALKSNOW      = 26,
    SITHSOUNDCLASS_RWALKSNOW      = 27,
    SITHSOUNDCLASS_LRUNSNOW       = 28,
    SITHSOUNDCLASS_RRUNSNOW       = 29,
    SITHSOUNDCLASS_LWALKWOOD      = 30,
    SITHSOUNDCLASS_RWALKWOOD      = 31,
    SITHSOUNDCLASS_LRUNWOOD       = 32,
    SITHSOUNDCLASS_RRUNWOOD       = 33,
    SITHSOUNDCLASS_LWALKHARDECHO  = 34,
    SITHSOUNDCLASS_RWALKHARDECHO  = 35,
    SITHSOUNDCLASS_LRUNHARDECHO   = 36,
    SITHSOUNDCLASS_RRUNHARDECHO   = 37,
    SITHSOUNDCLASS_LWALKWOODECHO  = 38,
    SITHSOUNDCLASS_RWALKWOODECHO  = 39,
    SITHSOUNDCLASS_LRUNWOODECHO   = 40,
    SITHSOUNDCLASS_RRUNWOODECHO   = 41,
    SITHSOUNDCLASS_LWALKEARTHECHO = 42,
    SITHSOUNDCLASS_RWALKEARTHECHO = 43,
    SITHSOUNDCLASS_LRUNEARTHECHO  = 44,
    SITHSOUNDCLASS_RRUNEARTHECHO  = 45,
    SITHSOUNDCLASS_LWALKAET       = 46,
    SITHSOUNDCLASS_RWALKAET       = 47,
    SITHSOUNDCLASS_LRUNAET        = 48,
    SITHSOUNDCLASS_RRUNAET        = 49,
    SITHSOUNDCLASS_ENTERWATER     = 50,
    SITHSOUNDCLASS_ENTERWATERSLOW = 51,
    SITHSOUNDCLASS_EXITWATER      = 52,
    SITHSOUNDCLASS_EXITWATERSLOW  = 53,
    SITHSOUNDCLASS_LSWIMSURFACE   = 54,
    SITHSOUNDCLASS_RSWIMSURFACE   = 55,
    SITHSOUNDCLASS_TREADSURFACE   = 56,
    SITHSOUNDCLASS_LSWIMUNDER     = 57,
    SITHSOUNDCLASS_RSWIMUNDER     = 58,
    SITHSOUNDCLASS_TREADUNDER     = 59,
    SITHSOUNDCLASS_JUMP           = 60,
    SITHSOUNDCLASS_JUMPMETAL      = 61,
    SITHSOUNDCLASS_JUMPWATER      = 62,
    SITHSOUNDCLASS_JUMPEARTH      = 63,
    SITHSOUNDCLASS_JUMPSNOW       = 64,
    SITHSOUNDCLASS_JUMPWOOD       = 65,
    SITHSOUNDCLASS_JUMPHARDECHO   = 66,
    SITHSOUNDCLASS_JUMPWOODECHO   = 67,
    SITHSOUNDCLASS_JUMPEARTHECHO  = 68,
    SITHSOUNDCLASS_JUMPAET        = 69,
    SITHSOUNDCLASS_LANDHARD       = 70,
    SITHSOUNDCLASS_LANDMETAL      = 71,
    SITHSOUNDCLASS_LANDWATER      = 72,
    SITHSOUNDCLASS_LANDPUDDLE     = 73,
    SITHSOUNDCLASS_LANDEARTH      = 74,
    SITHSOUNDCLASS_LANDSNOW       = 75,
    SITHSOUNDCLASS_LANDWOOD       = 76,
    SITHSOUNDCLASS_LANDHARDECHO   = 77,
    SITHSOUNDCLASS_LANDWOODECHO   = 78,
    SITHSOUNDCLASS_LANDEARTHECHO  = 79,
    SITHSOUNDCLASS_LANDAET        = 80,
    SITHSOUNDCLASS_LANDHURT       = 81,
    SITHSOUNDCLASS_HITHARD        = 82,
    SITHSOUNDCLASS_HITMETAL       = 83,
    SITHSOUNDCLASS_HITEARTH       = 84,
    SITHSOUNDCLASS_DEFLECTED      = 85,
    SITHSOUNDCLASS_SCRAPEHARD     = 86,
    SITHSOUNDCLASS_SCRAPEMETAL    = 87,
    SITHSOUNDCLASS_SCRAPEEARTH    = 88,
    SITHSOUNDCLASS_HITDAMAGED     = 89,
    SITHSOUNDCLASS_FALLING        = 90,
    SITHSOUNDCLASS_CORPSEHIT      = 91,
    SITHSOUNDCLASS_HURTIMPACT     = 92,
    SITHSOUNDCLASS_HURTENERGY     = 93,
    SITHSOUNDCLASS_HURTFIRE       = 94,
    SITHSOUNDCLASS_HURTFISTS      = 95,
    SITHSOUNDCLASS_HURTMACHETE    = 96,
    SITHSOUNDCLASS_DROWNING       = 97,
    SITHSOUNDCLASS_DEATH1         = 98,
    SITHSOUNDCLASS_DEATH2         = 99,
    SITHSOUNDCLASS_DEATHUNDER     = 100,
    SITHSOUNDCLASS_DROWNED        = 101,
    SITHSOUNDCLASS_SPLATTERED     = 102,
    SITHSOUNDCLASS_PANT           = 103,
    SITHSOUNDCLASS_BREATH         = 104,
    SITHSOUNDCLASS_GASP           = 105,
    SITHSOUNDCLASS_FIRE1          = 106,
    SITHSOUNDCLASS_FIRE2          = 107,
    SITHSOUNDCLASS_FIRE3          = 108,
    SITHSOUNDCLASS_FIRE4          = 109,
    SITHSOUNDCLASS_CURIOUS        = 110,
    SITHSOUNDCLASS_ALERT          = 111,
    SITHSOUNDCLASS_IDLE           = 112,
    SITHSOUNDCLASS_GLOAT          = 113,
    SITHSOUNDCLASS_FEAR           = 114,
    SITHSOUNDCLASS_BOAST          = 115,
    SITHSOUNDCLASS_SLIDE1         = 116,
    SITHSOUNDCLASS_VICTORY        = 117,
    SITHSOUNDCLASS_HELP           = 118,
    SITHSOUNDCLASS_FLEE           = 119,
    SITHSOUNDCLASS_SEARCH         = 120,
    SITHSOUNDCLASS_CALM           = 121,
    SITHSOUNDCLASS_SURPRISE       = 122,
    SITHSOUNDCLASS_RESERVED1      = 123,
    SITHSOUNDCLASS_RESERVED2      = 124,
    SITHSOUNDCLASS_RESERVED3      = 125,
    SITHSOUNDCLASS_RESERVED4      = 126,
    SITHSOUNDCLASS_RESERVED5      = 127,
    SITHSOUNDCLASS_RESERVED6      = 128,
    SITHSOUNDCLASS_RESERVED7      = 129,
    SITHSOUNDCLASS_RESERVED8      = 130,
    SITHSOUNDCLASS_STAND2WALK     = 131,
    SITHSOUNDCLASS_WALK2STAND     = 132,
    SITHSOUNDCLASS_CLIMBHANDLEFT  = 133,
    SITHSOUNDCLASS_CLIMBHANDRIGHT = 134,
    SITHSOUNDCLASS_CLIMBHORIZ     = 135,
    SITHSOUNDCLASS_CLIMBONTO      = 136,
    SITHSOUNDCLASS_CLIMBDOWNONTO  = 137,
    SITHSOUNDCLASS_LSWIMAET       = 138,
    SITHSOUNDCLASS_RSWIMAET       = 139,
    SITHSOUNDCLASS_TREADAET       = 140
} SithSoundClassMode;

typedef enum eSithCameraType {
    SITHCAMERA_INTERNAL     = 0x1,
    SITHCAMERA_UNUSED_2     = 0x2,
    SITHCAMERA_EXTERNAL     = 0x4,
    SITHCAMERA_CINEMATIC    = 0x8,
    SITHCAMERA_UNKNOWN_10   = 0x10,
    SITHCAMERA_IDLE         = 0x20,
    SITHCAMERA_CLOSE_FOLLOW = 0x40,
    SITHCAMERA_ORBITAL      = 0x80,
    SITHCAMERA_EXTERNAL_AIM = 0x100,
    SITHCAMERA_FOLLOW       = 0x200
} SithCameraType;

typedef enum eSithCameraFollowFlags {
    SITHCAMERA_FOLLOW_INITIALIZED         = 0x0001,
    SITHCAMERA_FOLLOW_RESTORE_SNAP        = 0x0002,
    SITHCAMERA_FOLLOW_FREELOOK            = 0x0004,
    SITHCAMERA_FOLLOW_TARGETLOCK          = 0x0008,
    SITHCAMERA_FOLLOW_ACTOR_AUTO          = 0x0010,
    SITHCAMERA_FOLLOW_CLIMB_1M            = 0x0020,
    SITHCAMERA_FOLLOW_CLIMB_2M            = 0x0040,
    SITHCAMERA_FOLLOW_CLIMB_ALIGN         = 0x0080,
    SITHCAMERA_FOLLOW_TURN_ALIGN          = 0x0100,
    SITHCAMERA_FOLLOW_PRESET_DIR          = 0x0200,
    SITHCAMERA_FOLLOW_OBSTRUCTED          = 0x0400,
    SITHCAMERA_FOLLOW_RUNNING_TOWARD_CAM  = 0x0800,
    SITHCAMERA_FOLLOW_FAST_DIST_BLEND     = 0x1000,
    SITHCAMERA_FOLLOW_FORCE_DIST_UPDATE   = 0x2000,
    SITHCAMERA_FOLLOW_PATH_AVOID          = 0x4000,
    SITHCAMERA_FOLLOW_CUSTOM_LOOK_ACTIVE  = 0x8000
} SithCameraFollowFlags;

typedef enum eSithMineCarType {
    SITHMINECAR_BOULDER      = 0,
    SITHMINECAR_PLAYER       = 1,
    SITHMINECAR_DEFAULT      = 2,
    SITHMINECAR_KILLTRUCK_AI = 3,
    SITHMINECAR_JEEP_AI      = 4,
    SITHMINECAR_MINECAR_AI   = 5,
    SITHMINECAR_TRUCK_AI     = 6
} SithMineCarType;

typedef enum eSithMineCarTurnState {
    SITHMINECAR_TURN_STRAIGHT    = 0,
    SITHMINECAR_TURN_LEFT_START  = 1,
    SITHMINECAR_TURN_LEFT        = 2,
    SITHMINECAR_TURN_RIGHT_START = 3,
    SITHMINECAR_TURN_RIGHT       = 4,
    SITHMINECAR_TURN_END         = 5
} SithMineCarTurnState;

typedef enum eSithLocalVelocityAxis {
    SITH_LOCAL_AXIS_RIGHT   = 0,
    SITH_LOCAL_AXIS_FORWARD = 1,
    SITH_LOCAL_AXIS_UP      = 2
} SithLocalVelocityAxis;

typedef enum eSithJumpDirection {
    SITH_JUMP_DIR_BACK          = -1,
    SITH_JUMP_DIR_UP            = 0,
    SITH_JUMP_DIR_FWD           = 1,
    SITH_JUMP_DIR_BACK_IMPULSE  = 2,
    SITH_JUMP_DIR_LEFT_IMPULSE  = 3,
    SITH_JUMP_DIR_RIGHT_IMPULSE = 4,
    SITH_JUMP_DIR_FWD_IMPULSE   = 99
} SithJumpDirection;

typedef enum eSithClimbDirection {
    SITH_CLIMB_DIR_UP    = 1,
    SITH_CLIMB_DIR_DOWN  = 2,
    SITH_CLIMB_DIR_RIGHT = 3,
    SITH_CLIMB_DIR_LEFT  = 4
} SithClimbDirection;

typedef enum eSithClimbProbeState {
    SITH_CLIMB_PROBE_NONE            = 0,
    SITH_CLIMB_PROBE_WALL_DOWN       = 1,
    SITH_CLIMB_PROBE_LEDGE_HANG      = 2,
    SITH_CLIMB_PROBE_SLOPE_WALL_DOWN = 3,
    SITH_CLIMB_PROBE_WALL_MOUNT      = 4
} SithClimbProbeState;

typedef enum eSithBoardVehicleType {
    SITH_BOARD_VEHICLE_NONE    = 0,
    SITH_BOARD_VEHICLE_JEEP    = 1,
    SITH_BOARD_VEHICLE_RAFT    = 2,
    SITH_BOARD_VEHICLE_MINECAR = 3
} SithBoardVehicleType;

typedef enum eSithActivatePromptMask {
    SITH_ACTIVATE_PROMPT_ICON_12 = 0x20,
    SITH_ACTIVATE_PROMPT_ICON_14 = 0x100,
    SITH_ACTIVATE_PROMPT_ICON_2  = 0x120,
    SITH_ACTIVATE_PROMPT_ICON_13 = 0x200000,
    SITH_ACTIVATE_PROMPT_ICON_4  = 0x200020
} SithActivatePromptMask;

typedef enum eSithSoundChannelKind {
    SITH_SOUND_KIND_FX     = 0,
    SITH_SOUND_KIND_SEQ    = 1,
    SITH_SOUND_KIND_STREAM = 2
} SithSoundChannelKind;

typedef enum eSithRotateAxis {
    SITH_ROTATE_AXIS_PITCH = 0,
    SITH_ROTATE_AXIS_YAW   = 1,
    SITH_ROTATE_AXIS_ROLL  = 2
} SithRotateAxis;

typedef enum eSithQuetzAnimMode {
    SITH_QUETZ_ANIM_NONE         = 0,
    SITH_QUETZ_ANIM_STRIKE       = 1,
    SITH_QUETZ_ANIM_LUNGE_SPIT   = 2,
    SITH_QUETZ_ANIM_THRASH_LONG  = 3,
    SITH_QUETZ_ANIM_JAW_HOLD     = 4,
    SITH_QUETZ_ANIM_THRASH_SHORT = 5
} SithQuetzAnimMode;

typedef enum eSithSpriteTintStyle {
    SITH_SPRITE_TINT_RAINBOW_GLOW_3C = 0x3C,
    SITH_SPRITE_TINT_RAINBOW_GLOW_3E = 0x3E,
    SITH_SPRITE_TINT_RAINBOW_GLOW_3F = 0x3F,
    SITH_SPRITE_TINT_RAINBOW_GLOW_40 = 0x40,
    SITH_SPRITE_TINT_RAINBOW_GLOW_41 = 0x41,
    SITH_SPRITE_TINT_FLAME_FLICKER   = 0x7C
} SithSpriteTintStyle;

/* ============================================================================
 * Verified Sith Engine Bitflag Constants (N64-calibrated)
 * ============================================================================ */

/* SithThing.flagsU.flags (offset 0x00) */
#define SITH_TF_EMITLIGHT              0x00000001
#define SITH_TF_DESTROYED              0x00000002
#define SITH_TF_NOWEAPONCOLLIDE        0x00000004
#define SITH_TF_WHIPCLIMB              0x00000008
#define SITH_TF_INVISIBLE              0x00000010
#define SITH_TF_ACTIVATE_PROMPT_BIT0   0x00000020
#define SITH_TF_STANDON                0x00000040
#define SITH_TF_MOUNTABLE              0x00000080
#define SITH_TF_ACTIVATE_PROMPT_BIT1   0x00000100
#define SITH_TF_DYING                  0x00000200
#define SITH_TF_COGLINKED              0x00000400
#define SITH_TF_NOCRUSH                0x00000800
#define SITH_TF_CLIMB_1M_OVERRIDE      0x00001000
#define SITH_TF_WOOD                   0x00002000
#define SITH_TF_LIGHT_REGISTERED       0x00004000
#define SITH_TF_JEEPSTOP               0x00008000
#define SITH_TF_SNOW                   0x00010000
#define SITH_TF_PULSESET               0x00020000
#define SITH_TF_TIMERSET               0x00040000
#define SITH_TF_DISABLED               0x00080000
#define SITH_TF_SEEN                   0x00100000
#define SITH_TF_ACTIVATE_PROMPT_BIT2   0x00200000
#define SITH_TF_METAL                  0x00400000
#define SITH_TF_EARTH                  0x00800000
#define SITH_TF_NOSOUND                0x01000000
#define SITH_TF_SUBMERGED              0x02000000
#define SITH_TF_CLIMBCRATE             0x04000000
#define SITH_TF_WATERDESTROYED         0x08000000
#define SITH_TF_AIRDESTROYED           0x10000000
#define SITH_TF_SPLASH                 0x20000000
#define SITH_TF_MOVABLE                0x40000000
#define SITH_TF_WHIPSWING              0x80000000U
#define SITH_TF_ACTIVATE_PROMPT_MASK   (SITH_TF_ACTIVATE_PROMPT_BIT0 | SITH_TF_ACTIVATE_PROMPT_BIT1 | SITH_TF_ACTIVATE_PROMPT_BIT2)

/* SithThing physics flags (flags3U.flags3 @ +0x184 / SithPhysicsInfo.flagsU.flags) */
#define SITH_PF_USEGRAVITY             0x00000001
#define SITH_PF_USETHRUST              0x00000002
#define SITH_PF_ALIGNSURFACE           0x00000010
#define SITH_PF_SURFACEBOUNCE          0x00000020
#define SITH_PF_FLOORSTICK             0x00000040
#define SITH_PF_WALLSTICK              0x00000080
#define SITH_PF_ALIGNED                0x00000100
#define SITH_PF_ALIGNUP                0x00000800
#define SITH_PF_USEANGULARTHRUST       0x00001000
#define SITH_PF_FLY                    0x00002000
#define SITH_PF_USEBLASTFORCE          0x00004000
#define SITH_PF_SKIP_DRAG_ONCE         0x00008000
#define SITH_PF_CROUCHING              0x00010000
#define SITH_PF_STARTORIENTMOVE        0x00020000
#define SITH_PF_PARTIALGRAVITY         0x00040000
#define SITH_PF_ONWATERSURFACE         0x00100000
#define SITH_PF_NOTHRUST               0x00400000
#define SITH_PF_NOUPDATE               0x00800000
#define SITH_PF_MINECAR                0x01000000
#define SITH_PF_RAFT                   0x02000000
#define SITH_PF_JEEP                   0x04000000
#define SITH_PF_NEAR_WATER_SURFACE     0x08000000
#define SITH_PF_VEHICLE_MASK           (SITH_PF_MINECAR | SITH_PF_RAFT | SITH_PF_JEEP)

/* SithThing.attachFlags (offset 0xBC) */
#define SITH_ATTACH_SURFACE            0x0001
#define SITH_ATTACH_THINGFACE          0x0002
#define SITH_ATTACH_THING              0x0004
#define SITH_ATTACH_NOMOVE             0x0008
#define SITH_ATTACH_CLIMBSURFACE       0x0010
#define SITH_ATTACH_THINGCLIMBWHIP     0x0020
#define SITH_ATTACH_TAIL               0x0040

/* SithThing collide type (offset 0xB8) */
#define SITH_COLLIDE_NONE              0
#define SITH_COLLIDE_SPHERE            1
#define SITH_COLLIDE_FACE              3
#define SITH_COLLIDE_NUMTYPES          4

/* Collision hit result flags */
#define SITHCOLLISION_THING            0x01
#define SITHCOLLISION_WORLD            0x02
#define SITHCOLLISION_FACEEDGE         0x08
#define SITHCOLLISION_ADJOINTOUCH      0x20
#define SITHCOLLISION_ADJOINCROSS      0x40

/* Collision query searchFlags */
#define SITH_COLLSEARCH_NOTHINGS       0x0001
#define SITH_COLLSEARCH_NOADJOINRAY    0x0002
#define SITH_COLLSEARCH_NOSURFACES     0x0004
#define SITH_COLLSEARCH_MOUNTABLE      0x0008
#define SITH_COLLSEARCH_STANDON        0x0010
#define SITH_COLLSEARCH_NOPARENT       0x0040
#define SITH_COLLSEARCH_SPHEREONLY     0x0080
#define SITH_COLLSEARCH_PASSABLE_COL   0x0200
#define SITH_COLLSEARCH_BACKFACE       0x0400
#define SITH_COLLSEARCH_COGONLY        0x2000
#define SITH_COLLSEARCH_SOLIDWORLDONLY 0x4000
#define SITH_COLLSEARCH_NOCLAMPDIST    0x8000

/* SithSectorRec.flags (offset 0x00) */
#define SITH_SECTOR_UNDERWATER         0x0002
#define SITH_SECTOR_COGLINKED          0x0004
#define SITH_SECTOR_USETHRUST          0x0008
#define SITH_SECTOR_NOACTORENTER       0x0020
#define SITH_SECTOR_FALLDEATH          0x0040
#define SITH_SECTOR_ADJOINSOFF         0x0080
#define SITH_SECTOR_AETHERIUM          0x0100
#define SITH_SECTOR_HAS_SKY            0x0200
#define SITH_SECTOR_SKIP_LIGHT_SPHERE  0x0800
#define SITH_SECTOR_HASCOLLIDEBOX      0x1000
#define SITH_SECTOR_SEEN               0x4000

/* SithSurfRec.flags (offset 0x00) */
#define SITH_SURFACE_ISFLOOR           0x00000001
#define SITH_SURFACE_COGLINKED         0x00000002
#define SITH_SURFACE_COLLISION         0x00000004
#define SITH_SURFACE_NOAIMOVE          0x00000008
#define SITH_SURFACE_AETHERIUM         0x00000080
#define SITH_SURFACE_KILLFLOOR         0x00001000
#define SITH_SURFACE_CLIMBABLE         0x00002000
#define SITH_SURFACE_TRACK             0x00004000
#define SITH_SURFACE_ADJOIN_PASSABLE   0x00008000
#define SITH_SURFACE_METAL             0x00010000
#define SITH_SURFACE_WATER             0x00020000
#define SITH_SURFACE_SHALLOWWATER      0x00040000
#define SITH_SURFACE_EARTH             0x00080000
#define SITH_SURFACE_LAVA              0x00200000
#define SITH_SURFACE_SNOW              0x00400000
#define SITH_SURFACE_WOOD              0x00800000
#define SITH_SURFACE_LEDGE             0x01000000
#define SITH_SURFACE_WATERLEDGE        0x02000000
#define SITH_SURFACE_ECHO              0x20000000
#define SITH_SURFACE_WOODECHO          0x40000000
#define SITH_SURFACE_EARTHECHO         0x80000000U

/* N64 adjoin & packed portal flags */
#define SITH_ADJOIN_VISIBLE            0x01
#define SITH_ADJOIN_MOVE               0x02
#define SITH_ADJOIN_NOPLAYERMOVE       0x10
#define SITH_ADJOIN_SECTORSET          0x20
#define SITH_PORTAL_BLOCKED            0x10000000U
#define SITH_PORTAL_HIDDEN             0x20000000U
#define SITH_PORTAL_LIST_END           0x80000000U

/* SithThing.flags2U.flags2 (offset 0x104): Actor/Player flags */
#define SITH_AF_CANROTATEHEAD          0x00000001
#define SITH_AF_INVULNERABLE           0x00000008
#define SITH_AF_VIEWCENTRED            0x00000010
#define SITH_AF_EXPLODE_WHEN_KILLED    0x00000020
#define SITH_AF_BREATHEUNDERWATER      0x00000040
#define SITH_AF_INVISIBLE              0x00000080
#define SITH_AF_DROID                  0x00000100
#define SITH_AF_BOSS                   0x00000200
#define SITH_AF_DEAF                   0x00000400
#define SITH_AF_BLIND                  0x00000800
#define SITH_AF_SEEINVISIBLE           0x00001000
#define SITH_AF_POISONED               0x00002000
#define SITH_AF_FASTMOVE15             0x00004000
#define SITH_AF_FASTMOVE10             0x00008000
#define SITH_AF_NOSLOPEMOVE            0x00010000
#define SITH_AF_DELAYFIRE              0x00020000
#define SITH_AF_IMMOBILE               0x00040000
#define SITH_AF_NOUNDERWATERFIRE       0x00080000
#define SITH_AF_NOTARGET               0x00100000
#define SITH_AF_CONTROLSDISABLED       0x00200000
#define SITH_AF_FALLKILLED             0x00400000
#define SITH_AF_FULLDAMAGE             0x01000000
#define SITH_AF_SEEINDARK              0x02000000
#define SITH_AF_HUMAN                  0x08000000
#define SITH_AF_FLYERMOVE              0x10000000
#define SITH_AF_ELECTRICWHIP           0x40000000

/* SithThing.flags2U.flags2: Weapon flags (type == SITH_THING_WEAPON) */
#define SITH_WF_NOSHOOTERDAMAGE              0x00000001
#define SITH_WF_FACEHITEXPLODE               0x00000004
#define SITH_WF_THINGHITEXPLODE              0x00000008
#define SITH_WF_ATTACHFACE                   0x00000080
#define SITH_WF_EXPLODE                      0x00000100
#define SITH_WF_DAMAGEDESTROY                0x00000200
#define SITH_WF_PROXIMITY                    0x00001000
#define SITH_WF_INSTANTIMPACT                0x00002000
#define SITH_WF_DAMAGEDECAY                  0x00004000
#define SITH_WF_AITARGETNODODGE              0x00020000
#define SITH_WF_DECAYEMITSOUNDAWARENESSEVENT 0x00040000
#define SITH_WF_SURFACERICOCHET              0x00080000
#define SITH_WF_EMITAITARGETEDEVENT          0x00200000
#define SITH_WF_ACTORKILLDESTROY             0x00400000
#define SITH_WF_MOPHIABOMB                   0x00800000

/* SithThing.flags2U.explosionFlags: Explosion flags (type == SITH_THING_EXPLOSION) */
#define SITH_EF_ANIMATESPRITE          0x0001
#define SITH_EF_BLASTPHASE             0x0002
#define SITH_EF_RANDOMROLL             0x0020
#define SITH_EF_NOSHOOTERDAMAGE        0x0040
#define SITH_EF_UPDATEDEBRISMATERIAL   0x0400
#define SITH_EF_EXPAND                 0x0800
#define SITH_EF_FADE                   0x1000

/* SithSurfRec.nrm_idx 14-bit normal table index mask */
#define SITH_SURF_NRM_IDX_MASK         0x3FFF

/* Recover enclosing SithThing* from its embedded +0x104 actor/sound sub-record pointer */
#define SITH_THING_FROM_ACTOR_SUB(p)   ((SithThing *)((s8 *)(p) - 0x104))

/* Canonical Sith AI mode & submode bitflags (SithAIControlBlock.modeU / submodeU) */
typedef enum eSithAIMode {
    SITHAI_MODE_MOVING                = 0x01,
    SITHAI_MODE_ATTACKING             = 0x02,
    SITHAI_MODE_SEARCHING             = 0x04,
    SITHAI_MODE_TURNING               = 0x08,
    SITHAI_MODE_DODGING               = 0x10,
    SITHAI_MODE_TOUGHSKIN             = 0x20,
    SITHAI_MODE_NOCHECKFORCLIFF       = 0x40,
    SITHAI_MODE_LOOKING               = 0x80,
    SITHAI_MODE_BLOCK                 = 0x100,
    SITHAI_MODE_ACTIVE                = 0x200,
    SITHAI_MODE_TARGETVISIBLE         = 0x400,
    SITHAI_MODE_FLEEING               = 0x800,
    SITHAI_MODE_SLEEPING              = 0x1000,
    SITHAI_MODE_DISABLED              = 0x2000,
    SITHAI_MODE_CIRCLESTRAFING        = 0x4000,
    SITHAI_MODE_MATCH_GOAL_VEL        = 0x8000,
    SITHAI_MODE_WANTALLEVENTS         = 0x10000,
    SITHAI_MODE_LOSTSIGHTOFGOAL       = 0x20000,
    SITHAI_MODE_INSTINCTUSEWPNTS      = 0x40000,
    SITHAI_MODE_CHASE_GOAL            = 0x80000,
    SITHAI_MODE_WALLCRAWLING          = 0x200000,
    SITHAI_MODE_HUNTING               = 0x800000,
    SITHAI_MODE_NOCHASING             = 0x2000000,
    SITHAI_MODE_TRAVERSEWPNTS         = 0x4000000,
    SITHAI_MODE_ARMOREDSKIN           = 0x8000000,
    SITHAI_MODE_FLEEINGTOWAYPOINT     = 0x10000000,
    SITHAI_MODE_IGNORE_AWARENESS_PATH = 0x20000000
} SithAIMode;

#define SITHAI_SUBMODE_WAIT_ALIGN                0x00000010
#define SITHAI_SUBMODE_SKIPCHECKFIREFOV          0x00000020
#define SITHAI_SUBMODE_FIREADDEYEOFFSET          0x00000040
#define SITHAI_SUBMODE_LOOK_AT_MOVEPOS           0x00000100
#define SITHAI_SUBMODE_CONTINUOUSMOTION          0x00000200
#define SITHAI_SUBMODE_HEADTRACK_TARGET          0x00000400
#define SITHAI_SUBMODE_HEADTRACKINGMOTION        0x00001000
#define SITHAI_SUBMODE_BODYTRACKINGMOTION        0x00002000
#define SITHAI_SUBMODE_CONTINUOUSWPNTMOTION      0x00008000
#define SITHAI_SUBMODE_SEMICONTINUOUSWPNTMOTION  0x00010000
#define SITHAI_SUBMODE_SEMICONTINUOUSMOTION      0x00020000
#define SITHAI_SUBMODE_QUICKMODEFADE             0x00040000
#define SITHAI_SUBMODE_SLOWMODEFADE              0x00080000
#define SITHAI_SUBMODE_USEMATCHVELOCITY          0x00100000
#define SITHAI_SUBMODE_SWIMNEARSURFACE           0x00200000
#define SITHAI_SUBMODE_HALVE_FOLLOW_DIST         0x00400000
#define SITHAI_SUBMODE_ALLOWSTEPTHING            0x00800000
#define SITHAI_SUBMODE_SPECIALTURNS              0x01000000
#define SITHAI_SUBMODE_BACKING_OR_IN_RANGE       0x02000000
#define SITHAI_SUBMODE_WALLCRAWLLOCKED           0x08000000

#endif /* IJIM_SITH_TYPES_H */
