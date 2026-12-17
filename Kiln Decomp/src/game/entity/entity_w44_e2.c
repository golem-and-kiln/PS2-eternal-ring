/* Entity local velocity matrix transforms (0x001307E0 - 0x0013092B). */
#include "common.h"
#include "entity/entity_w44_e.h"

void entity_w44_e_set_local_velocity(EntityW44ECtrl *ctrl, f32 *local_vel) {
    f32 neg_vel[4];
    f32 *velocity;
    EntityW44EActor *actor;

    velocity = ctrl->velocity;
    actor = ctrl->actor;
    neg_vel[0] = -local_vel[0];
    neg_vel[1] = local_vel[1];
    neg_vel[2] = -local_vel[2];
    neg_vel[3] = 0.0f;
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(velocity, actor->world_mat, neg_vel);
}

void entity_w44_e_set_forward_velocity(EntityW44ECtrl *ctrl, f32 speed) {
    f32 local_vel[4];
    f32 neg_vel[4];
    f32 *velocity;
    EntityW44EActor *actor;

    local_vel[0] = 0.0f;
    local_vel[1] = 0.0f;
    local_vel[2] = speed;
    local_vel[3] = 0.0f;
    velocity = ctrl->velocity;
    actor = ctrl->actor;
    neg_vel[0] = -local_vel[0];
    neg_vel[1] = local_vel[0];
    neg_vel[2] = -local_vel[2];
    neg_vel[3] = local_vel[0];
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(velocity, actor->world_mat, neg_vel);
}

void entity_w44_e_set_strafe_velocity(EntityW44ECtrl *ctrl, f32 vel_x, f32 vel_z) {
    f32 local_vel[4];
    f32 neg_vel[4];
    EntityW44EActor *actor;
    f32 *velocity;

    local_vel[0] = vel_x;
    local_vel[1] = 0.0f;
    local_vel[2] = vel_z;
    local_vel[3] = 0.0f;
    actor = ctrl->actor;
    velocity = ctrl->velocity;
    neg_vel[0] = -local_vel[0];
    neg_vel[1] = local_vel[1];
    neg_vel[2] = -local_vel[2];
    neg_vel[3] = local_vel[1];
    entity_w31_a_build_actor_view_matrix(actor);
    Vector_ApplyMatrix(velocity, actor->world_mat, neg_vel);
}
