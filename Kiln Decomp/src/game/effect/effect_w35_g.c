/* Spell flare end and camera flash effect helpers (0x0018C390 - 0x0018C54F). */
#include "common.h"
#include "effect/effect_w35_g.h"
#include <string.h>

void effect_w35_g_flare_end(EffectW35GSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 1;
}

void effect_w35_g_camera_flash_init(EffectW35GSpell *spell) {
    f32 spawn_pos[4];
    f32 spawn_rot[4];
    EffectW35GVec4 scale;
    EffectW35GVec4 color;
    s32 angle_idx;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(spawn_rot, 0, sizeof(spawn_rot));
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    scale = effect_scale_one_vec4;
    spawn_rot[3] = 1.0f;
    effect_particle_params.life = 1;
    color = effect_color_128_vec4;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    angle_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    spawn_pos[1] = game_camera.pos[1];
    spawn_pos[0] = game_camera.pos[0] - (sin_cos_table[angle_idx] * 64.0f);
    spawn_pos[2] = game_camera.pos[2] - (sin_cos_table[angle_idx + 0x400] * 64.0f);
    scale.vec[2] = 6.0f;
    scale.vec[1] = 6.0f;
    scale.vec[0] = 6.0f;
    menu_spell_get_palette_color(color.vec, 1, 0.25f);
    effect_spawn_particle(0xC, 9, spawn_pos, spawn_rot, scale.vec, color.vec);
    spell->timer = 2;
}

void effect_w35_g_flash_end(EffectW35GSpell *spell) {
    spell->active_flag = 0;
    spell->timer = 1;
}
