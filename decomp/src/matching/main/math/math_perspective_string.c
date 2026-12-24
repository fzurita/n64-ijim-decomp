/* MATCHING TIER-1 GROUP TU (6 fns): string_compare_strlen_bound + name_table_entry_walk + record_name_field_copy + dir_name_entry_walk + append_string_to_end_of_dst + string_compare_max_len_bound
   union 0x40019bb0..0x40019d9c (492 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
/* --- member 0 (head): string_compare_strlen_bound --- */
typedef unsigned char u8;
typedef int s32;

extern s32 get_string_length(u8 *);

static __inline__ s32 cmp_max(u8 *a, u8 *b, s32 n) {
    while (n > 0) {
        if (*a == 0 && *b == 0) {
            return 0;
        }
        if (*a > *b) {
            return 1;
        }
        if (*a < *b) {
            return -1;
        }
        a++;
        b++;
        n--;
    }
    return 0;
}

s32 string_compare_strlen_bound(u8 *s1, u8 *s2) {
    s32 len1 = get_string_length(s1);
    s32 len2 = get_string_length(s2);
    return cmp_max(s1, s2, (len2 < len1) ? len1 : len2);
}

/* --- member 1: name_table_entry_walk --- */
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef unsigned long long u64;
typedef long long s64;
typedef float f32;
typedef double f64;

u8 *name_table_entry_walk(u8 *arg_passthru_1, u8 *arg_walk_2)
{
  u8 *dst_walk_ptr = arg_passthru_1;
  u8 copied_char;
  do {
    copied_char = *arg_walk_2++;
    *dst_walk_ptr++ = copied_char;
  } while (copied_char != 0);
  return arg_passthru_1;
}

/* --- member 2: record_name_field_copy --- */

u8 *record_name_field_copy(u8 *dst, const u8 *src, s32 n) {
    u8 *p = dst;
    for (; n > 0; n--) {
        *p++ = (*src != 0) ? *src++ : 0;
    }
    return dst;
}

/* --- member 3: dir_name_entry_walk --- */

u8 *dir_name_entry_walk(u8 *dstNamePtr, u8 *srcNamePtr) {
    u8 *srcCursor;
    u8 *dstCursor;
    u8 copiedCharByte;

    srcCursor = srcNamePtr;
    dstCursor = dstNamePtr;
    if (*dstNamePtr != 0) {
        do {
            dstCursor += 1;
        } while (*dstCursor != 0);
    }
    do {
        copiedCharByte = *srcCursor;
        srcCursor += 1;
        *dstCursor = copiedCharByte;
        dstCursor += 1;
    } while (copiedCharByte != 0);
    return dstNamePtr;
}

/* --- member 4: append_string_to_end_of_dst --- */

u8 *append_string_to_end_of_dst(u8 *dstStrPtr, u8 *srcStrPtr, s32 copyLimitWord) {
    u8 *p = dstStrPtr;
    while (*p != 0) {
        p++;
    }
    do {
        *p++ = *srcStrPtr;
        if (copyLimitWord < 1) {
            break;
        }
    } while (*srcStrPtr++ != 0);
    return dstStrPtr;
}

/* --- member 5: string_compare_max_len_bound --- */
s32 string_compare_max_len_bound(u8 *a, u8 *b, s32 n) {
    while (n > 0) {
        if (*a == 0 && *b == 0) {
            return 0;
        }
        if (*a > *b) {
            return 1;
        }
        if (*a < *b) {
            return -1;
        }
        a++;
        b++;
        n--;
    }
    return 0;
}
