/* ijim_v2 — L2 OS_GREEN implementation (lane schedRedispS3). [srd]
 * Pure mechanism: identity-keyed suspended-ucontext table + register-file
 * copies. See ijim_os_green.h for the model and declared divergences.
 */
#if defined(__linux__) && !defined(ANDROID)
#define IJIM_GREEN_HAVE_UC 1
#endif
/* [winBringupWIN573] The GSW hand-rolled x86-64 continuation path is OS-neutral
 * apart from ABI argument registers (register twins below). Enable the module
 * natively under mingw-w64: HAVE_UC stays false there, every ucontext branch
 * remains linux-only, and only the GSW branch compiles. Linux evaluation of
 * this block is unchanged (MODULE==HAVE_UC there). */
#if defined(IJIM_GREEN_HAVE_UC) || (defined(_WIN32) && defined(__x86_64__))
#define IJIM_GREEN_MODULE 1
#endif

#ifdef IJIM_GREEN_MODULE
#if defined(IJIM_GREEN_HAVE_UC) && !defined(_GNU_SOURCE)
#define _GNU_SOURCE
#endif
#include "os_green/ijim_os_green.h"

#include "exec_core/ijim_exec_ctx.h"
#include "exec_core/ijim_exec_core.h"   /* [tj16] tramp capture/restore        */
#include "exec_core/ijim_exec_funcs.h"  /* ijim_resume_target                  */
#include "l2_substrate/mem.h"           /* [gd321] ijim_ptr_normalize          */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef __linux__
#include <sys/mman.h>
#else
#include <windows.h>                    /* [winBringupWIN573] VirtualAlloc     */
#endif
#ifdef IJIM_GREEN_HAVE_UC
#include <ucontext.h>
#endif

#define GREEN_MAX_SLOTS 96u   /* eretResumeS11 [ers] 8->32; contUnmappedS17
                               * [cu17] 32->96: MEASURED exhaustion receipt
                               * (all 32 slots resident + rc=-1 at cont-entry
                               * once the proactive anchor sweep let boot pass
                               * every $ra-continuation wall and keep >32 guest
                               * OSThread identities live across RFE retire/reuse
                               * cycles by tick 9893). Host-side ucontext slot
                               * TABLE capacity only — stacks are MAP_NORESERVE
                               * virtual reservations; zero guest-visible state,
                               * zero selection-authority change (mirrors the
                               * [ers] 8->32 precedent law verbatim; the [ers]
                               * note stands: keyed reuse at ENDED/EMPTY, rows
                               * never freed, all MECHANISM capacity only). */
#define GREEN_STACK_SZ  (16u << 20)   /* MAP_NORESERVE; pages arrive on demand */

enum { ST_EMPTY = 0, ST_RUNNING, ST_FROZEN, ST_ENDED };

typedef struct {
    uint32_t key;                    /* OSThread block VA                      */
    int      state;
#ifdef IJIM_GREEN_HAVE_UC
    ucontext_t uc;
#endif
    void     *stack;
    recomp_context saved;            /* captured machine register file         */
    uint64_t saved_gen;              /* [gd321 LAW-GB] restore-generation at
                                      * capture time (stamps which guest-visible
                                      * full-file era the snapshot carries)     */
    uint32_t *fodd;                  /* shared global f_odd backing store ptr  */
    void     *tramp_cookie;          /* [tj16] active tail-transfer driver     */
    uint32_t  saved_resume_target;   /* preserve ijim_resume_target across freeze */
    /* [speedF BEGIN] fresh-entry context TEMPLATE (host mechanism only).
     * The row's fabricated entry context depends ONLY on (row index, stack),
     * both immutable for the row's lifetime (rows are never freed; tramp()
     * re-reads the g_entry_fn/g_machine globals per run, never captures them).
     * A freshly getcontext()+makecontext()-built uc is therefore byte-identical
     * material for every future rebuild of THIS row, so one snapshot replaces
     * N rebuilds: reuse restores s->uc from uc_tpl instead of paying another
     * syscall-bearing getcontext(). Zero guest-visible state, zero scheduling
     * ORDER change (same slots, same swap sequence); no real signal handlers
     * exist anywhere in src (verified rg-clean), so the first-captured
     * uc_sigmask equals every later caller mask by construction. Proof legs:
     * docs/speedF_status.md. [speedF END]
     * [speedDeepAG226] Under IJIM_GREEN_HAVE_GSW (x86-64) the ucontext pair
     * is superseded by the mask-free gsw frame (see gsw machinery below):
     * s->uc/uc_tpl stay declared but UNUSED on that path; they remain the
     * live mechanism on every other architecture. */
#ifdef IJIM_GREEN_HAVE_UC
    ucontext_t uc_tpl;
#endif
    unsigned   tpl_ready;
    /* [speedDeepAG226] mask-free green-switch control frame (x86-64 only):
     * the single saved rsp whose frame carries rbx/rbp/r12-r15 + resume-rip. */
    void      *gsw_rsp;
#ifdef _WIN32
    /* [winBringupWIN573] OS fiber handle for this row's current entry.
     * Original law ([winBringupWIN573]): DeleteFiber+CreateFiberEx per ENTER.
     * [winFiberChurnWFIB578] POOLED REFIRE law: the image created for a row is
     * kept SUSPENDED at green_fiber_cb's boundary SwitchToFiber when its body
     * RETURNED (fiber_parked=1) and REFIRED (flagged + switched back in) by the
     * next fresh ENTER of THIS ROW, instead of create/delete churn. Priced on
     * host: shipped cycle 57.5 us x ~4e6 rp2-scale ENTERs ~= 230 s vs pooled
     * refire 0.18 us. [winEscapeClassWESC580] fiber_parked gains a second
     * origin: an escaping body may SELF-UNWIND to the loop pad (in-fiber raw
     * install, see ijim_green_try_selfunwind) and park here too, so ERET-class
     * retires flow through the same door. Only genuinely orphaned images (the
     * frozen-suspend sweep and the LEAK-defer corner) still retire via
     * delete-and-recreate — a parked image is never live guest state. */
    void      *fiber;
    unsigned   fiber_parked;   /* 1 == suspended at cb boundary, refirable    */
    unsigned   fiber_refire;   /* driver -> parked fiber: run one more body    */
    /* [winEscapeClassWESC580] WE-A census attribution ONLY (host mechanism,
     * guest-blind, sentinel-gated reads): WHY did THIS row's previous image die?
     * 0 = no prior image (first use), 1 = deleted in abandon() (the escape-
     * class mid-body retire WFIB578 §F1 priced), 2 = deleted by the prepare
     * stale-sweep (frozen/leak-corner adoption). Consumed+reset at each
     * CreateFiberEx door so every create is bucketed to exactly one cause.
     * Never read by any decision path: pure observation ([wesc] stderr row). */
    unsigned   last_death;
    /* [winEscapeClassWESC580] IN-FIBER SELF-UNWIND landing pad. Captured by
     * green_fiber_cb INSIDE its own fiber immediately before each body entry;
     * an escaping body may raw-longjmp HERE (own-fiber register install, the
     * exact mechanism law 4 permits) and retract the image to the boundary
     * switch clean point instead of dying mid-body. fiber_pad_armed brackets
     * the window in which a live body could perform such an unwind. Host
     * mechanism only; bytes 0..255 use the ratified [div575] twin layout
     * (byte 80 cookie stays NULL: raw twins never stamp/read it). */
    unsigned   fiber_pad_armed;
    unsigned char fiber_pad[256] __attribute__((aligned(16)));
#endif
} green_slot_t;

/* GSW capability gate (see the mechanism block below): x86-64 only. */
#if defined(__x86_64__)
#define IJIM_GREEN_HAVE_GSW 1
#endif
/* [winBringupWIN573] Windows uses the OS-native fiber mechanism instead of
 * the hand-rolled GSW assembly: fabricated frames have no Win64 .pdata/.xdata
 * unwind info, so any exception raised while a tree runs cannot be dispatched
 * (observed as an un-walkable STATUS_UNWIND cascade). Fibers carry full OS
 * context + unwind integration; every other law (fresh-entry rebuild,
 * frozen-slot resume, abandon-discard) maps one-to-one. */
#ifdef _WIN32
#define IJIM_GREEN_USE_FIBER 1
#endif

/* [winBringupWIN573] env-gated (_WIN32 only) crash-localization breadcrumbs
 * around every hand-rolled context switch. Zero expansion on Linux. */
#ifdef _WIN32
#define GDBG(...) do {                                            \
        static int gd_ = -1;                                      \
        if (gd_ < 0) gd_ = getenv("IJIM_WIN_GDBG") ? 1 : 0;       \
        if (gd_) fprintf(stderr, __VA_ARGS__);                    \
    } while (0)

/* [winBringupWIN573] RAW setjmp/longjmp — THE Windows escape law, defined
 * EXACTLY ONCE here so every TU's macro-expanded calls resolve against one
 * archive member at final link. UCRT/mingw longjmp performs an OS stack
 * unwind which cannot cross fiber stacks; these twins install registers and
 * go, matching the Linux semantics the substrate's escape seams assume.
 * [winDivForkDIV575] CURE — the saved set must be the COMPLETE Microsoft x64
 * nonvolatile set, not the SysV one. Win64 designates RBX, RBP, RDI, RSI and
 * R12-R15 as callee-saved AND XMM6-XMM15 as nonvolatile FP state; glibc's SysV
 * set is only {RBX,RBP,R12-R15}, which is what WIN573's first twin copied from
 * the Linux GSW law. With RSI/RDI unsaved, ANY live local that mingw-gcc homes
 * in them across a green slice came back holding the FIBER/run() side of the
 * seam after an escape longjmp: measured witness = the step driver printing
 * GREEN-ERET-HANDOFF tcb=<host address fragment> instead of its own guest TCB
 * at tick 9,385,565 while every neighbouring row was byte-equal to Linux.
 * Layout (byte offsets inside jmp_buf; sizeof(jmp_buf)=256, align 16 under
 * mingw-w64 UCRT — asserted below):
 *    0 rbx   8 rbp  16 r12  24 r13  32 r14  40 r15
 *   48 rsp(resume slot basis)  56 return rip
 *   64 rsi  72 rdi                       <- [div575] added
 *   80 owning-fiber cookie (stamped by winport.h ijim_win_setjmp)
 *   96..240 xmm6..xmm15                  <- [div575] added (movups: no
 *                                          alignment assumption beyond base)
 * No signal-mask save (zero dispositions ratified). MXCSR/x87 control stay
 * UNSAVED deliberately: Win64 does not classify them as state a caller may
 * assume unchanged across an opaque call, and no src/** author writes either
 * (rg-clean), so they are process-wide constants here.                    */
