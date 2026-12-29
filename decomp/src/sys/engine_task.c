/* MATCHING TIER-1 GROUP TU (16 fns): engine_task_alloc + engine_task_roster_and_id_counter_zero + engine_task_alloc_thunk + engine_task_start + validate_task_sentinel_magic_pair + queue_sync_acquire_gate + drive_sync_wait_result + drive_completion_release + packet_flag40_mark_and_queue_send + engine_task_destroy + engine_task_self + msgq_return_zero_stub + msgq_heap_init + blocking_acquire_wrapper + status_checked_acquire_wrapper + sync_release_pair_post
   union 0x40005ba0..0x40006048 (1192 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_main_ext_types.h"
#include "f5_main_types.h"
#include "types.h"

/* --- member 0 (head): engine_task_alloc --- */


extern s32 engine_task_id_counter;
extern F5Ptr32 engine_task_roster;

extern void * heap_alloc(u32, u16);
extern void mem_zero_dcache(void *ptr, s32 size);
extern void osCreateMesgQueue();
extern void osCreateThread(void *thread, s32 id, void *entry, void *arg, void *sp, s32 prio);

extern int osStartThread();
extern s32 osJamMesg();
extern s32 osRecvMesg();
extern s32 osSendMesg();
extern void osDestroyThread(void *);
extern void heap_free(void *);
extern u32 os_running_thread;

EngineTaskRec *engine_task_alloc(u16 msgCountU16, s32 stackSizeBytes, u8 priorityU8, void *entryFuncPtr) {
    u16 n_msgs;
    s32 stack_sz;
    s32 msg_bytes;
    s32 total_sz;
    EngineTaskRec *t;
    u32 *sent;

    n_msgs = (msgCountU16 + 1) & ~1;
    stack_sz = (stackSizeBytes + 7) & ~7;
    msg_bytes = n_msgs << 2;
    total_sz = (msg_bytes + 0x1F8) + stack_sz;
    t = heap_alloc((u32)total_sz, 0x80);
    mem_zero_dcache(t, total_sz);
    t->active = 1;
    engine_task_id_counter++;
    t->id = engine_task_id_counter;
    t->next = 0;
    t->entry = (F5Ptr32)(u32)entryFuncPtr;
    t->msg_cap = n_msgs;
    t->msgs = (F5Ptr32)(u32)((EngineTaskAllocImage *)t)->msgs_data;
    t->stack_top = (F5Ptr32)(u32)&((u8 *)t)[total_sz];
    sent = (u32 *)&((u8 *)F5_PTR(void, t->msgs))[msg_bytes];
    t->sentinel = (F5Ptr32)(u32)sent;
    t->self = (F5Ptr32)(u32)t;
    t->prio = priorityU8;
    t->stack_sz = stack_sz;
    ((EngineTaskSentinelPair *)sent)->magic0 = 0xDEADBEAFU;
    ((EngineTaskSentinelPair *)sent)->magic1 = 0xDEADBEAFU;
    if (n_msgs != 0) {
        osCreateMesgQueue(t->mq, F5_PTR(void, t->msgs), t->msg_cap);
    }
    osCreateThread(t->thread, t->id, F5_PTR(void, t->entry), &t->self, F5_PTR(void, t->stack_top), t->prio);
    if (engine_task_roster != 0) {
        EngineTaskRec *cur = (EngineTaskRec *)engine_task_roster;
        while (F5_PTR(struct EngineTaskRec, cur->next) != 0) {
            cur = F5_PTR(struct EngineTaskRec, cur->next);
        }
        cur->next = (F5Ptr32)(u32)t;
    } else {
        engine_task_roster = (F5Ptr32)(u32)t;
    }
    return t;
}

/* --- member 1: engine_task_roster_and_id_counter_zero --- */

void engine_task_roster_and_id_counter_zero(void)

{
  engine_task_id_counter = 0;
  engine_task_roster = 0;
  return;
}

/* --- member 2: engine_task_alloc_thunk --- */

#ifdef PC_PORT
/* Retail MIPS code relied on $v0 from engine_task_alloc surviving a void return
 * (10 callers consume the returned EngineTaskRec*); on x86-64 a void epilogue may
 * clobber %rax, so return the allocated task pointer explicitly. Also accept the
 * 4th arg as void * so 64-bit host function pointers are not truncated. */
EngineTaskRec *engine_task_alloc_thunk
               (u32 queue_count_arg,u32 data_size_arg,u8 alloc_flags,
               void *entry_cb)

{
  return engine_task_alloc((u16)(queue_count_arg & 0xffffU), (s32)data_size_arg, alloc_flags, entry_cb);
}
#else
void engine_task_alloc_thunk
               (u32 queue_count_arg,u32 data_size_arg,u8 alloc_flags,
               u32 entry_cb)

{
  engine_task_alloc(queue_count_arg & 0xffff,data_size_arg,alloc_flags,entry_cb);
  return;
}
#endif

