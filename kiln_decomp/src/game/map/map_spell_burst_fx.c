/* Map cure/heal B and sky/pillar spell burst effects, camera flashes, and particle emitters. */
#include "common.h"
#include "map/map_spell_burst_fx.h"
#include <stdlib.h>

void map_cure_b_spawn_burst_particles(void) {
    static const f32 ring_scales[3] = {4.0f, 8.0f, 10.0f};
    static const f32 palette_scales[3] = {0.5f, 0.35f, 0.2f};
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapBurstVfxVec4 scale;
    MapBurstVfxVec4 color;
    s32 i;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;
    effect_particle_params.param_08 = 0x3C;
    effect_particle_params.param_0C = 0x1E;
    effect_particle_params.param_18 = 0;
    effect_particle_extra.param_00 = 1e-06f;
    effect_particle_extra.param_04 = 1e-06f;
    effect_particle_extra.param_08 = 0.999999f;
    effect_particle_extra.param_0C = 0.999999f;
    effect_particle_params.param_10 = 0;
    effect_particle_params.param_14 = 0;
    effect_particle_params.hdr.raw = 0x6007E105DD40B5A0ULL;
    pos[0] = 32768.0f;
    pos[1] = 32768.0f;
    pos[2] = 1.67772e+07f;
    pos[3] = 0.0f;

    for (i = 0; i < 3; i++) {
        scale.vec[0] = 0.0f;
        scale.vec[1] = ring_scales[i];
        menu_spell_get_palette_color(color.vec, 3, palette_scales[i]);
        menu_spell_get_palette_color(effect_particle_extra.color, 3, palette_scales[i]);
        effect_spawn_particle(0x2A, 0x35, pos, vel, scale.vec, color.vec);
    }
}

void map_cure_b_update_flash(MapBurstSpellEffect *spell) {
    MapBurstVfxVec4 color;

    color = map_spell_default_color;
    if ((u32)(spell->timer - 0x40U) < 0x11U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x50U - spell->timer) * 0.0625f);
    }
    if (spell->timer < 0x40U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 24.0f;
        color.vec[2] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer * 0.015625f);
    }
}

void map_heal_b_spell_update(MapBurstSpellEffect *spell) {
    MapBurstVfxVec4 color;

    color = map_spell_default_color;
    if ((u32)(spell->timer - 0x2CU) < 0x11U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x3CU - spell->timer) * 0.0625f);
    }
    if (spell->timer < 0x2CU) {
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer / 44.0f);
    }
    if (spell->timer == 0x3CU) {
        player_add_hp((libdev_calc_base_element_damage(sound_player_base_stats.resist_table, spell->elem_powers) * 32) / 10);
    }
}

void map_heal_b_spawn_particles(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapBurstVfxVec4 scale;
    MapBurstVfxVec4 color;
    f32 rand_scale;
    s32 i;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;
    for (i = 0; i < 8; i++) {
        effect_particle_params.param_08 = 0x2D;
        effect_particle_params.param_0C = 0xF;
        rand_scale = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 0.25);
        scale.vec[0] = rand_scale;
        scale.vec[1] = (f32)((f64)rand_scale * 0.75);
        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 16.0f);
        pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        pos[1] = (f32)(((rand() % 112) + 0x8E0) * 16);
        pos[2] = 1.67772e+07f;
        pos[3] = 0.0f;
        effect_particle_params.hdr.raw = 0x6007E1859930B5C0ULL;
        effect_particle_extra.param_00 = 0.001f;
        effect_particle_extra.param_04 = 0.001f;
        effect_particle_extra.param_08 = 0.999f;
        effect_particle_extra.param_0C = 0.999f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
    }

    for (i = 0; i < 32; i++) {
        effect_particle_params.param_08 = 0x3C;
        effect_particle_params.param_0C = 0x14;
        rand_scale = (f32)((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.5 + 0.25);
        scale.vec[0] = rand_scale;
        scale.vec[1] = (f32)((f64)rand_scale * 0.75);
        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 20.0f);
        pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        pos[1] = (f32)(((rand() % 64) + 0x8E0) * 16);
        pos[2] = 1.67772e+07f;
        pos[3] = 0.0f;
        effect_particle_extra.param_08 = 0.749999f;
        effect_particle_extra.param_0C = 0.999999f;
        effect_particle_params.hdr.raw = 0x6007C8059D30B140ULL;
        effect_particle_extra.param_00 = 0.5f;
        effect_particle_extra.param_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x59, 0x35, pos, vel, scale.vec, color.vec);
    }
}

void map_spell_sky_burst(MapBurstSpellEffect *spell) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    MapBurstVfxVec4 scale;
    MapBurstVfxVec4 color;
    f32 progress;
    f32 drop_offset;

    scale = map_sky_burst_scale_vec4;
    color = effect_color_128_vec4;
    progress = (f32)spell->timer / 92.0f;
    drop_offset = (1.0f - progress) * 600.0f;
    menu_spell_clear_extra(spell);

    if ((spell->timer & 3U) == 0U) {
        Vector_Copy(pos, spell->pos);
        pos[1] -= drop_offset;
        effect_particle_params.hdr.life_fade.life = 0xC;
        effect_particle_params.hdr.life_fade.fade = 6;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        menu_spell_get_palette_color(color.vec, 2, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 2, 1.0f);
        vel[0] = 1.5707963705062866f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 12.0f;
        effect_spawn_particle(0x2A, 0x12, pos, vel, scale.vec, color.vec);

        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.0f);
        vel[0] = 0.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 8.0f;
        effect_spawn_particle(0x29, 0x12, pos, vel, scale.vec, color.vec);
    }

    effect_particle_params.hdr.life_fade.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.hdr.life_fade.fade = 0;
    menu_spell_get_palette_color(color.vec, 4, 1.25f);
    Vector_Scale(color.vec, color.vec, progress);
    scale.vec[0] = 2.75f;
    scale.vec[1] = 2.75f;
    scale.vec[2] = 2.75f;
    effect_spawn_particle(0x75, 0xA, spell->pos, spell->rot, scale.vec, color.vec);
}

void map_spell_pillar_beam_step(MapBurstSpellEffect *spell) {
    f32 fade_in;
    f32 beam_progress;

    if (spell->timer == 0xB4U) {
        sound_ops_a_play_se_3d(0x206, 0x3C0060, spell->pos, 2560.0f);
    }
    if (spell->timer >= 0x78U) {
        fade_in = (f32)(0xB4U - spell->timer) / 60.0f;
        beam_progress = (f32)(spell->timer - 0x78U) / 60.0f;
        ring_pillar_vfx_emit_spin_ring(spell, fade_in, beam_progress);
        ring_cast_d_spawn_aura_pulse(spell, (f32)((1.0 - (f64)beam_progress) * 0.5));
    } else if (spell->timer >= 0x3CU) {
        ring_cast_d_spawn_aura_pulse(spell, 0.5f);
    } else {
        ring_cast_d_spawn_aura_pulse(spell, (f32)(((f64)((f32)(0x3CU - spell->timer) / 60.0f) + 1.0) * 0.5));
    }
    if (spell->timer == 1U) {
        spell->state = 1;
        spell->timer = 0xB5U;
        ring_pillar_vfx_spawn_ground_core(spell);
        map_spell_pillar_hide_target(spell);
        map_spell_pillar_sync_target(spell);
        sound_ops_a_play_se_3d(0x1F4, 0x2B007F, spell->pos, 2560.0f);
    }
}
