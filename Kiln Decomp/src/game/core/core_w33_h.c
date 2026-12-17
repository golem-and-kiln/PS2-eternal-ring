/* Player platform delta application and camera recoil decay helpers (0x0011C518 - 0x0011C61B). */
#include "common.h"
#include "core/core_w33_h.h"

void core_w33_h_apply_platform_delta(void) {
    f32 delta[8];
    f32 *actor_pos;

    actor_pos = player_render_work.platform_actor->pos;
    Vector_Subtract(delta, actor_pos, player_render_work.anchor_pos);
    Vector_Add(game_camera.pos, game_camera.pos, delta);
    player_render_work.eye_height_offset += delta[1];
    Vector_Copy(player_render_work.anchor_pos, actor_pos);
}

void core_w33_h_decay_camera_recoil(void) {
    f32 abs_recoil;

    player_render_work.fog_scroll_delta[0] = 0.0f;
    game_camera.rot[0] *= 0.79f;
    player_render_work.recoil_timer++;
    abs_recoil = game_camera.rot[0];
    if (!(player_render_work.fog_scroll_delta[0] < abs_recoil)) {
        abs_recoil = -abs_recoil;
    }
    if ((abs_recoil < 0.0009f) || (player_render_work.recoil_timer >= 0x1E)) {
        game_camera.rot[0] = player_render_work.fog_scroll_delta[0];
        player_render_work.recoil_flag_b = 0;
        player_render_work.recoil_flag_a = 0;
    }
}
