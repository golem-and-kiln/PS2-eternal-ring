/* Player/unit combat mode initialization callback. */
#include "common.h"
#include "player/player_ops.h"
#include "model/model_ops.h"

extern void entity_act_c_set_bone_channel_mask_range(void *actor, s32 param1, s32 param2, s32 param3);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void entity_w46_b_combat_wander(PlayerCtrl *ctrl, PlayerActor *actor);

void player_init_combat(PlayerCtrl *ctrl) {
    PlayerActor *actor;

    ctrl->sub_phase = 0;
    ctrl->phase = 0;
    ctrl->on_enter = player_combat_pause;
    ctrl->on_update_a = player_combat_check_reset;
    ctrl->on_update_b = player_combat_check_reset;
    ctrl->on_event = player_combat_on_event;
    ctrl->on_damage = (void (*)(PlayerCtrl *))(void *)model_combat_on_damage;
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0xE, 0x1C, 2);
    actor = ctrl->actor;
    if (actor->sight_range == 0.0f) {
        actor->sight_range = 1500.0f;
    }
    entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_wander);
}