#ifdef _WIN32
_Static_assert(sizeof(jmp_buf) >= 256, "mingw jmp_buf too small for div575 layout");
#endif
__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl ijim_raw_setjmp_fn\n"
    "ijim_raw_setjmp_fn:\n"
    "movq %rbx, 0(%rcx)\n"
    "movq %rbp, 8(%rcx)\n"
    "movq %r12, 16(%rcx)\n"
    "movq %r13, 24(%rcx)\n"
    "movq %r14, 32(%rcx)\n"
    "movq %r15, 40(%rcx)\n"
    "movq %rsp, 48(%rcx)\n"
    "movq (%rsp), %rax\n"
    "movq %rax, 56(%rcx)\n"
    "movq %rsi, 64(%rcx)\n"      /* [winDivForkDIV575] Win64 nonvolatile      */
    "movq %rdi, 72(%rcx)\n"      /* [winDivForkDIV575] Win64 nonvolatile      */
    "movups %xmm6, 96(%rcx)\n"   /* [winDivForkDIV575] Win64 nonvolatile FP   */
    "movups %xmm7, 112(%rcx)\n"
    "movups %xmm8, 128(%rcx)\n"
    "movups %xmm9, 144(%rcx)\n"
    "movups %xmm10, 160(%rcx)\n"
    "movups %xmm11, 176(%rcx)\n"
    "movups %xmm12, 192(%rcx)\n"
    "movups %xmm13, 208(%rcx)\n"
    "movups %xmm14, 224(%rcx)\n"
    "movups %xmm15, 240(%rcx)\n"
    "xorl %eax, %eax\n"
    "retq\n"
);
__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl ijim_raw_longjmp_fn\n"
    "ijim_raw_longjmp_fn:\n"
    "testl %edx, %edx\n"
    "jne 1f\n"
    "movl $1, %edx\n"
    "1:\n"
    "movq 48(%rcx), %rsp\n"
    "movq 56(%rcx), %rax\n"
    "movq %rax, (%rsp)\n"
    "movq  0(%rcx), %rbx\n"
    "movq  8(%rcx), %rbp\n"
    "movq 16(%rcx), %r12\n"
    "movq 24(%rcx), %r13\n"
    "movq 32(%rcx), %r14\n"
    "movq 40(%rcx), %r15\n"
    "movq 64(%rcx), %rsi\n"      /* [winDivForkDIV575] Win64 nonvolatile      */
    "movq 72(%rcx), %rdi\n"      /* [winDivForkDIV575] Win64 nonvolatile      */
    "movups 96(%rcx), %xmm6\n"   /* [winDivForkDIV575] Win64 nonvolatile FP   */
    "movups 112(%rcx), %xmm7\n"
    "movups 128(%rcx), %xmm8\n"
    "movups 144(%rcx), %xmm9\n"
    "movups 160(%rcx), %xmm10\n"
    "movups 176(%rcx), %xmm11\n"
    "movups 192(%rcx), %xmm12\n"
    "movups 208(%rcx), %xmm13\n"
    "movups 224(%rcx), %xmm14\n"
    "movups 240(%rcx), %xmm15\n"
    "movl %edx, %eax\n"
    "retq\n"
);
#else
#define GDBG(...) ((void)0)
#endif

/* [winBringupWIN573] longjmp law witness: UCRT longjmp performs an OS stack
 * unwind (_CallSettingFrame), unlike Linux raw longjmp. Log every escape arm
 * crossing this seam so fiber-boundary behavior is directly observable. */
#ifdef IJIM_GREEN_USE_FIBER
#define GFDBG(...) GDBG(__VA_ARGS__)
#else
#define GFDBG(...) ((void)0)
#endif

static green_slot_t g_slot[GREEN_MAX_SLOTS];
static unsigned     g_n_keys;        /* insertion order count (never shrinks)  */
static green_slot_t *g_cur;          /* slot whose tree is executing NOW       */
#ifndef IJIM_GREEN_HAVE_GSW
static ucontext_t   g_drv_uc;        /* freeze returns here (ucontext path)    */
#endif
static int          g_last_outcome;
static uint32_t     g_exit_ra;
static uint8_t     *g_rdram_arg;
static ijim_green_fn_t g_entry_fn;
static recomp_context *g_machine;    /* THE live file every body points at     */

/* ===== [greenRegfileGD321] GUEST-RESTORE PROVENANCE LEDGER ==================
 * Law statement lives in ijim_os_green.h (LAW-GD-A..D) and is unit-tested by
 * tests/os_green/test_os_green_prov.c. Host-side bookkeeping ONLY: reads the
 * shared register file at two sanctioned moments (restore completion note,
 * resume decision); writes NOTHING to guest memory, T_CONTEXT slots, queues,
 * or scheduler selection. Freshness currency = a monotonic GENERATION counter
 * over guest-visible full-register-file restore events (the mtc0-EPC tap is
 * installed unconditionally by the app composition root, zero env knobs).   */
typedef struct {
    uint32_t owner_key;      /* canonicalized OSThread VA whose restore armed  */
    uint64_t gen;            /* generation this claim carries                  */
    unsigned armed;          /* LAW-GD-D consume-once flag                     */
    gpr      img[32];        /* non-scratch witness image at note time         */
    uint64_t hi_v, lo_v;     /* hi/lo witness legs                             */
    uint32_t sr_diag;        /* status_reg DIAGNOSTIC copy (never a veto leg)   */
} green_provenance_t;
static green_provenance_t g_prov;
static uint64_t g_rst_gen;             /* accepted LAW-GD-A event count        */
static uint64_t g_stale_skips, g_transplants;

void ijim_os_green_note_guest_restore(uint32_t owner_tcb,
                                      const recomp_context *machine)
{
    if (!owner_tcb || !machine) {       /* unattributable -> fail-conservative  */
        g_prov.armed = 0u;
        return;
    }
    uint32_t key = ijim_ptr_normalize(owner_tcb);
    g_prov.owner_key = key;
    g_prov.gen = ++g_rst_gen;           /* LAW-GD-A generation bump             */
    /* [perfRealtime] Only copy the 256-byte GPR snapshot when owner_tcb has a
     * frozen green-thread slot that could actually consume it on RESUME;
     * otherwise fresh ENTER clears g_prov.armed before any read. */
    if (__builtin_expect(ijim_os_green_has_frozen(key), 0)) {
        memcpy(g_prov.img, &machine->r0, sizeof g_prov.img);
        g_prov.hi_v = machine->hi;
        g_prov.lo_v = machine->lo;
        g_prov.sr_diag = machine->status_reg;
    }
    g_prov.armed = 1u;
}

void ijim_os_green_invalidate_file_provenance(void) { g_prov.armed = 0u; }

static void (*g_dec_obs)(const green_prov_decision_t *d);
void ijim_os_green_set_decision_observer(void (*obs)(const green_prov_decision_t *))
{ g_dec_obs = obs; }

uint64_t ijim_os_green_restore_events(void)   { return g_rst_gen;    }
unsigned ijim_os_green_provenance_armed(void) { return g_prov.armed; }
uint64_t ijim_os_green_stale_skips(void)      { return g_stale_skips; }
uint64_t ijim_os_green_transplants(void)      { return g_transplants; }

/* ===================== [speedDeepAG226] GSW: mask-free switch ==============
 * x86-64 only. WHY: strace census at this era measures 1,500,010 rt_sigprocmask
 * syscalls per 1M-step leg — pure glibc getcontext/swapcontext/setcontext mask
 * bookkeeping (153 ns each on this box, ~14% of wall) with ZERO semantic value:
 * src/ authors no signal handlers and no sigprocmask of its own (rg-verified;
 * every rt_sigprocmask in the leg is libc's internal mask save/restore), so the
 * "saved" mask of every context equals the process mask by construction.
 * GSW therefore switches contexts as a bare callee-saved frame exchange:
 *   save {rbx,rbp,r12,r13,r14,r15,rsp,ret-rip} -> outgoing; restore incoming.
 * That is EXACTLY the set SysV C code may hold live C locals across an opaque
 * call (freeze happens deep inside an interpreter body whose live xmm values
 * are, per ABI, spilled by the CALL itself onto the green thread's own stack —
 * which is preserved in place); glibc's swapcontext saves no more. FP: the
 * source tree carries no fesetenv/fldcw/_mm_setcsr writer (rg-verified), so host MXCSR/x87
 * control is a process-wide constant and per-context FP-register preservation
 * is not load-bearing; every guest-visible FP datum crosses slices through the
 * recomp_context register file copied at freeze/run (memcpy above), and the
 * [tj16] tail-transfer longjmp path saves/restores FP state itself in its
 * jmp_buf, exactly as before. Scheduling order, slot table, tramp sequence,
 * tail-transfer suspend/resume bind points and every counter are UNTOUCHED:
 * this is the same swap sequence with the mask syscalls deleted.
 * Fresh-entry frames are re-fabricated per entry (8 stores at the immutable
 * stack top, overwriting the dead previous body's frame region exactly like
 * makecontext did); first entry lands in gsw_boot with rbx preloaded with the
 * row pointer. Inertness proof legs (era-#8 bank pair, BOTH tiers EXACT):
 * docs/speedDeepAG_status.md. ============================================= */
