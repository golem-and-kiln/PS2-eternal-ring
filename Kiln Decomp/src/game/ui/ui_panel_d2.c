/* Ring spell position advance and spark burst initializer (part 2: 0x001B3D80 - 0x001B3E7C). */
#include "common.h"
#include "ui/ui_panel_d.h"

void ui_panel_d_advance_pos(UiPanelDSpell *spell) {
    s32 pitch_idx;
    s32 yaw_idx;
    f32 speed;
    f32 drag;
    f32 next_speed;

    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / TWO_PI) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    speed = spell->speed;
    drag = spell->drag;
    spell->pos[0] -= speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx];
    spell->pos[1] -= speed * sin_cos_table[pitch_idx];
    spell->pos[2] -= speed * sin_cos_table[pitch_idx + 0x400] * sin_cos_table[yaw_idx + 0x400];
    if (speed < drag) {
        next_speed = 0.0f;
    } else {
        next_speed = speed - drag;
    }
    spell->speed = next_speed;
}

void ui_panel_d_init_spark_burst(UiPanelDSpell *spell) {
    spell->timer = 0x5A;
}
