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
#include "sith_ai_types.h" /* wave17_w2: SithLoActorCountdownSub parent field (Rs3dLoScreenTintFlashObj.entries) */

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
typedef struct Rs3dLoCamPressStateSlot Rs3dLoCamPressStateSlot;
typedef struct Part Part;

typedef struct Rs3dLoHudHealthUpdateSub Rs3dLoHudHealthUpdateSub;
typedef struct Rs3dLoMenuSlotFlags Rs3dLoMenuSlotFlags;
typedef struct Rs3dLoAnimClip Rs3dLoAnimClip;
typedef struct Rs3dLoBoneNode Rs3dLoBoneNode;
typedef struct Rs3dLoAnimHdr Rs3dLoAnimHdr;
typedef struct Rs3dLoChanState Rs3dLoChanState;
typedef struct Rs3dLoAnimState Rs3dLoAnimState;
typedef struct Rs3dLoDlInstAllocCtx Rs3dLoDlInstAllocCtx;
typedef struct Rs3dLoAtlasTexConsumerArg Rs3dLoAtlasTexConsumerArg;
typedef struct Rs3dLoAuxLinkInitArg Rs3dLoAuxLinkInitArg;
typedef struct Rs3dLoSceneBuildArg Rs3dLoSceneBuildArg;
typedef struct Rs3dLoDlFaceEmitCtx Rs3dLoDlFaceEmitCtx;
typedef struct Rs3dLoParticleSlotClaimArg Rs3dLoParticleSlotClaimArg;
typedef struct Rs3dLoHudEnduranceNode Rs3dLoHudEnduranceNode;
typedef struct Rs3dLoHudHealthNode Rs3dLoHudHealthNode;
typedef struct Rs3dLoArgItem Rs3dLoArgItem;
typedef struct Rs3dLoInstTimedBitsArg Rs3dLoInstTimedBitsArg;
typedef struct Rs3dLoMeshCmdSortArg Rs3dLoMeshCmdSortArg;
typedef struct Rs3dLoGlowArcSegNode Rs3dLoGlowArcSegNode;
typedef struct Rs3dLoGlowArcEmitArg Rs3dLoGlowArcEmitArg;
typedef struct Rs3dLoAnimPauseTaskArg Rs3dLoAnimPauseTaskArg;
typedef struct Rs3dLoThingShadowElem Rs3dLoThingShadowElem;
typedef struct Rs3dLoThingShadowUpdateArg Rs3dLoThingShadowUpdateArg;
typedef struct Rs3dLoMeshPolyEmitArg Rs3dLoMeshPolyEmitArg;
typedef struct Rs3dLoMuzzleDiscBuildArg Rs3dLoMuzzleDiscBuildArg;
typedef struct Rs3dLoNodeMatrixTintArg Rs3dLoNodeMatrixTintArg;
typedef struct Rs3dLoShadowStreamArg Rs3dLoShadowStreamArg;
typedef struct Rs3dLoTexmatGlyphArg Rs3dLoTexmatGlyphArg;
typedef struct Rs3dLoTexmatBlockArg Rs3dLoTexmatBlockArg;
typedef struct Rs3dLoTargetQuadModeSub Rs3dLoTargetQuadModeSub;
typedef struct Rs3dLoTrailTargetQuadArg Rs3dLoTrailTargetQuadArg;
typedef struct Rs3dLoAtlasTimerSlot Rs3dLoAtlasTimerSlot;
typedef struct Rs3dLoAtlasCtx Rs3dLoAtlasCtx;
typedef struct Rs3dLoAttractCtx Rs3dLoAttractCtx;
typedef struct Rs3dLoBlkArg Rs3dLoBlkArg;
typedef struct Rs3dLoBlkEntry Rs3dLoBlkEntry;
typedef struct Rs3dLoBlkSub Rs3dLoBlkSub;
typedef struct Rs3dLoShadowMatrixBuf Rs3dLoShadowMatrixBuf;
typedef struct Rs3dLoCamDissolveCtx Rs3dLoCamDissolveCtx;
typedef struct Rs3dLoCamArgs Rs3dLoCamArgs;
typedef struct Rs3dLoHudItem Rs3dLoHudItem;
typedef struct Rs3dLoCamLanePtrs Rs3dLoCamLanePtrs;
typedef struct Rs3dLoCamSceneSub Rs3dLoCamSceneSub;
typedef struct Rs3dLoCamSceneStepCtx Rs3dLoCamSceneStepCtx;
typedef struct Rs3dLoCamScaledLinkCtx Rs3dLoCamScaledLinkCtx;
typedef struct Rs3dLoCamElem Rs3dLoCamElem;
typedef struct Rs3dLoCamHud Rs3dLoCamHud;
typedef struct Rs3dLoRect4 Rs3dLoRect4;
typedef struct Rs3dLoCamOut Rs3dLoCamOut;
typedef struct Rs3dLoPalItem Rs3dLoPalItem;
typedef struct Rs3dLoCap1Ctx Rs3dLoCap1Ctx;
typedef struct Rs3dLoCapEntry Rs3dLoCapEntry;
typedef struct Rs3dLoCaptionCtx Rs3dLoCaptionCtx;
typedef struct Rs3dLoCgsoAssetCtx Rs3dLoCgsoAssetCtx;
typedef struct Rs3dLoChanCtx Rs3dLoChanCtx;
typedef struct Rs3dLoMtx3x4 Rs3dLoMtx3x4;
typedef struct Rs3dLoCloneDst Rs3dLoCloneDst;
typedef struct Rs3dLoCloneObj Rs3dLoCloneObj;
typedef struct Rs3dLoCloneSrc Rs3dLoCloneSrc;
typedef struct Rs3dLoCol4 Rs3dLoCol4;
typedef struct Rs3dLoCol6 Rs3dLoCol6;
typedef struct Rs3dLoColorScale Rs3dLoColorScale;
typedef struct Rs3dLoColor Rs3dLoColor;
typedef struct Rs3dLoPagedResConsumerArg Rs3dLoPagedResConsumerArg;
typedef struct Rs3dLoAnimChannelBlockEntry Rs3dLoAnimChannelBlockEntry;
typedef struct Rs3dLoAnimChannelCtx Rs3dLoAnimChannelCtx;
typedef struct Rs3dLoMuzzleDiscCtx Rs3dLoMuzzleDiscCtx;
typedef struct Rs3dLoRectTintEntry Rs3dLoRectTintEntry;
typedef struct Rs3dLoRectTintSlotTable Rs3dLoRectTintSlotTable;
typedef struct Rs3dLoCtxKeySlotTable Rs3dLoCtxKeySlotTable;
typedef struct Rs3dLoLinkChainFlagsSub Rs3dLoLinkChainFlagsSub;
typedef struct Rs3dLoLinkChainMatrixCtx Rs3dLoLinkChainMatrixCtx;
typedef struct Rs3dLoOptionsGe2SelectCtx Rs3dLoOptionsGe2SelectCtx;
typedef struct Rs3dLoFrontendModeInitCtx Rs3dLoFrontendModeInitCtx;
typedef struct Rs3dLoCursorCtrl Rs3dLoCursorCtrl;
typedef struct Rs3dLoRigSpawnVec3i Rs3dLoRigSpawnVec3i;
typedef struct Rs3dLoCursorRec Rs3dLoCursorRec;
typedef struct Rs3dLoHobSubEntryDesc Rs3dLoHobSubEntryDesc;
typedef struct Rs3dLoDescItem Rs3dLoDescItem;
typedef struct Rs3dLoDesc Rs3dLoDesc;
typedef struct Rs3dLoDimPair Rs3dLoDimPair;
typedef struct Rs3dLoDisplayCfg Rs3dLoDisplayCfg;
typedef struct Rs3dLoDlCtx Rs3dLoDlCtx;
typedef struct Rs3dLoDlInst Rs3dLoDlInst;
typedef struct Rs3dLoDlList Rs3dLoDlList;
typedef struct Rs3dLoDlHandoffRec Rs3dLoDlHandoffRec;
typedef struct Rs3dLoCamSceneDrawNode Rs3dLoCamSceneDrawNode;
typedef struct Rs3dLoHudMsgDrawNode Rs3dLoHudMsgDrawNode;
typedef struct Rs3dLoLightPoolDstNode Rs3dLoLightPoolDstNode;
typedef struct Rs3dLoDstPair Rs3dLoDstPair;
typedef struct Rs3dLoDynTask Rs3dLoDynTask;
typedef struct Rs3dLoStickyLockElem Rs3dLoStickyLockElem;
typedef struct Rs3dLoAnimSlotKeyElem Rs3dLoAnimSlotKeyElem;
typedef struct Rs3dLoEmitterRgbU8 Rs3dLoEmitterRgbU8;
typedef struct Rs3dLoEmitCfg Rs3dLoEmitCfg;
typedef struct Rs3dLoAuxBitSlot Rs3dLoAuxBitSlot;
typedef struct Rs3dLoEnt Rs3dLoEnt;
typedef struct Rs3dLoColoredRectEntry Rs3dLoColoredRectEntry;
typedef struct Rs3dLoPulsedGlowRgbS8 Rs3dLoPulsedGlowRgbS8;
typedef struct Rs3dLoPuppetAdvanceEntry Rs3dLoPuppetAdvanceEntry;
typedef struct Rs3dLoTintBlendInstEntry Rs3dLoTintBlendInstEntry;
typedef struct Rs3dLoParticlePoolTickEntry Rs3dLoParticlePoolTickEntry;
typedef struct Rs3dLoSplitscreenCellId Rs3dLoSplitscreenCellId;
typedef struct Rs3dLoNodeFlagsEntry Rs3dLoNodeFlagsEntry;
typedef struct Rs3dLoGroupAllocSub Rs3dLoGroupAllocSub;
typedef struct Rs3dLoGroupRebindSub Rs3dLoGroupRebindSub;
typedef struct Rs3dLoProxyAuthorSub Rs3dLoProxyAuthorSub;
typedef struct Rs3dLoEntryRecOut Rs3dLoEntryRecOut;
typedef struct Rs3dLoEntryTbl Rs3dLoEntryTbl;
typedef struct Rs3dLoEntry Rs3dLoEntry;
typedef struct Rs3dLoFxCtx Rs3dLoFxCtx;
typedef struct Rs3dLoGateEntry Rs3dLoGateEntry;
typedef struct Rs3dLoGateHdr Rs3dLoGateHdr;
typedef struct Rs3dLoTileCellAllocCtx Rs3dLoTileCellAllocCtx;
typedef struct Rs3dLoGlyph Rs3dLoGlyph;
typedef struct Rs3dLoGroupRec Rs3dLoGroupRec;
typedef struct Rs3dLoPadStatePollBytes Rs3dLoPadStatePollBytes;
typedef struct Rs3dLoGuest6Ctx Rs3dLoGuest6Ctx;
typedef struct Rs3dLoHitRec Rs3dLoHitRec;
typedef struct Rs3dLoHobNode Rs3dLoHobNode;
typedef struct Rs3dLoHudTexScaleSlot Rs3dLoHudTexScaleSlot;
typedef struct Rs3dLoSpriteTexBuildSlot Rs3dLoSpriteTexBuildSlot;
typedef struct Rs3dLoHudObj Rs3dLoHudObj;
typedef struct Rs3dLoJointIdxPad Rs3dLoJointIdxPad;
typedef struct Rs3dLoInstHdr Rs3dLoInstHdr;
typedef struct Rs3dLoInstLinkNode Rs3dLoInstLinkNode;
typedef struct Rs3dLoDlInstNode Rs3dLoDlInstNode;
typedef struct Rs3dLoInstOwner Rs3dLoInstOwner;
typedef struct Rs3dLoAgeSweepInst Rs3dLoAgeSweepInst;
typedef struct Rs3dLoCullRangeInst Rs3dLoCullRangeInst;
typedef struct Rs3dLoPickupCountInst Rs3dLoPickupCountInst;
typedef struct Rs3dLoPagedAnimItem Rs3dLoPagedAnimItem;
typedef struct Rs3dLoItemObj Rs3dLoItemObj;
typedef struct Rs3dLoKeyEntry Rs3dLoKeyEntry;
typedef struct Rs3dLoKeyPair Rs3dLoKeyPair;
typedef struct Rs3dLoKmCtx Rs3dLoKmCtx;
typedef struct Rs3dLoLayerRec Rs3dLoLayerRec;
typedef struct Rs3dLoLayerTableHdr Rs3dLoLayerTableHdr;
typedef struct Rs3dLoLightRec Rs3dLoLightRec;
typedef struct Rs3dLoWorldLinkIdxPair Rs3dLoWorldLinkIdxPair;
typedef struct Rs3dLoGroupFlagsLinkNode Rs3dLoGroupFlagsLinkNode;
typedef struct Rs3dLoGroupValLinkNode Rs3dLoGroupValLinkNode;
typedef struct Rs3dLoDlTintLinkNode Rs3dLoDlTintLinkNode;
typedef struct Rs3dLoDlAlphaLinkNode Rs3dLoDlAlphaLinkNode;
typedef struct Rs3dLoLightPoolSrcElem Rs3dLoLightPoolSrcElem;
typedef struct Rs3dLoListObj Rs3dLoListObj;
typedef struct Rs3dLoLocalCtx Rs3dLoLocalCtx;
typedef struct Rs3dLoPadAnalogXSlot Rs3dLoPadAnalogXSlot;
typedef struct Rs3dLoPadAnalogYSlot Rs3dLoPadAnalogYSlot;
typedef struct Rs3dLoStageCaptionOverlayArg Rs3dLoStageCaptionOverlayArg;
typedef struct Rs3dLoParticleSweepMask Rs3dLoParticleSweepMask;
typedef struct Rs3dLoMaskArg Rs3dLoMaskArg;
typedef struct Rs3dLoMat4 Rs3dLoMat4;
typedef struct Rs3dLoMenuItem Rs3dLoMenuItem;
typedef struct Rs3dLoMeshCache Rs3dLoMeshCache;
typedef struct Rs3dLoMeshHdr Rs3dLoMeshHdr;
typedef struct Rs3dLoMeshMgr Rs3dLoMeshMgr;
typedef struct Rs3dLoMeshRec Rs3dLoMeshRec;
typedef struct Rs3dLoMesh Rs3dLoMesh;
typedef struct Rs3dLoPagedAnimCacheMgr Rs3dLoPagedAnimCacheMgr;
typedef struct Rs3dLoCamSceneMgrInst Rs3dLoCamSceneMgrInst;
typedef struct Rs3dLoCamDissolveMgrInst Rs3dLoCamDissolveMgrInst;
typedef struct Rs3dLoModeDesc Rs3dLoModeDesc;
typedef struct Rs3dLoSectorResModeEntry Rs3dLoSectorResModeEntry;
typedef struct Rs3dLoHashLookupModelHdr Rs3dLoHashLookupModelHdr;
typedef struct Rs3dLoPartRec Rs3dLoPartRec;
typedef struct Rs3dLoDlInstModelHdr Rs3dLoDlInstModelHdr;
typedef struct Rs3dLoMotionCtx Rs3dLoMotionCtx;
typedef struct Rs3dLoMsgPairSub Rs3dLoMsgPairSub;
typedef struct Rs3dLoMtx4x3 Rs3dLoMtx4x3;
typedef struct Rs3dLoMtxF Rs3dLoMtxF;
typedef struct Rs3dLoTexAtlasAnimNode Rs3dLoTexAtlasAnimNode;
typedef struct Rs3dLoTransformTreeNode Rs3dLoTransformTreeNode;
typedef struct Rs3dLoBoneTransformNode Rs3dLoBoneTransformNode;
typedef struct Rs3dLoBillboardTailSub Rs3dLoBillboardTailSub;
typedef struct Rs3dLoBillboardSceneNode Rs3dLoBillboardSceneNode;
typedef struct Rs3dLoNodeObj Rs3dLoNodeObj;
typedef struct Rs3dLoNode Rs3dLoNode;
typedef struct Rs3dLoPickupCountNode Rs3dLoPickupCountNode;
typedef struct Rs3dLoShadowThingObj Rs3dLoShadowThingObj;
typedef struct Rs3dLoLightingPoolObj Rs3dLoLightingPoolObj;
typedef struct Rs3dLoParticleEmitBoundsObj Rs3dLoParticleEmitBoundsObj;
typedef struct Rs3dLoStickyLockCtxObj Rs3dLoStickyLockCtxObj;
typedef struct Rs3dLoMuzzleLifetimeSlot Rs3dLoMuzzleLifetimeSlot;
typedef struct Rs3dLoMuzzleQuadHolder Rs3dLoMuzzleQuadHolder;
typedef struct Rs3dLoMuzzleDiscTail Rs3dLoMuzzleDiscTail;
typedef struct Rs3dLoMuzzleDiscHolder Rs3dLoMuzzleDiscHolder;
typedef struct Rs3dLoPagedCacheObj Rs3dLoPagedCacheObj;
typedef struct Rs3dLoParticlePageTableObj Rs3dLoParticlePageTableObj;
typedef struct Rs3dLoDriveRingStrObj Rs3dLoDriveRingStrObj;
typedef struct Rs3dLoAnimChannelDoneObj Rs3dLoAnimChannelDoneObj;
typedef struct Rs3dLoAuxZeroInitObj Rs3dLoAuxZeroInitObj;
typedef struct Rs3dLoFrustumVisTestObj Rs3dLoFrustumVisTestObj;
typedef struct Rs3dLoDriveRingVec3Triad Rs3dLoDriveRingVec3Triad;
typedef struct Rs3dLoScreenTintFlashObj Rs3dLoScreenTintFlashObj;
typedef struct Rs3dLoTexQuadInstObj Rs3dLoTexQuadInstObj;
typedef struct Rs3dLoObjCtx Rs3dLoObjCtx;
typedef struct Rs3dLoObjMaskCtx Rs3dLoObjMaskCtx;
typedef struct Rs3dLoObjRoot Rs3dLoObjRoot;
typedef struct Rs3dLoObjWrap Rs3dLoObjWrap;
typedef struct Rs3dLoObj Rs3dLoObj;
typedef struct Rs3dLoOmodCtx Rs3dLoOmodCtx;
typedef struct Rs3dLoOmodHdr Rs3dLoOmodHdr;
typedef struct Rs3dLoOptEntry Rs3dLoOptEntry;
typedef struct Rs3dLoOptionsToggleEntry Rs3dLoOptionsToggleEntry;
typedef struct Rs3dLoOscCtx Rs3dLoOscCtx;
typedef struct Rs3dLoTrailQuadOutNode Rs3dLoTrailQuadOutNode;
typedef struct Rs3dLoParticleExpirePos Rs3dLoParticleExpirePos;
typedef struct Rs3dLoOutRec Rs3dLoOutRec;
typedef struct Rs3dLoOvlCtx Rs3dLoOvlCtx;
typedef struct Rs3dLoOwnerSub Rs3dLoOwnerSub;
typedef struct Rs3dLoPadBtnSlot Rs3dLoPadBtnSlot;
typedef struct Rs3dLoPadCtl Rs3dLoPadCtl;
typedef struct Rs3dLoPadEnt Rs3dLoPadEnt;
typedef struct Rs3dLoPadSlot Rs3dLoPadSlot;
typedef struct Rs3dLoPadProbeStatusRec Rs3dLoPadProbeStatusRec;
typedef struct Rs3dLoReadBuf Rs3dLoReadBuf;
typedef struct Rs3dLoPagedCtx Rs3dLoPagedCtx;
typedef struct Rs3dLoPakPkt Rs3dLoPakPkt;
typedef struct Rs3dLoAnimProgressSlot Rs3dLoAnimProgressSlot;
typedef struct Rs3dLoParticleVel Rs3dLoParticleVel;
typedef struct Rs3dLoParticleChunk Rs3dLoParticleChunk;
typedef struct Rs3dLoUvPair Rs3dLoUvPair;
typedef struct Rs3dLoParticleLutVec3s Rs3dLoParticleLutVec3s;
typedef struct Rs3dLoParticleLut Rs3dLoParticleLut;
typedef struct Rs3dLoParticleSub Rs3dLoParticleSub;
typedef struct Rs3dLoParticleSlot Rs3dLoParticleSlot;
typedef struct Rs3dLoParticleMgr Rs3dLoParticleMgr;
typedef struct Rs3dLoParticleState Rs3dLoParticleState;
typedef struct Rs3dLoParticleSys Rs3dLoParticleSys;
typedef struct Rs3dLoParticlePoolSlotView Rs3dLoParticlePoolSlotView;
typedef struct Rs3dLoPoolHdr Rs3dLoPoolHdr;
typedef struct Rs3dLoPoolObj Rs3dLoPoolObj;
typedef struct Rs3dLoPos2s Rs3dLoPos2s;
typedef struct Rs3dLoMuzzleDiscPrim Rs3dLoMuzzleDiscPrim;
typedef struct Rs3dLoTexLayerQuadRec Rs3dLoTexLayerQuadRec;
typedef struct Rs3dLoQuat Rs3dLoQuat;
typedef struct Rs3dLoQueueCtx Rs3dLoQueueCtx;
typedef struct Rs3dLoQueueMsg Rs3dLoQueueMsg;
typedef struct Rs3dLoRamp Rs3dLoRamp;
typedef struct Rs3dLoLightBlendRec Rs3dLoLightBlendRec;
typedef struct Rs3dLoRecBits Rs3dLoRecBits;
typedef struct Rs3dLoRecEntry Rs3dLoRecEntry;
typedef struct Rs3dLoGlowArcEmitRec Rs3dLoGlowArcEmitRec;
typedef struct Rs3dLoRenderObj Rs3dLoRenderObj;
typedef struct Rs3dLoParticleWorldCtx Rs3dLoParticleWorldCtx;
typedef struct Rs3dLoSceneFadeState Rs3dLoSceneFadeState;
typedef struct Rs3dLoShort4 Rs3dLoShort4;
typedef struct Rs3dLoScenePool Rs3dLoScenePool;
typedef struct Rs3dLoSceneStepCtx Rs3dLoSceneStepCtx;
typedef struct Rs3dLoScratch Rs3dLoScratch;
typedef struct Rs3dLoSectorCtx Rs3dLoSectorCtx;
typedef struct Rs3dLoSector Rs3dLoSector;
typedef struct Rs3dLoShadowOutMat34 Rs3dLoShadowOutMat34;
typedef struct Rs3dLoShadowSrcPosVec2 Rs3dLoShadowSrcPosVec2;
typedef struct Rs3dLoMuzzleQuadSlot Rs3dLoMuzzleQuadSlot;
typedef struct Rs3dLoLightingPoolSlot Rs3dLoLightingPoolSlot;
typedef struct Rs3dLoEventLayerTileSlot Rs3dLoEventLayerTileSlot;
typedef struct Rs3dLoSlotHandle Rs3dLoSlotHandle;
typedef struct Rs3dLoSlotPair Rs3dLoSlotPair;
typedef struct Rs3dLoAtlasPendingMaskSlot Rs3dLoAtlasPendingMaskSlot;
typedef struct Rs3dLoSpriteRec Rs3dLoSpriteRec;
typedef struct Rs3dLoSrcTri Rs3dLoSrcTri;
typedef struct Rs3dLoInstRadiusView Rs3dLoInstRadiusView;
typedef struct Rs3dLoInstScaleView Rs3dLoInstScaleView;
typedef struct Rs3dLoInstDepthView Rs3dLoInstDepthView;
typedef struct Rs3dLoRectS16X0View Rs3dLoRectS16X0View;
typedef struct Rs3dLoRectS16Y0View Rs3dLoRectS16Y0View;
typedef struct Rs3dLoRectS16X1View Rs3dLoRectS16X1View;
typedef struct Rs3dLoRectS16Y1View Rs3dLoRectS16Y1View;
typedef struct Rs3dLoTaskFlagS16View Rs3dLoTaskFlagS16View;
typedef struct Rs3dLoCtxDriveSlotView Rs3dLoCtxDriveSlotView;
typedef struct Rs3dLoDriveTaskView Rs3dLoDriveTaskView;
typedef struct Rs3dLoDriveSyncView Rs3dLoDriveSyncView;
typedef struct Rs3dLoDriveCloseAView Rs3dLoDriveCloseAView;
typedef struct Rs3dLoDriveCloseBView Rs3dLoDriveCloseBView;
typedef struct Rs3dLoCtxMutexView Rs3dLoCtxMutexView;
typedef struct Rs3dLoEmitRecordWordView Rs3dLoEmitRecordWordView;
typedef struct Rs3dLoCtxResHandleView Rs3dLoCtxResHandleView;
typedef struct Rs3dLoHolderMeshCountView Rs3dLoHolderMeshCountView;
typedef struct Rs3dLoQuadValU16View Rs3dLoQuadValU16View;
typedef struct Rs3dLoQuadFlagsU16View Rs3dLoQuadFlagsU16View;
typedef struct Rs3dLoQuadFlagsU32View Rs3dLoQuadFlagsU32View;
typedef struct Rs3dLoQuadDescFlagsView Rs3dLoQuadDescFlagsView;
typedef struct Rs3dLoQuadAlphaByteView Rs3dLoQuadAlphaByteView;
typedef struct Rs3dLoCtxHolderPtrView Rs3dLoCtxHolderPtrView;
typedef struct Rs3dLoWpDriveStateView Rs3dLoWpDriveStateView;
typedef struct Rs3dLoStaticRec Rs3dLoStaticRec;
typedef struct Rs3dLoStickRet Rs3dLoStickRet;
typedef struct Rs3dLoStk Rs3dLoStk;
typedef struct Rs3dLoStrNode Rs3dLoStrNode;
typedef struct Rs3dLoStreamSec Rs3dLoStreamSec;
typedef struct Rs3dLoShadowLinkSub Rs3dLoShadowLinkSub;
typedef struct Rs3dLoSectorTileWindowSub Rs3dLoSectorTileWindowSub;
typedef struct Rs3dLoHobEntryTableSub Rs3dLoHobEntryTableSub;
typedef struct Rs3dLoInstTintSub Rs3dLoInstTintSub;
typedef struct Rs3dLoTrailAllocSub Rs3dLoTrailAllocSub;
typedef struct Rs3dLoTargetQuadBuildSub Rs3dLoTargetQuadBuildSub;
typedef struct Rs3dLoHashLookupSub Rs3dLoHashLookupSub;
typedef struct Rs3dLoLightPoolInitNode Rs3dLoLightPoolInitNode;
typedef struct Rs3dLoTrailHandleSub Rs3dLoTrailHandleSub;
typedef struct Rs3dLoAnimMarkerSub Rs3dLoAnimMarkerSub;
typedef struct Rs3dLoHobSpriteStagerSub Rs3dLoHobSpriteStagerSub;
typedef struct Rs3dLoParticleQuadNodeSub Rs3dLoParticleQuadNodeSub;
typedef struct Rs3dLoShadowGroupSub Rs3dLoShadowGroupSub;
typedef struct Rs3dLoMgrReleaseInstSub Rs3dLoMgrReleaseInstSub;
typedef struct Rs3dLoShadowObjAxisSub Rs3dLoShadowObjAxisSub;
typedef struct Rs3dLoPulsedGlowEmitterSub Rs3dLoPulsedGlowEmitterSub;
typedef struct Rs3dLoTrailEmitterSub Rs3dLoTrailEmitterSub;
typedef struct Rs3dLoAiMessageSub Rs3dLoAiMessageSub;
typedef struct Rs3dLoSubCfg Rs3dLoSubCfg;
typedef struct Rs3dLoSubMesh Rs3dLoSubMesh;
typedef struct Rs3dLoSubRec Rs3dLoSubRec;
typedef struct Rs3dLoVec3u Rs3dLoVec3u;
typedef struct Rs3dLoTargetObj Rs3dLoTargetObj;
typedef struct Rs3dLoTargetSub Rs3dLoTargetSub;
typedef struct Rs3dLoTaskObj Rs3dLoTaskObj;
typedef struct Rs3dLoMuzzleQuadPlaceCfg Rs3dLoMuzzleQuadPlaceCfg;
typedef struct Rs3dLoTblRow Rs3dLoTblRow;
typedef struct Rs3dLoHobLookupSlot Rs3dLoHobLookupSlot;
typedef struct Rs3dLoHmtLookupSlot Rs3dLoHmtLookupSlot;
typedef struct Rs3dLoTexEventLayerCtx Rs3dLoTexEventLayerCtx;
typedef struct Rs3dLoTexDescReq Rs3dLoTexDescReq;
typedef struct Rs3dLoTexEntry Rs3dLoTexEntry;
typedef struct Rs3dLoTexHdr Rs3dLoTexHdr;
typedef struct Rs3dLoTexMatEntry Rs3dLoTexMatEntry;
typedef struct Rs3dLoTexMatRow Rs3dLoTexMatRow;
typedef struct Rs3dLoTexRecCtx Rs3dLoTexRecCtx;
typedef struct Rs3dLoTexRec Rs3dLoTexRec;
typedef struct Rs3dLoTexmatResHeader Rs3dLoTexmatResHeader;
typedef struct Rs3dLoTexRes Rs3dLoTexRes;
typedef struct Rs3dLoTex Rs3dLoTex;
typedef struct Rs3dLoTileArg Rs3dLoTileArg;
typedef struct Rs3dLoTileCtx Rs3dLoTileCtx;
typedef struct Rs3dLoShadowCastTriEntry Rs3dLoShadowCastTriEntry;
typedef struct Rs3dLoTileReleaseEntry Rs3dLoTileReleaseEntry;
typedef struct Rs3dLoTileMeta Rs3dLoTileMeta;
typedef struct Rs3dLoTint3 Rs3dLoTint3;
typedef struct Rs3dLoTintCtx Rs3dLoTintCtx;
typedef struct Rs3dLoTintSub Rs3dLoTintSub;
typedef struct Rs3dLoTrailAnimObj Rs3dLoTrailAnimObj;
typedef struct Rs3dLoTri Rs3dLoTri;
typedef struct Rs3dLoOrbitEmitVecPad Rs3dLoOrbitEmitVecPad;
typedef struct Rs3dLoClimbMarkerVecPad Rs3dLoClimbMarkerVecPad;
typedef struct Rs3dLoVert Rs3dLoVert;
typedef struct Rs3dLoVisBuf Rs3dLoVisBuf;
typedef struct Rs3dLoWalkCtx Rs3dLoWalkCtx;
typedef struct Rs3dLoDescendantWalkObj Rs3dLoDescendantWalkObj;
typedef struct Rs3dLoWorldBuf0 Rs3dLoWorldBuf0;
typedef struct Rs3dLoWorldCtx Rs3dLoWorldCtx;
typedef struct Rs3dLoWorldParamsCtx Rs3dLoWorldParamsCtx;
typedef struct Rs3dLoWorldParamsHdr Rs3dLoWorldParamsHdr;
typedef struct Rs3dLoWorldStruct Rs3dLoWorldStruct;
typedef struct Rs3dLoAnimTaskWorldCtx Rs3dLoAnimTaskWorldCtx;
typedef struct Rs3dLoTileWindowWorldCtx Rs3dLoTileWindowWorldCtx;
typedef struct Rs3dLoWorldGlowTable Rs3dLoWorldGlowTable;
typedef struct Rs3dLoHudSlotBarWorld Rs3dLoHudSlotBarWorld;
typedef struct Rs3dLoActorGateWorld Rs3dLoActorGateWorld;
typedef struct Rs3dLoHudMsgWorld Rs3dLoHudMsgWorld;
typedef struct Rs3dLoWorldTbl Rs3dLoWorldTbl;
typedef struct Rs3dLoWpBoundsS16 Rs3dLoWpBoundsS16;
typedef struct Rs3dLoWpMaskClearCtx Rs3dLoWpMaskClearCtx;
typedef struct Rs3dLoParticleSysWpEntry Rs3dLoParticleSysWpEntry;
typedef struct Rs3dLoMeshPolyWpEntry Rs3dLoMeshPolyWpEntry;
typedef struct Rs3dLoWpStream Rs3dLoWpStream;
typedef struct Rs3dLoAnimWeightPad Rs3dLoAnimWeightPad;



