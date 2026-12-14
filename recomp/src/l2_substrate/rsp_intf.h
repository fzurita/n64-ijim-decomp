/* ijim_v2 — L2 RSP interface — INTERFACE CONTRACT ONLY (Phase 1b: contract,
 * not executor).
 *
 * This header + module define the seam through which guest OSTask records reach
 * the (Phase-2) RSP LLE core. The contract's whole point is that the REAL
 * OSTask fields are CARRIED, never discarded:
 *
 *   ANTI-PATTERN CONTRAST (legacy, G-OSTASK-FLOOR motivation):
 *   the legacy SP launch path acks at the SP_STATUS register seam
 *   (~/git_repos/indiana_jones/rebuild/shim/im_picomp.c — "a genuine
 *   UNHALT-PAIR STATUS write ... arms an ack", docs/picompleter_impl_
 *   2026-10-31.md) and its =2 SUBMIT-census model was measured
 *   downstream-INVISIBLE and deleted. Net effect there: the submitted task
 *   record's identity (type/ucode/ucode_data/data_ptr/data_size) never
 *   reached a consumer. v2 must never repeat that: a task that "ran" without
 *   its fields being carried is not witnessed.
 *
 * CONTRACT (this phase):
 *   - ijim_rsp_task_submit() COPIES the full ijim_ostask_t record into a
 *     pending-task log (compile-time _Static_assert pins the record shape so
 *     all five real OSTask fields are structurally carried).
 *   - The Phase-2 LLE core consumes the log via ijim_rsp_task_peek/consume.
 *   - NO OS_EVENT_SP / OS_EVENT_DP is posted by this module: there is no
 *     executor yet, and a self-posted completion would be a fake witness.
 *     G-OSTASK-FLOOR therefore stays N-A until authentic execution exists.
 *   - TODO(RSP-LLE-CORE): F5Indi_Naboo / MusyX execution (Risk R2) plugs
 *     in at this seam in Phase 2; DMEM task-record layout and yield/resume
 *     cadence are R2 open items, not modeled here.
 */
#ifndef IJIM_V2_RSP_INTF_H
#define IJIM_V2_RSP_INTF_H

#include <stdint.h>
#include <stddef.h>

/* M_GFXTASK / M_AUDTASK task-type bits (libultra). */
#define IJIM_M_AUDTASK 1
#define IJIM_M_GFXTASK 2

/* The task record the guest submits via osSpTaskLoad/osSpTaskStartGo.
 * Field set mirrors the real OSTask head fields (type, ucode, ucode_data,
 * data_ptr, data_size) — carried, not discarded. */
typedef struct {
    uint32_t type;        /* M_GFXTASK | M_AUDTASK */
    uint32_t ucode;       /* ucode text VAddr (F5Indi_Naboo / MusyX) */
    uint32_t ucode_data;  /* ucode data VAddr */
    uint32_t data_ptr;    /* display list / audio list VAddr */
    uint32_t data_size;   /* bytes */
} ijim_ostask_t;

/* COMPILE-TIME CONTRACT CHECKS: the record must carry all five fields as
 * distinct u32 slots in fixed order. If anyone reshapes the record, the
 * build fails here rather than silently dropping a field at the seam. */
_Static_assert(sizeof(ijim_ostask_t) == 5u * sizeof(uint32_t),
              "ijim_ostask_t must carry exactly the 5 real OSTask head fields");
_Static_assert(offsetof(ijim_ostask_t, type)       == 0u,  "type at offset 0");
_Static_assert(offsetof(ijim_ostask_t, ucode)      == 4u,  "ucode at offset 4");
_Static_assert(offsetof(ijim_ostask_t, ucode_data) == 8u,  "ucode_data at offset 8");
_Static_assert(offsetof(ijim_ostask_t, data_ptr)   == 12u, "data_ptr at offset 12");
_Static_assert(offsetof(ijim_ostask_t, data_size)  == 16u, "data_size at offset 16");

#define IJIM_RSP_TASKLOG_CAP 32

void ijim_rsp_init(void);

/* Submit a task record. The record is COPIED into the pending log (no
 * discard). Returns 0 on success, -1 null task, -2 type has no known
 * task bit (a record that carries no recognizable task type is refused —
 * carrying means checking), -3 log full. */
int ijim_rsp_task_submit(const ijim_ostask_t *task);

/* Number of submitted (pending) task records. */
int ijim_rsp_task_count(void);

/* Copy pending record idx into *out. Returns 0 on success, -1 out-of-range. */
int ijim_rsp_task_peek(int idx, ijim_ostask_t *out);

/* Remove the oldest pending record (Phase-2 executor consumption path).
 * Returns 0 on success, -1 empty. */
int ijim_rsp_task_consume(ijim_ostask_t *out);

#endif /* IJIM_V2_RSP_INTF_H */
