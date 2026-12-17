/* Hover entity forward velocity damping and integration (0x00144D18 - 0x00144D77). */
#include "common.h"
#include "collision/collision_ai.h"
#include "math/vu0.h"

extern void entity_w44_e_set_forward_velocity(void *ctrl, f32 speed);

f32 hover_entity_apply_velocity(HoverEntityCtrl *ctrl, HoverActor *actor) {
    f32 speed;

    speed = ctrl->move_speed * hover_entity_speed_decay;
    ctrl->move_speed = speed;
    entity_w44_e_set_forward_velocity(ctrl, speed);
    Vector_Add(actor->pos, actor->pos, ctrl->push_vel);
    return ctrl->move_speed;
}
