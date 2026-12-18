/* Player/unit alert state initialization callback. */
#include "player/player_ops.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern s32 entity_w46_b_is_parent_alert_type(PlayerCtrl *ctrl);
extern void player_alert_nearby_units(PlayerCtrl *ctrl, PlayerActor *actor);

void player_init_alert(PlayerCtrl *ctrl) {
    u64 flag = (u64)0x8000 << 34;

    ctrl->action_flags.raw |= flag;
    if (entity_w46_b_is_parent_alert_type(ctrl) != 0) {
        ctrl->on_hit = player_alert_nearby_units;
        entity_w31_d_queue_step_handler(ctrl, player_alert_nearby_units);
    } else {
        ctrl->on_hit = player_alert_noop;
        entity_w31_d_queue_step_handler(ctrl, player_alert_noop);
    }
}
