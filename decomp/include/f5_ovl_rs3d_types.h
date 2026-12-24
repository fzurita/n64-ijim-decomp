#ifndef IJIM_F5_OVL_RS3D_TYPES_H
#define IJIM_F5_OVL_RS3D_TYPES_H

/* Factor 5 overlay-lo (0x41000000..0x4102b000) canonical slice structs.
 * Lane pad_w2_ovl_lo: each local typedef/struct slice preserved verbatim
 * (field order/types/sizes byte-exact); identical normalized bodies unified
 * under one Rs3dLo<Name>_<hash8> type. Names whose slices conflict across
 * callers (e.g. World/WpCtx variants) keep distinct hash-suffixed types
 * rather than a false unification. Honest u8 pad_XX[N] remains only for
 * genuinely unaccessed gap bytes inside a slice. */

#include "f5_ovl_types.h"
#include "sith_ai_types.h"

/* wave18_w2: canon sVec3s (sith_world_types.h:403 def, :25 typedef Vec3s).
 * Rs3d parents (AnimClip.kf_base*, PartRec.pos/rot, MotionCtx.prev) retyped
 * to it; the CameraMotionProbeRingBuild dup struct deleted. sith_world is
 * NOT included here: sith_world x ui co-include is compile-broken (8 typedef
 * clashes + struct Vec3s/F5Mtx4x4Buf redefinitions; see coinclude_diag.md).
 * Guarded local copy: suppressed when sith_world (all 9 store rs3d+world TUs
 * include it first) or ui (Vec3s typedef present) already provided the canon.
 * Reverse order (rs3d before sith_world) needs the world-side guard routed
 * in coinclude_diag.md SS4. */
#if !defined(IJIM_SITH_WORLD_TYPES_H) && !defined(IJIM_F5_OVL_UI_TYPES_H)
typedef struct sVec3s Vec3s;
#endif
#if !defined(IJIM_SITH_WORLD_TYPES_H)
struct sVec3s {
    s16 x;
    s16 y;
    s16 z;
};
#endif


/* forward-only incomplete slice types referenced by pointer fields below */
typedef struct Rs3dCamPressStateSlot Rs3dCamPressStateSlot;
typedef struct Part Part;

