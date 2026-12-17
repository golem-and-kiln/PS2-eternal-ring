/* Entity screen-space projection bounds check (0x0012C098 - 0x0012C127). */
#include "common.h"
#include "entity/entity_w47_d.h"

s32 entity_w47_d_project_check_bounds(f32 *world_pos, s32 half_w, s32 half_h) {
    s32 screen_pos[4];

    Vu0_SetModelMatrix(world_pos, screen_pos);
    if (screen_pos[2] < 0) {
        return 0;
    }
    screen_pos[0] = (screen_pos[0] >> 4) - 0x800;
    if (screen_pos[0] < -half_w) {
        return 0;
    }
    if (half_w < screen_pos[0]) {
        return 0;
    }
    screen_pos[1] = (screen_pos[1] >> 4) - 0x800;
    if (screen_pos[1] < -half_h) {
        return 0;
    }
    return screen_pos[1] <= half_h;
}