#ifdef IJIM_GREEN_HAVE_GSW

/* PE-COFF gas rejects .type/.size outside .def/.endef; splice them out for
 * _WIN32 builds only ([winBringupWIN573]); ELF text unchanged byte-for-byte. */
#ifdef _WIN32
#define GREEN_ASM_TYPE(fn) ""
#define GREEN_ASM_SIZE(fn) ""
#else
#define GREEN_ASM_TYPE(fn) ".type " #fn ",@function\n"
#define GREEN_ASM_SIZE(fn) ".size " #fn ", .-" #fn "\n"
#endif

static void *g_drv_rsp;              /* driver-side GSW frame                  */

__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl gsw_swch\n"      /* [ltoUnblockPI349] PI2: cross-ltrans visibility for an
                              * asm-DEFINED symbol consumed by C (local label binding
                              * is invisible to ELF linking if partitions split).     */
    GREEN_ASM_TYPE(gsw_swch)
    "gsw_swch:\n"
    ".cfi_startproc\n"
    "pushq %rbx\n .cfi_adjust_cfa_offset 8\n .cfi_offset rbx, -8\n"
    "pushq %rbp\n .cfi_adjust_cfa_offset 8\n .cfi_offset rbp, -16\n"
    "pushq %r12\n .cfi_adjust_cfa_offset 8\n .cfi_offset r12, -24\n"
    "pushq %r13\n .cfi_adjust_cfa_offset 8\n .cfi_offset r13, -32\n"
    "pushq %r14\n .cfi_adjust_cfa_offset 8\n .cfi_offset r14, -40\n"
    "pushq %r15\n .cfi_adjust_cfa_offset 8\n .cfi_offset r15, -48\n"
#if defined(_WIN32)
    /* Microsoft x64: out_rsp_slot arrives in RCX, in_rsp_slot in RDX. */
    "movq %rsp, (%rcx)\n"
    "movq (%rdx), %rsp\n"
#else
    "movq %rsp, (%rdi)\n"
    "movq (%rsi), %rsp\n"
#endif
    "popq %r15\n .cfi_adjust_cfa_offset -8\n"
    "popq %r14\n .cfi_adjust_cfa_offset -8\n"
    "popq %r13\n .cfi_adjust_cfa_offset -8\n"
    "popq %r12\n .cfi_adjust_cfa_offset -8\n"
    "popq %rbp\n .cfi_adjust_cfa_offset -8\n"
    "popq %rbx\n .cfi_adjust_cfa_offset -8\n"
    "retq\n"
    ".cfi_endproc\n"
    GREEN_ASM_SIZE(gsw_swch)
);
extern void gsw_swch(void *out_rsp_slot, void *in_rsp_slot)
    __attribute__((noinline));

#ifdef IJIM_GREEN_USE_FIBER
/* [winBringupWIN573] Driver side becomes a fiber once (ConvertThreadToFiber);
 * trees run as per-entry CreateFiberEx fibers executing the SAME body law as
 * tramp()/ijim_green_gsw_body(): enter globals, record exit $ra, publish
 * outcome, hand back to the driver. An escape longjmp out of g_entry_fn skips
 * the hand-back exactly like it does on the GSW twin; abandon()/fresh-entry
 * then retire the stale handle (never while current — see GetCurrentFiber). */
static void *g_drv_fiber;          /* ConvertThreadToFiber(NULL) cookie       */

/* [winBringupWIN573] Ungated liveness markers (bisect the stderr-silence):
 * fires once from module link-time and per fiber-enter (first 8). */
__attribute__((constructor(103))) static void gdbg_build_mark(void)
{
    fprintf(stderr, "[gdbg] BUILD-MARK os-green sjlj-fiber-8\n");
    fflush(stderr);
}
static int g_enter_marks = 0;

/* [winBringupWIN573] Raw milestone writer: bypasses CRT stdio locks/state so
 * breadcrumbs survive even if those locks are damaged across a fiber jump. */
#include <string.h>
void ijim_wf_stderr(const char *s)
{
    DWORD n;
    WriteFile(GetStdHandle(STD_ERROR_HANDLE), s, (DWORD)strlen(s), &n, NULL);
}

/* [winBringupWIN573] Per-slice milestone spam rides the same IJIM_WIN_GDBG
 * sentinel as GDBG; error/anomaly markers stay ungated. */
static int win_gdbg(void)
{
    static int v = -1;
    if (v < 0) v = getenv("IJIM_WIN_GDBG") ? 1 : 0;
    return v;
}
#define WFM(s) do { if (win_gdbg()) ijim_wf_stderr(s); } while (0)

/* [winFiberChurnWFIB578] Sentinel IJIM_WFIB_CENSUS (_DBG idiom): mechanism-
 * call census of the fiber law itself, STDERR ONLY ([fre] stdout purity law:
 * XNORM untouched), dumped once at exit. Zero expansion when disarmed beyond
 * one cached-getenv branch per counted event. Purpose: price create/delete/
 * switch/refire counts of any Windows leg against the microbench unit costs
 * (winport-home wfib578 fiber microbench) w/o re-instrumenting per lane. */
static uint64_t g_wfib_n_create, g_wfib_n_delete, g_wfib_n_switchin,
                g_wfib_n_freeze, g_wfib_n_refire_pool, g_wfib_n_park;
static void wfib_census_dump(void)
{
    fprintf(stderr, "[wfib] CENSUS create=%llu delete=%llu switchin=%llu "
                    "freeze=%llu pool_refire=%llu park=%llu\n",
            (unsigned long long)g_wfib_n_create,
            (unsigned long long)g_wfib_n_delete,
            (unsigned long long)g_wfib_n_switchin,
            (unsigned long long)g_wfib_n_freeze,
            (unsigned long long)g_wfib_n_refire_pool,
            (unsigned long long)g_wfib_n_park);
    fflush(stderr);
}
static int wfib_census_on(void)
{
    static int v = -1;
    if (v < 0) {
        v = getenv("IJIM_WFIB_CENSUS") ? 1 : 0;
        if (v) atexit(wfib_census_dump);      /* armed legs only               */
    }
    return v;
}
#define WFIB_CNT(x) do { if (wfib_census_on()) g_wfib_##x++; } while (0)

/* [winEscapeClassWESC580] Sentinel IJIM_WESC_CENSUS (_DBG idiom, STDERR ONLY,
 * atexit dump, cached-getenv zero-cost when off): PATH-TAGGED companion census
 * that adjudicates WHICH code path performs each NT fiber create/delete. The
 * aggregate WFIB counters above cannot separate the escape-class churn (WFIB578
 * §F1 attributed ALL post-cure creates to ERET-retired mid-body images without
 * site-level attribution); these counters price or contradict that attribution
 * independently per leg. Guest-blind counters, never a decision input. */
static uint64_t g_wesc_n_escfire, g_wesc_n_del_abandon, g_wesc_n_del_sweep,
                g_wesc_n_create_first, g_wesc_n_create_after_escdeath,
                g_wesc_n_create_after_other, g_wesc_n_parkkeep,
                g_wesc_n_selfunwind;
static void wesc_census_dump(void)
{
    fprintf(stderr, "[wesc] CENSUS escfire=%llu del_abandon=%llu "
                    "del_sweep=%llu create_first=%llu create_after_escdeath=%llu "
                    "create_after_other=%llu parkkeep=%llu selfunwind=%llu\n",
            (unsigned long long)g_wesc_n_escfire,
            (unsigned long long)g_wesc_n_del_abandon,
            (unsigned long long)g_wesc_n_del_sweep,
            (unsigned long long)g_wesc_n_create_first,
            (unsigned long long)g_wesc_n_create_after_escdeath,
            (unsigned long long)g_wesc_n_create_after_other,
            (unsigned long long)g_wesc_n_parkkeep,
            (unsigned long long)g_wesc_n_selfunwind);
    fflush(stderr);
}
static int wesc_census_on(void)
{
    static int v = -1;
    if (v < 0) {
        v = getenv("IJIM_WESC_CENSUS") ? 1 : 0;
        if (v) atexit(wesc_census_dump);      /* armed legs only               */
    }
    return v;
}
#define WESC_CNT(x) do { if (wesc_census_on()) g_wesc_##x++; } while (0)

/* [winBringupWIN573] Vectored crash reporter (first-chance), EXACTLY ONE
 * instance for the whole process (moved out of force-included winport.h
 * where per-TU copies registered hundreds of handlers and multiplied every
 * forensic record). Observe-only: always CONTINUE_SEARCH. Logs module name +
 * module-relative RIP (symbolizable against system-PDB-less export tables)
 * and AV {op,target}. */
