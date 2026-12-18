/* Ring cast target ground position initialization and ground snap helpers. */
#include "common.h"
#include "ring/ring_cast_d.h"
#include <string.h>

s32 ring_cast_d_init_target_ground_pos(RingCastDSpell *spell) {
    f32 *spell_pos;

    if (spell->target_actor == NULL) {
        return -1;
    }
    spell_pos = spell->pos;
    Vector_Copy(spell_pos, spell->target_actor->actor->position);
    ring_cast_d_snap_pos_to_ground(spell_pos);
    spell->pos[1] -= 5120.0f;
    return 0;
}

void ring_cast_d_snap_pos_to_ground(f32 *pos) {
    f32 probe_pos[4];
    f32 ground_y;

    memset(probe_pos, 0, sizeof(probe_pos));
    probe_pos[3] = 1.0f;
    Vector_Copy(probe_pos, pos);
    probe_pos[1] -= 160.0f;
    if (effect_w29_b_check_floor(probe_pos, (s32 *)&ground_y) != 0) {
        pos[1] = player_eye_height_offset[0];
    } else {
        pos[1] = ground_y;
    }
}
