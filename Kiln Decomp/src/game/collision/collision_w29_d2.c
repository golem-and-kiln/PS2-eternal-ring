/* Boss entity sub-step 1 helper (0x0013D068 - 0x0013D087). */
#include "common.h"
#include "collision/collision_w29_d.h"

// match: caller passes s8 sub_mode to preserve callsite argument widening
extern void collision_w31_f_set_sub_mode(CollisionW29DCtrl *ctrl, s8 track_flag);

void collision_w29_d_sub_step_1(CollisionW29DCtrl *ctrl, CollisionW29DActor *actor) {
    s8 track;

    (void)actor;

    track = ctrl->track_flag;
    if (track != 1) {
        collision_w31_f_set_sub_mode(ctrl, track);
    }
}
