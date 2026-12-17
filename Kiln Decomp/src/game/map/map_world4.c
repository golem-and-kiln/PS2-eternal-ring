/* Map pillar spell fade and target tracking helpers. */
#include <stdint.h>
#include "common.h"
#include "map/map_world.h"

extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern void gfx_update_model_anim(void *model);
extern void menu_spell_get_palette_color(f32 *dst_color, s32 palette_index, f32 scale);
extern void effect_w33_c_spawn_camera_flash(f32 *color, f32 intensity);

void map_spell_pillar_fade(MapSpellInstance *spell) {
    sceVu0FVECTOR color;

    menu_spell_get_palette_color(color, 0, 1.0f);
    if (spell->timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - spell->timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)spell->timer / 48.0f);
}

void map_spell_pillar_hide_target(MapSpellInstance *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void map_spell_pillar_sync_target(MapSpellInstance *spell) {
    MapSpellActor *actor;

    actor = spell->active_slot->actor;
    if (actor->flags & 1) {
        gfx_update_model_anim(actor);
    }
}
