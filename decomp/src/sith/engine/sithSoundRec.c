/* MATCHING TIER-1 GROUP TU (12 fns): sithSoundClass_PlayModeFirst + sithSoundClass_PlayMode + sithSoundClass_PlayModeRandom + sithSoundClass_PlayModeFirstEx + sithSoundClass_PlayModeRandomEx + sithSoundClass_PlayVoiceModeRandom + sithSoundClass_FadeModeVolume + sithSoundClass_SetModePitch + sithSoundClass_StopMode + sithSoundClass_IsModeFadingVol + sithSoundClass_GetModeEntry + sithSoundClass_PlayModeEntry
   union 0x41086b20..0x41087424 (2308 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_world_types.h"
#include "sith_types.h"
#include "f5_ovl_types.h"

/* --- member 0 (head): sithSoundClass_PlayModeFirst --- */


extern u32 sithSoundClass_GetModeEntry();
extern s32 sithSoundClass_PlayModeEntry(SithThing *pActor, s32 playModeWord, SithSoundPlayRec *pSndRec, f32 volumeFloat, s32 sndIdxWord);

extern s32 rand_next(void);
extern s32 sithVoice_PlayThingVoice(void *, u16, f32);
extern u32 sound_variant_random_no_idx_value;
extern void sithSoundMixer_FadeVolumeThing(s32, u16, f32, f32);
extern void sithSoundMixer_SetPitchThing(s32 owner_id, u16 packed_key, f32 val);
extern s32 sithSoundMixer_IsThingFadingVol(void *, u16);
extern u32 world_ptr;
extern s32 sithAIAwareness_CreateEvent(s32, void *, s32, f32, void *);
extern s32 sithSoundMixer_PlaySoundPos(u16, void *, s32, f32, f32, f32, u8);
extern s32 sithSoundMixer_PlaySoundThing(u16, void *, f32, f32, f32, u8);
extern F5_PTR_CELL(F5_PTR_CELL(SithThing)) cur_actor_ptr;

s32 sithSoundClass_PlayModeFirst(void *soundOwnerPtrWord, u32 soundSlotIndex) {
    SndTbl *tbl;

    if (soundOwnerPtrWord == NULL) {
        return -1;
    }
    tbl = F5_PTR_LOAD(((s8 *)&((SithThing *)soundOwnerPtrWord)->count_s32), SndTbl);
    if (tbl == NULL || soundSlotIndex >= 0x8DU) {
        return -1;
    }
    if (tbl->a[soundSlotIndex] != 0xFFFF) {
        return sithSoundClass_PlayModeEntry(soundOwnerPtrWord, soundSlotIndex, sithSoundClass_GetModeEntry(tbl, soundSlotIndex), 1.0f, 0);
    }
    return -1;
}
/* --- member 1: sithSoundClass_PlayMode --- */


s32 sithSoundClass_PlayMode(void *thingPtr, u32 soundMode, f32 fraction) {
    SndTbl *tbl;
    SithSoundPlayRec *rec;
    u32 idx;

    if (thingPtr == NULL) {
        return -1;
    }
    tbl = F5_PTR_LOAD(((s8 *)&((SithThing *)thingPtr)->count_s32), SndTbl);
    if (tbl == NULL || soundMode >= 0x8DU) {
        return -1;
    }
    if (tbl->a[soundMode] == 0xFFFF) {
        return -1;
    }
    rec = sithSoundClass_GetModeEntry(tbl, soundMode);
    idx = (u32)(fraction * (f32)rec->f6_idx);
    if (idx > (u32)(rec->f6_idx - 1)) {
        idx = rec->f6_idx - 1;
    }
    return sithSoundClass_PlayModeEntry(thingPtr, soundMode, rec, 1.0f, idx);
}
/* --- member 2: sithSoundClass_PlayModeRandom --- */


