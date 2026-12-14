/* pc_cache_range_step — pcPortPhase2i T59.
 *
 * Host implementation of the retail main-segment function at
 * 0x400475b0 (ABS alias dcache_create_dirty_range; no matched-store TU exists).
 * Decoded from retail ROM bytes (28 B, main-segment file_off law):
 *
 *   0x400475b0  or    v0,zero,a0
 *   0x400475b4  addiu v0,v0,16
 *   0x400475b8  sltu  at,v0,a1
 *   0x400475bc  bne   at,zero,0x400475b4   (delay: cache 13,-16(v0))
 *   0x400475c0  cache 13,-16(v0)
 *   0x400475c4  jr    ra
 *
 * i.e. cache-flush each 16-byte line stepping from `cur` while the
 * stepped pointer is still < `end` (unsigned), always stepping at
 * least once; return the stepped pointer. MusyX stream-cache walk
 * callers store the return as their walk pointer
 * (audio_sample_cache_block_ptr = dcache_create_dirty_range(audio_sample_cache_block_ptr, p)).
 * The CACHE flush is a no-op in the mirror (host caches coherent);
 * only the pointer arithmetic is observable.
 */
typedef unsigned int u32;

u32 pc_cache_range_step(u32 cur, u32 end)
{
    u32 v = cur;
    do {
        v += 16;
    } while (v < end);
    return v;
}

u32 dcache_create_dirty_range(u32 cur, u32 end) __attribute__((alias("pc_cache_range_step")));
