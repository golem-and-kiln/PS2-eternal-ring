/* Beam spell initialization (0x00185D60 - 0x00185DAF). */
#include "common.h"
#include "effect/effect_w35_c.h"

void effect_w35_c_beam_init(EffectW35CSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->timer = 0x190;
    spell->sub_timer = 0;
    spell->max_timer = 0x190;
    spell->active_flag = 1;
}
