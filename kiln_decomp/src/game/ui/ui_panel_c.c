/* Wind blade spell initialization (part 1: 0x001B0270). */
#include "common.h"
#include "ui/ui_panel_c.h"

void ui_panel_c_init_wind_blade(UiPanelCSpell *spell) {
    f32 rot_x;
    f32 rot_y;

    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    spell->timer = 0x3C;
    spell->speed = 10.0f;
    spell->drag = 0.002f;
    spell->scale = 0.5f;
    rot_x = spell->rot[0] - (((5.0f * PI) / 180.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * ((10.0f * PI) / 180.0f)));
    spell->rot[0] = rot_x;
    rot_x -= (rot_x > PI) ? TWO_PI : ((rot_x < -PI) ? -TWO_PI : 0.0f);
    spell->rot[0] = rot_x;
    rot_y = spell->rot[1] - (((5.0f * PI) / 180.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * ((10.0f * PI) / 180.0f)));
    spell->rot[1] = rot_y;
    rot_y -= (rot_y > PI) ? TWO_PI : ((rot_y < -PI) ? -TWO_PI : 0.0f);
    spell->rot[1] = rot_y;
}
