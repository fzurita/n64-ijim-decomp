/* MATCHING TIER-1 C FUNCTION: __osSpGetStatus @ 0x40041b70 (12 B, profile=ido53_o1_mul) */
/* libultra: src/io/spgetstat.c (__osSpGetStatus) */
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
u32 __osSpGetStatus(void)

{
  return OS_SP_STATUS_REG;
}
