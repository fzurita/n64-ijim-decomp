/* ijim_v2 — App-level checkpoint glue (included by src/app/main.c).
 * Keeps checkpoint packing/unpacking/save/load out of main.c's 2 MiB gate scan
 * budget while preserving direct access to main.c's file-static globals. */
#ifndef IJIM_V2_APP_CKPT_GLUE_H
#define IJIM_V2_APP_CKPT_GLUE_H

/* Grace windows for clean/resumable checkpoint save boundaries:
 * - While live_frozen > 0 and elapsed < GREEN_GRACE, wait for live_frozen == 0
 *   (strictest: zero abandoned host C stacks, 100% bit-exact).
 * - If live_frozen stays > 0 past GREEN_GRACE (e.g. a permanently active worker
 *   preempted mid-body every VI), wait up to RESUMABLE_GRACE for the first step
 *   boundary where EVERY live frozen slot is parked at a mapped PC (+ mapped or
 *   zero RA), so --load-ckpt resumes cleanly instead of hitting rc=42.
 * - Zombie frozen slots (dead/freed TCBs whose state/queue are no longer valid
 *   libultra lifecycle fields) never block saving. */
#define IJIM_CKPT_GREEN_GRACE_TICKS     2000000ull
#define IJIM_CKPT_RESUMABLE_GRACE_TICKS 20000000ull

typedef struct {
    const char *save_path;
    uint64_t    save_tick;
    int         save_exit;
    int         save_done;
    const char *load_path;
} ijim_ckpt_cli_t;

/* Returns: 1 = handled argv[ai], 0 = not a ckpt flag, -1 = bad operand. */
static int ckpt_parse_arg(const char *arg, ijim_ckpt_cli_t *cli)
{
    if (strncmp(arg, "--save-ckpt=", 12) == 0 && arg[12]) {
        cli->save_path = arg + 12;
        return 1;
    }
    if (strncmp(arg, "--save-ckpt-tick=", 17) == 0) {
        if (ijim_ckpt_parse_u64(arg + 17, &cli->save_tick) != 0) {
            fprintf(stderr, "[ckpt] BAD-OPERAND %s: requires unsigned decimal N > 0\n", arg);
            return -1;
        }
        return 1;
    }
    if (strcmp(arg, "--save-ckpt-exit") == 0) {
        cli->save_exit = 1;
        return 1;
    }
    if (strncmp(arg, "--load-ckpt=", 12) == 0 && arg[12]) {
        cli->load_path = arg + 12;
        return 1;
    }
    return 0;
}

static int ckpt_validate_cli(const ijim_ckpt_cli_t *cli)
{
    if ((cli->save_path != NULL) != (cli->save_tick != 0ull)) {
        fprintf(stderr, "[ckpt] BAD-ARGS: --save-ckpt=PATH and --save-ckpt-tick=N "
                        "must be specified together\n");
        return -1;
    }
    if (cli->save_exit && !cli->save_path) {
        fprintf(stderr, "[ckpt] BAD-ARGS: --save-ckpt-exit requires --save-ckpt=PATH "
                        "and --save-ckpt-tick=N\n");
        return -1;
    }
    return 0;
}

