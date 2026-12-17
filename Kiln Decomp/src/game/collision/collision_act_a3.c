/* Spawn position sync, active track scan, and steering approach (0x0013E8C8 - 0x0013EB27). */
#include "common.h"
#include <math.h>
#include "collision/collision_act_a.h"

extern void Vector_Add(f32 *dst, f32 *lhs, f32 *rhs);
extern void Vector_Copy(f32 *dst, f32 *src);
extern void Vector_Scale(f32 *dst, f32 *src, f32 scale);

extern f32 entity_calc_xz_yaw(f32 *from_pos, f32 *to_pos);
extern f32 entity_rand_range_f32(f32 min_val, f32 max_val);

extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);

void collision_act_a_sync_spawn_pos(CollisionActACtrl *ctrl) {
    CollisionActACtrl *parent;

    parent = ctrl->parent;
    if ((parent != NULL) && (entity_w41_b_has_entity_id(parent, 0x11) != 0)) {
        Vector_Copy(ctrl->actor->pos, parent->spawn_pos);
    }
    Vector_Copy(ctrl->spawn_pos, ctrl->actor->pos);
}

s32 collision_act_a_has_active_track(CollisionActACtrl *ctrl) {
    if (ctrl == NULL) {
        return 0;
    }
    if ((entity_w41_b_has_entity_id(ctrl, 0xF) != 0) && (ctrl->track_flag != 0)) {
        return 1;
    }
    if (collision_act_a_has_active_track(ctrl->child) != 0) {
        return 1;
    }
    return collision_act_a_has_active_track(ctrl->sibling) != 0;
}

void collision_act_a_steer_approach(CollisionActACtrl *ctrl, CollisionActAActor *actor) {
    f32 aim_vec[4];
    f32 delta[4];
    f32 half_pi;
    f32 target_yaw;
    f32 step_scale;
    f32 vel_y;
    f32 xz_speed;

    half_pi = HALF_PI;
    aim_vec[0] = ctrl->aim_pos[0];
    aim_vec[1] = ctrl->aim_pos[1];
    aim_vec[2] = ctrl->aim_pos[2];
    aim_vec[3] = 0.0f;
    target_yaw = entity_calc_xz_yaw(actor->pos, aim_vec);
    entity_act_h_ease_angle_toward(&ctrl->move_yaw, target_yaw, flyer_hover_turn_rate);
    step_scale = entity_rand_range_f32(flyer_hover_step_min, flyer_hover_step_max);
    delta[0] = cosf(half_pi - ctrl->move_yaw);
    vel_y = 0.2f;
    if (ctrl->aim_pos[1] <= (actor->pos[1] + ctrl->velocity[1] + flyer_hover_lift_bias)) {
        vel_y = -1.0f;
    }
    delta[1] = vel_y;
    delta[2] = sinf(half_pi - ctrl->move_yaw);
    Vector_Scale(delta, delta, step_scale);
    delta[1] += flyer_hover_lift_bias;
    Vector_Add(ctrl->velocity, ctrl->velocity, delta);
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    if (flyer_steer_max_xz_speed < xz_speed) {
        Vector_Scale(ctrl->velocity, ctrl->velocity, flyer_steer_max_xz_speed / xz_speed);
    }
    Vector_Add(actor->pos, actor->pos, ctrl->velocity);
}