typedef struct Rs3dHudHealthUpdateSub Rs3dHudHealthUpdateSub;
typedef struct Rs3dMenuSlotFlags Rs3dMenuSlotFlags;
typedef struct Rs3dAnimClip Rs3dAnimClip;
typedef struct Rs3dBoneNode Rs3dBoneNode;
typedef struct Rs3dAnimHdr Rs3dAnimHdr;
typedef struct Rs3dChanState Rs3dChanState;
typedef struct Rs3dAnimState Rs3dAnimState;
typedef struct Rs3dDlInstAllocCtx Rs3dDlInstAllocCtx;
typedef struct Rs3dAtlasTexConsumerArg Rs3dAtlasTexConsumerArg;
typedef struct Rs3dAuxLinkInitArg Rs3dAuxLinkInitArg;
typedef struct Rs3dSceneBuildArg Rs3dSceneBuildArg;
typedef struct Rs3dDlFaceEmitCtx Rs3dDlFaceEmitCtx;
typedef struct Rs3dParticleSlotClaimArg Rs3dParticleSlotClaimArg;
typedef struct Rs3dHudEnduranceNode Rs3dHudEnduranceNode;
typedef struct Rs3dHudHealthNode Rs3dHudHealthNode;
typedef struct LightBlendItem LightBlendItem;
typedef struct Rs3dInstTimedBitsArg Rs3dInstTimedBitsArg;
typedef struct Rs3dMeshCmdSortArg Rs3dMeshCmdSortArg;
typedef struct Rs3dGlowArcSegNode Rs3dGlowArcSegNode;
typedef struct Rs3dGlowArcEmitArg Rs3dGlowArcEmitArg;
typedef struct Rs3dAnimPauseTaskArg Rs3dAnimPauseTaskArg;
typedef struct Rs3dThingShadowElem Rs3dThingShadowElem;
typedef struct Rs3dThingShadowUpdateArg Rs3dThingShadowUpdateArg;
typedef struct Rs3dMeshPolyEmitArg Rs3dMeshPolyEmitArg;
typedef struct Rs3dMuzzleDiscBuildArg Rs3dMuzzleDiscBuildArg;
typedef struct Rs3dNodeMatrixTintArg Rs3dNodeMatrixTintArg;
typedef struct Rs3dShadowStreamArg Rs3dShadowStreamArg;
typedef struct Rs3dTexmatGlyphArg Rs3dTexmatGlyphArg;
typedef struct Rs3dTexmatBlockArg Rs3dTexmatBlockArg;
typedef struct Rs3dTargetQuadModeSub Rs3dTargetQuadModeSub;
typedef struct Rs3dTrailTargetQuadArg Rs3dTrailTargetQuadArg;
typedef struct Rs3dAtlasTimerSlot Rs3dAtlasTimerSlot;
typedef struct Rs3dAtlasCtx Rs3dAtlasCtx;
typedef struct Rs3dAttractCtx Rs3dAttractCtx;
typedef struct TexmatBlockCtx TexmatBlockCtx;
typedef struct TexmatBlockEntry TexmatBlockEntry;
typedef struct TexmatBlockSub TexmatBlockSub;
typedef struct Rs3dShadowMatrixBuf Rs3dShadowMatrixBuf;
typedef struct Rs3dCamDissolveCtx Rs3dCamDissolveCtx;
typedef struct Rs3dCamArgs Rs3dCamArgs;
typedef struct Rs3dHudItem Rs3dHudItem;
typedef struct Rs3dCamLanePtrs Rs3dCamLanePtrs;
typedef struct Rs3dCamSceneSub Rs3dCamSceneSub;
typedef struct Rs3dCamSceneStepCtx Rs3dCamSceneStepCtx;
typedef struct Rs3dCamScaledLinkCtx Rs3dCamScaledLinkCtx;
typedef struct Rs3dCamElem Rs3dCamElem;
typedef struct Rs3dCamHud Rs3dCamHud;
typedef struct FrustumRectF FrustumRectF;
typedef struct Rs3dCamOut Rs3dCamOut;
typedef struct Rs3dPalItem Rs3dPalItem;
typedef struct AudioSeqGroupCtx AudioSeqGroupCtx;
typedef struct Rs3dCapGlyph Rs3dCapGlyph;
typedef struct Rs3dSliderCtx Rs3dSliderCtx;
typedef struct Rs3dCgsoAssetCtx Rs3dCgsoAssetCtx;
typedef struct Rs3dChanCtx Rs3dChanCtx;
typedef struct Rs3dMtx3x4 Rs3dMtx3x4;
typedef struct Rs3dCloneDst Rs3dCloneDst;
typedef struct Rs3dCloneObj Rs3dCloneObj;
typedef struct Rs3dCloneSrc Rs3dCloneSrc;
typedef struct ColorRgbaU8 ColorRgbaU8;
typedef struct DlFaceUvColor DlFaceUvColor;
typedef struct Rs3dColorScale Rs3dColorScale;
typedef struct Rs3dColor Rs3dColor;
typedef struct Rs3dPagedResConsumerArg Rs3dPagedResConsumerArg;
typedef struct Rs3dAnimChannelBlockEntry Rs3dAnimChannelBlockEntry;
typedef struct Rs3dAnimChannelCtx Rs3dAnimChannelCtx;
typedef struct Rs3dMuzzleDiscCtx Rs3dMuzzleDiscCtx;
typedef struct Rs3dRectTintEntry Rs3dRectTintEntry;
typedef struct Rs3dRectTintSlotTable Rs3dRectTintSlotTable;
typedef struct Rs3dCtxKeySlotTable Rs3dCtxKeySlotTable;
typedef struct Rs3dLinkChainFlagsSub Rs3dLinkChainFlagsSub;
typedef struct Rs3dLinkChainMatrixCtx Rs3dLinkChainMatrixCtx;
typedef struct OptionsRowSelectCtx OptionsRowSelectCtx;
typedef struct Rs3dFrontendModeInitCtx Rs3dFrontendModeInitCtx;
typedef struct Rs3dCursorCtrl Rs3dCursorCtrl;
typedef struct Rs3dRigSpawnVec3i Rs3dRigSpawnVec3i;
typedef struct Rs3dCursorRec Rs3dCursorRec;
typedef struct Rs3dHobSubEntryDesc Rs3dHobSubEntryDesc;
typedef struct ResForwardDesc ResForwardDesc;
typedef struct CullRangeDesc CullRangeDesc;
typedef struct Rs3dDimPair Rs3dDimPair;
typedef struct Rs3dDisplayCfg Rs3dDisplayCfg;
typedef struct Rs3dDlCtx Rs3dDlCtx;
typedef struct Rs3dDlInst Rs3dDlInst;
typedef struct Rs3dDlList Rs3dDlList;
typedef struct Rs3dCamSceneDrawNode Rs3dCamSceneDrawNode;
typedef struct Rs3dHudMsgDrawNode Rs3dHudMsgDrawNode;
typedef struct Rs3dLightPoolDstNode Rs3dLightPoolDstNode;
typedef struct PolyIndexPair PolyIndexPair;
typedef struct Rs3dDynTask Rs3dDynTask;
typedef struct Rs3dStickyLockElem Rs3dStickyLockElem;
typedef struct Rs3dAnimSlotKeyElem Rs3dAnimSlotKeyElem;
typedef struct Rs3dEmitterRgbU8 Rs3dEmitterRgbU8;
typedef struct Rs3dEmitCfg Rs3dEmitCfg;
typedef struct Rs3dAuxBitSlot Rs3dAuxBitSlot;
typedef struct Rs3dColoredRectEntry Rs3dColoredRectEntry;
typedef struct Rs3dPuppetAdvanceEntry Rs3dPuppetAdvanceEntry;
typedef struct Rs3dTintBlendInstEntry Rs3dTintBlendInstEntry;
typedef struct Rs3dParticlePoolTickEntry Rs3dParticlePoolTickEntry;
typedef struct Rs3dSplitscreenCellId Rs3dSplitscreenCellId;
typedef struct Rs3dGroupAllocSub Rs3dGroupAllocSub;
typedef struct Rs3dGroupRebindSub Rs3dGroupRebindSub;
typedef struct Rs3dProxyAuthorSub Rs3dProxyAuthorSub;
typedef struct SectorGlowEntryRec SectorGlowEntryRec;
typedef struct ParticlePoolTbl ParticlePoolTbl;
typedef struct LightBlendTarget LightBlendTarget;
typedef struct Rs3dFxCtx Rs3dFxCtx;
typedef struct Rs3dGateEntry Rs3dGateEntry;
typedef struct Rs3dGateHdr Rs3dGateHdr;
typedef struct Rs3dTileCellAllocCtx Rs3dTileCellAllocCtx;
typedef struct Rs3dGlyph Rs3dGlyph;
typedef struct Rs3dGroupRec Rs3dGroupRec;
typedef struct Rs3dPadStatePollBytes Rs3dPadStatePollBytes;
typedef struct ColoredRectBatchCtx ColoredRectBatchCtx;
typedef struct Rs3dHitRec Rs3dHitRec;
typedef struct Rs3dHobGeomNode Rs3dHobGeomNode;
typedef struct Rs3dHudTexScaleSlot Rs3dHudTexScaleSlot;
typedef struct Rs3dSpriteTexBuildSlot Rs3dSpriteTexBuildSlot;
typedef struct Rs3dHudObj Rs3dHudObj;
typedef struct Rs3dJointIdxPad Rs3dJointIdxPad;
typedef struct Rs3dInstHdr Rs3dInstHdr;
typedef struct Rs3dInstLinkNode Rs3dInstLinkNode;
typedef struct Rs3dDlInstNode Rs3dDlInstNode;
typedef struct Rs3dInstOwner Rs3dInstOwner;
typedef struct Rs3dAgeSweepInst Rs3dAgeSweepInst;
typedef struct Rs3dCullRangeInst Rs3dCullRangeInst;
typedef struct Rs3dPickupCountInst Rs3dPickupCountInst;
typedef struct Rs3dPagedAnimItem Rs3dPagedAnimItem;
typedef struct ParticleClaimItem ParticleClaimItem;
typedef struct Rs3dKeyEntry Rs3dKeyEntry;
typedef struct Rs3dKeyPair Rs3dKeyPair;
typedef struct AudioSeqTableCtx AudioSeqTableCtx;
typedef struct Rs3dLayerSortRec Rs3dLayerSortRec;
typedef struct Rs3dLayerTableHdr Rs3dLayerTableHdr;
typedef struct Rs3dLightRec Rs3dLightRec;
typedef struct Rs3dWorldLinkIdxPair Rs3dWorldLinkIdxPair;
typedef struct Rs3dGroupFlagsLinkNode Rs3dGroupFlagsLinkNode;
typedef struct Rs3dGroupValLinkNode Rs3dGroupValLinkNode;
typedef struct Rs3dDlTintLinkNode Rs3dDlTintLinkNode;
typedef struct Rs3dDlAlphaLinkNode Rs3dDlAlphaLinkNode;
typedef struct Rs3dLightPoolSrcElem Rs3dLightPoolSrcElem;
typedef struct LightPoolListCtx LightPoolListCtx;
typedef struct PolyStreamLocalCtx PolyStreamLocalCtx;
typedef struct Rs3dPadAnalogXSlot Rs3dPadAnalogXSlot;
typedef struct Rs3dPadAnalogYSlot Rs3dPadAnalogYSlot;
typedef struct Rs3dStageCaptionOverlayArg Rs3dStageCaptionOverlayArg;
typedef struct Rs3dParticleSweepMask Rs3dParticleSweepMask;
typedef struct DlInstMaskArg DlInstMaskArg;
typedef struct ShadowOrientMat ShadowOrientMat;
typedef struct Rs3dMenuItem Rs3dMenuItem;
typedef struct Rs3dMeshCache Rs3dMeshCache;
typedef struct Rs3dMeshHdr Rs3dMeshHdr;
typedef struct Rs3dMeshMgr Rs3dMeshMgr;
typedef struct Rs3dMeshRec Rs3dMeshRec;
typedef struct Rs3dMesh Rs3dMesh;
typedef struct Rs3dPagedAnimCacheMgr Rs3dPagedAnimCacheMgr;
typedef struct Rs3dCamSceneMgrInst Rs3dCamSceneMgrInst;
typedef struct Rs3dCamDissolveMgrInst Rs3dCamDissolveMgrInst;
typedef struct Rs3dModeDesc Rs3dModeDesc;
typedef struct Rs3dSectorResModeEntry Rs3dSectorResModeEntry;
typedef struct Rs3dHashLookupModelHdr Rs3dHashLookupModelHdr;
typedef struct DlInstPartRec DlInstPartRec;
typedef struct Rs3dDlInstModelHdr Rs3dDlInstModelHdr;
typedef struct Rs3dMotionCtx Rs3dMotionCtx;
typedef struct Rs3dMtx4x3 Rs3dMtx4x3;
typedef struct Rs3dMtxF Rs3dMtxF;
typedef struct Rs3dTexAtlasAnimNode Rs3dTexAtlasAnimNode;
typedef struct Rs3dTransformTreeNode Rs3dTransformTreeNode;
typedef struct Rs3dBoneTransformNode Rs3dBoneTransformNode;
typedef struct Rs3dBillboardTailSub Rs3dBillboardTailSub;
typedef struct Rs3dBillboardSceneNode Rs3dBillboardSceneNode;
typedef struct Rs3dMatrixNodeObj Rs3dMatrixNodeObj;
typedef struct Rs3dMatrixNode Rs3dMatrixNode;
typedef struct Rs3dPickupCountNode Rs3dPickupCountNode;
typedef struct Rs3dShadowThingObj Rs3dShadowThingObj;
typedef struct Rs3dLightingPoolObj Rs3dLightingPoolObj;
typedef struct Rs3dParticleEmitBoundsObj Rs3dParticleEmitBoundsObj;
typedef struct Rs3dStickyLockCtxObj Rs3dStickyLockCtxObj;
typedef struct Rs3dMuzzleLifetimeSlot Rs3dMuzzleLifetimeSlot;
typedef struct Rs3dMuzzleQuadHolder Rs3dMuzzleQuadHolder;
typedef struct Rs3dMuzzleDiscTail Rs3dMuzzleDiscTail;
typedef struct Rs3dMuzzleDiscHolder Rs3dMuzzleDiscHolder;
typedef struct Rs3dPagedCacheObj Rs3dPagedCacheObj;
typedef struct Rs3dParticlePageTableObj Rs3dParticlePageTableObj;
typedef struct Rs3dDriveRingStrObj Rs3dDriveRingStrObj;
typedef struct Rs3dAnimChannelDoneObj Rs3dAnimChannelDoneObj;
typedef struct Rs3dAuxZeroInitObj Rs3dAuxZeroInitObj;
typedef struct Rs3dFrustumVisTestObj Rs3dFrustumVisTestObj;
typedef struct Rs3dDriveRingVec3Triad Rs3dDriveRingVec3Triad;
typedef struct Rs3dScreenTintFlashObj Rs3dScreenTintFlashObj;
typedef struct Rs3dTexQuadInstObj Rs3dTexQuadInstObj;
typedef struct ParticleSpawnActorView ParticleSpawnActorView;
typedef struct SaveSlotUnlockMask SaveSlotUnlockMask;
typedef struct MeshDescRoot MeshDescRoot;
typedef struct ThingShadowWrap ThingShadowWrap;
typedef struct Rs3dOmodCtx Rs3dOmodCtx;
typedef struct Rs3dOmodHdr Rs3dOmodHdr;
typedef struct OptionsBitEntry OptionsBitEntry;
typedef struct Rs3dOptionsToggleEntry Rs3dOptionsToggleEntry;
typedef struct SineOscAnimCtx SineOscAnimCtx;
typedef struct Rs3dTrailQuadOutNode Rs3dTrailQuadOutNode;
typedef struct Rs3dParticleExpirePos Rs3dParticleExpirePos;
typedef struct LightBlendOutRec LightBlendOutRec;
typedef struct InvRingMenuCtx InvRingMenuCtx;
typedef struct Rs3dPadBtnSlot Rs3dPadBtnSlot;
typedef struct Rs3dPadCtl Rs3dPadCtl;
typedef struct Rs3dPadEnt Rs3dPadEnt;
typedef struct Rs3dPadSlot Rs3dPadSlot;
typedef struct Rs3dPadProbeStatusRec Rs3dPadProbeStatusRec;
typedef struct Rs3dReadBuf Rs3dReadBuf;
typedef struct Rs3dPagedCtx Rs3dPagedCtx;
typedef struct Rs3dPakPkt Rs3dPakPkt;
typedef struct Rs3dAnimProgressSlot Rs3dAnimProgressSlot;
typedef struct Rs3dParticleVel Rs3dParticleVel;
typedef struct Rs3dParticleChunk Rs3dParticleChunk;
typedef struct Rs3dUvPair Rs3dUvPair;
typedef struct Rs3dParticleLutVec3s Rs3dParticleLutVec3s;
typedef struct Rs3dParticleLut Rs3dParticleLut;
typedef struct Rs3dParticleSub Rs3dParticleSub;
typedef struct Rs3dParticleSlot Rs3dParticleSlot;
typedef struct Rs3dParticleMgr Rs3dParticleMgr;
typedef struct Rs3dParticleState Rs3dParticleState;
typedef struct Rs3dParticleSys Rs3dParticleSys;
typedef struct Rs3dParticlePoolSlotView Rs3dParticlePoolSlotView;
typedef struct Rs3dPoolHdr Rs3dPoolHdr;
typedef struct Rs3dPoolObj Rs3dPoolObj;
typedef struct GlyphPos2s GlyphPos2s;
typedef struct Rs3dMuzzleDiscPrim Rs3dMuzzleDiscPrim;
typedef struct Rs3dTexLayerQuadRec Rs3dTexLayerQuadRec;
typedef struct Rs3dQuat Rs3dQuat;
typedef struct Rs3dQueueCtx Rs3dQueueCtx;
typedef struct Rs3dQueueMsg Rs3dQueueMsg;
typedef struct Rs3dRamp Rs3dRamp;
typedef struct Rs3dLightBlendRec Rs3dLightBlendRec;
typedef struct HudTimedBitsWord HudTimedBitsWord;
typedef struct InvRingItemRec InvRingItemRec;
typedef struct Rs3dGlowArcEmitRec Rs3dGlowArcEmitRec;
typedef struct Rs3dRenderObj Rs3dRenderObj;
typedef struct Rs3dParticleWorldCtx Rs3dParticleWorldCtx;
typedef struct Rs3dSceneFadeState Rs3dSceneFadeState;
typedef struct SceneShort4 SceneShort4;
typedef struct Rs3dScenePool Rs3dScenePool;
typedef struct Rs3dSceneStepCtx Rs3dSceneStepCtx;
typedef struct Rs3dScratch Rs3dScratch;
typedef struct Rs3dSectorCtx Rs3dSectorCtx;
typedef struct Rs3dSector Rs3dSector;
typedef struct Rs3dShadowOutMat34 Rs3dShadowOutMat34;
typedef struct Rs3dShadowSrcPosVec2 Rs3dShadowSrcPosVec2;
typedef struct Rs3dMuzzleQuadSlot Rs3dMuzzleQuadSlot;
typedef struct Rs3dLightingPoolSlot Rs3dLightingPoolSlot;
typedef struct Rs3dEventLayerTileSlot Rs3dEventLayerTileSlot;
typedef struct InvModelSlotHandle InvModelSlotHandle;
typedef struct HudMsgSlotPair HudMsgSlotPair;
typedef struct Rs3dAtlasPendingMaskSlot Rs3dAtlasPendingMaskSlot;
typedef struct Rs3dTileSpriteRec Rs3dTileSpriteRec;
typedef struct Rs3dSrcTri Rs3dSrcTri;
typedef struct Rs3dInstRadiusView Rs3dInstRadiusView;
typedef struct Rs3dInstScaleView Rs3dInstScaleView;
typedef struct Rs3dInstDepthView Rs3dInstDepthView;
typedef struct Rs3dRectS16X0View Rs3dRectS16X0View;
typedef struct Rs3dRectS16Y0View Rs3dRectS16Y0View;
typedef struct Rs3dRectS16X1View Rs3dRectS16X1View;
typedef struct Rs3dRectS16Y1View Rs3dRectS16Y1View;
typedef struct Rs3dTaskFlagS16View Rs3dTaskFlagS16View;
typedef struct Rs3dCtxDriveSlotView Rs3dCtxDriveSlotView;
typedef struct Rs3dDriveTaskView Rs3dDriveTaskView;
typedef struct Rs3dDriveSyncView Rs3dDriveSyncView;
typedef struct DriveRingCloseAView DriveRingCloseAView;
typedef struct DriveRingCloseBView DriveRingCloseBView;
typedef struct Rs3dCtxMutexView Rs3dCtxMutexView;
typedef struct Rs3dEmitRecordWordView Rs3dEmitRecordWordView;
typedef struct Rs3dCtxResHandleView Rs3dCtxResHandleView;
typedef struct Rs3dHolderMeshCountView Rs3dHolderMeshCountView;
typedef struct Rs3dQuadValU16View Rs3dQuadValU16View;
typedef struct Rs3dQuadFlagsU16View Rs3dQuadFlagsU16View;
typedef struct Rs3dQuadFlagsU32View Rs3dQuadFlagsU32View;
typedef struct Rs3dQuadDescFlagsView Rs3dQuadDescFlagsView;
typedef struct Rs3dQuadAlphaByteView Rs3dQuadAlphaByteView;
typedef struct Rs3dCtxHolderPtrView Rs3dCtxHolderPtrView;
typedef struct Rs3dWpDriveStateView Rs3dWpDriveStateView;
typedef struct LevelFogPreset LevelFogPreset;
typedef struct Rs3dStickRet Rs3dStickRet;
typedef struct Rs3dStrNode Rs3dStrNode;
typedef struct Rs3dStreamSec Rs3dStreamSec;
typedef struct Rs3dShadowLinkSub Rs3dShadowLinkSub;
typedef struct Rs3dSectorTileWindowSub Rs3dSectorTileWindowSub;
typedef struct Rs3dHobEntryTableSub Rs3dHobEntryTableSub;
typedef struct Rs3dInstTintSub Rs3dInstTintSub;
typedef struct Rs3dTrailAllocSub Rs3dTrailAllocSub;
typedef struct Rs3dTargetQuadBuildSub Rs3dTargetQuadBuildSub;
typedef struct Rs3dHashLookupSub Rs3dHashLookupSub;
typedef struct Rs3dLightPoolInitNode Rs3dLightPoolInitNode;
typedef struct Rs3dTrailHandleSub Rs3dTrailHandleSub;
typedef struct Rs3dAnimMarkerSub Rs3dAnimMarkerSub;
typedef struct Rs3dHobSpriteStagerSub Rs3dHobSpriteStagerSub;
typedef struct Rs3dParticleQuadNodeSub Rs3dParticleQuadNodeSub;
typedef struct Rs3dShadowGroupSub Rs3dShadowGroupSub;
typedef struct Rs3dMgrReleaseInstSub Rs3dMgrReleaseInstSub;
typedef struct Rs3dShadowObjAxisSub Rs3dShadowObjAxisSub;
typedef struct Rs3dPulsedGlowEmitterSub Rs3dPulsedGlowEmitterSub;
typedef struct Rs3dTrailEmitterSub Rs3dTrailEmitterSub;
typedef struct Rs3dAiMessageSub Rs3dAiMessageSub;
typedef struct AudioSeqFadeCfg AudioSeqFadeCfg;
typedef struct Rs3dSubMesh Rs3dSubMesh;
typedef struct SceneDescTransformRec SceneDescTransformRec;
typedef struct Rs3dVec3u Rs3dVec3u;
typedef struct Rs3dTargetObj Rs3dTargetObj;
typedef struct Rs3dTaskObj Rs3dTaskObj;
typedef struct Rs3dMuzzleQuadPlaceCfg Rs3dMuzzleQuadPlaceCfg;
typedef struct SectorGlowAnimRow SectorGlowAnimRow;
typedef struct Rs3dHobLookupSlot Rs3dHobLookupSlot;
typedef struct Rs3dTexEventLayerCtx Rs3dTexEventLayerCtx;
typedef struct Rs3dTexDescReq Rs3dTexDescReq;
typedef struct Rs3dTexEntry Rs3dTexEntry;
typedef struct Rs3dTexHdr Rs3dTexHdr;
typedef struct Rs3dTexMatEntry Rs3dTexMatEntry;
typedef struct Rs3dTexMatRow Rs3dTexMatRow;
typedef struct Rs3dTexRecCtx Rs3dTexRecCtx;
typedef struct Rs3dTexRec Rs3dTexRec;
typedef struct Rs3dTexmatResHeader Rs3dTexmatResHeader;
typedef struct Rs3dTexRes Rs3dTexRes;
typedef struct Rs3dTex Rs3dTex;
typedef struct Rs3dTileArg Rs3dTileArg;
typedef struct Rs3dTileCtx Rs3dTileCtx;
typedef struct Rs3dShadowCastTriEntry Rs3dShadowCastTriEntry;
typedef struct Rs3dTileReleaseEntry Rs3dTileReleaseEntry;
typedef struct Rs3dTileMeta Rs3dTileMeta;
typedef struct TintRgbS8 TintRgbS8;
typedef struct Rs3dTintCtx Rs3dTintCtx;
typedef struct Rs3dTintSub Rs3dTintSub;
typedef struct Rs3dTrailAnimObj Rs3dTrailAnimObj;
typedef struct Rs3dTriIdx Rs3dTriIdx;
typedef struct Rs3dOrbitEmitVecPad Rs3dOrbitEmitVecPad;
typedef struct Rs3dClimbMarkerVecPad Rs3dClimbMarkerVecPad;
typedef struct Rs3dVert Rs3dVert;
typedef struct Rs3dVisBuf Rs3dVisBuf;
typedef struct Rs3dWalkCtx Rs3dWalkCtx;
typedef struct Rs3dDescendantWalkObj Rs3dDescendantWalkObj;
typedef struct WorldVertBufOpaque WorldVertBufOpaque;
typedef struct Rs3dWorldCtx Rs3dWorldCtx;
typedef struct Rs3dWorldParamsCtx Rs3dWorldParamsCtx;
typedef struct Rs3dWorldParamsHdr Rs3dWorldParamsHdr;
typedef struct MainWorldCtxBlock MainWorldCtxBlock;
typedef struct Rs3dAnimTaskWorldCtx Rs3dAnimTaskWorldCtx;
typedef struct Rs3dTileWindowWorldCtx Rs3dTileWindowWorldCtx;
typedef struct Rs3dWorldGlowTable Rs3dWorldGlowTable;
typedef struct Rs3dHudSlotBarWorld Rs3dHudSlotBarWorld;
typedef struct Rs3dActorGateWorld Rs3dActorGateWorld;
typedef struct Rs3dHudMsgWorld Rs3dHudMsgWorld;
typedef struct WorldMeshFlagTbl WorldMeshFlagTbl;
typedef struct Rs3dWpBoundsS16 Rs3dWpBoundsS16;
typedef struct Rs3dWpMaskClearCtx Rs3dWpMaskClearCtx;
typedef struct Rs3dParticleSysWpEntry Rs3dParticleSysWpEntry;
typedef struct Rs3dMeshPolyWpEntry Rs3dMeshPolyWpEntry;
typedef struct Rs3dWpStream Rs3dWpStream;
typedef struct Rs3dAnimWeightPad Rs3dAnimWeightPad;