static void ckpt_pack_main(ijim_ckpt_main_t *out, uint64_t steps, uint64_t entered)
{
    memset(out, 0, sizeof(*out));
    out->ctx_owner_tcb       = g_ctx_owner_tcb;
    out->cont_armed          = g_cont_armed;
    out->cont_pc             = g_cont_pc;
    out->cont_last_pc        = g_cont_last_pc;
    out->cont_run            = g_cont_run;
    out->thaw_word           = g_thaw_word;
    out->thaw_word_tcb       = g_thaw_word_tcb;
    out->cont_snap_mi        = g_cont_last_state.mi;
    out->cont_snap_mask      = g_cont_last_state.mask;
    out->cont_snap_int_taken = (uint64_t)g_cont_last_state.int_taken;
    out->cont_snap_vi_w      = (int32_t)g_cont_last_state.vi_w;
    out->cont_snap_pi_w      = (int32_t)g_cont_last_state.pi_w;
    out->cont_snap_sw        = (uint64_t)g_cont_last_state.sw;
    out->cont_snap_eret      = (uint64_t)g_cont_last_state.eret;
    out->cont_snap_tx        = (uint64_t)g_cont_last_state.tx;
    out->vi_seen_n           = (uint32_t)g_vi_seen_n;
    out->pi_seen_n           = g_pi_seen_n;
    out->sp_seen_n           = g_sp_seen_n;
    out->dp_seen_n           = g_dp_seen_n;
    out->dpcc_fs_seen        = g_dpcc_fs_seen;
    out->dpcc_real_seen      = g_dpcc_real_seen;
    out->si_pif_seen_n       = g_si_pif_seen_n;
    out->rsp_last_tick       = g_rsp_last_tick;
    out->dpc_kick_seen       = g_dpc_kick_seen;
    for (int i = 0; i < IJIM_MESGQ_CAP; i++)
        out->rsp_retq_ring[i] = (uint64_t)(uintptr_t)g_rsp_retq.ring[i];
    out->rsp_retq_head       = (int32_t)g_rsp_retq.head;
    out->rsp_retq_tail       = (int32_t)g_rsp_retq.tail;
    out->rsp_retq_count      = (int32_t)g_rsp_retq.count;
    out->viq_frames          = g_viq_frames;
    out->viq_last_frame_tick = g_viq_last_frame_tick;
    out->viq_last_ctrl       = g_viq_last_ctrl;
    out->viq_last_fb         = g_viq_last_fb;
    out->viq_last_width      = g_viq_last_width;
    out->int_taken           = g_int_taken;
    out->int_completed       = g_int_completed;
    out->s811_pend_word      = g_s811_pend_word;
    out->s811_pend_start     = g_s811_pend_start;
    out->s811_seen_taken     = g_s811_seen_taken;
    for (unsigned i = 0; i < 128u; i++) {
        out->pi_lat_last[i] = g_pi_lat.last[i];
        out->pi_lat_seen[i] = (int32_t)g_pi_lat.seen[i];
        out->vi_lat_last[i] = g_vi_lat.last[i];
        out->vi_lat_seen[i] = (int32_t)g_vi_lat.seen[i];
    }
    out->last_enter_pc       = g_last_enter_pc;
    for (unsigned i = 0; i < EA19_OWNER_N; i++) {
        out->ea19_tcb[i] = g_ea19_owner_entry[i].tcb;
        out->ea19_pc[i]  = g_ea19_owner_entry[i].pc;
    }
    out->dw_seen             = (uint32_t)g_dw_seen;
    out->steps               = steps;
    out->entered             = entered;
}

