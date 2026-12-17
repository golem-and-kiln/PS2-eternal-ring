/* Player/unit alert scan, debug move, combat approach, flyer evasion, and stalker init helpers. */
#include "common.h"
#include "player/player_ai_behaviors.h"
#include <stdlib.h>

void player_alert_nearby_units(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor) {
    ActiveActorSlot *slot;
    u16 active_count;
    s32 i;

    if ((entity_ctrl_abs_height_diff_ref(ctrl) <= 1.0f) && (entity_ctrl_dist_xz_to_target(ctrl) <= 150.0f)) {
        player_alert_parent(ctrl, ctrl->target_pos);
        return;
    }

    slot = active_actor_slots;
    active_count = stage_control->active_slots;
    for (i = 0; i < (s32)active_count; i += 1) {
        void *slot_ptr = slot;

        if ((slot->health > 0) && (slot_ptr != ctrl)) {
            ActorState *slot_actor = slot->actor;
            f64 height_diff = (f64)(actor->pos[1] - slot_actor->position[1]);

            if (height_diff < 0.0) {
                height_diff = -height_diff;
            }
            if ((height_diff <= 1.0) && (Vec_DistanceXZ(actor->pos, slot_actor->position) <= 150.0f)) {
                player_alert_parent(ctrl, slot_actor->position);
                return;
            }
        }
        slot += 1;
    }
}

void player_debug_move_step(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor) {
    f32 local_delta[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    s32 held = pad_debug_buttons_held;
    f32 move_step;

    if (held == 0x8000) {
        local_delta[0] = 0.0f;
        local_delta[1] = 0.0f;
        local_delta[2] = 100.0f;
        local_delta[3] = 0.0f;
    }

    move_step = 50.0f;
    if (held & 0x10) {
        local_delta[2] = move_step;
    }
    if (held & 0x40) {
        local_delta[2] = -move_step;
    }
    if (held & 0x20) {
        actor->rot[1] += 0.01745329238474369f;
    }
    if (held & 0x80) {
        actor->rot[1] -= 0.01745329238474369f;
    }
    if (held & 0x800) {
        local_delta[0] = move_step;
    }
    if (held & 0x400) {
        local_delta[0] = -move_step;
    }
    if (held & 0x100) {
        local_delta[1] = move_step;
    }
    if (pad_debug_buttons_held & 0x200) {
        local_delta[1] = -move_step;
    }

    entity_actor_move_local(actor, local_delta);
    if (pad_debug_buttons_held & 0x4000) {
        Vector_Copy(ctrl->anchor_pos, actor->pos);
    }
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x8000) {
        Vector_Copy(actor->pos, ctrl->anchor_pos);
    }
}

void player_combat_approach(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor) {
    f32 blend_speed;

    ctrl->phase = 1;
    if (ctrl->step_state == 0) {
        ctrl->move_flag = 0;
        ctrl->step_state += 1;
        ctrl->velocity[0] = 0.0f;
        ctrl->velocity[1] = 0.0f;
        ctrl->velocity[2] = 0.0f;
        ctrl->velocity[3] = 0.0f;
    }

    if (ctrl->step_timer < 0x14) {
        entity_w31_d_turn_toward_target(ctrl, 10.0f);
        if ((player_combat_flag[0] != 0) && (ctrl->slot_type == 6) && ((rand() % 100) < 0xB) &&
            (entity_ctrl_get_target_band(ctrl) == 0)) {
            entity_w31_d_queue_step_handler(ctrl, entity_w48_i_player_alert_blend);
            return;
        }
    }

    blend_speed = 0.1f;
    entity_act_c_blend_or_play(ctrl, 0, 0xB, ctrl->step_timer, 0x14, blend_speed, 0);
    if ((entity_act_c_blend_or_play(ctrl, 1, 0xB, ctrl->step_timer, 0x14, blend_speed, 0) != 0) &&
        (actor->model->bones[0].state_id == 0x3C)) {
        entity_play_sfx_channel_default(ctrl, 2);
        ctrl->step_state += 1;
    }

    if (ctrl->move_flag == 0) {
        if (entity_try_apply_in_bone_state_range(ctrl, 1, 0x32, 0x46) != 0) {
            ctrl->move_flag = 1;
        }
    }

    if (entity_motion_op_ba30(actor, 0xB) != 0) {
        if (entity_w47_d_clamp_pos_radius(NULL, ctrl, ctrl->target_pos) != 0) {
            entity_w31_d_queue_step_handler(ctrl, entity_w46_b_combat_face_target);
            return;
        }
        entity_w41_b_set_band_step_handler(ctrl, player_combat_approach, player_combat_approach,
                                           entity_w37_e_combat_advance, entity_w37_e_combat_advance,
                                           player_combat_alert_turn);
    }
}

void player_boss_part_deactivate(PlayerUnitCtrl *ctrl) {
    PlayerUnitCtrl *parent = ctrl->parent;
    u8 flags = parent->status_flags;

    if (!(flags & 0x40)) {
        parent->status_flags = flags | 0x40;
        parent->action_flags |= (u64)0x8000 << 34;
        entity_w31_d_queue_step_handler(parent, parent->on_die);
        entity_act_e_deactivate(ctrl);
    }
}

