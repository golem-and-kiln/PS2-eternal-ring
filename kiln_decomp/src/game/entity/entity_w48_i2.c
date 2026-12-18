/* Player combat alert blend and push handlers (0x00135610 - 0x0013573C). */
#include "common.h"
#include "entity/entity_w48_i.h"

void entity_w48_i_player_alert_blend(EntityW48ICtrl *ctrl, EntityW48IActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->step_state++;
    }
    ctrl->sub_phase = 1;
    if (entity_act_c_blend_channels(ctrl, 3, 0xF, (s16)ctrl->step_timer, 0xA, 0, 0.3f) != 0) {
        target->anim_flags &= 0xFD;
    }
    if (player_combat_flag[0] == 0) {
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
        ctrl->sub_phase = 0;
    }
}

void entity_w48_i_player_alert_push(EntityW48ICtrl *ctrl, EntityW48IActor *target) {
    entity_act_c_blend_channels(ctrl, 3, 0xA, (s16)ctrl->step_timer, 5, 0, 0.3f);
    ctrl->sub_phase = 1;
    if (model_combat_apply_push(ctrl, target, 0.8f) <= 0.05f) {
        ctrl->sub_phase = 0;
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
    }
}
