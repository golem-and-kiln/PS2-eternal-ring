/* Wyvern boss close-range combo attack step handler (0x00156420 - 0x00156677). */
#include "common.h"
#include "enemy/enemy_w41_e.h"

void enemy_w41_e_wyvern_combo_step(EnemyW41ECtrl *ctrl, EnemyW41EActor *actor) {
    s32 attack_count;
    s32 saved_turns;

    switch (ctrl->step_state) {
    case 0:
        attack_count = entity_rand_range(1, 2);
        saved_turns = ctrl->turn_count;
        ctrl->action_timer = attack_count;
        if (saved_turns > 0) {
            ctrl->turn_count = 0;
            ctrl->action_timer = attack_count + saved_turns;
        }
        ctrl->hit_count = 0;
        ctrl->step_state = 1;
        /* fall through */
    case 1:
        if (ctrl->action_timer <= 0 ||
            entity_ctrl_dist_xz_to_target(ctrl) > enemy_wyvern_combo_max_dist ||
            entity_ctrl_abs_yaw_diff_to_target(ctrl) > (enemy_wyvern_combo_yaw_deg * 3.1415927410125732f) / 180.0f) {
            ctrl->step_state = 5;
        } else {
            ctrl->step_timer = 0;
            ctrl->step_state = 2;
        }
        break;
    case 2:
        entity_w31_d_turn_toward_target(ctrl, enemy_wyvern_combo_turn_rate);
        if (ctrl->step_timer > (s32)enemy_wyvern_combo_windup_ticks) {
            ctrl->track_target = 1;
            entity_play_actor_anim(actor, 1, 0x10, 0);
            entity_play_actor_anim(actor, 0, 0x10, 0);
            ctrl->hit_applied = 0;
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
            entity_play_sfx_channel_default(ctrl, 3);
        }
        break;
    case 3:
        if (ctrl->hit_applied == 0) {
            if (entity_try_apply(ctrl, 0) != 0) {
                ctrl->hit_applied = 1;
                ctrl->hit_count++;
            }
        }
        if (entity_act_c_is_anim_finished(actor, 0, 0x10) != 0) {
            enemy_wyvern_nop(actor);
            ctrl->action_timer--;
            if (ctrl->hit_applied == 0) {
                ctrl->miss_count++;
            }
            ctrl->step_state = 1;
        }
        break;
    case 4:
        break;
    case 5:
        entity_act_c_blend_or_play(ctrl, 1, 0xD, ctrl->step_timer, 0x3C, 0.25f, 1);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xD, ctrl->step_timer, 0x3C, 0.25f, 1) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
        }
        break;
    }
}
