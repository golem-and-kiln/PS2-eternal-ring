/* Spinning multi-ring orb, aura burst, and trailing bolt spell update handlers. */
#include "common.h"
#include "effect/effect_orb_ring_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_spinning_orb_spell_update(EffectOrbRingSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectOrbRingVec4 work_scale;
    EffectOrbRingVec4 work_color;
    f32 bob_offset;
    f32 core_scale_x;
    f32 ring_tint;
    f32 ring_brightness;
    f32 ring_scale;

    (void)rand();
    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    Vector_Copy(effect_last_spawn_pos, spell->pos);

    if (spell->timer >= 0x123U) {
        effect_spell_state_funcs[0](spell);
    }

    bob_offset = sinf(((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f) * 0.5f;
    spell->pos[1] += bob_offset;

    spell->orbit_angle_x += 0.012271846644580364f;
    if (spell->orbit_angle_x > 3.1415927410125732f) {
        spell->orbit_angle_x -= 6.2831854820251465f;
    }

    spell->orbit_angle_y += 0.02454369328916073f;
    if (spell->orbit_angle_y > 3.1415927410125732f) {
        spell->orbit_angle_y -= 6.2831854820251465f;
    }

    if (spell->timer >= 0x1FU) {
        effect_particle_params.life = 4;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.color[1] = 128.0f;
        effect_particle_extra.color[2] = 80.0f;

        core_scale_x = (f32)(((f64)sinf(((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f) * 0.25) + 2.0);
        work_scale.vec[0] = core_scale_x;
        work_scale.vec[1] = core_scale_x * 0.5f;
        work_color.vec[0] = (sinf(((f32)(game_frame_counter & 0xFU) * 0.0625f) * 6.2831854820251465f) * 32.0f) + 128.0f;
        ring_tint = (sinf(((f32)(game_frame_counter & 0x1FU) * 0.03125f) * 6.2831854820251465f) * 32.0f) + 32.0f;
        work_color.vec[1] = ring_tint;
        work_color.vec[2] = ring_tint;
        effect_spawn_particle(0x22, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        ring_scale = 1.0f;
    } else {
        effect_particle_params.life = 4;
        effect_particle_params.fade = 1;
        effect_particle_params.ctrl = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[2] = 0.0f;

        work_scale.vec[0] = (f32)spell->timer * 0.066f;
        work_scale.vec[1] = 0.0f;
        work_color.vec[0] = (sinf(((f32)(game_frame_counter & 0xFU) * 0.0625f) * 6.2831854820251465f) * 32.0f) + 128.0f;
        ring_tint = (sinf(((f32)(game_frame_counter & 0x1FU) * 0.03125f) * 6.2831854820251465f) * 32.0f) + 32.0f;
        work_color.vec[1] = ring_tint;
        work_color.vec[2] = ring_tint;
        effect_spawn_particle(0x22, 0x10, spell->pos, spell->rot, work_scale.vec, work_color.vec);

        ring_scale = (f32)spell->timer / 30.0f;
    }

    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0U;
    work_vel[0] = spell->orbit_angle_x;
    work_vel[1] = spell->orbit_angle_y;
    work_vel[2] = ((f32)(game_frame_counter & 0x3FU) * 0.015625f) * 6.2831854820251465f;
    ring_brightness = (sinf(((f32)(game_frame_counter & 0xFU) * 0.0625f) * 6.2831854820251465f) * 32.0f) + 128.0f;
    work_scale.vec[0] = ring_scale;
    work_scale.vec[1] = ring_scale;
    work_scale.vec[2] = ring_scale;
    work_color.vec[0] = ring_brightness;
    work_color.vec[1] = ring_brightness;
    work_color.vec[2] = ring_brightness;
    effect_spawn_particle(0x1F, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0U;
    work_vel[0] = 0.0f;
    work_vel[1] = -spell->orbit_angle_x;
    work_vel[2] = -spell->orbit_angle_y;
    effect_spawn_particle(0x1F, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);

    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0U;
    work_vel[0] = -spell->orbit_angle_y;
    work_vel[1] = -spell->orbit_angle_x;
    work_vel[2] = ((f32)(game_frame_counter & 0x7FU) * 0.0078125f) * 6.2831854820251465f;
    effect_spawn_particle(0x1F, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);

    if ((spell->timer >= 0x1FU) && (effect_check_spell_hit(spell, 2, 1.0f) != 0)) {
        spell->timer = 0x3DU;
        spell->state = 2;
    }
}

void effect_aura_burst_spell_update(EffectOrbRingSpell *spell) {
    f32 floor_y;

    if (spell->timer == 0x2DU) {
        if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
            spell->pos[1] = floor_y;
        }
        sound_ops_a_play_se_3d(0x1FA, 0x3C006C, spell->pos, 4096.0f);
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);

    if (spell->timer >= 0x1FU) {
        effect_check_spell_hit(spell, 4, 1.0f);
    }

    player_emit_aura_burst_particles(spell);
    ring_emit_helix_burst_particles(spell);
    ring_seal_spawn_floor_wave(spell);
}

void effect_trail_bolt_spell_update(EffectOrbRingSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectOrbRingVec4 work_scale;
    EffectOrbRingVec4 work_color;
    EffectOrbRingSpell *child_spell;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0xD2U) {
        effect_particle_params.life = 3;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1770, 0x3C006C, spell->pos, 2560.0f);
    }

    if (spell->timer >= 0xC9U) {
        return;
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }

    if (spell->timer < 2U) {
        return;
    }

    Vector_Copy(effect_last_spawn_pos, spell->pos);
    effect_spell_state_funcs[0](spell);

    if (effect_check_spell_hit(spell, 2, 1.0f) != 0) {
        child_spell = effect_w29_b_spawn_spell(0x22, spell->pos, spell->rot, spell->kind, spell->flags);
        spell->timer = 1U;
        child_spell->meta = spell->meta;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        return;
    }

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0U;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    work_scale.vec[0] = 0.5f;
    work_scale.vec[1] = 0.5f;
    work_scale.vec[2] = 1.0f;
    menu_spell_get_palette_color(work_color.vec, 3, 1.25f);
    effect_spawn_particle(0x1E, 0xA, spell->pos, spell->rot, work_scale.vec, work_color.vec);

    effect_particle_params.life = 0x40;
    effect_particle_params.fade = 0x10;
    effect_particle_params.param_08 = 0;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl = 0U;
    effect_particle_extra.param_00 = 4.0f;
    effect_particle_extra.param_10 = 0.06f;
    effect_particle_extra.color[0] = 4.0f;
    effect_particle_extra.color[1] = 4.0f;
    effect_particle_extra.color[2] = 4.0f;
    effect_calc_random_rear_offset(spell, work_pos, work_vel);
    menu_spell_get_palette_color(work_color.vec, 3, 0.2f);
    work_scale.vec[0] = 2.0f;
    work_scale.vec[1] = 2.0f;
    work_scale.vec[2] = 2.0f;
    effect_spawn_particle(0xA, 0x20, work_pos, work_vel, work_scale.vec, work_color.vec);

    if ((game_frame_counter & 3U) == 0U) {
        effect_particle_params.life = 0xC;
        effect_particle_params.fade = 3;
        effect_particle_params.ctrl = 0U;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.18479956686496735f;
        effect_particle_extra.color[0] = 32.0f;
        effect_particle_extra.color[1] = 32.0f;
        effect_particle_extra.color[2] = 32.0f;
        menu_spell_get_palette_color(work_color.vec, 3, 1.0f);
        work_scale.vec[0] = 0.5f;
        work_scale.vec[1] = 3.0f;
        Vector_Copy(work_vel, spell->rot);
        work_vel[2] = ((f32)(spell->timer % 7U) / 7.0f) * 6.2831854820251465f;
        effect_spawn_particle(0x1E, 0x12, spell->pos, spell->rot, work_scale.vec, work_color.vec);
    }
}

void effect_calc_random_rear_offset(EffectOrbRingSpell *spell, f32 *out_pos, f32 *out_rot) {
    f32 rand_angle;
    s32 table_idx;
    f32 rot_x;
    f32 rot_y;
    s32 idx_x;
    s32 idx_y;
    f32 cos_x;

    rand_angle = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.2831854820251465f);
    table_idx = (s32)((rand_angle * 4096.0f) / 6.2831854820251465f) & 0xFFF;

    rot_x = -spell->rot[0] - (sin_cos_table[table_idx] * 1.5707963705062866f);
    rot_y = (spell->rot[1] + 3.1415927410125732f) - (sin_cos_table[table_idx + 0x400] * 1.5707963705062866f);

    if (rot_x > 3.1415927410125732f) {
        rot_x -= 6.2831854820251465f;
    } else if (rot_x < -3.1415927410125732f) {
        rot_x += 6.2831854820251465f;
    }

    if (rot_y > 3.1415927410125732f) {
        rot_y -= 6.2831854820251465f;
    } else if (rot_y < -3.1415927410125732f) {
        rot_y += 6.2831854820251465f;
    }

    out_rot[0] = rot_x;
    out_rot[1] = rot_y;

    idx_x = (s32)((rot_x * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    idx_y = (s32)((rot_y * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    cos_x = sin_cos_table[idx_x + 0x400];

    out_pos[0] = spell->pos[0] - ((cos_x * 32.0f) * sin_cos_table[idx_y]);
    out_pos[1] = spell->pos[1] - (sin_cos_table[idx_x] * 32.0f);
    out_pos[2] = spell->pos[2] - ((cos_x * 32.0f) * sin_cos_table[idx_y + 0x400]);
}
