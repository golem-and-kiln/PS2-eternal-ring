/* Enemy caster movement helper (0x001548A8 - 0x00154A6B). */
#include "common.h"
#include "enemy/enemy_w48_f.h"

s32 enemy_w48_f_caster_move(EnemyW48FCtrl *ctrl, EnemyW48FActor *actor, s32 play_intro) {
    s32 finished = 0;
    s32 anim_id = (ctrl->phase != 0) ? 1 : 0xB;
    s32 action_state = ctrl->action_timer;
    s32 timer = ctrl->phase_timer + 1;

    switch (action_state) {
        case 0:
            ctrl->phase ^= 1;
            anim_id = (anim_id == 1) ? 0xB : 1;
            action_state = 1;
            /* fallthrough */
        case 1:
            entity_w31_d_turn_toward_target(ctrl, 20.0f);
            anim_id &= 0xFF;
            if (play_intro != 0) {
                entity_act_c_blend_or_play(ctrl, 0, anim_id, timer, (s16)enemy_caster_move_blend_frames, enemy_caster_move_anim_speed, 0);
            }
            if (entity_act_c_blend_or_play(ctrl, 1, anim_id, timer, (s16)enemy_caster_move_blend_frames, enemy_caster_move_anim_speed, 0) != 0) {
                entity_w44_e_set_forward_velocity(ctrl, enemy_caster_move_forward_speed);
                action_state++;
            }
            break;
        case 2:
            if (actor->model->bones[2].state_id < 0x22U) {
                entity_w31_d_turn_toward_target(ctrl, 30.0f);
                entity_w31_d_move_forward_xz_velocity(ctrl, enemy_caster_move_accel, enemy_caster_move_max_speed);
            } else {
                entity_w31_d_scale_xz_velocity_and_move(ctrl, enemy_caster_move_stop_drag);
                if (entity_act_c_is_anim_finished(actor, 1, anim_id) != 0) {
                    action_state = 0;
                    timer = 0;
                    finished = 1;
                }
            }
            break;
    }
    ctrl->action_timer = action_state;
    ctrl->phase_timer = timer;
    return finished;
}
