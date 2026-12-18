/* Spell vertical drop state setter A (0x00184E38 - 0x00184E67). */
#include "common.h"
#include "effect/effect_w45_a.h"

void effect_w45_a_drop_spell_a(EffectW45ASpell *spell) {
    spell->timer = 0x28;
    spell->move_speed = 1.0f;
    spell->active_flag = 0;
    spell->pos[1] -= 5.0f;
}
