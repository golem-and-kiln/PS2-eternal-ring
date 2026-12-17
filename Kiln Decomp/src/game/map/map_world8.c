/* Map vortex spell fade helper. */
#include "common.h"
#include "map/map_world.h"

extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);

void map_spell_vortex_fade(MapSpellInstance *spell) {
    sceVu0FVECTOR color;

    menu_spell_get_palette_color(color, 3, 1.0f);
    if (spell->timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - spell->timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)spell->timer / 48.0f);
}
