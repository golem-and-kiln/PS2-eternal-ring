/* Ring spell cast target position sync and ground snap helpers. */
#include "common.h"
#include "ring/ring_cast_b.h"
#include <string.h>

s32 ring_cast_b_sync_target_pos(RingCastBSpell *spell) {
    ActiveActorSlot *target_actor;

    target_actor = spell->target_actor;
    if (target_actor == NULL) {
        return -1;
    }
    Vector_Copy(spell->pos, target_actor->actor->position);
    return 0;
}

void ring_cast_b_snap_pos_to_ground(f32 *pos) {
    f32 probe[4];
    f32 ground_y;

    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    Vector_Copy(probe, pos);
    probe[1] -= 50.0f;
    if (effect_w29_b_check_floor(probe, (s32 *)&ground_y) != 0) {
        pos[1] = player_eye_height_offset[0] - 2.0f;
    } else {
        pos[1] = ground_y - 2.0f;
    }
}
