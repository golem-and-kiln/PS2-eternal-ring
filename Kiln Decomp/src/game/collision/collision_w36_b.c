/* Target engagement check for flying collision-action entities (0x0013DEE8 - 0x0013DF8F). */
#include "common.h"
#include "collision/collision_w36_b.h"

extern f32 Vec_DistanceXZ(f32 *pos_a, f32 *pos_b);
extern s32 collision_act_a_has_active_track(CollisionW36BCtrl *ctrl);
extern s32 entity_ctrl_get_target_band(void *ctrl);
// match: caller passes 0 (NULL) as s32 for optional f32 * out-vector
extern s32 entity_w47_d_clamp_pos_radius(s32 flags, void *ctrl, f32 *pos);
extern s8 map_zone_c_get_parent_track_target(CollisionW36BCtrl *ctrl);

s32 collision_w36_b_should_engage_target(CollisionW36BCtrl *ctrl) {
    if (entity_w47_d_clamp_pos_radius(0, ctrl, ctrl->target_pos) != 0) {
        return 0;
    }
    if (collision_act_a_has_active_track(ctrl->parent) != 0) {
        return 1;
    }
    if (ctrl->patrol_mode == 0) {
        if (map_zone_c_get_parent_track_target(ctrl) != 0) {
            return 1;
        }
    } else if (Vec_DistanceXZ(ctrl->spawn_pos, ctrl->target_pos) <= ctrl->actor->range_dist) {
        if (entity_ctrl_get_target_band(ctrl) != 4) {
            return 1;
        }
    }
    return 0;
}
