/* MATCHING TIER-1 GROUP TU (26 fns): math_scalar_util + math_scalar_util_1 + mtx_inverse_3x3_rebuild + quat_rotate_vector + float_fmod_wrap + math_acos_via_asin_complement + matrix_identity_init + vec3_add_inplace + matrix_scale_mul + sincos_rotate_buffer_scaled + rot_matrix_angle_neg_call + rot_matrix_angle_scaled_call + cast_walk_rec_init_triple + matrix_scale_init + sincos_rotate_buffer_apply + rot_matrix_angle_fill_b + rot_matrix_angle_fill + coldtbl_ratio_scale_f32 + drive_trig_pair_step + quat_to_matrix_convert + quat_to_matrix_convert_b + quat_slerp_step + vec3_length + vec3_normalize + math_scalar_util_2 + perspective_matrix_build
   union 0x400185f0..0x400196e8 (4344 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_fpu_intrinsics.h"
#include "types.h"
#include "f5_main_ext_types.h"

extern s16 rsp_current_matrix_coeff_words[3];
extern void mtx_inverse_3x3(void *, void *);
extern void mem_zero_dcache();
extern void matrix_scale_init(f32 *m, f32 sx, f32 sy, f32 sz);
extern void math_scalar_util_3();
extern void sincos_rotate_buffer_apply(f32 *m, f32 deg);
extern void rot_matrix_angle_fill_b(f32 *m, f32 deg);
extern void rot_matrix_angle_fill(f32 *m, f32 deg);
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern f32 __cosf(f32);
extern ColdTblState coldtbl_ptr;

/* --- member 0 (head): math_scalar_util --- */

f32 math_scalar_util(f32 x) {
    f32 y = x;
    f32 res;
    s32 is_in_range;
    if (x > 0.999999f) {
        return F5_HALF_PI_F;
    }
    if (x < -0.999999f) {
        return -F5_HALF_PI_F;
    }
    is_in_range = (x < F5_INV_SQRT2_F) & (x > -F5_INV_SQRT2_F);
    if (!is_in_range) {
        f32 sq = x * x;
        if (x < 0.0f) {
            y = -sqrtf(1.0f - sq);
        } else {
            y = sqrtf(1.0f - sq);
        }
    }
    if ((y < 0.001f) & (y > -0.001f)) {
        res = y;
    } else {
        f32 y2 = y * y;
        f32 y3 = y * y2;
        f32 y5 = y3 * y2;
        f32 y7 = y5 * y2;
        f32 y9 = y7 * y2;
        res = y + y3 * 0.16666667f + y5 * 0.075f + y7 * 0.04464286f + y9 * 0.047446f;
    }
    if (!is_in_range) {
        if (x < 0.0f) {
            return -F5_HALF_PI_F - res;
        }
        return F5_HALF_PI_F - res;
    }
    return res;
}

/* --- member 1: math_scalar_util_1 --- */
f32 math_scalar_util_1(f32 x, f32 y)
{
  f32 len = (x * x) + (y * y);
  f32 out;
  if (len > 0.0f)
  {
    f32 ny;
    len = sqrtf(len);
    ny = y / len;
    len = x / len;
    if (fabsf(len) < fabsf(ny))
    {
      if (len >= 0.0f)
      {
        if (ny >= 0.0f)
        {
          return math_scalar_util(len);
        }
        out = F5_PI_F - math_scalar_util(len);
      }
      else if (ny >= 0.0f)
      {
        out = F5_TWO_PI_F - math_scalar_util(-len);
      }
      else
      {
        out = math_scalar_util(-len) + F5_PI_F;
      }
    }
    else if (len >= 0.0f)
    {
      if (ny >= 0.0f)
      {
        out = F5_HALF_PI_F - math_scalar_util(ny);
      }
      else
      {
        out = math_scalar_util(-ny) + F5_HALF_PI_F;
      }
    }
    else if (ny >= 0.0f)
    {
      out = math_scalar_util(ny) + 4.712389f;
    }
    else
    {
      out = 4.712389f - math_scalar_util(-ny);
    }
  }
  else
  {
    out = 0.0f;
  }
  return out;
}

/* --- member 2: mtx_inverse_3x3_rebuild --- */

