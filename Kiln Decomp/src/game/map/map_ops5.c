/* Map guardian lunge attack, cleanup, hit reaction, and transition helpers. */
#include "map/map_ops.h"

extern void entity_act_c_step_ctrl_masked(MapEntityCtrl *ctrl, s32 slot);
extern s32 entity_act_c_blend_channels(MapEntityCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_act_c_is_anim_finished(void *actor, s32 channel, s32 anim_id);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern s32 entity_try_apply_in_bone_state_range(MapEntityCtrl *ctrl, s32 slot, s32 start_frame, s32 end_frame);
extern f32 entity_w31_d_move_forward_xz_velocity(MapEntityCtrl *ctrl, f32 min_dist, f32 max_dist);
extern f32 entity_w31_d_scale_xz_velocity_and_move(MapEntityCtrl *ctrl, f32 dist);
extern f32 entity_w31_d_turn_toward_target(MapEntityCtrl *ctrl, f32 speed);
extern s32 entity_w31_d_call_step_handler(MapEntityCtrl *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_change_band_step_handler typedef
extern s32 entity_w41_b_change_band_step_handler(MapEntityCtrl *ctrl, void *branch_a, void *branch_b, void *branch_c, void *branch_d, void *branch_e);
extern void map_guardian_action_face_target(MapEntityCtrl *ctrl, MapEntityActor *actor);
extern void map_w49_e_guardian_cast(MapEntityCtrl *ctrl, MapEntityActor *actor);
extern s32 effect_push_and_step_motion(MapEntityCtrl *ctrl, s32 param_a, s32 param_b);

void map_guardian_action_lunge(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    s16 state;

    state = ctrl->step_state;
    switch (state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, 0x1E, 0, 0.2f) != 0) {
            ctrl->hit_flag_a = 0;
            entity_play_sfx_channel_default(ctrl, 4);
            entity_w31_d_move_forward_xz_velocity(ctrl, map_guardian_lunge_accel_2, map_guardian_lunge_max_speed);
            ctrl->step_state += 1;
        } else {
            entity_w31_d_scale_xz_velocity_and_move(ctrl, 0.95f);
        }
        break;
    case 1:
        entity_w31_d_move_forward_xz_velocity(ctrl, map_guardian_lunge_accel, map_guardian_lunge_max_speed);
        if (ctrl->hit_flag_a == 0) {
            if (entity_try_apply_in_bone_state_range(ctrl, 2, 8, 0x3E7) != 0) {
                ctrl->hit_flag_a = state;
            }
        }
        if (entity_act_c_is_anim_finished(actor, 1, 0xA) != 0) {
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (entity_w31_d_scale_xz_velocity_and_move(ctrl, map_guardian_lunge_vel_decay) < map_guardian_lunge_stop_speed) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_idle);
        }
        break;
    }
}

void map_guardian_cleanup(MapEntityCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
    ctrl->swim_timer -= 1;
}

void map_guardian_on_hit(MapEntityCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 7) != 0) {
        entity_w31_d_call_step_handler(ctrl, map_guardian_action_idle);
    }
}

s32 map_guardian_check_transitions(MapEntityCtrl *ctrl) {
    return entity_w41_b_change_band_step_handler(ctrl, map_guardian_branch_lunge, map_guardian_branch_approach, map_guardian_branch_patrol, map_guardian_branch_guard, map_guardian_action_face_target);
}

void map_guardian_play_idle(MapEntityCtrl *ctrl) {
    entity_w31_d_turn_toward_target(ctrl, 30.0f);
    entity_act_c_blend_channels(ctrl, 3, 0xE, ctrl->step_timer, 0x14, 1, 0.2f);
}

s32 map_guardian_check_wait(MapEntityCtrl *ctrl) {
    if ((player_status_timer_c[0] != 0) || (ctrl->swim_timer > 0)) {
        return 0;
    }
    entity_w31_d_queue_step_handler(ctrl, map_w49_e_guardian_cast);
    return 1;
}
