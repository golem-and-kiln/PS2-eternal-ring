/* Entity target initialization, action dispatch, and deactivation (0x00132108 - 0x001321FC). */
#include "common.h"
#include "entity/entity_act_e.h"

void entity_act_e_init_targets(EntityActECtrl *ctrl) {
    f32 delta[4];
    f32 *target_a = ctrl->target_a;
    f32 *target_b = ctrl->target_b;

    Vector_Copy(target_a, ctrl->actor->pos);
    delta[0] = game_camera[0] - ctrl->target_a[0];
    delta[1] = player_tilt_angle[0] - ctrl->target_a[1];
    delta[2] = game_camera[2] - ctrl->target_a[2];
    Vector_Scale(delta, delta, entity_rand_range_f32(0.2f, 0.99f));
    Vector_Add(target_a, target_a, delta);
    Vector_Copy(target_b, &game_camera[4]);
    ctrl->target_a_ptr = target_a;
    ctrl->target_b_ptr = target_b;
}

void entity_act_e_dispatch_actor_action(EntityActECtrl *ctrl) {
    entity_init_controller(ctrl, ctrl->actor, ctrl->entity_id);
}

void entity_act_e_deactivate(EntityActECtrl *ctrl) {
    ctrl->health = 0;
    ctrl->flags |= 0x80;
}
