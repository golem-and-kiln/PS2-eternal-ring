/* Orbiting spell anchor tracking, particle trail emission, and target steering. */
#include "common.h"
#include "ui/ui_orbit_spell.h"

void ui_orbit_spell_noop_a(void) {
}

void ui_orbit_spell_noop_b(void) {
}

void ui_orbit_spell_noop_c(void) {
}

void ui_orbit_spell_noop_d(void) {
}

void ui_orbit_spell_noop_e(void) {
}

s32 ui_orbit_spell_follow_target(UiOrbitSpell *spell) {
    f32 anchor_pos[4] = { 0.0f, 0.0f, 0.0f, 1.0f };
    f32 desired_pos[4];
    UiOrbitOwnerSlot *owner;
    f32 pitch_cos_radius;
    s32 pitch_idx;
    s32 yaw_idx;
    u32 follow_mode;

    follow_mode = (spell->flags & 0x300U) >> 8;
    pitch_idx = (s32)((spell->rot[0] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    yaw_idx = (s32)((spell->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;

    if (follow_mode == 1) {
        Vector_Copy(anchor_pos, game_camera);
    } else if (follow_mode == 2) {
        owner = spell->owner;
        if (owner == NULL || (owner->flags & 0x80) != 0) {
            return -1;
        }
        Vector_Copy(anchor_pos, owner->actor->pos);
    }

    pitch_cos_radius = sin_cos_table[pitch_idx + 0x400] * 384.0f;
    desired_pos[0] = anchor_pos[0] - (pitch_cos_radius * sin_cos_table[yaw_idx]);
    desired_pos[1] = anchor_pos[1] - (sin_cos_table[pitch_idx] * 384.0f);
    desired_pos[2] = anchor_pos[2] - (pitch_cos_radius * sin_cos_table[yaw_idx + 0x400]);

    spell->pos[0] += (desired_pos[0] - spell->pos[0]) * 0.05f;
    spell->pos[1] += (desired_pos[1] - spell->pos[1]) * 0.05f;
    spell->pos[2] += (desired_pos[2] - spell->pos[2]) * 0.05f;

    spell->rot[0] = (f32)((f64)spell->rot[0] + ((f64)sin_cos_table[(spell->timer & 0x3FU) << 6] * ui_orbit_angle_step_dp));
    spell->rot[1] = (f32)((f64)spell->rot[1] + ((f64)sin_cos_table[(spell->timer & 0x7FU) << 5] * ui_orbit_angle_step_dp));
    return 0;
}

void ui_orbit_spell_emit_particles(UiOrbitSpell *spell) {
    UiOrbitVec4 scale;
    UiOrbitVec4 color;
    f32 fade_ratio;
    f32 particle_scale;

    scale = wind_spell_unit_vec;
    color = wind_spell_gray_color;
    fade_ratio = (spell->timer < 0x3CU) ? ((f32)spell->timer / 60.0f) : 1.0f;
    particle_scale = fade_ratio * 0.4f;

    scale.vec[0] = particle_scale;
    scale.vec[1] = particle_scale;
    scale.vec[2] = particle_scale;

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl = 0;
    effect_spawn_particle(0x62, 0xA, spell->pos, spell->rot, scale.vec, color.vec);

    effect_particle_params.life = 1;
    effect_particle_params.fade = 0;
    effect_particle_params.ctrl |= 0x03000000U;
    effect_spawn_particle(0x63, 0x11, spell->pos, spell->rot, scale.vec, color.vec);
}

s32 ui_orbit_spell_steer_to_target(UiOrbitSpell *spell) {
    UiOrbitSpell *target;
    f32 target_dist;
    f32 cam_dist;

    target = spell->target;
    if (target == NULL) {
        return 1;
    }
    if (target->active == 0) {
        spell->target = NULL;
        return 1;
    }

    effect_aim_rot_toward(spell->pos, spell->rot, target->pos, (f32)spell->meta->turn_rate);
    target_dist = Vec_Distance3D(spell->pos, target->pos);
    if ((f64)target_dist <= 96.0) {
        return 2;
    }

    cam_dist = Vec_Distance3D(game_camera, target->pos);
    if (spell->meta->max_dist < cam_dist) {
        spell->target = NULL;
        return 1;
    }
    return 0;
}
