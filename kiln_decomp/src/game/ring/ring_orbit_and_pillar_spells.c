/* Ring seal wing emitters, orbiting homing bolt states, and erupting pillar spell states. */
#include "common.h"
#include "ring/ring_orbit_and_pillar_spells.h"
#include <math.h>
#include <stdlib.h>

#define RING_ORBIT_RAND_UNIT_SCALE (1.0f / 65536.0f)

static f32 ring_wrap_signed_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void ring_seal_emit_wings(RingOrbitPillarSpell *spell, s32 fade_steps) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 spawn_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingOrbitPillarVec4 scale;
    RingOrbitPillarVec4 color;
    f32 fade_scale;

    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    fade_scale = 1.0f;
    if (spell->timer < 0x3DU) {
        fade_scale = (f32)fade_steps / 60.0f;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;

    spawn_rot[0] = 2.356194496154785f;
    spawn_rot[1] = ring_wrap_signed_angle(spell->rot[1] + 1.5707963705062866f);
    spawn_rot[2] = 0.0f;

    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] += 32.0f;
    scale.vec[0] = 2.5f;
    scale.vec[1] = 2.5f;
    scale.vec[2] = 2.5f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    Vector_Scale(color.vec, color.vec, fade_scale);
    effect_spawn_particle(0x76, 0xA, spawn_pos, spawn_rot, scale.vec, color.vec);

    spawn_rot[1] = ring_wrap_signed_angle(spell->rot[1] - 1.5707963705062866f);
    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] += 32.0f;
    effect_spawn_particle(0x76, 0xA, spawn_pos, spawn_rot, scale.vec, color.vec);
}

void ring_orbit_bolt_init(RingOrbitPillarSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->sub_timer = 0;
    spell->state = 0;
    spell->active_flag = 0;
    spell->max_timer = 0x258;
    spell->timer = 0x258U;
    spell->rot[0] = 0.7853982f - ((f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 1.5707963705062866f);
    spell->flags &= ~0x10000U;
    spell->rot[1] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 6.2831854820251465f);
}

void ring_orbit_bolt_steer_state(RingOrbitPillarSpell *spell) {
    s32 steer_result;

    effect_spell_state_funcs[0](spell);
    spell->timer = 0x3CU;
    ui_orbit_spell_emit_particles(spell);
    steer_result = ui_orbit_spell_steer_to_target(spell);

    switch (steer_result) {
    case 1:
        spell->state = 0;
        spell->timer = spell->saved_timer;
        break;
    case 2:
        spell->timer = 2U;
        spell->state = 2;
        sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        break;
    }
}

