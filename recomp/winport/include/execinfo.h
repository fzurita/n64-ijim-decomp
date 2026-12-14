/* [winBringupWIN573] winport/include/execinfo.h — glibc <execinfo.h> stand-in
 * resolved ONLY by cross builds whose include path prepends winport/include.
 * Windows has no glibc backtrace(); rather than fabricate frames we return
 * ZERO frames and emit one honest refusal notice per call onto STDERR only
 * (stdout witness streams stay unpolluted, Linux legs never see this file).
 */
#ifndef IJIM_WINPORT_EXECINFO_H
#define IJIM_WINPORT_EXECINFO_H
#include <stdio.h>
#include <stddef.h>

static __inline__ int backtrace(void **buffer, int max_size)
{
    (void)buffer; (void)max_size;
    fprintf(stderr, "[winport] execinfo backtrace: NO WINDOWS HOST BACKEND "
                    "(frames returned: 0)\n");
    return 0;
}

static __inline__ char **backtrace_symbols(void *const *buffer, int size)
{
    (void)buffer; (void)size;
    fprintf(stderr, "[winport] execinfo backtrace_symbols: NO WINDOWS HOST "
                    "BACKEND (returned NULL)\n");
    return NULL;
}

static __inline__ void backtrace_symbols_fd(void *const *buffer, int size, int fd)
{
    (void)buffer; (void)size; (void)fd;
    fprintf(stderr, "[winport] execinfo backtrace_symbols_fd: NO WINDOWS HOST "
                    "BACKEND\n");
}

#endif /* IJIM_WINPORT_EXECINFO_H */
