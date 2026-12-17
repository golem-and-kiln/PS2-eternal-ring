/* Spell ground-plane reset helper (0x0017FAC8 - 0x0017FAEF). */
#include "common.h"
#include "effect/effect_w45_a.h"

void effect_w45_a_reset_spell_ground(EffectW45ASpell *spell) {
    f32 zero = 0.0f;

    spell->active_flag = 0;
    spell->pos[1] = -256.0f;
    spell->timer = 1;
    spell->pos[2] = zero;
    spell->pos[0] = zero;
}
