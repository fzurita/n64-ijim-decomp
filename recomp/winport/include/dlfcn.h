/* [winGpuBackendWGB583] mingw-w64 dlfcn.h stand-in — ADDITIVE host-plumbing
 * compat header, discovered by leg wgb_real1: the REAL RDP backend adapter
 * (src/l2_substrate/rdp_backend/rdp_be_impl.cpp:39 `#include <dlfcn.h>`, used
 * by its dlopen'd Xlib ABI shim, and by Granite's optional dynamic loaders)
 * needs POSIX dl* symbols, which mingw-w64 does NOT ship. This file lives in
 * winport/include/, which ONLY the cross toolchain puts on the include path
 * (`-isystem <root>/winport/include` set in cmake/toolchain-mingw-posix.cmake),
 * so a native Linux configure can never observe it: glibc's real <dlfcn.h>
 * wins there because this directory is simply absent from that search path.
 *
 * Semantics deliberately mirror what our callers actually use:
 *   - dlopen(name, flags): name is a soname such as "libX11.so.6" or "vulkan-1".
 *     We try LoadLibraryA(name) verbatim; a POSIX soname has no Win32 analogue,
 *     so those loads FAIL HONESTLY (return NULL) exactly like dlopen() failing
 *     on a missing library — callers already have named-refusal paths for that
 *     (e.g. "xlib-shim: ..."), we fabricate nothing.
 *   - dlsym(handle, symbol): GetProcAddress. RTLD_DEFAULT resolves against the
 *     main executable image.
 *   - dlclose(): FreeLibrary (we never refcount-imported DLLs ourselves).
 *   - dlerror(): last GetLastError() formatted once, cleared per call, matching
 *     the "NULL means success, one-shot message" contract our callers use.
 * Nothing here touches guest-visible semantics; no guest value derives from it.
 */
#ifndef IJIM_WINPORT_DLFCN_H
#define IJIM_WINPORT_DLFCN_H

#include <windows.h>
#include <stdio.h>      /* snprintf for the one-shot dlerror() message          */
#include <string.h>     /* memcpy for the one-shot dlerror() handoff            */

#ifdef __cplusplus
extern "C" {
#endif

#define RTLD_LAZY    0x0001u
#define RTLD_NOW     0x0002u
#define RTLD_GLOBAL  0x0004u
#define RTLD_LOCAL   0x0008u
#define RTLD_NEXT    ((void *)0x0010u)   /* unsupported: always fails to resolve */
#define RTLD_DEFAULT ((void *)0x0020u)

/* One-shot error message buffer, thread-affinity unmanaged: every existing
 * caller is single-threaded at its load point (adapter arm / platform init). */
static char ijim_win_dl_msg[256];

static inline void *dlopen(const char *filename, int flags)
{
    HMODULE h;
    (void)flags;
    ijim_win_dl_msg[0] = '\0';
    if (!filename)
        return (void *)GetModuleHandleA(NULL);
    h = LoadLibraryExA(filename, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!h)
        h = LoadLibraryA(filename);          /* bare name: default search order */
    if (!h) {
        snprintf(ijim_win_dl_msg, sizeof ijim_win_dl_msg,
                 "LoadLibrary(\"%s\") failed: GetLastError=%lu",
                 filename ? filename : "(null)", (unsigned long)GetLastError());
        return NULL;
    }
    return (void *)h;
}

static inline void *dlsym(void *handle, const char *symbol)
{
    FARPROC p;
    ijim_win_dl_msg[0] = '\0';
    if (!handle || handle == RTLD_NEXT) {
        snprintf(ijim_win_dl_msg, sizeof ijim_win_dl_msg,
                 "dlsym(%s): unsupported handle on Win32", symbol ? symbol : "?");
        return NULL;
    }
    if (handle == RTLD_DEFAULT)
        return (void *)GetProcAddress(GetModuleHandleA(NULL), symbol);
    p = GetProcAddress((HMODULE)handle, symbol);
    if (!p)
        snprintf(ijim_win_dl_msg, sizeof ijim_win_dl_msg,
                 "GetProcAddress(%s) failed: GetLastError=%lu",
                 symbol ? symbol : "?", (unsigned long)GetLastError());
    return (void *)p;
}

static inline int dlclose(void *handle)
{
    if (!handle || handle == RTLD_DEFAULT || handle == RTLD_NEXT)
        return 0;                            /* nothing we own */
    return FreeLibrary((HMODULE)handle) ? 0 : 1;
}

static inline char *dlerror(void)
{
    static char ijim_win_dl_returned[sizeof ijim_win_dl_msg];
    if (ijim_win_dl_msg[0] == '\0')
        return NULL;
    /* POSIX one-shot contract: hand back the message AND reset the source, so
     * a second dlerror() with no intervening failure reports success. */
    memcpy(ijim_win_dl_returned, ijim_win_dl_msg, sizeof ijim_win_dl_returned);
    ijim_win_dl_msg[0] = '\0';
    return ijim_win_dl_returned;
}

#ifdef __cplusplus
}
#endif

/* stdio/string are needed by the formatter above; both are included explicitly
 * at the top so this header stays self-sufficient when included first. */

#endif /* IJIM_WINPORT_DLFCN_H */
