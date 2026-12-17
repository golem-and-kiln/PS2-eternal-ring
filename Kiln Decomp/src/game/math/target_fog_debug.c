/* Nearest-actor distance search and interactive debug fog and GS clear-color editor. */
#include "common.h"
#include "math/target_fog_debug.h"
#include "math/vu0.h"
#include <math.h>

ActiveActorSlot *math_find_nearest_actor(f32 *origin_pos, f32 *out_distance, f32 max_distance) {
    ActiveActorSlot *best_slot;
    ActiveActorSlot *slot;
    ActorState *actor;
    f32 min_dist_sq;
    f32 max_dist_sq;
    f32 diff[4];
    f32 dist_sq;
    u16 remaining;

    best_slot = NULL;
    slot = active_actor_slots;
    min_dist_sq = 16777216.0f;
    remaining = stage_control->active_slots;
    max_dist_sq = max_distance * max_distance;

    if (remaining != 0) {
        do {
            if (slot->health > 0) {
                actor = slot->actor;
                if (!(actor->flags & 0x4)) {
                    Vector_Subtract(diff, origin_pos, actor->position);
                    dist_sq = (diff[0] * diff[0]) + (diff[1] * diff[1]) + (diff[2] * diff[2]);
                    if ((dist_sq < max_dist_sq) && (dist_sq < min_dist_sq)) {
                        min_dist_sq = dist_sq;
                        best_slot = slot;
                    }
                }
            }
            remaining--;
            slot++;
        } while (remaining != 0);
    }

    if (best_slot == NULL) {
        return NULL;
    }

    *out_distance = sqrtf(min_dist_sq);
    return best_slot;
}

void math_edit_debug_fog_and_clear(void) {
    MathTargetFogEnv *fog;
    s32 held;
    s32 dir;
    s32 row;
    s32 col;
    u8 saved_row[4];
    s8 saved_cell;
    u64 clear_rgbaq;

    held = pad_debug_buttons_held;
    fog = &stage_control->fog;

    if ((held & PAD_UP) && (pad_debug_buttons_pressed & PAD_UP)) {
        for (col = 0; col < 4; col++) {
            saved_row[col] = (u8)debug_fog_cursor_grid[0][col];
        }
        for (row = 0; row < 3; row++) {
            for (col = 0; col < 4; col++) {
                debug_fog_cursor_grid[row][col] = debug_fog_cursor_grid[row + 1][col];
            }
        }
        for (col = 0; col < 4; col++) {
            debug_fog_cursor_grid[3][col] = (s8)saved_row[col];
        }
    }

    if ((held & PAD_DOWN) && (pad_debug_buttons_pressed & PAD_DOWN)) {
        for (col = 0; col < 4; col++) {
            saved_row[col] = (u8)debug_fog_cursor_grid[3][col];
        }
        for (row = 3; row > 0; row--) {
            for (col = 0; col < 4; col++) {
                debug_fog_cursor_grid[row][col] = debug_fog_cursor_grid[row - 1][col];
            }
        }
        for (col = 0; col < 4; col++) {
            debug_fog_cursor_grid[0][col] = (s8)saved_row[col];
        }
    }

    if ((held & PAD_RIGHT) && (pad_debug_buttons_pressed & PAD_RIGHT)) {
        for (row = 0; row < 4; row++) {
            saved_cell = debug_fog_cursor_grid[row][3];
            for (col = 3; col > 0; col--) {
                debug_fog_cursor_grid[row][col] = debug_fog_cursor_grid[row][col - 1];
            }
            debug_fog_cursor_grid[row][0] = saved_cell;
        }
    }

    if ((held & PAD_LEFT) && (pad_debug_buttons_pressed & PAD_LEFT)) {
        for (row = 0; row < 4; row++) {
            saved_cell = debug_fog_cursor_grid[row][0];
            for (col = 0; col < 3; col++) {
                debug_fog_cursor_grid[row][col] = debug_fog_cursor_grid[row][col + 1];
            }
            debug_fog_cursor_grid[row][3] = saved_cell;
        }
    }

    for (dir = 0; dir < 2; dir++) {
        s32 button = (dir == 0) ? PAD_TRIANGLE : PAD_CROSS;
        s32 delta = (dir == 0) ? 1 : -1;

        if (!(pad_debug_buttons_held & button)) {
            continue;
        }
        if (debug_fog_cursor_grid[0][0] != 0) {
            fog->fog_near += 0.1f * (f32)delta;
        }
        if (debug_fog_cursor_grid[0][1] != 0) {
            fog->fog_far += 100.0f * (f32)delta;
        }
        if (debug_fog_cursor_grid[1][0] != 0) {
            fog->fog_red += delta;
        }
        if (debug_fog_cursor_grid[1][1] != 0) {
            fog->fog_green += delta;
        }
        if (debug_fog_cursor_grid[1][2] != 0) {
            fog->fog_blue += delta;
        }
        if ((pad_debug_buttons_pressed & button) && (debug_fog_cursor_grid[2][0] != 0)) {
            fog->clip_distance_step = (u8)((s32)fog->clip_distance_step + delta);
        }
    }

    clear_rgbaq = (u64)(f32)fog->fog_red
                | ((u64)(f32)fog->fog_green << 8)
                | ((u64)(f32)fog->fog_blue << 16)
                | ((u64)0x80 << 24)
                | ((u64)1 << 32);
    game_dbuff.clear0.rgbaq = clear_rgbaq;
    game_dbuff.clear1.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear0.rgbaq = clear_rgbaq;
    game_dbuff_context2.clear1.rgbaq = clear_rgbaq;
}
