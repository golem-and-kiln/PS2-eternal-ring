/* Entity anchor-relative position clamping helpers (0x0012BCE0 - 0x0012BF04). */
#include "common.h"
#include "entity/entity_w36_h.h"

s32 entity_w36_h_clamp_pos_xz_box(f32 *out_pos, EntityW36HCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    EntityW36HActor *actor;
    f32 limit;
    f32 delta;
    s32 clamped;
    s32 i;

    clamped = 0;
    clamped_pos[1] = target_pos[1];
    actor = ctrl->actor;
    for (i = 0; i < 3; i += 2) {
        limit = actor->roam_bounds[i];
        delta = target_pos[i] - ctrl->anchor_pos[i];
        if (limit != 0.0f) {
            if (limit < delta) {
                delta = limit;
                clamped = 1;
            }
            if (delta < -limit) {
                delta = -limit;
                clamped = 1;
            }
        }
        clamped_pos[i] = ctrl->anchor_pos[i] + delta;
    }
    if (out_pos != NULL) {
        Vector_Copy(out_pos, clamped_pos);
    }
    return clamped;
}

s32 entity_w36_h_clamp_pos_cylinder(f32 *out_pos, EntityW36HCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    EntityW36HActor *actor;
    s32 clamped;
    f32 clamped_y;
    f32 dist_xz;

    actor = ctrl->actor;
    clamped = 0;
    Vector_Copy(clamped_pos, target_pos);
    clamped_y = entity_w36_h_clamp_y(ctrl, target_pos[1]);
    clamped_pos[1] = clamped_y;
    if (clamped_y != target_pos[1]) {
        clamped = 1;
    }
    dist_xz = Vec_DistanceXZ(ctrl->anchor_pos, target_pos);
    if (actor->roam_bounds[3] < dist_xz) {
        clamped_pos[0] = ctrl->anchor_pos[0];
        clamped_pos[2] = ctrl->anchor_pos[2];
        clamped = 1;
        if (actor->roam_bounds[3] > 0.0f) {
            clamped_pos[0] += (target_pos[0] - clamped_pos[0]) * actor->roam_bounds[3] / dist_xz;
            clamped_pos[2] += (target_pos[2] - clamped_pos[2]) * actor->roam_bounds[3] / dist_xz;
        }
    }
    if (out_pos != NULL) {
        Vector_Copy(out_pos, clamped_pos);
    }
    return clamped;
}

f32 entity_w36_h_clamp_y(EntityW36HCtrl *ctrl, f32 target_y) {
    f32 min_y;
    f32 max_y;

    min_y = ctrl->anchor_pos[1];
    if (target_y < min_y) {
        target_y = min_y;
    } else {
        max_y = min_y + ctrl->actor->roam_bounds[1];
        if (max_y < target_y) {
            target_y = max_y;
        }
    }
    return target_y;
}