void mtx_inverse_3x3_rebuild(u8 *rec, f32 *m)
{
  f32 save[15];
  f32 x;
  f32 y;
  f32 z;
  s16 sx;
  s16 sy;
  s16 sz;
  mtx_inverse_3x3(rec + 0x24, m);
  x = m[9];
  y = m[10];
  z = m[11];
  sx = (s16) ((-x) * 256.0f);
  save[0] = m[9];
  sy = (s16) ((-y) * 256.0f);
  save[1] = y;
  sz = (s16) ((-z) * 256.0f);
  save[2] = z;
  rsp_current_matrix_coeff_words[0] = (s16) ((-x) * 256.0f);
  rsp_current_matrix_coeff_words[1] = (s16) ((-y) * 256.0f);
  rsp_current_matrix_coeff_words[2] = (s16) ((-z) * 256.0f);
  m[9] = x + (((f32) sx) * F5_INV_FX8_F);
  m[10] = y + (((f32) sy) * F5_INV_FX8_F);
  m[11] = z + (((f32) sz) * F5_INV_FX8_F);
  mtx_inverse_3x3(rec + 0x54, m);
  m[9] = save[0];
  m[10] = save[1];
  m[11] = save[2];
}

/* --- member 3: quat_rotate_vector --- */

void quat_rotate_vector(f32 *q, f32 *v, f32 *out) {
    f32 tmp[16];
    f32 qx = q[1], vx = v[0], qy = q[2], vy = v[1], qz = q[3], vz = v[2], qw = q[0];
    f32 rw = -(qx * vx + qy * vy + qz * vz);
    f32 rx = (qw * vx + qy * vz) - qz * vy;
    f32 ry = (qw * vy + qz * vx) - qx * vz;
    f32 rz = (qw * vz + qx * vy) - qy * vx;
    out[0] = ((qw * rx - rw * qx) + rz * qy) - ry * qz;
    out[1] = ((q[0] * ry - rw * q[2]) + rx * q[3]) - rz * q[1];
    tmp[1] = rx;
    tmp[2] = ry;
    tmp[3] = rz;
    tmp[0] = rw;
    out[2] = ((q[0] * rz - rw * q[3]) + ry * q[1]) - rx * q[2];
}

/* --- member 4: float_fmod_wrap --- */

float float_fmod_wrap(float scalar_arg_1,float cast_walk_ptr)

{
  return (scalar_arg_1 / cast_walk_ptr - (float)(int)(scalar_arg_1 / cast_walk_ptr)) * cast_walk_ptr;
}

/* --- member 5: math_acos_via_asin_complement --- */

float math_acos_via_asin_complement(f32 cosVal)

{
  float asinVal;
  
  asinVal = (float)math_scalar_util(cosVal);
  return F5_HALF_PI_F - asinVal;
}

/* --- member 6: matrix_identity_init --- */

f32 matrix_identity_init(f32 *m) {
    mem_zero_dcache(m, 0x30);
    m[8] = 1.0f;
    m[4] = 1.0f;
    m[0] = 1.0f;
    return 1.0f;
}

/* --- member 7: vec3_add_inplace --- */

void vec3_add_inplace(f32 *m, f32 delta_x, f32 delta_y, f32 delta_z)
{
  m[9] += delta_x;
  m[10] += delta_y;
  m[11] += delta_z;
  return;
}

/* --- member 8: matrix_scale_mul --- */
void matrix_scale_mul(s32 dst, f32 x, f32 y, f32 z) {
    f32 tmp_mtx[16];
    matrix_scale_init(tmp_mtx, x, y, z);
    math_scalar_util_3(tmp_mtx, dst, dst);
}

/* --- member 9: sincos_rotate_buffer_scaled --- */

void sincos_rotate_buffer_scaled(s32 scalar_operand, f32 aux_operand)

{
  u8 tmp_mtx [64];
  
  sincos_rotate_buffer_apply(tmp_mtx,aux_operand);
  math_scalar_util_3(tmp_mtx,scalar_operand,scalar_operand);
  return;
}

/* --- member 10: rot_matrix_angle_neg_call --- */

void rot_matrix_angle_neg_call(s32 scalar_operand, f32 aux_operand)

{
  u8 tmp_mtx [64];
  
  rot_matrix_angle_fill_b(tmp_mtx,aux_operand);
  math_scalar_util_3(tmp_mtx,scalar_operand,scalar_operand);
  return;
}

/* --- member 11: rot_matrix_angle_scaled_call --- */
void rot_matrix_angle_scaled_call(s32 dst, f32 deg) {
    f32 tmp_mtx[16];
    rot_matrix_angle_fill(tmp_mtx, deg);
    math_scalar_util_3(tmp_mtx, dst, dst);
}

/* --- member 12: cast_walk_rec_init_triple --- */

typedef struct CastWalkRec {
    f32 identity_mat3[3][3];
    f32 triple_a;
    f32 triple_b;
    f32 triple_c;
} CastWalkRec;

