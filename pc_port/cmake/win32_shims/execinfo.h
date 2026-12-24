/* Win32 MinGW <execinfo.h> shim (used only by cross toolchain via -isystem). */
#ifndef IJIM_WIN32_SHIM_EXECINFO_H
#define IJIM_WIN32_SHIM_EXECINFO_H

#include <stdio.h>
#include <stddef.h>

static __inline__ int backtrace(void **buffer, int max_size)
{
    (void)buffer;
    (void)max_size;
    return 0;
}

static __inline__ char **backtrace_symbols(void *const *buffer, int size)
{
    (void)buffer;
    (void)size;
    return NULL;
}

static __inline__ void backtrace_symbols_fd(void *const *buffer, int size, int fd)
{
    (void)buffer;
    (void)size;
    (void)fd;
}

#endif /* IJIM_WIN32_SHIM_EXECINFO_H */
