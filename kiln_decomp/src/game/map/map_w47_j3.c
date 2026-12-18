/* Hover entity knockback speed ramp step (0x00144B28 - 0x00144BB3). */
#include "common.h"
#include "map/map_w47_j.h"

// match: entity_ops.h omits trailing f32 speed parameter passed implicitly in $f12
extern s32 entity_motion_op_b890(void *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);
extern f32 hover_entity_apply_velocity(void *ctrl, void *actor);

f32 map_w47_j_hover_knockback_step(MapW47JCtrl *ctrl, MapW47JActor *actor) {
    if (entity_motion_op_b890(ctrl, 1, ctrl->step_timer, 0xA, 1, 0.3f) != 0) {
        if (actor->model->bones[0].state_id == 2) {
            ctrl->move_speed += hover_knockback_speed_step;
            if (ctrl->move_speed > hover_knockback_max_speed) {
                ctrl->move_speed = hover_knockback_max_speed;
            }
        }
    }
    return hover_entity_apply_velocity(ctrl, ctrl->actor);
}