s32 sithSoundClass_PlayModeRandom(void *soundOwnerPtr, u32 soundRecIdxArg) {
    SndTbl *tbl;
    u8 *rec;

    if (soundOwnerPtr == NULL) {
        return -1;
    }
    tbl = F5_PTR_LOAD(((s8 *)&((SithThing *)soundOwnerPtr)->count_s32), SndTbl);
    if (tbl == NULL || soundRecIdxArg >= 0x8DU) {
        return -1;
    }
    if (tbl->a[soundRecIdxArg] == 0xFFFF) {
        return -1;
    }
    rec = sithSoundClass_GetModeEntry(tbl, soundRecIdxArg);
    return sithSoundClass_PlayModeEntry(soundOwnerPtr, soundRecIdxArg, rec, 1.0f, (s32)((s16)(rand_next() >> 4)) % (s32)rec[1]);
}
/* --- member 3: sithSoundClass_PlayModeFirstEx --- */

s32 sithSoundClass_PlayModeFirstEx(void *actorPtr, u32 sndIndexWord, f32 volumeFloat) {
 SndTbl *p;
 if (actorPtr == NULL) {
     return -1;
 }
 p = F5_PTR_LOAD(((s8 *)&((SithThing *)actorPtr)->count_s32), SndTbl);
 if (p == NULL || sndIndexWord >= 0x8DU) {
     return -1;
 }
 if (p->a[sndIndexWord] == 0xFFFF) {
     return -1;
 }
 return sithSoundClass_PlayModeEntry(actorPtr, sndIndexWord, sithSoundClass_GetModeEntry((u8*)p, sndIndexWord), volumeFloat, 0);
}
/* --- member 4: sithSoundClass_PlayModeRandomEx --- */


s32 sithSoundClass_PlayModeRandomEx(void *pThingSoundOwner, u32 soundModeIndex) {
    SndTbl *pSoundTable;
    SithSoundPlayRec *pSoundModeRec;

    if (pThingSoundOwner == NULL) {
        return -1;
    }
    pSoundTable = F5_PTR_LOAD(((s8 *)&((SithThing *)pThingSoundOwner)->count_s32), SndTbl);
    if (pSoundTable == NULL || soundModeIndex >= 0x8DU) {
        return -1;
    }
    if (pSoundTable->a[soundModeIndex] == 0xFFFF) {
        return -1;
    }
    pSoundModeRec = sithSoundClass_GetModeEntry(pSoundTable, soundModeIndex);
    return sithVoice_PlayThingVoice(pThingSoundOwner, pSoundModeRec->sound_ids[(s32)((s16)(rand_next() >> 4)) % (s32)pSoundModeRec->f6_idx], (f32)pSoundModeRec->store_handle_u16 * 0.004f);
}
/* --- member 5: sithSoundClass_PlayVoiceModeRandom --- */


s32 sithSoundClass_PlayVoiceModeRandom(void *thingPtr, u32 soundMode) {
    SndTbl *tbl;
    SithSoundPlayRec *rec;
    u32 idx;

    if (thingPtr == NULL) {
        return -1;
    }
    tbl = F5_PTR_LOAD(((s8 *)&((SithThing *)thingPtr)->count_s32), SndTbl);
    if (tbl == NULL || soundMode >= 0x8DU) {
        return -1;
    }
    if (tbl->a[soundMode] == 0xFFFF) {
        return -1;
    }
    rec = sithSoundClass_GetModeEntry(tbl, soundMode);
    idx = (s32)((s16)(rand_next() >> 4)) % (s32)rec->f6_idx;
    if (idx == sound_variant_random_no_idx_value) {
        idx = ((idx + 1) < rec->f6_idx) ? (idx + 1) : 0;
    }
    sound_variant_random_no_idx_value = idx;
    return sithVoice_PlayThingVoice(thingPtr, rec->sound_ids[idx], (f32)rec->store_handle_u16 * 0.004f);
}
/* --- member 6: sithSoundClass_FadeModeVolume --- */