static void ckpt_unpack_main(const ijim_ckpt_main_t *in, uint64_t *entered_out)
{
    g_ctx_owner_tcb             = in->ctx_owner_tcb;
    g_cont_armed                = in->cont_armed;
    g_cont_pc                   = in->cont_pc;
    g_cont_last_pc              = in->cont_last_pc;
    g_cont_run                  = in->cont_run;
    g_thaw_word                 = in->thaw_word;
    g_thaw_word_tcb             = in->thaw_word_tcb;
    g_cont_last_state.mi        = in->cont_snap_mi;
    g_cont_last_state.mask      = in->cont_snap_mask;
    g_cont_last_state.int_taken = (unsigned long long)in->cont_snap_int_taken;
    g_cont_last_state.vi_w      = (int)in->cont_snap_vi_w;
    g_cont_last_state.pi_w      = (int)in->cont_snap_pi_w;
    g_cont_last_state.sw        = (unsigned long long)in->cont_snap_sw;
    g_cont_last_state.eret      = (unsigned long long)in->cont_snap_eret;
    g_cont_last_state.tx        = (unsigned long long)in->cont_snap_tx;
    g_vi_seen_n                 = (unsigned)in->vi_seen_n;
    g_pi_seen_n                 = in->pi_seen_n;
    g_sp_seen_n                 = in->sp_seen_n;
    g_dp_seen_n                 = in->dp_seen_n;
    g_dpcc_fs_seen              = in->dpcc_fs_seen;
    g_dpcc_real_seen            = in->dpcc_real_seen;
    g_si_pif_seen_n             = in->si_pif_seen_n;
    g_rsp_last_tick             = in->rsp_last_tick;
    g_dpc_kick_seen             = in->dpc_kick_seen;
    ijim_mq_init(&g_rsp_retq);
    for (int i = 0; i < IJIM_MESGQ_CAP; i++)
        g_rsp_retq.ring[i] = (void *)(uintptr_t)in->rsp_retq_ring[i];
    g_rsp_retq.head             = (int)in->rsp_retq_head;
    g_rsp_retq.tail             = (int)in->rsp_retq_tail;
    g_rsp_retq.count            = (int)in->rsp_retq_count;
    g_rsp_retq.nwait            = 0;
    g_viq_frames                = in->viq_frames;
    g_viq_last_frame_tick       = in->viq_last_frame_tick;
    g_viq_last_ctrl             = in->viq_last_ctrl;
    g_viq_last_fb               = in->viq_last_fb;
    g_viq_last_width            = in->viq_last_width;
    g_int_taken                 = in->int_taken;
    g_int_completed             = in->int_completed;
    g_s811_pend_word            = in->s811_pend_word;
    g_s811_pend_start           = in->s811_pend_start;
    g_s811_seen_taken           = in->s811_seen_taken;
    for (unsigned i = 0; i < 128u; i++) {
        g_pi_lat.last[i] = in->pi_lat_last[i];
        g_pi_lat.seen[i] = (int)in->pi_lat_seen[i];
        g_vi_lat.last[i] = in->vi_lat_last[i];
        g_vi_lat.seen[i] = (int)in->vi_lat_seen[i];
    }
    g_last_enter_pc             = in->last_enter_pc;
    for (unsigned i = 0; i < EA19_OWNER_N; i++) {
        g_ea19_owner_entry[i].tcb = in->ea19_tcb[i];
        g_ea19_owner_entry[i].pc  = in->ea19_pc[i];
    }
    g_dw_seen                   = (unsigned)ijim_devwin_access_count();
    g_vi_spool_seen             = 0ull;
    g_pi_spool_seen             = 0ull;
    g_si_spool_seen             = 0ull;
    g_sync_last_epoch           = 0ull;
    g_sync_last_wseq            = 0xFFFFFFFFFFFFFFFFull;
    g_svc_epoch++;
    if (entered_out) *entered_out = in->entered;
}

static int ckpt_do_load(const char *path, const char *rom_md5,
                        recomp_context *ctx, uint64_t *entered_out)
{
    ijim_ckpt_main_t ck_app;
    memset(&ck_app, 0, sizeof(ck_app));
    ijim_ckpt_env_t env = {
        .rom_md5_hex = rom_md5, .mem = &g_mem, .clock = &g_clock,
        .ctx = ctx, .vi = &g_vi, .si = &g_si, .app = &ck_app,
    };
    uint64_t loaded_tick = 0ull;
    ijim_ckpt_rc_t lrc = ijim_ckpt_load(path, &env, &loaded_tick);
    if (lrc != IJIM_CKPT_OK) {
        fprintf(stderr, "[ckpt] FATAL LOAD-REFUSED path=%s rc=%s(%d)\n",
                path, ijim_ckpt_rc_name(lrc), (int)lrc);
        return -1;
    }
    ckpt_unpack_main(&ck_app, entered_out);
    ijim_exec_fastmem_refresh();
    mi_poll_refold_ip(0xFFu);
    fprintf(stderr, "[ckpt] LOADED path=%s tick=%llu vi_frames=%llu "
                    "running=0x%08X owner=0x%08X (dev-only fast resume)\n",
            path, (unsigned long long)g_clock.tick,
            (unsigned long long)g_viq_frames,
            (unsigned)ijim_os_running_thread(), (unsigned)g_ctx_owner_tcb);
    return 0;
}

/* [saveLoadCorruptFix _DBG] Same-session live-load trigger for headless
 * repro legs: IJIM_DBG_LIVELOAD_CKPT=<path> + IJIM_DBG_LIVELOAD_TICK=<N>
 * fires ckpt_do_load ONCE at the first between-bodies boundary with
 * g_clock.tick >= N, then runs the exact UI-LOAD invalidation tail
 * (ijim_rdp_be_invalidate_rdram_mirror). Unset => one cached-pointer test,
 * zero code executed. Diagnostic-class only; never armed on ship legs. */
