/* boot_main.c — native matched-source boot harness (Phase 2b).
 *
 * guestmem -> ELF data-layer loader -> RT64/stub gfx -> device poller
 * (PI DMA from the retail ROM file, SI/SP status unblocking) -> guest
 * boot chain on host threads:
 *   boot_config_zero_and_aux_pump_spawn()   (main thread; BSS clear +
 *   devinit latch, then os_create/start of boot_threads_spawn_then_yield_loop
 *   via host-thread HLE) -> vi_retrace + mode_starter threads -> ...
 * Runs for --seconds, printing a per-second census (threads, VI/PI/SP/DPC
 * doors, gfx submissions). This is the Phase-2b boot-milestone driver;
 * the substrate smoke (main.c) stays the regression binary. */
#define _GNU_SOURCE
#include <pthread.h>
#include <signal.h>
#include <fcntl.h>
#include <dirent.h>
#ifndef _WIN32
#include <sys/syscall.h>
#include <sys/mman.h>
#endif
#include <sys/stat.h>
#include <execinfo.h>
/* [pcWinDeploy] winpthreads recursive-initializer spelling (see
 * pc_hle_thread.c; probe-verified against the mingw sysroot). */
#ifdef _WIN32
#ifndef PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP
#define PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP PTHREAD_RECURSIVE_MUTEX_INITIALIZER
#endif
#endif
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

/* [ws5Pack] MinGW CRT has no setenv (cf. pc_interactive.cpp shim law);
 * the bare pc_port toolchain does not force-include winport.h. */
#ifdef _WIN32
static int pc_boot_setenv(const char *name_, const char *value_)
{
    char buf_[1024];
    if (!name_ || !value_) {
        return -1;
    }
    size_t ln_ = strlen(name_), lv_ = strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) {
        return -1;
    }
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}
#define setenv(name_, value_, ov_) pc_boot_setenv((name_), (value_))
#endif

#include "pc_guestmem.h"
#include "pc_loader.h"
#include "pc_gfx.h"
#include "pc_persistence.h" /* [ws3Saves] EEPROM/Pak persistence + PIF census */
#include "pc_savestate.h"   /* [pcState] full-VM deterministic save states */
#include "pc_config.h"
#ifdef PC_PORT_INTERACTIVE
#include "pc_interactive.h"
static int g_interactive_on;
#endif
static uint32_t g_ai_last_addr, g_ai_last_len;
/* hoisted from service-pass function statics (shared across passes) */
static int g_sp_armed;
static uint32_t g_sp_last_status;

extern void boot_config_zero_and_aux_pump_spawn(void);
/* PI DMA-complete event post (pcPortPhase2c): piEventQueue is the
 * matched PI manager's event queue (event_handler TU, de-staticed by
 * transform T18); sync_release is the matched osSendMesg body.
 * Retail posts OSMesg 0x22222222 there from the PI interrupt
 * (osSetEventMesg(8, &piEventQueue, 0x22222222) in osCreatePiManager);
 * the host poller posts it after servicing a PI DMA so the matched
 * __osDevMgrMain recv at its line 622 completes. */
extern char piEventQueue[0x18];
extern int sync_release(void *mq, void *msg, int flags);
/* VI retrace tick (pcPortPhase2d). Retail: the VI interrupt posts a
 * type-13 (10+3) OSIoMesg to the VI manager event queue; viMgrMain
 * (matched ai_vi_event_msg_bind_and_daemon_spawn.c, spawned by
 * boot_threads_spawn_then_yield_loop -> osCreateViManager) receives it,
 * calls __osViSwapContext (fb_vi_flip_latch), decrements the current
 * context's retraceCount, and on zero posts vc->msg to vc->msgq. The
 * game registers that queue via osViSetEvent(&l7_service_gate,0,1) in
 * vi_framebuffer_best_slot_install_loop, which is the ONLY producer for
 * the l7_audio_cmd_worker_port queue that dc0_lock_round blocks on
 * (vi_mode_record_setup:195). Phase2c's poller never generated vblank,
 * so mode_starter parked in dc0_lock_round forever and no relay
 * producer ever ran. The poller replicates the viMgrMain type-13
 * handling at ~60 Hz (the matched viMgrMain thread itself never
 * receives in the stub build: its evtQueue is fed only by the VI
 * interrupt, which the host has no hardware for). __OSViContext layout
 * (retail, fb_head_cell_fields_store.c): state@0 u16, retraceCount@2
 * u16, framep@4, modep@8, control@12, msgq@16, msg@20. */
extern void __osViSwapContext(void);
extern void *__osViGetCurrentContext(void);
static unsigned g_vi_ticks, g_vi_posts;
extern unsigned pc_hle_threads_created(void);
extern void pc_spdma_service_pending(void);
extern void pc_spdma_service_pending_ptr(void *host_dram_ptr);
/* spDmaGbi: linker --wrap on the matched SP DMA issuer
 * (__osSpRawStartDma, legacy alias pi_dma_read_write_issue_if_idle).
 * Synchronous servicing at issue time; see pc_hle_spdma.c header. */
extern int32_t __real___osSpRawStartDma(int32_t, int32_t, int32_t, int32_t);
int32_t __wrap___osSpRawStartDma(int32_t dmaDirectionFlag,
                                 int32_t cartMemAddrWord,
                                 void *dramAddr,
                                 int32_t dmaLenBytes)
{
    int32_t r = __real___osSpRawStartDma(
        dmaDirectionFlag, cartMemAddrWord, (int32_t)(uintptr_t)dramAddr, dmaLenBytes);
    if (r == 0)
        pc_spdma_service_pending_ptr(dramAddr);
    return r;
}
extern unsigned pc_spdma_rd_count(void), pc_spdma_wr_count(void), pc_spdma_refused_count(void);
extern unsigned pc_hle_threads_started(void);

/* MMIO doors in the mirror (KSEG1 forms). */
#define REG32(va) (*(volatile uint32_t *)(uintptr_t)(va))
#define PI_DRAM_ADDR       0xA4600000u
#define PI_CART_ADDR       0xA4600004u
#define PI_RD_LEN          0xA4600008u
#define PI_WR_LEN          0xA460000Cu
#define PI_STATUS          0xA4600010u
#define AI_DRAM_ADDR_REG   0xA4500000u
#define AI_STATUS_REG      0xA450000Cu
#define AI_STATUS_FULL_BIT 0x80000000u
#define SI_PIF_RD64B_REG   0xA4800004u
#define SI_STATUS          0xA4800010u
#define SI_PIF_WR64B_REG   0xA4800010u
#define SI_BUSY_REG        0xA4800018u
#define SP_STATUS          0xA4040010u
#define SP_PC              0xA4040008u
#define SP_PC_DRAM         0xA4080000u /* __osSpSetPc target cell (__osSpSetPc writes 0x04080000|KSEG1) */
#define DPC_START          0xA4100000u
#define DPC_END            0xA4100004u
#define VI_ORIGIN          0xA4400004u
#define VI_WIDTH           0xA4400008u

#define PC_KSEG0_BASE_VA   0x80000000u
#define PC_KSEG_PHYS_MASK  0x1FFFFFFFu
#define PC_PIF_RAM_PHYS    0x1FC007C0u
#define PC_CART_DOM1_BASE  0x10000000u
#define PC_GBI_ENDDL_WORD  0xB8000000u

/* PIF / Joybus protocol markers and channel commands. */
#define PIF_RAM_SIZE         64u
#define PIF_TX_END           0xFEu
#define PIF_TX_PAD           0xFFu
#define PIF_TX_SKIP_CH       0x00u
#define PIF_TX_RESET_CH      0xFDu
#define PIF_LEN_MASK         0x3Fu
#define PIF_FLAG_MASK        0xC0u
#define JOYBUS_CMD_INFO      0x00u
#define JOYBUS_CMD_RESET     0xFFu
#define JOYBUS_CMD_READ_PAD  0x01u
#define JOYBUS_CMD_PAK_READ  0x02u
#define JOYBUS_CMD_PAK_WRITE 0x03u
#define JOYBUS_CMD_EEP_READ  0x04u
#define JOYBUS_CMD_EEP_WRITE 0x05u
#define JOYBUS_PAD_TYPE_HI   0x05u
#define JOYBUS_PAD_TYPE_LO   0x00u
#define JOYBUS_PAK_PRESENT   0x01u
#define JOYBUS_PAK_ABSENT    0x02u
#define JOYBUS_EEP_4K_TYPE   0x80u
#define JOYBUS_EEP_16K_TYPE  0xC0u
#define JOYBUS_EEP_BUSY_BIT  0x80u

/* SP status completion transition: clear HALT/BROKE/DMA_BUSY/IO_FULL/DMA_FULL bits, set HALT+SIG2. */
#define SP_STATUS_CLR_MASK 0x1Cu
#define SP_STATUS_DONE_SET 0x201u

/* Naboo GBI / RDP texture command opcodes (top byte of w0). */
#define GBI_OP_SETTIMG     0xFDu
#define GBI_OP_LOADBLOCK   0xF3u
#define GBI_OP_SETTILE     0xF5u
#define GBI_OP_LOADTILE    0xF4u
#define GBI_OP_SETTILESIZE 0xF2u

static const char *g_rom;
/* [pc_port T115] phase2x B14: ROM stream opened synchronously in main
 * (retry + loud fatal) before the poller thread exists. The poller
 * thread's own fopen intermittently returned ENOENT for the correct
 * path (WSL ext4 transient, strace-proven phase2x: openat correct
 * path = -1 ENOENT while shell opens succeed); with rom==NULL every
 * PI DMA copied=0 yet completion still posted, so boot proceeded on
 * garbage dir tables (mount skipped, dirfind on img=0 -> rc139). */
static FILE *g_rom_file;
static const uint8_t *g_rom_mmap;
static size_t g_rom_size;

/* Host asset readers can fetch a ROM range without entering the emulated PI
 * manager or its relay thread. The range check ensures offsets stay inside
 * the mapped ROM image. */
int pc_boot_rom_read(uint32_t rom_offset, void *dst, uint32_t len)
{
    if (!g_rom_mmap || (uint64_t)rom_offset + len > g_rom_size)
        return -1;
    memcpy(dst, g_rom_mmap + rom_offset, len);
    return 0;
}
static unsigned g_pi_dma, g_si_unblock, g_sp_tasks, g_ai_kicks, g_ai_posts;
static volatile int g_run = 1;

/* [doorStarve] DL-door worker thread. Baseline anatomy: device_poller
 * serviced PI/VI/SI/AI/SP AND performed the monolithic
 * pc_gfx_submit_dl()->processDisplayLists walk inline on the same
 * thread, so every walk stall starved all completion posts (PI
 * 0x22222222, VI retrace, SI tab[5], AI tab[6], SP tab[4]/DP tab[9])
 * for the walk's full duration. Fix: the poller only enqueues submit
 * snapshots (sealed-frame door + SP DPC door) onto a bounded FIFO;
 * a dedicated door thread performs the walks. Servicing cadence is
 * thus independent of walk length; DL order is preserved (single
 * consumer, FIFO). Backpressure: queue depth 16; overflow drops the
 * newest submit and counts it (present-path only -- the walk reads
 * guest DL memory, it does not feed guest sync state; guest frames
 * keep sealing on the poller's unaffected cadence).
 * IJIM_DOOR_WORKER=0 restores the legacy inline door (A/B control);
 * unset defaults ON. IJIM_DOOR_DIAG=1 adds walk (pc_gfx) + poller-gap
 * censuses. Host-only code: no matched-C counterpart (door/poller
 * emulate RSP-fetch + interrupt timing host-side); source-first
 * test exempt per owner ruling 2026-12-12. */
static int door_worker_enabled(void)
{
    static int on = -1;
    if (on < 0) {
        const char *e = getenv("IJIM_DOOR_WORKER");
        if (e && e[0]) {
            on = (e[0] == '0') ? 0 : 1;
        } else {
            /* In discrete-event virtual mode, virtual time pauses during
             * inline DL walks (zero poller starvation, zero frame drops,
             * zero concurrent guest-heap mutation, 100% deterministic
             * submit counts). Legacy wall-poller mode keeps worker ON. */
            extern int pc_hle_virtual_inject_enabled(void);
            on = pc_hle_virtual_inject_enabled() ? 0 : 1;
        }
    }
    return on;
}
struct door_req {
    uint32_t phys;
    uint32_t len;
    int sealed;
    uint32_t head;
    uint32_t nchunk;
};
static struct door_req g_door_q[16];
static unsigned g_door_q_head, g_door_q_tail, g_door_q_count;
static unsigned g_door_dropped, g_door_enqueued;
static pthread_mutex_t g_door_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_door_cv = PTHREAD_COND_INITIALIZER;
static int g_door_stop;
static int g_door_thr_on;
static void door_submit_sealed(uint32_t head, uint32_t nchunk, uint32_t total);
static void door_enqueue(struct door_req req)
{
    if (!g_door_thr_on) { /* thread create failed: never lose a submit */
        if (req.sealed)
            door_submit_sealed(req.head, req.nchunk, req.len);
        else
            pc_gfx_submit_dl(req.phys, req.len);
        return;
    }
    pthread_mutex_lock(&g_door_mu);
    if (g_door_q_count == 16) {
        /* [tickFG1 IJIM_DOOR_DROPOLDEST=1] R-FG1 cadence fix: when the
         * bounded FIFO backs up (worker walk slower than seal rate),
         * drop the OLDEST queued request (a stale frame the guest has
         * already superseded -- host render only, guest never waits on
         * the door) and keep the newest, instead of dropping the
         * incoming frame. The worker then always walks recent frames
         * and never burns driver resources on a backlog of obsolete
         * workloads (offline park at ~577 submits: worker stuck in
         * RT64 fullSync/Vulkan descriptor creation walking stale
         * frames while seal edges continued past 641). Default OFF =
         * legacy drop-newest (A/B control). */
        static int drop_oldest = -1;
        if (drop_oldest < 0) {
            const char *e = getenv("IJIM_DOOR_DROPOLDEST");
            /* [walk438] virtual mode seals frames at forced-field rate, faster than wall-paced walks: prefer newest (drop-oldest) by default there; env overrides either way. Legacy default unchanged. */ extern int pc_hle_virtual_inject_enabled(void);
            extern int pc_hle_token_enabled(void);
            drop_oldest = e ? (e[0] == '1') : (pc_hle_virtual_inject_enabled() && pc_hle_token_enabled());
        }
        if (drop_oldest) {
            g_door_q_head = (g_door_q_head + 1) % 16;
            g_door_q_count--;
            g_door_dropped++;
            if (g_door_dropped <= 5 || (g_door_dropped % 100u) == 0)
                fprintf(stderr, "[door] DROPOLDEST #%u (queue full, drop oldest, keep phys=0x%x len=%u)\n",
                        g_door_dropped, req.phys, req.len);
            g_door_q[g_door_q_tail] = req;
            g_door_q_tail = (g_door_q_tail + 1) % 16;
            g_door_q_count++;
            g_door_enqueued++;
            pthread_cond_signal(&g_door_cv);
        } else {
            g_door_dropped++;
            if (g_door_dropped <= 5 || (g_door_dropped % 100u) == 0)
                fprintf(stderr, "[door] BACKPRESSURE drop #%u (queue full, phys=0x%x len=%u)\n",
                        g_door_dropped, req.phys, req.len);
        }
    } else {
        g_door_q[g_door_q_tail] = req;
        g_door_q_tail = (g_door_q_tail + 1) % 16;
        g_door_q_count++;
        g_door_enqueued++;
        pthread_cond_signal(&g_door_cv);
    }
    pthread_mutex_unlock(&g_door_mu);
}
static unsigned g_dl_door_n_stat; /* shared counter for door log lines */
static void door_submit_sealed(uint32_t head, uint32_t nchunk, uint32_t total)
{
    /* [IJIM_TEXDIAG nabooTexload] chain contiguity census (unchanged). */
    static int s_texdiag = -1;
    if (s_texdiag < 0) {
        const char *e = getenv("IJIM_TEXDIAG");
        s_texdiag = (e && e[0] == '1') ? 1 : 0;
    }
    if (s_texdiag && nchunk && head) {
        static unsigned td_chist[256];
        uint32_t c2 = head;
        unsigned n2 = 0;
        uint32_t prev = 0;
        fprintf(stderr, "[texdiag-door] #%u head=0x%08x chunks:", g_dl_door_n_stat, head);
        while (c2 >= 0x80000000u && c2 < 0x81000000u && n2 < 8192u) {
            fprintf(stderr, " 0x%x(+0x%x)", c2, prev ? (c2 - prev) : 0u);
            for (unsigned off = 8; off < 264; off += 8)
                td_chist[(REG32(c2 + off) >> 24) & 0xFF]++;
            uint32_t nx = REG32(c2);
            if (nx == head || nx == 0) {
                break;
            }
            prev = c2;
            c2 = nx;
            n2++;
        }
        fprintf(stderr, "\n");
        if ((g_dl_door_n_stat % 50u) == 49u) {
            fprintf(stderr, "[texdiag-door] true-chunk hist after %u doors:", g_dl_door_n_stat);
            for (int o = 0; o < 256; o++)
                if (td_chist[o]) {
                    fprintf(stderr, " %02x:%u", o, td_chist[o]);
                }
            fprintf(stderr, "\n");
        }
    }
    /* [patternStomp IJIM_DOOR_CHUNKHIST=1] per-position opcode census:
     * chunk0 cmds vs successor-chunk cmds (op families present only in
     * successors are the stomp-correlate candidates). */
    static int s_chunkhist = -1;
    if (s_chunkhist < 0) {
        const char *e = getenv("IJIM_DOOR_CHUNKHIST");
        s_chunkhist = (e && e[0] == '1') ? 1 : 0;
    }
    if (s_chunkhist && nchunk && head) {
        static unsigned ch0[256], chS[256];
        uint32_t cur = head;
        unsigned ci = 0;
        while (cur >= 0x80000000u && cur < 0x81000000u && ci < 8192u) {
            uint32_t nxt = REG32(cur);
            for (unsigned off = 8; off < 264; off += 8)
                (ci == 0 ? ch0 : chS)[(REG32(cur + off) >> 24) & 0xFF]++;
            ci++;
            if (!nxt || nxt == head || ci >= nchunk) {
                break;
            }
            cur = nxt;
        }
        if ((g_dl_door_n_stat % 100u) == 99u) {
            fprintf(stderr, "[chunkhist] after %u doors chunk0:", g_dl_door_n_stat + 1);
            for (int o = 0; o < 256; o++)
                if (ch0[o]) {
                    fprintf(stderr, " %02x:%u", o, ch0[o]);
                }
            fprintf(stderr, " | succ:");
            for (int o = 0; o < 256; o++)
                if (chS[o]) {
                    fprintf(stderr, " %02x:%u", o, chS[o]);
                }
            fprintf(stderr, "\n");
        }
    }
    /* [doorStarve IJIM_DOOR_CHUNK0=1 discriminator] submit chunk0 only:
     * nabooTexload measured rc0 @548 with texrect stream lost. If this
     * survives to stub frontier, gate-object corruption comes from
     * successor-chunk (subDL/texrect) execution during walks. */
    {
        static int chunk0 = -1;
        if (chunk0 < 0) {
            const char *ce = getenv("IJIM_DOOR_CHUNK0");
            chunk0 = (ce && ce[0] == '1') ? 1 : 0;
        }
        /* [patternStomp] span-mode bisect (env IJIM_DOOR_SPANMODE):
         * 0 = legacy contiguous head+8/256n (default, byte-identical);
         * 1 = true-length contiguous head+8/(256+264*(n-1));
         * 2 = per-chunk submits at true 0x108-stride offsets;
         * 3 = pure-cmd concat copied into mirror scratch VA 0x80300000
         *     (bisect only; scratch region assumed free of live guest
         *     buffers in the boot window -- verify before trusting a
         *     mode-3 leg). IJIM_DOOR_CHUNK0=1 still forces mode0/256. */
        static int spanmode = -1;
        if (spanmode < 0) {
            const char *se = getenv("IJIM_DOOR_SPANMODE");
            spanmode = se ? atoi(se) : 0;
            if (chunk0) {
                spanmode = 0;
            }
        }
        extern volatile uint32_t g_stomp_door_phys, g_stomp_door_len,
            g_stomp_door_head, g_stomp_door_nchunk;
        extern volatile unsigned g_stomp_door_seq, g_stomp_walk_active;
        g_stomp_door_head = head;
        g_stomp_door_nchunk = nchunk;
        if (spanmode == 2 && nchunk) {
            uint32_t cur = head;
            unsigned ci = 0;
            while (cur >= 0x80000000u && cur < 0x81000000u && ci < 8192u) {
                uint32_t nxt = REG32(cur);
                g_stomp_door_phys = (cur + 8u) & 0x1FFFFFFFu;
                g_stomp_door_len = 256u;
                g_stomp_door_seq++;
                g_stomp_walk_active = 1;
                pc_gfx_submit_dl(g_stomp_door_phys, 256u);
                g_stomp_walk_active = 0;
                ci++;
                if (!nxt || nxt == head || ci >= nchunk) {
                    break;
                }
                cur = nxt;
            }
        } else if (spanmode == 3 && nchunk) {
            static uint8_t *scratch; /* VA 0x80300000 mirror */
            if (!scratch) {
                scratch = (uint8_t *)(uintptr_t)0x80300000u;
            }
            uint32_t cur = head;
            unsigned ci = 0;
            while (cur >= 0x80000000u && cur < 0x81000000u && ci < 8192u) {
                uint32_t nxt = REG32(cur);
                memcpy(scratch + ci * 256u, (const volatile void *)(uintptr_t)(cur + 8u), 256);
                ci++;
                if (!nxt || nxt == head || ci >= nchunk) {
                    break;
                }
                cur = nxt;
            }
            g_stomp_door_phys = 0x300000u;
            g_stomp_door_len = ci * 256u;
            g_stomp_door_seq++;
            g_stomp_walk_active = 1;
            pc_gfx_submit_dl(0x300000u, ci * 256u);
            g_stomp_walk_active = 0;
        } else {
            uint32_t len = total;
            if (spanmode == 1 && nchunk)
                len = 256u + (nchunk - 1u) * 264u;
            g_stomp_door_phys = (head + 8u) & 0x1FFFFFFFu;
            g_stomp_door_len = chunk0 ? 256u : len;
            g_stomp_door_seq++;
            g_stomp_walk_active = 1;
            pc_gfx_submit_dl(g_stomp_door_phys, chunk0 ? 256u : len);
            g_stomp_walk_active = 0;
        }
    }
    g_dl_door_n_stat++;
    /* [flushGuard IJIM_DOOR_HEADLOG=1] log every door head (anatomy join
     * with RT64 flush census; default OFF = legacy %200 cadence). */
    {
        static int headlog = -1;
        if (headlog < 0) {
            const char *he = getenv("IJIM_DOOR_HEADLOG");
            headlog = (he && he[0] == '1') ? 1 : 0;
        }
        if (headlog || g_dl_door_n_stat <= 20 || g_dl_door_n_stat % 200 == 0)
            if (pc_verbose()) fprintf(stderr,
                    "[boot] DL DOOR #%u head=0x%08x chunks=%u len=%u phys=0x%08x\n",
                    g_dl_door_n_stat, head, nchunk, total, (head + 8u) & 0x1FFFFFFFu);
    }
}
static void *door_thread(void *arg)
{
    (void)arg;
    fprintf(stderr, "[door] worker thread started (bounded FIFO depth 16, single consumer)\n");
    for (;;) {
        struct door_req r;
        pthread_mutex_lock(&g_door_mu);
        while (g_door_q_count == 0 && !g_door_stop && g_run)
            pthread_cond_wait(&g_door_cv, &g_door_mu);
        if (g_door_stop || !g_run) {
            pthread_mutex_unlock(&g_door_mu);
            break;
        }
        r = g_door_q[g_door_q_head];
        g_door_q_head = (g_door_q_head + 1) % 16;
        g_door_q_count--;
        pthread_mutex_unlock(&g_door_mu);
        if (r.sealed)
            door_submit_sealed(r.head, r.nchunk, r.len);
        else
            pc_gfx_submit_dl(r.phys, r.len);
    }
    fprintf(stderr, "[door] worker stopped enqueued=%u dropped=%u submitted_doors=%u\n",
            g_door_enqueued, g_door_dropped, g_dl_door_n_stat);
    return NULL;
}

/* [patternStomp IJIM_STOMP_SCAN=1] in-process pattern-stomp scanner +
 * hardware-freeze attribution (doorStarve R-DS1 next-instrument spec).
 * Polls the drive gate/reply objects (drive_sync_wait_result sync_base
 * values censused under gdb by doorStarve: 0x80081db0 / 0x800821d0 /
 * 0x8017a5f0; override/extend via IJIM_STOMP_SB=0x...,0x...) for the
 * proven stomp words (0x00010001, 0xfffefffc, 0xfffefffe). On >=3
 * consecutive pattern words in an object: log door/submit context,
 * raise(SIGSTOP) -- an external watcher (gdb attach, thread apply all
 * bt + heap pattern census) freezes every thread mid-write-loop, then
 * SIGCONT resumes. Re-arms only after the object reads clean again.
 * IJIM_STOMP_WIDE=1 additionally censuses pattern runs over the
 * 0x80000000-0x80200000 arena periodically (pattern provenance: which
 * guest buffer legitimately contains the stomp words).
 * Host-only diagnostic code (poller/door layer); source-first exempt. */
volatile uint32_t g_stomp_door_phys, g_stomp_door_len, g_stomp_door_head,
    g_stomp_door_nchunk;
volatile unsigned g_stomp_door_seq, g_stomp_walk_active;
static int stomp_is_pattern(uint32_t word)
{
    /* byte-rotations of the two proven pattern streams
     * (00 01 00 01) and (FF FE FF FC / FF FE) as u32 LE values: the
     * flush dest alignment varies per run (watchleg3 sb1 read
     * 0xfefffeff/0xfcfffeff), so all rotations must match. */
    return word == 0x00010001u || word == 0x01000100u ||
           word == 0xfffefffcU || word == 0xfffefffeU || word == 0xfffcfffeU ||
           word == 0xfcfffeffU || word == 0xfefffcffU || word == 0xfefffeffU ||
           word == 0xfcfffefeU || word == 0xfffffeffU;
}
/* [patternStomp] in-process thread backtrace dump: SIGUSR1 handler runs
 * in the interrupted thread, so backtrace() captures that thread's own
 * stack (writer thread frozen mid-loop). Scanner tgkills every tid in
 * /proc/self/task on DETECT. Needed because yama ptrace_scope=1 blocks
 * external gdb attach to this process (verified 2026-12-12). */
static volatile int stomp_bt_lock;
#ifdef _WIN32
/* [pcWinDeploy] No tgkill//proc/backtrace on Windows: honest stub.
 * The winport execinfo shim returns 0 frames anyway; per-thread BT
 * dumps are a Linux forensics facility (R-W5 class). */
static void stomp_bt_handler(int sig)
{
    (void)sig;
    fprintf(stderr, "[stomp-bt] unavailable on WIN32 (no backtrace backend)\n");
}
static void stomp_dump_all_threads(void)
{
    fprintf(stderr, "[stomp-bt] dump-all unavailable on WIN32\n");
}
#else
static void stomp_bt_handler(int sig)
{
    (void)sig;
    while (__sync_lock_test_and_set(&stomp_bt_lock, 1)) {
    }
    void *frames[32];
    int n = backtrace(frames, 32);
    long tid = (long)syscall(SYS_gettid);
    char comm[64] = "?";
    {
        char path[64];
        snprintf(path, sizeof(path), "/proc/self/task/%ld/comm", tid);
        int fd = (int)syscall(SYS_openat, AT_FDCWD, path, O_RDONLY, 0);
        if (fd >= 0) {
            ssize_t r = syscall(SYS_read, fd, comm, sizeof(comm) - 1);
            if (r > 0) {
                comm[r] = 0;
            }
            syscall(SYS_close, fd);
        }
        for (char *p = comm; *p; p++)
            if (*p == '\n') {
                *p = 0;
            }
    }
    char **syms = backtrace_symbols(frames, n);
    char buf[8192];
    int off = snprintf(buf, sizeof(buf), "[stomp-bt] tid=%ld comm=%s frames=%d\n", tid, comm, n);
    for (int i = 0; i < n && syms && off < (int)sizeof(buf) - 160; i++)
        off += snprintf(buf + off, sizeof(buf) - off, "  #%d %s\n", i, syms[i]);
    (void)!write(2, buf, (size_t)off);
    free(syms);
    __sync_lock_release(&stomp_bt_lock);
}
static void stomp_dump_all_threads(void)
{
    /* tgkill every other tid with SIGUSR1, then give handlers time. */
    long self = syscall(SYS_gettid);
    DIR *d = opendir("/proc/self/task");
    if (!d) {
        return;
    }
    struct dirent *de;
    while ((de = readdir(d)) != NULL) {
        if (de->d_name[0] < '0' || de->d_name[0] > '9') {
            continue;
        }
        long tid = strtol(de->d_name, NULL, 10);
        if (tid == self) {
            continue;
        }
        tgkill(getpid(), (int)tid, SIGUSR1);
    }
    closedir(d);
    usleep(300000); /* handlers run in each thread's context */
}
#endif /* !_WIN32 stomp bt/dump (Linux forensics) */
/* [tick-stage2] SIGUSR2 park dump: all-thread backtraces (via the
 * SIGUSR1 per-thread handler above) + token park census, so a
 * frontier park can be diagnosed live: kill -USR2 <pid>. */
