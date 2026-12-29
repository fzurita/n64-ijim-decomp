/* MATCHING TIER-1 C FUNCTION: alloc_zeroed_tagged_960_block @ 0x41089620 (76 B, profile=gcc2951_w32_o2_r4k_asn64) */
#include "types.h"

extern void *heap_alloc();
extern s32 mem_zero_dcache();
u8 * alloc_zeroed_tagged_960_block(u8 init_byte)

{
  u8 *copy_val_1;
  
  copy_val_1 = (u8 *)heap_alloc(0x3c0,0);
  mem_zero_dcache(copy_val_1,0x3c0);
  *copy_val_1 = init_byte;
  return copy_val_1;
}
