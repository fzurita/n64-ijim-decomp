/* MATCHING TIER-1 C FUNCTION: osAiSetNextBuffer @ 0x4003afb0 (164 B, profile=ido53_o1_mul) */
#include "f5_constants.h"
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
/* N64 MIPS accesses AI hardware registers directly at fixed KSEG1 MMIO addresses;
 * native PC builds cannot dereference raw KSEG1 pointers and link host MMIO symbols instead. */
#define OS_AI_DRAM_ADDR_REG (*(volatile u32 *)AI_DRAM_ADDR_K1)
#define OS_AI_LEN_REG (*(volatile u32 *)AI_LEN_K1)
#else
extern volatile u32 OS_AI_DRAM_ADDR_REG;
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
