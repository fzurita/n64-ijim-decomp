/* MATCHING TIER-1 GROUP TU (3 fns): math_ease_in_out_quad + vec3_weighted_lerp + sine_curve_range_norm_f64
   union 0x410094f0..0x4100967c (396 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
/* --- member 0 (head): math_ease_in_out_quad --- */
typedef float f32;
extern f32 math_sin(f32);

f32 math_ease_in_out_quad(f32 t) {
    f32 tmp;
    f32 res;

    if (t < 0.0f) {
        t = 0.0f;
    } else if (t > 1.0f) {
        t = 1.0f;
    }
    if (t <= 0.5f) {
        res = 2.0f * t * t;
    } else {
        tmp = 1.0f - t;
        res = 1.0f - (2.0f * tmp * tmp);
    }
    return res;
}

/* --- member 1: vec3_weighted_lerp --- */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;
typedef int s32;
typedef unsigned long long u64;
typedef long long s64;
typedef double f64;

void vec3_weighted_lerp(float *arg_base_1,float *arg_base_2,float *arg_base_3,float arg_float_4)

{
  float inv_weight;
  
  inv_weight = 1.0f - arg_float_4;
  *arg_base_1 = *arg_base_2 * inv_weight + *arg_base_3 * arg_float_4;
  arg_base_1[1] = arg_base_2[1] * inv_weight + arg_base_3[1] * arg_float_4;
  arg_base_1[2] = arg_base_2[2] * inv_weight + arg_base_3[2] * arg_float_4;
  return;
}

/* --- member 2: sine_curve_range_norm_f64 --- */

f32 sine_curve_range_norm_f64(f32 t, f32 a, f32 b) {
    s32 neg;
    f32 x;
    f32 angle;
    f32 angle2;
    f32 angle3;
    f32 res;

    if (t < 0.0f) {
        neg = 1;
        t = -t;
    } else {
        neg = 0;
    }
    x = t * (b - a) + a;
    angle = math_sin(a * 360.0f * 0.017453292f);
    angle2 = math_sin(b * 360.0f * 0.017453292f);
    angle3 = math_sin(x * 360.0f * 0.017453292f);
    res = (angle3 - angle) / (angle2 - angle);
    if (neg != 0) {
        res = -res;
    }
    return res;
}
