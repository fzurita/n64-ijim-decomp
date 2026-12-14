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
#endif

#define PC_VA_BASE   0x40000000u
#define PC_VA_END    0xC0000000u
#define PC_PHYS_SIZE 0x80000000u /* sparse backing extent (2 GiB logical) */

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
                              (DWORD)(off >> 32), (DWORD)(off & 0xFFFFFFFFu),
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

    /* Reserve the whole guest window first so nothing else can land in it. */
    size_t reserve_len = (size_t)(PC_VA_END - PC_VA_BASE);
    void *r = mmap((void *)(uintptr_t)PC_VA_BASE, reserve_len, PROT_NONE,
                   MAP_PRIVATE | MAP_ANONYMOUS | MAP_NORESERVE, -1, 0);
    if (r == MAP_FAILED || r != (void *)(uintptr_t)PC_VA_BASE) {
        fprintf(stderr, "[pc_guestmem] reserve [0x%08x,+0x%zx): %s\n",
                PC_VA_BASE, reserve_len, strerror(errno));
        return -1;
    }

    /* KUSEG low window [0x00010000,0x40000000): phys identity for the few
     * sub-0x40000000 data symbols (sym_00034d20 class). Below mmap_min_addr
     * (0x10000) stays unmapped; gen_data_symbols emits host-BSS shims there.
     * NOREPLACE + non-fatal: never clobber an existing low mapping. */
    {
        void *p = mmap((void *)(uintptr_t)0x00010000u, 0x3FFF0000u,
                       PROT_READ | PROT_WRITE,
                       MAP_SHARED | MAP_FIXED_NOREPLACE, g_memfd, 0x10000);
        if (p == MAP_FAILED)
            fprintf(stderr, "[pc_guestmem] KUSEG-lo unavailable (%s); "
                            "low symbols fall back to host BSS shims\n",
                    strerror(errno));
    }
    /* KUSEG [0x40000000,0x80000000): physical identity (text/data segments). */
    if (map_window(0x40000000u, 0x40000000u, 0x40000000u, "KUSEG") != 0)
        return -1;
    /* KSEG0 [0x80000000,0xA0000000): phys 0 (cached RAM view). */
    if (map_window(0x80000000u, 0x00000000u, 0x20000000u, "KSEG0") != 0)
        return -1;
    /* KSEG1 [0xA0000000,0xC0000000): phys 0 again (uncached alias; MAP_FIXED
     * replaces the second half of the KSEG0-sized reservation span). */
    if (map_window(0xA0000000u, 0x00000000u, 0x20000000u, "KSEG1") != 0)
        return -1;

    fprintf(stderr, "[pc_guestmem] mirror installed: VA [0x%08x,0x%08x) "
                    "backed by %u MiB sparse memfd\n",
            PC_VA_BASE, PC_VA_END, (unsigned)(PC_PHYS_SIZE >> 20));
    return 0;
#else
    if (g_mapping)
        return 0; /* idempotent */

    g_mapping = CreateFileMappingA(INVALID_HANDLE_VALUE, NULL,
                                   PAGE_READWRITE,
                                   (DWORD)(PC_PHYS_SIZE >> 32),
                                   (DWORD)(PC_PHYS_SIZE & 0xFFFFFFFFu), NULL);
    if (!g_mapping) {
        fprintf(stderr, "[pc_guestmem] CreateFileMapping: GetLastError=%lu\n",
                (unsigned long)GetLastError());
        return -1;
    }

    /* Reserve the whole guest window first so nothing else can land in it
     * (MEM_RESERVE-only: no commit cost, exact analogue of MAP_NORESERVE). */
    size_t reserve_len = (size_t)(PC_VA_END - PC_VA_BASE);
    void *r = VirtualAlloc((LPVOID)(uintptr_t)PC_VA_BASE, reserve_len,
                           MEM_RESERVE, PAGE_NOACCESS);
    if (!r || r != (void *)(uintptr_t)PC_VA_BASE) {
        fprintf(stderr, "[pc_guestmem] reserve [0x%08x,+0x%zx): "
                        "GetLastError=%lu\n",
                PC_VA_BASE, reserve_len, (unsigned long)GetLastError());
        return -1;
    }

    /* KUSEG low window [0x00010000,0x40000000): phys identity. Non-fatal
     * like the POSIX NOREPLACE path: MapViewOfFileEx fails cleanly if the
     * range is occupied (no clobber), and low symbols keep their BSS shims. */
    {
        struct { uint32_t va; uint32_t phys; uint32_t len; const char *tag; } wins[] = {
            { 0x00010000u, 0x00010000u, 0x3FFF0000u, "KUSEG-lo" },
        };
        void *p = NULL;
        uint64_t off = wins[0].phys;
        p = MapViewOfFileEx(g_mapping, FILE_MAP_WRITE,
                            (DWORD)(off >> 32), (DWORD)(off & 0xFFFFFFFFu),
                            wins[0].len, (LPVOID)(uintptr_t)wins[0].va);
        if (!p)
            fprintf(stderr, "[pc_guestmem] KUSEG-lo unavailable "
                            "(GetLastError=%lu); low symbols fall back to "
                            "host BSS shims\n",
                    (unsigned long)GetLastError());
        else if (p != (void *)(uintptr_t)wins[0].va) {
            fprintf(stderr, "[pc_guestmem] KUSEG-lo landed at %p; ignoring\n", p);
            UnmapViewOfFile(p);
        }
    }
    /* KUSEG [0x40000000,0x80000000): physical identity (text/data segments). */
    if (map_window(0x40000000u, 0x40000000u, 0x40000000u, "KUSEG") != 0)
        return -1;
    /* KSEG0 [0x80000000,0xA0000000): phys 0 (cached RAM view). */
    if (map_window(0x80000000u, 0x00000000u, 0x20000000u, "KSEG0") != 0)
        return -1;
    /* KSEG1 [0xA0000000,0xC0000000): phys 0 again (uncached alias).
     * NT file-mapping views are page-granular and share the backing
     * store, so aliasing is exact (same law as MAP_SHARED). */
    if (map_window(0xA0000000u, 0x00000000u, 0x20000000u, "KSEG1") != 0)
        return -1;

    fprintf(stderr, "[pc_guestmem] mirror installed: VA [0x%08x,0x%08x) "
                    "backed by %u MiB file mapping\n",
            PC_VA_BASE, PC_VA_END, (unsigned)(PC_PHYS_SIZE >> 20));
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
    memcpy(pc_guest_ptr(0x80000000u + phys), buf, size);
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
