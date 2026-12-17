/* Ring cast expanding ring burst helper (part 4: 0x001A40A0 - 0x001A4270). */
#include "common.h"
#include "ring/ring_cast_h.h"
#include <string.h>

void ring_cast_h_spawn_rings_a(RingCastHSpell *spell) {
    f32 probe[4];
    f32 vel[4];
    RingCastHVec4 scale;
    RingCastHVec4 color;
    f32 *spell_pos;

    spell_pos = spell->pos;
    memset(probe, 0, sizeof(probe));
    probe[3] = 1.0f;
    memset(vel, 0, sizeof(vel));
    effect_particle_params.life = 0x50;
    scale = player_burst_flash_scale_vec4;
    color = player_burst_flash_color_vec4;
    vel[1] = spell->rot[1];
    effect_particle_params.fade = 0xA;
    effect_particle_params.ctrl = 0;
    vel[3] = 1.0f;
    vel[0] = vel[2] = 0.0f;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 1.5f);
    effect_particle_extra.param_00 = 24.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 5.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_00 = 16.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 8.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
    effect_particle_extra.param_00 = 8.5f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 10.0f;
    effect_spawn_particle(0x23, 0xB, spell_pos, vel, scale.vec, color.vec);
}
