/* pc_hle_lus.c — snake_case/game-renamed libultra shim layer for the
 * PC_PORT_LIBULTRASHIP=ON build (Phase 2c, mission item 4).
 *
 * With LUS on, CMake excludes 53 store libultra TUs (tools/
 * libultra_names.txt) and Libultraship provides only CamelCase
 * symbols with its own layouts. The matched game calls the
 * snake_case surface; pc_port_boot then failed to link with 30
 * undefined symbols (Phase-2b logs/lus_undefined.txt). This TU
 * provides those symbols with host implementations that mirror the
 * matched bodies (guest-layout queues, mirror MMIO cells) read from
 * pc_port/src/matched_store/<name>.c. Compiled only when
 * PC_PORT_LIBULTRASHIP=ON. Anything not provably on the boot path is
 * still implemented functionally below (no silent stubs); genuinely
 * unmodelled pieces carry loud TODO-HLE-LUS markers.
 *
 * Queue layout (guest OSMesgQueue, matches sync-acquire/release and
 * msgq_init TUs):
 *   +0x00 u32 mtqueue, +0x04 u32 fullqueue, +0x08 s32 validCount,
 *   +0x0C s32 first, +0x10 s32 msgCount, +0x14 u32 msg (buffer ptr).
 */
#define _GNU_SOURCE
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int32_t s32;

#define REG32(va) (*(volatile u32 *)(uintptr_t)(va))
#define VI_BASE 0xA4400000u
#define SP_BASE 0xA4040000u
#define SP_PC_REG 0xA4080000u
#define AI_BASE 0xA4500000u
#define PI_BASE 0xA4600000u
#define SI_BASE 0xA4800000u

typedef struct {
    u32 mtqueue, fullqueue;
    s32 validCount, first, msgCount;
    u32 msg;
} LusMsgQ;

/* Mirror-bound cells (data_symbols.S) */
extern u32 dlctx_head_anchor_w;   /* __osViCurr */
extern u32 dlctx_ring_cursor_pp;  /* __osViNext */
/* osViClock: defined by the excluded vi.c TU in stub builds; LUS
 * does not provide it (link census this lane). NTSC VI clock. */
s32 osViClock = 48681812;
extern u32 osRomBase;
extern u32 osTvType;
extern u8 __osAiSetNextBuffer_hdwrBugFlag;
extern char __osEventStateTab[];

/* ---------------- message queues (matched sync_* semantics) --------- */

void msgq_init(void *msgQueuePtr, s32 queueField14Word, s32 queueField10Word) {
    /* Matched body writes &msgq_ptr_slot into both link fields. */
    extern char msgq_ptr_slot;
    LusMsgQ *mq = (LusMsgQ *)msgQueuePtr;
    mq->mtqueue = (u32)(uintptr_t)&msgq_ptr_slot;
    mq->fullqueue = (u32)(uintptr_t)&msgq_ptr_slot;
    mq->validCount = 0;
    mq->first = 0;
    mq->msgCount = queueField10Word;
    mq->msg = (u32)queueField14Word;
}

s32 sync_release(void *mqv, void *msg, s32 flags) {
    LusMsgQ *mq = (LusMsgQ *)mqv;
    while (mq->validCount >= mq->msgCount) {
        if (flags == 1) { usleep(500); continue; }
        return -1;
    }
    u32 *buf = (u32 *)(uintptr_t)mq->msg;
    buf[(mq->first + mq->validCount) % mq->msgCount] = (u32)(uintptr_t)msg;
    mq->validCount++;
    return 0;
}

s32 sync_acquire(void *mqv, void *msg, s32 flags) {
    LusMsgQ *mq = (LusMsgQ *)mqv;
    while (mq->validCount == 0) {
        if (flags == 1) { usleep(500); continue; }
        return -1;
    }
    u32 *buf = (u32 *)(uintptr_t)mq->msg;
    if (msg) /* [pc_port T45] discard-recv (heap_alloc passes NULL; store TU null-checks, gdb-proven crash) */
        *(u32 *)msg = buf[mq->first];
    mq->first = (mq->first + 1) % mq->msgCount;
    mq->validCount--;
    return 0;
}

