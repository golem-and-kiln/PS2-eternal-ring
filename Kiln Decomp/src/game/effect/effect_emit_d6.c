/* Delay emitter initializer (0x00184328 - 0x00184337). */
#include "common.h"
#include "effect/effect_emit_d.h"

void effect_emit_d_delay_init(EffectEmitDSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 0x1E;
}
