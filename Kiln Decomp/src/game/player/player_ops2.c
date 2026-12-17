/* Player/unit idle reset and state check callbacks. */
#include "player/player_ops.h"

extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 mode);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern s32 effect_sfx_motion_primary(void *ctrl, s32 mode);

void player_idle_reset(PlayerCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void player_check_reset(PlayerCtrl *ctrl) {
    if (effect_sfx_motion_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_idle_wait);
    }
}

void player_check_idle_state(PlayerCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == player_motion_idle_blend) {
        entity_w31_d_queue_step_handler(ctrl, player_idle_wait);
    }
}
