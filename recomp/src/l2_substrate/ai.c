/* ijim_v2 — L2 AI minimal honest model — implementation.
 *
 * Tick-derived only; no host time-of-day or host-monotonic read.
 * Never touches sample bytes (zero-fabrication boundary, see ai.h).
 */
#include "l2_substrate/ai.h"
#include "l2_substrate/events.h"

void ijim_ai_init(ijim_ai_state_t *st) {
    if (!st) return;
    st->buf_paddr = 0;
    st->len = 0;
    st->complete_tick = 0;
    st->active = 0;
    st->bytes_written_out = 0;
    st->done_mq = NULL;
}

int ijim_ai_set_next_buffer(ijim_ai_state_t *st, uint32_t buf_vaddr, uint32_t len,
                           uint64_t now_tick, ijim_mq *done_mq) {
    if (!st || len == 0u) return -1;
    if (st->active) return -4;   /* TODO(AI-double-buffer) */

    /* DESTINATION/SOURCE window: the single translation chokepoint. */
    uint32_t pa = 0;
    if (ijim_mem_translate(buf_vaddr, &pa) != 0) return -2;
    if ((uint64_t)pa + (uint64_t)len > (uint64_t)IJIM_RDRAM_SIZE) return -3;

    st->buf_paddr = pa;
    st->len = len;
    st->complete_tick = now_tick + (uint64_t)len / IJIM_AI_TICKS_PER_BYTE;
    st->active = 1;
    st->done_mq = done_mq;
    return 0;
}

int ijim_ai_poll(ijim_ai_state_t *st, uint64_t now_tick) {
    if (!st || !st->active) return 0;
    if (st->complete_tick > now_tick) return 0;
    st->active = 0;
    st->bytes_written_out += st->len;  /* REGISTERED bytes, not host-drained
                                       * samples — TODO(AI-consumed-sample) */
    if (st->done_mq) {
        (void) ijim_mq_send(st->done_mq, (void *)(uintptr_t)IJIM_OS_EVENT_AI,
                           IJIM_MESG_NOBLOCK);
    }
    return 1;
}