static LONG CALLBACK ijim_win_veh(struct _EXCEPTION_POINTERS *ep)
{
    DWORD c = (DWORD)ep->ExceptionRecord->ExceptionCode;
    int interesting = ((c & 0xF0000000u) == 0xC0000000u) ||
                      c == 0x80000001u || c == 0x80000002u || c == 0x80000003u;
    static int veh_budget = 40;                    /* storm cap keeps log fit */
    if (interesting && c != 0xE06D7363u && veh_budget-- > 0) {
        /* [winStdioFlushWP577] THE crash-tail guarantee under the new buffered
         * default: deliver every witness byte emitted BEFORE this fault to
         * the capture file before we print anything ourselves. Buffered-stdio
         * forensics then hold by construction on the hard-fault path exactly
         * as the orderly paths already self-flush (tick_cap_stop / named
         * refusals / death_ledger_flush / exit()-drain). Residual race kept
         * honest: a fault INSIDE printf's own buffer-copy while this thread
         * holds the FILE lock would deadlock this fflush — the window existed
         * identically under legacy per-write unbuffering (write happens under
         * the same lock), so this adds no new failure mode; green threads are
         * cooperative fibers on ONE OS thread, so no cross-thread holder. */
        fflush(stdout);
        HMODULE hm = NULL; char mbuf[260]; mbuf[0] = 0;
        if (GetModuleHandleExA(
                GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS |
                GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                (LPCSTR)ep->ExceptionRecord->ExceptionAddress, &hm) && hm)
            GetModuleFileNameA(hm, mbuf, sizeof(mbuf) - 1);
        fprintf(stderr, "[winport-crash] FIRST_CHANCE code=0x%08X addr=%p"
                        " rip-module=%s mod_off=+0x%llX\n",
                (unsigned)c, ep->ExceptionRecord->ExceptionAddress,
                mbuf[0] ? mbuf : "?",
                (unsigned long long)((uintptr_t)ep->ExceptionRecord->ExceptionAddress
                                     - (uintptr_t)hm));
        if (c == 0xC0000005u || c == 0xC0000006u)   /* AV / IN_PAGE_ERROR    */
            fprintf(stderr, "[winport-crash]   ACCESS op=%llu target=0x%llX\n",
                    (unsigned long long)ep->ExceptionRecord->ExceptionInformation[0],
                    (unsigned long long)(uintptr_t)ep->ExceptionRecord->ExceptionInformation[1]);
#if defined(__x86_64__)
        fprintf(stderr, "[winport-crash] rip=%p rsp=%p rbx=%p rbp=%p "
                        "r12=%p rsi=%p rdi=%p\n",
                (void *)(uintptr_t)ep->ContextRecord->Rip,
                (void *)(uintptr_t)ep->ContextRecord->Rsp,
                (void *)(uintptr_t)ep->ContextRecord->Rbx,
                (void *)(uintptr_t)ep->ContextRecord->Rbp,
                (void *)(uintptr_t)ep->ContextRecord->R12,
                (void *)(uintptr_t)ep->ContextRecord->Rsi,
                (void *)(uintptr_t)ep->ContextRecord->Rdi);
#endif
        fflush(stderr);
    }
    return EXCEPTION_CONTINUE_SEARCH;   /* observe-only, never intercepts */
}

__attribute__((constructor(102))) static void ijim_win_install_veh(void)
{
    AddVectoredExceptionHandler(1UL, (PVECTORED_EXCEPTION_HANDLER)ijim_win_veh);
}

/* [winBringupWIN573] Cross-fiber escape handoff (see winport.h law): the
 * escaping body stashes its target here, then SwitchToFiber(owner); run()'s
 * post-switch hook fires the raw register install ON THE OWNER STACK. */
static void   *g_esc_buf;
static unsigned long g_esc_val;
static int     g_esc_armed;
int            ijim_esc_marks = 12;              /* escape telemetry budget  */
void *ijim_green_current_driver(void) { return g_drv_fiber; }
void ijim_green_defer_escape(void *b, unsigned long v)
{
    WESC_CNT(n_escfire);   /* [wesc580] one call == ONE cross-fiber escape     */
    g_esc_buf = b; g_esc_val = v; g_esc_armed = 1;
}

/* [winEscapeClassWESC580] THE ESCAPE-CLASS CURE — in-fiber self-unwind.
 * Called by winport.h's cross-fiber longjmp wrapper AFTER stashing {buf,val},
 * while control is STILL INSIDE the escaping green body. If (and only if) this
 * is a green-body slice whose row has an armed loop pad and whose intended
 * landing owner is the driver fiber, we raw-longjmp to green_fiber_cb's own
 * landing pad: one same-context register install reaps every intermediate
 * frame exactly as Linux's escape longjmp always has, and the image parks at
 * its boundary switch instead of dying mid-body. WFIB578's ratified parked-
 * refire door then recycles it at the row's next ENTER — removing the NT
 * Delete+Create pair priced at 57.5 us x ~2e6 rp2-scale escapes ~= 115 s.
 * LAW-4 COMPLIANCE: the install happens HERE, inside the OWNING fiber, on its
 * OWN stack, while ntdll's per-fiber TEB StackBase/Limit bookkeeping already
 * belongs to this context — the exact mechanism class WIN573/DIV575 ratified
 * (the run() hook is the same twin firing on the driver's own stack). Nothing
 * here reads or writes any FIBER object's saved context or any TEB field from
 * OUTSIDE; out-of-fiber installs remain illegal and unused. Frames above the
 * pad become unreachable-but-mapped residue: master's BAD-RESUME park law had
 * ALREADY declared them permanently unresumable, so no capability is lost —
 * only the NT object churn disappears. Guest-visible state crossed those
 * frames via recomp_context/guest RAM only (LAW-GD ledger), never host stacks.
 * Returns 0 WITHOUT jumping whenever preconditions fail; the caller then runs
 * the legacy defer-switch + BAD-RESUME park path VERBATIM. */
int ijim_green_try_selfunwind(void *own)
{
    green_slot_t *s = g_cur;             /* running row during any body       */
    if (!s || !s->fiber_pad_armed || own != g_drv_fiber ||
        GetCurrentFiber() != s->fiber)
        return 0;                        /* not a green-body -> driver escape   */
    WESC_CNT(n_selfunwind);
    s->fiber_pad_armed = 0u;             /* consumed BEFORE the install         */
    ijim_raw_longjmp_fn((void *)s->fiber_pad, 2ul);   /* own-stack install      */
    return 0;                            /* structurally unreached              */
}

static void NTAPI green_fiber_cb(PVOID arg)
{
    green_slot_t *s = (green_slot_t *)arg;
    /* [winFiberChurnWFIB578] POOLED REFIRE loop: ONE image per ROW serves all
     * successive fresh entries instead of CreateFiberEx-per-ENTER. Each parked
     * resume checks the driver's refire flag first; a stray resume (flag
     * clear) bounces straight back, so a parked image can never run an
     * unrequested body. The body sequence between the switches is UNCHANGED
     * from [winBringupWIN573]. Successive bodies are SIBLING calls from this
     * one loop frame (each incarnation's frames are destroyed by its return
     * before the next begins), so refiring nests NO depth — host-stack offset
     * vs a freshly created fiber is bounded by this frame + the OS fiber
     * boot prologue. The image is released by EXTERNAL DeleteFiber only
     * (abandon / stale-image sweep), exactly like the old post-return
     * `for(;;)` park it replaces; rows are never freed anyway ([ers]/[cu17]
     * capacity law), and images are bounded by GREEN_MAX_SLOTS. */
    for (;;) {
        int pv;                            /* pad arrival value [wesc580]      */
        if (!s->fiber_refire) {          /* stray resume: bounce right back    */
            s->fiber_pad_armed = 0u;       /* [wesc580] no live body in flight */
            SwitchToFiber(g_drv_fiber);
            continue;
        }
        s->fiber_refire = 0u;            /* consumed BEFORE the body runs      */
        WFM("[wf] BODY-ENTER\n");
        GDBG("[gdbg] BODY-START slot=%p (fiber)\n", (void *)s);
        /* [winEscapeClassWESC580] Arm the SELF-UNWIND pad immediately BEFORE
         * the body call: ijim_raw_setjmp_fn stores the full Win64 nonvolatile
         * set + rsp/rip of THIS loop frame, i.e. exactly the register state a
         * normal C return of g_entry_fn would leave. An escaping body that
         * installs these registers (from inside THIS fiber — see
         * ijim_green_try_selfunwind) reaps every intermediate frame the same
         * way a longjmp does on Linux, where the escape seam has always lived. */
        pv = (int)ijim_raw_setjmp_fn((void *)s->fiber_pad);
        s->fiber_pad_armed = 1u;         /* window open: a body IS running     */
        if (pv == 0) {                   /* fresh entry: THE UNCHANGED body law */
            g_entry_fn(g_rdram_arg, g_machine);
            g_exit_ra = (uint32_t)g_machine->r31;      /* creation-seed law observable */
            g_last_outcome = IJIM_GREEN_SLICE_RETURN;
            s->state = ST_ENDED;
            s->fiber_pad_armed = 0u;     /* [wesc580] body returned: pad dead  */
            GDBG("[gdbg] BODY-END ->driver (fiber)\n");
        } else {
            /* [winEscapeClassWESC580] Arrival from an escape self-unwind: the
             * driver-side handoff ALREADY owns this slice's outcome (the step
             * driver ran its GREEN-ERET-HANDOFF pad before anyone may touch
             * this image again), so NOTHING is published here — mirroring the
             * master law under which the mid-body frames were simply deleted.
             * Above the pad there is now NO resumable continuation (master's
             * BAD-RESUME park proved those frames permanently dead); marking
             * parked lets WFIB578's ratified refire door recycle the image at
             * the row's next ENTER instead of paying a fresh NT object. */
            s->fiber_parked = 1u;
            WFM("[wf] ESC-UNWIND ->park\n");
        }
        SwitchToFiber(g_drv_fiber);                /* parked here meanwhile   */
    }
}

/* [winBringupWIN573] Fiber-aware twin of the module's fresh-entry plumbing:
 * ConvertThreadToFiber once + entry arming with rebuild-on-reuse sweep.
 * [winFiberChurnWFIB578] returns through two doors: POOLED REFIRE when this
 * row already owns an image parked at green_fiber_cb's boundary switch (zero
 * NT object churn), or CreateFiberEx when no usable image exists (first entry
 * for the row, or a stale non-parked image just retired). Returns 0 ok / -4
 * host mechanism failure. */
