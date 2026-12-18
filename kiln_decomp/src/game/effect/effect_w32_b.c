/* Pillar spell effect initialization and state dispatcher (0x0018BE70 - 0x0018BEBF). */
#include "common.h"
#include "effect/effect_w32_b.h"

void effect_w32_b_pillar_init(EffectW32BSpell *spell) {
    spell->timer = 0xF0;
    spell->state = 0;
    spell->active_flag = 0;
}

void effect_w32_b_pillar_update(EffectW32BSpell *spell) {
    effect_pillar_state_funcs[spell->state](spell);
}