void cast_walk_rec_init_triple(CastWalkRec *rec, f32 a, f32 b, f32 c) {
    f32 one = 1.0f;
    f32 zero = 0.0f;
    rec->triple_a = a;
    rec->triple_b = b;
    rec->triple_c = c;
    rec->identity_mat3[2][1] = zero;
    rec->identity_mat3[2][0] = zero;
    rec->identity_mat3[1][2] = zero;
    rec->identity_mat3[1][0] = zero;
    rec->identity_mat3[0][2] = zero;
    rec->identity_mat3[0][1] = zero;
    rec->identity_mat3[2][2] = one;
    rec->identity_mat3[1][1] = one;
    rec->identity_mat3[0][0] = one;
}

/* --- member 13: matrix_scale_init --- */

void matrix_scale_init(f32 *m, f32 sx, f32 sy, f32 sz) {
    mem_zero_dcache(m, 0x30);
    m[0] = sx;
    m[4] = sy;
    m[8] = sz;
}

/* --- member 14: sincos_rotate_buffer_apply --- */
void sincos_rotate_buffer_apply(f32 *m, f32 deg) {
    f32 rad = deg * F5_DEG2RAD_F;
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[7] = s;
    m[5] = -s;
    m[4] = c;
    m[8] = c;
    m[11] = z;
    m[10] = z;
    m[6] = z;
    m[3] = z;
    m[9] = z;
    m[2] = z;
    m[1] = z;
    m[0] = 1.0f;
}

/* --- member 15: rot_matrix_angle_fill_b --- */
void rot_matrix_angle_fill_b(f32 *m, f32 deg) {
    f32 rad = deg * (F5_DEG2RAD_F);
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[2] = s;
    m[6] = -s;
    m[0] = c;
    m[8] = c;
    m[11] = z;
    m[10] = z;
    m[7] = z;
    m[5] = z;
    m[9] = z;
    m[3] = z;
    m[1] = z;
    m[4] = (1.0f);
}

/* --- member 16: rot_matrix_angle_fill --- */
void rot_matrix_angle_fill(f32 *m, f32 deg) {
    f32 rad = deg * (F5_DEG2RAD_F);
    f32 s = math_sin(rad);
    f32 c = math_cos(rad);
    f32 z = 0.0f;
    m[3] = s;
    m[1] = -s;
    m[0] = c;
    m[4] = c;
    m[11] = z;
    m[10] = z;
    m[7] = z;
    m[6] = z;
    m[9] = z;
    m[5] = z;
    m[2] = z;
    m[8] = (1.0f);
}

/* --- member 17: coldtbl_ratio_scale_f32 --- */
f32 coldtbl_ratio_scale_f32(f32 valueIn) {
    return (valueIn / coldtbl_ptr.aspect) * ((f32) coldtbl_ptr.full_h / (f32) coldtbl_ptr.h);
}

/* --- member 18: drive_trig_pair_step --- */


void drive_trig_pair_step(f32 *q, f32 *axis, f32 angle) {
    f32 x = axis[0];
    f32 y = axis[1];
    f32 half = angle * 0.008726646f;
    f32 z = axis[2];
    f32 len = sqrtf(x * x + y * y + z * z);
    if ((half != 0.0f) & (len != 0.0f)) {
        q[0] = __cosf(half);
        half = math_sin(half) / len;
        q[1] = axis[0] * half;
        q[2] = axis[1] * half;
        q[3] = axis[2] * half;
    } else {
        q[3] = 0.0f;
        q[2] = 0.0f;
        q[1] = 0.0f;
        q[0] = 1.0f;
    }
}

/* --- member 19: quat_to_matrix_convert --- */

void quat_to_matrix_convert(f32 *q, f32 *m) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 xx = q[1] * xs;
    f32 wx = q[0] * xs;
    f32 yz = q[2] * zs;
    m[0] = 1.0f - (yy + zz);
    m[3] = xy + wz;
    m[6] = xz - wy;
    m[1] = xy - wz;
    m[4] = 1.0f - (xx + zz);
    m[7] = yz + wx;
    m[2] = xz + wy;
    m[5] = yz - wx;
    m[8] = 1.0f - (xx + yy);
    m[9] = m[10] = m[11] = 0.0f;
}

/* --- member 20: quat_to_matrix_convert_b --- */