static int green_fiber_enter_prepare(green_slot_t *s)
{
    if (g_enter_marks < 8) {
        fprintf(stderr, "[gdbg] ENTER-PREPARE #%d s=%p drv=%p\n",
                ++g_enter_marks, (void *)s, g_drv_fiber);
        fflush(stderr);
    }
    if (!g_drv_fiber) {
        g_drv_fiber = ConvertThreadToFiber(NULL);
        WFM("[wf] CONVERT done\n");
        GFDBG("[gdbg] drv_fiber=%p err=%lu\n", g_drv_fiber, GetLastError());
        if (!g_drv_fiber) return -4;
    }
    if (s->fiber && s->fiber_parked) {
        /* [winFiberChurnWFIB578] Refire door. A PARKED image is by
         * construction not current (it suspended inside its own
         * SwitchToFiber(drv); only run()/freeze resume it and both clear
         * fiber_parked before doing so), holds NO live guest continuation
         * (its body already returned and published outcome/state), and its
         * callback arg is this ROW pointer — never a previous tenant's guest
         * key. Guest-visible state crosses slices exclusively through the
         * recomp_context save/restore and guest RAM (LAW-GD ledger), never
         * through host-stack material, so residue from the prior incarnation
         * below this frame is as invisible to the guest as the residue that
         * the Linux GSW twin has ALWAYS reused in-place on its immutable row
         * stack (gsw_init re-fabricates one boot frame over dead frames per
         * entry). TEB-adjacent staleness cannot leak across a reuse boundary
         * either: StackBase/StackLimit travel with the FIBER object inside
         * NtCurrentTeb() bookkeeping maintained by ntdll on every
         * SwitchToFiber, are identical for every use of THIS handle, and no
         * code path here writes TEB fields directly (the raw SJLJ twins stay
         * confined to firing on their owner's own stack inside run(), law-4
         * unchanged). */
        WFIB_CNT(n_refire_pool);
        s->fiber_refire = 1u;            /* driver owns control: plain store   */
        s->fiber_parked = 0u;            /* LIVE again from the switch below   */
        return 0;
    }
    if (s->fiber) {                        /* stale image: retire (never while
                                            * current — see GetCurrentFiber)   */
        if (GetCurrentFiber() != s->fiber) {
            DeleteFiber(s->fiber);
            WFIB_CNT(n_delete);
            WESC_CNT(n_del_sweep);       /* [wesc580] sweep-site attribution  */
            s->last_death = 2u;
        }
        else GFDBG("[gdbg] LEAK-defer key=0x%08X (current!)\n", s->key);
        s->fiber_parked = 0u; s->fiber_refire = 0u;
    }
    /* [winBringupWIN573] commit==0 left the fiber nearly un-committed and the
     * body hit its guard page (exit 0x80000001 STATUS_GUARD_PAGE_VIOLATION).
     * Reserve the full Linux-parity 16 MB, pre-commit 1 MB; NT grows the
     * committed region dynamically within the reservation. [wfib578] micro-
     * bench prices this reserve/commit pair at ~2 us of the 57.5 us cycle —
     * kept EXACTLY as ratified by laws 3; pooling removes the repetition,
     * not the shape. */
    switch (s->last_death) {             /* [wesc580] create-cause bucketing   */
        case 0u: WESC_CNT(n_create_first); break;
        case 1u: WESC_CNT(n_create_after_escdeath); break;
        default: WESC_CNT(n_create_after_other); break;
    }
    s->last_death = 0u;                  /* tag describes the PRIOR image only */
    WFIB_CNT(n_create);
    s->fiber = CreateFiberEx(GREEN_STACK_SZ, 1u << 20, 0, green_fiber_cb, s);
    if (!s->fiber) {
        fprintf(stderr, "[gdbg] CreateFiberEx FAILED err=%lu reserve=%u\n",
                GetLastError(), (unsigned)GREEN_STACK_SZ);
        fflush(stderr);
        return -4;
    }
    GFDBG("[gdbg] new fiber key=0x%08X h=%p err=%lu\n",
          s->key, s->fiber, GetLastError());
    if (!s->fiber) return -4;
    s->fiber_refire = 1u;                /* first entry == one armed refire    */
    return 0;
}
#endif /* USE_FIBER */

/* First entry lands here: gsw_swch's ret pops this address with the row
 * pointer already restored in rbx. gsw_body never returns (it swaps out at
 * freeze/return exactly like tramp did), so the hlt is an owned stop. */
__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl gsw_boot\n"      /* [ltoUnblockPI349] PI2: see gsw_swch .globl note */
    GREEN_ASM_TYPE(gsw_boot)
    "gsw_boot:\n"
#if defined(_WIN32)
    "movq %rbx, %rcx\n"   /* MS x64 first arg; row pointer from swch restore */
#else
    "movq %rbx, %rdi\n"
#endif
    "subq $8, %rsp\n"     /* entered with rsp≡8 (post-ret); realign to ≡0
                             so the call below gives the body rsp≡8 entry  */
    "call ijim_green_gsw_body\n"
    "hlt\n"
    "1: jmp 1b\n"
    GREEN_ASM_SIZE(gsw_boot)
);

/* [ltoUnblockPI349] PI2 CLASS CURE (visibility metadata ONLY, zero behavior):
 * this function is referenced EXCLUSIVELY from the gsw_boot inline-asm string
 * above, which whole-program analysis (-flto) cannot see -> without these
 * attributes LTO internalizes/drops it and the ltrans link dies with
 * "undefined reference to 'ijim_green_gsw_body'" (docs/o2DefaultHN337_impl
 * §H1d rejection receipt). used = never elided; externally_visible = never
 * internalized across ltrans partitions. Non-LTO codegen is UNCHANGED: the
 * symbol already had external linkage and was always emitted. */
__attribute__((used)) __attribute__((externally_visible))
void ijim_green_gsw_body(green_slot_t *s);   /* below, next to tramp          */

static void gsw_init(green_slot_t *s)
{
    /* Fresh entry re-fabricates the boot frame at the SAME immutable stack
     * top every time (mirrors the old getcontext+makecontext rebuild, whose
     * speedF uc_tpl snapshot existed only to skip THAT rebuild's syscall).
     * gsw_swch resumes by popping [r15][r14][r13][r12][rbp][rbx] then a ret
     * of [rip], so the frame is laid out exactly that way. The rip slot must
     * sit at address ≡ 0 (mod 16) so that after its ret the boot function
     * sees an ABI-aligned (rsp ≡ 8 mod 16) stack. All callee-saved land as 0
     * except rbx = row. */
    uintptr_t top = (uintptr_t)s->stack + GREEN_STACK_SZ;
    top &= ~(uintptr_t)15u;
    uint64_t *f = (uint64_t *)(top - 64);     /* f ≡ 0; f[6] = rip ≡ 0     */
    f[0] = 0;                                  /* (r15)                      */
    f[1] = 0;                                  /* (r14)                      */
    f[2] = 0;                                  /* (r13)                      */
    f[3] = 0;                                  /* (r12)                      */
    f[4] = 0;                                  /* (rbp)                      */
    f[5] = (uint64_t)s;                        /* (rbx) -> gsw_boot arg      */
    extern void gsw_boot(void);  /* asm-defined label (see gsw_boot block)   */
    f[6] = (uint64_t)(uintptr_t)&gsw_boot;     /* rip: the "return" we land on */
    s->gsw_rsp = f;
}
#endif /* __x86_64__ GSW */

/* ===== [winDivForkDIV575] DV-B RETIRE-IDENTITY FORENSIC PROBE =============
 * Purpose: adjudicate WHY the same step driver prints a different tcb= in the
 * GREEN-ERET-HANDOFF row on Windows vs Linux at tick 9,385,565 while every
 * guest-visible neighbour row is byte-equal. Three candidate classes had to be
 * separated: (i) wrong VALUE stored in the slot/local, (ii) right value read
 * from the WRONG PLACE, (iii) scheduler picked a genuinely DIFFERENT thread.
 * Method: an independent MEMORY-resident shadow copy of the owner handle taken
 * before the slice runs cannot suffer host-register clobbering, so comparing
 * local-vs-shadow-vs-guest-RAM-running-thread AT THE POST-LONGJMP CONTINUATION
 * separates "host register state" corruption from any guest-state question;
 * the raw nonvolatile-register capture shows WHICH physical register the stale
 * value came from. STDERR ONLY (stdout purity law => XNORM untouched), and
 * every record costs one getenv()-cached branch when disarmed. No guest byte
 * is written, no scheduling input is touched: pure observation.            */
#if defined(__x86_64__)
# if defined(_WIN32)
#  define DIV575_ARG "%rcx"          /* Microsoft x64 first argument           */
# else
#  define DIV575_ARG "%rdi"          /* SysV AMD64 first argument              */
# endif
__asm__(
    ".text\n"
    ".p2align 4\n"
    ".globl div575_cap_asm\n"        /* [ltoUnblockPI349] PI2: asm-defined sym
                                      * consumed by C in another TU            */
    "div575_cap_asm:\n"
    "movq %rbx,   0(" DIV575_ARG ")\n"
    "movq %rbp,   8(" DIV575_ARG ")\n"
    "movq %r12,  16(" DIV575_ARG ")\n"
    "movq %r13,  24(" DIV575_ARG ")\n"
    "movq %r14,  32(" DIV575_ARG ")\n"
    "movq %r15,  40(" DIV575_ARG ")\n"
    "movq " DIV575_ARG ",  48(" DIV575_ARG ")\n"
    "movq %rsi,  56(" DIV575_ARG ")\n"
    "movq %rsp,  64(" DIV575_ARG ")\n"
    "movq (%rsp), %rax\n"
    "movq %rax,  72(" DIV575_ARG ")\n"
    "retq\n"
);
extern void div575_cap_asm(void *out) __attribute__((noinline));
#endif

int ijim_div575_probe_on(void)
{
    static int v = -1;
    if (v < 0) v = getenv("IJIM_DIV575_PROBE") ? 1 : 0;
    return v;
}

void ijim_div575_capture(div575_regs_t *o)
{
#if defined(__x86_64__)
    div575_cap_asm(o);
#else
    memset(o, 0, sizeof *o);
#endif
}

/* Slot-table self-description around a suspect value. Prints every live row's
 * guest key + its host stack span so a bogus tcb candidate can be tested for
 * membership in a HOST-side green stack / fiber image rather than in the four
 * guest alias classes. Observation only.                                   */
