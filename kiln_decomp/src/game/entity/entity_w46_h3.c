/* Entity spell spawner wrapper (0x0012FF78). */
#include "common.h"
#include "entity/entity_w46_h.h"

EntityW46HSpell *entity_w46_h_spawn_spell_params(f32 *pos, s32 max_timer, s32 sub_timer, f32 move_speed) {
    EntityW46HSpell *spell;

    spell = effect_w29_b_spawn_spell(0x14, pos, pos, 0, 0);
    if (spell != NULL) {
        spell->max_timer = max_timer;
        spell->sub_timer = sub_timer;
        spell->move_speed = move_speed;
    }
    return spell;
}
