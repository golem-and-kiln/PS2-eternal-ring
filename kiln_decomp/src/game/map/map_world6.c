/* Map drop spell flash, fade, and target vertical offset helpers. */
#include <stdint.h>
#include "common.h"
#include "map/map_world.h"

extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern void gfx_update_model_anim(void *model);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);

void map_spell_drop_flash(MapSpellInstance *spell) {
    MapSpellVec4 color;
    f32 alpha;

    color = effect_color_128_vec4;
    if (spell->timer < 0x41U) {
        alpha = (f32)spell->timer * 0.015625f;
        color.vec[0] = color.vec[1] = color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color.vec, alpha);
    }
}

void map_spell_drop_fade(MapSpellInstance *spell) {
    sceVu0FVECTOR color;

    menu_spell_get_palette_color(color, 2, 1.0f);
    if (spell->timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - spell->timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)spell->timer / 48.0f);
}

void map_spell_drop_hide_target(MapSpellInstance *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void map_spell_drop_offset_target(MapSpellInstance *spell, f32 offset_y) {
    MapSpellTarget *slot;
    MapSpellActor *actor;

    slot = spell->active_slot;
    actor = slot->actor;
    slot->pos_y = spell->pos[1] - offset_y;
    if (actor->flags & 1) {
        gfx_update_model_anim(actor);
    }
}
