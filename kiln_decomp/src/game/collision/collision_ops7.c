/* Colossus callbacks and bone transform helpers (0x00143EB8 - 0x001440A0). */
#include "common.h"
#include "collision/collision_ops.h"
#include "math/vu0.h"
#include <libvu0.h>

extern s32 effect_burst_run(void *ctrl, void *target);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);
extern s32 entity_play_sfx_1c4(void *ctrl);

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *bone);
// match: retail entity_matrix_to_euler_yzx takes 2 args
extern void entity_matrix_to_euler_yzx(f32 *out, sceVu0FMATRIX mat);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void collision_colossus_turn_alert_step(ColossusCtrl *ctrl, ColossusActor *actor);
extern void map_w47_j_colossus_update_bone_fx(void *actor, s32 *timer, s32 bone_idx, f32 *offset);
// match: caller forwards implicit $a0 ctrl into bone_fx_release_all
extern void bone_fx_release_all(void);

void colossus_update(ColossusCtrl *ctrl, ColossusActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_death) {
        colossus_update_bone_fx(ctrl, actor);
    }
}

void colossus_on_die_fx(void) {
    bone_fx_release_all();
}

void colossus_on_push(ColossusCtrl *ctrl, ColossusActor *actor) {
    colossus_set_core_visible(actor, 1);
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_colossus_turn_alert_step);
    }
}

void colossus_on_wake(ColossusCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == colossus_idle_sleep) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, collision_colossus_turn_alert_step);
    }
}

void colossus_on_death(ColossusCtrl *ctrl, ColossusActor *actor) {
    if (ctrl->step_state == 0) {
        bone_fx_release_all();
    }
    effect_burst_run(ctrl, actor);
}

void colossus_set_core_visible(ColossusActor *actor, s32 hidden) {
    actor->model->bones[13].visible = (u32)hidden < 1;
}

void colossus_aim_core_bone(ColossusActor *actor, f32 yaw) {
    sceVu0FMATRIX rot_mat;
    sceVu0FMATRIX bone_mat;

    sceVu0RotMatrixY(rot_mat, identity_matrix, yaw);
    Vector_Copy(rot_mat[3], actor->model->bones[13].mat[3]);
    entity_act_h_transpose_matrix(bone_mat, &actor->model->bones[4]);
    Matrix_Multiply(rot_mat, bone_mat, rot_mat);
    entity_matrix_to_euler_yzx(actor->model->bones[13].bone_euler, rot_mat);
}

void colossus_update_bone_fx(ColossusCtrl *ctrl, ColossusActor *actor) {
    entity_w31_a_update_actor_matrices(actor);
    map_w47_j_colossus_update_bone_fx(actor, &ctrl->fx_timer_a, 9, colossus_bone_fx_offset_a);
    map_w47_j_colossus_update_bone_fx(actor, &ctrl->fx_timer_b, 0x13, colossus_bone_fx_offset_b);
}
