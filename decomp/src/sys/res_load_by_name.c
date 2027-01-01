/* MATCHING TIER-1 C FUNCTION: res_load_by_name @ 0x410006c0 (156 B, profile=gcc2951_w32_o2_r4k_asn64) */
typedef signed int s32;
typedef unsigned int u32;

extern s32 drive_ring_active_slot;
extern s32 drive_entry_stored_size(s32, char *);
extern void *heap_alloc(s32, u32);
extern s32 drive_ring_post_open(s32, s32, char *, u32);
extern unsigned char drive_ring_post_read(s32, s32, s32, s32, void *);
extern void drive_ring_post_close(s32);

void *res_load_by_name(char *name) {
    s32 size = drive_entry_stored_size(drive_ring_active_slot, name);
    if (size == 0) {
        return 0;
    }
    {
        void *buf = heap_alloc(size, 0);
        s32 fd = drive_ring_post_open(0, drive_ring_active_slot, name, 0);
        drive_ring_post_read(0, fd, 0, size, buf);
        drive_ring_post_close(fd);
        return buf;
    }
}