void ijim_div575_dump_slots(uint32_t suspect)
{
    unsigned i, n = 0;
    fprintf(stderr, "[div575] SLOTS suspect=0x%08X rows=%u\n", suspect,
            (unsigned)(sizeof g_slot / sizeof g_slot[0]));
    for (i = 0; i < sizeof g_slot / sizeof g_slot[0]; i++) {
        const green_slot_t *s = &g_slot[i];
        if (s->key == 0 && s->state == ST_EMPTY) continue;
        n++;
        fprintf(stderr,
                "[div575]  slot[%u] key=0x%08X state=%d stack=[%p,%p)"
#ifdef _WIN32
                " fiber=%p"
#endif
                " INSIDE_STACK=%d\n",
                i, s->key, s->state, s->stack,
                (void *)((char *)s->stack + GREEN_STACK_SZ),
#ifdef _WIN32
                s->fiber,
#endif
                ((uintptr_t)suspect >= (uintptr_t)s->stack &&
                 (uintptr_t)suspect < (uintptr_t)s->stack + GREEN_STACK_SZ) ? 1 : 0);
    }
    fprintf(stderr, "[div575] SLOTS live_rows=%u cur=%p\n", n, (void *)g_cur);
    fflush(stderr);
}

int ijim_os_green_available(void) { return 1; }

int ijim_os_green_slice_active(void)
{ return g_cur && g_cur->state == ST_RUNNING; }

unsigned long ijim_os_green_stack_free(void)
{
#ifdef IJIM_GREEN_USE_FIBER
    /* [winBringupWIN573] Fiber stacks are ntdll-owned; no portable free-space
     * probe exists without private TEB layouts. Report UNBOUNDED headroom
     * (same convention as the module-inert twin), disclosed honestly rather
     * than fabricated. */
    return ~(unsigned long)0u;
#else
    if (!g_cur || g_cur->state != ST_RUNNING || !g_cur->stack) return 0u;
    char probe;
    unsigned long base = (unsigned long)(uintptr_t)g_cur->stack;
    unsigned long here = (unsigned long)(uintptr_t)&probe;
    return here > base ? here - base : 0u;
#endif
}

static const char *st_name(int s)
{
    switch (s) { case ST_RUNNING: return "running";
                 case ST_FROZEN:  return "frozen";
                 case ST_ENDED:   return "ended";  default: return "empty"; }
}

static green_slot_t *find(uint32_t key)
{
    static green_slot_t *last_s;
    if (__builtin_expect(last_s != NULL && last_s->state != ST_EMPTY && last_s->key == key, 1))
        return last_s;
    for (unsigned i = 0; i < g_n_keys; i++)
        if (g_slot[i].state != ST_EMPTY && g_slot[i].key == key) {
            last_s = &g_slot[i];
            return last_s;
        }
    return NULL;
}

int ijim_os_green_has_frozen(uint32_t tcb)
{
    green_slot_t *s = find(tcb);
    return s && s->state == ST_FROZEN;
}

int ijim_os_green_frozen_ra_sp(uint32_t tcb, uint32_t *ra_out, uint32_t *sp_out)
{
    green_slot_t *s = find(tcb);
    if (!s || s->state != ST_FROZEN) return 0;
    if (ra_out) *ra_out = (uint32_t)s->saved.r31;
    if (sp_out) *sp_out = (uint32_t)s->saved.r29;
    return 1;
}

void ijim_os_green_abandon(uint32_t tcb)
{
    green_slot_t *s = find(tcb);
    GDBG("[gdbg] ABANDON tcb=0x%08X s=%p\n", tcb, (void *)s);
    if (s) {
#ifdef IJIM_GREEN_USE_FIBER
        /* Fiber twin of discard: release the stale host image UNLESS an escape
         * longjmp left it as TEB.CurrentFiber (deleting current is fatal); a
         * later fresh-entry rebuild sweeps the deferred handle.
         * [winFiberChurnWFIB578] A POOLED PARKED image (parked==1: body ran to
         * completion and published outcome/state/exit-$ra, then suspended at
         * green_fiber_cb's boundary switch) carries NO live continuation any
         * more than the post-return image the master DeleteFiber law releases —
         * keeping it merely defers the free until this ROW's next entry refires
         * it or a stale-sweep/true-abandon deletes it. Retiring guest slots is
         * unchanged in every respect (same ST_ENDED transition below); only
         * the NT object lifecycle differs, so witness streams cannot observe
         * it. Mid-body suspensions (frozen, escaped) keep the master delete
         * law verbatim: those stacks hold dead C frames no refire may touch.
         * Host retention is bounded by GREEN_MAX_SLOTS rows x one image each. */
        if (s->fiber && !s->fiber_parked && GetCurrentFiber() != s->fiber) {
            DeleteFiber(s->fiber);
            WFIB_CNT(n_delete);
            WESC_CNT(n_del_abandon);     /* [wesc580] abandon-site attribution */
            s->last_death = 1u;          /* escape-class mid-body retire       */
            s->fiber = NULL;
            s->fiber_refire = 0u;
        }
        else if (s->fiber && s->fiber_parked)
            WESC_CNT(n_parkkeep);        /* pooled image retained through guest*/
                                         /* slot retirement (WFIB578 law)      */
#endif
        s->state = ST_ENDED;
    }
}

unsigned ijim_os_green_frozen_count(void)
{
    unsigned n = 0;
    for (unsigned i = 0; i < g_n_keys; i++)
        if (g_slot[i].state == ST_FROZEN) n++;
    return n;
}

unsigned ijim_os_green_slot_count(void) { return g_n_keys; }
uint32_t ijim_os_green_slot_key(unsigned i)
{ return i < g_n_keys ? g_slot[i].key : 0u; }
const char *ijim_os_green_slot_state(unsigned i)
{ return i < g_n_keys ? st_name(g_slot[i].state) : "?"; }
uint64_t ijim_os_green_slot_saved_gen(unsigned i)
{ return i < g_n_keys ? g_slot[i].saved_gen : 0ull; }

/* ---- [resumeFeedPhaseRFP842] SAVE/TRANSPLANT provenance census --------------
 * _DBG diagnostics-only sentinel class (house pattern of IJIM_DBG_PDR820,
 * main.c:31149): when armed, every write into green_slot_t.saved prints its
 * DOOR (the named call site that parked the stream) plus the key GPR-era the
 * slot receives, and every run(mode=1) transplant prints what it poured back.
 * This makes the cross-era-stamp question ("whose registers did slot K's
 * snapshot capture?") decidable per event instead of inferred from legs
 * counts. Zero writes to guest state; stderr rows only.                     */
static const char *g_rfp842_door = "?";
void ijim_os_green_set_freeze_door(const char *tag) { g_rfp842_door = tag ? tag : "?"; }
static int rfp842_armed(void)
{
    static int cached = -1;
    if (cached < 0) cached = getenv("IJIM_DBG_RFP842") ? 1 : 0;
    return cached;
}

int ijim_os_green_freeze_current(void)
{
    if (!g_cur || g_cur->state != ST_RUNNING) { GDBG("[gdbg] FREEZE-CLOSED\n"); return 0; }
    memcpy(&g_cur->saved, g_machine, sizeof(recomp_context));
    g_cur->saved_gen = g_rst_gen;      /* [gd321 LAW-GD-B] era of this snapshot */
    if (rfp842_armed())
        fprintf(stderr, "[rfp842S] SAVE key=0x%08X door=%s gen=%llu "
                "sp=0x%016llX ra=0x%016llX gp=0x%016llX v0=0x%016llX a0=0x%016llX t9=0x%016llX\n",
                (unsigned)g_cur->key, g_rfp842_door,
                (unsigned long long)g_cur->saved_gen,
                (unsigned long long)g_cur->saved.r29, (unsigned long long)g_cur->saved.r31,
                (unsigned long long)g_cur->saved.r28, (unsigned long long)g_cur->saved.r2,
                (unsigned long long)g_cur->saved.r4, (unsigned long long)g_cur->saved.r25);
    g_cur->state = ST_FROZEN;
    g_last_outcome = IJIM_GREEN_SLICE_FROZEN;
    /* [tj16] the frozen tree's host continuation may sit INSIDE its own
     * tail-transfer trampoline frame. Migrate the ACTIVE-driver binding out on
     * freeze (leaving NO armed instance while another stream may run: a stray
     * tail edge then reports TAIL-DRIVER-REFUSE instead of longjmping into a
     * suspended stack image) and bind it back in on resume. */
    green_slot_t *slot = g_cur;
    slot->tramp_cookie = ijim_exec_tramp_suspend();
    slot->saved_resume_target = ijim_resume_target;
#ifdef IJIM_GREEN_USE_FIBER
    GDBG("[gdbg] FREEZE key=0x%08X ->driver (fiber)\n", slot->key);
    WFM("[wf] FRZ->DRV\n");
    WFIB_CNT(n_freeze);
    SwitchToFiber(g_drv_fiber);
    WFM("[wf] DRV->FRZ resumed\n");
    GDBG("[gdbg] FREEZE-RESUMED key=0x%08X (fiber)\n", slot->key);
#elif defined(IJIM_GREEN_HAVE_GSW)
    GDBG("[gdbg] FREEZE key=0x%08X ->driver\n", slot->key);
    gsw_swch(&slot->gsw_rsp, &g_drv_rsp);     /* [speedDeepAG226] GSW        */
    GDBG("[gdbg] FREEZE-RESUMED key=0x%08X\n", slot->key);
#else
    swapcontext(&slot->uc, &g_drv_uc);
#endif
    /* RESUMED here on a later run(mode=1): hardware-equivalent post-ERET flow
     * continues up through the epilogue/caller chain. */
    ijim_resume_target = slot->saved_resume_target;
    ijim_exec_tramp_resume(slot->tramp_cookie);
    return 1;
}

#ifndef IJIM_GREEN_HAVE_GSW
static void tramp(unsigned idx)
{
    green_slot_t *s = &g_slot[idx];
    g_entry_fn(g_rdram_arg, g_machine);
    g_exit_ra = (uint32_t)g_machine->r31;      /* creation-seed law observable */
    g_last_outcome = IJIM_GREEN_SLICE_RETURN;
    s->state = ST_ENDED;
#ifdef IJIM_GREEN_HAVE_GSW
    gsw_swch(&s->gsw_rsp, &g_drv_rsp);         /* [speedDeepAG226] GSW        */
#else
    swapcontext(&s->uc, &g_drv_uc);            /* back to driver; tree is done */
#endif
}
#endif /* !GSW: legacy tramp */

