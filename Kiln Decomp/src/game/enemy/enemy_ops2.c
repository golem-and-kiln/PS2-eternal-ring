/* Wyvern boss collision callback and idle action handler. */
#include "enemy/enemy_ops.h"

extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 flags);

void enemy_wyvern_on_collide(EnemyCtrl *ctrl, EnemyHitInfo *hit) {
    if (hit->owner != ctrl) {
        ctrl->hit_flag = 1;
    }
}

void enemy_wyvern_action_idle(EnemyCtrl *ctrl) {
    entity_play_actor_anim(ctrl->actor, 2, 0, 0);
    enemy_wyvern_aim_wing(ctrl, 0x17, 0.0f, 4.0f);
    enemy_wyvern_aim_wing(ctrl, 0x18, 0.0f, 4.0f);
}
