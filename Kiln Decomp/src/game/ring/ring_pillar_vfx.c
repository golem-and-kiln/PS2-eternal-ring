/* Ring and pillar spell particle VFX emitters (aura column, impact burst, radial sparks, sky beam, homing bolt, spin ring, and ground core). */
#include "common.h"
#include "ring/ring_pillar_vfx.h"
#include <stdlib.h>

void ring_pillar_vfx_emit_aura_column(RingPillarVfxSpell *spell, s32 step, f32 color_scale) {
    f32 unused_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 ratio;
    f32 width;

    (void)unused_pos;
    ratio = (f32)step / 180.0f;
    scale = ring_pillar_scale_eight_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    rot[1] = (f32)(game_frame_counter & 0xFU) * 6.2831854820251465f * 0.0625f;
    scale.vec[1] = 18.0f;
    width = (f32)((f64)ratio * 5.0);
    scale.vec[0] = width;
    scale.vec[2] = width;
    menu_spell_get_palette_color(color.vec, 4, color_scale * 0.5f);
    effect_spawn_particle(0x7E, 0xA, spell->pos, rot, scale.vec, color.vec);
}

void ring_pillar_vfx_spawn_impact_burst(f32 *pos) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 speed_y;
    s32 base_idx;
    s32 i;

    scale = map_sky_burst_scale_vec4;
    color = ring_pillar_burst_color_vec4;
    effect_particle_params.param_08 = (s32)pos[1];
    effect_particle_params.life = 0x4B;
    effect_particle_params.fade = 0x1E;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_10 = 25.0f;
    effect_particle_extra.color[0] = 96.0f;
    effect_particle_extra.color[1] = 96.0f;
    effect_particle_extra.color[2] = 80.0f;
    effect_particle_extra.param_08 = 0.0f;
    /* Original binary hoisted table offsets using the loop register before initialization. */
    base_idx = 0;
    for (i = 0; i < 0x10; i++) {
        speed_y = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) + 6.0f;
        scale.vec[0] = 0.0f;
        effect_particle_extra.param_00 = speed_y;
        effect_particle_extra.param_04 = -speed_y / (f32)effect_particle_params.life;
        scale.vec[1] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        vel[0] = 0.0f;
        vel[2] = 0.0f;
        vel[1] = (f32)i * 0.0625f * 6.2831854820251465f + (-3.1415927410125732f);
        spawn_pos[0] = pos[0] - sin_cos_table[base_idx] * 64.0f;
        spawn_pos[1] = pos[1];
        spawn_pos[2] = pos[2] - sin_cos_table[base_idx + 0x400] * 64.0f;
        effect_spawn_particle(0xC, 0x2C, spawn_pos, vel, scale.vec, color.vec);
    }
}

