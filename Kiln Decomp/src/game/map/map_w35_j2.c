/* Map W35 J sight check and reaction state checks (0x00145E08 - 0x00145EF3). */
#include "common.h"
#include "map/map_w35_j.h"

extern void entity_world_to_actor_local_neg_xz(f32 *out, MapW35JActor *actor, f32 *pos);
extern void entity_w45_e_dir_to_angles(f32 *out_angles, f32 *vec);

void map_w35_j_check_target_in_sight(MapW35JCtrl *ctrl, MapW35JHit *hit) {
    f32 local_pos[4];
    f32 aim_angles[4];

    if (hit->owner == ctrl) {
        return;
    }
    entity_world_to_actor_local_neg_xz(local_pos, ctrl->actor, hit->hit_pos);
    if (local_pos[2] < 0.0f) {
        return;
    }
    if ((local_pos[1] > 80.0f) || (local_pos[1] < -150.0f)) {
        return;
    }
    entity_w45_e_dir_to_angles(aim_angles, local_pos);
    ctrl->track_target = 1;
}

s32 map_w35_j_can_react_a(MapW35JCtrl *ctrl) {
    return map_w35_j_is_idle_anim(ctrl);
}

s32 map_w35_j_can_react_b(MapW35JCtrl *ctrl) {
    return map_w35_j_is_idle_anim(ctrl);
}

s32 map_w35_j_is_idle_anim(MapW35JCtrl *ctrl) {
    return ctrl->anim_mode == 0;
}
