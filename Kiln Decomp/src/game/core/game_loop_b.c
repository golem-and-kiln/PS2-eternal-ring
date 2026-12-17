/* Sphere-cylinder collision query against upright cylindrical bounds. */
#include "common.h"
#include <libvu0.h>
#include "core/game_loop_b.h"
#include "math/vu0.h"

void game_loop_b_sphere_cylinder(f32 *base, f32 *centre, f32 radius, f32 height, f32 reach) {
    f32 delta[4];
    f32 rim[4];
    GameLoopBCollisionResult *result = GAME_LOOP_B_COLLISION;
    f32 distance;

    result->hit = 0;
    distance = base[1] - centre[1];
    Vector_Subtract(delta, base, centre);
    result->distance = delta[0] * delta[0] + delta[1] * delta[1] + delta[2] * delta[2];
    if (distance < -reach) {
        return;
    }
    if (height + reach < distance) {
        return;
    }
    if (height < distance) {
        goto past_far_end;
    }
    if (distance < sphere_cyl_zero_threshold[0]) {
        goto past_near_end;
    }
    distance = delta[0] * delta[0] + delta[2] * delta[2];
    reach = (radius + reach) * (radius + reach);
    goto compare;

past_far_end:
    delta[1] = 0.0f;
    sceVu0Normalize(rim, delta);
    reach *= reach;
    Vector_Scale(rim, rim, radius);
    Vector_Add(rim, rim, base);
    rim[1] -= height;
    Vector_Subtract(rim, centre, rim);
    distance = rim[0] * rim[0] + rim[1] * rim[1] + rim[2] * rim[2];
    if (distance < reach) {
        GAME_LOOP_B_COLLISION->hit = 1;
        return;
    }
    goto level;

past_near_end:
    delta[1] = 0.0f;
    sceVu0Normalize(rim, delta);
    reach *= reach;
    Vector_Scale(rim, rim, radius);
    Vector_Add(rim, rim, base);
    Vector_Subtract(rim, centre, rim);
    distance = rim[0] * rim[0] + rim[1] * rim[1] + rim[2] * rim[2];
    if (distance < reach) {
        GAME_LOOP_B_COLLISION->hit = 1;
        return;
    }

level:
    reach = radius * radius;
    distance = delta[0] * delta[0] + delta[2] * delta[2];

compare:
    if (distance < reach) {
        GAME_LOOP_B_COLLISION->hit = 1;
    }
}
