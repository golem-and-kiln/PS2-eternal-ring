/* Wind zone controller think callback and enemy debug menu init. */
#include "enemy/enemy_ops.h"

extern s32 entity_w31_d_queue_step_handler(void *ctrl, void *handler);
extern void *entity_w31_d_get_step_handler(void *ctrl);
extern void wind_zone_active_step(WindZoneCtrl *wind);
extern void enemy_debug_menu_main(EnemyDebugMenu *menu);

void wind_zone_think(WindZoneCtrl *wind, EnemyActor *actor) {
    if (entity_w31_d_get_step_handler(wind) == wind_zone_setup) {
        actor->rot[2] = 0.0f;
        actor->rot[0] = 0.0f;
        actor->rot[1] = (wind_zone_default_yaw_deg * 3.1415927410125732f) / 180.0f;
    }
    if ((pad_debug_buttons_held & pad_debug_buttons_pressed) & 0x1000) {
        entity_w31_d_queue_step_handler(wind, wind_zone_active_step);
    }
}

void enemy_debug_menu_init(void) {
    enemy_debug_menu_set_state(&enemy_debug_menu, (EnemyDebugMenuFn)enemy_debug_menu_main);
}