static int app_dbg_liveload_poll(const char *rom_md5, recomp_context *ctx,
                                 uint64_t *entered_io)
{
    static const char *ll_path = NULL;
    static uint64_t    ll_tick = 0ull;
    static int         ll_init = 0, ll_done = 0;
    if (!ll_init) {
        ll_init = 1;
        ll_path = getenv("IJIM_DBG_LIVELOAD_CKPT");
        const char *ts = getenv("IJIM_DBG_LIVELOAD_TICK");
        if (ts && ijim_ckpt_parse_u64(ts, &ll_tick) != 0)
            ll_tick = 0ull;
        if (ll_path && ll_path[0] && ll_tick != 0ull)
            fprintf(stderr, "[saveLoadCorruptFix] DBG-LIVELOAD armed path=%s "
                            "tick=%llu\n", ll_path, (unsigned long long)ll_tick);
    }
    if (ll_done || !ll_path || ll_path[0] == '\0' || ll_tick == 0ull ||
        g_clock.tick < ll_tick)
        return 0;
    ll_done = 1;
    uint64_t entered = *entered_io;
    ijim_rdp_be_prepare_live_load();   /* mirror the UI LOAD branch exactly */
    if (ckpt_do_load(ll_path, rom_md5, ctx, &entered) != 0)
        return 0;
    *entered_io = entered;
    ijim_rdp_be_invalidate_rdram_mirror();
    fprintf(stderr, "[saveLoadCorruptFix] DBG-LIVELOAD FIRED path=%s "
                    "restored_tick=%llu\n", ll_path,
            (unsigned long long)g_clock.tick);
    return 1;
}

typedef enum {
    CKPT_SLOT_ZOMBIE        = 0, /* freed/dead TCB — never resumes            */
    CKPT_SLOT_LIVE_MAPPED   = 1, /* live TCB parked at mapped pc (+ ra)       */
    CKPT_SLOT_LIVE_UNMAPPED = 2  /* live TCB at unmapped pc/ra (rc=42 risk)   */
} ckpt_slot_class_t;

typedef struct {
    uint32_t          tcb;
    uint32_t          state;
    uint32_t          queue;
    uint32_t          pc;
    uint32_t          ra;
    const char       *pc_name;
    const char       *ra_name;
    ckpt_slot_class_t cls;
} ckpt_slot_info_t;

/* Pure read-only inspection of an os_green frozen TCB slot (zero guest/counter
 * side effects: uses ijim_mem_read32 + ijim_exec_funcs_name_at only). */
static void ckpt_inspect_frozen_slot(uint32_t tcb, ckpt_slot_info_t *out)
{
    memset(out, 0, sizeof(*out));
    out->tcb = tcb;
    uint32_t sw = 0u, q = 0u, pc = 0u, ra = 0u;
    int sw_ok = (ijim_mem_read32(&g_mem, tcb + IJIM_OST_STATE, &sw) == 0);
    int q_ok  = (ijim_mem_read32(&g_mem, tcb + IJIM_OST_QUEUE, &q)  == 0);
    int pc_ok = (ijim_mem_read32(&g_mem, tcb + IJIM_OSC_PC,    &pc) == 0);
    int ra_ok = (ijim_mem_read32(&g_mem, tcb + IJIM_OSC_RA + 4u, &ra) == 0);
    out->state = sw_ok ? ((sw >> 16) & 0xFFFFu) : 0xFFFFu;
    out->queue = q;
    out->pc    = pc;
    out->ra    = ra;

    int st_valid = sw_ok && (out->state == IJIM_OSS_STOPPED  ||
                             out->state == IJIM_OSS_RUNNABLE ||
                             out->state == IJIM_OSS_RUNNING  ||
                             out->state == IJIM_OSS_WAITING);
    uint32_t q_tmp = 0u;
    int q_valid = q_ok && (q == 0u || ijim_mem_read32(&g_mem, q, &q_tmp) == 0);
    if (!st_valid || !q_valid || !pc_ok || !ra_ok) {
        out->cls = CKPT_SLOT_ZOMBIE;
        return;
    }

    out->pc_name = ijim_exec_funcs_name_at(pc);
    out->ra_name = (ra != 0u) ? ijim_exec_funcs_name_at(ra) : "0";
    int pc_mapped = (out->pc_name != NULL);
    int ra_mapped = (ra == 0u || out->ra_name != NULL);
    out->cls = (pc_mapped && ra_mapped) ? CKPT_SLOT_LIVE_MAPPED
                                        : CKPT_SLOT_LIVE_UNMAPPED;
}

