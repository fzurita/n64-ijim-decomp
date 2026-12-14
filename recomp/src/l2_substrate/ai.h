/* ijim_v2 — L2 AI (Audio Interface) — minimal honest model.
 *
 * Ring/counter plumbing driven OFF TICKS only (SIMULATED-CLOCK LAW): a
 * guest-provided sample buffer is registered with a tick-derived completion
 * horizon and the AI event is posted when the simulated clock reaches it.
 *
 * ZERO-FABRICATION BOUNDARY (docs/LAYERING.md): this model NEVER reads,
 * writes, synthesizes, or consumes audio SAMPLE BYTES. It tracks the DMA
 * window the guest programmed and nothing else. The host audio sink is not
 * modeled in this phase.
 *
 * Named unknowns (deliberate TODO markers, same discipline as tlb.c:44/:62
 * for R1b — do not guess):
 *   - TODO(AI-frequency-model): the real completion cadence derives from
 *     osAiSetFrequency / the AI AI_RATE register; that mapping is not yet
 *     measured for this title. IJIM_AI_TICKS_PER_BYTE below is a substrate
 *     placeholder constant (deterministic shape only).
 *   - TODO(AI-consumed-sample): consumed-sample semantics (how far the host
 *     sink has actually drained, osAiGetLength behavior) are undetermined;
 *     bytes_written_out counts REGISTERED buffer bytes at completion, NOT
 *     host-drained samples.
 *   - TODO(AI-double-buffer): the real AI pipelines a next-buffer while the
 *     current one plays; this model holds ONE outstanding buffer and refuses
 *     a second until the first completes.
 */
#ifndef IJIM_V2_AI_H
#define IJIM_V2_AI_H

#include <stdint.h>
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"

/* Substrate timing placeholder constant — see TODO(AI-frequency-model). */
#define IJIM_AI_TICKS_PER_BYTE 1u

typedef struct {
    uint32_t buf_paddr;      /* registered buffer, PHYSICAL (chokepoint-resolved) */
    uint32_t len;            /* bytes registered */
    uint64_t complete_tick;  /* tick-derived completion horizon */
    int      active;         /* one outstanding buffer (TODO(AI-double-buffer)) */
    uint64_t bytes_written_out; /* REGISTERED bytes at completion — NOT
                                * host-drained samples (TODO(AI-consumed-sample)) */
    ijim_mq *done_mq;
} ijim_ai_state_t;

void ijim_ai_init(ijim_ai_state_t *st);

/* Register the next sample buffer (guest-authored bytes live in RDRAM; this
 * model never touches their contents). buf_vaddr resolves through the single
 * translation chokepoint ijim_mem_translate(). Returns 0 on success,
 * -1 bad args, -2 buffer does not translate, -3 buffer span beyond RDRAM,
 * -4 a buffer is still active (TODO(AI-double-buffer)). */
int ijim_ai_set_next_buffer(ijim_ai_state_t *st, uint32_t buf_vaddr, uint32_t len,
                           uint64_t now_tick, ijim_mq *done_mq);

/* Complete the buffer when the simulated clock reaches its horizon; posts
 * IJIM_OS_EVENT_AI. Returns 1 if a completion fired this call, else 0. */
int ijim_ai_poll(ijim_ai_state_t *st, uint64_t now_tick);

#endif /* IJIM_V2_AI_H */
