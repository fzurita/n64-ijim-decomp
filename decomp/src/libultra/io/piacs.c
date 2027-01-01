/* MATCHING TIER-1 GROUP TU (3 fns): __osPiCreateAccessQueue + __osPiGetAccess + __osPiRelAccess
   union 0x400406e0..0x400407a0 (192 B, profile=ido53_o1_mul, single link slot at head VMA) */
/* libultra: src/io/piacs.c (__osPiCreateAccessQueue) */
/* --- member 0 (head): __osPiCreateAccessQueue --- */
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
extern s32 pi_devmgr_mutex_flag_w;
extern s32 pi_devmgr_mutex_create_and_unlock_msgq_buf;
extern s32 __osPiAccessQueue;
extern void __osPiCreateAccessQueue(void);
extern s32 osRecvMesg();
void __osPiCreateAccessQueue(void) {
    pi_devmgr_mutex_flag_w = 1;
    osCreateMesgQueue(&__osPiAccessQueue, &pi_devmgr_mutex_create_and_unlock_msgq_buf, 1);
    osSendMesg(&__osPiAccessQueue, 0, 0);
}

/* --- member 1: __osPiGetAccess --- */

void __osPiGetAccess(void) {
#ifdef PC_PORT
    /* PC_PORT: Retail N64 OSMesg is 32-bit (s32); on 64-bit host, osRecvMesg
     * writes an 8-byte host OSMesg slot when given a non-NULL stack output. */
    void *dummyMesg;
#else
    s32 dummyMesg;
#endif

    if (pi_devmgr_mutex_flag_w == 0) {
        __osPiCreateAccessQueue();
    }
    osRecvMesg(&__osPiAccessQueue, &dummyMesg, 1);
}

/* --- member 2: __osPiRelAccess --- */

void __osPiRelAccess(void) {
    osSendMesg(&__osPiAccessQueue, 0, 0);
}
