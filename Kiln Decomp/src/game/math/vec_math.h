/* Vector distance, yaw/pitch angle, and actor selection math helpers. */
#ifndef ER_MATH_VEC_MATH_H
#define ER_MATH_VEC_MATH_H

#include "common.h"
#include "core/game.h"

f32 Vec_Distance3D(f32 *pos_a, f32 *pos_b);
f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AngleXZ(f32 *pos_a, f32 *pos_b);
f32 Vec_AnglePitch(f32 *pos_a, f32 *pos_b);
void Math_StepTowardZero(f32 *value, f32 offset);
void Vu0_SetModelMatrix(void *matrix, void *vec);
s32 Actor_SelectBestSlot(ActorState *actor);

extern u8 world_view_matrix[];
extern f32 math_neg_zero_f32[];

#endif
