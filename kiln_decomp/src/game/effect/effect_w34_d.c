/* Spell B lifecycle initialization and state dispatch helpers (0x0017E578 - 0x0017E60F). */
#include "common.h"
#include "effect/effect_w34_d.h"

void effect_w34_d_spell_b_init(EffectW34DSpell *spell) {
    s32 timer;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    timer = 0xA;
    spell->active_flag = 1;
    spell->timer = timer;
    spell->state = 0;
    spell->sub_timer = 0;
}

void effect_w34_d_spell_b_update(EffectW34DSpell *spell) {
    effect_w33_c_find_spell_target(spell);
    effect_ember_storm_state_funcs[spell->state](spell);
}
