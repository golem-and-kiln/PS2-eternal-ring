/* Effect-driven creature slot and bone aiming helpers (part 3: 0x001524D8 - 0x00152778). */
#include "common.h"
#include "effect/effect_behav.h"
#include "math/vu0.h"
#include <libvu0.h>

extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void entity_aim_bone_clamped_deg(EffectBehavActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);

extern void entity_w31_a_update_actor_matrices(EffectBehavActor *actor);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat);
extern f32 entity_w31_d_turn_toward_target(EffectBehavCtrl *ctrl, f32 speed);

s32 effect_behav_rand_slot(void) {
    return entity_rand_range(0, 2);
}

void effect_behav_init_slot(EffectBehavCtrl *ctrl, EffectBehavActor *actor, s32 slot_idx) {
    ctrl->sub.spawn_slot = slot_idx;
    effect_behav_copy_spawn_pos(actor->pos, ctrl, slot_idx);
    actor->rot[0] = 0.0f;
    entity_w31_d_turn_toward_target(ctrl, 1.0f);
}

void effect_behav_copy_spawn_pos(f32 *out_pos, EffectBehavCtrl *ctrl, s32 slot_idx) {
    (void)ctrl;
    Vector_Copy(out_pos, effect_slot_spawn_positions[slot_idx]);
}

void effect_behav_set_neck_visible(EffectBehavActor *actor, s32 visible) {
    actor->model->bones[35].visible = visible;
    actor->model->bones[34].visible = visible;
    actor->model->bones[33].visible = visible;
}

void effect_behav_aim_neck_bones(EffectBehavCtrl *ctrl, EffectBehavActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0x21, 0x14, ctrl->target_pos, effect_behav_neck_base_aim_limits, effect_neck_base_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0x22, 0x21, ctrl->target_pos, effect_behav_neck_mid_aim_limits, effect_behav_neck_mid_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
    entity_aim_bone_clamped_deg(actor, 0x23, 0x22, ctrl->target_pos, effect_behav_neck_tip_aim_limits, effect_behav_neck_upper_aim_rate);
    entity_w31_a_update_actor_matrices(actor);
}

void effect_behav_aim_wing_bones(EffectBehavActor *actor, f32 tilt) {
    sceVu0FMATRIX basis;
    sceVu0FMATRIX bone_mat;
    sceVu0FMATRIX rot_mat;
    f32 fwd_vec[4];
    f32 euler[4];
    s32 i;

    entity_w31_a_update_actor_matrices(actor);
    fwd_vec[0] = actor->forward[0];
    fwd_vec[2] = actor->forward[2];
    fwd_vec[1] = 0.0f;
    fwd_vec[3] = 0.0f;
    Vector_Normalize(basis[2], fwd_vec);
    basis[1][0] = 0.0f;
    basis[1][1] = 1.0f;
    basis[1][2] = 0.0f;
    basis[1][3] = 0.0f;
    Vector_Cross(basis, basis[1], basis[2]);
    sceVu0RotMatrixX(rot_mat, identity_matrix, tilt);
    Matrix_Multiply(basis, basis, rot_mat);
    entity_act_h_transpose_matrix(bone_mat, &actor->model->bones[20]);
    Matrix_Multiply(basis, bone_mat, basis);
    entity_matrix_to_euler_yzx(euler, basis);
    for (i = 0; i < 3; i++) {
        entity_act_h_ease_angle_toward(&actor->model->bones[51].wing_rot[i], euler[i], 10.0f);
        entity_act_h_ease_angle_toward(&actor->model->bones[39].wing_rot[i], euler[i], 10.0f);
    }
}
