/* VU0 macro-mode helpers: vector and matrix arithmetic on 16-byte vectors (four floats), and the transform,
   projection and lighting steps of model drawing, which keep their matrices in VU0 registers between calls
   (vf1-vf4 the projection matrix, vf5-vf7 the light directions, vf8-vf11 the light colors, vf12/vf13 the fog
   terms). */
#include "math/vu0.h"

#ifdef __mips__
#include "hw/vu0_mips_impl.h"
#else
#include <math.h>
#include <string.h>

static f32 s_vu0_vf[32][4] = {
    { 0.0f, 0.0f, 0.0f, 1.0f },
};

static void vu0_load_rows(s32 base_reg, const void *src, s32 row_count) {
    const f32 *rows = (const f32 *)src;
    s32 i;
    s32 j;

    for (i = 0; i < row_count; i++) {
        for (j = 0; j < 4; j++) {
            s_vu0_vf[base_reg + i][j] = rows[i * 4 + j];
        }
    }
}

static void vu0_project_vec(f32 *clip, const f32 *point, s32 base_reg) {
    const f32 (*mat)[4] = &s_vu0_vf[base_reg];
    s32 i;

    for (i = 0; i < 4; i++) {
        clip[i] = mat[0][i] * point[0] + mat[1][i] * point[1] + mat[2][i] * point[2] + mat[3][i] * point[3];
    }
}

/* Copies one 16-byte vector (the same code as libvu0's sceVu0CopyVector). */
void Vector_Copy(void *dst, void *src) {
    memcpy(dst, src, 16);
}

/* Copies one 16-byte vector: the same code as Vector_Copy, a second copy of it. */
void Vector_CopyQuadword(void *dst, void *src) {
    memcpy(dst, src, 16);
}

/* Loads the matrix the projections apply into vf1 to vf4. */
void Vu0_LoadMatrix(void *matrix) {
    vu0_load_rows(1, matrix, 4);
}

/* Loads the three light directions Vu0_LightColor takes the normal against into vf5 to vf7. */
void Vu0_LoadLightDirections(void *rows) {
    vu0_load_rows(5, rows, 3);
}

/* Loads the three light colors and the ambient color (the last row) Vu0_LightColor uses into vf8 to vf11. */
void Vu0_LoadLightColors(void *matrix) {
    vu0_load_rows(8, matrix, 4);
}

/* Loads the two terms the fog projections build w from (w = first.w + second.w / w) into vf12 and vf13. */
void Vu0_LoadFogTerms(void *first, void *second) {
    vu0_load_rows(12, first, 1);
    vu0_load_rows(13, second, 1);
}

/* Applies the vf1-vf4 matrix to a point, divides by w and stores the result as fixed point with 4 fraction
   bits: the screen position. */
void Vu0_ProjectToScreen(void *screen, void *point) {
    const f32 *src_pt = (const f32 *)point;
    s32 *dst_screen = (s32 *)screen;
    f32 clip[4];
    f32 inv_w;
    s32 i;

    vu0_project_vec(clip, src_pt, 1);
    inv_w = 1.0f / clip[3];
    for (i = 0; i < 4; i++) {
        dst_screen[i] = (s32)(clip[i] * inv_w * 16.0f);
    }
}

/* Vu0_ProjectToScreen with the fog value in w: vf12.w + vf13.w / w. */
void Vu0_ProjectToScreenFog(void *screen, void *point) {
    const f32 *src_pt = (const f32 *)point;
    s32 *dst_screen = (s32 *)screen;
    f32 clip[4];
    f32 inv_w;
    f32 fog_w;
    s32 i;

    vu0_project_vec(clip, src_pt, 1);
    inv_w = 1.0f / clip[3];
    for (i = 0; i < 3; i++) {
        dst_screen[i] = (s32)(clip[i] * inv_w * 16.0f);
    }
    fog_w = s_vu0_vf[12][3] + s_vu0_vf[13][3] * inv_w;
    dst_screen[3] = (s32)(fog_w * 16.0f);
}

/* Vu0_ProjectToScreen for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreen3(void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
    Vu0_ProjectToScreen(screen0, point0);
    Vu0_ProjectToScreen(screen1, point1);
    Vu0_ProjectToScreen(screen2, point2);
}

/* Vu0_ProjectToScreenFog for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreenFog3(void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
    Vu0_ProjectToScreenFog(screen0, point0);
    Vu0_ProjectToScreenFog(screen1, point1);
    Vu0_ProjectToScreenFog(screen2, point2);
}

/* Lights a vertex: the normal against the vf5-vf7 directions (negative amounts count as 0), those amounts
   through the vf8-vf11 colors plus the ambient row, times the vertex color; stored as integers. */
void Vu0_LightColor(void *color_out, void *normal, void *color) {
    const f32 *nrm = (const f32 *)normal;
    const f32 *vtx_color = (const f32 *)color;
    s32 *dst_color = (s32 *)color_out;
    f32 dot[4];
    f32 lit[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        dot[i] = s_vu0_vf[5][i] * nrm[0] + s_vu0_vf[6][i] * nrm[1] + s_vu0_vf[7][i] * nrm[2];
        if (dot[i] < 0.0f) {
            dot[i] = 0.0f;
        }
    }
    for (i = 0; i < 4; i++) {
        lit[i] = s_vu0_vf[8][i] * dot[0] + s_vu0_vf[9][i] * dot[1] + s_vu0_vf[10][i] * dot[2] + s_vu0_vf[11][i];
        dst_color[i] = (s32)(lit[i] * vtx_color[i]);
    }
}