static const char *ckpt_slot_class_name(ckpt_slot_class_t cls)
{
    switch (cls) {
    case CKPT_SLOT_ZOMBIE:        return "ZOMBIE";
    case CKPT_SLOT_LIVE_MAPPED:   return "LIVE-MAPPED";
    case CKPT_SLOT_LIVE_UNMAPPED: return "LIVE-UNMAPPED";
    default:                      return "?";
    }
}

/* Returns: 0 = continue, 1 = saved & exit clean, -1 = save failed (rc=3). */
static int ckpt_maybe_save(ijim_ckpt_cli_t *cli, const char *rom_md5,
                           recomp_context *ctx, uint64_t steps, uint64_t entered)
{
    const unsigned n_frozen = ijim_os_green_frozen_count();
    unsigned n_live = 0u, n_zombie = 0u, n_unresumable = 0u;
    if (n_frozen != 0u) {
        const unsigned sc = ijim_os_green_slot_count();
        for (unsigned si = 0u; si < sc; si++) {
            if (strcmp(ijim_os_green_slot_state(si), "frozen") != 0)
                continue;
            ckpt_slot_info_t info;
            ckpt_inspect_frozen_slot(ijim_os_green_slot_key(si), &info);
            if (info.cls == CKPT_SLOT_ZOMBIE) {
                n_zombie++;
            } else {
                n_live++;
                if (info.cls == CKPT_SLOT_LIVE_UNMAPPED)
                    n_unresumable++;
            }
        }
    }

    const uint64_t elapsed = g_clock.tick - cli->save_tick;
    if (n_live != 0u) {
        if (elapsed < IJIM_CKPT_GREEN_GRACE_TICKS)
            return 0;
        if (n_unresumable != 0u && elapsed < IJIM_CKPT_RESUMABLE_GRACE_TICKS)
            return 0;
    }

    ijim_ckpt_main_t ck_app;
    ckpt_pack_main(&ck_app, steps, entered);
    ijim_ckpt_env_t env = {
        .rom_md5_hex = rom_md5, .mem = &g_mem, .clock = &g_clock,
        .ctx = ctx, .vi = &g_vi, .si = &g_si, .app = &ck_app,
    };
    ijim_ckpt_rc_t src = ijim_ckpt_save(cli->save_path, &env);
    cli->save_done = 1;
    if (src != IJIM_CKPT_OK) {
        fprintf(stderr, "[ckpt] FATAL SAVE-FAILED path=%s tick=%llu rc=%s(%d)\n",
                cli->save_path, (unsigned long long)g_clock.tick,
                ijim_ckpt_rc_name(src), (int)src);
        return -1;
    }
    const int resumable = (n_unresumable == 0u);
    fprintf(stderr, "[ckpt] SAVED path=%s tick=%llu target_tick=%llu "
                    "vi_frames=%llu frozen_slots=%u live_frozen=%u "
                    "zombie_frozen=%u unresumable=%u resumable=%s "
                    "running=0x%08X owner=0x%08X\n",
            cli->save_path, (unsigned long long)g_clock.tick,
            (unsigned long long)cli->save_tick,
            (unsigned long long)g_viq_frames, n_frozen, n_live, n_zombie,
            n_unresumable, resumable ? "YES" : "NO",
            (unsigned)ijim_os_running_thread(), (unsigned)g_ctx_owner_tcb);
    if (n_frozen > 0u) {
        const unsigned sc = ijim_os_green_slot_count();
        for (unsigned si = 0u; si < sc; si++) {
            if (strcmp(ijim_os_green_slot_state(si), "frozen") != 0)
                continue;
            ckpt_slot_info_t info;
            ckpt_inspect_frozen_slot(ijim_os_green_slot_key(si), &info);
            fprintf(stderr, "[ckpt]   slot tcb=0x%08X class=%s state=0x%X "
                            "q=0x%08X pc=0x%08X(%s) ra=0x%08X(%s)\n",
                    (unsigned)info.tcb, ckpt_slot_class_name(info.cls),
                    (unsigned)info.state, (unsigned)info.queue,
                    (unsigned)info.pc, info.pc_name ? info.pc_name : "UNMAPPED",
                    (unsigned)info.ra, info.ra_name ? info.ra_name : "UNMAPPED");
        }
        if (!resumable) {
            fprintf(stderr, "[ckpt] WARN resumable=NO (unresumable=%u after "
                            "grace=%llu): --load-ckpt may hit rc=42 unmapped-pc\n",
                    n_unresumable,
                    (unsigned long long)IJIM_CKPT_RESUMABLE_GRACE_TICKS);
        }
    }
    return cli->save_exit ? 1 : 0;
}

