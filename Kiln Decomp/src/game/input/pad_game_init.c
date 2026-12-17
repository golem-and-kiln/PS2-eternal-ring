/* Game controller initialization and input state reset. */
#include "common.h"
#include "core/game.h"
#include "core/memory.h"
#include "input/pad.h"

void GamePad_Init(void) {
    Pad_Init(0);
    Pad_OpenPort(0, 0);
    pad_enabled = 1;
    Memory_ZeroWords(&pad_report, 9);
    pad_buttons_held.raw = 0;
    pad_buttons_pressed = 0;
    pad_debug_buttons_held = 0;
    pad_debug_buttons_pressed = 0;
}
