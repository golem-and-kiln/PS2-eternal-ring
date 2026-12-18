/* Linked enemy strafe/align/patrol steps and Wyvern boss initialization and close-attack behaviors. */
#include "common.h"
#include "enemy/enemy_linked_wyvern.h"
#include <math.h>

void enemy_linked_strafe_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor) {
    f32 local_offset[4];
    f32 strafe_speed;
    EnemyLinkedCtrl *peer;
    void *linked_handler;
    s32 band;

    ctrl->track_target = 1;
    switch (ctrl->step_state) {
    case 0:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        if (entity_act_c_blend_channels(ctrl, 3, 0xA, ctrl->step_timer, 0xF, 1, 0.1f) != 0) {
            ctrl->action_timer = entity_rand_range(0x14, 0x1E);
            ctrl->step_state++;
            ctrl->start_yaw = enemy_linked_idle_damping;
        }
        return;
    case 1:
        switch (actor->model->bones[0].state_id) {
        case 19:
        case 47:
            strafe_speed = 0.0f;
            peer = entity_w49_c_find_nearest_peer(ctrl, 110.0f);
            if (peer != NULL) {
                entity_world_to_actor_local_neg_xz(local_offset, actor, peer->actor->pos);
                if (local_offset[0] < 0.0f) {
                    strafe_speed = 0.25f * enemy_linked_strafe_speed;
                } else {
                    strafe_speed = -enemy_linked_strafe_speed * 0.25f;
                }
            }
            entity_w31_d_turn_toward_target(ctrl, 50.0f);
            entity_w44_e_set_strafe_velocity(ctrl, strafe_speed, enemy_linked_strafe_speed);
            ctrl->start_yaw = enemy_linked_strafe_damping;
            actor->pos[0] += ctrl->velocity[0];
            actor->pos[2] += ctrl->velocity[2];
            return;
        case 9:
        case 34:
            ctrl->action_timer--;
            ctrl->start_yaw = enemy_linked_idle_damping;
            if (ctrl->action_timer < 0) {
                entity_w31_d_queue_step_handler(ctrl, enemy_act_c_hover_wait);
                return;
            }
            if (enemy_w30_a_linked_dist_xz(ctrl) <= 500.0f) {
                linked_handler = enemy_act_c_get_linked_handler(ctrl);
                if (linked_handler == enemy_linked_patrol_step) {
                    entity_w31_d_queue_step_handler(ctrl, linked_handler);
                    return;
                }
            }
            band = entity_ctrl_get_target_band(ctrl);
            if (band == 0) {
                entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
                return;
            }
            if (band > 0 && band < 4) {
                if (entity_w30_e_is_target_visible(ctrl) == 0) {
                    entity_w31_d_queue_step_handler(ctrl, enemy_linked_align_step);
                    return;
                }
            } else if (band == 4 && ctrl->step_timer >= 0x79 && enemy_act_c_check_linked_los(ctrl) != 0) {
                entity_w31_d_queue_step_handler(ctrl, enemy_linked_align_step);
                return;
            }
            /* fallthrough */
        default:
            if (ctrl->start_yaw == enemy_linked_idle_damping) {
                entity_w31_d_turn_toward_target(ctrl, enemy_linked_turn_rate);
            }
            ctrl->velocity[0] *= ctrl->start_yaw;
            ctrl->velocity[2] *= ctrl->start_yaw;
            actor->pos[0] += ctrl->velocity[0];
            actor->pos[2] += ctrl->velocity[2];
            return;
        }
    }
}

