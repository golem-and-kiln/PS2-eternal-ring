/* Map object sphere orbit and spiral rise effects (0x0015D600 - 0x0015DB37). */
#include "common.h"
#include "map_object/mapobj_act_b.h"
#include <math.h>

void mapobj_act_b_sphere_orbit_init(MapObjActBEffect *effect) {
    effect->pos[0] = effect->motion.vel[0] + ((effect->speed * cosf(effect->rot[0])) * sinf(effect->rot[1]));
    effect->pos[1] = effect->motion.vel[1] + (effect->speed * sinf(effect->rot[0]));
    effect->pos[2] = effect->motion.vel[2] + ((effect->speed * cosf(effect->rot[0])) * cosf(effect->rot[1]));
    effect->active = 1;
}

void mapobj_act_b_sphere_orbit_update(MapObjActBEffect *effect) {
    effect->rot[0] += effect->drag;
    effect->rot[0] -= (effect->rot[0] > PI) ? TWO_PI : ((effect->rot[0] < -PI) ? -TWO_PI : 0.0f);
    effect->rot[1] += effect->alpha_limit;
    effect->rot[1] -= (effect->rot[1] > PI) ? TWO_PI : ((effect->rot[1] < -PI) ? -TWO_PI : 0.0f);
    effect->pos[0] = effect->motion.vel[0] + ((effect->speed * cosf(effect->rot[0])) * sinf(effect->rot[1]));
    effect->pos[1] = effect->motion.vel[1] + (effect->speed * sinf(effect->rot[0]));
    effect->pos[2] = effect->motion.vel[2] + ((effect->speed * cosf(effect->rot[0])) * cosf(effect->rot[1]));
    effect->timer = 2;
}

void mapobj_act_b_spiral_rise_init_a(MapObjActBEffect *effect) {
    effect->timer = effect->duration;
    effect->pos[0] = effect->motion.spiral.center_x + (effect->speed * sinf(effect->rot[1]));
    effect->pos[2] = effect->motion.spiral.center_z + (effect->speed * sinf(effect->rot[1]));
    effect->active = 1;
    effect->osc_amp = (effect->osc_amp - effect->osc_base) / (f32)(effect->duration - effect->variant);
}

void mapobj_act_b_spiral_rise_update_a(MapObjActBEffect *effect) {
    u32 timer;

    effect->rot[1] += effect->motion.spiral.yaw_vel;
    effect->rot[1] -= (effect->rot[1] > PI) ? TWO_PI : ((effect->rot[1] < -PI) ? -TWO_PI : 0.0f);
    effect->drag += effect->alpha_limit;
    if (effect->timer > (u32)effect->variant) {
        effect->osc_base += effect->osc_amp;
    }
    effect->speed += effect->osc_base;
    effect->pos[1] += effect->drag;
    if (effect->sub_mode & 0xF0) {
        effect->pos[0] = game_camera[0] + (effect->speed * sinf(effect->rot[1]));
        effect->pos[2] = game_camera[2] + (effect->speed * cosf(effect->rot[1]));
    } else {
        effect->pos[0] = effect->motion.spiral.center_x + (effect->speed * sinf(effect->rot[1]));
        effect->pos[2] = effect->motion.spiral.center_z + (effect->speed * cosf(effect->rot[1]));
    }
    timer = effect->timer;
    effect->color[0] -= effect->color[0] / (f32)timer;
    effect->color[1] -= effect->color[1] / (f32)timer;
    effect->color[2] -= effect->color[2] / (f32)timer;
}

void mapobj_act_b_spiral_rise_init_b(MapObjActBEffect *effect) {
    s32 radius_span;
    s32 scale_span;

    effect->timer = effect->duration;
    effect->pos[0] = effect->motion.spiral.center_x + (effect->speed * sinf(effect->rot[1]));
    effect->pos[2] = effect->motion.spiral.center_z + (effect->speed * sinf(effect->rot[1]));
    radius_span = effect->duration - effect->variant;
    scale_span = effect->duration - effect->scale_delay;
    if (radius_span > 0) {
        effect->osc_amp = (effect->osc_amp - effect->osc_base) / (f32)radius_span;
    } else {
        effect->osc_amp = 0.0f;
    }
    if (scale_span > 0) {
        effect->step_inc = (effect->step_inc - effect->step_count) / scale_span;
    } else {
        effect->step_inc = 0;
    }
    effect->active = 0;
}
