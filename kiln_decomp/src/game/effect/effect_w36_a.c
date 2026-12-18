/* Ground trail particle spell effect initializer (0x0018B8A8 - 0x0018B8E3). */
#include "common.h"
#include "effect/effect_w36_a.h"

void effect_w36_a_trail_init(EffectW36ASpell *spell) {
    spell->max_timer = effect_particle_params.life;
    spell->sub_timer = effect_particle_params.fade;
    spell->state = effect_particle_params.param_08;
    spell->spread = effect_particle_extra.param_00;
    spell->timer = 1;
    spell->active_flag = 0;
}
