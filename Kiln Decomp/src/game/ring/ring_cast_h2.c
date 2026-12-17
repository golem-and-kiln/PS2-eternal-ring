/* Ring cast glow particle helper (part 2: 0x001A3D00 - 0x001A3DD8). */
#include "common.h"
#include "ring/ring_cast_h.h"

void ring_cast_h_spawn_glow_a(RingCastHSpell *spell, f32 color_scale) {
    RingCastHVec4 rot_vec;
    RingCastHVec4 scale;
    RingCastHVec4 color;

    rot_vec = ring_glow_half_pi_rot_vec4;
    scale = ring_glow_scale_three_vec4;
    color = effect_color_128_vec4;
    Vector_Copy(rot_vec.vec, spell->rot);
    rot_vec.vec[0] = HALF_PI;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(color.vec, 2, color_scale);
    effect_spawn_particle(0x9D, 0xA, spell->pos, rot_vec.vec, scale.vec, color.vec);
}