void sithSoundClass_FadeModeVolume(s32 soundOwnerAddr, s32 soundRecIdxArg, f32 volStepFloat) {
    SndTbl *tbl;
    SithSoundPlayRec *rec;
    s32 i;
    u16 *items;

    if (soundOwnerAddr != 0) {
        tbl = F5_PTR_LOAD(&F5_PTR(SithThing, soundOwnerAddr)->count_s32, SndTbl);
        if ((tbl == 0 || (u32)soundRecIdxArg >= 0x8DU) == 0 && tbl->a[soundRecIdxArg] != 0xFFFF) {
            rec = sithSoundClass_GetModeEntry(tbl, soundRecIdxArg);
            items = rec->sound_ids;
            for (i = 0; i < rec->f6_idx; i++) {
                sithSoundMixer_FadeVolumeThing(soundOwnerAddr, items[i], volStepFloat, 0.02f);
            }
        }
    }
}
/* --- member 7: sithSoundClass_SetModePitch --- */


void sithSoundClass_SetModePitch(s32 soundOwnerAddr, u32 soundRecIdxArg, f32 pitchFloatArg)
{
  SndTbl *tbl;
  void *rec;
  s32 i;
  u16 *p;

  if (soundOwnerAddr == 0)
  {
    return;
  }
  tbl = F5_PTR_LOAD(&F5_PTR(SithThing, soundOwnerAddr)->count_s32, SndTbl);
  if (tbl == 0 || soundRecIdxArg >= 0x8DU)
  {
    return;
  }
  if (tbl->a[soundRecIdxArg] == 0xFFFF)
  {
    return;
  }
  rec = sithSoundClass_GetModeEntry(tbl, soundRecIdxArg);
  p = ((SithSoundPlayRec *)rec)->sound_ids;
  for (i = 0; i < ((SithSoundPlayRec *)rec)->f6_idx; i++)
  {
    sithSoundMixer_SetPitchThing(soundOwnerAddr, p[i], pitchFloatArg);
  }
}
/* --- member 8: sithSoundClass_StopMode --- */


void sithSoundClass_StopMode(s32 soundOwnerAddr, u32 soundRecIdxArg) {
    SndTbl *tbl;
    void *rec;
    s32 i;
    u16 *p;

    if (soundOwnerAddr == 0) {
        return;
    }
    tbl = F5_PTR_LOAD(&F5_PTR(SithThing, soundOwnerAddr)->count_s32, SndTbl);
    if (tbl == 0 || soundRecIdxArg >= 0x8DU) {
        return;
    }
    if (tbl->a[soundRecIdxArg] == 0xFFFF) {
        return;
    }
    rec = sithSoundClass_GetModeEntry(tbl, soundRecIdxArg);
    p = ((SithSoundPlayRec *)rec)->sound_ids;
    for (i = 0; i < ((SithSoundPlayRec *)rec)->f6_idx; i++) {
        sithSoundMixer_FadeVolumeThing(soundOwnerAddr, p[i], 0.0f, 0.02f);
    }
}
/* --- member 9: sithSoundClass_IsModeFadingVol --- */


s32 sithSoundClass_IsModeFadingVol(void *soundOwnerPtrWord, u32 soundSlotIndex) {
    SndTbl *tbl;

    if (soundOwnerPtrWord == NULL) {
        return 0;
    }
    tbl = F5_PTR_LOAD(((s8 *)&((SithThing *)soundOwnerPtrWord)->count_s32), SndTbl);
    if (tbl == NULL || soundSlotIndex >= 0x8DU) {
        return 0;
    }
    if (tbl->a[soundSlotIndex] == 0xFFFF) {
        return 0;
    }
    return sithSoundMixer_IsThingFadingVol(soundOwnerPtrWord, F5_PTR(SithSoundPlayRec, sithSoundClass_GetModeEntry(tbl, soundSlotIndex))->sound_ids[0]);
}
/* --- member 10: sithSoundClass_GetModeEntry --- */

