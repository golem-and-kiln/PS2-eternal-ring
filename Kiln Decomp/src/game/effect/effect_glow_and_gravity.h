/* Glow sprite expansion/jitter, spherical velocity, and gravity fade effect handlers. */
#ifndef ER_EFFECT_EFFECT_GLOW_AND_GRAVITY_H
#define ER_EFFECT_EFFECT_GLOW_AND_GRAVITY_H

#include "common.h"
#include "effect/effect_fx.h"

void effect_rect_glow_init(EffectFx *effect);
void effect_rect_glow_update(EffectFx *effect);
void effect_square_glow_update(EffectFx *effect);
void effect_spherical_vel_init(EffectFx *effect);
void effect_gravity_fade_update(EffectFx *effect);
void effect_spherical_vel_oriented_init(EffectFx *effect);
void effect_oriented_gravity_fade_update(EffectFx *effect);
void effect_hold_color_fade_update(EffectFx *effect);

#endif
