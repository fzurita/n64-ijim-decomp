/* MATCHING TIER-1 GROUP TU (3 fns): __osSiCreateAccessQueue + __osSiGetAccess + __osSiRelAccess
   union 0x40040f40..0x40041000 (192 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* libultra: src/io/siacs.c (__osSiCreateAccessQueue) */
/* --- member 0 (head): __osSiCreateAccessQueue --- */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

extern s32 osCreateMesgQueue();
extern s32 osSendMesg();
extern s32 __osSiAccessQueueEnabled;
extern s32 si_lock_queue_init_and_release_msgq_buf;
extern s32 si_lock_msgq;
extern s32 osRecvMesg();
extern void __osSiCreateAccessQueue(void);
void __osSiCreateAccessQueue(void) {
    __osSiAccessQueueEnabled = 1;
    osCreateMesgQueue(&si_lock_msgq, &si_lock_queue_init_and_release_msgq_buf, 1);
    osSendMesg(&si_lock_msgq, 0, 0);
}

/* --- member 1: __osSiGetAccess --- */

void __osSiGetAccess(void) {
#ifdef PC_PORT
    /* PC_PORT: Retail N64 OSMesg is 32-bit (s32); on 64-bit host, osRecvMesg
     * writes an 8-byte host OSMesg slot when given a non-NULL stack output. */
    void *dummyMsg;
#else
    s32 dummyMsg;
#endif

    if (__osSiAccessQueueEnabled == 0) {
        __osSiCreateAccessQueue();
    }
    osRecvMesg(&si_lock_msgq, &dummyMsg, 1);
}

/* --- member 2: __osSiRelAccess --- */

void __osSiRelAccess(void) {
    osSendMesg(&si_lock_msgq, 0, 0);
}
