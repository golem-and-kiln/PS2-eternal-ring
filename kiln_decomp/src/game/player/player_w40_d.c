/* Player spell beam hit particle emitter (0x001A26E8 - 0x001A281F). */
#include "common.h"
#include "player/player_w40_d.h"

void player_w40_d_emit_beam_hit(PlayerW40DSpell *spell, f32 *pos, f32 *target_pos) {
    PlayerW40DVec4 scale;
    PlayerW40DVec4 color;
    f32 dist;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    dist = Vec_Distance3D(pos, target_pos);
    effect_particle_extra.param_00 = dist;
    if (!(dist < 50.0f)) {
        effect_particle_extra.param_04 = target_pos[0];
        effect_particle_extra.param_08 = target_pos[1];
        effect_particle_extra.param_0C = target_pos[2];
        effect_particle_params.life = 2;
        effect_particle_params.fade = 0;
        effect_particle_params.param_08 = 1;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x5F;
        effect_particle_params.param_18 = 0;
        effect_particle_params.ctrl = 0;
        ((volatile PlayerW40DParticleCtrlBytes *)&effect_particle_params)->flags_hi = 0;
        scale.vec[1] = 0.5f;
        scale.vec[0] = 0.5f;
        scale.vec[2] = 0.375f;
        menu_spell_get_palette_color(color.vec, 2, 2.0f);
        effect_spawn_particle(0xB, 0x2B, pos, spell->rot, scale.vec, color.vec);
    }
}
