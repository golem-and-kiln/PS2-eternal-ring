/* Effect slot pool clearing helper. */
#include "common.h"
#include "core/game_loop_c.h"

void game_loop_c_clear_effect_slots(void) {
    u8 *slot;
    u8 *end;

    slot = (u8 *)memory_work_buf_primary;
    end = slot + 0x12000;
    do {
        Memory_ZeroWords(slot, 0x24);
        slot += 0x90;
    } while (slot < end);
}
