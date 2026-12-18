/* Flame orb spell initialization (part 3: 0x001B7230). */
#include "common.h"
#include "ui/ui_panel_a.h"

void ui_panel_a_init_flame_orb(UiPanelASpell *spell) {
    f32 angle;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0x78;
    spell->speed = 30.0f;
    spell->drag = 0.002f;
    spell->scale = 2.0f;

    angle = spell->rot[0] - (0.07853982f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.15707964f));
    spell->rot[0] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = angle;

    angle = spell->rot[1] - (0.07853982f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.15707964f));
    spell->rot[1] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = angle;
}
