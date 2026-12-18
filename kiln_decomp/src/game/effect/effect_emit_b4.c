/* Ground-aligned emitter effect initializer (0x0018FC10 - 0x0018FC73). */
#include "common.h"
#include "effect/effect_emit_b.h"

void effect_emit_b_ground_init(EffectEmitBSpell *spell) {
    f32 ground_y;

    effect_w45_a_offset_pos_by_rot(spell, 0.0f);
    effect_w46_e_bind_spell_target(spell);
    if (effect_w29_b_check_floor(spell->pos, (s32 *)&ground_y) != 0) {
        spell->active = 0;
    }
    spell->timer = 0x168;
    spell->pos[1] = ground_y;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->max_timer = 0x168;
    spell->active_flag = 0;
}