struct Rs3dHudHealthUpdateSub {
    u32 flags_u32;
    f32 health;
    f32 max_health;
    f32 endurance;
    u8 pad10[0x5D];
    s8 cur_weapon_id;
};


struct Rs3dMenuSlotFlags {
    u32 flags;
    f32 health;
    f32 max_health;
};


struct Rs3dAnimClip {
  u8 flags;
  u8 track_cnt;
  u8 pad2[4];
  u16 mask;
  u32 bone_bits[2];
  u32 track_offs;
  u8 pad14[0x20];
  u32 kf_base;
};

struct Rs3dBoneNode {
  u8 pad0[6];
  u16 group_mask;
  u16 pad8;
  s16 px;
  s16 py;
  s16 pz;
  s16 rx;
  s16 ry;
  s16 rz;
};

struct Rs3dAnimHdr {
  s16 flags_s16;
  s16 key_type_packed;
  u8 pad4[0x1E];
  Rs3dBoneNode bones[1];
};

struct Rs3dChanState {
  u32 flags;
  u8 pad4[5];
  s8 prio_a;
  s8 prio_b;
  u8 padB;
  f32 weight;
  u8 pad10[4];
  f32 time;
  u8 pad18[4];
  u8 key_idx[0x40];
  u32 clip;
  u8 pad60[4];
};

struct Rs3dAnimState {
  u8 pad0[4];
  Rs3dChanState chans[4];
  u8 mode_code_u8;
};

struct Rs3dDlInstAllocCtx {
    u32 post_read_u32;
    u8 pad4[0x14C1];
    u8 mode_code_u8;
    u8 white_vtx_override;
};


struct Rs3dAtlasTexConsumerArg {
  u8 pad_0[0x8];
  s16 release_tag;
  u16 inst_idx;
  u8 pad_1[0x8];
  u16 id_u16;
};

struct Rs3dAuxLinkInitArg {
    s32 mesh_ptr;
    s32 anim_block;
    u8 mode;
    u8 flag_byte;
    u8 anim_idx;
    u8 state_byte;
    u8 padC[8];
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
    u8 tint_a;
    u8 pad18[4];
    s32 anim_val;
    u32 link_target;
};


struct Rs3dSceneBuildArg {
    u8 pad0[0x264];
    u32 snapshot_adopt_u32;
    u8 pad268[0x5D8];
    s32 menu_mode;
    u8 pad844[0x27C];
    f32 saved_near_z;
    f32 saved_far_z;
    s32 snd_chan_handle;
};


struct Rs3dDlFaceEmitCtx {
    u8 pad0[0xC];
    u32 vtx_slot_table;
    u8 pad10[0x10];
    u32 render_entries;
};


struct Rs3dParticleSlotClaimArg {
    u8 pad0[0x24];
    u32 color;
    u8 pad28[0x48];
    F5Vec3f pos;
};


struct Rs3dHudEnduranceNode {
    u32 next;
    u8 pad4[0x24];
    s8 r, g, b, a;
    u8 pad2C[0x10];
};

struct Rs3dHudHealthNode {
    u32 next;
    s16 seg_count;
    u8 pad6[0x22];
    s8 r, g, b, a;
    u8 pad2C[3];
    u8 pulse_alpha;
    u8 pad30[0xC];
};


struct LightBlendItem {
  F5Vec3f delta_vec_x;
  u8 padC[0xC];
  F5Vec3f entry_pos_vec;
  u8 pad24[0x2C];
};


struct Rs3dInstTimedBitsArg {
    u8 pad0[0x2034];
    u16 count;
    u16 indices[1];
    u8 pad2038[0x74];
    s32 id_s32;
};


struct Rs3dMeshCmdSortArg {
    u32 c_memcpy_u32;
    u8 pad4[4];
    RenderNode recs[8];
    u8 tail[4];
};

struct Rs3dGlowArcSegNode {
  u32 next;
  u8 pad4[0x10];
  F5ColorRGBA c;
  u8 pad18[0x2C];
};

struct Rs3dGlowArcEmitArg {
  u32 emit_rec_ptr;
  u8 pad4[4];
  Rs3dGlowArcSegNode arr[8];
  u8 pad228[0x10];
  s8 seg_start_off;
  s8 seg_end_off;
};

struct Rs3dAnimPauseTaskArg {
    u8 pad0[0x1E];
    u8 idx;
};

struct Rs3dThingShadowElem {
    u8 pad0[8];
    F5Vec3f pos8;
    u8 pad14[0xC];
    f32 color_r;
    f32 color_g;
    f32 color_b;
    u8 pad2C[0x24];
};

struct Rs3dThingShadowUpdateArg {
    u8 pad0[0x50];
    Rs3dThingShadowElem lights[4];
    u8 count190;
};


struct Rs3dMeshPolyEmitArg {
    u8 pad0[0x3C];
    u16 idx_u16;
    u8 pad3E;
    u8 poly_count;
};

struct Rs3dMuzzleDiscBuildArg {
    u8 pad0[0x88];
    s32 to_dst_s32;
    u8 pad8C[0xE5];
    s8 weapon_muzzle_quad_place_tbl_idx;
};

struct Rs3dNodeMatrixTintArg {
    u32 flags;
    u8 pad4[0xA9];
    u8 col[3];
};

struct Rs3dShadowStreamArg {
    u32 pad0[2];
    u32 dl_cmd;
    u32 dl_flags;
    u8 pad10[0x10];
    union {
        u32 f20;
        u32 f20_h;
    } f20_u;
    u32 stream_end;
    u8 pad28[0xC];
    s32 saved_driver_out;
    s32 driver_out;
};

struct Rs3dTexmatGlyphArg {
    u8 pad0[0x24];
    u32 glyphs_ptr;
    u8 pad28[0x4];
    u16 out_idx_word;
    s8 char_spacing;
    s8 line_spacing;
};

struct Rs3dTexmatBlockArg {
    u8 pad0[0x4];
    u16 count;
    u8 pad6[0x3A];
    u32 out_pos;
    u32 out_idx;
};


struct Rs3dTargetQuadModeSub {
    u32 build_sub_ptr;
    u8 pad4[0x13];
    u8 mode_code_u8;
};

struct Rs3dTrailTargetQuadArg {
    u8 pad0[0x24];
    u32 rgb_tail_rec8_ptr;
    u8 pad28[0x18];
    Rs3dQuadPosView start_pos;
    u8 pad70[0x18];
    Rs3dTargetQuadModeSub quad_mode_sub;
};


struct Rs3dAtlasTimerSlot {
    u8 active;
    u8 timer;
    u16 extent_start;
    u16 extent_len;
};

struct Rs3dAtlasCtx {
    u8 pad_0[0xEF6];
    Rs3dAtlasTimerSlot timer_slots[12];
    s16 active_timers;
    u8 pad_f40[0x1B94 - 0xF40];
    u32 mq;
};

struct Rs3dAttractCtx {
  u32 sound_pool;
  u32 sound_proj;
  u32 sound_sdir;
  s32 table_walker_s32;
  s32 stream_table_s32;
  u16 snd_active_u16;
  u16 studio_fx_id_a;
  u16 studio_fx_id_b;
  u8 pad1A[0xC];
  u8 studio_vol_left;
  u8 studio_vol_right;
  u8 pad28[6];
  u8 studio_send_a;
  u8 studio_send_b;
  u8 studio_master_vol;
  u8 studio_dry_mix;
  u8 studio_active_flag;
  u8 pad33;
  u16 studio_coeff_a;
  u16 studio_coeff_b;
  u16 studio_coeff_c;
  u16 studio_coeff_d;
  u8 pad3C[0x22C];
  u8 byte_fast_u8[0x22C];
  u32 stream_task;
  s32 stream_mutex;
  s32 stream_msgq;
  u8 seq_group_keys[0x14];
};


struct TexmatBlockCtx {
    u8 pad0[0x24];
    u32 subs;
    u8 pad28[4];
    u16 base_idx;
};

struct TexmatBlockEntry {
    u16 off;
    u8 w;
    u8 h;
    s8 flag;
    u8 pad5[3];
};

struct TexmatBlockSub {
    u8 pad0[6];
    u8 idx;
    u8 pad7;
};

struct Rs3dShadowMatrixBuf {
 f32 f[9];
 f32 x, y, z;
 u8 pad[0x10];
};


struct Rs3dCamDissolveCtx {
    u8 pad0[0x384];
    u32 rs3d_lo_mgr_inst_camera_shot_dissolve_lerp_s;
    f32 dissolve_t;
    u32 slot_flags;
    u32 match_scan_u32;
    u32 mode;
    u8 slot_committed;
    u8 pad399[0xF];
    Rs3dCamDissolveSlot slots[1];
    u8 pad3F8[0x2D0];
    struct {
        f32 val;
        u8 pad[0x4C];
    } slots2[1];
};

struct Rs3dCamArgs {
  u8 pad00[0x10];
  s16 viewW;
  s16 viewH;
  u8 pad14[4];
  f32 fov;
  u8 pad1C[8];
  u8 frustum[4];
};

struct Rs3dHudItem {
    u32 next;
    s16 w;
    s16 h;
    u32 p_cam_ctx;
    u32 p_cam_ctx_f0_c;
    s32 flags;
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[4];
    f32 scale_x;
    f32 scale_y;
    u8 pad28[0x10];
    s8 shadow_dx;
    s8 shadow_dy;
    u8 shadow_alpha;
    u8 pad3B;
};

struct Rs3dCamLanePtrs {
  u32 handles[20];
};

struct Rs3dCamSceneSub {
  u32 next;
  u8 pad4[0xC];
  s32 flags;
  u8 pad14[0x17];
  s8 alpha;
  u8 pad2C[0x14];
};

struct Rs3dCamSceneStepCtx {
  u8 pad0[8];
  s32 scene_state_a;
  s32 scene_state_b;
  u8 pad10[0x218];
  Rs3dCamSceneSub bg_quad_sub;
  f32 bg_fade_t;
  u8 cam_ctx_buf[0xA0];
  u8 val_all_u8[0x50];
  u32 instance_release;
  u32 preview_inst_ptr;
  s16 prev_preview_slot_id;
  u8 pad366[2];
  u32 id_u32;
  f32 ring_open_t;
  s16 prev_action_slot_id;
  u8 pad372[2];
  s32 pending_equip_slot_id;
  f32 key_bind_timer;
  u8 mode_code_u8;
  u8 pad37D[7];
  u32 fly_anim_inst;
  f32 fly_anim_t;
  u8 pad38C[4];
  s32 fly_item_kind;
  s32 fly_quick_slot;
  s8 fly_anim_assigned;
  u8 pad399[0xB];
  u8 counts[4];
  Rs3dCamLanePtrs slots[4];
  s16 ids[4][20];
  f32 speeds[4][20];
  f32 angles[4][20];
  s8 chan_idx;
  s8 dir;
  u8 scale_quantize_u8;
  u8 pad80B;
  f32 ring_scroll_pos[4];
  f32 ring_scroll_vel[4];
  f32 menu_fade_t;
  f32 preview_alpha;
  s32 active_item_slot_id;
  u8 pad838[8];
  u32 press_slot_ptr;
  s8 mode_idx;
  u8 pad845[3];
  s8 pending_menu_action;
  u8 pad849[3];
  u32 flags_u32;
  u8 pad850[0x278];
  s32 snd_chan_handle;
};

struct Rs3dCamScaledLinkCtx {
    u8 pad0[0xACC];
    u32 hud;
};

struct Rs3dCamElem {
    u32 next;
    u8 pad4[0x10];
    f32 x;
    f32 y;
    u8 pad1C[0x4];
    f32 scale;
    u8 pad24[0x7];
    u8 alpha;
    u8 pad2C[0x10];
};


struct Rs3dCamHud {
    u8 pad0[4];
    Rs3dCamElem elem0;
    Rs3dCamElem elem1;
    u32 elem2;
    u32 elem3;
};


struct FrustumRectF {
  f32 xMin;
  f32 xMax;
  f32 yMin;
  f32 yMax;
};

struct Rs3dCamOut {
  u8 pad00[0x228];
  FrustumRectF skyBox;
  s8 skyMin;
  s8 skyMax;
  s8 hasSky;
};

struct Rs3dPalItem {
    u32 next;
    u8 pad4[0x24];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 r2;
    u8 g2;
    u8 shadow_b;
    u8 shadow_a;
    u8 pad30[0xC];
};


struct AudioSeqGroupCtx {
    s32 table_walker_s32_a;
    s32 table_walker_s32_b;
    s32 table_walker_s32_c;
    s32 table_walker_s32_d;
    u8 pad10[0x488];
    u32 msgq;
    u8 pad49C[4];
    u8 keys[8];
    u8 active[8];
    u8 f4_a0_idx;
};


struct Rs3dCapGlyph {
    u8 pad0[4];
    s8 glyph_valid;
    s8 char_advance;
    u8 tile_delta;
    u8 pad7;
};


struct Rs3dSliderCtx {
    u8 pad0[2];
    s16 slider_tex_id;
    LayerRec bar_layer;
    LayerRec track_layer;
    u32 off_label_node;
    u32 max_label_node;
};

struct Rs3dCgsoAssetCtx {
    u32 header_flags;
    u8 slot_table_a[0x40];
    u8 slot_table_b[0x20];
    u8 slot_table_c[0x20];
    u8 tile_slots_buf[0x4A0];
    u32 cgso_res;
    u32 cgsc_res;
    s32 cogs_drive_handle;
    u8 pad_1[0x1000];
    s32 suballoc_handle;
};

struct Rs3dChanCtx {
    u8 pad0[0x268];
    s32 entries[1];
};

struct Rs3dMtx3x4 {
  f32 m[12];
};

