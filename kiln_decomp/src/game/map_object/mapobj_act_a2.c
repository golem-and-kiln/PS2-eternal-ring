/* Map object / spell particle fade init and height helpers (0x0015E968 - 0x0015EA8F). */
#include "common.h"
#include "map_object/mapobj_act_a.h"

void mapobj_act_a_update_height(MapObjActAEffect *effect) {
    effect->pos[1] = (f32)effect->variant - (effect->drag * effect->scale[1]);
}

void mapobj_act_a_init_fade_off(MapObjActAEffect *effect) {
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
    effect->active = 0;
}

void mapobj_act_a_noop(void) {
}
