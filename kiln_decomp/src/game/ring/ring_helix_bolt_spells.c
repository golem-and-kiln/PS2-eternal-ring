/* Twin-helix bolt spell initialization, twin-arc seeking, target convergence, and particle burst states. */
#include "common.h"
#include "ring/ring_helix_bolt_spells.h"
#include <math.h>
#include <stdlib.h>

#define RING_HELIX_RAND_UNIT_SCALE (1.0f / 65536.0f)

static f32 ring_helix_rand_signed_angle(void) {
    return 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.2831854820251465f);
}

void ring_helix_bolt_init(RingHelixSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->bolt_radius = 1.0f;
    spell->orbit_phase_a = 0.0f;
    spell->timer = 1U;
    spell->max_timer = 1;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->orbit_phase_b = 0.0f;
}

void ring_helix_bolt_seek_state(RingHelixSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 pos_a[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 pos_b[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHelixVec4 scale_vec;
    s32 hit_flags;
    f32 orbit_radius;

    scale_vec = effect_scale_one_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_flags = effect_check_spell_hit(spell, 2, 1.0f);
    if (hit_flags != 0) {
        if (((spell->flags & 0x300U) >> 8) != 2U &&
            ring_cast_a_check_target_timeout(spell) != 0 &&
            hit_flags != 0x100) {
            if (ring_cast_a_probe_max_height(spell, &spell->bolt_radius) != 0) {
                spell->timer = 1U;
            } else {
                spell->state = 2;
                spell->timer = 0xD3U;
                effect_w29_b_max_actor_mark(spell->target_actor, 0xD2);
            }
        } else {
            spell->timer = 2U;
            spell->state = 4;
        }
        return;
    }

    orbit_radius = ((sinf((f32)(game_frame_counter & 0x3FU) * 0.015625f * 6.2831854820251465f) * 0.5f) + 1.0f) * 24.0f;
    ring_helix_bolt_compute_orbit_points(spell, pos_a, pos_b, orbit_radius);
    if (spell->timer == 1U) {
        spell->timer = 2U;
        spell->state = 4;
        return;
    }

    work_rot[0] = ring_helix_rand_signed_angle();
    work_rot[1] = ring_helix_rand_signed_angle();
    work_rot[2] = ring_helix_rand_signed_angle();
    scale_vec.vec[0] = 0.5f;
    scale_vec.vec[1] = 0.875f;
    ring_helix_emit_flare_pair(pos_a, work_rot, scale_vec.vec, 128.0f);
    ring_helix_emit_flare_pair(pos_b, work_rot, scale_vec.vec, 128.0f);
    ring_helix_bolt_spawn_arc_segment(spell, pos_a, pos_b);
    ring_helix_bolt_spawn_arc_segment(spell, pos_b, pos_a);
    ring_w37_g_spawn_floor_ripple(spell);
    if ((rand() % 100) >= 0x5B) {
        sound_ops_a_play_se_3d(0x20A, 0x340018, spell->pos, 2560.0f);
    }
}

void ring_helix_bolt_converge_state(RingHelixSpell *spell) {
    f32 work_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 pos_a[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 pos_b[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHelixVec4 scale_vec;
    RingHelixTargetSlot *target_slot;
    RingHelixTargetActor *target_actor;
    f32 steps_left;
    f32 elapsed;
    f32 flare_alpha;
    s32 i;

    target_slot = spell->target_actor;
    scale_vec = effect_scale_one_vec4;

    effect_w33_c_follow_target_center(spell);
    work_rot[0] = ring_helix_rand_signed_angle();
    work_rot[1] = ring_helix_rand_signed_angle();
    work_rot[2] = ring_helix_rand_signed_angle();

    if (spell->timer >= 0x97U) {
        if (target_slot == NULL) {
            spell->timer = 0x1EU;
            return;
        }
        target_actor = target_slot->actor;
        steps_left = (f32)(spell->timer - 0x96U);
        spell->pos[0] += (target_actor->pos[0] - spell->pos[0]) / steps_left;
        spell->pos[1] += ((target_actor->pos[1] - (target_actor->height * 0.5f)) - spell->pos[1]) / steps_left;
        spell->pos[2] += (target_actor->pos[2] - spell->pos[2]) / steps_left;

        elapsed = (f32)(0xD2U - spell->timer);
        steps_left = (f32)(spell->timer - 0x96U);
        scale_vec.vec[0] = ((spell->bolt_radius - 0.5f) * 4.0f * (elapsed / 60.0f)) + 2.0f;
        scale_vec.vec[1] = (steps_left / 60.0f) * 0.875f;
        flare_alpha = 128.0f - ((elapsed * 112.0f) / 60.0f);

        ring_helix_bolt_compute_orbit_points(spell, pos_a, pos_b, (steps_left * 32.0f) / 60.0f);
        ring_helix_emit_flare_pair(pos_a, work_rot, scale_vec.vec, flare_alpha);
        ring_helix_emit_flare_pair(pos_b, work_rot, scale_vec.vec, flare_alpha);
    } else if (spell->timer < 0x1EU) {
        spell->timer = 0x3DU;
        spell->state = 3;
    } else {
        scale_vec.vec[0] = spell->bolt_radius * 4.0f;
        scale_vec.vec[1] = 0.0f;
        ring_helix_emit_flare_pair(spell->pos, work_rot, scale_vec.vec, 32.0f);
        ring_helix_emit_flare_pair(spell->pos, work_rot, scale_vec.vec, 32.0f);
        for (i = 0; i < 3; i++) {
            ring_cast_a_spawn_random_bolt(spell, spell->bolt_radius);
        }
        if ((rand() % 100) >= 0x51) {
            sound_ops_a_play_se_3d(0x20A, 0x340030, spell->pos, 2560.0f);
        }
    }
}

void ring_helix_bolt_burst_state(RingHelixSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingHelixVec4 scale_vec;
    RingHelixVec4 color_vec;
    RingHelixTargetSlot *target_slot;
    s16 hit_bonus;
    f32 horiz_radius;
    s32 particle_life;
    s32 i;

    (void)rand();
    target_slot = spell->target_actor;
    scale_vec = effect_scale_one_vec4;
    color_vec = effect_color_128_vec4;

    if (spell->timer == 0x3CU) {
        if (target_slot != NULL) {
            hit_bonus = (target_slot->health >= 1) ? target_slot->health : 1;
            target_slot->hit_accum_a += (u16)hit_bonus;
            if (((spell->flags & 0x300U) >> 8) == 1U) {
                target_slot->hit_accum_b += (u16)hit_bonus;
            }
        }

        for (i = 0; i < 3; i++) {
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            scale_vec.vec[0] = 0.0f;
            scale_vec.vec[1] = 8.0f;
            effect_particle_extra.param_0C = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_04 = 0.0f;
            vel_rot[0] = (f32)((f64)((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 3.1415927410125732f) +
                               ring_helix_neg_half_pi_dp);
            vel_rot[1] = ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.2831854820251465f) +
                         (-3.1415927410125732f);
            vel_rot[2] = 0.0f;
            menu_spell_get_palette_color(effect_particle_extra.color, 9, 1.0f);
            menu_spell_get_palette_color(color_vec.vec, 9, 0.0f);
            effect_spawn_particle(0x29, 0x12, spell->pos, vel_rot, scale_vec.vec, color_vec.vec);
            sound_ops_a_play_se_3d(0x1FA, 0x300070, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x2DU) {
        for (i = 0; i < 0x20; i++) {
            effect_particle_params.life = 0x60;
            effect_particle_params.fade = 0x20;
            effect_particle_params.param_08 = 0;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_10 = 0.08f;
            effect_particle_extra.color[0] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.0f) + 4.0f;
            vel_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE) *
                                ring_helix_three_quarter_pi_dp) +
                               ring_helix_neg_quarter_pi_dp);
            vel_rot[1] = ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.2831854820251465f) +
                         (-3.1415927410125732f);
            scale_vec.vec[0] = 4.0f;
            scale_vec.vec[1] = 4.0f;
            scale_vec.vec[2] = 4.0f;
            color_vec.vec[0] = 192.0f;
            color_vec.vec[1] = 192.0f;
            color_vec.vec[2] = 192.0f;
            effect_spawn_particle(0x22, 0x20, spell->pos, vel_rot, scale_vec.vec, color_vec.vec);
        }
    }

    if (spell->timer >= 0x23U && (game_frame_counter & 1U) == 0U) {
        scale_vec.vec[0] = 0.0f;
        scale_vec.vec[1] = ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 18.0f) + 8.0f;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        Vector_Copy(spawn_pos, spell->pos);
        vel_rot[0] = (f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.2831854820251465f;
        vel_rot[1] = (f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 6.2831854820251465f;
        scale_vec.vec[2] = ((f32)(rand() & 0xFFFF) * RING_HELIX_RAND_UNIT_SCALE * 96.0f) + 32.0f;

        horiz_radius = scale_vec.vec[2] * cosf(vel_rot[0]);
        spawn_pos[0] -= horiz_radius * sinf(vel_rot[1]);
        spawn_pos[1] -= scale_vec.vec[2] * sinf(vel_rot[0]);
        spawn_pos[2] -= horiz_radius * cosf(vel_rot[1]);

        particle_life = (rand() % 5) + 0xF;
        effect_particle_params.life = particle_life;
        menu_spell_get_palette_color(effect_particle_extra.color, 5, 1.0f);
        menu_spell_get_palette_color(color_vec.vec, 5, 0.0f);
        effect_spawn_particle(1, 0x10, spawn_pos, vel_rot, scale_vec.vec, color_vec.vec);
    }
}
