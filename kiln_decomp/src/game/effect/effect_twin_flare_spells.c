/* Twin-flare spell initialization, dual-orb orbiting flight, target converge, and detonation burst handlers. */
#include "common.h"
#include "effect/effect_twin_flare_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_twin_flare_spell_init(EffectTwinFlareSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->scale = 1.0f;
    spell->orbit_angle_x = 0.0f;
    spell->timer = 1U;
    spell->max_timer = 1U;
    spell->sub_timer = 0;
    spell->state = 0;
    spell->orbit_angle_y = 0.0f;
}

void effect_twin_flare_orbit_update(EffectTwinFlareSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 orb_pos_a[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 orb_pos_b[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectTwinFlareVec4 work_scale;
    EffectTwinFlareTargetSlot *target;
    s32 hit_flags;
    f32 orbit_radius;

    work_scale = effect_scale_one_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    hit_flags = effect_check_spell_hit(spell, 2, 1.0f);
    if (hit_flags != 0) {
        target = spell->target;
        if ((((spell->flags & 0x300U) >> 8) == 2U) || (ring_act_check_target_timeout(spell) == 0) ||
            (hit_flags == 0x100)) {
            spell->timer = 2U;
            spell->state = 4;
            return;
        }
        if (ring_cast_f_probe_max_height(spell, &spell->scale) != 0) {
            spell->timer = 1U;
            return;
        }
        spell->state = 2;
        spell->timer = 0xD3U;
        effect_w29_b_max_actor_mark(target, 0xD2);
        return;
    }

    orbit_radius =
        ((sinf(((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f) * 0.5f) + 1.0f) * 24.0f;
    ring_helix_compute_orbit_points(spell, orb_pos_a, orb_pos_b, orbit_radius);

    if (spell->timer == 1U) {
        spell->timer = 2U;
        spell->state = 4;
        return;
    }

    work_rot[0] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_rot[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);

    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 0.875f;
    player_emit_flare_core_halo(orb_pos_a, work_rot, work_scale.vec, 128.0f);
    player_emit_flare_core_halo(orb_pos_b, work_rot, work_scale.vec, 128.0f);

    ring_helix_spawn_arc_segment(spell, orb_pos_a, orb_pos_b);
    ring_helix_spawn_arc_segment(spell, orb_pos_b, orb_pos_a);
    player_w37_h_emit_floor_ring(spell);

    if ((rand() % 100) >= 0x5B) {
        sound_ops_a_play_se_3d(0x20A, 0x3C0018, spell->pos, 2560.0f);
    }
}

void effect_twin_flare_converge_update(EffectTwinFlareSpell *spell) {
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 orb_pos_a[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 orb_pos_b[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectTwinFlareVec4 work_scale;
    EffectTwinFlareTargetSlot *target;
    EffectTwinFlareTargetActor *actor;
    f32 elapsed_f;
    f32 remaining_f;
    f32 orbit_radius;
    f32 halo_alpha;
    s32 i;

    target = spell->target;
    work_scale = effect_scale_one_vec4;

    effect_w33_c_follow_target_center(spell);

    work_rot[0] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_rot[1] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    work_rot[2] = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);

    if (spell->timer >= 0x97U) {
        if (target == NULL) {
            spell->timer = 0x1EU;
            return;
        }
        actor = target->actor;
        elapsed_f = (f32)(spell->timer - 0x96U);
        remaining_f = (f32)(0xD2U - spell->timer);

        spell->pos[0] += (actor->pos[0] - spell->pos[0]) / elapsed_f;
        spell->pos[1] += ((actor->pos[1] - (actor->height * 0.5f)) - spell->pos[1]) / elapsed_f;
        spell->pos[2] += (actor->pos[2] - spell->pos[2]) / elapsed_f;

        orbit_radius = (elapsed_f * 32.0f) / 60.0f;
        work_scale.vec[0] = (((spell->scale - 0.5f) * 4.0f) * (remaining_f / 60.0f)) + 2.0f;
        work_scale.vec[1] = (elapsed_f / 60.0f) * 0.875f;
        halo_alpha = 128.0f - ((remaining_f * 112.0f) / 60.0f);

        ring_helix_compute_orbit_points(spell, orb_pos_a, orb_pos_b, orbit_radius);
        player_emit_flare_core_halo(orb_pos_a, work_rot, work_scale.vec, halo_alpha);
        player_emit_flare_core_halo(orb_pos_b, work_rot, work_scale.vec, halo_alpha);
        return;
    }

    if (spell->timer < 0x1EU) {
        spell->state = 3;
        spell->timer = 0x3DU;
        return;
    }

    work_scale.vec[0] = spell->scale * 4.0f;
    work_scale.vec[1] = 0.0f;
    player_emit_flare_core_halo(spell->pos, work_rot, work_scale.vec, 32.0f);
    player_emit_flare_core_halo(spell->pos, work_rot, work_scale.vec, 32.0f);

    for (i = 2; i >= 0; i--) {
        ring_act_spawn_random_arc(spell, spell->scale);
    }

    if ((rand() % 100) >= 0x51) {
        sound_ops_a_play_se_3d(0x20A, 0x3C0040, spell->pos, 2560.0f);
    }
}

void effect_twin_flare_burst_update(EffectTwinFlareSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectTwinFlareVec4 work_scale;
    EffectTwinFlareVec4 work_color;
    EffectTwinFlareTargetSlot *target;
    s16 hit_step;
    s32 particle_life;
    s32 i;

    rand();
    target = spell->target;
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0x3CU) {
        if (target != NULL) {
            hit_step = target->health;
            if (hit_step < 1) {
                hit_step = 1;
            }
            target->hit_count += (u16)hit_step;
            if (((spell->flags & 0x300U) >> 8) == 1U) {
                target->player_hit_count += (u16)hit_step;
            }
        }
        for (i = 2; i >= 0; i--) {
            effect_particle_params.life = 0x1C;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_04 = 0.0f;
            effect_particle_extra.param_08 = 0.0f;
            effect_particle_extra.param_0C = 0.0f;

            work_scale.vec[0] = 0.0f;
            work_scale.vec[1] = 8.0f;
            work_rot[0] = (f32)((f64)(((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 3.1415927410125732f) +
                                effect_twin_flare_neg_half_pi);
            work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + -3.1415927410125732f;
            work_rot[2] = 0.0f;

            menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
            menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
            effect_spawn_particle(0x29, 0x12, spell->pos, work_rot, work_scale.vec, work_color.vec);
            sound_ops_a_play_se_3d(0x1FA, 0x400070, spell->pos, 2560.0f);
        }
    }

    if (spell->timer == 0x2DU) {
        for (i = 0x1F; i >= 0; i--) {
            effect_particle_params.life = 0x60;
            effect_particle_params.fade = 0x20;
            effect_particle_params.param_08 = 0;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl.raw = 0U;

            effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0f) + 4.0f;
            effect_particle_extra.param_10 = 0.08f;
            effect_particle_extra.color[0] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[2] = 4.0f;

            work_rot[0] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * effect_twin_flare_pitch_span_dp) +
                                effect_twin_flare_pitch_base_dp);
            work_rot[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f) + -3.1415927410125732f;

            work_scale.vec[0] = 4.0f;
            work_scale.vec[1] = 4.0f;
            work_scale.vec[2] = 4.0f;
            work_color.vec[0] = 192.0f;
            work_color.vec[1] = 192.0f;
            work_color.vec[2] = 192.0f;

            effect_spawn_particle(0x22, 0x20, spell->pos, work_rot, work_scale.vec, work_color.vec);
        }
    }

    if ((spell->timer >= 0x23U) && ((game_frame_counter & 1U) == 0U)) {
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;

        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 18.0f) + 8.0f;
        Vector_Copy(work_pos, spell->pos);
        work_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f;
        work_scale.vec[2] = (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 96.0f) + 32.0f;

        work_pos[0] -= (work_scale.vec[2] * cosf(work_rot[0])) * sinf(work_rot[1]);
        work_pos[1] -= work_scale.vec[2] * sinf(work_rot[0]);
        work_pos[2] -= (work_scale.vec[2] * cosf(work_rot[0])) * cosf(work_rot[1]);

        particle_life = (rand() % 5) + 0xF;
        effect_particle_params.life = particle_life;
        menu_spell_get_palette_color(effect_particle_extra.color, 8, 1.0f);
        menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
        effect_spawn_particle(1, 0x10, work_pos, work_rot, work_scale.vec, work_color.vec);
    }
}
