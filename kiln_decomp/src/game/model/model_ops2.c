/* Model combat idle, decision, approach, dodge, and lunge states. */
#include "common.h"
#include "model/model_ops.h"
#include <stdlib.h>

// match: speed precedes unused flag in retail argument evaluation order
extern s32 entity_act_c_blend_or_play(ModelCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
// match: retail caller passes speed before flags and trailing f32 in $f12
extern s32 entity_act_c_step_blend_and_play(ModelCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 flags);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_ctrl_get_target_band(ModelCtrl *ctrl);
extern void entity_w44_e_set_forward_velocity(ModelCtrl *ctrl, f32 param);
extern f32 entity_w31_d_turn_toward_target(ModelCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ModelCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: entity_w31_d_pick_step_handler returns s32 in retail
extern s32 entity_w31_d_pick_step_handler(ModelCtrl *ctrl, s32 chance, void *handler, void *alt_handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ModelCtrl *ctrl, void *branch_a, void *branch_b, void *branch_c, void *branch_d, void *branch_e);
extern void model_w48_d_charge_attack(ModelCtrl *ctrl, ModelActor *target);
extern void model_combat_cast_spell(ModelCtrl *ctrl, ModelActor *target);
extern s32 model_w48_d_can_dodge_or_turn(ModelCtrl *ctrl, ModelActor *target, s32 flags);
extern s32 model_combat_dodge_step(ModelCtrl *ctrl, ModelActor *target, f32 *params);
extern s32 model_behav_try_dodge(ModelCtrl *ctrl);

extern s32 entity_motion_op_ba30(ModelCtrl *ctrl, s32 anim_id);

void model_combat_idle(ModelCtrl *ctrl) {
    model_combat_play_idle(ctrl, 0x14);
    entity_w41_b_set_band_step_handler(ctrl, model_combat_turn_to_attack, model_combat_wait_attack,
                  model_combat_decide_near, model_combat_decide_mid, model_combat_decide_far);
}

void model_combat_turn_to_attack(ModelCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    model_combat_play_idle(ctrl, 0x14);
    entity_w31_d_queue_step_handler(ctrl, model_combat_slash);
}

void model_combat_wait_attack(ModelCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    if ((player_combat_flag[0] != 0) && ((rand() % 100) < 0x15) && (model_behav_try_dodge(ctrl) != 0)) {
        return;
    }
    model_combat_play_idle(ctrl, 0x14);
    entity_w31_d_queue_step_handler(ctrl, model_combat_slash);
}

void model_combat_decide_near(ModelCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    model_combat_play_idle(ctrl, 0x14);
    if (entity_w41_b_set_band_step_handler(ctrl, model_combat_turn_to_attack, model_combat_wait_attack,
                       NULL, model_combat_decide_mid, model_combat_decide_far) != 0) {
        return;
    }
    model_combat_play_idle(ctrl, 0x14);
    if (ctrl->step_timer < 0x14) {
        return;
    }
    if (entity_w31_d_pick_step_handler(ctrl, 0x14, model_combat_approach, NULL) != 0) {
        return;
    }
    entity_w31_d_pick_step_handler(ctrl, 5, model_combat_dodge_back, NULL);
}

void model_combat_decide_mid(ModelCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    if (entity_w41_b_set_band_step_handler(ctrl, model_combat_turn_to_attack, model_combat_wait_attack,
                       model_combat_decide_near, NULL, model_combat_decide_far) != 0) {
        return;
    }
    model_combat_play_idle(ctrl, 0x14);
    if (ctrl->step_timer < 0x14) {
        return;
    }
    if (entity_w31_d_pick_step_handler(ctrl, 0x14, model_combat_cast_spell, NULL) != 0) {
        return;
    }
    entity_w31_d_pick_step_handler(ctrl, 0x1E, model_combat_approach, NULL);
}

void model_combat_decide_far(ModelCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 15.0f);
    if (entity_w41_b_set_band_step_handler(ctrl, model_combat_turn_to_attack, model_combat_wait_attack,
                       model_combat_decide_near, model_combat_decide_mid, NULL) != 0) {
        return;
    }
    model_combat_play_idle(ctrl, 0x14);
    if (ctrl->step_timer < 0x14) {
        return;
    }
    if (entity_w31_d_pick_step_handler(ctrl, 0x1E, model_combat_approach, NULL) != 0) {
        return;
    }
    entity_w31_d_pick_step_handler(ctrl, 0x14, model_combat_cast_spell, NULL);
}

void model_combat_approach(ModelCtrl *ctrl, ModelActor *target) {
    f32 speed;

    if (ctrl->step_state == 0) {
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state += 1;
    }
    speed = 0.2f;
    entity_act_c_step_blend_and_play(ctrl, 1, 1, ctrl->step_timer, 4, speed, 1);
    entity_act_c_step_blend_and_play(ctrl, 0, 1, ctrl->step_timer, 4, speed, 1);
    if (model_w48_d_can_dodge_or_turn(ctrl, target, 1) == 0) {
        entity_w31_d_call_step_handler(ctrl, model_combat_idle);
        return;
    }
    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        entity_w31_d_pick_step_handler(ctrl, 0x1E, model_w48_d_charge_attack, model_combat_turn_to_attack);
        break;
    case 1:
        if (entity_w31_d_pick_step_handler(ctrl, 0x14, model_combat_slash, NULL) == 0) {
            entity_w31_d_pick_step_handler(ctrl, 0x14, model_w48_d_charge_attack, NULL);
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x78) {
            if (entity_w31_d_pick_step_handler(ctrl, 0xA, model_combat_decide_near, NULL) == 0) {
                entity_w31_d_pick_step_handler(ctrl, 0xA, model_w48_d_charge_attack, NULL);
            }
        }
        break;
    case 3:
    case 4:
        if (ctrl->step_timer >= 0x78) {
            if (ctrl->step_timer >= 0xF0) {
                entity_w31_d_queue_step_handler(ctrl, model_combat_lunge);
                return;
            }
            if (entity_w31_d_pick_step_handler(ctrl, 0xA, model_combat_lunge, NULL) == 0) {
                entity_w31_d_pick_step_handler(ctrl, 0xA, model_combat_idle, NULL);
            }
        }
        break;
    }
}

