/* Enemy flyer swoop/callbacks and stalker init/patrol/wait states (0x001488A0 - 0x00148DB7). */
#include "common.h"
#include "enemy/enemy_behav.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern s32 entity_try_apply(void *ctrl, s32 mode);
extern s32 effect_push_and_step_motion(void *ctrl, s32 anim_base, s32 part_mask);
extern void effect_burst_trigger(void *ctrl, void *target);

extern void entity_act_c_step_ctrl_masked(void *ctrl, s32 slot);
// match: model_ops4.c declares void* for ctrl, matching EABI pointer shape
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 unused);
extern s32 entity_play_sfx_channel_default(void *slot, s32 channel);
extern f32 entity_ctrl_abs_target_angle(void *ctrl, f32 *pos);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 param);
// match: entity_ai2.c declares void return, but retail returns f32 in $f0
extern f32 entity_w31_d_scale_velocity_and_move(void *ctrl, f32 scale);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
// match: caller uses s32/void* without module-private entity_w41_b_set_band_step_handler typedef
extern s32 entity_w41_b_set_band_step_handler(void *ctrl, void *fn0, void *fn1, void *fn2, void *fn3, void *fn4);
extern void map_w38_h_flyer_takeoff(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
extern void map_w43_a_flyer_hover(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);
extern void map_w46_a_stalker_die_step(EnemyBehavCtrl *ctrl, EnemyBehavActor *target);

void enemy_flyer_swoop(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    f32 speed;

    (void)target;

    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        speed = 0.15f;
        entity_act_c_blend_or_play(ctrl, 1, 0xB, ctrl->step_timer, 0x1E, speed, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0x1E, speed, 0) != 0) {
            entity_play_sfx_channel_default(ctrl, 3);
            entity_w44_e_set_forward_velocity(ctrl, enemy_flyer_swoop_speed);
            ctrl->anim_sub = 0;
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 1:
        if (ctrl->anim_sub == 0) {
            if (entity_try_apply(ctrl, 0) != 0) {
                ctrl->anim_sub = 1;
            }
        }
        speed = 0.3f;
        entity_act_c_blend_or_play(ctrl, 1, 0xC, ctrl->step_timer, 0xA, speed, 0);
        entity_act_c_blend_or_play(ctrl, 0, 0xC, ctrl->step_timer, 0xA, speed, 0);
        if (entity_w31_d_scale_velocity_and_move(ctrl, enemy_flyer_swoop_speed_decay) <= enemy_flyer_swoop_stop_speed) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        entity_w31_d_scale_velocity_and_move(ctrl, enemy_flyer_swoop_speed_decay);
        speed = 0.15f;
        entity_act_c_blend_or_play(ctrl, 1, 9, ctrl->step_timer, 0x14, speed, 1);
        if (entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0x14, speed, 1) != 0) {
            ctrl->move_timer = entity_rand_range(0x78, 0xB4);
            entity_w31_d_queue_step_handler(ctrl, map_w43_a_flyer_hover);
        }
        break;
    }
}

void enemy_flyer_pause(EnemyBehavCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
    if (--ctrl->move_timer < 0) {
        ctrl->move_timer = 0;
    }
}

void enemy_flyer_on_hit(EnemyBehavCtrl *ctrl) {
    ctrl->velocity[1] += 0.1f;
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        ctrl->move_timer = 0;
        entity_w31_d_queue_step_handler(ctrl, map_w43_a_flyer_hover);
    }
}

void enemy_flyer_on_wake(EnemyBehavCtrl *ctrl) {
    ctrl->move_timer = 0;
    if (entity_w31_d_get_step_handler(ctrl) == enemy_flyer_idle) {
        entity_w31_d_queue_step_handler(ctrl, map_w38_h_flyer_takeoff);
    }
}

void enemy_stalker_init(EnemyBehavCtrl *ctrl) {
    ctrl->sub_param = 0x32;
    ctrl->on_hit_a = effect_burst_trigger;
    ctrl->on_hit_b = effect_burst_trigger;
    entity_w31_d_queue_step_handler(ctrl, enemy_stalker_patrol);
}

void enemy_stalker_patrol(EnemyBehavCtrl *ctrl, EnemyBehavActor *target) {
    if (ctrl->step_state == 0) {
        ctrl->wait_limit = entity_rand_range(0x384, 0x5DC);
        ctrl->step_state += 1;
    }
    if ((target->model->bones[0].state_id == 0x64) || (target->model->bones[0].state_id == 0xBE)) {
        entity_play_sfx_channel_default(ctrl, 2);
    }
    entity_motion_op_b890(ctrl, 0, ctrl->step_timer, 0x14, 1, 0.1f);
    if (entity_w41_b_set_band_step_handler(ctrl, enemy_stalker_wait, NULL, NULL, NULL, NULL) != 0) {
        return;
    }
    if ((entity_ctrl_dist_xz_to_target(ctrl) <= ctrl->aim_threshold) &&
        (entity_ctrl_abs_target_angle(ctrl, target->pos) <= ((20.0f * PI) / 180.0f))) {
        if (--ctrl->wait_limit < 0) {
            ctrl->sub_flag_b = 1;
            entity_w31_d_queue_step_handler(ctrl, enemy_stalker_die_fade);
        }
    } else {
        ctrl->wait_limit = entity_rand_range(0x384, 0x5DC);
    }
}

void enemy_stalker_wait(EnemyBehavCtrl *ctrl) {
    if (entity_w41_b_set_band_step_handler(ctrl, NULL, enemy_stalker_patrol, enemy_stalker_patrol, enemy_stalker_patrol, enemy_stalker_patrol) != 0) {
        return;
    }
    if (ctrl->step_state == 0) {
        entity_rand_range(0xB4, 0x12C);
        ctrl->action_timer = 0;
        ctrl->step_state += 1;
    }
    if (--ctrl->action_timer < 0) {
        entity_w31_d_queue_step_handler(ctrl, map_w46_a_stalker_die_step);
    }
}
