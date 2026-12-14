/* ijim_v2 — L2 RSP interface contract — implementation.
 *
 * Carries real OSTask records into a pending log (no discard — see rsp_intf.h
 * for the legacy im_picomp contrast). Posts NO events: no executor exists
 * yet, and a self-posted OS_EVENT_SP would be a fake witness.
 */
#include "l2_substrate/rsp_intf.h"

#include <string.h>

static ijim_ostask_t g_rsp_log[IJIM_RSP_TASKLOG_CAP];
static int g_rsp_head;   /* oldest pending */
static int g_rsp_n;      /* pending count */

void ijim_rsp_init(void) {
    memset(g_rsp_log, 0, sizeof(g_rsp_log));
    g_rsp_head = 0;
    g_rsp_n = 0;
}

int ijim_rsp_task_submit(const ijim_ostask_t *task) {
    if (!task) return -1;
    /* Carrying means checking: at least one known task-type bit must be set. */
    if ((task->type & (IJIM_M_AUDTASK | IJIM_M_GFXTASK)) == 0u) return -2;
    if (g_rsp_n >= IJIM_RSP_TASKLOG_CAP) return -3;

    const int slot = (g_rsp_head + g_rsp_n) % IJIM_RSP_TASKLOG_CAP;
    g_rsp_log[slot] = *task;   /* FULL COPY — the anti-discard act itself */
    g_rsp_n++;
    return 0;
}

int ijim_rsp_task_count(void) { return g_rsp_n; }

int ijim_rsp_task_peek(int idx, ijim_ostask_t *out) {
    if (!out || idx < 0 || idx >= g_rsp_n) return -1;
    *out = g_rsp_log[(g_rsp_head + idx) % IJIM_RSP_TASKLOG_CAP];
    return 0;
}

int ijim_rsp_task_consume(ijim_ostask_t *out) {
    if (g_rsp_n == 0) return -1;
    if (out) *out = g_rsp_log[g_rsp_head];
    g_rsp_head = (g_rsp_head + 1) % IJIM_RSP_TASKLOG_CAP;
    g_rsp_n--;
    return 0;
}
