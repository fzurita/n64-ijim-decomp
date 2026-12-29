/* MATCHING TIER-1 C FUNCTION: __osViGetCurrentContext @ 0x400427b0 (12 B, profile=ido53_o1_mul) */
/* libultra: src/io/vigetcurrcontext.c (__osViGetCurrentContext) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

extern int dlctx_head_anchor_w;
u32 __osViGetCurrentContext(void)

{
  return dlctx_head_anchor_w;
}
