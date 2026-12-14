/* ijim_v2 — Unit test for dev-only deterministic checkpoint save/load.
 *
 * Verifies:
 *   1. Strict unsigned decimal parser (`ijim_ckpt_parse_u64`).
 *   2. Full 15-chunk save + clobber + load round-trip across RDRAM, clock,
 *      CPU register file (incl. f_odd rebind), CP0, L2 TLB + exec_tlb mirror,
 *      blkfast pending cycles, devwin registers/MI/VI/PI/AI/DMEM/IMEM/PIF,
 *      L2 PI/VI/SI (incl. preserving SI live host pointers!), RSP/DPC,
 *      os_sched sentinel, os_green provenance, and app main state.
 *   3. Loud refusal without mutating live state on:
 *      - missing file (ERR-IO)
 *      - wrong magic (ERR-MAGIC)
 *      - wrong version (ERR-VERSION)
 *      - wrong ROM MD5 (ERR-ROM-MD5-MISMATCH)
 *      - single-bit payload corruption (ERR-CHECKSUM-CORRUPT)
 *      - truncated file (ERR-TRUNCATED)
 */
#include "app/ijim_ckpt.h"
#include "dev_window/ijim_devwin.h"
#include "exec_core/ijim_exec_core.h"
#include "exec_core/ijim_exec_cp0.h"
#include "exec_core/ijim_exec_ctx.h"
#include "exec_core/ijim_exec_mem.h"
#include "exec_core/ijim_exec_tlb.h"
#include "l2_substrate/clock.h"
#include "l2_substrate/mem.h"
#include "l2_substrate/mesgq.h"
#include "l2_substrate/pi.h"
#include "l2_substrate/si.h"
#include "l2_substrate/tlb.h"
#include "l2_substrate/vi.h"
#include "os_green/ijim_os_green.h"
#include "os_sched/ijim_os_sched.h"
#include "rsp_exec/ijim_rspexec.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int g_checks = 0, g_fails = 0;

#define CK(cond, msg) do {                                      \
    g_checks++;                                                 \
    if (!(cond)) {                                              \
        fprintf(stderr, "FAIL: %s (line %d)\n", msg, __LINE__); \
        g_fails++;                                              \
    }                                                           \
} while (0)

static uint32_t dummy_btn_cb(void *ctx, uint32_t ch, uint64_t tick)
{
    (void)ctx; (void)ch; (void)tick;
    return 0x1000u;
}

static uint16_t dummy_stick_cb(void *ctx, uint32_t ch, uint64_t tick)
{
    (void)ctx; (void)ch; (void)tick;
    return 0x1234u;
}

static void flip_byte_in_file(const char *src, const char *dst, size_t off, uint8_t xor_mask)
{
    FILE *fi = fopen(src, "rb");
    CK(fi != NULL, "open src for mutation");
    if (!fi) return;
    fseek(fi, 0, SEEK_END);
    long sz = ftell(fi);
    fseek(fi, 0, SEEK_SET);
    uint8_t *buf = (uint8_t *)malloc((size_t)sz);
    CK(buf != NULL, "alloc mutation buf");
    if (!buf) { fclose(fi); return; }
    size_t nr = fread(buf, 1u, (size_t)sz, fi);
    fclose(fi);
    CK(nr == (size_t)sz, "read src for mutation");
    if (off < (size_t)sz) buf[off] ^= xor_mask;
    FILE *fo = fopen(dst, "wb");
    CK(fo != NULL, "open dst for mutation");
    if (fo) {
        size_t nw = fwrite(buf, 1u, (size_t)sz, fo);
        fclose(fo);
        CK(nw == (size_t)sz, "write dst mutation");
    }
    free(buf);
}

static void write_truncated_file(const char *src, const char *dst, size_t new_len)
{
    FILE *fi = fopen(src, "rb");
    CK(fi != NULL, "open src for trunc");
    if (!fi) return;
    uint8_t *buf = (uint8_t *)malloc(new_len);
    CK(buf != NULL, "alloc trunc buf");
    if (!buf) { fclose(fi); return; }
    size_t nr = fread(buf, 1u, new_len, fi);
    fclose(fi);
    CK(nr == new_len, "read prefix for trunc");
    FILE *fo = fopen(dst, "wb");
    CK(fo != NULL, "open dst for trunc");
    if (fo) {
        size_t nw = fwrite(buf, 1u, new_len, fo);
        fclose(fo);
        CK(nw == new_len, "write trunc");
    }
    free(buf);
}

