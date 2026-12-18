/* Stage effect slot clearing helper. */
#include "common.h"
#include "core/game_sys.h"

void stage_clear_effect_slots(void) {
    u8 *slot;
    u8 *end;

    slot = menu_spell_slots;
    end = slot + 0x14000;
    do {
        Memory_ZeroWords(slot, 0x28);
        slot += 0xA0;
    } while (slot < end);
}
