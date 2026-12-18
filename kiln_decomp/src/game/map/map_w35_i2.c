/* Map zone C guardian eye visibility helpers (0x00151640 - 0x0015166C). */
#include "common.h"
#include "map/map_w35_i.h"

void map_w35_i_set_eye_visible(MapW35ICtrl *ctrl, s32 visible) {
    ctrl->actor->model->bones[19].hidden = (visible == 0);
}

s32 map_w35_i_is_eye_visible(MapW35ICtrl *ctrl) {
    return ctrl->actor->model->bones[19].hidden == 0;
}
