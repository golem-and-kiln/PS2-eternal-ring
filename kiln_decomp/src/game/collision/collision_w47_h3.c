/* Multi-part enemy child state check helper (0x0013E838 - 0x0013E8C7). */
#include "common.h"
#include "collision/collision_w47_h.h"

extern s32 entity_w41_b_has_entity_id(void *ctrl, s32 entity_id);

s32 collision_w47_h_all_parts_clear(CollisionW47HCtrl *ctrl) {
    CollisionW47HCtrl *node;

    node = ctrl->parent;
    if (entity_w41_b_has_entity_id(node, 0x11) == 0) {
        return 0;
    }
    node = node->child;
    while (node->sibling != NULL) {
        if (entity_w41_b_has_entity_id(node, 0xF) != 0) {
            if ((node->flags_5a & 0x80) == 0) {
                return 0;
            }
            if (node->part_state != 0) {
                return 0;
            }
        }
        node = node->sibling;
    }
    return 1;
}