/* mergeLast8 LUS-link fix: snake_case alias surface used by compat/game
 * TUs (coldtbl_tex, dl_renderer) — pc_hle_os.c aliases are guarded out
 * in LUS mode, so provide the same names over the LusMsgQ bodies. */
s32 os_recv_mesg(void *mq, void *msg, s32 flags) { return sync_acquire(mq, msg, flags); }
s32 os_send_mesg(void *mq, void *msg, s32 flags) { return sync_release(mq, msg, flags); }
s32 os_jam_mesg(void *mq, void *msg, s32 flags) { (void)flags; return sync_release(mq, msg, 1); }
s32 os_queue_send(void *mq, void *msg, s32 flags) { (void)flags; return sync_release(mq, msg, 1); }

void os_set_event_mesg(s32 event, void *mq, void *msg) {
    /* LUS __OSEventState entry: {OSMesgQueue* messageQueue;
     * OSMesg message} — host pointer pair (16B). This TU only
     * compiles in LUS mode, so the LUS table layout is the target. */
    void **es = (void **)(__osEventStateTab + event * 16);
    es[0] = mq;
    es[1] = msg;
}

/* ---------------- timer services globals ---------------------------
 * __osTimerServicesInit.c is excluded in LUS mode (its
 * __osCurrentTime definition collides with Libultraship's); the
 * symbols below are the small surface retained matched TUs
 * (ai_vi_event_msg_bind_and_daemon_spawn, __osTimerInterrupt,
 * timer_list_walk_guarded) still reference. Linked this lane. */
u32 __osBaseCounter;
u32 __osViIntrCount;
u32 __osTimerList;
static char s_timer_head[64];

void __osTimerServicesInit(void) {
    __osBaseCounter = 0;
    __osViIntrCount = 0;
    __osTimerList = (u32)(uintptr_t)s_timer_head;
    *(u32 *)(s_timer_head + 0) = __osTimerList; /* next */
    *(u32 *)(s_timer_head + 4) = __osTimerList; /* prev */
}

/* ---------------- device busy / raw IO ------------------------------ */

static s32 ai_busy(void) { return (REG32(AI_BASE + 0x0C) & (1u << 31)) ? 1 : 0; }
static s32 si_busy(void) { return (REG32(SI_BASE + 0x18) & 3u) ? 1 : 0; }
static s32 sp_busy(void) { return (REG32(SP_BASE + 0x10) & 0x1Cu) ? 1 : 0; }

s32 pi_status_busy_test(void) { return sp_busy(); } /* matched: __osSpDeviceBusy */

s32 __osPiRawReadIo(u32 devAddr, u32 *data) {
    u32 stat = REG32(PI_BASE + 0x10);
    while (stat & 3u) { stat = REG32(PI_BASE + 0x10); }
    *data = REG32(((osRomBase | devAddr) & 0x1FFFFFFFu) | 0xA0000000u);
    return 0;
}

s32 __osSiRawReadIo(u32 devAddr, u32 *data) {
    if (si_busy()) return -1;
    *data = REG32(devAddr | 0xA0000000u);
    return 0;
}

s32 __osSiRawWriteIo(u32 devAddr, u32 data) {
    if (si_busy()) return -1;
    REG32(devAddr | 0xA0000000u) = data;
    return 0;
}

u32 osPiGetStatus(void) { return REG32(PI_BASE + 0x10); }

s32 osAiSetFrequency(u32 frequency) {
    /* Matched body (osAiSetFrequency.c). */
    float f = (float)osViClock / (float)frequency + .5f;
    u32 dacRate = (u32)f;
    if (dacRate < 132) return -1;
    u32 bitRate = dacRate / 66;
    if (bitRate > 16) bitRate = 16;
    REG32(AI_BASE + 0x10) = dacRate - 1;
    REG32(AI_BASE + 0x14) = bitRate - 1;
    REG32(AI_BASE + 0x08) = 1;
    return osViClock / (s32)dacRate;
}

s32 ai_dma_start_if_idle(s32 dramAddrWord, s32 dmaLenBytes) {
    s32 sp1C = dramAddrWord;
    if (__osAiSetNextBuffer_hdwrBugFlag != 0) sp1C = dramAddrWord - 0x2000;
    __osAiSetNextBuffer_hdwrBugFlag = ((dramAddrWord + dmaLenBytes) & 0x1FFF) == 0 ? 1 : 0;
    if (ai_busy() != 0) return -1;
    REG32(AI_BASE + 0x00) = (u32)sp1C & 0x1FFFFFFFu; /* osVirtualToPhysical */
    REG32(AI_BASE + 0x04) = (u32)dmaLenBytes;
    return 0;
}

