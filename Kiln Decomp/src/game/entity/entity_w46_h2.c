/* Entity position clamp and check wrapper (0x0012FB90). */
#include <stdint.h>
#include "common.h"
#include "entity/entity_w46_h.h"

s32 entity_w46_h_clamp_and_check_pos(f32 *out_pos, EntityW46HCtrl *ctrl, f32 *target_pos) {
    f32 clamped_pos[4];
    s32 clamped;

    clamped = entity_w36_h_clamp_pos_xz_box(clamped_pos, ctrl, target_pos);
    return clamped | entity_w47_d_clamp_pos_radius((s32)(uintptr_t)out_pos, ctrl, clamped_pos);
}
