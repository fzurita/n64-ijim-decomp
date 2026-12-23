/* MATCHING TIER-1 C FUNCTION: __osSpSetPc (legacy: rsp_status_poll_busy_gate) @ 0x40041a80 (52 B, profile=ido53_o1_mul) */
#include "f5_constants.h"
/* ultralib: src/io/spsetpc.c (BUILD_VERSION=9) */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef signed char s8;
typedef short s16;
typedef int s32;
typedef long long s64;
typedef volatile unsigned char vu8;
typedef volatile unsigned short vu16;
typedef volatile unsigned int vu32;
typedef volatile unsigned long long vu64;
typedef volatile signed char vs8;
typedef volatile short vs16;
typedef volatile int vs32;
typedef volatile long long vs64;
typedef float f32;
typedef double f64;
typedef unsigned int size_t;
#ident "$Revision: 1.17 $"
s32 __osSpSetPc(u32 pc) {
    register u32 status = (*(vu32*)((u32)((SP_BASE_REG + 0x10))|K1BASE));
    if (!(status & (1 << 0))) {
        return -1;
    }
    (*(vu32*)((u32)(SP_PC_REG)|K1BASE)=(u32)(pc));
    return 0;
}

