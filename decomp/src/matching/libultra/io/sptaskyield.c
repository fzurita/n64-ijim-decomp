/* MATCHING TIER-1 C FUNCTION: osSpTaskYield @ 0x40041ad0 (32 B, profile=ido53_o1_mul) */
/* libultra: src/io/sptaskyield.c (osSpTaskYield) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

extern int __osSpSetStatus();
void osSpTaskYield(void)

{
  __osSpSetStatus(0x400);
  return;
}
