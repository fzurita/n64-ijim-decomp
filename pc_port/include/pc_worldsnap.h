/* pc_worldsnap.h — Cross-version, cross-platform Semantic World Snapshots
 * ("IJWORLD1") for the native PC port of Indiana Jones and the Infernal Machine.
 *
 * Unlike full-VM fiber/RAM dumps ("IJPCSTAT"), a World Snapshot serializes only
 * logical Sith engine state (level ID, clock, EngineGameState, inventory, player/
 * weapon/whip/vehicle controls, sectors/surfaces/overrides/portals/fog/tints,
 * live SithThings + sub-blocks, SithAI/awareness/waypoints, SithAnimate, cameras,
 * COG VM variables/timers/callstacks, and delayed timer queue) with all guest
 * pointers converted to stable semantic IDs and all function pointers mapped to
 * stable enum IDs.
 *
 * Consequence:
 *  - Works across any binary rebuild, compiler upgrade, or feature addition.
 *  - Works identically across Linux x86-64 and Windows x86-64.
 *  - Can be loaded from gameplay (same level or cross-level), pause menu,
 *    title screen, boot logos, or level select.
 */
#ifndef PC_WORLDSNAP_H
#define PC_WORLDSNAP_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

#define PC_WORLDSNAP_MAGIC   "IJWORLD1"
#define PC_WORLDSNAP_VERSION 1u

typedef struct {
    char     magic[8];
    uint32_t version;
    uint32_t level_id;
    uint32_t game_time_ms;
    uint32_t cur_frame;
    uint16_t player_hp;
    uint16_t player_max_hp;
    uint16_t treasures_found;
    uint16_t active_things;
    uint32_t payload_len;
    uint32_t payload_crc32;
    char     level_name[32];
    uint32_t reserved[14];
} pc_worldsnap_hdr_t;

/* Peek an IJWORLD1 file header (returns 1 if valid IJWORLD1, 0 otherwise). */
int pc_worldsnap_peek_header(const char *path, pc_worldsnap_hdr_t *out_hdr);

/* Human-readable level display name for level_id 0..16. */
const char *pc_worldsnap_level_name(uint32_t level_id);

/* Thread-safe requests from UI / pc_savestate.c:
 * - request_save queues a semantic save for the next clean gameplay frame.
 * - request_load validates the file + CRC-32 immediately and queues a clean
 *   level load + hydration (works from gameplay, pause menu, title, or level select). */
int pc_worldsnap_request_save(const char *path, int slot, char *err_buf, size_t err_sz);
int pc_worldsnap_request_load(const char *path, int slot, char *err_buf, size_t err_sz);

/* Query whether a World Snapshot load is pending or actively reloading. */
int pc_worldsnap_load_pending(void);
int pc_worldsnap_is_hydrating(void);
int pc_worldsnap_in_gameplay(void);

/* Hook called on entry/exit of poll_mode_progress() (mode5_boot_resource_load.c). */
void pc_worldsnap_set_in_gameplay(int in_gameplay);

/* Hook called once per frame at the top of poll_mode_progress()'s while (1) loop
 * (outside sithMain_TickFrame / sithRender_RenderScene / scene_mutex_lock).
 * Handles pending saves directly and, for pending loads, prepares mode_cell_ptr
 * and returns 1 to instruct poll_mode_progress() to tear down & reload the level. */
int pc_worldsnap_poll_frame(void *scene_ctx, void *boot_ctx_buf);

/* Hook called in engine_boot_main.c (title/logo/level-select transitions).
 * If a load is pending, writes *out_level_id = target level, transitions to
 * hydrating state, and returns 1 so engine_game_main jumps directly into
 * poll_mode_progress(). */
int pc_worldsnap_prepare_boot_jump(int32_t *out_level_id);

/* Hook called inside scene_boot_march() (named_res.c) right where
 * send_level_reset_messages_to_cogs() would normally run.
 * If hydrating a snapshot: restores the full world state into the freshly-loaded
 * level, triggers PVS streaming for the restored camera/player, posts UI toast,
 * and returns 1 (caller skips send_level_reset_messages_to_cogs()).
 * Otherwise returns 0 (normal retail level boot). */
int pc_worldsnap_on_level_boot(void);

/* Callback into pc_savestate.c to publish a toast notification to the UI. */
void pc_savestate_post_result(int is_error, const char *msg);
/* Callback into pc_savestate.c to invoke post_load_hook (audio flush, pacing reset). */
void pc_savestate_notify_post_load(void);

#ifdef __cplusplus
}
#endif

#endif /* PC_WORLDSNAP_H */
