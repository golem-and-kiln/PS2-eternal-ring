/* Script-driven entity handler setup and anchor checks (part 2: 0x0013B370 - 0x0013B3F0). */
#include "common.h"
#include "script/script_behav.h"
#include "math/vec_math.h"

extern void collision_w39_h_flyer_update(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);
extern void collision_w47_g_flyer_fall_step(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);

void script_behav_set_handlers_a(ScriptBehavCtrl *ctrl) {
    ctrl->on_update = collision_w39_h_flyer_update;
    ctrl->on_hit_a = script_behav_hit_return_a;
    ctrl->on_hit_b = script_behav_hit_return_a;
    ctrl->on_damage = script_behav_burst_run;
}

void script_behav_set_handlers_b(ScriptBehavCtrl *ctrl) {
    ctrl->on_update = collision_w39_h_flyer_update;
    ctrl->on_hit_a = script_behav_hit_return_b;
    ctrl->on_hit_b = script_behav_hit_return_b;
    ctrl->on_damage = collision_w47_g_flyer_fall_step;
}

void script_behav_set_anchor_range(ScriptBehavCtrl *ctrl, f32 *anchor_pos, f32 range_limit) {
    if (anchor_pos == NULL) {
        if (ctrl->anchor_pos == NULL) {
            ctrl->anchor_pos = ctrl->anchor_buf;
        }
    } else {
        ctrl->anchor_pos = anchor_pos;
    }
    ctrl->alt.range_limit = range_limit;
}

s32 script_behav_is_within_anchor(ScriptBehavCtrl *ctrl) {
    if (Vec_DistanceXZ(ctrl->actor->pos, ctrl->anchor_pos) <= ctrl->alt.range_limit) {
        return 1;
    }
    return 0;
}
