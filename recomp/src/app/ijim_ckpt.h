/* ijim_v2 — Dev-only deterministic emulator checkpoint save/load.
 *
 * Allows fast inner-loop debugging of late-boot / gameplay walls by saving a
 * complete machine snapshot at a chosen simulated tick and reloading it in
 * subsequent runs to skip the cold-boot prefix.
 *
 * DOCTRINE BOUNDARY:
 *   - Purely CLI-driven (--save-ckpt=PATH, --save-ckpt-tick=N,
 *     --save-ckpt-exit, --load-ckpt=PATH). ZERO getenv knobs, ZERO signals,
 *     ZERO host wall-clock reads.
 *   - Default boots (flags absent) execute ZERO bytes of checkpoint code and
 *     emit ZERO stdout/stderr bytes.
 *   - Dev-only iteration tool: NEVER replaces cold boots from t=0 for final
 *     merge certification or regression gates.
 *   - Host C call stacks (os_green ucontexts/fibers) are NOT serialized;
 *     save waits for a clean green-slot boundary (frozen_count == 0) up to a
 *     bounded grace window, and load abandons all green slots cleanly so
 *     threads resume from guest RAM TCB contexts.
 */
#ifndef IJIM_V2_APP_CKPT_H
#define IJIM_V2_APP_CKPT_H

#include <stddef.h>
#include <stdint.h>

#include "exec_core/ijim_recomp_contract.h"
#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/si.h"
#include "l2_substrate/vi.h"

#define IJIM_CKPT_VERSION 1u

/* Error / status codes (loud refusal on any mismatch or corruption). */
typedef enum {
    IJIM_CKPT_OK = 0,
    IJIM_CKPT_ERR_ARG,
    IJIM_CKPT_ERR_IO,
    IJIM_CKPT_ERR_MAGIC,
    IJIM_CKPT_ERR_VERSION,
    IJIM_CKPT_ERR_MD5,
    IJIM_CKPT_ERR_CHECKSUM,
    IJIM_CKPT_ERR_TRUNCATED,
    IJIM_CKPT_ERR_MISSING_CHUNK,
    IJIM_CKPT_ERR_SUBSYSTEM
} ijim_ckpt_rc_t;

const char *ijim_ckpt_rc_name(ijim_ckpt_rc_t rc);

/* Strictly parse an unsigned decimal tick operand (> 0, digits only, no sign,
 * no whitespace, no suffix, no u64 overflow). Returns 0 on success, -1 bad. */
int ijim_ckpt_parse_u64(const char *s, uint64_t *out);

/* App composition-root state serialized inside the MAIN chunk. */
typedef struct {
    uint32_t ctx_owner_tcb;
    int      cont_armed;
    uint32_t cont_pc;
    uint32_t cont_last_pc;
    unsigned cont_run;
    uint32_t thaw_word;
    uint32_t thaw_word_tcb;

    /* cu17_state_snap_t fields (unpacked explicitly as fixed-width scalars) */
    uint32_t cont_snap_mi;
    uint32_t cont_snap_mask;
    uint64_t cont_snap_int_taken;
    int32_t  cont_snap_vi_w;
    int32_t  cont_snap_pi_w;
    uint64_t cont_snap_sw;
    uint64_t cont_snap_eret;
    uint64_t cont_snap_tx;

    /* MI / device edge cursors */
    uint32_t vi_seen_n;
    uint64_t pi_seen_n;
    uint64_t sp_seen_n;
    uint64_t dp_seen_n;
    uint64_t dpcc_fs_seen;
    uint64_t dpcc_real_seen;
    uint64_t si_pif_seen_n;
    uint64_t rsp_last_tick;
    uint64_t dpc_kick_seen;

    /* g_rsp_retq ring contents (event IDs encoded as integer tokens) */
    uint64_t rsp_retq_ring[IJIM_MESGQ_CAP];
    int32_t  rsp_retq_head;
    int32_t  rsp_retq_tail;
    int32_t  rsp_retq_count;

    /* VI presentation quiescence tracking (rc=51) */
    uint64_t viq_frames;
    uint64_t viq_last_frame_tick;
    uint32_t viq_last_ctrl;
    uint32_t viq_last_fb;
    uint32_t viq_last_width;

    /* Interrupt / starvation counters */
    uint64_t int_taken;
    uint64_t int_completed;
    uint32_t s811_pend_word;
    uint64_t s811_pend_start;
    uint64_t s811_seen_taken;

    /* Device bridge register shadow latches (0x200 / 4 = 128 words each) */
    uint32_t pi_lat_last[128];
    int32_t  pi_lat_seen[128];
    uint32_t vi_lat_last[128];
    int32_t  vi_lat_seen[128];

    /* Last observed entry PC + per-thread entry map (interrupt EPC source) */
    uint32_t last_enter_pc;
    uint32_t ea19_tcb[16];
    uint32_t ea19_pc[16];

    /* Devwin witness cursor + step counters */
    uint32_t dw_seen;
    uint64_t steps;
    uint64_t entered;
} ijim_ckpt_main_t;

/* Live target handles passed to save/load. */
typedef struct {
    const char      *rom_md5_hex;  /* 32-char retail ROM MD5 hex string       */
    ijim_mem_t      *mem;
    ijim_clock_t    *clock;
    recomp_context  *ctx;
    ijim_vi_state_t *vi;
    ijim_si_state_t *si;
    ijim_ckpt_main_t *app;
} ijim_ckpt_env_t;

/* Save a complete deterministic checkpoint to `path` (written via `path.tmp`
 * and renamed atomically). */
ijim_ckpt_rc_t ijim_ckpt_save(const char *path, const ijim_ckpt_env_t *env);

/* Validate and load a checkpoint from `path`. Refuses loudly without mutating
 * emulator state on any header, MD5, checksum, or structural failure. */
ijim_ckpt_rc_t ijim_ckpt_load(const char *path, const ijim_ckpt_env_t *env,
                              uint64_t *saved_tick_out);

#endif /* IJIM_V2_APP_CKPT_H */
