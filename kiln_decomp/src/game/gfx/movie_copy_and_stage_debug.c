/* Split-ring MPEG video buffer copy and interactive stage/light debug helpers. */
#include "common.h"
#include "gfx/movie_copy_and_stage_debug.h"
#include "input/pad.h"
#include <stdint.h>
#include <stddef.h>

s32 MovieVideo_CopyTwoAreas(u8 *dest0, s32 dest0_size, u8 *dest1, s32 dest1_size, u8 *source0,
                            s32 source0_size, u8 *source1, s32 source1_size) {
    s32 dest_rem;

    if ((dest0_size + dest1_size) < (source0_size + source1_size)) {
        return 0;
    }

    dest_rem = dest0_size - source0_size;
    if (source0_size >= dest0_size) {
        __builtin_memcpy(dest0, source0, (size_t)dest0_size);
        __builtin_memcpy(dest1, source0 + dest0_size, (size_t)(source0_size - dest0_size));
        __builtin_memcpy(dest1 + (source0_size - dest0_size), source1, (size_t)source1_size);
    } else if (source1_size >= dest_rem) {
        __builtin_memcpy(dest0, source0, (size_t)source0_size);
        __builtin_memcpy(dest0 + source0_size, source1, (size_t)dest_rem);
        __builtin_memcpy(dest1, source1 + dest_rem, (size_t)(source1_size - dest_rem));
    } else {
        __builtin_memcpy(dest0, source0, (size_t)source0_size);
        __builtin_memcpy(dest0 + source0_size, source1, (size_t)source1_size);
    }

    return source0_size + source1_size;
}

void gfx_dispatch_stage_debug_mode(s32 mode) {
    StageDebugControl *ctrl;
    StageDebugModelSlot *slot;
    u8 cull_enabled;
    u16 active_slots;
    s32 i;
    s32 delay;

    ctrl = stage_control;
    cull_enabled = ctrl->cull_enabled;

    switch (mode) {
    case 3:
        if (ctrl->slot_count != 0) {
            slot = (StageDebugModelSlot *)(uintptr_t)stage_model_slots;
            for (i = 0; i < (s32)ctrl->slot_count; i++) {
                u16 flags = slot->flags;
                u16 part_count = slot->part_count;

                if (part_count != 0) {
                    delay = part_count;
                    do {
                        delay--;
                    } while (delay != 0);
                }

                if (!(flags & 0x1)) {
                    if (cull_enabled == 0 ||
                        (!(flags & 0x20) && gfx_cull_stage_model_frustum(slot) == 0)) {
                        if ((s32)(slot->model_info->render_layer_flags & 1) ==
                            (s32)game_work_state.render_layer_flag) {
                            delay = slot->part_count;
                            if (delay != 0) {
                                do {
                                    delay--;
                                } while (delay != 0);
                            }
                        }
                    }
                }
                slot++;
                ctrl = stage_control;
            }
        }

        if (ctrl->prop_count != 0) {
            slot = (StageDebugModelSlot *)(uintptr_t)stage_prop_model_slots;
            for (i = 0; i < (s32)ctrl->prop_count; i++) {
                u16 flags = slot->flags;
                u16 part_count = slot->part_count;

                if (part_count != 0) {
                    delay = part_count;
                    do {
                        delay--;
                    } while (delay != 0);
                }

                if (!(flags & 0x1) && !(flags & 0x20)) {
                    if (cull_enabled == 0 || gfx_cull_stage_model_frustum(slot) == 0) {
                        if ((s32)(slot->model_info->render_layer_flags & 1) ==
                            (s32)game_work_state.render_layer_flag) {
                            delay = slot->part_count;
                            if (delay != 0) {
                                do {
                                    delay--;
                                } while (delay != 0);
                            }
                        }
                    }
                }
                slot++;
                ctrl = stage_control;
            }
        }

        active_slots = ctrl->active_slots;
        if (active_slots != 0) {
            slot = (StageDebugModelSlot *)(uintptr_t)stage_actor_model_slots;
            for (i = 0; i < (s32)active_slots; i++) {
                if (slot->render_flags & 0x8000) {
                    u16 part_count = slot->part_count;
                    u16 flags = slot->flags;

                    if (part_count != 0) {
                        delay = part_count;
                        do {
                            delay--;
                        } while (delay != 0);
                    }

                    if (!(flags & 0x4) && !(flags & 0x1) && !(flags & 0x20) &&
                        (s32)(slot->model_info->render_layer_flags & 1) ==
                            (s32)game_work_state.render_layer_flag) {
                        if (part_count != 0) {
                            delay = part_count;
                            do {
                                delay--;
                            } while (delay != 0);
                        }
                    }
                }
                slot++;
            }
        }
        break;

    case 4:
        if (gfx_debug_fog_editor_active == 0) {
            gfx_edit_debug_light_matrix();
            if ((pad_debug_buttons_held & PAD_R1) && (pad_debug_buttons_pressed & PAD_R1)) {
                gfx_debug_fog_editor_active = 1;
            }
        } else if (gfx_debug_fog_editor_active == 1) {
            math_edit_debug_fog_and_clear();
            if ((pad_debug_buttons_held & PAD_L1) && (pad_debug_buttons_pressed & PAD_L1)) {
                gfx_debug_fog_editor_active = 0;
            }
        }
        break;

    case 5:
        if (gfx_stage_debug_delay_count > 0) {
            delay = gfx_stage_debug_delay_count;
            do {
                delay--;
            } while (delay != 0);
        }
        break;

    case 7:
        for (delay = 7; delay >= 0; delay--) {
        }
        for (delay = 7; delay >= 0; delay--) {
        }
        break;

    case 1:
    case 2:
    case 6:
    default:
        break;
    }
}

void gfx_edit_debug_light_matrix(void) {
    s32 held;
    s32 row;
    s32 col;
    u8 saved_row[4];
    s8 saved_cell;

    held = pad_debug_buttons_held;

    for (row = 0; row < 4; row++) {
        for (col = 3; col >= 0; col--) {
        }
    }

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

    if (held & PAD_TRIANGLE) {
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 4; col++) {
                if (debug_fog_cursor_grid[row][col] != 0) {
                    model_light_dir_matrix[row][col] += 0.001f;
                }
            }
        }
    }

    if (held & PAD_CROSS) {
        for (row = 0; row < 4; row++) {
            for (col = 0; col < 4; col++) {
                if (debug_fog_cursor_grid[row][col] != 0) {
                    model_light_dir_matrix[row][col] -= 0.001f;
                }
            }
        }
    }
}
