/* Ring cast target and position ground-snapping helpers (0x001A4DC0 - 0x001A4EA0). */
#include "common.h"
#include "ring/ring_cast_c.h"
#include <string.h>

s32 ring_cast_c_snap_target_to_ground(RingCastCSpell *spell) {
    ActiveActorSlot *target_actor;
    f32 *spell_pos;

    target_actor = spell->target_actor;
    if (target_actor == NULL) {
        return -1;
    }
    spell_pos = spell->pos;
    Vector_Copy(spell_pos, target_actor->actor->position);
    return (ring_cast_c_snap_pos_to_ground(spell_pos) == 0) ? 0 : -1;
}

s32 ring_cast_c_snap_pos_to_ground(f32 *pos) {
    f32 probe[4];
    f32 hit_y;

    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    Vector_Copy(probe, pos);
    probe[1] -= 50.0f;
    if (effect_w29_b_check_floor(probe, &hit_y) != 0) {
        return -1;
    }
    pos[1] = hit_y - 2.0f;
    return 0;
}
