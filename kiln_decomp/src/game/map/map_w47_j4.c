/* Hover entity pitch easing helper (0x00144D78 - 0x00144DDF). */
#include "common.h"
#include "map/map_w47_j.h"

extern f32 atan2f(f32 y, f32 x);
extern f32 entity_act_h_ease_angle_toward(f32 *value, f32 target, f32 rate);
extern f32 entity_ctrl_dist_xz_to_target(void *ctrl);

void map_w47_j_hover_ease_pitch(MapW47JCtrl *ctrl, f32 target_y, f32 rate) {
    MapW47JActor *actor;
    f32 dist;

    actor = ctrl->actor;
    dist = entity_ctrl_dist_xz_to_target(ctrl);
    entity_act_h_ease_angle_toward(&ctrl->pitch, atan2f(target_y - actor->pos[1], dist), rate);
}
