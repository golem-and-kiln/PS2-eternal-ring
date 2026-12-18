/* Player/unit parent alert notification and hit handler callbacks. */
#include "player/player_ops.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void entity_w46_b_on_hit_reset_hp(PlayerCtrl *ctrl, PlayerActor *actor);

void player_alert_parent(PlayerCtrl *ctrl, PlayerActor *target) {
    PlayerCtrl *parent = ctrl->parent;
    void *handler;

    if (parent == NULL) {
        return;
    }
    handler = entity_w31_d_get_step_handler(parent);
    if (handler != player_motion_idle_blend && handler != player_idle_wait) {
        return;
    }
    if (parent->target_actor != target) {
        parent->target_actor = target;
        entity_w31_d_queue_step_handler(parent, player_idle_wait);
        return;
    }
}

void player_enable_hit_handler(PlayerCtrl *ctrl) {
    ctrl->status_flags |= 4;
    ctrl->action_flags.raw |= (u64)0x8000 << 34;
    ctrl->on_hit = entity_w46_b_on_hit_reset_hp;
    ctrl->on_collide = player_record_hit;
}

s32 player_record_hit(PlayerCtrl *ctrl, ActorState *actor) {
    s32 slot_idx = Actor_SelectBestSlot(actor);
    ctrl->slot_counts[slot_idx] += 1;
    return 1;
}
