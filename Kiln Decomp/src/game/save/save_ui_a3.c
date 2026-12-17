/* Angle conversion and unit random value opcode handlers. */
#include "common.h"
#include "save/save_ui_a.h"
#include <stdlib.h>

f32 save_ui_a_deg_to_rad(f32 deg) {
    if (deg > 180.0f) {
        deg -= 360.0f;
    }
    return (deg * PI) / 180.0f;
}

void save_ui_a_set_random_unit(SaveUiACmd *cmd) {
    save_w32_j_write_target_f32(&cmd->dst_type, (f32)(rand() & 0xFFFF) / 65535.0f);
    cmd->active = 0;
}
