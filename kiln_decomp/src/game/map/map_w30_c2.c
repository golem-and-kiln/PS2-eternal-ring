/* Map object effect node cleanup helper (0x0014E2C8 - 0x0014E2E8). */
#include "common.h"
#include "map/map_w30_c.h"

void map_w30_c_clear_effect(MapW30CCtrl *ctrl) {
    MapW30CEffect *effect = ctrl->effect;

    if (effect != NULL) {
        ctrl->effect = NULL;
        effect->stop_flag = 1;
    }
}
