/* Burst particle spell effect initializer (0x0018BB80 - 0x0018BB9B). */
#include "common.h"
#include "effect/effect_w36_a.h"

void effect_w36_a_burst_init(EffectW36ASpell *spell) {
    spell->state = effect_particle_params.param_08;
    spell->timer = 1;
    spell->active_flag = 0;
}
