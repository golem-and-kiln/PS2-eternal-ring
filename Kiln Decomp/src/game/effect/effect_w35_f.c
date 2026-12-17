/* Burst spell initialization helper (0x001808A0 - 0x001808E7). */
#include "common.h"
#include "effect/effect_w35_f.h"

void effect_w35_f_burst_spell_init(EffectW35FSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0xC8;
    spell->sub_timer = 0x20;
    spell->max_timer = 0;
    spell->active_flag = 0;
}
