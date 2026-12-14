/* ijim_v2 — RSP/RDP interface-contract validation.
 *
 * These are INTERFACE CONTRACTS, not executors (rsp_intf.h / rdp_intf.h).
 * The tests prove:
 *   - OSTask records are CARRIED (full copy, field-for-field) — the direct
 *     anti-pattern contrast against the legacy im_picomp register-level ack
 *     where the task record never reached a consumer (G-OSTASK-FLOOR).
 *   - The RDP seam takes u32 word-array command slices and decodes the op
 *     with the pinned contract formula op=(words[0]>>24)&63
 *     (parallelRdpFeasibilityP2 §3).
 *   - NO completion events are self-posted (no executor -> no fake witness);
 *     G-OSTASK-FLOOR stays N-A until authentic execution exists.
 */
#include "test_util.h"
#include "l2_substrate/rsp_intf.h"
#include "l2_substrate/rdp_intf.h"

#include <string.h>

static void test_rsp_contract(void) {
    printf("[test_task] RSP OSTask carry contract (no discard)\n");
    ijim_rsp_init();
    CHECK(ijim_rsp_task_count() == 0, "rsp: empty at init");

    ijim_ostask_t t = { .type = IJIM_M_GFXTASK, .ucode = 0x40001000u,
                        .ucode_data = 0x40002000u, .data_ptr = 0x40671800u,
                        .data_size = 0x1234u };
    CHECK(ijim_rsp_task_submit(&t) == 0, "rsp: gfx task submitted");
    ijim_ostask_t got; memset(&got, 0, sizeof(got));
    CHECK(ijim_rsp_task_peek(0, &got) == 0, "rsp: peek ok");
    CHECK(got.type == t.type && got.ucode == t.ucode && got.ucode_data == t.ucode_data &&
          got.data_ptr == t.data_ptr && got.data_size == t.data_size,
          "rsp: ALL FIVE OSTask fields carried (anti-discard witness)");

    ijim_ostask_t a = { .type = IJIM_M_AUDTASK, .ucode = 0x40003000u,
                        .ucode_data = 0x40004000u, .data_ptr = 0x40700000u,
                        .data_size = 0x800u };
    CHECK(ijim_rsp_task_submit(&a) == 0, "rsp: aud task submitted");
    CHECK(ijim_rsp_task_count() == 2, "rsp: two pending");
    ijim_ostask_t out;
    CHECK(ijim_rsp_task_consume(&out) == 0 && out.type == IJIM_M_GFXTASK,
          "rsp: FIFO consumption order preserved");
    CHECK(ijim_rsp_task_count() == 1, "rsp: one pending after consume");

    /* Contract checks: unknown task type refused (carrying means checking). */
    ijim_ostask_t junk = { .type = 0, 0, 0, 0, 0 };
    CHECK(ijim_rsp_task_submit(&junk) == -2, "rsp: task with no known type bit REFUSED");
    CHECK(ijim_rsp_task_submit(NULL) == -1, "rsp: null task REFUSED");

    /* Log-full refusal. */
    ijim_rsp_init();
    int full_ok = 1;
    for (int i = 0; i < IJIM_RSP_TASKLOG_CAP; i++)
        if (ijim_rsp_task_submit(&t) != 0) { full_ok = 0; break; }
    CHECK(full_ok, "rsp: log fills");
    CHECK(ijim_rsp_task_submit(&t) == -3, "rsp: log-full REFUSED");

    /* Compile-time shape asserts already pinned in the header; re-state here
     * that the record is 20 bytes of carried fields. */
    CHECK(sizeof(ijim_ostask_t) == 20u, "rsp: OSTask record is 5 u32 fields");
}

static void test_rdp_contract(void) {
    printf("[test_task] RDP u32 word-array command enqueue contract\n");
    ijim_rdp_init();
    CHECK(ijim_rdp_cmd_count() == 0, "rdp: empty at init");
    CHECK(ijim_rdp_scanout_ready() == 0,
          "rdp: scanout N-A until Phase-2 renderer attaches (never faked)");

    /* SetColorImage-shaped command pair (u32 words, contract form). */
    const uint32_t set_color[2] = { 0xFD000000u, 0x00000000u };
    CHECK(ijim_rdp_cmd_enqueue(2, set_color) == 0, "rdp: enqueue 2-word command");
    CHECK(ijim_rdp_cmd_count() == 2u, "rdp: two words staged");
    CHECK(ijim_rdp_last_op() == (int)((set_color[0] >> 24) & 63u),
          "rdp: last_op == (words[0]>>24)&63 exactly (rdp_device.cpp:918 formula)");

    /* Triangle-shaped op word. */
    const uint32_t tri[2] = { 0x08000000u, 0x11223344u };
    CHECK(ijim_rdp_cmd_enqueue(2, tri) == 0, "rdp: enqueue triangle word pair");
    CHECK(ijim_rdp_last_op() == 0x08, "rdp: triangle op 0x08");
    uint32_t w = 0;
    CHECK(ijim_rdp_cmd_peek(3, &w) == 0 && w == 0x11223344u, "rdp: ring peek round-trips");

    /* Refusals. */
    CHECK(ijim_rdp_cmd_enqueue(0, tri) == -1, "rdp: zero-word enqueue REFUSED");
    CHECK(ijim_rdp_cmd_enqueue(2, NULL) == -1, "rdp: null words REFUSED");

    /* Overflow: all-or-nothing. */
    uint32_t big[4]; memset(big, 0xAB, sizeof(big));
    uint32_t before = ijim_rdp_cmd_count();
    /* Fill near capacity, then try to overflow. */
    while (ijim_rdp_cmd_count() + 8u < IJIM_RDP_CMDRING_CAP) {
        if (ijim_rdp_cmd_enqueue(4, big) != 0) break;
    }
    /* ORCH FIX 2026-12-01: this local was spelled `near`, which collides with the
     * legacy memory-model macro windef.h/winnt.h define for Win32 targets, so the
     * mingw cross-build of tests/ failed to parse here ("expected identifier or
     * '(' before '=' token") while native builds were blind to it. Renamed; no
     * semantic change to the all-or-nothing ring assertion. */
    uint32_t pre_overflow = ijim_rdp_cmd_count();
    uint32_t over[16]; memset(over, 0xCD, sizeof(over));
    CHECK(ijim_rdp_cmd_enqueue(16, over) == -2, "rdp: overflow REFUSED");
    CHECK(ijim_rdp_cmd_count() == pre_overflow,
          "rdp: overflow staged NOTHING (all-or-nothing ring discipline)");
    (void)before;
}

int main(void) {
    test_rsp_contract();
    test_rdp_contract();
    TEST_RESULT();
}
