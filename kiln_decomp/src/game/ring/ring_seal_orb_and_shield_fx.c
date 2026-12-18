/* Ring seal orb, floor wave, crescent wake, and green gyro shield VFX emitters. */
#include "common.h"
#include "ring/ring_seal_orb_and_shield_fx.h"
#include <stdlib.h>

#define RING_SEAL_ORB_RAND_SCALE (1.0f / 65536.0f)

static f32 ring_seal_orb_wrap_angle(f32 angle) {
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

static f32 ring_seal_orb_fade_scale(u32 timer) {
    if (timer < 0x3CU) {
        return (f32)timer / 60.0f;
    }
    if (timer >= 0x2D1U) {
        return (f32)(0x30C - timer) / 60.0f;
    }
    return 1.0f;
}

void ring_seal_spawn_floor_wave(RingSealOrbSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSealOrbVec4 scale = effect_scale_one_vec4;
    RingSealOrbVec4 color = effect_color_128_vec4;
    f32 floor_y;
    u32 timer;

    timer = spell->timer;
    if (timer != 0x3C && timer != 0x2D && timer != 0x28) {
        return;
    }
    if (effect_w29_b_check_floor(spell->pos, &floor_y) == 0) {
        return;
    }

    effect_particle_params.life = 0x30;
    effect_particle_params.fade = 0x18;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = 64.0f;
    effect_particle_extra.color[1] = 64.0f;
    effect_particle_extra.color[2] = 64.0f;

    Vector_Copy(spawn_pos, spell->pos);
    spawn_pos[1] = floor_y - 5.0f;
    vel[0] = 1.5707963705062866f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    vel[3] = 1.0f;
    scale.vec[0] = 6.0f;
    scale.vec[1] = 16.0f;
    scale.vec[2] = 0.0f;

    menu_spell_get_palette_color(color.vec, 4, 1.0f);
    effect_spawn_particle(0x2A, 0x12, spawn_pos, vel, scale.vec, color.vec);
}

void ring_slash_emit_crescent_wake(RingSealOrbSpell *spell) {
    f32 spawn_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 offset_dir[4] = {0.0f, 0.0f, 0.0f, 0.0f};
    RingSealOrbVec4 scale = effect_scale_one_vec4;
    RingSealOrbVec4 color = ring_slash_trail_color_vec4;
    sceVu0FMATRIX rot_matrix;
    sceVu0FMATRIX inv_matrix;
    s32 roll_idx;

    roll_idx = (s32)((spell->rot[2] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    offset_dir[0] = sin_cos_table[roll_idx + 0x400];
    offset_dir[1] = sin_cos_table[roll_idx];

    sceVu0RotMatrixY(rot_matrix, identity_matrix, -spell->rot[1]);
    sceVu0RotMatrixX(rot_matrix, rot_matrix, spell->rot[0]);
    sceVu0RotMatrixZ(rot_matrix, rot_matrix, 0.0f);
    sceVu0InversMatrix(inv_matrix, rot_matrix);
    Vector_ApplyMatrix(offset_dir, inv_matrix, offset_dir);
    Vector_Normalize(offset_dir, offset_dir);

    spawn_pos[0] = spell->pos[0] - (offset_dir[0] * 64.0f);
    spawn_pos[1] = spell->pos[1] - (offset_dir[1] * 64.0f);
    spawn_pos[2] = spell->pos[2] - (offset_dir[2] * 64.0f);
    vel[0] = spell->rot[0] + 1.5707963705062866f;
    vel[1] = spell->rot[1];
    vel[2] = 0.0f;

    effect_particle_params.life = 0x18;
    effect_particle_params.fade = 6;
    effect_particle_params.ctrl = 0;
    effect_particle_extra.param_04 = 0.0f;
    effect_particle_extra.param_08 = 0.0f;
    effect_particle_extra.param_0C = 0.0f;
    effect_particle_extra.color[0] = 127.0f;
    effect_particle_extra.color[1] = 127.0f;
    effect_particle_extra.color[2] = 127.0f;
    scale.vec[0] = 0.0f;
    scale.vec[1] = 4.0f;
    effect_spawn_particle(0x39, 0x12, spawn_pos, vel, scale.vec, color.vec);

    if ((game_frame_counter & 7U) == 0U) {
        effect_particle_params.life = 0x14;
        effect_particle_params.fade = 0xA;
        effect_particle_params.ctrl = 0;
        vel[0] = spell->rot[0];
        vel[1] = spell->rot[1];
        vel[2] = 0.0f;
        effect_particle_extra.param_04 = 0.0f;
        effect_particle_extra.param_08 = 0.0f;
        effect_particle_extra.param_0C = 0.0f;
        effect_particle_extra.color[0] = 48.0f;
        effect_particle_extra.color[1] = 48.0f;
        effect_particle_extra.color[2] = 48.0f;
        scale.vec[0] = 0.0f;
        scale.vec[1] = 4.0f;
        effect_spawn_particle(0x3B, 0x12, spawn_pos, vel, scale.vec, color.vec);
    }
}

void ring_shield_emit_green_gyro_rings(RingSealOrbSpell *spell) {
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 base_rot[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSealOrbVec4 base_scale = effect_scale_one_vec4;
    RingSealOrbVec4 scaled_vec = effect_scale_one_vec4;
    RingSealOrbVec4 color;
    f32 scale_factor;

    Vector_Copy(color.vec, &ring_shield_green_color_vec4);

    scale_factor = 1.0f;
    if (spell->timer < 0x3CU) {
        scale_factor = (f32)spell->timer / 60.0f;
    }

    base_rot[0] = 3.1415927410125732f - ((f32)(game_frame_counter & 0x7FU) * 6.2831854820251465f * 0.0078125f);
    base_rot[1] = 3.1415927410125732f - (((f32)(game_frame_counter % 160U) * 6.2831854820251465f) / 160.0f);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Copy(vel, base_rot);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 12U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    vel[0] = 1.5707963705062866f;
    vel[1] = 0.0f;
    vel[2] = 0.0f;
    Vector_Add(vel, vel, base_rot);
    vel[0] = ring_seal_orb_wrap_angle(vel[0]);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 6U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    vel[0] = 0.0f;
    vel[1] = 1.5707963705062866f;
    vel[2] = 0.0f;
    Vector_Add(vel, vel, base_rot);
    vel[0] = ring_seal_orb_wrap_angle(vel[0]);
    Vector_Scale(scaled_vec.vec, base_scale.vec, (sin_cos_table[(game_frame_counter * 8U) & 0xFFFU] * 0.2f * scale_factor) + scale_factor);
    effect_spawn_particle(0x17, 0xA, spell->pos, vel, scaled_vec.vec, color.vec);
}

void ring_bind_emit_orb_quartet(RingSealOrbSpell *spell) {
    s32 particle_types[4];
    f32 orb_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSealOrbVec4 scale = effect_scale_half_vec4;
    RingSealOrbVec4 color = ring_orb_glow_color_vec4;
    f32 fade_scale;
    f32 target_radius;
    f32 prev_radius;
    f32 next_radius;
    f32 orb_scale;
    f32 angle;
    s32 i;

    for (i = 0; i < 4; i++) {
        particle_types[i] = ring_bind_orb_particle_ids[i];
    }
    fade_scale = ring_seal_orb_fade_scale(spell->timer);

    target_radius = 1024.0f;
    if (spell->target != NULL) {
        target_radius = 0.0f;
        if (Vec_Distance3D(spell->pos, spell->target->pos) > 256.0f) {
            target_radius = 256.0f;
        }
    }

    prev_radius = spell->radius;
    next_radius = prev_radius + 64.0f;
    if (next_radius >= target_radius) {
        next_radius = target_radius;
        if (target_radius < prev_radius - 64.0f) {
            next_radius = prev_radius - 64.0f;
        }
    }
    spell->radius = next_radius;

    orb_scale = (f32)((f64)fade_scale * (((1024.0 - (f64)spell->radius) * 3.0 * 0.0009765625) + 1.0));
    if (prev_radius > 0.0f && spell->radius == 0.0f) {
        sound_ops_a_play_se_3d(0x20B, 0x3C006C, spell->pos, 2560.0f);
    }

    effect_particle_params.ctrl = 0;
    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    Vector_Scale(scale.vec, scale.vec, orb_scale);

    for (i = 0; i < 4; i++) {
        vel[0] = 0.0f;
        vel[1] = 0.0f;
        angle = ((f32)i * 0.5f * 3.1415927410125732f) + ((f32)(game_frame_counter & 0x7FU) * 6.2831854820251465f * 0.0078125f);
        angle = ring_seal_orb_wrap_angle(angle);
        vel[2] = angle;
        player_spell_rotate_dir_a(orb_pos, angle);
        Vector_Scale(orb_pos, orb_pos, spell->radius / 12.0f);
        Vector_Add(orb_pos, orb_pos, spell->pos);
        vel[2] = ring_seal_orb_wrap_angle(vel[2] + 0.7853982f);
        effect_spawn_particle(particle_types[i % 4], 9, orb_pos, vel, scale.vec, color.vec);
    }
}

s32 ring_seal_check_target_hit(RingSealOrbSpell *spell) {
    f32 view_dist;
    f32 dist;
    RingSealOrbTarget *target;

    target = spell->target;
    if (spell->timer < 0x3DU || spell->timer >= 0x2D0U) {
        return 1;
    }
    if (target == NULL) {
        return 1;
    }
    if (target->active == 0 || effect_check_target_in_view(target, &view_dist) != 0) {
        spell->target = NULL;
        return 1;
    }

    dist = Vec_Distance3D(spell->pos, target->pos);
    if (dist <= spell->meta->radius + target->meta->radius) {
        return 2;
    }
    return 0;
}

void ring_seal_emit_linked_orbs(RingSealOrbSpell *spell) {
    s32 orb_types[4];
    s32 palette_indices[4];
    f32 orb_pos[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    f32 vel[4] = {0.0f, 0.0f, 0.0f, 1.0f};
    RingSealOrbVec4 orb_scale = effect_scale_half_vec4;
    RingSealOrbVec4 spark_scale = effect_scale_one_vec4;
    RingSealOrbVec4 orb_color = ring_orb_glow_color_vec4;
    RingSealOrbVec4 spark_color = ring_orb_glow_color_vec4;
    RingSealOrbTarget *target;
    f32 fade_scale;
    f32 angle;
    f32 color_scale;
    s32 i;

    for (i = 0; i < 4; i++) {
        orb_types[i] = ring_seal_orb_particle_ids[i];
        palette_indices[i] = ring_seal_orb_palette_indices[i];
    }
    target = spell->target;
    fade_scale = ring_seal_orb_fade_scale(spell->timer);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    Vector_Scale(orb_scale.vec, orb_scale.vec, fade_scale);
    Vector_Scale(orb_color.vec, orb_color.vec, fade_scale);

    for (i = 0; i < 5; i++) {
        vel[0] = 0.0f;
        vel[1] = 0.0f;
        angle = ((f32)i * 0.5f * 3.1415927410125732f) + ((f32)(game_frame_counter & 0x7FU) * 6.2831854820251465f * 0.0078125f);
        angle = ring_seal_orb_wrap_angle(angle);
        vel[2] = angle;
        player_spell_rotate_dir_b(orb_pos, angle);
        Vector_Scale(orb_pos, orb_pos, spell->radius);
        Vector_Add(orb_pos, orb_pos, spell->pos);

        if (i != 0) {
            vel[2] = ring_seal_orb_wrap_angle(vel[2] + 0.7853982f);
            effect_spawn_particle(orb_types[i % 4], 9, orb_pos, vel, orb_scale.vec, orb_color.vec);
            if (target != NULL && (u32)(spell->timer - 0x3CU) < 0x1E1U) {
                effect_particle_params.life = 1;
                effect_particle_params.fade = 0;
                effect_particle_params.ctrl = 0;
                color_scale = ((f32)(rand() & 0xFFFF) * RING_SEAL_ORB_RAND_SCALE * 0.5f) + 0.5f;
                menu_spell_get_palette_color(spark_color.vec, palette_indices[i % 4], color_scale);
                effect_spawn_particle(0x22, 9, orb_pos, vel, spark_scale.vec, spark_color.vec);
                player_spell_emit_beam_arc(orb_pos, effect_last_spawn_pos);
            }
        }
        Vector_Copy(effect_last_spawn_pos, orb_pos);
    }
}