/* --- member 3: engine_task_start --- */

void engine_task_start(EngineTaskRec *task)
{
  task->active = 2;
  osStartThread(task->thread);
  return;
}

/* --- member 4: validate_task_sentinel_magic_pair --- */

s32 validate_task_sentinel_magic_pair(void *taskCtlPtr) {
    void *sentinelPairPtr;
    s32 sentinelMagicWord;

    sentinelPairPtr = ((void *)((EngineTaskRec *)taskCtlPtr)->sentinel);
    sentinelMagicWord = (((EngineTaskSentinelPair *)sentinelPairPtr)->magic0);
    if ((sentinelMagicWord != 0xDEADBEAF) || (((EngineTaskSentinelPair *)sentinelPairPtr)->magic1 != sentinelMagicWord)) {
        return 0;
    }
    return 1;
}

/* --- member 5: queue_sync_acquire_gate --- */

s32 queue_sync_acquire_gate(SyncQueueGate *queueGatePtr) {
    if (osRecvMesg(&queueGatePtr->mq, &queueGatePtr->val, 0) == -1) {
        return 0;
    }
    return queueGatePtr->val;
}

/* --- member 6: drive_sync_wait_result --- */

u32 drive_sync_wait_result(SyncQueueGate *sync)
{
  osRecvMesg(&sync->mq, &sync->val, 1);
  return (u32)sync->val;
}

/* --- member 7: drive_completion_release --- */

s32 drive_completion_release(SyncQueueGate *srcGateObjPtr, SyncQueueGate *destGateObjPtr, EngineMsgPacket *msgObjPtr, u16 sendFlagsWord) {
    msgObjPtr->flags = 0;
    msgObjPtr->msg_ptr_u.ptr = (u32)&srcGateObjPtr->mq;
    msgObjPtr->prio = srcGateObjPtr->prio;
retry:
    if (osSendMesg(&destGateObjPtr->mq, msgObjPtr, 0) != -1) {
        return 1;
    }
    if (sendFlagsWord & 1) {
        goto retry;
    }
    return 0;
}

/* --- member 8: packet_flag40_mark_and_queue_send --- */

void packet_flag40_mark_and_queue_send(EngineMsgPacket *packet)
{
  packet->flags |= 0x40;
  osJamMesg(packet->msg_ptr_u.ptr, packet, 1);
  return;
}

/* --- member 9: engine_task_destroy --- */


void engine_task_destroy(EngineTaskRec *engineTaskPtr) {
    EngineTaskRec *cur = (EngineTaskRec *)engine_task_roster;
    s32 found = 0;
    EngineTaskRec *prev = 0;

    while (cur != 0) {
        if (cur == engineTaskPtr) {
            found = 1;
            break;
        }
        prev = cur;
        cur = F5_PTR(struct EngineTaskRec, cur->next);
    }
    if (found != 0) {
        osDestroyThread(cur->thread);
        if (cur == (EngineTaskRec *)engine_task_roster) {
            engine_task_roster = (F5Ptr32)(u32)cur->next;
        } else {
            prev->next = cur->next;
        }
        heap_free(cur);
    }
}

/* --- member 10: engine_task_self --- */


EngineTaskRec *engine_task_self(void) {
    EngineTaskRec *t = (EngineTaskRec *)engine_task_roster;
    while (t != 0) {
        if ((void *)t->thread == (void *)F5_RUNNING_THREAD()) {
            return t;
        }
        t = F5_PTR(struct EngineTaskRec, t->next);
    }
    return 0;
}

/* --- member 11: msgq_return_zero_stub --- */

s32 msgq_return_zero_stub(void) {
    return 0;
}

/* --- member 12: msgq_heap_init --- */

int msgq_heap_init(int scalar_arg_1)

{
  int call_ret_1;
  
  call_ret_1 = heap_alloc(scalar_arg_1 * 4 + 0x1c,0);
  osCreateMesgQueue(call_ret_1,call_ret_1 + 0x1c,scalar_arg_1);
  return call_ret_1;
}

/* --- member 13: blocking_acquire_wrapper --- */

u32 blocking_acquire_wrapper(SyncMsgBox *sync)
{
  osRecvMesg(&sync->mq, &sync->val, 1);
  return sync->val;
}

/* --- member 14: status_checked_acquire_wrapper --- */


F5_RET_ABI(void *, s32) status_checked_acquire_wrapper(ColdTblState *syncGatePtr) {
    if (osRecvMesg(syncGatePtr, &syncGatePtr->othermode_def_a, 0) == -1) {
        return 0;
    }
    return F5_RET_ABI(F5_PTR(void, syncGatePtr->othermode_def_a), syncGatePtr->othermode_def_a);
}

/* --- member 15: sync_release_pair_post --- */

void sync_release_pair_post(u32 sync_cell_ptr,u32 release_state)

{
  osSendMesg(sync_cell_ptr,release_state,0);
  return;
}