#ifdef IJIM_GREEN_HAVE_GSW
/* [speedDeepAG226] GSW twin of tramp(): entered ONCE per fresh entry via
 * gsw_boot (row pointer in rbx); body sequence byte-identical to tramp().
 * Never returns to gsw_boot (both exits swap to the driver; the row's stack
 * is only ever re-entered through a fresh gsw_init fabrication, matching the
 * old makecontext rebuild-on-reuse law). */
__attribute__((used)) __attribute__((externally_visible))
void ijim_green_gsw_body(green_slot_t *s)
{
    GDBG("[gdbg] BODY-START slot=%p\n", (void *)s);
    g_entry_fn(g_rdram_arg, g_machine);
    g_exit_ra = (uint32_t)g_machine->r31;      /* creation-seed law observable */
    g_last_outcome = IJIM_GREEN_SLICE_RETURN;
    s->state = ST_ENDED;
    GDBG("[gdbg] BODY-END ->driver\n");
    gsw_swch(&s->gsw_rsp, &g_drv_rsp);
}
#endif

int ijim_os_green_run(uint32_t tcb, int mode, ijim_green_fn_t fn,
                      uint8_t *rdram, recomp_context *machine,
                      uint32_t *ra_out)
{
    green_slot_t *s = find(tcb);
    GDBG("[gdbg] RUN-ENTER tcb=0x%08X mode=%d s=%p\n", tcb, mode, (void *)s);
    if (mode == 1) {                            /* resume frozen continuation */
        if (!s || s->state != ST_FROZEN) return -2;
    } else {                                    /* fresh entry                */
        if (!fn) return -2;
        if (s && s->state == ST_RUNNING) return -3;
        if (s && s->state == ST_FROZEN) return -3;  /* never silently discard */
        if (s) {                                /* reuse ENDED slot identity   */
            ;
        } else {
            /* [cu17] SLOT TABLE RECLAIM (host-mechanism hygiene, mirrors the
             * ENDED-reuse rule one line above): a body that ends by ordinary
             * C-return leaves its row ST_EMPTY (out==SLICE_RETURN law), which
             * find() cannot see — so re-entering the SAME guest OSThread after
             * a return used to APPEND a fresh row every round trip (measured at
             * HEAD 538c721 once $ra demands stopped interrupting boot: 10 real
             * thread identities consumed all slots within ~174 steps). Scan the
             * existing rows first and adopt any ST_EMPTY one (its ucontext is
             * rebuilt below anyway); only then grow the table. Zero guest-state
             * or selection-authority change. */
            unsigned reuse_i = GREEN_MAX_SLOTS;
            for (unsigned i = 0; i < g_n_keys; i++)
                if (g_slot[i].state == ST_EMPTY && g_slot[i].stack != NULL) {
                    reuse_i = i; break;
                }
            if (reuse_i < g_n_keys) {
                s = &g_slot[reuse_i];
            } else {
            if (g_n_keys >= GREEN_MAX_SLOTS) return -1;
            s = &g_slot[g_n_keys++];
#ifdef __linux__
            s->stack = mmap(NULL, GREEN_STACK_SZ, PROT_READ | PROT_WRITE,
                            MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
            if (s->stack == MAP_FAILED) { g_n_keys--; return -1; }
#else /* [winBringupWIN573] NT twin: commit+reserve one RW region per row.
       * No NORESERVE analogue; committing up-front is the honest equivalent
       * because the GSW frames touch fresh pages immediately anyway. */
            s->stack = VirtualAlloc(NULL, GREEN_STACK_SZ,
                                    MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
            if (!s->stack) { g_n_keys--; return -1; }
#endif
            }
        }
        s->key = tcb;
#ifdef IJIM_GREEN_USE_FIBER
        /* [winBringupWIN573] Fresh-entry rebuild law == one brand-new fiber
         * per ENTER (mirrors re-fabricating the boot frame every time). */
        if (green_fiber_enter_prepare(s) != 0) { g_n_keys--; return -4; }
#elif defined(IJIM_GREEN_HAVE_GSW)
        /* [speedDeepAG226] GSW fresh entry: re-fabricate the boot frame at
         * the immutable stack top (host mechanism only, same rebuild-on-reuse
         * law as the [speedF] template branch it supersedes here, at 8-store
         * instead of getcontext+makecontext cost — both syscalls gone). */
        gsw_init(s);
#else
        /* [speedF BEGIN] One-shot build + template snapshot; see the
         * uc_tpl field comment above for the equivalence law. When a
         * template exists for this row, restoring it reproduces EXACTLY
         * what getcontext()+stack-fields+makecontext below would produce
         * for this row (identical bytes into s->uc), at memcpy cost
         * instead of a sigprocmask-bearing getcontext per body entry.
         * [speedF END] */
        if (s->tpl_ready) {
            s->uc = s->uc_tpl;
        } else {
        getcontext(&s->uc);
        s->uc.uc_stack.ss_sp = s->stack;
        s->uc.uc_stack.ss_size = GREEN_STACK_SZ;
        s->uc.uc_link = NULL;
        unsigned idx = (unsigned)(s - g_slot);
        makecontext(&s->uc, (void (*)(void))tramp, 1, idx);
        /* [speedF BEGIN] snapshot the pristine built context BEFORE any run
         * mutates it (swapcontext writes live state into s->uc). [speedF END] */
        s->uc_tpl = s->uc;             /* [speedF] */
        s->tpl_ready = 1u;             /* [speedF] */
        }                              /* [speedF] end first-build branch */
#endif  /* GSW vs ucontext fresh-entry */
        g_entry_fn = fn;
        g_rdram_arg = rdram;
    }
    g_machine = machine;
    if (!s->fodd) s->fodd = machine->f_odd;     /* first sight: global backing */
    if (mode == 1) {                            /* transplant the thread's file*/
        /* [greenRegfileGD321 BEGIN] LAW-GD-C resume provenance test. The stale
         * frozen copy may NOT clobber a live register file that already carries
         * THIS slot key's own fresher guest-authored restore (see ledger block +
         * header law statement). Every conjunct is identity data-flow: owner key,
         * generation ordering, image equality on non-scratch witness legs. No
         * value meaning, queue state, or selection datum participates; when the
         * test does not fire to completion behavior is EXACTLY the pre-cure
         * transplant below. */
        unsigned skip_stale = 0u;
        green_prov_decision_t dec;
        memset(&dec, 0, sizeof dec);
        dec.key = ijim_ptr_normalize(s->key);
        dec.snapshot_gen = s->saved_gen;
        if (g_prov.armed &&
            g_prov.owner_key == dec.key &&
            g_prov.gen > s->saved_gen) {
            const gpr *rf = &machine->r0;   /* same contiguous-file view as the
                                             * app TLP-SLICE census uses         */
            unsigned diff = 0u;
            for (unsigned i = 0; i < 32u; i++)
                if (i != 26u && i != 27u)   /* k0/k1 scratch clobber law: the
                                             * emitted epilogue between mtc0-EPC
                                             * @0x4003CF1C and ROM RFE @0x4003CFBC
                                             * writes ONLY r26/r27 (+ FP state,
                                             * which travels with the restored
                                             * thread anyway)                     */
                {
                    if (rf[i] != g_prov.img[i]) { diff |= 1u; dec.diff_gpr_legs++; }
                }
            if (machine->hi != g_prov.hi_v || machine->lo != g_prov.lo_v)
                { diff |= 1u; dec.diff_hilo = 1u; }
            /* status_reg deliberately NOT a witness leg [gdGD321 MEASURED]:
             * the ROM's own RFE epilogue runs its architectural Status transform
             * AFTER the restore completes — recomp_cp0_eret ->
             * ijim_exec_cp0_eret_apply_register_side (ijim_exec_cp0.c:492-520)
             * clears EXL and restores IE from EXL on ctx->status_reg between the
             * LAW-GD-A stamp and this decision, on EVERY wake handoff (plain-pair
             * gd_plain_a census: notes_ok=1999044 stale_skips=0 with an SR leg).
             * That drift is hardware-authored wake semantics, not identity theft;
             * the island composed SR from THIS thread's saved word @+0x118 before
             * the load batch (0x4003CE68 lw $k1,0x118($k0) -> CE90 mtc0 Status),
             * so post-ERET SR already carries the woken thread's era.  Reported
             * as a diagnostic leg only:                                        */
            if (machine->status_reg != g_prov.sr_diag) dec.diff_sr = 1u;
            skip_stale = (diff == 0u);
        }
        dec.skip = skip_stale;
        dec.armed_in = g_prov.armed;
        dec.owner = g_prov.armed ? g_prov.owner_key : 0u;
        dec.claim_gen = g_prov.armed ? g_prov.gen : 0ull;
        if (g_dec_obs) g_dec_obs(&dec);     /* rare: once per RESUME entry      */
        if (skip_stale) g_stale_skips++;
        else {
            /* [blkfastQuiescenceCureBPQ890] LAW-GD-F: the frozen file's CP0
             * Status era must NOT travel into the live machine. The register
             * IMAGE (GPRs, hi/lo, FP state) is exactly what a resume owes the
             * waiter; Status is not image, it is the executing machine's own
             * exception phase, which this very module already declares to be
             * non-identity data -- LAW-GD-E excludes status_reg from the
             * witness legs because "post-ERET SR already carries the woken
             * thread's era" (dec.diff_sr above is diagnostic-only by that
             * ruling). Splicing it anyway let a consumed exception phase be
             * resurrected over a machine that had already returned from it.
             * Measured wall being cured (leg BPQ890_BASE_A, exec sha 274c70f4,
             * guest elf 9653f2cb, xnorm cb9c60be): presentation stopped dead
             * at presented frame #5571 / t=4,374,016,519 while MI lines stayed
             * asserted and vi_raises kept climbing; [jhIE398] BEAT rows show
             * Status stuck at 0xFF00 (IE=0, EXL=0) with pend=0x0004 unackable
             * for the remaining ~4.8e9 ticks, and [sr-dbg] localises the last
             * IE 1->0 transition to t=4,374,161,171 -- an RFE whose pre-state
             * was st=0x0000FF01, i.e. EXL ALREADY CLEAR, executed as a stray
             * SECOND return immediately after a transplant landed between the
             * ROM's dispatch compose (`lw $k1,[tcb+0x118]` -> `mtc0 Status`)
             * and its exception-return island. Silicon law RFE shifts IE<-EXL,
             * so returning twice against one composed carrier zeroes IE
             * permanently: acceptance-gate death, the species wakeQuiesceDW393
             * §3.2 named L2, declared independently terminal there, and banked
             * unfixed in its §8. Zero addresses, zero knobs, zero refusals, no
             * guest byte written; continuation semantics of both branches are
             * otherwise byte-identical. */
            const __typeof__(machine->status_reg) gd_live_sr = machine->status_reg;
            memcpy(machine, &s->saved, sizeof(recomp_context));
            machine->status_reg = gd_live_sr;
               g_transplants++;
               if (rfp842_armed())
                   fprintf(stderr, "[rfp842T] TRANSPLANT key=0x%08X snapgen=%llu "
                           "claim_in=%u claim_owner=0x%08X claim_gen=%llu legs=%u hilo=%u "
                           "sp=0x%016llX ra=0x%016llX gp=0x%016llX v0=0x%016llX a0=0x%016llX t9=0x%016llX\n",
                           (unsigned)s->key, (unsigned long long)s->saved_gen,
                           dec.armed_in, (unsigned)dec.owner,
                           (unsigned long long)dec.claim_gen,
                           dec.diff_gpr_legs, dec.diff_hilo,
                           (unsigned long long)s->saved.r29, (unsigned long long)s->saved.r31,
                           (unsigned long long)s->saved.r28, (unsigned long long)s->saved.r2,
                           (unsigned long long)s->saved.r4, (unsigned long long)s->saved.r25); }
        machine->f_odd = s->fodd ? s->fodd : machine->f_odd;
    }
    s->state = ST_RUNNING;
    g_last_outcome = -1;
    g_cur = s;
    /* [gd321 LAW-GD-D consume-once] whichever body enters next mutates the one
     * shared file; retire any standing provenance claim at every swap-in so a
     * later resume may only skip on the strength of a NEWER restore event. */
    g_prov.armed = 0u;
    unsigned idx_after = (unsigned)(s - g_slot); /* stable across the swap      */
#ifdef IJIM_GREEN_USE_FIBER
    GDBG("[gdbg] RUN-SWITCH-IN tcb=0x%08X mode=%d (fiber)\n", tcb, mode);
    WFM("[wf] DRV->BODY switch-in\n");
    WFIB_CNT(n_switchin);
    SwitchToFiber(s->fiber);                     /* in; out at freeze/return   */
    WFM("[wf] BODY->DRV back\n");
    if (g_esc_armed) {                /* body escaped: fire install HERE own */
        void *eb = g_esc_buf; unsigned long ev = g_esc_val;
        g_esc_armed = 0;
        WFM("[wf] DRV-ESCAPE fire\n");
        ijim_raw_longjmp_fn(eb, ev);             /* lands post-setjmp owner   */
    }
    GDBG("[gdbg] RUN-BACK out=%d (fiber)\n", g_last_outcome);
    if (g_last_outcome == IJIM_GREEN_SLICE_RETURN && s->fiber) {
        /* [winFiberChurnWFIB578] POOL instead of release: the image is now
         * suspended at green_fiber_cb's boundary switch holding NO live
         * continuation (its body ran to completion and published outcome +
         * state + exit $ra exactly as before). Park it for this row's next
         * fresh ENTER (refire door in enter_prepare) instead of paying a
         * DeleteFiber+CreateFiberEx pair per entry — measured host cost of
         * that churn was ~57.5 us x ~4e6 rp2-scale ENTERs ~= 230 s against a
         * ~190-238 s total Windows/Linux wall gap. The driver-side escape
         * hook above still bypasses THIS branch unchanged ([winEscapeClassWESC580]:
         * escapes that SELF-UNWOUND were already marked fiber_parked by
         * green_fiber_cb's pad-arrival branch before switching back, so they
         * neither need nor receive marking here); abandoned-sweep/frozen images
         * stay governed by the master retire laws. */
        s->fiber_parked = 1u;                    /* [wfib578] keep the image  */
        WFIB_CNT(n_park);
    }
#elif defined(IJIM_GREEN_HAVE_GSW)
    GDBG("[gdbg] RUN-SWITCH-IN tcb=0x%08X mode=%d\n", tcb, mode);
    gsw_swch(&g_drv_rsp, &s->gsw_rsp);          /* in; out at freeze/return    */
    GDBG("[gdbg] RUN-BACK out=%d\n", g_last_outcome);
#else
    swapcontext(&g_drv_uc, &s->uc);             /* in; out at freeze/return    */
#endif
    g_cur = NULL;
    if (ra_out) *ra_out = g_exit_ra;
    int out = g_last_outcome;
    if (out == IJIM_GREEN_SLICE_RETURN) g_slot[idx_after].state = ST_EMPTY;
    return out;
}

typedef struct {
    green_provenance_t prov;
    uint64_t           rst_gen;
    uint64_t           stale_skips;
    uint64_t           transplants;
} os_green_ckpt_t;

void ijim_os_green_abandon_all(void)
{
    for (unsigned i = 0; i < g_n_keys; i++)
        ijim_os_green_abandon(g_slot[i].key);
}

size_t ijim_os_green_ckpt_size(void)
{
    return sizeof(os_green_ckpt_t);
}

int ijim_os_green_ckpt_save(void *buf, size_t cap)
{
    if (!buf || cap < sizeof(os_green_ckpt_t)) return -1;
    os_green_ckpt_t s;
    memset(&s, 0, sizeof(s));
    s.prov        = g_prov;
    s.rst_gen     = g_rst_gen;
    s.stale_skips = g_stale_skips;
    s.transplants = g_transplants;
    memcpy(buf, &s, sizeof(s));
    return 0;
}

int ijim_os_green_ckpt_load(const void *buf, size_t len)
{
    if (!buf || len != sizeof(os_green_ckpt_t)) return -1;
    os_green_ckpt_t s;
    memcpy(&s, buf, sizeof(s));
    ijim_os_green_abandon_all();
    g_prov        = s.prov;
    g_rst_gen     = s.rst_gen;
    g_stale_skips = s.stale_skips;
    g_transplants = s.transplants;
    return 0;
}

#else /* !linux/ucontext: legacy substrate keeps its escape-only behavior ---- */

#include "os_green/ijim_os_green.h"

int ijim_os_green_available(void) { return 0; }
int ijim_os_green_slice_active(void) { return 0; }
unsigned long ijim_os_green_stack_free(void) { return ~(unsigned long)0u; }
int ijim_os_green_has_frozen(uint32_t t) { (void)t; return 0; }
int ijim_os_green_frozen_ra_sp(uint32_t t, uint32_t *r, uint32_t *s) { (void)t; (void)r; (void)s; return 0; }
unsigned ijim_os_green_frozen_count(void) { return 0; }
int ijim_os_green_freeze_current(void) { return 0; }
/* [winBringupWIN573] drop from the GSW/ucontext twin: with no host
 * continuations there are no frozen slots to discard, so the honest
 * non-linux twin is a named no-op (siblings likewise inert here). */
void ijim_os_green_abandon(uint32_t tcb) { (void)tcb; }
/* [greenRegfileGD321] ledger inert with the module (no slots exist to guard). */
void ijim_os_green_note_guest_restore(uint32_t o, const recomp_context *m)
{ (void)o; (void)m; }
void ijim_os_green_invalidate_file_provenance(void) { }
void ijim_os_green_set_decision_observer(void (*obs)(const green_prov_decision_t *))
{ (void)obs; }
uint64_t ijim_os_green_restore_events(void)   { return 0ull; }
unsigned ijim_os_green_provenance_armed(void) { return 0u; }
uint64_t ijim_os_green_stale_skips(void)      { return 0ull; }
uint64_t ijim_os_green_transplants(void)      { return 0ull; }
int ijim_os_green_run(uint32_t t, int m, ijim_green_fn_t f, uint8_t *r,
                      recomp_context *mc, uint32_t *ra)
{ (void)t;(void)m;(void)f;(void)r;(void)mc;(void)ra; return -1; }
unsigned ijim_os_green_slot_count(void) { return 0; }
uint32_t ijim_os_green_slot_key(unsigned i) { (void)i; return 0u; }
const char *ijim_os_green_slot_state(unsigned i) { (void)i; return "n/a"; }
uint64_t ijim_os_green_slot_saved_gen(unsigned i) { (void)i; return 0ull; }
/* [winDivForkDIV575] probe stays linkable with the module inert. */
int  ijim_div575_probe_on(void) { return 0; }
void ijim_div575_capture(div575_regs_t *o) { if (o) memset(o, 0, sizeof *o); }
void ijim_div575_dump_slots(uint32_t s) { (void)s; }
void ijim_os_green_abandon_all(void) { }
size_t ijim_os_green_ckpt_size(void) { return sizeof(uint64_t); }
int ijim_os_green_ckpt_save(void *buf, size_t cap) {
    if (!buf || cap < sizeof(uint64_t)) return -1;
    memset(buf, 0, sizeof(uint64_t));
    return 0;
}
int ijim_os_green_ckpt_load(const void *buf, size_t len) {
    if (!buf || len != sizeof(uint64_t)) return -1;
    return 0;
}

#endif
