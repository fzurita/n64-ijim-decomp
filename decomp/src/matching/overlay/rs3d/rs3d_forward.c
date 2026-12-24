/* MATCHING TIER-1 GROUP TU (17 fns): euler_to_rotation_matrix + euler_angles_deg_to_quat + rot_matrix_to_euler_extract + matrix_build_from_origin_target + dot_class_signed_result + build_orient_basis_matrix_from_dir_vec + rs3d_forward_then_store_trio + rs3d_forward_then_zero_trio + mat34_identity_translate_set + matrix34_orthonormalize + mat3_transform_vec + xform_euler_wrap_pair + xform_euler_wrap_trio + rotate_vec2_z_degrees + stdMath_NormalizeAngle + wrap_angle_deg_to_signed_180 + vec2_octagonal_dist_approx
   union 0x41022c90..0x41023e8c (4604 B, profile=gcc2951_w32_o2_r4k_asn64, single link slot at head VMA) */
#include "f5_ovl_types.h"
#include "f5_fpu_intrinsics.h"
#include "sith_types.h"
#include "f5_ovl_rs3d_types.h"
#include "sith_world_types.h"
#include "f5_shared_types.h"

/* --- member 0 (head): euler_to_rotation_matrix --- */


extern f32 __cosf(f32);
extern f32 math_sin(f32);

extern f32 vec3_length(void *v);
extern f32 math_scalar_util(f32);
extern f32 three_component_dot_product(void *a, void *b);
extern f32 rdroid_yVector3[];
extern f32 def_plane_nrm_x[];
extern void mem_zero_dcache();
extern f32 vec3_normalize();
extern f32 rdroid_xVector3[];
extern void math_scalar_util_6(void *, void *, void *);
extern void math_scalar_util_5(void *, s32, s32);

void euler_to_rotation_matrix(f32 *m, F5Vec3f *euler)
{
  f32 tx;
  f32 ty;
  f32 x;
  f32 y;
  f32 z;
  f32 sx;
  f32 sy;
  f32 sz;
  f32 cx;
  f32 cy;
  f32 cz;
  f32 cy_cz;
  f32 sy_sz;
  f32 cy_sz;
  f32 sy_cz;
  tx = euler->x * F5_DEG2RAD_F;
  z = euler->z * F5_DEG2RAD_F;
  ty = euler->y * F5_DEG2RAD_F;
  x = ((tx < 0.0f) ? ((-tx) > 1e-5f) : (tx > 1e-5f)) ? (tx) : (0.0f);
  y = ((ty < 0.0f) ? ((-ty) > 1e-5f) : (ty > 1e-5f)) ? (ty) : (0.0f);
  z = ((z < 0.0f) ? ((-z) > 1e-5f) : (z > 1e-5f)) ? (z) : (0.0f);
  sx = math_sin(x);
  sy = math_sin(y);
  sz = math_sin(z);
  cx = __cosf(x);
  cy = __cosf(y);
  cz = __cosf(z);
  cy_cz = cy * cz;
  sy_sz = sy * sz;
  cy_sz = cy * sz;
  sy_cz = sy * cz;
  m[0] = cy_cz - (sy_sz * sx);
  m[3] = sy_cz + (cy_sz * sx);
  m[6] = (-sz) * cx;
  m[1] = (-sy) * cx;
  m[4] = cy * cx;
  m[7] = sx;
  m[2] = cy_sz + (sy_cz * sx);
  m[5] = sy_sz - (cy_cz * sx);
  m[8] = cz * cx;
}

/* --- member 1: euler_angles_deg_to_quat --- */


void euler_angles_deg_to_quat(f32 *pEulerDegVec, f32 *pOutQuat) {
    f32 rx = pEulerDegVec[0] * F5_DEG2RAD_F;
    f32 sx = math_sin(rx);
    f32 ry = pEulerDegVec[1] * F5_DEG2RAD_F;
    f32 sy = math_sin(ry);
    f32 rz = pEulerDegVec[2] * F5_DEG2RAD_F;
    f32 sz = math_sin(rz);
    f32 cx = __cosf(rx);
    f32 cy = __cosf(ry);
    f32 cz = __cosf(rz);
    f32 sysz = sy * sz;
    f32 cycz = cy * cz;
    f32 cysz = cy * sz;
    f32 tr = (cycz - sysz * sx) + (cy + cz) * cx;
    f32 sycz = sy * cz;
    f32 m = (tr > -1.0f) ? tr : -1.0f;
    f32 s = sqrtf(m + 1.0f);
    pOutQuat[0] = s * 0.5f;
    if (s > 1e-5f) {
        f32 inv = 0.5f / s;
        pOutQuat[1] = inv * ((sx - sysz) + cycz * sx);
        pOutQuat[2] = inv * ((cysz + sycz * sx) + sz * cx);
        pOutQuat[3] = inv * ((sycz + cysz * sx) + sy * cx);
    } else {
        pOutQuat[1] = 1.0f;
        pOutQuat[2] = 0.0f;
        pOutQuat[3] = 0.0f;
    }
}

