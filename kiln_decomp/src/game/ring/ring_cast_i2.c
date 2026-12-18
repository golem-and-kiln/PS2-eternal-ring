/* Ring cast spell A update and seek helpers (0x001AB540 - 0x001AB6C8). */
#include "common.h"
#include "ring/ring_cast_i.h"

void ring_cast_i_spell_a_update(RingCastISpell *spell) {
    ring_cast_i_spell_a_state_funcs[spell->state](spell);
    if (spell->timer == 0x258) {
        sound_ops_a_play_se_3d(0x1FE, 0x3C006C, spell->pos, 2560.0f);
    }
}

void ring_cast_i_spell_a_seek(RingCastISpell *spell) {
    f32 dist;
    void *prev_target;
    u32 mode;
    RingCastIOwner *owner;

    prev_target = spell->target;
    mode = (spell->flags & 0x300) >> 8;
    if (ui_orbit_spell_follow_target() != 0) {
        spell->active = 0;
        return;
    }
    ui_orbit_spell_emit_particles(spell);
    switch (mode) {
    case 1:
        spell->target = item_spell_find_nearest_target(spell, game_camera, 2, &dist);
        break;
    case 2:
        owner = spell->owner;
        if (owner == NULL || (owner->flags & 0x80)) {
            spell->active = 0;
            return;
        }
        spell->target = item_spell_find_nearest_target(spell, owner->actor->position, 1, &dist);
        break;
    }
    if (dist < spell->meta->range && prev_target != NULL) {
        spell->state = 1;
        spell->saved_timer = spell->timer;
        spell->timer = 0x3C;
        sound_ops_a_play_se_3d(0x1FE, 0x46007F, spell->pos, 2560.0f);
    }
}