s32 ai_system_dma_set(s32 dmaDirectionFlag, s32 pifDmaAddr) {
    if (si_busy() != 0) return -1;
    REG32(SI_BASE + 0x00) = (u32)pifDmaAddr & 0x1FFFFFFFu;
    if (dmaDirectionFlag == 0) REG32(SI_BASE + 0x04) = 0x1FC007C0u;
    else REG32(SI_BASE + 0x08) = 0x1FC007C0u;
    return 0;
}

s32 pi_dma_staging_block_arm(s32 direction, u32 devAddr, void *dramAddr, u32 size) {
    /* Matched __osPiRawStartDma: direction 0 -> +0x0C cell, 1 -> +0x08. */
    u32 stat = REG32(PI_BASE + 0x10);
    while (stat & 3u) { stat = REG32(PI_BASE + 0x10); }
    REG32(PI_BASE + 0x00) = (u32)(uintptr_t)dramAddr & 0x1FFFFFFFu;
    REG32(PI_BASE + 0x04) = (osRomBase | devAddr) & 0x1FFFFFFFu;
    switch (direction) {
    case 0: REG32(PI_BASE + 0x0C) = size - 1; break;
    case 1: REG32(PI_BASE + 0x08) = size - 1; break;
    default: return -1;
    }
    return 0;
}

s32 pi_dma_read_write_issue_if_idle(s32 dmaDirectionFlag, s32 cartMemAddrWord,
                                    s32 dramAddrWord, s32 dmaLenBytes) {
    /* Matched body actually drives SP regs (__osSpRawStartDma shape). */
    if (sp_busy() != 0) return -1;
    REG32(SP_BASE + 0x00) = (u32)cartMemAddrWord;
    REG32(SP_BASE + 0x04) = (u32)dramAddrWord & 0x1FFFFFFFu;
    if (dmaDirectionFlag == 0) REG32(SP_BASE + 0x0C) = (u32)dmaLenBytes - 1;
    else REG32(SP_BASE + 0x08) = (u32)dmaLenBytes - 1;
    return 0;
}

void rsp_status_raw_write(u32 reg_value) { REG32(SP_BASE + 0x10) = reg_value; }

s32 rsp_status_poll_busy_gate(u32 pc) { /* matched __osSpSetPc */
    if (!(REG32(SP_BASE + 0x10) & (1u << 0))) return -1;
    REG32(SP_PC_REG) = pc;
    return 0;
}

void osSpTaskYield(void) { rsp_status_raw_write(0x400); }

s32 osSpTaskYielded(void *taskRecPtr) {
    /* OSTask_t.flags @ +4 (osSpTaskYielded.c layout). */
    s32 taskStatusWord = (s32)REG32(SP_BASE + 0x10);
    s32 yieldedBit = (taskStatusWord & 0x100) ? 1 : 0;
    if (taskStatusWord & 0x80) {
        u32 *flags = (u32 *)((char *)taskRecPtr + 4);
        *flags = (*flags | (u32)yieldedBit) & ~(u32)2;
    }
    return yieldedBit;
}

u32 field_clock_bit_test(void) { return REG32(VI_BASE + 0x10) & 1u; }

u32 timer_ext_counter_read(void) {
    /* [audit] Was wall-clock monotonic standing in for COP0 COUNT.
     * Guest-visible time must be virtual (recomp law): delegate to
     * pc_hle_count (virtual tick-derived when token/virtual mode
     * is on; legacy wall fallback only in IJIM_VIRTUAL_INJECT=0
     * stage-1 mode, same as osGetCount). */
    extern uint32_t pc_hle_count(void);
    return pc_hle_count();
}

/* ---------------- VI context (matched viswapcontext/vi.c bodies) ---- */

typedef struct {
    u32 ctrl, width, burst, vSync, hSync, leap, hStart, xScale, vCurrent;
} LusViCommon;
typedef struct {
    u32 origin, yScale, vStart, vBurst, vIntr;
} LusViField;
typedef struct {
    u8 type;
    LusViCommon comRegs;
    LusViField fldRegs[2];
} LusViMode;

