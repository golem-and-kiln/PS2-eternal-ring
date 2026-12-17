/* Mist trail particle spawner and wave spell initialization (0x00184338 - 0x001845B3). */
#include "common.h"
#include "effect/effect_w34_c.h"
#include <stdlib.h>
#include <string.h>

void effect_w34_c_spawn_mist_trail(EffectW34CSpell *spell) {
    f32 spawn_pos[4];
    f32 work_vec[4];
    EffectW34CVec4 scale;
    EffectW34CVec4 color;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    scale = effect_vec4_0_1_1_1;
    color = effect_color_128_vec4;
    if (!(game_frame_counter & 1)) {
        effect_particle_params.life = spell->timer + 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = (f32)((((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 4.0) + (-2.0)) * PI / 4096.0);
        effect_particle_extra.color[0] = effect_particle_extra.color[1] = effect_particle_extra.color[2] = 128.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 0.5);
        color.vec[0] = color.vec[1] = color.vec[2] = 0.0f;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] += 16.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 32.0f);
        spawn_pos[1] += 16.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 32.0f);
        spawn_pos[2] += 16.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 32.0f);
        effect_spawn_particle(0x69, 0x10, spawn_pos, spell->rot, scale.vec, color.vec);
    }
}

void effect_w34_c_wave_spell_init(EffectW34CSpell *spell) {
    spell->max_timer = 8;
    spell->sub_timer = 0x3C;
    spell->move_speed = 2.0f;
    spell->timer = 1;
    spell->active_flag = 0;
}
