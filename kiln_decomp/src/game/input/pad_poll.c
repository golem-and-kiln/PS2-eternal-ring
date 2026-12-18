/* Polls controller mode, updates the pad report buffer, and steps rumble decay. */
#include "common.h"
#include "core/game.h"
#include "core/memory.h"
#include "input/pad.h"
#include "input/pad_poll.h"

#define PAD_REPORT_WORDS     9
#define PAD_RUMBLE_WINDOW    0x21
#define PAD_RUMBLE_MAX_POWER 0xFF

void input_poll_pad_and_rumble(void) {
    s32 pad_mode;
    s32 rumble_power;
    s32 clamped_power;

    pad_mode = Pad_GetMode(0, 0);
    player_render_work.pad_mode = pad_mode;

    if (game_work_state.pad_mode_locked == 0) {
        if (game_work_state.pressure_mode != 0) {
            if (pad_mode == PAD_MODE_DIGITAL) {
                Pad_RequestAnalog(0, 0, 0);
            } else if (pad_mode == PAD_MODE_ANALOG) {
                Pad_RequestPressure(0, 0);
            }
        } else if (pad_mode == PAD_MODE_PRESSURE) {
            Pad_RequestAnalog(0, 0, 0);
        }
    }

    Memory_CopyWords(&pad_report, Pad_GetReport(0, 0), PAD_REPORT_WORDS);
    if (player_render_work.pad_mode == PAD_MODE_NONE) {
        Memory_ZeroWords(&pad_report, PAD_REPORT_WORDS);
    }

    if (player_render_work.rumble_timer != 0) {
        rumble_power = player_render_work.rumble_power /
                       (PAD_RUMBLE_WINDOW - player_render_work.rumble_timer);
        if (player_render_work.rumble_timer >= 2 && game_work_state.rumble_enabled != 0) {
            clamped_power = (rumble_power < PAD_RUMBLE_MAX_POWER) ? rumble_power : PAD_RUMBLE_MAX_POWER;
            Pad_SetRumble(0, 0, clamped_power & PAD_RUMBLE_MAX_POWER);
        } else {
            Pad_SetRumble(0, 0, 0);
        }
        player_render_work.rumble_timer--;
    }

    game_work_state.prev_pressure_mode = (u8)game_work_state.pressure_mode;
}
