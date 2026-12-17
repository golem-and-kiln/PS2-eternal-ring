/* Entity boss model part flag helper (0x00127180 - 0x00127194). */
#include <stdint.h>
#include "common.h"
#include "entity/entity_act_a.h"

void entity_act_a_set_boss_flag(void) {
    ((EntityActAModelSlot *)(uintptr_t)stage_actor_model_slots)[2].part_nodes[0x15].hidden = 1;
}
