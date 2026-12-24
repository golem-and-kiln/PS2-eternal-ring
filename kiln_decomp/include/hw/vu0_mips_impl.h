/* PS2 VU0 macro-mode MIPS R5900 implementations isolated from src/game/math/vu0.c. */
#ifndef ER_HW_VU0_MIPS_IMPL_H
#define ER_HW_VU0_MIPS_IMPL_H

#ifdef __mips__
/* VU0 macro-mode helpers: vector and matrix arithmetic on 16-byte vectors (four floats), and the transform,
   projection and lighting steps of model drawing, which keep their matrices in VU0 registers between calls
   (vf1-vf4 the projection matrix, vf5-vf7 the light directions, vf8-vf11 the light colors, vf12/vf13 the fog
   terms). */


#ifndef __mips__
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
#endif

/* Copies one 16-byte vector (the same code as libvu0's sceVu0CopyVector). */
void Vector_Copy(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lq $6, 0x0(%1)\n"
        "sq $6, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "$6", "memory");
#else
    memcpy(dst, src, 16);
#endif
}

/* Copies one 16-byte vector: the same code as Vector_Copy, a second copy of it. */
void Vector_CopyQuadword(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lq $6, 0x0(%1)\n"
        "sq $6, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "$6", "memory");
#else
    memcpy(dst, src, 16);
#endif
}

/* Loads the matrix the projections apply into vf1 to vf4. */
void Vu0_LoadMatrix(void *matrix) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf1, 0x0(%0)\n"
        "lqc2 $vf2, 0x10(%0)\n"
        "lqc2 $vf3, 0x20(%0)\n"
        "lqc2 $vf4, 0x30(%0)\n"
        : : "r"(matrix));
#else
    vu0_load_rows(1, matrix, 4);
#endif
}

/* Loads the three light directions Vu0_LightColor takes the normal against into vf5 to vf7. */
void Vu0_LoadLightDirections(void *rows) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf5, 0x0(%0)\n"
        "lqc2 $vf6, 0x10(%0)\n"
        "lqc2 $vf7, 0x20(%0)\n"
        : : "r"(rows));
#else
    vu0_load_rows(5, rows, 3);
#endif
}

/* Loads the three light colors and the ambient color (the last row) Vu0_LightColor uses into vf8 to vf11. */
void Vu0_LoadLightColors(void *matrix) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf8, 0x0(%0)\n"
        "lqc2 $vf9, 0x10(%0)\n"
        "lqc2 $vf10, 0x20(%0)\n"
        "lqc2 $vf11, 0x30(%0)\n"
        : : "r"(matrix));
#else
    vu0_load_rows(8, matrix, 4);
#endif
}

/* Loads the two terms the fog projections build w from (w = first.w + second.w / w) into vf12 and vf13. */
void Vu0_LoadFogTerms(void *first, void *second) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf12, 0x0(%0)\n"
        "lqc2 $vf13, 0x0(%1)\n"
        : : "r"(first), "r"(second));
#else
    vu0_load_rows(12, first, 1);
    vu0_load_rows(13, second, 1);
#endif
}

/* Applies the vf1-vf4 matrix to a point, divides by w and stores the result as fixed point with 4 fraction
   bits: the screen position. */
void Vu0_ProjectToScreen(void *screen, void *point) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf16w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmulq.xyzw $vf26, $vf16, Q\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vftoi4.xyzw $vf16, $vf26\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(screen), "r"(point) : "memory");
#else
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
#endif
}

/* Vu0_ProjectToScreen with the fog value in w: vf12.w + vf13.w / w. */
void Vu0_ProjectToScreenFog(void *screen, void *point) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%1)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf16w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmula.w ACC, $vf12, $vf0\n"
        "vmaddq.w $vf26, $vf13, Q\n"
        "vmulq.xyz $vf26, $vf16, Q\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vftoi4.xyzw $vf16, $vf26\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf16, 0(%0)"
        : : "r"(screen), "r"(point));
#else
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
#endif
}

