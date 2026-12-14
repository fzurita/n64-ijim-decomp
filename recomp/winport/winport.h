/* [winBringupWIN573] winport compat layer — Windows-only shims injected at
 * compile time through the cross toolchain flags (`-include winport.h`).
 * No Linux code path ever sees this file: every definition sits behind
 * _WIN32, which the Linux build never defines.
 *
 * Scope discipline: ONLY host-plumbing substitutions (allocator shape, CRT
 * visibility gaps). Nothing here touches guest-visible semantics; where a
 * diagnostic facility has no Windows equivalent we make it report "no data"
 * honestly rather than fabricate frames.
 */
#ifndef IJIM_WINPORT_H
#define IJIM_WINPORT_H

#ifdef _WIN32

#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#ifndef NOMINMAX
#define NOMINMAX
#endif

/* ------------------------------------------------------------------ *
 * [winGpuBackendWGB583] THIRD-PARTY TRANSLATION-UNIT GATE (discovered by leg
 * wgb_real2, the first mingw cross-build that reached the REAL paraLLEl-RDP
 * backend: build-wgb_real1 log legs/wgb_real2/build.log).
 *
 * This header is FORCE-INCLUDED into every TU of the cross configure
 * (cmake/toolchain-mingw-posix.cmake sets it in CMAKE_<LANG>_FLAGS_INIT, which
 * is global to the build tree, so Granite / parallel-rdp / glslang / shaderc /
 * SPIRV-Tools TUs receive it too). Two classes of our shims are structurally
 * incompatible with foreign C++ codebases:
 *   1) <windows.h> itself: measured via a pragma probe (/tmp/opencode/wgb/
 *      macprobe2.cpp), including it under this toolchain poisons 24 uppercase
 *      identifiers, among them CONST, IN, OUT, OPTIONAL, TEXT, THIS, DELETE,
 *      ERROR, FAR, NEAR. glslang's MachineIndependent/glslang_tab.cpp.h enum
 *      starts with `CONST = 258` and dies THERE, cascading 836 errors in
 *      Scan.cpp alone; Granite's muglm hit the same class.
 *   2) our `#define free(q)` / `#define mkdir(p,m)` rewrites: they replace the
 *      IDENTIFIER wherever it appears, so any foreign CLASS with a member named
 *      free() breaks regardless of arity ("macro \"free\" passed 2 arguments"
 *      at Granite/util/arena_allocator.{hpp,cpp}; object_pool.hpp loses `ptr`).
 * Foreign trees include windows.h themselves when they need it and need NONE
 * of our allocator/CRT substitutions, so for those TUs we now contribute only
 * the two feature macros above plus the -isystem winport/include stand-ins
 * (execinfo.h, dlfcn.h), which arrive through the include path independent of
 * this file. The sentinel IJIM_WINPORT_THIRD_PARTY_TU is supplied by numbered
 * patches third_party/prdp_patches/000[45]-*.patch on Granite's and
 * parallel-rdp's own CMakeLists (add_compile_definitions propagates to their
 * nested subdirectories); NOTHING in our engine tree defines it, so every
 * ijim_* TU keeps the full shim surface byte-for-byte as before.
 * Linux: inert twice over (_WIN32 never defined; no Linux build reads the
 * mingw toolchain file that injects this header).
 * ------------------------------------------------------------------ */
#ifndef IJIM_WINPORT_THIRD_PARTY_TU

#include <windows.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* ------------------------------------------------------------------ *
 * aligned_alloc(a,s) with glibc pairing law: the returned pointer must
 * accept plain free(). UCRT offers no C11 aligned_alloc import and its
 * _aligned_malloc pairs only with _aligned_free, so:
 *   - allocate with VirtualAlloc(NULL,...): NT allocation granularity is
 *     64 KiB, so the base is ALWAYS >= 64KiB aligned for NULL hint;
 *   - register {base,size} in a tiny table;
 *   - wrap free() as a registry lookup FIRST (touching only our own
 *     table memory, never caller bytes) falling through to real free().
 * The substrate's two aligned_alloc users (mem.c phys store, main.c
 * smoke_phys) both release via free(); nothing else reallocs them.
 * ------------------------------------------------------------------ */
typedef struct { void *base; SIZE_T size; } ijim_win_vablock_t;
#define IJIM_WIN_VA_MAX 16u
static ijim_win_vablock_t g_ijim_win_va[IJIM_WIN_VA_MAX];
static volatile LONG      g_ijim_win_va_n;   /* guarded by Interlocked CAS */

