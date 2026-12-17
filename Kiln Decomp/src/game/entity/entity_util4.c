/* Entity yaw interpolation, XZ basis, and bone euler aiming helpers (0x0012DA68 - 0x0012DDA0). */
#include "common.h"
#include "entity/entity_util.h"
#include "math/vu0.h"
#include <math.h>

extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat);
extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);

s32 entity_lerp_actor_yaw(EntityUtilCtrl *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw) {
    f32 ratio;
    s32 finished;

    if (elapsed >= duration) {
        ratio = 1.0f;
    } else {
        ratio = entity_act_d_sin_quarter_turn(elapsed, duration);
    }
    finished = 1;
    ctrl->actor->rot[1] = base_yaw + delta_yaw * ratio;
    if (ratio != 1.0f) {
        finished = 0;
    }
    return finished;
}

void entity_turn_toward_pos(EntityUtilCtrl *ctrl, f32 *target_pos, f32 turn_rate) {
    f32 delta[4];
    f32 angle;

    Vector_Subtract(delta, target_pos, ctrl->actor->pos);
    angle = atan2f(delta[0], delta[2]) + TWO_PI;
    entity_act_h_ease_angle_toward(&ctrl->actor->rot[1], (angle - (f32)(s32)(angle / TWO_PI) * TWO_PI) - PI, turn_rate);
}

void entity_build_xz_basis(f32 (*out_mat)[4], f32 *from_pos, f32 *to_pos) {
    f32 *forward;

    forward = out_mat[2];
    out_mat[2][0] = from_pos[0] - to_pos[0];
    out_mat[2][1] = 0.0f;
    out_mat[2][2] = from_pos[2] - to_pos[2];
    out_mat[2][3] = 0.0f;
    Vector_Normalize(forward, forward);
    out_mat[1][0] = 0.0f;
    out_mat[1][2] = 0.0f;
    out_mat[1][3] = 0.0f;
    out_mat[1][1] = 1.0f;
    Vector_Cross(out_mat[0], out_mat[1], forward);
}

void entity_aim_bone_euler(EntityUtilActor *actor, s32 bone_idx, s32 parent_idx, f32 *target_pos, EntityTurnRates *rates) {
    sceVu0FMATRIX basis;
    sceVu0FMATRIX parent_inv;
    f32 delta[4];
    f32 proj[4];
    f32 euler[4];

    Vector_Subtract(delta, actor->bones[bone_idx].mat[3], target_pos);
    Vector_Normalize(basis[2], delta);
    delta[0] = 0.0f;
    delta[1] = 1.0f;
    delta[2] = 0.0f;
    delta[3] = 0.0f;
    Vector_Scale(proj, basis[2], basis[2][0] * delta[0] + basis[2][1] + basis[2][2] * delta[0]);
    Vector_Subtract(basis[1], delta, proj);
    Vector_Normalize(basis[1], basis[1]);
    Vector_Cross(basis[0], basis[1], basis[2]);
    entity_act_h_transpose_matrix(parent_inv, &actor->bones[parent_idx]);
    Matrix_Multiply(basis, parent_inv, basis);
    entity_matrix_to_euler_yzx(euler, basis);
    entity_act_h_ease_angle_toward(&actor->bones[bone_idx].rot[0], euler[0], rates->rate_x);
    entity_act_h_ease_angle_toward(&actor->bones[bone_idx].rot[1], euler[1], rates->rate_y);
    entity_act_h_ease_angle_toward(&actor->bones[bone_idx].rot[2], euler[2], rates->rate_z);
}
