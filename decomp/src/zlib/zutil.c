/* MATCHING TIER-1 GROUP TU (2 fns): zcalloc + zcfree
   union 0x410b29d0..0x410b2a14 (68 B, profile=kmc_o3_asn64, single link slot at head VMA) */
/* --- member 0 (head): zcalloc --- */
#include "types.h"

extern void *heap_sized_zero_alloc_with_flag_fallback();

extern s32 heap_free_forward_arg_thunk();

void *zcalloc(void *opaque, unsigned int fwd_arg1, unsigned int fwd_arg2)

{
  return heap_sized_zero_alloc_with_flag_fallback(fwd_arg1, fwd_arg2);
}

/* --- member 1: zcfree --- */

void zcfree(void *opaque, void *forward_arg)

{
  heap_free_forward_arg_thunk(forward_arg);
  return;
}
