/* Map beholder hover parameter setter. */
#include "common.h"
#include "map/map_behav.h"

void map_beholder_set_hover_params(MapBehavCtrl *ctrl, f32 accel_x, f32 lift, f32 accel_y, f32 turn_limit) {
    ctrl->hover_accel_x = accel_x;
    ctrl->hover_lift = lift;
    ctrl->hover_accel_y = accel_y;
    ctrl->hover_turn_limit = turn_limit;
}
