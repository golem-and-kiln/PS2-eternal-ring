/* Map beholder eye-rotation update helper. */
#include "common.h"
#include "map/map_behav.h"

extern void entity_act_c_step_ctrl(MapBehavCtrl *ctrl, MapBehavActor *actor);
extern void map_step_wrapped_deg_angle(f32 *angle_out, f32 *rate_in, f32 limit);

void map_beholder_update_eye(MapBehavCtrl *ctrl, MapBehavActor *actor) {
    map_step_wrapped_deg_angle(&actor->model->bones[1].rot[0], &ctrl->hover_vel_x, ctrl->hover_turn_limit);
    map_step_wrapped_deg_angle(&actor->model->bones[1].rot[2], &ctrl->hover_vel_y, ctrl->hover_turn_limit);
    entity_act_c_step_ctrl(ctrl, actor);
}