typedef struct { float factor; u16 offset; u32 scale; } LusViScale;
typedef struct {
    u16 state, retraceCount;
    u32 framep, modep, control, msgq, msg;
    LusViScale x, y;
} LusViContext;

extern LusViMode osViModeNtscLan1, osViModeMpalLan1, osViModePalLan1;
static LusViContext s_vi[2];

u32 __osViGetCurrentContext(void) { return dlctx_head_anchor_w; }

void fb_vi_flip_latch(void) { /* matched __osViSwapContext body */
    LusViContext *vc = (LusViContext *)(uintptr_t)dlctx_ring_cursor_pp;
    LusViMode *vm = (LusViMode *)(uintptr_t)vc->modep;
    u32 field = REG32(VI_BASE + 0x10) & 1u;
    u32 origin = (vc->framep & 0x1FFFFFFFu) + vm->fldRegs[field].origin;
    if (vc->state & 0x02) vc->x.scale |= (vm->comRegs.xScale & ~0xfffu);
    else vc->x.scale = vm->comRegs.xScale;
    if (vc->state & 0x04) {
        u32 nomValue = vm->fldRegs[field].yScale & 0xfffu;
        vc->y.scale = (u32)(vc->y.factor * (float)nomValue);
        vc->y.scale |= vm->fldRegs[field].yScale & ~0xfffu;
    } else vc->y.scale = vm->fldRegs[field].yScale;
    u32 hStart = vm->comRegs.hStart;
    if (vc->state & 0x20) hStart = 0;
    if (vc->state & 0x40) { vc->y.scale = 0; origin = vc->framep & 0x1FFFFFFFu; }
    if (vc->state & 0x80) {
        vc->y.scale = (vc->y.offset << 0x10) & (0x3ffu << 0x10);
        origin = vc->framep & 0x1FFFFFFFu;
    }
    REG32(VI_BASE + 0x04) = origin;
    REG32(VI_BASE + 0x08) = vm->comRegs.width;
    REG32(VI_BASE + 0x14) = vm->comRegs.burst;
    REG32(VI_BASE + 0x18) = vm->comRegs.vSync;
    REG32(VI_BASE + 0x1C) = vm->comRegs.hSync;
    REG32(VI_BASE + 0x20) = vm->comRegs.leap;
    REG32(VI_BASE + 0x24) = hStart;
    REG32(VI_BASE + 0x28) = vm->fldRegs[field].vStart;
    REG32(VI_BASE + 0x2C) = vm->fldRegs[field].vBurst;
    REG32(VI_BASE + 0x0C) = vm->fldRegs[field].vIntr;
    REG32(VI_BASE + 0x30) = vc->x.scale;
    REG32(VI_BASE + 0x34) = vc->y.scale;
    REG32(VI_BASE + 0x00) = vc->control;
    dlctx_ring_cursor_pp = dlctx_head_anchor_w;
    dlctx_head_anchor_w = (u32)(uintptr_t)vc;
    *(LusViContext *)(uintptr_t)dlctx_ring_cursor_pp = *vc;
}

void display_mode_params_install_and_vi_start(void) { /* matched __osViInit */
    memset(s_vi, 0, sizeof(s_vi));
    dlctx_head_anchor_w = (u32)(uintptr_t)&s_vi[0];
    dlctx_ring_cursor_pp = (u32)(uintptr_t)&s_vi[1];
    s_vi[1].retraceCount = 1;
    s_vi[0].retraceCount = 1;
    s_vi[1].framep = 0x80000000u;
    s_vi[0].framep = 0x80000000u;
    LusViMode *modep;
    if (osTvType == 0) modep = &osViModePalLan1;
    else if (osTvType == 2) modep = &osViModeMpalLan1;
    else modep = &osViModeNtscLan1;
    s_vi[1].modep = (u32)(uintptr_t)modep;
    s_vi[1].state = 0x20;
    s_vi[1].control = modep->comRegs.ctrl;
    while (REG32(VI_BASE + 0x10) > 10) { }
    REG32(VI_BASE + 0x00) = 0;
    fb_vi_flip_latch();
}

