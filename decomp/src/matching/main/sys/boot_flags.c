/* MATCHING TIER-1 GROUP TU (4 fns): vi_time_ratio_sample + get_disk_complete_flag + get_os_reset_type_low_byte + tv_boot_flag_latch_apply
   union 0x40002640..0x400026dc (156 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
/* --- member 0 (head): vi_time_ratio_sample --- */
/* @rodata_f32 0x41855555=kRodata_vi_time_ratio_sample_16p6667_f32 0x41a00000=kRodata_vi_time_ratio_sample_20_f32 */
#include "types.h"

extern u8 disk_complete_flag;

extern u8 osResetType_low_byte;
extern s32 osTvType;

float vi_time_ratio_sample(void)

{
  float selected_value;
  
  selected_value = 16.666666f;
  if (disk_complete_flag == 1) {
    selected_value = 20.0f;
  }
  return selected_value;
}

/* --- member 1: get_disk_complete_flag --- */

u8 get_disk_complete_flag(void)

{
  return disk_complete_flag;
}

/* --- member 2: get_os_reset_type_low_byte --- */
u8 get_os_reset_type_low_byte(void) {
    return osResetType_low_byte;
}

/* --- member 3: tv_boot_flag_latch_apply --- */


void tv_boot_flag_latch_apply(void) {
    s32 mode = osTvType;
    switch (mode) {
    case OS_TV_PAL:
        disk_complete_flag = 1;
        break;
    case OS_TV_NTSC:
        disk_complete_flag = 0;
        break;
    case OS_TV_MPAL:
        disk_complete_flag = mode;
        break;
    }
}
