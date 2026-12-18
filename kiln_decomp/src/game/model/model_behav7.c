/* Model sentinel wing flap animation step helper. */
#include "common.h"
#include "model/model_behav.h"

// match: retail caller passes f32 speed arg ignored by entity_motion_op_b890
extern s32 entity_motion_op_b890(ModelBehavCtrl *ctrl, s32 anim_id, s32 timer, s16 blend, s32 flags, f32 speed);

s32 model_behav_step_wing_flap(ModelBehavCtrl *ctrl) {
    s32 done = entity_motion_op_b890(ctrl, (ctrl->turn_side != 0) ? 8 : 9,
                                     ctrl->step_timer, 0x3C, 0, 0.05f);

    if (done != 0) {
        ctrl->actor->actor_flags &= ~1;
    }
    return done;
}
