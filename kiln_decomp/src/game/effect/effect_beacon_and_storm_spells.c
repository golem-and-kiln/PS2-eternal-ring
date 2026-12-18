/* Beacon pillar, storm vortex burst, ground storm chain, and wave bolt spell handlers. */
#include "common.h"
#include "effect/effect_beacon_and_storm_spells.h"
#include <math.h>
#include <stdlib.h>

void effect_beacon_pillar_spell_update(EffectBeaconStormSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeaconStormVec4 work_scale;
    EffectBeaconStormVec4 work_color;
    f32 color_scale;
    f32 pulse;
    f32 modulated_color;
    f32 spark_radius;
    s32 hit_result;
    s32 angle_index;
    u32 phase;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0x4B0U) {
        if (ring_cast_e_check_ground_hit(spell) != 0) {
            spell->timer = 1U;
            return;
        }
        sound_ops_a_play_se_3d(0x206, 0x3C006C, spell->pos, 2560.0f);
    }

    color_scale = 1.0f;
    if (spell->timer >= 0x49DU) {
        color_scale = (f32)(0x4B0U - spell->timer) / 20.0f;
    } else if (spell->timer < 0x14U) {
        color_scale = (f32)spell->timer / 20.0f;
    }

    if ((spell->timer >= 0x14U) && (spell->timer < 0x49DU)) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit_result = effect_check_spell_hit(spell, 2, 1.2f);
        if (hit_result != 0) {
            if ((hit_result == 1) || (hit_result == 0x100) || (hit_result == 0x200)) {
                spell->timer = 0x79U;
                spell->state = 2;
                effect_w29_b_max_actor_mark(spell->target, 0x78);
            }
            return;
        }
    }

    effect_particle_params.ctrl.raw = 0U;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    work_vel[0] = 1.5707963705062866f;
    work_vel[1] = 0.0f;
    work_vel[2] = 0.0f;
    work_scale.vec[0] = 1.0f;
    work_scale.vec[1] = 1.0f;
    work_scale.vec[2] = 1.0f;

    menu_spell_get_palette_color(work_color.vec, 3, color_scale);
    phase = spell->timer % 120U;
    pulse = (sinf(((f32)phase / 120.0f) * 6.2831854820251465f) + 1.0f) * 0.5f;
    modulated_color = work_color.vec[1] * pulse;
    work_color.vec[0] = modulated_color;
    work_color.vec[1] = modulated_color;
    effect_spawn_particle(0x5A, 0xA, spell->pos, work_vel, work_scale.vec, work_color.vec);

    if (spell->timer == 0x4B0U) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x1E;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.ctrl.bytes[3] = 1;
        effect_particle_extra.param_00 = 1.0f;
        effect_particle_extra.param_04 = 1.0f;
        effect_particle_extra.param_08 = 0.0f;
        menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        work_vel[0] = 0.0f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = 1.0f;
        work_scale.vec[1] = 0.0f;
        work_scale.vec[2] = 1.0f;
        effect_spawn_particle(0x3A, 0xB, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer >= 0x492U) {
        spark_radius = ((f32)(rand() & 0xFFFF) * 0.000015258789f) * 75.0f;
        angle_index = rand() % 0x1000;
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x14;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 3.0f) + 1.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[2] -= spark_radius * sin_cos_table[angle_index + 0x400];
        work_pos[0] -= spark_radius * sin_cos_table[angle_index];
        work_vel[0] = 1.5707963705062866f;
        work_vel[1] = 0.0f;
        work_vel[2] = 0.0f;
        work_scale.vec[0] = 1.0f;
        work_scale.vec[1] = 1.0f;
        work_scale.vec[2] = 1.0f;
        menu_spell_get_palette_color(work_color.vec, 3, 1.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.5f);
        effect_spawn_particle(2, 0x14, work_pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void effect_storm_vortex_burst_update(EffectBeaconStormSpell *spell) {
    f32 work_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeaconStormVec4 work_scale;
    EffectBeaconStormVec4 work_color;
    f32 scale_yz;
    f32 angle_y;
    s32 life_offset;
    s32 i;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    if (spell->timer == 0x60U) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x1F6, 0x300040, spell->pos, 2560.0f);
    }

    if ((game_frame_counter & 1U) == 0U) {
        effect_particle_params.life = 0x18;
        effect_particle_params.fade = 0xC;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_extra.color[0] = 160.0f;
        effect_particle_extra.color[1] = 160.0f;
        effect_particle_extra.color[2] = 160.0f;
        Vector_Copy(work_pos, spell->pos);
        work_pos[0] = spell->pos[0] + (64.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 128.0f));
        work_pos[1] = spell->pos[1] - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 120.0f);
        work_pos[2] = spell->pos[2] + (64.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 128.0f));
        work_scale.vec[0] = 0.0f;
        work_color.vec[0] = 0.0f;
        work_color.vec[1] = 0.0f;
        work_color.vec[2] = 0.0f;
        scale_yz = (((f32)(rand() & 0xFFFF) * 0.000015258789f) / 1.5f) + 0.1f;
        work_scale.vec[1] = scale_yz;
        work_scale.vec[2] = scale_yz;
        effect_spawn_particle(0x21, 0x10, work_pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        sound_ops_a_play_se_3d(0x1F8, 0x3C006C, spell->pos, 2560.0f);

        for (i = 0; i < 6; i++) {
            life_offset = rand() % 32;
            effect_particle_params.ctrl.raw = 0U;
            effect_particle_extra.param_10 = 0.0f;
            work_scale.vec[0] = 0.0f;
            effect_particle_params.life = life_offset + 0x30;
            effect_particle_params.fade = life_offset + 0x2C;
            work_scale.vec[1] = (f32)(((f64)((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.0) + 6.0);
            Vector_Copy(work_pos, spell->pos);
            work_pos[0] -= 96.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 192.0f);
            work_pos[1] = (f32)((f64)work_pos[1] - ((f64)(((f32)(rand() & 0xFFFF) * 0.000015258789f) * 96.0f) + 64.0));
            work_pos[2] -= 96.0f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 192.0f);
            menu_spell_get_palette_color(work_color.vec, 4, 0.0f);
            menu_spell_get_palette_color(effect_particle_extra.color, 4,
                                         (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.5f) + 0.5f);
            work_vel[0] = 0.0f;
            work_vel[1] = 0.0f;
            work_vel[2] = 0.0f;
            effect_spawn_particle(0xC, 0x10, work_pos, work_vel, work_scale.vec, work_color.vec);
        }
    }

    if ((spell->timer >= 0x61U) && ((game_frame_counter & 1U) != 0U)) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0xF;
        effect_particle_params.param_08 = (s32)spell->timer;
        effect_particle_params.param_0C = (s32)spell->pos[1];
        effect_particle_extra.param_00 = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 12.0f) + 8.0f;
        effect_particle_extra.param_10 = (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 1.5f) + 0.25f;
        work_vel[0] = 1.5707963705062866f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 0.7853982f);
        angle_y = 3.1415927410125732f - (((f32)(rand() & 0xFFFF) * 0.000015258789f) * 6.2831854820251465f);
        if (angle_y > 3.1415927410125732f) {
            angle_y -= 6.2831854820251465f;
        } else if (angle_y < -3.1415927410125732f) {
            angle_y += 6.2831854820251465f;
        }
        work_vel[1] = angle_y;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_params.ctrl.bytes[3] = 1;
        work_scale.vec[0] = 0.0f;
        work_scale.vec[1] = 0.0f;
        work_scale.vec[2] = 0.0f;
        work_color.vec[0] = 64.0f;
        work_color.vec[1] = 64.0f;
        work_color.vec[2] = 64.0f;
        effect_particle_extra.color[0] = 128.0f;
        effect_particle_extra.color[1] = 128.0f;
        effect_particle_extra.color[2] = 128.0f;
        effect_spawn_particle(0x27, 0x1B, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }
}

