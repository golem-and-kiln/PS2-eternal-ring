/* Spell 0 initialization and per-frame state dispatch. */
#include "common.h"
#include "effect/effect_w29_b.h"

void effect_w29_b_spell_0_init(EffectW29BSpell *spell) {
    s32 timer;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    timer = 0xA;
    spell->active_flag = 1;
    spell->timer = timer;
    spell->state = 0;
    spell->sub_timer = 0;
}

void effect_w29_b_spell_0_update(EffectW29BSpell *spell) {
    effect_w33_c_find_spell_target();
    effect_gust_ember_spell_funcs[spell->state](spell);
}
