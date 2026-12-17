/* Wing-boss jump/flight AI, player idle init, sentinel init, and caster summon active check. */
#include "common.h"
#include "entity/entity_wing_sentinel_ai.h"
#include <math.h>
#include <stdlib.h>

void entity_debug_health_step(EntityWingCtrl *ctrl) {
    ctrl->health = 0x7530;
    entity_w31_d_get_step_handler(ctrl);
}

void entity_wing_jump_attack(EntityWingCtrl *ctrl, EntityWingActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        if (((ctrl->target_pos[1] + 150.0f) - actor->pos[1]) < -150.0f) {
            entity_w31_d_queue_step_handler(ctrl, entity_w42_h_select_band_action);
            return;
        }
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        entity_w31_d_turn_toward_target(ctrl, 20.0f);
        if (entity_motion_op_b890(ctrl, 9, ctrl->step_timer, 0x1E, 0, 0.1f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 2:
        if (ctrl->step_timer >= 0) {
            entity_act_f_launch_jump(ctrl);
            entity_play_sfx_channel_default(ctrl, 3);
            ctrl->hit_flag = 0;
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 3:
        if ((ctrl->hit_flag == 0) && (entity_try_apply_in_bone_state_range(ctrl, 1, 0x1E, 0x3E7) != 0)) {
            ctrl->hit_flag = 1;
        }
        actor->pos[0] += ctrl->velocity[0];
        actor->pos[2] += ctrl->velocity[2];
        ctrl->velocity[1] += ctrl->vel_y_step;
        if (entity_ctrl_apply_vertical_step(ctrl, ctrl->velocity[1]) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
        }
        break;
    case 4:
        entity_w31_d_turn_toward_target(ctrl, 50.0f);
        if (entity_motion_op_b890(ctrl, 0xD, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            entity_w31_d_pick_step_handler(ctrl, 0x3C, entity_act_f_select_next, entity_w42_h_select_band_action);
        }
        break;
    }
}

void entity_wing_fly_update(EntityWingCtrl *ctrl, EntityWingActor *actor) {
    f32 target_x;
    f32 target_y;
    f32 target_z;
    f32 yaw;
    f32 angle;
    f32 wrapped;
    f32 clamped_y;
    f32 delta_y;
    f32 clamped_dy;
    f32 step_alpha;
    f32 wing_a_rad;
    f32 wing_b_rad;
    s32 aim_at_target;
    s32 use_target_y;
    EntityWingBone *bones;

    switch (ctrl->step_state) {
    case 0:
        ctrl->wing_a_angle = -0x32;
        ctrl->wing_b_angle = -0x28;
        ctrl->wing_b_dir = 1;
        ctrl->step_state += 1;
        ctrl->chase_count = 0;
        ctrl->phase_count = 0;
        ctrl->wait_timer = 0;
        ctrl->wing_a_dir = 1;
        break;
    case 1:
        if (entity_motion_op_b6b0(ctrl, 0, 1, 0.08f) == 0) {
            break;
        }
        ctrl->wait_timer -= 1;
        if (ctrl->wait_timer >= 0) {
            break;
        }
        use_target_y = 0;
        if (entity_w47_d_clamp_pos_radius(NULL, ctrl, actor->pos) != 0) {
            yaw = entity_calc_xz_yaw(actor->pos, ctrl->anchor_pos);
        } else {
            aim_at_target = 1;
            if (entity_ctrl_dist_xz_to_target(ctrl) < actor->clip_dist) {
                use_target_y = 1;
            } else {
                if ((ctrl->phase_count >= 3) && (ctrl->chase_count == 0)) {
                    use_target_y = 1;
                } else {
                    aim_at_target = ((rand() & 7) == 0);
                    if ((aim_at_target != 0) || ((rand() % 100) >= 0x33)) {
                        use_target_y = 1;
                    }
                }
            }
            if (aim_at_target != 0) {
                yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos);
                ctrl->chase_count += 1;
            } else {
                wrapped = actor->rot[1] + TWO_PI;
                wrapped -= (f32)(s32)(wrapped / TWO_PI) * TWO_PI;
                yaw = (wrapped - PI) + (((f32)entity_rand_signed_range(0, 0x3C) * PI) / 180.0f);
            }
        }
        angle = HALF_PI - yaw;
        target_x = actor->pos[0] + (cosf(angle) * 400.0f);
        target_z = actor->pos[2] + (sinf(angle) * 400.0f);
        if (use_target_y != 0) {
            target_y = ctrl->target_pos[1];
        } else {
            target_y = actor->pos[1] + (f32)entity_rand_signed_range(0, 0x64);
        }
        clamped_y = entity_w36_h_clamp_y(ctrl, target_y);
        ctrl->flight_yaw = yaw;
        ctrl->hit_flag = 0;
        ctrl->start_x = actor->pos[0];
        ctrl->flight_timer = 0;
        ctrl->start_y = actor->pos[1];
        ctrl->start_z = actor->pos[2];
        ctrl->delta_x = target_x - actor->pos[0];
        delta_y = clamped_y - actor->pos[1];
        if (delta_y < -200.0f) {
            clamped_dy = -200.0f;
        } else if (delta_y > 200.0f) {
            clamped_dy = 200.0f;
        } else {
            clamped_dy = delta_y;
        }
        ctrl->delta_y = clamped_dy;
        ctrl->step_state += 1;
        ctrl->delta_z = target_z - actor->pos[2];
        break;
    case 2:
        entity_motion_op_b6b0(ctrl, 1, 0, 0.3f);
        wrapped = ctrl->flight_yaw + TWO_PI;
        wrapped -= (f32)(s32)(wrapped / TWO_PI) * TWO_PI;
        entity_act_h_ease_angle_toward(&actor->rot[1], wrapped - PI, 15.0f);
        if ((ctrl->hit_flag == 0) && (entity_try_apply(ctrl, 0) != 0)) {
            ctrl->hit_flag = 1;
        }
        ctrl->flight_timer += 1;
        if (ctrl->flight_timer < 0x3D) {
            step_alpha = entity_act_d_sin_quarter_turn(ctrl->flight_timer, 0x3C);
            actor->pos[0] = ctrl->start_x + (ctrl->delta_x * step_alpha);
            actor->pos[1] = ctrl->start_y + (ctrl->delta_y * step_alpha);
            actor->pos[2] = ctrl->start_z + (ctrl->delta_z * step_alpha);
        } else {
            ctrl->wait_timer = entity_rand_signed_range(0, 0x3C) + 0x5A;
            if (ctrl->phase_count >= 3) {
                ctrl->step_state = 0;
            } else {
                ctrl->step_state = 1;
            }
        }
        break;
    }

    wing_a_rad = entity_ping_pong_deg(&ctrl->wing_a_angle, &ctrl->wing_a_dir, 0x14, -0x32, 0x28);
    wing_b_rad = entity_ping_pong_deg(&ctrl->wing_b_angle, &ctrl->wing_b_dir, 0x12, -0x32, 0x28);
    bones = actor->bones;
    bones[0x14].rot[2] = wing_a_rad;
    bones[0x15].rot[2] = -wing_a_rad;
    bones[0x16].rot[2] = -wing_b_rad;
    bones[0x17].rot[2] = wing_b_rad;
    entity_alloc_voice(ctrl, 2, 0x7F, actor->pos, 1000.0f);
}

void entity_player_idle_init(EntityPlayerIdleCtrl *ctrl) {
    EntityPlayerIdleActor *actor;

    ctrl->status_flags |= 2;
    ctrl->on_enter = player_idle_reset;
    ctrl->on_update_b = player_check_reset;
    actor = ctrl->actor;
    ctrl->on_event = player_check_idle_state;
    ctrl->target_actor = NULL;
    ctrl->on_update_a = player_check_reset;
    actor->bones[1].skip_anim = 1;
    entity_set_part_flag(ctrl->actor, 0, 2);
    entity_act_c_set_bone_channel_mask_range(ctrl->actor, 0x16, 0x20, 2);
    entity_play_actor_anim(ctrl->actor, 1, 0xA, 1);
    entity_w31_d_queue_step_handler(ctrl, player_motion_idle_blend);
}

void entity_sentinel_init(EntitySentinelCtrl *ctrl) {
    EntitySentinelActor *actor;
    f32 local_offset[4];

    entity_sentinel_offset_idx = (entity_sentinel_offset_idx + 1) & 3;
    ctrl->sub_mode = 0;
    actor = ctrl->actor;
    ctrl->track_target = (s8)entity_sentinel_offset_idx;
    entity_sentinel_advance_offset(ctrl);
    if (entity_act_d_has_parent_id(ctrl, 0x2E) != 0) {
        local_offset[0] = ctrl->offset_x;
        local_offset[1] = ctrl->offset_y;
        local_offset[2] = 0.0f;
        local_offset[3] = 0.0f;
        Vector_Copy(ctrl->anchor_pos, ctrl->parent->anchor_pos);
        Vector_Copy(actor->rot, ctrl->parent->actor->rot);
        entity_actor_calc_local_delta(actor->pos, ctrl->actor, local_offset);
        Vector_Add(actor->pos, actor->pos, ctrl->anchor_pos);
    } else if (current_stage_id == 0x17) {
        return;
    }
    ctrl->flags |= 8;
    ctrl->linked_entity = NULL;
    ctrl->on_update = entity_sentinel_update;
    ctrl->on_hit_check = entity_sentinel_check_owner_hit;
    ctrl->on_hit_b = entity_sentinel_on_hit;
    ctrl->on_damage = entity_sentinel_on_die;
    ctrl->on_hit_a = entity_sentinel_on_hit;
    entity_w44_e_set_forward_velocity(ctrl, 1.0f);
    entity_ai_aim_at_target(ctrl, ctrl->actor, 1.0f);
    entity_w31_d_queue_step_handler(ctrl, entity_sentinel_spawn_wait);
    entity_ai_set_sub_action(ctrl, (EntitySentinelSubActionFn)entity_sentinel_nop);
}

s32 entity_caster_is_summon_active(void *ctrl, EntityCasterSummon *summon) {
    if ((summon == NULL) || (summon->active == 0) || (summon->owner != ctrl)) {
        return 0;
    }
    return summon->data_ptr == (spell_def_table + 0x2B80);
}
