/* MATCHING TIER-1 C FUNCTION: osPiGetCmdQueue @ 0x4003fc30 (40 B, profile=ido53_o1_mul) */
/* libultra: src/io/pigetcmdq.c (osPiGetCmdQueue) */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef float f32;
typedef double f64;

extern int evtq_ctlblk_state_w;
extern int evtq_dq_handle_w;
u32 osPiGetCmdQueue(void)

{
  if (evtq_ctlblk_state_w == 0) {
    return 0;
  }
  return evtq_dq_handle_w;
}
