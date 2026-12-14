/* MATCHING TIER-1 GROUP TU (10 fns): dispatch_expired_timer_callbacks + delayed_timer_queue_init + enqueue_delayed_record + gate_tick_clamp_calc + free_delayed_record_to_pool + delayed_timer_free_stack_reset + insert_record_sorted_by_key_into_head_list + alloc_delayed_record_from_pool + sithItem_PlayerCollisionHandler + set_thing_life3000_if_seq_matches_else_destroy
   union 0x4108a860..0x4108adf8 (1432 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "sith_types.h"

/* --- member 0 (head): dispatch_expired_timer_callbacks --- */


extern TimerTblEntry delayed_timer_callback_entries[5];
extern f32 gate_thresh_f;
extern F5Ptr32 sithEvent_pFirstQueuedEvent;
extern TimerRecord g_delayed_timer_record_pool[];
extern u8 delayed_record_free_stack_indexes[];
extern u8 g_delayed_timer_free_top;

extern void mem_zero_dcache();

extern void delayed_timer_free_stack_reset();
extern void c_memcpy(void *dst, void *src, s32 n);
extern void insert_record_sorted_by_key_into_head_list();
extern TimerRecord * alloc_delayed_record_from_pool();
extern s32 sithThing_DestroyThing();
extern s32 sithTime_curFrame;

void dispatch_expired_timer_callbacks(void) {
    u32 i;
    TimerRecord *node;
    for (i = 1; i < 5; i++) {
        if (delayed_timer_callback_entries[i].enabled == 1) {
            if ((gate_thresh_f - (f32)delayed_timer_callback_entries[i].last_t) > (f32)delayed_timer_callback_entries[i].period) {
                if (((s32 (*)(u32, s32))delayed_timer_callback_entries[i].cb)((u32)(gate_thresh_f - (f32)delayed_timer_callback_entries[i].last_t), 0) != 0) {
                    delayed_timer_callback_entries[i].last_t = (u32)gate_thresh_f;
                }
            }
        }
    }
    while ((node = (TimerRecord *)sithEvent_pFirstQueuedEvent) != 0 && (f32)node->period < gate_thresh_f) {
        s32 slot;
        TimerRecord *next = F5_PTR(struct TimerRecord, node->next);
        i = node->last_t;
        sithEvent_pFirstQueuedEvent = (F5Ptr32)(u32)next;
        ((s32 (*)(u32, s32, s32))(u32)delayed_timer_callback_entries[i].cb)(0, (s32)node->c_memcpy_u8, (s32)next);
        slot = node - g_delayed_timer_record_pool;
        mem_zero_dcache(node, 0x1C);
        delayed_record_free_stack_indexes[g_delayed_timer_free_top++] = slot;
    }
}
/* --- member 1: delayed_timer_queue_init --- */

void delayed_timer_queue_init(void) {
    mem_zero_dcache(((s32 *)delayed_timer_callback_entries), 0x64);
    mem_zero_dcache(((s32 *)g_delayed_timer_record_pool), 0x700);
    delayed_timer_free_stack_reset();
    sithEvent_pFirstQueuedEvent = 0;
}

/* --- member 2: enqueue_delayed_record --- */
/* @rodata_f32 0x4f000000=kDelayedTimer_EnqueueUintToFloatBias */
/* @rodata_f64 0x41f0000000000000=kRodata_enqueue_delayed_record_two32_f64 */

s32 enqueue_delayed_record(s32 payloadIdArg, void *payload16PtrArg, u32 delayMsArg) {
    void *queuedRecPtr;
    queuedRecPtr = alloc_delayed_record_from_pool();
    if (queuedRecPtr != NULL) {
        (*(u32 *)(queuedRecPtr)) = (u32) (gate_thresh_f + (f32) (f64) delayMsArg);
        (((TimerRecord *)queuedRecPtr)->last_t) = payloadIdArg;
        c_memcpy((s8 *)&((TimerRecord *)queuedRecPtr)->c_memcpy_u8, payload16PtrArg, 0x10);
        insert_record_sorted_by_key_into_head_list(queuedRecPtr);
        return 1;
    }
    return 0;
}
/* --- member 3: gate_tick_clamp_calc --- */
/* @rodata_f32 0x4f000000=kDelayedTimer_GateTickUintToFloatBias */


void gate_tick_clamp_calc(s32 gateSlotIndex, s32 gateFieldF8Value, s32 gateFieldF0Value, s32 gateFieldFcValue) {
    delayed_timer_callback_entries[gateSlotIndex].cb = gateFieldF8Value;
    delayed_timer_callback_entries[gateSlotIndex].last_t = (u32)gate_thresh_f;
    delayed_timer_callback_entries[gateSlotIndex].user_arg = 0;
    delayed_timer_callback_entries[gateSlotIndex].period = gateFieldF0Value;
    delayed_timer_callback_entries[gateSlotIndex].enabled = gateFieldFcValue;
}
/* --- member 4: free_delayed_record_to_pool --- */


void free_delayed_record_to_pool(TimerRecord *pRec) {
    s32 recIndex = pRec - g_delayed_timer_record_pool;
    mem_zero_dcache(pRec, 0x1C);
    delayed_record_free_stack_indexes[g_delayed_timer_free_top++] = recIndex;
}

/* --- member 5: delayed_timer_free_stack_reset --- */
void delayed_timer_free_stack_reset(void)
{
  s32 i = 0x40;
  u8 *p = delayed_record_free_stack_indexes;
  do
  {
    s32 next = i - 1;
    *p = (u8) next;
    i = next;
    p++;
  }
  while (i >= 0);
  g_delayed_timer_free_top = 0x40;
}

/* --- member 6: insert_record_sorted_by_key_into_head_list --- */

void insert_record_sorted_by_key_into_head_list(TimerRecord *pRecordToInsert) {
    TimerRecord *pListWalkRec = (TimerRecord *)sithEvent_pFirstQueuedEvent;
    TimerRecord *pListPrevRec = NULL;
    u32 key = pRecordToInsert->period;
    while (pListWalkRec != NULL && key >= pListWalkRec->period) {
        pListPrevRec = pListWalkRec;
        pListWalkRec = F5_PTR(TimerRecord, pListWalkRec->next);
    }
    if (pListPrevRec == NULL) {
        sithEvent_pFirstQueuedEvent = (F5Ptr32)(u32)pRecordToInsert;
    } else {
        pListPrevRec->next = (u32)pRecordToInsert;
    }
    pRecordToInsert->next = (u32)pListWalkRec;
}

/* --- member 7: alloc_delayed_record_from_pool --- */


TimerRecord *alloc_delayed_record_from_pool(void) {
    if (g_delayed_timer_free_top == 0) {
        return 0;
    }
    return &g_delayed_timer_record_pool[delayed_record_free_stack_indexes[--g_delayed_timer_free_top]];
}
/* --- member 8: sithItem_PlayerCollisionHandler --- */

s32 sithItem_PlayerCollisionHandler(void) {
    return 0;
}

/* --- member 9: set_thing_life3000_if_seq_matches_else_destroy --- */

void set_thing_life3000_if_seq_matches_else_destroy(void *pThing) {
    if (((((SithThing *)pThing)->last_update_frame) + 1) == sithTime_curFrame) {
        (((SithThing *)pThing)->msecLifeLeft) = 0xBB8;
        return;
    }
    sithThing_DestroyThing(pThing, pThing);
}