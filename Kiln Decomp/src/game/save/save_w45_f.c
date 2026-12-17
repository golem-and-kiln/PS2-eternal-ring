/* Scripted projection matrix FOV scale setter. */
#include "common.h"
#include "save/save_w45_f.h"

void save_w45_f_set_fov_scale(SaveW45FCmd *cmd) {
    screen_view_matrix[0] = cmd->slots[0].value.as_f32;
    cmd->active = 0;
    screen_view_matrix[5] = cmd->slots[0].value.as_f32 * 0.5f;
}
