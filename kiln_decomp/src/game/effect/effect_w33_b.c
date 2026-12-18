/* Spell 5 initialization (0x0017FCA8 - 0x0017FCE7). */
#include "common.h"
#include "effect/effect_w33_b.h"

void effect_w33_b_spell_5_init(EffectW33BSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 0;
    spell->timer = 0x32;
}
