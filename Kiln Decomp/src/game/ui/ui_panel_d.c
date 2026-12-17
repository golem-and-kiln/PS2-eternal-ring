/* Ring spell meteor effect initializer (part 1: 0x001B39E0). */
#include "common.h"
#include "ui/ui_panel_d.h"

void ui_panel_d_init_meteor(UiPanelDSpell *spell) {
    f32 angle;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0x78;
    spell->speed = 30.0f;
    spell->drag = 0.002f;
    spell->scale = 2.0f;

    angle = spell->rot[0] - (0.1308997f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.2617994f));
    spell->rot[0] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = angle;

    angle = spell->rot[1] - (0.1308997f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.2617994f));
    spell->rot[1] = angle;
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = angle;
}
