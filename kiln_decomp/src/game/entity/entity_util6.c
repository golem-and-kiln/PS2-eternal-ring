/* Entity aim euler, oscillation, and step handler helpers (0x0012E198 - 0x0012E428). */
#include "common.h"
#include "entity/entity_util.h"
#include "math/vu0.h"

extern s32 entity_clamp_dir_angles(f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat);
extern void entity_act_d_set_mode(EntityUtilCtrl *ctrl, u8 flag);

void entity_calc_aim_euler(f32 *out_euler, EntityUtilBone *parent_bone, f32 *local_offset, f32 *target_pos, EntityAimLimits *limits) {
    sceVu0FMATRIX parent_inv;
    sceVu0FMATRIX basis;
    f32 world_pos[4];
    f32 up_dir[4];
    f32 proj[4];

    Vector_ApplyMatrix(world_pos, parent_bone, local_offset);
    entity_act_h_transpose_matrix(parent_inv, parent_bone);
    Vector_Subtract(up_dir, world_pos, target_pos);
    Vector_ApplyMatrix(basis[1], parent_inv, up_dir);
    if (limits != NULL) {
        entity_clamp_dir_angles(basis[1], basis[1], limits->pitch_min, limits->pitch_max, limits->yaw_min, limits->yaw_max);
    }
    Vector_Normalize(basis[1], basis[1]);
    up_dir[0] = 0.0f;
    up_dir[1] = 1.0f;
    up_dir[2] = 0.0f;
    up_dir[3] = 0.0f;
    Vector_ApplyMatrix(up_dir, parent_inv, entity_unit_up_vec);
    Vector_Scale(proj, basis[1], basis[1][0] * up_dir[0] + basis[1][1] * up_dir[1] + basis[1][2] * up_dir[2]);
    Vector_Subtract(basis[2], up_dir, proj);
    Vector_Normalize(basis[2], basis[2]);
    Vector_Scale(basis[2], basis[2], -1.0f);
    Vector_Cross(basis[0], basis[1], basis[2]);
    entity_matrix_to_euler_yzx(out_euler, basis);
}

f32 entity_ping_pong_deg(s32 *angle_deg, s32 *dir_sign, s32 step_deg, s32 min_deg, s32 max_deg) {
    s32 cur_angle;
    s32 cur_dir;

    cur_angle = *angle_deg;
    cur_dir = (*dir_sign >= 0) ? 1 : -1;
    while (step_deg > 0) {
        if (cur_dir < 0) {
            cur_angle -= step_deg;
            if (cur_angle < min_deg) {
                step_deg = min_deg - cur_angle;
                cur_dir = 1;
                cur_angle = min_deg;
            } else {
                break;
            }
        } else {
            cur_angle += step_deg;
            if (cur_angle > max_deg) {
                step_deg = cur_angle - max_deg;
                cur_dir = -1;
                cur_angle = max_deg;
            } else {
                break;
            }
        }
    }
    *angle_deg = cur_angle;
    *dir_sign = cur_dir;
    return ((f32)cur_angle * PI) / 180.0f;
}

void entity_set_step_state(EntityUtilCtrl *ctrl, EntityUtilStepFn handler, s16 wait_limit) {
    ctrl->step_fn = handler;
    ctrl->wait_limit = wait_limit;
    entity_act_d_set_mode(ctrl, 1);
}

s32 entity_set_step_handler(EntityUtilCtrl *ctrl, EntityUtilStepFn handler, s32 call_now) {
    s32 applied;

    applied = 0;
    if (handler != NULL) {
        ctrl->prev_step_fn = ctrl->step_fn;
        ctrl->prev_step_state = ctrl->step_state;
        ctrl->prev_step_timer = ctrl->step_timer;
        ctrl->step_fn = handler;
        ctrl->sub_flag = 0;
        ctrl->step_state = 0;
        ctrl->step_timer = 0;
        if (call_now != 0) {
            handler(ctrl, ctrl->actor);
        }
        applied = 1;
    }
    return applied;
}
