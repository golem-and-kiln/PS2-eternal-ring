/* Entity movement velocity and turning helpers (0x00130A88 - 0x00130D64). */
#include "common.h"
#include "entity/entity_w31_d.h"
#include "math/vu0.h"
#include <math.h>

extern f32 entity_ctrl_add_local_velocity(EntityW31DCtrl *ctrl, f32 *local_delta, f32 max_speed);
extern f32 entity_ctrl_add_forward_xz_vel(EntityW31DCtrl *ctrl, f32 speed, f32 max_speed);
extern f32 entity_ctrl_add_strafe_xz_vel(EntityW31DCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed);
// match: caller reads return value in $f0; entity_util4.c defines return type as void
extern f32 entity_turn_toward_pos(EntityW31DCtrl *ctrl, f32 *target_pos, f32 turn_rate);
extern f64 fabs(f64 value);

f32 entity_w31_d_move_local_velocity(EntityW31DCtrl *ctrl, f32 *local_delta, f32 max_speed) {
    f32 speed;
    f32 *actor_pos;

    speed = entity_ctrl_add_local_velocity(ctrl, local_delta, max_speed);
    actor_pos = ctrl->actor->pos;
    Vector_Add(actor_pos, actor_pos, ctrl->velocity);
    return speed;
}

f32 entity_w31_d_move_forward_xz_velocity(EntityW31DCtrl *ctrl, f32 speed, f32 max_speed) {
    f32 xz_speed;
    f32 *actor_pos;

    xz_speed = entity_ctrl_add_forward_xz_vel(ctrl, speed, max_speed);
    actor_pos = ctrl->actor->pos;
    Vector_Add(actor_pos, actor_pos, ctrl->velocity);
    return xz_speed;
}

f32 entity_w31_d_move_strafe_xz_velocity(EntityW31DCtrl *ctrl, f32 strafe_speed, f32 forward_speed, f32 max_speed) {
    f32 xz_speed;
    EntityW31DActor *actor;

    xz_speed = entity_ctrl_add_strafe_xz_vel(ctrl, strafe_speed, forward_speed, max_speed);
    actor = ctrl->actor;
    actor->pos[0] += ctrl->velocity[0];
    actor->pos[2] += ctrl->velocity[2];
    return xz_speed;
}

f32 entity_w31_d_scale_velocity_and_move(EntityW31DCtrl *ctrl, f32 scale) {
    f32 xz_speed;
    f32 *velocity;
    f32 *actor_pos;

    velocity = ctrl->velocity;
    Vector_Scale(velocity, velocity, scale);
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    actor_pos = ctrl->actor->pos;
    Vector_Add(actor_pos, actor_pos, velocity);
    return xz_speed;
}

f32 entity_w31_d_scale_xz_velocity_and_move(EntityW31DCtrl *ctrl, f32 scale) {
    f32 xz_speed;
    EntityW31DActor *actor;

    ctrl->velocity[0] *= scale;
    ctrl->velocity[2] *= scale;
    xz_speed = sqrtf(ctrl->velocity[0] * ctrl->velocity[0] + ctrl->velocity[2] * ctrl->velocity[2]);
    actor = ctrl->actor;
    actor->pos[0] += ctrl->velocity[0];
    actor->pos[2] += ctrl->velocity[2];
    return xz_speed;
}

f32 entity_w31_d_abs_turn_toward_pos(EntityW31DCtrl *ctrl, f32 *target_pos, f32 turn_rate) {
    return (f32)fabs((f64)entity_turn_toward_pos(ctrl, target_pos, turn_rate));
}

f32 entity_w31_d_turn_toward_target(EntityW31DCtrl *ctrl, f32 turn_rate) {
    return entity_turn_toward_pos(ctrl, ctrl->target_pos, turn_rate);
}

f32 entity_w31_d_abs_turn_toward_target(EntityW31DCtrl *ctrl, f32 turn_rate) {
    return (f32)fabs((f64)entity_turn_toward_pos(ctrl, ctrl->target_pos, turn_rate));
}
