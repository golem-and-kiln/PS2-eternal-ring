/* Flyer chase/dodge, winged serpent hover, and serpent boss collapse/neck IK behaviors. */
#include "common.h"
#include "collision/flyer_serpent_behavior.h"
#include "collision/enemy_motion_behavior.h"
#include "math/vu0.h"
#include <math.h>
#include <stdlib.h>

extern void ModelXform_BuildPartMatrix(void *unused, void *part, sceVu0FMATRIX out_mat);
extern void collision_act_a_attack(void *ctrl, void *actor);
extern void collision_act_a_push_recover(void *ctrl);
extern void collision_act_b_boss_idle(void *ctrl, void *actor);
extern void collision_act_b_boss_on_die(void *ctrl, void *actor);
extern void collision_act_b_boss_release(void *ctrl);
extern void collision_act_b_boss_sync_parts(void *ctrl, u16 flags);
extern void collision_act_c_clamp_bone_euler(f32 *out_euler, f32 *dir, f32 max_pitch, f32 max_yaw, f32 unused_roll);
extern s32 collision_act_c_ease_tail_pitch_zero(void *ctrl, void *actor, f32 rate);
extern void collision_w37_a_fall_step(void *ctrl, void *actor);
extern void collision_w37_a_free_voice(void *ctrl);
extern void collision_w37_a_set_wings_active(void *ctrl, s32 active);
extern void collision_w37_a_wing_flap_update(void *ctrl, void *actor);
extern void collision_w47_h_flyer_attack(void *ctrl, void *actor);
extern s32 entity_act_c_blend_or_play(void *ctrl, s32 channel, s32 anim_id, s32 timer, s16 blend, f32 speed, s32 loop);
extern void entity_act_e_deactivate(void *ctrl);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern void entity_act_h_transpose_matrix(sceVu0FMATRIX out_mat, void *in_mat);
extern void entity_actor_calc_forward_delta(f32 *out_delta, void *actor, f32 speed);
extern void entity_actor_world_to_local_delta(f32 *out_delta, void *actor, f32 *local_delta);
extern f32 entity_ctrl_abs_height_diff_ref(void *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_actor_anim(void *actor, s32 channel, s32 anim_id, s32 loop);
extern s32 entity_play_sfx_1c6(void *ctrl);
extern s32 entity_rand_range(s32 min_val, s32 max_val);
extern f32 entity_rand_range_f32(f32 min_val, f32 max_val);
extern void entity_set_part_flag(void *slot, s32 index, s8 flag);
extern f32 entity_w31_a_calc_target_yaw_diff(void *ctrl, f32 *from_pos);
extern f32 entity_w31_d_move_local_velocity(void *ctrl, f32 *local_delta, f32 max_speed);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 target_id);
extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);
extern s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, void *ctrl, f32 *target_pos);
extern void *entity_w49_c_find_nearest_peer(void *ctrl, f32 max_dist);

static f32 collision_wrap_signed_angle(f32 angle) {
    while (PI < angle) {
        angle -= TWO_PI;
    }
    while (angle < -PI) {
        angle += TWO_PI;
    }
    return angle;
}