u32 sithSoundClass_GetModeEntry(u16 *table_ptr,int rec_idx)

{
  u16 *entry = &table_ptr[rec_idx];
  return ((WorldCtx *)world_ptr)->sound_entries + (u32)*entry * 2;
}

/* --- member 11: sithSoundClass_PlayModeEntry --- */


s32 sithSoundClass_PlayModeEntry(SithThing *pActor, s32 playModeWord, SithSoundPlayRec *pSndRec, f32 volumeFloat, s32 sndIdxWord) {
    u16 *halfPtr;
    f32 minDurationFloat;
    f32 durationFloat;
    s32 bEmitAlert;
    u8 soundFlagsByte;

    halfPtr = pSndRec->sound_ids;
    if (halfPtr[sndIdxWord] == 0) {
        return -1;
    }
    volumeFloat *= (f32)pSndRec->store_handle_u16 * 0.004f;
    minDurationFloat = (f32)pSndRec->min_duration_float * 0.0625f;
    soundFlagsByte = pSndRec->sound_flags_byte;
    durationFloat = (f32)pSndRec->duration_float * 0.0625f;
    if (soundFlagsByte & 2) {
        return sithSoundMixer_PlaySoundPos(pSndRec->sound_ids[0], ((u8 *)&pActor->pos), pActor->inSector.sectorIndex, volumeFloat, minDurationFloat, durationFloat, soundFlagsByte);
    }
    bEmitAlert = 0;
    if (pActor == F5_PTR_LOAD(F5_PTR_GET(cur_actor_ptr, F5_PTR_CELL(SithThing)), SithThing)) {
        switch (playModeWord) {
        case SITHSOUNDCLASS_LWALKHARD:
        case SITHSOUNDCLASS_RWALKHARD:
        case SITHSOUNDCLASS_LWALKMETAL:
        case SITHSOUNDCLASS_RWALKMETAL:
        case SITHSOUNDCLASS_LWALKWATER:
        case SITHSOUNDCLASS_RWALKWATER:
        case SITHSOUNDCLASS_LWALKPUDDLE:
        case SITHSOUNDCLASS_RWALKPUDDLE:
        case SITHSOUNDCLASS_LWALKEARTH:
        case SITHSOUNDCLASS_RWALKEARTH:
        case SITHSOUNDCLASS_LWALKSNOW:
        case SITHSOUNDCLASS_RWALKSNOW:
        case SITHSOUNDCLASS_LWALKWOOD:
        case SITHSOUNDCLASS_RWALKWOOD:
        case SITHSOUNDCLASS_LWALKHARDECHO:
        case SITHSOUNDCLASS_RWALKHARDECHO:
        case SITHSOUNDCLASS_LWALKWOODECHO:
        case SITHSOUNDCLASS_RWALKWOODECHO:
        case SITHSOUNDCLASS_LWALKEARTHECHO:
        case SITHSOUNDCLASS_RWALKEARTHECHO:
        case SITHSOUNDCLASS_LWALKAET:
        case SITHSOUNDCLASS_RWALKAET:
        case SITHSOUNDCLASS_HURTIMPACT:
        case SITHSOUNDCLASS_HURTENERGY:
        case SITHSOUNDCLASS_HURTFIRE:
            break;
        default:
        case SITHSOUNDCLASS_LRUNHARD:
        case SITHSOUNDCLASS_RRUNHARD:
        case SITHSOUNDCLASS_LRUNMETAL:
        case SITHSOUNDCLASS_RRUNMETAL:
        case SITHSOUNDCLASS_LRUNWATER:
        case SITHSOUNDCLASS_RRUNWATER:
        case SITHSOUNDCLASS_LRUNPUDDLE:
        case SITHSOUNDCLASS_RRUNPUDDLE:
        case SITHSOUNDCLASS_LRUNEARTH:
        case SITHSOUNDCLASS_RRUNEARTH:
        case SITHSOUNDCLASS_LRUNSNOW:
        case SITHSOUNDCLASS_RRUNSNOW:
        case SITHSOUNDCLASS_LRUNWOOD:
        case SITHSOUNDCLASS_RRUNWOOD:
        case SITHSOUNDCLASS_LRUNHARDECHO:
        case SITHSOUNDCLASS_RRUNHARDECHO:
        case SITHSOUNDCLASS_LRUNWOODECHO:
        case SITHSOUNDCLASS_RRUNWOODECHO:
        case SITHSOUNDCLASS_LRUNEARTHECHO:
        case SITHSOUNDCLASS_RRUNEARTHECHO:
        case SITHSOUNDCLASS_LRUNAET:
        case SITHSOUNDCLASS_RRUNAET:
        case SITHSOUNDCLASS_ENTERWATER:
        case SITHSOUNDCLASS_ENTERWATERSLOW:
        case SITHSOUNDCLASS_EXITWATER:
        case SITHSOUNDCLASS_EXITWATERSLOW:
        case SITHSOUNDCLASS_LSWIMSURFACE:
        case SITHSOUNDCLASS_RSWIMSURFACE:
        case SITHSOUNDCLASS_TREADSURFACE:
        case SITHSOUNDCLASS_LSWIMUNDER:
        case SITHSOUNDCLASS_RSWIMUNDER:
        case SITHSOUNDCLASS_TREADUNDER:
        case SITHSOUNDCLASS_JUMP:
        case SITHSOUNDCLASS_JUMPMETAL:
        case SITHSOUNDCLASS_JUMPWATER:
        case SITHSOUNDCLASS_JUMPEARTH:
        case SITHSOUNDCLASS_JUMPSNOW:
        case SITHSOUNDCLASS_JUMPWOOD:
        case SITHSOUNDCLASS_JUMPHARDECHO:
        case SITHSOUNDCLASS_JUMPWOODECHO:
        case SITHSOUNDCLASS_JUMPEARTHECHO:
        case SITHSOUNDCLASS_JUMPAET:
        case SITHSOUNDCLASS_LANDHARD:
        case SITHSOUNDCLASS_LANDMETAL:
        case SITHSOUNDCLASS_LANDWATER:
        case SITHSOUNDCLASS_LANDPUDDLE:
        case SITHSOUNDCLASS_LANDEARTH:
        case SITHSOUNDCLASS_LANDSNOW:
        case SITHSOUNDCLASS_LANDWOOD:
        case SITHSOUNDCLASS_LANDHARDECHO:
        case SITHSOUNDCLASS_LANDWOODECHO:
        case SITHSOUNDCLASS_LANDEARTHECHO:
        case SITHSOUNDCLASS_LANDAET:
        case SITHSOUNDCLASS_LANDHURT:
        case SITHSOUNDCLASS_HITHARD:
        case SITHSOUNDCLASS_HITMETAL:
        case SITHSOUNDCLASS_HITEARTH:
        case SITHSOUNDCLASS_DEFLECTED:
        case SITHSOUNDCLASS_SCRAPEHARD:
        case SITHSOUNDCLASS_SCRAPEMETAL:
        case SITHSOUNDCLASS_SCRAPEEARTH:
        case SITHSOUNDCLASS_HITDAMAGED:
        case SITHSOUNDCLASS_FALLING:
        case SITHSOUNDCLASS_CORPSEHIT:
            bEmitAlert = 1;
            break;
        }
    }
    if (pActor->state_5 == SITH_MT_PATH) {
        bEmitAlert = 1;
    }
    if (bEmitAlert != 0) {
        sithAIAwareness_CreateEvent(pActor->inSector.sectorIndex, ((u8 *)&pActor->pos), 0, (f32)pSndRec->duration_float * 0.6f * 0.0625f, pActor);
    }
    return sithSoundMixer_PlaySoundThing(*halfPtr, pActor, volumeFloat, minDurationFloat, durationFloat, soundFlagsByte);
}