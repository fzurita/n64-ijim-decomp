/* MATCHING TIER-1 C FUNCTION: __osSpSetStatus (legacy: __osSpSetStatus) @ 0x40041ac0 (12 B, profile=ido53_o2_mul) */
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
#define OS_SP_STATUS_REG (*(volatile int *)0xa4040010u)
#else
extern volatile int OS_SP_STATUS_REG;
#endif
void __osSpSetStatus(u32 reg_value)

{
  OS_SP_STATUS_REG = reg_value;
  return;
}
