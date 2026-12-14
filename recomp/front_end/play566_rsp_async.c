/* [playableDrive] Interactive-only parallel pure-LLE RSP worker thread.
 *
 * Lives in front_end/ alongside play566_interact.c and play566_audio.c so
 * src/rsp_exec/ stays 100% single-threaded and pthread-free for all headless,
 * deterministic era, and ctest binaries.
 *
 * Runs the EXACT same pure-LLE RSP JIT/interpreter loop inside
 * ijim_rspexec_run_async_chunk() on a dedicated persistent POSIX thread
 * (Core #2) concurrently with the VR4300 CPU (Core #1) and the ParaLLEl-RDP
 * Vulkan worker (Core #3). Zero HLE. */
#include "play566_rsp_async.h"
#include "rsp_exec/ijim_rspexec.h"

#ifndef _WIN32
#include <pthread.h>
#include <stdatomic.h>
#include <stdlib.h>

#define P566_RSP_CHUNK_CYCLES   262144ll
#define P566_RSP_MAX_LEAD_TICKS 160000ull

static _Thread_local int g_tls_worker = 0;
static int               g_inited = 0;
static int               g_active = 0;     /* Core #1 only */
static pthread_t         g_thr;
static pthread_mutex_t   g_mtx = PTHREAD_MUTEX_INITIALIZER;
static pthread_cond_t    g_work_cv = PTHREAD_COND_INITIALIZER;
static pthread_cond_t    g_done_cv = PTHREAD_COND_INITIALIZER;
static int               g_cmd = 0;        /* 0=idle, 1=run, 2=quit */
static int               g_waiter = 0;
static atomic_int        g_busy = 0;
static volatile int      g_cancel = 0;
static uint64_t          g_start_tick = 0;
static uint64_t          g_done_tick = 0;

static void *worker_main(void *arg)
{
    (void)arg;
    g_tls_worker = 1;
    pthread_mutex_lock(&g_mtx);
    for (;;) {
        while (g_cmd == 0)
            pthread_cond_wait(&g_work_cv, &g_mtx);
        if (g_cmd == 2) break;
        pthread_mutex_unlock(&g_mtx);

        uint64_t dt = g_start_tick;
        (void)ijim_rspexec_run_async_chunk(P566_RSP_CHUNK_CYCLES, &g_cancel, &dt);
        g_done_tick = dt;

        pthread_mutex_lock(&g_mtx);
        g_cmd = 0;
        atomic_store_explicit(&g_busy, 0, memory_order_release);
        if (g_waiter)
            pthread_cond_signal(&g_done_cv);
    }
    pthread_mutex_unlock(&g_mtx);
    return NULL;
}

static void hook_launch(uint64_t start_tick)
{
    if (!g_inited) {
        if (pthread_create(&g_thr, NULL, worker_main, NULL) != 0)
            return;
        g_inited = 1;
    }
    g_start_tick = start_tick;
    g_done_tick  = start_tick;
    g_cancel     = 0;
    g_active     = 1;
    atomic_store_explicit(&g_busy, 1, memory_order_release);

    pthread_mutex_lock(&g_mtx);
    g_cmd = 1;
    pthread_cond_signal(&g_work_cv);
    pthread_mutex_unlock(&g_mtx);
}

static void hook_sync(int cancel)
{
    if (g_tls_worker || !g_active) return;
    if (atomic_load_explicit(&g_busy, memory_order_acquire) != 0) {
        if (cancel) g_cancel = 1;
        pthread_mutex_lock(&g_mtx);
        g_waiter = 1;
        while (g_cmd != 0)
            pthread_cond_wait(&g_done_cv, &g_mtx);
        g_waiter = 0;
        pthread_mutex_unlock(&g_mtx);
        (void)atomic_load_explicit(&g_busy, memory_order_acquire);
    }
    g_active = 0;
}

static int hook_is_active(void) { return g_active; }
static int hook_is_worker(void) { return g_tls_worker; }
static int hook_is_busy(void)
{
    return atomic_load_explicit(&g_busy, memory_order_acquire) != 0;
}
static uint64_t hook_done_tick(void)  { return g_done_tick; }
static uint64_t hook_start_tick(void) { return g_start_tick; }

static int hook_next_tick(uint64_t now, uint64_t *out_tick)
{
    if (!g_active) return 0;
    if (atomic_load_explicit(&g_busy, memory_order_acquire) != 0) {
        uint64_t horizon = now + 4096ull;
        uint64_t cap = g_start_tick + P566_RSP_MAX_LEAD_TICKS;
        if (horizon > cap) horizon = cap;
        if (out_tick) *out_tick = horizon;
        return 1;
    }
    uint64_t dt = g_done_tick;
    if (out_tick) *out_tick = (now < dt) ? dt : now;
    return 1;
}

static const ijim_rspexec_async_hooks_t g_hooks = {
    hook_launch,
    hook_sync,
    hook_is_active,
    hook_is_worker,
    hook_is_busy,
    hook_done_tick,
    hook_start_tick,
    hook_next_tick
};

void play566_rsp_async_arm(void)
{
    static int s_atexit_reg = 0;
    if (!s_atexit_reg) {
        atexit(play566_rsp_async_shutdown);
        s_atexit_reg = 1;
    }
    ijim_rspexec_install_async_hooks(&g_hooks);
}