/* Vu0_ProjectToScreen for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreen3(void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%3)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "lqc2 $vf17, 0(%4)\n"
        "lqc2 $vf18, 0(%5)\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf16w\n"
        "vnop\n"
        "vmulax.xyzw ACC, $vf1, $vf17x\n"
        "vmadday.xyzw ACC, $vf2, $vf17y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf17z\n"
        "vmaddw.xyzw $vf17, $vf4, $vf17w\n"
        "vmulax.xyzw ACC, $vf1, $vf18x\n"
        "vmulq.xyzw $vf26, $vf16, Q\n"
        "vmadday.xyzw ACC, $vf2, $vf18y\n"
        "vdiv Q, $vf0w, $vf17w\n"
        "vnop\n"
        "vmaddaz.xyzw ACC, $vf3, $vf18z\n"
        "vmaddw.xyzw $vf18, $vf4, $vf18w\n"
        "vftoi4.xyzw $vf16, $vf26\n"
        "vnop\n"
        "vnop\n"
        "vmulq.xyzw $vf27, $vf17, Q\n"
        "vdiv Q, $vf0w, $vf18w\n"
        "sqc2 $vf16, 0(%0)\n"
        "vnop\n"
        "vftoi4.xyzw $vf17, $vf27\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmulq.xyzw $vf28, $vf18, Q\n"
        "sqc2 $vf17, 0(%1)\n"
        "vnop\n"
        "vnop\n"
        "vftoi4.xyzw $vf18, $vf28\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf18, 0(%2)\n"
        : : "r"(screen0), "r"(screen1), "r"(screen2), "r"(point0), "r"(point1), "r"(point2) : "memory");
#else
    Vu0_ProjectToScreen(screen0, point0);
    Vu0_ProjectToScreen(screen1, point1);
    Vu0_ProjectToScreen(screen2, point2);
#endif
}

/* Vu0_ProjectToScreenFog for the three points of a triangle, interleaved. */
void Vu0_ProjectToScreenFog3(void *screen0, void *screen1, void *screen2, void *point0, void *point1, void *point2) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%3)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "lqc2 $vf17, 0(%4)\n"
        "lqc2 $vf18, 0(%5)\n"
        "vnop\n"
        "vdiv Q, $vf0w, $vf16w\n"
        "vmulax.xyzw ACC, $vf1, $vf17x\n"
        "vmadday.xyzw ACC, $vf2, $vf17y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf17z\n"
        "vmaddw.xyzw $vf17, $vf4, $vf17w\n"
        "vnop\n"
        "vmula.w ACC, $vf12, $vf0\n"
        "vmaddq.w $vf26, $vf13, Q\n"
        "vmulq.xyz $vf26, $vf16, Q\n"
        "vdiv Q, $vf0w, $vf17w\n"
        "vmulax.xyzw ACC, $vf1, $vf18x\n"
        "vmadday.xyzw ACC, $vf2, $vf18y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf18z\n"
        "vmaddw.xyzw $vf18, $vf4, $vf18w\n"
        "vftoi4.xyzw $vf16, $vf26\n"
        "vmula.w ACC, $vf12, $vf0\n"
        "vmaddq.w $vf27, $vf13, Q\n"
        "vmulq.xyz $vf27, $vf17, Q\n"
        "vdiv Q, $vf0w, $vf18w\n"
        "sqc2 $vf16, 0(%0)\n"
        "vnop\n"
        "vftoi4.xyzw $vf17, $vf27\n"
        "vnop\n"
        "vnop\n"
        "vmula.w ACC, $vf12, $vf0\n"
        "vmaddq.w $vf28, $vf13, Q\n"
        "vmulq.xyz $vf28, $vf18, Q\n"
        "sqc2 $vf17, 0(%1)\n"
        "vnop\n"
        "vnop\n"
        "vftoi4.xyzw $vf18, $vf28\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf18, 0(%2)\n"
        : : "r"(screen0), "r"(screen1), "r"(screen2), "r"(point0), "r"(point1), "r"(point2) : "memory");
#else
    Vu0_ProjectToScreenFog(screen0, point0);
    Vu0_ProjectToScreenFog(screen1, point1);
    Vu0_ProjectToScreenFog(screen2, point2);
#endif
}

/* Lights a vertex: the normal against the vf5-vf7 directions (negative amounts count as 0), those amounts
   through the vf8-vf11 colors plus the ambient row, times the vertex color; stored as integers. */
