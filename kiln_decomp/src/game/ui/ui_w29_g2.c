/* Actor range reset and callback dispatch (0x001BADD0 - 0x001BAE58). */
#include "common.h"
#include "ui/ui_w29_g.h"

void ui_w29_g_reset_actor_and_update_range(UiW29GActorSlot *slot, UiW29GActor *actor) {
    actor->flags &= 0xFFFB;
    actor->flags2 = actor->config->default_flags2;
    actor->state_counter = 0;
    slot->flags &= 0x7F;
    entity_act_e_dispatch_actor_action(slot);
    if (actor_update_range_flag(slot) != 0) {
        if (slot->on_out_of_range != NULL) {
            slot->on_out_of_range(slot);
        }
    } else {
        if (slot->on_in_range != NULL) {
            slot->on_in_range(slot);
        }
    }
}