/* --- member 2: rot_matrix_to_euler_extract --- */


void rot_matrix_to_euler_extract(f32 *m, F5Vec3f *out)
{
  SithVec3Padded vecBuf0;
  SithVec3Padded vecBuf1;
  SithVec3Padded vecBuf2;
  SithVec3Padded vD0;
  SithVec3Padded vecBuf3;
  f32 len;
  f32 len2;
  f32 zero;
  f32 angle;
  vecBuf0.x = m[1];
  vecBuf0.y = m[4];
  vecBuf0.z = m[7];
  vecBuf1.x = m[2];
  vecBuf1.y = m[5];
  vecBuf1.z = m[8];
  vecBuf2.x = -m[0];
  vecBuf2.y = -m[3];
  vecBuf2.z = -m[6];
  vD0.x = vecBuf0.x;
  vD0.y = vecBuf0.y;
  vD0.z = 0.0f;
  len = vec3_length(&vD0);
  if (len < 0.001f)
  {
    f32 t = math_scalar_util(-vecBuf2.x);
    f32 vy = vecBuf2.y;
    f32 z0 = 0.0f;
    angle = 90.0f - (t * F5_RAD2DEG_F);
    if ((vy > z0) && (vecBuf0.z > z0))
    {
      angle = -angle;
    }
    else
    {
 if ((vy < z0) && (vecBuf0.z < z0)) {
     angle = -angle;
 }
    }
    out->z = angle;
    out->y = 0.0f;
  }
  else
  {
    angle = 90.0f - (math_scalar_util(vD0.y / len) * F5_RAD2DEG_F);
    if (vecBuf0.x > 0.0f)
    {
      angle = -angle;
    }
    out->y = angle;
  }
  if (len < 0.001f)
  {
    out->x = 90.0f;
  }
  else
  {
    f32 dot = three_component_dot_product(&vD0, &vecBuf0) / len;
    if (dot >= 1.0f)
    {
      out->x = 0.0f;
    }
    else
    {
      out->x = 90.0f - (math_scalar_util(dot) * F5_RAD2DEG_F);
    }
  }
  zero = 0.0f;
  if (vecBuf0.z < zero)
  {
    out->x = -out->x;
  }
  vecBuf3.x = -vD0.y;
  vecBuf3.y = vD0.x;
  vecBuf3.z = zero;
  len2 = vec3_length(&vecBuf3);
  if (len >= 0.001f)
  {
    f32 dot = three_component_dot_product(&vecBuf3, &vecBuf2) / len2;
    if (dot >= 1.0f)
    {
      out->z = zero;
    }
    else
      if (dot <= (-1.0f))
    {
      out->z = 180.0f;
    }
    else
    {
      out->z = 90.0f - (math_scalar_util(dot) * F5_RAD2DEG_F);
    }
    if (vecBuf2.z < 0.0f)
    {
      out->z = -out->z;
    }
  }
}

/* --- member 3: matrix_build_from_origin_target --- */

