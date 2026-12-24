/* PS2 VU0 / EE inline assembly helpers isolated from src/game/ for clean portable C99. */
#ifndef ER_HW_VU0_INTRINSICS_H
#define ER_HW_VU0_INTRINSICS_H

#include "common.h"

static inline void er_hw_prefetch_30(const void *src) {
#ifdef __mips__
    __asm__ volatile("pref 0x0, 0x30(%0)" : : "r"(src));
#else
    (void)src;
#endif
}

static inline void er_hw_drop_tri_basis(f32 *edge_a, f32 *edge_c, f32 *normal, const f32 *corner_a, const f32 *corner_b, const f32 *corner_c) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf16, 0(%0)\n"
        "lqc2 $vf17, 0(%1)\n"
        "lqc2 $vf18, 0(%2)\n"
        "vnop\n"
        "vnop\n"
        "vsub.xyz $vf19, $vf16, $vf17\n"
        "vsub.xyz $vf20, $vf18, $vf17\n"
        "vnop\n"
        "vnop\n"
        "vnop\n"
        "vopmula.xyz ACC, $vf19, $vf20\n"
        "vopmsub.xyz $vf16, $vf20, $vf19\n"
        "sqc2 $vf19, 0(%3)\n"
        "sqc2 $vf20, 0(%4)\n"
        "vnop\n"
        "sqc2 $vf16, 0(%5)\n"
        : : "r"(corner_a), "r"(corner_b), "r"(corner_c), "r"(edge_a), "r"(edge_c), "r"(normal));
#else
    (void)edge_a; (void)edge_c; (void)normal; (void)corner_a; (void)corner_b; (void)corner_c;
#endif
}

static inline void er_hw_mat3x3_mul(void *dst, const void *lhs, const void *rhs) {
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
        "vmulax.xyz ACC, $vf1, $vf22x\n"
        "vmadday.xyz ACC, $vf2, $vf22y\n"
        "vmaddz.xyz $vf22, $vf3, $vf22z\n"
        "vmulax.xyz ACC, $vf1, $vf23x\n"
        "vmadday.xyz ACC, $vf2, $vf23y\n"
        "vmaddz.xyz $vf23, $vf3, $vf23z\n"
        "vmulax.xyz ACC, $vf1, $vf24x\n"
        "vmadday.xyz ACC, $vf2, $vf24y\n"
        "vmaddz.xyz $vf24, $vf3, $vf24z\n"
        "sqc2 $vf22, 0x0(%0)\n"
        "sqc2 $vf23, 0x10(%0)\n"
        "sqc2 $vf24, 0x20(%0)\n"
        : : "r"(dst), "r"(lhs), "r"(rhs) : "memory");
#else
    (void)dst; (void)lhs; (void)rhs;
#endif
}

static inline void er_hw_transform_world_pos(void *view_mat, const void *world_view_mat, const void *world_mat) {
#ifdef __mips__
    __asm__ volatile(
        "lqc2 $vf25, 0x30(%2)\n"
        "lqc2 $vf1, 0x0(%1)\n"
        "lqc2 $vf2, 0x10(%1)\n"
        "lqc2 $vf3, 0x20(%1)\n"
        "lqc2 $vf4, 0x30(%1)\n"
        "vmulax.xyzw ACC, $vf1, $vf25x\n"
        "vmadday.xyzw ACC, $vf2, $vf25y\n"
        "vmaddaz.xyzw ACC, $vf3, $vf25z\n"
        "vmaddw.xyzw $vf25, $vf4, $vf25w\n"
        "sqc2 $vf25, 0x30(%0)\n"
        : : "r"(view_mat), "r"(world_view_mat), "r"(world_mat) : "memory");
#else
    (void)view_mat; (void)world_view_mat; (void)world_mat;
#endif
}

#endif
