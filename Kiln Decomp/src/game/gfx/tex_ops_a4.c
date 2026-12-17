/* Hermite spline vector blending and animation slot selection helpers. */
#include "common.h"
#include "gfx/tex_ops_a.h"
#include <stdint.h>

void tex_ops_a_hermite_blend(void *dst, void *vector0, void *vector1, void *vector2, void *vector3, f32 blend_t) {
    f32 weights[4];
    f32 t_sq;
    f32 t_cube;
    f32 t_sq3;

    t_sq = blend_t * blend_t;
    t_cube = t_sq * blend_t;
    t_sq3 = t_sq * 3.0f;
    weights[0] = ((2.0f * t_cube) - t_sq3) + 1.0f;
    weights[1] = (t_cube * -2.0f) + t_sq3;
    weights[2] = (t_cube - (2.0f * t_sq)) + blend_t;
    weights[3] = t_cube - t_sq;
    Vector_WeightedSum4(dst, vector0, vector1, vector2, vector3, weights);
}

void tex_ops_a_select_anim_slot(s32 entity, s32 slot) {
    TexOpsAModelInstance *model = (TexOpsAModelInstance *)(uintptr_t)entity;
    s32 *reset_ptr;
    s32 count;

    model->anim->active_slot = (u8)slot;
    model->anim->frame_timer = 0;
    count = model->part_count;
    if (count != 0) {
        reset_ptr = &model->part_nodes->reset_flag;
        do {
            *reset_ptr = 0;
            count--;
            reset_ptr += sizeof(TexOpsAPartNode) / sizeof(s32);
        } while (count != 0);
    }
}
