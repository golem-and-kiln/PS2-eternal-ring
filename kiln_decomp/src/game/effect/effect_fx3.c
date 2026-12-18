/* Effect velocity-to-rotation orientation helper (0x00161E00 - 0x00161EA3). */
#include "common.h"
#include "effect/effect_fx.h"
#include <math.h>

void effect_fx_orient_from_vel(EffectFx *effect) {
    f32 xz_speed;
    f32 pitch;

    xz_speed = sqrtf((effect->vel[0] * effect->vel[0]) + (effect->vel[2] * effect->vel[2]));
    effect->rot[1] = atan2f(effect->vel[0], effect->vel[2]);
    pitch = atan2f(-effect->vel[1], xz_speed);
    effect->rot[0] = pitch;
    if ((effect->sub.flags & 0x100) == 0) {
        effect->rot[0] = pitch + HALF_PI;
    }
}
