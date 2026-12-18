/* Entity ballistic jump frame counter helper (0x0012DA18 - 0x0012DA68). */
#include "common.h"
#include "entity/entity_w48_a.h"

s32 entity_w48_a_calc_jump_frames(f32 start_y, f32 target_y, f32 vel_y, f32 gravity) {
    s32 frames;

    for (frames = 1; frames < 10000; frames++) {
        start_y += vel_y;
        vel_y += gravity;
        if (vel_y < 0.0f) {
            continue;
        }
        if (start_y >= target_y) {
            break;
        }
    }
    return frames;
}
