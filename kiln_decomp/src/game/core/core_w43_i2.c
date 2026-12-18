/* Camera vector and render state reset (0x00119F30 - 0x00119FDF). */
#include "common.h"
#include "core/core_w43_i.h"
#include "math/vu0.h"
#include <string.h>

void core_w43_i_reset_camera_vectors(void) {
    sceVu0FVECTOR unit_pos;
    sceVu0FVECTOR zero_vec;

    memset(unit_pos, 0, sizeof(unit_pos));
    unit_pos[3] = 1.0f;
    memset(zero_vec, 0, sizeof(zero_vec));
    Vector_Copy(player_render_work.cam_vec_a, unit_pos);
    Vector_Copy(player_render_work.cam_vec_b, unit_pos);
    Vector_CopyQuadword(player_render_work.cam_vec_c, zero_vec);
    Vector_CopyQuadword(player_render_work.cam_vec_d, zero_vec);
    player_render_work.cam_dist_f4 = 200.0f;
    player_render_work.state_flag_e8 = 0;
    player_render_work.state_block[0] = 0;
    player_render_work.state_flag_ce = 0;
    player_render_work.state_flag_cc = 0;
    player_render_work.state_flag_c8 = 0;
}
