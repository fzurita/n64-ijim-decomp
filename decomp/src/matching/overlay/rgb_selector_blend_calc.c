/* MATCHING TIER-1 C FUNCTION: rgb_selector_blend_calc @ 0x41009100 (472 B, profile=gcc2951_w32_o2_r4k_asn64) */
/* @rodata_f32 0x3c888889=kRgbSelectorBlend_InvSixtyDeg 0x3f800000=kRodata_rgb_selector_blend_calc_one_f32 0x437f0000=kRodata_rgb_selector_blend_calc_255_f32,kRodata_rgb_selector_blend_calc_255_f32_b,kRodata_rgb_selector_blend_calc_255_f32_c 0x4f000000=kRgbSelectorBlend_UintToFloatBias,kRodata_rgb_selector_blend_calc_two31_f32,kRodata_rgb_selector_blend_calc_two31_f32_b */
typedef unsigned char u8;
typedef unsigned int u32;
typedef int s32;
typedef float f32;

typedef enum HsvHueSector {
    HSV_SECTOR_RED_TO_YELLOW   = 0,
    HSV_SECTOR_YELLOW_TO_GREEN = 1,
    HSV_SECTOR_GREEN_TO_CYAN   = 2,
    HSV_SECTOR_CYAN_TO_BLUE    = 3,
    HSV_SECTOR_BLUE_TO_MAGENTA = 4,
    HSV_SECTOR_MAGENTA_TO_RED  = 5
} HsvHueSector;

void rgb_selector_blend_calc(u8 *out_rgb, f32 h, f32 s, f32 v) {
    f32 r;
    f32 g;
    f32 b;

    if (s != 0.0f) {
        s32 sector;
        f32 frac;
        f32 p;
        f32 q;
        f32 t;

        h *= 0.016666668f;
        sector = (s32)h;
        frac = h - (f32)sector;
        p = v * (1.0f - s);
        q = v * (1.0f - s * frac);
        t = v * (1.0f - s * (1.0f - frac));
        switch (sector) {
        case HSV_SECTOR_RED_TO_YELLOW:
            r = v;
            g = t;
            b = p;
            break;
        case HSV_SECTOR_YELLOW_TO_GREEN:
            r = q;
            g = v;
            b = p;
            break;
        case HSV_SECTOR_GREEN_TO_CYAN:
            r = p;
            g = v;
            b = t;
            break;
        case HSV_SECTOR_CYAN_TO_BLUE:
            r = p;
            g = q;
            b = v;
            break;
        case HSV_SECTOR_BLUE_TO_MAGENTA:
            r = t;
            g = p;
            b = v;
            break;
        default:
            r = v;
            g = p;
            b = q;
            break;
        }
    } else {
        b = v;
        g = v;
        r = v;
    }
    out_rgb[0] = (u32)(r * 255.0f);
    out_rgb[1] = (u32)(g * 255.0f);
    out_rgb[2] = (u32)(b * 255.0f);
}