void collision_flyer_chase_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor) {
    f32 forward_delta[4];
    f32 move_delta[4];
    s32 next_anim;
    s32 target_band;
    f32 step_scale;

    if (ctrl->step_state == 0) {
        ctrl->chase_timer = 0;
        ctrl->track_flag = 1;
        ctrl->anim_id = -1;
        ctrl->chase_limit = entity_rand_range(0x78, 0xF0);
        ctrl->patrol_mode = 1;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state++;
    }

    if (entity_w47_d_clamp_pos_radius(NULL, ctrl, ctrl->target_pos) == 0) {
        ctrl->chase_timer = 0;
    } else {
        ctrl->chase_timer++;
        if (ctrl->chase_limit < ctrl->chase_timer) {
            entity_w31_d_queue_step_handler(ctrl, collision_flyer_hover_patrol_step);
            return;
        }
    }

    next_anim = 0;
    target_band = entity_ctrl_get_target_band(ctrl);
    switch (target_band) {
    case 0:
        next_anim = 1;
        if (actor->pos[1] < (ctrl->target_pos[1] + 150.0f)) {
            if (entity_ctrl_abs_height_diff_ref(ctrl) <= 150.0f) {
                entity_w31_d_queue_step_handler(ctrl, collision_w47_h_flyer_attack);
            }
        }
        break;
    case 1:
    case 2:
        next_anim = 1;
        break;
    case 3:
    case 4:
        next_anim = 0;
        break;
    default:
        break;
    }

    if (next_anim != ctrl->anim_id) {
        ctrl->anim_id = (s8)next_anim;
        ctrl->step_timer = 0;
    }
    if (entity_motion_op_b890(ctrl, ctrl->anim_id, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        actor->anim_flags &= 0xFEU;
    }

    if ((entity_ctrl_get_target_band(ctrl) == 0) && (player_combat_flag[0] != 0) && ((rand() % 100) < 6)) {
        actor->pos[1] -= 4.0f;
    }

    entity_w31_d_turn_toward_target(ctrl, 10.0f);
    entity_actor_calc_forward_delta(forward_delta, actor, 1.0f);
    if (((forward_delta[0] * ctrl->velocity[0]) + (forward_delta[2] * ctrl->velocity[2])) < 0.0f) {
        ctrl->velocity[0] = (f32)((f64)ctrl->velocity[0] * 0.95);
        ctrl->velocity[2] = (f32)((f64)ctrl->velocity[2] * 0.95);
    }

    step_scale = entity_rand_range_f32(0.1f, 0.35f);
    move_delta[0] = collision_flyer_calc_lateral_dodge(ctrl, actor, step_scale);
    if ((ctrl->target_pos[1] - 20.0f) <= actor->pos[1]) {
        move_delta[1] = (f32)((f64)flyer_hover_lift_bias + ((f64)(-step_scale) * 3.0));
    } else {
        move_delta[1] = (f32)((f64)flyer_hover_lift_bias + ((f64)step_scale * 0.2));
    }
    move_delta[2] = (ctrl->chase_timer == 0) ? step_scale : 0.0f;
    entity_w31_d_move_local_velocity(ctrl, move_delta, 8.0f);
}

f32 collision_flyer_calc_lateral_dodge(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor, f32 step_scale) {
    f32 local_delta[4];
    f32 dodge_vel;
    f32 yaw_diff;
    f64 abs_yaw;
    CollisionFlyerSerpentCtrl *nearest_peer;

    dodge_vel = step_scale;
    yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
    if (yaw_diff < 0.0f) {
        dodge_vel = -dodge_vel;
    }

    abs_yaw = (f64)yaw_diff;
    if (abs_yaw < 0.0) {
        abs_yaw = -abs_yaw;
    }
    if (abs_yaw <= 0.2617993950843811) {
        nearest_peer = entity_w49_c_find_nearest_peer(ctrl, flyer_hover_peer_radius);
        if (nearest_peer != NULL) {
            entity_actor_world_to_local_delta(local_delta, actor, nearest_peer->velocity);
            if ((local_delta[0] * step_scale) >= 0.0f) {
                dodge_vel = -dodge_vel;
            }
        } else {
            entity_actor_world_to_local_delta(local_delta, actor, ctrl->velocity);
            if ((local_delta[0] * step_scale) <= 0.0f) {
                dodge_vel = -dodge_vel;
            }
        }
    }

    return dodge_vel;
}

void collision_winged_serpent_init(CollisionFlyerSerpentCtrl *ctrl) {
    ctrl->wing_dir_b = 1;
    ctrl->flags = (u8)((ctrl->flags & 0xFCU) | 0x0CU);
    ctrl->on_die = collision_act_a_push_recover;
    ctrl->on_update = collision_w37_a_wing_flap_update;
    ctrl->on_free_voice = collision_w37_a_free_voice;
    ctrl->on_step = collision_w37_a_fall_step;
    ctrl->wing_angle_a = 0;
    ctrl->wing_angle_b = 0;
    ctrl->wing_dir_a = 1;
    ctrl->track_flag = 0;
    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->init_flag = 0;
    ctrl->on_damage = collision_act_a_push_recover;
    entity_w31_d_queue_step_handler(ctrl, collision_winged_serpent_hover_step);
}

void collision_winged_serpent_hover_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor) {
    f32 move_delta[4];
    s32 target_band;
    s32 next_anim;
    f32 yaw_diff;
    f32 step_scale;
    f32 next_vel_y;

    if (ctrl->step_state == 0) {
        collision_w37_a_set_wings_active(ctrl, 1);
        ctrl->chase_timer = -1;
        entity_w44_e_set_forward_velocity(ctrl, 0.0f);
        ctrl->step_state++;
    }

    next_anim = ctrl->chase_timer;
    target_band = entity_ctrl_get_target_band(ctrl);
    switch (target_band) {
    case 0:
    {
        f64 abs_dy;

        next_anim = 9;
        abs_dy = (f64)(ctrl->target_pos[1] - actor->pos[1]);
        if (abs_dy < 0.0) {
            abs_dy = -abs_dy;
        }
        if (abs_dy <= 100.0) {
            entity_w31_d_queue_step_handler(ctrl, collision_act_a_attack);
        }
        break;
    }
    case 1:
        next_anim = 9;
        break;
    case 2:
    case 3:
    case 4:
        next_anim = 1;
        break;
    default:
        break;
    }

    if (next_anim != ctrl->chase_timer) {
        ctrl->step_timer = 0;
        ctrl->chase_timer = next_anim;
    }
    if (next_anim == 1) {
        entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0x14, 1, 0.1f);
    } else if (entity_motion_op_b890(ctrl, next_anim, ctrl->step_timer, 0x14, 0, 0.1f) != 0) {
        actor->anim_flags &= 0xFEU;
    }

    entity_w31_d_turn_toward_target(ctrl, 4.0f);
    move_delta[0] = 0.0f;
    move_delta[1] = 0.0f;
    move_delta[2] = 0.0f;
    move_delta[3] = 0.0f;
    if ((target_band == 0) && (player_combat_flag[0] != 0) && ((rand() % 100) < 0x47)) {
        yaw_diff = entity_w31_a_calc_target_yaw_diff(ctrl, actor->pos);
        if (yaw_diff <= 0.1745329350233078f) {
            move_delta[0] -= 7.0f;
        } else if (0.1745329350233078f <= yaw_diff) {
            move_delta[0] += 7.0f;
        } else {
            ctrl->velocity[1] -= 7.0f;
        }
    }

    move_delta[2] = 0.2f;
    step_scale = entity_rand_range_f32(flyer_hover_step_min, flyer_hover_step_max);
    if (ctrl->target_pos[1] <= (actor->pos[1] + ctrl->velocity[1] + flyer_hover_lift_bias)) {
        next_vel_y = ctrl->velocity[1] - step_scale;
    } else {
        next_vel_y = ctrl->velocity[1] + (step_scale * 0.2f);
    }
    ctrl->velocity[1] = next_vel_y + flyer_hover_lift_bias;
    entity_w31_d_move_local_velocity(ctrl, move_delta, 8.0f);
}