struct Rs3dCloneDst {
  u32 head;
  u32 pad4;
  u32 layer_head;
  u32 layer_rec_ptr;
  u8 pad10[8];
  f32 fov;
  u8 pad1C[8];
  Rs3dMtx3x4 mtx;
};

struct Rs3dCloneObj {
    volatile u8 alt_state;
    u8 pad1[2];
    s8 fog_r;
    s8 fog_g;
    s8 fog_b;
    u8 pad6[2];
    f32 fog_near;
    f32 fog_far;
    f32 fog_scale;
    u8 pad14[0x20];
};

struct Rs3dCloneSrc {
  u8 pad0;
  u8 count;
  u8 pad2;
  u8 caption_ctx_idx;
  u8 pad4[0x48];
  u8 enabled;
  u8 pad4D[7];
  s32 caption_layer_hdr;
  s32 slot_layer_hdr;
  u8 caption_slot[0x23C];
  u32 draw_node_head;
};


struct ColorRgbaU8 {
    u8 r, g, b, a;
};

struct DlFaceUvColor {
    u16 u, v, c;
};


struct Rs3dColorScale {
    f32 r;
    f32 g;
    f32 b;
};

struct Rs3dColor {
    u8 r, g, b;
};

struct Rs3dPagedResConsumerArg {
    u32 hdr;
    u8 pad_4[0x1C];
    u32 entries;
    u32 id_map;
};


struct Rs3dAnimChannelBlockEntry {
    s32 flags;
    u32 pad4;
    s8 speed_scale;
    u8 pad9[3];
    f32 blend_weight;
    f32 blend_rate;
    f32 cur_time;
    f32 prev_time;
    u8 zero_dcache_u8[0x40];
    u32 marker_sub_ptr;
    u32 null; /* fnptr: void (*)(Rs3dPuppetTarget *, s32, u8) */
};

struct Rs3dAnimChannelCtx {
    u32 wp_node;
    Rs3dAnimChannelBlockEntry entries[4];
    u8 paused;
    u8 pad_195[3];
};

struct Rs3dMuzzleDiscCtx {
    u32 next;
    u32 reserved;
    u32 prims;
    s32 count;
    u8 pad10[0x30];
};

struct Rs3dRectTintEntry {
    u8 pad0[0xB];
    u8 flag;
};

struct Rs3dRectTintSlotTable {
    u16 count;
    Rs3dRectTintEntry entries[16];
};

struct Rs3dCtxKeySlotTable {
    u8 pad0[0x498];
    u32 msgq;
    u8 pad49C[4];
    u8 keys[8];
    u8 active[8];
    u8 count;
};

struct Rs3dLinkChainFlagsSub {
  u8 pad0[8];
  u8 flags_u8;
  u8 pad9[0x13];
  u32 id_u32;
};

struct Rs3dLinkChainMatrixCtx {
  u8 pad0[0x70];
  F5Vec3f pos;
  u8 pad7C[0xC];
  Rs3dLinkChainFlagsSub link_sub;
};

struct OptionsRowSelectCtx {
 u8 pad[0x845];
 s8 idx;
 u8 pad2[0x32];
 u8 arr[8];
};

struct Rs3dFrontendModeInitCtx {
    u8 pad0[0x264];
    u32 mesh_mgr_snapshot;
    s32 open_t;
    u8 pad26C[0x5CC];
    u32 layout_ctx;
    u8 pad83C[4];
    s32 menu_mode;
    u8 pad844[8];
    u8 exit_confirm_lock;
    u8 load_selected;
    u8 quit_selected;
    u8 save_and_resume;
    u8 pad850[0x38];
    u16 consumer_c_u16[12];
    u8 pad8A0[0x220];
    f32 saved_near_z;
    f32 saved_far_z;
    s32 snd_chan_handle;
};


struct Rs3dCursorCtrl {
    u8 pad0[0xC];
    s32 x;
    s32 y;
    s32 z;
};

struct Rs3dRigSpawnVec3i {
    s32 x;
    s32 y;
    s32 z;
};

struct Rs3dCursorRec {
    Rs3dRigSpawnVec3i pos;
    s32 axis_a_x;
    f32 axis_a_y;
    s32 axis_a_z;
    s32 axis_b_x;
    s32 axis_b_y;
    f32 axis_b_z;
    F5Vec3f pos_saved;
    u8 pad30[0x3C];
};

struct Rs3dHobSubEntryDesc {
    u32 flags;
    F5Ptr32 src; /* HANDLE of u8* src */
};

struct ResForwardDesc {
    u8 pad0[0x30];
};

struct CullRangeDesc {
    u16 flags_u16;
    u16 pad2;
    u16 range_word;
    u8 pad6[0xE];
    u16 instance_create_u16;
};

struct Rs3dDimPair {
    u16 w;
    u16 h;
};

struct Rs3dDisplayCfg {
  u8 pad00[8];
  s16 screenW;
  s16 screenH;
  u8 pad0C[0x32];
  u16 padTop;
  u16 padBot;
};

struct Rs3dDlCtx {
    u8 pad_0[0x4];
    u32 mq;
    u32 offsets;
    u32 data_base;
    u32 mat_base;
    u8 pad_14[4];
    s16 ref_counts[0x1A0];
    u32 first_insts[0x1A0];
    u32 instances[0x100];
    u16 inst_count;
    u16 pending_count;
    u32 omod_bits[0xD];
    u32 pend_bits[0xD];
    u32 pending_insts[0x1A0];
    u8 pad_14c4;
    u8 mode_code_u8;
};

struct Rs3dDlInst {
    u32 nodes;
    s32 owner;
    u16 model_id;
    u16 slot_idx;
    u16 next_idx;
    u16 prev_idx;
    u8 pad_10[3];
    u8 alpha;
    u8 tint_r;
    u8 tint_g;
    u8 tint_b;
    u8 pad_17;
};

struct Rs3dDlList {
    u32 arr;
    u16 count;
    u8 pad6[2];
};


struct Rs3dCamSceneDrawNode {
  u32 next;
  u32 p_cam_ctx;
  s32 u8_array;
  u32 scene_sub_head;
  u8 pad10[0x8];
  f32 fov;
  u8 pad1C[0x8];
  u8 store_3fields_u8[0x18];
};

struct Rs3dHudMsgDrawNode {
    u32 next;
    u8 pad4[0x27];
    u8 alpha;
};

struct Rs3dLightPoolDstNode {
  u32 next;
  s32 pad4;
  s32 x;
  s32 y;
  s32 z;
  u8 pad14[0xC];
  f32 r;
  f32 g;
  f32 b;
  f32 radius;
  u8 pad30[0x20];
};

struct PolyIndexPair {
    u16 a;
    u16 b;
};

struct Rs3dDynTask {
    u8 flags[1];
};

struct Rs3dStickyLockElem {
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 alpha_mid_byte;
    u8 padC[0x14];
    f32 rot_angle;
    s16 ease_val;
    u8 pad26[0x6];
};

struct Rs3dAnimSlotKeyElem {
    s32 flags;
    u8 pad4[0x10];
    f32 cur_time;
    f32 prev_time;
    u8 zero_dcache_u8[0x48];
};

struct Rs3dEmitterRgbU8 {
    u8 r;
    u8 g;
    u8 b;
};

struct Rs3dEmitCfg {
    u8 type;
    Rs3dEmitterRgbU8 rgb;
    f32 radius;
};

struct Rs3dAuxBitSlot {
    u32 pad0;
    s32 parent_node;
    u8 pad8[0x7C];
};

struct Rs3dColoredRectEntry {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 tag;
};


struct Rs3dPuppetAdvanceEntry {
  u32 anim_hdr_ptr;
  u32 anim_state_ptr;
  u8 flags_u8;
  u8 frame_seq;
  u8 padA[0xE];
  u32 f5_vec3f_array;
  u32 list_pair12_ptr;
  s32 owner_thing;
};

struct Rs3dTintBlendInstEntry {
    u32 u16_ptr;
    u8 pad2[4];
    u8 flags_u8;
    u8 anim_frame_seq;
    u8 alpha_scale;
    u8 mode_code_u8;
    u8 padC[8];
    u8 cur_tint_rgb[3];
    u8 alpha_byte;
    u8 pad18[4];
    u32 tint_sub_ptr;
};

struct Rs3dParticlePoolTickEntry {
    s32 flags;
    u32 next_live;
    u8 pad8[0x0C];
    u8 state_buf[0x54];
    u32 buf;
    u8 pad6C[124];
    f32 life_remaining;
    f32 life_decay_rate;
    F5Ptr32 tick_cb;
    u8 padF4[0x18];
};

struct Rs3dSplitscreenCellId {
    s16 id;
    s16 cmd_id;
};

struct Rs3dGroupAllocSub {
    u32 next;
    s32 base_ptr_word;
    s32 dl_cmd;
    s32 flags_s32;
    u8 pad10[0x34];
};


struct Rs3dGroupRebindSub {
    u32 ptr;
    u32 ref_sub;
    u32 flags;
    u8 padC[0x38];
};


struct Rs3dProxyAuthorSub {
    u32 next;
    u32 target_node;
    u32 dl_cmd;
    u32 flags;
    u32 aux_word;
    Rs3dRgba color;
    u8 pad18[0x2C];
};


struct SectorGlowEntryRec {
    u32 obj;
    s8 idx;
    u8 pad5[0x235];
    u8 glow_active;
    u8 pad23B;
    s32 geom;
};


struct ParticlePoolTbl {
    s32 mask;
    Rs3dParticlePoolTickEntry entries[1];
};

struct LightBlendTarget {
  u8 pad0[0x24];
  u32 light_blend_rec_ptr;
  u8 pad28[0x48];
  F5Vec3f dst_pos_vec_x;
  u8 pad7C[0x20];
  u8 color_r;
  u8 color_g;
  u8 color_b;
};


struct Rs3dFxCtx {
    s16 x;
    s16 y;
    s16 z;
    u8 size_param;
    u8 fade_param;
    u8 pad8[0x40F8];
    struct FxNode {
        u32 next;
        u8 pad4[0xC];
        u8 rec[0x84];
    } node;
    u8 r;
    u8 g;
    u8 b;
    u8 pad4197[0x4D];
    f32 timer;
    f32 angle;
};


struct Rs3dGateEntry {
  u8 pad0[8];
  u8 flags;
  u8 pad9[0x33];
};

struct Rs3dGateHdr {
  u8 pad0[0x18];
  Rs3dGateEntry entries[1];
};

struct Rs3dTileCellAllocCtx {
    u32 mask[4];
    u16 slot_to_cell[0x80];
    u8 cell_to_slot[0x900];
    u32 free_tbl;
    u16 span_start[0x80];
    u16 span_words[0x80];
    u32 data_base;
    u32 lru_ring;
};

struct Rs3dGlyph {
    u8 pad0;
    u8 line_height;
    u8 pad2[2];
    s8 y_offset;
    s8 width;
    u8 tile_delta;
    u8 extra_flags;
};


struct Rs3dGroupRec {
    u32 entries;
    u8 mode_flags;
    u8 joint_idx_a;
    u8 joint_idx_b;
    u8 pad7;
    u16 idx;
    u8 padA[2];
    u8 elems_base[6];
    u8 group_flags;
    u8 alpha;
    u8 tint[3];
};


struct Rs3dPadStatePollBytes {
#if defined(__mips__) || defined(_MIPS_SZPTR)
    /* Big-endian N64 stores the low byte of the 32-bit word at +4..+7 at offset +7;
     * little-endian x86-64 hosts store that low byte at offset +4. */
    u8 pad0[7];
    u8 fld_7;
#else
    u8 pad0[4];
    u8 fld_7;
    u8 pad5[3];
#endif
};

struct ColoredRectBatchCtx {
    u16 count;
    Rs3dColoredRectEntry entries[16];
};

struct Rs3dHitRec {
    u8 flags_u8;
    u8 pad1[7];
    u32 ent;
    u8 padC[4];
    s32 vert_indices;
    u8 pad14[0x10];
    F5Vec3f pos;
    s32 packed_key_s32;
};

struct Rs3dHobGeomNode {
    u32 next;
    u8 pad4[0x1C];
    u32 id_u32;
    u32 verts;
    u32 indices;
};


struct Rs3dHudTexScaleSlot {
    u8 pad0[4];
    s16 w;
    s16 h;
    u32 tex_ids;
    u32 coords;
    u32 flags;
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[4];
    f32 scale_x;
    f32 scale_y;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 r2;
    u8 g2;
    u8 b2;
    u8 a2;
    u8 pad30[0xC];
};


struct Rs3dSpriteTexBuildSlot {
  u8 pad0[4];
  s16 w;
  s16 h;
  u32 tile_table;
  u32 xy_table;
  u32 flags_u32;
  f32 pos_x;
  f32 pos_y;
  u8 pad1C[0x10];
  u8 color_r;
  u8 color_g;
  u8 color_b;
  u8 color_a;
  u8 pad30[0x8];
  s8 shadow_dx;
  u8 shadow_dy;
  u8 alpha;
  u8 pad3B;
};

struct Rs3dHudObj {
  f32 fade_alpha;
  u8 pad4[0x1C];
  f32 quick_slot_alpha;
  f32 primary_slot_alpha;
  f32 aux_slot_alpha;
  u8 pad2C[0xA];
  u16 box_green_tex;
  u16 box_yellow_tex;
  u16 item_icon_tex_ids[19];
  u16 active_icon_tex_ids[15];
  u8 pad7E[2];
  Rs3dSpriteTexBuildSlot c_memcpy_rs3d_lo_slot3_c_sprite_tex_obj_buil;
  Rs3dSpriteTexBuildSlot primary_box_layer;
  Rs3dSpriteTexBuildSlot quick_icons_layer;
  Rs3dSpriteTexBuildSlot obj_build_rs3d_lo_slot3_c_sprite_tex_obj_bui;
  s16 primary_base_x;
  s16 primary_base_y;
  s16 quick0_base_x;
  s16 quick0_base_y;
  s16 quick1_base_x;
  s16 quick1_base_y;
  s16 quick2_base_x;
  s16 quick2_base_y;
  s16 primary_slot_xy[2];
  s16 quick_slot_xy[6];
  s16 primary_box_tex;
  s16 quick0_box_tex;
  s16 quick1_box_tex;
  s16 quick2_box_tex;
  s16 primary_icon_tex;
  s16 quick0_icon_tex;
  u8 pad19C[0x358 - 0x19C];
  u32 glyph_ctx;
  u32 value_text_node;
  u32 pickup_text_node;
};


struct Rs3dJointIdxPad {
  s8 v[4];
  u8 pad4[0x3C];
};


