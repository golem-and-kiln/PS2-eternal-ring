/* Arc/wisp particle kinematics and HUD badge sprite tile rendering. */
#include "common.h"
#include "eeregs.h"
#include "effect/effect_wisp_and_badge.h"
#include "math/vec_math.h"
#include <stdlib.h>

static f32 effect_step_jitter_angle(f32 angle, f32 jitter) {
    f32 rand_unit;

    rand_unit = (f32)(rand() & 0xFFFF) * 0.0000152587890625f;
    angle += (jitter * 0.5f) - (jitter * rand_unit);
    if (angle > 3.1415927410125732f) {
        angle -= 6.2831854820251465f;
    } else if (angle < -3.1415927410125732f) {
        angle -= -6.2831854820251465f;
    }
    return angle;
}

static void effect_draw_badge_tile_quad(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade,
                                        s32 width, s32 height, f32 v_min, f32 u_span, f32 v_max, u32 tex0_hi) {
    s32 coords[2][4];
    s32 rgba[4];
    f32 tex_uv[4];
    f32 u_base;

    u_base = (f32)tile_idx * 0.125f;
    coords[0][2] = 0;
    coords[0][3] = 0;
    coords[1][2] = 0;
    coords[1][3] = 0;
    gfx_set_gs_alpha(0, 1, 0, 1, 0, 1);

    rgba[0] = shade;
    rgba[1] = shade;
    rgba[2] = shade;
    rgba[3] = 0x80;
    ring_upload_menu_texture(tex_id + 0x21, 0, 0);

    tex_uv[0] = u_base;
    tex_uv[1] = v_min;
    tex_uv[2] = u_base + u_span;
    tex_uv[3] = v_max;
    coords[0][0] = (pos_x + 0x6C0) * 16;
    coords[0][1] = (pos_y + 0x790) * 16;
    coords[1][0] = (pos_x + 0x6C0 + width) * 16;
    coords[1][1] = (pos_y + 0x790 + height) * 16;

    item_gfx_draw_sprite_quad(rgba, coords, 0x4007880561312640ULL, tex_uv, tex0_hi, 1);
    while ((*D2_CHCR & D_CHCR_STR) != 0 || (*GIF_STAT & GIF_STAT_APATH) != 0) {
    }
}