void Vu0_LightColor(void *color_out, void *normal, void *color) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%1)\n"
        "lqc2 $vf19, 0(%2)\n"
        "vmulax.xyzw ACC, $vf5, $vf16x\n"
        "vmadday.xyzw ACC, $vf6, $vf16y\n"
        "vmaddz.xyzw $vf16, $vf7, $vf16z\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmaxx.xyzw $vf16, $vf16, $vf0x\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmulax.xyzw ACC, $vf8, $vf16x\n"
        "vmadday.xyzw ACC, $vf9, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf10, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf11, $vf0w\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vmul.xyzw $vf16, $vf16, $vf19\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vftoi0.xyzw $vf16, $vf16\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf16, 0(%0)\n"
        : : "r"(color_out), "r"(normal), "r"(color) : "memory");
#else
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
#endif
}

/* Vu0_LightColor for the three vertices of a triangle, interleaved. */
void Vu0_LightColor3(void *color_out0, void *color_out1, void *color_out2, void *normal0, void *normal1, void *normal2,
                     void *color0, void *color1, void *color2) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%3)\n"
        "vmulax.xyzw ACC, $vf5, $vf16x\n"
        "vmadday.xyzw ACC, $vf6, $vf16y\n"
        "vmaddz.xyzw $vf16, $vf7, $vf16z\n"
        "lqc2 $vf17, 0(%4)\n"
        "vmulax.xyzw ACC, $vf5, $vf17x\n"
        "vmadday.xyzw ACC, $vf6, $vf17y\n"
        "vmaddz.xyzw $vf17, $vf7, $vf17z\n"
        "vmaxx.xyzw $vf16, $vf16, $vf0x\n"
        "lqc2 $vf19, 0(%6)\n"
        "lqc2 $vf18, 0(%5)\n"
        "vmulax.xyzw ACC, $vf8, $vf16x\n"
        "vmadday.xyzw ACC, $vf9, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf10, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf11, $vf0w\n"
        "vmulax.xyzw ACC, $vf5, $vf18x\n"
        "vmadday.xyzw ACC, $vf6, $vf18y\n"
        "vmaddz.xyzw $vf18, $vf7, $vf18z\n"
        "vmaxx.xyzw $vf17, $vf17, $vf0x\n"
        "vmul.xyzw $vf16, $vf16, $vf19\n"
        "vmulax.xyzw ACC, $vf8, $vf17x\n"
        "vmadday.xyzw ACC, $vf9, $vf17y\n"
        "vmaddaz.xyzw ACC, $vf10, $vf17z\n"
        "vmaddw.xyzw $vf17, $vf11, $vf0w\n"
        "vftoi0.xyzw $vf16, $vf16\n"
        "vmaxx.xyzw $vf18, $vf18, $vf0x\n"
        "lqc2 $vf20, 0(%7)\n"
        "vmul.xyzw $vf17, $vf17, $vf20\n"
        "sqc2 $vf16, 0(%0)\n"
        "vmulax.xyzw ACC, $vf8, $vf18x\n"
        "vmadday.xyzw ACC, $vf9, $vf18y\n"
        "vmaddaz.xyzw ACC, $vf10, $vf18z\n"
        "vmaddw.xyzw $vf18, $vf11, $vf0w\n"
        "vftoi0.xyzw $vf17, $vf17\n"
        "vnop\n"
        "lqc2 $vf21, 0(%8)\n"
        "vmul.xyzw $vf18, $vf18, $vf21\n"
        "sqc2 $vf17, 0(%1)\n"
        "vnop\n"
        "vnop\n"
        "vftoi0.xyzw $vf18, $vf18\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "sqc2 $vf18, 0(%2)\n"
        : : "r"(color_out0), "r"(color_out1), "r"(color_out2), "r"(normal0), "r"(normal1), "r"(normal2),
            "r"(color0), "r"(color1), "r"(color2) : "memory");
#else
    Vu0_LightColor(color_out0, normal0, color0);
    Vu0_LightColor(color_out1, normal1, color1);
    Vu0_LightColor(color_out2, normal2, color2);
#endif
}

