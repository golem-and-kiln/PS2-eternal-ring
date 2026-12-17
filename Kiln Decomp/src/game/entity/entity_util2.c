/* Entity local movement and velocity clamping helpers (0x0012D2D8 - 0x0012D600). */
#include "common.h"
#include "entity/entity_util.h"
#include "math/vu0.h"
#include <math.h>

extern void entity_w31_a_build_actor_view_matrix(EntityUtilActor *actor);

void entity_dir_from_player(f32 *out_dir, f32 *pos) {
    f32 diff[4];

    Vector_Subtract(diff, pos, game_camera);
    Vector_Normalize(out_dir, diff);
}

void entity_actor_move_local(EntityUtilActor *actor, f32 *local_delta) {
    f32 world_delta[4];
    f32 flipped[4];

    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(world_delta, actor->world_mat, flipped);
    Vector_Add(actor->pos, actor->pos, world_delta);
}

void entity_actor_move_forward(EntityUtilActor *actor, f32 speed) {
    f32 delta[4];

    delta[0] = 0.0f;
    delta[1] = 0.0f;
    delta[2] = speed;
    delta[3] = 0.0f;
    entity_actor_move_local(actor, delta);
}

void entity_actor_move_strafe(EntityUtilActor *actor, f32 strafe_speed, f32 forward_speed) {
    f32 delta[4];

    delta[0] = strafe_speed;
    delta[1] = 0.0f;
    delta[2] = forward_speed;
    delta[3] = 0.0f;
    entity_actor_move_local(actor, delta);
}

f32 entity_set_velocity_toward(EntityUtilCtrl *ctrl, f32 *target_pos, f32 speed) {
    f32 delta[4];
    f32 yaw;
    f32 move_angle;

    Vector_Subtract(delta, target_pos, ctrl->actor->pos);
    yaw = atan2f(delta[0], delta[2]);
    move_angle = HALF_PI - yaw;
    ctrl->velocity[0] = cosf(move_angle) * speed;
    ctrl->velocity[2] = sinf(move_angle) * speed;
    return yaw;
}

f32 entity_ctrl_add_local_velocity(EntityUtilCtrl *ctrl, f32 *local_delta, f32 max_speed) {
    f32 world_delta[4];
    f32 flipped[4];
    EntityUtilActor *actor;
    f32 *velocity;
    f32 speed;

    velocity = ctrl->velocity;
    actor = ctrl->actor;
    flipped[0] = -local_delta[0];
    flipped[1] = local_delta[1];
    flipped[2] = -local_delta[2];
    flipped[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(world_delta, actor->world_mat, flipped);
    Vector_Add(velocity, velocity, world_delta);
    speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[1] * ctrl->velocity[1] +
                  ctrl->velocity[2] * ctrl->velocity[2]);
    if (max_speed < speed) {
        Vector_Scale(velocity, velocity, max_speed / speed);
        speed = max_speed;
    }
    return speed;
}

f32 entity_clamp_vector_length(f32 *vec, f32 max_len) {
    f32 len;

    len = sqrtf(vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2]);
    if (max_len < len) {
        Vector_Scale(vec, vec, max_len / len);
        len = max_len;
    }
    return len;
}