void matrix_build_from_origin_target(f32 *matrix_out, f32 *origin, f32 *target) {
    SithVec3Padded vecBuf0;
    SithVec3Padded vecBuf1;
    SithVec3Padded vecBuf2;
    SithVec3Padded vD0;

    vecBuf1.x = target[0] - origin[0];
    vecBuf1.y = target[1] - origin[1];
    vecBuf1.z = target[2] - origin[2];
    if (vecBuf1.x == 0.0f && vecBuf1.y == 0.0f && vecBuf1.z == 0.0f) {
        mem_zero_dcache(matrix_out, 0x30);
        matrix_out[8] = 1.0f;
        matrix_out[4] = 1.0f;
        matrix_out[0] = 1.0f;
        matrix_out[9] = origin[0];
        matrix_out[10] = origin[1];
        matrix_out[11] = origin[2];
        return;
    }
    vec3_normalize(&vecBuf1);
    if (vecBuf1.z > 0.999f) {
        vecBuf0.x = -rdroid_yVector3[0];
        vecBuf0.y = -rdroid_yVector3[1];
        vecBuf0.z = -rdroid_yVector3[2];
    } else if (vecBuf1.z < -0.999f) {
        vecBuf0.x = rdroid_yVector3[0];
        vecBuf0.y = rdroid_yVector3[1];
        vecBuf0.z = rdroid_yVector3[2];
    } else {
        vecBuf0.x = def_plane_nrm_x[0];
        vecBuf0.y = def_plane_nrm_x[1];
        vecBuf0.z = def_plane_nrm_x[2];
    }
    vecBuf2.x = vecBuf1.y * vecBuf0.z - vecBuf1.z * vecBuf0.y;
    vecBuf2.y = vecBuf1.z * vecBuf0.x - vecBuf1.x * vecBuf0.z;
    vecBuf2.z = vecBuf1.x * vecBuf0.y - vecBuf1.y * vecBuf0.x;
    vec3_normalize(&vecBuf2);

    vD0.x = vecBuf2.y * vecBuf1.z - vecBuf2.z * vecBuf1.y;
    vD0.y = vecBuf2.z * vecBuf1.x - vecBuf2.x * vecBuf1.z;
    vD0.z = vecBuf2.x * vecBuf1.y - vecBuf2.y * vecBuf1.x;

    matrix_out[1] = vecBuf1.x;
    matrix_out[4] = vecBuf1.y;
    matrix_out[7] = vecBuf1.z;
    matrix_out[0] = vecBuf2.x;
    matrix_out[3] = vecBuf2.y;
    matrix_out[6] = vecBuf2.z;
    matrix_out[2] = vD0.x;
    matrix_out[5] = vD0.y;
    matrix_out[8] = vD0.z;
    matrix_out[9] = origin[0];
    matrix_out[10] = origin[1];
    matrix_out[11] = origin[2];
}

/* --- member 4: dot_class_signed_result --- */


f32 dot_class_signed_result(f32 *v0, f32 *v1, f32 *v2) {
    f32 cross[16];
    f32 dot = v0[0] * v1[0] + v0[1] * v1[1] + v0[2] * v1[2];
    f32 ang;

    if (dot < -1.0f) {
        dot = -1.0f;
    } else if (dot > 1.0f) {
        dot = 1.0f;
    }
    if (dot == 1.0f) {
        return 0.0f;
    }
    if (dot == -1.0f) {
        return 180.0f;
    }
    ang = 90.0f - math_scalar_util(dot) * F5_RAD2DEG_F;
    cross[0] = v0[1] * v1[2] - v0[2] * v1[1];
    cross[1] = v0[2] * v1[0] - v0[0] * v1[2];
    cross[2] = v0[0] * v1[1] - v0[1] * v1[0];
    if (cross[0] * v2[0] + cross[1] * v2[1] + cross[2] * v2[2] > 0.0f) {
        return ang;
    }
    return -ang;
}

/* --- member 5: build_orient_basis_matrix_from_dir_vec --- */


void build_orient_basis_matrix_from_dir_vec(f32 *pOutMat, f32 *pDirVec) {
    SithVec3Padded crossVecA;
    SithVec3Padded crossVecB;

    crossVecA.x = pDirVec[1] * def_plane_nrm_x[2] - pDirVec[2] * def_plane_nrm_x[1];
    crossVecA.y = pDirVec[2] * def_plane_nrm_x[0] - pDirVec[0] * def_plane_nrm_x[2];
    crossVecA.z = pDirVec[0] * def_plane_nrm_x[1] - pDirVec[1] * def_plane_nrm_x[0];
    if (vec3_normalize(&crossVecA) == 0.0f) {
        crossVecB.x = rdroid_xVector3[1] * pDirVec[2] - rdroid_xVector3[2] * pDirVec[1];
        crossVecB.y = rdroid_xVector3[2] * pDirVec[0] - rdroid_xVector3[0] * pDirVec[2];
        crossVecB.z = rdroid_xVector3[0] * pDirVec[1] - rdroid_xVector3[1] * pDirVec[0];
        vec3_normalize(&crossVecB);
        crossVecA.x = pDirVec[1] * crossVecB.z - pDirVec[2] * crossVecB.y;
        crossVecA.y = pDirVec[2] * crossVecB.x - pDirVec[0] * crossVecB.z;
        crossVecA.z = pDirVec[0] * crossVecB.y - pDirVec[1] * crossVecB.x;
    } else {
        crossVecB.x = crossVecA.y * pDirVec[2] - crossVecA.z * pDirVec[1];
        crossVecB.y = crossVecA.z * pDirVec[0] - crossVecA.x * pDirVec[2];
        crossVecB.z = crossVecA.x * pDirVec[1] - crossVecA.y * pDirVec[0];
    }
    pOutMat[2] = crossVecB.x;
    pOutMat[5] = crossVecB.y;
    pOutMat[8] = crossVecB.z;
    pOutMat[1] = pDirVec[0];
    pOutMat[4] = pDirVec[1];
    {
        f32 valF = pDirVec[2];
        f32 z = 0.0f;
        f32 x = crossVecA.x;
        f32 y = crossVecA.y;
        f32 w = crossVecA.z;
        pOutMat[11] = z;
        pOutMat[10] = z;
        pOutMat[9] = z;
        pOutMat[0] = x;
        pOutMat[3] = y;
        pOutMat[6] = w;
        pOutMat[7] = valF;
    }
}