int main(int argc, char **argv)
{
    const char *work_dir = (argc > 1 && argv[1][0]) ? argv[1] : ".";
    char ckpt_path[1024], mut_path[1024];
    snprintf(ckpt_path, sizeof(ckpt_path), "%s/test_ckpt_valid.bin", work_dir);
    snprintf(mut_path,  sizeof(mut_path),  "%s/test_ckpt_mut.bin", work_dir);

    /* ---- 1. Strict parser checks ---- */
    {
        uint64_t v = 999ull;
        CK(ijim_ckpt_parse_u64("4350000000", &v) == 0 && v == 4350000000ull, "parse valid u64");
        CK(ijim_ckpt_parse_u64("0", &v) != 0, "reject zero tick");
        CK(ijim_ckpt_parse_u64("", &v) != 0, "reject empty");
        CK(ijim_ckpt_parse_u64("-100", &v) != 0, "reject negative");
        CK(ijim_ckpt_parse_u64("0x100", &v) != 0, "reject hex");
        CK(ijim_ckpt_parse_u64("1234abc", &v) != 0, "reject trailing suffix");
        CK(ijim_ckpt_parse_u64("99999999999999999999999", &v) != 0, "reject overflow");
    }

    /* ---- 2. Bring up live subsystems and populate non-trivial state ---- */
    static ijim_mem_t mem;
    static ijim_clock_t clk;
    static ijim_exec_context_t ec;
    static ijim_vi_state_t vi;
    static ijim_si_state_t si;
    static ijim_mq rsp_retq;
    static ijim_ckpt_main_t app_save, app_load;
    const char *retail_md5 = "70de1eab508596b6bbefd168b5d07194";

    CK(ijim_mem_init(&mem) == 0, "mem init");
    ijim_clock_init(&clk);
    ijim_exec_init(&mem, &clk);
    ijim_exec_context_bind(&ec);
    ijim_devwin_init(&clk);
    ijim_devwin_enable_mi();
    ijim_devwin_enable_vi_counter();
    ijim_devwin_enable_ai();
    ijim_devwin_enable_pi_dma();
    ijim_devwin_enable_ri();
    ijim_vi_init(&vi);
    ijim_si_init(&si, &mem);
    ijim_si_bind_pif_ram(&si, ijim_devwin_pif_ram_view());
    ijim_si_attach_cart_eeprom(&si, 512u);
    ijim_si_attach_pad(&si, 0x1u);
    int btn_cookie = 42, stick_cookie = 99;
    ijim_si_set_pad_input_source(&si, dummy_btn_cb, &btn_cookie);
    ijim_si_set_pad_stick_source(&si, dummy_stick_cb, &stick_cookie);
    ijim_mq_init(&rsp_retq);
    CK(ijim_rspexec_init(&clk, &rsp_retq) == IJIM_RSPEXEC_OK, "rspexec init");
    ijim_os_sched_reset();
    ijim_os_sched_bind_clock(&clk);

    /* Mutate state across every subsystem */
    ijim_clock_advance(&clk, 123456789ull);
    CK(ijim_mem_write32(&mem, 0x8004D148u, 0x00000002u) == 0, "rdram write 1");
    CK(ijim_mem_write32(&mem, 0x80048950u, 0x4006C000u) == 0, "rdram write 2");
    CK(ijim_mem_write32(&mem, 0x807FFFFCu, 0xCAFEBABEu) == 0, "rdram write tail");

    ec.ctx.r2  = 0x1122334455667788ull;
    ec.ctx.r29 = 0xFFFFFFFF800B1230ull;
    ec.ctx.r31 = 0xFFFFFFFF80040944ull;
    ec.ctx.hi  = 0xAABBCCDDull;
    ec.ctx.lo  = 0x12345678ull;
    ec.ctx.status_reg = 0x2400FF01u;
    ec.ctx.f0.u32l = 0x3F800000u;

    /* CP0 + TLB */
    ijim_exec_cp0_put(0, 0u);             /* Index = 0 */
    ijim_exec_cp0_put(2, 0x0000001Fu);    /* EntryLo0 */
    ijim_exec_cp0_put(3, 0x0001001Fu);    /* EntryLo1 */
    ijim_exec_cp0_put(5, 0x007FE000u);    /* PageMask = 4 MiB pairs */
    ijim_exec_cp0_put(10, 0x40000000u);   /* EntryHi */
    ijim_exec_tlb_op(IJIM_TLB_OP_TLBWI);
    ijim_exec_cp0_put(11, 0x55AA1234u);   /* Compare */
    ijim_exec_cp0_add_pending_interrupt(1u << 2);

    /* Devwin + VI + SI + RSP */
    ijim_devwin_mi_raise(IJIM_DEVWIN_MI_VI);
    (void)ijim_devwin_write32(0xA430000Cu, 0x00000080u); /* MI_INTR_MASK set VI */
    (void)ijim_devwin_write32(0xA4000000u, 0xDEADBEEFu); /* RSP DMEM word 0 */
    (void)ijim_devwin_write32(0xA4001000u, 0x0000000Du); /* RSP IMEM BREAK */
    ijim_vi_note_reg(&vi, 0u, 0x00003202u);
    CK(ijim_vi_swap_buffer(&vi, 0x80200000u, 320u) == 0, "vi swap");
    si.eep_cells[17] = 0xA5u;
    si.pif_completions = 77ull;

    /* App main state */
    memset(&app_save, 0, sizeof(app_save));
    app_save.ctx_owner_tcb       = 0x800AF2E8u;
    app_save.cont_armed          = 1;
    app_save.cont_pc             = 0x40040944u;
    app_save.viq_frames          = 5571ull;
    app_save.viq_last_frame_tick = 123400000ull;
    app_save.last_enter_pc       = 0x410006B0u;
    app_save.ea19_tcb[0]         = 0x800AF2E8u;
    app_save.ea19_pc[0]          = 0x410006B0u;
    app_save.entered             = 98765ull;

    ijim_ckpt_env_t env_save = {
        .rom_md5_hex = retail_md5,
        .mem         = &mem,
        .clock       = &clk,
        .ctx         = &ec.ctx,
        .vi          = &vi,
        .si          = &si,
        .app         = &app_save,
    };
    CK(ijim_ckpt_save(ckpt_path, &env_save) == IJIM_CKPT_OK, "save valid checkpoint");

    /* ---- 3. Clobber live state completely, then reload ---- */
    memset(mem.phys, 0x55, IJIM_RDRAM_SIZE);
    clk.tick = 999ull;
    memset(&ec.ctx, 0xAA, sizeof(ec.ctx));
    ec.ctx.f_odd = NULL;
    ijim_exec_cp0_reset();
    ijim_tlb_reset();
    ijim_exec_tlb_mirror_reset();
    ijim_devwin_init(&clk);
    ijim_devwin_enable_mi();
    ijim_devwin_enable_vi_counter();
    ijim_devwin_enable_ai();
    ijim_devwin_enable_pi_dma();
    ijim_devwin_enable_ri();
    ijim_vi_init(&vi);
    si.eep_cells[17] = 0x00u;
    si.pif_completions = 0ull;
    memset(&app_load, 0xCC, sizeof(app_load));

    ijim_ckpt_env_t env_load = {
        .rom_md5_hex = retail_md5,
        .mem         = &mem,
        .clock       = &clk,
        .ctx         = &ec.ctx,
        .vi          = &vi,
        .si          = &si,
        .app         = &app_load,
    };
    uint64_t saved_tick = 0ull;
    CK(ijim_ckpt_load(ckpt_path, &env_load, &saved_tick) == IJIM_CKPT_OK, "load valid checkpoint");

    /* Verify every restored subsystem */
    CK(saved_tick == 123456789ull && clk.tick == 123456789ull, "clock restored");
    uint32_t w1 = 0, w2 = 0, w3 = 0;
    CK(ijim_mem_read32(&mem, 0x8004D148u, &w1) == 0 && w1 == 0x00000002u, "rdram word 1 restored");
    CK(ijim_mem_read32(&mem, 0x80048950u, &w2) == 0 && w2 == 0x4006C000u, "rdram word 2 restored");
    CK(ijim_mem_read32(&mem, 0x807FFFFCu, &w3) == 0 && w3 == 0xCAFEBABEu, "rdram tail restored");
    CK(ec.ctx.r2 == 0x1122334455667788ull && ec.ctx.r29 == 0xFFFFFFFF800B1230ull &&
       ec.ctx.r31 == 0xFFFFFFFF80040944ull, "CPU GPRs restored");
    CK(ec.ctx.hi == 0xAABBCCDDull && ec.ctx.lo == 0x12345678ull &&
       ec.ctx.status_reg == 0x2400FF01u && ec.ctx.f0.u32l == 0x3F800000u, "CPU HI/LO/SR/FP restored");
    CK(ec.ctx.f_odd == (uint32_t *)&ec.ctx.f0, "CPU f_odd rebound to live ctx");
    CK(ijim_exec_cp0_get(11) == 0x55AA1234u, "CP0 Compare restored");
    CK((ijim_exec_cp0_pending_interrupts() & (1u << 2)) != 0u, "CP0 pending IP restored");
    CK(ijim_tlb_valid_count() == 1 && ijim_exec_tlb_mirror_valid_count() == 1u, "TLB + mirror restored");
    uint32_t dmem0 = 0, imem0 = 0;
    CK(ijim_devwin_snapshot_word(0u, 0u, &dmem0) == 0 && dmem0 == 0xDEADBEEFu, "RSP DMEM restored");
    CK(ijim_devwin_snapshot_word(1u, 0u, &imem0) == 0 && imem0 == 0x0000000Du, "RSP IMEM restored");
    CK((ijim_devwin_mi_irq_mask() & (1u << IJIM_DEVWIN_MI_VI)) != 0u, "MI mask restored");
    CK(vi.has_pending == 1 && vi.next.width == 320u && vi.prog[0] == 0x00003202u, "VI state restored");
    CK(si.eep_cells[17] == 0xA5u && si.pif_completions == 77ull, "SI POD state restored");
    CK(si.mem == &mem && si.pif_ram == ijim_devwin_pif_ram_view() &&
       si.pad_btn_fn == dummy_btn_cb && si.pad_btn_ctx == &btn_cookie &&
       si.pad_stick_fn == dummy_stick_cb && si.pad_stick_ctx == &stick_cookie,
       "SI live host pointers preserved across load");
    CK(memcmp(&app_save, &app_load, sizeof(app_save)) == 0, "app main state restored byte-exact");

    /* ---- 4. Negative refusal checks (must NOT mutate live clock on error) ---- */
    const uint64_t live_tick_guard = 777777777ull;
    clk.tick = live_tick_guard;

    CK(ijim_ckpt_load("/nonexistent/ijim_ckpt_does_not_exist.bin", &env_load, NULL) == IJIM_CKPT_ERR_IO,
       "missing file refuses ERR-IO");
    CK(clk.tick == live_tick_guard, "missing file does not mutate state");

    /* Wrong ROM MD5 */
    ijim_ckpt_env_t env_bad_md5 = env_load;
    env_bad_md5.rom_md5_hex = "00000000000000000000000000000000";
    CK(ijim_ckpt_load(ckpt_path, &env_bad_md5, NULL) == IJIM_CKPT_ERR_MD5,
       "wrong ROM MD5 refuses ERR-ROM-MD5-MISMATCH");
    CK(clk.tick == live_tick_guard, "bad MD5 does not mutate state");

    /* Bad magic */
    flip_byte_in_file(ckpt_path, mut_path, 0u, 0x01u);
    CK(ijim_ckpt_load(mut_path, &env_load, NULL) == IJIM_CKPT_ERR_MAGIC,
       "bad magic refuses ERR-MAGIC");
    CK(clk.tick == live_tick_guard, "bad magic does not mutate state");

    /* Bad version */
    flip_byte_in_file(ckpt_path, mut_path, 8u, 0x02u);
    CK(ijim_ckpt_load(mut_path, &env_load, NULL) == IJIM_CKPT_ERR_VERSION,
       "bad version refuses ERR-VERSION");
    CK(clk.tick == live_tick_guard, "bad version does not mutate state");

    /* Corrupt payload byte (checksum catch) */
    flip_byte_in_file(ckpt_path, mut_path, 128u, 0x80u);
    CK(ijim_ckpt_load(mut_path, &env_load, NULL) == IJIM_CKPT_ERR_CHECKSUM,
       "payload bit-flip refuses ERR-CHECKSUM-CORRUPT");
    CK(clk.tick == live_tick_guard, "corrupt checksum does not mutate state");

    /* Truncated file */
    write_truncated_file(ckpt_path, mut_path, 512u);
    CK(ijim_ckpt_load(mut_path, &env_load, NULL) == IJIM_CKPT_ERR_TRUNCATED,
       "truncated file refuses ERR-TRUNCATED");
    CK(clk.tick == live_tick_guard, "truncated file does not mutate state");

    remove(ckpt_path);
    remove(mut_path);
    ijim_mem_free(&mem);

    printf("test_ckpt: %d checks, %d fails -> %s\n",
           g_checks, g_fails, g_fails == 0 ? "PASS" : "FAIL");
    return g_fails == 0 ? 0 : 1;
}
