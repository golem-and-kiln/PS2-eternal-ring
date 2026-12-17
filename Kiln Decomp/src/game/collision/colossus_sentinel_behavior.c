/* Boss part status sync, colossus init/turn, hover guard charge/steering, and sentinel beacon setup. */
#include "common.h"
#include "collision/colossus_sentinel_behavior.h"
#include "math/vu0.h"

extern void colossus_idle_sleep(void *ctrl);
extern void colossus_on_death(void *ctrl, void *actor);
extern void colossus_on_die_fx(void);
extern void colossus_on_push(void *ctrl, void *actor);
extern void colossus_on_wake(void *ctrl);
extern void colossus_update(void *ctrl, void *actor);
extern void colossus_walk_alert(void *ctrl);
extern f32 entity_act_d_abs_angle_diff(f32 angle_a, f32 angle_b);
extern s32 entity_act_d_has_parent_id(void *ctrl, s32 target_id);
extern f32 entity_act_h_ease_angle_toward(f32 *angle_ptr, f32 target_angle, f32 rate);
extern f32 entity_act_h_wrap_angle_diff(f32 angle_a, f32 angle_b);
extern f32 entity_actor_yaw_turn_step(void *actor, f32 *target_pos, f32 step);
extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_ctrl_abs_yaw_diff_to_target(void *ctrl);
extern s32 entity_lerp_actor_yaw(void *ctrl, s32 elapsed, s32 duration, f32 base_yaw, f32 delta_yaw);
// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern s32 entity_play_sfx_channel_default(void *ctrl, s32 channel);
extern void *entity_spawn_effect_simple(s8 effect_id, f32 *pos, f32 *rot);
extern s32 entity_try_apply(void *slot, s32 mode);
extern s32 entity_w31_d_call_step_handler(void *ctrl, void *handler);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern f32 entity_w31_d_turn_toward_target(void *ctrl, f32 turn_rate);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 target_id);
extern f32 hover_entity_apply_velocity(void *ctrl, void *actor);
extern void hover_entity_free_voice(void *ctrl);
extern void hover_entity_on_death(void *ctrl, void *actor);
extern void hover_entity_on_hit(void *ctrl, void *actor);
extern void map_hover_guard_orbit_step(void *ctrl, void *actor);
extern void hover_entity_update(void *ctrl, void *actor);
extern void map_w38_g_hover_guard_drop_step(void *ctrl, void *actor);
extern void map_w46_g_beacon_alert_step(void *ctrl);
extern void map_w46_g_beacon_shrink_step(void *ctrl, void *actor);
extern void map_w47_j_hover_ease_pitch(void *ctrl, f32 target_y, f32 rate);
extern void sentinel_beacon_idle(void);
extern void sentinel_beacon_update(void *ctrl, void *actor);

void collision_boss_sync_part_status(CollisionBossPartSlot *part_a, CollisionBossPartSlot *part_b) {
    if (((part_a->slot_type == 0x13) && (part_b->slot_type == 0x20)) ||
        ((part_b->slot_type == 0x13) && (part_a->slot_type == 0x20))) {
        if (part_a->status_mark >= part_b->status_mark) {
            part_b->status_mark = part_a->status_mark;
        } else {
            part_a->status_mark = part_b->status_mark;
        }

        if (part_a->status_rank < part_b->status_rank) {
            part_a->status_rank = part_b->status_rank;
        } else {
            part_b->status_rank = part_a->status_rank;
        }
    }
}

void collision_colossus_init(CollisionColossusCtrl *ctrl) {
    ctrl->on_update = colossus_update;
    ctrl->on_die_fx = colossus_on_die_fx;
    ctrl->on_push_b = colossus_on_push;
    ctrl->on_wake = colossus_on_wake;
    ctrl->on_death = colossus_on_death;
    ctrl->work_timer = 0;
    ctrl->fx_timer_a = 0;
    ctrl->fx_timer_b = 0;
    ctrl->vel_z = 0.0f;
    ctrl->vel_x = 0.0f;
    ctrl->on_push_a = colossus_on_push;
    entity_w31_d_queue_step_handler(ctrl, colossus_idle_sleep);
}

void collision_colossus_turn_alert_step(CollisionColossusCtrl *ctrl, CollisionColossusActor *actor) {
    f32 raw_yaw;
    f32 wrapped_yaw;
    f32 delta_yaw;

    switch (ctrl->step_state) {
    case 0:
        if (entity_ctrl_abs_yaw_diff_to_target(ctrl) <= 0.1745329350233078f) {
            entity_w31_d_turn_toward_target(ctrl, 15.0f);
            entity_w31_d_queue_step_handler(ctrl, colossus_walk_alert);
            return;
        }
        if (entity_motion_op_b890(ctrl, 0xD, ctrl->step_timer, 0x14, 0, 0.2f) != 0) {
            ctrl->step_timer = 0;
            ctrl->step_state += 1;
            ctrl->aim_yaw = actor->rot[1];
        }
        break;
    case 1:
        raw_yaw = entity_calc_xz_yaw(actor->pos, ctrl->target_pos) + 6.2831854820251465f;
        wrapped_yaw = raw_yaw - ((f32)(s32)(raw_yaw / 6.2831854820251465f) * 6.2831854820251465f);
        delta_yaw = entity_act_h_wrap_angle_diff(wrapped_yaw - 3.1415927410125732f, ctrl->aim_yaw);
        if (entity_lerp_actor_yaw(ctrl, ctrl->step_timer, 0x28, ctrl->aim_yaw, delta_yaw) != 0) {
            entity_w31_d_call_step_handler(ctrl, colossus_walk_alert);
        }
        break;
    }
}

