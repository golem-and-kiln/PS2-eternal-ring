/* Player pillar ground dust, homing impact/burst sparks, sky charge sparks, and burst flash VFX emitters. */
#include "common.h"
#include "player/player_spell_impact_fx.h"
#include <stdlib.h>

/* Wrap an angle in radians into [-pi, pi]. */
static f32 player_impact_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

void player_emit_pillar_ground_dust(f32 *pos) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    f32 floor_y;
    f32 yaw;
    s32 table_idx;
    s32 i;

    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.tag.words.life = 0x28;
    effect_particle_params.tag.words.fade = 0xF;
    effect_particle_params.param_08 = 0;
    effect_particle_params.ctrl = 0;

    if (effect_w29_b_check_floor(pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)floor_y;
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }

    effect_particle_extra.param_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.025f);

    for (i = 15; i >= 0; i -= 1) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f) + 6.0f;
        spawn_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.3926991f) + 0.7853982f;

        yaw = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);
        spawn_rot[1] = yaw;
        spawn_rot[2] = 0.0f;
        table_idx = (s32)((yaw * 4096.0f) / 6.2831854820251465f) & 0xFFF;

        Vector_Copy(spawn_pos, pos);
        spawn_pos[0] -= sin_cos_table[table_idx] * 16.0f;
        spawn_pos[2] -= sin_cos_table[table_idx + 0x400] * 16.0f;
        effect_spawn_particle(0x57, 0x20, spawn_pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_emit_homing_impact_sparks(PlayerImpactSpellSlot *spell) {
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    s32 i;

    scale = player_homing_trail_scale_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.tag.words.life = 0x10;
    effect_particle_params.tag.words.fade = 4;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 1.6f;

    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);

    scale.vec[0] = 3.0f;
    scale.vec[1] = 1.0f;
    scale.vec[2] = 1.0f;

    for (i = 0; i < 8; i += 1) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 12.0f) + 4.0f;
        spawn_rot[2] = 3.1415927410125732f - ((f32)i * 6.2831854820251465f * 0.125f);
        effect_spawn_particle(0x25, 0xC, spell->pos, spawn_rot, scale.vec, color.vec);
    }

    effect_particle_params.tag.words.life = 6;
    effect_particle_params.tag.words.fade = 2;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.ctrl = 0;

    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.5f);
    menu_spell_get_palette_color(color.vec, 4, 1.0f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 6.0f;
    effect_spawn_particle(0x9E, 0xC, spell->pos, spawn_rot, scale.vec, color.vec);
}

void player_emit_homing_ground_sparks(PlayerImpactSpellSlot *spell) {
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    f32 floor_y;
    f32 rot_y;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.tag.words.life = 0x28;
    effect_particle_params.tag.words.fade = 0x10;
    effect_particle_params.param_08 = 0;

    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)floor_y;
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }

    effect_particle_extra.param_00 = 15.0f;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.0f;

    menu_spell_get_palette_color(effect_particle_extra.color, 3,
                                 (f32)(1.0 / (f64)(f32)effect_particle_params.tag.words.life));
    menu_spell_get_palette_color(color.vec, 3, 1.0f);

    rot_y = spell->rot[1] + 3.1415927410125732f;
    spell->rot[0] -= 1.0f;
    scale.vec[0] = 0.3f;
    scale.vec[1] = 0.3f;
    scale.vec[2] = 0.3f;
    spell->rot[1] = player_impact_wrap_angle(rot_y);

    effect_spawn_particle(0x74, 0x21, spell->pos, spell->rot, scale.vec, color.vec);
}

void player_emit_homing_burst_ring(PlayerImpactSpellSlot *spell) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    f32 floor_y;
    f32 spark_scale;
    s32 table_idx;
    s32 i;

    scale = player_pillar_scale_two_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.tag.words.life = 0x28;
    effect_particle_params.tag.words.fade = 0xA;
    effect_particle_params.param_08 = 0;

    if (effect_w29_b_check_floor(spell->pos, &floor_y) != 0) {
        effect_particle_params.param_0C = (s32)floor_y;
    } else {
        effect_particle_params.param_0C = 0xF423F;
    }

    effect_particle_params.ctrl = 0;
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.01f);
    menu_spell_get_palette_color(color.vec, 3, 1.0f);

    for (i = 11; i >= 0; i -= 1) {
        effect_particle_extra.param_00 = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 15.0f) + 15.0f;
        spawn_rot[0] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.19634954631328583f) + 0.3926991f;
        spawn_rot[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.19634954631328583f) + 0.3926991f;
        Vector_Add(spawn_rot, spawn_rot, spell->rot);

        spawn_rot[0] = player_impact_wrap_angle(spawn_rot[0]);
        spawn_rot[1] = player_impact_wrap_angle(spawn_rot[1]);

        table_idx = (s32)((spawn_rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(spawn_pos, spell->pos);
        spawn_pos[0] -= sin_cos_table[table_idx] * 50.0f;
        spawn_pos[2] -= sin_cos_table[table_idx + 0x400] * 50.0f;

        spark_scale = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 4.0f) + 2.0f;
        scale.vec[0] = spark_scale;
        scale.vec[1] = spark_scale;
        scale.vec[2] = spark_scale;
        effect_particle_extra.param_10 = spark_scale / (f32)effect_particle_params.tag.words.life;
        effect_spawn_particle(0x59, 0x20, spawn_pos, spawn_rot, scale.vec, color.vec);
    }
}

