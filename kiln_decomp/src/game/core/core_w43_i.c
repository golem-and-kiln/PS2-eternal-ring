/* Player render work initialization (0x00119D10 - 0x00119DEB). */
#include "common.h"
#include "core/core_w43_i.h"
#include "math/vu0.h"

void core_w43_i_init_player_render(void) {
    f32 zero_val = 0.0f;

    player_render_work.radius = 100.0f;
    player_render_work.height = 150.0f;
    player_render_work.eye_height_offset = zero_val;
    player_render_work.tilt_angle = zero_val;
    player_render_work.state_flag_170 = 0;
    player_render_work.state_flag_c3 = 0;
    player_render_work.platform_actor = NULL;
    player_render_work.state_flag_166 = 0;
    Memory_ZeroWords(player_render_work.state_block, 0x10);
    core_w43_i_reset_camera_vectors();
    sceVu0CopyMatrix(player_render_work.camera_matrix, identity_matrix);
    Vector_Copy(player_actor_data.pos, game_camera.pos);
    Vector_Copy(player_actor_data.rot, game_camera.rot);
    player_actor_data.radius = player_render_work.radius;
    player_actor_data.height = player_render_work.height;
    player_actor_slot.actor = &player_actor_data;
    player_actor_slot.health = game_work_state.player_hp;
    game_loop_c_set_render_masks();
}
