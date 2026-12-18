/* Square glow effect initialization (0x00161568 - 0x0016167B). */
#include "common.h"
#include "effect/effect_fx.h"
#include "math/vu0.h"

void effect_fx_glow_b_init(EffectFx *effect) {
    f32 span;
    f32 offset;

    effect->active = 1;
    effect->timer = effect->variant;
    effect->flags |= 0x20;
    Vector_Copy(effect->rot, effect->pos);
    span = (f32)(effect->variant - effect->fade_start);
    offset = (f32)((s32)(effect->scale[0] * 128.0f) * 16);
    effect->scale[1] = (effect->scale[1] - effect->scale[0]) / span;
    effect->rot[1] = effect->pos[1] + offset;
    effect->rot[0] = effect->pos[0] + offset;
    effect->color_step[0] = (effect->color_step[0] - effect->color[0]) / span;
    effect->color_step[1] = (effect->color_step[1] - effect->color[1]) / span;
    effect->color_step[2] = (effect->color_step[2] - effect->color[2]) / span;
    if (effect->base_x != 0) {
        effect->base_x = (s32)effect->pos[0];
    }
}
