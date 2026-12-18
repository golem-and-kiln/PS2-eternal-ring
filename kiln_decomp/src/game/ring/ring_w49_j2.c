/* Ring spell triple ring emitter (0x001AD750 - 0x001AD8F0). */
#include "common.h"
#include "ring/ring_w49_j.h"
#include <string.h>

void ring_w49_j_emit_triple_ring(RingW49JSpell *spell) {
    f32 work_vec[4];
    f32 rot_vec[4];
    RingW49JVec4 scale;
    RingW49JVec4 color;
    f32 zero;

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    zero = 0.0f;
    memset(rot_vec, 0, sizeof(rot_vec));
    rot_vec[3] = 1.0f;
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    effect_particle_params.life = 8;
    effect_particle_params.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = zero;
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.75f);
    menu_spell_get_palette_color(color.vec, 3, 0.25f);
    rot_vec[3] = 1.0f;
    rot_vec[2] = zero;
    rot_vec[1] = zero;
    rot_vec[0] = zero;
    scale.vec[0] = zero;
    scale.vec[1] = 2.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, rot_vec, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x22, 0x10, spell->pos, rot_vec, scale.vec, color.vec);
    scale.vec[0] = zero;
    scale.vec[1] = 3.5f;
    effect_spawn_particle(0x17, 0x10, spell->pos, rot_vec, scale.vec, color.vec);
}