static __inline__ void *ijim_win_aligned_alloc(size_t alignment, size_t size)
{
    void *p;
    SIZE_T s = (size_t)size;
    int i, slot = -1;
    if (alignment == 0 || size == 0 || (alignment & (alignment - 1)) != 0)
        return NULL;
    p = VirtualAlloc(NULL, s, MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
    if (!p) return NULL;
    /* NT already gives 64KiB-granular bases; honour any LARGER request: */
    if (alignment > 65536u && (((uintptr_t)p) & (alignment - 1)) != 0) {
        VirtualFree(p, 0, MEM_RELEASE);
        return NULL;
    }
    for (;;) {
        LONG n = InterlockedCompareExchange(&g_ijim_win_va_n, 0, 0);
        DWORD w;
        for (w = 0; w < (DWORD)n && w < IJIM_WIN_VA_MAX; w++)
            if (!g_ijim_win_va[w].base) break;
        if (w < IJIM_WIN_VA_MAX && w < (LONG)(IJIM_WIN_VA_MAX)) { slot = (int)w; break; }
        if (n >= (LONG)IJIM_WIN_VA_MAX) { VirtualFree(p, 0, MEM_RELEASE); return NULL; }
        InterlockedIncrement(&g_ijim_win_va_n);
    }
    (void)i;
    g_ijim_win_va[slot].base = p;
    g_ijim_win_va[slot].size = s;
    return p;
}

static __inline__ void ijim_win_free(void *q)
{
    if (q) {
        LONG n = g_ijim_win_va_n, k;
        for (k = 0; k < n && k < (LONG)IJIM_WIN_VA_MAX; k++) {
            if (g_ijim_win_va[k].base == q) {
                void *b = q;
                g_ijim_win_va[k].base = NULL;
                g_ijim_win_va[k].size = 0;
                VirtualFree(b, 0, MEM_RELEASE);
                return;
            }
        }
    }
    free(q);
}

#include <direct.h>   /* _mkdir */
static __inline__ int ijim_win_mkdir2(const char *path, unsigned mode)
{
    (void)mode;                    /* NT ACL inherits; mode is advisory here */
    return _mkdir(path);
}

#define aligned_alloc(a, s) ijim_win_aligned_alloc((a), (s))
/* NB: the macro below rewrites every free() in OUR TUs only. It is inert
 * for stdlib internals and never compiled on Linux (_WIN32 gate). */
#define free(q) ijim_win_free((q))
/* POSIX two-arg mkdir(p,mode) -> one-arg _mkdir; census proved EVERY call
 * site in src/front_end/tests uses the two-arg form. */
#define mkdir(p, m) ijim_win_mkdir2((p), (unsigned)(m))

/* [winBringupWIN573 / winStdioFlushWP577] Crash forensics vs throughput —
 * CONDITIONAL stdout policy. WIN573's original law forced _IONBF for the whole
 * process so a hard fault could never swallow a witness tail. WP577 measured
 * the price (wp577_stdio_microbench.{c,sh}, this repo's winport lane tool dir;
 * host stage dir Y:\ is SMB \\unraid\cache_drive, so EVERY stdout WriteFile pays a
 * network round-trip ~20-80 ms): forcing unbuffered costs minutes per 15k-line
 * leg (emit_ms 356,094 vs 0), and the constructor was ALSO already INERT at
 * leg time because main()'s WB550 install calls setvbuf(_IOFBF, 32 MiB) AFTER
 * all constructors with nothing having touched stdout before it — UCRT honours
 * the later call (mimic-mode receipt emit_ms=0). New policy mirrors Linux:
 *   - DEFAULT: no early setvbuf here; main() installs the same big _IOFBF
 *     arena it uses on Linux, and the forensic property is guaranteed BY
 *     CONSTRUCTION instead of by buffering state: the VEH reporter flushes
 *     stdout BEFORE printing its fault report (ijim_win_veh, os_green), every
 *     cap/refusal/death path self-flushes (WB550 law), exit() drains stdio on
 *     orderly exits, and mid-run delivery cadence rides the tick-keyed
 *     boundaries widened for this platform in witness_buffer_wb550.h.
 *   - SENTINEL IJIM_WIN_UNBUFFERED_STDOUT=1 (_DBG class): legacy whole-process
 *     _IONBF, honoured HERE and at main()'s composition root so arming buys
 *     the exact pre-WP577 behaviour on both halves of the policy. */
__attribute__((constructor(101))) static void ijim_win_stdout_policy(void)
{
    if (getenv("IJIM_WIN_UNBUFFERED_STDOUT"))
        setvbuf(stdout, NULL, _IONBF, 0);
}

/* [winBringupWIN573] Crash forensics lives EXACTLY ONCE in ijim_os_green.c
 * (a per-TU copy here would register hundreds of vectored handlers). */

/* ------------------------------------------------------------------ *
 * [winBringupWIN573] RAW setjmp/longjmp twins — THE Windows escape law.
 * UCRT longjmp performs an OS stack unwind (_CallSettingFrame -> RtlUnwind
 * chain walk) which cannot cross our green-thread fiber stacks; every
 * substrate escape seam (g_step_exit et al.) relies on Linux "install
 * registers and go" semantics. These twins provide exactly that with the
 * SAME jmp_buf type and call signature, so no substrate call-site changes.
 * Pure file-scope asm (no compiler frame interaction). Slots:
 *   buf[0..5]=rbx,rbp,r12..r15  buf[6]=resume rsp slot addr basis
 *   buf[7]=return rip.  No signal-mask save (substrate ratifies zero
 * dispositions anyway).
 * ------------------------------------------------------------------ */
#include <setjmp.h>
/* [winBringupWIN573] Definitions live EXACTLY ONCE in ijim_os_green.c
 * (single TU in libijim_os_green.a, always linked into ijim_v2_exec);
 * every other TU sees only these externs + the wrappers/macros below. */
extern unsigned long __attribute__((noreturn)) ijim_raw_longjmp_fn(void *b, unsigned long v);
extern unsigned long ijim_raw_setjmp_fn(void *b);

/* Fiber-boundary escape law (measured 2026-11-29): a raw register-install
 * jump OUT of a fiber leaves the TEB carrying the FIBER's StackBase/Limit;
 * deep driver-side recursion then probes against wrong bounds and NT raises
 * STATUS_STACK_OVERFLOW (exit 0xC00000FD). AND SwitchToFiber NEVER returns
 * into the calling point of the escaped-from fiber — it lands the OWNER
 * fiber wherever IT last suspended (inside ijim_os_green_run). So a cross-
 * fiber escape DEFERS: stash {buf,val} in module globals, SwitchToFiber to
 * the owner; run()'s post-switch hook fires the register install there —
 * correct TEB limits, same post-setjmp continuation Linux gives. setjmp
 * stamps its owning-fiber cookie at BYTE OFFSET 80 of jmp_buf (the raw twin in
 * ijim_os_green.c owns bytes 0..79 = integer nonvolatile set + rsp/rip and
 * bytes 96..255 = XMM6-XMM15 [winDivForkDIV575]; UCRT jmp_buf is 256 bytes
 * 16-aligned under mingw-w64, asserted at that definition site). */
#define IJIM_JB_FIBER_OFF 80
#define IJIM_JB_FIBER(b)  (*(void **)((char *)(void *)(b) + IJIM_JB_FIBER_OFF))
extern void ijim_green_defer_escape(void *b, unsigned long v); /* os_green   */
/* [winEscapeClassWESC580] In-fiber self-unwind hook: after the stash, while
 * STILL inside the escaping fiber, retract to green_fiber_cb's loop pad when
 * (and only when) this is an armed green-body escape destined for the driver;
 * returns 0 without jumping otherwise and the legacy path below runs VERBATIM.
 * Law-4 invariant preserved: every register install stays INSIDE its owning
 * context — here the escaping body installs onto its OWN stack. No FIBER
 * object or TEB field is ever touched from outside. */
extern int ijim_green_try_selfunwind(void *own);               /* os_green   */
extern void ijim_wf_stderr(const char *s);                     /* os_green   */
extern void *ijim_green_current_driver(void);                  /* os_green   */
extern int ijim_esc_marks;                                     /* os_green   */
__attribute__((always_inline)) static inline int ijim_win_setjmp(jmp_buf b)
{
    int r = (int)ijim_raw_setjmp_fn((void *)b);
    void *cf = GetCurrentFiber();   /* unconverted threads return a TEB      */
    IJIM_JB_FIBER(b) =
        ((uintptr_t)cf >= 0x10000u) ? cf : NULL;   /* sentinel garbage -> NULL*/
    return r;
}
__attribute__((always_inline)) static inline void
ijim_win_longjmp(jmp_buf b, unsigned long v)
{
    void *cur = GetCurrentFiber();
    void *own = IJIM_JB_FIBER(b);
    if ((uintptr_t)cur < 0x10000u) cur = NULL;              /* sentinel wash  */
    if ((uintptr_t)own < 0x10000u) own = NULL;              /* measured 2026-  */
    if (!own && cur) own = ijim_green_current_driver(); /* pre-cvt stamp->drv */
    if (ijim_esc_marks > 0) {
        ijim_esc_marks--;
        fprintf(stderr, "[wf] ESC b=%p cur=%p own=%p v=%lu\n",
                (void *)(b), cur, own, (unsigned long)v);
        fflush(stderr);
    }
    if (!own || !cur || own == cur) {          /* same-fiber: direct install */
        ijim_raw_longjmp_fn((void *)b, v);
        for (;;) ;                              /* noreturn guard            */
    }
    ijim_green_defer_escape((void *)b, v);      /* stash + caller switches   */
    ijim_green_try_selfunwind(own);             /* [wesc580] may install & GO */
    SwitchToFiber(own);                         /* INSIDE on own stack; when  */
    /* it returns 0 the legacy path below runs VERBATIM (BAD-RESUME law).    */
    ijim_wf_stderr("[wf] BAD-RESUME parked fiber\n"); /* resumed post-escape */
    for (;;) ;                                  /* park: never corrupt state */
}

#define setjmp(b)         ijim_win_setjmp(b)
#define longjmp(b, v)     ijim_win_longjmp((b), (unsigned long)(v))

#endif /* !IJIM_WINPORT_THIRD_PARTY_TU ([winGpuBackendWGB583] third-party gate) */

/* ------------------------------------------------------------------ *
 * [winGpuBackendWGB583] DE-POISONING, SCOPED TO THE ONE TU THAT MUST SEE THE SDK
 *
 * Measured facts behind this shape:
 *   - leg wgb_real2: <windows.h> poisons uppercase identifiers. A pragma probe
 *     compiled by this exact toolchain (/tmp/opencode/wgb/macprobe2.cpp, 116
 *     candidate names) shows these becoming macros after it: CALLBACK CDECL
 *     CONST DECLSPEC_SELECTANY DELETE ERROR FALSE FAR FASTCALL FORCEINLINE IN
 *     NEAR NO_ERROR NTAPI NULL OPTIONAL OUT PASCAL TEXT THIS TRUE WAIT_OBJECT_0
 *     WAIT_TIMEOUT WINAPI. CONST was fatal first (glslang's token enum begins
 *     `CONST = 258`, cascading 836 errors through Scan.cpp).
 *   - leg wgb_real3: giving marked TUs NO windows.h at all lets every pure
 *     third-party tree compile clean (they include what they need themselves).
 *   - leg wgb_real4: giving ALL marked TUs windows.h EARLY is worse than not
 *     giving it: granite-volk / granite-util logging then fail 96x with
 *     'FORCEINLINE' does not name a type, because pre-including the SDK under
 *     WIN32_LEAN_AND_MEAN changes what their own later SDK includes deliver.
 * So the SDK include plus its undef storm is confined to the single combination
 * that genuinely needs an SDK symbol from winport itself: a marked TU that also
 * opted into the spike allocator below (in practice exactly
 * src/l2_substrate/rdp_backend/rdp_be_impl.cpp). That TU is PROVEN safe to
 * receive windows.h early: leg wgb_real3 compiled it with the full engine
 * surface (which includes windows.h) as far as :2333 without any SDK-macro
 * complaint — only std::free/member-free collisions were left there, and those
 * are exactly what the marker removes. Undefs cover only identifier-SHAPED
 * poisons; calling-convention decorations (WINAPI/NTAPI/CDECL/PASCAL/CALLBACK/
 * FASTCALL) and value macros stay defined.
 * NOTE: the earlier draft of this block ALSO broke every engine TU through a
 * self-inflicted comment terminator (a star-slash pair typed inside this very
 * kind of prose closes the block early); disclosed in the lane doc, caught by
 * reading build logs instead of guessing.
 *
 * [winRealArmWRA596] RETIRED 2026-11-30: the SPIKE posix_memalign allocator
 * that used to live at the bottom of this block is GONE. Its whole reason for
 * existing was to let the arming ladder be walked while the real fix was
 * fenced out of reach; the real fix has now LANDED in the adapter itself
 * (src/l2_substrate/rdp_backend/rdp_be_impl.cpp, hunk D: file-local
 * rd_alloc_aligned/rd_free_aligned using _aligned_malloc/_aligned_free under
 * _WIN32, posix_memalign/std::free under POSIX), which honours the
 * allocator pairing law the spike deliberately violated. The CMake option
 * IJIM_WGB583_SPIKE_POSIX_MEMALIGN now hard-refuses to enable anything.
 * What REMAINS here is only the POSIX env glue below, which is unrelated to
 * allocation and is needed by every marked TU that calls setenv().
 * ------------------------------------------------------------------ */
#ifdef IJIM_WINPORT_THIRD_PARTY_TU
#include <stdio.h>      /* WIN32_LEAN_AND_MEAN suppresses these from windows.h */
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

/* ------------------------------------------------------------------ *
 * [winGpuBackendWGB583] POSIX ENV GLUE — measured mingw gap.
 * `grep -r setenv /usr/share/mingw-w64/include/` finds NOTHING but fenv.h's
 * fesetenv, and `_putenv_s` lives only in sec_api/stdlib_s.h; the exported C
 * surface this toolchain actually declares is `_putenv("NAME=value")`
 * (/usr/share/mingw-w64/include/stdlib.h:609). Leg wgb_real5 hit exactly one
 * error for the whole REAL backend after every other layer was cleared:
 *   rdp_be_impl.cpp:2266/:2267/:2283  error: 'setenv' was not declared ...
 * Those three calls are how the adapter pins upstream's determinism switches
 * (PARALLEL_RDP_FORCE_SYNC_SHADER, PARALLEL_RDP_SINGLE_THREADED_COMMAND) and,
 * on Linux, defaults the ICD to lavapipe — i.e. pure host plumbing, no guest
 * value derives from them. A plain static-inline function under the POSIX name
 * needs NO macro, so it cannot poison any identifier; scoped inside this
 * marker branch because foreign trees either have their own or do not call it.
 * ------------------------------------------------------------------ */
static __inline__ int setenv(const char *name_, const char *value_, int overwrite_)
{
    size_t ln_, lv_;
    char buf_[512];
    if (!name_ || !value_) { errno = EINVAL; return -1; }
    if (!overwrite_ && getenv(name_)) return 0;      /* POSIX overwrite law    */
    ln_ = strlen(name_); lv_ = strlen(value_);
    if (ln_ + lv_ + 2u > sizeof buf_) { errno = E2BIG; return -1; }
    memcpy(buf_, name_, ln_);
    buf_[ln_] = '=';
    memcpy(buf_ + ln_ + 1u, value_, lv_ + 1u);
    return _putenv(buf_);
}

/* ------------------------------------------------------------------ *
 * [winGpuBackendWGB583] SPIKE-CLASS posix_memalign COMPAT — RETIRED, DELETED
 *
 * WHAT USED TO BE HERE, AND WHY IT IS GONE (winRealArmWRA596, 2026-11-30):
 * WGB583 shipped an opt-in VirtualAlloc-backed posix_memalign whose teardown
 * law was WRONG BY CONSTRUCTION (the caller frees through std::free(), which
 * cannot release VirtualAlloc memory). It existed only because the call sites
 * were fenced away from that lane. The fence is gone and the REAL cure has
 * LANDED where it always belonged:
 *   src/l2_substrate/rdp_backend/rdp_be_impl.cpp  hunk D
 *     rd_alloc_aligned() / rd_free_aligned()  — _WIN32: _aligned_malloc /
 *     _aligned_free (a genuinely paired allocator at the 64 KiB alignment the
 *     VK_EXT_external_memory_host import law requires; measured driver floor
 *     is 4096, docs/winWsiProbeWWSP587 §3, so 64 KiB over-satisfies it),
 *     POSIX: posix_memalign / std::free, i.e. the pre-existing behaviour.
 * Deleting the spike is the honest disposition: leaving a wrong-teardown
 * allocator switchable at all is a loaded gun pointed at any future pin leg,
 * and the switch no longer buys anything. The CMake option of the same name
 * now FATAL_ERRORs if anyone tries to turn it on, so a stale script cannot
 * silently half-work.
 * ------------------------------------------------------------------ */
#ifdef IJIM_WGB583_SPIKE_POSIX_MEMALIGN
#error "IJIM_WGB583_SPIKE_POSIX_MEMALIGN was RETIRED by winRealArmWRA596: the paired _WIN32 allocator lives in rdp_be_impl.cpp hunk D (rd_alloc_aligned/_aligned_malloc). Remove the flag; it has no effect and its old teardown was wrong by construction."
#endif

#endif /* IJIM_WINPORT_THIRD_PARTY_TU (SDK-depoison / POSIX-env glue block)   */

#endif /* _WIN32 */
#endif /* IJIM_WINPORT_H */
