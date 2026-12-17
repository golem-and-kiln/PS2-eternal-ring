/* Entity aim basis, angle clamping, and step handler helpers (0x00130DF0 - 0x00131090). */
#include "common.h"
#include "entity/entity_w31_d.h"
#include "math/vu0.h"

extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
extern s32 entity_clamp_dir_angles(f32 *out_vec, f32 *in_vec, f32 pitch_min, f32 pitch_max, f32 yaw_min, f32 yaw_max);
extern s32 entity_set_step_handler(EntityW31DCtrl *ctrl, EntityW31DStepFn handler, s32 call_now);
extern s32 entity_act_d_rand_percent(void);

void entity_w31_d_build_aim_basis(sceVu0FMATRIX out_basis, void *parent_bone, f32 *local_offset, f32 *target_pos, EntityW31DAimLimits *limits) {
    sceVu0FMATRIX parent_inv;
    f32 world_pos[4];
    f32 up_dir[4];
    f32 proj[4];

    Vector_ApplyMatrix(world_pos, parent_bone, local_offset);
    entity_act_h_transpose_matrix(parent_inv, parent_bone);
    Vector_Subtract(up_dir, world_pos, target_pos);
    Vector_ApplyMatrix(out_basis[2], parent_inv, up_dir);
    if (limits != NULL) {
        entity_clamp_dir_angles(out_basis[2], out_basis[2], limits->pitch_min, limits->pitch_max, limits->yaw_min, limits->yaw_max);
    }
    Vector_Normalize(out_basis[2], out_basis[2]);
    up_dir[0] = 0.0f;
    up_dir[1] = 1.0f;
    up_dir[2] = 0.0f;
    up_dir[3] = 0.0f;
    Vector_ApplyMatrix(up_dir, parent_inv, entity_unit_up_vec);
    Vector_Scale(proj, out_basis[2], out_basis[2][0] * up_dir[0] + out_basis[2][1] * up_dir[1] + out_basis[2][2] * up_dir[2]);
    Vector_Subtract(out_basis[1], up_dir, proj);
    Vector_Normalize(out_basis[1], out_basis[1]);
    Vector_Cross(out_basis[0], out_basis[1], out_basis[2]);
}

f32 entity_w31_d_wrap_and_clamp_angle(f32 *angle_ptr, f32 min_angle, f32 max_angle) {
    f32 angle;

    angle = *angle_ptr;
    while (PI < angle) {
        angle -= TWO_PI;
    }
    while (angle < -PI) {
        angle += TWO_PI;
    }
    if (angle < min_angle) {
        angle = min_angle;
    }
    if (max_angle < angle) {
        angle = max_angle;
    }
    *angle_ptr = angle;
    return angle;
}

s32 entity_w31_d_call_step_handler(EntityW31DCtrl *ctrl, EntityW31DStepFn handler) {
    return entity_set_step_handler(ctrl, handler, 1);
}

s32 entity_w31_d_queue_step_handler(EntityW31DCtrl *ctrl, EntityW31DStepFn handler) {
    return entity_set_step_handler(ctrl, handler, 0);
}

EntityW31DStepFn entity_w31_d_pick_step_handler(EntityW31DCtrl *ctrl, s32 chance, EntityW31DStepFn handler_a, EntityW31DStepFn handler_b) {
    EntityW31DStepFn selected;

    selected = (entity_act_d_rand_percent() < chance) ? handler_a : handler_b;
    entity_set_step_handler(ctrl, selected, 0);
    return selected;
}

EntityW31DStepFn entity_w31_d_get_step_handler(EntityW31DCtrl *ctrl) {
    return ctrl->step_fn;
}
