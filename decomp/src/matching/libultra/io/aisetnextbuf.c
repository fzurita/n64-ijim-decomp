/* MATCHING TIER-1 C FUNCTION: osAiSetNextBuffer (legacy: osAiSetNextBuffer) @ 0x4003afb0 (164 B, profile=ido53_o1_mul) */
/* libultra: src/io/aisetnextbuf.c (osAiSetNextBuffer) */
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

extern s32 __osAiDeviceBusy();
extern s32 osVirtualToPhysical();
extern u8 __osAiSetNextBuffer_hdwrBugFlag;
#ifdef __sgi
#define OS_AI_DRAM_ADDR_REG (*(volatile u32 *)0xa4500000u)
#else
extern volatile u32 OS_AI_DRAM_ADDR_REG;
#endif
#ifdef __sgi
#define OS_AI_LEN_REG (*(volatile u32 *)0xa4500004u)
#else
extern volatile u32 OS_AI_LEN_REG;
#endif
s32 osAiSetNextBuffer(s32 dramAddrWord, s32 dmaLenBytes) {
    s32 bptr;

    bptr = dramAddrWord;
    if (__osAiSetNextBuffer_hdwrBugFlag != 0) {
        bptr = dramAddrWord - 0x2000;
    }
    if (!((dramAddrWord + dmaLenBytes) & 0x1FFF)) {
        __osAiSetNextBuffer_hdwrBugFlag = 1;
    } else {
        __osAiSetNextBuffer_hdwrBugFlag = 0;
    }
    if (__osAiDeviceBusy() != 0) {
        return -1;
    }
    OS_AI_DRAM_ADDR_REG = osVirtualToPhysical(bptr);
    OS_AI_LEN_REG = dmaLenBytes;
    return 0;
}
