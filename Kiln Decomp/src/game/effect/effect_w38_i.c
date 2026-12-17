/* Spell initialization helper (0x001882B8 - 0x00188303). */
#include "common.h"
#include "effect/effect_w38_i.h"

void effect_w38_i_spell_init(EffectW38ISpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0xA;
    spell->max_timer = 0xA;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
}
