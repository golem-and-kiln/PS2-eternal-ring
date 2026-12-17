/* Sentinel beacon idle and proximity detection callbacks (0x00144F10 - 0x00144F8F). */
#include "common.h"
#include "collision/collision_ai.h"
#include "math/vec_math.h"

extern void *entity_w31_d_get_step_handler(void *ctrl);

void sentinel_beacon_idle(void) {
}

void sentinel_beacon_update(SentinelBeaconCtrl *ctrl, HoverActor *actor) {
    if ((ctrl->linked->active == 0) && (entity_w31_d_get_step_handler(ctrl) != ctrl->on_death)) {
        if (Vec_DistanceXZ(ctrl->spawn_pos, ctrl->target_pos) <= actor->engage_range) {
            ctrl->linked->active = 1;
        }
    }
}