/* --- member 6: rs3d_forward_then_store_trio --- */

f32 rs3d_forward_then_store_trio(SithWorldMat4x3Pad *mat, F5Vec3f *euler, F5Vec3f *pos) {
    f32 z;

    euler_to_rotation_matrix(mat, euler);
    mat->pos.x = pos->x;
    mat->pos.y = pos->y;
    z = pos->z;
    mat->pos.z = z;
    return z;
}

/* --- member 7: rs3d_forward_then_zero_trio --- */
void rs3d_forward_then_zero_trio(s32 record_base, F5Vec3f *euler) {
    euler_to_rotation_matrix(F5_PTR(void, record_base), euler);
    {
        f32 z = 0.0f;
        F5_PTR(SithWorldMat4x3Pad, record_base)->pos.z = z;
        F5_PTR(SithWorldMat4x3Pad, record_base)->pos.y = z;
        F5_PTR(SithWorldMat4x3Pad, record_base)->pos.x = z;
    }
}

/* --- member 8: mat34_identity_translate_set --- */

f32 mat34_identity_translate_set(f32 *mat, F5Vec3f *pos) {
    f32 y;

    mem_zero_dcache(mat, 0x30);
    mat[8] = 1.0f;
    mat[4] = 1.0f;
    mat[0] = 1.0f;
    mat[9] = pos->x;
    y = pos->y;
    mat[10] = y;
    mat[11] = pos->z;
    return y;
}

/* --- member 9: matrix34_orthonormalize --- */


void matrix34_orthonormalize(f32 *mat34Ptr) {
    F5Vec3fPadded matCol2Vec;
    F5Vec3fPadded matCol0Vec;
    F5Vec3fPadded matCol1Vec;

    matCol2Vec.x = mat34Ptr[2];
    matCol2Vec.y = mat34Ptr[5];
    matCol2Vec.z = mat34Ptr[8];
    matCol0Vec.x = mat34Ptr[0];
    matCol0Vec.y = mat34Ptr[3];
    matCol0Vec.z = mat34Ptr[6];
    matCol1Vec.x = mat34Ptr[1];
    matCol1Vec.y = mat34Ptr[4];
    matCol1Vec.z = mat34Ptr[7];
    math_scalar_util_6(&matCol2Vec, &matCol0Vec, &matCol1Vec);
    vec3_normalize(&matCol1Vec);
    vec3_normalize(&matCol2Vec);
    math_scalar_util_6(&matCol0Vec, &matCol1Vec, &matCol2Vec);
    mat34Ptr[2] = matCol2Vec.x;
    mat34Ptr[5] = matCol2Vec.y;
    mat34Ptr[8] = matCol2Vec.z;
    mat34Ptr[0] = matCol0Vec.x;
    mat34Ptr[3] = matCol0Vec.y;
    mat34Ptr[6] = matCol0Vec.z;
    mat34Ptr[1] = matCol1Vec.x;
    mat34Ptr[4] = matCol1Vec.y;
    mat34Ptr[7] = matCol1Vec.z;
}

/* --- member 10: mat3_transform_vec --- */

void mat3_transform_vec(float *result_vec,float *src_vec,float *rot3x3)