extern void pc_hle_token_dump_census(const char *tag);
static void sigusr2_handler(int sig)
{
    (void)sig;
    fprintf(stderr, "[tick-stage2] SIGUSR2 park dump requested\n");
    pc_hle_token_dump_census("sigusr2-pre");
    stomp_dump_all_threads();
    pc_hle_token_dump_census("sigusr2-post");
}
static void *stomp_scanner_thread(void *arg)
{
    (void)arg;
    uint32_t sbs[32];
    unsigned nsb = 0;
    const char *se = getenv("IJIM_STOMP_SB");
    if (se) {
        char buf[512];
        snprintf(buf, sizeof(buf), "%s", se);
        for (char *tok = strtok(buf, ","); tok && nsb < 32;
             tok = strtok(NULL, ","))
            sbs[nsb++] = (uint32_t)strtoul(tok, NULL, 0);
    }
    if (!nsb) {
        sbs[nsb++] = 0x80081db0u;
        sbs[nsb++] = 0x800821d0u;
        sbs[nsb++] = 0x8017a5f0u;
    }
    int wide = getenv("IJIM_STOMP_WIDE") && getenv("IJIM_STOMP_WIDE")[0] == '1';
    unsigned interval_us = 20;
    if (getenv("IJIM_STOMP_US")) {
        interval_us = (unsigned)atoi(getenv("IJIM_STOMP_US"));
    }
    int armed[32];
    memset(armed, 1, sizeof(armed));
    fprintf(stderr, "[stomp] scanner armed n=%u interval=%uus wide=%d sbs:", nsb, interval_us, wide);
    for (unsigned i = 0; i < nsb; i++)
        fprintf(stderr, " 0x%x", sbs[i]);
    fprintf(stderr, "\n");
    unsigned long iter = 0;
    static uint32_t last_runs[64][2];
    unsigned last_nruns = 0;
    for (;;) {
        if (!g_run) {
            break;
        }
        iter++;
        for (unsigned s = 0; s < nsb; s++) {
            uint32_t sb = sbs[s];
            unsigned run = 0, best = 0;
            uint32_t run_at = 0, run_word = 0;
            for (unsigned off = 0; off < 0x54u; off += 4) {
                uint32_t w = REG32(sb + off);
                if (stomp_is_pattern(w)) {
                    if (!run) {
                        run_at = sb + off;
                        run_word = w;
                    }
                    run++;
                    if (run > best) {
                        best = run;
                    }
                } else {
                    run = 0;
                }
            }
            if (best >= 3 && armed[s]) {
                armed[s] = 0;
                fprintf(stderr,
                        "[stomp] DETECT sb=0x%08x run=%u word=0x%08x at=0x%08x "
                        "submits=%u door_seq=%u walk_active=%u door_head=0x%08x "
                        "door_nchunk=%u door_phys=0x%08x door_len=%u obj:",
                        sb, best, run_word, run_at, pc_gfx_submitted_count(),
                        g_stomp_door_seq, g_stomp_walk_active, g_stomp_door_head,
                        g_stomp_door_nchunk, g_stomp_door_phys, g_stomp_door_len);
                for (unsigned off = 0; off < 0x54u; off += 4)
                    fprintf(stderr, " %08x", REG32(sb + off));
                fprintf(stderr, "\n");
                fflush(stderr);
                fflush(stdout);
                /* In-process attribution (ptrace_scope=1 blocks external
                 * gdb attach): dump every thread's own backtrace via
                 * SIGUSR1 handlers, then census pattern runs over the
                 * heap arena (pattern provenance) in-process. */
                if (getenv("IJIM_STOMP_FREEZE_FIRST") && getenv("IJIM_STOMP_FREEZE_FIRST")[0] == '1') {
                    fprintf(stderr, "[stomp] FREEZE_FIRST sigstop\n");
                    fflush(stderr);
#ifndef _WIN32
                    raise(SIGSTOP); /* gdb-as-parent dumps stacks+census */
#else
                    usleep(100000); /* [pcWinDeploy] no SIGSTOP freeze on WIN32 */
#endif
                    fprintf(stderr, "[stomp] freeze-first resumed\n");
                    fflush(stderr);
                }
                stomp_dump_all_threads();
                {
                    uint32_t addr = 0x80000000u;
                    fprintf(stderr, "[stomp] census at catch (runs>=8 pattern words):");
                    while (addr < 0x80200000u) {
                        uint32_t w = REG32(addr);
                        if (stomp_is_pattern(w)) {
                            uint32_t st = addr;
                            unsigned cnt = 0;
                            while (addr < 0x80200000u && stomp_is_pattern(REG32(addr))) {
                                cnt++;
                                addr += 4;
                            }
                            if (cnt >= 8)
                                fprintf(stderr, " [0x%x,0x%x)n=%u", st, addr, cnt);
                        } else {
                            addr += 4;
                        }
                    }
                    fprintf(stderr, "\n");
                    fflush(stderr);
                }
                if (getenv("IJIM_STOMP_FREEZE") && getenv("IJIM_STOMP_FREEZE")[0] == '1')
#ifndef _WIN32
                    raise(SIGSTOP); /* only useful under gdb-as-parent */
#else
                    usleep(100000); /* [pcWinDeploy] no SIGSTOP on WIN32 */
#endif
                fprintf(stderr, "[stomp] dump done sb=0x%x submits=%u\n",
                        sb, pc_gfx_submitted_count());
                fflush(stderr);
            } else if (best == 0) {
                armed[s] = 1;
            }
        }
        if (wide && (iter % 25000ul) == 0) {
            /* [patternStomp wide-lite] summary only: run count, min/max
             * patterned address (>=16-word runs), per-class counts.
             * Tracks whether the patterned region grows/shrinks/moves
             * over submits (builder frontier direction). */
            uint32_t mn = 0xffffffffu, mx = 0;
            unsigned nr = 0, nfff = 0, n0001 = 0;
            uint32_t addr = 0x80000000u;
            while (addr < 0x80200000u) {
                uint32_t w = REG32(addr);
                if (stomp_is_pattern(w)) {
                    uint32_t st = addr;
                    unsigned cnt = 0;
                    int is1 = (w == 0x00010001u);
                    while (addr < 0x80200000u && stomp_is_pattern(REG32(addr))) {
                        cnt++;
                        addr += 4;
                    }
                    if (cnt >= 16) {
                        nr++;
                        if (is1) {
                            n0001++;
                        }
                        else {
                            nfff++;
                        }
                        if (st < mn) {
                            mn = st;
                        }
                        if (addr > mx) {
                            mx = addr;
                        }
                    }
                } else {
                    addr += 4;
                }
            }
            (void)last_runs;
            (void)last_nruns;
            fprintf(stderr, "[stomp-wide] submits=%u runs=%u fff=%u w0001=%u range=[0x%x,0x%x)\n",
                    pc_gfx_submitted_count(), nr, nfff, n0001, mn, mx);
            fflush(stderr);
        }
        usleep(interval_us);
    }
    fprintf(stderr, "[stomp] scanner stopped iters=%lu\n", iter);
    return NULL;
}

/* [tick-stage2] virtual device injection (W1). The poller body below
 * became poller_service_pass(): one full device service in fixed
 * order PI->VI->SI->AI->SP->door->gate. Legacy mode (IJIM_TICK_TOKEN=0)
 * calls it from the poller thread every 200us exactly as before
 * (iteration-count delays). Virtual mode calls it only at virtual
 * tick deadlines: from tok_acquire_wait before a grant (claimant,
 * between guest slices) or from the poller driver at token
 * quiescence / pure-spin stagnation. All sub-field delays are tick
 * deadlines here (AI = exact AI_LEN/AI_DACRATE duration via
 * pc_ai_duration_ticks [ws1Audio], SP-done = tick deadline, SI
 * repost window = 3 fields rechecked every 1024 ticks, gate release
 * = 60 fields ~1s — the retail-equivalent durations of the legacy
 * iteration counts at 60 fields/s). */
extern int pc_hle_token_enabled(void);
extern int pc_hle_virtual_inject_enabled(void);
extern void pc_hle_set_virtual_inject(int enabled);
extern void pc_hle_token_service_enter(void);
extern void pc_hle_token_service_leave(void);
extern void pc_hle_token_yield_for_event(void);
extern void pc_hle_token_shutdown_wake(void);
extern uint64_t pc_hle_ticks_per_field(void);
extern uint64_t pc_hle_virtual_tick(void);
extern void pc_hle_virtual_force_field(void);
extern void pc_hle_virtual_tick_add(uint64_t); /* [tickEpisode] */
extern int pc_hle_token_quiescent(void);
extern int pc_hle_token_posted_waiter_pending(void); /* [tickFlip] */
extern int pc_hle_token_owner_join_wait(void); /* [tickKick] */
extern int pc_hle_ai_reg_take(uint64_t *tick_out); /* [tickKick] */
extern int pc_hle_token_ai_slice_active(void); /* [tickSnap] */
extern long pc_hle_token_ai_slice_age_ms(void); /* [tickSnap] */
extern void pc_hle_token_snap_add(uint64_t); /* [tickSnap] */
extern int pc_hle_ai_reg_pending(void); /* [tickClaim] */
extern void pc_hle_ai_last_due_set(uint64_t); /* [tickClaim] */
extern uint32_t pc_hle_ai_reg_last_len(void); /* [ws1Audio] stamp-captured AI_LEN */
extern uint32_t pc_hle_ai_reg_last_addr(void); /* [ws1Audio] stamp-captured AI_DRAM */
extern void pc_hle_token_lock(void); /* [tickClaim] atomic snap accounting */
extern void pc_hle_token_unlock(void); /* [tickClaim] */
extern void pc_hle_token_driver_snapshot(int *, int *, int *, int *, int *, uint64_t *, long *); /* [tickStag] */
extern void pc_hle_token_watchdog_at_force(void); /* [tickWatch] episode-count lease watchdog, driver-only sampler */
int pc_virtual_service_from_driver(void); /* [tickWatch] pass-class tag getter */
extern uint64_t pc_hle_token_grants(void);
extern void pc_hle_token_dump_census(const char *tag);
extern int pc_hle_fiber_mode_active(void) __attribute__((weak));
extern void pc_hle_fiber_run(void) __attribute__((weak));
static void poller_service_pass(void);
static FILE *g_poll_rom;
static int g_virtual_mode;
static int g_fiber_mode;
static uint64_t g_next_report_vi = 60;
static const char *g_shot_prefix;
static volatile uint64_t g_next_field_tick, g_next_pass_tick;
static uint64_t g_ai_due_tick, g_sp_due_tick, g_si_repost_until,
    g_si_repost_next, g_gate_due_tick;
static unsigned g_svc_forced_fields, g_svc_stagnation_fields,
    g_svc_passes;
/* [tickForce] delivery-boundary quantization state (pass-entry snapshot) */
static int g_deliv_bnd = -1;
static int g_svc_at_boundary;
static uint64_t g_last_pass_tick;
/* Recursive as belt-and-braces: the token layer suppresses
 * re-arbitration while in service (pc_hle_thread.c), but a
 * slipped re-entry must degrade to a nested pass, not deadlock. */
static pthread_mutex_t g_svc_mu = PTHREAD_RECURSIVE_MUTEX_INITIALIZER_NP;
static uint64_t g_target_vi_fields;
static int g_realtime_pace;
static struct timespec g_boot_wall0;
static void pc_realtime_sleep_until(const struct timespec *target);
static pthread_mutex_t g_prog_mu = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t g_prog_cv = PTHREAD_COND_INITIALIZER;

static double wall_elapsed_sec(void)
{
    struct timespec now;
    clock_gettime(CLOCK_MONOTONIC, &now);
    return (double)(now.tv_sec - g_boot_wall0.tv_sec) +
           (double)(now.tv_nsec - g_boot_wall0.tv_nsec) * 1e-9;
}

struct pi_pend {
    int dir;
    uint32_t dram_raw, cart, len;
    uint64_t due;
};
static struct pi_pend g_pi_q[8];
static int g_pi_q_head, g_pi_q_tail, g_pi_q_count;
static int g_pi_inflight_dir[2];

/* Hoisted poller_service_pass state (serialized in save states). */
static unsigned vi_poll_count;
static uint16_t vi_retrace;
static int si_repost_left;
static int ai_due_in;
static int sp_due_in;
static uint8_t last_sealed;
static unsigned dl_door_n;

/* CLI save/load state triggers (--save-state-at=VI:PATH, --load-state-at=VI:PATH). */
static unsigned g_cli_save_vi;
static char g_cli_save_path[1024];
static unsigned g_cli_load_vi;
static char g_cli_load_path[1024];

static void virtual_refresh_next_pass_locked(void)
{
    if (!g_virtual_mode)
        return;
    uint64_t nxt = g_next_field_tick;
    if (g_ai_due_tick != ~0ull && g_ai_due_tick < nxt) {
        nxt = g_ai_due_tick;
    }
    if (g_sp_due_tick != ~0ull && g_sp_due_tick < nxt) {
        nxt = g_sp_due_tick;
    }
    if (g_gate_due_tick && g_gate_due_tick < nxt) {
        nxt = g_gate_due_tick;
    }
    if (g_pi_q_count > 0 && g_pi_q[g_pi_q_head].due < nxt)
        nxt = g_pi_q[g_pi_q_head].due;
    g_next_pass_tick = nxt;
}

static void virtual_signal_progress(void)
{
    if (g_fiber_mode)
        return;
    pthread_mutex_lock(&g_prog_mu);
    pthread_cond_broadcast(&g_prog_cv);
    pthread_mutex_unlock(&g_prog_mu);
}

int pc_virtual_target_reached(void)
{
    return !g_run || (g_target_vi_fields > 0 && g_vi_ticks >= g_target_vi_fields);
}

static void boot_check_vi_report(void)
{
    unsigned cur_vi = g_vi_ticks;
    while (cur_vi >= g_next_report_vi &&
           (g_target_vi_fields == 0 || g_next_report_vi <= g_target_vi_fields)) {
        unsigned s = (unsigned)(g_next_report_vi / 60u);
        double wall = wall_elapsed_sec();
        printf("[boot] t=%us(virt,wall=%.2fs) threads(created=%u started=%u) pi_dma=%u "
               "si_unblock=%u ai_kicks=%u ai_posts=%u sp_tasks=%u sp_dma(rd=%u wr=%u refused=%u) gfx_submits=%u vi_ticks=%u vi_posts=%u VI(origin=0x%08x "
               "width=%u) DPC=[0x%08x,0x%08x) SP_STATUS=0x%08x PI_STATUS=0x%08x\n",
               s, wall, pc_hle_threads_created(), pc_hle_threads_started(),
               g_pi_dma, g_si_unblock, g_ai_kicks, g_ai_posts, g_sp_tasks,
               pc_spdma_rd_count(), pc_spdma_wr_count(), pc_spdma_refused_count(), pc_gfx_submitted_count(),
               cur_vi, g_vi_posts,
               REG32(VI_ORIGIN), REG32(VI_WIDTH), REG32(DPC_START),
               REG32(DPC_END), REG32(SP_STATUS), REG32(PI_STATUS));
        fflush(stdout);
        if (g_shot_prefix)
            pc_gfx_capture_png(g_shot_prefix, s > 0 ? s - 1 : 0);
        g_next_report_vi += 60;
    }
}

/* [tickKick] predicted next service-pass tick (g_next_pass_tick):
 * the virtual tick at which the first post-park pass becomes due —
 * stamp anchor replicating baseline observation semantics. */
uint64_t pc_ai_predict_pass_tick(void) {
    return g_next_pass_tick;
}

int pc_virtual_service_due(void)
{
    return g_virtual_mode && pc_hle_virtual_tick() >= g_next_pass_tick;
}

/* [tick-stage2] non-blocking completion posts for service passes.
 * Matched sync_release park-loops (matched recv/send loop) when the
 * target queue is full: harmless from the stage-1 free poller
 * thread, fatal inline — a claimant blocked in a full-queue park
 * inside service starves the very consumer guest thread that must
 * claim the token and drain the queue (wedge proven live: pass
 * blocked in PI post, pri254 DevMgr parked vc=full, tick frozen).
 * Virtual mode therefore posts only when the queue has space
 * (tok_mq_sane-style word check; shim queues share the layout) and
 * defers otherwise, retrying pending posts at each pass entry in
 * FIFO order. Legacy mode is a direct sync_release. */