void model_combat_dodge_back(ModelCtrl *ctrl, ModelActor *target) {
    if (model_combat_dodge_step(ctrl, target, model_combat_dodge_back_params) != 0) {
        if (ctrl->prev_action == model_combat_combo_slash) {
            entity_w31_d_queue_step_handler(ctrl, model_combat_lunge);
        } else {
            entity_w31_d_call_step_handler(ctrl, model_combat_idle);
        }
    }
}

void model_combat_dodge_right(ModelCtrl *ctrl, ModelActor *target) {
    if (model_combat_dodge_step(ctrl, target, model_combat_dodge_right_cfg) != 0) {
        entity_w31_d_call_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_dodge_left(ModelCtrl *ctrl, ModelActor *target) {
    if (model_combat_dodge_step(ctrl, target, model_combat_dodge_left_params) != 0) {
        entity_w31_d_call_step_handler(ctrl, model_combat_idle);
    }
}

void model_combat_lunge(ModelCtrl *ctrl, ModelActor *target) {
    f32 speed = 0.1f;

    entity_act_c_blend_or_play(ctrl, 0, 0xF, ctrl->step_timer, 0xA, speed, 1);
    if (entity_act_c_blend_or_play(ctrl, 1, 0xF, ctrl->step_timer, 0xA, speed, 1) != 0) {
        if (target->skeleton->bones[0].state_id == 0x5A) {
            entity_play_sfx_channel_default(ctrl, 4);
        }
    }
    if (entity_motion_op_ba30((ModelCtrl *)target, 0xF) != 0) {
        entity_w31_d_call_step_handler(ctrl, model_combat_idle);
    }
}
