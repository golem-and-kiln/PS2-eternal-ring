/* Vertical drop-onto-triangle collision test (0x001239B0 - 0x00123BA8). */
#include "common.h"
#include "core/core_w45_d.h"
#include "math/vu0.h"

void core_w45_d_drop_onto_triangle(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point) {
    f32 foot[4];
    f32 edge_a[4];
    f32 edge_c[4];
    f32 from_b[4];
    f32 normal[4];
    f32 denominator;
    f32 weight_a;
    f32 weight_c;
    f32 limit;

    CORE_W45_D_COLLISION->hit = 0;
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
        :
        : "r"(corner_a), "r"(corner_b), "r"(corner_c), "r"(edge_a), "r"(edge_c), "r"(normal));
#else
    Vector_Subtract(edge_a, corner_a, corner_b);
    Vector_Subtract(edge_c, corner_c, corner_b);
    Vector_Cross(normal, edge_a, edge_c);
#endif
    denominator = normal[1];
    if (-CORE_W45_D_PARALLEL_EPSILON < denominator && denominator < CORE_W45_D_PARALLEL_EPSILON) {
        return;
    }
    limit = drop_tri_zero_threshold[0];
    denominator = (normal[0] * corner_a[0] + denominator * corner_a[1] + normal[2] * corner_a[2] +
                   (-normal[0] * point[0] - denominator * point[1] - normal[2] * point[2])) /
                  denominator;
    if (denominator < limit) {
        return;
    }
    if (8192.0f < denominator) {
        return;
    }
    foot[0] = point[0];
    foot[1] = point[1] + denominator;
    foot[2] = point[2];
    CORE_W45_D_COLLISION->distance = denominator;
    Vector_Subtract(from_b, foot, corner_b);
    denominator = edge_c[0] * edge_a[2] - edge_c[2] * edge_a[0];
    weight_c = from_b[0] * edge_a[2] - from_b[2] * edge_a[0];
    weight_a = from_b[2] * edge_c[0] - from_b[0] * edge_c[2];
    weight_c /= denominator;
    weight_a /= denominator;
    if (weight_c < limit) {
        return;
    }
    if (weight_a < limit) {
        return;
    }
    if (weight_c + weight_a <= 1.0f) {
        CORE_W45_D_COLLISION->hit = 1;
        CORE_W45_D_COLLISION->point[1] = foot[1];
    }
}
