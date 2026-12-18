/* Player/unit combat pause, reset check, and event callbacks. */
#include "player/player_ops.h"

extern s32 entity_play_sfx_1c4(PlayerCtrl *ctrl);
extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 mode);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void entity_w46_b_combat_wander(PlayerCtrl *ctrl, PlayerActor *actor);
extern s32 effect_push_step_primary(void *ctrl, s32 mode);

void player_combat_pause(PlayerCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 2);
    entity_act_c_step_ctrl_masked(ctrl, 1);
}

void player_combat_check_reset(PlayerCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
    }
}

void player_combat_on_event(PlayerCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == entity_w46_b_combat_wander) {
        entity_play_sfx_1c4(ctrl);
        entity_w31_d_queue_step_handler(ctrl, player_combat_alert_turn);
    }
}
