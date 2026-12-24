/* pc_guestmem.c — see pc_guestmem.h for the mirror layout law.
 *
 * [pcWinDeploy] Windows backend: the POSIX memfd+mmap design maps 1:1
 * onto NT file mappings — one CreateFileMapping backing (2 GiB, pagefile
 * backed, demand-zero exactly like the sparse memfd) viewed at the same
 * fixed guest VAs via MapViewOfFileEx. KUSEG/KSEG0/KSEG1 stay aliases of
 * the same physical bytes, which is the entire point of the mirror.
 * The POSIX path below is byte-unchanged; WIN32 is compile-time fenced. */
#define _GNU_SOURCE
#include "pc_guestmem.h"

#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#else
#include <sys/mman.h>
#include <sys/stat.h>
#include <unistd.h>
#ifdef __linux__
#include <sys/personality.h>
#endif
#endif

#define PC_VA_BASE               0x40000000u
#define PC_VA_END                0xC0000000u
#define PC_PHYS_SIZE             0x80000000u /* sparse backing extent (2 GiB logical) */
#define PC_PHYS_ZERO             0x00000000u
#define PC_LOW_WINDOW_MIN_VA     0x00010000u
#define PC_LOW_WINDOW_SIZE       0x3FFF0000u
#define PC_KUSEG_BASE_VA         0x40000000u
#define PC_KUSEG_SIZE            0x40000000u
#define PC_KSEG0_BASE_VA         0x80000000u
#define PC_KSEG1_BASE_VA         0xA0000000u
#define PC_KSEG_SIZE             0x20000000u /* 512 MiB */
#define PC_U32_LOW_MASK          0xFFFFFFFFu
#define PC_WIN_KUSEG_COMMIT_SIZE 0x08000000u /* 128 MiB */
#define PC_WIN_KUSEG_RESERVE_VA  0x48000000u
#define PC_WIN_KUSEG_RESERVE_SZ  0x37FE0000u /* up to NT KUSER_SHARED_DATA 0x7FFE0000 */
#define PC_WIN_LOW_WINDOW_SIZE   0x0FFF0000u /* stops below 0x10000000 */
#define PC_BRK_MAX_SAFE_VA       0x18000000u /* leave headroom below 0x20000000 stack pool */
#define PC_PERS_QUERY            0xFFFFFFFFUL

void pc_guestmem_ensure_low_brk(char **argv)
{
#ifdef __linux__
    /* On Linux 6.10+, arch_randomize_brk() can place [heap] up to +1 GiB past
     * end_data (~0x01a5c000 -> up to ~0x41a5c000), colliding with our fixed
     * [0x20000000,0x30000000) fiber stack pool or [0x40000000,0xC0000000)
     * guest VA mirror. If the kernel placed brk at or above PC_BRK_MAX_SAFE_VA,
     * disable ASLR via personality(ADDR_NO_RANDOMIZE) and re-exec /proc/self/exe
     * once so brk starts deterministically right after end_data. */
    uintptr_t cur_brk = (uintptr_t)sbrk(0);
    if (cur_brk >= PC_BRK_MAX_SAFE_VA) {
        if (!getenv("IJIM_NO_ASLR_REEXEC") && argv && argv[0]) {
            int pers = personality(PC_PERS_QUERY);
            if (pers != -1 && !(pers & ADDR_NO_RANDOMIZE)) {
                if (personality((unsigned long)pers | ADDR_NO_RANDOMIZE) != -1) {
                    setenv("IJIM_NO_ASLR_REEXEC", "1", 1);
                    execv("/proc/self/exe", argv);
                }
            }
        }
    } else if (getenv("IJIM_NO_ASLR_REEXEC")) {
        unsetenv("IJIM_NO_ASLR_REEXEC");
    }
#else
    (void)argv;
#endif
}

#ifndef _WIN32
static int g_memfd = -1;

static int map_window(uint32_t va, uint32_t phys_off, size_t len, const char *tag)
{
    void *p = mmap((void *)(uintptr_t)va, len, PROT_READ | PROT_WRITE,
                   MAP_SHARED | MAP_FIXED, g_memfd, (off_t)phys_off);
    if (p == MAP_FAILED) {
        fprintf(stderr, "[pc_guestmem] mmap %s va=0x%08x len=0x%zx: %s\n",
                tag, va, len, strerror(errno));
        return -1;
    }
    return 0;
}
#else
static HANDLE g_mapping = NULL;

