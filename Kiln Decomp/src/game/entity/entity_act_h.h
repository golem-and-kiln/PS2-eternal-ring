/* Entity math, angle wrapping/easing, and matrix helpers. */
#ifndef ER_ENTITY_ENTITY_ACT_H_H
#define ER_ENTITY_ENTITY_ACT_H_H

#include "common.h"
#include <libvu0.h>

extern sceVu0FMATRIX identity_matrix;

extern void Matrix_Multiply(void *dst, void *matrix, void *src);
extern void Vu0_SetModelMatrix(void *matrix, void *vec);

f32 entity_act_h_rand_signed_range_f32(f32 min_val, f32 max_val);
u32 entity_act_h_project_fixed4_check_z(s32 *screen_out, f32 *world_pos);
f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
f32 entity_act_h_step_angle_toward(f32 *angle_ptr, f32 target_angle, f32 step);
void entity_act_h_ease_f32_clamped(f32 *value_ptr, f32 target, f32 factor, f32 max_step);
s32 entity_act_h_add_clamped_s32(s32 *value_ptr, s32 delta, s32 limit);
s32 entity_act_h_add_clamped_f32(f32 *value_ptr, f32 delta, f32 limit);
void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat);
void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);

#endif