static inline void quat_to_mtx33(f32 *dst, f32 *q) {
    f32 s = 2.0f / ((q[1] * q[1]) + (q[2] * q[2]) + (q[3] * q[3]) + (q[0] * q[0]));
    f32 xs = q[1] * s;
    f32 ys = q[2] * s;
    f32 zs = q[3] * s;
    f32 wy = q[0] * ys;
    f32 wz = q[0] * zs;
    f32 yy = q[2] * ys;
    f32 zz = q[3] * zs;
    f32 xy = q[1] * ys;
    f32 xz = q[1] * zs;
    f32 xx = q[1] * xs;
    f32 wx = q[0] * xs;
    f32 yz = q[2] * zs;
    dst[0] = 1.0f - (yy + zz);
    dst[3] = xy + wz;
    dst[6] = xz - wy;
    dst[1] = xy - wz;
    dst[4] = 1.0f - (xx + zz);
    dst[7] = yz + wx;
    dst[2] = xz + wy;
    dst[5] = yz - wx;
    dst[8] = 1.0f - (xx + yy);
    dst[11] = 0.0f;
    dst[10] = 0.0f;
    dst[9] = 0.0f;
}

void quat_to_matrix_convert_b(void *pNodeMatrix, f32 *q) {
    f32 m[16];
    quat_to_mtx33(m, q);
    math_scalar_util_3(m, pNodeMatrix, pNodeMatrix);
}

/* --- member 21: quat_slerp_step --- */


void quat_slerp_step(f32 *q0, f32 *q1, f32 t, f32 *out) {
    f32 tmp[16];
    f32 *a = q0;
    f32 dot = a[1] * q1[1] + a[2] * q1[2] + a[3] * q1[3] + a[0] * q1[0];
    f32 angle;
    f32 angle2;
    if (dot < 0.0f) {
        tmp[1] = -a[1];
        tmp[2] = -a[2];
        tmp[3] = -a[3];
        dot = -dot;
        tmp[0] = -a[0];
        a = tmp;
    }
    if (dot > 1.0f) {
        dot = 1.0f;
    }
    if (1.0f - dot > 0.00001f) {
        f32 theta = F5_HALF_PI_F - math_scalar_util(dot);
        f32 sin_t = math_sin(theta);
        angle = math_sin((1.0f - t) * theta) / sin_t;
        angle2 = math_sin(t * theta) / sin_t;
    } else {
        angle = 1.0f - t;
        angle2 = t;
    }
    out[1] = angle * a[1] + angle2 * q1[1];
    out[2] = angle * a[2] + angle2 * q1[2];
    out[3] = angle * a[3] + angle2 * q1[3];
    out[0] = angle * a[0] + angle2 * q1[0];
}
/* --- member 22: vec3_length --- */
f32 vec3_length(f32 *v) {
    return sqrtf(v[0] * v[0] + v[1] * v[1] + v[2] * v[2]);
}

/* --- member 23: vec3_normalize --- */
f32 vec3_normalize(f32 *v) {
    f32 x = v[0];
    f32 y = v[1];
    f32 z = v[2];
    f32 len_sq = x * x + y * y + z * z;
    if ((len_sq != 1.0f) & (len_sq != 0.0f)) {
        f32 inv;
        len_sq = sqrtf(len_sq);
        inv = 1.0f / len_sq;
        v[0] = x * inv;
        v[1] = y * inv;
        v[2] = z * inv;
    }
    return len_sq;
}
/* --- member 24: math_scalar_util_2 --- */
f32 math_scalar_util_2(f32 *dst, f32 *src) {
    f32 x = src[0];
    f32 y = src[1];
    f32 z = src[2];
    f32 len_sq = x * x + y * y + z * z;
    f32 inv;
    if ((len_sq != 1.0f) & (len_sq != 0.0f)) {
        len_sq = sqrtf(len_sq);
        inv = 1.0f / len_sq;
    } else {
        inv = 1.0f;
    }
    dst[0] = src[0] * inv;
    dst[1] = src[1] * inv;
    dst[2] = src[2] * inv;
    return len_sq;
}
/* --- member 25: perspective_matrix_build --- */


void perspective_matrix_build(f32 *m, f32 fov, f32 aspect, f32 near_z, f32 far_z) {
    f32 half_rad;
    f32 cot;
    f32 a;
    f32 b;
    f32 c;

    mem_zero_dcache(m, 0x40);
    half_rad = fov * 0.008726646f;
    cot = __cosf(half_rad) / math_sin(half_rad);
    a = -((near_z + far_z) / (near_z - far_z));
    b = (2.0f * near_z * far_z) / (near_z - far_z);
    c = cot / aspect;
    m[5] = cot;
    m[11] = b;
    m[14] = 1.0f;
    m[10] = a;
    m[0] = c;
}
