/* Ring snare detonation, cure ailment-clear, and barrier status spell updates and VFX helpers. */
#include "common.h"
#include "ring/ring_status_spells.h"
#include <stdlib.h>

#define RING_STATUS_RAND_SCALE (1.0f / 65536.0f)

void ring_spell_snare_detonate(RingStatusSpell *spell) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingStatusVec4 flash_color;
    u32 timer;
    s32 hit_flags;

    flash_color = ring_snare_flash_color;

    if (spell->timer == 0xB4U) {
        ring_cast_c_calc_front_pos(spell, pos);
        ring_snare_spawn_vortex_fx(pos);
        ring_spell_snare_hide_actor(spell);
        sound_ops_a_play_se_3d(0x212, 0x36007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x1FF, 0x44007F, spell->pos, 2560.0f);
    }

    if (spell->timer == 0x69U) {
        ring_snare_spawn_detonate_fx(spell);
        ring_snare_spawn_shatter_fx(spell->pos);
        sound_ops_a_play_se_3d(0x1FF, 0x3C007F, spell->pos, 2560.0f);
        sound_ops_a_play_se_3d(0x216, 0x360070, spell->pos, 2560.0f);
    }

    if (spell->timer >= 0x5AU) {
        ring_spell_snare_show_actor(spell);
        ring_cast_c_spawn_charge_orb(spell, 1.0f);
    }

    timer = spell->timer;
    if ((u32)(timer - 0x59U) < 0x10U) {
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(0x69U - timer) * 0.0625f);
    } else if ((u32)(timer - 0x23U) < 0x36U) {
        effect_w33_c_spawn_camera_flash(flash_color.vec, (f32)(timer - 0x23U) * 0.015625f);
    }

    if (spell->timer == 0x69U) {
        Vector_Copy(effect_last_spawn_pos, spell->pos);
        hit_flags = effect_check_spell_hit(spell, 4, 3.0f);
        if ((hit_flags & 0x201) != 0) {
            sound_ops_a_play_se_3d(0x216, 0x340070, spell->pos, 2560.0f);
        }
    }
}

void ring_spell_cure_update(RingStatusSpell *spell) {
    RingStatusVec4 color;
    u32 timer;
    f32 blend;
    f32 inv_blend;
    f32 base_intensity;
    s32 i;

    color = map_spell_default_color;
    timer = spell->timer;

    if ((u32)(timer - 0x60U) < 0x11U) {
        color.vec[0] = 0.0f;
        color.vec[1] = 0.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x70U - timer) * 0.0625f);
    } else if ((u32)(timer - 0x40U) < 0x20U) {
        blend = (f32)(timer - 0x40U) * 0.03125f;
        inv_blend = 1.0f - blend;
        color.vec[0] = 0.0f;
        color.vec[1] = inv_blend * 24.0f;
        color.vec[2] = (inv_blend * 16.0f) + (blend * 32.0f);
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    } else if ((u32)(timer - 0x20U) < 0x20U) {
        blend = (f32)(timer - 0x20U) * 0.03125f;
        base_intensity = (1.0f - blend) * 32.0f;
        color.vec[0] = base_intensity;
        color.vec[1] = base_intensity + (blend * 24.0f);
        color.vec[2] = base_intensity + (blend * 16.0f);
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    } else {
        color.vec[0] = 32.0f;
        color.vec[1] = 32.0f;
        color.vec[2] = 32.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)timer * 0.03125f);
    }

    if ((u32)(spell->timer - 0x59U) < 0x10U) {
        ring_cure_spawn_sparkle_flash();
    }

    if (spell->timer == 0x20U) {
        for (i = 7; i >= 0; i--) {
            game_work_state.status_timers[i] = 0;
        }
    }
}

