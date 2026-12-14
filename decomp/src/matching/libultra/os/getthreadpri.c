/* MATCHING TIER-1 C FUNCTION: osGetThreadPri (legacy: os_get_thread_pri) @ 0x400406c0 (24 B, profile=ido53_o2_mul) */
/* libultra: src/os/getthreadpri.c (osGetThreadPri) */
#include "types.h"

typedef struct OSThread_s {
    F5Ptr32 next;
    s32 priority;
} OSThread;

extern F5_PTR_CELL(OSThread) os_running_thread;
s32 osGetThreadPri(OSThread *thread)
{
  if (thread == 0) {
    thread = F5_PTR_GET(os_running_thread, OSThread);
  }
  return thread->priority;
}
