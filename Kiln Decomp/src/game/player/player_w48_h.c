/* Player spell burst trail update (0x00198728 - 0x001989A3). */
#include "common.h"
#include "player/player_w48_h.h"
#include <stdlib.h>
#include <string.h>

void player_w48_h_burst_trail_update(PlayerW48HSpell *spell) {
    f32 spawn_pos[4];
    f32 work_rot[4];
    PlayerW48HVec4 scale;
    PlayerW48HVec4 color;

    memset(spawn_pos, 0, sizeof(spawn_pos));
    spawn_pos[3] = 1.0f;
    memset(work_rot, 0, sizeof(work_rot));
    work_rot[3] = 1.0f;
    scale = effect_scale_one_vec4;
    color = player_burst_trail_color_vec4;
    if (spell->timer == 0x3C) {
        effect_w29_b_set_spell_faction(spell, 0);
    }
    if ((game_frame_counter % 60U) == 0) {
        menu_spell_clear_extra(spell);
    }
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_check_spell_hit(spell, 4, 0.0f);
    if ((spell->timer & 3) == 0) {
        effect_particle_params.life = 0x1E;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[2] = 128.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 160.0f;
        color.vec[2] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[0] = 0.0f;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        spawn_pos[1] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        spawn_pos[2] -= 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        scale.vec[0] = 0.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 3.0f) + 2.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0xC, 0x10, spawn_pos, spell->rot, scale.vec, color.vec);
    }
}
