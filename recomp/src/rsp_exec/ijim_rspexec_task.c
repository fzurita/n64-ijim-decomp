/* ijim_rspexec task layer: DMEM task-record layout + boot handshake + the
 * §6 machine-checkable witness line (governance item 51 floor).
 *
 * MEASURED layout base (provenance row task.record.addr): the guest lands a
 * 48-byte task record at DMEM 0xFC0 via the SP-DMA trio recorded at
 * sp_stream seq 644577-644599 (DRAM 0x6ad50 -> pbus 0x04000FC0, len 0x3F).
 * Captured words (caps/P4v2/dmem_anchor0.bin @0xFC0, re-hashed by the walk
 * suite):
 *   00000001 00000000 400371b0 00001000
 *   000371b0 00001000 00047610 000000ec
 *   00000000 00000400 006f1000 006f7ff0
 * Field NAMING stays a NAMED UNKNOWN (TODO(RSP-TASKTYPE-LAYOUT)): word0
 * carries the value the lane brief + rspEmbeddedSemanticsP3 §6 read as the
 * task type (0x1, GFX); under a libultra OSTask-head reading word0 would be
 * flags and word1 (0x0) the type. We carry the RAW words so both readings
 * remain auditable, and the witness quotes word0 as measured.
 *
 * The boot handshake rule (provenance row boot.pc.mask): the guest writes
 * SP_PC_REG <= 0x04001000; the cited write law (io.cpp:194) keeps only
 * bits(0,11)&~3, so the latched PC is 0 => execution starts at IMEM word 0.
 */
#include <stdio.h>
#include <string.h>

#include "rsp_exec/ijim_rspexec.h"
#include "rsp_exec/ijim_rspexec_internal.h"

#define TASK_RECORD_DMEM 0xFC0u   /* MEASURED row task.record.addr          */

static struct {
    int      consumed;             /* rsp_intf consume observed this epoch  */
    ijim_ostask_t submitted;       /* the record the guest submitted (ours) */
    char     sha[65];              /* cached ucode payload sha              */
    int      sha_ready;
} TASK;

void ijim_rspexec_task_reset(void) { memset(&TASK, 0, sizeof TASK); }

int ijim_rspexec_task_record_read(ijim_rspexec_task_record_t *out)
{
    if (!out) return -1;
    if (!ijim_rspexec_is_armed()) return -1;
    for (int i = 0; i < 12; i++)
        out->raw[i] = rspex_dmem_word(TASK_RECORD_DMEM + (uint32_t)i * 4u);
    out->word0 = out->raw[0];
    return 0;
}

/* The driver calls this ONLY after ijim_rsp_task_consume() returned 0 with
 * the record (consumption is the existing rsp_intf path — carried fields,
 * never discarded; see rsp_intf.h contract). */
void ijim_rspexec_task_note_consumed(const ijim_ostask_t *rec)
{
    if (!rec) return;
    TASK.submitted = *rec;
    TASK.consumed = 1;
    TASK.sha_ready = 0;
    {
        char ln[192];
        snprintf(ln, sizeof ln,
                 "[rspexec][task] consumed record type=0x%08x ucode=0x%08x "
                 "ucode_data=0x%08x data=0x%08x size=0x%08x",
                 rec->type, rec->ucode, rec->ucode_data,
                 rec->data_ptr, rec->data_size);
        rx_exec_log(ln);
    }
}

int ijim_rspexec_task_consumed(void) { return TASK.consumed; }

/* §6 witness line. Fields (governance item 51 machine-checkable floor,
 * quoted literally from rspEmbeddedSemanticsP3 §6):
 *   type             <- DMEM task record word0 OUR SP-DMA landed
 *   ucode_sha256     <- sha256 over the payload bytes OUR SP-DMA model
 *                       actually wrote into IMEM (BE-composed, capture order)
 *   consumed         <- the rsp_intf consume return path
 *   retQueue_woken   <- a genuinely blocked consumer woke after our
 *                       OS_EVENT_SP post
 *   cycle_count      <- accumulated simulated cycles (SIMULATED-CLOCK law)
 * Returns 1 and fills `out` iff EVERY floor field is authentic (a missing
 * field refuses rather than printing a hollow witness). */
int ijim_rspexec_format_witness(char out[256])
{
    const ijim_rspexec_task_record_t rec = { {0}, 0 };
    ijim_rspexec_task_record_t live;
    (void)rec;
    if (ijim_rspexec_task_record_read(&live) != 0) return 0;
    const ijim_rspexec_ucode_tap_t *tap = ijim_rspexec_ucode_tap();
    if (!tap->complete) return 0;              /* ucode payload incomplete */
    if (!TASK.consumed) return 0;
    if (!ijim_rspexec_retqueue_woken()) return 0;
    if (ijim_rspexec_cycle_count() == 0) return 0;
    if (!TASK.sha_ready) {
        extern void ijim_sha256_hex(const void *, size_t, char *);
        ijim_sha256_hex(tap->bytes, tap->count, TASK.sha);
        TASK.sha[64] = 0;
        TASK.sha_ready = 1;
    }
    snprintf(out, 256,
             IJIM_RSPEXEC_WITNESS_PREFIX
             " type=0x%08x type_label=GFX(word0@0xFC0,P3§6-reading;"
             " TODO(RSP-TASKTYPE-LAYOUT))"
             " ucode_sha256=%s ucode_bytes=%zu"
             " consumed=1 retQueue_woken=1 cycle_count=%llu",
             (unsigned)live.word0, TASK.sha, tap->count,
             (unsigned long long)ijim_rspexec_cycle_count());
    return 1;
}
