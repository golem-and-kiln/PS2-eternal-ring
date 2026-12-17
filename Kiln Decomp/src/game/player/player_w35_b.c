/* Player scatter spark particle burst helper (0x001A10E0 - 0x001A12BF). */
#include "common.h"
#include "player/player_w35_b.h"
#include <stdlib.h>
#include <string.h>

void player_w35_b_emit_scatter_spark(PlayerW35BSpell *spell) {
    f32 spawn_pos[4];
    f32 work_rot[4];
    PlayerW35BVec4 scale;
    PlayerW35BVec4 color;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(work_rot, 0, sizeof(work_rot));
    work_rot[3] = 1.0f;
    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x40;
    effect_particle_extra.param_10 = PI / 24.0f;
    effect_particle_params.fade = 0x10;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.color[2] = 128.0f;
    effect_particle_extra.color[1] = 128.0f;
    effect_particle_extra.color[0] = 128.0f;
    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[0] += 64.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
    spawn_pos[1] += 64.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
    spawn_pos[2] += 64.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f);
    scale.vec[0] = scale.vec[1] = scale.vec[2] = 6.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);
    effect_spawn_particle(0x21, 0x10, spawn_pos, work_rot, scale.vec, color.vec);
}
