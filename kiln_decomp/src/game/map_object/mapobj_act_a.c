/* Map object / spell particle action helpers (0x0015E118 - 0x0015E727). */
#include "common.h"
#include "map_object/mapobj_act_a.h"
#include "math/vec_math.h"
#include "math/vu0.h"
#include <math.h>
#include <stdlib.h>
#include <string.h>

void mapobj_act_a_spawn_burst(MapObjActAEffect *effect) {
    f32 pos[4];
    MapObjActAVec4 scale;

    memset(pos, 0, sizeof(pos));
    pos[3] = 1.0f;
    scale = effect_arc_trail_default_scale;
    if ((effect->hold_len & 7) == 0) {
        effect_particle_params.tag_low = 0xC;
        effect_particle_params.tag_high = 8;
        effect_particle_params.ctrl = 0;
        effect_particle_extra.param_10 = DEG_TO_RAD(60.0f);
        effect_particle_extra.color[1] = 192.0f;
        effect_particle_extra.color[0] = 192.0f;
        effect_particle_extra.color[2] = 64.0f;
        scale.vec[1] = ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 2.75f) + 0.75f;
        Vector_Copy(pos, effect->pos);
        pos[0] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[1] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        pos[2] += 32.0f - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * 64.0f);
        effect_spawn_particle(0x22, 0x10, pos, effect->rot, &scale, effect->color);
    }
}

s32 mapobj_act_a_steer_toward(MapObjActAEffect *effect, f32 *target_pos, f32 *rot) {
    f32 step_vel[4];
    f32 dist;
    f32 jitter;
    f32 angle_x;
    f32 angle_y;

    memset(step_vel, 0, sizeof(step_vel));
    step_vel[3] = 1.0f;
    step_vel[0] = effect->vel[0];
    step_vel[1] = effect->vel[1];
    step_vel[2] = effect->vel[2];
    effect_aim_rot_toward(target_pos, rot, step_vel, PI);
    dist = Vec_Distance3D(step_vel, target_pos);
    if (effect->speed <= 0.0f) {
        jitter = 0.0f;
    } else {
        jitter = (dist * HALF_PI) / effect->speed;
    }
    if ((dist < (effect->scale[2] * 50.0f)) || ((effect->hold_len > effect->base_x) && (effect->base_x != 0))) {
        effect->sub.bytes.mode &= 0xF0;
        return 1;
    }
    angle_x = rot[0] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[0] = angle_x;
    angle_x -= (angle_x > PI) ? TWO_PI : ((angle_x < -PI) ? -TWO_PI : 0.0f);
    rot[0] = angle_x;
    angle_y = rot[1] + ((jitter * 0.5f) - (jitter * ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f))));
    rot[1] = angle_y;
    rot[1] = angle_y - ((angle_y > PI) ? TWO_PI : ((angle_y < -PI) ? -TWO_PI : 0.0f));
    return 0;
}

void mapobj_act_a_offset_orbit_pos(MapObjActAEffect *effect, MapObjActATarget *target) {
    f32 delta[4];
    f32 half_dist;
    f32 angle;

    memset(delta, 0, sizeof(delta));
    delta[3] = 1.0f;
    delta[0] = target->pos[0];
    delta[1] = target->pos[1];
    delta[2] = target->pos[2];
    half_dist = (f32)((f64)Vec_Distance3D(delta, effect->pos) * 0.5);
    Vector_Subtract(delta, delta, effect->pos);
    angle = atan2f(-delta[0], -delta[2]);
    angle += DEG_TO_RAD(30.0f) - ((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f) * DEG_TO_RAD(60.0f));
    angle -= (angle > PI) ? TWO_PI : ((angle < -PI) ? -TWO_PI : 0.0f);
    target->pos[0] = effect->pos[0] - (half_dist * sinf(angle));
    target->pos[1] = effect->pos[1];
    target->pos[2] = effect->pos[2] - (half_dist * cosf(angle));
}

void mapobj_act_a_init_fade_on(MapObjActAEffect *effect) {
    s32 duration;
    f32 start_scale;
    f32 fade_steps;

    duration = effect->duration;
    start_scale = effect->scale[0];
    fade_steps = (f32)(duration - effect->hold_len);
    effect->timer = duration;
    effect->vel[2] = (effect->scale[1] - start_scale) / (f32)duration;
    effect->scale[1] = start_scale;
    effect->scale[2] = start_scale;
    effect->scale[3] = 1.0f;
    effect->base_x = (s32)((effect->rot[1] * 4096.0f) / TWO_PI) & 0xFFF;
    effect->color_step[0] = (effect->color_step[0] - effect->color[0]) / fade_steps;
    effect->color_step[1] = (effect->color_step[1] - effect->color[1]) / fade_steps;
    effect->color_step[2] = (effect->color_step[2] - effect->color[2]) / fade_steps;
    mapobj_act_a_update_height(effect);
    effect->active = 1;
}
