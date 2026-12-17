/* Ring cast target offset and ground-snap helpers (part 3: 0x001A3EC0 - 0x001A3FC4). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include <string.h>

s32 ring_cast_h_init_target_pos_b(RingCastHSpell *spell) {
    RingCastHTargetSlot *target;

    target = spell->target_actor;
    if (target == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target->actor->position);
    spell->pos[1] -= target->actor->scale_alt * 0.5f;
    return 0;
}

void ring_cast_h_snap_pos_to_ground_b(f32 *pos) {
    f32 probe[4];
    f32 hit_y;

    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    Vector_Copy(probe, pos);
    probe[1] -= 50.0f;
    if (effect_w29_b_check_floor(probe, &hit_y) != 0) {
        pos[1] = player_eye_height_offset[0] - 2.0f;
    } else {
        pos[1] = hit_y - 2.0f;
    }
}
