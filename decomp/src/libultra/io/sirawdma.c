/* MATCHING TIER-1 C FUNCTION: __osSiRawStartDma @ 0x400411c0 (172 B, profile=ido53_o1_mul) */
#include "f5_constants.h"
/* libultra: src/io/sirawdma.c (__osSiRawStartDma) */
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

extern s32 os_inval_dcache();
extern s32 __osSiDeviceBusy();
extern s32 osVirtualToPhysical();
extern s32 os_writeback_dcache();
#ifdef __sgi
/* N64 MIPS accesses SI DMA registers directly at fixed KSEG1 MMIO addresses;
 * native PC builds cannot dereference raw KSEG1 pointers and link host MMIO symbols instead. */
#define OS_SI_DRAM_ADDR_REG (*(volatile u32 *)SI_DRAM_ADDR_K1)
#define OS_SI_PIF_ADDR_RD64B_REG (*(volatile u32 *)SI_PIF_ADDR_RD64B_K1)
#define OS_SI_PIF_ADDR_WR64B_REG (*(volatile u32 *)SI_PIF_ADDR_WR64B_K1)
#else
extern volatile u32 OS_SI_DRAM_ADDR_REG;
extern volatile u32 OS_SI_PIF_ADDR_RD64B_REG;
extern volatile u32 OS_SI_PIF_ADDR_WR64B_REG;
#endif
s32 __osSiRawStartDma(s32 dmaDirectionFlag, s32 pifDmaAddr) {
    if (__osSiDeviceBusy() != 0) {
        return -1;
    }
    if (dmaDirectionFlag == 1) {
        os_writeback_dcache(pifDmaAddr, 0x40);
    }
    OS_SI_DRAM_ADDR_REG = osVirtualToPhysical(pifDmaAddr);
    if (dmaDirectionFlag == 0) {
        OS_SI_PIF_ADDR_RD64B_REG = PIF_RAM_START;
    } else {
        OS_SI_PIF_ADDR_WR64B_REG = PIF_RAM_START;
    }
    if (dmaDirectionFlag == 0) {
        os_inval_dcache(pifDmaAddr, 0x40);
    }
    return 0;
}
