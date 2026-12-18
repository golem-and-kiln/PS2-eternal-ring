/* Player dual burst particle emitter (0x0019D620 - 0x0019D7A3). */
#include "common.h"
#include "player/player_w50_d.h"
#include <string.h>

void player_w50_d_emit_dual_burst(PlayerW50DSpell *spell) {
    f32 work_rot[4];
    PlayerW50DVec4 scale;
    PlayerW50DVec4 color;
    f32 zero;

    memset(work_rot, 0, sizeof(work_rot));
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    zero = 0.0f;
    effect_particle_params.life = 0xC;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    work_rot[3] = 1.0f;
    effect_particle_extra.param_0C = zero;
    effect_particle_extra.param_08 = zero;
    effect_particle_extra.param_04 = zero;
    menu_spell_get_palette_color(color.vec, 2, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
    Vector_Copy(work_rot, spell->rot);
    work_rot[0] += HALF_PI;
    work_rot[1] = zero;
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x17, 0x12, spell->pos, work_rot, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 2.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 2, 1.0f);
    effect_spawn_particle(0x3B, 0x12, spell->pos, work_rot, scale.vec, color.vec);
}
