/* Flame orb step and bolt initialization (part 4: 0x001B74F0 - 0x001B75F0). */
#include "common.h"
#include "ui/ui_panel_a.h"

void ui_panel_a_step_flame_orb(UiPanelASpell *spell) {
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

void ui_panel_a_init_bolt(UiPanelASpell *spell) {
    spell->timer = 0x64;
    spell->active_flag = 1;
    effect_w46_e_bind_spell_target(spell);
}
