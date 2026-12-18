/* Entity ID synchronization callback (0x001329F0 - 0x00132A04). */
#include "common.h"
#include "entity/entity_act_e.h"

void entity_act_e_sync_entity_id(EntityActECtrl *ctrl, EntityActEActor *actor) {
    ctrl->entity_id = actor->data->motion_id;
    entity_act_e_dispatch_actor_action(ctrl);
}
