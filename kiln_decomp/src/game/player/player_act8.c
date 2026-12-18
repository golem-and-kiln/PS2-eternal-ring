/* Player spell color fade helper B. */
#include "common.h"
#include "player/player_act.h"

extern void menu_spell_get_palette_color(void *dst, s32 mode, f32 scale);
extern void effect_w33_c_spawn_camera_flash(void *color, f32 scale);

void player_spell_fade_color_b(SpellProjectile *spell) {
    f32 color_vec[4];
    u32 timer;

    menu_spell_get_palette_color(color_vec, 3, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color_vec, (f32)(0x40U - timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color_vec, (f32)timer / 48.0f);
}
