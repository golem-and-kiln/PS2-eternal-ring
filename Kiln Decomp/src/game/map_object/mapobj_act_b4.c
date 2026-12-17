/* Map object effect bounce initialization (0x0015DDB8 - 0x0015DDFF). */
#include "common.h"
#include "map_object/mapobj_act_b.h"

void mapobj_act_b_bounce_init(MapObjActBEffect *effect) {
    effect->active = 0;
    effect->timer = effect->duration;
    effect->drag = effect->rot[0];
    effect->rot[0] = -effect->rot[0];
    effect->hold_len += 1;
    effect->variant %= 3;
}
