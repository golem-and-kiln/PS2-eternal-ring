/* Wyvern boss sweep step handler (0x00156678 - 0x0015688F). */
#include "common.h"
#include "enemy/enemy_w37_j.h"

void enemy_w37_j_wyvern_sweep_step(EnemyW37JCtrl *ctrl, EnemyW37JActor *actor) {
    s32 i;
    s32 dir;
    s32 blend_frames;
    s32 saved_turns;

    switch (ctrl->step_state) {
    case 0:
        ctrl->track_target = 1;
        ctrl->sweep_dir = 0x3E7;
        ctrl->action_timer = entity_rand_range(3, 4);
        blend_frames = entity_rand_range(0xE, 0x12);
        saved_turns = ctrl->turn_count;
        ctrl->blend_frames = blend_frames;
        if (saved_turns > 0) {
            ctrl->action_timer = saved_turns;
            ctrl->blend_frames = blend_frames - 3;
            ctrl->turn_count = 0;
        }
        ctrl->step_state = 1;
        /* fall through */
    case 1:
        ctrl->action_timer--;
        for (i = 0; i < 5; i++) {
            dir = entity_rand_range(0, 2) - 1;
            if (dir != ctrl->sweep_dir) {
                break;
            }
        }
        ctrl->step_state = 2;
        ctrl->sweep_dir = dir;
        ctrl->turn_angle = ((enemy_wyvern_sweep_turn_deg * 3.1415927410125732f) / 180.0f) * (f32)dir;
        /* fall through */
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, (s16)ctrl->blend_frames, 0, 0.3f) != 0) {
            entity_play_sfx_channel_default(ctrl, 4);
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
        }
        break;
    case 3:
        if (actor->model->bones[11].state_id == 5) {
            enemy_w46_d_wyvern_spawn_breath(ctrl, actor);
        }
        if (entity_act_c_is_anim_finished(actor, 1, 0xA) != 0) {
            if (ctrl->action_timer > 0) {
                ctrl->step_state = 1;
                ctrl->step_timer = 0;
            } else {
                ctrl->turn_angle = 0.0f;
                ctrl->wait_timer = entity_rand_range(0x1E, 0x3C);
                entity_w31_d_queue_step_handler(ctrl, enemy_w30_a_wyvern_alert);
            }
        }
        entity_act_h_ease_f32_clamped(&ctrl->ease_val, 1.0f, 0.4f, 1.0f);
        break;
    }
}
