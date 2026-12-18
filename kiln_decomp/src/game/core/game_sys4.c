/* Stage overlay queue shift helper. */
#include "common.h"
#include "core/game_sys.h"

void stage_shift_overlay_queue(void) {
    s32 i;

    for (i = 0; i < 3; i++) {
        game_work_state.overlay_queue[i] = game_work_state.overlay_queue[i + 1];
    }
    game_work_state.overlay_queue[3] = 0;
}