void enemy_linked_align_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor) {
    s32 band;
    f32 yaw_diff;
    f64 abs_yaw;
    f32 raw_yaw;
    f32 delta_yaw;

    switch (ctrl->step_state) {
    case 0:
        ctrl->wait_limit = 0;
        ctrl->step_state++;
        /* fallthrough */
    case 1:
        band = entity_ctrl_get_target_band(ctrl);
        if (band == 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
            return;
        }
        if (band >= 0 && band < 4 && entity_w30_e_is_target_visible(ctrl) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_linked_strafe_step);
            return;
        }
        if ((s32)enemy_linked_wait_timeout < ctrl->wait_limit ||
            enemy_act_c_get_linked_handler(ctrl) == enemy_linked_patrol_step) {
            entity_w31_d_queue_step_handler(ctrl, enemy_linked_patrol_step);
            return;
        }
        entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 1, 0.1f);
        yaw_diff = entity_ctrl_yaw_diff_to_target(ctrl);
        abs_yaw = (f64)yaw_diff;
        if (abs_yaw < 0.0) {
            abs_yaw = -abs_yaw;
        }
        /* Thresholds correspond to ~10 deg and ~1 deg in radians. */
        if (abs_yaw >= 0.1745329350233078 ||
            (abs_yaw >= 0.01745329238474369 && ctrl->step_timer >= 0x79)) {
            ctrl->step_timer = 0;
            ctrl->start_yaw = actor->rot[1];
            ctrl->step_state++;
        }
        break;
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 3:
        raw_yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + TWO_PI;
        delta_yaw = entity_act_h_wrap_angle_diff(
            (raw_yaw - ((f32)(s32)(raw_yaw / TWO_PI) * TWO_PI)) - PI, ctrl->start_yaw);
        ctrl->delta_yaw = delta_yaw;
        if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x28, ctrl->start_yaw, delta_yaw) != 0) {
            ctrl->step_state = 0;
            ctrl->step_timer = 0;
        }
        break;
    default:
        break;
    }
    ctrl->wait_limit++;
}

void enemy_linked_patrol_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor) {
    f32 target_yaw;
    f32 wrapped_rot;

    switch (entity_ctrl_get_target_band(ctrl)) {
    case 0:
        entity_w31_d_queue_step_handler(ctrl, enemy_act_c_lunge);
        return;
    case 1:
    case 2:
        if (entity_w30_e_is_target_visible(ctrl) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_linked_strafe_step);
            return;
        }
        break;
    default:
        break;
    }

    if ((u32)ctrl->step_state >= 7U) {
        return;
    }

    ctrl->track_target = 0;
    switch (ctrl->step_state) {
    case 0:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 6, 0, 0.3f) != 0) {
            ctrl->start_yaw = actor->rot[1];
            target_yaw = entity_calc_xz_yaw(actor->pos, ctrl->anchor_pos);
            wrapped_rot = actor->rot[1] + TWO_PI;
            wrapped_rot = (wrapped_rot - ((f32)(s32)(wrapped_rot / TWO_PI) * TWO_PI)) - PI;
            ctrl->delta_yaw = entity_act_h_wrap_angle_diff(target_yaw, wrapped_rot);
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 1:
        if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x24, ctrl->start_yaw, ctrl->delta_yaw) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 2:
        if (entity_act_c_blend_channels(ctrl, 3, 1, ctrl->step_timer, 0x1E, 1, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 3:
        entity_w31_d_abs_turn_toward_pos(ctrl, ctrl->anchor_pos, 10.0f);
        entity_actor_move_forward(actor, 1.2f);
        if (Vec_DistanceXZ(actor->pos, ctrl->anchor_pos) <= 300.0f) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 4:
        entity_act_c_blend_channels(ctrl, 3, 0xB, ctrl->step_timer, 0x14, 1, 0.1f);
        if (ctrl->step_timer >= 0x3D) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
            ctrl->start_yaw = actor->rot[1];
            ctrl->wait_limit = 0;
        }
        break;
    case 5:
        if (entity_act_c_blend_channels(ctrl, 3, 0xC, ctrl->step_timer, 0xA, 0, 0.1f) != 0) {
            ctrl->wait_limit++;
            if (entity_lerp_actor_yaw(ctrl, ctrl->wait_limit, 0x28, ctrl->start_yaw, PI) != 0 &&
                ctrl->wait_limit >= 0x47) {
                ctrl->step_timer = 0;
                ctrl->step_state++;
            }
        }
        break;
    case 6:
        entity_act_c_blend_channels(ctrl, 3, 0xD, ctrl->step_timer, 0xA, 0, 0.1f);
        if (ctrl->step_timer >= 0x3D) {
            entity_w31_d_queue_step_handler(ctrl, enemy_act_c_init);
        }
        break;
    }
}

