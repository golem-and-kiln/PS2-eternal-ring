/* Map object / spell vortex dispatcher (0x0015EF70 - 0x0015EFFF). */
#include "common.h"
#include "map_object/mapobj_act_a.h"
#include "core/game.h"

void mapobj_act_a_update_vortex(MapObjActAEffect *effect) {
    mapobj_vortex_state_funcs[effect->duration](effect);
    effect->rot[2] = ((f32)(game_frame_counter & 0x3F) * (1.0f / 64.0f) * TWO_PI) + (-PI);
}
