/* MATCHING TIER-1 C FUNCTION: osViSwapBuffer (legacy: osViSwapBuffer) @ 0x40042ba0 (80 B, profile=ido53_o1_mul) */
/* libultra: src/io/viswapbuf.c (osViSwapBuffer) */
#include "types.h"

typedef struct {
    u16 state;
    u16 retraceCount;
    F5Ptr32 framep;
} OSViContext;

extern s32 os_disable_interrupts();
extern s32 os_enable_interrupts();
extern F5_PTR_CELL(OSViContext) dlctx_ring_cursor_pp;
void osViSwapBuffer(void *frameBufPtr) {
    s32 saveMask;

    saveMask = os_disable_interrupts();
    F5_PTR_GET(dlctx_ring_cursor_pp, OSViContext)->framep = (F5Ptr32)(u32)(unsigned long)frameBufPtr;
    F5_PTR_GET(dlctx_ring_cursor_pp, OSViContext)->state |= 0x10;
    os_enable_interrupts(saveMask);
}
