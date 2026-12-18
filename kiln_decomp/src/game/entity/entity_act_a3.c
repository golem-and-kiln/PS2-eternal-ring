/* Entity large VRAM shift helper (0x00128928 - 0x00128940). */
#include "common.h"
#include "entity/entity_act_a.h"

void entity_act_a_shift_vram_large(void) {
    gs_vram_shift_down(0x2F40, 0x100, 0x100, 0x13, 8);
}