static uint32_t g_pend_mq[16], g_pend_msg[16];
static int g_pend_n;
static int svc_mq_space(const volatile uint32_t *mq)
{
    uint32_t vc, first, mc, msg;
    if (!mq)
        return 0;
    vc = mq[2];
    first = mq[3];
    mc = mq[4];
    msg = mq[5];
    return mc >= 1 && mc <= 1024 && vc <= mc && first < mc && msg != 0 &&
           vc < mc;
}
static void svc_post_retry(void)
{
    int i = 0;
    while (i < g_pend_n) {
        void *mq = (void *)(uintptr_t)g_pend_mq[i];
        if (svc_mq_space((const volatile uint32_t *)mq)) {
            sync_release(mq, (void *)(uintptr_t)g_pend_msg[i], 0);
            g_pend_mq[i] = g_pend_mq[g_pend_n - 1];
            g_pend_msg[i] = g_pend_msg[g_pend_n - 1];
            g_pend_n--;
        } else
            i++;
    }
}
static void svc_post(void *mq, void *msg, int flags)
{
    (void)flags;
    if (!g_virtual_mode) {
        sync_release(mq, msg, 0);
        return;
    }
    if (svc_mq_space((const volatile uint32_t *)mq)) {
        sync_release(mq, msg, 0);
        return;
    }
    for (int i = 0; i < g_pend_n; i++)
        if (g_pend_mq[i] == (uint32_t)(uintptr_t)mq &&
            g_pend_msg[i] == (uint32_t)(uintptr_t)msg) {
            static int spdue_tr3 = -1;
            if (spdue_tr3 < 0) {
                const char *e = getenv("IJIM_SPDUE_TRACE");
                spdue_tr3 = (e && e[0] == '1');
            }
            if (spdue_tr3)
                fprintf(stderr, "[spdue] SVCPOST DEDUP-DROP mq=%p msg=%p tick=%llu pend=%d\n",
                        mq, msg, (unsigned long long)pc_hle_virtual_tick(), g_pend_n);
            return; /* duplicate deferral of identical post */
        }
    if (g_pend_n >= 16) {
        fprintf(stderr, "[tick-stage2] svc_post PENDING OVERFLOW mq=%p "
                        "msg=%p (post DROPPED; loud residual)\n", mq, msg);
        return;
    }
    {
        static int defer_dbg = -1;
        if (defer_dbg < 0) {
            const char *e = getenv("IJIM_SVC_DEBUG");
            defer_dbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (defer_dbg) {
            const volatile uint32_t *w = (const volatile uint32_t *)mq;
            fprintf(stderr, "[svc-dbg] svc_post DEFER mq=%p msg=%p "
                            "words=%08x %08x %08x %08x %08x %08x pend=%d\n",
                    mq, msg, w[0], w[1], w[2], w[3], w[4], w[5], g_pend_n);
        }
    }
    g_pend_mq[g_pend_n] = (uint32_t)(uintptr_t)mq;
    g_pend_msg[g_pend_n] = (uint32_t)(uintptr_t)msg;
    g_pend_n++;
}
/* All pass posts below route through svc_post (legacy = direct). */
#define sync_release(mq, msg, flags) svc_post((mq), (msg), (flags))

/* [piTiming] Retail PI DMA duration model (capture-fitted law ported
 * from recomp/src/l2_substrate/pi.c ijim_pi_completion_tick: DOM1
 * latches LAT=0x40/PWD=0x12/PGS=7/RLS=3, page-setup 14, buffer-quantum
 * 28, SCALE_X3=3, CYCLES_PER_TICK=4 in recomp substrate ticks at
 * 46.875 MHz; pc ticks run at 937500/s (= recomp ticks/50), so pc
 * duration = cycles*3/(4*50) = cycles*3/200. Transfers serialize
 * through a FIFO; the copy lands at the due tick (retail order:
 * data arrives at completion, never early). Instant completion is
 * the PC default so heavy multi-sector streaming bursts do not stall
 * 2-4 VI fields and spike dt; set IJIM_PI_TIMING=1 for cycle-accurate
 * N64 cartridge latency comparison. */
static uint64_t pc_pi_duration_ticks(uint32_t cart_off, uint32_t len)
{
    if (!len) {
        return 0;
    }
    const uint32_t page_shift = 7u + 2u;
    const uint32_t page_size = 1u << page_shift;
    const uint32_t page_mask = page_size - 1u;
    uint32_t first = cart_off & ~1u;
    uint32_t last = first + (len >= 2u ? (len - 2u) : 0u);
    uint64_t pages = (last >> page_shift) - (first >> page_shift) + 1u;
    uint64_t buffers = 0, partials = 0;
    if (pages == 1u) {
        if (len == 128u) {
            buffers = 1u;
        } else {
            partials = len;
        }
    } else {
        if ((first & page_mask) == 0u) {
            buffers += 1u;
        }
        else {
            partials += page_size - (first & page_mask);
        }
        if (((last + 2u) & page_mask) == 0u) {
            buffers += 1u;
        }
        else {
            partials += (last & page_mask) + 2u;
        }
        if ((first >> page_shift) + 1u < (last >> page_shift))
            buffers += (pages - 2u) * (page_size / 128u);
    }
    uint64_t cycles = (uint64_t)(14u + 0x40u + 1u) * pages
        + (uint64_t)(0x12u + 1u + 3u + 1u) * (len / 2u)
        + buffers * 28u + partials;
    uint64_t t = cycles * 3u / 200u;
    return t ? t : 1u;
}
static int pc_pi_timing_on(void)
{
    static int v = -1;
    if (v < 0) {
        const char *e = getenv("IJIM_PI_TIMING");
        v = (e && e[0] == '1') ? 1 : 0;
    }
    return v && g_virtual_mode;
}
/* (g_pi_q declared above virtual_refresh_next_pass_locked) */
static void pi_post_complete(void)
{
    if (g_virtual_mode) {
        uint32_t q8 = REG32(0x4006acb0u + 8u * 8u);
        uint32_t m8 = REG32(0x4006acb0u + 8u * 8u + 4u);
        if (q8 != 0)
            sync_release((void *)(uintptr_t)q8, (void *)(uintptr_t)m8, 0);
        else if (svc_mq_space((const volatile uint32_t *)&piEventQueue))
            sync_release(&piEventQueue, (void *)(uintptr_t)0x22222222u, 0);
    } else {
        sync_release(&piEventQueue, (void *)(uintptr_t)0x22222222u, 0);
    }
}
static int pi_do_copy(int dir, uint32_t dram_raw, uint32_t cart, uint32_t len)
{
    FILE *rom = g_poll_rom;
    int copied = 0;
    uint32_t dram = dram_raw & 0x1FFFFFFFu;
    uint32_t dst_va = ((dram_raw >= 0x1F800000u && dram_raw < 0x30000000u) ||
                       (dram_raw >= 0x40000000u && dram_raw < 0x80000000u))
                          ? dram_raw
                          : 0x80000000u + dram;
    uint64_t dst_limit = (dst_va >= 0x80000000u) ? 0xA0000000ull
                       : (dst_va >= 0x40000000u) ? 0x80000000ull
                                                 : 0x30000000ull;
    int dst_ok = dram_raw != 0xFFFFFFFFu &&
                 (uint64_t)dst_va + len <= dst_limit;
    if (dir == 0 && !dst_ok)
        fprintf(stderr,
                "[boot] PI-DMA-REFUSED #%u cart=0x%08x dram_raw=0x%08x len=%u (invalid/wrapping destination)\n",
                g_pi_dma + 1, cart, dram_raw, len);
    if (dir == 0 && len <= 0x400000u && dst_ok) {
        uint32_t off = cart - 0x10000000u;
        uint8_t *dst = (uint8_t *)pc_guest_ptr(dst_va);
        if (g_rom_mmap && (uint64_t)off + len <= g_rom_size) {
            if (len)
                memcpy(dst, g_rom_mmap + off, len);
            copied = 1;
        } else if (rom && fseeko(rom, (off_t)off, SEEK_SET) == 0) {
            if (len == 0 || fread(dst, 1, len, rom) == len)
                copied = 1;
        }
    }
    return copied;
}
static void service_pi_dma_locked(void)
{
    static int s_trace_pi = -1;
    if (s_trace_pi < 0) {
        s_trace_pi = getenv("PC_BOOT_TRACE_PI") ? 1 : 0;
    }
    const int timing = pc_pi_timing_on();
    if (timing) {
        uint64_t now = pc_hle_virtual_tick();
        while (g_pi_q_count > 0 && now >= g_pi_q[g_pi_q_head].due) {
            struct pi_pend e = g_pi_q[g_pi_q_head];
            g_pi_q_head = (g_pi_q_head + 1) & 7;
            g_pi_q_count--;
            g_pi_inflight_dir[e.dir] = 0;
            REG32(e.dir == 0 ? PI_WR_LEN : PI_RD_LEN) = 0;
            int copied = pi_do_copy(e.dir, e.dram_raw, e.cart, e.len);
            g_pi_dma++;
            if (g_pi_dma <= 20 || g_pi_dma % 200 == 0)
                if (pc_verbose()) fprintf(stderr,
                        "[boot] PI DMA #%u dir=%d %s cart=0x%08x dram=0x%08x len=%u copied=%d (timed)\n",
                        g_pi_dma, e.dir, e.dir == 0 ? "rd" : "wr", e.cart, e.dram_raw, e.len, copied);
            if (g_pi_q_count == 0)
                REG32(PI_STATUS) &= ~1u;
            /* Post OS_EVENT_PI only when registered/initialized (raw
             * boot DMA polls status directly; see legacy path). */
            pi_post_complete();
        }
    }
    for (int dir = 0; dir < 2; dir++) {
        if (g_pi_inflight_dir[dir])
            continue;
        uint32_t lenreg_va = dir == 0 ? PI_WR_LEN : PI_RD_LEN;
        uint32_t lenreg = REG32(lenreg_va);
        if (lenreg == 0)
            continue;
        uint32_t dram_raw = REG32(PI_DRAM_ADDR);
        uint32_t cart = REG32(PI_CART_ADDR);
        uint32_t len = (lenreg & 0x3FFFFFu) + 1;
        if (s_trace_pi)
            if (pc_verbose()) fprintf(stderr,
                    "[boot] PI-DMA-TRACE #%u dir=%d cart=0x%08x dram=0x%08x len=%u\n",
                    g_pi_dma + 1, dir, cart, dram_raw, len);
        if (timing) {
            uint32_t dram = dram_raw & 0x1FFFFFFFu;
            uint32_t dst_va = ((dram_raw >= 0x1F800000u && dram_raw < 0x30000000u) ||
                               (dram_raw >= 0x40000000u && dram_raw < 0x80000000u))
                                  ? dram_raw
                                  : 0x80000000u + dram;
            uint64_t dst_limit = (dst_va >= 0x80000000u) ? 0xA0000000ull
                               : (dst_va >= 0x40000000u) ? 0x80000000ull
                                                         : 0x30000000ull;
            int dst_ok = dram_raw != 0xFFFFFFFFu &&
                         (uint64_t)dst_va + len <= dst_limit;
            if (dir == 0 && !dst_ok) {
                fprintf(stderr,
                        "[boot] PI-DMA-REFUSED #%u cart=0x%08x dram_raw=0x%08x len=%u (invalid/wrapping destination)\n",
                        g_pi_dma + 1, cart, dram_raw, len);
                REG32(lenreg_va) = 0;
                g_pi_dma++;
                pi_post_complete();
                continue;
            }
            if (g_pi_q_count >= 8)
                continue; /* queue full: retry next pass (lenreg stays) */
            uint32_t off = (cart >= 0x10000000u) ? (cart - 0x10000000u) : cart;
            uint64_t now = pc_hle_virtual_tick();
            uint64_t base = now;
            if (g_pi_q_count > 0) {
                int tail = (g_pi_q_tail + 7) & 7;
                if (g_pi_q[tail].due > base) {
                    base = g_pi_q[tail].due;
                }
            }
            struct pi_pend *e = &g_pi_q[g_pi_q_tail];
            e->dir = dir;
            e->dram_raw = dram_raw;
            e->cart = cart;
            e->len = len;
            e->due = base + pc_pi_duration_ticks(off, len);
            g_pi_q_tail = (g_pi_q_tail + 1) & 7;
            g_pi_q_count++;
            g_pi_inflight_dir[dir] = 1;
            REG32(PI_STATUS) |= 1u;
            virtual_refresh_next_pass_locked();
            continue;
        }
        int copied = pi_do_copy(dir, dram_raw, cart, len);
        g_pi_dma++;
        if (g_pi_dma <= 20 || g_pi_dma % 200 == 0)
            if (pc_verbose()) fprintf(stderr,
                    "[boot] PI DMA #%u dir=%d %s cart=0x%08x dram=0x%08x len=%u copied=%d\n",
                    g_pi_dma, dir, dir == 0 ? "rd" : "wr", cart, dram_raw, len, copied);
        REG32(lenreg_va) = 0;
        REG32(PI_STATUS) &= ~1u;
        pi_post_complete();
    }
}

static void submit_sealed_dl_now(void)
{
    uint32_t parity = *(volatile uint8_t *)(uintptr_t)0x40050e8bu;
    uint32_t head = REG32(0x4004d588u + (parity & 1u) * 4u);
    uint32_t cur = head, total = 0, nchunk = 0;
    static int nchunkcap = -1;
    if (nchunkcap < 0) {
        const char *nce = getenv("IJIM_DOOR_NCHUNKCAP");
        nchunkcap = nce ? atoi(nce) : 0;
    }
    while (cur >= 0x80000000u && cur < 0x81000000u && nchunk < 8192u) {
        uint32_t nxt = REG32(cur);
        total += 256u;
        nchunk++;
        if (nchunkcap > 0 && nchunk >= (uint32_t)nchunkcap)
            break;
        if (nxt == head || nxt == 0)
            break;
        cur = nxt;
    }
    if (nchunk && head) {
        if (door_worker_enabled()) {
            struct door_req r = {(head + 8u) & 0x1FFFFFFFu, total, 1, head, nchunk};
            door_enqueue(r);
        } else {
            door_submit_sealed(head, nchunk, total);
        }
    }
}

/* ---- Synchronous hardware IO linker wraps (virtual discrete-event mode) ---
 * Eliminates all asynchronous register polling, eliminates the 20 ms wall
 * stagnation spin in osSpTaskLoad/__osSpSetPc, and anchors every AI/SP/PI/SI
 * event at the exact guest virtual tick. Legacy mode (!g_virtual_mode) passes
 * through directly to the unwrapped retail libultra bodies. */
extern void __real___osSpSetStatus(uint32_t val);
void __wrap___osSpSetStatus(uint32_t val)
{
    /* [rt64Render] True hardware M_GFXTASK launch seam: when osSpTaskStartGo
     * clears HALT (val & 1), the guest has ALREADY run
     * vring_slot_broadcast_and_vi_latch_arm (patching real VI framebuffer
     * addresses into SETCIMG and writing data_ptr = dl_cursor_snapshot_w - 8),
     * osSpTaskLoad (DMAing the 64B OSTask header to DMEM+0xFC0), and
     * msg_delivery_launch_poll_cycle (DMAing ucode_data to DMEM+0x000).
     * Submit the true task DL directly from DMEM+0xFC0 when type == M_GFXTASK (1). */
    if (!g_virtual_mode) {
        if (val & 0x0001u) {
            uint32_t task_type = REG32(0x44000FC0u);
            uint32_t data_ptr  = REG32(0x44000FF0u);
            if (task_type == 2u && data_ptr != 0u) {
                /* [ws1Audio] MusyX audio task: native HLE mix (below). */
                extern int pc_spdma_exec_audio_task(uint32_t, uint32_t);
                pc_spdma_exec_audio_task(data_ptr, REG32(0x44000FF4u));
            } else if (task_type == 1u && data_ptr != 0u) {
                uint32_t phys = data_ptr & 0x1FFFFFFFu;
                if (door_worker_enabled()) {
                    struct door_req r = {phys, 0, 0, 0, 0};
                    door_enqueue(r);
                } else {
                    pc_gfx_submit_dl(phys, 0);
                }
            }
        }
        __real___osSpSetStatus(val);
        return;
    }
    /* True N64 RCP SP_STATUS write-1-to-clear/set semantics:
     * 0x2B00 (osSpTaskLoad) preserves HALT bit 0 = 1 so __osSpSetPc succeeds
     * on iteration 1 with zero spinning; 0x0125 (osSpTaskStartGo) clears HALT
     * and schedules deterministic SP completion at now + K/8. */
    uint32_t cur = REG32(SP_STATUS);
    if (val & 0x0001u) {
        cur &= ~0x0001u; /* CLR_HALT */
    }
    if (val & 0x0002u) {
        cur |=  0x0001u; /* SET_HALT */
    }
    if (val & 0x0004u) {
        cur &= ~0x0002u; /* CLR_BROKE */
    }
    if (val & 0x0020u) {
        cur &= ~0x0020u; /* CLR_SSTEP */
    }
    if (val & 0x0040u) {
        cur |=  0x0020u; /* SET_SSTEP */
    }
    if (val & 0x0080u) {
        cur &= ~0x0040u; /* CLR_INTR_BREAK */
    }
    if (val & 0x0100u) {
        cur |=  0x0040u; /* SET_INTR_BREAK */
    }
    if (val & 0x0200u) {
        cur &= ~0x0080u; /* CLR_SIG0 (YIELD) */
    }
    if (val & 0x0400u) {
        cur |=  0x0080u; /* SET_SIG0 (YIELD) */
    }
    if (val & 0x0800u) {
        cur &= ~0x0100u; /* CLR_SIG1 (YIELDED) */
    }
    if (val & 0x1000u) {
        cur |=  0x0100u; /* SET_SIG1 (YIELDED) */
    }
    if (val & 0x2000u) {
        cur &= ~0x0200u; /* CLR_SIG2 (TASKDONE) */
    }
    if (val & 0x4000u) {
        cur |=  0x0200u; /* SET_SIG2 (TASKDONE) */
    }
    cur &= ~0x001Cu; /* DMA/IO busy always 0 (synchronous SP DMA) */
    REG32(SP_STATUS) = cur;

    if (val & 0x0001u) { /* CLR_HALT = osSpTaskStartGo(0x125) */
        pthread_mutex_lock(&g_svc_mu);
        g_sp_tasks++;
        uint32_t ds = REG32(DPC_START), de = REG32(DPC_END);
        uint32_t task_type = REG32(0x44000FC0u);
        uint32_t task_ucode = REG32(0x44000FD0u);
        uint32_t task_data_ptr = REG32(0x44000FF0u);
        if (g_sp_tasks <= 20 || (g_sp_tasks % 500u) == 0)
            if (pc_verbose()) fprintf(stderr, "[boot] SP task #%u type=%u ucode=0x%08x data_ptr=0x%08x pc_dram=0x%08x DPC=[0x%08x,0x%08x)\n",
                    g_sp_tasks, task_type, task_ucode, task_data_ptr, REG32(SP_PC_DRAM), ds, de);
        if (task_type == 2u && task_data_ptr != 0u) {
            /* [ws1Audio] M_AUDTASK (MusyX): execute the mixing contract
             * natively (pc_hle_spdma.c). Previously this fell into the
             * DPC-range submit (empty for audio) and only the SP-done
             * post fired below, so AI buffers stayed silent. OSTask
             * word9 @DMEM+0xFC0+0x24 = data_size (record count). */
            extern int pc_spdma_exec_audio_task(uint32_t, uint32_t);
            pc_spdma_exec_audio_task(task_data_ptr, REG32(0x44000FF4u));
        } else if (task_type == 1u && task_data_ptr != 0u) {
            /* M_GFXTASK: submit true OSTask.t.data_ptr (dl_cursor_snapshot_w - 8)
             * with len=0 so RT64 walks the Factor5 0xB5 chunk chain until 0xB8 ENDDL. */
            uint32_t phys = task_data_ptr & 0x1FFFFFFFu;
            if (door_worker_enabled()) {
                struct door_req r = {phys, 0, 0, 0, 0};
                door_enqueue(r);
            } else {
                pc_gfx_submit_dl(phys, 0);
            }
        } else if (de > ds) {
            if (door_worker_enabled()) {
                struct door_req r = {ds & 0x1FFFFFFFu, de - ds, 0, 0, 0};
                door_enqueue(r);
            } else {
                pc_gfx_submit_dl(ds & 0x1FFFFFFFu, de - ds);
            }
        }
        static int sp_due_div = -1;
        if (sp_due_div < 0) {
            const char *e = getenv("IJIM_SP_DUE_DIV");
            sp_due_div = e ? atoi(e) : 8;
            if (sp_due_div <= 0) {
                sp_due_div = 8;
            }
        }
        g_sp_due_tick = pc_hle_virtual_tick() +
                        pc_hle_ticks_per_field() / (uint64_t)sp_due_div;
        virtual_refresh_next_pass_locked();
        pthread_mutex_unlock(&g_svc_mu);
    }
}

/* [ws1Audio] exact AI completion cadence (fixes PCINTERACTIVE R-A2:
 * the inherited field/4 due overproduced AI completions ~2.1x at
 * DACRATE 22047 Hz, shedding 36% in the interactive sink and shifting
 * pitch). Hardware law (Ares ai/io.cpp:61; libultra Tier-1
 * osAiSetFrequency, rom_match/.../libultra/io/aisetfreq.c:560-575):
 * sample_rate_hz = 48681818 / (dacRate+1), dacRate = bits 0..13 of
 * AI_DACRATE (reg @0xA4500010), refilled by hwSpawnDaemon before the
 * first buffer (hardware_cache.c:216). One AI buffer of len bytes =
 * len/4 stereo frames; virtual ticks run at 60 fields/s with
 * pc_hle_ticks_per_field() ticks/field, so
 *   duration_ticks = (len/4) * ticks_per_field * 60 / hz
 *                  = len * ticks_per_field * 15 / hz.
 * For the MusyX 0x300 B buffer at 22047 Hz: 8164 ticks vs the old
 * field/4 = 3906 (ratio 2.09). Round-to-nearest; min 1 tick.
 * If AI_DACRATE has not been latched yet (dacRate==0), fall back to
 * the last latched rate, else the legacy field/4 (pre-first-buffer
 * kicks only; hwSpawnDaemon sets the rate before hwDaemonThread's
 * first osAiSetNextBuffer, so this is a belt-and-braces path). */
static uint32_t g_ai_last_hz;
static uint32_t pc_ai_sample_rate_hz(void)
{
    uint32_t dacrate = REG32(0xA4500010u) & 0x3FFFu;
    if (dacrate != 0) {
        uint32_t hz = 48681818u / (dacrate + 1u);
        if (hz != 0)
            g_ai_last_hz = hz;
        return hz;
    }
    return g_ai_last_hz;
}
static uint64_t pc_ai_duration_ticks(uint32_t len_bytes)
{
    uint64_t tpf = pc_hle_ticks_per_field();
    uint32_t hz;
    len_bytes &= ~3u;
    if (len_bytes == 0)
        return tpf / 4;
    hz = pc_ai_sample_rate_hz();
    if (hz == 0)
        return tpf / 4;
    {
        uint64_t num = (uint64_t)len_bytes * tpf * 15ull;
        uint64_t ticks = (num + hz / 2) / hz;
        return ticks ? ticks : 1;
    }
}
/* Legacy poller iteration count at the same exact duration: the old
 * law was 20 iterations ~= field/4 at ~80 polls/field (200us poll);
 * keep that scale so legacy mode only changes by the cadence ratio. */
static int pc_ai_due_iters(uint32_t len_bytes)
{
    uint64_t tpf = pc_hle_ticks_per_field();
    uint64_t ticks = pc_ai_duration_ticks(len_bytes);
    uint64_t iters = (ticks * 80ull + tpf - 1) / tpf;
    if (iters < 1)
        iters = 1;
    if (iters > 100000)
        iters = 100000;
    return (int)iters;
}

extern void pc_audit_note_ai_buf(uint32_t dram_addr, int32_t len);
extern int32_t __real_osAiSetNextBuffer(int32_t dramAddrWord, int32_t dmaLenBytes);
int32_t __wrap_osAiSetNextBuffer(int32_t dramAddrWord, int32_t dmaLenBytes)
{
    int32_t r = __real_osAiSetNextBuffer(dramAddrWord, dmaLenBytes);
    if (g_virtual_mode && r == 0 && dmaLenBytes != 0) {
        pc_audit_note_ai_buf((uint32_t)dramAddrWord, dmaLenBytes);
#ifdef PC_PORT_INTERACTIVE
        g_ai_last_addr = (uint32_t)dramAddrWord & 0x1FFFFFFFu;
        g_ai_last_len = (uint32_t)dmaLenBytes & ~3u;
#endif
        pthread_mutex_lock(&g_svc_mu);
        REG32(0xA4500004u) = 0; /* consume AI_LEN synchronously */
        REG32(AI_STATUS_REG) |= AI_STATUS_FULL_BIT; /* AI_STATUS busy/full */
        g_ai_due_tick = pc_hle_virtual_tick() +
                        pc_ai_duration_ticks((uint32_t)dmaLenBytes & ~3u);
        g_ai_kicks++;
        virtual_refresh_next_pass_locked();
        pthread_mutex_unlock(&g_svc_mu);
    }
    return r;
}

extern int32_t __real___osPiRawStartDma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
int32_t __wrap___osPiRawStartDma(int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    int32_t r = __real___osPiRawStartDma(dir, devAddr, dramAddr, size);
    if (g_virtual_mode && r == 0) {
        pc_hle_token_service_enter();
        pthread_mutex_lock(&g_svc_mu);
        service_pi_dma_locked();
        pthread_mutex_unlock(&g_svc_mu);
        pc_hle_token_service_leave();
    }
    return r;
}

extern int32_t __real_osEPiRawStartDma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size);
int32_t __wrap_osEPiRawStartDma(void *pihandle, int32_t dir, uint32_t devAddr, void *dramAddr, uint32_t size)
{
    int32_t r = __real_osEPiRawStartDma(pihandle, dir, devAddr, dramAddr, size);
    if (g_virtual_mode && r == 0) {
        pc_hle_token_service_enter();
        pthread_mutex_lock(&g_svc_mu);
        service_pi_dma_locked();
        pthread_mutex_unlock(&g_svc_mu);
        pc_hle_token_service_leave();
    }
    return r;
}

/* [padPresent] PIF/SI controller emulation (host HLE layer; no matched-C
 * counterpart -- SI/PIF servicing is host-side interrupt timing, source-first
 * test exempt per AGENTS.md SS-L item 6; guest-visible belief changes are
 * itemized in PADPRESENT_FINDINGS.md).
 *
 * Protocol (retail libultra Tier-1 + Ares read-only reference):
 *  - PIF RAM stream: 0xFE=end, 0xFF=alignment padding (no channel bump),
 *    0x00=skip channel, 0xFD=channel reset, else txsize/rxsize-length
 *    packet whose first tx byte is the joybus command
 *    (Ares n64/pif/hle.cpp joyParse/joyRun).
 *  - Info/reset cmd 0x00 (libultra __osPackRequestData cmd=0,
 *    controller.c:711-733) and 0xFF (Ares gamepad.cpp:173) both answer
 *    3 bytes [typeh=0x05, typel=0x00, status]. Status 0x02 = standard
 *    controller present, NO pak in slot (Ares gamepad.cpp:183;
 *    CONT_CARD_PULL libultraship os.h:54). libultra decodes
 *    type = typel<<8|typeh = 0x0005, errno from rxsize bits 7:6
 *    (controller.c __osContGetInitData:695-701).
 *  - Read buttons cmd 0x01 (contreaddata.c __osPackReadData:691-711)
 *    answers 4 bytes [button BE u16, stick_x s8, stick_y s8]
 *    (Ares gamepad.cpp:190-201, read() byte order:354-436).
 *  - Pak read cmd 0x02 / write cmd 0x03 (contramread.c:710-733,
 *    contramwrite.c): no pak in slot -- Ares gamepad.cpp:211-261 /
 *    339-345 zero the data and return dataCRC ^ 0xFF, which makes
 *    libultra __osContRamRead/Write fall into __osPfsGetStatus
 *    (status bit0 clear => ret 1, no-pak; pfsgetstatus.c:647-666).
 *  - Channels 1-3 (absent) and channel 4 (cart/EEPROM): recv region
 *    zeroed, rxsize byte left clean -- byte-identical to the proven
 *    pre-padPresent zeroing path (type 0 / no-EEPROM for
 *    __osEepStatus). Deliberate deviation from Ares' invalid-response
 *    0x80 rxsize bit: keeps errno==0 exactly as the shipped harness
 *    has always delivered for absent devices.
 *
 * Game-side effect (matched Tier-1): pad_event_daemon.c
 * pad_records_pump (lines 347-376) requires errno not in {4,8} AND
 * (type & 1) for a connected pad; zeroed responses gave type 0, so
 * ch0 was disconnected and g_no_controller_flag stayed set
 * (engine_boot_main.c no_controller_overlay_prepend:218-233).
 * With type 0x0005 the overlay clears and scripted buttons flow.
 *
 * Input injection (minimal, tick-keyed -- AGENTS.md SS-B laws):
 *   IJIM_PAD_SCRIPT="<startField>-<endField>=<buttonsHex>[,<stickX>,<stickY>][;...]"
 *   e.g. "1800-1900=0x1000" presses START for virtual fields 1800..1900.
 *   Field = pc_hle_virtual_tick()/ticks_per_field in virtual mode
 *   (the unified tick engine clock), else g_vi_ticks. Responses are
 *   computed synchronously at SI-DMA issue from that field, so they
 *   are byte-identical across runs under any host load. INERT when
 *   unset (connected controller, buttons=0, stick=0). LOUD refusal:
 *   any malformed entry disables the whole script (buttons stay 0)
 *   rather than half-loading choreography.
 *   IJIM_PAD_PRESENT=0 restores the legacy all-zero no-controller
 *   responses (A/B control). */

struct pad_script_entry {
    uint64_t start_field, end_field;
    uint16_t buttons;
    int8_t stick_x, stick_y;
};
static struct pad_script_entry g_pad_script[1024]; /* sized for multi-minute gameplay replays */
static int g_pad_script_n;
static int g_pad_script_state; /* 0=unparsed, 1=ok, -1=refused/disabled */
static int g_pad_present = 1;  /* IJIM_PAD_PRESENT=0 -> legacy zeroing */
static int g_pad_cfg_state;    /* 0=unparsed */
static uint16_t g_pad_last_btn_logged = 0xFFFFu;
static unsigned g_pif_info_ch0;

static void pad_config_parse_once(void)
{
    if (g_pad_cfg_state)
        return;
    g_pad_cfg_state = 1;
    const char *pp = getenv("IJIM_PAD_PRESENT");
    if (pp && pp[0] == '0') {
        g_pad_present = 0;
        if (pc_verbose()) fprintf(stderr, "[padpresent] IJIM_PAD_PRESENT=0: legacy "
                        "no-controller (all-zero) PIF responses\n");
    }
    if (g_pad_present)
        if (pc_verbose()) fprintf(stderr, "[padpresent] standard controller PRESENT on "
                        "ch0 (type 0x05/0x00 status 0x02 no-pak), "
                        "ch1-3/cart absent\n");
}

static void pad_script_parse_once(void)
{
    if (g_pad_script_state)
        return;
    const char *e = getenv("IJIM_PAD_SCRIPT");
    if (!e || !*e) {
        g_pad_script_state = 1; /* inert: no entries */
        return;
    }
    static char buf[65536]; /* sized for multi-minute gameplay replays */
    if (strlen(e) >= sizeof(buf)) {
        fprintf(stderr, "[padpresent] IJIM_PAD_SCRIPT REFUSED: too long "
                        "(%zu bytes, max %zu); script disabled\n",
                strlen(e), sizeof(buf) - 1);
        g_pad_script_state = -1;
        return;
    }
    strcpy(buf, e);
    int n = 0, ok = 1;
    char *save = NULL;
    for (char *ent = strtok_r(buf, ";", &save); ent;
         ent = strtok_r(NULL, ";", &save)) {
        while (*ent == ' ' || *ent == '\t')
            ent++;
        char *assign = strchr(ent, '=');
        char *dash = strchr(ent, '-');
        if (!assign || !dash || dash > assign || n >= 1024) {
            ok = 0;
            break;
        }
        *dash = '\0';
        *assign = '\0';
        char *p1, *p2, *p3;
        unsigned long long s = strtoull(ent, &p1, 10);
        unsigned long long en = strtoull(dash + 1, &p2, 10);
        unsigned long btn = strtoul(assign + 1, &p3, 0);
        if (*p1 || *p2 || en < s || btn > 0xFFFFu) {
            ok = 0;
            break;
        }
        long sx = 0, sy = 0;
        if (*p3 == ',') {
            char *q;
            sx = strtol(p3 + 1, &q, 10);
            if (*q != ',') {
                ok = 0;
                break;
            }
            sy = strtol(q + 1, &q, 10);
            if (*q || sx < -128 || sx > 127 || sy < -128 || sy > 127) {
                ok = 0;
                break;
            }
        } else if (*p3) {
            ok = 0;
            break;
        }
        for (int i = 0; i < n; i++)
            if (s <= g_pad_script[i].end_field &&
                en >= g_pad_script[i].start_field) {
                    ok = 0;
                    break;
                }
        if (!ok) {
            break;
        }
        g_pad_script[n++] = (struct pad_script_entry){
            s, en, (uint16_t)btn, (int8_t)sx, (int8_t)sy
        };
    }
    if (!ok || n == 0) {
        fprintf(stderr, "[padpresent] IJIM_PAD_SCRIPT REFUSED (malformed "
                        "or overlapping entry); script disabled, buttons "
                        "stay 0\n");
        g_pad_script_n = 0;
        g_pad_script_state = -1;
        return;
    }
    g_pad_script_n = n;
    g_pad_script_state = 1;
    if (pc_verbose()) fprintf(stderr, "[padpresent] IJIM_PAD_SCRIPT ok: %d entr%s\n",
            n, n == 1 ? "y" : "ies");
}

/* ch0 button/stick state at the current virtual field. */
static void pad_ch0_state(uint16_t *btn, int8_t *sx, int8_t *sy)
{
    *btn = 0;
    *sx = 0;
    *sy = 0;
    pad_script_parse_once();
#ifdef PC_PORT_INTERACTIVE
    /* [pcInteractive] live latch must remain reachable with NO script
     * configured (the pre-existing early return made it unreachable --
     * caught by the keys6 leg: latch=0x8000, guest never sampled). */
    const int has_script = (g_pad_script_state == 1 && g_pad_script_n > 0);
    if (!has_script && !g_interactive_on)
        return;
#else
    if (g_pad_script_state != 1 || g_pad_script_n == 0)
        return;
#endif
    uint64_t field;
    if (g_virtual_mode) {
        uint64_t tpf = pc_hle_ticks_per_field();
        field = tpf ? pc_hle_virtual_tick() / tpf : 0;
    } else {
        field = g_vi_ticks;
    }
    for (int i = 0; i < g_pad_script_n; i++) {
        if (field >= g_pad_script[i].start_field &&
            field <= g_pad_script[i].end_field) {
            *btn = g_pad_script[i].buttons;
            *sx = g_pad_script[i].stick_x;
            *sy = g_pad_script[i].stick_y;
            /* [pcInteractive] declared script = demo override (highest
             * precedence in the shipped ijim_pad_merge law): a matching
             * script entry wins over the live latch below. */
            if (*btn && *btn != g_pad_last_btn_logged) {
                g_pad_last_btn_logged = *btn;
                if (pc_verbose()) fprintf(stderr, "[padpresent] scripted buttons=0x%04x "
                                "stick=%d,%d at field=%llu\n",
                        *btn, *sx, *sy, (unsigned long long)field);
            }
            return;
        }
    }
    g_pad_last_btn_logged = 0;
#ifdef PC_PORT_INTERACTIVE
    /* [pcInteractive] live latch (keyboard/gamepad sampled by the
     * interactive poll on the main thread; applied here at SI service,
     * i.e. at virtual service boundaries -- wall clock never enters
     * guest-visible ordering). IJIM_PAD_PRESENT=0 still forces absent
     * above in pif_service_buffer. Inert when interactive not armed. */
    if (g_interactive_on) {
        uint16_t lb;
        int8_t lx, ly;
        int have;
        pc_interactive_pad_state(&lb, &lx, &ly, &have);
        if (have) {
            *btn = lb;
            *sx = lx;
            *sy = ly;
            static uint16_t live_last_logged = 0xFFFFu; /* own slot: script path resets g_pad_last_btn_logged per call */
            if (lb != live_last_logged) {
                live_last_logged = lb;
                if (lb)
                    fprintf(stderr, "[pc-interactive] live buttons=0x%04x stick=%d,%d at field=%llu\n",
                            lb, lx, ly, (unsigned long long)field);
            }
        }
    }
#endif
}

/* libultra __osContDataCrc (crc.c member 1) == Ares PIF::dataCRC:
 * 33 rounds over the 32 data bytes plus a zero byte. */
static uint8_t pif_data_crc(const uint8_t *data)
{
    uint8_t temp = 0;
    for (int i = 0; i <= 32; i++) {
        for (int j = 7; j >= 0; j--) {
            uint8_t mask = (temp & 0x80) ? 0x85 : 0;
            temp = (uint8_t)(temp << 1);
            if (i != 32 && (data[i] & (1u << j)))
                temp |= 1;
            temp ^= mask;
        }
    }
    return temp;
}