{
  *result_vec = *rot3x3 * *src_vec + rot3x3[3] * src_vec[1] + rot3x3[6] * src_vec[2];
  result_vec[1] = rot3x3[1] * *src_vec + rot3x3[4] * src_vec[1] + rot3x3[7] * src_vec[2];
  result_vec[2] = rot3x3[2] * *src_vec + rot3x3[5] * src_vec[1] + rot3x3[8] * src_vec[2];
  return;
}

/* --- member 11: xform_euler_wrap_pair --- */

void xform_euler_wrap_pair(s32 scalarApplyValueWord, F5Vec3f *euler) {
    s32 mtx[16];
    s32 *p = mtx;

    euler_to_rotation_matrix(p, euler);
    p[11] = 0;
    p[10] = 0;
    p[9] = 0;
    math_scalar_util_5(p, scalarApplyValueWord, scalarApplyValueWord);
}

/* --- member 12: xform_euler_wrap_trio --- */

void xform_euler_wrap_trio(s32 scalarApplyValueWord, s32 scalarApplyKindWord, s32 eulerInputPtrWord) {
    s32 mtx[16];
    s32 *p = mtx;

    euler_to_rotation_matrix(p, F5_PTR(void, eulerInputPtrWord));
    p[11] = 0;
    p[10] = 0;
    p[9] = 0;
    math_scalar_util_5(p, scalarApplyKindWord, scalarApplyValueWord);
}

/* --- member 13: rotate_vec2_z_degrees --- */


void rotate_vec2_z_degrees(F5Vec3f *dst, F5Vec3f *src, f32 deg) {
    f32 rad = deg * F5_DEG2RAD_F;
    f32 s = math_sin(rad);
    f32 c = __cosf(rad);
    dst->x = c * src->x - s * src->y;
    dst->y = s * src->x + c * src->y;
    dst->z = src->z;
}

/* --- member 14: stdMath_NormalizeAngle --- */

f32 stdMath_NormalizeAngle(f32 angleDegFloat) {
    f32 normAngle;

    if (angleDegFloat < 0.0f) {
        angleDegFloat = -angleDegFloat;
        if (angleDegFloat < 360.0f) {
            normAngle = 360.0f - angleDegFloat;
        } else {
            normAngle = 360.0f - (angleDegFloat - ((f32)(s32)(angleDegFloat * F5_INV_360_F) * 360.0f));
        }
    } else {
        if (angleDegFloat < 360.0f) {
            return angleDegFloat;
        }
        normAngle = angleDegFloat / 360.0f;
        normAngle = angleDegFloat - ((f32)(s32)normAngle * 360.0f);
    }
    if (360.0f <= normAngle) {
        normAngle = 0.0f;
    }
    return normAngle;
}

/* --- member 15: wrap_angle_deg_to_signed_180 --- */

f32 wrap_angle_deg_to_signed_180(f32 angleDegIn) {
    f32 negAngleMagFloat;
    f32 normAngle;
    s32 n;

    normAngle = angleDegIn;
    if (normAngle < 0.0f) {
        negAngleMagFloat = -normAngle;
        if (negAngleMagFloat < 360.0f) {
            normAngle = 360.0f - negAngleMagFloat;
        } else {
            normAngle = 360.0f - (negAngleMagFloat - ((n = (s32)(negAngleMagFloat * F5_INV_360_F), (f32)n * 360.0f)));
        }
        goto clamp_wrap;
    }
    if (!(normAngle < 360.0f)) {
        normAngle -= (n = (s32)(normAngle / 360.0f), (f32)n * 360.0f);
clamp_wrap:
        if (360.0f <= normAngle) {
            normAngle = 0.0f;
        }
    }
    if (180.0f < normAngle) {
        normAngle = -(360.0f - normAngle);
    }
    return normAngle;
}

/* --- member 16: vec2_octagonal_dist_approx --- */
f32 vec2_octagonal_dist_approx(f32 vecXFloat, f32 vecYFloat)
{
  f32 absX;
  f32 absY;
  f32 maxAxis;
  absX = vecXFloat;
  absY = vecYFloat;
  if (absX < 0.0f)
  {
    absX = -absX;
  }
  if (absY < 0.0f)
  {
    absY = -absY;
  }
  maxAxis = absY;
  if (absY < absX)
  {
    maxAxis = absX;
  }
  if (absX < absY)
  {
    absY = absX;
  }
  absX = maxAxis;
  return absX + (absY * (0.5f));
}
