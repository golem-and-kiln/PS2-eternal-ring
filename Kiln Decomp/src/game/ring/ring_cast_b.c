/* Ring spell cast charge ring effect helper. */
#include "common.h"
#include "ring/ring_cast_b.h"

void ring_cast_b_emit_charge_ring(RingCastBSpell *spell) {
    RingCastBVec4 scale;
    RingCastBVec4 color;
    u32 timer;
    f32 factor;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    timer = spell->timer;
    factor = 1.0f;
    if (timer < 0x3CU) {
        factor = (f32)timer / 60.0f;
    }
    Vector_Scale(scale.vec, scale.vec, factor);
    effect_spawn_particle(0xC, 9, spell->pos, spell->rot, scale.vec, color.vec);
}