void effect_ground_storm_chain_update(EffectBeaconStormSpell *spell) {
    if (spell->timer == 0xAU) {
        effect_particle_params.life = 2;
        effect_w29_b_spawn_spell(0xE, spell->pos, spell->rot, spell->kind, 0U);
    }

    if (spell->timer < 2U) {
        spell->max_timer = 0x42;
        spell->state = 1;
        spell->timer = 0x42U;
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x218, 0x3C006C, spell->pos, 2560.0f);
    }
}

void effect_ground_wave_bolt_update(EffectBeaconStormSpell *spell) {
    f32 work_vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    EffectBeaconStormVec4 work_scale;
    EffectBeaconStormVec4 work_color;

    work_scale = effect_scale_one_vec4;
    work_color = effect_color_128_vec4;

    effect_w33_c_find_spell_target(spell);
    Vector_Copy(effect_last_spawn_pos, spell->pos);
    if (effect_spell_move_ground_fn(spell) == 1U) {
        spell->timer = 1U;
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
        return;
    }

    effect_check_spell_hit(spell, 2, 0.9f);

    if ((spell->timer % 5U) == 0U) {
        work_vel[1] = spell->rot[1];
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl.raw = 0U;
        effect_particle_extra.param_00 = 4.0f;
        effect_particle_extra.param_04 = 3.0f;
        effect_particle_extra.param_08 = 0.0f;
        work_vel[0] = 0.0f;
        work_vel[2] = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.25f);
        menu_spell_get_palette_color(work_color.vec, 2, 0.25f);
        effect_spawn_particle(0x24, 0xB, spell->pos, work_vel, work_scale.vec, work_color.vec);

        effect_particle_extra.param_00 = 0.5f;
        effect_particle_extra.param_04 = 6.0f;
        effect_particle_extra.param_08 = 0.0f;
        menu_spell_get_palette_color(effect_particle_extra.color, 2, 0.0f);
        menu_spell_get_palette_color(work_color.vec, 2, 1.5f);
        effect_spawn_particle(0x24, 0xB, spell->pos, work_vel, work_scale.vec, work_color.vec);
    }

    if (spell->timer == 1U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
}
