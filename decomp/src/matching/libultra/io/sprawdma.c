/* MATCHING TIER-1 C FUNCTION: __osSpRawStartDma @ 0x40041370 (140 B, profile=ido53_o1_mul) */
#include "f5_constants.h"
/* libultra: src/io/sprawdma.c (__osSpRawStartDma) */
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

extern s32 __osSpDeviceBusy();
extern s32 osVirtualToPhysical();
#ifdef __sgi
/* N64 MIPS accesses RSP DMA registers directly at fixed KSEG1 MMIO addresses;
 * native PC builds cannot dereference raw KSEG1 pointers and link host MMIO symbols instead. */
#define OS_SP_MEM_ADDR_REG (*(volatile u32 *)SP_MEM_ADDR_K1)
#define OS_SP_DRAM_ADDR_REG (*(volatile u32 *)SP_DRAM_ADDR_K1)
#define OS_SP_RD_LEN_REG (*(volatile u32 *)SP_RD_LEN_K1)
#define OS_SP_WR_LEN_REG (*(volatile u32 *)SP_WR_LEN_K1)
#else
extern volatile u32 OS_SP_MEM_ADDR_REG;
extern volatile u32 OS_SP_DRAM_ADDR_REG;
extern volatile u32 OS_SP_RD_LEN_REG;
extern volatile u32 OS_SP_WR_LEN_REG;
#endif
s32 __osSpRawStartDma(s32 dmaDirectionFlag, s32 cartMemAddrWord, s32 dramAddrWord, s32 dmaLenBytes) {
    if (__osSpDeviceBusy() != 0) {
        return -1;
    }
    OS_SP_MEM_ADDR_REG = cartMemAddrWord;
    OS_SP_DRAM_ADDR_REG = osVirtualToPhysical(dramAddrWord);
    if (dmaDirectionFlag == 0) {
        OS_SP_WR_LEN_REG = dmaLenBytes - 1;
    } else {
        OS_SP_RD_LEN_REG = dmaLenBytes - 1;
    }
    return 0;
}