/* ==== [saveEepromAndStatesUi] LIVE EEPROM WRITE-BACK + UI STATE SERVICE ===
 * STRICT INERTNESS LAW: app_eep_flush_if_dirty()/app_eep_write_now() act ONLY
 * when the interactive front-end armed (g_p566_interactive_fast) AND the
 * IJIM_EEP_INITPATH env seed override was NOT in play at boot. Headless,
 * golden, camera and ctest legs never write eeprom.bin to disk. */
static uint64_t g_eep_flushed_writes;
static int      g_eep_env_override;

static int app_eep_write_now(void)
{
    if (!g_p566_interactive_fast || g_eep_env_override)
        return 0;
    uint32_t sz = 0u;
    const uint8_t *ptr = ijim_si_eep_data(&g_si, &sz);
    if (!ptr || sz == 0u)
        return 0;
    char path[1024];
    ijim_storage_eep_path(ijim_rdp_be_menu_storage(), path, sizeof path);
    if (ijim_atomic_write_file(path, ptr, sz) != 0) {
        fprintf(stderr, "[eep-persist] WRITE-FAILED path=%s\n", path);
#if defined(IJIM_PLAY566_BUILT) || defined(_WIN32)
        play566_notify_toast("EEPROM save failed", 1);
#endif
        return -1;
    }
    g_eep_flushed_writes = g_si.eep_write_accepted;
    fprintf(stderr, "[eep-persist] saved %u B to %s\n", (unsigned)sz, path);
#if defined(IJIM_PLAY566_BUILT) || defined(_WIN32)
    play566_notify_toast("EEPROM saved", 0);
#endif
    return 1;
}

/* force=1: flush unconditionally (shutdown / EEP_SAVE). force=0: coalesce
 * osEepromLongWrite bursts — flush after ~0.1 s simulated idle following the
 * last write, or once 64 writes have accumulated. */
static void app_eep_flush_if_dirty(int force)
{
    if (!g_p566_interactive_fast || g_eep_env_override)
        return;
    if (g_si.eep_size == 0u)
        return;
    if (g_si.eep_write_accepted == g_eep_flushed_writes && !force)
        return;
    if (!force) {
        const uint64_t since = g_si.eep_write_accepted - g_eep_flushed_writes;
        if (since < 64u &&
            g_clock.tick < g_si.eep_last_write_tick + 10000000ull)
            return;
    }
    (void)app_eep_write_now();
}

static void app_eep_flush_now(void) { (void)app_eep_write_now(); }

/* Pending quick-save awaiting a clean/resumable os_green boundary (same
 * grace law as ckpt_maybe_save above). */
static struct {
    int      active;
    char     path[1024];
    char     label[128];
    uint64_t req_tick;
} g_ui_save_pending;

/* Drain one UI state request at the between-bodies boundary. Returns 1 when
 * a LOAD just restored the machine (caller must `continue` to the top of
 * the step loop), else 0. Never aborts the app on I/O error. */
