/* Parent collision flag synchronization helper (part 2: 0x0013F468 - 0x0013F4BF). */
#include "common.h"
#include "collision/collision_act_b.h"

extern s32 entity_act_d_has_parent_id(void *ctrl, s32 entity_id);

void collision_act_b_sync_parent_flag(CollisionActBCtrl *ctrl) {
    CollisionActBCtrl *parent;

    if (entity_act_d_has_parent_id(ctrl, 0x10) != 0) {
        parent = ctrl->parent;
        if (parent->parent_synced == 0) {
            parent->parent_synced = 1;
            ctrl->parent->flags_5a &= ~4;
        }
    }
}
