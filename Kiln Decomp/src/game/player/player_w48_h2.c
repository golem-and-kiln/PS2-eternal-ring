/* Player beam charge spell update (0x00198AA8 - 0x00198BAF). */
#include "common.h"
#include "player/player_w48_h.h"
#include <stdint.h>

void player_w48_h_beam_charge_update(PlayerW48HSpell *spell) {
    PlayerW48HVec4 scale;
    PlayerW48HVec4 color;
    PlayerW48HEffectSlot *effect_slot;

    scale = effect_scale_three_quarter_vec4;
    color = effect_color_128_vec4;
    if (spell->timer == 0x3C) {
        spell->se_slot = sound_ops_a_play_se_loop(0x20E, 0x48006C);
    }
    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    ((volatile PlayerW48HParticleFlags *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    ring_w50_g_update_orbit_pos(spell, spell->timer);
    effect_slot = effect_spawn_particle(0x8A, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
    /* match: prevent CSE of timer across the < 0x29 check */
    if ((u32)((volatile PlayerW48HSpell *)spell)->timer < 0x29U) {
        if ((effect_slot->actor->flags & 1) != 0) {
            gfx_update_model_anim((s32)(uintptr_t)effect_slot->actor);
        }
    }
    if (spell->timer == 1) {
        spell->state = 1;
        spell->timer = 0x29;
    }
}
