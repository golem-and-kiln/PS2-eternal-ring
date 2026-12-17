/* Actor camera vector synchronization helpers. */
#include "common.h"
#include "core/game_loop_d.h"

void game_loop_d_sync_actor_saved_camera(void) {
    GameLoopDActorSlot *slot;
    u16 active_count;
    s32 i;

    active_count = stage_control->active_slots;
    slot = active_actor_slots;
    if (active_count != 0) {
        for (i = active_count; i != 0; i--) {
            if (!(slot->actor->model->flags & 8)) {
                slot->cam_pos_ptr = ui_actor_cam_fallback_pos;
                slot->cam_rot_ptr = game_camera_rot;
                Vector_Copy(slot->cam_pos, ui_actor_cam_fallback_pos);
                Vector_Copy(slot->cam_rot, game_camera_rot);
            }
            slot++;
        }
    }
}

void game_loop_d_sync_actor_camera(void) {
    GameLoopDActorSlot *slot;
    u16 active_count;
    s32 i;

    active_count = stage_control->active_slots;
    slot = active_actor_slots;
    if (active_count != 0) {
        for (i = active_count; i != 0; i--) {
            slot->cam_pos_ptr = game_camera.pos;
            slot->cam_rot_ptr = game_camera.rot;
            Vector_Copy(slot->cam_pos, game_camera.pos);
            Vector_Copy(slot->cam_rot, game_camera.rot);
            slot++;
        }
    }
}
