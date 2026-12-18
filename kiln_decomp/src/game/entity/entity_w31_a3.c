/* Bone aim yaw and target yaw diff helpers (0x0012CD08 - 0x0012CE88). */
#include "common.h"
#include "entity/entity_w31_a.h"
#include <math.h>

f32 entity_w31_a_calc_bone_aim_yaw_wrapped(EntityW31AActor *actor, s32 bone_idx, f32 *target_pos) {
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX inv_mat;
    f32 delta[4];
    f32 local_dir[4];
    f32 yaw;

    entity_w31_a_copy_bone_matrix(bone_mat, actor, bone_idx);
    Vector_Subtract(delta, target_pos, bone_mat[3]);
    entity_act_h_transpose_matrix(inv_mat, bone_mat);
    Vector_ApplyMatrix(local_dir, inv_mat, delta);
    yaw = actor->bones[bone_idx].rot[1] + atan2f(local_dir[0], local_dir[2]);
    while (PI < yaw) {
        yaw -= TWO_PI;
    }
    while (yaw < -PI) {
        yaw += TWO_PI;
    }
    return yaw;
}

f32 entity_w31_a_calc_target_yaw_diff(EntityW31ACtrl *ctrl, f32 *from_pos) {
    f32 target_yaw;
    f32 wrapped_rot;

    target_yaw = entity_calc_xz_yaw(ctrl->target_pos, from_pos);
    wrapped_rot = ctrl->target_rot[1] + TWO_PI;
    return entity_act_h_wrap_angle_diff(target_yaw, (wrapped_rot - (f32)(s32)(wrapped_rot / TWO_PI) * TWO_PI) - PI);
}