void enemy_wyvern_init_setup(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor) {
    s32 i;
    f32 offset_x;
    f32 offset_y;
    f32 offset_z;

    entity_init_actor_anim_pose(actor);
    ctrl->anim_id = 0;
    ctrl->move_step = 0;
    ctrl->move_timer = 0;
    ctrl->hit_flag = 0;
    ctrl->track_target = 0;
    ctrl->life_timer = 0;
    ctrl->speed_scale = 0.0f;
    ctrl->aim_yaw_rate = 0.0f;
    ctrl->turn_count = 0;
    enemy_wyvern_set_action(ctrl, enemy_wyvern_action_idle);

    for (i = 0; i < 7; i++) {
        actor->model->bones[i + 12].visible = 1;
        if (i + 12 == 0x12) {
            enemy_wyvern_bone_lengths[i] = 90.0f;
        } else {
            offset_x = actor->model->bones[i + 13].local_pos[0];
            offset_y = actor->model->bones[i + 13].local_pos[1];
            offset_z = actor->model->bones[i + 13].local_pos[2];
            enemy_wyvern_bone_lengths[i] =
                sqrtf((offset_x * offset_x) + (offset_y * offset_y) + (offset_z * offset_z));
        }
    }

    entity_set_part_flag(ctrl->actor, 0xB, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x19, 0x26, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x29, 0x2B, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x13, 0x16, 4);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x27, 0x28, 8);

    ctrl->track_target = 1;
    ctrl->on_update = enemy_wyvern_update_frame;
    ctrl->on_damage = enemy_wyvern_update_death;
    ctrl->on_die = enemy_wyvern_update_death;
    ctrl->on_step = enemy_w46_d_wyvern_takeoff_step;
    ctrl->on_hit_range = enemy_wyvern_check_hit_range;
    ctrl->on_hit = enemy_wyvern_on_hit;
    ctrl->on_collide = enemy_wyvern_on_collide;
    ctrl->max_hit_dist = 9.99998e+11f;
    ctrl->actor->model->bones[23].visible = 1;
    ctrl->actor->model->bones[24].visible = 1;
    entity_w31_d_queue_step_handler(ctrl, enemy_w37_j_wyvern_sweep_step);
}

void enemy_wyvern_close_attack_step(EnemyLinkedCtrl *ctrl, EnemyLinkedActor *actor) {
    f32 swim_vec[4];

    switch (ctrl->step_state) {
    case 0:
        ctrl->anim_sub_b = 0;
        ctrl->action_timer = 0;
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) < (enemy_wyvern_close_yaw_deg * PI) / 180.0f) {
            entity_w31_d_turn_toward_target(ctrl, 10.0f);
            ctrl->step_state = 3;
        } else {
            enemy_wyvern_reset_swim(ctrl);
            ctrl->step_state = 1;
        }
        break;
    case 1:
        swim_vec[0] = ctrl->start_yaw;
        swim_vec[1] = ctrl->swim_param;
        swim_vec[2] = ctrl->delta_yaw;
        swim_vec[3] = 0.0f;
        if (enemy_wyvern_step_swim(ctrl, (s32)(s64)swim_vec, 1) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state = 3;
        }
        break;
    case 2:
        break;
    case 3:
        ctrl->step_timer = 0;
        ctrl->step_state = 4;
        /* fallthrough */
    case 4:
        if (entity_act_c_blend_or_play(ctrl, 0, 9, ctrl->step_timer, 0xA, 0.3f, 0) != 0 && ctrl->anim_sub_b != 0) {
            ctrl->actor->anim_flags |= 2;
            entity_play_actor_anim(actor, 1, 9, 0);
            entity_play_actor_anim(actor, 0, 9, 0);
            ctrl->track_target = 1;
            ctrl->step_state = 5;
            ctrl->hit_applied = 0;
        }
        break;
    case 5:
        if (ctrl->hit_applied == 0 && entity_try_apply(ctrl, 0) != 0) {
            ctrl->hit_applied = 1;
        }
        if (entity_act_c_is_anim_finished(actor, 0, 9) != 0) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w41_e_wyvern_combo_step);
            return;
        }
        if (actor->model->bones[0].state_id == 0xB) {
            entity_play_sfx_channel_default(ctrl, 3);
            enemy_wyvern_nop();
        }
        return;
    case 6:
        if (ctrl->step_timer >= 7) {
            entity_w31_d_queue_step_handler(ctrl, enemy_w41_e_wyvern_combo_step);
        }
        return;
    default:
        return;
    }

    if (ctrl->step_state < 5) {
        ctrl->action_timer++;
        if (entity_act_c_blend_or_play(ctrl, 1, 8, ctrl->action_timer, (s16)(s32)enemy_wyvern_wing_blend_frames,
                                       enemy_wyvern_wing_blend_speed, 0) != 0) {
            ctrl->anim_sub_b = 1;
        }
        ctrl->track_target = 0;
        entity_act_c_blend_or_play(ctrl, 3, 8, ctrl->action_timer, (s16)(s32)enemy_wyvern_wing_blend_frames,
                                   enemy_wyvern_wing_blend_speed, 0);
    }
}
