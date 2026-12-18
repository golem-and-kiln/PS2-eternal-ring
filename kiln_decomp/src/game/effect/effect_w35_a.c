/* Cross-burst spell initializer (0x0018D9C8 - 0x0018DA13). */
#include "common.h"
#include "effect/effect_w35_a.h"

void effect_w35_a_spell_init(EffectW35ASpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0x82;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0x82;
    spell->active_flag = 0;
}
