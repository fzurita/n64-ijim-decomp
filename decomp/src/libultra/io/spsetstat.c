/* MATCHING TIER-1 C FUNCTION: __osSpSetStatus @ 0x40041ac0 (12 B, profile=ido53_o2_mul) */
#include "f5_constants.h"
/* libultra: src/io/spsetstat.c (__osSpSetStatus) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

#ifdef __sgi
/* N64 MIPS writes RSP status directly to KSEG1 MMIO;
 * native PC builds cannot dereference KSEG1 addresses and link a host MMIO symbol instead. */
#define OS_SP_STATUS_REG (*(volatile int *)SP_STATUS_K1)
#else
extern volatile int OS_SP_STATUS_REG;
#endif
void __osSpSetStatus(u32 reg_value)

{
  OS_SP_STATUS_REG = reg_value;
  return;
}
