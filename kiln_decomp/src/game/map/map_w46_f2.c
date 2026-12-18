/* Map W46 F flyer swoop arc velocity calculation (0x00146DF8 - 0x00146EEB). */
#include "common.h"
#include <math.h>
#include "map/map_w46_f.h"

extern s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity);

void map_w46_f_calc_swoop_arc(MapW46FCtrl *ctrl) {
    f32 goal[4];
    f32 init_vel_y;
    f32 flight_frames;
    MapW46FActor *actor;

    goal[0] = ctrl->target_pos[0] + (map_swoop_target_lead_dist * cosf(HALF_PI - ctrl->target_rot[1]));
    goal[1] = ctrl->target_pos[1];
    goal[2] = ctrl->target_pos[2] + (map_swoop_target_lead_dist * sinf(HALF_PI - ctrl->target_rot[1]));
    init_vel_y = -map_swoop_arc_init_speed_y;
    ctrl->gravity = map_flyer_swoop_gravity;
    ctrl->vel[1] = init_vel_y;
    flight_frames = (f32)entity_w48_a_calc_jump_frames(ctrl->actor->pos[1], ctrl->jump_height, init_vel_y, map_flyer_swoop_gravity);
    actor = ctrl->actor;
    ctrl->vel[0] = (goal[0] - actor->pos[0]) / flight_frames;
    ctrl->vel[2] = (goal[2] - actor->pos[2]) / flight_frames;
}
