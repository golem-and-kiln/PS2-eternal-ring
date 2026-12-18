/* Map pillar, drop, and vortex spell phase updates for swirl, descent, orb burst, and dissipation. */
#include "common.h"
#include "map/map_spell_phases.h"
#include <math.h>

void map_spell_pillar_swirl(MapSpellInstance *spell) {
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);

    if (spell->timer == 0xA5U) {
        ring_cast_d_spawn_pillar_burst(spell);
    }
    if ((u32)(spell->timer - 0x64U) < 0x41U) {
        ring_cast_d_spawn_swirl_particle(spell, ((f32)(0xA5U - spell->timer) / 65.0f) * 512.0f);
    }
    if (spell->timer == 0x3CU) {
        sound_ops_a_play_se_3d(0x212, 0x37006C, spell->pos, 2560.0f);
    }
    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x25U;
    }
}

void map_spell_pillar_impact(MapSpellInstance *spell) {
    map_spell_pillar_sync_target(spell);
    ring_cast_d_spawn_aura_pulse(spell, 1.0f);

    if ((spell->timer & 3U) == 0U) {
        ring_pillar_vfx_spawn_homing_bolt(spell, ((0x24 - (s32)spell->timer) << 6) + 0x800);
        ring_pillar_vfx_spawn_homing_bolt(spell, ((s32)spell->timer - 4) << 6);
    }
    if (spell->timer == 4U) {
        player_emit_pillar_burst_flash(spell);
        sound_ops_a_play_se_3d(0x202, 0x3C007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x204, 0x300060, spell->pos, 2560.0f);
    }
    if (spell->timer == 1U) {
        spell->state = 3;
        spell->timer = 0x81U;
    }
}

void map_spell_pillar_flash(MapSpellInstance *spell) {
    MapSpellVec4 flash_color;
    f32 pulse_scale;
    s32 hit_result;

    flash_color = effect_color_128_vec4;
    if (spell->timer >= 0x41U) {
        map_spell_pillar_sync_target(spell);
    }
    if (spell->timer >= 0x60U) {
        ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    }
    if ((u32)(spell->timer - 0x41U) < 0x20U) {
        flash_color.vec[0] = 128.0f;
        flash_color.vec[1] = 128.0f;
        flash_color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(0x60U - spell->timer) * 0.03125f);
        ring_cast_d_spawn_aura_pulse(spell, 1.0f);
    } else if (spell->timer < 0x41U) {
        pulse_scale = (f32)spell->timer * 0.015625f;
        flash_color.vec[0] = 128.0f;
        flash_color.vec[1] = 128.0f;
        flash_color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(flash_color.vec, pulse_scale);
        ring_cast_d_spawn_aura_pulse(spell, pulse_scale);
    }
    if (spell->timer == 0x40U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit_result = effect_check_spell_hit(spell, 4, 3.0f);
        if (hit_result != 0 && (hit_result & 0x201) != 0) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }
}

void map_spell_drop_descend(MapSpellInstance *spell) {
    MapSpellVec4 flash_color;
    f32 phase;
    f32 offset_y;
    s32 hit_result;

    flash_color = effect_color_128_vec4;
    if (spell->timer == 0x13CU) {
        spell->se_slot = (s8)sound_ops_a_play_se_3d_loop(0x217, 0x3C006C, spell->pos, 2560.0f);
    } else if (spell->timer == 0x10U) {
        Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    }
    if (spell->timer >= 0x11U) {
        phase = ((f32)(spell->timer - 0x10U) / 300.0f) * 6.2831854820251465f - 1.5707963705062866f;
        offset_y = (sinf(phase) + 1.0f) * 384.0f;
        map_spell_drop_offset_target(spell, offset_y);
        ring_cast_h_spawn_glow_a(spell, 1.0f);
    }
    if (spell->timer == 0x30U) {
        sound_ops_a_play_se_3d(0x212, 0x42005C, spell->pos, 2560.0f);
    }
    if (spell->timer < 0x20U) {
        flash_color.vec[0] = 128.0f;
        flash_color.vec[1] = 128.0f;
        flash_color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(0x20U - spell->timer) * 0.03125f);
    }
    if (spell->timer < 0x10U) {
        ring_aura_fx_spawn_slash_sparks(spell);
        ring_aura_fx_emit_crescent_pair(spell);
    }
    if (spell->timer == 0x10U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit_result = effect_check_spell_hit(spell, 4, 3.0f);
        if (hit_result != 0 && (hit_result & 0x201) != 0) {
            sound_ops_a_play_se_3d(0x1F5, 0x3C006C, spell->pos, 2560.0f);
        }
    }
    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0x41U;
    }
}

