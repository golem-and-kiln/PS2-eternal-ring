/* Scripted clock pause opcode. */
#include "common.h"
#include "save/save_w32_i.h"

void save_w32_i_set_clock_pause(SaveW32ICmd *cmd) {
    script_clock_pause_flag[0] = cmd->slots[0].value.as_u8;
    game_clock_state[2] -= 1;
    cmd->active = 0;
}