struct Rs3dInstHdr {
    u32 model;
    s32 flags;
    s16 state;
    s8 sub_state_a;
    s8 sub_state_b;
};

struct Rs3dInstLinkNode {
  u32 next;
  u32 pad4;
  u32 sub_ptr;
};


struct Rs3dDlInstNode {
    s32 sibling_node;
    s32 vis_flags;
    u32 dl_head;
    u32 render_node_ptr;
    u8 mat[0x30];
    RenderNode sub;
};


struct Rs3dInstOwner {
    union {
        u32 p;
        u8 b;
    } count_ptr;
    u8 pad4[4];
    u8 render_flags;
    u8 rs3d_lo_inst_owner_byte;
    u8 alpha;
    u8 padB;
    u32 bits[4];
    u32 inst_ptr;
    u32 thing;
};


struct Rs3dAgeSweepInst {
    u32 subs;
    u32 owner;
    u16 id;
    u16 slot;
    u16 next;
    u16 prev;
    u16 tick_stamp;
};


struct Rs3dCullRangeInst {
    u32 pad0;
    u32 owner;
    u8 pad8[0x8];
    u16 cull_flags;
};

struct Rs3dPickupCountInst {
    u32 nodes;
    u8 pad4[4];
    u16 model_id;
};

struct Rs3dPagedAnimItem {
    u8 pad0;
    u8 hdr_words;
    u8 pad2[0xE];
    u32 hdr_ptr;
    u16 rom_off_words;
    u8 pad16[0x1C];
    u16 byte_count;
    u32 cache_addr;
};


struct ParticleClaimItem {
    u32 flags;
    u32 pad4;
    u16 pad8;
    u16 idx;
};

struct Rs3dKeyEntry {
  s32 key;
  u8 pad4;
  u8 val;
  u8 pad6[2];
};


struct Rs3dKeyPair {
    u8 key;
    u8 val;
};


struct AudioSeqTableCtx {
    u8 pad0[0x3C];
    u32 void_array[0x8B];
    u32 seq_handles[0x8B];
};


struct Rs3dLayerSortRec {
 s32 id;
 u8 sort_key;
 u8 state;
 u8 pad[2];
};

struct Rs3dLayerTableHdr {
    u32 entries;
    u16 count;
    u16 capacity;
};


struct Rs3dLightRec {
    u32 next;
    u8 active;
    u8 _pad5[0xF];
    F5Vec3f dir;
    F5Vec3f color;
    u8 _pad2C[0x24];
};

struct Rs3dWorldLinkIdxPair {
  u16 vtx_idx_word;
  u16 link_flags;
  u16 to_dst;
  u8 pad6[0x10];
};

struct Rs3dGroupFlagsLinkNode {
    u32 next;
    u32 pad4[2];
    u32 flags;
};

struct Rs3dGroupValLinkNode {
    u32 next;
    u32 pad4[3];
    s32 val;
};

struct Rs3dDlTintLinkNode {
    u32 next;
    u32 pad4[4];
    u8 tint[3];
};

struct Rs3dDlAlphaLinkNode {
    u32 next;
    u32 pad4[2];
    u32 flags;
    u32 pad10;
    u8 pad14[3];
    u8 alpha;
};

struct Rs3dLightPoolSrcElem {
  f32 radius;
  s32 x;
  s32 y;
  s32 z;
  u8 c[3];
  u8 pad13;
};

struct LightPoolListCtx {
  s16 count;
  u16 built_count;
  Rs3dLightPoolSrcElem src[23];
  u32 dst_head;
  u8 pad1D4[0x4C];
  Rs3dLightPoolDstNode nodes[23];
};

struct PolyStreamLocalCtx {
    s32 next;
    s32 reserved;
    u32 out_buf;
    u32 count;
    u8 pad10[0x30];
};


struct Rs3dPadAnalogXSlot {
 u8 pad_0[0x2];
 s8 analog_x_raw_s8;
 u8 pad_end[0x3];
};

struct Rs3dPadAnalogYSlot {
 u8 pad_0[0x3];
 s8 analog_y_raw_s8;
 u8 pad_end[0x2];
};

struct Rs3dStageCaptionOverlayArg {
 u8 pad_0[0x4380];
 s32 font_handle;
 s32 text_obj_handle;
};

struct Rs3dParticleSweepMask {
    u32 bits[4];
};

struct DlInstMaskArg {
    u8 pad_0[0xC];
    u32 mask[1];
};

struct ShadowOrientMat {
    u32 pad0;
    f32 m[9];
    f32 pos[3];
};

struct Rs3dMenuItem {
    u32 next;
    u8 pad04[8];
    u32 metric;
    u8 pad10[4];
    f32 x_off;
    u8 pad18[0xC];
    f32 scale;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad2C[0x14];
    f32 ease_t;
};


struct Rs3dMeshCache {
  u32 alloc_mask[2];
  u16 slot_to_id[64];
  u8 id_to_slot[0x1A0];
  u32 heap;
  u16 slot_block[64];
  u16 slot_size[64];
  u32 pool_base;
  s32 rom_handle;
  u32 lru;
};

struct Rs3dMeshHdr {
  u16 flags;
  u8 pad2[0xA];
  u16 num_verts;
  u16 vert_off;
  u16 vert_end;
  u16 rom_lo;
  u16 rom_hi;
  u16 idx_lo;
  u16 idx_hi;
  u16 idx_size;
  u16 unpacked_idx_size;
  u8 pad1E[4];
};

struct Rs3dMeshMgr {
    u8 pad0[4];
    u32 mq;
    u32 mesh_offsets;
    u32 mesh_data_base;
    u8 pad10[0xDCA];
    u16 count;
    u32 bits_a[13];
    u32 bits_b[13];
    u32 queue[0x1A0];
    u8 busy;
};

struct Rs3dMeshRec {
    u8 pad0[8];
    u16 model_id;
};

struct Rs3dMesh {
    u8 pad0[0x20];
    u32 batch_pool;
    u32 verts;
};

struct Rs3dPagedAnimCacheMgr {
    u32 bits[2];
    s32 data_rom_handle;
    s32 hdr_rom_handle;
    u8 idx_to_slot[0x300];
    u16 slot_to_idx[0x40];
    u8 span_start[0x40];
    u8 span_pages[0x40];
    s8 refcnt[0x40];
    u32 lru_ring;
    s32 free_tbl;
    u32 data_base;
    u8 pad45c[4];
    s32 slot_count;
};

struct Rs3dCamSceneMgrInst {
  u32 node;
};

struct Rs3dCamDissolveMgrInst {
    u32 node;
};

struct Rs3dModeDesc {
    f32 fade_dist_scale;
    u32 cfg_word;
    u16 exp_pool_kb;
    u16 base_pool_kb;
    u16 tex_atlas_kb;
    u16 aux_pool_kb;
    u16 dl_pool_kb;
    u16 anim_cache_pages;
    u32 mode_flags;
};


struct Rs3dSectorResModeEntry {
  u8 pad00[0x10];
  u8 flags;
  u8 pad11[3];
};

struct Rs3dHashLookupModelHdr {
    u8 name[0x14];
    u32 entry_table_ptr;
    u32 parts;
    u8 pad1C[0x1E];
    u16 refcount;
};

struct DlInstPartRec {
    u16 flags;
    u8 pad_2[8];
    struct sVec3s pos;
    struct sVec3s rot;
};

struct Rs3dDlInstModelHdr {
    u16 header;
    u8 pad_2[0x20];
    DlInstPartRec parts[1];
};

struct Rs3dMotionCtx {
    u8 pad0[0xD2E0];
    u8 alpha_b[3];
    u8 padD2E3[0x19];
    f32 dt;
    s16 vel[3];
    u8 padD306[0x26];
    u32 count;
    u32 next;
    u8 padD334[0xC];
    u8 transform_node[0x74];
    struct sVec3s prev;
    u8 padD3BA[2];
    f32 radii[24];
    u8 probes[0x120];
    s32 n_probes;
};


struct Rs3dMtx4x3 {
  F5Vec3f rows[4];
};

struct Rs3dMtxF {
  f32 m[4][4];
};

struct Rs3dTexAtlasAnimNode {
    u32 pad0;
    u32 flags;
};


struct Rs3dTransformTreeNode {
    u32 parent;
    u32 sibling;
    u32 sub_ptr;
    u32 sub;
    u8 mat[0x30];
};

struct Rs3dBoneTransformNode {
  u8 pad0[0x10];
  Rs3dMtx4x3 mtx;
  u8 pad40[0x44];
};

struct Rs3dBillboardTailSub {
    f32 scale_x;
    f32 scale_y;
    u8 col[4];
    u16 tex_idx;
    u8 padE[0x12];
    f32 roll_angle;
};

struct Rs3dBillboardSceneNode {
    u32 next;
    u8 pad4[0xC];
    f32 mtx[9];
    f32 pos[3];
    u8 pad40[0x44];
    Rs3dBillboardTailSub tail;
};


struct Rs3dMatrixNodeObj {
  u32 next;
  u32 pad4[3];
  f32 mtx[16];
};

struct Rs3dMatrixNode {
    u32 next;
    u32 pad4[3];
    u8 mat[0x40];
};

struct Rs3dPickupCountNode {
    u32 next;
    u8 pad4[0x10];
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[0xC];
    u8 r, g, b, a;
};

struct Rs3dShadowThingObj {
    u8 pad0[0x88];
    u32 aux_sub;
    u8 pad1[0x90 - 0x8C];
    u8 render_flags;
    u8 pad2[0x100 - 0x91];
    u32 shadow_node;
};

struct Rs3dLightingPoolObj {
    u8 pad0[0x1D4];
    s8 ambient_flag;
    u8 pad1D5[0x1B];
    f32 ambient_r, ambient_g, ambient_b;
    u8 pad1FC[0x24];
    u8 bytes220[23][0x50];
    u32 out_recs;
    u32 entry_ptrs;
    u8 pad958[2];
    s16 count95A;
};

struct Rs3dParticleEmitBoundsObj {
  u8 pad0[0x22];
  s16 radius_q8;
  s16 center_x_q8;
  s16 center_y_q8;
  s16 center_z_q8;
};


struct Rs3dStickyLockCtxObj {
    u8 pad0[0x8];
    u32 node_ptr_slot;
    u32 render_node;
    u8 pad10[0x30];
    u8 render_node_buf[0x08];
    u32 render_flags;
    u8 pad2[0x60 - 0x4C];
    u32 prims;
    u8 pad3[0x84 - 0x64];
    Rs3dTaggedNode nodes[4];
    u16 target_tex_id;
};

struct Rs3dMuzzleLifetimeSlot {
    u32 next;
    u8 pad4[0x30];
    f32 world_pos[3];
    u8 pad40[0x17];
    u8 alpha;
    u8 pad58[0x2C];
    f32 life_t;
    f32 decay_rate;
};

struct Rs3dMuzzleQuadHolder {
    Rs3dMuzzleLifetimeSlot slots[4];
    s32 active_mask;
};


struct Rs3dMuzzleDiscTail {
    u32 next;
    u32 sub_ptr;
    u32 flags;
    u8 pad0C[0x14];
    u32 desc;
    u32 verts;
    u8 pad28[0x1C];
};

struct Rs3dMuzzleDiscHolder {
    u32 hdr;
    Rs3dMuzzleItem items[4];
    Rs3dMuzzleDiscTail tail;
};

struct Rs3dPagedCacheObj {
    u8 pad0[8];
    s32 data_rom_handle;
    s32 hdr_rom_handle;
    u8 idx_to_slot[0x300];
    u16 slot_to_idx[0x40];
    u8 pad390[0x80];
    s8 refs[0x40];
    s32 suballoc_handle;
    s32 ctrl_block;
    u32 data_base;
    u8 pad45c[0x14];
};


struct Rs3dParticlePageTableObj {
    u8 pad0[0x70];
    f32 pos[3];
    u8 pad7c[0x88];
    TextPageObj sub;
};


struct Rs3dDriveRingStrObj {
    u8 pad0;
    u8 mode_code_u8;
    u8 underwater_mode;
    u8 cur_r;
    u8 cur_g;
    u8 cur_b;
    u8 pad6[2];
    f32 cur_fog_near;
    f32 cur_fog_far;
    f32 ease_t;
    f32 ease_rate;
    u8 start_r;
    u8 start_g;
    u8 start_b;
    u8 target_r;
    u8 target_g;
    u8 target_b;
    u8 pad1E[2];
    f32 start_fog_near;
    f32 start_fog_far;
    f32 target_fog_near;
    f32 target_fog_far;
};


struct Rs3dAnimChannelDoneObj {
    u32 hdr;
    Rs3dAnimSlotKeyElem elems[1];
};

struct Rs3dAuxZeroInitObj {
    s32 ctx_release_s32;
    s32 anim_block;
    u8 flags_u8;
    u8 anim_frame_seq;
    u8 state_a;
    u8 state_b;
    u8 pad_0c[0x0B];
    u8 slot_idx;
    u32 anim_data_buf;
    s32 id_s32;
    s32 table16_insert_s32;
};

struct Rs3dFrustumVisTestObj {
    u32 u16_ptr;
    u32 pad4;
    u32 pad8;
    u32 bits[4];
    u32 attach_slots;
};


struct Rs3dDriveRingVec3Triad {
    F5Vec3f pos;
    F5Vec3f fwd;
    F5Vec3f util_6_f5_vec3f;
};

struct Rs3dScreenTintFlashObj {
    u16 entry_count;
    SithActorCountdownSub entries[16];
    u8 mode_code_u8;
};

struct Rs3dTexQuadInstObj {
  u8 pad0[8];
  s32 scale_ptr;
  s32 node_ptr;
  u8 pad10[0x30];
  u8 node_data[0x44];
  u8 quad_prim[0x30];
};

struct ParticleSpawnActorView {
    u8 pad0[0x24];
    u32 rgb_tail_rec8_ptr;         /* 0x24 */
    u8 pad28[0x1B8];
    f32 vel_x;           /* 0x1E0 */
    f32 vel_y;           /* 0x1E4 */
};

struct SaveSlotUnlockMask {
  u8 pad0[0x36];
  u8 max_level;
  u8 pad37;
  u8 bitmap[0x20];
};


struct MeshDescRoot {
    u8 pad0[0x10];
    u32 mid;
};


struct ThingShadowWrap {
    u32 shadow_group_ptr;
};

struct Rs3dOmodCtx {
    u8 pad0[8];
    u32 indices;
    u32 blob;
    u32 items;
};

