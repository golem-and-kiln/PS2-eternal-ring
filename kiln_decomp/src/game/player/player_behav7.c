/* Player/unit stalker behavior: idle wait state. */
#include "common.h"
#include "player/player_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);

extern s32 entity_ctrl_get_target_band(void *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void player_stalker_alert_rise(PlayerBehavCtrl *ctrl);

void player_stalker_idle(PlayerBehavCtrl *ctrl) {
    s32 next_timer;

    if (ctrl->step_state == 0) {
        ctrl->action_timer = entity_rand_range(4, 0x3C);
        ctrl->step_state += 1;
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x1E, 1, 0.08f);
    if (entity_ctrl_get_target_band(ctrl) < 3) {
        next_timer = ctrl->action_timer - 1;
        ctrl->action_timer = next_timer;
        if (next_timer < 0) {
            entity_w31_d_queue_step_handler(ctrl, player_stalker_alert_rise);
        }
    }
}
