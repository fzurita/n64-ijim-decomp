/* pc_savestate.h — Full-VM deterministic save states for pc_port (fiber mode).
 *
 * Captures and restores:
 *  - Guest RDRAM (4 MiB or 8 MiB at 0x80000000)
 *  - Guest KUSEG data/BSS + RCP DMEM/IMEM + MMIO register shadows
 *  - Host-resident matched_game libultra/heap globals
 *  - COP0, SP DMA, and boot_main virtual-clock / hardware queues
 *  - Cooperative fiber scheduler state + active <2 GiB fiber stacks
 *
 * Safe execution contract:
 *  - UI / CLI posts save/load requests via pc_state_request_{save,load}().
 *  - pc_hle_thread's fiber_dispatch_from() yields back to g_sched_ctx when a
 *    request is pending, so pc_state_service_pending() runs on the host
 *    scheduler stack with ZERO active guest fibers and ZERO guest locks held.
 *  - Loads read & validate the entire file (magic, version, platform, RAM size,
 *    code anchor, ELF SHA-256, payload CRC-32) before mutating any live state.
 */
#ifndef PC_SAVESTATE_H
#define PC_SAVESTATE_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    /* Serialize/deserialize boot_main + matched_game host state blob.
     * On save: allocate *out_buf via malloc() and set *out_len (return 0 ok).
     * On load: validate & restore from (buf, len) (return 0 ok). */
    int (*boot_state_save)(uint8_t **out_buf, size_t *out_len);
    int (*boot_state_load)(const uint8_t *buf, size_t len);
    /* Query current metadata for header validation. */
    uint32_t (*get_ram_bytes)(void);
    uint32_t (*get_vi_ticks)(void);
    void (*get_elf_sha256)(char out_hex64[65]);
    /* Post-load host cleanup (reset pacing epoch, clear audio stream, etc.). */
    void (*post_load_hook)(void);
} pc_savestate_hooks_t;

void pc_savestate_register_hooks(const pc_savestate_hooks_t *hooks);

/* Direct save/load (MUST be called only from g_sched_ctx with no active fibers).
 * Returns 0 on success, <0 on error (writes human-readable reason into err_buf). */
int pc_savestate_save_file(const char *path, char *err_buf, size_t err_sz);
int pc_savestate_load_file(const char *path, char *err_buf, size_t err_sz);

/* Thread-safe UI/CLI request queue (posted by RT64 draw thread or CLI trigger,
 * drained by pc_hle_fiber_run on g_sched_ctx). slot = 0..9 for quick slots,
 * or -1 for custom file path. */
void pc_state_request_save(const char *path, int slot);
void pc_state_request_load(const char *path, int slot);
int  pc_state_request_pending(void);
void pc_state_service_pending(void);

/* Pop last completed request result for UI toast display.
 * Returns 1 if a new result was popped, 0 if none. */
int  pc_state_poll_result(char *msg_out, unsigned msg_sz, int *is_error_out);

/* Resolve default slot path: <data_dir>/states/slot_<N>.ck (N clamped 0..9). */
void pc_state_slot_path(const char *data_dir, int slot, char *out, unsigned out_sz);

/* Inspect a .ck file header for UI slot metadata (returns 1 if valid header). */
int  pc_state_peek_header(const char *path, uint32_t *vi_out, uint32_t *ram_out);

#ifdef __cplusplus
}
#endif

#endif /* PC_SAVESTATE_H */
