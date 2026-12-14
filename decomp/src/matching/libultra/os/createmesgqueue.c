/* MATCHING TIER-1 C FUNCTION: osCreateMesgQueue (legacy: osCreateMesgQueue) @ 0x4003c430 (44 B, profile=ido53_o1_mul) */
/* libultra: src/os/createmesgqueue.c (osCreateMesgQueue) */

#include "f5_main_types.h"
extern s32 msgq_ptr_slot;
void osCreateMesgQueue(MsgQ *mq, s32 queueField14Word, s32 queueField10Word) {
    mq->mtqueue = (F5Ptr32)(u32)&msgq_ptr_slot;
    mq->fullqueue = (F5Ptr32)(u32)&msgq_ptr_slot;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = queueField10Word;
    mq->msg = (F5Ptr32)queueField14Word;
}
