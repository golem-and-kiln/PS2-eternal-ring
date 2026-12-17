/* Hover entity trail FX release helper (0x00144E48 - 0x00144E67). */
#include "common.h"
#include "collision/collision_ai.h"

void hover_entity_release_trail_fx(HoverEntityCtrl *ctrl) {
    BoneFxHandle *trail;

    trail = ctrl->trail_fx;
    if (trail != NULL) {
        ctrl->trail_fx = NULL;
        trail->remove_flag = 1;
    }
}