void ring_pillar_vfx_spawn_radial_sparks(f32 *pos) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 rand_angle;
    s32 angle_idx;
    s32 count;

    scale = player_spell_scale_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 0x28;
    effect_particle_params.fade = 0xF;
    effect_particle_params.param_0C = 0xF423F;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.param_08 = 0;
    effect_particle_extra.param_10 = 0.0f;
    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    menu_spell_get_palette_color(effect_particle_extra.color, 4, 0.025f);
    count = 0x1F;
    do {
        count--;
        effect_particle_extra.param_00 = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.0f + 6.0f;
        vel[0] = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 0.3926991f + 0.7853982f;
        vel[2] = 0.0f;
        rand_angle = (f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 6.2831854820251465f;
        vel[1] = 3.1415927410125732f - rand_angle;
        angle_idx = (s32)((vel[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
        Vector_Copy(spawn_pos, pos);
        spawn_pos[0] -= sin_cos_table[angle_idx] * 16.0f;
        spawn_pos[2] -= sin_cos_table[angle_idx + 0x400] * 16.0f;
        effect_spawn_particle(0x57, 0x20, spawn_pos, vel, scale.vec, color.vec);
    } while (count >= 0);
}

void ring_pillar_vfx_emit_sky_beam(f32 *pos, s32 step, f32 color_scale) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 ratio;
    f32 width;

    ratio = (f32)step / 60.0f;
    scale = ring_pillar_scale_eight_vec4;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    rot[0] = -3.1415927410125732f;
    rot[1] = (f32)(game_frame_counter & 0xFU) * 6.2831854820251465f * 0.0625f;
    width = ratio * 3.0f;
    scale.vec[0] = width;
    scale.vec[1] = ratio * 50.0f + 75.0f;
    scale.vec[2] = width;
    menu_spell_get_palette_color(color.vec, 4, color_scale * 0.5f);
    Vector_Copy(spawn_pos, pos);
    spawn_pos[1] -= 600.0f;
    effect_spawn_particle(0x88, 0xA, spawn_pos, rot, scale.vec, color.vec);
}

void ring_pillar_vfx_spawn_homing_bolt(RingPillarVfxSpell *spell, s32 angle_offset) {
    f32 target_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 origin_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 rot;
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 *spell_pos;
    f32 dist;
    s32 angle_idx;

    spell_pos = spell->pos;
    angle_idx = (angle_offset + ((s32)((spell->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF)) & 0xFFF;
    rot = ring_pillar_neg_half_pi_rot_vec4;
    scale = effect_scale_one_vec4;
    color = effect_color_128_vec4;
    target_pos[0] = spell->pos[0] - sin_cos_table[angle_idx] * 512.0f;
    target_pos[1] = spell->pos[1] + 32.0f;
    target_pos[2] = spell->pos[2] - sin_cos_table[angle_idx + 0x400] * 512.0f;
    Vector_Copy(origin_pos, spell_pos);
    origin_pos[1] -= 768.0f;
    dist = Vec_Distance3D(origin_pos, target_pos);
    effect_particle_extra.param_00 = dist;
    if (dist < 30.0f) {
        return;
    }

    effect_aim_rot_toward(origin_pos, rot.vec, target_pos, 3.1415927410125732f);
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.ctrl.bits.ctrl_hi_sign = 1;
    effect_particle_params.param_08 = 2;
    effect_particle_params.param_10 = 1;
    effect_particle_params.param_14 = 0x64;
    effect_particle_extra.param_04 = target_pos[0];
    effect_particle_extra.param_08 = target_pos[1];
    effect_particle_extra.param_0C = target_pos[2];
    scale.vec[0] = 3.0f;
    scale.vec[1] = 3.0f;
    scale.vec[2] = 3.5f;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.param_18 = 0;
    menu_spell_get_palette_color(color.vec, 8, 1.0f);
    effect_spawn_particle(0xB, 0x32, origin_pos, rot.vec, scale.vec, color.vec);

    rot.vec[0] = 0.0f;
    rot.vec[1] = 0.0f;
    rot.vec[2] = 0.0f;
    effect_particle_extra.param_00 = 0.3125f;
    effect_particle_params.life = 0x30;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    menu_spell_get_palette_color(color.vec, 0, 1.5f);
    scale.vec[0] = 0.8f;
    scale.vec[1] = 0.0f;
    scale.vec[2] = 0.8f;
    effect_spawn_particle(0x3A, 0x1F, target_pos, rot.vec, scale.vec, color.vec);

    effect_particle_extra.param_00 = 0.25f;
    effect_particle_params.life = 0x30;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_extra.param_04 = 0.0f;
    menu_spell_get_palette_color(color.vec, 8, 1.5f);
    scale.vec[0] = 0.9f;
    scale.vec[1] = 0.0f;
    scale.vec[2] = 0.9f;
    effect_spawn_particle(0x3A, 0x1F, target_pos, rot.vec, scale.vec, color.vec);

    sound_ops_a_play_se_3d(0x1F5, 0x420050, spell_pos, 2560.0f);
}

void ring_pillar_vfx_emit_spin_ring(RingPillarVfxSpell *spell, f32 scale_factor, f32 color_scale) {
    f32 unused_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    u32 frame_mod;

    (void)unused_pos;
    frame_mod = game_frame_counter % 60U;
    scale.vec[0] = 8.0f;
    scale.vec[1] = scale_factor * 8.0f;
    scale.vec[2] = 8.0f;
    scale.vec[3] = 1.0f;
    color = effect_color_128_vec4;
    effect_particle_params.life = 1;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    rot[1] = 3.1415927410125732f - ((f32)frame_mod * 6.2831854820251465f) / 60.0f;
    Vector_Scale(color.vec, color.vec, color_scale);
    effect_spawn_particle(0x95, 0xA, spell->pos, rot, scale.vec, color.vec);
}

void ring_pillar_vfx_spawn_ground_core(RingPillarVfxSpell *spell) {
    f32 rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingPillarVfxVec4 scale;
    RingPillarVfxVec4 color;
    f32 *spell_pos;

    spell_pos = spell->pos;
    rot[1] = spell->rot[1];
    scale = ring_pillar_scale_one_half_vec4;
    color = effect_color_128_vec4;
    ring_cast_h_snap_pos_to_ground_a(spell_pos);
    effect_particle_params.life = 0x118;
    effect_particle_params.ctrl.raw = 0;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl.bits.attr_flag_bit4 = 1;
    spell->active_slot = effect_spawn_particle(0x7C, 0xA, spell_pos, rot, scale.vec, color.vec);
}
