/* Ring W34 G spell update dispatcher (0x001AC988 - 0x001AC9CB). */
#include "common.h"
#include "ring/ring_w34_g.h"

void ring_w34_g_update_spell(RingW34GSpell *spell) {
    effect_w33_c_find_spell_target(spell);
    ring_spark_spell_state_funcs[spell->state](spell);
}