/* dst = matrix * src, 4x4 matrices. */
void Matrix_Multiply(void *dst, void *matrix, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "lqc2 $vf22, 0x0(%2)\n"
        "lqc2 $vf23, 0x10(%2)\n"
        "lqc2 $vf24, 0x20(%2)\n"
        "lqc2 $vf25, 0x30(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf22x\n"
        "vmadday.xyzw ACC, $vf2, $vf22y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf22z\n"
        "vmaddw.xyzw $vf22, $vf4, $vf22w\n"
        "vmulax.xyzw ACC, $vf1, $vf23x\n"
        "vmadday.xyzw ACC, $vf2, $vf23y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf23z\n"
        "vmaddw.xyzw $vf23, $vf4, $vf23w\n"
        "vmulax.xyzw ACC, $vf1, $vf24x\n"
        "vmadday.xyzw ACC, $vf2, $vf24y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf24z\n"
        "vmaddw.xyzw $vf24, $vf4, $vf24w\n"
        "vmulax.xyzw ACC, $vf1, $vf25x\n"
        "vmadday.xyzw ACC, $vf2, $vf25y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf25z\n"
        "vmaddw.xyzw $vf25, $vf4, $vf25w\n"
        "sqc2 $vf22, 0x0(%0)\n"
        "sqc2 $vf23, 0x10(%0)\n"
        "sqc2 $vf24, 0x20(%0)\n"
        "sqc2 $vf25, 0x30(%0)\n"
        : : "r"(dst), "r"(matrix), "r"(src) : "memory");
#else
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
#endif
}

/* dst = matrix * src, all four components. */
void Vector_ApplyMatrix(void *dst, void *matrix, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "lqc2 $vf16, 0x0(%2)\n"
        "vmulax.xyzw ACC, $vf1, $vf16x\n"
        "vmadday.xyzw ACC, $vf2, $vf16y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf16z\n"
        "vmaddw.xyzw $vf16, $vf4, $vf16w\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(matrix), "r"(src) : "memory");
#else
    const f32 *mat = (const f32 *)matrix;
    const f32 *vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    f32 work[4];
    s32 col;

    for (col = 0; col < 4; col++) {
        work[col] = mat[col] * vec[0] + mat[4 + col] * vec[1] + mat[8 + col] * vec[2] + mat[12 + col] * vec[3];
    }
    memcpy(out_vec, work, sizeof(work));
#endif
}

/* dst = lhs * rhs component by component, all four components. */
void Vector_MultiplyComponents(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vmul.xyzw $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] * rhs_vec[i];
    }
#endif
}

/* Converts a float vector to fixed point with 4 fraction bits. */
void Vector_ToFixed4(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "vftoi4.xyzw $vf16, $vf16\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "memory");
#else
    const f32 *src_vec = (const f32 *)src;
    s32 *out_vec = (s32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (s32)(src_vec[i] * 16.0f);
    }
#endif
}

/* Converts a float vector to integers. */
void Vector_ToInt(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "vftoi0.xyzw $vf16, $vf16\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "memory");
#else
    const f32 *src_vec = (const f32 *)src;
    s32 *out_vec = (s32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (s32)src_vec[i];
    }
#endif
}

/* Converts a fixed point vector with 4 fraction bits to floats. */
void Vector_FromFixed4(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "vitof4.xyzw $vf16, $vf16\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "memory");
#else
    const s32 *src_vec = (const s32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (f32)src_vec[i] / 16.0f;
    }
#endif
}

/* Converts an integer vector to floats. */
void Vector_FromInt(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "vitof0.xyzw $vf16, $vf16\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src) : "memory");
#else
    const s32 *src_vec = (const s32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = (f32)src_vec[i];
    }
#endif
}

/* dst = lhs + rhs (x, y, z only). */
void Vector_Add(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vadd.xyz $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = lhs_vec[i] + rhs_vec[i];
    }
#endif
}

/* dst = lhs + rhs, all four components. */
void Vector_Add4(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vadd.xyzw $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] + rhs_vec[i];
    }
#endif
}

/* dst = lhs - rhs (x, y, z only). */
void Vector_Subtract(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vsub.xyz $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = lhs_vec[i] - rhs_vec[i];
    }
#endif
}

/* dst = lhs - rhs, all four components. */
void Vector_Subtract4(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vsub.xyzw $vf16, $vf16, $vf17\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = lhs_vec[i] - rhs_vec[i];
    }
#endif
}

