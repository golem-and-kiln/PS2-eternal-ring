/* Pillar spell initialization (0x001898F0 - 0x00189943). */
#include "common.h"
#include "effect/effect_w49_g.h"

void effect_w49_g_pillar_init(EffectW49GSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0xA;
    spell->max_timer = 0x168;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->extra_a = 0;
    spell->extra_b = 0;
    spell->active_flag = 1;
}