struct Rs3dLoHudHealthUpdateSub {
    u32 flags_u32;
    f32 health;
    f32 max_health;
    f32 endurance;
    u8 pad10[0x5D];
    s8 cur_weapon_id;
};



struct Rs3dLoMenuSlotFlags {
    u32 flags;
    f32 health;
    f32 max_health;
};




struct Rs3dLoAnimClip {
  u8 flags;
  u8 track_cnt;
  u8 pad2[4];
  u16 mask;
  u32 bone_bits[2];
  u32 track_offs;
  u8 pad14[0x20];
  u32 kf_base;
};

struct Rs3dLoBoneNode {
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

struct Rs3dLoAnimHdr {
  s16 flags_s16;
  s16 key_type_packed;
  u8 pad4[0x1E];
  Rs3dLoBoneNode bones[1];
};

struct Rs3dLoChanState {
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

struct Rs3dLoAnimState {
  u8 pad0[4];
  Rs3dLoChanState chans[4];
  u8 mode_code_u8;
};

struct Rs3dLoDlInstAllocCtx {
    u32 post_read_u32;
    u8 pad4[0x14C1];
    u8 mode_code_u8;
    u8 white_vtx_override;
};


struct Rs3dLoAtlasTexConsumerArg {
  u8 pad_0[0x8];
  s16 release_tag;
  u16 inst_idx;
  u8 pad_1[0x8];
  u16 id_u16;
};

struct Rs3dLoAuxLinkInitArg {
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


struct Rs3dLoSceneBuildArg {
    u8 pad0[0x264];
    u32 snapshot_adopt_u32;
    u8 pad268[0x5D8];
    s32 menu_mode;
    u8 pad844[0x27C];
    f32 saved_near_z;
    f32 saved_far_z;
    s32 snd_chan_handle;
};


struct Rs3dLoDlFaceEmitCtx {
    u8 pad0[0xC];
    u32 vtx_slot_table;
    u8 pad10[0x10];
    u32 render_entries;
};




struct Rs3dLoParticleSlotClaimArg {
    u8 pad0[0x24];
    u32 color;
    u8 pad28[0x48];
    F5Vec3f pos;
};


struct Rs3dLoHudEnduranceNode {
    u32 next;
    u8 pad4[0x24];
    s8 r, g, b, a;
    u8 pad2C[0x10];
};

struct Rs3dLoHudHealthNode {
    u32 next;
    s16 seg_count;
    u8 pad6[0x22];
    s8 r, g, b, a;
    u8 pad2C[3];
    u8 pulse_alpha;
    u8 pad30[0xC];
};



struct Rs3dLoArgItem {
  F5Vec3f delta_vec_x;
  u8 padC[0xC];
  F5Vec3f entry_pos_vec;
  u8 pad24[0x2C];
};


struct Rs3dLoInstTimedBitsArg {
    u8 pad0[0x2034];
    u16 count;
    u16 indices[1];
    u8 pad2038[0x74];
    s32 id_s32;
};




struct Rs3dLoMeshCmdSortArg {
    u32 c_memcpy_u32;
    u8 pad4[4];
    RenderNode recs[8];
    u8 tail[4];
};

struct Rs3dLoGlowArcSegNode {
  u32 next;
  u8 pad4[0x10];
  F5ColorRGBA c;
  u8 pad18[0x2C];
};

struct Rs3dLoGlowArcEmitArg {
  u32 emit_rec_ptr;
  u8 pad4[4];
  Rs3dLoGlowArcSegNode arr[8];
  u8 pad228[0x10];
  s8 seg_start_off;
  s8 seg_end_off;
};

struct Rs3dLoAnimPauseTaskArg {
    u8 pad0[0x1E];
    u8 idx;
};

struct Rs3dLoThingShadowElem {
    u8 pad0[8];
    F5Vec3f pos8;
    u8 pad14[0xC];
    f32 color_r;
    f32 color_g;
    f32 color_b;
    u8 pad2C[0x24];
};

struct Rs3dLoThingShadowUpdateArg {
    u8 pad0[0x50];
    Rs3dLoThingShadowElem lights[4];
    u8 count190;
};



struct Rs3dLoMeshPolyEmitArg {
    u8 pad0[0x3C];
    u16 idx_u16;
    u8 pad3E;
    u8 poly_count;
};

struct Rs3dLoMuzzleDiscBuildArg {
    u8 pad0[0x88];
    s32 to_dst_s32;
    u8 pad8C[0xE5];
    s8 weapon_muzzle_quad_place_tbl_idx;
};

struct Rs3dLoNodeMatrixTintArg {
    u32 flags;
    u8 pad4[0xA9];
    u8 col[3];
};

struct Rs3dLoShadowStreamArg {
    u32 pad0[2];
    u32 dl_cmd;
    u32 dl_flags;
    u8 pad10[0x10];
    union { u32 f20; u32 f20_h; } f20_u;
    u32 stream_end;
    u8 pad28[0xC];
    s32 saved_driver_out;
    s32 driver_out;
};

struct Rs3dLoTexmatGlyphArg {
    u8 pad0[0x24];
    u32 glyphs_ptr;
    u8 pad28[0x4];
    u16 out_idx_word;
    s8 char_spacing;
    s8 line_spacing;
};

struct Rs3dLoTexmatBlockArg {
    u8 pad0[0x4];
    u16 count;
    u8 pad6[0x3A];
    u32 out_pos;
    u32 out_idx;
};



struct Rs3dLoTargetQuadModeSub {
    u32 build_sub_ptr;
    u8 pad4[0x13];
    u8 mode_code_u8;
};

struct Rs3dLoTrailTargetQuadArg {
    u8 pad0[0x24];
    u32 rgb_tail_rec8_ptr;
    u8 pad28[0x18];
    Rs3dQuadPosView start_pos;
    u8 pad70[0x18];
    Rs3dLoTargetQuadModeSub quad_mode_sub;
};




struct Rs3dLoAtlasTimerSlot {
    u8 active;
    u8 timer;
    u16 extent_start;
    u16 extent_len;
};

struct Rs3dLoAtlasCtx {
    u8 pad_0[0xEF6];
    Rs3dLoAtlasTimerSlot timer_slots[12];
    s16 active_timers;
    u8 pad_f40[0x1B94 - 0xF40];
    u32 mq;
};

struct Rs3dLoAttractCtx {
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







struct Rs3dLoBlkArg {
    u8 pad0[0x24];
    u32 subs;
    u8 pad28[4];
    u16 base_idx;
};

struct Rs3dLoBlkEntry {
    u16 off;
    u8 w;
    u8 h;
    s8 flag;
    u8 pad5[3];
};

struct Rs3dLoBlkSub {
    u8 pad0[6];
    u8 idx;
    u8 pad7;
};

struct Rs3dLoShadowMatrixBuf {
 f32 f[9]; f32 x, y, z; u8 pad[0x10]; 
};



struct Rs3dLoCamDissolveCtx {
    u8 pad0[0x384];
    u32 rs3d_lo_mgr_inst_camera_shot_dissolve_lerp_s;
    f32 dissolve_t;
    u32 slot_flags;
    u32 match_scan_u32;
    u32 mode;
    u8 slot_committed;
    u8 pad399[0xF];
    Rs3dLoCamDissolveSlot slots[1];
    u8 pad3F8[0x2D0];
    struct { f32 val; u8 pad[0x4C]; } slots2[1];
};

struct Rs3dLoCamArgs {
  u8 pad00[0x10];
  s16 viewW;
  s16 viewH;
  u8 pad14[4];
  f32 fov;
  u8 pad1C[8];
  u8 frustum[4];
};

struct Rs3dLoHudItem {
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

struct Rs3dLoCamLanePtrs {
  u32 handles[20];
};

struct Rs3dLoCamSceneSub {
  u32 next;
  u8 pad4[0xC];
  s32 flags;
  u8 pad14[0x17];
  s8 alpha;
  u8 pad2C[0x14];
};

struct Rs3dLoCamSceneStepCtx {
  u8 pad0[8];
  s32 scene_state_a;
  s32 scene_state_b;
  u8 pad10[0x218];
  Rs3dLoCamSceneSub bg_quad_sub;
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
  Rs3dLoCamLanePtrs slots[4];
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

struct Rs3dLoCamScaledLinkCtx {
    u8 pad0[0xACC];
    u32 hud;
};

struct Rs3dLoCamElem {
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



struct Rs3dLoCamHud {
    u8 pad0[4];
    Rs3dLoCamElem elem0;
    Rs3dLoCamElem elem1;
    u32 elem2;
    u32 elem3;
};


struct Rs3dLoRect4 {
  f32 xMin;
  f32 xMax;
  f32 yMin;
  f32 yMax;
};

struct Rs3dLoCamOut {
  u8 pad00[0x228];
  Rs3dLoRect4 skyBox;
  s8 skyMin;
  s8 skyMax;
  s8 hasSky;
};

struct Rs3dLoPalItem {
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


struct Rs3dLoCap1Ctx {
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


struct Rs3dLoCapEntry {
    u8 pad0[4];
    s8 glyph_valid;
    s8 char_advance;
    u8 tile_delta;
    u8 pad7;
};


struct Rs3dLoCaptionCtx {
    u8 pad0[2];
    s16 slider_tex_id;
    LayerRec bar_layer;
    LayerRec track_layer;
    u32 off_label_node;
    u32 max_label_node;
};

struct Rs3dLoCgsoAssetCtx {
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

struct Rs3dLoChanCtx {
    u8 pad0[0x268];
    s32 entries[1];
};

struct Rs3dLoMtx3x4 {
  f32 m[12];
};

struct Rs3dLoCloneDst {
  u32 head;
  u32 pad4;
  u32 layer_head;
  u32 layer_rec_ptr;
  u8 pad10[8];
  f32 fov;
  u8 pad1C[8];
  Rs3dLoMtx3x4 mtx;
};

struct Rs3dLoCloneObj {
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

struct Rs3dLoCloneSrc {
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




struct Rs3dLoCol4 {
    u8 r, g, b, a;
};

struct Rs3dLoCol6 {
    u16 u, v, c;
};



struct Rs3dLoColorScale {
    f32 r;
    f32 g;
    f32 b;
};

struct Rs3dLoColor {
    u8 r, g, b;
};

struct Rs3dLoPagedResConsumerArg {
    u32 hdr;
    u8 pad_4[0x1C];
    u32 entries;
    u32 id_map;
};



struct Rs3dLoAnimChannelBlockEntry {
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
    u32 null; /* fnptr: void (*)(Rs3dLoPuppetTarget *, s32, u8) */
};

struct Rs3dLoAnimChannelCtx {
    u32 wp_node;
    Rs3dLoAnimChannelBlockEntry entries[4];
    u8 paused;
    u8 pad_195[3];
};

struct Rs3dLoMuzzleDiscCtx {
    u32 next;
    u32 reserved;
    u32 prims;
    s32 count;
    u8 pad10[0x30];
};

struct Rs3dLoRectTintEntry {
    u8 pad0[0xB];
    u8 flag;
};

struct Rs3dLoRectTintSlotTable {
    u16 count;
    Rs3dLoRectTintEntry entries[16];
};

struct Rs3dLoCtxKeySlotTable {
    u8 pad0[0x498];
    u32 msgq;
    u8 pad49C[4];
    u8 keys[8];
    u8 active[8];
    u8 count;
};

struct Rs3dLoLinkChainFlagsSub {
  u8 pad0[8];
  u8 flags_u8;
  u8 pad9[0x13];
  u32 id_u32;
};

struct Rs3dLoLinkChainMatrixCtx {
  u8 pad0[0x70];
  F5Vec3f pos;
  u8 pad7C[0xC];
  Rs3dLoLinkChainFlagsSub link_sub;
};

struct Rs3dLoOptionsGe2SelectCtx {
 u8 pad[0x845]; s8 idx; u8 pad2[0x32]; u8 arr[8]; 
};

struct Rs3dLoFrontendModeInitCtx {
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


struct Rs3dLoCursorCtrl {
    u8 pad0[0xC];
    s32 x;
    s32 y;
    s32 z;
};

struct Rs3dLoRigSpawnVec3i {
    s32 x;
    s32 y;
    s32 z;
};

struct Rs3dLoCursorRec {
    Rs3dLoRigSpawnVec3i pos;
    s32 axis_a_x;
    f32 axis_a_y;
    s32 axis_a_z;
    s32 axis_b_x;
    s32 axis_b_y;
    f32 axis_b_z;
    F5Vec3f pos_saved;
    u8 pad30[0x3C];
};

struct Rs3dLoHobSubEntryDesc {
    u32 flags;
    F5Ptr32 src; /* HANDLE of u8* src */
};

struct Rs3dLoDescItem {
    u8 pad0[0x30];
};

struct Rs3dLoDesc {
    u16 flags_u16;
    u16 pad2;
    u16 range_word;
    u8 pad6[0xE];
    u16 instance_create_u16;
};

struct Rs3dLoDimPair {
    u16 w;
    u16 h;
};

struct Rs3dLoDisplayCfg {
  u8 pad00[8];
  s16 screenW;
  s16 screenH;
  u8 pad0C[0x32];
  u16 padTop;
  u16 padBot;
};

struct Rs3dLoDlCtx {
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

struct Rs3dLoDlInst {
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

struct Rs3dLoDlList {
    u32 arr;
    u16 count;
    u8 pad6[2];
};



struct Rs3dLoDlHandoffRec {
    s32 val;
    u8 key;
    u8 flag;
    u8 pad6[2];
};

struct Rs3dLoCamSceneDrawNode {
  u32 next;
  u32 p_cam_ctx;
  s32 u8_array;
  u32 scene_sub_head;
  u8 pad10[0x8];
  f32 fov;
  u8 pad1C[0x8];
  u8 store_3fields_u8[0x18];
};

struct Rs3dLoHudMsgDrawNode {
    u32 next;
    u8 pad4[0x27];
    u8 alpha;
};

struct Rs3dLoLightPoolDstNode {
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

struct Rs3dLoDstPair {
    u16 a;
    u16 b;
};

struct Rs3dLoDynTask {
    u8 flags[1];
};

struct Rs3dLoStickyLockElem {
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

struct Rs3dLoAnimSlotKeyElem {
    s32 flags;
    u8 pad4[0x10];
    f32 cur_time;
    f32 prev_time;
    u8 zero_dcache_u8[0x48];
};

struct Rs3dLoEmitterRgbU8 {
    u8 r;
    u8 g;
    u8 b;
};

struct Rs3dLoEmitCfg {
    u8 type;
    Rs3dLoEmitterRgbU8 rgb;
    f32 radius;
};

struct Rs3dLoAuxBitSlot {
    u32 pad0;
    s32 parent_node;
    u8 pad8[0x7C];
};

struct Rs3dLoEnt {
    u8 pad0[0x24];
    s32 sector_ref;
    u8 pad28[0x48];
    F5Vec3f pos;
    u8 pad7C[0x14];
    u8 render_flags;
    u8 pad91[0x27];
    u8 collide_type;
    u8 padB9[3];
    u16 attach_flags;
    u16 padBE;
    s32 attach_surf_idx;
};

struct Rs3dLoColoredRectEntry {
    u8 pad0[8];
    u8 r;
    u8 g;
    u8 b;
    u8 tag;
};


struct Rs3dLoPulsedGlowRgbS8 {
    s8 r, g, b;
};









struct Rs3dLoPuppetAdvanceEntry {
  u32 anim_hdr_ptr;
  u32 anim_state_ptr;
  u8 flags_u8;
  u8 frame_seq;
  u8 padA[0xE];
  u32 f5_vec3f_array;
  u32 list_pair12_ptr;
  s32 owner_thing;
};

struct Rs3dLoTintBlendInstEntry {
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

struct Rs3dLoParticlePoolTickEntry {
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

struct Rs3dLoSplitscreenCellId {
    s16 id;
    s16 cmd_id;
};

struct Rs3dLoNodeFlagsEntry {
    u8 pad0[8];
    u32 flags;
};



struct Rs3dLoGroupAllocSub {
    u32 next;
    s32 base_ptr_word;
    s32 dl_cmd;
    s32 flags_s32;
    u8 pad10[0x34];
};




struct Rs3dLoGroupRebindSub {
    u32 ptr;
    u32 ref_sub;
    u32 flags;
    u8 padC[0x38];
};











struct Rs3dLoProxyAuthorSub {
    u32 next;
    u32 target_node;
    u32 dl_cmd;
    u32 flags;
    u32 aux_word;
    Rs3dLoRgba color;
    u8 pad18[0x2C];
};




struct Rs3dLoEntryRecOut {
    u32 obj;
    s8 idx;
    u8 pad5[0x235];
    u8 glow_active;
    u8 pad23B;
    s32 geom;
};


struct Rs3dLoEntryTbl {
    s32 mask;
    Rs3dLoParticlePoolTickEntry entries[1];
};

struct Rs3dLoEntry {
  u8 pad0[0x24];
  u32 light_blend_rec_ptr;
  u8 pad28[0x48];
  F5Vec3f dst_pos_vec_x;
  u8 pad7C[0x20];
  u8 color_r;
  u8 color_g;
  u8 color_b;
};



struct Rs3dLoFxCtx {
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





struct Rs3dLoGateEntry {
  u8 pad0[8];
  u8 flags;
  u8 pad9[0x33];
};

struct Rs3dLoGateHdr {
  u8 pad0[0x18];
  Rs3dLoGateEntry entries[1];
};

struct Rs3dLoTileCellAllocCtx {
    u32 mask[4];
    u16 slot_to_cell[0x80];
    u8 cell_to_slot[0x900];
    u32 free_tbl;
    u16 span_start[0x80];
    u16 span_words[0x80];
    u32 data_base;
    u32 lru_ring;
};

struct Rs3dLoGlyph {
    u8 pad0;
    u8 line_height;
    u8 pad2[2];
    s8 y_offset;
    s8 width;
    u8 tile_delta;
    u8 extra_flags;
};







struct Rs3dLoGroupRec {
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





struct Rs3dLoPadStatePollBytes {
#if defined(__mips__) || defined(_MIPS_SZPTR)
    u8 pad0[7];
    u8 fld_7;
#else
    u8 pad0[4];
    u8 fld_7;
    u8 pad5[3];
#endif
};

struct Rs3dLoGuest6Ctx {
    u16 count;
    Rs3dLoColoredRectEntry entries[16];
};

struct Rs3dLoHitRec {
    u8 flags_u8;
    u8 pad1[7];
    u32 ent;
    u8 padC[4];
    s32 vert_indices;
    u8 pad14[0x10];
    F5Vec3f pos;
    s32 packed_key_s32;
};

struct Rs3dLoHobNode {
    u32 next;
    u8 pad4[0x1C];
    u32 id_u32;
    u32 verts;
    u32 indices;
};


struct Rs3dLoHudTexScaleSlot {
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


struct Rs3dLoSpriteTexBuildSlot {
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

struct Rs3dLoHudObj {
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
  Rs3dLoSpriteTexBuildSlot c_memcpy_rs3d_lo_slot3_c_sprite_tex_obj_buil;
  Rs3dLoSpriteTexBuildSlot primary_box_layer;
  Rs3dLoSpriteTexBuildSlot quick_icons_layer;
  Rs3dLoSpriteTexBuildSlot obj_build_rs3d_lo_slot3_c_sprite_tex_obj_bui;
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


struct Rs3dLoJointIdxPad {
  s8 v[4];
  u8 pad4[0x3C];
};





struct Rs3dLoInstHdr {
    u32 model;
    s32 flags;
    s16 state;
    s8 sub_state_a;
    s8 sub_state_b;
};

struct Rs3dLoInstLinkNode {
  u32 next;
  u32 pad4;
  u32 sub_ptr;
};



struct Rs3dLoDlInstNode {
    s32 sibling_node;
    s32 vis_flags;
    u32 dl_head;
    u32 render_node_ptr;
    u8 mat[0x30];
    RenderNode sub;
};



struct Rs3dLoInstOwner {
    union { u32 p; u8 b; } count_ptr;
    u8 pad4[4];
    u8 render_flags;
    u8 rs3d_lo_inst_owner_byte;
    u8 alpha;
    u8 padB;
    u32 bits[4];
    u32 inst_ptr;
    u32 thing;
};



struct Rs3dLoAgeSweepInst {
    u32 subs;
    u32 owner;
    u16 id;
    u16 slot;
    u16 next;
    u16 prev;
    u16 tick_stamp;
};


struct Rs3dLoCullRangeInst {
    u32 pad0;
    u32 owner;
    u8 pad8[0x8];
    u16 cull_flags;
};

struct Rs3dLoPickupCountInst {
    u32 nodes;
    u8 pad4[4];
    u16 model_id;
};

struct Rs3dLoPagedAnimItem {
    u8 pad0;
    u8 hdr_words;
    u8 pad2[0xE];
    u32 hdr_ptr;
    u16 rom_off_words;
    u8 pad16[0x1C];
    u16 byte_count;
    u32 cache_addr;
};







struct Rs3dLoItemObj {
    u32 flags;
    u32 pad4;
    u16 pad8;
    u16 idx;
};

struct Rs3dLoKeyEntry {
  s32 key;
  u8 pad4;
  u8 val;
  u8 pad6[2];
};


struct Rs3dLoKeyPair {
    u8 key;
    u8 val;
};


struct Rs3dLoKmCtx {
    u8 pad0[0x3C];
    u32 void_array[0x8B];
    u32 seq_handles[0x8B];
};





struct Rs3dLoLayerRec {
 s32 id; u8 sort_key; u8 state; u8 pad[2]; 
};

struct Rs3dLoLayerTableHdr {
    u32 entries;
    u16 count;
    u16 capacity;
};



struct Rs3dLoLightRec {
    u32 next;
    u8 active;
    u8 _pad5[0xF];
    F5Vec3f dir;
    F5Vec3f color;
    u8 _pad2C[0x24];
};

struct Rs3dLoWorldLinkIdxPair {
  u16 vtx_idx_word;
  u16 link_flags;
  u16 to_dst;
  u8 pad6[0x10];
};

struct Rs3dLoGroupFlagsLinkNode {
    u32 next;
    u32 pad4[2];
    u32 flags;
};

struct Rs3dLoGroupValLinkNode {
    u32 next;
    u32 pad4[3];
    s32 val;
};

struct Rs3dLoDlTintLinkNode {
    u32 next;
    u32 pad4[4];
    u8 tint[3];
};

struct Rs3dLoDlAlphaLinkNode {
    u32 next;
    u32 pad4[2];
    u32 flags;
    u32 pad10;
    u8 pad14[3];
    u8 alpha;
};

struct Rs3dLoLightPoolSrcElem {
  f32 radius;
  s32 x;
  s32 y;
  s32 z;
  u8 c[3];
  u8 pad13;
};

struct Rs3dLoListObj {
  s16 count;
  u16 built_count;
  Rs3dLoLightPoolSrcElem src[23];
  u32 dst_head;
  u8 pad1D4[0x4C];
  Rs3dLoLightPoolDstNode nodes[23];
};

struct Rs3dLoLocalCtx {
    s32 next;
    s32 reserved;
    u32 out_buf;
    u32 count;
    u8 pad10[0x30];
};



struct Rs3dLoPadAnalogXSlot {
 u8 pad_0[0x2]; s8 analog_x_raw_s8; u8 pad_end[0x3]; 
};

struct Rs3dLoPadAnalogYSlot {
 u8 pad_0[0x3]; s8 analog_y_raw_s8; u8 pad_end[0x2]; 
};

struct Rs3dLoStageCaptionOverlayArg {
 u8 pad_0[0x4380]; s32 font_handle; s32 text_obj_handle; 
};

struct Rs3dLoParticleSweepMask {
    u32 bits[4];
};

struct Rs3dLoMaskArg {
    u8 pad_0[0xC];
    u32 mask[1];
};

struct Rs3dLoMat4 {
    u32 pad0;
    f32 m[9];
    f32 pos[3];
};

struct Rs3dLoMenuItem {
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


struct Rs3dLoMeshCache {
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

struct Rs3dLoMeshHdr {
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

struct Rs3dLoMeshMgr {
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

struct Rs3dLoMeshRec {
    u8 pad0[8];
    u16 model_id;
};

struct Rs3dLoMesh {
    u8 pad0[0x20];
    u32 batch_pool;
    u32 verts;
};

struct Rs3dLoPagedAnimCacheMgr {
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

struct Rs3dLoCamSceneMgrInst {
  u32 node;
};

struct Rs3dLoCamDissolveMgrInst {
    u32 node;
};

struct Rs3dLoModeDesc {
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


struct Rs3dLoSectorResModeEntry {
  u8 pad00[0x10];
  u8 flags;
  u8 pad11[3];
};

struct Rs3dLoHashLookupModelHdr {
    u8 name[0x14];
    u32 entry_table_ptr;
    u32 parts;
    u8 pad1C[0x1E];
    u16 refcount;
};

struct Rs3dLoPartRec {
    u16 flags;
    u8 pad_2[8];
    struct sVec3s pos;
    struct sVec3s rot;
};

struct Rs3dLoDlInstModelHdr {
    u16 header;
    u8 pad_2[0x20];
    Rs3dLoPartRec parts[1];
};

struct Rs3dLoMotionCtx {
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


struct Rs3dLoMsgPairSub {
    u16 msg_id;
    s16 param;
};


struct Rs3dLoMtx4x3 {
  F5Vec3f rows[4];
};

struct Rs3dLoMtxF {
  f32 m[4][4];
};

struct Rs3dLoTexAtlasAnimNode {
    u32 pad0;
    u32 flags;
};



struct Rs3dLoTransformTreeNode {
    u32 parent;
    u32 sibling;
    u32 sub_ptr;
    u32 sub;
    u8 mat[0x30];
};

struct Rs3dLoBoneTransformNode {
  u8 pad0[0x10];
  Rs3dLoMtx4x3 mtx;
  u8 pad40[0x44];
};

struct Rs3dLoBillboardTailSub {
    f32 scale_x;
    f32 scale_y;
    u8 col[4];
    u16 tex_idx;
    u8 padE[0x12];
    f32 roll_angle;
};

struct Rs3dLoBillboardSceneNode {
    u32 next;
    u8 pad4[0xC];
    f32 mtx[9];
    f32 pos[3];
    u8 pad40[0x44];
    Rs3dLoBillboardTailSub tail;
};



struct Rs3dLoNodeObj {
  u32 next;
  u32 pad4[3];
  f32 mtx[16];
};

struct Rs3dLoNode {
    u32 next;
    u32 pad4[3];
    u8 mat[0x40];
};

struct Rs3dLoPickupCountNode {
    u32 next;
    u8 pad4[0x10];
    f32 pos_x;
    f32 pos_y;
    u8 pad1C[0xC];
    u8 r, g, b, a;
};

struct Rs3dLoShadowThingObj {
    u8 pad0[0x88];
    u32 aux_sub;
    u8 pad1[0x90 - 0x8C];
    u8 render_flags;
    u8 pad2[0x100 - 0x91];
    u32 shadow_node;
};

struct Rs3dLoLightingPoolObj {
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

struct Rs3dLoParticleEmitBoundsObj {
  u8 pad0[0x22];
  s16 radius_q8;
  s16 center_x_q8;
  s16 center_y_q8;
  s16 center_z_q8;
};




struct Rs3dLoStickyLockCtxObj {
    u8 pad0[0x8];
    u32 node_ptr_slot;
    u32 render_node;
    u8 pad10[0x30];
    u8 render_node_buf[0x08];
    u32 render_flags;
    u8 pad2[0x60 - 0x4C];
    u32 prims;
    u8 pad3[0x84 - 0x64];
    Rs3dLoTaggedNode nodes[4];
    u16 target_tex_id;
};

struct Rs3dLoMuzzleLifetimeSlot {
    u32 next;
    u8 pad4[0x30];
    f32 world_pos[3];
    u8 pad40[0x17];
    u8 alpha;
    u8 pad58[0x2C];
    f32 life_t;
    f32 decay_rate;
};

struct Rs3dLoMuzzleQuadHolder {
    Rs3dLoMuzzleLifetimeSlot slots[4];
    s32 active_mask;
};


struct Rs3dLoMuzzleDiscTail {
    u32 next;
    u32 sub_ptr;
    u32 flags;
    u8 pad0C[0x14];
    u32 desc;
    u32 verts;
    u8 pad28[0x1C];
};

struct Rs3dLoMuzzleDiscHolder {
    u32 hdr;
    Rs3dLoMuzzleItem items[4];
    Rs3dLoMuzzleDiscTail tail;
};

struct Rs3dLoPagedCacheObj {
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





struct Rs3dLoParticlePageTableObj {
    u8 pad0[0x70];
    f32 pos[3];
    u8 pad7c[0x88];
    TextPageObj sub;
};


struct Rs3dLoDriveRingStrObj {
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


struct Rs3dLoAnimChannelDoneObj {
    u32 hdr;
    Rs3dLoAnimSlotKeyElem elems[1];
};

struct Rs3dLoAuxZeroInitObj {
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

struct Rs3dLoFrustumVisTestObj {
    u32 u16_ptr;
    u32 pad4;
    u32 pad8;
    u32 bits[4];
    u32 attach_slots;
};


struct Rs3dLoDriveRingVec3Triad {
    F5Vec3f pos;
    F5Vec3f fwd;
    F5Vec3f util_6_f5_vec3f;
};

struct Rs3dLoScreenTintFlashObj {
    u16 entry_count;
    SithLoActorCountdownSub entries[16]; /* wave17_w2: was Rs3dLoBaseCfg_ScreenTintFlashRender (body-identical clean) */
    u8 mode_code_u8;
};

struct Rs3dLoTexQuadInstObj {
  u8 pad0[8];
  s32 scale_ptr;
  s32 node_ptr;
  u8 pad10[0x30];
  u8 node_data[0x44];
  u8 quad_prim[0x30];
};

struct Rs3dLoObjCtx {
    u8 pad0[0x24];
    u32 rgb_tail_rec8_ptr;         /* 0x24 */
    u8 pad28[0x1B8];
    f32 vel_x;           /* 0x1E0 */
    f32 vel_y;           /* 0x1E4 */
};

struct Rs3dLoObjMaskCtx {
  u8 pad0[0x36];
  u8 max_level;
  u8 pad37;
  u8 bitmap[0x20];
};



struct Rs3dLoObjRoot {
    u8 pad0[0x10];
    u32 mid;
};



struct Rs3dLoObjWrap {
    u32 shadow_group_ptr;
};

struct Rs3dLoObj {
    u32 next;
    u8 pad4[0x18];
    u32 flags_word;
};

struct Rs3dLoOmodCtx {
    u8 pad0[8];
    u32 indices;
    u32 blob;
    u32 items;
};

struct Rs3dLoOmodHdr {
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

struct Rs3dLoOptEntry {
    u8 pad00[4];
    u8 bit;
    u8 pad05;
};

struct Rs3dLoOptionsToggleEntry {
    u16 off_str;
    u16 on_str;
    u8 bit;
    u8 pad;
};

struct Rs3dLoOscCtx {
    u8 flags;
    u8 pad1[3];
    f32 osc_time;
    f32 osc_amp;
};

struct Rs3dLoTrailQuadOutNode {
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

struct Rs3dLoParticleExpirePos {
    s16 x, y, z;
    u16 w;
};





struct Rs3dLoOutRec {
  u8 pad0[0x20];
  F5Vec3f ambient_rgb;
  u8 pad2C[0x24];
  u32 point_lights_head;
  u32 pad54;
  F5Vec3f src_pos_vec_f5_vec3f;
  F5Vec3f blend_delta_vec_x;
  F5Vec3f dir_light_rgb;
  u8 pad7C[0x24];
  Rs3dLoBlendVecSub point_lights[3];
  s8 light_count;
  s8 dir_light_mode;
  u8 pad192[2];
};



struct Rs3dLoOvlCtx {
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

struct Rs3dLoOwnerSub {
    u8 pad0[0xFC];
    s32 swap_entries;
};

struct Rs3dLoPadBtnSlot {
    u16 pad_held_buttons_getter_tbl_word;
    u16 stick_xy;
    u8 mode_code_u8;
    u8 pad5;
};

struct Rs3dLoPadCtl {
    u8 pad0[0xEA];
    u8 slot_flags;
    u8 padctl_ptr_byte;
    u8 asset_pair_idx;
    u8 count_u8;
    u8 word_unpack_u8;
    u8 flags_u8;
};

struct Rs3dLoPadEnt {
  u32 cfg_difficulty10_u32;
  u32 cfg_word14_u32;
  u32 cfg_word18_u32;
  u32 cfg_word1c_u32;
#if defined(__mips__) || defined(_MIPS_SZPTR)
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

struct Rs3dLoPadSlot {
    s32 active_id;
    u8 pad0[0xC];
    u8 flags;
} __attribute__((packed));

struct Rs3dLoPadProbeStatusRec {
 u8 pad[4]; u8 status; u8 pad5; 
};

struct Rs3dLoReadBuf {
    u32 tex_hdr_word0_u32;
    u32 tex_hdr_word1_u32;
    u8 data[0x44];
};

struct Rs3dLoPagedCtx {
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
    Rs3dLoReadBuf buf;
};

struct Rs3dLoPakPkt {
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


struct Rs3dLoAnimProgressSlot {
    s32 flags;
    u8 pad4[8];
    f32 progress;
    f32 rate;
    u8 pad14[0x50];
};


struct Rs3dLoParticleVel {
    s16 vx;
    s16 vy;
    s16 vz;
    u8 flags;
    u8 pad7;
};

struct Rs3dLoParticleChunk {
    s32 free_head;
    s32 spawn_cursor;
    u32 next;
    u32 states;
    u32 lut_a;
    u32 lut_b;
    Rs3dLoParticleVel vels[32];
};


struct Rs3dLoUvPair {
    s16 u;
    s16 v;
};

struct Rs3dLoParticleLutVec3s {
    s16 x;
    s16 y;
    s16 z;
    s16 pad;
};

struct Rs3dLoParticleLut {
    u8 pad0[0x140];
    Rs3dLoParticleLutVec3s radial_vel_lut[32];
    Rs3dLoParticleLutVec3s gravity_accel_lut[32];
    Rs3dLoParticleLutVec3s sphere_vel_lut[32];
    Rs3dLoParticleLutVec3s slow_sphere_vel_lut[32];
    Rs3dLoParticleLutVec3s splash_vel_lut[32];
    Rs3dLoParticleLutVec3s disc_vel_lut[32];
    Rs3dLoParticleLutVec3s rise_vel_lut[32];
    F5ColorRGBA warm_fade_colors[64];
    F5ColorRGBA cool_fade_colors[64];
    F5ColorRGBA white_ease_colors[64];
    F5ColorRGBA white_pulse_colors[64];
    Rs3dLoUvPair shrink_size_lut[64];
    Rs3dLoUvPair expand_size_lut[64];
    Rs3dLoUvPair small_shrink_lut[64];
    Rs3dLoUvPair step_size_lut[4];
};

struct Rs3dLoParticleSub {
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

struct Rs3dLoParticleSlot {
    u32 flags;
    u8 pad4[0x64];
    u32 buf;
    u8 pad6C[0x1C];
    Rs3dLoParticleSub sub;
    u8 padB0[0x38];
    f32 prog;
    f32 decay_rate;
    u32 fn;
    F5Vec3f pos;
    u8 pad100[0xC];
};

struct Rs3dLoParticleMgr {
    u32 mask;
    Rs3dLoParticleSlot slots[8];
    u16 debris_tex_id;
};




struct Rs3dLoParticleState {
    s16 seed_phase;
    u16 life;
    s32 state_word;
};

struct Rs3dLoParticleSys {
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


struct Rs3dLoParticlePoolSlotView {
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

struct Rs3dLoPoolHdr {
    u32 mask;           /* 0x00 */
    Rs3dLoParticlePoolSlotView slots[8];   /* 0x04 .. 0x864 */
    u16 debris_tex_id;           /* 0x864 */
    u16 blood_tex_id;           /* 0x866 */
    u16 blood_green_tex_id;           /* 0x868 */
};

struct Rs3dLoPoolObj {
    u8 pad0[0x338];
    u32 entries[190];
    u8 pad630[4];
    s16 count;
};

struct Rs3dLoPos2s {
    u16 x;
    s16 y;
};

struct Rs3dLoMuzzleDiscPrim {
    u32 flags;
    u32 layout_word;
    u32 texmat_word;
    u16 vtx_idx_0;
    u16 vtx_idx_1;
    u16 vtx_idx_2;
    u16 vtx_idx_3;
    u8 rgba[12];
};

struct Rs3dLoTexLayerQuadRec {
    u32 flags;
    u32 layout_word;
    u32 texmat_word;
    s16 vtx_idx_0;
    s16 vtx_idx_1;
    s16 vtx_idx_2;
    s16 vtx_idx_3;
    F5ColorRGBA color;
};

struct Rs3dLoQuat {
  f32 w;
  f32 x;
  f32 y;
  f32 z;
};

struct Rs3dLoQueueCtx {
    u8 pad0[0x3C];
    u32 void_array[0x8B];
    u32 seq_handles[0x8B];
    u8 pad494[8];
    u32 msgq;
};

struct Rs3dLoQueueMsg {
    u8 pad0[0xC];
    u32 flag_ptr;
    u16 key;
    u8 extra;
};


struct Rs3dLoRamp {
    u8 pad0[3];
    Rs3dLoColor c3;
    u8 pad6[2];
    f32 fog_near, fog_far, blend_t, blend_rate;
    Rs3dLoColor start_color;
    Rs3dLoColor target_color;
    u8 pad1E[2];
    f32 ramp_state_ptr, start_fog_far, ramp_val_f8_arg, ramp_val_fc_arg;
    u8 mode_code_u8;
};



struct Rs3dLoLightBlendRec {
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



struct Rs3dLoRecBits {
#ifdef PC_PORT
    u32 lo : 12;
    u32 mid : 12;
    u32 hi : 8;
#else
    u32 hi : 8;
    u32 mid : 12;
    u32 lo : 12;
#endif
};

struct Rs3dLoRecEntry {
  s16 id;
  s16 kind;
};

struct Rs3dLoGlowArcEmitRec {
  u8 pad0[0xC];
  u32 segment_emit;
  u8 pad10[4];
  u32 seg_head;
};

struct Rs3dLoRenderObj {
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











struct Rs3dLoParticleWorldCtx {
    u8 pad0[0x98C];
    Rs3dLoParticleSweepMask active_mask;
    u8 pad99C[0x3FC];
    u32 slots[0x60];
};

struct Rs3dLoSceneFadeState {
    u8 pad_0[0x344];
    f32 health_scale;
    f32 endur_scale;
};

struct Rs3dLoShort4 {
  s16 x;
  s16 y;
  s16 z;
  s16 w;
};

struct Rs3dLoScenePool {
  Rs3dLoFxPointNode nodes[190];
  u8 fx_params_buf[0x100];
  Rs3dLoShort4 jitter_offsets[32];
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

struct Rs3dLoSceneStepCtx {
    u8 pad_0[0x84C];
#ifdef PC_PORT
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

struct Rs3dLoScratch {
    u8 pad0[8];
    u32 cmd_ptr;
    s32 count;
    u8 pad10[0x30];
};

struct Rs3dLoSectorCtx {
  u32 hdr;
  s32 portal_list;
  u8 pad08[8];
  u32 sectors;
  u32 portals;
  u32 portalLinks;
  u32 visited_masks;
  u8 pad20[8];
  u8 retBase[0x0C];
  F5Ptr32 render_head; /* HANDLE of Rs3dLoRenderObj* head */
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

struct Rs3dLoSector {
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

struct Rs3dLoShadowOutMat34 {
 f32 cross_vec_x; f32 dir_vec_x; f32 sp_d_x; f32 cross_vec_y; f32 dir_vec_y; f32 sp_d_y; f32 cross_vec_z; f32 dir_vec_z; f32 sp_d_z; f32 proj_pos_x; f32 proj_pos_y; f32 proj_pos_z_float; 
};


struct Rs3dLoShadowSrcPosVec2 {
 f32 delta_dir_vec_x; f32 delta_dir_vec_y; 
};

struct Rs3dLoMuzzleQuadSlot {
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

struct Rs3dLoLightingPoolSlot {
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

struct Rs3dLoEventLayerTileSlot {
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



struct Rs3dLoSlotHandle {
  u32 c_memcpy_u32;
  u32 pad4;
  u16 instance_create;
};

struct Rs3dLoSlotPair {
 s16 dl_id; s16 slot_id; 
};

struct Rs3dLoAtlasPendingMaskSlot {
    u16 slot_hi;
    u16 frame_tex_base_word;
    u32 reserved_word;
};

struct Rs3dLoSpriteRec {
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

struct Rs3dLoSrcTri {
    u16 a;
    u16 b;
    u16 c;
};

struct Rs3dLoInstRadiusView {
  u8 _pad[20];
  f32 scale_y;
};



struct Rs3dLoInstScaleView {
 u8 _pad[36]; f32 scale_z; 
};



struct Rs3dLoInstDepthView {
  u8 _pad[4];
  f32 scale_x;
};

struct Rs3dLoRectS16X0View {
 s16 x0; 
};

struct Rs3dLoRectS16Y0View {
 u8 _pad[2]; s16 y0; 
};

struct Rs3dLoRectS16X1View {
 u8 _pad[4]; s16 x1; 
};

struct Rs3dLoRectS16Y1View {
 u8 _pad[6]; s16 y1; 
};


struct Rs3dLoTaskFlagS16View {
 u8 _pad[12]; s16 kickoff_done; 
};

struct Rs3dLoCtxDriveSlotView {
 s32 ogeo_drive_handle; 
};

struct Rs3dLoDriveTaskView {
 u8 _pad[5480]; s32 completion_release_s32; 
};

struct Rs3dLoDriveSyncView {
 u8 _pad[5484]; s32 sync_acquire_s32; 
};

struct Rs3dLoDriveCloseAView {
 u8 _pad[5488]; s32 post_close_s32; 
};

struct Rs3dLoDriveCloseBView {
 u8 _pad[5492]; s32 post_close_s32; 
};








struct Rs3dLoCtxMutexView {
 u8 _pad[4]; s32 mutex; 
};



struct Rs3dLoEmitRecordWordView {
 u8 _pad[8]; s32 flags_or_olst; 
};


struct Rs3dLoCtxResHandleView {
 u8 _pad[12]; s32 omod_res; 
};








struct Rs3dLoHolderMeshCountView {
 u8 _pad[24]; u16 mesh_idx_count; 
};



struct Rs3dLoQuadValU16View {
  u8 _pad[12];
  u16 tex_idx;
};

struct Rs3dLoQuadFlagsU16View {
  u8 _pad[14];
  u16 tex_quad_flags_word;
};


struct Rs3dLoQuadFlagsU32View {
  u8 _pad[8];
  u32 flags_u32;
};

struct Rs3dLoQuadDescFlagsView {
  u8 flags_u8;
};

struct Rs3dLoQuadAlphaByteView {
  u8 _pad[29];
  u8 quad_alpha;
};




struct Rs3dLoCtxHolderPtrView {
 u32 holder_ptr; 
};

struct Rs3dLoWpDriveStateView {
 u8 _pad[4776]; u32 drive_state; 
};

struct Rs3dLoStaticRec {
    u8 fog_enable;
    s8 fog_r;
    s8 fog_g;
    s8 fog_b;
    f32 fog_near;
    f32 fog_far;
};

struct Rs3dLoStickRet {
    u8 action_code;
    u8 pad1[3];
    s32 stick_ctx;
};

struct Rs3dLoStk {
    F5Vec3f pos;
    u8 pad2C[0x34];
    F5ColorRGBA col60;
    u8 pad64[0x3C];
    u8 rgbA0[3];
    u8 padA3[0x3D];
    Rs3dLoRect4 rectE0;
    u8 padF0[0x30];
    F5Vec3f nrm120;
    u8 pad12C[0x34];
    F5Vec3f pt160;
    u8 pad16C[0x34];
    u8 rgb1A0[3];
    u8 pad1A3[0x3D];
    s32 outA;
    s32 outB;
  
};

struct Rs3dLoStrNode {
    u32 next;
    u8 pad4[0x24];
    s8 r, g, b, a;
};

struct Rs3dLoStreamSec {
    u16 flags;
    u16 name_str_buf_word;
    u16 id_u16;
    u8 data[1];
};

struct Rs3dLoShadowLinkSub {
    u8 pad0[4];
    u8 flags;
    u8 pad5[3];
    u32 next;
};



struct Rs3dLoSectorTileWindowSub {
    u8 bits[0x120];
    u8 buf120[0x120];
    u8 buf240[0x120];
    u16 copy_len;
    u16 tile_stamps[0x900];
    u16 id_u16;
    s16 scan_idx;
};

struct Rs3dLoHobEntryTableSub {
    u16 countA;
    u16 countB;
    Rs3dLoHobSubEntryDesc entries[1];
};

struct Rs3dLoInstTintSub {
    u32 render_node;
    u8 pad4[4];
    u16 omod_idx;
    u8 padA[8];
    u8 flags_u8;
    u8 alpha_byte;
    u8 tint_rgb[3];
};

struct Rs3dLoTrailAllocSub {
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



struct Rs3dLoTargetQuadBuildSub {
    f32 length;
    f32 width_a;
    f32 width_b;
    u32 v_x;
    u32 out_node_ptr;
    u8 mode_code_u8;
};




struct Rs3dLoHashLookupSub {
    u32 next;
    u32 part;
    s32 flags;
    s32 aux_word;
    s32 dl_cmd;
    s32 color;
    s32 sector_recs;
    u8 pad1C[0x28];
};

struct Rs3dLoLightPoolInitNode {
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

struct Rs3dLoTrailHandleSub {
  u8 pad0[8];
  u32 flags;
  u32 prim_count;
  u8 pad10[4];
  u8 color_rgba[4];
  u8 pad18[8];
  union { u32 f20; u32 f20_h; } f20_u;
  union { u32 f24; u32 f24_h; } f24_u;
  u8 pad28[0x2C];
};

struct Rs3dLoAnimMarkerSub {
    u8 pad0[2];
    u8 marker_count;
    u8 pad3;
    u16 duration_frames;
    u8 pad6[0x10];
    u8 count_u8[0xE];
    u8 f60_u8[0x10];
};

struct Rs3dLoHobSpriteStagerSub {
    u32 next;
    u32 id_u32;
    u32 sprite_cmds;
    u32 count_u32;
};

struct Rs3dLoParticleQuadNodeSub {
    u8 pad0[0x10];
    u8 col[4];
    u8 pad14[0x18];
    f32 life_step;
    u8 pad30[0x30];
    s32 next;
    u8 pad64[0xC];
    f32 mtx[12];
};

struct Rs3dLoShadowGroupSub {
    u32 next;
    u32 pad4;
    u32 mat_ptr;
    u8 padC[0x4B];
    u8 p_thing;
};


struct Rs3dLoMgrReleaseInstSub {
    u8 pad0[4];
    s32 parent_node;
    u8 pad8[4];
    u32 heap_free_u32;
    u8 pad10[0x30];
    u8 list_append_u8[0x44];
};



struct Rs3dLoShadowObjAxisSub {
    u16 pad0;
    u16 axis_w;
};

struct Rs3dLoPulsedGlowKeySub {
    u8 pad0[0x22];
    s16 intensity_q8;
};

struct Rs3dLoPulsedGlowEmitterSub {
    u8 pad0[0x24];
    u32 intensity_ptr;
    u8 pad28[0x70 - 0x28];
    F5Vec3f glow_pos;
    u8 pad7C[0x104 - 0x7C];
    Rs3dLoThingStateSub sith_thing_sub104_rs3d_lo_sub104;
};

struct Rs3dLoTrailEmitterSub {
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

struct Rs3dLoAiMessageSub {
    u8 pad0[7];
    u8 ai_msg_flag;
    u8 pad8[0xD8];
    u32 puppet_sub;
    u8 padE4[0x72];
    s16 from_value_s16;
    s8 message_ex_s8;
};

struct Rs3dLoSubCfg {
    s32 flags;
    u8 pad4[0xA];
    s16 vol_time;
    u8 vol_target;
    u8 pad11[0x2F];
};

struct Rs3dLoSubMesh {
  u16 flags;
  u16 flags_u16;
  u16 geom_off;
  u16 geom_count;
  u16 strip_offset;
  u8 padA[0xC];
};

/* Rs3dLoMeshImage: Rs3dLoMeshHdr followed by its sub-mesh array
 * (mesh_vertex_slot_alloc walks submeshes at hdr+0x22). */
struct Rs3dLoMeshImage {
  struct Rs3dLoMeshHdr hdr;
  struct Rs3dLoSubMesh submeshes[1];
};
typedef struct Rs3dLoMeshImage Rs3dLoMeshImage;


struct Rs3dLoSubRec {
    u8 pad0[0xA];
    s16 pos_x;
    s16 pos_y;
    s16 pos_z;
    s16 rot_x;
    s16 rot_y;
    s16 rot_z;
};

struct Rs3dLoVec3u {
    u32 x;
    u32 y;
    u32 z;
};

struct Rs3dLoTargetObj {
    u32 next;
    u8 pad4[0xC];
    u8 init_triple_u8[0x74];
    Rs3dLoStickyLockElem elems[4];
    u8 pad134[0x4];
    u32 target_thing;
    f32 alpha_mid;
    f32 lock_t;
    Rs3dLoVec3u pos;
    u8 mode_code_u8;
};

struct Rs3dLoTargetSub {
    u8 pad0[0x70];
    Rs3dLoVec3u target_pos;
};

struct Rs3dLoTaskObj {
    s32 id;
    u32 flags;
};



struct Rs3dLoMuzzleQuadPlaceCfg {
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


struct Rs3dLoTblRow {
    u8 val;
    u8 pad1[3];
    f32 scale_y;
    f32 z_offset;
    f32 rot_speed;
    u8 flags;
    u8 pad11[3];
};

struct Rs3dLoHobLookupSlot {
    u16 next;
    u16 pad2;
    u32 ctx;
    s32 hob_ptr;
};

struct Rs3dLoHmtLookupSlot {
    u16 next;
    u16 pad2;
    u32 ctx;
    s32 hob_ptr;
};


struct Rs3dLoTexEventLayerCtx {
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
    Rs3dLoRadialWheelSlot caption_slot;
    Rs3dLoRadialWheelSlot dir_slots[8];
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
    Rs3dLoTexLayerQuadRec bg_quads[2];
    F5Vec3f quad35C[4];
    F5Vec3f quad38C[4];
    f32 stick_x;
    f32 stick_y;
};


struct Rs3dLoTexDescReq {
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

struct Rs3dLoTexEntry {
    u32 desc_flags;
    u32 desc_attrs;
    s16 tex_id;
    u16 pad_a;
};

struct Rs3dLoTexHdr {
    u32 flags;
    char name[0x3C];
};

struct Rs3dLoTexMatEntry {
    u16 pad0;
    u16 inst_idx;
};

struct Rs3dLoTexMatRow {
    s16 tex_flags;
    u16 mat_id;
};


struct Rs3dLoTexRecCtx {
    u8 tile_w[0x10];
    u8 tile_h[0x10];
    u8 cols;
    u8 rows;
    u8 total_tiles;
    u8 _pad23;
    s32 tex_base;
    s16 tile_ids[0x100];
    Rs3dLoSpriteRec spr;
    Rs3dLoLightRec lights[3];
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

struct Rs3dLoTexRec {
    s32 flags;
    u8 pad0[0x16 - 4];
    u16 comp_size;
    u8 pad1[0x22 - 0x18];
    u16 entry_idx;
};

struct Rs3dLoTexmatResHeader {
    s32 flags;
    u8 pad4[4];
    u16 w;
    u16 h;
    u8 padC[4];
    u8 data;
};

struct Rs3dLoTexRes {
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


struct Rs3dLoTex {
    u32 pixels;
    u8 pad4[0x24];
    s16 width;
    s16 height;
    u8 pad2C[4];
    u32 flags_u32;
};






struct Rs3dLoTileArg {
  u32 pad0;
  u16 flags_u16;
  u8 cell_key;
  u8 vert_idx;
};

struct Rs3dLoTileCtx {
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

struct Rs3dLoShadowCastTriEntry {
    u16 v0;
    u16 v1;
    u16 n;
    u16 pad;
};

struct Rs3dLoTileReleaseEntry {
    u32 pad0;
    u32 chained_idx;
    u8 pad1[0x44 - 8];
};

struct Rs3dLoTileMeta {
    u32 offset;
    u16 words;
    u16 pad6;
};

struct Rs3dLoTint3 {
  s8 a;
  s8 b;
  s8 c;
};

struct Rs3dLoTintCtx {
    u32 sub;
    f32 x;
    f32 y;
    f32 z;
};

struct Rs3dLoTintSub {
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


struct Rs3dLoTrailAnimObj {
  f32 length;
  f32 trail_flt;
  f32 end_width;
  u32 pos_b;
  u32 sub18_ptr;
  u8 flicker_enable;
  u8 pad15[3];
  Rs3dLoTrailAllocSub alloc_sub;
};

struct Rs3dLoTri {
    u16 idx[3];
};


struct Rs3dLoOrbitEmitVecPad {
  union 
  {
    F5Vec3f f;
    u32 w[3];
  } v;
  u8 padC[0x34];
};

struct Rs3dLoClimbMarkerVecPad {
    f32 x;
    f32 y;
    f32 z;
    f32 padC[13];
};

struct Rs3dLoVert {
    s16 x;
    s16 pad2;
    s16 z;
    s16 pad6;
};


struct Rs3dLoVisBuf {
  u8 bits[0x240];
  u8 out[0x120];
  u16 zero_dcache_u16;
  u16 sec_vis_stamps[0x900];
  u16 cur_sec_word;
};

struct Rs3dLoWalkCtx {
    u8 pad0[0x38];
    u16 flags_u16;
};

struct Rs3dLoDescendantWalkObj {
    u8 pad0[0x18];
    u32 arr[4];
};

struct Rs3dLoWorldBuf0 {
 int dummy; 
};

struct Rs3dLoWorldCtx {
  u8 pad00[0x74];
  u32 camOut;
  u8 pad78[0x34];
  u32 dbgBuf;
  u8 padB0[0x10];
  u32 extraObjs;
};




struct Rs3dLoWorldParamsCtx {
    u32 hdr;
    u32 verts;
    u32 normals;
    u32 surfaces;
    u32 world_buf0_ptr;
    u32 portals;
};

struct Rs3dLoWorldParamsHdr {
#ifdef PC_PORT
    u8 pad_0[0x8]; u16 surface_count; u16 surface_count_hi;
#else
    u8 pad_0[0xA]; u16 surface_count;
#endif
    u8 pad_1[0x4]; u16 wrld_count_10; u16 wrld_count_12; u16 sector_count;
    u8 pad_2[0x2]; u16 model_count; u16 wrld_count_1a; u16 head_attach_count; u16 thing_count;
    u16 wrld_count_20; u16 wrld_count_22; u16 thing_scan_start;
    u8 pad_3[0x2]; u16 ai_class_count; u16 wrld_count_2a; u16 sound_class_count; u16 wrld_count_2e;
    u8 pad_4[0x4]; u16 sprite_count;
    u8 pad_5[0x2]; u16 wrld_count_38;
};

struct Rs3dLoWorldStruct {
    union { u32 p; u16 h[2]; } world_buf0_ptr;
    union { u32 p; u16 h[2]; } world_buf1_ptr;
    union { u32 p; u16 h[2]; } world_buf2_ptr;
    union { u32 p; u16 h[2]; } world_buf3_ptr;
    s32 ktrk_table; s32 things; s32 cog_nodes; s32 cog_offsets;
    u8 pad_20[0x20];
    u16 record_count; u16 cell_count; u16 wrld_count_a; u16 wrld_count_b;
    u16 mesh_idx_count; u16 wrld_count_c; u16 thing_count; u16 wrld_count_d;
    u16 wrld_count_e; u16 thing_scan_start; u16 wrld_count_h; u16 cog_count;
    u16 aiclass_count; u16 wrld_count_f; u16 head_attach_count; u16 sndclass_count;
    u16 wrld_count_g; u16 sprite_count;
    u8 pad_64[0x8];
    s32 paged_cache; s32 kmap_table; s32 entry_record_ctx; s32 atlas_ctx;
    s32 audio_ctx; s32 lighting_pool; s32 sized_ctx; s32 sndc_table;
    s32 inv_menu_ctx; s32 snde_table; s32 tile_ctx; s32 mesh_ctx;
    s32 swap_entry_table; s32 template_master; s32 hud_ctx; s32 cog_remap;
    s32 screen_tint_state; s32 alloc_and_zero_thing_slot_table_block_40c_sw; s32 color_ramp; s32 gate_table;
    s32 vthg_table; s32 level_shadow_ctx; s32 scene_record_pool; s32 sticky_lock_ctx;
    s32 weapon_muzzle_disc; s32 particle_pool; s32 pickup_desc; s32 table16_recs;
    s32 alloc_world_dc_block124_when_mode_is_15_swor; s32 particle_lut; s32 stream_track_table;
};


struct Rs3dLoAnimTaskWorldCtx {
    u8 pad0[0x1B94];
    u32 mesg;
    u8 pad1B98[0x14C];
    u32 bits1CE4[2];
    u32 bits1CEC[2];
    f32 anim_time[64];
    f32 anim_speed[64];
    s8 cur_frame[64];
    F5Ptr32 anim_tasks[64]; /* HANDLE of Rs3dLoTexAtlasAnimNode* */
};

struct Rs3dLoTileWindowWorldCtx {
    u8 pad0[0xF41];
    u8 bytes_total_u8;
};

struct Rs3dLoWorldGlowTable {
 s16 count; u8 pad2[2]; WorldGlowEntry entries[1]; 
};


struct Rs3dLoHudSlotBarWorld {
    u8 pad0[0x35C];
    u32 msg_slots;
    u8 pad360[0x3C];
    f32 hud_flash_timer;
    s32 hud_flash_state;
    u8 pad3A4[0x144];
    Rs3dLoHudSlotBar bar_slots[16];
    u8 pad768[0xA0];
    s8 cur_row;
    u8 pad809[0x13];
    f32 row_scroll_off[4];
    f32 health_scale;
    u8 pad830[0x14];
    s8 mode_idx;
};

struct Rs3dLoActorGateWorld {
    u8 pad0[0x1A0];
    s32 id_s32;
    u8 pad1A4[0x1C0];
    s32 pickup_inst;
};

struct Rs3dLoHudMsgWorld {
  f32 alpha_scale;
};


struct Rs3dLoWorldTbl {
    u8 pad0[0x18];
    s16 flags[0x1A0];
    s32 vals[1];
};

struct Rs3dLoWpBoundsS16 {
  s16 min_x;
  s16 min_y;
  s16 min_z;
  s16 max_x;
  s16 max_y;
  s16 max_z;
};





struct Rs3dLoWpMaskClearCtx {
 u8 pad0[0x1274]; u32 mask_words[16]; u8 pad1[0x12BA - 0x1274 - 64]; u16 count; 
};


struct Rs3dLoParticleSysWpEntry {
    s32 flags_word;
    s32 color_dims_word;
    u16 tex_idx;
    u16 extra_word;
};

struct Rs3dLoMeshPolyWpEntry {
    u8 pad0[8];
    u16 poly_cnt_word;
    u16 reserved;
};




struct Rs3dLoWpStream {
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




struct Rs3dLoAnimWeightPad {
  f32 v[4];
  u8 pad10[0x30];
};



/* wave19_w3: zero-size array views (SithThingOrient trick, offset-proven vs deleted dup bodies):
 * AtlasBitsView.bits at AtlasCtx+0x1CEC == dup Rs3dLoArg0_8c78.f1CEC (anim_frame_pump TOK trigger);
 * Entry228View.items at WorldGlowCtx+0x228 == dup Rs3dLoArg0_EntryLightBlendUpdate.f228 (entry_light TOK trigger). */
struct Rs3dLoAtlasBitsView {
    u8 pre_bits_pad[0x1CEC];
    u32 bits[0];
};

struct Rs3dLoWorldGlowItemsView {
    u8 pre_items_pad[0x228];
    Rs3dLoArgItem items[0];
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
