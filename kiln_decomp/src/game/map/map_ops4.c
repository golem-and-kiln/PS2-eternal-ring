/* Map guardian approach action helper. */
#include "map/map_ops.h"

extern s32 entity_ctrl_get_target_band(MapEntityCtrl *ctrl);
extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void map_w49_e_guardian_combo(MapEntityCtrl *ctrl, MapEntityActor *actor);
extern void map_w44_a_reset_action(MapEntityCtrl *ctrl);
extern void map_w44_a_reset_timers(MapEntityCtrl *ctrl);
// match: caller passes unused s32 arg 1 preserved in retail callsite
extern s32 map_w44_a_guardian_chase_step(MapEntityCtrl *ctrl, MapEntityActor *actor, s32 param);

void map_guardian_action_approach(MapEntityCtrl *ctrl, MapEntityActor *actor) {
    switch (ctrl->step_state) {
    case 0:
        map_w44_a_reset_action(ctrl);
        map_w44_a_reset_timers(ctrl);
        ctrl->step_state += 1;
        /* fallthrough */
    case 1:
        if (map_w44_a_guardian_chase_step(ctrl, actor, 1) != 0) {
            switch (entity_ctrl_get_target_band(ctrl)) {
            case 0:
                entity_w31_d_queue_step_handler(ctrl, map_w49_e_guardian_combo);
                break;
            case 1:
                entity_w31_d_queue_step_handler(ctrl, map_w49_e_guardian_combo);
                break;
            }
        }
        break;
    }
}
