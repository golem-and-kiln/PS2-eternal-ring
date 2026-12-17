/* Model combat slash and combo slash attack states. */
#include "common.h"
#include "model/model_ops.h"
#include <stdlib.h>

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(ModelCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(ModelCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_ctrl_get_target_band(ModelCtrl *ctrl);
extern f32 entity_w31_d_turn_toward_target(ModelCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ModelCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: entity_w31_d_pick_step_handler returns s32 in retail
extern s32 entity_w31_d_pick_step_handler(ModelCtrl *ctrl, s32 chance, void *handler, void *alt_handler);
extern s32 model_behav_try_dodge(ModelCtrl *ctrl);

extern s32 entity_motion_op_ba30(ModelCtrl *ctrl, s32 anim_id);

void model_combat_slash(ModelCtrl *ctrl, ModelActor *target) {
    f32 speed;
    s32 combo_chance;
    s32 dodge_chance;

    if (ctrl->step_state == 0) {
        ctrl->combo_step = 0;
        ctrl->step_state += 1;
    }
    speed = 0.08f;
    entity_act_c_blend_or_play(ctrl, 0, 8, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->step_timer, 0x14, speed, 0) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 0x65) < 0xB) && (model_behav_try_dodge(ctrl) != 0)) {
            return;
        }
    } else if (ctrl->step_timer == 0x14) {
        entity_play_sfx_channel_default(ctrl, 2);
        if (entity_ctrl_get_target_band(ctrl) >= 2) {
            return;
        }
    }
    if ((ctrl->combo_step == 0) && (entity_try_apply_in_bone_state_range(ctrl, 0, 0x14, 0x32) != 0)) {
        ctrl->combo_step = 1;
    }
    if (entity_motion_op_ba30((ModelCtrl *)target, 8) != 0) {
        ctrl->actor->actor_flags &= ~1;
        if (ctrl->combo_step != 0) {
            combo_chance = 0x50;
            dodge_chance = 0xA;
        } else {
            combo_chance = 0x28;
            dodge_chance = 0x32;
        }
        if (entity_w31_d_pick_step_handler(ctrl, combo_chance, model_combat_combo_slash, NULL) != 0) {
            return;
        }
        if (entity_w31_d_pick_step_handler(ctrl, dodge_chance, model_combat_dodge_back, NULL) != 0) {
            return;
        }
        entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_combo_slash(ModelCtrl *ctrl, ModelActor *target) {
    f32 speed;

    if (ctrl->step_state == 0) {
        if (entity_ctrl_get_target_band(ctrl) >= 2) {
            entity_w31_d_call_step_handler(ctrl, model_combat_idle);
            return;
        }
        ctrl->combo_step = 0;
        ctrl->step_state += 1;
    }
    speed = 0.08f;
    entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0x14, speed, 0);
    if (entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x14, speed, 0) == 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && ((rand() % 0x65) < 0xB)) {
            model_behav_try_dodge(ctrl);
        }
        return;
    } else if (ctrl->step_timer == 0x14) {
        entity_play_sfx_channel_default(ctrl, 2);
    }
    if ((ctrl->combo_step == 0) && (entity_try_apply_in_bone_state_range(ctrl, 1, 1, 0x32) != 0)) {
        ctrl->combo_step = 1;
    }
    if (entity_motion_op_ba30((ModelCtrl *)target, 9) != 0) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (ctrl->combo_step != 0) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_dodge_back);
        } else {
            entity_w31_d_queue_step_handler(ctrl, model_combat_idle);
        }
    }
}