static int map_window(uint32_t va, uint32_t phys_off, size_t len, const char *tag)
{
    uint64_t off = phys_off;
    void *p = MapViewOfFileEx(g_mapping, FILE_MAP_WRITE,
                              (DWORD)(off >> 32), (DWORD)(off & PC_U32_LOW_MASK),
                              len, (LPVOID)(uintptr_t)va);
    if (!p) {
        fprintf(stderr, "[pc_guestmem] MapViewOfFileEx %s va=0x%08x "
                        "phys=0x%08x len=0x%zx: GetLastError=%lu\n",
                tag, va, phys_off, len, (unsigned long)GetLastError());
        return -1;
    }
    if (p != (void *)(uintptr_t)va) {
        fprintf(stderr, "[pc_guestmem] MapViewOfFileEx %s landed at %p, "
                        "want 0x%08x\n", tag, p, va);
        UnmapViewOfFile(p);
        return -1;
    }
    return 0;
}
#endif

int pc_guestmem_init(void)
{
#ifndef _WIN32
    if (g_memfd >= 0)
        return 0; /* idempotent */

    g_memfd = memfd_create("ijim_pcport_guestmem", MFD_CLOEXEC);
    if (g_memfd < 0) {
        fprintf(stderr, "[pc_guestmem] memfd_create: %s\n", strerror(errno));
        return -1;
    }
    if (ftruncate(g_memfd, (off_t)PC_PHYS_SIZE) != 0) {
        fprintf(stderr, "[pc_guestmem] ftruncate: %s\n", strerror(errno));
        return -1;
    }

    /* Reserve the whole guest window first so nothing else can land in it.
     * Use MAP_FIXED_NOREPLACE so a collision fails loudly with EEXIST instead
     * of silently mapping elsewhere and leaking a 2 GiB region with stale errno. */
    size_t reserve_len = (size_t)(PC_VA_END - PC_VA_BASE);
    void *r = mmap((void *)(uintptr_t)PC_VA_BASE, reserve_len, PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE | MAP_FIXED_NOREPLACE, -1, 0);
    if (r == MAP_FAILED || r != (void *)(uintptr_t)PC_VA_BASE) {
        int saved_errno = (r == MAP_FAILED) ? errno : EEXIST;
        if (r != MAP_FAILED) {
            munmap(r, reserve_len);
        }
        fprintf(stderr, "[pc_guestmem] reserve [0x%08x,+0x%zx) (brk=%p): %s\n",
                PC_VA_BASE, reserve_len, sbrk(0), strerror(saved_errno));
        return -1;
    }

    /* KUSEG low window [0x00010000,0x40000000): phys identity for the few
     * sub-0x40000000 data symbols (sym_00034d20 class). Below mmap_min_addr
     * (0x10000) stays unmapped; gen_data_symbols emits host-BSS shims there.
     * NOREPLACE + non-fatal: never clobber an existing low mapping. */
    {
        void *p = mmap((void *)(uintptr_t)PC_LOW_WINDOW_MIN_VA, PC_LOW_WINDOW_SIZE,
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_FIXED_NOREPLACE, g_memfd, (off_t)PC_LOW_WINDOW_MIN_VA);
        if (p == MAP_FAILED)
            fprintf(stderr, "[pc_guestmem] KUSEG-lo unavailable (%s); "
                            "low symbols fall back to host BSS shims\n",
                    strerror(errno));
    }
    /* KUSEG [0x40000000,0x80000000): physical identity (text/data segments). */
    if (map_window(PC_KUSEG_BASE_VA, PC_KUSEG_BASE_VA, PC_KUSEG_SIZE, "KUSEG") != 0)
        return -1;
    /* KSEG0 [0x80000000,0xA0000000): phys 0 (cached RAM view). */
    if (map_window(PC_KSEG0_BASE_VA, PC_PHYS_ZERO, PC_KSEG_SIZE, "KSEG0") != 0)
        return -1;
    /* KSEG1 [0xA0000000,0xC0000000): phys 0 again (uncached alias; MAP_FIXED
     * replaces the second half of the KSEG0-sized reservation span). */
    if (map_window(PC_KSEG1_BASE_VA, PC_PHYS_ZERO, PC_KSEG_SIZE, "KSEG1") != 0)
        return -1;

    fprintf(stderr, "[pc_guestmem] mirror installed: VA [0x%08x,0x%08x) "
                    "backed by %u MiB sparse memfd\n",
            PC_VA_BASE, PC_VA_END, (unsigned)(PC_PHYS_SIZE >> 20));
    return 0;
#else
    if (g_mapping)
        return 0; /* idempotent */

    /* Physical space aliased by KSEG0 [0x80000000,0xA0000000), KSEG1
     * [0xA0000000,0xC0000000), and KUSEG-lo [0x00010000,0x10000000) is
     * 512 MiB (0x20000000). On Windows x64:
     *   - KUSER_SHARED_DATA is permanently mapped by NT at 0x7FFE0000..0x7FFF0000,
     *     so KUSEG cannot span through 0x80000000 and must stop at 0x7FFE0000.
     *   - MapViewOfFileEx refuses to map over an existing VirtualAlloc(MEM_RESERVE)
     *     range (ERROR_INVALID_ADDRESS = 487), so KSEG0/KSEG1/KUSEG-lo map
     *     directly into free VA space without a prior VirtualAlloc.
     *   - KUSEG-lo stops at 0x10000000 so [0x20000000,0x30000000) stays free
     *     for pc_hle_thread's <2 GiB fiber stack pool. */
    const uint64_t kseg_size = (uint64_t)PC_KSEG_SIZE; /* 512 MiB */
    g_mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL,
                                   PAGE_READWRITE,
                                   (DWORD)(kseg_size >> 32),
                                   (DWORD)(kseg_size & PC_U32_LOW_MASK), NULL);
    if (!g_mapping) {
        fprintf(stderr, "[pc_guestmem] CreateFileMapping: GetLastError=%lu\n",
                (unsigned long)GetLastError());
        return -1;
    }

    /* KUSEG [0x40000000,0x7FFE0000): independent of KSEG0/KSEG1.
     * Commit [0x40000000,0x48000000) (128 MiB: covers main 0x40xxxxxx,
     * overlay 0x41xxxxxx, and RCP shadow MMIO 0x43..0x46xxxxxx; physical
     * RAM pages allocate lazily on first touch), and reserve the remainder
     * up to 0x7FFE0000 (right below NT KUSER_SHARED_DATA). */
    void *kuseg = VirtualAlloc((LPVOID)(uintptr_t)PC_KUSEG_BASE_VA, PC_WIN_KUSEG_COMMIT_SIZE,
                               MEM_RESERVE | MEM_COMMIT, PAGE_READWRITE);
    if (!kuseg || kuseg != (void *)(uintptr_t)PC_KUSEG_BASE_VA) {
        fprintf(stderr, "[pc_guestmem] VirtualAlloc KUSEG [0x40000000,+0x08000000): "
                        "GetLastError=%lu\n",
                (unsigned long)GetLastError());
        return -1;
    }
    (void)VirtualAlloc((LPVOID)(uintptr_t)PC_WIN_KUSEG_RESERVE_VA, PC_WIN_KUSEG_RESERVE_SZ,
                       MEM_RESERVE, PAGE_NOACCESS);

    /* KUSEG low window [0x00010000,0x10000000): phys identity for the few
     * sub-0x40000000 data symbols. Non-fatal if occupied; stops well below
     * the 0x20000000 fiber stack pool. */
    {
        uint64_t off = (uint64_t)PC_LOW_WINDOW_MIN_VA;
        void *p = MapViewOfFileEx(g_mapping, FILE_MAP_WRITE,
                                  (DWORD)(off >> 32), (DWORD)(off & PC_U32_LOW_MASK),
                                  PC_WIN_LOW_WINDOW_SIZE, (LPVOID)(uintptr_t)PC_LOW_WINDOW_MIN_VA);
        if (!p)
            fprintf(stderr, "[pc_guestmem] KUSEG-lo unavailable "
                            "(GetLastError=%lu); low symbols fall back to "
                            "host BSS shims\n",
                    (unsigned long)GetLastError());
        else if (p != (void *)(uintptr_t)PC_LOW_WINDOW_MIN_VA) {
            fprintf(stderr, "[pc_guestmem] KUSEG-lo landed at %p; ignoring\n", p);
            UnmapViewOfFile(p);
        }
    }
    /* KSEG0 [0x80000000,0xA0000000): phys 0 (cached RAM view). */
    if (map_window(PC_KSEG0_BASE_VA, PC_PHYS_ZERO, PC_KSEG_SIZE, "KSEG0") != 0)
        return -1;
    /* KSEG1 [0xA0000000,0xC0000000): phys 0 again (uncached alias).
     * NT file-mapping views share the backing store, so aliasing is exact. */
    if (map_window(PC_KSEG1_BASE_VA, PC_PHYS_ZERO, PC_KSEG_SIZE, "KSEG1") != 0)
        return -1;

    /* Pre-reserve [0x20000000,0x30000000) for pc_hle_thread's <2 GiB stack
     * pool BEFORE SDL3/Vulkan/audio drivers initialize and claim low VA space. */
    {
        extern void pc_hle_reserve_low_stack_pool(void);
        pc_hle_reserve_low_stack_pool();
    }

    fprintf(stderr, "[pc_guestmem] mirror installed: KUSEG [0x40000000,0x48000000) "
                    "+ KSEG0/KSEG1 [0x80000000,0xC0000000) backed by 512 MiB mapping\n");
    return 0;