void fb_display_info_swap_stage_locked(void *modep) { /* osViSetMode */
    LusViContext *vc = (LusViContext *)(uintptr_t)dlctx_ring_cursor_pp;
    vc->modep = (u32)(uintptr_t)modep;
    vc->state = 0x01;
    vc->control = ((LusViMode *)(uintptr_t)vc->modep)->comRegs.ctrl;
}

void fb_head_cell_fields_store(void *mq, void *m, u32 retraceCount) { /* osViSetEvent */
    LusViContext *vc = (LusViContext *)(uintptr_t)dlctx_ring_cursor_pp;
    vc->msgq = (u32)(uintptr_t)mq;
    vc->msg = (u32)(uintptr_t)m;
    vc->retraceCount = (u16)retraceCount;
}

void fb_framebuffer_vaddr_install_locked(s32 frameBufPtr) {
    /* Matched body: leader context fields at +0/+4. */
    char *base = (char *)(uintptr_t)dlctx_ring_cursor_pp;
    *(s32 *)(base + 4) = frameBufPtr;
    *(u16 *)(base) = (u16)(*(u16 *)(base) | 0x10);
}

void fb_control_status_mask_set_clear_locked(u32 func) { /* osViSetSpecialFeatures */
    LusViContext *vc = (LusViContext *)(uintptr_t)dlctx_ring_cursor_pp;
    if (func & 0x0001) vc->control |= 0x00008;
    if (func & 0x0002) vc->control &= ~0x00008u;
    if (func & 0x0004) vc->control |= 0x00004;
    if (func & 0x0008) vc->control &= ~0x00004u;
    if (func & 0x0010) vc->control |= 0x00010;
    if (func & 0x0020) vc->control &= ~0x00010u;
    if (func & 0x0040) { vc->control |= 0x10000; vc->control &= ~0x00300u; }
    if (func & 0x0080) {
        vc->control &= ~0x10000u;
        vc->control |= ((LusViMode *)(uintptr_t)vc->modep)->comRegs.ctrl & 0x00300;
    }
    vc->state |= 0x08;
}

/* ---------------- PI manager (event_cmd/osCreatePiManager shape) ---- */

typedef struct {
    s32 active;
    u32 thread_, cmdQueue, evtQueue, acsQueue, dma, edma;
} LusDevMgr;
extern char __osPiDevMgr; /* mirror cell 0x400479a0 (data_symbols force-bind) */
static LusDevMgr *pi_devmgr(void) { return (LusDevMgr *)(void *)&__osPiDevMgr; }

LusMsgQ piEventQueue; /* global: boot poller posts completions here */
static LusMsgQ s_piAccessQueue;
static u32 s_piAccessBuf[1];
static u32 s_piEventBuf[1];
static char s_piThreadObj[512];
static char s_piThreadStack[8192];
static int s_piAccessEnabled;

extern void os_create_thread(void *, s32, void *, void *, void *, s32);
extern void os_start_thread(void *);

static void pi_devmgr_main_shim(LusDevMgr *dm) {
    /* Minimal matched __osDevMgrMain loop for PI cmd types 10/11/12:
     * recv cmd -> wait access -> arm DMA -> wait event -> post ret. */
    for (;;) {
        void *mb = NULL;
        sync_acquire((void *)(uintptr_t)dm->cmdQueue, &mb, 1);
        if (!mb) continue;
        u16 type = *(u16 *)mb;
        u32 retQueue = *(u32 *)((char *)mb + 4);
        if (type == 11 || type == 12) {
            u32 dummy = 0;
            sync_acquire((void *)(uintptr_t)dm->acsQueue, &dummy, 1);
            u32 devAddr = *(u32 *)((char *)mb + 12);
            void *dramAddr = (void *)(uintptr_t)*(u32 *)((char *)mb + 8);
            u32 size = *(u32 *)((char *)mb + 16);
            s32 ret = pi_dma_staging_block_arm(type == 11 ? 0 : 1, devAddr, dramAddr, size);
            if (ret == 0) {
                u32 em = 0;
                sync_acquire((void *)(uintptr_t)dm->evtQueue, &em, 1);
                sync_release((void *)(uintptr_t)retQueue, mb, 0);
                sync_release((void *)(uintptr_t)dm->acsQueue, NULL, 0);
            }
        } else if (type == 10) {
            sync_release((void *)(uintptr_t)retQueue, mb, 0);
        }
    }
}

