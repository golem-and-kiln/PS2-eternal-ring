/* Spell projectile initialization (0x0018A488 - 0x0018A4D7). */
#include "common.h"
#include "effect/effect_w40_j.h"

void effect_w40_j_spell_init(EffectW40JSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xD2;
    spell->max_timer = 0xD2;
    spell->sub_timer = 0;
    spell->active_flag = 1;
}
