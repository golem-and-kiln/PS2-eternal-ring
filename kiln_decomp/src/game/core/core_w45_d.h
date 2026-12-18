/* Triangle drop and upright cylinder collision tests writing results to scratchpad. */
#ifndef ER_CORE_CORE_W45_D_H
#define ER_CORE_CORE_W45_D_H

#include "common.h"

#define CORE_W45_D_SPR_BASE 0x70000000
#define CORE_W45_D_COLLISION ((CoreW45DCollisionResult *)CORE_W45_D_SPR_BASE)
#define CORE_W45_D_PARALLEL_EPSILON 0.00001f

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit;      /* 0x10 */
    f32 distance; /* 0x14 */
} CoreW45DCollisionResult;

extern f32 drop_tri_zero_threshold[];

void core_w45_d_drop_onto_triangle(f32 *corner_a, f32 *corner_b, f32 *corner_c, f32 *point);
void core_w45_d_cylinder_cylinder(f32 *base, f32 *other_base, f32 radius, f32 height, f32 other_radius, f32 other_height);
void core_w45_d_point_cylinder(f32 *point, f32 *origin, f32 radius_squared, f32 height);

#endif
