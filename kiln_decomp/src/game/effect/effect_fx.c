/* Expanding sprite effect update (0x00161160 - 0x001611AB). */
#include "common.h"
#include "effect/effect_fx.h"

void effect_fx_sprite_expand_update(EffectFx *effect) {
    s32 size;

    size = (s32)(effect->scale[0] * 128.0f);
    effect->rot[0] = effect->pos[0] + (f32)(size * 16);
    effect->rot[1] = effect->pos[1] + (f32)(size * 8);
}
