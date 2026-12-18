/* Effect beam hit trigger callbacks. */
#include "effect/effect_ops.h"

s32 effect_beam_on_trigger_a(EffectController *ctrl) {
    effect_beam_start_attack(ctrl);
    return 1;
}

s32 effect_beam_on_trigger_b(EffectController *ctrl) {
    effect_beam_start_attack(ctrl);
    return 1;
}
