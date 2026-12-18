/* Ring floor-snapped spell init helper (0x001AFB30 - 0x001AFBDC). */
#include "common.h"
#include "ring/ring_w33_a.h"
#include <string.h>

void ring_w33_a_init_floor_spell(RingW33ASpell *spell) {
    f32 probe_pos[4];
    f32 floor_y;

    memset(probe_pos, 0, sizeof(probe_pos));
    probe_pos[3] = 1.0f;
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    Vector_Copy(probe_pos, spell->pos);
    probe_pos[1] -= 96.0f;
    if (effect_w29_b_check_floor(probe_pos, &floor_y) != 0) {
        spell->active = 0;
    }
    spell->timer = 0x190;
    spell->active_flag = 1;
    spell->pos[1] = floor_y;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0x190;
}
