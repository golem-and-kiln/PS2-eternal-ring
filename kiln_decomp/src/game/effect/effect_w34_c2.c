/* Cluster spell initialization (0x00184820 - 0x0018482F). */
#include "common.h"
#include "effect/effect_w34_c.h"

void effect_w34_c_cluster_spell_init(EffectW34CSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 0x14;
}
