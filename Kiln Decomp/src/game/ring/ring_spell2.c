/* Ring snare spell fade and actor visibility helpers. */
#include "common.h"
#include "ring/ring_spell.h"
#include <stdint.h>

void ring_spell_snare_fade(RingSpell *spell) {
    f32 color[4];
    u32 timer;

    menu_spell_get_palette_color(color, 1, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40U - timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_spell_snare_hide_actor(RingSpell *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void ring_spell_snare_show_actor(RingSpell *spell) {
    RingSpellActor *actor;

    actor = spell->active_slot->actor;
    if (actor->flags & 1) {
        gfx_update_model_anim((s32)(uintptr_t)actor);
    }
}
