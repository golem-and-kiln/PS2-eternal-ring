/* Hit callback resetting status flags and health (0x00134718 - 0x00134730). */
#include "common.h"
#include "entity/entity_w46_b.h"

void entity_w46_b_on_hit_reset_hp(EntityW46BCtrl *ctrl, EntityW46BActor *actor) {
    ctrl->status_flags = 0;
    ctrl->health = actor->data->init_hp;
    entity_act_e_dispatch_actor_action(ctrl);
}
