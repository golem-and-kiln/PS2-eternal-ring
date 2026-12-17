/* Ring cast K target-snare flash, fade, and target visibility helpers (0x0019A288 - 0x0019A408). */
#include "common.h"
#include "ring/ring_cast_k.h"
#include <stdint.h>

void ring_cast_k_snare_flash(RingCastKSpell *spell) {
    f32 color[4];
    f32 alpha;

    if (spell->timer < 0x41U) {
        alpha = (f32)spell->timer * 0.015625f;
        color[0] = color[1] = color[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(color, alpha);
    }
}

void ring_cast_k_snare_fade(RingCastKSpell *spell) {
    f32 color[4];
    u32 timer;

    menu_spell_get_palette_color(color, 5, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40U - timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_cast_k_hide_target(RingCastKSpell *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void ring_cast_k_release_target(RingCastKSpell *spell) {
    RingCastKActor *actor;

    actor = spell->active_slot->actor;
    if (actor->flags & 1) {
        gfx_update_model_anim((s32)(uintptr_t)actor);
    }
}
