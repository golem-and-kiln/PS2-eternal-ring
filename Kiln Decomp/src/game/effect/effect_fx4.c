/* Arc lightning effect update (0x001621E0 - 0x0016249B). */
#include "common.h"
#include "effect/effect_fx.h"
#include "math/vu0.h"
#include <stdlib.h>
#include <string.h>

void effect_fx_arc_update(EffectFx *effect) {
    f32 pos[4];
    f32 rot[4];
    f32 scale[4];
    u32 timer;
    f32 intensity;
    s32 pitch_idx;
    s32 yaw_idx;
    f32 radius;
    f32 horiz;
    s32 effect_id;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    timer = effect->timer;
    rot[3] = 1.0f;
    if ((s32)(timer - 4) != effect->step_count) {
        if (timer < 5U) {
            if (timer >= 4U) {
                intensity = 0.0f;
            } else {
                intensity = ((f32)timer / 3.0f) * 0.5f;
            }
            menu_spell_get_palette_color(effect->color, effect->sub.bytes.mode >> 4, intensity);
        }
    } else {
        Vector_Copy(rot, effect->rot);
        rot[0] = effect->drag;
        pitch_idx = (s32)((rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
        yaw_idx = (s32)((rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
        Vector_Copy(pos, effect->pos);
        radius = effect->scale[2] * 15.0f;
        horiz = radius * sin_cos_table[pitch_idx + 0x400];
        pos[0] -= horiz * sin_cos_table[yaw_idx];
        pos[1] -= radius * sin_cos_table[pitch_idx];
        pos[2] -= horiz * sin_cos_table[yaw_idx + 0x400];
        if (effect_arc_jitter_steer(effect, pos, rot) == 0) {
            memset(scale, 0, sizeof(scale));
            scale[3] = 1.0f;
            item_w44_c_copy_block64(&effect->duration, &effect_particle_params);
            Vector_Copy(scale, effect->scale);
            if (scale[2] < 0.25f) {
                scale[2] = 0.25f;
            }
            effect_id = mapobj_burst_effect_ids[3][rand() % 4];
            effect_spawn_particle(effect_id, 0x3A, pos, rot, scale, effect->color);
        }
    }
}
