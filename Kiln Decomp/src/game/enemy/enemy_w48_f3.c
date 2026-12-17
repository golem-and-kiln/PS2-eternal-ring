/* Enemy caster attack B and spell handlers (0x001543B0 - 0x00154693). */
#include "common.h"
#include "enemy/enemy_w48_f.h"

void enemy_w48_f_caster_attack_b(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor) {
    switch (ctrl->step_state) {
        case 0:
            ctrl->step_state++;
            ctrl->life_timer = (ctrl->phase != 0) ? 9 : 0xC;
            ctrl->anim_sub_b = 0;
            /* fallthrough */
        case 1:
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            if (entity_act_c_blend_channels(ctrl, 3, (u8)ctrl->life_timer, ctrl->step_timer, (s16)enemy_caster_attack_b_blend_frames, 0, enemy_caster_attack_b_blend_speed) != 0) {
                entity_play_sfx_channel_default(ctrl, 2);
                entity_w44_e_set_forward_velocity(ctrl, enemy_caster_attack_b_speed);
                ctrl->step_state++;
            }
            break;
        case 2:
            if (ctrl->anim_sub_b == 0 && entity_try_apply_in_bone_state_range(ctrl, 1, 1, 0x14) != 0) {
                ctrl->anim_sub_b = 1;
            }
            if (actor->model->bones[0].state_id < 0x12U) {
                entity_w31_d_move_forward_xz_velocity(ctrl, enemy_caster_attack_b_accel, enemy_caster_attack_b_max_speed);
            }
            if (entity_act_c_is_anim_finished(actor, 0, ctrl->life_timer) != 0) {
                ctrl->step_timer = 0;
                ctrl->phase ^= 1;
                ctrl->step_state++;
                ctrl->wait_limit = (s16)enemy_caster_attack_b_wait_ticks;
            }
            break;
        case 3:
            if (ctrl->step_timer > ctrl->wait_limit) {
                entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a, enemy_w48_f_caster_attack_b,
                    enemy_w48_f_caster_spell, enemy_w48_f_caster_decide, (EnemyW48FStepFn)(void *)entity_caster_idle);
            }
            break;
    }
}

void enemy_w48_f_caster_spell(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor) {
    (void)actor;
    switch (ctrl->step_state) {
        case 0:
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
            if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, (s16)enemy_caster_spell_blend_frames, 0, enemy_caster_spell_anim_speed) != 0) {
                entity_play_sfx_channel_default(ctrl, 4);
                entity_w44_e_spawn_aimed_bone_spell(ctrl, 0x99, 2, 0xF);
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
            break;
        case 1:
            if (ctrl->step_timer >= 0x1F) {
                entity_w41_b_set_band_step_handler(ctrl, entity_caster_attack_a, enemy_w48_f_caster_attack_b,
                    enemy_w48_f_caster_decide, enemy_w48_f_caster_decide, (EnemyW48FStepFn)(void *)entity_caster_idle);
            }
            break;
    }
}