void collision_serpent_boss_init(CollisionFlyerSerpentCtrl *ctrl) {
    s32 bone_idx;

    for (bone_idx = 17; bone_idx < 24; bone_idx++) {
        ctrl->actor->model->bones[bone_idx].visible = 1;
    }
    ctrl->actor->model->bones[24].visible = 1;
    entity_set_part_flag(ctrl->actor, 0x1A, 2);

    ctrl->velocity[0] = 0.0f;
    ctrl->velocity[1] = 0.0f;
    ctrl->velocity[2] = 0.0f;
    ctrl->velocity[3] = 0.0f;
    ctrl->on_update = collision_act_b_boss_release;
    ctrl->on_sync = collision_act_b_boss_sync_parts;
    ctrl->on_die = collision_act_b_boss_on_die;
    ctrl->on_step = collision_serpent_boss_collapse_step;
    ctrl->on_damage = collision_act_b_boss_on_die;
    entity_w31_d_queue_step_handler(ctrl, collision_act_b_boss_idle);
}

void collision_serpent_boss_collapse_step(CollisionFlyerSerpentCtrl *ctrl, CollisionFlyerSerpentActor *actor) {
    f32 head_target[4];
    f32 offset_vec[4];

    switch (ctrl->step_state) {
    case 0:
        if (entity_w41_b_has_entity_id(ctrl->child, 0x20) != 0) {
            entity_play_sfx_1c6(ctrl);
            ctrl->child->flags |= 0x80U;
        }
        ctrl->drop_pos[0] = actor->model->bones[23].mat[3][0];
        ctrl->drop_pos[1] = actor->model->bones[23].mat[3][1];
        ctrl->drop_pos[2] = actor->model->bones[23].mat[3][2];
        ctrl->drop_vel_y = -boss_death_drop_init_vel;
        ctrl->step_state++;
        /* fallthrough */
    case 1:
        offset_vec[0] = 0.0f;
        offset_vec[1] = ctrl->drop_vel_y;
        offset_vec[2] = 0.0f;
        offset_vec[3] = 0.0f;
        Vector_ApplyMatrix(head_target, actor->model->bones[23].mat, offset_vec);
        Vector_Add(head_target, head_target, actor->model->bones[23].mat[3]);
        ctrl->drop_vel_y *= boss_death_drop_vel_decay;
        collision_serpent_solve_neck_ik(actor, head_target);
        entity_act_h_ease_angle_toward(&actor->model->bones[23].euler[0], 0.0f, 10.0f);
        entity_act_h_ease_angle_toward(&actor->model->bones[23].euler[1], 0.0f, 10.0f);
        entity_act_h_ease_angle_toward(&actor->model->bones[23].euler[2], 0.0f, 10.0f);
        entity_play_actor_anim(actor, 1, 2, 0);
        if (entity_act_c_blend_or_play(ctrl, 0, 2, ctrl->step_timer, 0x1E, 0.1f, 0) != 0) {
            ctrl->drop_vel_y = 0.0f;
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0x1F) {
            ctrl->step_state++;
        }
        break;
    case 3:
        ctrl->drop_vel_y += 0.4f;
        if (50.0f < ctrl->drop_vel_y) {
            ctrl->drop_vel_y = 50.0f;
        }
        if (collision_act_c_ease_tail_pitch_zero(ctrl, actor, (ctrl->drop_vel_y * PI) / 180.0f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state++;
        }
        break;
    case 4:
        if (ctrl->step_timer >= 0x1F) {
            entity_act_e_deactivate(ctrl);
            if (entity_w41_b_has_entity_id(ctrl->child, 0x20) != 0) {
                entity_act_e_deactivate(ctrl->child);
            }
        }
        break;
    }
}

void collision_serpent_solve_neck_ik(CollisionFlyerSerpentActor *actor, f32 *target_pos) {
    sceVu0FMATRIX parent_mat;
    f32 joint_positions[7][4];
    f32 diff_vec[4];
    f32 local_dir[4];
    sceVu0FMATRIX inv_mat;
    sceVu0FMATRIX part_mat;
    CollisionFlyerSerpentBone *bone;
    f32 *child_local;
    f32 dist_to_goal;
    f32 seg_len;
    s32 bone_idx;

    Vector_Copy(joint_positions[6], target_pos);
    for (bone_idx = 22; bone_idx >= 17; bone_idx--) {
        Vector_Subtract(diff_vec, target_pos, actor->model->bones[bone_idx].mat[3]);
        dist_to_goal = sqrtf((diff_vec[0] * diff_vec[0]) + (diff_vec[1] * diff_vec[1]) + (diff_vec[2] * diff_vec[2]));
        child_local = actor->model->bones[bone_idx + 1].local_pos;
        seg_len = sqrtf((child_local[0] * child_local[0]) + (child_local[1] * child_local[1]) + (child_local[2] * child_local[2]));
        Vector_Scale(diff_vec, diff_vec, seg_len / dist_to_goal);
        Vector_Subtract(target_pos, target_pos, diff_vec);
        Vector_Copy(joint_positions[bone_idx - 17], target_pos);
    }

    sceVu0CopyMatrix(parent_mat, actor->model->bones[2].mat);
    for (bone_idx = 17; bone_idx < 23; bone_idx++) {
        Vector_Subtract(diff_vec, joint_positions[bone_idx - 16], joint_positions[bone_idx - 17]);
        entity_act_h_transpose_matrix(inv_mat, parent_mat);
        Vector_ApplyMatrix(local_dir, inv_mat, diff_vec);
        bone = &actor->model->bones[bone_idx];
        collision_act_c_clamp_bone_euler(
            bone->euler,
            local_dir,
            (serpent_neck_max_pitch_deg * PI) / 180.0f,
            (serpent_neck_max_yaw_deg * PI) / 180.0f,
            serpent_neck_roll_scale);
        bone->euler[0] = collision_wrap_signed_angle(bone->euler[0]);
        bone->euler[1] = collision_wrap_signed_angle(bone->euler[1]);
        bone->euler[2] = collision_wrap_signed_angle(bone->euler[2]);
        ModelXform_BuildPartMatrix(actor, bone, part_mat);
        Matrix_Multiply(parent_mat, parent_mat, part_mat);
        sceVu0CopyMatrix(bone->mat, parent_mat);
    }
}
