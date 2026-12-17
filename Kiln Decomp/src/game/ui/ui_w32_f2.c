/* Spell B initializer (0x001B5568 - 0x001B55E8). */
#include "common.h"
#include "ui/ui_w32_f.h"
#include <string.h>

void ui_w32_f_spell_b_init(UiW32FSpell *spell) {
    f32 work_vec[4];

    memset(work_vec, 0, sizeof(work_vec));
    work_vec[3] = 1.0f;
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    Vector_Copy(work_vec, spell->pos);
    spell->timer = 0x258;
    spell->max_timer = 0x258;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_slot = 0;
    spell->active_flag = 1;
}