void map_spell_vortex_ascend(MapSpellInstance *spell) {
    MapSpellVec4 orb_color;
    f32 rise;
    f32 rg_level;

    orb_color = effect_color_128_vec4;
    if (spell->timer < 0x14U) {
        rise = (f32)(0x14U - spell->timer);
        rg_level = (rise * 223.0f) / 20.0f + 32.0f;
        orb_color.vec[0] = rg_level;
        orb_color.vec[1] = rg_level;
        orb_color.vec[2] = (rise * 127.0f) / 20.0f + 128.0f;
        map_vortex_emit_core_glow(spell, spell->param_a, spell->param_b, 0.4f);
        spell->param_b += 2.5f;
        map_vortex_emit_orbit_sparks(spell);
    } else {
        orb_color.vec[0] = 32.0f;
        orb_color.vec[1] = 32.0f;
        orb_color.vec[2] = 128.0f;
    }
    ring_cast_h_spawn_orb_a(spell, orb_color.vec);
    if (spell->timer == 1U) {
        spell->state = 2;
        spell->timer = 0xA1U;
    }
}

void map_spell_vortex_burst(MapSpellInstance *spell) {
    MapSpellVec4 orb_color;
    MapSpellVec4 flash_color;

    orb_color = effect_color_255_128_vec4;
    flash_color = effect_color_128_vec4;
    ring_cast_h_spawn_orb_a(spell, orb_color.vec);
    ring_spell_snare_release_target(spell);
    map_vortex_emit_core_glow(spell, spell->param_a, spell->param_b, 0.4f);
    map_vortex_emit_orbit_sparks(spell);

    if (spell->timer == 0x91U) {
        ring_cast_h_spawn_rings_a(spell);
        sound_ops_a_play_se_3d(0x215, 0x37007F, spell->pos, 2560.0f);
    }
    if ((u32)(spell->timer - 0x91U) < 3U) {
        ring_aura_fx_spawn_ring_burst(spell);
    }
    if (spell->timer == 0x91U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        effect_check_spell_hit(spell, 4, 3.0f);
    }
    if (spell->timer == 0xA0U) {
        sound_ops_a_play_se_3d(0x212, 0x48005C, spell->pos, 2560.0f);
    } else if (spell->timer == 0x5AU) {
        sound_ops_a_play_se_3d(0x211, 0x480058, spell->pos, 2560.0f);
    }
    if (spell->timer < 0x21U) {
        flash_color.vec[0] = 128.0f;
        flash_color.vec[1] = 128.0f;
        flash_color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(0x20U - spell->timer) * 0.03125f);
    }
    if (spell->timer == 1U) {
        spell->state = 3;
        spell->timer = 0x80U;
    }
}

void map_spell_vortex_dissipate(MapSpellInstance *spell) {
    MapSpellVec4 orb_color;
    MapSpellVec4 flash_color;
    f32 fade_val;
    f32 timer_f;

    orb_color = effect_color_255_128_vec4;
    flash_color = effect_color_128_vec4;
    if (spell->timer < 0x40U) {
        fade_val = (f32)spell->timer * 4.0f;
    } else {
        fade_val = 255.0f;
    }
    orb_color.vec[0] = fade_val;
    orb_color.vec[1] = fade_val;
    orb_color.vec[2] = fade_val;
    ring_cast_h_spawn_orb_a(spell, orb_color.vec);

    if (spell->timer >= 0x40U) {
        flash_color.vec[0] = 128.0f;
        flash_color.vec[1] = 128.0f;
        flash_color.vec[2] = 128.0f;
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(spell->timer - 0x40U) * 0.015625f);
        map_vortex_emit_orbit_sparks(spell);
    }

    timer_f = (f32)spell->timer;
    flash_color.vec[0] = (timer_f * 223.0f) * 0.0078125f + 32.0f;
    flash_color.vec[1] = flash_color.vec[0];
    flash_color.vec[2] = (timer_f * 127.0f) * 0.0078125f + 128.0f;
    map_vortex_emit_core_glow(spell, spell->param_a, spell->param_b, 0.4f);
    spell->param_a -= 32.0f;
    spell->param_b *= 0.95f;
    map_vortex_emit_orbit_sparks(spell);
}