#endif
}

int pc_load_segment(const char *rom_path, uint64_t rom_offset,
                    uint32_t guest_va, size_t size, pc_swap_mode_t swap)
{
#ifndef _WIN32
    if (g_memfd < 0) {
#else
    if (!g_mapping) {
#endif
        fprintf(stderr, "[pc_guestmem] load before init\n");
        return -1;
    }
    FILE *f = fopen(rom_path, "rb");
    if (!f) {
        fprintf(stderr, "[pc_guestmem] open %s: %s\n", rom_path, strerror(errno));
        return -1;
    }
    if (fseeko(f, (off_t)rom_offset, SEEK_SET) != 0 || size > (size_t)1 << 31) {
        fprintf(stderr, "[pc_guestmem] seek %s@%llu: %s\n", rom_path,
                (unsigned long long)rom_offset, strerror(errno));
        fclose(f);
        return -1;
    }
    uint8_t *buf = malloc(size ? size : 1);
    if (!buf) {
        fclose(f);
        return -1;
    }
    if (size && fread(buf, 1, size, f) != size) {
        fprintf(stderr, "[pc_guestmem] short read %s@%llu len=%zu\n", rom_path,
                (unsigned long long)rom_offset, size);
        free(buf);
        fclose(f);
        return -1;
    }
    fclose(f);

    /* PC-format conversion: big-endian ROM words/halves -> host order. */
    if (swap == PC_SWAP_BE32) {
        for (size_t i = 0; i + 4 <= size; i += 4) {
            uint32_t v;
            memcpy(&v, buf + i, 4);
            v = __builtin_bswap32(v);
            memcpy(buf + i, &v, 4);
        }
    } else if (swap == PC_SWAP_BE16) {
        for (size_t i = 0; i + 2 <= size; i += 2) {
            uint16_t v;
            memcpy(&v, buf + i, 2);
            v = __builtin_bswap16(v);
            memcpy(buf + i, &v, 2);
        }
    }

    uint32_t phys = pc_phys_of(guest_va);
#ifndef _WIN32
    size_t done = 0;
    while (done < size) {
        ssize_t w = pwrite(g_memfd, buf + done, size - done,
                           (off_t)(phys + done));
        if (w <= 0) {
            fprintf(stderr, "[pc_guestmem] pwrite phys=0x%08x: %s\n",
                    phys + (unsigned)done, strerror(errno));
            free(buf);
            return -1;
        }
        done += (size_t)w;
    }
#else
    /* The KSEG0 view IS phys 0..phys end — a plain memcpy through it is
     * the exact analogue of the POSIX pwrite into the shared memfd. */
    memcpy(pc_guest_ptr(PC_KSEG0_BASE_VA + phys), buf, size);
#endif
    free(buf);
    return 0;
}

void pc_guestmem_zero(void)
{
#ifndef _WIN32
    if (g_memfd < 0)
        return;
    /* Punching holes is fallocate(PUNCH_HOLE); best-effort — a plain memset
     * of touched pages would need a page census we do not keep. Sparse pages
     * already read as zero; this resets dirtied pages where supported. */
#ifdef FALLOC_FL_PUNCH_HOLE
    (void)fallocate(g_memfd, FALLOC_FL_PUNCH_HOLE | FALLOC_FL_KEEP_SIZE,
                    0, (off_t)PC_PHYS_SIZE);
#endif
#else
    if (!g_mapping)
        return;
    /* Best-effort parity: NT has no punch-hole for anonymous file mappings
     * short of unmapping/remapping the views (which would disturb live
     * guest pointers). Untouched pages already read as zero; dirtied pages
     * keep their contents — the POSIX fence above has the same caveat on
     * filesystems without punch-hole support. Documented residual. */
#endif
}
