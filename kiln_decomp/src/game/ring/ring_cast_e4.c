/* Ring wave emitter helper. */
#include "common.h"
#include "ring/ring_cast_e.h"
#include <string.h>

void ring_cast_e_emit_ring_wave(RingCastESpell *spell, s32 angle) {
    f32 unused_pos[4];
    f32 rot[4];
    RingCastEVec4 scale;
    RingCastEVec4 color;
    f32 ratio;

    ratio = (f32)angle / 180.0f;
    memset(unused_pos, 0, sizeof(unused_pos));
    unused_pos[3] = 1.0f;
    memset(rot, 0, sizeof(rot));
    rot[3] = 1.0f;
    scale = ring_pillar_scale_eight_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.tag.words.low = 1;
    effect_particle_params.tag.words.high = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(&scale, &scale, ratio);
    menu_spell_get_palette_color((f32 *)&color, 4, 2.0f);
    effect_spawn_particle(0x7D, 0xA, spell->pos, rot, &scale, &color);
}
