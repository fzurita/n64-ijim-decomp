/* MATCHING TIER-1 C FUNCTION: audio_stream_slot_cell_ptr_get @ 0x410b29c0 (16 B, profile=kmc_o3_asn64) */
#include "types.h"

extern s32 g_audio_f5_stream_tag;
s32 *audio_stream_slot_cell_ptr_get(void) {
    return &g_audio_f5_stream_tag;
}
