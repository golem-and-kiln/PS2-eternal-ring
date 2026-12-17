/* Model sentinel update, clear-beam, and damage reaction callbacks. */
#include "common.h"
#include "model/model_behav.h"

extern void entity_aim_bone_clamped_deg(ModelBehavActor *actor, s32 bone_a, s32 bone_b, f32 *target, void *cfg, f32 rate);
extern s32 effect_push_step_primary(void *ctrl, s32 anim_base);

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void entity_w31_a_update_actor_matrices(void *actor);
extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 model_w46_i_sentinel_set_beam_alpha(ModelBehavCtrl *ctrl, f32 alpha);
extern void model_w41_d_sentinel_start_dash(ModelBehavCtrl *ctrl, s32 band);

void model_behav_sentinel_update(ModelBehavCtrl *ctrl, ModelBehavActor *target) {
    if (ctrl->state_flags == 0x3C) {
        ctrl->sub_phase = 1;
    }
    if (ctrl->sub_phase != 0) {
        target->skeleton->eye_flag = 1;
        entity_act_c_step_ctrl(ctrl, target);
        entity_w31_a_update_actor_matrices(target);
        entity_aim_bone_clamped_deg(target, 4, 3, ctrl->target_pos, model_sentinel_head_aim_limits, 10.0f);
    } else {
        target->skeleton->eye_flag = 0;
        entity_act_c_step_ctrl(ctrl, target);
    }
}

void model_behav_sentinel_clear_beam(ModelBehavCtrl *ctrl) {
    model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
}

void model_behav_sentinel_on_damage(ModelBehavCtrl *ctrl) {
    if (ctrl->step_state == 0) {
        ctrl->sub_phase = 0;
        ctrl->push_scale = 1.0f;
        model_w46_i_sentinel_set_beam_alpha(ctrl, 0.0f);
    }
    if (effect_push_step_primary(ctrl, 3) != 0) {
        ctrl->push_scale = 0.6f;
        ctrl->sub_phase = 1;
        entity_w31_d_queue_step_handler(ctrl, model_behav_sentinel_idle);
        model_w41_d_sentinel_start_dash(ctrl, entity_ctrl_get_target_band(ctrl));
    }
}