/* Vu0_LightColor for the three vertices of a triangle, interleaved. */
void Vu0_LightColor3(void *color_out0, void *color_out1, void *color_out2, void *normal0, void *normal1, void *normal2,
                     void *color0, void *color1, void *color2) {
    Vu0_LightColor(color_out0, normal0, color0);
    Vu0_LightColor(color_out1, normal1, color1);
    Vu0_LightColor(color_out2, normal2, color2);
}

/* dst = matrix * src, 4x4 matrices. */
void Matrix_Multiply(void *dst, void *matrix, void *src) {
    const f32 *lhs_mat = (const f32 *)matrix;
    const f32 *rhs_mat = (const f32 *)src;
    f32 *out_mat = (f32 *)dst;
    f32 work[16];
    s32 row;
    s32 col;

    for (row = 0; row < 4; row++) {
        for (col = 0; col < 4; col++) {
            work[row * 4 + col] = lhs_mat[col] * rhs_mat[row * 4]
                + lhs_mat[4 + col] * rhs_mat[row * 4 + 1]
                + lhs_mat[8 + col] * rhs_mat[row * 4 + 2]
                + lhs_mat[12 + col] * rhs_mat[row * 4 + 3];
        }
    }
    memcpy(out_mat, work, sizeof(work));
}

/* dst = matrix * src, all four components. */
void Vector_ApplyMatrix(void *dst, void *matrix, void *src) {
    const f32 *mat = (const f32 *)matrix;
    const f32 *vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    f32 work[4];
    s32 col;

    for (col = 0; col < 4; col++) {
        work[col] = mat[col] * vec[0] + mat[4 + col] * vec[1] + mat[8 + col] * vec[2] + mat[12 + col] * vec[3];
    }
    memcpy(out_vec, work, sizeof(work));
}

/* dst = lhs * rhs component by component, all four components. */
void Vector_MultiplyComponents(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] * rhs_vec[i];
    }
}

/* Converts a float vector to fixed point with 4 fraction bits. */
void Vector_ToFixed4(void *dst, void *src) {
    const f32 *src_vec = (const f32 *)src;
    s32 *out_vec = (s32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (s32)(src_vec[i] * 16.0f);
    }
}

/* Converts a float vector to integers. */
void Vector_ToInt(void *dst, void *src) {
    const f32 *src_vec = (const f32 *)src;
    s32 *out_vec = (s32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (s32)src_vec[i];
    }
}

/* Converts a fixed point vector with 4 fraction bits to floats. */
void Vector_FromFixed4(void *dst, void *src) {
    const s32 *src_vec = (const s32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (f32)src_vec[i] / 16.0f;
    }
}

/* Converts an integer vector to floats. */
void Vector_FromInt(void *dst, void *src) {
    const s32 *src_vec = (const s32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (f32)src_vec[i];
    }
}

/* dst = lhs + rhs (x, y, z only). */
void Vector_Add(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = lhs_vec[i] + rhs_vec[i];
    }
}

/* dst = lhs + rhs, all four components. */
void Vector_Add4(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] + rhs_vec[i];
    }
}

/* dst = lhs - rhs (x, y, z only). */
void Vector_Subtract(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = lhs_vec[i] - rhs_vec[i];
    }
}

/* dst = lhs - rhs, all four components. */
void Vector_Subtract4(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] - rhs_vec[i];
    }
}

/* dst = src * scale (x, y, z only). */
void Vector_Scale(void *dst, void *src, f32 scale) {
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = src_vec[i] * scale;
    }
}

/* dst = src * scale, all four components. */
void Vector_Scale4(void *dst, void *src, f32 scale) {
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = src_vec[i] * scale;
    }
}

/* dst = lhs x rhs, the cross product. */
void Vector_Cross(void *dst, void *lhs, void *rhs) {
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    f32 x = lhs_vec[1] * rhs_vec[2] - lhs_vec[2] * rhs_vec[1];
    f32 y = lhs_vec[2] * rhs_vec[0] - lhs_vec[0] * rhs_vec[2];
    f32 z = lhs_vec[0] * rhs_vec[1] - lhs_vec[1] * rhs_vec[0];

    out_vec[0] = x;
    out_vec[1] = y;
    out_vec[2] = z;
}

/* dst = vector0 * weights.x + vector1 * weights.y + vector2 * weights.z + vector3 * weights.w (x, y, z only). */
void Vector_WeightedSum4(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 *weights) {
    const f32 *vec0 = (const f32 *)vector0;
    const f32 *vec1 = (const f32 *)vector1;
    const f32 *vec2 = (const f32 *)vector2;
    const f32 *vec3 = (const f32 *)vector3;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = vec0[i] * weights[0] + vec1[i] * weights[1] + vec2[i] * weights[2] + vec3[i] * weights[3];
    }
}

/* dst = src scaled to length 1 (x, y, z only). */
void Vector_Normalize(void *dst, void *src) {
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    f32 length_sq = src_vec[0] * src_vec[0] + src_vec[1] * src_vec[1] + src_vec[2] * src_vec[2];
    f32 inv_len = 1.0f / sqrtf(length_sq);
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = src_vec[i] * inv_len;
    }
}
#endif
