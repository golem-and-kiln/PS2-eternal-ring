/* Ring bind hold/fade, target hide/release, and seal init/dispatch handlers. */
#include "common.h"
#include "ring/ring_act.h"
#include <stdint.h>

extern void tex_ops_a_select_anim_slot(s32 entity, s32 param);
extern void gfx_update_model_anim(void *model);
extern s32 ring_cast_i_sync_target_pos(RingActSpell *spell);

void ring_act_bind_hold(void) {
}

void ring_act_bind_fade(RingActSpell *spell) {
    sceVu0FVECTOR color;
    u32 timer;

    menu_spell_get_palette_color(color, 0, 1.0f);
    timer = spell->timer;
    if (timer >= 0x31U) {
        effect_w33_c_spawn_camera_flash(color, (f32)(0x40 - timer) * 0.0625f);
        return;
    }
    effect_w33_c_spawn_camera_flash(color, (f32)timer / 48.0f);
}

void ring_act_hide_target(RingActSpell *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void ring_act_release_target(RingActSpell *spell) {
    RingActActor *actor;

    actor = spell->active_slot->actor;
    if (actor->flags & 1) {
        gfx_update_model_anim(actor);
    }
}

void ring_act_seal_init(RingActSpell *spell) {
    f32 dist;
    ActiveActorSlot *target_actor;

    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target_actor = target_actor, ring_cast_i_sync_target_pos(spell) != 0)) {
        spell->timer = 0x40;
        spell->state = 3;
        return;
    }
    spell->timer = 0x3C;
    spell->state = 0;
    spell->active_flag = 1;
    effect_w29_b_max_actor_mark(target_actor, 0x131);
}

void ring_act_seal_update(RingActSpell *spell) {
    ring_act_seal_state_funcs[spell->state](spell);
}
