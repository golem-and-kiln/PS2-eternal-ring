/* Upright cylinder-cylinder and point-cylinder collision tests (0x00123C28 - 0x00123DF4). */
#include "common.h"
#include <libvu0.h>
#include "core/core_w45_d.h"
#include "math/vu0.h"

void core_w45_d_cylinder_cylinder(f32 *base, f32 *other_base, f32 radius, f32 height, f32 other_radius, f32 other_height) {
    f32 delta[4];
    f32 reach;
    f32 level;
    f32 other_level;

    reach = radius + other_radius;
    CORE_W45_D_COLLISION->hit = 0;
    Vector_Subtract(delta, other_base, base);
    reach *= reach;
    if (reach <= delta[0] * delta[0] + delta[2] * delta[2]) {
        return;
    }
    delta[1] = 0.0f;
    sceVu0Normalize(delta, delta);
    CORE_W45_D_COLLISION->point[0] = other_base[0] - delta[0] * other_radius;
    CORE_W45_D_COLLISION->point[2] = other_base[2] - delta[2] * other_radius;
    level = base[1];
    other_level = other_base[1];
    if (other_level < level - height) {
        CORE_W45_D_COLLISION->point[1] = level - height;
    } else if (level < other_level - other_height) {
        CORE_W45_D_COLLISION->point[1] = other_level - other_height;
    } else {
        CORE_W45_D_COLLISION->point[1] = level;
        CORE_W45_D_COLLISION->hit = 1;
    }
}

void core_w45_d_point_cylinder(f32 *point, f32 *origin, f32 radius_squared, f32 height) {
    f32 delta[4];
    f32 point_y;
    f32 origin_y;

    point_y = point[1];
    origin_y = origin[1];
    if (origin_y < point_y) {
        return;
    }
    if (point_y < origin_y - height) {
        return;
    }
    Vector_Subtract(delta, point, origin);
    if (delta[0] * delta[0] + delta[2] * delta[2] < radius_squared) {
        CORE_W45_D_COLLISION->hit = 1;
    }
}