void ring_orbit_bolt_detonate_state(RingOrbitPillarSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingOrbitPillarVec4 scale;
    RingOrbitPillarVec4 color;
    RingOrbitPillarTarget *target;
    f32 radius;
    u8 se_slot;
    s32 i;

    target = spell->target;
    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;

    if (target != NULL) {
        se_slot = target->se_slot;
        target->active = 0;
        if (se_slot < 0x50U) {
            Sound_StopOrFadeSeSlot((s8)se_slot, 0);
        }

        for (i = 0; i < 0x18; i++) {
            effect_particle_extra.param_00 = 4.0f;
            effect_particle_params.life = 0x40;
            effect_particle_params.param_08 = 0;
            effect_particle_params.fade = 0x20;
            effect_particle_params.param_0C = 0xF423F;
            effect_particle_params.ctrl = 0;
            effect_particle_extra.param_10 = 0.02f;
            effect_particle_extra.color[2] = 4.0f;
            effect_particle_extra.color[1] = 4.0f;
            effect_particle_extra.color[0] = 4.0f;

            vel[0] = ((f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 6.2831854820251465f) + (-3.1415927410125732f);
            vel[1] = ((f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 6.2831854820251465f) + (-3.1415927410125732f);
            scale.vec[0] = 1.0f;
            scale.vec[1] = 1.0f;
            scale.vec[2] = 1.0f;
            color.vec[0] = 192.0f;
            color.vec[1] = 192.0f;
            color.vec[2] = 192.0f;
            effect_spawn_particle(0x22, 0x20, spell->pos, vel, scale.vec, color.vec);
        }

        for (i = 0; i < 4; i++) {
            Vector_Copy(spawn_pos, spell->pos);
            vel[0] = (f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 6.2831854820251465f;
            vel[1] = (f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 6.2831854820251465f;
            radius = (f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 20.0f;

            spawn_pos[0] -= (radius * cosf(vel[0])) * sinf(vel[1]);
            spawn_pos[1] -= radius * sinf(vel[0]);
            spawn_pos[2] -= (radius * cosf(vel[0])) * cosf(vel[1]);

            effect_particle_params.life = 0x1E;
            effect_particle_params.fade = 0x14;
            effect_particle_params.ctrl = 0;
            vel[0] = 0.0f;
            vel[1] = 0.0f;
            vel[2] = 0.0f;
            effect_particle_extra.param_10 = 0.0f;
            effect_particle_extra.color[0] = 192.0f;
            effect_particle_extra.color[1] = 192.0f;
            effect_particle_extra.color[2] = 192.0f;
            scale.vec[0] = 0.0f;
            scale.vec[1] = ((f32)(rand() & 0xFFFF) * RING_ORBIT_RAND_UNIT_SCALE * 4.0f) + 1.0f;
            scale.vec[2] = 1.0f;
            color.vec[0] = 0.0f;
            color.vec[1] = 0.0f;
            color.vec[2] = 0.0f;
            effect_spawn_particle(1, 0x10, spawn_pos, vel, scale.vec, color.vec);
        }
    }
}

void ring_pillar_bolt_init(RingOrbitPillarSpell *spell) {
    effect_w45_a_offset_pos_by_rot(spell, 96.0f);
    effect_w46_e_bind_spell_target(spell);
    spell->active_flag = 1;
    spell->timer = 0xAU;
    spell->sub_timer = 0;
    spell->state = 0;
}

void ring_pillar_bolt_charge_state(RingOrbitPillarSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 0;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0);
    }
    if (spell->timer < 2U) {
        sound_ops_a_play_se_3d(0x1F4, 0x3C006C, spell->pos, 2560.0f);
        spell->state = 1;
        spell->max_timer = 0xC9;
        spell->timer = 0xC9U;
    }
}

void ring_pillar_bolt_fly_state(RingOrbitPillarSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingOrbitPillarVec4 scale;
    RingOrbitPillarVec4 color;
    s32 hit_flags;

    scale = ring_bolt_trail_scale_vec4;
    color = ring_bolt_trail_color_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);
    hit_flags = effect_check_spell_hit(spell, 2, 0.0f);

    if (hit_flags != 0) {
        if ((hit_flags == 1 || hit_flags == 0x200) && ui_menu_effect_check_target_flag40(spell) == 0) {
            sound_ops_a_play_se_3d(0x205, 0x3C006C, spell->pos, 2560.0f);
            spell->timer = 0x79U;
            spell->state = 2;
            spell->active_flag = 0;
            return;
        }
        spell->timer = 1U;
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    vel[0] = 3.1415927410125732f - ((f32)(game_frame_counter & 0x3FU) * 6.2831854820251465f * 0.015625f);
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    effect_spawn_particle(0x1C, 0xA, spell->pos, vel, scale.vec, color.vec);
}

void ring_pillar_bolt_erupt_state(RingOrbitPillarSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingOrbitPillarVec4 scale;
    RingOrbitPillarVec4 color;
    f32 probe_max;
    f32 fade_alpha;
    f32 min_slice;
    f32 slice_t;
    f32 ring_scale;

    slice_t = ((f32)(spell->timer % 10U) * 0.025f) + (-1.0f);
    scale = wind_spell_unit_vec;
    color = ring_bolt_trail_color_vec4;

    if (spell->timer == 0x78U) {
        effect_w29_b_set_spell_faction(spell, 0);
    }

    fade_alpha = 1.0f;
    if (spell->timer < 0x1FU) {
        fade_alpha = (f32)spell->timer / 30.0f;
    }
    if (spell->timer >= 0x5AU) {
        min_slice = 1.0f - ((2.0f * (f32)(0x78U - spell->timer)) / 30.0f);
    } else {
        min_slice = -1.0f;
    }

    if ((ui_menu_effect_probe_max_a(spell, &probe_max) != 0) || (effect_w33_c_follow_target_center(spell) != 0)) {
        spell->timer = 1U;
        return;
    }

    for (; slice_t < 1.0f; slice_t += 0.25f) {
        if (slice_t < min_slice) {
            continue;
        }
        ring_scale = probe_max * ui_menu_effect_sin_acos_a(slice_t);
        effect_particle_params.life = 1;
        effect_particle_params.fade = 0;
        effect_particle_params.ctrl = 0;
        vel[0] = 1.5707963705062866f;
        vel[1] = 0.0f;
        vel[2] = 0.0f;
        scale.vec[0] = ring_scale;
        scale.vec[1] = ring_scale;
        scale.vec[2] = ring_scale;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[1] -= (slice_t * probe_max) * 25.0f;
        Vector_Scale(color.vec, color.vec, fade_alpha);
        effect_spawn_particle(0x17, 0xA, spawn_pos, vel, scale.vec, color.vec);
    }
}
