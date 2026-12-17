/* Entity height limit check and ID helpers (0x001313F0 - 0x00131448). */
#include "common.h"
#include "entity/entity_w41_b.h"

s32 entity_w41_b_is_at_or_above_max_height(EntityW41BCtrl *ctrl) {
    return ctrl->max_height <= ctrl->actor->pos[1];
}

u16 entity_w41_b_get_entity_id(EntityW41BCtrl *ctrl) {
    return (ctrl != NULL) ? ctrl->entity_id : 0;
}

s32 entity_w41_b_has_entity_id(EntityW41BCtrl *ctrl, s32 target_id) {
    u16 entity_id;

    if (ctrl == NULL) {
        entity_id = 0;
    } else {
        entity_id = ctrl->entity_id;
    }
    return entity_id == target_id;
}
