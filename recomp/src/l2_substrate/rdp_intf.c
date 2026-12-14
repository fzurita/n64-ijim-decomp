/* ijim_v2 — L2 RDP interface contract — implementation.
 *
 * Staging ring for the u32 command stream. NO renderer is linked here;
 * see rdp_intf.h for the parallelRdpFeasibilityP2 contract citations and
 * the TODO(RDP-RENDERER) attach point.
 */
#include "l2_substrate/rdp_intf.h"

static uint32_t g_rdp_ring[IJIM_RDP_CMDRING_CAP];
static uint32_t g_rdp_head;   /* next write slot */
static uint32_t g_rdp_n;      /* staged words */
static int      g_rdp_last_op = -1;

/* COMPILE-TIME CONTRACT CHECK: our enqueue must be assignable to the
 * pinned contract function-pointer type (num_words, const uint32_t *words).
 * If the seam shape drifts, the build fails here. */
static ijim_rdp_cmd_enqueue_fn g_rdp_contract_check = ijim_rdp_cmd_enqueue;

void ijim_rdp_init(void) {
    g_rdp_head = 0;
    g_rdp_n = 0;
    g_rdp_last_op = -1;
    /* Reference the contract check so it is not dead-stripped silently. */
    (void) g_rdp_contract_check;
}

int ijim_rdp_cmd_enqueue(uint32_t num_words, const uint32_t *words) {
    if (!words || num_words == 0u) return -1;
    if (g_rdp_n + num_words > IJIM_RDP_CMDRING_CAP) return -2;  /* all-or-nothing */

    for (uint32_t i = 0; i < num_words; i++) {
        g_rdp_ring[g_rdp_head] = words[i];
        g_rdp_head = (g_rdp_head + 1u) % IJIM_RDP_CMDRING_CAP;
    }
    g_rdp_n += num_words;
    /* Contract dispatch formula (rdp_device.cpp:918): op = (words[0]>>24)&63 */
    g_rdp_last_op = (int)((words[0] >> 24) & 63u);
    return 0;
}

uint32_t ijim_rdp_cmd_count(void) { return g_rdp_n; }

int ijim_rdp_cmd_peek(uint32_t i, uint32_t *word_out) {
    if (!word_out || i >= g_rdp_n) return -1;
    const uint32_t start = (g_rdp_head + IJIM_RDP_CMDRING_CAP - g_rdp_n)
                          % IJIM_RDP_CMDRING_CAP;
    *word_out = g_rdp_ring[(start + i) % IJIM_RDP_CMDRING_CAP];
    return 0;
}

int ijim_rdp_last_op(void) { return g_rdp_last_op; }

int ijim_rdp_scanout_ready(void) { return 0; }  /* TODO(RDP-RENDERER): N-A, never faked */
