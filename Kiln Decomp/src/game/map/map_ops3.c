/* Map guardian idle state and branch dispatcher helpers. */
#include "map/map_ops.h"

extern s32 entity_act_c_blend_channels(MapEntityCtrl *ctrl, u32 channel, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(MapEntityCtrl *ctrl, void *branch_a, void *branch_b, void *branch_c, void *branch_d, void *branch_e);

void map_guardian_action_idle(MapEntityCtrl *ctrl) {
    entity_act_c_blend_channels(ctrl, 7, 0, ctrl->step_timer, 0x14, 1, 0.2f);
    entity_w41_b_set_band_step_handler(ctrl, map_guardian_branch_lunge, map_guardian_branch_approach, map_guardian_branch_patrol, map_guardian_branch_guard, NULL);
}

void map_guardian_branch_lunge(MapEntityCtrl *ctrl) {
    if (map_guardian_check_transitions(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, map_guardian_action_lunge);
    }
}

void map_guardian_branch_approach(MapEntityCtrl *ctrl) {
    if (map_guardian_check_transitions(ctrl) == 0) {
        entity_w31_d_queue_step_handler(ctrl, map_guardian_action_approach);
    }
}

void map_guardian_branch_patrol(MapEntityCtrl *ctrl) {
    if ((map_guardian_check_transitions(ctrl) == 0) && (map_guardian_check_wait(ctrl) == 0)) {
        if (ctrl->step_state == 0) {
            ctrl->mode.wait.wait_limit = entity_rand_range(0xB4, 0xF0);
            ctrl->step_state += 1;
        }
        if ((player_status_timer_c[0] != 0) || (ctrl->step_timer > ctrl->mode.wait.wait_limit)) {
            entity_w31_d_queue_step_handler(ctrl, map_guardian_action_approach);
        }
        map_guardian_play_idle(ctrl);
    }
}

void map_guardian_branch_guard(MapEntityCtrl *ctrl) {
    if ((map_guardian_check_transitions(ctrl) == 0) && (map_guardian_check_wait(ctrl) == 0)) {
        entity_act_c_blend_channels(ctrl, 3, 0xE, ctrl->step_timer, 0x14, 1, 0.2f);
    }
}
