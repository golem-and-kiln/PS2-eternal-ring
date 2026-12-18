/* Entity XZ radial clamping helper (0x0012BF08 - 0x0012C01C). */
#include "common.h"
#include "entity/entity_w47_d.h"

s32 entity_w47_d_clamp_pos_radius(f32 *out_pos, EntityW47DCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    EntityW47DActor *actor;
    s32 clamped;
    f32 dist_xz;

    actor = ctrl->actor;
    clamped = 0;
    Vector_Copy(clamped_pos, target_pos);
    if (actor->roam_bounds[3] != 0.0f) {
        dist_xz = Vec_DistanceXZ(ctrl->anchor_pos, target_pos);
        if (actor->roam_bounds[3] < dist_xz) {
            clamped_pos[0] = ctrl->anchor_pos[0];
            clamped_pos[2] = ctrl->anchor_pos[2];
            if (actor->roam_bounds[3] > 0.0f) {
                clamped_pos[0] += (target_pos[0] - clamped_pos[0]) * actor->roam_bounds[3] / dist_xz;
                clamped_pos[2] += (target_pos[2] - clamped_pos[2]) * actor->roam_bounds[3] / dist_xz;
            }
            clamped = 1;
        }
    }
    if (out_pos != NULL) {
        Vector_Copy(out_pos, clamped_pos);
    }
    return clamped;
}
