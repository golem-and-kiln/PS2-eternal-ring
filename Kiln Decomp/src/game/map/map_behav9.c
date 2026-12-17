/* Map lurker cleanup, hit, extra, and death callbacks. */
#include "common.h"
#include "map/map_behav.h"

extern s32 effect_burst_run(MapBehavCtrl *ctrl, void *target);
extern s32 effect_push_and_step_motion(MapBehavCtrl *ctrl, s32 anim_base, s32 part_mask);

extern void entity_act_c_step_ctrl_masked(MapBehavCtrl *ctrl, s32 slot);
extern s32 entity_w31_d_queue_step_handler(MapBehavCtrl *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(MapBehavCtrl *ctrl);

void map_lurker_cleanup(MapBehavCtrl *ctrl) {
    entity_act_c_step_ctrl_masked(ctrl, 1);
    entity_act_c_step_ctrl_masked(ctrl, 2);
}

void map_lurker_on_hit(MapBehavCtrl *ctrl) {
    if (effect_push_and_step_motion(ctrl, 3, 3) != 0) {
        entity_w31_d_queue_step_handler(ctrl, map_lurker_action_step);
    }
}

void map_lurker_on_extra(MapBehavCtrl *ctrl) {
    if (entity_w31_d_get_step_handler(ctrl) == map_lurker_action_idle) {
        entity_w31_d_queue_step_handler(ctrl, map_lurker_action_alert);
    }
}

void map_lurker_on_die(MapBehavCtrl *ctrl, void *target) {
    effect_burst_run(ctrl, target);
}
