/* Map object / spell vortex hover state (0x0015F1A0 - 0x0015F2AF). */
#include "common.h"
#include "map_object/mapobj_act_a.h"
#include <math.h>
#include <stdlib.h>

void mapobj_act_a_vortex_hover(MapObjActAEffect *effect) {
    f32 amp;

    amp = effect->vel[0] * 10.0f;
    effect->pos[1] -= amp * cosf((((f32)(effect->timer & 0x7F) * TWO_PI) * (1.0f / 128.0f)) + (-PI));
    if (effect->timer == 1) {
        effect->timer = 0x180;
        effect->duration = 2;
        effect->speed = 0.0f;
        effect->vel[1] = 0.0f;
        effect->vel[0] = 0.1f;
        effect->vel[2] = (f32)(((f64)((f32)(rand() & 0xFFFF) * (1.0f / 65536.0f)) * 0.0016) + 0.0008);
    }
}
