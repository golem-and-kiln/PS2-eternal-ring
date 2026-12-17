/* Ring cast surface height probe helper (part 1: 0x0019D5C0 - 0x0019D61C). */
#include "common.h"
#include "ring/ring_cast_f.h"

s32 ring_cast_f_probe_max_height(void *probe_pos, f32 *out_max) {
    f32 pair[2];

    if (effect_w29_b_get_target_bounds(probe_pos, &pair[0], &pair[1], 0.05f) != 0) {
        return 1;
    }
    *out_max = (pair[1] < pair[0]) ? pair[0] : pair[1];
    return 0;
}