void player_flyer_takeoff(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor) {
    if (ctrl->step_state == 0) {
        ctrl->sub_phase = 1;
        ctrl->aux.hover_height = actor->pos[1] - 200.0f;
        entity_w44_e_set_forward_velocity(ctrl, -player_flyer_takeoff_speed);
        ctrl->start_yaw = actor->rot[1];
        ctrl->step_state += 1;
    }

    entity_w31_d_scale_velocity_and_move(ctrl, 0.9999f);
    entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.1f);
    entity_act_h_ease_angle_toward(&actor->rot[0], -0.7853982f, 20.0f);
    if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x1E, ctrl->start_yaw, 3.1415927410125732f) != 0) {
        entity_w31_d_queue_step_handler(ctrl, player_flyer_dispatch);
    }
}

void player_flyer_evade_hit(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor, PlayerUnitHitSegment *hit_seg) {
    void *step_handler = entity_w31_d_get_step_handler(ctrl);
    f32 local_pos[4];
    f32 delta[4];
    f64 abs_local_x;
    f32 target_roll;

    if ((step_handler != player_flyer_perch_wait) && (step_handler != collision_w46_c_flyer_chase)) {
        return;
    }

    entity_world_to_actor_local_neg_xz(local_pos, ctrl->actor, actor->world_mat[0]);
    abs_local_x = (f64)local_pos[0];
    if (abs_local_x < 0.0) {
        abs_local_x = -abs_local_x;
    }
    if ((abs_local_x > 200.0) || (local_pos[1] > 100.0f) || (local_pos[1] < -100.0f) ||
        (local_pos[2] > 800.0f) || (local_pos[2] <= 0.0f) || (entity_ctrl_dist_xz_to_target(ctrl) <= 400.0f)) {
        return;
    }

    ctrl->velocity[1] -= 4.0f;
    Vector_Subtract(delta, hit_seg->curr, hit_seg->prev);
    entity_actor_world_to_local_delta(delta, ctrl->actor, delta);
    if (delta[0] >= 0.0f) {
        ctrl->strafe_speed = -10.0f;
        target_roll = 0.6981317400932312f;
    } else {
        ctrl->strafe_speed = 10.0f;
        target_roll = -0.6981317400932312f;
    }
    entity_act_h_ease_angle_toward(&ctrl->forward_speed, target_roll, 15.0f);
}

void player_flyer_update_flight(PlayerUnitCtrl *ctrl, PlayerUnitActor *actor) {
    if (ctrl->sub_phase != 0) {
        u16 prev_state_id = actor->model->bones[6].state_id;

        entity_act_c_advance_ctrl(ctrl, ctrl->step_delta);
        if (actor->model->bones[6].state_id < prev_state_id) {
            if (ctrl->aux.hover_height <= actor->pos[1]) {
                ctrl->step_delta = (s32)(1024.0f / player_flyer_flap_rise_speed);
                ctrl->velocity[1] -= entity_rand_range_f32(player_flyer_flap_drop_min, player_flyer_flap_drop_max);
            } else {
                ctrl->step_delta = (s32)(1024.0f / player_flyer_flap_fall_speed);
            }
            entity_play_sfx_channel_default(ctrl, 2);
        }

        ctrl->velocity[1] += player_flyer_flap_lift_accel;
        if (ctrl->velocity[1] > player_flyer_flap_vel_max) {
            ctrl->velocity[1] = player_flyer_flap_vel_max;
        }
        if (ctrl->velocity[1] < player_flyer_flap_vel_min) {
            ctrl->velocity[1] = player_flyer_flap_vel_min;
        }
        actor->pos[1] += ctrl->velocity[1];
    } else {
        entity_act_c_advance_ctrl(ctrl, ctrl->step_delta);
        ctrl->phase = 0;
    }

    entity_act_h_ease_f32_clamped(&actor->pos[1], ctrl->aux.hover_height, 0.1f, 0.5f);
    actor->model->bones[1].rot[2] = ctrl->forward_speed;
    if (ctrl->forward_speed != 0.0f) {
        entity_act_h_ease_angle_toward(&ctrl->forward_speed, 0.0f, 25.0f);
    }

    if ((ctrl->flyer_flags & 1) && (entity_w31_d_get_step_handler(ctrl) == player_flyer_return_anchor)) {
        f32 dot = (ctrl->velocity[0] * ctrl->fly_dir[0]) + (ctrl->velocity[2] * ctrl->fly_dir[2]);

        if (dot < 0.0f) {
            entity_w31_d_queue_step_handler(ctrl, collision_w46_c_flyer_turn_back);
        }
    }
}

void player_stalker_init(PlayerUnitCtrl *ctrl) {
    ctrl->aux.orb_fx = NULL;
    ctrl->orb_pos = NULL;
    map_w31_j_stalker_update_orb(ctrl, ctrl->actor);
    ctrl->on_update_b = player_stalker_on_hit;
    ctrl->on_event = player_stalker_on_event;
    ctrl->on_enter = map_w31_j_stalker_update;
    ctrl->on_evade = map_w31_j_stalker_nop;
    ctrl->sight_range = 2250000.0f;
    ctrl->on_die_fx = player_stalker_on_die_fx;
    ctrl->on_die = player_stalker_on_die;
    ctrl->on_update_a = player_stalker_on_hit;
    entity_w31_d_queue_step_handler(ctrl, player_stalker_idle);
}
