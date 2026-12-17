/* Lifetime-based vector decay scaling helper (0x0017CC98 - 0x0017CD0F). */
#include "common.h"
#include "effect/effect_w46_e.h"

void effect_w46_e_scale_vectors_by_life(EffectW46ELifeSource *source, f32 *vec_a, f32 *vec_b, f32 current_time) {
    f32 max_life;
    f32 ratio;

    max_life = 500.0f;
    current_time -= source->start_time;
    current_time = max_life - current_time;
    if (!(current_time > 0.0f)) {
        current_time = 0.0f;
    }
    ratio = current_time / max_life;
    Vector_Scale(vec_a, vec_a, ratio);
    Vector_Scale(vec_b, vec_b, ratio);
}
