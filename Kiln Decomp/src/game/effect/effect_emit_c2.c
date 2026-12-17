/* Beam effect initialization (0x001602A0 - 0x00160343). */
#include "common.h"
#include "effect/effect_emit_c.h"
#include <math.h>

void effect_emit_c_beam_init(EffectEmitCEffect *effect) {
    effect->timer = effect->duration;
    effect->vel[0] = (effect->speed * sinf(effect->rot[1])) * cosf(effect->rot[0]);
    effect->vel[1] = effect->speed * sinf(effect->rot[0]);
    effect->vel[2] = (effect->speed * cosf(effect->rot[1])) * cosf(effect->rot[0]);
    effect->active = 1;
    effect->flags |= 4;
    effect->color_step[0] = effect->color[3];
    effect->color[3] = 0.0f;
}
