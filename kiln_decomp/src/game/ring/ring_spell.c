/* Ring snare spell initialization, dispatch, charge, and lock handlers. */
#include "common.h"
#include "ring/ring_spell.h"
#include <stdint.h>
#include <string.h>

void ring_spell_snare_hide_target(RingSpell *spell) {
    tex_ops_a_select_anim_slot((s32)(uintptr_t)spell->active_slot->actor, 0);
}

void ring_spell_snare_release_target(RingSpell *spell) {
    RingSpellActor *actor;

    actor = spell->active_slot->actor;
    if (actor->flags & 1) {
        gfx_update_model_anim((s32)(uintptr_t)actor);
    }
}

void ring_spell_snare_init(RingSpell *spell) {
    f32 pos[4];
    f32 dist;
    s32 hit_flag;
    ActiveActorSlot *target_actor;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    if (menu_spell_find_matching_slot(spell) != NULL ||
        (target_actor = effect_find_nearest_target(&dist)) == NULL ||
        dist > 2048.0f ||
        (spell->target_actor = target_actor, ring_cast_c_snap_target_floor(spell, dist) != 0) ||
        (ring_cast_c_calc_front_pos(spell, pos), effect_w29_b_check_floor(pos, &hit_flag) != 0)) {
        spell->timer = 0x40;
        spell->state = 3;
        return;
    }
    spell->active_slot = NULL;
    spell->state = 0;
    spell->timer = 0x96;
    effect_w29_b_set_active_actor_marks(0x110);
}

void ring_spell_snare_update(RingSpell *spell) {
    ring_snare_state_funcs[spell->state](spell);
}

void ring_spell_snare_charge(RingSpell *spell) {
    f32 pos[4];
    f32 scale;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    if (spell->timer >= 0x3CU) {
        scale = (f32)(0x96U - spell->timer) / 90.0f;
    } else {
        scale = 1.0f;
    }
    ring_cast_c_spawn_charge_orb(spell, scale);
    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0x21;
    }
    if ((game_frame_counter & 3) == 0) {
        ring_cast_c_calc_front_pos(spell, pos);
        ring_cast_c_spawn_random_spark(pos);
    }
    if (spell->timer == 0x96) {
        sound_ops_a_play_se_3d(0x206, 0x380060, spell->pos, 2560.0f);
    }
}

void ring_spell_snare_lock(RingSpell *spell) {
    f32 pos[4];

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    ring_cast_c_spawn_charge_orb(spell, 1.0f);
    if (spell->timer == 0x20) {
        ring_snare_vfx_spawn_lock_ring(spell);
        sound_ops_a_play_se_3d(0x20D, 0x30007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x20D, 0x440070, spell->pos, 2560.0f);
    }
    if (spell->timer == 1) {
        spell->timer = 0xB5;
        spell->state = 2;
        ring_w50_i_spawn_cast_flash(spell);
        ring_spell_snare_hide_actor(spell);
        ring_spell_snare_show_actor(spell);
    }
}
