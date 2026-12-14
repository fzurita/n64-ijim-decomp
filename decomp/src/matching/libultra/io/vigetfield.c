/* MATCHING TIER-1 C FUNCTION: osViGetCurrentField (legacy: osViGetCurrentField) @ 0x40042430 (20 B, profile=ido53_o2_mul) */
/* libultra: src/io/vigetfield.c (osViGetCurrentField) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

#ifdef __sgi
#define OS_VI_CURRENT_REG (*(volatile int *)0xa4400010u)
#else
extern volatile int OS_VI_CURRENT_REG;
#endif
u32 osViGetCurrentField(void)

{
  return OS_VI_CURRENT_REG & 1;
}