void player_emit_sky_charge_sparks(f32 *pos) {
    f32 spawn_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    f32 y_offset;
    f32 radial_dist;
    s32 angle_idx;
    s32 i;

    scale = map_sky_burst_scale_vec4;
    color = effect_color_128_vec4;

    effect_particle_params.tag.words.life = 0x2D;
    effect_particle_params.tag.words.fade = 0xF;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_10 = 0.05235988f;

    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);

    scale.vec[0] = 2.0f;
    scale.vec[1] = 3.5f;

    for (i = 1; i >= 0; i -= 1) {
        angle_idx = rand() % 0x1000;
        y_offset = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 150.0f;
        radial_dist = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 128.0f;

        Vector_Copy(spawn_pos, pos);
        spawn_pos[0] -= radial_dist * sin_cos_table[angle_idx];
        spawn_pos[1] -= y_offset;
        spawn_pos[2] -= radial_dist * sin_cos_table[angle_idx + 0x400];
        spawn_rot[2] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);
        effect_spawn_particle(0x58, 0x10, spawn_pos, spawn_rot, scale.vec, color.vec);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.tag.words.life = 0x1E;
    effect_particle_params.ctrl |= 0x04000000U;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_params.tag.words.fade = 0xF;

    menu_spell_get_palette_color(color.vec, 2, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.75f);

    spawn_rot[0] = 0.0f;
    spawn_rot[1] = 0.0f;
    spawn_rot[2] = 0.0f;
    scale.vec[0] = 2.0f;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x89, 0x12, pos, spawn_rot, scale.vec, color.vec);
}

void player_emit_pillar_burst_flash(PlayerImpactSpellSlot *spell) {
    f32 spawn_rot[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    PlayerImpactVec4 scale;
    PlayerImpactVec4 color;
    s32 i;

    scale = player_burst_flash_scale_vec4;
    color = player_burst_flash_color_vec4;

    effect_particle_params.tag.words.life = 0x3C;
    effect_particle_params.tag.words.fade = 0xF;
    effect_particle_extra.param_04 = 0.09817477f;
    effect_particle_extra.param_08 = 0.09817477f;
    effect_particle_extra.param_0C = 0.0f;

    menu_spell_get_palette_color(effect_particle_extra.color, 0, 0.5f);
    menu_spell_get_palette_color(color.vec, 0, 0.25f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 15.0f;
    effect_spawn_particle(0x8B, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);

    effect_particle_params.tag.words.life = 0x96;
    effect_particle_params.tag.words.fade = 0x3C;
    effect_particle_extra.param_04 = 0.19634954631328583f;
    effect_particle_extra.param_08 = 0.19634954631328583f;
    effect_particle_extra.param_0C = 0.0f;

    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 0, 1.0f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 22.5f;
    effect_spawn_particle(0x1E, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);

    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 8, 0.5f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 21.0f;
    effect_spawn_particle(0x8B, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);

    menu_spell_get_palette_color(effect_particle_extra.color, 0, 1.0f);
    menu_spell_get_palette_color(color.vec, 4, 0.5f);

    scale.vec[0] = 0.0f;
    scale.vec[1] = 12.0f;
    effect_spawn_particle(0x8B, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);

    for (i = 3; i >= 0; i -= 1) {
        effect_particle_params.tag.words.life = 0x30;
        effect_particle_params.ctrl = 0;
        effect_particle_params.tag.words.fade = 0x10;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_04 = 0.0f;

        scale.vec[0] = 0.0f;
        scale.vec[1] = 20.0f;

        spawn_rot[0] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);
        spawn_rot[1] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);
        spawn_rot[2] = 3.1415927410125732f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f);

        menu_spell_get_palette_color(effect_particle_extra.color, 4, 1.6f);
        menu_spell_get_palette_color(color.vec, 4, 0.4f);
        effect_spawn_particle(0x29, 0x12, spell->pos, spawn_rot, scale.vec, color.vec);
    }
}
