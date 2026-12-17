/* Map object effect no-op callback B and drift fade initialization (0x0015D3E0 - 0x0015D47F). */
#include "common.h"
#include "map_object/mapobj_act_b.h"
#include <math.h>

void mapobj_act_b_noop_b(void) {
}

void mapobj_act_b_drift_fade_init(MapObjActBEffect *effect) {
    effect->timer = effect->duration;
    effect->motion.vel[0] = (effect->speed * sinf(effect->rot[1])) * cosf(effect->rot[0]);
    effect->motion.vel[1] = effect->speed * sinf(effect->rot[0]);
    effect->motion.vel[2] = (effect->speed * cosf(effect->rot[1])) * cosf(effect->rot[0]);
    effect->active = 1;
    effect->alpha_limit = effect->color[3];
    effect->color[3] = 0.0f;
}