void play566_rsp_async_shutdown(void)
{
    ijim_rspexec_async_sync();
    ijim_rspexec_install_async_hooks(NULL);
    if (!g_inited) return;
    pthread_mutex_lock(&g_mtx);
    g_cmd = 2;
    pthread_cond_signal(&g_work_cv);
    pthread_mutex_unlock(&g_mtx);
    pthread_join(g_thr, NULL);
    g_inited = 0;
}
#else /* _WIN32 */
#ifndef WIN32_LEAN_AND_MEAN
#define WIN32_LEAN_AND_MEAN
#endif
#include <windows.h>
#include <stdlib.h>

#define P566_RSP_CHUNK_CYCLES   262144ll
#define P566_RSP_MAX_LEAD_TICKS 160000ull

static DWORD             g_worker_tid = 0;
static int               g_inited = 0;
static int               g_active = 0;
static HANDLE            g_thr = NULL;
static CRITICAL_SECTION  g_cs;
static CONDITION_VARIABLE g_work_cv;
static CONDITION_VARIABLE g_done_cv;
static int               g_sync_inited = 0;
static int               g_cmd = 0;        /* 0=idle, 1=run, 2=quit */
static int               g_waiter = 0;
static volatile LONG     g_busy = 0;
static volatile int      g_cancel = 0;
static uint64_t          g_start_tick = 0;
static uint64_t          g_done_tick = 0;

static DWORD WINAPI worker_main(LPVOID arg)
{
    (void)arg;
    g_worker_tid = GetCurrentThreadId();
    EnterCriticalSection(&g_cs);
    for (;;) {
        while (g_cmd == 0)
            SleepConditionVariableCS(&g_work_cv, &g_cs, INFINITE);
        if (g_cmd == 2) break;
        LeaveCriticalSection(&g_cs);

        uint64_t dt = g_start_tick;
        (void)ijim_rspexec_run_async_chunk(P566_RSP_CHUNK_CYCLES, &g_cancel, &dt);
        g_done_tick = dt;

        EnterCriticalSection(&g_cs);
        g_cmd = 0;
        InterlockedExchange(&g_busy, 0);
        if (g_waiter)
            WakeConditionVariable(&g_done_cv);
    }
    LeaveCriticalSection(&g_cs);
    return 0;
}

static void hook_launch(uint64_t start_tick)
{
    if (!g_sync_inited) {
        InitializeCriticalSection(&g_cs);
        InitializeConditionVariable(&g_work_cv);
        InitializeConditionVariable(&g_done_cv);
        g_sync_inited = 1;
    }
    if (!g_inited) {
        g_thr = CreateThread(NULL, 0, worker_main, NULL, 0, NULL);
        if (!g_thr)
            return;
        g_inited = 1;
    }
    g_start_tick = start_tick;
    g_done_tick  = start_tick;
    g_cancel     = 0;
    g_active     = 1;
    InterlockedExchange(&g_busy, 1);

    EnterCriticalSection(&g_cs);
    g_cmd = 1;
    WakeConditionVariable(&g_work_cv);
    LeaveCriticalSection(&g_cs);
}

static void hook_sync(int cancel)
{
    if ((g_worker_tid && GetCurrentThreadId() == g_worker_tid) || !g_active) return;
    if (__atomic_load_n(&g_busy, __ATOMIC_ACQUIRE) != 0) {
        if (cancel) g_cancel = 1;
        EnterCriticalSection(&g_cs);
        g_waiter = 1;
        while (g_cmd != 0)
            SleepConditionVariableCS(&g_done_cv, &g_cs, INFINITE);
        g_waiter = 0;
        LeaveCriticalSection(&g_cs);
    }
    g_active = 0;
}

static int hook_is_active(void) { return g_active; }
static int hook_is_worker(void) { return g_inited && g_worker_tid && GetCurrentThreadId() == g_worker_tid; }
static int hook_is_busy(void)
{
    return __atomic_load_n(&g_busy, __ATOMIC_ACQUIRE) != 0;
}
static uint64_t hook_done_tick(void)  { return g_done_tick; }
static uint64_t hook_start_tick(void) { return g_start_tick; }

static int hook_next_tick(uint64_t now, uint64_t *out_tick)
{
    if (!g_active) return 0;
    if (__atomic_load_n(&g_busy, __ATOMIC_ACQUIRE) != 0) {
        uint64_t horizon = now + 4096ull;
        uint64_t cap = g_start_tick + P566_RSP_MAX_LEAD_TICKS;
        if (horizon > cap) horizon = cap;
        if (out_tick) *out_tick = horizon;
        return 1;
    }
    uint64_t dt = g_done_tick;
    if (out_tick) *out_tick = (now < dt) ? dt : now;
    return 1;
}

static const ijim_rspexec_async_hooks_t g_hooks = {
    hook_launch,
    hook_sync,
    hook_is_active,
    hook_is_worker,
    hook_is_busy,
    hook_done_tick,
    hook_start_tick,
    hook_next_tick
};

void play566_rsp_async_arm(void)
{
    static int s_atexit_reg = 0;
    if (!s_atexit_reg) {
        atexit(play566_rsp_async_shutdown);
        s_atexit_reg = 1;
    }
    ijim_rspexec_install_async_hooks(&g_hooks);
}

void play566_rsp_async_shutdown(void)
{
    ijim_rspexec_async_sync();
    ijim_rspexec_install_async_hooks(NULL);
    if (!g_inited) return;
    EnterCriticalSection(&g_cs);
    g_cmd = 2;
    WakeConditionVariable(&g_work_cv);
    LeaveCriticalSection(&g_cs);
    WaitForSingleObject(g_thr, INFINITE);
    CloseHandle(g_thr);
    g_thr = NULL;
    g_worker_tid = 0;
    g_inited = 0;
}
#endif
