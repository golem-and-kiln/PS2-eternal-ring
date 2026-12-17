/* Stalker update dispatch and chase callback accessor (0x00142718 - 0x00142788). */
#include "common.h"
#include "map/map_w31_j.h"

extern void entity_act_c_step_ctrl(void *ctrl, void *target);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void map_stalker_chase_step(MapW31JStalkerCtrl *ctrl, MapW31JStalkerActor *actor);

void map_w31_j_stalker_update(MapW31JStalkerCtrl *ctrl, MapW31JStalkerActor *actor) {
    entity_act_c_step_ctrl(ctrl, actor);
    if (entity_w31_d_get_step_handler(ctrl) != ctrl->on_death) {
        map_w31_j_stalker_update_orb(ctrl, actor);
    }
}

void map_w31_j_stalker_nop(void) {
}

void *map_w31_j_stalker_get_chase_fn(void) {
    return map_stalker_chase_step;
}
