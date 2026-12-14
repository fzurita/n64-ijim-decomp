/* MATCHING TIER-1 GROUP TU (2 fns): sithCogExec_Execute + sithCogExec_ExecuteMessage
   union 0x4104a950..0x4104aa28 (216 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "types.h"

/* --- member 0 (head): sithCogExec_Execute --- */

extern void cog_program_step(void *);
extern s32 cog_message_pair_enqueue();
extern u32 g_sithCog_pUiControlCog;

void sithCogExec_Execute(SithCogMsgNode *cog)
{
  cog->active_state = 1;
  /* [pc_port] Pass cog explicitly (MIPS matched form relied on $a0 surviving). */
  cog_program_step((void *)cog);
}

/* --- member 1: sithCogExec_ExecuteMessage --- */

typedef struct SithCogMsgPayload {
    union {
        u16 code_u16;
        struct {
            u8 hi;
            u8 mode_code;
        } b;
    } hdr;
    u16 msg_param_u16;
} SithCogMsgPayload;

void sithCogExec_ExecuteMessage(void *cogRecordPtr, s32 unusedArg1, SithCogMsgPayload *msgPayloadPtr) {
    if ((((SithCogMsgNode *)cogRecordPtr)->active_state) != 0) {
        if ((cogRecordPtr != g_sithCog_pUiControlCog) || ((u8) (((SithCogMsgNode *)cogRecordPtr)->msg_queue_depth) < 4U) || (msgPayloadPtr->hdr.code_u16 != 6)) {
            if ((((SithCogMsgNode *)cogRecordPtr)->active_state) == 1) {
                ((SithCogMsgNode *)cogRecordPtr)->active_state = 3U;
            }
            cog_message_pair_enqueue(cogRecordPtr);
            goto dispatch_cog;
        }
    } else {
        ((SithCogMsgNode *)cogRecordPtr)->msg_pending_flag = 0;
dispatch_cog:
        ((SithCogMsgNode *)cogRecordPtr)->msg_param_u16 = msgPayloadPtr->msg_param_u16;
        /* [pc_port] On BE MIPS, ((u8 *)msgPayloadPtr)[1] is the low byte of u16 msg_id. */
        ((SithCogMsgNode *)cogRecordPtr)->mode_code = (u8)msgPayloadPtr->hdr.code_u16;
        sithCogExec_Execute(cogRecordPtr);
        if ((((SithCogMsgNode *)cogRecordPtr)->active_state) == 3) {
            ((SithCogMsgNode *)cogRecordPtr)->active_state = 1U;
        }
    }
}