void ring_cure_spawn_particles(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingStatusVec4 scale;
    RingStatusVec4 color;
    f32 rand_scale;
    s32 i;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    for (i = 0; i < 8; i++) {
        effect_particle_params.life = 0x2D;
        effect_particle_params.fade = 0xF;
        rand_scale = (f32)((f64)((f32)(rand() & 0xFFFF) * RING_STATUS_RAND_SCALE) + 0.25);
        scale.vec[0] = rand_scale;
        scale.vec[1] = (f32)((f64)rand_scale * 0.75);
        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 16.0f);

        pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        pos[1] = (f32)(((rand() % 112) + 0x8E0) * 16);
        pos[2] = 1.67772e+07f;
        pos[3] = 0.0f;

        effect_particle_params.tag.raw = 0x6007E1859930B5C0ULL;
        effect_particle_extra.param_00 = 0.001f;
        effect_particle_extra.param_04 = 0.001f;
        effect_particle_extra.param_08 = 0.999f;
        effect_particle_extra.param_0C = 0.999f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
    }

    for (i = 0; i < 0x20; i++) {
        effect_particle_params.life = 0x3C;
        effect_particle_params.fade = 0x14;
        rand_scale = (f32)(((f64)((f32)(rand() & 0xFFFF) * RING_STATUS_RAND_SCALE) * 0.25) + ring_cure_particle_scale_min);
        scale.vec[0] = rand_scale;
        scale.vec[1] = (f32)((f64)rand_scale * 0.75);
        effect_particle_params.param_18 = 1;
        effect_particle_params.param_14 = 0;
        effect_particle_params.param_10 = (s32)(rand_scale * 64.0f);

        pos[0] = (f32)(((rand() % 640) + 0x6C0) * 16);
        pos[1] = (f32)(((rand() % 64) + 0x8E0) * 16);
        pos[2] = 1.67772e+07f;
        pos[3] = 0.0f;

        effect_particle_extra.param_08 = 0.749999f;
        effect_particle_extra.param_0C = 0.999999f;
        effect_particle_params.tag.raw = 0x6007C8059D30B140ULL;
        effect_particle_extra.param_00 = 0.5f;
        effect_particle_extra.param_04 = 0.5f;
        menu_spell_get_palette_color(color.vec, 4, 0.5f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
        effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
    }
}

void ring_cure_spawn_sparkle_flash(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingStatusVec4 scale;
    RingStatusVec4 color;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0x1E;
    scale.vec[0] = 0.0f;
    scale.vec[1] = ((f32)(rand() & 0xFFFF) * RING_STATUS_RAND_SCALE * 3.0f) + 1.0f;
    effect_particle_params.param_18 = 0;
    effect_particle_params.param_14 = 0;
    effect_particle_params.param_10 = 0;

    effect_particle_extra.param_00 = 1e-06f;
    effect_particle_extra.param_04 = 1e-06f;
    effect_particle_extra.param_08 = 0.999999f;
    effect_particle_extra.param_0C = 0.999999f;
    effect_particle_params.tag.raw = 0x6007E105DD40B5A0ULL;

    pos[2] = 1.67772e+07f;
    pos[3] = 0.0f;
    menu_spell_get_palette_color(color.vec, 3, 0.5f);
    menu_spell_get_palette_color(effect_particle_extra.color, 3, 0.5f);

    pos[0] = (2368.0f - ((f32)(rand() & 0xFFFF) * RING_STATUS_RAND_SCALE * 640.0f)) * 16.0f;
    pos[1] = (2160.0f - ((f32)(rand() & 0xFFFF) * RING_STATUS_RAND_SCALE * 224.0f)) * 16.0f;
    effect_spawn_particle(0x2A, 0x35, pos, vel, scale.vec, color.vec);
}

void ring_spell_barrier_update(RingStatusSpell *spell) {
    RingStatusVec4 color;
    u32 frame_count;

    color = map_spell_default_color;
    if (player_render_work.barrier_timer >= 0x6CC) {
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x708 - player_render_work.barrier_timer) / 60.0f);
    }

    frame_count = game_frame_counter;
    if (player_render_work.barrier_timer < 0x3C) {
        color.vec[0] = 8.0f;
        color.vec[1] = 8.0f;
        color.vec[2] = 4.0f;
        effect_w33_c_spawn_camera_flash(color.vec, (f32)spell->timer / 60.0f);
    }

    if (((frame_count + 0x10U) & 0x1FU) == 0) {
        ring_barrier_spawn_aura_pulse();
    }

    if (player_render_work.barrier_timer > 0) {
        spell->timer = 2;
    }
}

void ring_barrier_spawn_aura_pulse(void) {
    f32 pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingStatusVec4 scale;
    RingStatusVec4 color;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    effect_particle_params.life = 0x36;
    effect_particle_params.fade = 2;
    scale.vec[0] = 5.0f;
    scale.vec[1] = 5.0f;
    effect_particle_params.param_10 = 0x10;
    effect_particle_params.param_14 = 0;
    effect_particle_params.param_18 = 0;
    effect_particle_params.tag.raw = 0x6007D7059930B3F0ULL;

    pos[0] = 32768.0f;
    pos[1] = 38144.0f;
    pos[2] = 1.67772e+07f;
    pos[3] = 0.0f;

    effect_particle_extra.param_00 = 0.001f;
    effect_particle_extra.param_04 = 0.001f;
    effect_particle_extra.param_08 = 0.999f;
    effect_particle_extra.param_0C = 0.999f;
    menu_spell_get_palette_color(color.vec, 1, 0.8f);
    menu_spell_get_palette_color(effect_particle_extra.color, 1, 0.8f);
    effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
}
