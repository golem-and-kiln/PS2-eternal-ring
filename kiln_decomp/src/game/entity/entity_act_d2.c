/* Entity hierarchy first-child lookup helper (0x001318A0 - 0x001318D4). */
#include "common.h"
#include "entity/entity_act_d.h"

EntityActDCtrl *entity_act_d_find_first_child(EntityActDCtrl *parent, EntityActDCtrl *ctrls, s32 count) {
    s32 i;

    for (i = 0; i < count; i++) {
        if (ctrls[i].parent == parent) {
            return &ctrls[i];
        }
    }
    return NULL;
}