struct Rs3dOmodHdr {
    u16 hdr_flags;
    u8 pad2[0xA];
    u16 idx_base_word;
    u16 vtx_base_word;
    u16 geom_bytes;
    u16 count_u16;
    u16 geom_off_hi;
    u8 pad16[8];
    u16 override_mat_idx;
    u8 pad_20[2];
    u16 first_part; /* 0x22 mesh_omod_record_build first stream entry (entries stride 0xB u16) */
};

struct OptionsBitEntry {
    u8 pad00[4];
    u8 bit;
    u8 pad05;
};

struct Rs3dOptionsToggleEntry {
    u16 off_str;
    u16 on_str;
    u8 bit;
    u8 pad;
};

struct SineOscAnimCtx {
    u8 flags;
    u8 pad1[3];
    f32 osc_time;
    f32 osc_amp;
};

struct Rs3dTrailQuadOutNode {
    u32 next;
    u8 pad4[0xC];
    f32 m[12];
    u8 pad40[0x14];
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad58[0x64];
    s16 v0_x;
    s16 v0_y;
    s16 v0_z;
    s16 v1_x;
    s16 v1_y;
    s16 v1_z;
    s16 v2_x;
    s16 v2_y;
    s16 v2_z;
    s16 v3_x;
    s16 v3_y;
    s16 v3_z;
};

struct Rs3dParticleExpirePos {
    s16 x, y, z;
    u16 w;
};


struct LightBlendOutRec {
  u8 pad0[0x20];
  F5Vec3f ambient_rgb;
  u8 pad2C[0x24];
  u32 point_lights_head;
  u32 pad54;
  F5Vec3f src_pos_vec_f5_vec3f;
  F5Vec3f blend_delta_vec_x;
  F5Vec3f dir_light_rgb;
  u8 pad7C[0x24];
  Rs3dBlendVecSub point_lights[3];
  s8 light_count;
  s8 dir_light_mode;
  u8 pad192[2];
};


struct InvRingMenuCtx {
    u8 pad0[0x35C];
    u32 rec_entries_ptr;
    s32 preview_inst;
    s16 preview_slot_id;
    u8 pad366[2];
    s32 menu_state;
    s32 col_expand_t;
    s16 prev_slot_id;
    u8 pad372[0xA];
    u8 action_mode;
    u8 pad37D[3];
    u32 store_bind_u32;
    u8 pad384[4];
    f32 fly_anim_t;
    u8 pad38C[0x18];
    u8 idx_u8[4];
    s32 item_dl_insts[4][20];
    s16 item_ids[4][20];
    f32 item_spin_speeds[4][20];
    f32 item_rot_angles[4][20];
    u8 active_ring;
    u8 pad809;
    u8 scale_quantize_state;
    u8 pad80B[0x21];
    s32 row_expand_t;
    s32 preview_alpha;
    s32 assigned_slot_id;
};

struct Rs3dPadBtnSlot {
    u16 pad_held_buttons_getter_tbl_word;
    u16 stick_xy;
    u8 mode_code_u8;
    u8 pad5;
};

struct Rs3dPadCtl {
    u8 pad0[0xEA];
    u8 slot_flags;
    u8 padctl_ptr_byte;
    u8 asset_pair_idx;
    u8 count_u8;
    u8 word_unpack_u8;
    u8 flags_u8;
};

struct Rs3dPadEnt {
  u32 cfg_difficulty10_u32;
  u32 cfg_word14_u32;
  u32 cfg_word18_u32;
  u32 cfg_word1c_u32;
#if defined(__mips__) || defined(_MIPS_SZPTR)
  /* Big-endian N64 stores each 16-bit packed save field high-byte first;
   * little-endian x86-64 hosts reverse the hi/lo bytes when aliasing the swapped halfwords. */
  u8 level_health_hi;
  u8 level_health_lo;
  u8 quick_slots_hi;
  u8 quick_slots_lo;
#else
  u8 level_health_lo;
  u8 level_health_hi;
  u8 quick_slots_lo;
  u8 quick_slots_hi;
#endif
  u8 pad14[0x22];
  u8 max_level;
  u8 difficulty;
  u8 pak_bitmap[0x16];
} __attribute__((packed));

struct Rs3dPadSlot {
    s32 active_id;
    u8 pad0[0xC];
    u8 flags;
} __attribute__((packed));

struct Rs3dPadProbeStatusRec {
 u8 pad[4];
 u8 status;
 u8 pad5;
};

struct Rs3dReadBuf {
    u32 tex_hdr_word0_u32;
    u32 tex_hdr_word1_u32;
    u8 data[0x44];
};

struct Rs3dPagedCtx {
    u8 pad_0[0x1B8C];
    s32 rom_handle;
    u8 pad_1b90[0xC];
    u32 id_list;
    u16 anim_count;
    u16 anim_frame_total;
    u16 anim_mat[0x40];
    u8 anim_len[0x40];
    u16 anim_base[0x40];
    u8 pad_1ce4[0x350];
    u16 spec_count;
    u16 spec_mat[0x800];
    u8 pad_3036[0x7A];
    Rs3dReadBuf buf;
};

struct Rs3dPakPkt {
  u32 save_words[4];
  u16 flags;
  u16 pak_subfields;
  u16 pad14;
  u8 c_memcpy_u8[0x10];
  union 
  {
    u16 h;
    u8 b[0x10];
  } pad_cfg_block;
  u8 mode_cell_ptr_byte;
  u8 difficulty;
  u8 pak_bitmap[0x16];
};


struct Rs3dAnimProgressSlot {
    s32 flags;
    u8 pad4[8];
    f32 progress;
    f32 rate;
    u8 pad14[0x50];
};


struct Rs3dParticleVel {
    s16 vx;
    s16 vy;
    s16 vz;
    u8 flags;
    u8 pad7;
};

struct Rs3dParticleChunk {
    s32 free_head;
    s32 spawn_cursor;
    u32 next;
    u32 states;
    u32 lut_a;
    u32 lut_b;
    Rs3dParticleVel vels[32];
};


struct Rs3dUvPair {
    s16 u;
    s16 v;
};

struct Rs3dParticleLutVec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};

struct Rs3dParticleLut {
    u8 pad0[0x140];
    Rs3dParticleLutVec3s radial_vel_lut[32];
    Rs3dParticleLutVec3s gravity_accel_lut[32];
    Rs3dParticleLutVec3s sphere_vel_lut[32];
    Rs3dParticleLutVec3s slow_sphere_vel_lut[32];
    Rs3dParticleLutVec3s splash_vel_lut[32];
    Rs3dParticleLutVec3s disc_vel_lut[32];
    Rs3dParticleLutVec3s rise_vel_lut[32];
    F5ColorRGBA warm_fade_colors[64];
    F5ColorRGBA cool_fade_colors[64];
    F5ColorRGBA white_ease_colors[64];
    F5ColorRGBA white_pulse_colors[64];
    Rs3dUvPair shrink_size_lut[64];
    Rs3dUvPair expand_size_lut[64];
    Rs3dUvPair small_shrink_lut[64];
    Rs3dUvPair step_size_lut[4];
};

struct Rs3dParticleSub {
    u8 pad0[4];
    u16 tex_id;
    u16 count;
    f32 quad_w;
    f32 quad_h;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u32 uv_anim_cb;
    u32 uv_keyframes;
    u16 uv_scale_u;
    u16 uv_scale_v;
    f32 scale_x;
    f32 scale_y;
};

struct Rs3dParticleSlot {
    u32 flags;
    u8 pad4[0x64];
    u32 buf;
    u8 pad6C[0x1C];
    Rs3dParticleSub sub;
    u8 padB0[0x38];
    f32 prog;
    f32 decay_rate;
    u32 fn;
    F5Vec3f pos;
    u8 pad100[0xC];
};

struct Rs3dParticleMgr {
    u32 mask;
    Rs3dParticleSlot slots[8];
    u16 debris_tex_id;
};


struct Rs3dParticleState {
    s16 seed_phase;
    u16 life;
    s32 state_word;
};

struct Rs3dParticleSys {
    s32 flags;
    u16 tex_idx;
    u16 pad06;
    f32 scaleX;
    f32 scaleY;
    s32 param_word;
    u32 vel_table_a;
    u32 vel_table_b;
    s16 emit_w;
    s16 emit_h;
    f32 rate_base;
    f32 rate_scaled;
    u32 cur_block;
    u8 pad2C[0x1C];
    s16 rand_mask_x;
    s16 rand_mask_y;
    s16 rand_mask_z;
    s16 pad4E;
    s16 bias_x;
    s16 bias_y;
    s16 bias_z;
    u8 pad56[0x12];
    u32 node_list_head;
    u32 first_node;
    u8 pad70[0x30];
    RenderNode node;
    u32 chunks;
    u32 states;
    s16 type;
    u16 padEE;
};


struct Rs3dParticlePoolSlotView {
    u32 flags;          /* 0x00 */
    u8 pad04[0x64];
    u32 buf;            /* 0x68 */
    u8 pad6C[0x1C];
    ParticleSub render_sub;        /* 0x88 .. 0xB0 */
    u8 padB0[0x38];
    f32 prog;            /* 0xE8 */
    f32 decay_rate;            /* 0xEC */
    u32 update_fn; /* 0xF0 fnptr: void (*)(void *, s32) */
    F5Vec3f pos;          /* 0xF4 */
    F5Vec3f vel;         /* 0x100 */
};

struct Rs3dPoolHdr {
    u32 mask;           /* 0x00 */
    Rs3dParticlePoolSlotView slots[8];   /* 0x04 .. 0x864 */
    u16 debris_tex_id;           /* 0x864 */
    u16 blood_tex_id;           /* 0x866 */
    u16 blood_green_tex_id;           /* 0x868 */
};

struct Rs3dPoolObj {
    u8 pad0[0x338];
    u32 entries[190];
    u8 pad630[4];
    s16 count;
};

struct GlyphPos2s {
    u16 x;
    s16 y;
};

struct Rs3dMuzzleDiscPrim {
    u32 flags;
    u32 layout_word;
    u32 texmat_word;
    u16 vtx_idx_0;
    u16 vtx_idx_1;
    u16 vtx_idx_2;
    u16 vtx_idx_3;
    u8 rgba[12];
};

struct Rs3dTexLayerQuadRec {
    u32 flags;
    u32 layout_word;
    u32 texmat_word;
    s16 vtx_idx_0;
    s16 vtx_idx_1;
    s16 vtx_idx_2;
    s16 vtx_idx_3;
    F5ColorRGBA color;
};

struct Rs3dQuat {
  f32 w;
  f32 x;
  f32 y;
  f32 z;
};

struct Rs3dQueueCtx {
    u8 pad0[0x3C];
    u32 void_array[0x8B];
    u32 seq_handles[0x8B];
    u8 pad494[8];
    u32 msgq;
};

struct Rs3dQueueMsg {
    u8 pad0[0xC];
    u32 flag_ptr;
    u16 key;
    u8 extra;
};


struct Rs3dRamp {
    u8 pad0[3];
    Rs3dColor c3;
    u8 pad6[2];
    f32 fog_near, fog_far, blend_t, blend_rate;
    Rs3dColor start_color;
    Rs3dColor target_color;
    u8 pad1E[2];
    f32 ramp_state_ptr, start_fog_far, ramp_val_f8_arg, ramp_val_fc_arg;
    u8 mode_code_u8;
};


struct Rs3dLightBlendRec {
  u16 flags_u16;
  u8 pad2[0x22];
  s16 src_pos_vec_x;
  s16 src_pos_vec_y;
  s16 src_pos_vec_z;
  u8 pad2A[6];
  s16 sp_d_x;
  s16 sp_d_y;
  s16 sp_d_z;
};


struct HudTimedBitsWord {
#ifdef PC_PORT
    /* Big-endian N64 allocates bitfields MSB-first; little-endian x86-64 allocates LSB-first. */
    u32 lo : 12;
    u32 mid : 12;
    u32 hi : 8;
#else
    u32 hi : 8;
    u32 mid : 12;
    u32 lo : 12;
#endif
};

struct InvRingItemRec {
  s16 id;
  s16 kind;
};

struct Rs3dGlowArcEmitRec {
  u8 pad0[0xC];
  u32 segment_emit;
  u8 pad10[4];
  u32 seg_head;
};

struct Rs3dRenderObj {
  u32 next;
  s32 linkIdx;
  u8 pad08[4];
  s32 flags;
  u8 pad10[4];
  F5ColorRGBA col;
  u32 rect;
  u8 alpha;
  s8 order;
  u8 pad1E[0x26];
};


struct Rs3dParticleWorldCtx {
    u8 pad0[0x98C];
    Rs3dParticleSweepMask active_mask;
    u8 pad99C[0x3FC];
    u32 slots[0x60];
};

struct Rs3dSceneFadeState {
    u8 pad_0[0x344];
    f32 health_scale;
    f32 endur_scale;
};

struct SceneShort4 {
  s16 x;
  s16 y;
  s16 z;
  s16 w;
};

struct Rs3dScenePool {
  Rs3dFxPointNode nodes[190];
  u8 fx_params_buf[0x100];
  SceneShort4 jitter_offsets[32];
  u8 probe_ring_storage[0x100];
  s32 particle_flags;
  s16 flake_tex_id;
  u8 pad_D2D6[2];
  f32 scale_x;
  f32 scale_y;
  u8 color_r;
  u8 color_g;
  u8 color_b;
  u8 color_a;
  u32 size_anim_cb;
  u32 size_keyframes;
  s16 uv_scale_u;
  s16 uv_scale_v;
  f32 fade_dist;
  f32 fade_dist_scaled;
  u32 node_head;
  u8 pad_D2FC[0xC];
  s16 bounds_min_x;
  s16 bounds_min_y;
  s16 bounds_min_z;
  u8 pad_D30E[2];
  s16 bounds_size_x;
  s16 bounds_size_y;
  s16 bounds_size_z;
  u8 pad_D316[0x12];
  u32 probe_ring_buf;
  u8 pad_D32C[0xC];
  u32 node_list_head;
  u32 first_node;
  u8 pad_D340[0x30];
  u8 first_node_sentinel[0x8];
  s32 render_flags;
  u8 pad_D37C[0x14];
  u32 render_desc;
  u8 pad_D394[0x28];
  f32 radii[0x18];
  F5Vec3f centers[0x18];
  s32 box_count;
};