void effect_trail_motion_init(EffectFx *effect) {
    f32 pitch;
    f32 speed;
    f32 cos_pitch;
    f32 step_span;
    s32 pitch_idx;
    s32 yaw_idx;

    pitch = effect->rot[0];
    speed = effect->speed;
    step_span = (f32)effect->duration;
    pitch_idx = (s32)((pitch * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    yaw_idx = (s32)((effect->rot[1] * 4096.0f) / 6.2831854820251465f) & 0xFFF;
    cos_pitch = sin_cos_table[pitch_idx + 0x400];

    effect->timer = (u32)(effect->duration + effect->hold_len + effect->variant);
    effect->step_inc = pitch_idx;
    effect->base_x = yaw_idx;
    effect->vel[0] = speed * cos_pitch * sin_cos_table[yaw_idx];
    effect->vel[1] = speed * sin_cos_table[pitch_idx];
    effect->vel[2] = speed * cos_pitch * sin_cos_table[yaw_idx + 0x400];
    effect->rot[0] = -pitch;
    effect->color_step[0] = (effect->color[0] - effect->color_step[0]) / step_span;
    effect->color_step[1] = (effect->color[1] - effect->color_step[1]) / step_span;
    effect->color_step[2] = (effect->color[2] - effect->color_step[2]) / step_span;
    effect->active = 0;
}

void effect_trail_motion_update(EffectFx *effect) {
    u32 duration;
    u32 timer;

    duration = (u32)effect->duration;
    timer = effect->timer;
    if ((u32)(effect->hold_len + effect->duration) < timer) {
        item_particle_step_pos(effect);
    } else if (timer <= duration) {
        if (timer == duration) {
            effect->vel[0] /= 3.0f;
            effect->vel[1] /= 3.0f;
            effect->vel[2] /= 3.0f;
        }
        item_particle_bounce_decay_update(effect);
    }
}

void effect_arc_lightning_init(EffectFx *effect) {
    f32 pitch;

    pitch = effect->rot[0];
    effect->active = 1;
    effect->hold_len += 1;
    effect->timer = (u32)(effect->duration + 4);
    effect->rot[0] = -pitch;
    effect->drag = pitch;
}

s32 effect_arc_jitter_steer(EffectFx *effect, f32 *pos, f32 *rot) {
    f32 target_pos[4];
    f32 dist;
    f32 jitter;

    target_pos[0] = effect->vel[0];
    target_pos[1] = effect->vel[1];
    target_pos[2] = effect->vel[2];
    target_pos[3] = 1.0f;

    effect_aim_rot_toward(pos, rot, target_pos, 3.1415927410125732f);
    dist = Vec_Distance3D(target_pos, pos);
    if (effect->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * 1.5707963705062866f) / effect->speed;
    }

    if ((dist < (effect->scale[2] * 50.0f)) || ((effect->base_x < effect->hold_len) && (effect->base_x != 0))) {
        effect->sub.bytes.mode &= 0xF0;
        return 1;
    }

    rot[0] = effect_step_jitter_angle(rot[0], jitter);
    rot[1] = effect_step_jitter_angle(rot[1], jitter);
    return 0;
}

void effect_wisp_flutter_update(EffectFx *effect) {
    s32 rand_step;
    s32 duration;
    s32 angle_idx;
    u32 timer;
    f32 wave;
    f32 alpha;

    rand_step = rand();
    duration = effect->duration;
    angle_idx = (effect->hold_len + (duration / 4) + (rand_step % duration)) & 0xFFF;
    effect->hold_len = angle_idx;
    wave = sin_cos_table[angle_idx];

    effect->pos[1] += effect->vel[1];
    effect->pos[0] -= effect->speed * wave;
    effect->pos[2] -= effect->vel[0] * wave;
    effect->vel[1] = (f32)((f64)effect->vel[1] + effect_wisp_gravity_step_dp);

    timer = effect->timer;
    if (timer >= 0xB4U) {
        alpha = ((f32)(0xF0U - timer) / 60.0f) * 128.0f;
    } else if (timer < 0x3CU) {
        alpha = ((f32)timer / 60.0f) * 128.0f;
    } else {
        alpha = 128.0f;
    }
    effect->color[0] = alpha;
    effect->color[1] = alpha;
    effect->color[2] = alpha;
}

static f32 effect_wrap_angle_pi(f32 angle) {
    if (angle > 3.1415927410125732f) {
        return angle - 6.2831854820251465f;
    }
    if (angle < -3.1415927410125732f) {
        return angle - -6.2831854820251465f;
    }
    return angle;
}

void effect_aim_rot_toward(f32 *pos, f32 *rot, f32 *target_pos, f32 max_angle) {
    f32 goal_pitch;
    f32 goal_yaw;
    f32 delta_pitch;
    f32 delta_yaw;

    item_calc_aim_angles(pos, target_pos, &goal_pitch, &goal_yaw);

    delta_pitch = effect_wrap_angle_pi(goal_pitch - rot[0]);
    if (delta_pitch < max_angle && -max_angle < delta_pitch) {
        rot[0] = goal_pitch;
    } else if (delta_pitch > 0.0f) {
        rot[0] += max_angle;
    } else {
        rot[0] -= max_angle;
    }
    rot[0] = effect_wrap_angle_pi(rot[0]);

    delta_yaw = effect_wrap_angle_pi(goal_yaw - rot[1]);
    if (delta_yaw < max_angle && -max_angle < delta_yaw) {
        rot[1] = goal_yaw;
    } else if (delta_yaw > 0.0f) {
        rot[1] += max_angle;
    } else {
        rot[1] -= max_angle;
    }
    rot[1] = effect_wrap_angle_pi(rot[1]);
}

void effect_draw_wide_badge_tile(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade) {
    effect_draw_badge_tile_quad(pos_x, pos_y, tex_id, tile_idx, shade,
                                25, 12, 0.001f, 0.0938f, 0.75f, 0x302B4000U);
}

void effect_draw_small_badge_tile(s32 pos_x, s32 pos_y, s32 tex_id, s32 tile_idx, s32 shade) {
    effect_draw_badge_tile_quad(pos_x, pos_y, tex_id, tile_idx, shade,
                                16, 8, 0.0f, 0.096f, 0.78f, 0x306B4000U);
}
