/* MATCHING TIER-1 GROUP TU (4 fns): clear_swim_bubble_stream_gate_byte + spawn_template3_thing_once_if_not_spawned + ensure_swim_bubble_stream_state + update_swim_bubble_stream
   union 0x41074910..0x41074b24 (532 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "sith_types.h"
#include "sith_world_types.h"

/* --- member 0 (head): clear_swim_bubble_stream_gate_byte --- */

extern u8 g_swim_bubble_stream_active;

extern void *sithThing_CreateFromTemplate();
extern u32 sithTemplate_MasterFileGetTemplateByIndex();
extern void mem_zero_dcache(void *, s32);
extern void update_swim_bubble_stream();
extern void heap_free();
extern f32 sithPhysics_GetThingHeight();
extern f32 frame_dt;
extern void *heap_alloc(s32, s32);

void clear_swim_bubble_stream_gate_byte(void)

{
  g_swim_bubble_stream_active = 0;
  return;
}

/* --- member 1: spawn_template3_thing_once_if_not_spawned --- */

void spawn_template3_thing_once_if_not_spawned(u32 arg_dst_obj_1,u32 staged_src_word)

{
  int buf_base_ptr;
  
  if (g_swim_bubble_stream_active == '\0') {
    buf_base_ptr = sithTemplate_MasterFileGetTemplateByIndex(3);
    sithThing_CreateFromTemplate(buf_base_ptr,arg_dst_obj_1,buf_base_ptr + 0x40,staged_src_word,0);
  }
  return;
}

/* --- member 2: ensure_swim_bubble_stream_state --- */
/* @rodata_f32 0xbf800000=kRodata_ensure_swim_bubble_stream_state_neg_one_f32,kRodata_ensure_swim_bubble_stream_state_neg_one_f32_b */
typedef struct SwimBubbleStreamState {
    s32 stream_age;
    f32 last_spawn_time;
    s32 spawn_count;
} SwimBubbleStreamState;

void ensure_swim_bubble_stream_state(SithThing *streamOwnerPtr) {
    SwimBubbleStreamState *s;
    if (streamOwnerPtr->pUserBlock == 0) {
        s = heap_alloc(0xC, 0);
        mem_zero_dcache(s, 0xC);
        streamOwnerPtr->pUserBlock = (u32)s;
        s->last_spawn_time = -1.0f;
        update_swim_bubble_stream(streamOwnerPtr);
        g_swim_bubble_stream_active = 1;
    } else {
        s = F5_PTR(SwimBubbleStreamState, streamOwnerPtr->pUserBlock);
        s->stream_age = 0;
        s->last_spawn_time = -1.0f;
        s->spawn_count = 0;
    }
}

/* --- member 3: update_swim_bubble_stream --- */
/* retail_fp_rodata constants (from retail ROM):
 *   f32 kRodata_update_swim_bubble_stream_0p05_f32 @ 0x410b9828 = 0.05f (0x3d4ccccd) [$at]
 *   f32 kRodata_update_swim_bubble_stream_0p18_f32 @ 0x410b982c = 0.18f (0x3e3851ec) [$at]
 *   f32 kRodata_update_swim_bubble_stream_12_f32 @ 0x410b9830 = 12.0f (0x41400000) [$at]
 *   f32 kRodata_update_swim_bubble_stream_2p2_f32 @ 0x410b9834 = 2.2f (0x400ccccd) [$at]
 */
/* @rodata_f32 0x3d4ccccd=kRodata_update_swim_bubble_stream_0p05_f32 0x3e3851ec=kRodata_update_swim_bubble_stream_0p18_f32 0x400ccccd=kRodata_update_swim_bubble_stream_2p2_f32 0x41400000=kRodata_update_swim_bubble_stream_12_f32 */


void update_swim_bubble_stream(SithThing *actorPtr) {
    F5Vec3fPadded bubblePos;
    f32 streamAge;
    s32 bubbleTemplate;
    s32 spawnCount;
    SithSwimBubbleState *streamState;
    streamState = actorPtr->pUserBlock;
    if (streamState != NULL) {
        spawnCount = streamState->bubble_pos_z;
        streamAge = streamState->stream_age + frame_dt;
        streamState->stream_age = streamAge;
        if ((spawnCount < 0xC) && ((streamAge - streamState->last_spawn_time) > 0.05f)) {
            streamState->last_spawn_time = streamAge;
            streamState->bubble_pos_z = (s32) (spawnCount + 1);
            bubbleTemplate = sithTemplate_MasterFileGetTemplateByIndex(2);
            bubblePos.x = actorPtr->pos.x;
            bubblePos.y = actorPtr->pos.y;
            bubblePos.z = actorPtr->pos.z;
            bubblePos.z = (bubblePos.z - sithPhysics_GetThingHeight(actorPtr)) + (((f32) streamState->bubble_pos_z * 0.18f) / 12.0f);
            sithThing_CreateFromTemplate(bubbleTemplate, ((f32 *)&bubblePos.x), bubbleTemplate + 0x40, actorPtr->inSector.sectorIndex, 0);
        }
        if (streamState->stream_age > 2.2f) {
            heap_free(actorPtr->pUserBlock);
            actorPtr->pUserBlock = NULL;
            g_swim_bubble_stream_active = 0;
        }
    }
}