static int app_ui_state_service(const char *rom_md5, recomp_context *ctx,
                                uint64_t steps, uint64_t *entered_io)
{
#if !defined(IJIM_PLAY566_BUILT) && !defined(_WIN32)
    (void)rom_md5; (void)ctx; (void)steps; (void)entered_io;
    return 0;   /* front-end TU not linked in this build: queue unreachable */
#else
    if (!g_ui_save_pending.active) {
        char path[1024] = "";
        char label[128] = "";
        const int kind = play566_take_state_req(path, sizeof path,
                                                label, sizeof label);
        if (kind == PLAY566_STATE_REQ_NONE)
            return 0;
        if (kind == PLAY566_STATE_REQ_EEP_SAVE) {
            app_eep_flush_now();
            return 0;
        }
        if (kind == PLAY566_STATE_REQ_LOAD) {
            uint64_t entered = *entered_io;
            /* [saveLoadCorruptFix] Drain every pre-load executor (render
             * worker, host DPC batch, prdp command ring) BEFORE the 8 MiB
             * restore memcpy, or they race/torn-read the restore and
             * pre-load DL words execute against restored memory. */
            ijim_rdp_be_prepare_live_load();
            if (ckpt_do_load(path, rom_md5, ctx, &entered) != 0) {
#if defined(IJIM_PLAY566_BUILT) || defined(_WIN32)
                char msg[256];
                snprintf(msg, sizeof msg, "Load failed: %s",
                         label[0] ? label : path);
                play566_notify_toast(msg, 1);
#endif
                return 0;
            }
            *entered_io = entered;
            ijim_rdp_be_invalidate_rdram_mirror();
            g_eep_flushed_writes = g_si.eep_write_accepted;
#if defined(IJIM_PLAY566_BUILT) || defined(_WIN32)
            play566_note_state_loaded(g_viq_frames);
            {
                char msg[256];
                snprintf(msg, sizeof msg, "Loaded %s",
                         label[0] ? label : path);
                play566_notify_toast(msg, 0);
            }
#endif
            fprintf(stderr, "[saveEepromUi] LOADED %s (live)\n", path);
            return 1;
        }
        /* SAVE: park as pending, then fall through to the grace check. */
        g_ui_save_pending.active = 1;
        g_ui_save_pending.req_tick = g_clock.tick;
        snprintf(g_ui_save_pending.path, sizeof g_ui_save_pending.path,
                 "%s", path);
        snprintf(g_ui_save_pending.label, sizeof g_ui_save_pending.label,
                 "%s", label);
    }

    /* Pending SAVE: wait for a clean boundary like ckpt_maybe_save. */
    {
        unsigned n_live = 0u, n_unresumable = 0u;
        const unsigned sc = ijim_os_green_slot_count();
        for (unsigned si = 0u; si < sc; si++) {
            if (strcmp(ijim_os_green_slot_state(si), "frozen") != 0)
                continue;
            ckpt_slot_info_t info;
            ckpt_inspect_frozen_slot(ijim_os_green_slot_key(si), &info);
            if (info.cls == CKPT_SLOT_ZOMBIE)
                continue;
            n_live++;
            if (info.cls == CKPT_SLOT_LIVE_UNMAPPED)
                n_unresumable++;
        }
        const uint64_t elapsed = g_clock.tick - g_ui_save_pending.req_tick;
        if (n_live != 0u) {
            if (elapsed < IJIM_CKPT_GREEN_GRACE_TICKS)
                return 0;
            if (n_unresumable != 0u && elapsed < IJIM_CKPT_RESUMABLE_GRACE_TICKS)
                return 0;
        }
    }

    ijim_ckpt_main_t ck_app;
    ckpt_pack_main(&ck_app, steps, *entered_io);
    ijim_ckpt_env_t env = {
        .rom_md5_hex = rom_md5, .mem = &g_mem, .clock = &g_clock,
        .ctx = ctx, .vi = &g_vi, .si = &g_si, .app = &ck_app,
    };
    ijim_ckpt_rc_t src = ijim_ckpt_save(g_ui_save_pending.path, &env);
    const int ok = (src == IJIM_CKPT_OK);
    if (!ok)
        fprintf(stderr, "[saveEepromUi] SAVE-FAILED path=%s rc=%s(%d)\n",
                g_ui_save_pending.path, ijim_ckpt_rc_name(src), (int)src);
#if defined(IJIM_PLAY566_BUILT) || defined(_WIN32)
    {
        char msg[256];
        snprintf(msg, sizeof msg, "%s %s", ok ? "Saved" : "Save failed:",
                 g_ui_save_pending.label[0] ? g_ui_save_pending.label
                                            : g_ui_save_pending.path);
        play566_notify_toast(msg, ok ? 0 : 1);
    }
#endif
    g_ui_save_pending.active = 0;
    return 0;
#endif
}

#endif /* IJIM_V2_APP_CKPT_GLUE_H */