struct Rs3dSceneStepCtx {
    u8 pad_0[0x84C];
#ifdef PC_PORT
    /* Big-endian N64 packs these 8-bit bitfields sequentially in memory order;
     * on little-endian x86-64 u32 bitfields reverse byte order, so use plain u8 fields. */
    u8 menu_lock_flag;
    u8 quit_flag;
    u8 exit_flag;
    u8 save_exit_flag;
#else
    u32 menu_lock_flag : 8;
    u32 quit_flag : 8;
    u32 exit_flag : 8;
    u32 save_exit_flag : 8;
#endif
};

struct Rs3dScratch {
    u8 pad0[8];
    u32 cmd_ptr;
    s32 count;
    u8 pad10[0x30];
};

struct Rs3dSectorCtx {
  u32 hdr;
  s32 portal_list;
  u8 pad08[8];
  u32 sectors;
  u32 portals;
  u32 portalLinks;
  u32 visited_masks;
  u8 pad20[8];
  u8 retBase[0x0C];
  F5Ptr32 render_head; /* HANDLE of Rs3dRenderObj* head */
  u8 pad38[0x30];
  u32 objs;
  u8 pad6C[8];
  u16 secToObj[0x918];
  s32 fetch_lru_s32;
  u32 visBuf;
  u8 pad12AC[8];
  F5ColorRGBA col12B4;
  u16 lastSector;
  u8 pad12BA[2];
  u32 visited[0x4A];
  s32 skyCnt;
};

struct Rs3dSector {
  u16 flags;
  u8 pad02[3];
  u8 rgb[3];
  u8 pad08[8];
  u16 portalIdx;
  u8 pad12[0x10];
  s16 radius;
  s16 cx;
  s16 cy;
  s16 cz;
  u8 pad2A[0x0C];
  u16 id_u16;
  s32 id_s32;
  u8 pad3C[2];
  u8 hasExtra;
  u8 extraIdx;
};

struct Rs3dShadowOutMat34 {
 f32 cross_vec_x;
 f32 dir_vec_x;
 f32 sp_d_x;
 f32 cross_vec_y;
 f32 dir_vec_y;
 f32 sp_d_y;
 f32 cross_vec_z;
 f32 dir_vec_z;
 f32 sp_d_z;
 f32 proj_pos_x;
 f32 proj_pos_y;
 f32 proj_pos_z_float;
};


struct Rs3dShadowSrcPosVec2 {
 f32 delta_dir_vec_x;
 f32 delta_dir_vec_y;
};

struct Rs3dMuzzleQuadSlot {
    u8 pad0[0x10];
    u8 quad_sub_buf[0x24];
    f32 muzzle_offset_vec_x;
    f32 muzzle_offset_vec_y;
    f32 muzzle_offset_vec_z;
    u8 pad40[0x14];
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad57[0x2D];
    f32 lifetime;
    f32 decay_rate;
};

struct Rs3dLightingPoolSlot {
    F5Ptr32 flags;
    u8 mode_code_u8;
    u8 pad5[5];
    u16 packed_params;
    u8 padC[8];
    s32 color_pulse_q10;
    u8 pad18[0x0C];
    u32 cell_ptr;
    u8 pad28[0x48];
    f32 pos[3];
    u8 pad7C[48];
    u8 emit_cfg_buf[4];
    f32 radius;
};

struct Rs3dEventLayerTileSlot {
    u8 pad0[5];
    u8 len;
    u8 pad6[2];
    u32 tiles;
    u32 xs;
    u8 pad10[4];
    f32 x;
    f32 y;
    u8 pad1C[4];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 pad2C[0x10];
};


struct InvModelSlotHandle {
  u32 c_memcpy_u32;
  u32 pad4;
  u16 instance_create;
};

struct HudMsgSlotPair {
 s16 dl_id;
 s16 slot_id;
};

struct Rs3dAtlasPendingMaskSlot {
    u16 slot_hi;
    u16 frame_tex_base_word;
    u32 reserved_word;
};

struct Rs3dTileSpriteRec {
    u8 _pad0[0x4];
    s16 cols;
    s16 rows;
    u32 tile_ids;
    u8 _padC[0x8];
    f32 x;
    f32 y;
    u8 _pad1C[0x4];
    f32 sx;
    f32 sy;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    u8 _pad2C[0x18];
};

struct Rs3dSrcTri {
    u16 a;
    u16 b;
    u16 c;
};

struct Rs3dInstRadiusView {
  u8 _pad[20];
  f32 scale_y;
};


struct Rs3dInstScaleView {
 u8 _pad[36];
 f32 scale_z;
};


struct Rs3dInstDepthView {
  u8 _pad[4];
  f32 scale_x;
};

struct Rs3dRectS16X0View {
 s16 x0; 
};

struct Rs3dRectS16Y0View {
 u8 _pad[2];
 s16 y0;
};

struct Rs3dRectS16X1View {
 u8 _pad[4];
 s16 x1;
};

struct Rs3dRectS16Y1View {
 u8 _pad[6];
 s16 y1;
};


struct Rs3dTaskFlagS16View {
 u8 _pad[12];
 s16 kickoff_done;
};

struct Rs3dCtxDriveSlotView {
 s32 ogeo_drive_handle; 
};

struct Rs3dDriveTaskView {
 u8 _pad[5480];
 s32 completion_release_s32;
};

struct Rs3dDriveSyncView {
 u8 _pad[5484];
 s32 sync_acquire_s32;
};

struct DriveRingCloseAView {
 u8 _pad[5488];
 s32 post_close_s32;
};

struct DriveRingCloseBView {
 u8 _pad[5492];
 s32 post_close_s32;
};


struct Rs3dCtxMutexView {
 u8 _pad[4];
 s32 mutex;
};


struct Rs3dEmitRecordWordView {
 u8 _pad[8];
 s32 flags_or_olst;
};


struct Rs3dCtxResHandleView {
 u8 _pad[12];
 s32 omod_res;
};


struct Rs3dHolderMeshCountView {
 u8 _pad[24];
 u16 mesh_idx_count;
};


struct Rs3dQuadValU16View {
  u8 _pad[12];
  u16 tex_idx;
};

struct Rs3dQuadFlagsU16View {
  u8 _pad[14];
  u16 tex_quad_flags_word;
};


struct Rs3dQuadFlagsU32View {
  u8 _pad[8];
  u32 flags_u32;
};

struct Rs3dQuadDescFlagsView {
  u8 flags_u8;
};

struct Rs3dQuadAlphaByteView {
  u8 _pad[29];
  u8 quad_alpha;
};


struct Rs3dCtxHolderPtrView {
 u32 holder_ptr; 
};

struct Rs3dWpDriveStateView {
 u8 _pad[4776];
 u32 drive_state;
};

struct LevelFogPreset {
    u8 fog_enable;
    s8 fog_r;
    s8 fog_g;
    s8 fog_b;
    f32 fog_near;
    f32 fog_far;
};

struct Rs3dStickRet {
    u8 action_code;
    u8 pad1[3];
    s32 stick_ctx;
};

struct Rs3dStrNode {
    u32 next;
    u8 pad4[0x24];
    s8 r, g, b, a;
};

struct Rs3dStreamSec {
    u16 flags;
    u16 name_str_buf_word;
    u16 id_u16;
    u8 data[1];
};

struct Rs3dShadowLinkSub {
    u8 pad0[4];
    u8 flags;
    u8 pad5[3];
    u32 next;
};


struct Rs3dSectorTileWindowSub {
    u8 bits[0x120];
    u8 buf120[0x120];
    u8 buf240[0x120];
    u16 copy_len;
    u16 tile_stamps[0x900];
    u16 id_u16;
    s16 scan_idx;
};

struct Rs3dHobEntryTableSub {
    u16 countA;
    u16 countB;
    Rs3dHobSubEntryDesc entries[1];
};

struct Rs3dInstTintSub {
    u32 render_node;
    u8 pad4[4];
    u16 omod_idx;
    u8 padA[8];
    u8 flags_u8;
    u8 alpha_byte;
    u8 tint_rgb[3];
};

struct Rs3dTrailAllocSub {
  u8 pad0[8];
  u32 node_ptr;
  u32 handle_sub;
  u8 pad10[0x30];
  u8 handle_sub_buf[0x44];
  u8 f20_h[8];
  u32 emitter_sub;
  u32 prim_count;
  u8 emitter_sub_buf[0x28];
  u8 f24_h[0x18];
  u16 wp_id;
  u8 padD6[2];
};


struct Rs3dTargetQuadBuildSub {
    f32 length;
    f32 width_a;
    f32 width_b;
    u32 v_x;
    u32 out_node_ptr;
    u8 mode_code_u8;
};


struct Rs3dHashLookupSub {
    u32 next;
    u32 part;
    s32 flags;
    s32 aux_word;
    s32 dl_cmd;
    s32 color;
    s32 sector_recs;
    u8 pad1C[0x28];
};

struct Rs3dLightPoolInitNode {
    u32 next;
    s8 mode;
    u8 pad5[0x1B];
    s32 ambient_r, ambient_g, ambient_b;
    u8 pad2C[36];
    u8 next_node_buf[4];
    s8 dir_light_type;
    u8 pad55[0xF];
    f32 dir_x, dir_y, dir_z, dir_color_r;
    s32 dir_color_g, dir_color_b;
    u8 pad7C[0x118];
};

struct Rs3dTrailHandleSub {
  u8 pad0[8];
  u32 flags;
  u32 prim_count;
  u8 pad10[4];
  u8 color_rgba[4];
  u8 pad18[8];
  union {
      u32 f20;
      u32 f20_h;
  } f20_u;
  union {
      u32 f24;
      u32 f24_h;
  } f24_u;
  u8 pad28[0x2C];
};

struct Rs3dAnimMarkerSub {
    u8 pad0[2];
    u8 marker_count;
    u8 pad3;
    u16 duration_frames;
    u8 pad6[0x10];
    u8 count_u8[0xE];
    u8 f60_u8[0x10];
};

struct Rs3dHobSpriteStagerSub {
    u32 next;
    u32 id_u32;
    u32 sprite_cmds;
    u32 count_u32;
};

struct Rs3dParticleQuadNodeSub {
    u8 pad0[0x10];
    u8 col[4];
    u8 pad14[0x18];
    f32 life_step;
    u8 pad30[0x30];
    s32 next;
    u8 pad64[0xC];
    f32 mtx[12];
};

struct Rs3dShadowGroupSub {
    u32 next;
    u32 pad4;
    u32 mat_ptr;
    u8 padC[0x4B];
    u8 p_thing;
};


struct Rs3dMgrReleaseInstSub {
    u8 pad0[4];
    s32 parent_node;
    u8 pad8[4];
    u32 heap_free_u32;
    u8 pad10[0x30];
    u8 list_append_u8[0x44];
};


struct Rs3dShadowObjAxisSub {
    u16 pad0;
    u16 axis_w;
};

struct Rs3dPulsedGlowKeySub {
    u8 pad0[0x22];
    s16 intensity_q8;
};

struct Rs3dPulsedGlowEmitterSub {
    u8 pad0[0x24];
    u32 intensity_ptr;
    u8 pad28[0x70 - 0x28];
    F5Vec3f glow_pos;
    u8 pad7C[0x104 - 0x7C];
    Rs3dThingStateSub sith_thing_sub104_rs3d_lo_sub104;
};

struct Rs3dTrailEmitterSub {
  u32 prim_type;
  u32 draw_flags;
  u32 tex_id_packed;
  s16 vert_indices[4];
  s16 u0;
  s16 v0;
  s16 u1;
  s16 v1;
  s16 u2;
  s16 v2;
  s16 u3;
  s16 v3;
  u8 rgba[4];
};

struct Rs3dAiMessageSub {
    u8 pad0[7];
    u8 ai_msg_flag;
    u8 pad8[0xD8];
    u32 puppet_sub;
    u8 padE4[0x72];
    s16 from_value_s16;
    s8 message_ex_s8;
};

struct AudioSeqFadeCfg {
    s32 flags;
    u8 pad4[0xA];
    s16 vol_time;
    u8 vol_target;
    u8 pad11[0x2F];
};

struct Rs3dSubMesh {
  u16 flags;
  u16 flags_u16;
  u16 geom_off;
  u16 geom_count;
  u16 strip_offset;
  u8 padA[0xC];
};

/* Rs3dMeshImage: Rs3dMeshHdr followed by its sub-mesh array
 * (mesh_vertex_slot_alloc walks submeshes at hdr+0x22). */
struct Rs3dMeshImage {
  struct Rs3dMeshHdr hdr;
  struct Rs3dSubMesh submeshes[1];
};
typedef struct Rs3dMeshImage Rs3dMeshImage;


struct SceneDescTransformRec {
    u8 pad0[0xA];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
};

struct Rs3dVec3u {
    u32 x;
    u32 y;
    u32 z;
};

struct Rs3dTargetObj {
    u32 next;
    u8 pad4[0xC];
    u8 init_triple_u8[0x74];
    Rs3dStickyLockElem elems[4];
    u8 pad134[0x4];
    u32 target_thing;
    f32 alpha_mid;
    f32 lock_t;
    Rs3dVec3u pos;
    u8 mode_code_u8;
};

struct Rs3dTaskObj {
    s32 id;
    u32 flags;
};


struct Rs3dMuzzleQuadPlaceCfg {
    f32 to_dst;
    f32 scale;
    f32 roll_angle;
    f32 muzzle_offset_vec_x;
    f32 muzzle_offset_vec_y;
    f32 muzzle_offset_vec_z;
    u8 color_r;
    u8 color_g;
    u8 color_b;
    u8 pad1B;
};


struct SectorGlowAnimRow {
    u8 val;
    u8 pad1[3];
    f32 scale_y;
    f32 z_offset;
    f32 rot_speed;
    u8 flags;
    u8 pad11[3];
};

struct Rs3dHobLookupSlot {
    u16 next;
    u16 pad2;
    u32 ctx;
    s32 hob_ptr;
};

struct Rs3dTexEventLayerCtx {
    u8 flags;
    u8 count;
    u8 sel_idx;
    u8 cap_idx;
    s32 items[8];
    u8 event_bytes[8];
    s32 event_words[8];
    u8 enabled;
    u8 pad4D;
    s16 circle_tex_id;
    s16 rect_tex_id;
    u8 pad52[2];
    u32 caption_layer_hdr;
    u32 slot_layer_hdr;
    Rs3dRadialWheelSlot caption_slot;
    Rs3dRadialWheelSlot dir_slots[8];
    f32 angles[8];
    u8 pad298[8];
    F5Ptr32 bg_node_list_ptr;
    F5Ptr32 bg_node_head;
    f32 bg_mtx[12];
    u8 bg_node_hdr[8];
    u32 bg_node_flags;
    u8 pad2E4[20];
    F5Ptr32 bg_desc_ptr;
    F5Ptr32 bg_vtx_ptr;
    u8 pad300[28];
    u8 bg_desc_hdr[8];
    F5Ptr32 bg_quad_ptr;
    u32 bg_quad_count;
    Rs3dTexLayerQuadRec bg_quads[2];
    F5Vec3f quad35C[4];
    F5Vec3f quad38C[4];
    f32 stick_x;
    f32 stick_y;
};


