/* Point-capsule collision test (0x00122988 - 0x00122B67). */
#include "common.h"
#include "core/core_w45_h.h"

void core_w45_h_test_point_capsule(f32 *point, f32 *base, f32 *axis, f32 reach_squared, f32 length) {
    f32 offset[4];
    f32 from_base[4];
    f32 along;
    f32 distance_squared;

    CORE_W45_H_COLLISION->hit = 0;
    along = axis[0] * point[0] + axis[1] * point[1] + axis[2] * point[2];
    along += -axis[0] * base[0] - axis[1] * base[1] - axis[2] * base[2];
    if (along < 0.0f) {
        Vector_Subtract(from_base, point, base);
        distance_squared = from_base[0] * from_base[0] + from_base[1] * from_base[1] + from_base[2] * from_base[2];
        if (distance_squared < reach_squared) {
            Vector_Copy(CORE_W45_H_COLLISION->point, base);
            CORE_W45_H_COLLISION->hit = 1;
            return;
        }
    }
    if (length < along) {
        Vector_Scale(offset, axis, length);
        Vector_Add(offset, axis, offset);
        Vector_Subtract(offset, point, offset);
        distance_squared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
        if (distance_squared < reach_squared) {
            Vector_Copy(CORE_W45_H_COLLISION->point, offset);
            CORE_W45_H_COLLISION->hit = 1;
            return;
        }
    }
    Vector_Subtract(offset, point, base);
    distance_squared = offset[0] * offset[0] + offset[1] * offset[1] + offset[2] * offset[2];
    distance_squared -= along * along;
    if (distance_squared < reach_squared) {
        CORE_W45_H_COLLISION->hit = 1;
    }
}
