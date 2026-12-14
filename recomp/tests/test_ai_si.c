/* ijim_v2 — AI + SI minimal honest models: validation.
 *
 * AI: ring/counter plumbing driven off ticks; NEVER touches sample bytes.
 * SI: controller state machine; pad payloads enter ONLY via an injected
 * responder. The responder below is SYNTHETIC TEST INSTRUMENTATION, labeled
 * as such — src/ defaults carry NO pad data (zero-fabrication boundary).
 */
#include "test_util.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/ai.h"
#include "l2_substrate/si.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/events.h"

#include <string.h>

/* ---------- AI ---------- */
static void test_ai(void) {
    printf("[test_ai] AI ring/counter plumbing, tick-derived, no sample bytes\n");
    ijim_mem_t mem;
    CHECK(ijim_mem_init(&mem) == 0, "ai: RDRAM init");
    ijim_tlb_reset();

    /* Pre-write a known pattern in the would-be sample buffer so we can prove
     * the AI model NEVER writes sample bytes anywhere itself. */
    const uint32_t buf_va = 0x40100000u;
    for (uint32_t i = 0; i < 1024u; i += 4u)
        CHECK(ijim_mem_write32(&mem, buf_va + i, 0xA5A5A5A5u) == 0, "ai: seed buffer");

    ijim_ai_state_t ai;
    ijim_ai_init(&ai);
    ijim_mq mq; ijim_mq_init(&mq);

    CHECK(ijim_ai_set_next_buffer(&ai, buf_va, 1024u, 0u, &mq) == 0,
          "ai: register next buffer (guest-authored bytes)");
    CHECK(ai.buf_paddr == 0x100000u && ai.len == 1024u,
          "ai: buffer resolved through the translation chokepoint");
    CHECK(ai.complete_tick == 1024u / IJIM_AI_TICKS_PER_BYTE,
          "ai: completion horizon is tick-derived");
    CHECK(ijim_ai_poll(&ai, 1023u) == 0, "ai: no completion before horizon");
    CHECK(ijim_ai_poll(&ai, 1024u) == 1, "ai: completion at horizon (ticks only)");
    void *m = NULL;
    CHECK(ijim_mq_recv(&mq, &m, IJIM_MESG_NOBLOCK) == 1 &&
          (int)(intptr_t)m == IJIM_OS_EVENT_AI, "ai: posts IJIM_OS_EVENT_AI (value 7)");
    CHECK(ai.bytes_written_out == 1024u,
          "ai: REGISTERED bytes counted (NOT host-drained samples — TODO(AI-consumed-sample))");

    /* Zero-fabrication proof: buffer pattern unchanged — AI never wrote. */
    int untouched = 1;
    for (uint32_t i = 0; i < 1024u; i += 4u) {
        uint32_t v = 0;
        if (ijim_mem_read32(&mem, buf_va + i, &v) != 0 || v != 0xA5A5A5A5u) { untouched = 0; break; }
    }
    CHECK(untouched == 1, "ai: model wrote ZERO sample bytes (zero-fabrication holds)");

    /* Double-buffer refusal (TODO(AI-double-buffer)). */
    ijim_ai_init(&ai);
    CHECK(ijim_ai_set_next_buffer(&ai, buf_va, 512u, 0u, &mq) == 0, "ai: first buffer ok");
    CHECK(ijim_ai_set_next_buffer(&ai, buf_va, 512u, 10u, &mq) == -4,
          "ai: second buffer while active REFUSED (TODO(AI-double-buffer))");
    /* Chokepoint: untranslatable buffer refused. */
    ijim_ai_init(&ai);
    CHECK(ijim_ai_set_next_buffer(&ai, 0x41100000u, 64u, 0u, &mq) == -2,
          "ai: untranslatable buffer REFUSED by chokepoint");
    /* Span beyond RDRAM refused. */
    CHECK(ijim_ai_set_next_buffer(&ai, 0x407FF000u, 0x2000u, 0u, &mq) == -3,
          "ai: span beyond RDRAM REFUSED");

    ijim_mem_free(&mem);
}

/* ---------- SI ---------- */

/* SYNTHETIC TEST INSTRUMENTATION (declared here, never in src/ defaults):
 * a fake pad that answers PAD_READ with a fixed labeled pattern and accepts
 * PAD_WRITE. This is the ONLY way pad bytes enter the SI model. */
static uint8_t g_fake_pad_bytes[64];
static uint8_t g_pak_captured[4096];
static uint32_t g_pak_captured_len = 0;

static int synthetic_pad_responder(void *ctx, int dir,
                                  const uint8_t *from_dram,
                                  uint8_t *to_dram, uint32_t len) {
    (void)ctx;
    if (dir == IJIM_SI_PAD_READ) {
        memcpy(to_dram, g_fake_pad_bytes, len <= 64u ? len : 64u);
        return 0;
    }
    /* PAD_WRITE: capture the guest's REAL bytes (pak write path). */
    if (len <= sizeof(g_pak_captured)) {
        memcpy(g_pak_captured, from_dram, len);
        g_pak_captured_len = len;
        return 0;
    }
    return -1;
}

