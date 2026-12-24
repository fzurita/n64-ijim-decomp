/* Win32 MinGW <dlfcn.h> shim (used only by cross toolchain via -isystem). */
#ifndef IJIM_WIN32_SHIM_DLFCN_H
#define IJIM_WIN32_SHIM_DLFCN_H

#include <windows.h>
#include <stdio.h>
#include <string.h>

#ifdef __cplusplus
extern "C" {
#endif

#define RTLD_LAZY    0x0001u
#define RTLD_NOW     0x0002u
#define RTLD_GLOBAL  0x0004u
#define RTLD_LOCAL   0x0008u
#define RTLD_NEXT    ((void *)0x0010u)
#define RTLD_DEFAULT ((void *)0x0020u)

static char pc_win_dl_msg[256];

static inline void *dlopen(const char *filename, int flags)
{
    HMODULE h;
    (void)flags;
    pc_win_dl_msg[0] = '\0';
    if (!filename)
        return (void *)GetModuleHandleA(NULL);
    h = LoadLibraryExA(filename, NULL, LOAD_WITH_ALTERED_SEARCH_PATH);
    if (!h)
        h = LoadLibraryA(filename);
    if (!h) {
        snprintf(pc_win_dl_msg, sizeof pc_win_dl_msg,
                 "LoadLibrary(\"%s\") failed: GetLastError=%lu",
                 filename, (unsigned long)GetLastError());
        return NULL;
    }
    return (void *)h;
}

static inline void *dlsym(void *handle, const char *symbol)
{
    FARPROC p;
    pc_win_dl_msg[0] = '\0';
    if (!handle || handle == RTLD_NEXT) {
        snprintf(pc_win_dl_msg, sizeof pc_win_dl_msg,
                 "dlsym(%s): unsupported handle on Win32", symbol ? symbol : "?");
        return NULL;
    }
    if (handle == RTLD_DEFAULT)
        return (void *)GetProcAddress(GetModuleHandleA(NULL), symbol);
    p = GetProcAddress((HMODULE)handle, symbol);
    if (!p)
        snprintf(pc_win_dl_msg, sizeof pc_win_dl_msg,
                 "GetProcAddress(%s) failed: GetLastError=%lu",
                 symbol ? symbol : "?", (unsigned long)GetLastError());
    return (void *)p;
}

static inline int dlclose(void *handle)
{
    if (!handle || handle == RTLD_DEFAULT || handle == RTLD_NEXT)
        return 0;
    return FreeLibrary((HMODULE)handle) ? 0 : 1;
}

static inline char *dlerror(void)
{
    static char returned[sizeof pc_win_dl_msg];
    if (pc_win_dl_msg[0] == '\0')
        return NULL;
    memcpy(returned, pc_win_dl_msg, sizeof returned);
    pc_win_dl_msg[0] = '\0';
    return returned;
}

#ifdef __cplusplus
}
#endif

#endif /* IJIM_WIN32_SHIM_DLFCN_H */
