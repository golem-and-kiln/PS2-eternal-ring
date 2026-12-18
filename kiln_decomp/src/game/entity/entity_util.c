/* Entity bone target band helper (0x0012CF90 - 0x0012D138). */
#include "common.h"
#include "entity/entity_util.h"
#include "math/vu0.h"
#include <math.h>

extern f64 fabs(f64 value);
extern void entity_w31_a_bone_offset_to_local(f32 *out_vec, EntityUtilActor *actor, s32 bone_idx, f32 *in_vec);

s32 entity_get_bone_target_band(EntityUtilActor *actor, s32 bone_idx, EntityTargetRange *range) {
    f32 delta[4];
    f32 local_pos[4];
    f32 dist;
    s32 band;

    Vector_Subtract(delta, actor->ctrl->target_pos, actor->bones[bone_idx].mat[3]);
    entity_w31_a_bone_offset_to_local(local_pos, actor, bone_idx, delta);
    if (fabs((f64)local_pos[1]) > range->max_y) {
        return 4;
    }
    if (range->max_angle < PI) {
        if (fabs((f64)atan2f(local_pos[0], local_pos[2])) >= range->max_angle) {
            return 4;
        }
    }
    dist = sqrtf(local_pos[0] * local_pos[0] + local_pos[2] * local_pos[2]);
    for (band = 0; band < 4; band++) {
        if (dist <= range->thresholds[band]) {
            break;
        }
    }
    return band;
}
