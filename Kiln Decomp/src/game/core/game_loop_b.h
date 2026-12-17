/* Sphere-cylinder collision query against upright cylindrical bounds. */
#ifndef ER_CORE_GAME_LOOP_B_H
#define ER_CORE_GAME_LOOP_B_H

#include "common.h"

#define GAME_LOOP_B_SPR_BASE 0x70000000
#define GAME_LOOP_B_COLLISION ((GameLoopBCollisionResult *)GAME_LOOP_B_SPR_BASE)

typedef struct {
    f32 point[4]; /* 0x00 */
    s32 hit;      /* 0x10 */
    f32 distance; /* 0x14 */
} GameLoopBCollisionResult;

extern f32 sphere_cyl_zero_threshold[];

void game_loop_b_sphere_cylinder(f32 *base, f32 *centre, f32 radius, f32 height, f32 reach);

#endif