static void test_si(void) {
    printf("[test_si] SI state machine, honest-absence default, synthetic responder\n");
    ijim_mem_t mem;
    CHECK(ijim_mem_init(&mem) == 0, "si: RDRAM init");
    ijim_tlb_reset();

    ijim_si_state_t si;
    ijim_si_init(&si, &mem);
    ijim_mq mq; ijim_mq_init(&mq);

    /* --- honest absence: PAD_READ with NO responder --- */
    const uint32_t pad_va = 0x40300000u;
    CHECK(ijim_si_raw_start_dma(&si, IJIM_SI_PAD_READ, pad_va, 64u, 0u, &mq) == 0,
          "si: PAD_READ registered (no responder attached)");
    CHECK(si.phase == IJIM_SI_DMA_ACTIVE, "si: phase DMA_ACTIVE while in flight");
    CHECK(ijim_si_poll(&si, 8u + 64u - 1u) == 0, "si: not complete before tick horizon");
    CHECK(ijim_si_poll(&si, 8u + 64u) == 1, "si: completes at tick horizon (ticks only)");
    CHECK(si.pad_present == 0,
          "si: NO responder -> pad_present==0 (honest absence, nothing fabricated)");
    uint8_t probe = 0xFFu;
    CHECK(ijim_mem_read8(&mem, pad_va, &probe) == 0 && probe == 0u,
          "si: RDRAM pad buffer UNWRITTEN with no responder (zero-fabrication holds)");
    void *m = NULL;
    CHECK(ijim_mq_recv(&mq, &m, IJIM_MESG_NOBLOCK) == 1 &&
          (int)(intptr_t)m == IJIM_OS_EVENT_SI, "si: posts IJIM_OS_EVENT_SI (value 5)");

    /* --- PAD_WRITE with no responder: REFUSED --- */
    CHECK(ijim_si_raw_start_dma(&si, IJIM_SI_PAD_WRITE, pad_va, 64u, 100u, &mq) == -4,
          "si: PAD_WRITE with no responder REFUSED (-4), nothing delivered");

    /* --- SYNTHETIC responder: pad read delivers labeled bytes --- */
    for (int i = 0; i < 64; i++) g_fake_pad_bytes[i] = (uint8_t)(0x80 + i);
    ijim_si_set_pad_responder(&si, synthetic_pad_responder, NULL);
    CHECK(ijim_si_raw_start_dma(&si, IJIM_SI_PAD_READ, pad_va, 64u, 200u, &mq) == 0,
          "si: PAD_READ registered with synthetic responder");
    CHECK(ijim_si_poll(&si, 200u + 8u + 64u) == 1, "si: completes at horizon");
    CHECK(si.pad_present == 1, "si: responder answered -> pad_present==1");
    int delivered = 1;
    for (int i = 0; i < 64; i++) {
        uint8_t v = 0;
        if (ijim_mem_read8(&mem, pad_va + (uint32_t)i, &v) != 0 ||
            v != (uint8_t)(0x80 + i)) { delivered = 0; break; }
    }
    CHECK(delivered == 1, "si: synthetic pad bytes delivered into RDRAM via responder path");

    /* --- SYNTHETIC responder: pak write carries the GUEST's real bytes --- */
    for (uint32_t i = 0; i < 128u; i++)
        CHECK(ijim_mem_write8(&mem, pad_va + i, (uint8_t)(i ^ 0x5Au)) == 0, "si: seed pak bytes");
    g_pak_captured_len = 0;
    CHECK(ijim_si_raw_start_dma(&si, IJIM_SI_PAD_WRITE, pad_va, 128u, 300u, &mq) == 0,
          "si: PAD_WRITE registered (guest pak data)");
    CHECK(ijim_si_poll(&si, 300u + 8u + 128u) == 1, "si: pak write completes at horizon");
    CHECK(g_pak_captured_len == 128u, "si: responder received 128 bytes");
    int real_bytes = 1;
    for (uint32_t i = 0; i < 128u; i++)
        if (g_pak_captured[i] != (uint8_t)(i ^ 0x5Au)) { real_bytes = 0; break; }
    CHECK(real_bytes == 1,
          "si: pak write carried the GUEST's REAL RDRAM bytes (read through mem, not invented)");

    /* --- chokepoint: untranslatable SI destination refused --- */
    CHECK(ijim_si_raw_start_dma(&si, IJIM_SI_PAD_READ, 0x41100000u, 64u, 400u, &mq) == -2,
          "si: untranslatable dest REFUSED by chokepoint");

    ijim_mem_free(&mem);
}

int main(void) {
    test_ai();
    test_si();
    TEST_RESULT();
}