/* dst = src * scale (x, y, z only). */
void Vector_Scale(void *dst, void *src, f32 scale) {
#ifdef __mips__
    __asm__ volatile(
        "mfc1 $2, %2\n"
        "lqc2 $vf16, 0x0(%1)\n"
        "qmtc2 $2, $vf31\n"
        "vmulx.xyz $vf16, $vf16, $vf31x\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src), "f"(scale) : "$2", "memory");
#else
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = src_vec[i] * scale;
    }
#endif
}

/* dst = src * scale, all four components. */
void Vector_Scale4(void *dst, void *src, f32 scale) {
#ifdef __mips__
    __asm__ volatile(
        "mfc1 $2, %2\n"
        "lqc2 $vf16, 0x0(%1)\n"
        "qmtc2 $2, $vf31\n"
        "vmulx.xyzw $vf16, $vf16, $vf31x\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(src), "f"(scale) : "$2", "memory");
#else
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 4; i++) {
        out_vec[i] = src_vec[i] * scale;
    }
#endif
}

/* dst = lhs x rhs, the cross product. */
void Vector_Cross(void *dst, void *lhs, void *rhs) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%1)\n"
        "lqc2 $vf17, 0x0(%2)\n"
        "vopmula.xyz ACC, $vf16, $vf17\n"
        "vopmsub.xyz $vf16, $vf17, $vf16\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    const f32 *lhs_vec = (const f32 *)lhs;
    const f32 *rhs_vec = (const f32 *)rhs;
    f32 *out_vec = (f32 *)dst;
    f32 x = lhs_vec[1] * rhs_vec[2] - lhs_vec[2] * rhs_vec[1];
    f32 y = lhs_vec[2] * rhs_vec[0] - lhs_vec[0] * rhs_vec[2];
    f32 z = lhs_vec[0] * rhs_vec[1] - lhs_vec[1] * rhs_vec[0];

    out_vec[0] = x;
    out_vec[1] = y;
    out_vec[2] = z;
#endif
}

/* dst = vector0 * weights.x + vector1 * weights.y + vector2 * weights.z + vector3 * weights.w (x, y, z only). */
void Vector_WeightedSum4(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 *weights) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0x0(%5)\n"
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x0(%2)\n"
        "lqc2 $vf3, 0x0(%3)\n"
        "lqc2 $vf4, 0x0(%4)\n"
        "vmulax.xyz ACC, $vf1, $vf16x\n"
        "vmadday.xyz ACC, $vf2, $vf16y\n"
        "vmaddaz.xyz ACC, $vf3, $vf16z\n"
        "vmaddw.xyz $vf16, $vf4, $vf16w\n"
        "sqc2 $vf16, 0x0(%0)\n"
        : : "r"(dst), "r"(vector0), "r"(vector1), "r"(vector2), "r"(vector3), "r"(weights) : "memory");
#else
    const f32 *vec0 = (const f32 *)vector0;
    const f32 *vec1 = (const f32 *)vector1;
    const f32 *vec2 = (const f32 *)vector2;
    const f32 *vec3 = (const f32 *)vector3;
    f32 *out_vec = (f32 *)dst;
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = vec0[i] * weights[0] + vec1[i] * weights[1] + vec2[i] * weights[2] + vec3[i] * weights[3];
    }
#endif
}

/* dst = src scaled to length 1 (x, y, z only). */
void Vector_Normalize(void *dst, void *src) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%1)\n"
        "vmul.xyz $vf17, $vf16, $vf16\n"
        "vaddx.z $vf17, $vf17, $vf17x\n"
        "vaddy.z $vf17, $vf17, $vf17y\n"
        "vsqrt Q, $vf17z\n"
        "vwaitq\n"
        "vmulq.xyzw $vf17, $vf0, Q\n"
        "vdiv Q, $vf0w, $vf17w\n"
        "vwaitq\n"
        "vmulq.xyz $vf16, $vf16, Q\n"
        "sqc2 $vf16, 0(%0)\n"
        : : "r"(dst), "r"(src) : "memory");
#else
    const f32 *src_vec = (const f32 *)src;
    f32 *out_vec = (f32 *)dst;
    f32 length_sq = src_vec[0] * src_vec[0] + src_vec[1] * src_vec[1] + src_vec[2] * src_vec[2];
    f32 inv_len = 1.0f / sqrtf(length_sq);
    s32 i;

    for (i = 0; i < 3; i++) {
        out_vec[i] = src_vec[i] * inv_len;
    }
#endif
}

#endif
#endif
