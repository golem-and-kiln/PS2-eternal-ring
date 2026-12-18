/* Wyvern boss hover, descend, and recoil action callbacks. */
#include "enemy/enemy_ops.h"
#include "entity/entity_ops.h"

extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 flags);
extern s32 entity_act_c_blend_or_play(EnemyCtrl *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern void *entity_w31_d_get_step_handler(void *ctrl);

void enemy_wyvern_action_hover(EnemyCtrl *ctrl) {
    s32 phase = ctrl->phase;

    switch (phase) {
        case 0:
            phase = 1;
            ctrl->wait_limit = entity_rand_range(0x12C, 0x1A4);
            entity_play_actor_anim(ctrl->actor, 2, 0xB, 0);
            /* fallthrough */
        case 1:
            if (ctrl->phase_timer > ctrl->wait_limit) {
                ctrl->phase_timer = 0;
                phase += 1;
                ctrl->wait_limit = entity_rand_range(0x14, 0x3C);
            }
            break;
        case 2:
            if (ctrl->hit_flag == 0) {
                enemy_wyvern_set_action(ctrl, enemy_wyvern_action_descend);
                return;
            }
            break;
    }
    ctrl->phase = phase;
    enemy_wyvern_aim_wing(ctrl, 0x17, 0.0f, 4.0f);
    enemy_wyvern_aim_wing(ctrl, 0x18, 0.0f, 4.0f);
}

void enemy_wyvern_action_descend(EnemyCtrl *ctrl) {
    if (entity_act_c_blend_or_play(ctrl, 2, 0, ctrl->phase_timer, 0x3C, 0.08f, 0) != 0) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_idle);
    }
}

void enemy_wyvern_action_recoil(EnemyCtrl *ctrl) {
    if (ctrl->phase == 0) {
        if (entity_w31_d_get_step_handler(ctrl) != enemy_wyvern_update_death) {
            entity_play_sfx_1c4((EntitySlot *)ctrl);
        }
        ctrl->phase += 1;
    }
    if (entity_act_c_blend_or_play(ctrl, 2, 0x11, ctrl->phase_timer, 0x28, 0.3f, 0) != 0) {
        enemy_wyvern_set_action(ctrl, enemy_wyvern_action_descend);
    }
}
