/* Entity bone aiming, target range evaluation, and matrix-to-Euler helpers. */
#ifndef ER_ENTITY_ENTITY_AIM_EULER_H
#define ER_ENTITY_ENTITY_AIM_EULER_H

#include "common.h"
#include "entity/entity_util.h"
#include "entity/entity_w31_a.h"

extern f32 player_eye_height_offset[];
extern sceVu0FVECTOR entity_unit_up_vec;

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern void Vector_Cross(void *dst, void *lhs, void *rhs);
extern void Vector_Normalize(void *dst, void *src);
extern void Vector_Scale(void *dst, void *src, f32 scale);
extern void entity_act_h_rot_matrix_x(sceVu0FMATRIX out_mat, sceVu0FMATRIX in_mat, f32 angle);
extern void entity_ease_angles_toward_target(f32 *out_rot, sceVu0FMATRIX basis_mat, f32 rate);
extern s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, void *ctrl, f32 *target_pos);
extern s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, void *ctrl, f32 *target_pos);

void entity_calc_bone_aim_angles(f32 *out_angles, EntityW31AActor *actor, s32 bone_idx, f32 *world_pos);
f32 entity_calc_anchor_strafe_sign(EntityW31ACtrl *ctrl, s32 use_clamp);
s32 entity_eval_target_range(EntityW31ACtrl *ctrl, EntityTargetRange *range);
s32 entity_clamp_dir_angles(f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max);
void entity_aim_bone_clamped_rad(EntityW31AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, EntityAimLimits *limits, f32 rate);
void entity_aim_bone_rolled_deg(EntityW31AActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, f32 *limits_deg, f32 rate, f32 pitch_offset_deg);
void entity_matrix_to_euler_zyx(f32 *out_euler, sceVu0FMATRIX in_mat);
void entity_matrix_to_euler_yzx(f32 *out_euler, sceVu0FMATRIX in_mat);

#endif