void collision_hover_guard_init(CollisionHoverGuardCtrl *ctrl) {
    CollisionHoverGuardActor *actor;

    actor = ctrl->actor;
    if (entity_act_d_has_parent_id(ctrl, 0x1A) != 0) {
        ctrl->pitch = 0.0f;
        ctrl->roll = 0.0f;
        ctrl->turn_vel = 0.0f;
        ctrl->move_speed = 0.0f;
        Vector_Copy(ctrl->spawn_pos, ctrl->parent->spawn_pos);
        Vector_Copy(actor->pos, ctrl->parent->spawn_pos);
        actor->turn_limit = 1000.0f;
        ctrl->active = 0;
        ctrl->on_hit = hover_entity_on_hit;
        ctrl->on_death = hover_entity_on_death;
        ctrl->on_free_voice = hover_entity_free_voice;
        ctrl->on_update = hover_entity_update;
        ctrl->status_flags |= 0x0CU;
        ctrl->flags_ext |= 0x0002000000000000ULL;
        ctrl->on_damage = hover_entity_on_hit;
        entity_w31_d_queue_step_handler(ctrl, map_w38_g_hover_guard_drop_step);
    }
}

void collision_hover_charge_attack(CollisionHoverGuardCtrl *ctrl, CollisionHoverGuardActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        collision_hover_update_turn_vel(
            ctrl,
            ctrl->target_pos,
            (hover_turn_accel_deg * 3.1415927410125732f) / 180.0f,
            (hover_turn_max_deg * 3.1415927410125732f) / 180.0f);
        actor->rot[1] += ctrl->turn_vel;
        while (3.1415927410125732f < actor->rot[1]) {
            actor->rot[1] -= 6.2831854820251465f;
        }
        while (actor->rot[1] < -3.1415927410125732f) {
            actor->rot[1] += 6.2831854820251465f;
        }
        if (entity_motion_op_b890(ctrl, 0xB, ctrl->step_timer, 0x1E, 0, 0.08f) != 0) {
            entity_play_sfx_channel_default(ctrl, 6);
            ctrl->hit_flag = 0;
            ctrl->move_speed = hover_charge_speed;
            ctrl->step_state += 1;
            ctrl->step_timer = 0;
        } else {
            ctrl->move_speed *= hover_speed_decay;
        }
        entity_act_h_ease_angle_toward(&ctrl->roll, 0.0f, 10.0f);
        break;
    case 1:
        if ((ctrl->hit_flag == 0) && (entity_try_apply(ctrl, 0) != 0)) {
            ctrl->hit_flag = 1;
        }
        if (ctrl->step_timer >= (s32)hover_charge_ticks) {
            entity_w31_d_queue_step_handler(ctrl, map_hover_guard_orbit_step);
        }
        break;
    }
    map_w47_j_hover_ease_pitch(ctrl, ctrl->target_pos[1] + 50.0f, 1.0f);
    hover_entity_apply_velocity(ctrl, actor);
}

void collision_hover_update_turn_vel(
    CollisionHoverGuardCtrl *ctrl,
    f32 *target_pos,
    f32 turn_accel,
    f32 max_turn_speed) {
    CollisionHoverGuardActor *actor;
    f32 raw_yaw;
    f32 wrapped_yaw;
    f32 target_yaw;
    f32 turn_step;
    f32 next_turn_vel;

    actor = ctrl->actor;
    raw_yaw = entity_calc_xz_yaw(actor->pos, target_pos) + 6.2831854820251465f;
    wrapped_yaw = raw_yaw - ((f32)(s32)(raw_yaw / 6.2831854820251465f) * 6.2831854820251465f);
    target_yaw = wrapped_yaw - 3.1415927410125732f;
    turn_step = entity_actor_yaw_turn_step(actor, target_pos, turn_accel);

    next_turn_vel = ctrl->turn_vel + turn_step;
    if (next_turn_vel < -max_turn_speed) {
        next_turn_vel = -max_turn_speed;
    } else if (max_turn_speed < next_turn_vel) {
        next_turn_vel = max_turn_speed;
    }
    ctrl->turn_vel = next_turn_vel;

    if (((next_turn_vel * turn_step) < 0.0f) ||
        (entity_act_d_abs_angle_diff(target_yaw, actor->rot[1]) <= max_turn_speed)) {
        ctrl->turn_vel *= 0.9f;
    }
}

void collision_hover_sync_trail_fx(CollisionHoverGuardCtrl *ctrl, CollisionHoverGuardActor *actor) {
    CollisionTrailFxHandle *trail_fx;

    trail_fx = ctrl->trail_fx;
    if (trail_fx == NULL) {
        trail_fx = entity_spawn_effect_simple(0x70, actor->pos, actor->rot);
        if (trail_fx == NULL) {
            return;
        }
        ctrl->trail_fx = trail_fx;
    }
    Vector_Copy(trail_fx->pos, actor->pos);
}

void collision_sentinel_beacon_init(CollisionSentinelBeaconCtrl *ctrl) {
    CollisionHoverGuardActor *actor;

    if (entity_w41_b_has_entity_id(ctrl->linked, 0x19) != 0) {
        actor = ctrl->actor;
        ctrl->on_push_b = map_w46_g_beacon_alert_step;
        ctrl->on_update = sentinel_beacon_update;
        ctrl->on_death = map_w46_g_beacon_shrink_step;
        ctrl->on_push_a = map_w46_g_beacon_alert_step;
        if (actor->engage_range == 0.0f) {
            actor->engage_range = sentinel_beacon_default_range;
        }
        ctrl->linked->actor->engage_range = ctrl->actor->engage_range;
        entity_w31_d_queue_step_handler(ctrl, sentinel_beacon_idle);
    }
}
