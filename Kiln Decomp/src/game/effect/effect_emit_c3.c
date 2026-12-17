/* Glow effect initialization (0x001610B0 - 0x0016115B). */
#include "common.h"
#include "effect/effect_emit_c.h"

void effect_emit_c_glow_init(EffectEmitCEffect *effect) {
    f32 clamped;
    s32 size;

    effect->timer = effect->variant;
    effect->flags |= 0x20;
    if (effect->scale[0] < 0.0f) {
        clamped = 0.0f;
    } else {
        clamped = effect->scale[0];
    }
    effect->scale[0] = clamped;
    effect->active = 1;
    Vector_Copy(effect->rot, effect->pos);
    size = (s32)(effect->scale[0] * 128.0f);
    effect->rot[0] = effect->pos[0] + (f32)(size * 16);
    effect->rot[1] = effect->pos[1] + (f32)(size * 8);
}
