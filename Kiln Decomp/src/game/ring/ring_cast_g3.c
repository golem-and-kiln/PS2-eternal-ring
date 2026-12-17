/* Ring cast spell C init (0x001AEC58 - 0x001AEC6C). */
#include "common.h"
#include "ring/ring_cast_g.h"

void ring_cast_g_spell_c_init(RingCastGSpell *spell) {
    spell->timer = 0x78;
    spell->active_flag = 1;
    effect_w46_e_bind_spell_target(spell);
}