/* Service one 64B PIF RAM buffer in place (see protocol comment above). */
static void pif_service_buffer(uint8_t *buf)
{
    pad_config_parse_once();
    if (!g_pad_present) {
        memset(buf, 0, 64);
        return;
    }
    {   /* IJIM_PAD_DEBUG=1: dump the first 40 serviced streams. */
        static int dbg = -1;
        static unsigned dbg_n;
        if (dbg < 0) {
            const char *e = getenv("IJIM_PAD_DEBUG");
            dbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (dbg && dbg_n < 40) {
            dbg_n++;
            fprintf(stderr, "[padpresent-dbg] svc #%u buf@0x%08x:",
                    dbg_n, (unsigned)(uintptr_t)buf);
            for (int i = 0; i < 24; i++)
                fprintf(stderr, " %02x", buf[i]);
            fprintf(stderr, "\n");
        }
    }
    uint32_t off = 0;
    int channel = 0;
    while (channel < 5 && off < PIF_RAM_SIZE) {
        uint8_t send = buf[off++];
        if (send == PIF_TX_END) {
            break; /* end of packets */
        }
        if (send == PIF_TX_PAD) {
            continue; /* alignment padding */
        }
        if (send == PIF_TX_SKIP_CH || send == PIF_TX_RESET_CH) {
            channel++;
            continue;
        }
        if (off >= PIF_RAM_SIZE) {
            break;
        }
        uint8_t recv = buf[off++];
        uint32_t tx = send & PIF_LEN_MASK, rx = recv & PIF_LEN_MASK;
        uint32_t in_off = off, out_off = off + tx;
        off = out_off + rx;
        if (off > PIF_RAM_SIZE) {
            off = PIF_RAM_SIZE;
        }
        if (send & PIF_FLAG_MASK) {
            channel++;
            continue;
        }
        /* skip/reset flags */
        /* recv region defaults to zeros (absent ch1-3, cart ch4
         * when no EEPROM is enabled, unknown ch0 commands); ch0
         * known commands and the [ws3Saves] ch4 EEPROM fill below. */
        for (uint32_t i = 0; i < rx && out_off + i < PIF_RAM_SIZE; i++)
            buf[out_off + i] = 0;
        {   /* [ws3Saves] PIF census (IJIM_PIF_CENSUS=1 prints at exit;
             * counting itself is guest-invisible). */
            int kind = PC_PERSIST_C_OTHER;
            if (tx >= 1 && in_off < PIF_RAM_SIZE) {
                uint8_t c0 = buf[in_off];
                if (c0 == JOYBUS_CMD_INFO || c0 == JOYBUS_CMD_RESET)
                    kind = (channel == 4) ? PC_PERSIST_C_EEP_STATUS
                                          : PC_PERSIST_C_INFO;
                else if (c0 == JOYBUS_CMD_READ_PAD && channel == 0)
                    kind = PC_PERSIST_C_READ_BUTTONS;
                else if (c0 == JOYBUS_CMD_PAK_READ)
                    kind = PC_PERSIST_C_PAK_READ;
                else if (c0 == JOYBUS_CMD_PAK_WRITE)
                    kind = PC_PERSIST_C_PAK_WRITE;
                else if (c0 == JOYBUS_CMD_EEP_READ && channel == 4)
                    kind = PC_PERSIST_C_EEP_READ;
                else if (c0 == JOYBUS_CMD_EEP_WRITE && channel == 4)
                    kind = PC_PERSIST_C_EEP_WRITE;
            }
            pc_persist_census_hit(channel, kind);
        }
        /* [ws3Saves] cart serial EEPROM on ch4 (conteepread/write +
         * __osEepStatus; ares cartridge/joybus.cpp arms). Disabled
         * (default) leaves the zeroed recv region byte-identical to
         * the pre-ws3Saves behaviour (type 0 = no EEPROM). */
        if (channel == 4 && pc_persist_eep_enabled() && tx >= 1 &&
            in_off < PIF_RAM_SIZE) {
            uint8_t cmd = buf[in_off];
            if ((cmd == JOYBUS_CMD_INFO || cmd == JOYBUS_CMD_RESET) && rx >= 3) {
                if (out_off + 1 < PIF_RAM_SIZE)
                    buf[out_off + 1] =
                        pc_persist_eep_size() == 2048 ? JOYBUS_EEP_16K_TYPE : JOYBUS_EEP_4K_TYPE;
                if (out_off + 2 < PIF_RAM_SIZE)
                    buf[out_off + 2] =
                        pc_persist_eep_busy_poll() ? JOYBUS_EEP_BUSY_BIT : 0x00;
            } else if (cmd == JOYBUS_CMD_EEP_READ && tx >= 2 && rx >= 1) {
                uint8_t data[8];
                int ok = pc_persist_eep_read(buf[in_off + 1], data);
                (void)ok; /* busy/oob already filled 0xFF (ares) */
                for (uint32_t i = 0; i < rx && i < 8 &&
                     out_off + i < PIF_RAM_SIZE;
                     i++)
                    buf[out_off + i] = data[i];
            } else if (cmd == JOYBUS_CMD_EEP_WRITE && tx >= 10 && rx >= 1) {
                if (in_off + 10 <= PIF_RAM_SIZE) {
                    int wr = pc_persist_eep_write(buf[in_off + 1],
                                                  &buf[in_off + 2]);
                    if (out_off < PIF_RAM_SIZE)
                        buf[out_off] = (wr == 1) ? JOYBUS_EEP_BUSY_BIT : 0x00;
                }
            }
        }
        if (channel == 0 && tx >= 1 && in_off < PIF_RAM_SIZE) {
            uint8_t cmd = buf[in_off];
            if ((cmd == JOYBUS_CMD_INFO || cmd == JOYBUS_CMD_RESET) && rx >= 1) {
                /* [ws3Saves] status 0x01 = pak present (ares
                 * gamepad.cpp status arm), 0x02 = absent (the
                 * pre-ws3Saves constant, kept when pak disabled). */
                uint8_t pak_st = pc_persist_pak_enabled() ? JOYBUS_PAK_PRESENT : JOYBUS_PAK_ABSENT;
                if (out_off < PIF_RAM_SIZE) {
                    buf[out_off] = JOYBUS_PAD_TYPE_HI;
                }
                if (rx > 1 && out_off + 1 < PIF_RAM_SIZE) {
                    buf[out_off + 1] = JOYBUS_PAD_TYPE_LO;
                }
                if (rx > 2 && out_off + 2 < PIF_RAM_SIZE) {
                    buf[out_off + 2] = pak_st;
                }
                if (++g_pif_info_ch0 <= 3)
                    if (pc_verbose()) fprintf(stderr, "[padpresent] ch0 INFO #%u -> "
                                    "05 00 %02x (%s)\n",
                            g_pif_info_ch0, pak_st,
                            pak_st == JOYBUS_PAK_PRESENT ? "standard pad, pak present"
                                                         : "standard pad, no pak");
            } else if (cmd == JOYBUS_CMD_READ_PAD) {
                uint16_t btn;
                int8_t sx, sy;
                pad_ch0_state(&btn, &sx, &sy);
                if (rx > 0 && out_off < PIF_RAM_SIZE)
                    buf[out_off] = (uint8_t)(btn >> 8);
                if (rx > 1 && out_off + 1 < PIF_RAM_SIZE)
                    buf[out_off + 1] = (uint8_t)btn;
                if (rx > 2 && out_off + 2 < PIF_RAM_SIZE)
                    buf[out_off + 2] = (uint8_t)sx;
                if (rx > 3 && out_off + 3 < PIF_RAM_SIZE)
                    buf[out_off + 3] = (uint8_t)sy;
            } else if (cmd == JOYBUS_CMD_PAK_READ) { /* pak read */
                /* [ws3Saves] present pak: 32 data bytes + plain
                 * dataCRC. Absent/bad address CRC: zeroed data +
                 * CRC^0xFF (pre-ws3Saves bytes, ares no-pak arm). */
                uint8_t pdata[32];
                int pok = (tx >= 3 && in_off + 2 < PIF_RAM_SIZE) &&
                          pc_persist_pak_read(&buf[in_off + 1], pdata);
                if (rx >= 33 && out_off + 32 < PIF_RAM_SIZE) {
                    if (pok) {
                        for (uint32_t i = 0; i < 32; i++)
                            buf[out_off + i] = pdata[i];
                        buf[out_off + 32] = pif_data_crc(pdata);
                    } else {
                        uint8_t zero32[32] = {0};
                        buf[out_off + 32] = pif_data_crc(zero32) ^ 0xFFu;
                    }
                }
            } else if (cmd == JOYBUS_CMD_PAK_WRITE) { /* pak write */
                if (rx >= 1 && out_off < PIF_RAM_SIZE) {
                    uint32_t len = tx >= 3 ? tx - 3 : 0;
                    if (len > 32) {
                        len = 32;
                    }
                    uint8_t c = 0;
                    uint8_t wdata[32] = {0};
                    if (len == 32 && in_off + 3 + 32 <= PIF_RAM_SIZE)
                        c = pif_data_crc(&buf[in_off + 3]);
                    else if (len == 32) {
                        uint8_t tmp[32] = {0};
                        for (uint32_t i = 0; i < 32 &&
                             in_off + 3 + i < PIF_RAM_SIZE;
                             i++)
                            tmp[i] = buf[in_off + 3 + i];
                        c = pif_data_crc(tmp);
                    }
                    /* [ws3Saves] present pak: store + plain CRC
                     * (ares write arm); absent/bad addr CRC keeps
                     * the CRC^0xFF no-pak reply. */
                    int pok = 0;
                    if (len == 32 && in_off + 3 + 32 <= PIF_RAM_SIZE) {
                        memcpy(wdata, &buf[in_off + 3], 32);
                        pok = pc_persist_pak_write(&buf[in_off + 1],
                                                   wdata);
                    }
                    buf[out_off] = pok ? c : (uint8_t)(c ^ 0xFFu);
                }
            }
        }
        channel++;
    }
}

extern int32_t __real___osSiRawStartDma(int32_t dir, int32_t pifDmaAddr);
int32_t __wrap___osSiRawStartDma(int32_t dir, int32_t pifDmaAddr)
{
    int32_t r = __real___osSiRawStartDma(dir, pifDmaAddr);
    {   /* IJIM_PAD_DEBUG: surface busy refusals (r!=0 -> no service,
         * no completion post; caller parks in recv). */
        static int dbg = -1;
        static unsigned dbg_n;
        if (dbg < 0) {
            const char *e = getenv("IJIM_PAD_DEBUG");
            dbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (dbg && dbg_n < 40) {
            dbg_n++;
            fprintf(stderr, "[padpresent-dbg] SiRawStartDma #%u dir=%d "
                            "addr=0x%08x r=%d tick=%llu\n",
                    dbg_n, dir, (uint32_t)pifDmaAddr, r,
                    (unsigned long long)pc_hle_virtual_tick());
        }
        if (dbg && r != 0 && dbg_n < 20) {
            dbg_n++;
            fprintf(stderr, "[padpresent-dbg] SiRawStartDma REFUSED #%u "
                            "dir=%d addr=0x%08x r=%d busy(0xA4800018)=0x%08x "
                            "si_status(0xA4800010)=0x%08x\n",
                    dbg_n, dir, (uint32_t)pifDmaAddr, r,
                    REG32(SI_BUSY_REG), REG32(SI_STATUS));
        }
    }
    if (g_virtual_mode && r == 0) {
        pc_hle_token_service_enter();
        pthread_mutex_lock(&g_svc_mu);
        if (dir == 0) {
            /* [padPresent] lay the PIF response into the buffer being
             * read back before SI completion posts below (synchronous
             * at DMA issue; buttons sampled at the current virtual
             * tick, see pif_service_buffer). Fall back to the three
             * known buffers if the addr arg is not a mirror VA. */
            uint32_t va = (uint32_t)pifDmaAddr;
            if ((va >= 0x1F800000u && va < 0x30000000u) ||
                (va >= 0x40000000u && va < 0xA0000000u)) {
                pif_service_buffer((uint8_t *)(uintptr_t)va);
            } else {
                static const uint32_t pif_bufs[3] = {
                    0x400684b0u, 0x400684f0u, 0x40069a00u};
                for (int b = 0; b < 3; b++)
                    pif_service_buffer((uint8_t *)(uintptr_t)pif_bufs[b]);
            }
        }
        REG32(SI_PIF_RD64B_REG) = 0;
        REG32(SI_PIF_WR64B_REG) = 0;
        REG32(SI_STATUS) &= ~1u;
        uint32_t q = REG32(0x4006acb0u + 5u * 8u);
        uint32_t m = REG32(0x4006acb0u + 5u * 8u + 4u);
        if (q != 0)
            sync_release((void *)(uintptr_t)q, (void *)(uintptr_t)m, 0);
        g_si_unblock++;
        pthread_mutex_unlock(&g_svc_mu);
        pc_hle_token_service_leave();
    }
    return r;
}

extern void __real_frame_post_seal_gc(uint32_t mode);
void __wrap_frame_post_seal_gc(uint32_t mode)
{
    pc_gfx_set_game_refresh_rate(mode == 2u ? 30u : 60u);
    {
        static int phys_trace = -1;
        if (phys_trace < 0) {
            const char *e = getenv("IJIM_PHYS_TRACE");
            phys_trace = (e && e[0] == '1') ? 1 : 0;
        }
        if (phys_trace) {
            uint32_t p0 = *(const volatile uint32_t *)(uintptr_t)0x4007da6cu;
            uint32_t th = (p0 >= 0x40000000u && p0 < 0x80800000u)
                ? *(const volatile uint32_t *)(uintptr_t)p0 : 0u;
            if (th >= 0x40000000u && th < 0x80800000u) {
                const uint8_t *t = (const uint8_t *)(uintptr_t)th;
                float dt = *(const volatile float *)(uintptr_t)0x4004d044u;
                float tacc = *(const volatile float *)(uintptr_t)0x4004d068u;
                int32_t sf = *(const volatile int32_t *)(uintptr_t)0x4007da50u;
                float px, py, pz, vx, vy, vz, fx, fy;
                memcpy(&px, t + 0x70, 4);
                memcpy(&py, t + 0x74, 4);
                memcpy(&pz, t + 0x78, 4);
                memcpy(&vx, t + 0x188, 4);
                memcpy(&vy, t + 0x18C, 4);
                memcpy(&vz, t + 0x190, 4);
                memcpy(&fx, t + 0x44, 4);
                memcpy(&fy, t + 0x50, 4);
                fprintf(stderr, "[phys-trace] vi=%u mode=%u sf=%d dt=%.6f t=%.4f ms=0x%02x pos=(%.5f,%.5f,%.5f) vel=(%.5f,%.5f,%.5f) fwd=(%.4f,%.4f)\n",
                        g_vi_ticks, mode, sf, dt, tacc, (unsigned)t[7], px, py, pz, vx, vy, vz, fx, fy);
            }
        }
    }
    __real_frame_post_seal_gc(mode);
    /* [rt64Render] Legacy sealed-frame pool-head submission is disabled by
     * default: real frames are submitted at M_GFXTASK launch in
     * __wrap___osSpSetStatus after vring_slot_broadcast_and_vi_latch_arm
     * patches SETCIMG and sets OSTask.t.data_ptr. Env IJIM_LEGACY_SEALED_DOOR=1
     * restores the old door for A/B comparison. */
    static int legacy_sealed = -1;
    if (legacy_sealed < 0) {
        const char *e = getenv("IJIM_LEGACY_SEALED_DOOR");
        legacy_sealed = (e && e[0] == '1') ? 1 : 0;
    }
    if (legacy_sealed && g_virtual_mode && *(volatile uint8_t *)(uintptr_t)0x40050e93u) {
        pthread_mutex_lock(&g_svc_mu);
        submit_sealed_dl_now();
        pthread_mutex_unlock(&g_svc_mu);
    }
}

extern void __real_hwFrameDone(void);
void __wrap_hwFrameDone(void)
{
    if (!g_virtual_mode) {
        __real_hwFrameDone();
        return;
    }
    extern volatile int16_t voice_slots_left_h;
    extern volatile uint16_t audio_voice_count_h;
    extern uint32_t msx_hw_hooks[];
    extern void hwMixerUpdate(void);
    voice_slots_left_h = (int16_t)audio_voice_count_h;
    while (voice_slots_left_h > 0)
        pc_hle_token_yield_for_event();
    uint32_t cb = msx_hw_hooks[3]; /* SAL_HOOKS_N64.frameCb @ +0x0C */
    if (cb)
        ((void (*)(void (*)(void)))(uintptr_t)cb)(hwMixerUpdate);
}

/* [padPresent] OSTimer expiry synthesis (virtual mode only).
 * Retail: COP0 timer interrupt (type 14) runs __osTimerInterrupt
 * (matched_compat timerintr.c member 1): decrement the delta-list head
 * by elapsed Count cycles, expire due timers (unlink, osSendMesg to
 * t->mq/t->msg, reinsert if periodic). pc_port never synthesizes that
 * interrupt (pc_cop0.c: "no type-14 timer-interrupt synthesis exists
 * in either mode", R-TT6), so osContInit's 500ms timer wait
 * (libultra controller.c:658-662) parks the pad daemon forever in
 * virtual mode -- proven by SIGUSR2 park dump: event_gate_service_
 * daemon -> os_cont_init -> sync_acquire (timer-queue recv), and zero
 * ch0 SI DMAs issued. The PIF fix alone cannot clear "No Controller"
 * while the daemon never queries. This pass replicates the retail
 * expiry walk at virtual service-pass deadlines (Count from
 * pc_hle_count, the same counter osGetCount reads), posting via the
 * virtual svc_post FIFO. Host HLE layer (interrupt generation has no
 * matched-C counterpart; the walk replicates timerintr.c). */
struct pad_timer {
    uint32_t next, prev;
    uint64_t interval, value;
    uint32_t mq, msg;
};
extern uint32_t __osTimerList __attribute__((weak));
extern uint32_t __osTimerCounter __attribute__((weak));
extern uint64_t __osInsertTimer(void *) __attribute__((weak));
extern uint32_t pc_hle_count(void);

static void timer_expiry_service(void)
{
    {
        static int edbg = -1;
        static unsigned en;
        if (edbg < 0) {
            const char *e = getenv("IJIM_PAD_DEBUG");
            edbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (edbg && en < 6) {
            en++;
            struct pad_timer *h0 =
                __osTimerList
                    ? (struct pad_timer *)(uintptr_t)__osTimerList
                    : NULL;
            fprintf(stderr, "[padpresent-dbg] timer-entry #%u list=0x%x "
                            "counter=%u ins=%p head_next=0x%x\n",
                    en, __osTimerList, __osTimerCounter,
                    (void *)__osInsertTimer, h0 ? h0->next : 0);
        }
    }
    if (!__osTimerList || !__osInsertTimer)
        return;
    struct pad_timer *head =
        (struct pad_timer *)(uintptr_t)__osTimerList;
    if (!head || head->next == __osTimerList)
        return;
    if (__osTimerCounter == 0) {
        /* __osSetTimerIntr's counter store never lands in this
         * harness (Compare is a shadow); adopt the current Count as
         * epoch so deltas accrue from first observation. */
        __osTimerCounter = pc_hle_count();
        return;
    }
    {
        static int dbg = -1;
        static unsigned dbg_n;
        if (dbg < 0) {
            const char *e = getenv("IJIM_PAD_DEBUG");
            dbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (dbg && dbg_n < 12) {
            struct pad_timer *t0 =
                (struct pad_timer *)(uintptr_t)head->next;
            dbg_n++;
            fprintf(stderr, "[padpresent-dbg] timer head t=%p "
                            "value=%llu interval=%llu mq=0x%x "
                            "counter=%u count=%u\n",
                    (void *)t0, (unsigned long long)t0->value,
                    (unsigned long long)t0->interval, t0->mq,
                    __osTimerCounter, pc_hle_count());
        }
    }
    static unsigned expired_logged;
    for (int iter = 0; iter < 64; iter++) {
        struct pad_timer *t =
            (struct pad_timer *)(uintptr_t)head->next;
        if ((uint32_t)(uintptr_t)t == __osTimerList) {
            __osTimerCounter = 0;
            return;
        }
        /* Sanity: timer nodes live on guest-thread stacks
         * (0x20xxxxxx-0x2axxxxxx mirror stacks), in host BSS/image
         * (>=0x400000, e.g. __osBaseTimer at 0x5f6be0), or in the
         * guest mirror [0x40000000,0xC0000000). Anything else means
         * a foreign list layout (e.g. LUS 64-bit-pointer OSTimer) --
         * bail rather than dereference garbage. */
        uintptr_t ta = (uintptr_t)t;
        if ((ta & 3u) || ta < 0x400000u ||
            (ta >= 0x30000000u && ta < 0x40000000u) ||
            ta >= 0xC0000000u) {
            static int warned;
            if (!warned) {
                warned = 1;
                fprintf(stderr, "[padpresent] OSTimer walk REFUSED "
                                "implausible node 0x%lx; service "
                                "disabled\n",
                        (unsigned long)ta);
            }
            return;
        }
        uint32_t count = pc_hle_count();
        uint32_t elapsed = count - __osTimerCounter;
        __osTimerCounter = count;
        if ((uint64_t)elapsed < t->value) {
            t->value -= elapsed;
            return;
        }
        struct pad_timer *pv = (struct pad_timer *)(uintptr_t)t->prev;
        struct pad_timer *nx = (struct pad_timer *)(uintptr_t)t->next;
        if (((uintptr_t)pv & 3u) || ((uintptr_t)nx & 3u) ||
            (uintptr_t)pv < 0x400000u || (uintptr_t)nx < 0x400000u ||
            ((uintptr_t)pv >= 0x30000000u &&
             (uintptr_t)pv < 0x40000000u) ||
            ((uintptr_t)nx >= 0x30000000u &&
             (uintptr_t)nx < 0x40000000u) ||
            (uintptr_t)pv >= 0xC0000000u || (uintptr_t)nx >= 0xC0000000u)
            return;
        pv->next = t->next;
        nx->prev = t->prev;
        t->next = 0;
        t->prev = 0;
        if (++expired_logged <= 8)
            if (pc_verbose()) fprintf(stderr, "[padpresent] OSTimer expiry #%u mq=0x%08x "
                            "msg=0x%x interval=%llu count=%u\n",
                    expired_logged, t->mq, t->msg,
                    (unsigned long long)t->interval, count);
        if (t->mq != 0)
            sync_release((void *)(uintptr_t)t->mq,
                         (void *)(uintptr_t)t->msg, 0);
        if (t->interval != 0) {
            t->value = t->interval;
            __osInsertTimer(t);
        }
        if (head->next == __osTimerList)
            return;
    }
}

extern void __real_hwFreeVoiceTable(void);
void __wrap_hwFreeVoiceTable(void)
{
    if (!g_virtual_mode) {
        __real_hwFreeVoiceTable();
        return;
    }
    extern volatile uint8_t msx_hw_rsp_busy;
    while (msx_hw_rsp_busy)
        pc_hle_token_yield_for_event();
    __real_hwFreeVoiceTable();
}

extern int32_t __real_sndIsIdle(void);
int32_t __wrap_sndIsIdle(void)
{
    int32_t r = __real_sndIsIdle();
    if (g_virtual_mode && r == 0)
        pc_hle_token_yield_for_event();
    return r;
}

static void poller_service_pass(void)
{
    uint32_t last_sppc = 0;
    g_svc_passes++;
    g_last_pass_tick = pc_hle_virtual_tick();
    /* [tickForce] boundary snapshot at pass entry + env latch */
    if (g_deliv_bnd < 0) {
        const char *e = getenv("IJIM_DELIV_BOUNDARY");
        g_deliv_bnd = (e && e[0] == '1') ? 1 : 0;
    }
    g_svc_at_boundary = g_virtual_mode &&
        pc_hle_virtual_tick() >= g_next_field_tick;
    if (g_virtual_mode) {
        svc_post_retry();
        timer_expiry_service(); /* [padPresent] OSTimer expiry posts */
    }
    {
        static int pass_dbg = -1;
        if (pass_dbg < 0) {
            const char *e = getenv("IJIM_SVC_DEBUG");
            pass_dbg = (e && e[0] == '1') ? 1 : 0;
        }
        if (pass_dbg)
            fprintf(stderr, "[svc-dbg] pass #%u enter tid=%ld tick=%llu "
                            "next_pass=%llu next_field=%llu\n",
                    g_svc_passes, (long)pthread_self(),
                    (unsigned long long)pc_hle_virtual_tick(),
                    (unsigned long long)g_next_pass_tick,
                    (unsigned long long)g_next_field_tick);
    }
    /* [doorStarve IJIM_DOOR_DIAG] poller iteration-gap census: gap
     * between loop tops above the 200us sleep exposes walk stalls. */
    static int door_diag = -1;
    if (door_diag < 0) {
        const char *de = getenv("IJIM_DOOR_DIAG");
        door_diag = (de && de[0] == '1') ? 1 : 0;
    }
    static struct timespec gap_prev;
    static unsigned gap_n, gap_big;
    static double gap_max, gap_sum;
        if (door_diag) {
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC, &now);
            if (gap_prev.tv_sec || gap_prev.tv_nsec) {
                double ms = (now.tv_sec - gap_prev.tv_sec) * 1e3 +
                            (now.tv_nsec - gap_prev.tv_nsec) * 1e-6;
                gap_n++;
                gap_sum += ms;
                if (ms > gap_max) {
                    gap_max = ms;
                }
                if (ms > 5.0) {
                    gap_big++;
                }
                if ((gap_n % 5000u) == 0)
                    fprintf(stderr,
                            "[door-diag] poller iters=%u mean_gap=%.3fms "
                            "max_gap=%.3fms gaps>5ms=%u door_enq=%u door_drop=%u\n",
                            gap_n, gap_sum / gap_n, gap_max, gap_big,
                            g_door_enqueued, g_door_dropped);
                /* [doorStarve] drive-ring sync queue scan: worker waits
                 * in drive_sync_wait_result(sync_base) ->
                 * sync_acquire(sync_base+0x2c mq, sync_base+0x28 result).
                 * sync_base = *pQueueWord @0x40044cd0 (spawn arg
                 * g_drive_worker_task_name). Fields:
                 * result@+0x28, mq{mtq@+0x2c, fq@+0x30, validCount@+0x34,
                 * first@+0x38, msgCount@+0x3c, msg@+0x40}. Print on any
                 * field change/invalidity vs last scan. */
                if ((gap_n % 5000u) == 0) {
                    static uint32_t lastq[8];
                    static unsigned lastsub;
                    /* Dump words around buffer_first mirror object and
                     * host shim to locate the embedded gate queue. */
                    static unsigned dumpn;
                    if ((dumpn++ % 4u) == 0) {
                        uint32_t pqw0 = REG32(0x40044cd0u);
                        fprintf(stderr, "[door-diag] bf-dump submits=%u mirror@0x40044cd0:", pc_gfx_submitted_count());
                        for (int i = 0; i < 16; i++)
                            fprintf(stderr, " %08x", REG32(0x40044cd0u + 4u * (unsigned)i));
                        fprintf(stderr, " | shim@0x%x:", pqw0);
                        if (pqw0 >= 0x10000u && pqw0 < 0x40000000u)
                            for (int i = 0; i < 16; i++)
                                fprintf(stderr, " %08x", *(volatile uint32_t *)(uintptr_t)(pqw0 + 4u * (unsigned)i));
                        fprintf(stderr, "\n");
                    }
                    uint32_t sb = 0x40044cd0u;
                    uint32_t q[8] = {0};
                    int ok = 1;
                    for (int i = 0; i < 8; i++)
                        q[i] = REG32(sb + 0x28u + 4u * (unsigned)i);
                    unsigned sub = pc_gfx_submitted_count();
                    int changed = !ok || memcmp(q, lastq, sizeof(q)) != 0;
                    int vc = (int)q[3], fc = (int)q[4], mc = (int)q[5];
                    int invalid = !ok || mc < 1 || mc > 64 || vc < 0 ||
                                  vc > mc || fc < 0 || fc >= mc;
                    if (changed || invalid || sub != lastsub) {
                        fprintf(stderr,
                                "[door-diag] syncq scan submits=%u sync_base=0x%08x "
                                "result=0x%08x mtq=0x%08x fq=0x%08x vc=%d first=%d mc=%d msg=0x%08x %s\n",
                                sub, sb, q[0], q[1], q[2], vc, fc, mc, q[6],
                                invalid ? "INVALID" : "");
                        memcpy(lastq, q, sizeof(q));
                        lastsub = sub;
                    }
                }
            }
            gap_prev = now;
        }
        /* PI DMA backstop (in virtual mode, __wrap___osPiRawStartDma /
         * __wrap_osEPiRawStartDma already service PI DMAs synchronously). */
        service_pi_dma_locked();
        /* VI retrace tick (~60 Hz): replicate viMgrMain type-13 handling
         * (flip latch + retrace countdown + event post). Skipped until
         * __osViInit has installed a context with a mode (modep@+8). */
        {
            if (g_virtual_mode ? (pc_hle_virtual_tick() >= g_next_field_tick)
                               : (++vi_poll_count >= 83)) { /* 83 * 200us ~= 16.6 ms legacy */
                vi_poll_count = 0;
                /* [tick-stage2] field bookkeeping advances even
                 * pre-VI-init (vc0 NULL below skips the post, stage-1
                 * parity for token_on_vi_field). */
                if (g_virtual_mode)
                    g_next_field_tick += pc_hle_ticks_per_field();
                uint8_t *vc0 = (uint8_t *)__osViGetCurrentContext();
                if (vc0 && *(volatile uint32_t *)(vc0 + 8)) {
                    if (vi_retrace == 0) {
                        vi_retrace = *(volatile uint16_t *)(vc0 + 2);
                        if (vi_retrace == 0)
                            vi_retrace = 1;
                    }
                    __osViSwapContext();
                    g_vi_ticks++;
                    if (g_cli_save_vi && g_vi_ticks == g_cli_save_vi && g_cli_save_path[0]) {
                        g_cli_save_vi = 0;
                        pc_state_request_save(g_cli_save_path, -1);
                    }
                    if (g_cli_load_vi && g_vi_ticks == g_cli_load_vi && g_cli_load_path[0]) {
                        g_cli_load_vi = 0;
                        pc_state_request_load(g_cli_load_path, -1);
                    }
                    /* [tick-token] coarse safety-quantum source: one
                     * field advance per virtual VI tick (poller stays
                     * a host thread in stage 1; weak = no-op unless
                     * PC_PORT_HLE_THREADS links pc_hle_thread.c). */
                    {
                        extern void pc_hle_token_on_vi_field(int)
                            __attribute__((weak));
                        if (pc_hle_token_on_vi_field)
                            pc_hle_token_on_vi_field(pc_virtual_service_from_driver());
                    }
                    /* [tick-token] virtual-time-keyed census signature
                     * (harness print only, guest-invisible): identical
                     * vi= keys must carry identical counters across
                     * wall perturbations (load/pinning/duration). */
                    if ((g_vi_ticks % 200u) == 0)
                        fprintf(stderr,
                                "[virtsig] vi=%u submits=%u pi_dma=%u "
                                "sp_tasks=%u threads=%u/%u si=%u ai_posts=%u "
                                "tick=%llu forced=%u stagnant=%u passes=%u\n",
                                g_vi_ticks, pc_gfx_submitted_count(), g_pi_dma,
                                g_sp_tasks, pc_hle_threads_created(),
                                pc_hle_threads_started(), g_si_unblock,
                                g_ai_posts,
                                (unsigned long long)pc_hle_virtual_tick(),
                                g_svc_forced_fields, g_svc_stagnation_fields,
                                g_svc_passes);
                    if (g_fiber_mode) {
                        if (g_vi_ticks >= g_next_report_vi)
                            boot_check_vi_report();
                    } else if (g_virtual_mode &&
                        ((g_vi_ticks % 60u) == 0 ||
                         (g_target_vi_fields > 0 && g_vi_ticks >= g_target_vi_fields)))
                        virtual_signal_progress();
                    if (--vi_retrace == 0) {
                        uint8_t *vc = (uint8_t *)__osViGetCurrentContext();
                        if (vc) {
                            uint32_t mq = *(volatile uint32_t *)(vc + 16);
                            uint32_t msg = *(volatile uint32_t *)(vc + 20);
                            vi_retrace = *(volatile uint16_t *)(vc + 2);
                            if (vi_retrace == 0)
                                vi_retrace = 1;
                            if (mq) {
                                sync_release((void *)(uintptr_t)mq,
                                             (void *)(uintptr_t)msg, 0);
                                /* Event 0xE is OS_EVENT_PRENMI (N64 console
                                 * Reset button handler!). Only legacy mode
                                 * preserves the historical PRENMI poke; virtual
                                 * mode never triggers false Reset-button wipes. */
                                if (!g_virtual_mode) {
                                    uint32_t q9 = REG32(0x4006acb0u + 0xEu * 8u);
                                    uint32_t m9 = REG32(0x4006acb0u + 0xEu * 8u + 4u);
                                    if (q9)
                                        sync_release((void *)(uintptr_t)q9,
                                                     (void *)(uintptr_t)m9, 0);
                                }
                                g_vi_posts++;
                                if (g_vi_posts <= 3 || g_vi_posts % 600 == 0)
                                    if (pc_verbose()) fprintf(stderr,
                                            "[boot] VI retrace post #%u mq=0x%08x msg=0x%x\n",
                                            g_vi_posts, mq, msg);
                            }
                        }
                    }
                }
            }
        }
        /* SI DMA completion (pcPortPhase2e T33): matched
         * ai_system_dma_set ("__osSiRawStartDma") kicks a PIF transfer
         * by writing 0x1FC007C0 to the SI PIF-addr regs (guest binds:
         * RD64B 0xA4800004, WR64B 0xA4800010 per data_symbols.S) and
         * the caller then blocks in osRecvMesg on the SI event queue
         * (__osEventStateTab[5], registered by
         * event_gate_service_daemon via os_set_event_mesg(5,...)).
         * Retail completes via the SI interrupt posting that queue;
         * the 2d poller only cleared a busy bit nobody sets (real
         * busy test reads 0xA4800018), so osEepromProbe parked forever
         * in __osEepStatus's recv. Service kicks here: on RD lay the
         * PIF response into the buffer(s) (padPresent: ch0 standard
         * controller present, absent devices zeroed as before), clear
         * the kick reg for edge detection, post tab[5].{queue,msg}. */
        {
            static const uint32_t si_kick_regs[2] = {SI_PIF_RD64B_REG, SI_PIF_WR64B_REG};
            static int s_si_svc_dbg = -1;
            if (s_si_svc_dbg < 0) {
                const char *e = getenv("IJIM_SVC_DEBUG");
                s_si_svc_dbg = (e && e[0] == '1') ? 1 : 0;
            }
            for (int s = 0; s < 2; s++) {
                if (s_si_svc_dbg &&
                    REG32(si_kick_regs[s]) == PC_PIF_RAM_PHYS)
                    fprintf(stderr, "[svc-dbg] SI KICK s=%d pass=%u tick=%llu "
                                    "unblock=%u\n",
                            s, g_svc_passes,
                            (unsigned long long)pc_hle_virtual_tick(),
                            g_si_unblock);
                if (REG32(si_kick_regs[s]) == PC_PIF_RAM_PHYS) {
                    if (s == 0) { /* RD: PIF response. The DRAM reg
                         * holds osVirtualToPhysical() of the PIF
                         * buffer, which returns 0xFFFFFFFF for these
                         * KUSEG buffers (TLB-probe path), so servicing
                         * via the DRAM reg hits a wrong page and the
                         * guest's own 0xFF status byte loops
                         * osEepromRead's while(status&0x80) forever
                         * (proven phase 2e, pifram dump at park).
                         * Service the three known PIF buffers directly
                         * (guest VAs from data_symbols.S binds);
                         * padPresent parses each command stream --
                         * this poller only fires for kicks the
                         * synchronous wrap did not already service
                         * (kick reg still set), and in virtual mode
                         * this pass runs at virtual tick deadlines. */
                        static const uint32_t pif_bufs[3] = {
                            0x400684b0u, 0x400684f0u, 0x40069a00u};
                        for (int b = 0; b < 3; b++)
                            pif_service_buffer(
                                (uint8_t *)(uintptr_t)pif_bufs[b]);
                    }
                    REG32(si_kick_regs[s]) = 0;
                    uint32_t q = REG32(0x4006acb0u + 5u * 8u);
                    uint32_t m = REG32(0x4006acb0u + 5u * 8u + 4u);
                    if (q != 0)
                        sync_release((void *)(uintptr_t)q,
                                     (void *)(uintptr_t)m, 0);
                    g_si_unblock++;
                    /* [T33b] completion tokens on this queue are
                     * anonymous and fungible (every receiver discards
                     * the message), but several threads recv here:
                     * event_gate_service_daemon's outer
                     * os_recv_mesg sits OUTSIDE the __osSiGetAccess
                     * token, so it can steal the token-holder's
                     * completion post and then park at its gate recv
                     * -> permanent deadlock (proven phase 2e: boot
                     * thread parked in __osEepStatus recv inside
                     * osEepromLongRead while daemon owned the post).
                     * Retail wakes the head waiter specifically via
                     * mtqueue; our poll-based HLE suspend cannot.
                     * Repost the completion for ~50 ms whenever the
                     * queue drains: a stolen post is re-issued, the
                     * rightful waiter (polling every ~500 us) picks
                     * it up, spurious extra tokens are discarded by
                     * receivers. */
                    if (g_virtual_mode) {
                        uint64_t tick = pc_hle_virtual_tick();
                        g_si_repost_until = tick + 3 * pc_hle_ticks_per_field();
                        g_si_repost_next = tick + 1024;
                    } else
                        si_repost_left = 250;
                }
            }
            if (g_virtual_mode) {
                if (pc_hle_virtual_tick() >= g_si_repost_next &&
                    pc_hle_virtual_tick() < g_si_repost_until) {
                    uint32_t q = REG32(0x4006acb0u + 5u * 8u);
                    uint32_t m = REG32(0x4006acb0u + 5u * 8u + 4u);
                    if (q != 0 && REG32(q + 8u) == 0)
                        sync_release((void *)(uintptr_t)q,
                                     (void *)(uintptr_t)m, 0);
                    g_si_repost_next = pc_hle_virtual_tick() + 1024;
                }
            } else if (si_repost_left > 0) {
                si_repost_left--;
                uint32_t q = REG32(0x4006acb0u + 5u * 8u);
                uint32_t m = REG32(0x4006acb0u + 5u * 8u + 4u);
                if (q != 0 && REG32(q + 8u) == 0) /* validCount drained */
                    sync_release((void *)(uintptr_t)q,
                                 (void *)(uintptr_t)m, 0);
            }
            /* legacy busy clear on 0xA4800010 kept harmless (bit0 of
             * the WR kick value is already 0; real busy cell is
             * 0xA4800018 and stays 0 in the mirror). */
            if (REG32(SI_STATUS) & 1u) {
                REG32(SI_STATUS) &= ~1u;
                g_si_unblock++;
            }
        }
        /* AI DMA completion (pcPortPhase2f T37): the MusyX audio
         * daemon (hwDaemonThread) starts each 0x300B
         * AI buffer via ai_dma_start_if_idle (AI_DRAM 0xA4500000 /
         * AI_LEN 0xA4500004 writes) and then recvs msx_daem_mq, which
         * hwSpawnDaemon_n64 registered for event 6 with msg
         * &msx_daem_msg (=1). Retail posts tab[6] from the AI DMA-done
         * interrupt; without it the daemon never advances its buffer
         * index, the mixer (hwMixerUpdate, end_pos from the daemon
         * index) never drains voice_slots_left_h, and hwFrameDone's
         * slots spin (hwExit <- snd_exit_if_active <- level_load)
         * never exits — core-dump proven phase 2f (thread 11 in
         * hwFrameDone, daemon parked in its first recv). Service AI
         * kicks here like SI (T33): on AI_LEN write, set AI_STATUS
         * busy bit31 (0xA450000C; ai_dma_busy_flag_test), consume the
         * len reg for edge re-arm, and post tab[6] after ~4 ms
         * (0x300 B buffer drain at AI rate; poll cadence 200 us). */
        {
            /* [tickKick] registration-stamp consumption (virtual only):
             * daemon park stamped the write tick; due anchors there,
             * not at this pass's tick. Cell was cleared at stamp time,
             * so the legacy observation below cannot double-fire. */
            if (g_virtual_mode) {
                uint64_t stamp_tick;
                if (pc_hle_ai_reg_take(&stamp_tick)) {
                    REG32(AI_STATUS_REG) |= AI_STATUS_FULL_BIT;
#ifdef PC_PORT_INTERACTIVE
                    /* [ws1Audio] stamp path consumed the kick: capture
                     * addr+len here too (the poller REG observation
                     * below cannot fire for a stamped kick). */
                    g_ai_last_addr = pc_hle_ai_reg_last_addr();
                    g_ai_last_len = pc_hle_ai_reg_last_len();
#endif
                    if (g_ai_due_tick == ~0ull) {
                        g_ai_due_tick = stamp_tick +
                                        pc_ai_duration_ticks(pc_hle_ai_reg_last_len());
                        g_ai_kicks++;
                        static int ak_trs = -1;
                        if (ak_trs < 0) {
                            const char *e = getenv("IJIM_AIKICK_TRACE");
                            ak_trs = (e && e[0] == '1');
                        }
                        if (ak_trs)
                            fprintf(stderr, "[aikick] STAMP kick=%u stamptick=%llu passttick=%llu drv=%d pass=%u\n",
                                    g_ai_kicks, (unsigned long long)stamp_tick,
                                    (unsigned long long)pc_hle_virtual_tick(),
                                    pc_virtual_service_from_driver(), g_svc_passes);
                    }
                }
            }
            if (REG32(0xA4500004u) != 0) {
                /* [ws1Audio] capture len unconditionally (cadence
                 * derivation) before AI_LEN is consumed below. */
                uint32_t ai_kick_len = REG32(0xA4500004u) & ~3u;
#ifdef PC_PORT_INTERACTIVE
                g_ai_last_addr = REG32(AI_DRAM_ADDR_REG) & PC_KSEG_PHYS_MASK;
                g_ai_last_len = ai_kick_len;
#endif
                REG32(AI_STATUS_REG) |= AI_STATUS_FULL_BIT;
                REG32(0xA4500004u) = 0;
                /* [tickForce] IJIM_FORCE_TRACE: AI kick coalesce census */
                {
                    static int ft_ai = -1;
                    if (ft_ai < 0) {
                        const char *e = getenv("IJIM_FORCE_TRACE");
                        ft_ai = (e && e[0] == '1');
                    }
                    if (ft_ai && g_virtual_mode && g_ai_due_tick != ~0ull)
                        fprintf(stderr, "[force-trace] AI-COALESCE tick=%llu due=%lld kick=%u drv=%d\n",
                                (unsigned long long)pc_hle_virtual_tick(),
                                (long long)g_ai_due_tick - (long long)pc_hle_virtual_tick(),
                                g_ai_kicks + 1, pc_virtual_service_from_driver());
                    /* [tickKick] IJIM_AIKICK_TRACE: every kick observation
                     * (pass-side stamp event) — daemon-write vs pass gap. */
                    {
                        static int ak_tr = -1;
                        if (ak_tr < 0) {
                            const char *e = getenv("IJIM_AIKICK_TRACE");
                            ak_tr = (e && e[0] == '1');
                        }
                        if (ak_tr && g_virtual_mode)
                            fprintf(stderr, "[aikick] KICK kick=%u tick=%llu field=%llu frac=%llu drv=%d pass=%u coalesce=%d\n",
                                    g_ai_kicks + 1,
                                    (unsigned long long)pc_hle_virtual_tick(),
                                    (unsigned long long)(pc_hle_virtual_tick() / pc_hle_ticks_per_field()),
                                    (unsigned long long)(pc_hle_virtual_tick() % pc_hle_ticks_per_field()),
                                    pc_virtual_service_from_driver(), g_svc_passes,
                                    g_ai_due_tick != ~0ull);
                    }
                }
                if (g_virtual_mode)
                    g_ai_due_tick = pc_hle_virtual_tick() +
                                    pc_ai_duration_ticks(ai_kick_len);
                else
                    ai_due_in = pc_ai_due_iters(ai_kick_len);
                g_ai_kicks++;
            }
            /* [tickForce] IJIM_DELIV_BOUNDARY=1: SP/AI completions fire
             * ONLY at boundary passes (tick >= next_field at pass
             * entry), quantizing claimant deliveries to the same
             * boundary phase driver snap-forced deliveries use.
             * Baseline anatomy (tr_a/tr_b): fields flip between
             * driver-boundary delivery (S) and claimant at-due
             * delivery (G) host-dependently; first kind-divergence
             * field 3983. Env-gated experiment. */
            if (g_virtual_mode ? (pc_hle_virtual_tick() >= g_ai_due_tick &&
                                  (!g_deliv_bnd || g_svc_at_boundary))
                               : (ai_due_in > 0 && --ai_due_in == 0)) {
                /* [tickForce] delivery census */
                {
                    static int ft_ai2 = -1;
                    if (ft_ai2 < 0) {
                        const char *e = getenv("IJIM_FORCE_TRACE");
                        ft_ai2 = (e && e[0] == '1');
                    }
                    if (ft_ai2 && g_virtual_mode) {
                        uint64_t tk = pc_hle_virtual_tick(), kk = pc_hle_ticks_per_field();
                        fprintf(stderr, "[force-trace] DELIV AI post=%u tick=%llu field=%llu frac=%llu due=%llu late=%lld drv=%d pass=%u\n",
                                g_ai_posts + 1, (unsigned long long)tk,
                                (unsigned long long)(tk / kk), (unsigned long long)(tk % kk),
                                (unsigned long long)g_ai_due_tick,
                                (long long)tk - (long long)g_ai_due_tick,
                                pc_virtual_service_from_driver(), g_svc_passes);
                    }
                }
                if (g_virtual_mode) {
                    /* [tickClaim] record consumed post's due for the
                     * daemon claim capture (tok layer, tok_mu): due is
                     * determined by the previous stamp even when this
                     * delivery pass class/tick is host-dependent. */
                    pc_hle_ai_last_due_set(g_ai_due_tick);
                    g_ai_due_tick = ~0ull;
                }
                REG32(AI_STATUS_REG) &= ~AI_STATUS_FULL_BIT;
                uint32_t q = REG32(0x4006acb0u + 6u * 8u);
                uint32_t m = REG32(0x4006acb0u + 6u * 8u + 4u);
                if (q != 0)
                    sync_release((void *)(uintptr_t)q,
                                 (void *)(uintptr_t)m, 0);
                g_ai_posts++;
#ifdef PC_PORT_INTERACTIVE
                /* [pcInteractive] AI audio sink tap: feed the retired
                 * buffer copy AFTER the completion post (observe-only). */
                if (g_interactive_on && g_ai_last_len) {
                    /* Ares ai/io.cpp:61 law: freq = videoFrequency/(dacRate+1),
                     * dacRate = bits 0..13 of AI_DACRATE (reg 4 @0xA4500010);
                     * NTSC videoFrequency = 48,681,818 (ares n64/system). */
                    uint32_t hz = pc_ai_sample_rate_hz();
                    pc_interactive_audio_feed(g_ai_last_addr, g_ai_last_len, hz);
                }
#endif
            }
        }
        /* SP service (pcPortPhase2g T42; extends the old SP door):
         * osSpTaskLoad (task_record_rsp_gated_dual_pi_xfer) sequence is
         * __osSpSetStatus(0x2B00) -> __osSpSetPc spin `while(-1)` ->
         * RawStartDma x2 -> osSpTaskStartGo SetStatus(0x125). Two
         * hardware behaviours the plain mirror cells lack:
         * (1) SetPc refuses (-1) while SP_STATUS bit0 (halted) reads 0;
         *     the guest's whole-word SetStatus(0x2B00) store clears bit0
         *     in the mirror, deadlocking the loader spin (gdb: SP daemon
         *     thread pure-spins in osSpTaskLoad, mixer/boot park in
         *     hwYieldWait's aux-completion acquire). On hardware the
         *     halted latch reads 1 at load time. Merge bit0=1 on the
         *     0x2B00 arm write.
         * (2) Task completion: retail posts event tab[4] (registered by
         *     ai_done_rsp_task_launch_loop via osSetEventMesg(4, ring,
         *     &slot=0x81)); the loop's kind-0x81 case posts the aux
         *     completion queue hwYieldWait drains. The old door watched
         *     SP_PC=0xA4040008 (actually SP_RD_LEN) and never fired
         *     (SetPc deadlocked before any PC write). Door now watches
         *     SP_PC_DRAM (SetPc's 0xA4080000 cell): submit DL if a DPC
         *     range is set, sanitize STATUS (clear busy bits 2/3/4 that
         *     the guest's 0x125 start write sets in the mirror, set
         *     taskdone bit9 + halted bit0), and post tab[4] after ~2 ms. */
        {
            /* sp_armed/last_sp_status hoisted to file scope (shared across passes). */
            /* [tickTT8] ai_done guest-state transition sampler:
             * log-on-change of the rsp_task_state/flag/task2/pending
             * tuple + msx latches + ai_done/ring queue valid counts,
             * sampled at pass entry (between guest slices). */
            static int aidone_tr = -1;
            if (aidone_tr < 0) {
                const char *e = getenv("IJIM_AIDONE_TRACE");
                aidone_tr = (e && e[0] == '1');
            }
            if (aidone_tr) {
                static uint64_t prev_key;
                const volatile uint8_t *ct3 = (const volatile uint8_t *)(uintptr_t)0x40050e30u;
                uint64_t key = ((uint64_t)ct3[0x61] << 40) | ((uint64_t)ct3[0x5e] << 48) |
                    ((uint64_t)ct3[0x62] << 56) | ((uint64_t)ct3[0x60] << 32) |
                    ((uint64_t)*(const volatile uint8_t *)(uintptr_t)0x40058dfd << 24) |
                    ((uint64_t)*(const volatile uint8_t *)(uintptr_t)0x40065bc0 << 16) |
                    ((uint64_t)*(const volatile uint8_t *)(uintptr_t)0x40065b2c << 8);
                uint32_t lp = REG32(0x40058e04u), pp = REG32(0x40058e08u);
                uint32_t aiq = REG32(0x40050df0u + 8u), ring = REG32(0x4004fff8u + 8u);
                uint32_t alock = REG32(0x40058de0u + 8u), gate = REG32(0x4004d550u + 8u);
                uint32_t l7p = REG32(0x40058dc0u + 8u);
                uint8_t accum710 = *(const volatile uint8_t *)(uintptr_t)0x40046710u;
                if (key != prev_key || lp != (uint32_t)(prev_key >> 0) * 0u) {
                    /* lp/pp/aiq/ring appended when low bits change too */
                    static uint32_t prev_lp, prev_pp, prev_aiq, prev_ring, prev_alock, prev_gate, prev_l7p;
                    static uint8_t prev_acc;
                    if (key != prev_key || lp != prev_lp || pp != prev_pp || aiq != prev_aiq || ring != prev_ring ||
                        alock != prev_alock || gate != prev_gate || l7p != prev_l7p || accum710 != prev_acc) {
                        fprintf(stderr, "[aidone] tick=%llu field=%llu tasks=%u rspSt=%u rspAct=%u task2=%u b60=%u flag=%u started=%u busy=%u lastpay=0x%08x pendptr=0x%08x aiq_vc=%u ring_vc=%u alock_vc=%u gate_vc=%u l7p_vc=%u accum710=%u\n",
                                (unsigned long long)pc_hle_virtual_tick(),
                                (unsigned long long)(pc_hle_virtual_tick() / pc_hle_ticks_per_field()),
                                g_sp_tasks, ct3[0x61], ct3[0x5e], ct3[0x62], ct3[0x60],
                                *(const volatile uint8_t *)(uintptr_t)0x40058dfd,
                                *(const volatile uint8_t *)(uintptr_t)0x40065bc0,
                                *(const volatile uint8_t *)(uintptr_t)0x40065b2c,
                                lp, pp, aiq, ring, alock, gate, l7p, accum710);
                    }
                    prev_lp = lp;
                    prev_pp = pp;
                    prev_aiq = aiq;
                    prev_ring = ring;
                    prev_alock = alock;
                    prev_gate = gate;
                    prev_l7p = l7p;
                    prev_acc = accum710;
                }
                prev_key = key;
            }
            /* SP DMA service (spDmaGbi): synchronous service lives in
             * pc_hle_spdma.c (--wrap on the issuer; a poller-only
             * service loses the race against back-to-back guest DMA
             * bursts). This call is the backstop for direct register
             * pokes bypassing the issuer. Census via pc_spdma_*_count. */
            pc_spdma_service_pending();
            if (!g_virtual_mode) {
            uint32_t sps = REG32(SP_STATUS);
            if (sps != g_sp_last_status) {
                g_sp_last_status = sps;
                if ((sps & 0x2B00u) == 0x2B00u && !(sps & 1u)) {
                    /* halted latch for SetPc; also the per-load arm
                     * edge (PC_DRAM value is identical 0x04001000 on
                     * every load, so a PC edge detector fires once). */
                    REG32(SP_STATUS) = sps | 1u;
                    g_sp_tasks++;
                    uint32_t ds = REG32(DPC_START), de = REG32(DPC_END);
                    if (pc_verbose()) fprintf(stderr, "[boot] SP task #%u pc_dram=0x%08x DPC=[0x%08x,0x%08x)\n",
                            g_sp_tasks, REG32(SP_PC_DRAM), ds, de);
                    /* [IJIM_TEXDIAG nabooTexload] census the SP task the
                     * door cannot submit (DPC never latched): dump the
                     * OSTask at DMEM+0xFC0 and first DL pairs at its
                     * ucode_data pointer. */
                    static int s_pass_texdiag = -1;
        if (s_pass_texdiag < 0) {
            const char *e = getenv("IJIM_TEXDIAG");
            s_pass_texdiag = (e && e[0] == '1') ? 1 : 0;
        }
        if (s_pass_texdiag) {
                        static unsigned td_task;
                        static unsigned td_hist[256];
                        static unsigned td_hist_tasks[8];
                        volatile uint32_t *ot = (volatile uint32_t *)(uintptr_t)0x44000FC0u;
                        uint32_t otype = ot[0], oucode = ot[4], odata = ot[6];
                        if (td_task < 40) {
                            fprintf(stderr, "[texdiag-ostask] #%u words:", g_sp_tasks);
                            for (int wi = 0; wi < 16; wi++)
                                fprintf(stderr, " %08x", ot[wi]);
                            fprintf(stderr, "\n");
                        }
                        unsigned slot = otype < 8 ? otype : 7;
                        td_hist_tasks[slot]++;
                        uint32_t dlva = (odata >= 0x80000000u) ? odata
                                        : 0x80000000u + (odata & 0x1FFFFFFFu);
                        if (td_task < 24 || (g_sp_tasks % 200u) == 0) {
                            fprintf(stderr, "[texdiag-sp] task #%u type=0x%x ucode=0x%08x ucode_data=0x%08x dlva=0x%08x pairs:", g_sp_tasks, otype, oucode, odata, dlva);
                            for (int i = 0; i < 16; i++)
                                fprintf(stderr, " %08x/%08x", REG32(dlva + 8u * (unsigned)i), REG32(dlva + 8u * (unsigned)i + 4u));
                            fprintf(stderr, "\n");
                        }
                        if (odata) {
                            for (int i = 0; i < 512; i++) {
                                uint32_t w0 = REG32(dlva + 8u * (unsigned)i);
                                td_hist[(w0 >> 24) & 0xFF]++;
                                if (w0 == PC_GBI_ENDDL_WORD) {
                                    break;
                                }
                            }
                        }
                        if ((td_task++ % 200u) == 199u) {
                            fprintf(stderr, "[texdiag-sp] after %u tasks types:", g_sp_tasks);
                            for (int t = 0; t < 8; t++)
                                if (td_hist_tasks[t]) {
                                    fprintf(stderr, " t%d:%u", t, td_hist_tasks[t]);
                                }
                            fprintf(stderr, " | taskDL op hist:");
                            for (int o = 0; o < 256; o++)
                                if (td_hist[o]) {
                                    fprintf(stderr, " %02x:%u", o, td_hist[o]);
                                }
                            fprintf(stderr, "\n");
                        }
                    }
                    if (de > ds) {
                        if (door_worker_enabled()) {
                            struct door_req req = {ds & PC_KSEG_PHYS_MASK, de - ds, 0, 0, 0};
                            door_enqueue(req);
                        } else
                            pc_gfx_submit_dl(ds & PC_KSEG_PHYS_MASK, de - ds);
                    }
                    REG32(SP_STATUS) = (REG32(SP_STATUS) & ~SP_STATUS_CLR_MASK) | SP_STATUS_DONE_SET;
                    g_sp_armed = 1;
                    if (g_virtual_mode) {
                        static int spdue_tr = -1;
                        uint64_t ntick = pc_hle_virtual_tick();
                        if (spdue_tr < 0) {
                            const char *e = getenv("IJIM_SPDUE_TRACE");
                            spdue_tr = (e && e[0] == '1');
                        }
                        if (spdue_tr && g_sp_due_tick != ~0ull)
                            fprintf(stderr, "[spdue] COALESCE arm task=%u tick=%llu field=%llu old_due=%llu %s dpc=%d sp_status=0x%08x\n",
                                    g_sp_tasks, (unsigned long long)ntick,
                                    (unsigned long long)(ntick / pc_hle_ticks_per_field()),
                                    (unsigned long long)g_sp_due_tick,
                                    ntick >= g_sp_due_tick ? "OVERDUE-LOST" : "pending-overwritten",
                                    de > ds, sps);
                        else if (spdue_tr)
                            fprintf(stderr, "[spdue] arm task=%u tick=%llu field=%llu due=%llu dpc=%d\n",
                                    g_sp_tasks, (unsigned long long)ntick,
                                    (unsigned long long)(ntick / pc_hle_ticks_per_field()),
                                    (unsigned long long)(ntick + pc_hle_ticks_per_field() / 8),
                                    de > ds);
                        {
                            static int sp_due_div = -1;
                            if (sp_due_div < 0) {
                                const char *e = getenv("IJIM_SP_DUE_DIV");
                                sp_due_div = e ? atoi(e) : 8;
                                if (sp_due_div <= 0) {
                                    sp_due_div = 8;
                                }
                            }
                            g_sp_due_tick = ntick +
                                pc_hle_ticks_per_field() / (uint64_t)sp_due_div;
                        }
                    }
                    else
                        sp_due_in = 10;
                }
                if ((sps & 0xFFFFu) == 0x125u) { /* StartGo write: busy bits are hardware status, not guest data */
                    /* [tickTT8] missed-arm recovery (virtual only):
                     * the 0x2B00 arm window is only observable at a
                     * service pass; in virtual mode passes run between
                     * guest slices, so a load+StartGo completing within
                     * one slice shows only 0x125 at the next pass and
                     * the completion was lost (vi1000 stall census:
                     * tasks frozen, ring empty, all threads parked).
                     * Legacy poller (200us, concurrent) catches the
                     * window mid-slice. If no 0x2B00 arm was seen for
                     * this task and no completion is pending, treat
                     * the StartGo edge as the arm. */
                    if (g_virtual_mode && !g_sp_armed && g_sp_due_tick == ~0ull) {
                        uint32_t ds = REG32(DPC_START), de = REG32(DPC_END);
                        uint64_t ntick = pc_hle_virtual_tick();
                        g_sp_tasks++;
                        g_sp_armed = 1;
                        if (de > ds) {
                            if (door_worker_enabled()) {
                                struct door_req r = {ds & 0x1FFFFFFFu, de - ds, 0, 0, 0};
                                door_enqueue(r);
                            } else
                                pc_gfx_submit_dl(ds & 0x1FFFFFFFu, de - ds);
                        }
                        fprintf(stderr, "[tickTT8] SP ARM125-RECOVER task=%u tick=%llu field=%llu dpc=%d\n",
                                g_sp_tasks, (unsigned long long)ntick,
                                (unsigned long long)(ntick / pc_hle_ticks_per_field()),
                                de > ds);
                        {
                            static int sp_due_div_r = -1;
                            if (sp_due_div_r < 0) {
                                const char *e = getenv("IJIM_SP_DUE_DIV");
                                sp_due_div_r = e ? atoi(e) : 8;
                                if (sp_due_div_r <= 0) {
                                    sp_due_div_r = 8;
                                }
                            }
                            g_sp_due_tick = ntick +
                                pc_hle_ticks_per_field() / (uint64_t)sp_due_div_r;
                        }
                    }
                    REG32(SP_STATUS) = (sps & ~0x1Cu) | 0x201u;
                }
            }
            } /* !g_virtual_mode (virtual mode handles SP_STATUS synchronously in __wrap___osSpSetStatus) */
            (void)last_sppc;
            if (g_virtual_mode ? (pc_hle_virtual_tick() >= g_sp_due_tick &&
                                  (!g_deliv_bnd || g_svc_at_boundary))
                               : (sp_due_in > 0 && --sp_due_in == 0)) {
                /* [tickForce] delivery census */
                {
                    static int ft_sp = -1;
                    if (ft_sp < 0) {
                        const char *e = getenv("IJIM_FORCE_TRACE");
                        ft_sp = (e && e[0] == '1');
                    }
                    if (ft_sp && g_virtual_mode) {
                        uint64_t tk = pc_hle_virtual_tick(), kk = pc_hle_ticks_per_field();
                        fprintf(stderr, "[force-trace] DELIV SP task=%u tick=%llu field=%llu frac=%llu due=%llu late=%lld drv=%d pass=%u\n",
                                g_sp_tasks, (unsigned long long)tk,
                                (unsigned long long)(tk / kk), (unsigned long long)(tk % kk),
                                (unsigned long long)g_sp_due_tick,
                                (long long)tk - (long long)g_sp_due_tick,
                                pc_virtual_service_from_driver(), g_svc_passes);
                    }
                }
                g_sp_armed = 0;
                if (g_virtual_mode) {
                    g_sp_due_tick = ~0ull;
                    /* Hardware SP task completion: HALT=1 | BROKE=1 | TASKDONE=1 */
                    REG32(SP_STATUS) = (REG32(SP_STATUS) & ~0x1Cu) | 0x0203u;
                }
                uint32_t q = REG32(0x4006acb0u + 4u * 8u);
                uint32_t m = REG32(0x4006acb0u + 4u * 8u + 4u);
                {
                    static int spdue_tr2 = -1;
                    if (spdue_tr2 < 0) {
                        const char *e = getenv("IJIM_SPDUE_TRACE");
                        spdue_tr2 = (e && e[0] == '1');
                    }
                    if (spdue_tr2) {
                        const volatile uint8_t *ct2 = (const volatile uint8_t *)(uintptr_t)0x40050e30u;
                        const volatile uint32_t *qw = q ? (const volatile uint32_t *)(uintptr_t)q : NULL;
                        fprintf(stderr, "[spdue] FIRE task=%u tick=%llu field=%llu q=0x%08x m=0x%08x ringvc=%u ringmc=%u rspAct=%u b60=%u rspSt=%u task2=%u pend_n=%d\n",
                                g_sp_tasks, (unsigned long long)pc_hle_virtual_tick(),
                                (unsigned long long)(pc_hle_virtual_tick() / pc_hle_ticks_per_field()),
                                q, m, qw ? qw[2] : 999u, qw ? qw[4] : 999u,
                                ct2[0x5e], ct2[0x60], ct2[0x61], ct2[0x62], g_pend_n);
                    }
                }
                if (q != 0)
                    sync_release((void *)(uintptr_t)q,
                                 (void *)(uintptr_t)m, 0);
                /* DP full-sync (pcPortPhase2m): retail posts event 9
                 * (OS_EVENT_DP) when the RDP pipe drains after the SP
                 * task; rs3d_overlay_park_dispatch_daemon recvs it and
                 * releases present_barrier_msgq, which
                 * frame_post_seal_gc blocks on -- without this post
                 * the present thread parks forever in the seal GC
                 * (gdb thread sample, phase2m). Post tab[9] with the
                 * SP-done post. */
                {
                    uint32_t q9 = REG32(0x4006acb0u + 9u * 8u);
                    uint32_t m9 = REG32(0x4006acb0u + 9u * 8u + 4u);
                    if (q9)
                        sync_release((void *)(uintptr_t)q9,
                                     (void *)(uintptr_t)m9, 0);
                }
            }
        }
        /* DL door (pcPortPhase2m): retail DPC_START/END are latched
         * by the RSP ucode executing the frame DL, which this HLE
         * never runs -- the cells stay empty forever and the SP-arm
         * submit above never fires. The CPU-side submit observable
         * is frame_post_seal_gc setting coldtbl_ptr
         * .sealed_frame_pending (@0x40050e30+0x63) when the parity
         * head cell (g_dl_parity_chunk_heads[dl_parity],
         * @+0x5B) is nonzero. On that edge, walk the sealed chunk
         * chain (guest next@+0) and submit its cmds span (guest
         * cmds@+8, 256B/chunk) to the gfx backend. */
        {
            uint8_t sealed = *(volatile uint8_t *)(uintptr_t)0x40050e93u;
            /* [tickFG1 IJIM_SEAL_TRACE=1] on-change sealed/head/state
             * sampler (host-only diagnostic; R-FG1 park dissection):
             * measures sealed pulse duty, parity-head emptiness at seal
             * time, and whether 1->0 transitions (mixer claims) are
             * observed by this poller at all. */
            {
                static int seal_tr = -1;
                static uint8_t seal_prev;
                static unsigned seal_edges, seal_falls;
                if (seal_tr < 0) {
                    const char *e = getenv("IJIM_SEAL_TRACE");
                    seal_tr = (e && e[0] == '1');
                }
                if (seal_tr && sealed != seal_prev) {
                    const volatile uint8_t *ct = (const volatile uint8_t *)(uintptr_t)0x40050e30u;
                    const volatile uint8_t *fr = (const volatile uint8_t *)(uintptr_t)0x40058f58u;
                    if (sealed) {
                        seal_edges++;
                    } else {
                        seal_falls++;
                    }
                    fprintf(stderr, "[seal] %u->%u tick=%llu virtmode=%d submits=%u edges=%u falls=%u par=%u head0=0x%08x head1=0x%08x b60=%u parkPend=%u rspAct=%u rspSt=%u task2=%u states=%u,%u,%u lim=%d flg=%d,%d,%d addrs=%08x,%08x,%08x accum710=%u gatevc=%u l7pvc=%u alockvc=%u ringvc=%u aiqvc=%u\n",
                            seal_prev, sealed,
                            (unsigned long long)pc_hle_virtual_tick(), g_virtual_mode,
                            pc_gfx_submitted_count(), seal_edges, seal_falls,
                            ct[0x5b], REG32(0x4004d588u), REG32(0x4004d58cu),
                            ct[0x60], ct[0x5f], ct[0x5e], ct[0x61], ct[0x62],
                            fr[0x0d], fr[0x0e], fr[0x0f],
                            (int)*(const volatile int16_t *)(fr + 0x1c),
                            (int)*(const volatile int16_t *)(fr + 0x16),
                            (int)*(const volatile int16_t *)(fr + 0x18),
                            (int)*(const volatile int16_t *)(fr + 0x1a),
                            REG32(0x40058f58u), REG32(0x40058f5cu), REG32(0x40058f60u),
                            *(const volatile uint8_t *)(uintptr_t)0x40046710u,
                            REG32(0x4004d550u + 8u), REG32(0x40058dc0u + 8u),
                            REG32(0x40058de0u + 8u), REG32(0x4004fff8u + 8u),
                            REG32(0x40050df0u + 8u));
                    seal_prev = sealed;
                }
            }
            /* Boot-gate release (pcPortPhase2m): the VI-retrace gate
             * thread sets g_vi_reset_halt_flag=1 after its first retrace,
             * clears the framebuffers, installs the display, then
             * spins forever. ai_done/vi loops skip work while it is
             * nonzero and frame_post_seal_gc spins on it -- in
             * retail something clears it after the boot clear (no
             * writer exists in the matched corpus: only the setter
             * and three readers reference the cell). Release it from
             * the poller ~1s after it is seen set (FB clear is
             * ~0.45s of timer waits), once. */
            {
                static unsigned gate_polls;
                volatile uint8_t *gatep =
                    (volatile uint8_t *)(uintptr_t)0x400503e0u;
                if (*gatep) {
                    if (g_virtual_mode) {
                        uint64_t tick = pc_hle_virtual_tick();
                        if (!g_gate_due_tick)
                            g_gate_due_tick = tick + 60 * pc_hle_ticks_per_field();
                        else if (tick >= g_gate_due_tick) {
                            *gatep = 0;
                            g_gate_due_tick = 0;
                            if (pc_verbose()) fprintf(stderr,
                                    "[boot] GATE RELEASE g_vi_reset_halt_flag cleared (boot-gate thread one-shot work assumed done)\n");
                        }
                    } else if (++gate_polls > 5000u) {
                        *gatep = 0;
                        gate_polls = 0;
                        if (pc_verbose()) fprintf(stderr,
                                "[boot] GATE RELEASE g_vi_reset_halt_flag cleared (boot-gate thread one-shot work assumed done)\n");
                    }
                } else {
                    gate_polls = 0;
                    if (g_virtual_mode)
                        g_gate_due_tick = 0;
                }
            }
            static int legacy_sealed_poll = -1;
            if (legacy_sealed_poll < 0) {
                const char *e = getenv("IJIM_LEGACY_SEALED_DOOR");
                legacy_sealed_poll = (e && e[0] == '1') ? 1 : 0;
            }
            if (legacy_sealed_poll && !g_virtual_mode && sealed && !last_sealed) {
                uint32_t parity = *(volatile uint8_t *)(uintptr_t)0x40050e8bu;
                uint32_t head = REG32(0x4004d588u + (parity & 1u) * 4u);
                uint32_t cur = head, total = 0, nchunk = 0;
                /* [patternStomp IJIM_DOOR_NCHUNKCAP=K] successor-count
                 * bisect: cap the sealed chain at K chunks. */
                static int nchunkcap = -1;
                if (nchunkcap < 0) {
                    const char *nce = getenv("IJIM_DOOR_NCHUNKCAP");
                    nchunkcap = nce ? atoi(nce) : 0;
                }
                while (cur >= 0x80000000u && cur < 0x81000000u &&
                       nchunk < 8192u) {
                    uint32_t nxt = REG32(cur);
                    total += 256u;
                    nchunk++;
                    if (nchunkcap > 0 && nchunk >= (uint32_t)nchunkcap)
                        break;
                    if (nxt == head || nxt == 0)
                        break;
                    cur = nxt;
                }
                /* [IJIM_TEXDIAG nabooTexload] chain census now lives in
                 * door_submit_sealed() (runs on whichever thread submits). */
                if (nchunk && head) {
                    /* nabooTexload door fix: sealed chunks are 0x108-stride
                     * records (8B header: next@+0 +pad, then 256B cmds) —
                     * proven by [texdiag-door] census (stride +0x108 every
                     * link). The old door submitted ONE contiguous span
                     * head+8..+nchunk*256, which (a) executed chunk HEADERS
                     * as DL ops (next-ptr word = opcode 0x80 taskInit,
                     * clearing Naboo pendingCall/DMEM cells mid-walk;
                     * executed census 0x80:~2.7k/200k dispatches), and
                     * (b) truncated the final 8B*nchunk of true cmds,
                     * cutting chunk-end link pairs. Every faithful
                     * variant was tried, measured, and reverted (see
                     * FINDINGS §3): true-length span (264n-8), host-
                     * scratch pure-cmd concatenation, per-chunk
                     * submits, chunk0-only — each either crashes the
                     * guest (R-TR2 sync_acquire) at ~37-48 submits via
                     * poller starvation under lengthened walks, or
                     * loses the texrect stream. The submitted span
                     * therefore stays the titleRaster-proven
                     * nchunk*256 form; the stride anatomy and the
                     * variants' measurements are itemized as residual
                     * R-TL2. [doorStarve] with the door worker decoupling
                     * walks from poller servicing, faithful-length variants
                     * can be re-measured (span form itself unchanged here:
                     * worker takes the same head+total snapshot). */
                    if (door_worker_enabled()) {
                        struct door_req r = {(head + 8u) & 0x1FFFFFFFu, total, 1, head, nchunk};
                        door_enqueue(r);
                    } else
                        door_submit_sealed(head, nchunk, total);
                    (void)dl_door_n;
                }
            }
            last_sealed = sealed;
        }
        /* [IJIM_TEXDIAG nabooTexload] InstRec dl_ptr census: walk the
         * texture record table (inst_rec_tbl @0x40058d4c, InstRec 0x28B,
         * dl_ptr@+0x24) and dump each record's texture-load DL buffer. */
        static int s_pass_texdiag = -1;
        if (s_pass_texdiag < 0) {
            const char *e = getenv("IJIM_TEXDIAG");
            s_pass_texdiag = (e && e[0] == '1') ? 1 : 0;
        }
        if (s_pass_texdiag) {
            static unsigned td_stage;
            static struct timespec td_t0;
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC, &now);
            if (td_stage == 0) {
                td_t0 = now;
                td_stage = 1;
            }
            double el = (now.tv_sec - td_t0.tv_sec) + (now.tv_nsec - td_t0.tv_nsec) * 1e-9;
            if ((td_stage == 1 && el > 4.0) || (td_stage == 2 && el > 10.0)) {
                td_stage++;
                unsigned nz = 0, withfd = 0;
                unsigned hist[256] = {0};
                for (unsigned i = 0; i < 1024; i++) {
                    uint32_t rp = 0x40058d4cu + i * 0x28u;
                    uint32_t dlp = REG32(rp + 0x24u);
                    if (dlp < 0x80000000u || dlp >= 0x81000000u) {
                        continue;
                    }
                    nz++;
                    unsigned localfd = 0;
                    for (unsigned k = 0; k < 31; k++) {
                        uint32_t w0 = REG32(dlp + 8u * k);
                        hist[(w0 >> 24) & 0xFF]++;
                        if ((w0 >> 24) == GBI_OP_SETTIMG || (w0 >> 24) == GBI_OP_LOADBLOCK ||
                            (w0 >> 24) == GBI_OP_SETTILE || (w0 >> 24) == GBI_OP_LOADTILE ||
                            (w0 >> 24) == GBI_OP_SETTILESIZE) localfd++;
                        if (w0 == PC_GBI_ENDDL_WORD) {
                            break;
                        }
                    }
                    if (localfd) {
                        withfd++;
                    }
                    if (nz <= 8) {
                        fprintf(stderr, "[texdiag-instrec] stage%u rec#%u dl_ptr=0x%08x flags=0x%08x tex_off=0x%08x pairs:", td_stage, i, dlp, REG32(rp), REG32(rp + 8));
                        for (unsigned k = 0; k < 16; k++)
                            fprintf(stderr, " %08x/%08x", REG32(dlp + 8u * k), REG32(dlp + 8u * k + 4u));
                        fprintf(stderr, "\n");
                    }
                }
                fprintf(stderr, "[texdiag-instrec] stage%u records_with_dl=%u buffers_with_F2-F5/FD=%u hist:", td_stage, nz, withfd);
                for (int o = 0; o < 256; o++)
                    if (hist[o]) {
                        fprintf(stderr, " %02x:%u", o, hist[o]);
                    }
                fprintf(stderr, "\n");
                /* RDRAM scan for dl_timg emit constants. */
                {
                    unsigned hits = 0;
                    for (uint32_t pa = 0x100000u; pa < 0x800000u; pa += 8u) {
                        uint32_t va = 0x80000000u + pa;
                        uint32_t w0 = REG32(va);
                        uint32_t low = w0 & 0xFFFFFFu;
                        if ((w0 >> 24) == GBI_OP_SETTIMG &&
                            (low == 0x100000u || low == 0x180000u || low == 0x500000u ||
                             low == 0x700000u || low == 0x900000u)) {
                            if (hits < 24)
                                fprintf(stderr, "[texdiag-scan] stage%u FD@phys=0x%x w0=0x%08x w1=0x%08x\n", td_stage, pa, w0, REG32(va + 4u));
                            hits++;
                        }
                    }
                    fprintf(stderr, "[texdiag-scan] stage%u total FD-emit hits=%u\n", td_stage, hits);
                }
            }
        }
        /* Arena/recycle census (pcPortPhase2n, env PC_CENSUS2N=1):
         * periodic snapshot of DL arena accounting + frame-post barrier
         * state so a freelist exhaustion / barrier stall can be attributed
         * without a debugger. Guest addresses from data_symbols.S +
         * f5_main_types.h (ColdTblState @0x40050e30, FrameRecTbl
         * @0x40058f58). Queue validCount @+8 (OSMesgQueue layout). */
        {
            static unsigned census_n;
            static int census_on = -1;
            if (census_on < 0) {
                const char *e = getenv("PC_CENSUS2N");
                census_on = (e && e[0] && e[0] != '0') ? 1 : 0;
            }
            if (census_on && (++census_n % 50u) == 0) {
                unsigned flen = 0;
                uint32_t fc = REG32(0x4004d57cu);
                while (fc >= 0x80000000u && fc < 0x81000000u && flen < 4096u) {
                    flen++;
                    fc = REG32(fc);
                }
                unsigned infl = 0, infl_recs = 0;
                uint32_t ih = REG32(0x40056cc0u);
                while (ih >= 0x80000000u && ih < 0x81000000u && infl_recs < 64u) {
                    infl += (unsigned)REG32(ih + 4u);
                    infl_recs++;
                    ih = REG32(ih);
                }
                const uint8_t *ct = (const uint8_t *)(uintptr_t)0x40050e30u;
                const uint8_t *fr = (const uint8_t *)(uintptr_t)0x40058f58u;
                fprintf(stderr,
                        "[census] free=%d flen=%u freehead=0x%08x par=%u/%u "
                        "cbf=%08x/%08x cbs=%08x/%08x lane0=0x%08x lane1=0x%08x "
                        "flags(par=%u parkflg=%u rspAct=%u parkPend=%u rspDone=%u rspSt=%u task2=%u sealed=%u gate=%u owner=0x%08x) "
                        "slots(cnt=%u st=%u,%u,%u lim=%d def=%u addrs=%08x,%08x,%08x flg=%d,%d,%d) "
                        "qVC(drain=%d present=%d parkEv=%d rspRing=%d l7gate=%d) infl(head=0x%08x recs=%u entries=%u)\n",
                        (int)REG32(0x40056c24u), flen, REG32(0x4004d57cu),
                        REG32(0x4004d588u), REG32(0x4004d58cu),
                        REG32(0x40050370u), REG32(0x40050374u),
                        REG32(0x400503b0u), REG32(0x400503b4u),
                        REG32(0x4004d5c0u), REG32(0x4004d5c4u),
                        ct[0x5b], ct[0x5d], ct[0x5e], ct[0x5f], ct[0x60],
                        ct[0x61], ct[0x62], ct[0x63],
                        *(const volatile uint8_t *)(uintptr_t)0x400503e0u,
                        REG32(0x40050e30u + 0x50u),
                        fr[0x0c], fr[0x0d], fr[0x0e], fr[0x0f],
                        (int)*(const volatile int16_t *)(fr + 0x1c),
                        *(const volatile uint16_t *)(fr + 0x1e),
                        REG32(0x40058f58u), REG32(0x40058f5cu),
                        REG32(0x40058f60u),
                        (int)*(const volatile int16_t *)(fr + 0x16),
                        (int)*(const volatile int16_t *)(fr + 0x18),
                        (int)*(const volatile int16_t *)(fr + 0x1a),
                        (int)REG32(0x40050e10u + 8u),
                        (int)REG32(0x40050dd0u + 8u),
                        (int)REG32(0x4004ffd8u + 8u),
                        (int)REG32(0x4004fff8u + 8u),
                        (int)REG32(0x4004d550u + 8u),
                        REG32(0x40056cc0u), infl_recs, infl);
            }
        }
        /* Discrete-event next deadline = exact minimum of real hardware
         * deadlines (VI, AI, SP, gate). Synchronous IO wrappers eliminate
         * the old SPPASS_DIV=1024 polling cap and SI-repost stale pin. */
        if (g_virtual_mode) {
            virtual_refresh_next_pass_locked();
        }
}

/* Discrete-event quiescence fast-forward (called from pc_hle_thread.c with
 * g_tok_mu held and tok_tls_in_service > 0 whenever all active guest threads
 * are parked). Jumps virtual clock directly to the earliest scheduled hardware
 * event (VI / AI / SP / gate) with zero wall sleep, services it, and returns 1
 * while the simulation should continue. */

int pc_virtual_advance_next_event(void)
{
    if (!g_run || !g_virtual_mode)
        return 0;
    {
        extern void pc_spdma_flush_charge(void);
        pc_spdma_flush_charge();
    }
    {
        extern void pc_hle_cpucharge_flush(void);
        pc_hle_cpucharge_flush();
    } /* [cpucharge] */
#ifdef PC_PORT_INTERACTIVE
    /* [pcInteractive] Settings>Pause: freeze virtual advance (guest
     * threads park in token waits; resume flips the atomic). Wall time
     * spent paused is added back to the realtime pacing epoch so resume
     * does not fast-forward through a catch-up debt (bounded catch-up:
     * wall paces presentation only, never guest-visible order). */
    if (g_interactive_on && pc_interactive_paused()) {
        struct timespec p0, p1;
        clock_gettime(CLOCK_MONOTONIC, &p0);
        while (g_run && pc_interactive_paused()) {
            /* Poll during pause so the menu stays live and Pause can be
             * toggled OFF (fiber mode = main thread; pthread mode the
             * main driver loop polls instead). */
            if (g_fiber_mode &&
                pc_interactive_poll(g_vi_ticks, pc_gfx_submitted_count())) {
                g_run = 0;
                break;
            }
            if (pc_state_request_pending())
                break; /* yield to g_sched_ctx so F5/F7 work while paused */
            usleep(2000);
        }
        clock_gettime(CLOCK_MONOTONIC, &p1);
        g_boot_wall0.tv_sec += p1.tv_sec - p0.tv_sec;
        g_boot_wall0.tv_nsec += p1.tv_nsec - p0.tv_nsec;
        if (g_boot_wall0.tv_nsec >= 1000000000L) {
            g_boot_wall0.tv_sec++;
            g_boot_wall0.tv_nsec -= 1000000000L;
        } else if (g_boot_wall0.tv_nsec < 0) {
            g_boot_wall0.tv_sec--;
            g_boot_wall0.tv_nsec += 1000000000L;
        }
        if (!g_run)
            return 0;
        if (pc_state_request_pending())
            return 1; /* let fiber_dispatch_from return to g_sched_ctx without advancing ticks */
    }
#endif
#ifdef PC_PORT_INTERACTIVE
    /* [pcInteractive] fiber mode runs the guest on the main thread, so
     * the driver-loop poll never executes; poll here instead (called at
     * quiescence with tok_mu held -- rendering freezes virtual time for
     * the frame duration, guest-visible order unchanged). Render is
     * throttled to ~60fps wall inside pc_interactive_poll. */
    if (g_interactive_on && g_fiber_mode) {
        /* Poll SDL3 once per VI field (60 Hz) instead of on every sub-field
         * AI/SP event (~300 Hz), keeping input latency <= 16 ms while avoiding
         * redundant Win32/SDL message-pump overhead. */
        static unsigned s_last_poll_vi = ~0u;
        if (g_vi_ticks != s_last_poll_vi) {
            s_last_poll_vi = g_vi_ticks;
            if (pc_interactive_poll(g_vi_ticks, pc_gfx_submitted_count())) {
                fprintf(stderr, "[pc-interactive] quit requested at vi=%u (fiber driver)\n", g_vi_ticks);
                g_run = 0;
                return 0;
            }
        }
    }
#endif
    if (g_target_vi_fields > 0 && g_vi_ticks >= g_target_vi_fields) {
        virtual_signal_progress();
        return 0;
    }
    unsigned vi_after;
    if (!g_fiber_mode)
        pthread_mutex_lock(&g_svc_mu);
    uint64_t now = pc_hle_virtual_tick();
    uint64_t dl = g_next_field_tick;
    if (g_ai_due_tick != ~0ull && g_ai_due_tick < dl) {
        dl = g_ai_due_tick;
    }
    if (g_sp_due_tick != ~0ull && g_sp_due_tick < dl) {
        dl = g_sp_due_tick;
    }
    if (g_gate_due_tick && g_gate_due_tick < dl) {
        dl = g_gate_due_tick;
    }
    if (g_pi_q_count > 0 && g_pi_q[g_pi_q_head].due < dl)
        dl = g_pi_q[g_pi_q_head].due;
    if (dl > now)
        pc_hle_virtual_tick_add(dl - now);
    poller_service_pass();
    g_svc_forced_fields++;
    vi_after = g_vi_ticks;
    if (!g_fiber_mode)
        pthread_mutex_unlock(&g_svc_mu);
    /* Optional 60 Hz wall-clock pacing (--realtime / IJIM_REALTIME=1).
     * Track s_last_paced_vi (not just vi_after > vi_before) so VI fields
     * delivered during claimant service passes are still paced, and
     * re-anchor g_boot_wall0 if wall time drifts by >250ms (e.g. window
     * drag/resize/sleep) so resume never fast-forwards in a burst. */
    if (g_realtime_pace && g_run) {
        static unsigned s_last_paced_vi;
        /* [menuParity] emulation speed (1/2/4 fields per 60 Hz present,
         * 0 = unlimited): divisor scales the pacing target; unlimited
         * skips the nap entirely (turbo). Re-anchor on multiplier change
         * so the epoch stays continuous (same law as pause). */
        static int s_last_mult = 1;
        int mult = 1;
#ifdef PC_PORT_INTERACTIVE
        if (g_interactive_on) {
            mult = pc_interactive_speed();
        }
#endif
        if (mult != s_last_mult) {
            struct timespec now_ts;
            clock_gettime(CLOCK_MONOTONIC, &now_ts);
            if (mult > 0) {
                uint64_t anchor_ns = (uint64_t)now_ts.tv_sec * 1000000000ull +
                                     (uint64_t)now_ts.tv_nsec -
                                     ((uint64_t)vi_after * 1000000000ull) / (60ull * (uint64_t)mult);
                g_boot_wall0.tv_sec = (time_t)(anchor_ns / 1000000000ull);
                g_boot_wall0.tv_nsec = (long)(anchor_ns % 1000000000ull);
            }
            s_last_mult = mult;
            s_last_paced_vi = vi_after;
        }
        if (mult == 0) {
            s_last_paced_vi = vi_after;
        } else if (vi_after < s_last_paced_vi) {
            /* Save-state load rewound g_vi_ticks: re-anchor wall clock
             * immediately so pacing stays locked at 60 Hz * mult instead
             * of running uncapped until vi_after catches back up. */
            struct timespec now_ts;
            uint64_t target_ns = ((uint64_t)vi_after * 1000000000ull) / (60ull * (uint64_t)mult);
            int64_t anchor_ns;
            clock_gettime(CLOCK_MONOTONIC, &now_ts);
            anchor_ns = (int64_t)now_ts.tv_sec * 1000000000LL +
                        (int64_t)now_ts.tv_nsec - (int64_t)target_ns;
            g_boot_wall0.tv_sec = (time_t)(anchor_ns / 1000000000LL);
            g_boot_wall0.tv_nsec = (long)(anchor_ns % 1000000000LL);
            if (g_boot_wall0.tv_nsec < 0) {
                g_boot_wall0.tv_sec--;
                g_boot_wall0.tv_nsec += 1000000000L;
            }
            s_last_paced_vi = vi_after;
        } else if (vi_after > s_last_paced_vi) {
            struct timespec now_ts, target;
            uint64_t target_ns = ((uint64_t)vi_after * 1000000000ull) / (60ull * (uint64_t)mult);
            int64_t rem_ns;
            s_last_paced_vi = vi_after;
            target = g_boot_wall0;
            target.tv_sec += (time_t)(target_ns / 1000000000ull);
            target.tv_nsec += (long)(target_ns % 1000000000ull);
            if (target.tv_nsec >= 1000000000L) {
                target.tv_sec++;
                target.tv_nsec -= 1000000000L;
            }
            clock_gettime(CLOCK_MONOTONIC, &now_ts);
            rem_ns = (int64_t)(target.tv_sec - now_ts.tv_sec) * 1000000000LL +
                     (int64_t)(target.tv_nsec - now_ts.tv_nsec);
            if (rem_ns < -250000000LL || rem_ns > 500000000LL) {
                int64_t anchor_ns = (int64_t)now_ts.tv_sec * 1000000000LL +
                                    (int64_t)now_ts.tv_nsec - (int64_t)target_ns;
                g_boot_wall0.tv_sec = (time_t)(anchor_ns / 1000000000LL);
                g_boot_wall0.tv_nsec = (long)(anchor_ns % 1000000000LL);
                if (g_boot_wall0.tv_nsec < 0) {
                    g_boot_wall0.tv_sec--;
                    g_boot_wall0.tv_nsec += 1000000000L;
                }
            } else if (rem_ns > 0) {
                pc_realtime_sleep_until(&target);
            }
        }
    }
    if (g_target_vi_fields > 0 && vi_after >= g_target_vi_fields) {
        virtual_signal_progress();
        return 0;
    }
    return g_run ? 1 : 0;
}

/* [tick-stage2] service entry for the token claimant (called from
 * tok_acquire_wait with the token unlocked, before the grant).
 * Serialized with the driver thread by g_svc_mu; each pass pushes
 * its deadline past the current tick (loop capped defensively). */
/* [tickWatch] pass-class tag for the lease watchdog: driver-forced
 * passes (below) vs claimant passes (tok_acquire_wait). Thread-local:
 * passes are serialized by g_svc_mu but the tag must name the CALLING
 * thread's class even if the driver is descheduled mid-call. */
static __thread int g_svc_driver_ctx;
int pc_virtual_service_from_driver(void) {
    return g_svc_driver_ctx;
}

void pc_virtual_service_if_due(void)
{
    int n = 0;
    static int svc_dbg = -1;
    if (svc_dbg < 0) {
        const char *e = getenv("IJIM_SVC_DEBUG");
        svc_dbg = (e && e[0] == '1') ? 1 : 0;
    }
    if (svc_dbg)
        fprintf(stderr, "[svc-dbg] service_if_due enter tid=%ld due=%d tick=%llu\n",
                (long)pthread_self(), pc_virtual_service_due(),
                (unsigned long long)pc_hle_virtual_tick());
    if (!g_fiber_mode)
        pthread_mutex_lock(&g_svc_mu);
    while (pc_virtual_service_due() && n++ < 8)
        poller_service_pass();
    if (!g_fiber_mode)
        pthread_mutex_unlock(&g_svc_mu);
    if (svc_dbg)
        fprintf(stderr, "[svc-dbg] service_if_due exit tid=%ld passes_total=%u\n",
                (long)pthread_self(), g_svc_passes);
}

extern void pc_hle_token_lock(void) __attribute__((weak));
extern void pc_hle_token_unlock(void) __attribute__((weak));

static void pc_virtual_service_if_due_driver(void)
{
    /* [tickBurst] single delivery site discipline: driver passes
     * take g_tok_mu BEFORE g_svc_mu (same order as claimant passes
     * in tok_acquire_wait), so every service pass — claimant or
     * driver — executes with token-arbitration state frozen:
     * deliveries are ordered purely by (virtual due tick, pass
     * sequence under g_svc_mu); no grant can interleave a pass.
     * IJIM_TOK_HOLD_SVC=0 restores unlock-during-pass legacy. */
    if (pc_hle_token_lock) {
        pc_hle_token_lock();
    }
    g_svc_driver_ctx = 1;
    pc_virtual_service_if_due();
    g_svc_driver_ctx = 0;
    if (pc_hle_token_unlock) {
        pc_hle_token_unlock();
    }
}

/* [tickEpisode] deadline-stepped force (IJIM_FORCE_STEP=1, env-gated
 * experiment; default = legacy pc_hle_virtual_force_field snap /
 * IJIM_FORCE_PRESERVE). Anatomy (TICKSTAG + this lane's traces): a
 * full-field force jump overshoots a pending SP/AI due by up to a
 * field; the completion then FIREs at the jump-landing tick, which
 * is wall/host-dependent in grant-flow episodes (measured preserve
 * arm->fire gaps: exact 1953 steady, ~15633 post-vi4000 transition =
 * 1953+13680 overshoot). Stepping tick exactly to the earliest
 * pending deadline makes FIRE land at the exact due tick regardless
 * of when the wall trigger fired — the force count per episode
 * stays guest-determined (deadlines stepped through until the
 * spinner's post lands), only wall latency varies. If a deadline is
 * already due (<= now) advance 0: the following service pass fires
 * it at the current tick (no jump, no overshoot). Fallback advance
 * [tickEpisode verdict] REJECTED as designed (measured: early wedge
 * 375 submits/pi29 — sub-field SP/AI stepping fires completions
 * ahead of the field-boundary phase the ai_done rendezvous needs).
 * Env-off experiment only; do not default. (*continued*)
 * = one field preserve-style if the earliest deadline is somehow
 * more than a field out (next_field is within a field by
 * construction, so this is defensive only). */
static void pc_virtual_force_step_field(void)
{
    static int step = -1;
    if (step < 0) {
        const char *e = getenv("IJIM_FORCE_STEP");
        step = (e && e[0] == '1');
    }
    if (!step) {
        pc_hle_virtual_force_field();
        return;
    }
    uint64_t k = pc_hle_ticks_per_field();
    uint64_t now = pc_hle_virtual_tick();
    uint64_t dl = g_next_field_tick;
    if (g_ai_due_tick != ~0ull && g_ai_due_tick < dl) {
        dl = g_ai_due_tick;
    }
    if (g_sp_due_tick != ~0ull && g_sp_due_tick < dl) {
        dl = g_sp_due_tick;
    }
    if (g_gate_due_tick && g_gate_due_tick < dl) {
        dl = g_gate_due_tick;
    }
    if (g_pi_q_count > 0 && g_pi_q[g_pi_q_head].due < dl)
        dl = g_pi_q[g_pi_q_head].due;
    if (g_si_repost_until > now && g_si_repost_next != ~0ull &&
        g_si_repost_next < dl)
        dl = g_si_repost_next;
    uint64_t adv;
    if (dl <= now)
        adv = 0;
    else if (dl - now <= k)
        adv = dl - now;
    else
        adv = k;
    {
        static int step_tr = -1;
        if (step_tr < 0) {
            const char *e = getenv("IJIM_SPDUE_TRACE");
            step_tr = (e && e[0] == '1');
        }
        if (step_tr)
            fprintf(stderr, "[step] tick=%llu dl=%llu adv=%llu sp_due=%llu ai_due=%llu next_field=%llu\n",
                    (unsigned long long)now, (unsigned long long)dl,
                    (unsigned long long)adv,
                    (unsigned long long)g_sp_due_tick,
                    (unsigned long long)g_ai_due_tick,
                    (unsigned long long)g_next_field_tick);
    }
    if (adv)
        pc_hle_virtual_tick_add(adv);
}

/* [tickForce] IJIM_FORCE_TRACE=1: per-force census (cause, tick/frac
 * pre-jump, owner, grants since last force, pending due offsets,
 * frozen wall ms). Guest-invisible; off by default. */
static int g_force_trace_on = -1;
static uint64_t g_force_last_grants;
static void force_trace_log(const char *cause, uint64_t tick, uint64_t grants,
                            long frozen_ms)
{
    if (g_force_trace_on < 0) {
        const char *e = getenv("IJIM_FORCE_TRACE");
        g_force_trace_on = (e && e[0] == '1') ? 1 : 0;
    }
    if (!g_force_trace_on)
        return;
    uint64_t k = pc_hle_ticks_per_field();
    int op = -1, os = -1, ost = -1, og = -1, pk = 0;
    uint64_t fld = 0;
    long otid = 0;
    pc_hle_token_driver_snapshot(&op, &os, &ost, &og, &pk, &fld, &otid);
    (void)otid;
    fprintf(stderr,
            "[force-trace] FORCE %s field=%llu tick=%llu frac=%llu jump=%llu "
            "grants=%llu dgrants=%llu frozenms=%ld owner_pri=%d seq=%d state=%d "
            "ogrants=%d pickable=%d sp_off=%lld ai_off=%lld nf_off=%lld\n",
            cause, (unsigned long long)fld, (unsigned long long)tick,
            (unsigned long long)(tick % k),
            (unsigned long long)(k - (tick % k)), (unsigned long long)grants,
            (unsigned long long)(grants - g_force_last_grants), frozen_ms,
            op, os, ost, og, pk,
            g_sp_due_tick == ~0ull ? -1ll
                                   : (long long)g_sp_due_tick - (long long)tick,
            g_ai_due_tick == ~0ull ? -1ll
                                   : (long long)g_ai_due_tick - (long long)tick,
            (long long)g_next_field_tick - (long long)tick);
    g_force_last_grants = grants;
}

static void *device_poller(void *arg)
{
    (void)arg;
    if (g_virtual_mode) {
        /* Discrete-event virtual mode: all normal hardware events fire
         * synchronously via IO wrappers and quiescence fast-forward in
         * pc_hle_thread.c with zero wall sleep. This thread is strictly a
         * low-frequency deadlock/bare-spin failsafe watchdog (expected 0
         * fires in healthy runs). */
        uint64_t last_grants = 0, last_tick = 0;
        unsigned last_vi = 0;
        struct timespec last_change;
        clock_gettime(CLOCK_MONOTONIC, &last_change);
        while (g_run) {
            usleep(50000); /* 50 ms watchdog interval: negligible CPU */
            if (!g_run)
                break;
            if (g_target_vi_fields > 0 && g_vi_ticks >= g_target_vi_fields) {
                virtual_signal_progress();
                continue;
            }
            uint64_t grants = pc_hle_token_grants();
            uint64_t tick = pc_hle_virtual_tick();
            unsigned vi = g_vi_ticks;
            struct timespec now;
            clock_gettime(CLOCK_MONOTONIC, &now);
            if (grants != last_grants || tick != last_tick || vi != last_vi) {
                last_grants = grants;
                last_tick = tick;
                last_vi = vi;
                last_change = now;
                continue;
            }
            long frozen_ms = (now.tv_sec - last_change.tv_sec) * 1000 +
                             (now.tv_nsec - last_change.tv_nsec) / 1000000;
            if (frozen_ms > 250 && pc_hle_threads_created() > 0) {
                int op = -1, os = -1, ost = -1, og = -1, pk = 0;
                uint64_t fld = 0;
                long otid = 0;
                pc_hle_token_driver_snapshot(&op, &os, &ost, &og, &pk, &fld, &otid);
                if (g_svc_stagnation_fields < 20 || (g_svc_stagnation_fields % 100u) == 0)
                    fprintf(stderr,
                            "[tick-watchdog] STAGNANT #%u frozen=%ldms vi=%u tick=%llu "
                            "owner(pri=%d seq=%d state=%d pickable=%d)\n",
                            g_svc_stagnation_fields + 1, frozen_ms, vi,
                            (unsigned long long)tick, op, os, ost, pk);
                pc_hle_token_lock();
                pc_hle_virtual_force_field();
                pc_hle_token_unlock();
                g_svc_stagnation_fields++;
                pc_virtual_service_if_due_driver();
                last_change = now;
            }
        }
    } else {
        while (g_run) {
            poller_service_pass();
            usleep(200);
        }
        if (g_poll_rom)
            fclose(g_poll_rom);
    }
    (void)pc_virtual_force_step_field;
    (void)force_trace_log;
    return NULL;
}

#if defined(__linux__) && defined(__x86_64__)
#include <ucontext.h>
#endif
#ifndef _WIN32
static void segv_bt_handler(int sig, siginfo_t *si, void *uctx)
{
    void *frames[32];
    int n = backtrace(frames, 32);
    fprintf(stderr, "[boot] SEGV-BT signal=%d addr=%p tid=%lu", sig,
            si ? si->si_addr : NULL, (unsigned long)pthread_self());
#if defined(__linux__) && defined(__x86_64__)
    if (uctx) {
        const mcontext_t *mc = &((const ucontext_t *)uctx)->uc_mcontext;
        fprintf(stderr, " rip=0x%llx rax=0x%llx rdx=0x%llx rdi=0x%llx rsi=0x%llx rbp=0x%llx",
                (unsigned long long)mc->gregs[REG_RIP],
                (unsigned long long)mc->gregs[REG_RAX],
                (unsigned long long)mc->gregs[REG_RDX],
                (unsigned long long)mc->gregs[REG_RDI],
                (unsigned long long)mc->gregs[REG_RSI],
                (unsigned long long)mc->gregs[REG_RBP]);
    }
#else
    (void)uctx;
#endif
    fprintf(stderr, "\n");
    backtrace_symbols_fd(frames, n, 2);
    _exit(139);
}

static void pc_realtime_sleep_until(const struct timespec *target)
{
    while (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, target, NULL) == EINTR) {
        if (!g_run)
            break;
    }
}
#else
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#ifndef CREATE_WAITABLE_TIMER_HIGH_RESOLUTION
#define CREATE_WAITABLE_TIMER_HIGH_RESOLUTION 0x00000002
#endif
static void pc_realtime_sleep_until(const struct timespec *target)
{
    /* MinGW winpthreads clock_nanosleep() rejects CLOCK_MONOTONIC with
     * EINVAL and returns immediately without sleeping. Pace with a Windows
     * high-resolution waitable timer plus a short (<0.5ms) spin finish. */
    static HANDLE s_hi_timer = NULL;
    static int s_hi_timer_init = 0;
    if (!s_hi_timer_init) {
        s_hi_timer_init = 1;
        s_hi_timer = CreateWaitableTimerExW(
            NULL, NULL, CREATE_WAITABLE_TIMER_HIGH_RESOLUTION, TIMER_ALL_ACCESS);
        if (!s_hi_timer)
            s_hi_timer = CreateWaitableTimerW(NULL, TRUE, NULL);
    }
    for (;;) {
        struct timespec now;
        int64_t rem_ns;
        clock_gettime(CLOCK_MONOTONIC, &now);
        rem_ns = (int64_t)(target->tv_sec - now.tv_sec) * 1000000000LL +
                 (int64_t)(target->tv_nsec - now.tv_nsec);
        if (rem_ns <= 0 || !g_run)
            return;
        if (rem_ns > 600000LL && s_hi_timer) {
            LARGE_INTEGER due;
            due.QuadPart = -((rem_ns - 500000LL) / 100LL);
            if (due.QuadPart < 0 &&
                SetWaitableTimer(s_hi_timer, &due, 0, NULL, NULL, FALSE)) {
                WaitForSingleObject(s_hi_timer, INFINITE);
                continue;
            }
        }
        if (rem_ns > 2000000LL) {
            Sleep((DWORD)((rem_ns - 1000000LL) / 1000000LL));
            continue;
        }
        YieldProcessor();
    }
}
static LONG WINAPI win_crash_veh(EXCEPTION_POINTERS *ep)
{
    DWORD code = ep->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_ACCESS_VIOLATION &&
        code != EXCEPTION_ILLEGAL_INSTRUCTION &&
        code != EXCEPTION_STACK_OVERFLOW &&
        code != EXCEPTION_INT_DIVIDE_BY_ZERO)
        return EXCEPTION_CONTINUE_SEARCH;
    fflush(stdout);
    fflush(stderr);
    fprintf(stderr,
            "\n[pc_win_veh] FATAL code=0x%08lx rip=0x%016llx rsp=0x%016llx "
            "addr=0x%016llx rw=%llu\n",
            (unsigned long)code,
            (unsigned long long)ep->ContextRecord->Rip,
            (unsigned long long)ep->ContextRecord->Rsp,
            (unsigned long long)(ep->ExceptionRecord->NumberParameters >= 2
                                     ? ep->ExceptionRecord->ExceptionInformation[1] : 0),
            (unsigned long long)(ep->ExceptionRecord->NumberParameters >= 1
                                     ? ep->ExceptionRecord->ExceptionInformation[0] : 0));
    fprintf(stderr,
            "[pc_win_veh] rax=0x%016llx rbx=0x%016llx rcx=0x%016llx rdx=0x%016llx "
            "rsi=0x%016llx rdi=0x%016llx rbp=0x%016llx\n",
            (unsigned long long)ep->ContextRecord->Rax,
            (unsigned long long)ep->ContextRecord->Rbx,
            (unsigned long long)ep->ContextRecord->Rcx,
            (unsigned long long)ep->ContextRecord->Rdx,
            (unsigned long long)ep->ContextRecord->Rsi,
            (unsigned long long)ep->ContextRecord->Rdi,
            (unsigned long long)ep->ContextRecord->Rbp);
    {
        HMODULE mod = NULL;
        char mname[512];
        HMODULE self = GetModuleHandleA(NULL);
        if (GetModuleHandleExA(GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                               GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                               (LPCSTR)(uintptr_t)ep->ContextRecord->Rip, &mod) &&
            GetModuleFileNameA(mod, mname, sizeof(mname))) {
            fprintf(stderr, "[pc_win_veh] mod=%s base=0x%016llx rva=0x%llx (self=0x%016llx)\n",
                    mname,
                    (unsigned long long)(uintptr_t)mod,
                    (unsigned long long)(ep->ContextRecord->Rip - (uintptr_t)mod),
                    (unsigned long long)(uintptr_t)self);
        }
        const uint64_t *sp = (const uint64_t *)(uintptr_t)ep->ContextRecord->Rsp;
        if (sp && !IsBadReadPtr(sp, 128)) {
            fprintf(stderr, "[pc_win_veh] stack:");
            for (int i = 0; i < 16; i++) {
                fprintf(stderr, " %016llx", (unsigned long long)sp[i]);
            }
            fprintf(stderr, "\n");
        }
    }
    fflush(stderr);
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif /* _WIN32 VEH crash reporter */

/* ---- [pcState] boot_main + matched_game host-global save/restore hooks --- */
extern uint8_t CartRomHandle[0x74];
extern uint8_t LeoDiskHandle[0x74];
extern uint32_t __osDiskHandle;
extern uint32_t __osPiTable;
extern uint32_t __osCurrentHandle[2];
extern uint8_t __osViDevMgr[0x1C];
extern uint32_t __osFinalrom;
extern uint32_t __OSGlobalIntMask;
extern uint32_t __osShutdown;
extern uint32_t osViClock;
extern uint64_t osClockRate;
extern uint32_t __osBaseCounter;
extern uint32_t __osTimerCounter;
extern uint32_t __osTimerList;
extern uint32_t __osViIntrCount;
extern uint64_t __osCurrentTime;
extern uint8_t __osBaseTimer[0x20];
extern int pc_state_pimgr_rw(int save, void *buf, unsigned int *io_len);
extern int pc_state_vimgr_rw(int save, void *buf, unsigned int *io_len);
extern void pc_state_heap_rw(int save, uint32_t *base, uint32_t *size);
extern int pc_asset_endian_state_rw(int save, void *buf, unsigned int *io_len);

typedef struct {
    uint32_t vi_ticks, vi_posts, pi_dma, si_unblock, sp_tasks, ai_kicks, ai_posts;
    uint32_t svc_forced_fields, svc_stagnation_fields, svc_passes;
    uint32_t ai_last_addr, ai_last_len, ai_last_hz;
    int32_t  sp_armed;
    uint32_t sp_last_status;
    uint32_t pif_info_ch0;
    uint32_t vi_poll_count_v, dl_door_n_v;
    uint16_t vi_retrace_v;
    uint8_t  last_sealed_v, pad0;
    int32_t  si_repost_left_v, ai_due_in_v, sp_due_in_v;
    int32_t  pend_n, pi_q_head, pi_q_tail, pi_q_count;
    int32_t  pi_inflight_dir[2];
    uint32_t pend_mq[16], pend_msg[16];
    uint64_t next_report_vi;
    uint64_t next_field_tick, next_pass_tick;
    uint64_t ai_due_tick, sp_due_tick, si_repost_until, si_repost_next, gate_due_tick;
    uint64_t last_pass_tick;
    struct pi_pend pi_q[8];
    /* Host-resident matched_game libultra/heap globals */
    uint8_t  cart_rom_handle[0x74];
    uint8_t  leo_disk_handle[0x74];
    uint8_t  pi_event_queue[0x18];
    uint8_t  vi_dev_mgr[0x1C];
    uint8_t  base_timer[0x20];
    uint32_t os_disk_handle, os_pi_table, os_current_handle[2];
    uint32_t os_finalrom, os_global_int_mask, os_shutdown, os_vi_clock;
    uint32_t os_base_counter, os_timer_counter, os_timer_list, os_vi_intr_count;
    uint64_t os_clock_rate, os_current_time;
    uint32_t heap_tertiary_base, heap_tertiary_size;
    uint32_t pimgr_len, vimgr_len, asset_len, pad1;
} pc_boot_state_wire_t;

static int boot_state_save(uint8_t **out_buf, size_t *out_len)
{
    unsigned int pi_len = 0, vi_len = 0, as_len = 0;
    if (pc_state_pimgr_rw(1, NULL, &pi_len) != 0 ||
        pc_state_vimgr_rw(1, NULL, &vi_len) != 0 ||
        pc_asset_endian_state_rw(1, NULL, &as_len) != 0)
        return -1;
    size_t total = sizeof(pc_boot_state_wire_t) + pi_len + vi_len + as_len;
    uint8_t *buf = (uint8_t *)malloc(total);
    if (!buf) {
        return -1;
    }

    pc_boot_state_wire_t w;
    memset(&w, 0, sizeof(w));
    w.vi_ticks = g_vi_ticks;
    w.vi_posts = g_vi_posts;
    w.pi_dma = g_pi_dma;
    w.si_unblock = g_si_unblock;
    w.sp_tasks = g_sp_tasks;
    w.ai_kicks = g_ai_kicks;
    w.ai_posts = g_ai_posts;
    w.svc_forced_fields = g_svc_forced_fields;
    w.svc_stagnation_fields = g_svc_stagnation_fields;
    w.svc_passes = g_svc_passes;
    w.ai_last_addr = g_ai_last_addr;
    w.ai_last_len = g_ai_last_len;
    w.ai_last_hz = g_ai_last_hz;
    w.sp_armed = g_sp_armed;
    w.sp_last_status = g_sp_last_status;
    w.pif_info_ch0 = g_pif_info_ch0;
    w.vi_poll_count_v = vi_poll_count;
    w.dl_door_n_v = dl_door_n;
    w.vi_retrace_v = vi_retrace;
    w.last_sealed_v = last_sealed;
    w.si_repost_left_v = si_repost_left;
    w.ai_due_in_v = ai_due_in;
    w.sp_due_in_v = sp_due_in;
    w.pend_n = g_pend_n;
    w.pi_q_head = g_pi_q_head;
    w.pi_q_tail = g_pi_q_tail;
    w.pi_q_count = g_pi_q_count;
    w.pi_inflight_dir[0] = g_pi_inflight_dir[0];
    w.pi_inflight_dir[1] = g_pi_inflight_dir[1];
    memcpy(w.pend_mq, g_pend_mq, sizeof(w.pend_mq));
    memcpy(w.pend_msg, g_pend_msg, sizeof(w.pend_msg));
    w.next_report_vi = g_next_report_vi;
    w.next_field_tick = g_next_field_tick;
    w.next_pass_tick = g_next_pass_tick;
    w.ai_due_tick = g_ai_due_tick;
    w.sp_due_tick = g_sp_due_tick;
    w.si_repost_until = g_si_repost_until;
    w.si_repost_next = g_si_repost_next;
    w.gate_due_tick = g_gate_due_tick;
    w.last_pass_tick = g_last_pass_tick;
    memcpy(w.pi_q, g_pi_q, sizeof(w.pi_q));

    memcpy(w.cart_rom_handle, CartRomHandle, sizeof(w.cart_rom_handle));
    memcpy(w.leo_disk_handle, LeoDiskHandle, sizeof(w.leo_disk_handle));
    memcpy(w.pi_event_queue, &piEventQueue, sizeof(w.pi_event_queue));
    memcpy(w.vi_dev_mgr, __osViDevMgr, sizeof(w.vi_dev_mgr));
    memcpy(w.base_timer, __osBaseTimer, sizeof(w.base_timer));
    w.os_disk_handle = __osDiskHandle;
    w.os_pi_table = __osPiTable;
    w.os_current_handle[0] = __osCurrentHandle[0];
    w.os_current_handle[1] = __osCurrentHandle[1];
    w.os_finalrom = __osFinalrom;
    w.os_global_int_mask = __OSGlobalIntMask;
    w.os_shutdown = __osShutdown;
    w.os_vi_clock = osViClock;
    w.os_base_counter = __osBaseCounter;
    w.os_timer_counter = __osTimerCounter;
    w.os_timer_list = __osTimerList;
    w.os_vi_intr_count = __osViIntrCount;
    w.os_clock_rate = osClockRate;
    w.os_current_time = __osCurrentTime;
    pc_state_heap_rw(1, &w.heap_tertiary_base, &w.heap_tertiary_size);
    w.pimgr_len = pi_len;
    w.vimgr_len = vi_len;
    w.asset_len = as_len;

    memcpy(buf, &w, sizeof(w));
    if (pc_state_pimgr_rw(1, buf + sizeof(w), &pi_len) != 0 ||
        pc_state_vimgr_rw(1, buf + sizeof(w) + pi_len, &vi_len) != 0 ||
        pc_asset_endian_state_rw(1, buf + sizeof(w) + pi_len + vi_len, &as_len) != 0) {
        free(buf);
        return -1;
    }
    *out_buf = buf;
    *out_len = total;
    return 0;
}

static int boot_state_load(const uint8_t *buf, size_t len)
{
    if (!buf || len < sizeof(pc_boot_state_wire_t))
        return -1;
    pc_boot_state_wire_t w;
    memcpy(&w, buf, sizeof(w));
    if (sizeof(w) + (size_t)w.pimgr_len + (size_t)w.vimgr_len + (size_t)w.asset_len != len)
        return -1;

    unsigned int pi_len = w.pimgr_len, vi_len = w.vimgr_len, as_len = w.asset_len;
    if (pc_state_pimgr_rw(0, (void *)(buf + sizeof(w)), &pi_len) != 0 ||
        pc_state_vimgr_rw(0, (void *)(buf + sizeof(w) + w.pimgr_len), &vi_len) != 0 ||
        pc_asset_endian_state_rw(0, (void *)(buf + sizeof(w) + w.pimgr_len + w.vimgr_len), &as_len) != 0)
        return -1;

    g_vi_ticks = w.vi_ticks;
    g_vi_posts = w.vi_posts;
    g_pi_dma = w.pi_dma;
    g_si_unblock = w.si_unblock;
    g_sp_tasks = w.sp_tasks;
    g_ai_kicks = w.ai_kicks;
    g_ai_posts = w.ai_posts;
    g_svc_forced_fields = w.svc_forced_fields;
    g_svc_stagnation_fields = w.svc_stagnation_fields;
    g_svc_passes = w.svc_passes;
    g_ai_last_addr = w.ai_last_addr;
    g_ai_last_len = w.ai_last_len;
    g_ai_last_hz = w.ai_last_hz;
    g_sp_armed = w.sp_armed;
    g_sp_last_status = w.sp_last_status;
    g_pif_info_ch0 = w.pif_info_ch0;
    vi_poll_count = w.vi_poll_count_v;
    dl_door_n = w.dl_door_n_v;
    vi_retrace = w.vi_retrace_v;
    last_sealed = w.last_sealed_v;
    si_repost_left = w.si_repost_left_v;
    ai_due_in = w.ai_due_in_v;
    sp_due_in = w.sp_due_in_v;
    g_pend_n = (w.pend_n >= 0 && w.pend_n <= 16) ? w.pend_n : 0;
    g_pi_q_head = w.pi_q_head & 7;
    g_pi_q_tail = w.pi_q_tail & 7;
    g_pi_q_count = (w.pi_q_count >= 0 && w.pi_q_count <= 8) ? w.pi_q_count : 0;
    g_pi_inflight_dir[0] = w.pi_inflight_dir[0];
    g_pi_inflight_dir[1] = w.pi_inflight_dir[1];
    memcpy(g_pend_mq, w.pend_mq, sizeof(g_pend_mq));
    memcpy(g_pend_msg, w.pend_msg, sizeof(g_pend_msg));
    g_next_report_vi = w.next_report_vi;
    g_next_field_tick = w.next_field_tick;
    g_next_pass_tick = w.next_pass_tick;
    g_ai_due_tick = w.ai_due_tick;
    g_sp_due_tick = w.sp_due_tick;
    g_si_repost_until = w.si_repost_until;
    g_si_repost_next = w.si_repost_next;
    g_gate_due_tick = w.gate_due_tick;
    g_last_pass_tick = w.last_pass_tick;
    memcpy(g_pi_q, w.pi_q, sizeof(g_pi_q));

    memcpy(CartRomHandle, w.cart_rom_handle, sizeof(w.cart_rom_handle));
    memcpy(LeoDiskHandle, w.leo_disk_handle, sizeof(w.leo_disk_handle));
    memcpy(&piEventQueue, w.pi_event_queue, sizeof(w.pi_event_queue));
    memcpy(__osViDevMgr, w.vi_dev_mgr, sizeof(w.vi_dev_mgr));
    memcpy(__osBaseTimer, w.base_timer, sizeof(w.base_timer));
    __osDiskHandle = w.os_disk_handle;
    __osPiTable = w.os_pi_table;
    __osCurrentHandle[0] = w.os_current_handle[0];
    __osCurrentHandle[1] = w.os_current_handle[1];
    __osFinalrom = w.os_finalrom;
    __OSGlobalIntMask = w.os_global_int_mask;
    __osShutdown = w.os_shutdown;
    osViClock = w.os_vi_clock;
    __osBaseCounter = w.os_base_counter;
    __osTimerCounter = w.os_timer_counter;
    __osTimerList = w.os_timer_list;
    __osViIntrCount = w.os_vi_intr_count;
    osClockRate = w.os_clock_rate;
    __osCurrentTime = w.os_current_time;
    pc_state_heap_rw(0, &w.heap_tertiary_base, &w.heap_tertiary_size);
    return 0;
}

static uint32_t boot_get_ram_bytes(void)
{
    return *(const volatile uint32_t *)(uintptr_t)0x80000318u;
}

static uint32_t boot_get_vi_ticks(void)
{
    return g_vi_ticks;
}

static void boot_get_elf_sha256(char out_hex64[65])
{
    memset(out_hex64, 0, 65);
    if (pc_loader_has_embedded() && pc_embedded_elf_sha256 && pc_embedded_elf_sha256[0])
        snprintf(out_hex64, 65, "%s", pc_embedded_elf_sha256);
}

static void boot_post_load_hook(void)
{
    /* Re-anchor realtime pacing epoch to the loaded VI field so 60 Hz pacing
     * resumes immediately with zero catch-up burst or stall. */
    struct timespec now_ts;
    clock_gettime(CLOCK_MONOTONIC, &now_ts);
    int64_t target_ns = (int64_t)((uint64_t)g_vi_ticks * 1000000000ULL / 60ULL);
    int64_t anchor_ns = (int64_t)now_ts.tv_sec * 1000000000LL +
                        (int64_t)now_ts.tv_nsec - target_ns;
    g_boot_wall0.tv_sec = (time_t)(anchor_ns / 1000000000LL);
    g_boot_wall0.tv_nsec = (long)(anchor_ns % 1000000000LL);
    if (g_boot_wall0.tv_nsec < 0) {
        g_boot_wall0.tv_sec--;
        g_boot_wall0.tv_nsec += 1000000000L;
    }
    g_next_report_vi = ((uint64_t)g_vi_ticks / 60ull + 1ull) * 60ull;
#ifdef PC_PORT_INTERACTIVE
    if (g_interactive_on)
        pc_interactive_audio_clear();
#endif
}

int main(int argc, char **argv)
{
    pc_guestmem_ensure_low_brk(argv);
#ifdef _WIN32
    setvbuf(stderr, NULL, _IONBF, 0);
    AddVectoredExceptionHandler(1, win_crash_veh);
#endif
    /* [ws5Pack] config + quiet-gate tier-0: CLI flags must land before
     * pc_config_init_once() prints its summary and before any gated log.
     * Precedence: --verbose/IJIM_VERBOSE=1/config verbose=1 (any tier
     * turns verbose ON; there is no negation tier). --config=PATH is
     * folded into IJIM_PC_CONFIG so file discovery stays single-sourced. */
    for (int i = 1; i < argc; i++) {
        if (!strcmp(argv[i], "--verbose"))
            pc_config_set_verbose(1);
        else if (!strncmp(argv[i], "--config=", 9))
            setenv("IJIM_PC_CONFIG", argv[i] + 9, 1);
    }
    pc_config_init_once();
#ifndef _WIN32
    if (getenv("PC_BOOT_SEGV_BT")) {
        struct sigaction sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_sigaction = segv_bt_handler;
        sa.sa_flags = SA_SIGINFO;
        sigemptyset(&sa.sa_mask);
        sigaction(SIGSEGV, &sa, NULL);
        sigaction(SIGBUS, &sa, NULL);
    }
#endif
    const char *elf = NULL, *shot = NULL;
    int seconds = 30;
    int cli_ram_mb = 0;
    uint64_t frames = 0;
    if (getenv("IJIM_REALTIME") && getenv("IJIM_REALTIME")[0] == '1')
        g_realtime_pace = 1;
    for (int i = 1; i < argc; i++) {
        if (!strncmp(argv[i], "--elf=", 6))
            elf = argv[i] + 6;
        else if (!strncmp(argv[i], "--rom=", 6))
            g_rom = argv[i] + 6;
        else if (!strncmp(argv[i], "--ram=", 6)) {
            int v = atoi(argv[i] + 6);
            if (v == 4 || v == 8) {
                cli_ram_mb = v;
            }
        }
        else if (!strncmp(argv[i], "--physics-fps=", 14)) {
            int v = atoi(argv[i] + 14);
            pc_set_physics_fps_mode(v);
        }
        else if (!strncmp(argv[i], "--max-fps=", 10)) {
            int v = atoi(argv[i] + 10);
            pc_set_max_fps_cap(v);
        }
        else if (!strcmp(argv[i], "--widescreen")) {
            pc_config_mut()->widescreen = 1;
        }
        else if (!strncmp(argv[i], "--aspect=", 9)) {
            const char *a = argv[i] + 9;
            if (!strcmp(a, "expand") || !strcmp(a, "wide")) {
                pc_config_mut()->widescreen = 1;
            }
            else if (!strcmp(a, "16:9")) pc_config_mut()->widescreen = 2;
            else if (!strcmp(a, "4:3") || !strcmp(a, "original")) pc_config_mut()->widescreen = 0;
        }
        else if (!strncmp(argv[i], "--seconds=", 10))
            seconds = atoi(argv[i] + 10);
        else if (!strncmp(argv[i], "--frames=", 9))
            frames = (uint64_t)strtoull(argv[i] + 9, NULL, 10);
        else if (!strcmp(argv[i], "--realtime"))
            g_realtime_pace = 1;
        else if (!strcmp(argv[i], "--verbose") ||
                 !strncmp(argv[i], "--config=", 9))
            ; /* handled in the pre-scan above */
        else if (!strcmp(argv[i], "--legacy-wall"))
            pc_hle_set_virtual_inject(0);
#ifdef PC_PORT_INTERACTIVE
        else if (!strcmp(argv[i], "--interactive"))
            g_interactive_on = 1;
#endif
        else if (!strncmp(argv[i], "--shot=", 7))
            shot = argv[i] + 7;
        else if (!strncmp(argv[i], "--save-state-at=", 16)) {
            const char *spec = argv[i] + 16;
            const char *colon = strchr(spec, ':');
            if (colon && colon > spec && colon[1]) {
                g_cli_save_vi = (unsigned)strtoul(spec, NULL, 10);
                snprintf(g_cli_save_path, sizeof(g_cli_save_path), "%s", colon + 1);
            }
        } else if (!strncmp(argv[i], "--load-state-at=", 16)) {
            const char *spec = argv[i] + 16;
            const char *colon = strchr(spec, ':');
            if (colon && colon > spec && colon[1]) {
                g_cli_load_vi = (unsigned)strtoul(spec, NULL, 10);
                snprintf(g_cli_load_path, sizeof(g_cli_load_path), "%s", colon + 1);
            }
        }
    }
    /* [ws5Pack] ROM-only runtime: --elf= is an optional dev override.
     * Without it, the build-time embedded ELF (gen_embedded_elf.py)
     * supplies sections + fnptr metadata; the retail .z64 (arg or
     * auto-discovered) is the only runtime file required. */
    const int use_embedded = !elf && pc_loader_has_embedded();
    if (!elf && !use_embedded) {
        fprintf(stderr, "usage: pc_port_boot [--elf=ELF] [--rom=ROM] "
                        "[--seconds=N] [--frames=F] [--realtime] "
                        "[--legacy-wall] [--shot=PREFIX] [--verbose] "
                        "[--config=PATH]\n");
        fprintf(stderr, "[boot] FATAL: no --elf= and this build has no "
                        "embedded ELF (PC_PORT_EMBED_ELF at configure)\n");
        return 2;
    }
    if (!g_rom) {
        /* ROM auto-discovery: config rom_path > exe-dir retail name >
         * cwd retail name. Explicit --rom= always wins (handled above). */
        static char rom_buf[1024];
        const pc_config_t *cfg0 = pc_config_get();
        char exe_dir[1024];
        pc_config_exe_dir(exe_dir, sizeof(exe_dir));
        const char *retail = "Indiana Jones and the Infernal Machine (USA).z64";
        struct stat st_try;
        if (cfg0->rom_path[0] && stat(cfg0->rom_path, &st_try) == 0) {
            g_rom = cfg0->rom_path;
        } else if (exe_dir[0]) {
            snprintf(rom_buf, sizeof(rom_buf), "%s/%s", exe_dir, retail);
            if (stat(rom_buf, &st_try) == 0) {
                g_rom = rom_buf;
            }
        }
        if (!g_rom && stat(retail, &st_try) == 0)
            g_rom = retail;
        if (g_rom)
            fprintf(stderr, "[boot] ROM auto-discovered: %s\n", g_rom);
    }
    /* [pc_port T115] open the ROM stream here, synchronously, with
     * retries; a poller-thread fopen failure must never cascade into
     * silent copied=0 DMAs on garbage guest tables. */
    if (g_rom) {
        for (int tries = 0; tries < 100 && !g_rom_file; tries++) {
            g_rom_file = fopen(g_rom, "rb");
            if (!g_rom_file)
                usleep(10000);
        }
        if (!g_rom_file) {
            fprintf(stderr, "[boot] FATAL: cannot open ROM %s: %s\n",
                    g_rom, strerror(errno));
            return 1;
        }
        struct stat st_rom;
        if (fstat(fileno(g_rom_file), &st_rom) == 0 && st_rom.st_size > 0) {
#ifdef _WIN32
            /* [pcWinDeploy] No mmap: read the ROM image into RAM once
             * (33.5 MB retail; the memcpy seam below is identical). */
            uint8_t *copy = malloc((size_t)st_rom.st_size);
            if (copy && fread(copy, 1, (size_t)st_rom.st_size, g_rom_file)
                        == (size_t)st_rom.st_size) {
                g_rom_mmap = copy;
                g_rom_size = (size_t)st_rom.st_size;
            } else {
                free(copy);
            }
#else
            void *mp = mmap(NULL, (size_t)st_rom.st_size, PROT_READ, MAP_PRIVATE,
                            fileno(g_rom_file), 0);
            if (mp != MAP_FAILED) {
                g_rom_mmap = (const uint8_t *)mp;
                g_rom_size = (size_t)st_rom.st_size;
            }
#endif
        }
    }
    if (pc_guestmem_init() != 0)
        return 1;
    if (pc_verbose()) {
        printf("[boot] guestmem mirror OK\n");
    }

    pc_elf_section_t secs[16];
    pc_loader_stats_t st;
    int n;
    if (use_embedded) {
        if (!g_rom_mmap || g_rom_size == 0) {
            fprintf(stderr, "[boot] FATAL: retail .z64 ROM required (pass --rom=<path.z64>)\n");
            return 1;
        }
        n = pc_loader_load_embedded(g_rom_mmap, g_rom_size, secs, 16, &st);
        fprintf(stderr, "[boot] ROM-backed section load (metadata-only; "
                        "--elf= overrides) sha256=%.16s sections=%d\n",
                pc_embedded_elf_sha256, n);
    } else {
        n = pc_loader_load_elf(elf, secs, 16, &st);
    }
    if (n < 0)
        return 1;
    if (pc_verbose()) printf("[boot] loader: sections=%u data_bytes=%u strings_repaired=%u "
           "fnptr_fixups=%u unresolved=%u descriptors=%u entry=0x%08x\n",
           st.sections, st.data_bytes_loaded, st.strings_repaired,
           st.fnptr_fixups, st.fnptr_unresolved, st.descriptors_applied,
           st.entry_va);

    /* IPL3/boot-ROM cell seeding (pcPortPhase2c). On retail, the IPL3
     * boot ROM stores hardware-detect cells at fixed phys addrs before
     * jumping to the cart EntryPoint; the host boot skips EntryPoint, so
     * these cells read as zero in the sparse mirror. boot_type_flag_w
     * @phys 0x318 (rom_match variables.h:10672, KSEG0 0x80000318) holds
     * the detected RAM size used as the KSEG0 arena-top offset:
     * mode_starter_boot_thread_entry computes
     *   dslot_dev_base_w = boot_type_flag_w | 0x80000000
     * and get_dslot_dev_base_offset returns it raw
     * (game_state_and_expansion_pak_reset tests `> 0x400000` for
     * the 8 MiB pak). With the cell zero, dslot starts at 0x80000000 and
     * level_load_buffers_zero_init's `+0x80000000` phys-conversion idiom
     * wraps into 0xFFxxxxxx form, producing the Phase-2b heap-pin crash
     * (gdb_trace.log: dslot=0xffdffd30 at fb_mode_cursor_reserve entry).
     * Seed the no-pak retail value 0x400000 (4 MiB); PC_BOOT_MEMSIZE
     * overrides (e.g. 0x800000 for the expansion pak). This is host boot
     * environment setup (loader/harness layer), not guest logic. */
    {
        uint32_t memsize = 0x400000u;
        const char *ms = getenv("PC_BOOT_MEMSIZE");
        if (ms)
            memsize = (uint32_t)strtoul(ms, NULL, 0);
        else if (cli_ram_mb != 0)
            memsize = (cli_ram_mb == 8) ? 0x800000u : 0x400000u;
        else if (pc_config_get()->ram_mb == 8)
            memsize = 0x800000u; /* [ws5Pack] config tier (env/cli win) */
        *(volatile uint32_t *)(uintptr_t)0x80000318u = memsize;
        if (pc_verbose()) fprintf(stderr, "[boot] seeded boot_type_flag_w @0x80000318 = 0x%08x "
                        "(IPL3 RAM-size cell; EntryPoint skipped on host)\n",
                memsize);
    }
    /* IPL3 TV-type cell (pcPortPhase2d): osTvType @0x80000300
     * (data_symbols.S bind; neighbour of boot_type_flag_w in the IPL3
     * hardware-detect block). This libultra build maps 0=PAL, 1=NTSC,
     * 2=MPAL (matched __osViInit mode selection: 0->PalLan1, 2->
     * MpalLan1, else NtscLan1). tv_boot_flag_latch_apply copies it to
     * disk_complete_flag (0->1, 1->0, 2->2) and eeprom_save_boot_init
     * spins while that flag == 1 holding the "data" mount load; with
     * the cell unseeded (0=PAL) a US retail boot deadlocks there,
     * before any PI DMA beyond the directory chunk. Seed NTSC=1 for
     * the US retail ROM; PC_BOOT_TVTYPE overrides. */
    {
        uint32_t tvtype = 1u;
        const char *tt = getenv("PC_BOOT_TVTYPE");
        if (tt)
            tvtype = (uint32_t)strtoul(tt, NULL, 0);
        *(volatile uint32_t *)(uintptr_t)0x80000300u = tvtype;
        if (pc_verbose()) fprintf(stderr, "[boot] seeded osTvType @0x80000300 = %u "
                        "(IPL3 TV-type cell; 0=PAL 1=NTSC 2=MPAL)\n",
                tvtype);
    }
    {
        pc_savestate_hooks_t sh = {
            boot_state_save,
            boot_state_load,
            boot_get_ram_bytes,
            boot_get_vi_ticks,
            boot_get_elf_sha256,
            boot_post_load_hook,
        };
        pc_savestate_register_hooks(&sh);
    }

#ifdef PC_PORT_INTERACTIVE
    {
        /* [ws5Pack] config tier for env-backed interactive settings:
         * seed only when the env tier is unset (env > config). */
        const pc_config_t *cfg1 = pc_config_get();
        if (!getenv("IJIM_PC_FULLSCREEN") && cfg1->fullscreen)
            setenv("IJIM_PC_FULLSCREEN", "1", 1);
        if (!getenv("IJIM_AUDIO_GAIN") && cfg1->volume != 100) {
            char vb[16];
            snprintf(vb, sizeof(vb), "%d", cfg1->volume);
            setenv("IJIM_AUDIO_GAIN", vb, 1);
        }
        if (!getenv("IJIM_AUDIO_MUTE") && cfg1->mute)
            setenv("IJIM_AUDIO_MUTE", "1", 1);
        const char *ie = getenv("IJIM_PCINTERACTIVE");
        if (ie && ie[0] == '1')
            g_interactive_on = 1;
        if (g_interactive_on) {
            /* Enable EEPROM persistence by default in interactive play (env
             * IJIM_SAVES=0 or IJIM_EEPROM_PATH=off still overrides). */
            pc_persist_set_interactive_default(1);
            const char *turbo = getenv("IJIM_PCINTERACTIVE_TURBO");
            if (!(turbo && turbo[0] == '1'))
                g_realtime_pace = 1; /* wall paces presentation at 60 fields/s */
            if (pc_interactive_init() == 0) {
                fprintf(stderr, "[pc-interactive] init refused; continuing headless (script input still live)\n");
                g_interactive_on = 0;
            }
        }
    }
#endif
    if (pc_gfx_init() != 0) {
        fprintf(stderr, "[boot] gfx init FAILED\n");
        return 1;
    }
    {   /* [ws5Pack] host-window size from config (guest VI untouched). */
        const pc_config_t *cfg2 = pc_config_get();
        int ww = cfg2->width, wh = cfg2->height;
        if ((ww <= 0 || wh <= 0) && cfg2->widescreen) {
            ww = 1280;
            wh = 720;
        }
        if (ww > 0 && wh > 0 &&
            pc_gfx_set_window_size(ww, wh) != 0)
            fprintf(stderr, "[boot] config window size %dx%d not applied "
                            "(no window / stub backend)\n", ww, wh);
        if (cfg2->has_pos == 3) {
            pc_gfx_set_window_pos(cfg2->pos_x, cfg2->pos_y);
        }
        pc_gfx_apply_widescreen_config(cfg2->widescreen);
    }

    /* Initialize virtual discrete-event state & hardware reset registers
     * synchronously BEFORE spawning any guest or poller threads. */
    g_poll_rom = g_rom_file;
    g_virtual_mode = pc_hle_token_enabled() && pc_hle_virtual_inject_enabled();
    g_fiber_mode = g_virtual_mode && pc_hle_fiber_mode_active && pc_hle_fiber_mode_active();
    g_shot_prefix = shot;
    g_next_report_vi = 60;
    clock_gettime(CLOCK_MONOTONIC, &g_boot_wall0);
    if (g_virtual_mode) {
        uint64_t k = pc_hle_ticks_per_field();
        g_next_field_tick = k;
        g_next_pass_tick = k;
        g_ai_due_tick = ~0ull;
        g_sp_due_tick = ~0ull;
        g_si_repost_until = 0;
        g_si_repost_next = ~0ull;
        g_gate_due_tick = 0;
        g_target_vi_fields = frames > 0 ? frames
                           : (seconds > 0 ? (uint64_t)seconds * 60ull : 0ull);
        /* N64 hardware reset state: RSP starts halted (SP_STATUS bit 0 = 1). */
        REG32(SP_STATUS) = 1u;
        fprintf(stderr, "[tick] discrete-event virtual clock ON (DEFAULT; "
                        "ticks/field=%llu target_vi=%llu pace=%s exec=%s)\n",
                (unsigned long long)k, (unsigned long long)g_target_vi_fields,
                g_realtime_pace ? "realtime-60Hz" : "fast-as-possible",
                g_fiber_mode ? "fibers" : "pthreads");
    } else {
        fprintf(stderr, "[tick] legacy wall-clock poller mode (IJIM_VIRTUAL_INJECT=0)\n");
    }

    pthread_t poller;
    pthread_t door_thr;
    int door_thr_on = 0;
    if (door_worker_enabled()) {
        if (pthread_create(&door_thr, NULL, door_thread, NULL) == 0) {
            door_thr_on = 1;
            g_door_thr_on = 1;
        } else
            fprintf(stderr, "[door] worker create FAILED; door submits run inline on poller\n");
    }
    fprintf(stderr, "[door] worker %s\n", door_worker_enabled() ? "ENABLED (IJIM_DOOR_WORKER)" : "DISABLED (inline)");
    if (!g_fiber_mode)
        pthread_create(&poller, NULL, device_poller, NULL);
    {
#ifndef _WIN32
        /* [tick-stage2] SIGUSR1 per-thread bt + SIGUSR2 park dump
         * handlers are always installed (stomp_dump_all_threads
         * tgkills SIGUSR1; unhandled SIGUSR1 would terminate).
         * [pcWinDeploy] WIN32: no signal delivery seam — stubs above. */
        struct sigaction sa;
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = stomp_bt_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;
        sigaction(SIGUSR1, &sa, NULL);
        memset(&sa, 0, sizeof(sa));
        sa.sa_handler = sigusr2_handler;
        sigemptyset(&sa.sa_mask);
        sa.sa_flags = SA_RESTART;
        sigaction(SIGUSR2, &sa, NULL);
#endif
    }
    if (getenv("IJIM_STOMP_SCAN") && getenv("IJIM_STOMP_SCAN")[0] == '1') {
        pthread_t stomp_thr;
        if (pthread_create(&stomp_thr, NULL, stomp_scanner_thread, NULL) == 0)
            pthread_detach(stomp_thr);
        else
            fprintf(stderr, "[stomp] scanner create FAILED\n");
    }

    /* Pre-boot milestone: present one RT64 frame and capture it, so the
     * present+capture pipeline is proven independent of guest progress. */
    if (shot)
        pc_gfx_capture_png(shot, 0);

    if (pc_verbose()) {
        fprintf(stderr, "[boot] entering boot_config_zero_and_aux_pump_spawn (on <2 GiB stack)\n");
    }
    {
        extern int pc_hle_run_on_low_stack(void (*fn)(void)) __attribute__((weak));
        if (pc_hle_run_on_low_stack) {
            if (pc_hle_run_on_low_stack(boot_config_zero_and_aux_pump_spawn) != 0)
                return 1;
        } else {
            boot_config_zero_and_aux_pump_spawn();
        }
    }
    if (pc_verbose()) fprintf(stderr, "[boot] boot_config returned (threads created=%u started=%u)\n",
            pc_hle_threads_created(), pc_hle_threads_started());

    if (g_fiber_mode && pc_hle_fiber_run) {
        pc_hle_fiber_run();
        boot_check_vi_report();
    } else if (g_virtual_mode) {
        /* Virtual-time driver loop: runs at full CPU speed (or 60 Hz with
         * --realtime) until target_vi_fields is reached, reporting at each
         * virtual game-second (every 60 VI fields). Includes a 30s wall
         * no-progress watchdog so a true hang cannot wait forever. */
        uint64_t next_report_vi = 60;
        unsigned last_vi_seen = 0;
        struct timespec last_prog;
        clock_gettime(CLOCK_MONOTONIC, &last_prog);
        while (g_run) {
#ifdef PC_PORT_INTERACTIVE
            if (g_interactive_on &&
                pc_interactive_poll(g_vi_ticks, pc_gfx_submitted_count())) {
                fprintf(stderr, "[pc-interactive] quit requested at vi=%u; stopping driver loop\n",
                        g_vi_ticks);
                g_run = 0;
                break;
            }
#endif
            unsigned cur_vi = g_vi_ticks;
            while (cur_vi >= next_report_vi &&
                   (g_target_vi_fields == 0 || next_report_vi <= g_target_vi_fields)) {
                unsigned s = (unsigned)(next_report_vi / 60u);
                double wall = wall_elapsed_sec();
                printf("[boot] t=%us(virt,wall=%.2fs) threads(created=%u started=%u) pi_dma=%u "
                       "si_unblock=%u ai_kicks=%u ai_posts=%u sp_tasks=%u sp_dma(rd=%u wr=%u refused=%u) gfx_submits=%u vi_ticks=%u vi_posts=%u VI(origin=0x%08x "
                       "width=%u) DPC=[0x%08x,0x%08x) SP_STATUS=0x%08x PI_STATUS=0x%08x\n",
                       s, wall, pc_hle_threads_created(), pc_hle_threads_started(),
                       g_pi_dma, g_si_unblock, g_ai_kicks, g_ai_posts, g_sp_tasks,
                       pc_spdma_rd_count(), pc_spdma_wr_count(), pc_spdma_refused_count(), pc_gfx_submitted_count(),
                       cur_vi, g_vi_posts,
                       REG32(VI_ORIGIN), REG32(VI_WIDTH), REG32(DPC_START),
                       REG32(DPC_END), REG32(SP_STATUS), REG32(PI_STATUS));
                fflush(stdout);
                if (shot)
                    pc_gfx_capture_png(shot, s > 0 ? s - 1 : 0);
                next_report_vi += 60;
            }
            if (g_target_vi_fields > 0 && cur_vi >= g_target_vi_fields)
                break;
            struct timespec now_m;
            clock_gettime(CLOCK_MONOTONIC, &now_m);
            if (cur_vi != last_vi_seen) {
                last_vi_seen = cur_vi;
                last_prog = now_m;
            } else if (now_m.tv_sec - last_prog.tv_sec >= 30) {
                fprintf(stderr, "[boot] WATCHDOG: no VI progress for 30s wall (vi=%u tick=%llu)\n",
                        cur_vi, (unsigned long long)pc_hle_virtual_tick());
                pc_hle_token_dump_census("watchdog-30s");
                break;
            }
            struct timespec ts;
            clock_gettime(CLOCK_REALTIME, &ts);
#ifdef PC_PORT_INTERACTIVE
            ts.tv_nsec += g_interactive_on ? 16000000L : 50000000L; /* 16 ms interactive poll cadence, else legacy 50 ms */
#else
            ts.tv_nsec += 50000000L; /* 50 ms wait (woken immediately by g_prog_cv) */
#endif
            if (ts.tv_nsec >= 1000000000L) {
                ts.tv_sec++;
                ts.tv_nsec -= 1000000000L;
            }
            pthread_mutex_lock(&g_prog_mu);
            if (g_vi_ticks == cur_vi &&
                !(g_target_vi_fields > 0 && g_vi_ticks >= g_target_vi_fields))
                pthread_cond_timedwait(&g_prog_cv, &g_prog_mu, &ts);
            pthread_mutex_unlock(&g_prog_mu);
        }
    } else {
        for (int s = 0; s < seconds; s++) {
#ifdef PC_PORT_INTERACTIVE
            if (g_interactive_on) {
                for (int q = 0; q < 16 && !pc_interactive_poll(g_vi_ticks, pc_gfx_submitted_count()); q++)
                    usleep(62500);
            } else
#endif
            sleep(1);
            printf("[boot] t=%ds threads(created=%u started=%u) pi_dma=%u "
                   "si_unblock=%u ai_kicks=%u ai_posts=%u sp_tasks=%u sp_dma(rd=%u wr=%u refused=%u) gfx_submits=%u vi_ticks=%u vi_posts=%u VI(origin=0x%08x "
                   "width=%u) DPC=[0x%08x,0x%08x) SP_STATUS=0x%08x PI_STATUS=0x%08x\n",
                   s + 1, pc_hle_threads_created(), pc_hle_threads_started(),
                   g_pi_dma, g_si_unblock, g_ai_kicks, g_ai_posts, g_sp_tasks,
                   pc_spdma_rd_count(), pc_spdma_wr_count(), pc_spdma_refused_count(), pc_gfx_submitted_count(),
                   g_vi_ticks, g_vi_posts,
                   REG32(VI_ORIGIN), REG32(VI_WIDTH), REG32(DPC_START),
                   REG32(DPC_END), REG32(SP_STATUS), REG32(PI_STATUS));
            fflush(stdout);
            if (shot)
                pc_gfx_capture_png(shot, s); /* RT64: present+grab; stub: no-op */
        }
    }

    g_run = 0;
    pc_hle_token_shutdown_wake();
    if (door_thr_on) {
        pthread_mutex_lock(&g_door_mu);
        g_door_stop = 1;
        pthread_cond_broadcast(&g_door_cv);
        pthread_mutex_unlock(&g_door_mu);
    }
    if (!g_fiber_mode) {
        pthread_cancel(poller);
        pthread_join(poller, NULL);
    }
    if (door_thr_on)
        pthread_join(door_thr, NULL);
    pc_gfx_shutdown();
#ifdef PC_PORT_INTERACTIVE
    /* [pcInteractive] AFTER pc_gfx_shutdown: reverse order crashes in
     * RT64 Inspector::~Inspector -> ImGui_ImplVulkan_Shutdown (SEGV-BT
     * evidence, PCINTERACTIVE_FINDINGS). Guest/poller already stopped
     * above, so no audio feed can race this. */
    if (g_interactive_on)
        pc_interactive_shutdown();
#endif
    {
        double wall = wall_elapsed_sec();
        double game_s = (double)g_vi_ticks / 60.0;
        double speedup = wall > 0.001 ? (game_s / wall) : 0.0;
        printf("[boot] DONE threads(created=%u started=%u) pi_dma=%u sp_tasks=%u "
               "gfx_submits=%u vi_ticks=%u tick=%llu forced=%u stagnant=%u passes=%u "
               "wall=%.2fs (%.1fx realtime)\n",
               pc_hle_threads_created(), pc_hle_threads_started(), g_pi_dma,
               g_sp_tasks, pc_gfx_submitted_count(), g_vi_ticks,
               (unsigned long long)pc_hle_virtual_tick(),
               g_svc_forced_fields, g_svc_stagnation_fields, g_svc_passes,
               wall, speedup);
    }
    return 0;
}
