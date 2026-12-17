/* Script-driven guard entity alert and attack states (part 4: 0x0013BA50 - 0x0013BD28). */
#include "common.h"
#include "script/script_behav.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ScriptBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_motion_op_ba30(ScriptBehavActor *actor, s32 anim_id);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(ScriptBehavCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern s32 entity_ctrl_get_target_band(ScriptBehavCtrl *ctrl);
extern void entity_w44_e_set_forward_velocity(ScriptBehavCtrl *ctrl, f32 speed);
extern f32 entity_w31_d_move_forward_xz_velocity(ScriptBehavCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_turn_toward_target(ScriptBehavCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(ScriptBehavCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(ScriptBehavCtrl *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);

void script_behav_guard_alert(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            ctrl->timer_10 = entity_rand_range(0xB4, 0x12C);
            if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f) != 0) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 1:
            entity_w44_e_set_forward_velocity(ctrl, script_guard_alert_speed);
            ctrl->step_timer = 0;
            ctrl->step_state++;
            /* fallthrough */
        case 2:
            entity_w31_d_move_forward_xz_velocity(ctrl, script_guard_alert_move_accel, script_guard_alert_max_speed);
            if (ctrl->step_timer >= 0x1F) {
                ctrl->step_state++;
            }
            break;
        case 3:
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            if (entity_motion_op_ba30(actor, 1) != 0) {
                if (entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, NULL, script_behav_guard_patrol, script_behav_guard_patrol, script_behav_guard_patrol) != 0) {
                    actor->anim_flags &= 0xFE;
                    return;
                }
                ctrl->step_state = 1;
            }
            break;
    }
    if (--ctrl->timer_10 < 0) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
    }
}

void script_behav_guard_attack(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    s16 state;

    state = ctrl->step_state;
    switch (state) {
        case 0:
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            if (entity_motion_op_b890(ctrl, 8, ctrl->step_timer, 4, 0, 0.3f) != 0) {
                if (actor->model->bones[0].state_id >= 0x1E) {
                    ctrl->hit_flag = 0;
                    ctrl->step_state++;
                    ctrl->wait_limit = 0;
                } else if (actor->model->bones[0].state_id == 0xF) {
                    entity_play_sfx_channel_default(ctrl, 2);
                }
                if (entity_ctrl_get_target_band(ctrl) >= 2) {
                    entity_w31_d_queue_step_handler(ctrl, script_behav_guard_attack_end);
                    return;
                }
            }
            break;
        case 1:
            if (ctrl->hit_flag == 0 && entity_try_apply_in_bone_state_range(ctrl, 0, 0x14, 0x32) != 0) {
                ctrl->hit_flag = (s8)state;
            }
            if (entity_motion_op_ba30(actor, 8) != 0) {
                ctrl->wait_limit++;
                if (ctrl->wait_limit >= 0xA) {
                    entity_w31_d_call_step_handler(ctrl, script_behav_guard_patrol);
                    return;
                }
            }
            break;
        default:
            break;
    }
}

void script_behav_guard_attack_end(ScriptBehavCtrl *ctrl) {
    if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x28, 0, 0.07f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, script_behav_guard_patrol);
    }
    entity_w41_b_set_band_step_handler(ctrl, script_behav_guard_attack, NULL, NULL, NULL, NULL);
}
