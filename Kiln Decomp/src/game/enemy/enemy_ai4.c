/* Shockwave push field callbacks and pool clear helper. */
#include "common.h"
#include "enemy/enemy_ai.h"
#include "math/vec_math.h"
#include "math/vu0.h"
#include "libvu0.h"

extern f32 entity_act_d_sin_quarter_turn(s32 elapsed, s32 duration);
extern f32 entity_act_d_sin_half_turn(s32 elapsed, s32 duration);

void shockwave_init_none(void) {
}

void shockwave_init_expand_3d(ShockwaveEffect *wave) {
    wave->duration = wave->timer;
}

void shockwave_init_ring_rise(ShockwaveEffect *wave) {
    wave->duration = wave->timer;
}

void shockwave_init_ring_fade(ShockwaveEffect *wave) {
    wave->duration = wave->timer;
}

void shockwave_update_push_3d(ShockwaveEffect *wave) {
    f32 delta[4];
    f32 dist;
    f32 radius;
    f32 push;

    dist = Vec_Distance3D(game_camera, wave->pos);
    radius = wave->radius;
    if (dist < radius) {
        push = radius - dist;
        push = (wave->strength * push) / radius;
        Vector_Subtract(delta, game_camera, wave->pos);
        sceVu0Normalize(delta, delta);
        Vector_Scale(delta, delta, push);
        Vector_Add(game_camera, game_camera, delta);
    }
}

void shockwave_update_expand_3d(ShockwaveEffect *wave) {
    f32 delta[4];
    f32 cur_radius;
    f32 dist;
    f32 push;

    cur_radius = (wave->radius * (f32)(wave->duration - wave->timer)) / (f32)wave->duration;
    dist = Vec_Distance3D(game_camera, wave->pos);
    if (dist < cur_radius) {
        push = cur_radius - dist;
        push = (wave->strength * push) / cur_radius;
        Vector_Subtract(delta, game_camera, wave->pos);
        sceVu0Normalize(delta, delta);
        Vector_Scale(delta, delta, push);
        Vector_Add(game_camera, game_camera, delta);
        if (wave->timer < 0x15) {
            wave->strength *= 0.8f;
        }
    }
}

void shockwave_update_ring_rise(ShockwaveEffect *wave) {
    f32 delta[4];
    f32 cur_strength;
    f32 cur_radius;
    f32 dist;
    f32 push;

    cur_strength = wave->strength * entity_act_d_sin_half_turn(wave->duration - wave->timer, wave->duration);
    cur_radius = (wave->radius * (f32)(wave->duration - wave->timer)) / (f32)wave->duration;
    dist = Vec_DistanceXZ(game_camera, wave->pos);
    if (dist < cur_radius) {
        push = cur_radius - dist;
        push = (cur_strength * push) / cur_radius;
        Vector_Subtract(delta, game_camera, wave->pos);
        sceVu0Normalize(delta, delta);
        Vector_Scale(delta, delta, push);
        Vector_Add(game_camera, game_camera, delta);
    }
}

void shockwave_update_ring_fade(ShockwaveEffect *wave) {
    f32 delta[4];
    f32 cur_radius;
    f32 push;

    push = wave->strength * (1.0f - entity_act_d_sin_quarter_turn(wave->duration - wave->timer, wave->duration));
    cur_radius = (wave->radius * (f32)(wave->duration - wave->timer)) / (f32)wave->duration;
    if (Vec_DistanceXZ(game_camera, wave->pos) < cur_radius) {
        Vector_Subtract(delta, game_camera, wave->pos);
        sceVu0Normalize(delta, delta);
        Vector_Scale(delta, delta, push);
        Vector_Add(game_camera, game_camera, delta);
    }
}

void shockwave_clear_all(void) {
    s32 remaining;
    ShockwaveEffect *wave;

    remaining = 0x1F;
    wave = enemy_shockwave_pool;
    do {
        wave->active_id = 0;
        remaining -= 1;
        wave++;
    } while (remaining >= 0);
}