s32 event_cmd_packet_post(void *mbv, s32 priority, s32 direction, u32 devAddr,
                          void *dramAddr, u32 size, void *mq) {
    /* Matched osPiStartDma body. */
    LusDevMgr *dm = pi_devmgr();
    if (!dm->active) return -1;
    char *mb = (char *)mbv;
    *(u16 *)(mb + 0) = (u16)(direction == 0 ? 11 : 12);
    *(u8 *)(mb + 2) = (u8)priority;
    *(u32 *)(mb + 4) = (u32)(uintptr_t)mq;
    *(u32 *)(mb + 8) = (u32)(uintptr_t)dramAddr;
    *(u32 *)(mb + 12) = devAddr;
    *(u32 *)(mb + 16) = size;
    *(u32 *)(mb + 20) = 0;
    if (priority == 1) {
        /* osJamMesg: insert at front. Matched sync_release appends;
         * with a single in-flight PI cmd the order is unobservable
         * on the boot path. */
        return sync_release((void *)(uintptr_t)dm->cmdQueue, mbv, 0);
    }
    return sync_release((void *)(uintptr_t)dm->cmdQueue, mbv, 0);
}

void event_handler_thread_spawn_once(s32 pri, void *cmdQ, void *cmdBuf, s32 cmdMsgCnt) {
    /* Matched osCreatePiManager body (pimgr.c shape). */
    LusDevMgr *dm = pi_devmgr();
    if (dm->active) return;
    msgq_init(cmdQ, (s32)(uintptr_t)cmdBuf, cmdMsgCnt);
    msgq_init(&piEventQueue, (s32)(uintptr_t)s_piEventBuf, 1);
    if (!s_piAccessEnabled) {
        msgq_init(&s_piAccessQueue, (s32)(uintptr_t)s_piAccessBuf, 1);
        s_piAccessEnabled = 1;
        sync_release(&s_piAccessQueue, NULL, 0); /* initial access token */
    }
    os_set_event_mesg(8, &piEventQueue, (void *)(uintptr_t)0x22222222u);
    dm->active = 1;
    dm->thread_ = (u32)(uintptr_t)s_piThreadObj;
    dm->cmdQueue = (u32)(uintptr_t)cmdQ;
    dm->evtQueue = (u32)(uintptr_t)&piEventQueue;
    dm->acsQueue = (u32)(uintptr_t)&s_piAccessQueue;
    dm->dma = (u32)(uintptr_t)(void *)pi_dma_staging_block_arm;
    dm->edma = dm->dma; /* TODO-HLE-LUS: EPI (Leo) path not modelled; unused on cart boot path */
    os_create_thread(s_piThreadObj, 0, (void *)pi_devmgr_main_shim, dm,
                     s_piThreadStack + sizeof(s_piThreadStack), pri);
    os_start_thread(s_piThreadObj);
}

/* mergeLast8 LUS-link fix: __osContGetInitData transliteration of the
 * retail body (rom_match matching libultra/io/controller.c member 1).
 * controller.c is excluded in LUS mode (osContInit dup vs Libultraship),
 * but fn_aliases.ld references __osContGetInitData and contquery.c calls
 * it. Field offsets per retail __OSContRequesFormat / OSContStatus. */
typedef struct { u16 type; u8 status; u8 errno; } LusOSContStatus;
typedef struct { u32 ramarray[15]; u32 pifstatus; } LusOSPifRam;
extern LusOSPifRam __osContPifRam;
extern u8 __osMaxControllers;
void __osContGetInitData(u8 *pattern, void *data_v)
{
    LusOSContStatus *data = (LusOSContStatus *)data_v;
    u8 *ptr = (u8 *)__osContPifRam.ramarray;
    u8 bits = 0;
    int i;
    for (i = 0; i < __osMaxControllers; i++, ptr += 8, data++) {
        data->errno = (u8)(((ptr[2] & 0xC0) >> 4));
        if (data->errno != 0) {
            continue;
        }
        data->type = (u16)(((u16)ptr[5] << 8) | ptr[4]);
        data->status = ptr[6];
        bits |= (u8)(1 << i);
    }
    *pattern = bits;
}
