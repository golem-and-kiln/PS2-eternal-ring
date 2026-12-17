/* Script-driven entity hit and burst handlers (part 1: 0x0013B218 - 0x0013B268). */
#include "common.h"
#include "script/script_behav.h"

extern s32 effect_push_step_primary(ScriptBehavCtrl *ctrl, s32 anim_base);
extern s32 effect_burst_run(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor);

extern s32 entity_w31_d_queue_step_handler(ScriptBehavCtrl *ctrl, void *handler);
extern void model_flyer_orbit_step(void *ctrl, void *target);
extern void collision_flyer_leap_attack(void *ctrl, void *actor);

void script_behav_hit_return_a(ScriptBehavCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, collision_flyer_leap_attack);
    }
}

void script_behav_burst_run(ScriptBehavCtrl *ctrl, ScriptBehavActor *actor) {
    effect_burst_run(ctrl, actor);
}

void script_behav_hit_return_b(ScriptBehavCtrl *ctrl) {
    if (effect_push_step_primary(ctrl, 0x11) != 0) {
        entity_w31_d_queue_step_handler(ctrl, model_flyer_orbit_step);
    }
}
