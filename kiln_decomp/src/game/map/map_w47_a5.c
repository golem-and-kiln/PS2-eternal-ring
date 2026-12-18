/* Splash FX spawn helper (0x00152778 - 0x001527AF). */
#include "common.h"
#include "map/map_w47_a.h"

extern void *shockwave_spawn(s32 kind, f32 *pos, f32 *rot, s32 param, f32 scale_a, f32 scale_b);

void map_w47_a_spawn_splash_fx(MapW47ACtrl *ctrl, MapW47AActor *actor) {
    (void)ctrl;

    shockwave_spawn(2, actor->pos, actor->rot, (s32)map_zone_c_splash_fx_param, map_splash_fx_scale_a, map_guardian_splash_wave_radius);
}
