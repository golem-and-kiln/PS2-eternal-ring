/* Player spell explosion bursts, screen flash/flare, beam arc, and target search helpers. */
#include "common.h"
#include "player/player_spell_fx.h"
#include <stdlib.h>

static PlayerSpellFxSlot *player_spell_find_nearest_team_slot(PlayerSpellFxSlot *self, s32 team) {
    f32 dist;
    f32 best_dist = 1e+09f;
    s32 best_index = -1;
    s32 slot_index;
    PlayerSpellFxSlot *slot = menu_spell_slots;

    for (slot_index = 0; slot_index < 0x200; slot_index += 1, slot += 1) {
        if (slot->active == 0) {
            continue;
        }
        if ((s32)((slot->flags & 0x300U) >> 8) != team) {
            continue;
        }
        if (slot == self) {
            continue;
        }
        if (slot->meta == NULL || slot->meta->enabled == 0) {
            continue;
        }
        if (effect_check_target_in_view(slot, &dist) == 0 && dist < best_dist) {
            best_dist = dist;
            best_index = slot_index;
        }
    }

    if (best_index == -1) {
        return NULL;
    }
    return &menu_spell_slots[best_index];
}

void player_spell_emit_explosion_burst(PlayerSpellFxSlot *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSpellFxVec4 scale;
    PlayerSpellFxVec4 color;
    f32 *spell_pos;
    s32 loop_idx;
    s32 rand_val;
    s32 life_offset;
    s32 variant;
    f32 yaw;
    f32 scale_val;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    spell_pos = spell->pos;

    Sound_StopOrFadeSeSlot(spell->se_slot, 0);
    sound_ops_a_play_se_3d(0x1FF, 0x3C006C, spell_pos, 2560.0f);

    for (loop_idx = 3; loop_idx >= 0; loop_idx -= 1) {
        rand_val = rand();
        life_offset = rand_val % 32;
        effect_particle_extra.param_10 = 0.0f;
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = life_offset + 0x30;
        effect_particle_params.fade = life_offset + 0x2C;
        scale.vec[0] = 0.0f;
        scale.vec[1] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 6.0) + 6.0);

        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= 96.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f);
        spawn_pos[1] = (f32)((f64)spawn_pos[1] - ((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 96.0f) + 64.0));
        spawn_pos[2] -= 96.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 192.0f);

        menu_spell_get_palette_color(color.vec, 4, 0.0f);
        menu_spell_get_palette_color(effect_particle_extra.color, 4,
                                     ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.5f) + 0.5f);
        spawn_rot[2] = 0.0f;
        spawn_rot[1] = 0.0f;
        spawn_rot[0] = 0.0f;
        effect_spawn_particle(0xC, 0x10, spawn_pos, spawn_rot, scale.vec, color.vec);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.param_0C = (s32)spell->pos[1];
    effect_particle_params.life = 0x3C;
    effect_particle_params.fade = 0xF;
    ((volatile PlayerSpellFxCtrlBits *)&effect_particle_params.ctrl)->attr_flag_bit4 = 1;
    effect_particle_params.param_08 = 0;

    for (loop_idx = 7; loop_idx >= 0; loop_idx -= 1) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 4.0f;
        spawn_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.7853982f) + 0.3926991f;
        yaw = (spell->rot[1] - 0.7853982f) + ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5707963705062866f);
        if (yaw > 3.1415927410125732f) {
            yaw -= 6.2831854820251465f;
        } else if (yaw < -3.1415927410125732f) {
            yaw += 6.2831854820251465f;
        }
        spawn_rot[1] = yaw;

        spawn_pos[1] = spell->pos[1] - 25.0f;
        spawn_pos[0] = spell->pos[0] + (32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f));
        spawn_pos[2] = spell->pos[2] + (32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f));

        variant = rand();
        scale_val = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) + 1.5f;
        color.vec[2] = 128.0f;
        color.vec[1] = 128.0f;
        color.vec[0] = 128.0f;
        effect_particle_extra.color[2] = 0.0f;
        effect_particle_extra.color[1] = 0.0f;
        effect_particle_extra.color[0] = 0.0f;
        effect_particle_extra.param_10 = 0.0f;
        scale.vec[2] = scale_val;
        scale.vec[0] = scale_val;
        scale.vec[1] = scale_val;
        effect_spawn_particle((variant % 2) + 0x66, 0x21, spawn_pos, spawn_rot, scale.vec, color.vec);
    }

    effect_particle_params.life = 0x20;
    effect_particle_params.fade = 8;
    effect_particle_params.param_0C = (s32)spell->pos[1];
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 0.75f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.02f);

    for (loop_idx = 0x13; loop_idx >= 0; loop_idx -= 1) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f) + 6.0f;
        spawn_pos[1] = spell->pos[1] - 25.0f;
        spawn_pos[0] = spell->pos[0] + (32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f));
        spawn_pos[2] = spell->pos[2] + (32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f));
        spawn_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.7853982f) + 0.3926991f;
        spawn_rot[2] = 0.0f;
        spawn_rot[1] = (spell->rot[1] - 0.7853982f) + ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 1.5707963705062866f);
        effect_spawn_particle(0x57, 0x20, spell_pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_spell_screen_flash_update(PlayerSpellFxSlot *spell) {
    PlayerSpellFxVec4 color;
    s32 fx_timer;

    color = player_spell_flash_color_vec4;
    fx_timer = player_render_work.screen_fx_timer;
    if (fx_timer >= 0x1A4) {
        effect_w33_c_spawn_camera_flash(color.vec, (f32)(0x1E0 - fx_timer) / 60.0f);
    } else if (fx_timer < 0x3C) {
        effect_w33_c_spawn_camera_flash(color.vec, (f32)fx_timer / 60.0f);
    } else {
        effect_w33_c_spawn_camera_flash(color.vec, 1.0f);
    }

    if ((game_frame_counter & 0x1FU) == 0) {
        player_spell_spawn_screen_flare();
    }
    if (player_render_work.screen_fx_timer != 0) {
        spell->timer = 2U;
    }
}

void player_spell_spawn_screen_flare(void) {
    f32 pos[4] = { 32768.0f, 38144.0f, 16777200.0f, 0.0f };
    f32 vel[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSpellFxVec4 scale;
    PlayerSpellFxVec4 color;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;

    effect_particle_params.param_08 = 0x36;
    effect_particle_params.param_0C = 2;
    scale.vec[0] = 5.0f;
    scale.vec[1] = 5.0f;
    effect_particle_params.param_10 = 0x10;
    effect_particle_params.param_18 = 0;
    effect_particle_params.param_14 = 0;
    /* 0x6007D7059930B3F0 packed into life/fade */
    effect_particle_params.life = (s32)0x9930B3F0;
    effect_particle_params.fade = 0x6007D705;

    effect_particle_extra.param_00 = 0.001f;
    effect_particle_extra.param_04 = 0.001f;
    effect_particle_extra.param_08 = 0.999f;
    effect_particle_extra.param_0C = 0.999f;

    menu_spell_get_palette_color(color.vec, 4, 0.8f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.8f);
    effect_spawn_particle(0x69, 0x35, pos, vel, scale.vec, color.vec);
}

PlayerSpellFxSlot *player_spell_find_nearest_homing_target(PlayerSpellFxSlot *self, s32 team) {
    return player_spell_find_nearest_team_slot(self, team);
}

void player_spell_emit_beam_arc(f32 *pos_a, f32 *pos_b) {
    f32 work_vec[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerSpellFxVec4 scale;
    PlayerSpellFxVec4 color;
    f32 dist;

    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;

    dist = Vec_Distance3D(pos_a, pos_b);
    effect_particle_extra.param_00 = dist;
    if (!(dist < 50.0f)) {
        effect_particle_extra.param_04 = pos_b[0];
        effect_particle_extra.param_08 = pos_b[1];
        effect_particle_extra.param_0C = pos_b[2];
        effect_particle_params.ctrl = 0;
        effect_particle_params.life = 1;
        effect_particle_params.param_10 = 1;
        effect_particle_params.param_14 = 0x64;
        ((volatile PlayerSpellFxCtrlBytes *)&effect_particle_params)->flags_hi = 0;
        scale.vec[0] = 0.35f;
        scale.vec[1] = 0.35f;
        scale.vec[2] = 0.2f;
        effect_particle_params.fade = 0;
        effect_particle_params.param_08 = 1;
        effect_particle_params.param_18 = 0;
        menu_spell_get_palette_color(color.vec, 5, 1.0f);
        effect_spawn_particle(0xB, 0x2B, pos_a, work_vec, scale.vec, color.vec);
    }
}

PlayerSpellFxSlot *player_spell_find_nearest_orb_target(PlayerSpellFxSlot *self, s32 team) {
    return player_spell_find_nearest_team_slot(self, team);
}

void player_spell_flash_ring_update(PlayerSpellFxSlot *spell) {
    PlayerSpellFxVec4 scale;
    PlayerSpellFxVec4 color;
    u32 timer;
    f32 intensity = 0.0f;

    scale = effect_scale_one_vec4;
    color = map_spell_default_color;
    timer = spell->timer;

    if ((u32)(timer - 0x10U) < 0x11U) {
        intensity = (f32)(0x20U - timer) * 0.0625f;
        color.vec[1] = 0.0f;
        color.vec[2] = 16.0f;
        color.vec[0] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, intensity);
    } else if (timer < 0x10U) {
        intensity = (f32)timer * 0.0625f;
        color.vec[1] = 0.0f;
        color.vec[2] = 16.0f;
        color.vec[0] = 16.0f;
        effect_w33_c_spawn_camera_flash(color.vec, intensity);
    }

    effect_particle_params.life = 1;
    effect_particle_params.ctrl = 0;
    effect_particle_params.fade = 0;
    scale.vec[0] = intensity;
    scale.vec[2] = intensity;
    scale.vec[1] = intensity;
    menu_spell_get_palette_color(color.vec, 5, 1.0f);
    effect_spawn_particle(0x22, 9, spell->pos, spell->rot, scale.vec, color.vec);
}