struct Rs3dTexDescReq {
    s32 tex_pool_ctx;
    u8 _pad4[0x20];
    u32 name;
    s16 w;
    s16 h;
    u8 pixel_fmt;
    u8 _pad2D[3];
    s32 flags;
    u8 _pad34[0xC];
};

struct Rs3dTexEntry {
    u32 desc_flags;
    u32 desc_attrs;
    s16 tex_id;
    u16 pad_a;
};

struct Rs3dTexHdr {
    u32 flags;
    char name[0x3C];
};

struct Rs3dTexMatEntry {
    u16 pad0;
    u16 inst_idx;
};

struct Rs3dTexMatRow {
    s16 tex_flags;
    u16 mat_id;
};


struct Rs3dTexRecCtx {
    u8 tile_w[0x10];
    u8 tile_h[0x10];
    u8 cols;
    u8 rows;
    u8 total_tiles;
    u8 _pad23;
    s32 tex_base;
    s16 tile_ids[0x100];
    Rs3dTileSpriteRec spr;
    Rs3dLightRec lights[3];
    s32 invm_res;
    u8 _pad360[0x4D8];
    u32 font;
    u32 title_text;
    u8 _pad840[4];
    s8 mode_idx;
    u8 _pad845[0x13];
    u32 slots[8];
    u8 _pad878[0x10];
    s16 icons[12];
    u8 _pad8A0[0x78];
    s16 item1_tile;
    s16 item2_tiles[2];
    u8 _pad91E[0x1AA];
    s32 snd_chan_handle;
    s32 caption_ctx;
};

struct Rs3dTexRec {
    s32 flags;
    u8 pad0[0x16 - 4];
    u16 comp_size;
    u8 pad1[0x22 - 0x18];
    u16 entry_idx;
};

struct Rs3dTexmatResHeader {
    s32 flags;
    u8 pad4[4];
    u16 w;
    u16 h;
    u8 padC[4];
    u8 data;
};

struct Rs3dTexRes {
  u32 flags;
  u32 pad4;
  u16 w;
  u16 h;
  u8 c;
  u8 d;
  u8 e;
  u8 f;
  u8 data[1];
};


struct Rs3dTex {
    u32 pixels;
    u8 pad4[0x24];
    s16 width;
    s16 height;
    u8 pad2C[4];
    u32 flags_u32;
};


struct Rs3dTileArg {
  u32 pad0;
  u16 flags_u16;
  u8 cell_key;
  u8 vert_idx;
};

struct Rs3dTileCtx {
    s32 mask[1];
    u16 slot_groups[0x20];
    u8 slot_keys[0x20];
    u8 next[0x20];
    u8 heads[0x20];
    u8 padA4[0x460];
    s8 refs[0x20];
    u32 group_offsets;
    u32 meta_base;
    u32 rom_handle;
    u8 slots[0x20][0x80];
    u32 ring;
};

struct Rs3dShadowCastTriEntry {
    u16 v0;
    u16 v1;
    u16 n;
    u16 pad;
};

struct Rs3dTileReleaseEntry {
    u32 pad0;
    u32 chained_idx;
    u8 pad1[0x44 - 8];
};

struct Rs3dTileMeta {
    u32 offset;
    u16 words;
    u16 pad6;
};

struct TintRgbS8 {
  s8 a;
  s8 b;
  s8 c;
};

struct Rs3dTintCtx {
    u32 sub;
    f32 x;
    f32 y;
    f32 z;
};

struct Rs3dTintSub {
    u32 next;
    u8 pad4[0x30];
    f32 x;
    f32 y;
    f32 z;
    u8 pad40[0x4C];
    u8 r;
    u8 g;
    u8 b;
};


struct Rs3dTrailAnimObj {
  f32 length;
  f32 trail_flt;
  f32 end_width;
  u32 pos_b;
  u32 sub18_ptr;
  u8 flicker_enable;
  u8 pad15[3];
  Rs3dTrailAllocSub alloc_sub;
};

struct Rs3dTriIdx {
    u16 idx[3];
};


struct Rs3dOrbitEmitVecPad {
  union 
  {
    F5Vec3f f;
    u32 w[3];
  } v;
  u8 padC[0x34];
};

struct Rs3dClimbMarkerVecPad {
    f32 x;
    f32 y;
    f32 z;
    f32 padC[13];
};

struct Rs3dVert {
    s16 x;
    s16 pad2;
    s16 z;
    s16 pad6;
};


struct Rs3dVisBuf {
  u8 bits[0x240];
  u8 out[0x120];
  u16 zero_dcache_u16;
  u16 sec_vis_stamps[0x900];
  u16 cur_sec_word;
};

struct Rs3dWalkCtx {
    u8 pad0[0x38];
    u16 flags_u16;
};

struct Rs3dDescendantWalkObj {
    u8 pad0[0x18];
    u32 arr[4];
};

struct WorldVertBufOpaque {
 int dummy; 
};

struct Rs3dWorldCtx {
  u8 pad00[0x74];
  u32 camOut;
  u8 pad78[0x34];
  u32 dbgBuf;
  u8 padB0[0x10];
  u32 extraObjs;
};


struct Rs3dWorldParamsCtx {
    u32 hdr;
    u32 verts;
    u32 normals;
    u32 surfaces;
    u32 world_buf0_ptr;
    u32 portals;
};

struct Rs3dWorldParamsHdr {
#ifdef PC_PORT
    /* Big-endian N64 aliases surface_count at the low halfword (+0xA) of the u32 at +0x8;
     * little-endian x86-64 stores the low halfword at +0x8 after 32-bit swap. */
    u8 pad_0[0x8];
    u16 surface_count;
    u16 surface_count_hi;
#else
    u8 pad_0[0xA];
    u16 surface_count;
#endif
    u8 pad_1[0x4];
    u16 wrld_count_10;
    u16 wrld_count_12;
    u16 sector_count;
    u8 pad_2[0x2];
    u16 model_count;
    u16 wrld_count_1a;
    u16 head_attach_count;
    u16 thing_count;
    u16 wrld_count_20;
    u16 wrld_count_22;
    u16 thing_scan_start;
    u8 pad_3[0x2];
    u16 ai_class_count;
    u16 wrld_count_2a;
    u16 sound_class_count;
    u16 wrld_count_2e;
    u8 pad_4[0x4];
    u16 sprite_count;
    u8 pad_5[0x2];
    u16 wrld_count_38;
};

struct MainWorldCtxBlock {
    union {
        u32 p;
        u16 h[2];
    } world_buf0_ptr;
    union {
        u32 p;
        u16 h[2];
    } world_buf1_ptr;
    union {
        u32 p;
        u16 h[2];
    } world_buf2_ptr;
    union {
        u32 p;
        u16 h[2];
    } world_buf3_ptr;
    s32 ktrk_table;
    s32 things;
    s32 cog_nodes;
    s32 cog_offsets;
    u8 pad_20[0x20];
    u16 record_count;
    u16 cell_count;
    u16 wrld_count_a;
    u16 wrld_count_b;
    u16 mesh_idx_count;
    u16 wrld_count_c;
    u16 thing_count;
    u16 wrld_count_d;
    u16 wrld_count_e;
    u16 thing_scan_start;
    u16 wrld_count_h;
    u16 cog_count;
    u16 aiclass_count;
    u16 wrld_count_f;
    u16 head_attach_count;
    u16 sndclass_count;
    u16 wrld_count_g;
    u16 sprite_count;
    u8 pad_64[0x8];
    s32 paged_cache;
    s32 kmap_table;
    s32 entry_record_ctx;
    s32 atlas_ctx;
    s32 audio_ctx;
    s32 lighting_pool;
    s32 sized_ctx;
    s32 sndc_table;
    s32 inv_menu_ctx;
    s32 snde_table;
    s32 tile_ctx;
    s32 mesh_ctx;
    s32 swap_entry_table;
    s32 template_master;
    s32 hud_ctx;
    s32 cog_remap;
    s32 screen_tint_state;
    s32 alloc_and_zero_thing_slot_table_block_40c_sw;
    s32 color_ramp;
    s32 gate_table;
    s32 vthg_table;
    s32 level_shadow_ctx;
    s32 scene_record_pool;
    s32 sticky_lock_ctx;
    s32 weapon_muzzle_disc;
    s32 particle_pool;
    s32 pickup_desc;
    s32 table16_recs;
    s32 alloc_world_dc_block124_when_mode_is_15_swor;
    s32 particle_lut;
    s32 stream_track_table;
};


struct Rs3dAnimTaskWorldCtx {
    u8 pad0[0x1B94];
    u32 mesg;
    u8 pad1B98[0x14C];
    u32 bits1CE4[2];
    u32 bits1CEC[2];
    f32 anim_time[64];
    f32 anim_speed[64];
    s8 cur_frame[64];
    F5Ptr32 anim_tasks[64]; /* HANDLE of Rs3dTexAtlasAnimNode* */
};

struct Rs3dTileWindowWorldCtx {
    u8 pad0[0xF41];
    u8 bytes_total_u8;
};

struct Rs3dWorldGlowTable {
 s16 count;
 u8 pad2[2];
 WorldGlowEntry entries[1];
};


struct Rs3dHudSlotBarWorld {
    u8 pad0[0x35C];
    u32 msg_slots;
    u8 pad360[0x3C];
    f32 hud_flash_timer;
    s32 hud_flash_state;
    u8 pad3A4[0x144];
    Rs3dHudSlotBar bar_slots[16];
    u8 pad768[0xA0];
    s8 cur_row;
    u8 pad809[0x13];
    f32 row_scroll_off[4];
    f32 health_scale;
    u8 pad830[0x14];
    s8 mode_idx;
};

struct Rs3dActorGateWorld {
    u8 pad0[0x1A0];
    s32 id_s32;
    u8 pad1A4[0x1C0];
    s32 pickup_inst;
};

struct Rs3dHudMsgWorld {
  f32 alpha_scale;
};


struct WorldMeshFlagTbl {
    u8 pad0[0x18];
    s16 flags[0x1A0];
    s32 vals[1];
};

struct Rs3dWpBoundsS16 {
  s16 min_x;
  s16 min_y;
  s16 min_z;
  s16 max_x;
  s16 max_y;
  s16 max_z;
};


struct Rs3dWpMaskClearCtx {
 u8 pad0[0x1274];
 u32 mask_words[16];
 u8 pad1[0x12BA - 0x1274 - 64];
 u16 count;
};


struct Rs3dParticleSysWpEntry {
    s32 flags_word;
    s32 color_dims_word;
    u16 tex_idx;
    u16 extra_word;
};

struct Rs3dMeshPolyWpEntry {
    u8 pad0[8];
    u16 poly_cnt_word;
    u16 reserved;
};


struct Rs3dWpStream {
    u8 done[0x120];
    u8 mask0[0x120];
    u8 mask1[0x120];
    u8 pad360[2];
    u16 stamps[0x900];
    u16 cur_stamp;
    u8 pad1564[4];
    u32 sync_q;
    u32 mesg_q;
};


struct Rs3dAnimWeightPad {
  f32 v[4];
  u8 pad10[0x30];
};


/* wave19_w3: zero-size array views (SithThingOrient trick, offset-proven vs deleted dup bodies):
 * AtlasBitsView.bits at AtlasCtx+0x1CEC == dup Rs3dLoArg0_8c78.f1CEC (anim_frame_pump TOK trigger);
 * Entry228View.items at WorldGlowCtx+0x228 == dup Rs3dLoArg0_EntryLightBlendUpdate.f228 (entry_light TOK trigger). */
struct Rs3dAtlasBitsView {
    u8 pre_bits_pad[0x1CEC];
    u32 bits[0];
};

struct Rs3dWorldGlowItemsView {
    u8 pre_items_pad[0x228];
    LightBlendItem items[0];
};

/* Procedural dynamic world glow light behaviors (particle_world.c) */
typedef enum WorldGlowEmitType {
    WORLD_GLOW_FLICKER_PULSE   = 1,
    WORLD_GLOW_DYNAMIC_FLICKER = 2,
    WORLD_GLOW_ORBIT_FLASH     = 3,
    WORLD_GLOW_TORCH_FLICKER   = 4,
    WORLD_GLOW_EMBER_PULSE     = 5,
    WORLD_GLOW_BLUE_PULSE      = 6
} WorldGlowEmitType;

/* Actor/object ground shadow geometry modes (thing_shadow.c) */
typedef enum ThingShadowMode {
    THING_SHADOW_BLOB         = 1,
    THING_SHADOW_JOINT_SINGLE = 2,
    THING_SHADOW_JOINT_DUAL   = 3
} ThingShadowMode;

/* In-game developer debug menu page IDs (keyed_entry.c) */
typedef enum DebugMenuPage {
    DEBUG_MENU_PAGE_MAIN           = 0,
    DEBUG_MENU_PAGE_RESOLUTION     = 1,
    DEBUG_MENU_PAGE_CHAPTERS       = 2,
    DEBUG_MENU_PAGE_CHAPTER1_LEVELS = 3,
    DEBUG_MENU_PAGE_CHAPTER2_LEVELS = 4,
    DEBUG_MENU_PAGE_CHAPTER3_LEVELS = 5,
    DEBUG_MENU_PAGE_TREASURE_WARP1 = 6,
    DEBUG_MENU_PAGE_TREASURE_WARP2 = 7
} DebugMenuPage;

/* Passcode CRC32 ring cheat slots (sel_jt8.c) */
typedef enum CheatCodeSlot {
    CHEAT_SLOT_ALL_LEVELS  = 0,
    CHEAT_SLOT_BONUS_PERU  = 1,
    CHEAT_SLOT_ALT_SKY     = 2,
    CHEAT_SLOT_EXTRA_HINTS = 3,
    CHEAT_SLOT_JUKEBOX     = 4,
    CHEAT_SLOT_CONCEPT_ART = 5,
    CHEAT_SLOT_TEAM_PHOTO  = 6,
    CHEAT_SLOT_CREDITS     = 7
} CheatCodeSlot;

#endif /* IJIM_F5_OVL_RS3D_TYPES_H */
